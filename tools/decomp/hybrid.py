"""Hybrid module build: decompiled C functions spliced into the original module at their own addresses.

    python -I tools/decomp/hybrid.py ORIGINAL.BIN BASE C_FILE OUT.BIN [--report OUT.txt] [--preset FILE] [--opt NAME]
                                     [--pack]

ORIGINAL.BIN: the module from the player's disc (e.g. Work/S3/X015.BIN); BASE: its load address (MODULES.md).
Every function in C_FILE carries ORIG(0xADDR) (decomp/include/sf3.h): section ".orig.0xADDR". Each is linked at
ADDR when it fits the original function's slot: its code and literal pool, up to the next function (our
disassembler, tools/sh2/disasm.py, plus the C file's ORIG and ENTRY addresses); one that doesn't is linked in the
overflow area (OVL_BASE below, written to OUT.ovl) with a jump in its slot. The rest of the slot becomes nops;
every other byte stays original, so a module can be decompiled one function at a time and stays runnable. Code outside ORIG sections, data sections
and calls the C compiler makes to its own helpers (division, ...) are refused for now.
Compiler: sh2eb-elf-gcc 14.2 (Toolchain/sh-gcc-14.2.0), -Os -m2 -mb, freestanding (-Os: shared epilogues
like the original's, so functions fit their slots more often).
Build switches (decomp/include/options.h, the OPT_ macros): --preset FILE (decomp/presets/<name>.txt, one name a line;
--profile is its old name) and --opt NAME (repeatable or comma-separated) compile with -DOPT_<NAME>=1; a name options.h
doesn't define is refused. With none on, the build is the Base one (30 Oct 2026; called Reference until 13 Nov 2026).
--pack (5 Nov 2026): no overflow area; what doesn't fit its slot goes into free space of the module's other slots
(PACK below; pack_slots()). The report marks those functions "-> moved ADDR".
"""
import os, re, sys, struct, shutil, argparse, subprocess, tempfile, collections
if os.environ.get('SF3_HANG_DUMP'):          # (stacks of a stuck process: hangdump.py; no effect otherwise)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import hangdump
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
from disasm import Module, decode

def _default_tc():
    """the project's Toolchain\\sh-gcc-14.2.0 (beside Work, two folders above the main checkout; a git worktree counts as its main
    checkout: emu/paths.py main_checkout); a host that keeps the compiler elsewhere sets SF3_SH2_TOOLCHAIN"""
    root = os.path.normpath(ROOT)
    try:
        with open(os.path.join(root, '.git'), encoding='utf-8') as f: line = f.read().strip()
        if line.startswith('gitdir:'):
            gd = os.path.normpath(os.path.join(root, line[7:].strip()))
            main = os.path.dirname(os.path.dirname(os.path.dirname(gd)))
            if os.path.basename(os.path.dirname(gd)) == 'worktrees' and os.path.isdir(main): root = main
    except OSError: pass
    return os.path.normpath(os.path.join(root, '..', '..', 'Toolchain', 'sh-gcc-14.2.0', 'sh2eb-elf', 'bin'))


TC = os.environ.get('SF3_SH2_TOOLCHAIN') or _default_tc()
# (SF3_SH2_TOOLCHAIN, 27 Nov 2026: another folder of the sh2eb-elf-* programs; a data-only build, dataonly.py, is tested with one that does not exist)
CFLAGS = ['-Os', '-m2', '-mb', '-ffreestanding', '-fno-builtin', '-nostdlib', '-fomit-frame-pointer', '-fno-pic',
          '-fno-tree-loop-distribute-patterns', '-fno-ipa-icf', '-Wall', '-Wno-unused-function', '-fno-strict-aliasing', '-fwrapv',
          '-mtas']   # -mtas (10 Nov 2026): __atomic_test_and_set as tas.b (SGL's CPU locks); no other code changes
# HYBRID_EXTRA_CFLAGS (9 Nov 2026): more flags for an experiment build (a scratch SCENES_OUT), nothing when unset
CFLAGS += os.environ.get('HYBRID_EXTRA_CFLAGS', '').split()
# -fno-strict-aliasing -fwrapv (6 Nov 2026): the C reads memory through mismatched pointer types and
# relies on wrapping arithmetic; without these GCC may assume neither happens (17.8% of module functions differed)
# -fno-ipa-icf: two identical functions (X013 0x06084410 / 0x06084A0C) each keep their own code, not a jump to the other


# Overflow area: a function GCC makes bigger than the original's slot is linked here instead, and its slot gets a
# jump. Cartridge RAM that neither the plain game (no cartridge use) nor SF3X uses (ENGINE_NOTES, cartridge map:
# free 0x026F4800-0x0270FFFF). The code goes to OUT.ovl ('OVL1', u32 address, bytes); emu/funcdiff.py and
# emu/lockstep.py load it with the hybrid and count it as part of the module. Each module has its own part of the
# area, so hybrids of several modules can run together (--ovl ADDR for one not listed).
OVL_BASE, OVL_END = 0x026F4800, 0x02710000
OVL_AREAS = {0x06080000: (0x026F4800, 0x026F6000),     # X013
             0x0602A000: (0x026F6000, 0x026F7000),     # X002
             0x0609D800: (0x026F7000, 0x026F7800),     # X015
             0x06070000: (0x026F7800, 0x026FA000),     # X012 (X022 shares the base: give it --ovl)
             0x06054500: (0x026FA000, 0x026FC000),     # X007 (X008 shares the base: give it --ovl)
             0x06068000: (0x026FC000, 0x026FD000),     # X011 (X021 shares the base: --ovl 026FF000, up to 0x02700000)
             0x06088000: (0x026FD000, 0x026FF000),     # X017 (X014, X018, X032, X035 share the base: give them --ovl)
             0x06078000: (0x02700000, 0x02702000),     # X026 (X023, X025, X027, X033, X044 share the base: --ovl)
             0x06036800: (0x02706800, 0x02708000),     # X003
             0x0603C900: (0x02709000, 0x0270C000),     # X005
             0x06043D00: (0x0270C000, 0x0270F000)}     # X006
# X014 (base 0x06088000, X017's): --ovl 02702000, 16,492 bytes to 0x0270606C
# X008 (base 0x06054500, X007's): --ovl 02708000
# X022 (base 0x06070000, X012's): --ovl 0270F000
# X031 (base 0x0604C800): --ovl 0270F900
# X033 (base 0x06078000, X026's): --ovl 02706100
# X032 (base 0x06088000, X017's): --ovl 025A1000, 2,168 bytes to 0x025A1878 (the 0x026F4800 area is full; this one is
#   free in SF3X's map too)
# X023 (base 0x06078000, X026's): --ovl 025A2000, 2,176 bytes to 0x025A2880
# X024 (base 0x0028C000): --ovl 025A3000, 1,936 bytes to 0x025A3790
# X025 (base 0x06078000, X026's): --ovl 025A4000, 120 bytes to 0x025A4078
# X027 (base 0x06078000, X026's): --ovl 025A5000, 2,276 bytes to 0x025A58E4
# X018 (base 0x06088000, X017's): --ovl 025A6000, 820 bytes to 0x025A6334
# X019 (base 0x060A0000): --ovl 025A7000, 96 bytes to 0x025A7060
# X035 (base 0x06088000, X017's): --ovl 025A8000, 336 bytes to 0x025A8150
# X001 (base 0x060F6000): --ovl 025A9000 (nothing overflows)
# X016 (base 0x06088000, X017's): --ovl 025AA000, 332 bytes to 0x025AA14C
# X048 (base 0x06048D00): --ovl 025AB000 (nothing overflows)
# X045 (base 0x060A0000, X019's): --ovl 025AC000, 200 bytes to 0x025AC0C8
# X044 (base 0x06078000, X026's): --ovl 025AD000, 3,268 bytes to 0x025ADCC4
# X046 (base 0x06040000): --ovl 025AE000, 164 bytes to 0x025AE0A4
# 1ST (base 0x06004000): --ovl 025B0000, 4,276 bytes to 0x025B10B4 (boot-path functions among them: a real build
#   needs this area loaded before 1ST runs them, or the functions in C; 1 Nov 2026)


# GCC's arithmetic-shift helpers (r4 shifted right in place, only T changed): 1ST holds the same ones (SHC's runtime,
# 0x06020DEE-0x06020E0C, n shar's then rts), so a C division by a constant links against them (X014 0x0608B274)
# (the ELF names carry SH's leading underscore)
# 16-23: n - 16 shar's, shlr16, exts.w; 24-30: n - 24 shar's, shlr16, shlr8, exts.b; 31: rotcl, subc (X008's map
# cells are z >> 23, 0x06020DDA, 29 Oct 2026)
LIBGCC = {'___ashiftrt_r4_1': 0x06020E0C, **{f'___ashiftrt_r4_{n}': 0x06020E0C - 2 * n for n in range(2, 16)},
          **{f'___ashiftrt_r4_{n}': 0x06020DE8 - 2 * (n - 16) for n in range(16, 24)},
          **{f'___ashiftrt_r4_{n}': 0x06020DD2 - 2 * (n - 24) for n in range(24, 31)}, '___ashiftrt_r4_31': 0x06020DC0}


def stub(at, target, keep_r0=False):
    """the jump in an overflowed function's slot: mov.l @(disp,pc),r0; jmp @r0; nop; the target at the next 4-aligned
    address (r0 is free at a function's entry; PR and the arguments pass on untouched). keep_r0 (KEEPR0() in the C):
    mov.l r0,@-r15; mov.l @(disp,pc),r0; jmp @r0; mov.l @r15+,r0, r0 back before the target runs"""
    if keep_r0:
        lit = (at + 8 + 3) & ~3
        code = struct.pack('>HHHH', 0x2F06, 0xD000 | (lit - (((at + 2) & ~3) + 4)) // 4, 0x402B, 0x60F6)
        return code + bytes.fromhex('0009') * ((lit - at - 8) // 2) + struct.pack('>I', target)
    lit = (at + 6 + 3) & ~3
    code = struct.pack('>HHH', 0xD000 | (lit - ((at & ~3) + 4)) // 4, 0x402B, 0x0009)
    return code + bytes.fromhex('0009') * ((lit - at - 6) // 2) + struct.pack('>I', target)


# PACK (--pack, 5 Nov 2026): the module built without the overflow area, so that it runs without a cartridge. The
# slots of the functions in C are the pool. A function that fits its slot stays at its address; one that doesn't (or
# whose slot is at 2 mod 4) goes into a free part of another slot (the tails GCC's shorter code leaves), its own slot
# holding the jump: a bra (4 bytes) where the code is within its reach (about 4 KB either way), else stub()'s
# (12 bytes, 10 at 2 mod 4). Where no free part is big enough, functions that do fit move too, each leaving its jump, so
# that their slots open up: every original entry address still works (other modules, scenes and data tables call
# and point at them). Moved functions keep hybrid.py's rule that 32-bit relocations naming them point at their
# slot. (Moving a function stays within its module's bytes: data and literal words outside the slots are the
# original's, as without --pack.)
# Code is moved only where it is resident whenever its own slot is: another file loaded at an address inside the
# module's range overwrites the module from there while the part before it (the export table) stays in use. X012
# loads X023 and X027 at 0x06078000, over its own end; X046 at 0x06040000 covers X005's end. So a function's code
# goes only to bytes that nothing overwrites except what overwrites its own slot (pack_parts). A file loaded at or
# before a module's base takes its export table: the module is gone, which constrains nothing. The S3 files at fixed
# work-RAM addresses (MODULES.md; the scene files at 0x0605E000, the largest X1BTL328's 39,060 bytes; X009 is the
# movie player, loaded over X003's body for the boot movies; X004 at 0x06048000 is never loaded, ENGINE_NOTES):
S3_FILES = {'1ST': (0x06004000, 124272), 'X001': (0x060F6000, 1768), 'X002': (0x0602A000, 25600),
            'X003': (0x06036800, 20012), 'X005': (0x0603C900, 20292),
            'X006': (0x06043D00, 18856), 'X007': (0x06054500, 37696), 'X008': (0x06054500, 32580),
            'X009': (0x06037000, 25548), 'X011': (0x06068000, 27736), 'X012': (0x06070000, 47832),
            'X013': (0x06080000, 32364), 'X014': (0x06088000, 85744), 'X015': (0x0609D800, 9636),
            'X016': (0x06088000, 3500), 'X017': (0x06088000, 27032), 'X018': (0x06088000, 9576),
            'X019': (0x060A0000, 19872), 'X021': (0x06068000, 22668), 'X022': (0x06070000, 29632),
            'X023': (0x06078000, 25268), 'X024': (0x0028C000, 8996), 'X025': (0x06078000, 10868),
            'X026': (0x06078000, 25816), 'X027': (0x06078000, 24948), 'X031': (0x0604C800, 23596),
            'X032': (0x06088000, 34652), 'X033': (0x06078000, 23656), 'X035': (0x06088000, 14980),
            'X039': (0x060C0100, 29404), 'X044': (0x06078000, 27928), 'X045': (0x060A0000, 5848),
            'X046': (0x06040000, 36012), 'X048': (0x06048D00, 1772), 'X049': (0x06048D00, 26268),
            'X1 scenes': (0x0605E000, 39060)}
# and data laid over part of a module while the rest is still called (ENGINE_NOTES, X013 during a combat scene)
S3_DATA = [(0x06080000, 0x06081000, 'combat data'), (0x06083F00, 0x06083F40, 'combat data')]


def pack_parts(base, size):
    """[(start, end, what)]: the parts of the module at base that can be overwritten while the rest stays in use"""
    end = base + size
    out = [(b, min(b + n, end), f'{f} at {b:08X}') for f, (b, n) in S3_FILES.items() if base < b < end]
    return out + [(lo, min(hi, end), w) for lo, hi, w in S3_DATA if base <= lo < end]


# ODD_OK (10 Nov 2026): the starts at 2 mod 4 whose C section needs only 2-byte alignment (no literal pool: S2
# X1BTL205's 4-byte 0x060608CA, `rts; mov.l r15,@(60,r7)`, in a 6-byte slot): they sit in their own slots like any
# other, where before every start at 2 mod 4 went to the overflow area behind a 12-byte jump. _build sets it.
ODD_OK = set()


def odd(a):
    """a start at 2 mod 4 whose C can't be linked there (its section is 4-aligned)"""
    return a % 4 and a not in ODD_OK


def pool_keep(data, base, sl, c_starts, must=None, room=12):
    """POOL (10 Nov 2026): SHC shares literal pools between neighbouring functions, so code that stays original (a
    function the C doesn't define, a KEPT one, hand-written code the C leaves) can load a literal from inside the slot
    of a neighbour the C replaces, and would read the C's bytes there (1ST: the vertical-blank handler 0x0600407E,
    kept for want of room, loads 0x060041D0 from 0x060041A6's slot; SGL batch 1's 0x06004B8A-0x06004D34 load from
    0x06004E3C/44 in 0x06004DFC's: the power-on boot stalled; 1ST's game code kept original loads from its
    neighbours too). Each such word ends its slot there, as a KEEP() does, so the original's bytes from it on stay.
    The original code is that of every start the disassembler finds, and each slot start, that isn't replaced.
    Shrinks sl in place; returns [(load pc, word, slot start)]."""
    m = Module(bytes(data), base)
    m.find_functions()
    starts = set(m.funcs) | set(sl)
    rng = sorted((a, sl[a]) for a in c_starts if a in sl)
    los = [r[0] for r in rng]
    import bisect

    def inside(x):
        i = bisect.bisect_right(los, x) - 1
        return rng[i] if i >= 0 and x < rng[i][1] else None
    hits = []
    for f in sorted(starts - set(c_starts)):
        if not m.inside(f) or inside(f): continue
        code = m.funcs[f]['code'] if f in m.funcs else m.walk(f)[0]
        for pc in sorted(code):
            if inside(pc): continue
            ins = decode(m.w(pc), pc)
            # a literal it loads, or (10 Nov 2026) the target of a branch of its: SGL's 0x0600E1B2-0x0600E1D8 all end
            # in a shared tail at 0x0600E1EA, inside 0x0600E1E4's slot; with 0x0600E1D0 kept original for want of
            # room, its bra landed in 0x0600E1E4's C and the power-on boot stalled. The slot ends at the target, so
            # the original tail stays (a branch to a slot's start reaches the C or its jump, as a call does)
            for x in (ins.lit, ins.target if ins.mn in ('bra', 'bt', 'bf', 'bt/s', 'bf/s', 'bsr') else None):
                if x is None: continue
                r = inside(x)
                if r and x - r[0] < room:            # no room before it for the C's jump: the function stays
                    if must is not None and r[0] != x: must.add(r[0])          # original (_build: KEPT)
                elif r and x < sl[r[0]]:
                    sl[r[0]] = x
                    hits.append((pc, x, r[0]))
    return hits


def _used_defines(body):
    """dcp3 (8 Dec 2026): a `#define NAME ...` counts only if NAME is used while it is defined (a use in the code, or in
    the body of a macro that is used; an #undef ends it): the ending player's generated library kept
    `#define mvp_cb_frame 0x06049300` (and two more) that nothing uses, and each ended a slot inside original code.
    Only ever drops numbers."""
    lines = body.split('\n')
    live, used, text, i = {}, [], [], 0           # live: name -> index in defs; used: indexes
    defs = []
    ident = re.compile(r'[A-Za-z_]\w*')

    ever = set()                # names defined so far
    loose = set()               # words used while no definition was live (the define may come later: the marks are the
                                # file plus its includes, appended)

    def use(words, seen):
        for w in words:
            k = live.get(w)
            if k is None:
                if w not in ever: loose.add(w)       # (after an #undef it is the C's own name)
            elif k not in seen:
                seen.add(k)
                use(ident.findall(defs[k][1]), seen)
    seen = set()
    while i < len(lines):
        ln = lines[i]
        m = re.match(r'\s*#\s*undef\s+([A-Za-z_]\w*)', ln)
        if m:
            live.pop(m.group(1), None)
            i += 1
            continue
        m = re.match(r'\s*#\s*define\s+([A-Za-z_]\w*)(.*)', ln)
        if not m:
            text.append(ln)
            use(ident.findall(ln), seen)
            i += 1
            continue
        t = m.group(2)
        while t.rstrip().endswith('\\') and i + 1 < len(lines):    # a continued line
            i += 1
            t = t.rstrip()[:-1] + ' ' + lines[i]
        defs.append((m.group(1), t))
        ever.add(m.group(1))
        live[m.group(1)] = len(defs) - 1
        i += 1
    again = True
    while again:                # a use before any define counts for every define of the name
        again = False
        for k, (n, t) in enumerate(defs):
            if n in loose and k not in seen:
                seen.add(k)
                loose.update(ident.findall(t))
                again = True
    return '\n'.join(text) + '\n' + '\n'.join(defs[k][1] for k in sorted(seen))


def c_keep(text, data, base, sl, c_starts, must=None, room=12):
    """CKEEP (10 Nov 2026): an address the C names as a number inside a replaced slot (past its start) is data the
    C reads there (a table after a hand-written routine, SGL's DMA end bits 0x0600F09C in 0x0600F02C's slot): --pack
    fills a moved function's emptied slot with other moved code (06004EA0's landed on that table and the power-on
    boot stalled), and a slot's own C overwrites it. Each such address ends its slot there, as a KEEP() does.
    Marker lines (ORIG, ENTRY, KEEP and the like) and comments aside. Shrinks sl in place; returns [(addr, start)]."""
    body = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    body = re.sub(r'//[^\n]*', '', body)
    body = re.sub(r'\b(ORIG|ORIG_KEPT|ENTRY|KEEP|KEEPR0|MIDDLE|SAVEMAC|HELPER|LIB|LIBSYM|LIBTAIL|TAIL|FN|NUMBER)\s*\([^)]*\)', '', body)
    body = _used_defines(body)
    hits = []
    for v in sorted({int(x, 16) for x in re.findall(r'\b0x0*([0-9A-Fa-f]{7,8})\b', body)}):
        if not base < v < base + len(data): continue
        for a in c_starts:
            if a in sl and a < v < sl[a]:
                if v - a < room:
                    if must is not None: must.add(a)
                    continue
                sl[a] = v
                hits.append((v, a))
    return hits


class PackError(Exception):
    """why a module can't be packed; fn: the function that found no place"""
    def __init__(self, msg, fn=None):
        super().__init__(msg); self.fn = fn


def pack_overlap(sizes, moved):
    """the plan's own check before ld (8 Dec 2026, xs6c: one whole-disc S1 build had X1S_RM23's ld sections overlap, once, never
    again): the C of every function packed, each at its place (moved: {start: address}, else its own start), must be disjoint.
    Returns None, or (message, the function to keep: the later of two overlapping ones, a moved one first)"""
    rng = sorted((moved.get(a, a), moved.get(a, a) + sz, a) for a, sz in sizes.items() if sz)
    for (lo1, hi1, a1), (lo2, hi2, a2) in zip(rng, rng[1:]):
        if lo2 < hi1:
            fn = a2 if (a2 in moved or a1 not in moved) else a1
            return (f'{a1:08X} [{lo1:08X}-{hi1:08X}) and {a2:08X} [{lo2:08X}-{hi2:08X}) overlap in the plan', fn)
    return None


def pack_needs(sl, sizes, keep_r0=(), parts=()):
    """what --pack would need where pack_slots() fails: [(start, bytes)] functions whose C would have to fit their own
    slots, that many bytes shorter (each the one that found no place, assumed fitted, and packed again); [] if it
    packs as it is. A slot at 2 mod 4 can't be fitted that way: (start, None), and the list ends there."""
    sizes, out = dict(sizes), []
    while True:
        try:
            pack_slots(sl, sizes, keep_r0, parts)
            return out
        except PackError as e:
            u = e.fn
            if u is None or odd(u) or sizes[u] <= sl[u] - u: return out + [(u, None)]
            out.append((u, sizes[u] - (sl[u] - u)))
            sizes[u] = sl[u] - u


def near(at, target):
    """a bra at `at` reaches target (a 12-bit displacement in halfwords from at + 4)"""
    d = target - (at + 4)
    return -4096 <= d <= 4094 and not d % 2


def pack_stub(at, target, keep_r0=False):
    """--pack's jump in a moved function's slot: bra and a nop (4 bytes; every register as the caller left it, r0
    too) where the code is within the bra's reach, else stub() (12 bytes at an address 0 mod 4: its word 4-aligned)"""
    if near(at, target): return struct.pack('>HH', 0xA000 | ((target - at - 4) >> 1) & 0xFFF, 0x0009)
    return stub(at, target, keep_r0)


def pack_slots(sl, sizes, keep_r0=(), parts=(), depth=12):
    """--pack's placement. sl: {start: slot end}, sizes: {start: C bytes} of the functions in C; parts: pack_parts().
    Returns ({start: address} of the moved functions, [[start, end]] the free parts left, [the starts moved only to
    make room]); raises PackError when a function finds no place. The functions that don't fit their slots, biggest
    first, each into the free part that fits it best (the nearest of equal fits; a part within a bra's reach saves
    the long jump's 8 more bytes, counted in the fit). One that fits no free part takes the slot of a function that
    fits its own (that slot emptied but for the jump), which moves on in turn, until one lands in a free part: the
    shortest such chain (breadth first; the smaller functions first at each step). Each moved function's slot keeps
    room for the long jump until its code has a place; a bra gives the rest back."""
    far = {a: len(stub(a, 0, a in keep_r0)) for a in sizes}
    al = lambda x: (x + 3) & ~3
    must = sorted((a for a in sizes if sizes[a] > sl[a] - a or odd(a)), key=lambda a: (-sizes[a], a))
    for a in must:
        if 4 > sl[a] - a: raise PackError(f'{a:08X}: the slot ({sl[a] - a} bytes) has no room for a jump', a)
    lab = lambda lo, hi: frozenset(w for s, e, w in parts if s < hi and lo < e)
    own = {a: lab(a, sl[a]) for a in sizes}          # what overwrites the function's own slot
    ok = lambda x, lo: not parts or lab(lo, lo + sizes[x]) <= own[x]
    jump_ok = lambda x, p: near(x, p) or far[x] <= sl[x] - x       # its jump fits its slot
    home = set(sizes) - set(must)
    free = {}                                        # slot -> [[start, end]]: its free parts, each start 4-aligned
    for a in sizes:
        lo = al(a + (sizes[a] if a in home else far[a] if far[a] <= sl[a] - a else 4))
        free[a] = [[lo, sl[a]]] if lo < sl[a] else []
    place, extra, pend = {}, [], set(must)

    def best(x, skip, bra=False):                    # the free part that fits x best: (key, slot, part); bra: only
        r = None                                     # within a bra's reach of x
        for a, parts_ in free.items():
            if a in skip: continue
            for g in parts_:
                if g[1] - g[0] >= sizes[x] and ok(x, g[0]) and jump_ok(x, g[0]) and (near(x, g[0]) or not bra):
                    k = (g[1] - g[0] - sizes[x] + (0 if near(x, g[0]) else far[x] - 4), abs(g[0] - x), g[0])
                    if r is None or k < r[0]: r = (k, a, g)
        return r

    def opened(b, n=None):                           # the free part at b's start once b moves (a jump of n bytes,
        lo, end = al(b + (n or far[b])), min(al(b + sizes[b]), sl[b])          # the long one by default)
        for g in free[b]:
            if g[0] == end: end = g[1]               # b's tail, nothing put in it yet
        return lo, end

    def put(x, a, g):
        p = place[x] = g[0]
        g[0] = al(g[0] + sizes[x])
        if g[0] >= g[1]: free[a].remove(g)
        if x in pend:                                # its slot kept room for the long jump: a bra gives it back
            pend.discard(x)
            lo, hi = al(x + 4), min(al(x + far[x]), sl[x])
            if near(x, p) and lo < hi and far[x] <= sl[x] - x:
                for h in free[x]:
                    if h[0] == hi: h[0] = lo; break
                else: free[x].insert(0, [lo, hi])

    def empty(b, n):                                 # b's slot emptied but for a jump of n bytes: its first part
        lo, end = opened(b, n)
        free[b] = [g for g in free[b] if g[0] != min(al(b + sizes[b]), sl[b])]
        free[b].insert(0, [lo, end])
        return free[b][0]

    for u in must:
        r = best(u, {u})
        if r:
            put(u, r[1], r[2]); continue
        # breadth first; bra[b]: what b's slot took counted on b's jump being a bra, so b's code must land within reach
        prev, bra, q, found = {u: None}, {u: False}, collections.deque([u]), None
        fits = lambda x, b, n: (opened(b, n)[0] + sizes[x] <= opened(b, n)[1] and ok(x, opened(b, n)[0])
                                and jump_ok(x, opened(b, n)[0]) and (near(x, opened(b, n)[0]) or not bra[x]))
        while q and not found:
            x = q.popleft()
            path = [x]
            while prev[path[-1]] is not None: path.append(prev[path[-1]])
            path.reverse()                           # u, the functions moved for it so far, x
            if x != u:
                r = best(x, set(path[1:]), bra[x])
                if r: found = path, r; break
            if len(path) > depth: continue
            for b in sorted(home - prev.keys(), key=lambda b: (sizes[b], b)):
                if far[b] > sl[b] - b: continue
                if fits(x, b, None): prev[b], bra[b] = x, False; q.append(b)
                elif fits(x, b, 4): prev[b], bra[b] = x, True; q.append(b)
        if not found:
            big = sorted((sizes[b], b) for b in home if opened(b)[0] + sizes[u] <= opened(b)[1] and ok(u, opened(b)[0]))
            other = sorted({w for s, e, w in parts} - own[u])
            where = f' it may use (none where {", ".join(other)} loads)' if other else ''
            raise PackError(f'{u:08X} ({sizes[u]} bytes of C, its slot {sl[u] - u}) finds no place: no free part{where} '
                            f'holds it, and ' + (f'the slots that would once emptied ({", ".join(f"{b:08X} with {n} bytes" for n, b in big[:4])}'
                                                 + (' ...' if len(big) > 4 else '') + ') hold functions that find no place '
                                                 f'in turn (no chain of up to {depth} moves ends in a free part)'
                                                 if big else 'no slot would once emptied'), u)
        path, (k, a, g) = found
        for b in path[1:]:
            home.discard(b); extra.append(b)
        put(path[-1], a, g)
        for x, b in zip(path[-2::-1], path[:0:-1]):  # each into the slot emptied for it (from the chain's end, so
            g = empty(b, len(pack_stub(b, place[b], b in keep_r0)))   # that each jump's length is known)
            if not (ok(x, g[0]) and jump_ok(x, g[0]) and (near(x, g[0]) or not bra[x])):
                g[0] = al(b + far[b])                # where the long jump's room was counted
            put(x, b, g)
    return place, sorted(g for f in free.values() for g in f), extra


def tool(name):
    return os.path.join(TC, 'sh2eb-elf-' + name + ('.exe' if os.name == 'nt' else ''))


LISTER = re.compile(r'(?:^|-)(?:objdump|nm)(?:\.exe)?$', re.I)     # the tools whose output is read (sections, symbols, relocations)


def run(cmd):
    """CMD's standard output; an exit code other than 0 stops the build. A listing (objdump, nm) is used only when two runs
    in a row give the same text (15 Dec 2026, linkfix): these tools write their output in blocks of 4,096 characters, the
    last block when they exit. In an image's S2 scene build (6 workers, other jobs running) the last block of `objdump -h`
    did not reach hybrid while objdump exited 0: hybrid knew 61 of X1SARA23's 64 sections, its linker script left out the
    last three, and ld placed them after the last section it named ('section .orig.0x0605EC2C ... overlaps section
    .orig.0x0605EB44'). A short symbol or relocation listing would leave pointers unfixed with no error"""
    env = dict(os.environ, TMP=tempfile.gettempdir(), TEMP=tempfile.gettempdir(),     # as patches/sf3x/make_code.ps1
               PATH=os.pathsep.join([TC, os.path.join(TC, '..', '..', 'msys2', 'usr', 'bin'), os.environ.get('PATH', '')]))
    name = os.path.basename(cmd[0])

    def once():
        r = subprocess.run(cmd, capture_output=True, text=True, env=env)
        if r.returncode: sys.exit(f'{name} failed:\n{r.stdout}{r.stderr}')
        return r.stdout
    out = once()
    if not LISTER.search(name): return out
    for _ in range(4):
        again = once()
        if again == out: return out
        print(f'{name}: two runs gave different output ({len(out)} and {len(again)} characters), run again: '
              + ' '.join(os.path.basename(c) for c in cmd[1:]), file=sys.stderr, flush=True)
        out = again
    sys.exit(f'{name}: no two runs in a row gave the same output (5 runs): {" ".join(cmd)}')


def slots(data, base, extra=(), middle=()):
    """{function start: slot end}: code and literal pool, never past the next function's start. `extra`: starts the
    C declares (ORIG, ENTRY) that the disassembler didn't find (reached only through a register, no prologue); such
    a function is traced from its start the same way, and it bounds the function before it. (Running its slot to the
    next start instead nop-filled X013's tables after its last function, 0x060869CC, 27 Oct 2026.)"""
    m = Module(data, base); found = m.find_functions()
    starts = sorted((set(found) - set(middle)) | set(extra)) + [base + len(data)]   # middle: MIDDLE() in the C
    out = {}
    for a, nxt in zip(starts, starts[1:]):
        f = m.funcs.get(a)
        if not f:
            if a not in extra: continue
            code, lits, _ = m.walk(a)
            f = dict(code=code, lits=lits)
        end = max([pc + 2 for pc in f['code']] + [l + s for l, s in f['lits'].items()])
        out[a] = min((end + 3) & ~3, nxt)
    return out


# HELPER(addr) (15 Nov 2026; decomp/include/sf3.h): an ORIG function that is not an original function: a build option's
# code too big to add to a function that must stay at its address (X013's x013_special_status with FIRE_THAW: its C
# outgrew the slot and no free part holds it). It is written at addr, a 4-aligned address inside the dead tail of another
# function's slot (the original's code there is replaced by that function's shorter C), and takes the slot from addr
# to that slot's end, the function before it the slot up to addr. With the option off the C defines no such function and
# nothing changes (the marks are read only for functions the C defines).
def helper_slots(sl, helpers, defined=None, kept=()):
    """the slots of HELPER() functions cut out of the tail of the slot holding them (sl changed in place). DEFINED: the
    addresses the C defines (the host must be one: its code is then the C's, shorter than its slot's head), KEPT: the
    functions left original (a kept host would run its original, longer code over the helper's bytes); both checked
    when given (15 Nov 2026 review)"""
    for h in sorted(helpers):
        f = max((a for a in sl if a < h), default=None)
        if f is None or not h < sl[f] or h & 3:
            sys.exit(f'HELPER(0x{h:08X}): not a 4-aligned address inside the slot of an original function')
        if defined is not None and f not in defined:
            sys.exit(f'HELPER(0x{h:08X}): its host {f:08X} is not compiled from C (a function this C defines)')
        if f in kept:
            sys.exit(f'HELPER(0x{h:08X}): its host {f:08X} is kept original; the original code runs over the helper')
        sl[h], sl[f] = sl[f], h


# DATA_AT(addr) (12 Nov 2026; decomp/include/sf3.h): a const array the C puts in section ".data_at.<addr>" under a build
# option, whose bytes go over the original's data at addr (the first: X019's monster records, OPT_FIX_KRAKEN_SLOW). The
# link leaves the sections out; they are read from the object, may hold no address (no relocation), and must lie in the
# module's data: inside the file, in no function's slot (here) and outside the code region (relink_modules.py). With no
# such section (every build so far, and every one with its option off) nothing changes.
DATA_AT_DISCARD = '*(.data_at.*)'


def data_at_sections(obj, work):
    """the DATA_AT() arrays of a compiled object: [(address, bytes)], by address"""
    heads = run([tool('objdump'), '-h', obj])
    out = []
    for n in re.findall(r'^\s*\d+\s+(\.data_at\.0x[0-9A-Fa-f]+)\s', heads, re.M):
        if re.search(r'R_SH_', run([tool('objdump'), '-r', '-j', n, obj])):
            sys.exit(f'{n}: DATA_AT data holds an address (a relocation); only plain bytes can go over the original\'s')
        b = os.path.join(work, n.strip('.') + '.bin')
        run([tool('objcopy'), '-O', 'binary', '-j', n, obj, b])
        out.append((int(n.split('.')[2], 16), open(b, 'rb').read()))
    return sorted(out)


def put_data_at(data, base, obj, work, code_ranges):
    """DATA_AT() bytes over data (the module, loaded at base), each checked to lie inside it and outside every range of
    code_ranges [(lo, hi)]; -> report lines"""
    lines = []
    for a, b in data_at_sections(obj, work):
        if not b or a < base or a + len(b) > base + len(data):
            sys.exit(f'DATA_AT(0x{a:08X}): {len(b)} bytes, outside the module {base:08X}-{base + len(data):08X}')
        hit = [(lo, hi) for lo, hi in code_ranges if a < hi and lo < a + len(b)]
        if hit: sys.exit(f'DATA_AT(0x{a:08X}): {len(b)} bytes over code ({hit[0][0]:08X}-{hit[0][1]:08X})')
        old = bytes(data[a - base:a - base + len(b)])
        data[a - base:a - base + len(b)] = b
        lines.append(f'data at {a:08X}: {old.hex()} -> {b.hex()} (DATA_AT)')
    return lines


def options(preset=None, names=()):
    """the -DOPT_<NAME>=1 flags (NAME=N gives -DOPT_NAME=N, a valued switch) for a preset file's names and more (decomp/include/options.h defines each switch)"""
    known = set(re.findall(r'^#ifndef OPT_(\w+)', open(os.path.join(ROOT, 'decomp', 'include', 'options.h'),
                                                       encoding='utf-8').read(), re.M))
    want = [n for n in names if n]
    if preset:
        want += [l.split('#')[0].strip() for l in open(preset, encoding='utf-8')]
    want = [n for n in want if n]
    bad = [n for n in want if n.split('=')[0] not in known or ('=' in n and not re.fullmatch(r'\w+=\d+', n))]
    if bad: sys.exit(f'unknown build switches {bad} (decomp/include/options.h: {sorted(known)})')
    val = {}                                    # a name given twice with different values (FOO from a preset, FOO=2 from --opt): refused
    for n in want:
        k, _, v = n.partition('=')
        v = v or '1'
        if val.setdefault(k, v) != v: sys.exit(f'build switch {k} given twice with different values ({val[k]} and {v})')
    return [f'-DOPT_{k}={v}' for k, v in val.items()]   # NAME=N: a valued switch (NAME alone is NAME=1)


def _bc():
    """tools/decomp/buildcache.py (the content-keyed cache of results, 25 Nov 2026), loaded by path; None when this copy of the
    tools has none or it is off (SF3_BUILD_CACHE=off, SF3_BUILD_FRESH=1)"""
    if '_bc' not in _BC:
        _BC['_bc'] = None
        p = os.path.join(HERE, 'buildcache.py')
        if os.path.exists(p):
            try:
                import importlib.util
                spec = importlib.util.spec_from_file_location('sf3_buildcache', p)
                m = importlib.util.module_from_spec(spec); sys.modules['sf3_buildcache'] = m; spec.loader.exec_module(m)
                _BC['_bc'] = m.bind(sys.modules[__name__])
            except Exception: _BC['_bc'] = None
    m = _BC['_bc']
    return m if m is not None and m.enabled() else None


_BC = {}


def _cache_key(bc, original, base, c_file, ovl_base, opts, syms, includes, pack, pack_keep, report):
    """the key of build()'s result: what the compiler sees (preprocessed C), the raw text the marks are read from, the original,
    the placement arguments and the tools; None when it can't be worked out"""
    try:
        src = open(c_file, encoding='utf-8').read()
        text = bc.preprocess([*CFLAGS, *opts, '-I', os.path.join(ROOT, 'decomp', 'include'),
                              '-I', os.path.dirname(os.path.abspath(c_file)), *[x for d in includes for x in ('-I', d)], c_file])
        if text is None: return None
        if 'names' not in _BC:                   # (kept_with_options reads these: the switches each header macro depends on)
            _BC['names'] = bc.digest(sorted((k, sorted(v)) for k, v in _option_index().header_names().items()))
        return bc.digest('hybrid', bc.tools_sha(), os.path.basename(c_file), bc.norm_text(src), local_includes(c_file, src), text,
                         bc.digest(open(original, 'rb').read()), base, ovl_base, list(opts), CFLAGS,
                         sorted((syms or {}).items()), bool(pack), bool(pack_keep), bool(report), _BC['names'],
                         [os.environ.get(k, '') for k in ('HYBRID_KEEP', 'HYBRID_REFUSAL_REPORT')])
    except OSError:
        return None


def build(original, base, c_file, out, report=None, ovl_base=None, opts=(), syms=None, includes=(), pack=False,
          pack_keep=False):
    """the module of build_core, then the post-build data passes (written after the build cache's copy): (SINGLE_WEAPON=seed)
    the start rows' weapons, start_kit; (GROWTH_RANDOMIZER=seed) the class rows' growth, growth_pass; (POISON_ELEMENT) the class
    rows' and monster records' Poison resistance, poison_pass. They write different bytes"""
    build_core(original, base, c_file, out, report, ovl_base, opts, syms, includes, pack, pack_keep)
    start_kit(original, out, opts)
    growth_pass(original, out, opts)
    poison_pass(original, out, opts)
    rogan_pass(original, out, opts)


def rogan_pass(original, out, opts):
    """(9 Dec 2026, OPT_ROGAN_JOINS; the owner: Spiriel's growth curves for Rogan's P1/P2, Rock's for UP) character 41's class rows' curves
    in X033, X031 and X046 copied from the rows data/rogan_curves.csv names (tools/data/rogan_curves.py). Written after the build cache's
    copy; banks_build.rogan_modules does the relinked modules"""
    name = os.path.basename(original).upper()
    flag = '-DOPT_ROGAN_JOINS=1'
    if (os.environ.get('SF3_DATA_ONLY') == '1' or name not in ('X033.BIN', 'X031.BIN', 'X046.BIN')
            or not (flag in opts or flag in os.environ.get('HYBRID_EXTRA_CFLAGS', '').split())): return
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
    import rogan_curves
    data = bytearray(open(out, 'rb').read())
    line = rogan_curves.module(name, data)
    open(out, 'wb').write(data)
    print(line)


def poison_pass(original, out, opts):
    """(6 Dec 2026, OPT_POISON_ELEMENT; the owner's SPL9) the class rows of X033, X031, X046 (and the PD's own X044) and X019's monster
    records get Poison resistance = the average of their Dark, Wind and Ice where it is 0 (tools/data/poison_res.py). The switch from
    OPTS or HYBRID_EXTRA_CFLAGS (the banks steps pass theirs there: pd_base.own's X044). Written after the build cache's copy; the
    data-only build is left alone (banks_build.relink applies it to the relinked modules, the image's, either way). A copy of the tools
    that builds with the switch needs tools/data/poison_res.py (banks_build.fresh_new refreshes the banks copy's)"""
    name = os.path.basename(original).upper()
    flag = '-DOPT_POISON_ELEMENT=1'
    if (os.environ.get('SF3_DATA_ONLY') == '1' or name not in ('X033.BIN', 'X031.BIN', 'X046.BIN', 'X044.BIN', 'X019.BIN')
            or not (flag in opts or flag in os.environ.get('HYBRID_EXTRA_CFLAGS', '').split())): return
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
    import poison_res
    data = bytearray(open(out, 'rb').read())
    line = poison_res.module(name, data)
    open(out, 'wb').write(data)
    print(line)


def start_kit(original, out, opts, data_only_too=False):
    """(3 Dec 2026, Single Weapon: OPT_SINGLE_WEAPON=seed) X033's and X031's start rows hold the cheapest weapon of the drawn type where
    a start weapon is of another type (tools/builder/single_weapon.py). The module is S3-layout (S3's own, or the PD-made base):
    the item rows come from the X002 beside the ORIGINAL. Written after the build cache's copy, so the cache holds the plain build.
    DATA_ONLY_TOO (9 Dec 2026, banks_build.relink_data_passes): the data-only build's relinked modules take the kit too (SF3PC's
    install has no pass of its own for it); the data-only hybrid step itself (SF3_DATA_ONLY=1) still leaves the stand-in alone"""
    seed = next((int(m.group(1)) for o in opts for m in [re.match(r'-DOPT_SINGLE_WEAPON=(\d+)$', o)] if m), 0)
    name = os.path.basename(original).upper()
    if not seed or (os.environ.get('SF3_DATA_ONLY') == '1' and not data_only_too) or name not in ('X033.BIN', 'X031.BIN'): return
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
    import single_weapon
    x002 = os.path.join(os.path.dirname(os.path.abspath(original)), 'X002.BIN')
    if not os.path.isfile(x002): sys.exit(f'SINGLE_WEAPON: no X002.BIN beside {original} (the item rows the start kit reads)')
    data = bytearray(open(out, 'rb').read())
    ch = single_weapon.apply_to_module(name, data, seed, open(x002, 'rb').read())
    open(out, 'wb').write(data)
    print(f'{name}: Single Weapon start kit, seed {seed}: {len(ch)} start weapon(s) replaced')


def growth_args(opts):
    """(seed, method, level cap, promo cap, shuffle scope) of the -DOPT_GROWTH_* flags; seed 0 = off, the others 0 = the defaults (1, 7, 15, 1)"""
    v = {k: next((int(m.group(1)) for o in opts for m in [re.match(r'-DOPT_GROWTH_' + k + r'=(\d+)$', o)] if m), 0)
         for k in ('RANDOMIZER', 'METHOD', 'LEVEL_CAP', 'PROMO_CAP', 'SCOPE')}
    return v['RANDOMIZER'], v['METHOD'] or 1, v['LEVEL_CAP'] or 7, v['PROMO_CAP'] or 15, v['SCOPE'] or 1


def growth_pass(original, out, opts):
    """(3 Dec 2026, Growth Randomizer: OPT_GROWTH_RANDOMIZER=seed) the class rows of X033, X031 and X046 get the randomized growth curves
    and promotion bonuses (tools/builder/growth_randomizer.py; S3-layout modules: S3's own, the PD-made bases). Written after the build
    cache's copy, so the cache holds the plain build; the data-only build is left alone"""
    seed, method, lcap, pcap, scope = growth_args(opts)
    name = os.path.basename(original).upper()
    if not seed or os.environ.get('SF3_DATA_ONLY') == '1' or name not in ('X033.BIN', 'X031.BIN', 'X046.BIN'): return
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
    import growth_randomizer
    data = bytearray(open(out, 'rb').read())
    rep = growth_randomizer.apply_to_module(name, data, seed, method, lcap, pcap, scope=scope)
    if rep is None: print(f'{name}: Growth Randomizer: no class rows at the S3-layout place, left as built'); return
    open(out, 'wb').write(data)
    print(f"{name}: Growth Randomizer, seed {seed}, {'shuffle by ' + ('tier' if scope == 2 else 'bracket') if method == 2 else 'budget'}, caps {lcap} / {pcap}: {rep['curves']} curves, {rep['promos']} promotion rows")


def build_core(original, base, c_file, out, report=None, ovl_base=None, opts=(), syms=None, includes=(), pack=False,
               pack_keep=False):
    """syms: {name: address} for symbols the C declares extern (tools/decomp/scenes.py: a scene file's variables,
    which sit at other addresses in each file); includes: more header folders; pack: --pack (no overflow area);
    pack_keep: a function --pack finds no place for stays the original's code instead of failing the build (KEPT).
    The result (OUT, OUT.ovl, the report, what it prints) is kept by what it is made from (tools/decomp/buildcache.py): the
    same inputs write the same files without compiling"""
    if os.environ.get('SF3_DATA_ONLY') == '1':             # (the data-only build, dataonly.py: no compiler; the original's bytes)
        shutil.copyfile(original, out)                     # (dataonly.py stand_in_hybrid: this file stays self-contained)
        if os.path.exists(out + '.ovl'): os.remove(out + '.ovl')
        line = 'data-only stand-in: the original, 0 bytes of the slots free (the largest part 0)'
        if report: open(report, 'w', encoding='utf-8', newline=chr(10)).write(line + chr(10))
        print(line)
        return
    bc = _bc()
    key = _cache_key(bc, original, base, c_file, ovl_base, opts, syms, includes, pack, pack_keep, report) if bc else None
    if key:
        hit = bc.get('hybrid', key)
        if hit:
            ent = hit[0]
            open(out, 'wb').write(ent['out'])
            if 'ovl' in ent: open(out + '.ovl', 'wb').write(ent['ovl'])
            elif os.path.exists(out + '.ovl'): os.remove(out + '.ovl')
            if report: open(report, 'w', encoding='utf-8', newline=chr(10)).write(bc.unmark_out(ent['report'].decode('utf-8'), out))
            sys.stdout.write(bc.unmark_out(ent['stdout'].decode('utf-8'), out))
            return
        import io, time, contextlib
        t, buf = time.time(), io.StringIO()
        try:
            with contextlib.redirect_stdout(buf):
                _build_uncached(original, base, c_file, out, report, ovl_base, opts, syms, includes, pack, pack_keep)
        finally:
            sys.stdout.write(buf.getvalue())
        ent = {'out': open(out, 'rb').read(), 'stdout': bc.mark_out(buf.getvalue(), out)}
        if os.path.exists(out + '.ovl'): ent['ovl'] = open(out + '.ovl', 'rb').read()
        if report: ent['report'] = bc.mark_out(open(report, encoding='utf-8').read(), out)
        bc.put('hybrid', key, ent, time.time() - t)
        return
    _build_uncached(original, base, c_file, out, report, ovl_base, opts, syms, includes, pack, pack_keep)


def _build_uncached(original, base, c_file, out, report=None, ovl_base=None, opts=(), syms=None, includes=(), pack=False,
                    pack_keep=False):
    # the object, script and section files go to a temporary folder, removed afterwards (until 4 Nov 2026 every
    # build left its folder in %TEMP%: about 7,300 of them filled drive C:)
    work = tempfile.mkdtemp(prefix='hybrid_')
    try:
        _build(work, original, base, c_file, out, report, ovl_base, opts, syms, includes, pack, pack_keep)
    finally:
        if not os.path.exists(os.path.join(work, LD_FAILED)):   # (15 Dec 2026) kept when the link failed (_build names it)
            shutil.rmtree(work, ignore_errors=True)


LD_FAILED = 'ld_failed.txt'                     # a work folder holding this is kept: its c.ld, c.o and ld's message


# KEPT (--pack-keep, 8 Nov 2026; the scene files): a function --pack finds no place for stays the original's code
# at its address, its slot untouched, and the C that calls it calls the original there (every 32-bit relocation
# naming it is pointed at its address, as for a moved function's slot). It is compiled again as ORIG_KEPT()
# (decomp/include/sf3.h: noipa), so that the C calling it assumes nothing GCC learned from its C: IPA-RA (registers
# a callee in the same file leaves alone are kept live across the call) would otherwise rely on registers the
# original's code changes. One that no place was found for first (the biggest that doesn't fit, pack_slots()'s
# order) is kept, and the module packed again, until it packs; then compiled again (the callers' code changes
# with noipa) and packed again until nothing more is kept.
def fn_refs(text):
    """FN(0x...) in the C (sf3.h): {the address as written: the address}; in a normally linked build
    (tools/decomp/relink.py) the symbol is the text pasted (_fn_0x...), so its spelling is kept"""
    return {a: int(a, 16) for a in re.findall(r'\bFN\(0x([0-9A-Fa-f]{8})\)', text)}


_MASK_RE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)


def _mask(text):
    """text with every comment and string/char literal blanked to spaces (newlines kept), the same length: braces and
    ';' found in the masked text are code"""
    return _MASK_RE.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text)


def function_text(text, a):
    """the source of the function ORIG(a) DEFINES: its header and braced body. A prototype or forward declaration (the
    ORIG() whose declaration reaches a ';' before any '{', outside parentheses) is skipped, however many come first;
    every definition's text is joined. '' if the file has none (16 Nov 2026: the first ORIG(a) used to be taken, often a
    prototype, so a kept function's option code went unseen). ORIG_KEPT counts as ORIG."""
    mk = _mask(text)
    out = []
    for m in re.finditer(r'\bORIG(?:_KEPT)?\(0x0*%X\)' % a, mk, re.I):
        i, depth = m.end(), 0
        while i < len(mk) and not (depth <= 0 and mk[i] in '{;'):
            depth += (mk[i] == '(') - (mk[i] == ')')
            i += 1
        if i >= len(mk) or mk[i] != '{': continue      # a prototype
        j, depth = i, 0
        while j < len(mk):
            depth += (mk[j] == '{') - (mk[j] == '}')
            j += 1
            if depth == 0: break
        if depth:                                      # unbalanced (a brace in each #if branch): to the next ORIG
            n = re.search(r'\bORIG(?:_KEPT)?\(0x', mk[i:])
            j = i + n.start() if n else len(mk)
        out.append(text[m.start():j])
    return '\n'.join(out)


def _option_index():
    """tools/decomp/option_index.py, loaded by path (python -I leaves this folder off sys.path)"""
    import importlib.util
    spec = importlib.util.spec_from_file_location('option_index', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'option_index.py'))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


def option_code(body, names=None):
    """the build options a function's text carries: OPT_<X> in its code (#if/#ifdef/#elif lines or inline tests; comments
    don't count) and the switches of the option-dependent header macros/inlines it uses (option_index.header_names)"""
    oi = _option_index()
    code = _mask(body)
    out = set(oi.OPT_RE.findall(code))
    names = oi.header_names() if names is None else names
    for t in set(oi.ID_RE.findall(code)):
        # bank_s1_*, bank_s2_* and BANK_ITEM_S1 (banks.h): S1's and S2's loader-thunk entry points of the layer and S1's item id.
        # The S1 and S2 scene files keep these functions as original code on purpose (X1BTL101 0605E2E0 / 0605E9B4, X1BTL103, X1BTL109's thunks;
        # X1BTL107 0605E670's item site 0605E814) and the image's scene link (banks_build.link_s1, S1_KEPT_ITEM_SITES) writes
        # the layer's entry points and the registry's item id into them, so their C naming those loses nothing
        if t in names and not (t.startswith(('bank_s1_', 'bank_s2_')) or t == 'BANK_ITEM_S1'): out |= names[t]
    return sorted(out)


def kept_with_options(src, kept, names=None):
    """the addresses in kept whose defining C carries build option code"""
    names = _option_index().header_names() if names is None else names
    return [a for a in sorted(kept) if option_code(function_text(src, a), names)]


def kept_source(text, kept):
    """the C with ORIG(0x...) of each address in kept written ORIG_KEPT(0x...), the address's text unchanged (the
    section's name)"""
    return re.sub(r'\bORIG\((0x[0-9A-Fa-f]+)\)',
                  lambda m: ('ORIG_KEPT(' if int(m.group(1), 16) in kept else 'ORIG(') + m.group(1) + ')', text)


def local_includes(c_file, text, seen=None):
    """the text of the files a C file includes with "..." from its own folder, recursively (their ENTRY, KEEP,
    KEEPR0 and MIDDLE marks count as the file's own)"""
    seen = set() if seen is None else seen
    out = ''
    for name in re.findall(r'^\s*#\s*include\s+"([^"]+)"', text, re.M):
        p = os.path.normpath(os.path.join(os.path.dirname(c_file), name))
        if p in seen or not os.path.exists(p): continue
        seen.add(p)
        t = open(p, encoding='utf-8').read()
        out += '\n' + t + local_includes(p, t, seen)
    return out


def _build(work, original, base, c_file, out, report, ovl_base, opts, syms, includes, pack=False, pack_keep=False):
    data = bytearray(open(original, 'rb').read())
    obj = os.path.join(work, 'c.o')
    src = open(c_file, encoding='utf-8').read()
    kept = set()                                 # KEPT: the starts left the original's code
    # HYBRID_KEEP=ADDR,... (9 Nov 2026, for bisecting a scene's lockstep by function): those functions left the
    # original's code as KEPT ones are (their C compiled noipa, never written), in any build; nothing when unset
    kept |= {int(x, 16) for x in os.environ.get('HYBRID_KEEP', '').replace(' ', '').split(',') if x}

    # SAVEMAC(addr) (10 Nov 2026): a function whose caller expects MACH and MACL kept (SGL's vertical-blank handlers,
    # called through a dispatcher that saves r0-r7, PR and GBR only): its section starts with a wrapper this tool
    # writes (save_mac_wrapper: MACH, MACL and PR pushed, a bsr to the C, popped), so the C stays plain and the pair
    # moves as one function (slot, overflow or --pack). Its C can't take stack arguments (the wrapper's 12 bytes).
    save_mac = {int(x, 16) for x in re.findall(r'^\s*SAVEMAC\((0x[0-9A-Fa-f]+)\)', src + local_includes(c_file, src), re.M)}
    wrap_obj = os.path.join(work, 'savemac.o')

    def save_mac_wrapper(secs):
        # the SAVEMAC wrappers assembled (savemac.o, linked before the C so each comes first in its section);
        # returns {section: the wrapper's bytes}
        names = {int(n.split('.')[2], 16): n for n, _ in secs if n.startswith('.orig.')}
        syms = {}
        for m in re.finditer(r'^[0-9a-f]{8}\s.{6}F\s+(\S+)\s+[0-9a-f]+\s+(\S+)$', run([tool('objdump'), '-t', obj]), re.M):
            syms[m.group(1)] = m.group(2)
        asm = []
        for a in sorted(save_mac):
            if a not in names or names[a] not in syms: sys.exit(f'SAVEMAC(0x{a:08X}): no ORIG function at that address')
            n = names[a]
            # r0 is free at a function's entry; the literal names the C (not the section's start, so the overflow
            # rewrite below leaves it pointing at the C)
            asm += [f'\t.section {n},"ax",@progbits', '\t.align 2', '\tsts.l\tmach,@-r15', '\tsts.l\tmacl,@-r15',
                    '\tsts.l\tpr,@-r15', f'\tmov.l\t.Lsavemac_{a:08X},r0', '\tjsr\t@r0', '\tnop', '\tlds.l\t@r15+,pr',
                    '\tlds.l\t@r15+,macl', '\trts', '\tlds.l\t@r15+,mach', '\t.align 2',
                    f'.Lsavemac_{a:08X}:\t.long\t{syms[n]}']
        s = os.path.join(work, 'savemac.s')
        open(s, 'w').write('\n'.join(asm) + '\n')
        run([tool('as'), '-big', '-o', wrap_obj, s])
        return {names[a]: 24 for a in save_mac}

    def compile_c():
        c = c_file
        if kept:                                 # its own folder searched for "..." includes as the original's is
            c = os.path.join(work, 'kept_' + os.path.basename(c_file))
            open(c, 'w', encoding='utf-8', newline='\n').write(kept_source(src, kept))
        run([tool('gcc'), *CFLAGS, *opts, '-I', os.path.join(ROOT, 'decomp', 'include'),
             '-I', os.path.dirname(os.path.abspath(c_file)), *[x for d in includes for x in ('-I', d)], '-c', c, '-o', obj])
        heads = run([tool('objdump'), '-h', obj])
        secs = re.findall(r'^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s', heads, re.M)
        ODD_OK.clear()
        ODD_OK.update(int(n.split('.')[2], 16) for n, al in re.findall(r'^\s*\d+\s+(\.orig\.\S+)\s.*\s2\*\*(\d+)\s*$',
                                                                        heads, re.M) if int(al) <= 1)
        stray = [n for n, sz in secs if int(sz, 16) and n in ('.text', '.data', '.rodata', '.bss') or n.startswith('.rodata.')]
        if stray: sys.exit(f'{c_file}: code or data outside ORIG() sections: {stray}')
        extra = save_mac_wrapper(secs) if save_mac else {}
        return [(n, int(sz, 16) + extra.get(n, 0)) for n, sz in secs if n.startswith('.orig.')]

    orig = compile_c()
    kept &= {int(n.split('.')[2], 16) for n, _ in orig}       # HYBRID_KEEP: only functions this C defines
    marks = src + local_includes(c_file, src)    # the marks below in its own "..." includes too (9 Nov 2026: 1ST's
    entries = [int(x, 16) for x in re.findall(r'^\s*ENTRY\((0x[0-9A-Fa-f]+)\)', marks, re.M)]   # library starts)
    middle = [int(x, 16) for x in re.findall(r'^\s*MIDDLE\((0x[0-9A-Fa-f]+)\)', marks, re.M)]
    keep_r0 = {int(x, 16) for x in re.findall(r'^\s*KEEPR0\((0x[0-9A-Fa-f]+)\)', marks, re.M)}
    room = 4 if pack else 12                     # a jump's bytes: --pack's bra, else stub()'s
    while True:                                 # (10 Nov 2026) until no scan finds a function that must stay original
      defined = {int(n.split('.')[2], 16) for n, _ in orig}
      helpers = {int(x, 16) for x in re.findall(r'^\s*HELPER\((0x[0-9A-Fa-f]+)\)', marks, re.M)} & defined
      sl = slots(bytes(data), base, sorted(defined - helpers) + entries, middle)
      helper_slots(sl, helpers, defined, kept)
      for k in [int(x, 16) for x in re.findall(r'^\s*KEEP\((0x[0-9A-Fa-f]+)\)', marks, re.M)]:   # KEEP(): a slot ends
          for a in sl:                                                                           # at the kept word
              if a <= k < sl[a]: sl[a] = k
      must = set()
      pools = pool_keep(data, base, sl, {int(n.split('.')[2], 16) for n, _ in orig} - kept, must, room)  # POOL
      ckeeps = c_keep(marks, data, base, sl, {int(n.split('.')[2], 16) for n, _ in orig} - kept, must, room)  # CKEEP
      must &= {int(n.split('.')[2], 16) for n, _ in orig}
      if not must - kept: break
      print('kept original (a word the original uses lies under its jump): '
            + ' '.join(f'{x:08X}' for x in sorted(must - kept)))
      kept |= must
      orig = compile_c()
    lo_, hi_ = (ovl_base, OVL_END) if ovl_base else OVL_AREAS.get(base, (0x02700000, OVL_END))
    lds, ovl, nxt = [f'PROVIDE({k} = 0x{v:08X});' for k, v in {**LIBGCC, **(syms or {})}.items()] + ['SECTIONS {'], {}, lo_
    parts = pack_parts(base, len(data))
    while pack:                                 # PACK: the moved functions' addresses inside the module
        sizes = {int(n.split('.')[2], 16): sz for n, sz in orig}
        for a in sizes:
            if a not in sl: sys.exit(f'.orig.0x{a:08X}: no original function starts at {a:08X}')
        now = set(kept)
        while True:
            c_sizes = {a: s for a, s in sizes.items() if a not in now}
            try:
                moved, free, extra = pack_slots(sl, c_sizes, keep_r0, parts)
                bad = pack_overlap(c_sizes, moved)
                if bad: raise PackError(bad[0], bad[1])
                break
            except PackError as e:
                if pack_keep and e.fn in c_sizes:
                    now.add(e.fn); continue
                need = pack_needs(sl, c_sizes, keep_r0, parts)
                fix = ', '.join(f'{u:08X} {n} bytes shorter' if n else f'{u:08X} (not by its size)' for u, n in need)
                sys.exit(f'{c_file}: --pack: {e}' + (f'\n  it would pack with {fix} (each C fitting its own slot)'
                                                      if need else ''))
        if now == kept: break
        pools += pool_keep(data, base, sl, {int(n.split('.')[2], 16) for n, _ in orig} - (kept | now), None, room)
        kept |= now                             # KEPT: compiled again (noipa), the others' sizes then packed again
        orig = compile_c()
    def refuse(msg):
        # HYBRID_REFUSAL_REPORT=1 (16 Nov 2026, tools/decomp/codespace.py): a refused --pack-keep build still writes its
        # report, the slots and C sizes it packed (no placement), its first line saying why; unset, nothing is written
        if report and os.environ.get('HYBRID_REFUSAL_REPORT'):
            rows = [f'{os.path.basename(c_file)} -> refused: {msg}']
            for n, sz in orig:
                a = int(n.split('.')[2], 16)
                rows.append(f'{a:08X}  slot {sl[a] - a:5d}  C {sz:5d}  {n}' + ('  -> kept original (no place)' if a in kept else ''))
            open(report, 'w', encoding='utf-8', newline='\n').write('\n'.join(rows) + '\n')
        sys.exit(msg)
    for h in sorted(helpers):                    # --pack-keep may have kept a host or a helper after the check above
        f = max(x for x in sl if x < h)
        if f in kept or h in kept:
            refuse(f'{c_file}: HELPER(0x{h:08X}): {"its host " + format(f, "08X") if f in kept else "it"} stays original '
                   f'(kept); a HELPER function and its host must both be compiled from C')
    # a kept function runs the original's code, so what its C changes on purpose would silently not happen: a build
    # option (OPT_...) in one fails the build (8 Nov 2026; the scene C has none yet, X013's FIX_EXP_TIERS is a module's)
    carried = kept_with_options(src, kept)
    if carried:
        refuse(f'{c_file}: --pack-keep: {", ".join(f"{a:08X}" for a in carried)} would stay the original\'s code but '
               f'carries build option code (OPT_): shorten its C to fit, or the option is lost')
    # KEPT: linked out of the way (never written), only for the relocations: at an address nothing uses (10 Nov
    # 2026: they started at the overflow area's base too, on top of the overflow code: 'overlaps section')
    kept_at, knxt = {}, 0x0E000000
    for n, sz in orig:
        a = int(n.split('.')[2], 16)
        if a not in sl: sys.exit(f'{n}: no original function starts at {a:08X}')
        # doesn't fit, or a slot at 2 mod 4 (X014's SGL-style helpers): GCC's sections are 4-aligned (the literal
        # pools), so ld would start it 2 bytes late; linked in the overflow area, a jump in its slot
        if a in kept:
            kept_at[a] = knxt; knxt = (knxt + sz + 3) & ~3
        elif pack:
            if a in moved: ovl[a] = moved[a]
        elif sz > sl[a] - a or odd(a):
            ovl[a] = nxt; nxt = (nxt + sz + 3) & ~3
        lds.append(f'  {n} 0x{kept_at.get(a, ovl.get(a, a)):08X} : {{ *({n}) }}')
    if nxt > hi_: sys.exit(f'overflow area full: {nxt - lo_} bytes')
    # (15 Dec 2026) an .orig section of the object that the lines above don't place (missing from ORIG) would be placed by ld
    # after the last section named (an orphan): its code is then not written into the file, or ld fails with 'overlaps
    # section'. The link fails on it instead (an empty .orig_unplaced makes no output section: the link is the same)
    lds += [f'  /DISCARD/ : {{ *(.comment) *(.note*) *(.eh_frame*) {DATA_AT_DISCARD} }}',
            '  .orig_unplaced : { *(.orig.*) }',
            '  ASSERT(SIZEOF(.orig_unplaced) == 0, "hybrid: .orig sections the linker script places nowhere (the section list read from the object lacks them)")',
            '}']
    ld = os.path.join(work, 'c.ld'); open(ld, 'w').write('\n'.join(lds) + '\n')
    elf = os.path.join(work, 'c.elf')
    try:
        run([tool('ld'), '-EB', '-q', '-T', ld, '-o', elf, *([wrap_obj] if save_mac else []), obj])   # -q: relocations kept
    except SystemExit as e:                     # (15 Dec 2026) the work folder (c.ld, c.o) kept for a look
        open(os.path.join(work, LD_FAILED), 'w').write(f'{c_file}\n{e.code}\n')
        sys.exit(f'{e.code}\n(the link\'s work folder is kept: {work})')
    # an overflowed function's address taken in C (a task, a callback, a table) would be its overflow address, where
    # the original has its slot (which now jumps there): code that compares such pointers (a task list searched by
    # function) would miss. So every 32-bit relocation naming the function is pointed at its slot (calls then pass
    # through the slot's jump). 4 Nov 2026: X1BTL303 0x06060074 registered task 0x06060154 as 0x025C0000.
    fix = collections.defaultdict(list)                  # section -> [(offset, slot)]
    linked = {**ovl, **kept_at}                          # where each function not linked at its slot was linked
    if linked:
        at_ovl = {v: k for k, v in linked.items()}
        names = {}
        for m in re.finditer(r'^([0-9a-f]{8})\s.{6}F\s+\S+\s+[0-9a-f]+\s+(\S+)$', run([tool('objdump'), '-t', elf]), re.M):
            if int(m.group(1), 16) in at_ovl: names[m.group(2)] = at_ovl[int(m.group(1), 16)]
        if pack:      # a static function's address goes through its section's symbol (none in the modules' C so far)
            names.update({n: int(n.split('.')[2], 16) for n, _ in orig if int(n.split('.')[2], 16) in linked})
        sec = None
        for ln in run([tool('objdump'), '-r', elf]).splitlines():
            m = re.match(r'RELOCATION RECORDS FOR \[(.+)\]:', ln)
            if m: sec = m.group(1); continue
            m = re.match(r'([0-9a-f]{8})\s+R_SH_DIR32\s+(\S+)$', ln)
            if m and m.group(2) in names: fix[sec].append((int(m.group(1), 16), names[m.group(2)]))
    lines, blob, later = [], bytearray(nxt - lo_), []
    for n, sz in orig:
        a = int(n.split('.')[2], 16); room = sl[a] - a
        if a in kept:                                    # KEPT: the original's code stays
            lines.append(f'{a:08X}  slot {room:5d}  C {sz:5d}  {n}  -> kept original (no place)'); continue
        b = os.path.join(work, n.strip('.') + '.bin')
        run([tool('objcopy'), '-O', 'binary', '-j', n, elf, b])
        code = bytearray(open(b, 'rb').read())
        for off, slot in fix.get(n, ()):
            if struct.unpack_from('>I', code, off)[0] == linked[slot]: struct.pack_into('>I', code, off, slot)
        code = bytes(code)
        o, put, note = a - base, code, ''
        if a in ovl:
            if pack: later.append((ovl[a], code))     # into another slot's free part, once every slot is written
            else: blob[ovl[a] - lo_:ovl[a] - lo_ + len(code)] = code
            put = (pack_stub if pack else stub)(a, ovl[a], a in keep_r0)
            note = f'  -> {"moved" if pack else "overflow"} {ovl[a]:08X}'
            if len(put) > room: sys.exit(f'{n}: the slot ({room} bytes) has no room for the jump')
        data[o:o + room] = put + bytes.fromhex('0009') * ((room - len(put)) // 2) + b'\0' * ((room - len(put)) % 2)
        lines.append(f'{a:08X}  slot {room:5d}  C {len(code):5d}  {n}{note}')
    if pack:
        # every moved function's code inside a slot's free part, apart from the code and jumps at the slots' starts
        # and from the other moved functions (a check of pack_slots())
        used = bytearray(len(data))
        c_orig = [(n, sz) for n, sz in orig if int(n.split('.')[2], 16) not in kept]    # a kept slot is no one's
        for n, sz in c_orig:
            a = int(n.split('.')[2], 16)
            used[a - base:sl[a] - base] = b'\1' * (sl[a] - a)
        for n, sz in c_orig:
            a = int(n.split('.')[2], 16)
            k = len(pack_stub(a, ovl[a], a in keep_r0)) if a in ovl else sz
            used[a - base:a - base + k] = b'\2' * k
        for at, code in later:
            if used[at - base:at - base + len(code)] != b'\1' * len(code):
                sys.exit(f'--pack: the code moved to {at:08X} would overlap other code or leave the slots')
            used[at - base:at - base + len(code)] = b'\2' * len(code)
            data[at - base:at - base + len(code)] = code
        for s, e in free:
            if used[s - base:e - base] != b'\1' * (e - s): sys.exit(f'--pack: the free part {s:08X}-{e:08X} isn\'t free')
        nfree, nbra = sum(e - s for s, e in free), sum(near(a, at) for a, at in ovl.items())
    if 'DATA_AT(' in marks:                              # DATA_AT (a build option's data)
        lines += put_data_at(data, base, obj, work, [(a, e) for a, e in sl.items()])
    open(out, 'wb').write(data)
    if ovl and not pack: open(out + '.ovl', 'wb').write(b'OVL1' + struct.pack('>I', lo_) + bytes(blob))
    elif os.path.exists(out + '.ovl'): os.remove(out + '.ovl')
    if pack:
        head = (f', {len(ovl)} moved within the module ({len(ovl) - len(extra)} not fitting their slot, {len(extra)} '
                f'to make room; {nbra} jumps a bra), {nfree} bytes of the slots free (the largest part '
                f'{max([e - s for s, e in free], default=0)})'
                + ''.join(f'; {s:08X}-{e:08X} can hold {", ".join(w)}, so only its own functions\' code'
                          for (s, e), w in collections.OrderedDict(
                              (k, [x[2] for x in pack_parts(base, len(data)) if x[:2] == k])
                              for k in [x[:2] for x in pack_parts(base, len(data))]).items()))
        if kept:
            head += (f'; {len(kept)} kept original ({sum(sz for n, sz in orig if int(n.split(".")[2], 16) in kept)} '
                     f'bytes of C finding no place)')
    else:
        head = f', {len(ovl)} in the overflow area ({len(blob)} bytes at {lo_:08X}, {out}.ovl)' if ovl else ''
    if pools:
        head += f'; {len(pools)} literal words original code loads kept in replaced slots (POOL)'
    if ckeeps:
        head += f'; {len(ckeeps)} addresses the C names kept in replaced slots (CKEEP)'
    rep = ([f'{os.path.basename(c_file)} -> {out}: {len(orig) - len(kept)} functions replaced' + head] + lines
           + [f'pool {w:08X} (loaded at {pc:08X}) ends the slot of {a:08X}' for pc, w, a in sorted(set(pools))]
           + [f'ckeep {v:08X} (named in the C) ends the slot of {a:08X}' for v, a in sorted(set(ckeeps))])
    if report: open(report, 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    print('\n'.join(rep))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('original'); ap.add_argument('base', type=lambda v: int(v, 16)); ap.add_argument('c_file')
    ap.add_argument('out'); ap.add_argument('--report')
    ap.add_argument('--ovl', type=lambda v: int(v, 16), help='the overflow area of a module not in OVL_AREAS')
    ap.add_argument('--preset', '--profile', dest='preset', help='a preset file: decomp/presets/<name>.txt, the switches it turns on '
                    '(--profile is the old name)')
    ap.add_argument('--opt', '--switch', action='append', default=[], help='a build switch to turn on (NAME[,NAME...])')
    ap.add_argument('--pack', action='store_true', help='no overflow area: what doesn\'t fit goes into the module\'s '
                                                        'other slots (PACK)')
    ap.add_argument('--pack-keep', action='store_true', help='with --pack: a function finding no place stays the '
                                                             'original code (KEPT)')
    a = ap.parse_args()
    build(a.original, a.base, a.c_file, a.out, a.report, a.ovl,
          options(a.preset, [n.strip() for o in a.opt for n in o.split(',')]), pack=a.pack, pack_keep=a.pack_keep)


if __name__ == '__main__':
    main()
