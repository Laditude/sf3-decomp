"""A scene file's own functions from Ghidra's drafts to tested C without an agent: drafted (tools/decomp/ghidra2c.py),
built and tested in a staging area, those that pass merged into decomp/s3/scenes, a packet left for each that doesn't.

    python -I tools/decomp/scene_pipe.py FILE [FILE...] [--disc S1|S2|PD] [--jobs 1] [--only ADDR,...] [--no-merge]
                                         [--frames 400] [--max-calls 5] [--states 3] [--partners 2] [--no-captures]
                                         [--build-only]

FILE: an X1*.BIN name (.BIN may be left out). One summary line per file here; the details in STAGE/<FILE>/pipe.log
(STAGE is Work/decomp_build/S3/scenes_pipe). Per file:

1. To do: the file's lines in the batches (Work/decomp_build/S3/scenes/batches/scn_*.txt: OWN, and the PAIR and LIB
   functions a batch writes from its alphabetically first file) not in C yet: no ORIG in decomp/s3/scenes/x1<name>.c
   and no LIB block in any lib*.c with their signature. --only: those addresses alone.
2. Drafts from Ghidra's export (Work/decomp/full/S3SC2/<FILE>): f_<start>, else f_<start+2> when the start is a
   register push (Ghidra took it for a branch's delay slot: the same function), else FUN_<start>. Before ghidra2c's
   conversion (Original.prepare): the function named f_<start>, FUN_ names in the scene area f_ names; PTR_ words and
   DAT_ reads inside code (literal pools, which the hybrid overwrites) folded to their values; an engine label Ghidra
   reads as data (_x008_field_levelup) a global at its address; the other DAT_ globals made memory accesses typed
   from the disassembly (Flow: literals followed through mov, add, displacements, r0 indexes and a call's delay slot):
   a scalar by its access size, signed where the code reads it so (a mov.b/mov.w read not zero-extended after; a
   32-bit one compared or shifted signed, never unsigned); a pointer global as Ghidra types it (its cast in an
   assignment), else by its pointer arithmetic (g + 0xc where the code reads 12 bytes on: a byte pointer), else by
   what the code reads at offset 0 through it (the register stored into it counts); Ghidra's names for globals
   outside the import's blocks (iRam/uRam<address>) as its DAT_ ones; Ghidra's SUB14(c, 0) (movt) and
   SUBnm/ZEXTnm/SEXTnm as casts, CONCATnm up to 4 bytes as shifts; a switch's jump-table arithmetic
   (switchD_x::switchdataD_y) dropped (step 3 builds a draft whose switch GCC made a .rodata table of again with
   NO_TABLES, one it made a bit test of, which calls libgcc's variable shift, with NO_BITS); arguments the import dropped appended from the
   call's block in the disassembly (constants, up to what funcdiff compares the callee by or what the engine
   function takes in either module at a shared base, X012's or X022's: x033_set_class's messages where X023's shop
   export is loaded, X022's cutscene_start(table) that the import calls X012's battle_deploy()); each call's argument
   registers followed from the entry (reg_kinds; a callee's code read for the registers it leaves alone): the
   function's own frame words Ghidra passes as stack arguments (in_pr, unaff_rN) and its last register arguments that
   hold what the previous call left dropped (the C leaves them as the call did), registers never written since the
   entry passed on as param_N; in_pr, unaff_r8..r14, unaff_gbr, in_r4..r7 the values the function was entered with;
   in_stack_0000NN parameters param_5..; SHC's shift helpers (1ST 0x06020DC0-0x06020E0C: r4 shifted in
   place, r0 kept) as shifts, Ghidra's signed-division idiom around them as a division (also with the helper called
   bare, and Ghidra's extraout_rN after it the register's value from the call's block); extraout_r0 (r0 a call left)
   taken from the nearest call before each use; and when a stack local's address is taken, Ghidra's stack locals
   laid out at their offsets in one buffer (Ghidra splits vectors into scalars). After ghidra2c (finish()), with the
   file's other C known: a function returning what a void function left in r0 declared void, and a call to a file
   function whose declaration takes another number of arguments (or whose void result is used) made through an
   unprototyped pointer. A packet's .c (step 6) that differs from the draft written there replaces the draft (a
   fixer's version).
   OWN functions become ORIG() functions of x1<name>.c (Ghidra's names and ghidra.h types, as ghidra2c writes them).
   PAIR/LIB ones become LIB blocks of decomp/s3/scenes/lib_scnpipe.c, the pipeline's own lib file: named
   sc_<name>_<ADDR>; every in-file address through a LIBSYM (one some lib file declares at it or up to 0x100 below,
   else a new scs_<name>_<ADDR>, declared for each of the function's literals); Ghidra's types with a gh_ prefix
   (ghidra.h's own names would reach every file compiled after it); its blocks sit between a diagnostic push and pop.
   A lib file written later must reuse lib_scnpipe.c's LIBSYM names for the same addresses (the first declared wins).
3. Build: scene.h, ghidra.h and the lib files (those SCENES_LIBS names if set, else all; lib_scnpipe.c with the new
   blocks) copied to STAGE/<FILE>/c with x1<name>.c and the drafts appended, built by scenes.py into STAGE/<FILE>/out:
   the file and, for shared functions, up to --partners other files with a copy. A compile, link or LIBSYM error
   drops the draft it belongs to ("compile: ..."; a slot too small for the overflow jump, 6 bytes, too); built again
   until it builds. Overflows are recorded.
4. Test: emu/scene_test.py FILE --own --only <drafts> --jobs 1 -- --quick (in each built file), then captured calls:
   emu/capture.py --auto from each file's sc<N>_load.state and story states sc<N>_s*_load.state (at most --states,
   --frames frames, --max-calls calls a function; a capture run past 900 s stopped, no captures from that state)
   into Work/runs/capture/scenes_pipe/<FILE>/, and emu/funcdiff.py
   --captures on each folder. Passed: the same in every run; grid runs "apart at the step limit" count against a
   function only when no call of it was captured ("apart"); "grid only" when none was. Capture states that only
   passed functions use are deleted afterwards.
5. Merge (unless --no-merge), under a lock: the passed drafts appended to x1<name>.c (created with a header if
   missing) and lib_scnpipe.c, then scenes.py build of the file (and of every file with a copy of a new block) with
   the default folders and scenes.py links on them; a draft an error or a links problem names is taken back out.
   When a draft that passed the grid alone (no call captured) is merged, the file is then played in lockstep
   (emu/scene_lockstep.py --freeze-rng, every state of its rows): if the logic differs, the grid-only drafts are taken
   out (and, if it still differs, the rest); a file whose lockstep record already differed isn't checked (5 Nov 2026:
   PD X1F3BKUP's new-game cutscene, which never returned in the grid, changed the scene).
6. A packet for the rest: Work/decomp_build/S3/scenes/todo/<FILE>_<ADDR>.md (the failure, the draft, the disassembly,
   the commands) and <FILE>_<ADDR>.c (the draft: fix it there, keeping its ORIG()/LIB() line, then run
   `scene_pipe.py FILE --only ADDR`, with --no-merge to try it only). A merged function's packet is deleted.
7. The summary: to do / drafted / passed (with captures, grid only) / failed (compile, differ, apart, untested) / no
   draft (Ghidra's export has no function there: a packet too) / overflows / merged.

Reruns skip what was merged. --jobs N runs N files at once (one emulator process each).

--disc S1|S2|PD (5 Nov 2026): that disc's scene files as the unified build ports them (tools/decomp/scenes.py --disc),
with the disc's own C in decomp/<d>/scenes: x1<name>.c, and lib_scnpipe_<d>.c for the shared functions (blocks
<d>_<file>_<ADDR>, LIBSYMs <d>s_<file>_<ADDR>, naming the disc's files; S3's library compiles before it). Its folders:
batches, todo and the staging area under Work/decomp_build/<D>/ (scenes/batches, scenes/todo, scenes_pipe), Ghidra's
drafts Work/decomp/full/<D>SC2 and the import's .setup files Work/<D>SC2 (tools/ghidra/scenes_import.py --disc),
states, originals and the image from emu/scene_states.py's disc_setup (the unified image), captures
Work/runs/capture/scenes_pipe_<D>. The batches: `scene_pipe.py --disc D --plan` writes them from scenes.py's analysis
(the functions with no copy in S3 and no C: shared by two or more of the disc's files a LIB line in the batch of the
first, the rest OWN lines).
"""
import os, re, io, sys, json, time, glob, bisect, shutil, struct, hashlib, argparse, datetime, tempfile, contextlib
import subprocess, collections, traceback
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
import scenes, ghidra2c, disasm

WORK = scenes.WORK
SRC = scenes.SRC                                       # decomp/s3/scenes
EMU = os.path.join(ROOT, 'emu')
BATCHES = os.path.join(WORK, 'decomp_build', 'S3', 'scenes', 'batches')
STAGE = os.path.join(WORK, 'decomp_build', 'S3', 'scenes_pipe')
TODO = os.path.join(WORK, 'decomp_build', 'S3', 'scenes', 'todo')
CAPS = os.path.join(WORK, 'runs', 'capture', 'scenes_pipe')
STATES = os.path.join(WORK, 'runs', 'scenes')
GHIDRA = ghidra2c.DRAFTS
CUE = os.path.normpath(os.path.join(ROOT, '..', 'GS-9203_V1.001.cue'))
LIBFILE = 'lib_scnpipe.c'
POP = '#pragma GCC diagnostic pop'
USER_LIBS = os.environ.get('SCENES_LIBS')              # the caller's setting: the lib files every build compiles
DEFAULT_OUT = scenes.OUT                               # "the default settings" of the merge check
DISC = 'S3'                                            # set_disc(): another disc's folders and names
OWN_SRC = SRC                                          # where x1<name>.c and LIBFILE are (decomp/<d>/scenes)
SETUPS = os.path.join(WORK, 'S3SC2')                   # the Ghidra import's .setup files
ORIGS = os.path.join(WORK, 'S3', 'scenes')             # the original scene files
PFX = 'sc'                                             # LIB block names PFX_<file>_<ADDR>, LIBSYMs PFXs_<file>_<ADDR>


def set_disc(disc):
    """another disc's folders, lib file and names (before the first scenes.Scenes())"""
    global DISC, OWN_SRC, SETUPS, ORIGS, PFX, BATCHES, STAGE, TODO, CAPS, STATES, GHIDRA, CUE, LIBFILE, DEFAULT_OUT
    disc = disc.upper()
    if disc == 'S3': return
    if _SC: sys.exit('set_disc() after the analysis was read')
    scenes.set_disc(disc)
    sys.path.insert(0, EMU); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import scene_states
    s = scene_states.disc_setup(disc)
    base = os.path.join(WORK, 'decomp_build', disc)
    DISC, OWN_SRC, PFX, LIBFILE = disc, scenes.disc_src(disc), disc.lower(), f'lib_scnpipe_{disc.lower()}.c'
    BATCHES, TODO = os.path.join(base, 'scenes', 'batches'), os.path.join(base, 'scenes', 'todo')
    STAGE, CAPS = os.path.join(base, 'scenes_pipe'), os.path.join(WORK, 'runs', 'capture', 'scenes_pipe_' + disc)
    STATES, CUE, ORIGS = s['states'], s['cue'], s['originals']
    GHIDRA = ghidra2c.DRAFTS = os.path.join(WORK, 'decomp', 'full', disc + 'SC2')
    SETUPS = ghidra2c.SETUPS = os.path.join(WORK, disc + 'SC2')
    DEFAULT_OUT = scenes.OUT
PY = sys.executable
GH_TYPES = r'\b(undefined[1248]?|byte|word|dword|uint|ushort|ulonglong|longlong|bool|code)\b'
TODAY = datetime.date.today().isoformat()
X1_HEAD = ('/* {file}: the scene\'s own code: Ghidra\'s drafts (tools/decomp/ghidra2c.py) that passed '
           'tools/decomp/scene_pipe.py\'s tests\n * (funcdiff: the grid and captured calls); to be named and read. */\n'
           '#include "scene.h"\n')
LIB_HEAD = '''/* lib_scnpipe.c: functions two or more scene files share (the batches' PAIR and LIB lines), drafted from Ghidra's
 * export by tools/decomp/ghidra2c.py and tested by tools/decomp/scene_pipe.py, which appends them here; to be named
 * and read. Each block is written from the file its batch names (sc_<file>_<address>); the in-file addresses it uses
 * are LIBSYMs (scs_<file>_<address>, or the name a lib file already gives the address). Ghidra's types carry a gh_
 * prefix here (ghidra.h's own names would reach every file compiled after this one). */
#include "scene.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic warning "-Wint-conversion"
#pragma GCC diagnostic warning "-Wincompatible-pointer-types"
typedef unsigned char gh_undefined, gh_undefined1, gh_byte;
typedef unsigned short gh_undefined2, gh_word, gh_ushort;
typedef unsigned int gh_undefined4, gh_dword, gh_uint;
typedef unsigned long long gh_undefined8, gh_ulonglong;
typedef long long gh_longlong;
typedef int gh_bool;
typedef s32 gh_code();
#define GH_CONCAT44(hi, lo) (((unsigned long long)(u32)(hi) << 32) | (u32)(lo))
'''
LIB_TAIL = POP + '   /* scene_pipe.py adds its blocks above this line */\n'


def lib_head():
    """a new LIBFILE's head: S3's, or another disc's (its blocks and LIBSYMs name that disc's files; the gh_ types
    are lib_scnpipe.c's when S3's library compiles before it)"""
    if DISC == 'S3': return LIB_HEAD
    h = LIB_HEAD.replace('lib_scnpipe.c: functions two or more scene files share',
                         f'{LIBFILE}: functions two or more of {DISC}\'s scene files share')
    h = h.replace('(sc_<file>_<address>)', f'({PFX}_<file>_<address>; files are {DISC}\'s)')
    h = h.replace('(scs_<file>_<address>,', f'({PFX}s_<file>_<address>,')
    h = h.replace('typedef unsigned char gh_undefined', '#ifndef GH_CONCAT44\ntypedef unsigned char gh_undefined')
    return h.rstrip('\n') + '\n#endif\n'

_SC = []
_Scenes = scenes.Scenes
def _scenes_once():                                    # one analysis per process (ghidra2c and scenes.py ask often)
    if not _SC: _SC.append(_Scenes())
    return _SC[0]
scenes.Scenes = _scenes_once


# ---- the disassembly's view of a function (4 Nov 2026) --------------------------------------------------------------
# What Ghidra's C leaves open, read off the instructions: the size of every absolute access, how a value read from a
# global is used (sign), the accesses through a pointer read from a global, each call's argument registers.
BW = {'b': 1, 'w': 2, 'l': 4}
CALLS = ('jsr', 'bsr', 'bsrf')
SIGNED_USE = ('cmp/gt', 'cmp/ge', 'cmp/pl', 'cmp/pz', 'shar', 'shad', 'dmuls.l')
UNSIGNED_USE = ('cmp/hi', 'cmp/hs', 'shlr', 'shlr2', 'shlr8', 'shlr16', 'shld', 'dmulu.l')
ONE_REG = ('shll', 'shll2', 'shll8', 'shll16', 'shal', 'shlr', 'shlr2', 'shlr8', 'shlr16', 'shar', 'rotl', 'rotr',
           'rotcl', 'rotcr', 'dt')                     # rN from rN
FROM_SRC = ('neg', 'negc', 'not', 'exts.b', 'exts.w', 'extu.b', 'extu.w', 'swap.b', 'swap.w')   # rN from rM
TWO_REG = ('add', 'addc', 'addv', 'sub', 'subc', 'subv', 'and', 'or', 'xor', 'xtrct', 'shad', 'shld')   # rN from both
MAC = ('mul.l', 'muls.w', 'mulu.w', 'dmuls.l', 'dmulu.l')
STOPS = ('bra', 'braf', 'jmp', 'rts', 'rte')


def shift_helpers():
    import hybrid
    return {v: int(k.rsplit('_', 1)[1]) for k, v in hybrid.LIBGCC.items()}


def mem_operand(op):
    """'@(12,r1)' -> ('d', 'r1', 12); '@r1' ('d', 'r1', 0); '@r1+' ('inc', 'r1', 0); '@-r1' ('dec', 'r1', 0);
    '@(r0,r1)' ('idx', 'r1', 0); anything else (gbr, a literal) None"""
    mo = re.fullmatch(r'@\((\d+),(r\d+)\)', op)
    if mo: return 'd', mo.group(2), int(mo.group(1))
    mo = re.fullmatch(r'@(-?)(r\d+)(\+?)', op)
    if mo: return ('dec' if mo.group(1) else 'inc' if mo.group(3) else 'd'), mo.group(2), 0
    mo = re.fullmatch(r'@\(r0,(r\d+)\)', op)
    if mo: return 'idx', mo.group(1), 0
    return None


EXTS = {'extu.b': 'u8', 'extu.w': 'u16', 'exts.b': 's8', 'exts.w': 's16'}
SAVED = {f'r{n}' for n in range(8, 15)}


class Flow:
    """One pass over a function's instructions in address order, registers followed through literal loads, mov,
    add #imm (a call's delay slot before its r0-r7 are dropped; branches not followed, as the drafts' other rules):
    sizes    {address: bytes} of each absolute access (the first one in address order)
    loaded   the absolute addresses read
    marks    {('g', address) | ('e', global): {'s', 'u', 'z'}}: a value read from a global (or through the pointer a
             global holds) compared or shifted signed ('s') or unsigned ('u'), zero-extended ('z')
    through  {global: [(offset or None for an index, bytes, 'ld'|'st')]}: accesses through the pointer a global holds
             (read from it, or the register just stored into it)
    targets  {pc: address} the calls' targets
    calls    [dict(pc, target, args={reg: value or None}, ext={reg: 'u8'|'u16'|'s8'|'s16'})]: each call's argument
             registers set in its block (from the last call, branch or label on, the delay slot included), with their
             value where it is a constant, and the extension (extu/exts) the last one the register got was"""

    def __init__(self, m, code):
        self.m, self.pcs = m, sorted(code)
        self.sizes, self.loaded, self.through, self.targets = {}, set(), collections.defaultdict(list), {}
        self.marks, self.literals = collections.defaultdict(set), set()
        self.helpers = shift_helpers()
        self._scan()
        self.calls = self._calls()

    def _scan(self):
        m = self.m
        val, org = {}, collections.defaultdict(frozenset)       # reg -> ('A', addr) | ('C', v) | ('P', g, off)
        mac = frozenset()
        pending = None                                          # a call whose delay slot comes next
        def mark(regs, how):
            for r in regs:
                for k in org[r]: self.marks[k].add(how)
        def where(kind, base, disp):
            """('abs', address, exact) | ('ptr', global, offset or None) | None for a memory operand"""
            bv = val.get(base)
            if kind == 'idx':                                   # @(r0,rN): either may be the base
                rv = val.get('r0')
                for p, q in ((bv, rv), (rv, bv)):
                    if p and p[0] == 'A': return ('abs', p[1] + (q[1] if q and q[0] == 'C' else 0), bool(q and q[0] == 'C'))
                    if p and p[0] == 'X': return ('abs', p[1], False)
                    if p and p[0] == 'P': return ('ptr', p[1], p[2] + q[1] if q and q[0] == 'C' else None)
                return None
            if bv and bv[0] in 'AX': return ('abs', bv[1] + disp, bv[0] == 'A')
            if bv and bv[0] == 'P': return ('ptr', bv[1], bv[2] + disp)
            return None
        for pc in self.pcs:
            ins = disasm.decode(m.w(pc), pc)
            mn, ops, s = ins.mn, ins.ops or '', str(ins)
            a, b = split_ops(ops)
            if ins.lit is not None:                             # a literal load
                v = m.l(ins.lit) if ins.litsize == 4 and m.inside(ins.lit) else \
                    (m.w(ins.lit) - (0x10000 if m.w(ins.lit) & 0x8000 else 0)) if m.inside(ins.lit) else None
                val[b] = ('A', v) if ins.litsize == 4 and v is not None else ('C', v) if v is not None else None
                org[b] = frozenset()
                if ins.litsize == 4 and v is not None: self.literals.add(v)
            elif mn == 'mova':
                val['r0'], org['r0'] = ('A', ins.target), frozenset()
            elif mn.startswith('mov.') and mn[4] in BW:
                n = BW[mn[4]]
                if b.startswith('@'):                           # a store
                    op = mem_operand(b)
                    if op:
                        kind, base, disp = op
                        w = where(kind, base, disp) if kind != 'dec' else None
                        if w and w[0] == 'abs':
                            self.sizes.setdefault(w[1], n)
                            if n == 4 and w[2] and kind == 'd' and not (val.get(a) and val[a][0] in 'AX'):
                                val[a] = ('P', w[1], 0)         # the register now holds what the global holds
                        elif w:
                            self.through[w[1]].append((w[2], n, 'st'))
                        if kind == 'dec': val[base] = None
                else:                                           # a load
                    op = mem_operand(a)
                    got, o = None, frozenset()
                    if op:
                        kind, base, disp = op
                        w = where(kind, base, disp)
                        if w and w[0] == 'abs':
                            self.sizes.setdefault(w[1], n); self.loaded.add(w[1])
                            o = frozenset([('g', w[1])])
                            if n == 4 and w[2]: got = ('P', w[1], 0)
                        elif w:
                            self.through[w[1]].append((w[2], n, 'ld'))
                            if w[2] in (0, None): o = frozenset([('e', w[1])])
                        bv = val.get(base)
                        if kind == 'inc' and bv and bv[0] in 'AXP' and base != b:
                            val[base] = bv[:-1] + (bv[-1] + n,)
                    val[b], org[b] = got, o
            elif mn == 'mov':
                if a.startswith('#'): val[b], org[b] = ('C', int(a[1:])), frozenset()
                else: val[b], org[b] = val.get(a), org[a]
            elif mn == 'add' and a.startswith('#'):
                v, k = val.get(b), int(a[1:])
                val[b] = (v[:-1] + (v[-1] + k,)) if v and v[0] in 'ACPX' else None
            elif mn in TWO_REG and b.startswith('r'):
                va, vb = val.get(a), val.get(b)
                if mn == 'add' and va and vb and {va[0], vb[0]} in ({'A', 'C'}, {'P', 'C'}, {'X', 'C'}):
                    p, c = (va, vb) if va[0] != 'C' else (vb, va)
                    val[b] = p[:-1] + (p[-1] + c[1],)
                elif mn == 'add' and bool(va and va[0] in 'AX') != bool(vb and vb[0] in 'AX') and \
                        not (va and va[0] == 'C') and not (vb and vb[0] == 'C'):
                    p = va if va and va[0] in 'AX' else vb      # an address plus an index: an array
                    val[b] = ('X', p[1])
                else:
                    val[b] = None
                if mn in ('shad', 'shld'): mark([b], 's' if mn == 'shad' else 'u')
                org[b] = org[b] | org[a]
            elif mn in ('and', 'or', 'xor') and a.startswith('#'):
                val['r0'] = None
            elif mn in FROM_SRC:
                if mn in ('extu.b', 'extu.w'): mark([a], 'z')
                val[b], org[b] = None, org[a]
            elif mn in ONE_REG:
                if mn in SIGNED_USE: mark([a], 's')
                elif mn in UNSIGNED_USE: mark([a], 'u')
                val[a] = None
            elif mn in ('tst', 'div0s', 'cmp/str'):
                pass
            elif mn.startswith('cmp/'):
                regs = [x for x in (a, b) if re.fullmatch(r'r\d+', x)]
                if mn in SIGNED_USE: mark(regs, 's')
                elif mn in UNSIGNED_USE: mark(regs, 'u')
            elif mn in MAC:
                if mn in SIGNED_USE: mark([a, b], 's')
                elif mn in UNSIGNED_USE: mark([a, b], 'u')
                mac = org[a] | org[b]
            elif mn == 'sts' and a in ('macl', 'mach'):
                val[b], org[b] = None, mac
            elif mn in CALLS:
                if mn == 'bsr': t = ins.target
                else:
                    v = val.get(a.lstrip('@'))
                    t = v[1] if v and v[0] == 'A' and mn == 'jsr' else None
                if t is not None: self.targets[pc] = t
                if t in self.helpers: mark(['r4'], 's')         # SHC's arithmetic shifts: r4 in place
                pending = (pc, t)                               # dropped after the delay slot
                continue
            else:
                dst = re.search(r',(r\d+)$', ops)
                if dst: val[dst.group(1)], org[dst.group(1)] = None, frozenset()
                elif re.fullmatch(r'r\d+', ops) and mn not in ('jsr', 'jmp', 'braf', 'bsrf', 'tas.b'):
                    val[ops], org[ops] = None, frozenset()      # movt rN and the like
            if pending:
                if pending[1] in self.helpers:
                    val['r4'] = None                            # r4 shifted, its origins kept; r0-r3, r5-r7 kept
                else:
                    for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'):
                        val[r], org[r] = None, frozenset()
                pending = None

    def _calls(self):
        """each call's block: back from the call to the previous call's delay slot, an unconditional branch's, or
        a label (kept); then forward through it with constants followed"""
        m, pcs = self.m, self.pcs
        idx = {pc: i for i, pc in enumerate(pcs)}
        dec = [disasm.decode(m.w(pc), pc) for pc in pcs]
        labels = {x.target for x in dec if x.target is not None and x.kind in ('cbr', 'br')}
        # r8-r14 survive calls: the extension each got last, in address order (branches not followed), before each pc
        kept, kept_at = {}, {}
        for x in dec:
            kept_at[x.pc] = dict(kept)
            a, b = split_ops(x.ops or '')
            mo = re.search(r',(r\d+)$', x.ops or '')
            d = mo.group(1) if mo and not (x.mn.startswith('mov.') and b.startswith('@')) else None
            if d in SAVED:
                if x.mn in EXTS: kept[d] = EXTS[x.mn]
                elif x.mn == 'mov' and a in kept: kept[d] = kept[a]
                else: kept.pop(d, None)
        out = []
        for i, ins in enumerate(dec):
            if ins.mn not in CALLS: continue
            end = i + 1 if i + 1 < len(pcs) and pcs[i + 1] == pcs[i] + 2 else i
            start, j = i, i - 1
            while j >= 0 and pcs[start] not in labels:
                if pcs[j] != pcs[j + 1] - 2: break               # a gap: a literal pool between
                p = dec[j]
                if p.mn in CALLS or p.mn in STOPS:              # its delay slot (j + 1) runs before it
                    start = min(j + 2, i); break
                start, j = j, j - 1
            val, args, ext, argext = {}, {}, dict(kept_at.get(pcs[start], {})), {}
            for j in range(start, end + 1):
                x = dec[j]
                if j == i: continue
                a, b = split_ops(x.ops or '')
                dst = None
                if x.lit is not None:
                    dst = b
                    if m.inside(x.lit):
                        v = m.l(x.lit) if x.litsize == 4 else m.w(x.lit) - (0x10000 if m.w(x.lit) & 0x8000 else 0)
                    else: v = None
                    val[b] = v
                elif x.mn == 'mov' and a.startswith('#'): dst = b; val[b] = int(a[1:])
                elif x.mn == 'mov' and re.fullmatch(r'r\d+', a): dst = b; val[b] = val.get(a)
                elif x.mn == 'add' and a.startswith('#'):
                    dst = b; val[b] = None if val.get(b) is None else (val[b] + int(a[1:])) & 0xFFFFFFFF
                elif x.mn == 'mova': dst = 'r0'; val['r0'] = x.target
                else:
                    mo = re.search(r',(r\d+)$', x.ops or '')
                    if mo and not (x.mn.startswith('mov.') and b.startswith('@')): dst = mo.group(1); val[dst] = None
                    elif re.fullmatch(r'r\d+', x.ops or '') and x.mn not in ('jsr', 'jmp', 'braf', 'bsrf'):
                        dst = x.ops; val[dst] = None
                    if x.mn.startswith('mov.') and re.fullmatch(r'@-?r\d+\+?', a) and a.endswith('+'):
                        val[a[1:-1]] = None                     # @rM+ moves rM
                if dst:                                         # extu/exts: the value the callee gets is cut
                    if x.mn in EXTS: ext[dst] = EXTS[x.mn]
                    elif x.mn == 'mov' and re.fullmatch(r'r\d+', a) and a in ext: ext[dst] = ext[a]
                    else: ext.pop(dst, None)
                if dst in ('r4', 'r5', 'r6', 'r7'):
                    if j > 0 and dec[j - 1].mn in ('bt/s', 'bf/s'): args.pop(dst, None); argext.pop(dst, None)
                    else: args[dst] = val.get(dst); argext[dst] = ext.get(dst)
            out.append(dict(pc=pcs[i], target=self.targets.get(pcs[i]), args=args, start=pcs[start],
                            ext={r: e for r, e in argext.items() if e}))
        return out

    def scalar_type(self, at, size):
        """'u8'..'s32' for a global read or written at at with that size"""
        mk = self.marks.get(('g', at), set())
        if size in (1, 2):
            signed = at in self.loaded and 'z' not in mk
        else:
            signed = 's' in mk and 'u' not in mk
        return ('s' if signed else 'u') + str(8 * size)

    def element(self, g):
        """(bytes, signed) of what the pointer in global g points at, by the accesses at offset 0 or indexed, else
        the one size every access through it has; None"""
        acc = self.through.get(g, [])
        first = [n for off, n, k in acc if off in (0, None)]
        if first: n = first[0]
        else:
            ns = {n for off, n, k in acc}
            if len(ns) != 1: return None
            n = ns.pop()
            if any(off % n for off, _, _ in acc): return None
        mk = self.marks.get(('e', g), set())
        loads = any(k == 'ld' and off in (0, None) for off, _, k in acc)
        return n, (n < 4 and loads and 'z' not in mk) or (n == 4 and 's' in mk and 'u' not in mk)


_flow_cache = {}
def flow(m, code):
    k = (id(m), tuple(sorted(code)))
    if k not in _flow_cache:
        if len(_flow_cache) > 64: _flow_cache.clear()
        _flow_cache[k] = Flow(m, code)
    return _flow_cache[k]


NOWRITE = ('cmp/', 'tst', 'div0s', 'jsr', 'jmp', 'braf', 'bsrf', 'tas.b', 'lds', 'ldc', 'mul.l', 'muls.w', 'mulu.w',
           'dmuls.l', 'dmulu.l')


def writes(ins):
    """the registers r0-r15 an instruction writes (its destination, an @rM+ / @-rM operand's rM)"""
    mn, ops = ins.mn, ins.ops or ''
    a, b = split_ops(ops)
    out = set()
    for op in (a, b):
        mo = re.fullmatch(r'@(r\d+)\+|@-(r\d+)', op)
        if mo: out.add(mo.group(1) or mo.group(2))
    if mn == 'mova': out.add('r0')
    elif mn.startswith(NOWRITE) or mn in ('nop', 'clrt', 'sett', 'clrmac', 'rts', 'rte', 'sleep', 'div0u'): pass
    elif mn.endswith('.b') and '@(r0,gbr)' in ops: pass                # and.b/or.b/xor.b/tst.b #imm,@(r0,gbr)
    elif b and re.fullmatch(r'r\d+', b): out.add(b)
    elif not b and re.fullmatch(r'r\d+', a): out.add(a)                # shll rN, dt rN, movt rN ...
    return out


DELAYED = ('br', 'jumpr', 'ret', 'call', 'callr')


ARGREGS = frozenset(('r4', 'r5', 'r6', 'r7'))
_mods, _pres, _alive = {}, {}, {}


def module_at(name, base):
    """a disasm.Module of an engine module's original (Work/S3/<name>.BIN) at base, or None"""
    k = (name, base)
    if k not in _mods:
        d = read_bin(os.path.join(WORK, 'S3', name + '.BIN'))
        _mods[k] = disasm.Module(d, base) if d else None
    return _mods[k]


def preserved(mods_at, t, depth=0):
    """the argument registers (r4-r7) a call to t leaves as they were: no instruction of the function writes them,
    nor of the functions it calls (3 deep), in every module mods_at(t) gives for t (an export slot followed); r4-r7
    minus nothing known -> frozenset() (5 Nov 2026: S3 X1Z_AS 0x0605E3A8 hands its own r7 to x022_actor_set_pos after
    several other X022 calls, which leave r7 alone; PD X1BTLP05's x012_e19 gets the r6/r7 x002_cutscene_begin left)"""
    out = None
    for mm in mods_at(t) if t is not None else []:
        k = (id(mm), t)
        _alive.setdefault(id(mm), mm)                  # (an id stays this module's: a scene file's Module dies
        if k not in _pres:                             # with its Original, and its addresses are every file's)
            _pres[k] = frozenset()                     # (a cycle: nothing kept)
            _pres[k] = _preserved_in(mm, t, mods_at, depth)
        out = _pres[k] if out is None else out & _pres[k]
    return out or frozenset()


def _preserved_in(mm, t, mods_at, depth):
    if not mm.inside(t) or not mm.inside(t + 2): return frozenset()
    w = mm.w(t)
    if w & 0xFF00 == 0xD000 and mm.w(t + 2) == 0x402B:                   # an export slot: mov.l @(d,pc),r0; jmp @r0
        lit = (t & ~3) + 4 + (w & 0xFF) * 4
        return preserved(mods_at, mm.l(lit), depth) if mm.inside(lit) else frozenset()
    code, lits, calls = mm.walk(t)
    if len(code) > 3000: return frozenset()
    kept = set(ARGREGS)
    for pc in code:
        x = disasm.decode(mm.w(pc), pc)
        kept -= writes(x)
        if x.mn in ('jmp', 'braf') and not (x.mn == 'jmp' and x.ops == '@r0' and mm.switch_table(pc)):
            return frozenset()                         # a jump out: not followed
        if not kept: return frozenset()
    fl = Flow(mm, code)
    for pc in code:
        x = disasm.decode(mm.w(pc), pc)
        if x.mn not in CALLS: continue
        tg = fl.targets.get(pc)
        if tg in fl.helpers: kept.discard('r4'); continue
        if tg is None or depth >= 3: return frozenset()
        kept &= preserved(mods_at, tg, depth + 1)
        if not kept: return frozenset()
    return frozenset(kept)


def reg_kinds(m, code, entry, keeps=lambda t: frozenset()):
    """{pc: {reg: frozenset}} for r0-r7 at each call (as the callee gets them: its delay slot run), by where their value
    comes from on every path from the entry: 'E' the function's entry value (never written since), 'C' what a call
    left (written last by a call: r0-r7 are the callee's to change, but for those keeps(target) says it leaves
    alone), 'I' an instruction of the function (5 Nov 2026: Ghidra's import takes r4-r7 for kept across calls, so a
    call's argument it reads from a register no instruction set since the last call is that call's leftover in the
    original, and one never set since the entry the function's own argument passed on). Branches followed (delay
    slots, switch tables); SHC's shift helpers change r4 only."""
    pcs = sorted(code); cs = set(pcs)
    dec = {pc: disasm.decode(m.w(pc), pc) for pc in pcs}
    helpers = shift_helpers()
    targets = flow(m, code).targets
    helper_calls = {pc for pc, t in targets.items() if t in helpers}
    owner = {}                                          # delay slot -> its branch
    for pc, x in dec.items():
        if (x.kind in DELAYED or x.mn in ('bt/s', 'bf/s')) and pc + 2 in cs: owner[pc + 2] = pc
    def succ(pc):
        """(successors, after-call clobber set) of the instruction at pc, a delay slot standing for its branch"""
        br = dec[owner[pc]] if pc in owner else None
        x = dec[pc]
        if br is None:
            if x.kind in DELAYED or x.mn in ('bt/s', 'bf/s'): return [pc + 2], None
            if x.kind == 'cbr': return [pc + 2, x.target], None
            return [pc + 2], None
        b = owner[pc]
        if br.kind == 'br': return [br.target], None
        if br.mn in ('bt/s', 'bf/s'): return [b + 4, br.target], None
        if br.kind in ('call', 'callr'):
            t = targets.get(b)
            if t in helpers: return [b + 4], {'r4'}
            return [b + 4], {f'r{n}' for n in range(8)} - keeps(t)
        if br.mn == 'jmp' and br.ops == '@r0': return [t for t, _ in m.switch_table(b)], None
        return [], None
    regs = [f'r{n}' for n in range(15)]
    state = {entry: {r: frozenset('E') for r in regs}}
    work = [entry]
    at_call = {}
    while work:
        pc = work.pop()
        if pc not in cs: continue
        s = dict(state[pc])
        for r in writes(dec[pc]):
            if r in s: s[r] = frozenset('I')
        nxt, clob = succ(pc)
        if pc in owner and dec[owner[pc]].kind in ('call', 'callr'):
            at_call[owner[pc]] = {r: s[r] for r in regs[:8]}
        if clob:
            for r in clob: s[r] = frozenset('I' if clob == {'r4'} and dec[owner[pc]].pc in helper_calls else 'C')
        for n in nxt:
            if n not in cs: continue
            old = state.get(n)
            new = s if old is None else {r: old[r] | s[r] for r in regs}
            if new != old:
                state[n] = new; work.append(n)
    return at_call


_kinds_cache = {}
def call_kinds(m, code, entry, keeps=lambda t: frozenset()):
    k = (id(m), entry, len(code))
    if k not in _kinds_cache or _kinds_cache[k][0] is not m:
        if len(_kinds_cache) > 64: _kinds_cache.clear()
        _kinds_cache[k] = (m, reg_kinds(m, code, entry, keeps))
    return _kinds_cache[k][1]


def access_sizes(m, code):
    """{address: bytes} of the absolute addresses a function reads or writes (literals followed through mov, add #imm
    and displacements; a store in a call's delay slot counted): the size Ghidra's untyped DAT_ needs"""
    return dict(flow(m, code).sizes)
ghidra2c.access_sizes = access_sizes


def split_ops(ops):
    """an instruction's two operands (the comma outside parentheses)"""
    depth = 0
    for i, ch in enumerate(ops):
        depth += (ch == '(') - (ch == ')')
        if ch == ',' and not depth: return ops[:i], ops[i + 1:]
    return ops, ''


MEM = re.compile(r'@(?:\((\d+|r0),(r\d+)\)|-?(r\d+)\+?)$')
CAST = (r'\((?:unsigned |signed )?(?:int|uint|short|ushort|char|uchar|byte|word|dword|long|ulong|longlong|ulonglong|bool'
        r'|code|undefined\d?|[us](?:8|16|32))\s*\**\s*\)')        # a cast: "(int)*p" is a dereference, "x * p" not


def pointer_elems(m, code):
    """{global: bytes} of what the pointer a global holds points at (Flow.element)"""
    fl = flow(m, code)
    return {g: e[0] for g in fl.through for e in [fl.element(g)] if e}


def pointer_steps(text, g, offsets):
    """the element size Ghidra's pointer arithmetic on g (g + n, not *g + n) implies: n bytes, 2n or 4n, whichever
    the accesses through it in the disassembly (offsets) show; None"""
    votes = collections.Counter()
    for mo in re.finditer(r'(\S?)\s*\b%s\s*[-+]\s*(0x[0-9a-fA-F]+|\d+)\b' % g, text):
        if mo.group(1) == '*': continue                 # *g + n: the value plus n
        n = int(mo.group(2), 0)
        for k in (1, 2, 4):
            if n * k in offsets: votes[k] += 1; break
    return votes.most_common(1)[0][0] if votes else None


def globals_(text, m, code):
    """Ghidra's DAT_ globals as fixed-address memory, before ghidra2c sees them (Flow: the disassembly's accesses).
    A pointer global (dereferenced, not multiplied) as Ghidra types it: its cast in an assignment to the global, else
    the element its pointer arithmetic implies (g + 0xc where the code reads 12 bytes on: a byte pointer), else what
    the code reads at offset 0 or by an index through it (mov.b/mov.w reads signed unless zero-extended), else a
    local's type, else u32. A scalar with its access size, signed where the code reads it so: a mov.b/mov.w read
    not zero-extended after; a 32-bit one compared or shifted signed and never unsigned (4 Nov 2026: a counter
    compared with cmp/pl was read as u32, a halfword angle passed to cos as u16)."""
    fl = flow(m, code)
    # *(T *)(&DAT_x + n): Ghidra adds bytes to the label's own (byte) type and casts (one of T it would index,
    # (&DAT_x)[i]); read as a u32 the label would step 4 bytes (4 Nov 2026: X1MAYA2 0x0605FC98, i * 0x20)
    text = re.sub(r'(\*\s*\(\s*[A-Za-z_][\w ]*\*\s*\)\s*\(\s*)&\s*_?DAT_([0-9a-fA-F]{8})(?=\s*[-+])',
                  lambda mo: f'{mo.group(1)}((u8 *)0x{int(mo.group(2), 16):08X})', text)
    decl = dict((v, t.strip()) for t, v in re.findall(r'^\s*([\w ]+?)\s*\*\s*(\w+);', text, re.M))
    def conv(mo):
        g, v = mo.group(0), int(mo.group(2), 16)
        unary = re.search(r'(?:^|[^\w)\]\s]|%s)\s*\*\s*%s\b' % (CAST, g), text, re.M) or re.search(r'\b%s\s*\[' % g, text)
        if unary:
            c = re.search(r'\b%s\s*=\s*\(\s*([A-Za-z_][\w ]*?)\s*\*\s*\)' % g, text)
            e = fl.element(v)
            k = pointer_steps(text, g, {off for off, _, _ in fl.through.get(v, []) if off is not None})
            if c: t = c.group(1)
            elif k: t = ('s' if e and e[1] and e[0] == k else 'u') + str(8 * k)
            elif e: t = ('s' if e[1] else 'u') + str(8 * e[0])
            else:
                lv = re.search(r'(\w+)\s*=\s*%s\s*;' % g, text)
                t = decl.get(lv.group(1), 'u32') if lv else 'u32'
            return f'(*({t} *volatile *)0x{v:08X})'
        return f'(*(volatile {fl.scalar_type(v, fl.sizes.get(v, 4 if mo.group(1) else 1))} *)0x{v:08X})'
    return re.sub(r'(?<![\w])(_?)DAT_([0-9a-fA-F]{8})\b', conv, text)


def x1name(file): return file[:-4].lower() + '.c'
def stem(file): return file[2:-4].lower()
def read(p): return open(p, encoding='utf-8').read() if p and os.path.exists(p) else None
def write(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w', encoding='utf-8', newline='\n').write(t)


class Log:
    def __init__(self, path):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        self.f = open(path, 'w', encoding='utf-8', newline='\n')
    def __call__(self, *a):
        self.f.write(' '.join(str(x) for x in a).rstrip() + '\n'); self.f.flush()


@contextlib.contextmanager
def scene_env(src, out=None, libs=None, own=None):
    """scenes.py's source folder (another disc: its own folder, scenes.SRCS), build folder, SCENES_LIBS and SCENES_OWN
    for one step (None: unset)"""
    saved = scenes.SRC, scenes.OUT, {k: os.environ.get(k) for k in ('SCENES_LIBS', 'SCENES_OWN')}, scenes.SRCS.get(DISC)
    if DISC == 'S3': scenes.SRC = src
    else: scenes.SRCS[DISC] = src
    if out: scenes.OUT = out
    for k, v in (('SCENES_LIBS', libs), ('SCENES_OWN', own)):
        if v is None: os.environ.pop(k, None)
        else: os.environ[k] = v
    try:
        yield
    finally:
        scenes.SRC, scenes.OUT = saved[0], saved[1]
        if DISC != 'S3':
            if saved[3] is None: scenes.SRCS.pop(DISC, None)
            else: scenes.SRCS[DISC] = saved[3]
        for k, v in saved[2].items():
            if v is None: os.environ.pop(k, None)
            else: os.environ[k] = v


def lib_set():
    """the lib files a build compiles: the caller's SCENES_LIBS, else every lib*.c; lib_scnpipe.c always"""
    only = [x.strip() for x in (USER_LIBS or '').split(',') if x.strip()]
    names = lambda d: sorted(f for f in os.listdir(d) if f.startswith('lib') and f.endswith('.c') and f != LIBFILE
                             and (not only or f in only)) if os.path.isdir(d) else []
    return (names(SRC) if DISC == 'S3' else names(SRC) + names(OWN_SRC)) + [LIBFILE]


def batch_rows():
    """{file: [dict(kind, addr, size, other, batch)]} from every scn_*.txt"""
    rows = collections.defaultdict(list)
    for p in sorted(glob.glob(os.path.join(BATCHES, 'scn_*.txt'))):
        for ln in open(p, encoding='utf-8'):
            q = ln.split()
            if len(q) >= 4 and q[0] in ('OWN', 'PAIR', 'LIB'):
                rows[q[1]].append(dict(kind=q[0], addr=int(q[2], 16), size=int(q[3]), other=q[4] if len(q) > 4 else '',
                                       batch=os.path.basename(p)[:-4]))
    return rows


def engine_names(file):
    """{name: address} of the engine functions Ghidra's import named (its .setup), and the names scene.h defines"""
    known = set(re.findall(r'#define\s+(\w+)', read(os.path.join(SRC, 'scene.h')) or ''))
    engine = {}
    p = os.path.join(SETUPS, file + '.setup')
    for ln in open(p) if os.path.exists(p) else []:
        q = ln.split()
        if len(q) > 2 and q[0] == 'SIG': engine.setdefault(q[2], int(q[1], 16))
    return engine, known


_sigs = {}
def engine_sigs(file):
    """{name: [(address, parameters, 'v'|'i')]} of every SIG line of the file's .setup, and scene.h's names
    ({name: [(address, None, None)]} where the .setup has none)"""
    if file not in _sigs:
        out = collections.defaultdict(list)
        p = os.path.join(SETUPS, file + '.setup')
        for ln in open(p) if os.path.exists(p) else []:
            q = ln.split()
            if len(q) > 4 and q[0] == 'SIG': out[q[2]].append((int(q[1], 16), int(q[3]), q[4]))
        for n, v in re.findall(r'#define\s+(\w+)\s+\(\(s32 \(\*\)\(\)\)(0x[0-9A-Fa-f]+)\)',
                               read(os.path.join(SRC, 'scene.h')) or ''):
            if n not in out: out[n].append((int(v, 16), None, None))
        _sigs[file] = dict(out)
    return _sigs[file]


# ---- Ghidra's C, what its import got wrong (4 Nov 2026) ------------------------------------------------------------
KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'do', 'else', '__attribute__', 'optimize', 'case'}
NO_TABLES = '__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))'
# a switch's grouped cases, or an if chain (x == 0x14 || x == 0x16 || x == 0x23), GCC tests as one bit of a mask
# (1 << (x - 0x14)) call libgcc's variable shift (___ashlsi3_r0), which the hybrid doesn't link: built again with this
# (5 Nov 2026: S1 X1BTL128 0x0605F87C, S2 X1BTL221 0x0605E8D4). Not a global flag: S3's X1BTL326 compiles a bit test
# without the call, and its build would change.
NO_BITS = '__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests")))'


def iter_calls(text, names=None):
    """[(name, start, open paren, close paren, [arguments])] of the calls name(...) in text (balanced parentheses,
    the arguments split at top-level commas); names: only those"""
    out = []
    for mo in re.finditer(r'(?<![\w.&>])([A-Za-z_]\w*)\s*\(', text):
        n = mo.group(1)
        if n in KEYWORDS or names is not None and n not in names: continue
        depth, k, cut = 1, mo.end(), [mo.end()]
        while k < len(text) and depth:
            ch = text[k]
            if ch in '([': depth += 1
            elif ch in ')]': depth -= 1
            elif ch == ',' and depth == 1: cut.append(k + 1)
            k += 1
        if depth: continue
        cut.append(k)
        args = [text[cut[i]:cut[i + 1] - 1].strip() for i in range(len(cut) - 1)]
        out.append((n, mo.start(), mo.end() - 1, k - 1, [] if args == [''] else args))
    return out


def nparams(sig):
    """a signature's parameter count: None for an unprototyped (), 0 for (void)"""
    mo = re.search(r'\(([^()]*)\)\s*$', sig.strip())
    if not mo: return None
    p = mo.group(1).strip()
    return None if p == '' else 0 if p == 'void' else p.count(',') + 1


def int_literal(s):
    """an argument written as an integer constant (Ghidra's 0x.., -0x.., decimals, casts and U/L suffixes) -> int"""
    s = re.sub(r'^\((?:u?int|s32|u32|undefined4|dword)\)\s*', '', s.strip())
    mo = re.fullmatch(r'(-?)(0x[0-9a-fA-F]+|\d+)[uUlL]*', s)
    return (-1 if mo.group(1) else 1) * int(mo.group(2), 0) if mo else None


def hexlit(v):
    return f'-0x{-v:x}' if v < 0 else f'0x{v:x}'


_reads = {}
def args_read_tables():
    """emu/funcdiff.py's ARGS_READ (callees that read fewer than four registers) and the decomp's parameter counts
    (decomp/s3/*.c ORIG definitions, at most 4): what funcdiff compares a call by"""
    if not _reads:
        import ast
        table = {}
        for node in ast.parse(read(os.path.join(EMU, 'funcdiff.py')) or '').body:
            if isinstance(node, ast.Assign) and any(getattr(t, 'id', None) == 'ARGS_READ' for t in node.targets):
                table = ast.literal_eval(node.value)
        dn = {}
        d = os.path.join(ROOT, 'decomp', 's3')
        for fn in sorted(os.listdir(d)) if os.path.isdir(d) else []:
            if not fn.endswith('.c'): continue
            for mo in re.finditer(r'^ORIG\((0x[0-9A-Fa-f]+)\)[^(;{]*(\([^)]*\))', read(os.path.join(d, fn)), re.M):
                x = int(mo.group(1), 16); dn[x] = max(dn.get(x, 0), min(4, nparams(mo.group(2)) or 0))
        _reads.update(t=table, d=dn, mods={})
    return _reads['t'], _reads['d']


OVERLAY_BASES = {0x06078000, 0x06088000, 0x060A0000, 0x0028C000}   # modules there vary from scene to scene


def callee_reads(file, t):
    """how many argument registers funcdiff compares a call to t by in this file's scenes (as funcdiff.nargs: an
    export slot by its code in the module the file's .setup maps there), None when unknown (it compares 4). An
    overlay's slot (0x06078000: X023's shops, X033's classes, ...) is unknown: the module differs per scene."""
    table, dn = args_read_tables()
    eff = lambda x: table[x] if x in table else dn.get(x)
    p = os.path.join(SETUPS, file + '.setup')
    for ln in open(p) if os.path.exists(p) else []:
        q = ln.split()
        if len(q) < 4 or q[0] != 'BLOCK': continue
        base = int(q[3], 16)
        if q[1] not in _reads['mods']:
            _reads['mods'][q[1]] = read_bin(os.path.join(WORK, 'S3', q[1] + '.BIN'))
        d = _reads['mods'][q[1]]
        if not d or not base <= t < base + len(d): continue
        if base in OVERLAY_BASES: return None
        o = t - base
        if o + 12 <= len(d) and d[o:o + 4] == b'\xD0\x01\x40\x2B':
            n = eff(struct.unpack_from('>I', d, o + 8)[0])
            return n if n is not None else eff(t)
        return eff(t)
    return None if any(b <= t < b + 0x10000 for b in OVERLAY_BASES) else eff(t)


def read_bin(p):
    return open(p, 'rb').read() if os.path.exists(p) else b''


SHARED_BASE = 0x06070000                               # X012 (battles) and X022 (cutscenes, fields) both load here
_blocks = {}


def engine_blocks(file):
    """[(module, base)] of the .setup's BLOCK lines (the engine modules the import maps for the file)"""
    if file not in _blocks:
        out = []
        p = os.path.join(SETUPS, file + '.setup')
        for ln in open(p) if os.path.exists(p) else []:
            q = ln.split()
            if len(q) >= 4 and q[0] == 'BLOCK': out.append((q[1], int(q[3], 16)))
        _blocks[file] = out
    return _blocks[file]


def engine_modules(file):
    """the engine modules a file's code may call into: the .setup's blocks, and X022 beside X012 at 0x06070000 (a
    battle file's cutscenes run with X022 there: S1's battle states hold X022; the import names its exports X012's)"""
    ms = list(engine_blocks(file))
    if ('X012', SHARED_BASE) in ms and ('X022', SHARED_BASE) not in ms: ms.append(('X022', SHARED_BASE))
    return ms


def engine_arity(file, t):
    """the parameter count (at most 4) of the engine function a call to t reaches, an export slot followed to its
    code, in each module the file may call there (engine_modules: a battle file's cutscenes call X022's exports, its
    battle X012's, the import names them X012's): the larger of the decomp's C and ARGS_READ; None when unknown or an
    overlay's"""
    table, dn = args_read_tables()
    if any(b <= t < b + 0x10000 for b in OVERLAY_BASES): return None   # the module differs from scene to scene
    mods = engine_modules(file)
    best = None
    for name, base in dict.fromkeys(mods):
        if name not in _reads['mods']: _reads['mods'][name] = read_bin(os.path.join(WORK, 'S3', name + '.BIN'))
        d = _reads['mods'][name]
        if not d or not base <= t < base + len(d): continue
        o, x = t - base, t
        if o + 12 <= len(d) and d[o:o + 4] == b'\xD0\x01\x40\x2B': x = struct.unpack_from('>I', d, o + 8)[0]
        ns = [n for n in (dn.get(x), table.get(x)) if n is not None]
        if ns: best = max([best or 0] + ns)
    if best is None:
        ns = [n for n in (dn.get(t), table.get(t)) if n is not None]
        best = max(ns) if ns else None
    return best


CASTS = r'\(\s*(?:unsigned |signed )?(?:char|short|u8|s8|u16|s16|uchar|ushort|byte|word|undefined[12])\s*\)'


def arg_spans(text, open_at, close_at):
    """[(start, end)] of the top-level arguments between a call's parentheses (iter_calls' positions)"""
    out, depth, s = [], 0, open_at + 1
    for k in range(open_at + 1, close_at):
        ch = text[k]
        if ch in '([': depth += 1
        elif ch in ')]': depth -= 1
        elif ch == ',' and depth == 0: out.append((s, k)); s = k + 1
    if text[s:close_at].strip(): out.append((s, close_at))
    return out


FRAME_WORD = re.compile(r'\(?\s*(?:\(\w+\)\s*)?(?:in_pr|unaff_r(?:8|9|1[0-4])|unaff_pr)\s*\)?')
SIDE_EFFECT = re.compile(r'[A-Za-z_]\w*\s*\(|\+\+|--|[^=!<>]=[^=]')


def call_args(text, fl, sigs, reads=lambda t: None, kinds=None, arity=lambda t: None):
    """arguments Ghidra's import dropped (its SIG line gives the engine function fewer parameters than the scene sets,
    x033_set_class's message ids in r6/r7 where X023's shop export is loaded; a file function Ghidra thinks takes
    none): each call of a name paired with the calls to that address in the disassembly (in order, when there are
    as many and their constant arguments agree; else when every call there sets the same ones) and the registers
    its block sets beyond Ghidra's arguments appended, where all are constants (a register set in a conditional
    branch's delay slot is that branch's). An argument the code cuts right before the call (extu.b, exts.w...) gets
    that cast where the C has none: Ghidra leaves the cut out when the callee's parameter is narrower (5 Nov 2026: S1
    X1ASPI_C 0x0605E964 passed a halfword item id whole to x002_item_data, the code its low byte).
    With kinds (reg_kinds: where each argument register's value comes from at the call, 5 Nov 2026):
    - Ghidra's stack arguments that are the function's own frame words (in_pr, unaff_r8..r14: the saved registers at
      the bottom of its frame, which a callee given more parameters by the import's SIG line than the scene passes
      reads as its 5th and 6th; X012's cost_fill (6) where a battle's cutscene calls X022's wait (1): S1, S2 and PD
      battle files) dropped, and then Ghidra's last register arguments that hold what the previous call left
      (kind 'C': the import takes r4-r7 for kept across calls, so it passes the value they had before it, PD X1BTLP05
      0x0605E21C's x012_e19(0x86, 0x80, param_3, param_4)): the C leaves those registers as the previous call did, as
      the original does (the PD fixers' hand fix);
    - registers beyond Ghidra's arguments the function never wrote since its entry (kind 'E', its own arguments passed
      on: PD X1SEWIN 0x0605E3A0's f_0605E620(param_1), X1BTLP02 0x06060A2C) appended as param_N, up to arity(target)
      (the callee's parameter count: a file function's in Ghidra's own export, an engine function's in the decomp's
      C), the function's signature given the parameters it lacks.
    Constants are appended up to the larger of funcdiff's count (reads) and the engine function's parameters in either
    module at a shared base (arity: 5 Nov 2026, X022's cutscene_start(table), X012's battle_deploy() to the import,
    gets its table in r4; X022's export 71 three arguments where X012's unit_clear_status takes one)."""
    head, brace, body = text.partition('{')
    if not brace: return text
    sites = collections.defaultdict(list)
    for c in fl.calls:
        if c['target'] is not None and c['target'] not in fl.helpers: sites[c['target']].append(c)
    if not sites: return text
    kinds = kinds or {}
    needs_param = 0
    # a call through a raw address, (*(code *)0x2431268)(...) (the port's file-load thunks, cart code, an overlay),
    # by a name of its own here (5 Nov 2026: PD X1EPILOG 0x0605E594's thunk calls, S1 and S2 alike)
    raw = {}
    def rawname(mo):
        n = f'PIPE_CODE_{int(mo.group(1), 16):08X}'
        raw[n] = mo.group(0)[:-1]; return n + '('
    body = re.sub(r'\(\*\(code \*\)0x([0-9a-fA-F]{1,8})\)\s*\(', rawname, body)
    def addrs(n):
        mo = re.fullmatch(r'(?:f_([0-9A-F]{8})|FUN_([0-9a-f]{8})|PIPE_CODE_([0-9A-F]{8}))', n)
        if mo: return {int(mo.group(1) or mo.group(2) or mo.group(3), 16)}
        return {x[0] for x in sigs.get(n, [])}
    def need(s):
        rs = [int(r[1:]) for r in s['args']]
        return max(rs) - 3 if rs else 0
    groups = collections.defaultdict(list)
    for c in iter_calls(body): groups[c[0]].append(c)
    edits = []
    for n, gcs in groups.items():
        ss = sorted((c for t in addrs(n) for c in sites.get(t, [])), key=lambda c: c['pc'])
        if not ss: continue
        def agree(gc, s):
            for k, arg in enumerate(gc[4][:4]):
                v, w = s['args'].get(f'r{4 + k}'), int_literal(arg)
                if v is not None and w is not None and (v - w) & 0xFFFFFFFF: return False
            return True
        pairs = list(zip(gcs, ss)) if len(gcs) == len(ss) and all(agree(g, s) for g, s in zip(gcs, ss)) else None
        exact = pairs is not None                      # casts only where each call has its own site
        if pairs is None:                              # every call there the same: each Ghidra call the same
            ns = {need(s) for s in ss}
            if len(ns) != 1: continue
            k0 = min(len(g[4]) for g in gcs)
            vals = {tuple(s['args'].get(f'r{4 + k}') for k in range(k0, need(ss[0]))) for s in ss}
            if len(vals) != 1: continue
            pairs = [(g, ss[0]) for g in gcs]
        for gc, s in pairs:
            spans = arg_spans(body, gc[2], gc[3])
            for k, (a0, a1) in enumerate(spans[:4] if exact else []):
                e, arg = s.get('ext', {}).get(f'r{4 + k}'), body[a0:a1]
                if e and int_literal(arg) is None and not re.match(CASTS, arg.strip()):
                    lead = len(arg) - len(arg.lstrip()); tail = len(arg.rstrip())
                    edits.append((a0 + lead, 3, f'({e})(')); edits.append((a0 + tail, 2, ')'))
            ks = [kinds.get(x['pc']) for x in ([s] if exact else ss)]
            known = bool(ks) and all(k is not None for k in ks)
            def kind(i):
                v = {k[f'r{4 + i}'] for k in ks}
                return v.pop() if len(v) == 1 else None
            args = [body[a0:a1].strip() for a0, a1 in spans]
            have = len(args)
            if known:                                  # frame words, then the previous call's leftovers, dropped
                cut = have
                if cut > 4 and all(FRAME_WORD.fullmatch(x) for x in args[4:]): cut = 4
                while 0 < cut <= 4 and kind(cut - 1) == frozenset('C') and not SIDE_EFFECT.search(args[cut - 1]):
                    cut -= 1
                if cut < have:
                    edits.append((spans[cut - 1][1] if cut else gc[2] + 1, 1, '\x02'))   # from here to the ')'
                    edits.append((gc[3], 1, '\x03'))
                    have = cut
            if have > 4: continue
            want, ar = need(s), arity(s['target'])
            mine = scenes.BASE <= s['target'] < scenes.AREA_END     # a file function: no cap, as before
            caps = [x for x in (reads(s['target']), None if mine else ar) if x is not None]
            if caps: want = min(want, max(caps))       # constants up to what either module's function takes
            if ar is not None and known: want = max(want, min(4, ar))
            extra = []
            for k in range(have, want):
                v = s['args'].get(f'r{4 + k}')
                if v is not None and not exact and len({x['args'].get(f'r{4 + k}') for x in ss}) != 1: break
                if v is not None: extra.append(hexlit(v)); continue
                if f'r{4 + k}' not in s['args'] and known and kind(k) == frozenset('E'):
                    extra.append(f'param_{k + 1}'); needs_param = max(needs_param, k + 1); continue
                break
            if not extra: continue
            edits.append((gc[3], 0, (', ' if have else '') + ', '.join(extra)))
    # at one place: a cast's ')' (2), a dropped span's end (1), the arguments appended (0), in that order
    for at, rank, add in sorted(edits, key=lambda e: (e[0], -e[1]), reverse=True):
        body = body[:at] + add + body[at:]
    body = re.sub(r'\x02[^\x03]*\x03', '', body, flags=re.S)
    for n, orig in raw.items(): body = re.sub(r'\b%s\(' % n, lambda mo: orig + '(', body)
    if needs_param:
        head = add_params(head, needs_param)
    return head + brace + body


DECL = r'^([ \t]*)((?:const |unsigned |signed )*[A-Za-z_]\w*(?:\s*\*+\s*|\s+))(%s);[ \t]*$'


def entry_values(text):
    """what Ghidra reads from the registers as the function found them, made those values (5 Nov 2026, the PD fixers'
    hand fixes; S1 and S2 battle files the most):
    - in_pr (the return address, a saved register Ghidra passes as a callee's stack word, or reads) its value:
      __builtin_return_address(0);
    - unaff_r8..unaff_r14 (a register the caller leaves, read as a counter or an address: PD X1OPPREM 0x0605E7E8's
      unaff_r14, the sound command's address its caller left) the register at the function's start (an asm copy
      in the declaration; the register is the asm's clobber, so GCC keeps nothing of its own in it there);
    - unaff_gbr (GBR, the system variables' base: PD X1ILLUST 0x0605E06C) __builtin_thread_pointer();
    - in_r4..in_r7 (an argument Ghidra didn't make a parameter) the parameter param_1..param_4."""
    def init(name, expr):
        nonlocal text
        decl = re.compile(DECL % re.escape(name), re.M)
        if not re.search(r'\b%s\b' % re.escape(name), decl.sub('', text, count=1)):
            text = decl.sub('', text, count=1)         # no use left (its calls' frame words were dropped)
            return
        text = decl.sub(lambda mo: f'{mo.group(1)}{mo.group(2)}{mo.group(3)} = '
                        f'({mo.group(2).strip()})({expr});', text, count=1)
    if re.search(r'\bin_pr\b', text): init('in_pr', '__builtin_return_address(0)')
    if re.search(r'\bunaff_gbr\b', text): init('unaff_gbr', '__builtin_thread_pointer()')
    for n in sorted({int(x) for x in re.findall(r'\bunaff_r(8|9|1[0-4])\b', text)}):
        init(f'unaff_r{n}', f'{{ int v; __asm__ volatile ("mov r{n},%0" : "=r"(v) : : "r{n}"); v; }}')
    for n in range(4, 8):                              # declared, no use left
        decl = re.compile(DECL % f'in_r{n}', re.M)
        if decl.search(text) and not re.search(r'\bin_r%d\b' % n, decl.sub('', text, count=1)):
            text = decl.sub('', text, count=1)
    ins = sorted({int(x) for x in re.findall(r'\bin_r([4-7])\b', text)})
    if ins:
        head, brace, body = text.partition('{')
        h2 = add_params(head, max(ins) - 3)
        if h2 != head or all(re.search(r'\bparam_%d\b' % (n - 3), head) for n in ins):
            for n in ins:
                body = re.sub(DECL % f'in_r{n}', '', body, count=1, flags=re.M)
                body = re.sub(r'\bin_r%d\b' % n, f'param_{n - 3}', body)
            text = h2 + brace + body
    return text


def stack_params(text):
    """Ghidra's in_stack_000000NN (a word the caller put on the stack: the 5th parameter at offset 0, the 6th at 4, a
    short at offset 2 of its word) as parameters param_5.. (5 Nov 2026: PD X1BTLP01 0x06061100 passes its 7th on to
    x012_AI; X1BTLP06 0x06060C10 tests a short 5th)"""
    found = {}
    for mo in re.finditer(DECL % r'in_stack_0000([0-9a-f]{4})', text, re.M):
        off, t = int(mo.group(4), 16), mo.group(2).strip()
        size = 1 if re.fullmatch(r'(?:unsigned |signed )?char|u8|s8|byte|undefined1?|bool', t) else \
            2 if re.fullmatch(r'(?:unsigned |signed )?short|u16|s16|ushort|word|undefined2', t) else 4
        if off % 4 != (4 - size) % 4 or size == 4 and off % 4: return text   # not the low end of a word
        found[mo.group(3)] = (off // 4 + 5, t)
    if not found: return text
    head, brace, body = text.partition('{')
    mo = re.search(r'\(([^()]*)\)\s*$', head.rstrip())
    if not mo: return text
    ps = [p.strip() for p in mo.group(1).split(',')] if mo.group(1).strip() not in ('', 'void') else []
    if any(not re.search(r'\bparam_%d$' % (k + 1), p) for k, p in enumerate(ps)): return text
    n = max(k for k, _ in found.values())
    byk = {k: (name, t) for name, (k, t) in found.items()}
    if len(byk) != len(found): return text
    while len(ps) < n:
        k = len(ps) + 1
        ps.append(f'{byk[k][1]} param_{k}' if k in byk else f'int param_{k}')
    for name, (k, t) in found.items():
        body = re.sub(DECL % re.escape(name), '', body, count=1, flags=re.M)
        body = re.sub(r'\b%s\b' % re.escape(name), f'param_{k}', body)
    return head[:mo.start(1)] + ','.join(ps) + head[mo.end(1):] + brace + body


def shift_idiom(text, m, code):
    """SHC's signed division by 2^n with a helper call Ghidra gives no argument (5 Nov 2026: S1 X1BTL102, S2 X12BAL
    0x0605E998): `if (v < 0) { v = v + (2^n - 1); } FUN_06020dfe();`, the helper shifting r4 (v's copy) in place, made
    `v = (s32)v >> n`; and Ghidra's extraout_rK after it, the register the copy came from (helpers keep every register
    but r4), the value before the adjustment (pipe_shK). By the disassembly: the helper's call block moves rK to r4."""
    sh = shift_helpers()
    if not re.search(r'FUN_06020[de][0-9a-f]{2}\s*\(\s*\)\s*;', text): return text
    pcs = sorted(code)
    dec = [disasm.decode(m.w(pc), pc) for pc in pcs]
    jumps = collections.defaultdict(set)               # label -> the indexes of the branches to it
    for j, y in enumerate(dec):
        if y.target is not None and y.kind in ('cbr', 'br'): jumps[y.target].add(j)
    def value(i, reg, depth=0):
        """reg's value as the instruction at index i starts, from its block: ('copy', rJ), ('const', v),
        ('mem', bytes, address), else None"""
        pending = set(jumps.get(pcs[i], ()))           # branches into the stretch: each must come after the write
        for j in range(i - 1, max(-1, i - 24), -1):
            if pcs[j + 1] - pcs[j] != 2: return None   # a literal pool between
            y = dec[j]
            if y.mn in CALLS or y.kind in ('br', 'ret', 'jumpr'): return None   # (a delay slot: the call after it)
            if j > 0 and (dec[j - 1].mn in CALLS or dec[j - 1].kind in ('br', 'ret', 'jumpr')): return None
            if reg in writes(y):
                if any(s < j or s >= i for s in pending): return None   # a path around the write
                return ins_value(j, reg, depth)
            pending |= jumps.get(pcs[j], set())
        return None
    def ins_value(j, reg, depth=0, at=None):
        """what the instruction at index j writes to reg (its operands as at index at, default j)"""
        y = dec[j]
        a, b = split_ops(y.ops or '')
        if y.lit is not None and m.inside(y.lit):
            v = m.l(y.lit) if y.litsize == 4 else m.w(y.lit) - (0x10000 if m.w(y.lit) & 0x8000 else 0)
            return ('const', v & 0xFFFFFFFF)
        if y.mn == 'mov' and a.startswith('#'): return ('const', int(a[1:]) & 0xFFFFFFFF)
        if y.mn == 'mov' and re.fullmatch(r'r\d+', a): return ('copy', a)
        mo = re.fullmatch(r'@(r\d+)', a)
        if y.mn in ('mov.b', 'mov.w', 'mov.l') and mo and depth < 2:
            base = value(j if at is None else at, mo.group(1), depth + 1)
            if base and base[0] == 'const': return ('mem', BW[y.mn[4]], base[1])
        return None
    fl = flow(m, code)
    srcs = [i for i, x in enumerate(dec) if x.mn in CALLS and fl.targets.get(pcs[i]) in sh and i + 1 < len(dec)]
    def one(mo):
        ind, v, mask, fn = mo.group(1), mo.group(2), int(mo.group(3), 0), int(mo.group(4), 16)
        n = sh.get(fn)
        if n is None or mask != (1 << n) - 1: return mo.group(0)
        out = f'{ind}if ({v} < 0) {{\n{ind}  {v} = {v} + {mo.group(3)};\n{ind}}}\n{ind}{v} = (s32)({v}) >> {n};'
        return out
    new, cnt = re.subn(r'^([ \t]*)if \((\w+) < 0\) \{\n[ \t]*\2 = \2 \+ (0x[0-9a-fA-F]+|\d+);\n[ \t]*\}\n[ \t]*'
                       r'FUN_([0-9a-fA-F]{8})\s*\(\s*\)\s*;', one, text, flags=re.M)
    if not cnt or new == text: return text
    # Ghidra's extraout_rK after the helper calls (the k-th name of a register, in the order of first use, after the
    # k-th call): the register as the call's block left it (helpers keep it), when every helper call is a bare one
    # of a converted idiom: the value before the adjustment (the block copied rK to r4: X12BAL), a constant, or a
    # global the block read (PD X1BTLP01 0x0605ECE0's *(int *)0x06061F20)
    names = collections.defaultdict(list)
    body = new.partition('{')[2]
    for mo in re.finditer(r'\bextraout_(r[1235-7])(?:_\d+)?\b', body):
        if not re.match(r'[ \t]*[A-Za-z_][\w ]*\s\**\s*%s;' % re.escape(mo.group(0)),
                        body[body.rfind('\n', 0, mo.start()) + 1:]) and mo.group(0) not in names[mo.group(1)]:
            names[mo.group(1)].append(mo.group(0))
    if not names or len(srcs) != cnt or len(re.findall(r'FUN_06020[de][0-9a-f]{2}\s*\(\s*\)\s*;', text)) != cnt:
        return new
    def r4_source(i):
        for j in range(i + 1, max(-1, i - 10), -1):     # the delay slot, then back: mov rK,r4
            y = dec[j]
            if y.mn == 'mov' and split_ops(y.ops)[1] == 'r4' and re.fullmatch(r'r\d+', split_ops(y.ops)[0]):
                return split_ops(y.ops)[0], j
            if j < i and (y.mn in CALLS or y.kind in ('br', 'ret', 'jumpr')): return None, None
        return None, None
    subst, pre = {}, {}                                # name -> C; idiom k -> the variable keeping its value
    for r, ns in names.items():
        if len(ns) != len(srcs): continue
        for k, (name, i) in enumerate(zip(ns, srcs)):
            src, j = r4_source(i)
            if src == r and not any(r in writes(dec[q]) for q in range(j + 1, i + 2)):
                pre[k] = f'pipe_sh{k}'; subst[name] = pre[k]; continue
            v = ins_value(i + 1, r, at=i) if r in writes(dec[i + 1]) else value(i, r)   # the delay slot first
            if v and v[0] == 'const': subst[name] = hexlit(v[1] - (1 << 32) if v[1] & 0x80000000 else v[1])
            elif v and v[0] == 'mem': subst[name] = f'(*(volatile s{8 * v[1]} *)0x{v[2]:08X})'
    if not subst: return new
    k = [-1]
    def keep(mo):
        k[0] += 1
        if k[0] not in pre: return mo.group(0)
        return f'{mo.group(1)}{pre[k[0]]} = {mo.group(2)};\n{mo.group(0)}'
    new = re.sub(r'^([ \t]*)if \((\w+) < 0\) \{\n[ \t]*\2 = \2 \+ (?:0x[0-9a-fA-F]+|\d+);\n[ \t]*\}\n[ \t]*\2 = '
                 r'\(s32\)\(\2\) >> \d+;', keep, new, flags=re.M)
    for name, e in subst.items():
        new = re.sub(DECL % re.escape(name), '', new, count=1, flags=re.M)
        new = re.sub(r'\b%s\b' % re.escape(name), e, new)
    if pre:
        h, b, rest = new.partition('{')
        new = h + b + '\n' + ''.join(f'  int {v};\n' for v in pre.values()) + rest.lstrip('\n')
    return new


def add_params(head, n):
    """a signature with parameters param_1..param_n at least (int for the ones added)"""
    mo = re.search(r'\(([^()]*)\)\s*$', head.rstrip())
    if not mo: return head
    ps = [p.strip() for p in mo.group(1).split(',')] if mo.group(1).strip() not in ('', 'void') else []
    have = {int(x) for p in ps for x in re.findall(r'\bparam_(\d+)\b', p)}
    if len(ps) != len(have) or (have and max(have) != len(ps)): return head   # not Ghidra's param_1.. list
    ps += [f'int param_{k}' for k in range(len(ps) + 1, n + 1)]
    end = mo.end(1)
    return head[:mo.start(1)] + ','.join(ps) + head[end:]


def data_symbols(text, sigs, fl):
    """_<name> where name is an engine function's: Ghidra's label read as data (0x060545E4, X008's export slot in its
    SIG list, holds the level-up result block's pointer in the church scenes: _x008_field_levelup[4]) -> _DAT_ at the
    address the function loads"""
    def one(mo):
        n = mo.group(1)
        if n not in sigs: return mo.group(0)
        cand = [x[0] for x in sigs[n] if x[0] in fl.literals] or [sigs[n][0][0]]
        return f'_DAT_{cand[0]:08x}'
    return re.sub(r'(?<![\w&])_([A-Za-z][A-Za-z0-9]*_\w+)\b(?!\s*\()', one, text)


MACRO_RE = r'(SUB|ZEXT|SEXT)([1248])([1248])|(CONCAT)([123])([123])'


def ghidra_macros(text):
    """Ghidra's SUBnm / ZEXTnm / SEXTnm (n bytes in, m out) as casts: SUB14(cond, 0), a movt, is the comparison's
    value (0 or 1); CONCATnm(hi, lo) up to 4 bytes (n bytes of hi above m of lo; 5 Nov 2026: S1 CONCAT22) as shifts"""
    mask = lambda v, n: f'(u32)(u8)({v})' if n == 1 else f'(u32)(u16)({v})' if n == 2 else \
        f'((u32)({v}) & 0xFFFFFF)' if n == 3 else f'(u32)({v})'
    for _ in range(4):
        calls = [c for c in iter_calls(text) if re.fullmatch(MACRO_RE, c[0])
                 and not (c[0].startswith('CONCAT') and int(c[0][6]) + int(c[0][7]) > 4)]
        if not calls: break
        for n, st, op, cl, args in sorted(calls, key=lambda c: -c[1]):
            if any(x[1] < st < x[3] for x in calls if x[1] != st): continue      # the inner ones first
            if n.startswith('CONCAT'):
                if len(args) != 2: continue
                i, j = int(n[6]), int(n[7])
                text = text[:st] + f'((u32)({mask(args[0], i)} << {8 * j}) | {mask(args[1], j)})' + text[cl + 1:]
                continue
            mo = re.fullmatch(r'(SUB|ZEXT|SEXT)([1248])([1248])', n)
            kind, i, o = mo.group(1), int(mo.group(2)), int(mo.group(3))
            x = args[0] if args else '0'
            if kind == 'SUB':
                k = int_literal(args[1]) if len(args) > 1 else 0
                if k is None: continue
                src = f'(u32)({x})' if i <= 4 else f'(unsigned long long)({x})'
                r = f'((s32)({x}))' if i < o and not k else f'((u{8 * o})({src} >> {8 * k}))' if k else \
                    f'((u{8 * o})({x}))'
            elif kind == 'ZEXT': r = f'((u{8 * o})(u{8 * i})({x}))'
            else: r = f'((s{8 * o})(s{8 * i})({x}))'
            text = text[:st] + r + text[cl + 1:]
    return text


def switch_data(text):
    """a switch: Ghidra's jump-table arithmetic (switchD_x::switchdataD_y, not C) dropped. (A switch GCC makes a
    table of in .rodata, outside the ORIG slots, is built again with NO_TABLES as x008.c has it: process())"""
    if '::switchdataD_' in text:
        lines, out, skip = text.split('\n'), [], False
        for ln in lines:
            if '::switchdataD_' in ln or skip:
                skip = not ln.rstrip().endswith(';'); continue
            out.append(ln)
        text = '\n'.join(out)
    return text


def pieces(text):
    """Ghidra's piece of an array local, buf._4_4_ (bytes 4-7 of the buffer as one value), as a read at that offset"""
    arrays = set(re.findall(r'^\s*[A-Za-z_][\w \*]*?\b(\w+)\s*\[\s*\w+\s*\]\s*;', text, re.M))
    T = {1: 'u8', 2: 'u16', 4: 'u32', 8: 'unsigned long long'}
    def one(mo):
        if mo.group(1) not in arrays or int(mo.group(3)) not in T: return mo.group(0)
        return f'(*({T[int(mo.group(3))]} *)((u8 *){mo.group(1)} + {int(mo.group(2))}))'
    return re.sub(r'\b(\w+)\._(\d+)_(\d+)_\b', one, text)


def shift_statements(text):
    """SHC's shift helpers (1ST 0x06020DC0-0x06020E0C) shift r4 in place and leave r0 alone; Ghidra's import takes
    them for calls returning r0 that keep r4, so after `w = FUN_06020dfe(v)` its v is the shifted value and its w
    what r0 held. In C: the signed division idiom `if (v < 0) v = v + 0x7f; w = FUN_06020dfe(v);` (r0 still the
    value before the adjustment) as `w = v; v = v / 0x80;`; `FUN_06020dfa(v);` as `v = v >> 9;`; `w = FUN_(v);` as
    v and w both the shifted value (the old reading, w alone). A helper called with no argument or with its result
    in another register (extraout_r2) stays as it was (4 Nov 2026: X1HNEND2, X1DESUTO's rand % 0x80)."""
    sh = shift_helpers()
    def idiom(mo):
        v = int(mo.group(5), 16)
        n = sh.get(v)
        if n is None or int(mo.group(3), 0) != (1 << n) - 1: return mo.group(0)
        ind, x, w = mo.group(1), mo.group(2), mo.group(4)
        return f'{ind}{w} = {x};\n{ind}{x} = (s32)({x}) / 0x{1 << n:x};'
    text = re.sub(r'^([ \t]*)if \((\w+) < 0\) \{\n[ \t]*\2 = \2 \+ (0x[0-9a-fA-F]+|\d+);\n[ \t]*\}\n[ \t]*(\w+) = '
                  r'FUN_([0-9a-fA-F]{8})\(\2\);', idiom, text, flags=re.M)
    def stmt(mo):
        v = int(mo.group(3), 16)
        if v not in sh: return mo.group(0)
        ind, w, x = mo.group(1), mo.group(2), mo.group(4)
        return f'{ind}{x} = (s32)({x}) >> {sh[v]};' + (f'\n{ind}{w} = {x};' if w else '')
    return re.sub(r'^([ \t]*)(?:(\w+) = )?FUN_([0-9a-fA-F]{8})\s*\(\s*([A-Za-z_]\w*)\s*\)\s*;', stmt, text, flags=re.M)


# ---- drafts -----------------------------------------------------------------------------------------------------
class Original:
    """one scene file: its functions (scenes.py's finder), literal sizes, Ghidra's draft files"""

    def __init__(self, file):
        sc = scenes.Scenes()
        self.file, self.funcs = file, sc.funcs[file]
        self.m = disasm.Module(sc.data[file], scenes.BASE)
        self.ranges = sorted((s, f['end']) for s, f in self.funcs.items())
        self.starts = [s for s, _ in self.ranges]
        self.lits = {}                                 # PC-relative literal address -> size, over every function
        for f in self.funcs.values():
            for pc in f['code']:
                ins = disasm.decode(self.m.w(pc), pc)
                if ins.lit is not None: self.lits.setdefault(ins.lit, ins.litsize)
        self.ghidra = collections.defaultdict(dict)    # address -> {'f' / 'FUN': path}
        folder = os.path.join(GHIDRA, file)
        for n in os.listdir(folder) if os.path.isdir(folder) else []:
            mo = re.match(r'([0-9A-F]{8})_(f|FUN)_[0-9A-Fa-f]{8}\.c$', n)
            if mo: self.ghidra[int(mo.group(1), 16)][mo.group(2)] = os.path.join(folder, n)

    def in_code(self, v):
        """v inside a function's code or literal pool (which a hybrid may overwrite)"""
        i = bisect.bisect_right(self.starts, v) - 1
        return i >= 0 and v < self.ranges[i][1]

    def end(self, a): return self.funcs[a]['end']

    def draft(self, a):
        """(Ghidra's address, which, path) of the draft for the function at a, or None"""
        push = self.m.w(a) in scenes.PROLOGUES
        for g, k in ((a, 'f'), (a + 2, 'f'), (a, 'FUN'), (a + 2, 'FUN')):
            if g != a and not push: continue
            p = self.ghidra.get(g, {}).get(k)
            if p: return g, k + ('+2' if g != a else ''), p
        return None

    def prepare(self, a, g, text):
        """Ghidra's text made ready for ghidra2c: named f_<a>, the scene area's FUN_ names f_, PTR_ words and DAT_ reads
        inside code folded to their values (the hybrid overwrites literal pools), Ghidra's string labels addresses;
        engine labels read as data (_name) globals; the globals typed from the disassembly (globals_); Ghidra's SUB/
        ZEXT/SEXT macros as casts; a switch without tables; arguments the import dropped (call_args); SHC's shift
        helpers as shifts; extraout_r0; the stack frame"""
        text = re.sub(r'\b(?:f|FUN)_%08x\b' % g, f'f_{a:08X}', text, flags=re.I)
        def fun(mo):
            v = int(mo.group(1), 16)
            return f'f_{v:08X}' if scenes.BASE <= v < scenes.AREA_END else mo.group(0)
        text = re.sub(r'\bFUN_([0-9a-fA-F]{8})\b', fun, text)
        text = re.sub(r'\bf_([0-9a-fA-F]{8})\b', lambda mo: f'f_{int(mo.group(1), 16):08X}', text)
        # Ghidra's names for globals outside the import's blocks (a scene's variables past its file's end): iRam,
        # uRam, pcRam... <address>, as its DAT_ globals (5 Nov 2026: S1 X1BTL1xx iRam060653e0)
        text = re.sub(r'\b[a-z]{1,4}Ram([0-9a-f]{8})\b', r'DAT_\1', text)
        def ptr(mo):
            v = int(mo.group(1), 16)
            if self.m.inside(v) and self.in_code(v) and v + 4 <= self.m.end: return f'((u32)0x{self.m.l(v):08X})'
            return f'(*(u8 *volatile *)0x{v:08X})'
        text = re.sub(r'\bPTR_\w*?_([0-9a-fA-F]{8})\b', ptr, text)
        code = self.funcs[a]['code']
        fl, sigs = flow(self.m, code), engine_sigs(self.file)
        text = data_symbols(text, sigs, fl)
        assigned = set(re.findall(r'\b(_?DAT_[0-9a-fA-F]{8})\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)', text))
        def dat(mo):
            v = int(mo.group(2), 16)
            if mo.group(1) + 'DAT_' + mo.group(2) in assigned or not (self.m.inside(v) and self.in_code(v)): return mo.group(0)
            n = self.lits.get(v)
            if n == 4: return f'((s32)0x{self.m.l(v):08X})'
            if n == 2: return f'((s16)0x{self.m.w(v):04X})'
            return mo.group(0)
        text = re.sub(r'(?<![&\w])(_?)DAT_([0-9a-fA-F]{8})\b', dat, text)
        text = globals_(text, self.m, code)
        text = re.sub(r'\bs_\w*?_([0-9a-f]{8})\b', lambda mo: f'((char *)0x{int(mo.group(1), 16):08X})', text)
        text = call_args(switch_data(ghidra_macros(text)), fl, sigs, lambda t: callee_reads(self.file, t),
                         call_kinds(self.m, code, a, self.keeps), self.arity)
        text = stack_params(entry_values(text))
        return stack_frame(extraout(fold_shifts(shift_statements(shift_idiom(pieces(text), self.m, code)))),
                           frame_size(self.m, a))

    def mods_at(self, t):
        """the modules whose code a call to t runs: the file itself, else the engine modules the .setup maps there
        (engine_modules; none for an overlay, which differs from scene to scene)"""
        if self.m.inside(t): return [self.m]
        if any(b <= t < b + 0x10000 for b in OVERLAY_BASES): return []
        out = []
        ms = engine_modules(self.file)
        for n, b in ms:
            mm = module_at(n, b)
            if mm and mm.inside(t): out.append(mm)
        return out

    def keeps(self, t):
        """the argument registers a call to t leaves alone (preserved)"""
        return preserved(self.mods_at, t)

    def arity(self, t):
        """the parameter count of the function a call to t reaches: one of the file's by Ghidra's own export of it,
        an engine function's by the decomp's C (engine_arity); None when unknown"""
        if t in self.funcs:
            d = self.draft(t)
            return nparams((read(d[2]) or '').split('{')[0]) if d else None
        return engine_arity(self.file, t)


def extraout(text):
    """Ghidra's extraout_r0 (r0 a call left) taken from the nearest call statement before each use, and renamed so
    that ghidra2c's own rule (the first call of the body) leaves it alone"""
    if 'extraout_r0' not in text: return text
    lines = text.split('\n')
    for u, ln in enumerate(lines):
        if not re.search(r'\bextraout_r0\b', ln) or re.match(r'\s*(?!return\b)\w[\w \*]*\bextraout_r0;\s*$', ln):
            continue
        for j in range(u - 1, -1, -1):
            if re.search(r'\bextraout_r0\s*=', lines[j]): break
            mo = re.match(r'^(\s*)(\w+)\s*\((.*)\);\s*$', lines[j])
            if mo and mo.group(2) not in ('if', 'while', 'for', 'switch', 'return', 'do'):
                lines[j] = f'{mo.group(1)}extraout_r0 = ((s32 (*)()){mo.group(2)})({mo.group(3)});'; break
    return re.sub(r'\bextraout_r0\b', 'pipe_r0', '\n'.join(lines))


STACK_DECL = re.compile(r'^\s*([A-Za-z_][\w \*]*?)\s*\b((?:local|[a-z]+Stack)_([0-9a-f]+))\s*(?:\[\s*(\w+)\s*\])?;\s*$')


def frame_size(m, a):
    """the bytes the original's prologue takes for locals: after the register saves (mov.l Rn,@-r15; sts.l pr,@-r15),
    add #-N,r15, or a pool constant -N added to r15 (mov.w/mov.l @(d,pc),Rm; add Rm,r15); None without one"""
    regs, pc = {}, a
    for _ in range(16):
        try:
            w = m.w(pc)
        except Exception:
            return None
        if w & 0xFF0F == 0x2F06 or w == 0x4F22: pc += 2; continue
        if w >> 8 == 0x7F and w & 0x80: return 0x100 - (w & 0xFF)
        if w >> 12 == 0x9:                                   # mov.w @(disp,pc),Rn
            v = m.w(pc + 4 + (w & 0xFF) * 2); regs[w >> 8 & 15] = v - 0x10000 if v & 0x8000 else v; pc += 2; continue
        if w >> 12 == 0xD:                                   # mov.l @(disp,pc),Rn
            v = m.l(((pc + 4) & ~3) + (w & 0xFF) * 4); regs[w >> 8 & 15] = v - (1 << 32) if v >> 31 else v
            pc += 2; continue
        if w & 0xFF0F == 0x3F0C and (w >> 4 & 15) in regs and regs[w >> 4 & 15] < 0:   # add Rm,r15
            return -regs[w >> 4 & 15]
        return None
    return None


def stack_frame(text, frame=None):
    """when a stack local's address is taken (a vector, an array handed to a call), every stack local Ghidra named by
    its offset (local_40, iStack_3c, adStack_34[3]) laid out in one buffer at those offsets: Ghidra splits a vector
    into scalars, which GCC needn't keep side by side. Ghidra's other names for this frame go there too (4 Nov 2026):
    &stack0xffffffa0 (an address 0x60 below the entry stack pointer, undeclared) and in_stack_ffffffcc (a word there
    the function reads without writing: what a callee left)"""
    def neg(x): return (1 << 32) - int(x, 16)
    if not re.search(r'&\s*(?:local|[a-z]+Stack)_[0-9a-f]+\b|&\s*stack0xf[0-9a-f]{7}\b', text) and not re.search(
            r'^\s*[A-Za-z_][\w \*]*?\b(?:local|[a-z]+Stack)_[0-9a-f]+\s*\[', text, re.M):
        return text
    lines = text.split('\n')
    decls = {}
    for i, ln in enumerate(lines):
        mo = STACK_DECL.match(ln)
        if mo and '(' not in mo.group(1) and mo.group(1).strip() not in ('return', 'goto'):
            decls[mo.group(2)] = (mo.group(1).strip(), int(mo.group(3), 16), mo.group(4), i)
        mo = re.match(r'^\s*([A-Za-z_][\w \*]*?)\s*\b(in_stack_(f[0-9a-f]{7}))\s*;\s*$', ln)
        if mo: decls[mo.group(2)] = (mo.group(1).strip(), neg(mo.group(3)), None, i)
    for x in sorted(set(re.findall(r'\bstack0x(f[0-9a-f]{7})\b', text))):
        decls[f'stack0x{x}'] = ('u8', neg(x), None, None)       # undeclared: &stack0x.. is the address
    if not decls: return text
    top = (max(off for _, off, _, _ in decls.values()) + 3) & ~3
    for name, (t, off, n, i) in decls.items():
        if i is not None: lines[i] = None
    k = next((i for i, ln in enumerate(lines) if ln is not None and ln.strip() == '{'), None)
    if k is None: return text
    # the buffer as big as the original's locals (its prologue's add #-N,r15) when that holds every local Ghidra named:
    # a bigger frame moves every stack-relative write a callee makes (6 Nov 2026: the S1 and S2 fixers cut it by hand
    # in X1BTL128, X1TANIDA's four drafts, ...); else Ghidra's deepest offset and two words more, as before
    need = (top - min(off for _, off, _, _ in decls.values())) // 4 + 1
    words = frame // 4 if frame and frame // 4 >= need else top // 4 + 2
    lines.insert(k + 1, f'  u32 pipe_frame[{words}];   /* the stack locals at Ghidra\'s offsets */')
    body = '\n'.join(ln for ln in lines if ln is not None)
    for name, (t, off, n, i) in sorted(decls.items(), key=lambda kv: -len(kv[0])):
        at = f'(u8 *)pipe_frame + 0x{top - off:X}'
        body = re.sub(r'\b%s\b' % name, f'(({t} *)({at}))' if n else f'(*({t} *)({at}))', body)
    return body


def fold_shifts(text):
    """SHC's arithmetic-shift helpers (1ST 0x06020DC0-0x06020E0C: r4 shifted in place, the result in r4, not r0)
    called with one argument, FUN_06020dfe(x), as the shift itself: ((s32)(x) >> 7) (hybrid.LIBGCC's table)"""
    import hybrid
    shifts = {v: int(k.rsplit('_', 1)[1]) for k, v in hybrid.LIBGCC.items()}
    pat = re.compile(r'\bFUN_([0-9a-fA-F]{8})\s*\(')
    for _ in range(4):                                 # nested ones from the inside out
        out, pos, changed = [], 0, False
        for mo in pat.finditer(text):
            if mo.start() < pos or int(mo.group(1), 16) not in shifts: continue
            depth, k = 1, mo.end()
            while k < len(text) and depth:
                depth += (text[k] == '(') - (text[k] == ')'); k += 1
            arg = text[mo.end():k - 1]
            if not arg.strip() or pat.search(arg) or re.sub(r'\([^()]*\)', '', arg).count(','): continue
            out.append(text[pos:mo.start()] + f'((s32)({arg.strip()}) >> {shifts[int(mo.group(1), 16)]})')
            pos, changed = k, True
        text = ''.join(out) + text[pos:]
        if not changed: break
    return text


def split_def(lines):
    """the lines from an ORIG()/LIB() marker on (the marker removed) -> dict(sig, body): comments before the
    definition dropped, the signature joined on one line, the body from '{' to its last line '}'"""
    sig, k, cmt = [], 0, False
    while k < len(lines):
        ln, s = lines[k], lines[k].strip()
        if cmt: cmt = '*/' not in s; k += 1; continue
        if s.startswith('/*'): cmt = '*/' not in s; k += 1; continue
        if not s or s.startswith('//'): k += 1; continue
        if '{' in ln:
            j = ln.index('{')
            if ln[:j].strip(): sig.append(ln[:j].strip())
            body = [ln[j:]] + lines[k + 1:]
            break
        sig.append(s); k += 1
    else:
        return None
    while body and not body[-1].strip(): body.pop()
    if not sig or not body or body[-1].strip() != '}': return None
    body[-1] = '}'
    return dict(sig=' '.join(sig), body=body)


MARK = re.compile(r'^\s*(?:ORIG\(\s*(0x[0-9A-Fa-f]+)\s*\)|LIB\(\s*\w+\s*,\s*(0x[0-9A-Fa-f]+)\s*\))\s?(.*)$')


def chunks_of(text):
    """{addr: dict(pre, sig, body)} of the ORIG()/LIB() functions in a text (ghidra2c's output, a packet's .c)"""
    lines = text.split('\n')
    at = [i for i, ln in enumerate(lines) if MARK.match(ln)]
    out = {}
    for n, i in enumerate(at):
        mo = MARK.match(lines[i])
        end = at[n + 1] if n + 1 < len(at) else len(lines)
        d = split_def([mo.group(3)] + lines[i + 1:end])
        if d:
            d['pre'] = [] if n else [l for l in lines[:i] if l.strip() and not l.lstrip().startswith(('/*', '*', '//'))]
            out[int(mo.group(1) or mo.group(2), 16)] = d
    return out


def chunk_text(a, c, lib_file=None):
    """a draft as a packet's .c holds it (ghidra2c's form: f_ names, in-file addresses as numbers)"""
    mark = f'LIB({lib_file[:-4]}, 0x{a:08X})' if lib_file else f'ORIG(0x{a:08X})'
    return '\n'.join(c['pre'] + [f'{mark} {c["sig"]}'] + c['body']) + '\n'


PACKET_MARK = '/* scene_pipe.py draft {} (the pipeline takes this file instead of Ghidra\'s draft once it differs) */'


def packet_override(file, a):
    """the fixer's version of a function from its packet's .c: the text, or None (no file, or the draft unchanged)"""
    t = read(os.path.join(TODO, f'{file[:-4]}_{a:08X}.c'))
    if t is None: return None
    first, _, rest = t.partition('\n')
    mo = re.match(r'/\* scene_pipe\.py draft ([0-9a-f]{12}) ', first)
    if mo and hashlib.md5(rest.encode()).hexdigest()[:12] == mo.group(1): return None
    return rest if mo else t


def drafts(orig, todo, shared, log):
    """{addr: chunk} of the to-do functions (a packet's fixed version, else Ghidra's through ghidra2c), {addr: source}"""
    file = orig.file
    out, src = {}, {}
    over = {}
    for r in todo:
        t = packet_override(file, r['addr'])
        if t is not None:
            c = chunks_of(t).get(r['addr'])
            if c: over[r['addr']] = c; src[r['addr']] = 'packet'
            else: log(f'{r["addr"]:08X}: the packet\'s .c has no ORIG()/LIB() definition of it; Ghidra\'s draft taken')
    folder = os.path.join(STAGE, file[:-4], 'ghidra')
    shutil.rmtree(folder, ignore_errors=True); os.makedirs(os.path.join(folder, file))
    found = {}
    for r in todo:
        a = r['addr']
        if a in over: continue
        d = orig.draft(a)
        if not d: continue
        g, kind, p = d
        write(os.path.join(folder, file, f'{a:08X}_f_{a:08X}.c'), orig.prepare(a, g, open(p, encoding='utf-8').read()))
        found[a] = kind
    for group, lib_of in ((sorted(a for a in found if a not in shared), None),
                          (sorted(a for a in found if a in shared), {a for a in found if a in shared})):
        if not group: continue
        saved = ghidra2c.DRAFTS; ghidra2c.DRAFTS = folder
        try:
            with scene_env(OWN_SRC, libs=','.join(lib_set())):
                text, n, total = ghidra2c.convert(file, set(group), lib_of)
        finally:
            ghidra2c.DRAFTS = saved
        got = chunks_of(text)
        for a in group:
            if a in got:
                got[a]['pre'] = []
                out[a] = got[a]; src[a] = 'ghidra ' + found[a]
            else:
                log(f'{a:08X}: ghidra2c gave no definition for the draft ({found[a]})')
        finish(orig, {a: out[a] for a in group if a in out}, lib_of is None)
    out.update(over)
    return out, src


ATTRS = r'(?:__attribute__\(\((?:[^()]|\([^()]*\))*\)\)\s*|[A-Z_]{4,}\s+)*'   # before a definition's type (NO_TABLES)


def c_functions(text):
    """{name: (return type, parameter count or None)} of the ORIG/LIB definitions in a C text"""
    out = {}
    for mo in re.finditer(r'^\s*(?:ORIG|LIB)\([^)]*\)\s*%s([^;{(]*?)\b(\w+)\s*(\([^)]*\))' % ATTRS, text, re.M):
        out[mo.group(2)] = (mo.group(1).strip(), nparams(mo.group(3)))
    return out


R0_WRITES = ('mov', 'mova', 'movt', 'sts', 'stc', 'mov.b', 'mov.w', 'mov.l')   # with r0 as the destination


def r0_after(m, pcs, i, labels=None):
    """whether the code after the call at pcs[i] reads the r0 it returned, on every path through the function's code
    from there (branches followed, delay slots run first): 'used' (read, or handed on by a return), 'unused' (written
    first, or another call) or None (a jump through a register, code outside the function)"""
    code = set(pcs)
    def reads(ins):
        a, b = split_ops(ins.ops or '')
        if re.search(r'\br0\b', a) or (b.startswith('@') and re.search(r'\br0\b', b)): return 'used'
        if b == 'r0': return 'unused' if ins.mn in R0_WRITES else 'used'
        if not b and a == 'r0' and ins.mn not in ('jsr', 'jmp'): return 'used'   # shll r0, cmp/pz r0, dt r0
        return None
    seen, todo, out = set(), [pcs[i] + 4], set()       # after the call's delay slot
    while todo and len(seen) < 4000:
        pc = todo.pop()
        while True:
            if pc in seen: break
            if pc not in code: out.add(None); break
            seen.add(pc)
            ins = disasm.decode(m.w(pc), pc)
            if ins.mn in ('rts', 'rte'):
                d = disasm.decode(m.w(pc + 2), pc + 2)
                out.add(reads(d) or 'used'); break
            if ins.mn in CALLS or ins.kind in ('br', 'jumpr') or ins.mn in ('bt/s', 'bf/s'):
                r = reads(ins)                         # the instruction itself (jsr @r0), then its delay slot
                if r: out.add(r); break
                r = reads(disasm.decode(m.w(pc + 2), pc + 2))
                if r: out.add(r); break
                seen.add(pc + 2)
                if ins.mn in CALLS: out.add('unused'); break
                if ins.kind == 'jumpr': out.add(None); break
                todo.append(ins.target)
                if ins.kind == 'br': break
                pc += 4; continue
            r = reads(ins)
            if r: out.add(r); break
            if ins.kind == 'cbr': todo.append(ins.target)
            pc += 2
    if not out or None in out: return None
    return 'used' if 'used' in out else 'unused'


_callers = {}
def callers_ignore_r0(orig, a):
    """True when every call of the file's function at a reads no r0 after it, there is one at least, and no code
    takes its address otherwise (a task, a hook: its caller is engine code)"""
    if orig.file not in _callers:
        sites, data = collections.defaultdict(list), set()
        starts = set(orig.funcs)
        for e, f in orig.funcs.items():
            pcs = sorted(f['code'])
            fl = flow(orig.m, pcs)
            labels = {disasm.decode(orig.m.w(pc), pc).target for pc in pcs}
            for c in fl.calls:
                if c['target'] in starts:
                    sites[c['target']].append(r0_after(orig.m, pcs, pcs.index(c['pc']), labels))
            data |= (fl.literals & starts) - set(c['target'] for c in fl.calls)
            for c in fl.calls:                         # an address also handed over as an argument
                data |= {v for v in c['args'].values() if v in starts}
        _callers[orig.file] = (sites, data)
    sites, data = _callers[orig.file]
    return bool(sites.get(a)) and all(x == 'unused' for x in sites[a]) and a not in data


def ghidra_returns(orig, name):
    """Ghidra's own return type for a file function f_<addr> (its export's signature), or None"""
    mo = re.fullmatch(r'f_([0-9A-F]{8})', name)
    d = orig.draft(int(mo.group(1), 16)) if mo and int(mo.group(1), 16) in orig.funcs else None
    if not d: return None
    sig = (read(d[2]) or '').split('{')[0]
    m2 = re.search(r'^(\w[\w \*]*?)\s*\**\s*\b(?:f|FUN)_[0-9a-fA-F]{8}\s*\(', sig, re.M)
    return m2.group(1).strip() if m2 else None


def finish(orig, chunks, own):
    """after ghidra2c, with the file's other C known: a function Ghidra makes return what a void function left in r0
    (`uVar1 = f_void(x); return uVar1;`, a wrapper or a hook) declared void (r0 is junk there: the C callee's junk
    differs from the original's), and so is one of this file's own that the file calls, never reading r0 after any
    call, and whose address it takes nowhere else; a call to a file function whose declaration takes another number of arguments,
    or whose void result is used, made through an unprototyped pointer (4 Nov 2026: X1DST_I's f_0605E6A4 merged as
    (void), called with two)"""
    file = orig.file
    base = read(os.path.join(OWN_SRC, x1name(file))) if own else None
    known = c_functions(base or '')
    for a, c in chunks.items():
        known[fn_name(c['sig'])] = (re.sub(r'^' + ATTRS, '', c['sig'].split(fn_name(c['sig']))[0]).strip(),
                                    nparams(c['sig']))
    sigs = engine_sigs(file)
    def is_void(n):
        if n in known: return known[n][0] == 'void'
        if n in sigs: return all(x[2] == 'v' for x in sigs[n])
        return ghidra_returns(orig, n) == 'void'
    def void_call(e):
        mo = re.fullmatch(r'(?:\(\(s32 \(\*\)\(\)\)\s*(\w+)\)|(\w+))\s*\((.*)\)', e.strip(), re.S)
        return (mo.group(1) or mo.group(2)) if mo and is_void(mo.group(1) or mo.group(2)) else None
    for a, c in chunks.items():                        # 1. wrappers of void calls; functions no caller reads r0 of
        name = fn_name(c['sig'])
        if known[name][0] == 'void': continue
        body = '\n'.join(c['body'])
        rets = list(re.finditer(r'\breturn\b\s*([^;]*);', body))
        if own and callers_ignore_r0(orig, a):         # the file calls it and never reads r0 after: void (the
            def drop(mo):                              # value Ghidra returns is a leftover, 4 Nov 2026: X1LEMIN1)
                e = mo.group(1).strip()
                return f'{e};\n  return;' if re.search(r'\w\s*\(|[^=!<>]=[^=]|\+\+|--', e) else 'return;'
            c['body'] = re.sub(r'\breturn\b\s*([^;]*);', drop, body).split('\n')
            c['sig'] = re.sub(r'^(%s)(.*?)\b(%s\s*\()' % (ATTRS, re.escape(name)), r'\1void \3', c['sig'], count=1)
            known[name] = ('void', known[name][1])
            continue
        ok = bool(rets)
        for r in rets:
            e = r.group(1).strip()
            if void_call(e): continue
            asg = re.findall(r'(?<![\w.>])%s\s*=(?!=)\s*([^;]*);' % re.escape(e), body) if re.fullmatch(r'\w+', e) else []
            if not asg or not all(void_call(x) for x in asg): ok = False; break
        if not ok: continue
        def ret(mo):
            e = mo.group(1).strip()
            return f'{e};\n  return;' if void_call(e) and not re.fullmatch(r'\w+', e) else 'return;'
        body = re.sub(r'\breturn\b\s*([^;]*);', ret, body)
        def asg(mo):                                   # a C function's void result can't be assigned
            n = void_call(mo.group(2))
            return mo.group(2) + ';' if n in known else mo.group(0)
        for v in {r.group(1).strip() for r in rets if re.fullmatch(r'\w+', r.group(1).strip())}:
            body = re.sub(r'(?<![\w.>])(%s)\s*=(?!=)\s*([^;]*);' % re.escape(v), asg, body)
        c['sig'] = re.sub(r'^(%s)(.*?)\b(%s\s*\()' % (ATTRS, re.escape(name)), r'\1void \3', c['sig'], count=1)
        c['body'] = body.split('\n')
        known[name] = ('void', known[name][1])
    for a, c in chunks.items():                        # 2. calls the declarations don't fit
        body = '\n'.join(c['body'])
        for n, st, op, cl, args in sorted(iter_calls(body), key=lambda x: -x[1]):
            if not re.fullmatch(r'f_[0-9A-F]{8}', n) or n not in known: continue
            k = known[n][1]
            pre = body[:st].rstrip()
            used = not (pre.endswith((';', '{', '}', ')')) or pre == '' or pre.endswith('else')) or \
                not body[cl + 1:].lstrip().startswith(';')
            if (k is not None and k != len(args)) or (known[n][0] == 'void' and used):
                body = body[:st] + f'((s32 (*)()){n})' + body[op:]
        c['body'] = body.split('\n')


# ---- sources ----------------------------------------------------------------------------------------------------
def fn_name(sig):
    mo = re.search(r'(\w+)\s*\(', re.sub(r'^' + ATTRS, '', sig.strip()))
    return mo.group(1) if mo else None


def x1_text(file, chunks, base):
    """x1<name>.c with these ORIG drafts appended (base: its text now, None: a new file) -> (text, {line: addr})"""
    if base is None: base = X1_HEAD.format(file=file)
    if not chunks: return base, {}
    engine, known = engine_names(file)
    every = '\n'.join('\n'.join(c['pre'] + [c['sig']] + c['body']) for c in chunks.values())
    base_defs = set(re.findall(r'^\s*#\s*define\s+(\w+)', base, re.M))
    base_fns = set(c_functions(base))
    mine = {fn_name(c['sig']) for c in chunks.values()}
    lines = base.rstrip('\n').split('\n') + [
        '', f'/* ---- tools/decomp/scene_pipe.py, {TODAY}: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed '
        'the tests; to be named and read ---- */', '#include "ghidra.h"']
    for n in sorted(set(re.findall(r'(\w+)\s*\)?\s*\(', every)) & set(engine) - known - base_defs):   # cast calls too
        lines.append(f'#define {n} ((s32 (*)())0x{engine[n]:08X})')      # engine functions scene.h doesn't name
    for n in sorted(set(re.findall(r'\bFUN_([0-9a-f]{8})\b', every))):
        if 'FUN_' + n not in base_defs: lines.append(f'#define FUN_{n} ((s32 (*)())0x{int(n, 16):08X})')
    for x in sorted(set(re.findall(r'\bf_([0-9A-F]{8})\b', every))):  # the file's functions not defined here
        n = 'f_' + x
        if n not in mine and n not in base_fns and n not in base_defs:
            lines.append(f'#define {n} ((s32 (*)())0x{x})')
    lines += [f'#undef {n}' for n in sorted(mine & base_defs)]
    lmap = {}
    for a, c in sorted(chunks.items()):
        lines.append(c['sig'] + ';'); lmap[len(lines)] = a
    lines.append('')
    for a, c in sorted(chunks.items()):
        for ln in c['pre'] + [f'ORIG(0x{a:08X}) {c["sig"]}'] + c['body']:
            lines.append(ln); lmap[len(lines)] = a
        lines.append('')
    return '\n'.join(lines) + '\n', lmap


def lib_section(file, chunks, kinds, lib):
    """LIB blocks of these shared drafts written from file, for lib_scnpipe.c; lib: scenes.Library of the files
    compiled now (lib_scnpipe.c without these) -> (lines, {line within: addr}, {addr: failure}, {block name: addr})"""
    sc = scenes.Scenes(); funcs = sc.funcs[file]
    st, F = stem(file), file[:-4]
    # a block takes the name a lib file already declares at its address (lib_town2.c's LIBSYM sc_dma_job_done at
    # X1DREAM 0x060608AC): scenes.resolve() then reads that LIBSYM as a call to the block, where a new name would
    # leave the old one undefined (4 Nov 2026)
    SP = PFX + 's_'                                              # a new LIBSYM's prefix (scs_, s1s_...)
    named = {s['addr']: s['name'] for s in lib.syms if s['disc'] == DISC and s['file'] == file
             and not s['name'].startswith(SP)}
    bname = lambda v: named.get(v) or f'{PFX}_{st}_{v:08X}'
    engine, known = engine_names(file)
    lib_at = {(b['file'], b['addr']): b for b in lib.blocks if b['disc'] == DISC}
    syms = [s for s in lib.syms if s['disc'] == DISC and s['file'] == file   # in the library's order, as resolve()
            and not (s['addr'] in chunks and s['name'] == f'{SP}{st}_{s["addr"]:08X}')]   # reads them (not one renamed)
    # compiled after LIBFILE (another disc: S3's lib files never are): declare it again here
    later = lambda x: x['disc'] == DISC and os.path.basename(x['path']) > LIBFILE
    fails, done = {}, {}
    for a in sorted(chunks):
        c = chunks[a]
        symfor, extra = {}, []
        for v in sorted({v for _, v in funcs[a]['selfs']}):       # every literal in the scene area needs a LIB or a
            if v in chunks or (file, v) in lib_at: continue       # LIBSYM: the one resolve() would take, else new
            # another lib file's LIBSYM only for its own bytes (16 at most): far above it, another variable of another
            # layout in the other files (sc_drift_cam + 0x9C in X1HIGASI, two addresses in X1NISI, 4 Nov 2026)
            s = None
            for x in syms:
                near = 0x10 if not x['name'].startswith(SP) else 0x100
                if 0 <= v - x['addr'] < near and (s is None or x['addr'] > s['addr']): s = x
            if s:
                symfor[v] = (s['name'], s['addr'])
                if later(s): extra.append(open(s['path'], encoding='utf-8').read().split('\n')[s['line'] - 1])
            else:
                n = f'{SP}{st}_{v:08X}'; symfor[v] = (n, v)
                extra.append(f'LIBSYM({F}, 0x{v:08X}) extern u8 {n}[];')
        def expr(v, call):
            if v in chunks: e = '&' + bname(v)
            elif (file, v) in lib_at:
                b = lib_at[(file, v)]; e = '&' + b['name']
                if later(b): extra.append('extern ' + ' '.join(b['body']).split('{')[0].strip() + ';')
            else:
                near = [x for x in symfor if x <= v < x + 0x100]
                if not near: raise ValueError(f'in-file address 0x{v:08X} is none of the function\'s literals '
                                              '(a LIB block reaches the file only through LIBSYMs)')
                n, at = symfor[max(near)]
                e = f'(u32)&{n}' + (f' + 0x{v - at:X}' if v != at else '')
            return f'((s32 (*)())({e}))' if call else f'((u32)({e}))'
        try:
            t = '\n'.join(c['pre'] + ['\x01' + c['sig']] + c['body'])
            t = re.sub(GH_TYPES, r'gh_\1', t)
            t = re.sub(r'\btrue\b', '1', t); t = re.sub(r'\bfalse\b', '0', t)
            t = re.sub(r'\bCONCAT44\b', 'GH_CONCAT44', t)
            t = re.sub(r'\bf_([0-9A-F]{8})\b', lambda mo: bname(int(mo.group(1), 16)) if int(mo.group(1), 16) in chunks
                       else expr(int(mo.group(1), 16), True), t)
            t = re.sub(r'\bFUN_([0-9a-f]{8})\b', lambda mo: f'((s32 (*)())0x{int(mo.group(1), 16):08X})', t)
            for n in sorted(set(re.findall(r'(\w+)\s*\)?\s*\(', t)) & set(engine) - known):
                t = re.sub(r'\b%s\b' % re.escape(n), f'((s32 (*)())0x{engine[n]:08X})', t)
            t = re.sub(r'\b0[xX]([0-9a-fA-F]{1,8})[uUlL]*\b', lambda mo: expr(int(mo.group(1), 16), False)
                       if scenes.BASE <= int(mo.group(1), 16) < scenes.AREA_END else mo.group(0), t)
        except ValueError as e:
            fails[a] = 'compile: ' + str(e); continue
        tl = t.split('\n')
        k = next(i for i, x in enumerate(tl) if x.startswith('\x01'))
        body = [x if x.rstrip() != '}' or i == len(tl) - 1 else '  ' + x for i, x in enumerate(tl) if i > k]
        done[a] = dict(pre=tl[:k], sig=tl[k][1:], body=body, extra=list(dict.fromkeys(extra)))
    lines, lmap = [f'/* ---- tools/decomp/scene_pipe.py, {TODAY}: {F} ---- */'], {}
    for a, d in sorted(done.items()):
        lines.append(f'extern {d["sig"]};'); lmap[len(lines)] = a
    for a, d in sorted(done.items()):
        lines.append(f'/* {F} 0x{a:08X}: {kinds.get(a, "")} */')
        for ln in d['extra'] + d['pre'] + [f'LIB({F}, 0x{a:08X}) {d["sig"]}'] + d['body']:
            lines.append(ln); lmap[len(lines)] = a
        lines.append('')
    # an earlier block reached one of these through a LIBSYM (it wasn't a block then): scenes.resolve() takes the
    # address as the library function now and leaves that LIBSYM undefined, so the earlier blocks use the name
    renames = {f'{SP}{st}_{a:08X}': (bname(a), f'extern {d["sig"]};', f'LIBSYM({F}, 0x{a:08X})') for a, d in done.items()}
    return lines, lmap, fails, {bname(a): a for a in done}, renames


def lib_text(base, section, renames=None):
    """lib_scnpipe.c (base: its text now, None: new) with a section added above its closing pop (and the renames
    lib_section() gives applied to what was there) -> (text, offset)"""
    lines = (base if base is not None else lib_head() + '\n' + LIB_TAIL).rstrip('\n').split('\n')
    for old, (new, proto, decl) in (renames or {}).items():
        lines = [proto if ln.startswith(decl) and re.search(r'\b%s\b' % old, ln) else re.sub(r'\b%s\b' % old, new, ln)
                 for ln in lines]
    k = max(i for i, ln in enumerate(lines) if ln.startswith(POP))
    return '\n'.join(lines[:k] + section + lines[k:]) + '\n', k


# ---- builds -----------------------------------------------------------------------------------------------------
def build_one(file, src, out, libs, own):
    """scenes.py build of one file: (None, output) or (the error, output)"""
    buf = io.StringIO()
    with scene_env(src, out, libs, own), contextlib.redirect_stdout(buf):
        try:
            scenes.build([file]); err = None
        except SystemExit as e:
            err = str(e.code) if e.code is not None else 'exit'
    return err, buf.getvalue()


def stray_owners(c_file, inc):
    """the ORIG sections of a generated source that refer to .rodata/.data/.bss (tables, strings, statics)"""
    import hybrid
    work = tempfile.mkdtemp(prefix='pipe_')
    try:
        obj = os.path.join(work, 'c.o')
        hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-I', os.path.join(ROOT, 'decomp', 'include'), '-I', inc,
                    '-I', SRC, '-c', c_file, '-o', obj])     # SRC: scene.h, ghidra.h (another disc's staging has none)
        rel = hybrid.run([hybrid.tool('objdump'), '-r', obj])
    except SystemExit:
        return set()
    finally:
        shutil.rmtree(work, ignore_errors=True)
    owners, sec = set(), None
    for ln in rel.splitlines():
        mo = re.match(r'RELOCATION RECORDS FOR \[(.*)\]:', ln)
        if mo: sec = mo.group(1); continue
        if sec and sec.startswith('.orig.') and re.search(r'\s\.(?:rodata|data|bss|text)\b', ln):
            owners.add(int(sec.split('.')[2], 16))
    return owners


def attribute(err, text, linemap, names, amap, c_file, inc):
    """({addr: message} of the drafts a failed build's errors belong to, [errors that belong to none])"""
    found, other = {}, []
    head = err.split('\n', 1)[0]
    if 'gcc' in head and 'failed' in head:
        for ln in err.splitlines():
            mo = re.match(r'^(.*?):(\d+):(?:\d+:)? (?:fatal )?error: (.*)$', ln)
            if not mo: continue
            a = linemap.get((os.path.basename(mo.group(1)).lower(), int(mo.group(2))))
            if a is None: other.append(ln)
            else: found.setdefault(a, mo.group(3).strip())
    elif 'ld' in head and 'failed' in head:
        for ln in err.splitlines()[1:]:
            mo = re.search(r'\.orig\.0x([0-9A-Fa-f]{8})', ln)
            a = amap.get(int(mo.group(1), 16)) if mo else None
            if a is not None: found.setdefault(a, ln.split(': ', 1)[-1].strip())
            elif re.search(r'error|undefined', ln): other.append(ln)
    elif 'outside ORIG() sections' in err:
        for x in stray_owners(c_file, inc):
            if x in amap: found.setdefault(amap[x], 'data outside ORIG() sections (a table, a string or a static): '
                                           + err.split(':')[-1].strip())
        if not found: other.append(err)
    elif 'not built' in err:
        for ln in text.splitlines():
            if not ln.startswith('  '): continue
            hit = [a for n, a in names.items() if re.search(r'\b%s\b' % n, ln)]
            if hit: found.setdefault(hit[0], ln.strip())
            else: other.append(ln.strip())
    else:                                              # hybrid.py naming a section: no slot there, a slot too small
        mo = re.search(r'no original function starts at ([0-9A-F]{8})|\.orig\.0x([0-9A-Fa-f]{8})', err)   # for the
        x = int(mo.group(1) or mo.group(2), 16) if mo else None                         # overflow jump (S1, 6 bytes)
        if x in amap: found[amap[x]] = err.strip()
        else: other.append(err.strip())
    return found, other


def overflows(out, file, amap):
    """{rep addr} of the drafts linked in the overflow area in a build"""
    rep = read(os.path.join(out, file + '.txt')) or ''
    return {amap[int(mo.group(1), 16)] for mo in re.finditer(r'^([0-9A-F]{8})\s+slot.*-> overflow', rep, re.M)
            if int(mo.group(1), 16) in amap}


def orig_addrs(out, file):
    """the ORIG addresses of a built file's generated source"""
    return {int(x, 16) for x in re.findall(r'^ORIG\((0x[0-9A-Fa-f]+)\)', read(os.path.join(out, 'src', file[:-4] + '.c'))
                                         or '', re.M)}


# ---- tests ------------------------------------------------------------------------------------------------------
FUNC_RE = re.compile(r'^([0-9A-F]{8}): (.*)$')


def parse_funcdiff(text):
    """{addr: dict(differs, runs, ncap, apart, stops, lines)} from funcdiff's output"""
    out, cur = {}, None
    for ln in text.splitlines():
        mo = FUNC_RE.match(ln)
        if mo:
            rest = mo.group(2)
            d = dict(differs=rest.startswith('DIFFERS'), ncap=0, apart=0, stops=0, runs=0, lines=[ln])
            m2 = re.search(r'\((\d+) captured calls', rest)
            if m2: d['ncap'] = int(m2.group(1))
            m2 = re.search(r'same in (?:all (\d+)|\d+ of (\d+)) runs', rest)
            if m2: d['runs'] = int(m2.group(1) or m2.group(2))
            out[int(mo.group(1), 16)] = cur = d
            continue
        if cur is not None and ln.startswith('    '):
            cur['lines'].append(ln)
            m2 = re.search(r'apart at the step limit in (\d+) grid run', ln)
            if m2: cur['apart'] = int(m2.group(1))
            if 'original ended without returning' in ln:
                cur['stops'] = sum(int(x) for x in re.findall(r'grid [\w ]+? (\d+)', ln))
        else:
            cur = None
    return out


def run(cmd, env=None, timeout=None):
    e = dict(os.environ, PYTHONIOENCODING='utf-8', **(env or {}))
    e.pop('SCENES_OWN', None)                          # the caller's settings, not a step's (workers read them)
    if USER_LIBS is None: e.pop('SCENES_LIBS', None)
    else: e['SCENES_LIBS'] = USER_LIBS
    r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace', env=e, timeout=timeout)
    return r.returncode, r.stdout + r.stderr


def emu_modules():
    sys.path.insert(0, EMU); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import scene_test, scene_states
    rows = scene_test.set_disc(DISC) if DISC != 'S3' else scene_states.scene_files()
    inv = collections.defaultdict(list)
    for k, f in rows.items(): inv[f].append(k)
    return scene_test, rows, inv


def load_states(f, inv, k):
    """the file's capture start states: each row's sc<N>_load.state, then its story ones (sc<N>_s<min>_load), k at most"""
    ns = sorted(inv.get(f, []))
    load = [os.path.join(STATES, f'sc{n}_load.state') for n in ns]
    story = []
    for n in ns:
        xs = [x for x in os.listdir(STATES) if re.fullmatch(rf'sc{n}_st?(\d+)_load\.state', x)]   # another disc: _st
        story += [os.path.join(STATES, x) for x in sorted(xs, key=lambda x: int(re.search(r'_st?(\d+)_', x).group(1)))]
    return [p for p in load + story if os.path.exists(p)][:k]


CAPTURE_TIMEOUT = 900                                  # seconds a capture run may take (then: no captures there)


def capture(owner, f, state, addrs, a, log):
    """captured calls of addrs (f's addresses) from a state: (folder, {addr: calls}); reused when a folder of this
    run's settings already watched them and kept their states. A run past CAPTURE_TIMEOUT is stopped and counts as
    no captures from that state"""
    d = os.path.join(CAPS, owner[:-4], f'{f[:-4]}_{os.path.basename(state)[:-6]}')
    meta, cj = os.path.join(d, 'pipe.json'), os.path.join(d, 'captures.json')
    want = sorted(addrs)
    if os.path.exists(meta) and os.path.exists(cj):
        js = json.load(open(meta)); caps = json.load(open(cj, encoding='utf-8'))
        if (js.get('frames'), js.get('max')) == (a.frames, a.max_calls) and set(want) <= set(js['addrs']) and all(
                os.path.exists(os.path.join(d, c['state'])) for c in caps if int(c['pc'], 16) in want):
            log(f'  captures reused: {d}')
            return d, collections.Counter(int(c['pc'], 16) for c in caps if int(c['pc'], 16) in want)
    shutil.rmtree(d, ignore_errors=True)
    cmd = [PY, '-I', os.path.join(EMU, 'capture.py'), d, CUE, state, ','.join(f'{x:08X}' for x in want),
           '--frames', str(a.frames), '--max', str(a.max_calls), '--max-frame', '1', '--auto',
           '--cart', 'Extended RAM (4MB)']
    t = time.time()
    try:
        code, out = run(cmd, timeout=CAPTURE_TIMEOUT)
    except subprocess.TimeoutExpired:                  # 5 Nov 2026: S2 X1LINE_C's capture from sc95_load ran 6.5
        log(f'  capture {os.path.basename(state)}: timed out after {CAPTURE_TIMEOUT} s (no captures from this '
            'state)')                                  # hours and stalled the disc's pass
        shutil.rmtree(d, ignore_errors=True)
        return None, {}
    log(f'  capture {os.path.basename(state)}: {out.strip().splitlines()[-1] if out.strip() else "?"} '
        f'({time.time() - t:.0f} s)')
    if not os.path.exists(cj): return None, {}
    json.dump(dict(frames=a.frames, max=a.max_calls, addrs=want), open(meta, 'w'))
    caps = json.load(open(cj, encoding='utf-8'))
    return d, collections.Counter(int(c['pc'], 16) for c in caps)


def prune(d, keep):
    """deletes a capture folder's states that no call of the addresses in keep uses (captures.json stays)"""
    caps = json.load(open(os.path.join(d, 'captures.json'), encoding='utf-8'))
    need = {c['state'] for c in caps if int(c['pc'], 16) in keep}
    for p in glob.glob(os.path.join(d, 'f*.state')):
        if os.path.basename(p) not in need: os.remove(p)
    js = json.load(open(os.path.join(d, 'pipe.json')))
    js['addrs'] = sorted(set(js['addrs']) & set(keep))
    json.dump(js, open(os.path.join(d, 'pipe.json'), 'w'))


# ---- merge ------------------------------------------------------------------------------------------------------
@contextlib.contextmanager
def merge_lock():
    p = os.path.join(STAGE, 'merge.lock'); os.makedirs(STAGE, exist_ok=True)
    while True:
        try:
            fd = os.open(p, os.O_CREAT | os.O_EXCL | os.O_WRONLY); break
        except FileExistsError:
            try:
                if time.time() - os.path.getmtime(p) > 3600: os.remove(p); continue
            except OSError:
                pass
            time.sleep(3)
    try:
        os.write(fd, str(os.getpid()).encode()); os.close(fd)
        yield
    finally:
        os.remove(p)


# ---- one file ---------------------------------------------------------------------------------------------------
def process(file, a):
    log = Log(os.path.join(STAGE, file[:-4], 'pipe.log'))
    log(f'{file}: scene_pipe.py {TODAY}, {" ".join(sys.argv[1:])}')
    sc = scenes.Scenes()
    if file not in sc.funcs: return f'{file}: no such scene file'
    orig = Original(file)
    libs = lib_set()
    # 1. to do
    with scene_env(OWN_SRC, libs=None):
        every = scenes.Library()
    covered = scenes.block_sigs(sc, every)
    x1 = os.path.join(OWN_SRC, x1name(file))
    done = {int(x, 16) for x in re.findall(r'ORIG\((0x[0-9A-Fa-f]+)\)', read(x1) or '')}
    todo = []
    for r in batch_rows().get(file, []):
        if a.only and r['addr'] not in a.only: continue
        f = orig.funcs.get(r['addr'])
        if not f: log(f'{r["addr"]:08X}: the finder has no function there now (batch {r["batch"]}): skipped'); continue
        if r['addr'] in done or f['sig'] in covered: continue
        todo.append(r)
    if not todo: return f'{file}: nothing to do'
    kinds = {r['addr']: r['kind'] + (f' with {r["other"]}' if r['kind'] == 'PAIR' else
                                     f', {r["other"]} files' if r['kind'] == 'LIB' else '') for r in todo}
    shared = {r['addr'] for r in todo if r['kind'] != 'OWN'}
    log(f'to do: {len(todo)} ({len(shared)} shared): ' + ', '.join(f'{r["addr"]:08X} {r["kind"]}' for r in todo))
    # 2. drafts
    chunks, source = drafts(orig, todo, shared, log)
    for x in sorted(chunks): log(f'  {x:08X}: draft from {source[x]}')
    nodraft = [r['addr'] for r in todo if r['addr'] not in chunks]
    if nodraft: log('no draft: ' + ', '.join(f'{x:08X}' for x in nodraft))
    fails, notes = {}, collections.defaultdict(list)
    # the quick checks (scene_lint.py) before any build: data or a second entry is never built; a compared global's
    # signedness put right (a fixer's packet as well as a draft)
    import scene_lint
    lint = scene_lint.Lint(sc, flow)
    for x in sorted(chunks):
        found = [f'{k}: {m}' for k, m in lint.check(file, x) if k in ('data', 'inner')]
        if found:
            fails[x] = 'lint: ' + '; '.join(found)
            log(f'  {x:08X}: {fails[x]}')
            continue
        new, n = lint.fix(file, x, '\n'.join(chunks[x]['body']))
        if n:
            chunks[x]['body'] = new.split('\n')
            log(f'  {x:08X}: {n} compared globals given the code\'s signedness (scene_lint)')
    # partners: other files with a copy of a shared draft, those with a scene row first
    scene_test, rows, inv = emu_modules()
    partners = collections.defaultdict(dict)           # file -> {its address: rep address}
    for x in sorted(a_ for a_ in chunks if a_ in shared):
        others = [(n, e) for n, e in sc.by_sig[orig.funcs[x]['sig']] if n != file]
        pick = sorted({n for n, _ in others}, key=lambda n: (n not in inv, n))[:a.partners]
        for n, e in others:
            if n in pick: partners[n][e] = x
    amaps = {file: {x: x for x in chunks}, **partners}
    # 3. build in the staging area
    d = os.path.join(STAGE, file[:-4]); src, out = os.path.join(d, 'c'), os.path.join(d, 'out')
    built, base_error = [], None
    for it in range(40):
        shutil.rmtree(src, ignore_errors=True); os.makedirs(src)
        for n in (['scene.h', 'ghidra.h'] if DISC == 'S3' else []) + libs[:-1]:   # another disc: its own lib files
            if os.path.exists(os.path.join(OWN_SRC, n)): shutil.copy(os.path.join(OWN_SRC, n), src)
        with scene_env(OWN_SRC, libs=','.join(libs)):
            lib = scenes.Library()
        sh = {x: c for x, c in chunks.items() if x in shared and x not in fails}
        sec, smap, sfails, names, renames = lib_section(file, sh, kinds, lib)
        fails.update(sfails)
        ltext, off = lib_text(read(os.path.join(OWN_SRC, LIBFILE)), sec, renames)
        write(os.path.join(src, LIBFILE), ltext)
        own_c = {x: c for x, c in chunks.items() if x not in shared and x not in fails}
        base_x1 = read(x1)
        own = 'none'
        if own_c or base_x1 is not None:
            xt, xmap = x1_text(file, own_c, base_x1)
            write(os.path.join(src, x1name(file)), xt); own = x1name(file)
        else:
            xmap = {}
        linemap = {(x1name(file), n): x for n, x in xmap.items()}
        linemap.update({(LIBFILE, off + n): x for n, x in smap.items()})
        live = {x for x in chunks if x not in fails}
        files = [file] + [f for f in partners if any(x in live for x in partners[f].values())]
        new, built = {}, []
        for f in files:
            err, text = build_one(f, src, out, ','.join(libs), own)
            if err is None: built.append(f); continue
            found, other = attribute(err, text, linemap, names, amaps[f], os.path.join(out, 'src', f[:-4] + '.c'), src)
            found = {x: m for x, m in found.items() if x in live}
            log(f'build {it} {f}: ' + (f'{len(found)} drafts blamed' if found else 'failed') +
                ''.join(f'\n    {x:08X}: {m}' for x, m in found.items()) + ''.join(f'\n    (other) {o}' for o in other[:8]))
            if not found:
                if f == file:
                    base_error = (other or [err])[0]; break
                log(f'  partner {f} left out (it does not build for other reasons)'); partners.pop(f, None)
            new.update(found)
        if base_error or not new: break
        for x, m in new.items():
            c = chunks[x]                              # a switch GCC made a table of (.rodata): again without tables
            if m.startswith('data outside ORIG()') and NO_TABLES not in c['sig'] and \
                    re.search(r'\bswitch\s*\(', '\n'.join(c['body'])):
                c['sig'] = NO_TABLES + ' ' + c['sig']
                log(f'  {x:08X}: built again without tables (NO_TABLES)')
                continue
            if re.search(r'undefined reference to `_*(?:ashl|lshr|ashr)si3', m) and NO_BITS not in c['sig']:
                # grouped cases or an if chain (x == 0x14 || x == 0x16 || x == 0x23, S2 X1BTL221) as a mask's bit:
                # a variable shift, libgcc's (not linked)
                c['sig'] = NO_BITS + ' ' + c['sig'].replace(NO_TABLES + ' ', '')
                log(f'  {x:08X}: built again without tables or bit tests (NO_BITS)')
                continue
            fails[x] = 'compile: ' + m
    if base_error:
        log(f'the file does not build without the drafts being at fault: {base_error}')
        return f'{file}: not built (not the drafts\' fault): {base_error[:200]}'
    live = sorted(x for x in chunks if x not in fails)
    over = set()
    for f in built: over |= overflows(out, f, amaps[f])
    log(f'built: {", ".join(built)}; {len(live)} drafts in, {len(fails)} dropped, overflow: '
        + (', '.join(f'{x:08X}' for x in sorted(over)) or 'none'))
    if a.build_only:
        return (f'{file}: {len(todo)} to do: {len(chunks)} drafted, {len(live)} built, {len(fails)} failed to compile, '
                f'{len(nodraft)} no draft; {len(over & set(live))} in the overflow area (build only)')
    # 4. tests: the grid in each built file, then captured calls
    results = collections.defaultdict(list)            # rep addr -> [(label, parsed)]
    for f in built:
        present = orig_addrs(out, f)
        mine = {e: x for e, x in amaps[f].items() if x in live and e in present}
        if f != file:
            for x in sorted({x for e, x in amaps[f].items() if x in live and e not in present}):
                notes[x].append(f'{f}: its copy is left original (not tested there)')
        if not mine: continue
        logp = os.path.join(out, 'test', f + '.txt')
        if os.path.exists(logp): os.remove(logp)
        t = time.time()
        code, text = run([PY, '-I', os.path.join(EMU, 'scene_test.py'), f, '--own', '--only',
                          ','.join(f'{e:08X}' for e in sorted(mine)), '--jobs', '1', '--disc', DISC, '--', '--quick',
                          '--steps', '500000'], env=dict(SCENES_OUT=out))    # the verification standard's limit
                                                    # (5 Nov 2026: S1's scene loops spent 60 s each at 2,000,000)
        log(f'grid {f}: {text.strip().splitlines()[0] if text.strip() else "?"} ({time.time() - t:.0f} s)')
        res = parse_funcdiff(read(logp) or '')
        endstate = os.path.basename(scene_test.state_of(f, rows, 'end'))
        for e, x in mine.items():
            if e in res: results[x].append((f'grid, {f} in {endstate}', res[e]))
        if a.no_captures: continue
        for st in load_states(f, inv, a.states):
            cd, counts = capture(file, f, st, set(mine), a, log)
            if not cd: continue
            called = sorted(e for e in mine if counts.get(e))
            if not called: continue
            t = time.time()
            csrc = os.path.join(out, 'src', f[:-4] + '.c')
            texts = []                                 # a function's own test options (scene_test.directives)
            for opts, xs in scene_test.groups([f'0x{e:08X}' for e in called], read(csrc) or '', f):
                code, part = run([scene_test.FAST_PY, '-I', os.path.join(EMU, 'funcdiff.py'), scene_test.state_of(f, rows, 'end'),
                                  os.path.join(ORIGS, f), os.path.join(out, f), '0605E000', '--c', csrc,
                                  '--only', ','.join(x[2:] for x in xs), '--captures', cd, '--quick', '--args', '0,0,0,0',
                                  *opts])
                texts.append((f'## with its own options: {" ".join(opts)}\n' if opts else '') + part)
            text = ''.join(texts)
            write(os.path.join(out, 'test', f'{f}_{os.path.basename(st)[:-6]}.txt'), text)
            res = parse_funcdiff(text)
            log(f'captured {f} {os.path.basename(st)}: {len(called)} functions called '
                f'({sum(counts[e] for e in called)} calls), {sum(1 for e in called if res.get(e, {}).get("differs"))} '
                f'differ ({time.time() - t:.0f} s)')
            for e in called:
                if e in res: results[mine[e]].append((f'captured calls, {f} from {os.path.basename(st)} ({cd})', res[e]))
    verdict, weaks = {}, set()
    for x in live:
        rs = results.get(x, [])
        ncap = sum(r['ncap'] for lab, r in rs if lab.startswith('captured'))
        apart = sum(r['apart'] for lab, r in rs)
        if not rs: verdict[x] = 'untested'
        elif any(r['differs'] for _, r in rs): verdict[x] = 'differs'
        elif apart and not ncap: verdict[x] = 'apart'
        else: verdict[x] = 'captures' if ncap else 'grid'
        weak = verdict[x] == 'grid' and all(r['stops'] >= r['runs'] > 0 for _, r in rs)
        if weak:
            notes[x].append('every grid run of the original ended without returning (compared as far as both got)')
            weaks.add(x)
        log(f'  {x:08X}: {verdict[x]}' + (f' ({ncap} captured calls)' if ncap else '') + (' [weak]' if weak else '')
            + (' [overflow]' if x in over else ''))
    passed = [x for x in live if verdict[x] in ('captures', 'grid')]
    # 5. merge
    merged = []
    if passed and not a.no_merge:
        merged = merge(file, {x: chunks[x] for x in passed}, shared, kinds, libs, fails, log,
                       grid_only={x for x in passed if verdict[x] == 'grid'})
    for x in passed:
        if x not in merged and x in fails: verdict[x] = 'merge'
    # capture states only failed functions need are kept
    keep_rep = {x for x in chunks if x not in merged}
    for f in built:
        for cd in glob.glob(os.path.join(CAPS, file[:-4], f'{f[:-4]}_*')):
            if os.path.exists(os.path.join(cd, 'pipe.json')):
                prune(cd, {e for e, x in amaps[f].items() if x in keep_rep})
    # 6. packets
    for x in merged:
        for ext in ('.md', '.c'):
            p = os.path.join(TODO, f'{file[:-4]}_{x:08X}{ext}')
            if os.path.exists(p): os.remove(p)
    failed = {x: (fails.get(x) or verdict.get(x)) for x in chunks if x not in passed or (x in passed and x in fails)}
    for x in nodraft: failed[x] = 'no draft'
    if a.no_merge:
        for x in passed: failed.pop(x, None)
    rowsof = {r['addr']: r for r in todo}
    for x, why in sorted(failed.items()):
        packet(file, orig, rowsof[x], kinds[x], why, chunks.get(x), source.get(x), results.get(x, []), notes.get(x, []),
               os.path.join(d, 'out'), rows, scene_test, log)
    # 7. summary
    nd = len(chunks)
    cnt = collections.Counter(verdict[x] for x in live)
    ncomp = sum(1 for x in chunks if str(fails.get(x, '')).startswith('compile'))
    nlint = sum(1 for x in chunks if str(fails.get(x, '')).startswith('lint'))
    nfail = ncomp + nlint + cnt['differs'] + cnt['apart'] + cnt['untested'] + cnt['merge']
    nweak = len(weaks & {x for x in live if verdict[x] == 'grid'})
    parts = [f'{nd} drafted', f'{cnt["captures"] + cnt["grid"]} passed ({cnt["captures"]} with captures, '
             f'{cnt["grid"]} grid only' + (f', {nweak} of them never returning' if nweak else '') + ')']
    fl = [f'{n} {k}' for n, k in ((ncomp, 'compile'), (nlint, 'lint'), (cnt['differs'], 'differ'), (cnt['apart'], 'apart'),
                                  (cnt['untested'], 'untested'), (cnt['merge'], 'merge')) if n]
    parts.append(f'{nfail} failed' + (f' ({", ".join(fl)})' if fl else ''))
    parts.append(f'{len(nodraft)} no draft')
    ovp = len(over & set(passed))
    tail = f'; {ovp} passed in the overflow area' + (f'; {len(merged)} merged' if not a.no_merge else '; not merged')
    return f'{file}: {len(todo)} to do: ' + ', '.join(parts) + tail


def lockstep_ok(file, log):
    """emu/scene_lockstep.py --freeze-rng on the file's default build: True when its logic is identical in every state
    (or it has none), False when not, None when its record from before (DEFAULT_OUT/lockstep/<FILE>.txt) already
    differed (not a check then)"""
    rp = os.path.join(DEFAULT_OUT, 'lockstep', file + '.txt')
    rec = read(rp)
    if re.search(r'^\d+ states, [1-9]\d* with different logic', rec or '', re.M):
        log(f'lockstep: {file} differed before the merge: not checked'); return None
    t = time.time()
    code, out = run([PY, '-I', os.path.join(EMU, 'scene_lockstep.py'), file[:-4], '--freeze-rng', '--jobs', '1', '--impact']
                    + (['--disc', DISC] if DISC != 'S3' else []), env=dict(SCENES_OUT=DEFAULT_OUT))
    line = next((l for l in out.splitlines() if l.startswith(file)), out.strip()[-200:])
    log(f'lockstep {line.strip()} ({time.time() - t:.0f} s)')
    same = bool(re.search(r' 0 with different logic|no state', line))
    if not same:                                       # the drafts come out again: the record from before stays
        if rec is None:
            if os.path.exists(rp): os.remove(rp)
        else: write(rp, rec)
    return same


def merge(file, chunks, shared, kinds, libs, fails, log, grid_only=()):
    """appends the passed drafts to x1<name>.c and lib_scnpipe.c, builds the files they reach with the default folders
    and runs scenes.py links on them; a draft an error or a problem names is taken back out. Then the file is played
    in lockstep (lockstep_ok); if its logic differs, the drafts that passed the grid alone (grid_only: no call of them
    captured) are taken back out first, and if it still differs, all of them (5 Nov 2026: PD X1F3BKUP's new-game
    cutscene, which never returned in the grid, changed the scene; then its start-up 0x0605F1BC, which passed its one
    captured call with the frame waits stubbed, did too: every merge is played since) -> [merged addrs]"""
    sc = scenes.Scenes()
    grid_only = set(grid_only)
    lock = 'todo'                                      # the lockstep check: todo / again (grid-only drafts out) / done
    x1 = os.path.join(OWN_SRC, x1name(file)); lp = os.path.join(OWN_SRC, LIBFILE)
    ok = dict(chunks)
    with merge_lock():
        b_x1, b_lib = read(x1), read(lp)
        def restore():
            for p, b in ((x1, b_x1), (lp, b_lib)):
                if b is None and os.path.exists(p): os.remove(p)
                elif b is not None: write(p, b)
        settled = False
        for it in range(10):
            own_c = {x: c for x, c in ok.items() if x not in shared}
            sh = {x: c for x, c in ok.items() if x in shared}
            with scene_env(OWN_SRC, libs=','.join(libs)):
                lib = scenes.Library()
            sec, smap, sfails, names, renames = lib_section(file, sh, kinds, lib)
            for x, m in sfails.items(): fails[x] = 'merge: ' + m; ok.pop(x)
            if sh:
                lt, off = lib_text(b_lib, sec, renames); write(lp, lt)
            if own_c:
                xt, xmap = x1_text(file, own_c, b_x1); write(x1, xt)
            else:
                xmap = {}
            linemap = {(x1name(file), n): x for n, x in xmap.items()}
            linemap.update({(LIBFILE, off + n): x for n, x in smap.items()} if sh else {})
            files = [file] + sorted({n for x in sh for n, _ in sc.by_sig[sc.funcs[file][x]['sig']] if n != file})
            amaps = {f: {} for f in files}
            for x in sh:
                for n, e in sc.by_sig[sc.funcs[file][x]['sig']]: amaps.setdefault(n, {})[e] = x
            for x in own_c: amaps[file][x] = x
            blamed, broken, nbuilt = {}, [], 0
            for f in files:
                err, text = build_one(f, OWN_SRC, DEFAULT_OUT, ','.join(libs) if USER_LIBS else None, None)
                if err is None:
                    nbuilt += 1; continue
                found, other = attribute(err, text, linemap, names, amaps[f], os.path.join(DEFAULT_OUT, 'src', f[:-4] + '.c'), OWN_SRC)
                found = {x: m for x, m in found.items() if x in ok}
                log(f'merge build {f}: ' + ('; '.join(f'{x:08X}: {m}' for x, m in found.items()) or 'failed: '
                                            + '; '.join(other[:3])))
                blamed.update(found)
                if not found: broken.append(f)
            log(f'merge build (default folders): {nbuilt} of {len(files)} files built'
                + (f'; {", ".join(broken)} not, for other reasons' if broken else ''))
            if not blamed:
                buf = io.StringIO()
                with scene_env(OWN_SRC, DEFAULT_OUT, ','.join(libs) if USER_LIBS else None, None), contextlib.redirect_stdout(buf):
                    bad = scenes.links([f for f in files if f not in broken])
                log('links: ' + (buf.getvalue().strip().splitlines() or ['?'])[-1])
                for ln in bad:
                    hit = [x for n, x in names.items() if ln.startswith(n + ':')]
                    if hit: blamed.setdefault(hit[0], 'links: ' + ln)
                    else: log(f'  links problem not the pipeline\'s: {ln}')
            if file in broken and not blamed:          # the file doesn't build in the default settings: undo all
                for x in ok: fails[x] = 'merge: the file does not build with the default settings'
                ok = {}; break
            if not blamed and ok and file not in broken and lock in ('todo', 'again'):
                # the strong test: the scene played in lockstep, and every other file the drafts reach (a shared
                # block): 6 Nov 2026, six X1BORO blocks paired with X1BTL313 merged after X1BORO alone was played
                # and took X1BTL313's late state from 2,998/3,000 frames equal to a monster moving elsewhere.
                # --impact replays only the states that ran a changed function, so the others cost little
                rs = [lockstep_ok(f, log) for f in [file] + [g for g in files if g != file and g not in broken]]
                res = False if False in rs else (True if True in rs else None)
                if res is False:                       # the grid-only drafts out first; still different: all of them
                    who = sorted(set(ok) & grid_only) if lock == 'todo' and set(ok) & grid_only else sorted(ok)
                    for x in who:
                        blamed[x] = f'lockstep: the scene differs with these {len(who)} drafts in (taken out together)'
                    lock = 'again' if lock == 'todo' and set(ok) - set(who) else 'done'
                else:
                    lock = 'done'
            if not blamed:
                settled = bool(ok); break
            for x, m in blamed.items():
                fails[x] = 'merge: ' + m; ok.pop(x, None)
            restore()
            if not ok: break
        if not settled:                                # nothing (left) to merge: the files as they were, and their
            restore()                                  # builds (one with drafts a links problem or lockstep took out
            for x in ok: fails.setdefault(x, 'merge: no build settled')    # was written)
            ok = {}
            for f in files:
                err, _ = build_one(f, OWN_SRC, DEFAULT_OUT, ','.join(libs) if USER_LIBS else None, None)
                if err: log(f'rebuild of {f} as it was: {err[:200]}')
    log(f'merged {len(ok)}: ' + ', '.join(f'{x:08X}' for x in sorted(ok)))
    return sorted(ok)


def packet(file, orig, row, kind, why, chunk, source, results, notes, out, rows, scene_test, log):
    """Work/decomp_build/<D>/scenes/todo/<FILE>_<ADDR>.md and .c for a function that didn't pass"""
    x = row['addr']
    name = f'{file[:-4]}_{x:08X}'
    shared = row['kind'] != 'OWN'
    end = orig.end(x)
    o = os.path.join(ORIGS, file)
    code, dis = run([PY, '-I', os.path.join(ROOT, 'tools', 'sh2', 'scenedis.py'), o, f'{x:08X}', f'{end:08X}'])
    dis = '\n'.join(ln for ln in dis.splitlines() if re.match(r'[0-9A-F]{8}  ', ln))
    md = [f'# {file} 0x{x:08X} ({kind}, {row["size"]} bytes, batch {row["batch"]}): {why}', '']
    md += ['## Failure', '']
    if why == 'no draft':
        md.append(f'Ghidra\'s export ({os.path.relpath(GHIDRA, os.path.dirname(WORK)).replace(os.sep, "/")}/{file}) has no function at 0x{x:08X} (nor at +2): write it '
                  'from the disassembly.')
    elif str(why).startswith(('compile', 'merge')):
        md.append(f'    {why}')
    else:
        for lab, r in results:
            if r['differs'] or r['apart'] or why == 'untested':
                ls = r['lines'] if lab.startswith('grid') else [ln for k, ln in enumerate(r['lines'])
                                                                 if not k or re.search(r'captured call|ended without', ln)]
                md += [f'{lab}:', ''] + ['    ' + ln for ln in ls] + ['']
        if why == 'apart':
            md.append('Grid runs apart at the step limit and no captured call to tell: look into the runs above.')
        if why == 'untested':
            md.append('funcdiff listed no result for it (the C may compile to the original\'s bytes).')
    for n in notes: md.append(f'- {n}')
    md += ['', f'## Draft (from {source or "-"}; the pipeline\'s form{", made a LIB block of {LIBFILE}" if shared else ""})', '']
    if chunk:
        md += ['```c', chunk_text(x, chunk, file if shared else None).rstrip('\n'), '```']
    else:
        md.append('None.')
    md += ['', f'## Disassembly (tools/sh2/scenedis.py {file} {x:08X} {end:08X})', '', '```', dis, '```', '']
    st = scene_test.state_of(file, rows, 'end')
    md += ['## Commands', '',
           f'Fix the function in `{os.path.join(TODO, name + ".c")}` (the draft above; keep its '
           f'{"LIB(" + file[:-4] + ", 0x" + format(x, "08X") + ")" if shared else "ORIG(0x" + format(x, "08X") + ")"} line), '
           'then build it alone in the staging area and run its tests there (grid and captured calls, nothing merged):', '',
           f'    python -I "{os.path.join(ROOT, "tools", "decomp", "scene_pipe.py")}" {file[:-4]} --only {x:08X} --no-merge'
           + (f' --disc {DISC}' if DISC != 'S3' else ''), '',
           'Without --no-merge it is merged when it passes (and this packet deleted). funcdiff on the staged build by hand:', '',
           f'    python -I "{os.path.join(EMU, "funcdiff.py")}" "{st}" "{o}" "{os.path.join(out, file)}" 0605E000 '
           f'--c "{os.path.join(out, "src", file[:-4] + ".c")}" --only {x:08X} --quick [--captures DIR]', '']
    caps = sorted({lab.split('(')[-1].rstrip(')') for lab, _ in results if lab.startswith('captured')})
    if caps: md += ['Capture folders with calls of it: ' + ', '.join(f'`{c}`' for c in caps), '']
    write(os.path.join(TODO, name + '.md'), '\n'.join(md) + '\n')
    cp = os.path.join(TODO, name + '.c')
    if packet_override(file, x) is None:              # never over a fixer's version
        body = (chunk_text(x, chunk, file if shared else None) if chunk else
                f'/* {file} 0x{x:08X}: no draft. Write it here as {"LIB(" + file[:-4] + ", 0x" + format(x, "08X") + ")" if shared else "ORIG(0x" + format(x, "08X") + ")"} '
                f'<type> f_{x:08X}(...) {{ ... }} (calls to the file\'s functions as f_<ADDR>) */\n')
        write(cp, PACKET_MARK.format(hashlib.md5(body.encode()).hexdigest()[:12]) + '\n' + body)


# ---- main -------------------------------------------------------------------------------------------------------
def plan(per=15):
    """another disc's batches (BATCHES/scn_NN.txt, per files each, alphabetically): its functions that are in no C and
    have no copy in S3 (scenes.py cover's "the rest"); those two or more of its files share a LIB line in the batch of
    the first file (the copy the block is written from; the number of files after it), the others OWN lines"""
    if DISC == 'S3': sys.exit('--plan: S3\'s batches are written (Work/decomp_build/S3/scenes/batches)')
    sc, lib = scenes.Scenes(), scenes.Library()
    s3sigs = set(sc.model.by_sig)
    groups = collections.defaultdict(list)                     # signature -> [(file, addr)]
    for file in sorted(sc.data):
        present = scenes.resolve(sc, lib, file)[0]
        done = {a for v in present.values() for a in v} | scenes.own_addresses(file, DISC)
        for a, f in sorted(sc.funcs[file].items()):
            if a not in done and f['sig'] not in s3sigs: groups[f['sig']].append((file, a))
    rows = collections.defaultdict(list)                       # file -> [line]
    nlib = nown = 0
    for s, L in groups.items():
        nf = len({n for n, _ in L})
        if nf > 1:
            f, a = L[0]
            rows[f].append((a, f'LIB {f} {a:08X} {sc.funcs[f][a]["size"]} {nf}')); nlib += 1
        else:
            for f, a in L:
                rows[f].append((a, f'OWN {f} {a:08X} {sc.funcs[f][a]["size"]}')); nown += 1
    os.makedirs(BATCHES, exist_ok=True)
    old = glob.glob(os.path.join(BATCHES, 'scn_*.txt'))
    if old: sys.exit(f'{BATCHES}: batches exist ({len(old)}); move them away to plan again')
    files = sorted(rows)
    for k in range(0, len(files), per):
        part = files[k:k + per]
        lines = [f'FILES {" ".join(part)}'] + [ln for f in part for _, ln in sorted(rows[f])]
        write(os.path.join(BATCHES, f'scn_{k // per + 1:02d}.txt'), '\n'.join(lines) + '\n')
    print(f'{DISC}: {nlib} shared functions (LIB lines), {nown} own (OWN lines) in {len(files)} files, '
          f'{(len(files) + per - 1) // per} batches -> {BATCHES}')


def main():
    ap = argparse.ArgumentParser(description='Ghidra drafts of scene files to tested C')
    ap.add_argument('files', nargs='*', help='X1 names, or ALL: every file with lines in the batches')
    ap.add_argument('--disc', default=os.environ.get('SCENES_DISC') or 'S3',
                    help='S3 (default), or S1, S2, PD as the unified build ports them')
    ap.add_argument('--plan', action='store_true', help='another disc: write its batches')
    ap.add_argument('--jobs', type=int, default=1, help='files at once (one emulator process each)')
    ap.add_argument('--only', type=lambda v: {int(x, 16) for x in v.split(',') if x.strip()}, help='these addresses alone')
    ap.add_argument('--no-merge', action='store_true', help='build and test only')
    ap.add_argument('--frames', type=int, default=400, help='frames a capture runs')
    ap.add_argument('--max-calls', type=int, default=5, help='calls a function a capture keeps')
    ap.add_argument('--states', type=int, default=3, help='capture start states a file')
    ap.add_argument('--partners', type=int, default=2, help='other files a shared function is tested in')
    ap.add_argument('--no-captures', action='store_true')
    ap.add_argument('--build-only', action='store_true', help='draft and build only (no emulator, nothing merged)')
    ap.add_argument('--worker', action='store_true', help=argparse.SUPPRESS)
    a = ap.parse_args()
    set_disc(a.disc)
    if a.plan: return plan()
    if not a.files: ap.error('no files (or ALL)')
    if [f.upper() for f in a.files] == ['ALL']: a.files = sorted(batch_rows())
    files = [f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files]
    if a.jobs > 1 and len(files) > 1 and not a.worker:
        import concurrent.futures
        argv, skip = [], False
        for x in sys.argv[1:]:
            if skip: skip = False; continue
            if x == '--jobs': skip = True; continue
            if x.startswith('--jobs=') or x.upper() in files or x.upper() + '.BIN' in files or x.upper() == 'ALL':
                continue
            argv.append(x)
        def one(f):
            code, text = run([PY, '-I', os.path.abspath(__file__), f, '--worker', *argv])
            lines = [ln for ln in text.strip().splitlines() if ln.startswith(f + ':')]
            return lines[-1] if lines else f'{f}: worker failed: ' + (text.strip().splitlines() or ['?'])[-1]
        with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
            for line in ex.map(one, files): print(line, flush=True)
        return
    for f in files:
        try:
            line = process(f, a)
        except Exception as e:
            p = os.path.join(STAGE, f[:-4], 'pipe.log')
            os.makedirs(os.path.dirname(p), exist_ok=True)
            open(p, 'a', encoding='utf-8').write(traceback.format_exc())
            line = f'{f}: pipeline error: {e!r} (see {p})'
        print(line, flush=True)


if __name__ == '__main__':
    main()
