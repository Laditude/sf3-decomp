"""Scene files (X1*.BIN, loaded at 0x0605E000) in C: S3's 169 files as one library for the code most files share and
one C file for each scene's own code, a hybrid of each file built from them; and the scene files of Scenario 1,
Scenario 2 and the Premium Disc that the unified build runs on S3's engine, built from the same library.

    python -I tools/decomp/scenes.py [--disc D] scan                  functions and shared clusters -> OUT/scan.txt
    python -I tools/decomp/scenes.py [--disc D] build [FILE...]        hybrids -> OUT/<FILE> (+ .ovl), OUT/src/<FILE>.c
    python -I tools/decomp/scenes.py [--disc D] where FILE:ADDR|NAME   every copy of one function, with each file's address
    python -I tools/decomp/scenes.py [--disc D] links [FILE...]        every built library copy's addresses against its model's
    python -I tools/decomp/scenes.py [--disc D] cover [FILE...]        how much of the files' code is C -> OUT/cover.txt

D: S3 (the default; or SCENES_DISC), S1, S2 or PD. For S3, OUT is Work/decomp_build/S3/scenes and the originals come
from the original S3 disc, S3JP (copied to Work/S3/scenes; its scene files equal the translated image's).

**The library** (decomp/s3/scenes/lib*.c): Sega linked the same object files (scene objects, the debug screens, the
battle helpers...) into most scenes, each copy at another address. A library function is written once, marked

    LIB(X1AHIRU, 0x0605E3C0) void sc_objs_spawn(...)

with the file and address of the copy it was written from; the block runs to the next line that is "}". The build
finds the function's copies in every file by signature (its instructions, the literals inside the scene area
masked, every other value exact) and links each at its own address (ORIG). Variables and scene functions a library
function uses are declared

    LIBSYM(X1AHIRU, 0x06062260) extern SceneObj *sc_objs;

with their address in that file. Their address in another file comes from lining up the literal pools of the
function's two copies (a literal at a declared address or up to 0x100 above it, a field); every literal inside the
scene area must resolve to a library function or a LIBSYM, so no address of one file is left in another's code.
Everything else in a library file (types, macros, prototypes, comments) goes into every file's source.

**A scene's own code** (decomp/s3/scenes/x1<name>.c): ordinary ORIG(0x...) functions for that file only, compiled
after the library. An own function takes the place of a library copy at its address (a function moved into the
library, tools/decomp/scene_promote.py, keeps its file's ORIG until that is taken out: the file's build stays as it
was).

The build adds ENTRY() for every function start this tool finds (its finder also scans the gaps between functions:
debug code after strings, functions reached only through tables) and MIDDLE() for false starts inside them, then runs
tools/decomp/hybrid.py with the overflow area OVL (one scene is loaded at a time, so every file uses the same area).
A library line `LIBTAIL(X1AHIRU, 0x06060D8C, sc_movmem, sc_movmem_tail)` (one line, left out of the sources) names
original code entered only from inside those library functions (SHC's block move's 16-word copy, entered at a
computed point): where every copy of them in a file is linked and nothing else in the file refers into it (tails()),
the build adds TAIL() beside its ENTRY(), cover and relink.py count it as C, and relink.py drops its bytes (sf3.h).

**The other discs** (4 Nov 2026). The unified build (tools/build_unified.py) runs S1's, S2's and the PD's scenes on
S3's engine: tools/port/retarget.py points their engine references at S3's (Work/port/<D>/X1*.BIN; S1's files first
put in S3's layout, docs/PORT_S1.md), then tools/port/port_scenes.py moves message ids and file loads (to SF3X's
thunks) and makes a few code patches, into the files the disc carries: Work/port/<D>bank/mod/<prefix>S<file id>.BIN
(159 S1 files, 196 S2 with X1BTL230's six per-row copies, 28 PD; same size as the retargeted files, a few dozen
bytes changed; equal to those on unified131). Those are this tool's originals for D, copied
by their X1 names to Work/decomp_build/<D>/originals (index.json: each name's bank file and scene rows) whenever
port_scenes.py has written them anew; they load at 0x0605E000 as S3's. Each disc is a namespace of its own (its
X1ASCASL is not S3's), with its analysis cache in Work/decomp_build/<D>/scenes/cache and its build in
Work/decomp_build/<D>/scenes (SCENES_OUT as for S3). Library blocks link into the disc's copies as into S3's: the
LIBSYMs name S3 files and resolve against the block's model copy in S3. links compares each copy with that model as
S3's build has it (SCENES_MODEL_OUT, default S3's OUT; where the model isn't built as the block there, with the
block's first copy on the disc: lib_xdisc.c's blocks while their S3 ORIGs are in place; a build and SRC with those
taken out checks them against S3's too). A copy whose variables lie otherwise than the model's stays original
(resolve()). A disc's own code (5 Nov 2026; tools/decomp/scene_pipe.py --disc writes it) is in decomp/<d>/scenes
(disc_src(); SRCS points a disc at a staging copy): x1<name>.c as S3's, and the disc's own library, lib*.c there,
whose LIB and LIBSYM lines name the disc's files: its blocks are the code two or more of the disc's files share that
S3 has no copy of, compiled after S3's library, their model copy on the disc (resolve() and links() treat them as
S3's blocks in S3: a variable that doesn't line up is a problem). cover counts,
per file and in all, the functions and code bytes linked to the library or own C, the library copies left original,
and for another disc those whose only C is an S3 scene's own function (scene_promote.py's candidates, also
OUT/cover_s3own.txt) or that match S3 code not in C.
"""
import os, re, io, sys, json, struct, hashlib, argparse, contextlib, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
sys.path.insert(0, HERE)
import disasm

BASE, AREA_END = 0x0605E000, 0x06068000        # scene files load at BASE; X011/X021 start at 0x06068000
OVL = 0x025C0000                               # cart RAM free in SF3X's map (ENGINE_NOTES, cartridge map)
# PACK (8 Nov 2026; --pack or SCENES_PACK=1): hybrid.py --pack --pack-keep, no overflow area: the C that doesn't fit
# its slot goes into the free parts of the file's other slots (every original entry address kept, its slot a jump),
# and what finds no place stays the original's code (hybrid.py KEPT). The scene runs from its own range as the
# original does: no cartridge RAM, nothing the test tools must inject (an S1/S2 port's actor lookup tells the
# scene's callers by their address, 0x0605E000-0x06067FFF).
PACK = os.environ.get('SCENES_PACK') == '1'
# SF3_WORK (emu/paths.py's rule; 16 Nov 2026): the Work folder of a copy of the tools kept elsewhere (the builder's
# Definitive S1 / S2 builds run a copy in their work folder); unset, two levels up from the repository
WORK = os.environ.get('SF3_WORK') or os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))
ORIGINALS = os.path.join(WORK, 'S3', 'scenes')
OUT = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes')
# SCENES_CACHE (10 Nov 2026): a folder of one's own for the analysis cache (a subfolder per disc), so that a session
# trying a change to the analysis below leaves the shared cache, which every build and test reads, as it is
CACHE_ROOT = os.environ.get('SCENES_CACHE')
CACHE = os.path.join(CACHE_ROOT, 'S3') if CACHE_ROOT else os.path.join(WORK, 'decomp_build', 'S3', 'scenes', 'cache')
SRC = os.path.join(ROOT, 'decomp', 's3', 'scenes')
PROLOGUES = {0x2F86, 0x2F96, 0x2FA6, 0x2FB6, 0x2FC6, 0x2FD6, 0x2FE6, 0x4F22}
VERSION = 6                                    # of the analysis below (the cache is redone when it changes; 4: 10 Nov
                                               # 2026, tables, header stubs and words inside code left out; 6: 11 Nov,
                                               # talk tables)
DISCS = ('S3', 'S1', 'S2', 'PD')
DISC = 'S3'                                    # the disc worked on (set_disc); S3's paths stay in these:
S3_ORIGINALS, S3_OUT, S3_CACHE = ORIGINALS, os.path.join(WORK, 'decomp_build', 'S3', 'scenes'), CACHE


def set_disc(disc):
    """work on another disc's scene files: S3, or S1, S2, PD as the unified build ports them (DISC, ORIGINALS, OUT,
    CACHE; SRC, the library and S3's own C, stays)"""
    global DISC, ORIGINALS, OUT, CACHE
    disc = disc.upper()
    if disc not in DISCS: sys.exit(f'no disc {disc}: {", ".join(DISCS)}')
    ORIGINALS, CACHE = (S3_ORIGINALS, S3_CACHE) if disc == 'S3' else _port_folders(disc)
    OUT = os.environ.get('SCENES_OUT') or (S3_OUT if disc == 'S3' else os.path.join(WORK, 'decomp_build', disc, 'scenes'))
    DISC = disc


SRCS = {}                                      # another disc's C folder when not decomp/<disc>/scenes (a staging copy)


def disc_src(disc):
    """the folder of a disc's own C and library files: SRC for S3, else decomp/<disc>/scenes (SRCS overrides)"""
    disc = disc.upper()
    return SRC if disc == 'S3' else SRCS.get(disc) or os.path.join(ROOT, 'decomp', disc.lower(), 'scenes')


def _port_folders(disc):
    d = os.path.join(WORK, 'decomp_build', disc)
    return os.path.join(d, 'originals'), os.path.join(CACHE_ROOT, disc) if CACHE_ROOT else os.path.join(d, 'scenes', 'cache')


def folders(disc):
    """(originals, analysis cache) of a disc's scene files. A function of the disc alone (22 Nov 2026: it answered
    ORIGINALS for DISC, so a DISC set without set_disc, or a stale ORIGINALS, sent a ported disc's files into S3's
    folder and the prune below emptied it); the current disc's cache follows CACHE (SCENES_CACHE)"""
    disc = disc.upper()
    if disc == 'S3': return S3_ORIGINALS, S3_CACHE
    o, c = _port_folders(disc)
    return o, (CACHE if disc == DISC else c)


def port_files(disc):
    """{X1 name: (path, [scene rows])} of the scene files the unified disc carries for a ported disc: port_scenes.py's
    Work/port/<disc>bank/mod/<prefix>S<file id>.BIN, named by the rows of its scenes.json (a row's note names its X1
    file; rows not ported, which take the fallback row's files, name none) and report.txt (merged id -> file). A
    file the port copies for a row (S2 X1BTL230's rows 37-42, <prefix>V<n>.BIN: other monsters) is X1<name>_R<row>."""
    bank = os.path.join(WORK, 'port', disc + 'bank')
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import cachestamp
    cachestamp.require(WORK, 'port', disc)
    if not os.path.exists(os.path.join(bank, 'scenes.json')):
        sys.exit(f'{bank}: no port of {disc} (tools/build_unified.py makes it)')
    ids = {}
    for ln in open(os.path.join(bank, 'report.txt'), encoding='utf-8'):
        m = re.match(r'file (\d+) (\S+) \d+', ln)
        if m: ids[int(m.group(1))] = m.group(2)
    out = {}
    for bk in json.load(open(os.path.join(bank, 'scenes.json'), encoding='utf-8'))['banks'].values():
        for k, r in enumerate(bk['rows']):
            m = re.search(r'\((X1\w+\.BIN)\)', r.get('note', ''))
            f = ids.get(r.get('x1'))
            if not m or not f: continue
            p, n = os.path.join(bank, 'mod', f), m.group(1)
            if out.setdefault(n, (p, []))[0] != p:
                n = next((x for x, (q, _) in out.items() if q == p), f'{n[:-4]}_R{k}.BIN')
                out.setdefault(n, (p, []))
            out[n][1].append(k)
    return out


# scene files the fan translation changes (docs/TRANSLATION_CHANGES.md, 12 Nov 2026); the ports were made from the
# translated images (tools/build_unified.py)
TRANSLATED_SCENES = {'PD': ('X1SEWIN.BIN',)}


def untranslate(disc, name, data):
    """a ported scene file with the translation's changes undone: where the translated disc's file differs from the
    original disc's (x5lib.original), the original's bytes; the port's own changes (retargeted words) must not fall
    there (checked)"""
    if name not in TRANSLATED_SCENES.get(disc, ()): return data
    import x5lib
    from iso import Iso
    def read(tag):
        iso = Iso(x5lib.DISCS[tag])
        e = next(e for e in iso.walk() if e['name'].split('/')[-1] == name)
        return iso.read(e['lba'], e['size'])
    t, o = read(disc), read(x5lib.original(disc))
    if len(t) != len(o) or len(data) != len(o): sys.exit(f'{disc} {name}: sizes differ, no in-place undo')
    out = bytearray(data)
    for i in range(len(o)):
        if t[i] != o[i]:
            if data[i] != t[i]: sys.exit(f'{disc} {name}: the port changes 0x{i:X}, which the translation changes too')
            out[i] = o[i]
    return bytes(out)


def originals(disc=None):
    """{name: bytes} of every X1*.BIN: S3's copied from the original disc (S3JP; its scene files equal the translated
    disc's) to Work/S3/scenes the first time; a ported disc's from its bank (port_files) with the translation's changes
    undone (untranslate), copied to Work/decomp_build/<disc>/originals when they differ"""
    disc = disc or DISC
    folder = folders(disc)[0]
    if disc != 'S3':
        files = port_files(disc)
        if os.path.normcase(os.path.abspath(folder)) == os.path.normcase(os.path.abspath(S3_ORIGINALS)):
            sys.exit(f'{disc}: its originals folder is S3 ({folder}); refusing to write there')
        os.makedirs(folder, exist_ok=True)
        q = os.path.join(folder, 'index.json')
        mine = set(json.load(open(q, encoding='utf-8'))) if os.path.exists(q) else set()   # what an earlier run wrote
        for n, (p, _) in files.items():
            d, q = untranslate(disc, n, open(p, 'rb').read()), os.path.join(folder, n)
            if not os.path.exists(q) or open(q, 'rb').read() != d: open(q, 'wb').write(d)
        for n in mine - set(files):                          # a scene the port no longer carries (only a file of
            if os.path.exists(os.path.join(folder, n)): os.remove(os.path.join(folder, n))   # this disc's own earlier list)
        index = {n: dict(file=os.path.relpath(p, WORK), rows=rows) for n, (p, rows) in sorted(files.items())}
        q = os.path.join(folder, 'index.json')
        if not os.path.exists(q) or json.load(open(q, encoding='utf-8')) != index:
            json.dump(index, open(q, 'w', encoding='utf-8', newline='\n'), indent=1)
    elif not os.path.isdir(folder) or not any(f.startswith('X1') for f in os.listdir(folder)):
        import x5lib
        from iso import Iso
        os.makedirs(folder, exist_ok=True)
        iso = Iso(x5lib.DISCS[x5lib.original('S3')])
        for e in iso.walk():
            n = e['name'].split('/')[-1]
            if n.startswith('X1') and n.endswith('.BIN'):
                open(os.path.join(folder, n), 'wb').write(iso.read(e['lba'], e['size']))
    return {n: open(os.path.join(folder, n), 'rb').read() for n in sorted(os.listdir(folder))
            if n.startswith('X1') and n.endswith('.BIN')}


DELAYED = {'bt/s', 'bf/s', 'bra', 'braf', 'bsr', 'bsrf', 'jmp', 'jsr', 'rts', 'rte'}


def _in_delay_slot(m, a, pools):
    """a is the delay slot of the instruction before it (SHC puts a prologue's `sts.l pr,@-r15` there: X1AHIRU
    0x0605F136 is inside 0x0605F130's function); not when that word belongs to a literal pool (its low half can
    read as a branch: 0x0602A33C, 0x0602A0A8 drop the real start after them; found by the library batches)"""
    return a - 2 not in pools and m.inside(a - 2) and disasm.decode(m.w(a - 2), a - 2).mn in DELAYED


def _pools(m, d):
    """every word a PC-relative load in the file refers to (a linear sweep: functions not found yet count too)"""
    out = set()
    for pc in range(BASE, BASE + len(d) - 1, 2):
        ins = disasm.decode(m.w(pc), pc)
        if ins.lit is not None and m.inside(ins.lit): out.update(range(ins.lit, ins.lit + ins.litsize, 2))
    return out


def _clean(m, code, lits):
    for pc in code:
        if disasm.decode(m.w(pc), pc).kind == 'bad': return False
    if any(not m.inside(a) or a + sz > m.end for a, sz in lits.items()): return False
    return any(disasm.decode(m.w(pc), pc).mn in ('rts', 'jmp', 'rte', 'bra') for pc in code)


TABLE_RARE = {'sett', 'sleep', 'trapa', 'ldtlb', 'rte', 'mac.l', 'mac.w', 'tas.b'}   # never in scene code
MAC_ONLY = {'mul.l', 'muls.w', 'mulu.w', 'dmuls.l', 'dmulu.l'}        # instructions whose only result is MACH/MACL


def _table_like(m, code):
    """a start's walked bytes read as a table, not code (scene_lint.py's data check, which was calibrated on the
    known tables, and one rule more): an invalid instruction; an instruction scene code never uses (TABLE_RARE); two
    file addresses in its instruction stream; nearly all halfwords below 0x100 with two that aren't nop or rts, or
    all of them below 0x100 and not only nop and rts (S2 X1FUNE_T 0x06060B48's `000B 000D`, a halfword list read
    as `rts`: no SH-2 code but `rts; nop` is made only of such words); one halfword half of 8 bytes or more; a
    multiply in a return's delay slot (S3 X1BTL308 0x06061C36, `000B 2FFF`: a table after a literal pool)"""
    ins = [disasm.decode(m.w(pc), pc) for pc in sorted(code)]
    ws = [m.w(pc) for pc in sorted(code)]
    if not ws: return False
    if any(i.kind == 'bad' or i.mn in TABLE_RARE for i in ins): return True
    if sum(1 for pc in code if pc + 2 in code and m.inside(m.l(pc)) if m.inside(pc + 3)) >= 2: return True
    if any(i.mn == 'rts' and k + 1 < len(ins) and ins[k + 1].mn in MAC_ONLY for k, i in enumerate(ins)):
        return True                     # a multiply in a return's delay slot: its result, MACL, is lost on return
    small = [w for w in ws if w < 0x100]
    if len(small) >= 0.8 * len(ws) and sum(1 for w in small if w not in (0x0009, 0x000B)) >= 2: return True
    if len(small) == len(ws) and any(w not in (0x0009, 0x000B) for w in ws): return True
    return len(ws) >= 4 and collections.Counter(ws).most_common(1)[0][1] >= 0.5 * len(ws)


_READ_RE = re.compile(r'@\(?(?:-?\w+,)?(r\d+)\)?\+?,')           # a load's source operand: @rN, @(d,rN), @rN+


def _uses(m, code):
    """(called, read): the in-file addresses this code calls or branches to (bsr, branches, jsr/jmp through a
    register loaded from a literal) and those it reads through (a literal's value used as a load's address) -- the
    registers followed in address order, a register forgotten when an instruction writes it"""
    called, read, regs = set(), set(), {}
    for pc in sorted(code):
        ins = disasm.decode(m.w(pc), pc)
        if ins.target is not None: called.add(ins.target)
        if ins.mn in ('jsr', 'jmp') and ins.ops.strip('@') in regs: called.add(regs[ins.ops.strip('@')])
        r = _READ_RE.match(ins.ops or '')
        if r and r.group(1) in regs and ins.mn.startswith('mov'): read.add(regs[r.group(1)])
        dst = (ins.ops or '').rsplit(',', 1)[-1]
        if re.fullmatch(r'r\d+', dst): regs.pop(dst, None)
        if ins.lit is not None and ins.litsize == 4 and m.inside(ins.lit) and ins.lit + 4 <= m.end:
            regs[dst] = m.l(ins.lit)
    return called, read


def _talk_table(m, a):
    """a start that is a talk table (11 Nov 2026; docs/ENGINE_NOTES.md "Field scene header"): 12-byte records {u32 key,
    u16 condition flag, u16 0, u32 action}, ended by a record whose key is 0xFFFF0000. S3 X1FNKA01 0x06063C04's first
    key 0x000BC801 reads as `rts` with a clean delay slot, so the finder took the table for a function (an empty one
    in the drafts; relink refused the file). At least two records before the end, so a lone `rts` word in code
    can't pass: the halfword of each at +6 is 0, which is no SH-2 instruction"""
    k = 0
    while m.inside(a + 12 * k + 11):
        if m.l(a + 12 * k) == 0xFFFF0000: return k >= 2
        if m.w(a + 12 * k + 6) != 0: return False
        k += 1
    return False


def tables(m):
    """the starts found that are tables, not code (10 Nov 2026): no code calls or branches to one (a bsr, a branch,
    or a jsr/jmp through a register loaded with its address, in a start that isn't a table itself), and either its
    bytes read as a table (_table_like()), or are a talk table (_talk_table()), or code reads through its address (a literal's value used as a load's
    address: S2 X1FED45 0x06060E68, the constant 0xCCCCCCCD its function loads, whose walk ran on into that
    function and hid its real start 0x06060E6C); and a start whose first instruction is invalid, whatever calls it
    (S3 X1BTL99's code, linked for 0x2000 further on, calls 0x060612C0 in its table). The finder takes them for
    functions because a word points at them (a header stub, a pointer passed as a callback's, a table's entry) or
    they follow such a table: S3 X1BTL99's header stubs (into that table), the s16 lists and pointer tables of S3's
    X1BTL305/309/310-313/316/325/327 battles, S1 X1BOCHIM, X1BTL105/108/114/115/122/125, X1END3, X1TURI01, S2
    X1ANA, X1FUNE_T, X1BTL202/217/221/225, X1TURI21, PD X1BTLP08. A word in a table alone doesn't make a start data
    (a table of handlers is code), so only the bytes and the code's use decide"""
    like = {a for a, f in m.funcs.items() if _table_like(m, f['code'])}
    called, read = set(), set()
    for a, f in m.funcs.items():
        if a in like: continue
        c, r = _uses(m, f['code'])
        called |= c; read |= r
    bad = {a for a in m.funcs if disasm.decode(m.w(a), a).kind == 'bad'}
    talk = {a for a in m.funcs if _talk_table(m, a)}
    return (like | read & set(m.funcs) | talk) - called | bad


def inner_words(m):
    """the addresses of the words that overlap found code or a switch table's halfwords (2-byte literals): an
    instruction pair is no pointer (S3 X1BTL309: the halfwords `0606 0606` and `0606 05C8` of 0x06060604's switch
    table read as pointers made a start of its second push 0x06060606 and of 0x060605C8, inside a library function
    whose real start 0x06060594 it hid)"""
    inner = set()
    for f in m.funcs.values():
        inner |= f['code']
        inner |= {a for a, sz in f['lits'].items() if sz == 2}
    pool4 = {a for f in m.funcs.values() for a, sz in f['lits'].items() if sz == 4}
    return {a for a in range(BASE, m.end - 3, 2) if a not in pool4 and (a in inner or a + 2 in inner)
            and m.inside(m.l(a)) and m.l(a) % 2 == 0}


def find_functions(d):
    """{start: (code pcs, {literal address: size})}: disasm.Module's functions (header stubs, calls, pointers to
    prologues), then, until nothing new turns up, candidates in the gaps no code or pool covers (a prologue word, an
    address some word in the file points at, the first word after an rts/bra, its delay slot and padding) whose walk
    is clean (no bad opcode, an rts/jmp/bra, literals inside the file) and touches no known code. Not functions (10
    Nov 2026): tables (tables(): the search is run again without them, so that what they hid is found) and the
    header's own jump stubs (`d001 402b 0009 0009 ADDR`: S2 X1BTL209 and X1BTL214 had five each taken for functions,
    found after a call to one; relink.py rewrites them as the header); and words inside code, as pointers
    (inner_words(): the search is run again with them left out)"""
    skip, ignore = set(), set()
    while True:
        m = _find_functions(d, skip, ignore)
        t, w = tables(m) - skip, inner_words(m) - ignore
        if not t and not w: return m
        skip |= t; ignore |= w


def _module_functions(m, skip, ignore):
    """disasm.Module.find_functions() without the starts in skip (as seeds, and so their walks seed nothing) and
    without the words at the addresses in ignore as pointers"""
    seeds = {t for _, t in disasm.exports(m.d) if m.inside(t)}
    for off in range(0, len(m.d) - 3, 2):
        v = struct.unpack_from('>I', m.d, off)[0]
        if m.inside(v) and v % 2 == 0 and m.w(v) in m.PROLOGUES and BASE + off not in ignore: seeds.add(v)
    done = set()
    while seeds:
        e = seeds.pop()
        if e in done or not m.inside(e) or e in skip: continue
        done.add(e)
        code, lits, calls = m.walk(e)
        m.funcs[e] = dict(code=code, lits=lits, calls=calls)
        seeds.update(c for c in calls if c not in done)
        for a, sz in lits.items():
            if sz == 4:
                v = m.l(a)
                if m.inside(v) and v % 2 == 0 and m.w(v) in m.PROLOGUES: seeds.add(v)


def _branches_into(m, code, cov):
    """a candidate's walk whose only known code is whole functions it branches to at their start (11 Nov 2026): SHC's
    block move, whose main entry ends with `bf` to the remainder routine 0x60 before it. Where the finder takes the
    remainder first (a gap's first word: S3 X1ASBRK3 0x06062580, the library's sc_movmem_tail), the main entry
    (0x060625E0) touched known code and was left out: its bytes stayed original, the C's calls to sc_movmem went to
    them, and relinked, their branch landed in moved code (31 files on the four discs; docs/CODE_DATA_REGISTER.md).
    Such a start is a function whose code includes the routine's, as where the main entry is found first (X1AHIRU
    0x06060DDC, which the remainder's code is part of): the same signature, so the library's sc_movmem links there"""
    into = set()
    for pc in code:
        t = disasm.decode(m.w(pc), pc).target
        if t in m.funcs and m.funcs[t]['code'] <= code: into |= m.funcs[t]['code']
    return bool(into) and code & cov <= into


def _find_functions(d, skip, ignore):
    m = disasm.Module(d, BASE)
    if skip or ignore: _module_functions(m, skip, ignore)
    else: m.find_functions()
    k, stubs, header = 0, set(), set()
    while 12 * k + 12 <= len(d):
        w = struct.unpack_from('>III', d, 12 * k)
        if w[0] == 0xD001402B:
            stubs.add(w[2]); header.update(range(BASE + 12 * k, BASE + 12 * k + 12, 2))
            if m.inside(w[2]) and w[2] not in m.funcs and w[2] not in skip:
                c, l, ca = m.walk(w[2]); m.funcs[w[2]] = dict(code=c, lits=l, calls=ca)
        elif not BASE <= w[0] < BASE + len(d): break
        k += 1
    skip = skip | header
    pools = _pools(m, d)
    for e in [e for e in m.funcs if _in_delay_slot(m, e, pools) and e not in stubs or e in skip]:
        del m.funcs[e]
    for _ in range(8):
        cov = set()
        for f in m.funcs.values():
            cov |= f['code']
            for a, sz in f['lits'].items(): cov.update(range(a, a + sz, 2))
        cands = {a for a in range(BASE + 0x6C, m.end - 1, 2) if a not in cov and m.w(a) in PROLOGUES}
        for f in list(m.funcs.values()):
            for pc in f['code']:
                if disasm.decode(m.w(pc), pc).mn in ('rts', 'bra', 'jmp', 'rte'):
                    b = pc + 4
                    while m.inside(b) and b not in f['code'] and (b in cov or m.w(b) in (0, 9)) and b not in m.funcs:
                        b += 2
                    if m.inside(b) and b not in cov: cands.add(b)
        for off in range(0, len(d) - 3, 2):
            v = struct.unpack_from('>I', d, off)[0]
            if m.inside(v) and v % 2 == 0 and v not in cov and v >= BASE + 0x6C and BASE + off not in ignore:
                cands.add(v)
        added = 0
        for a in sorted(cands):
            if a in m.funcs or a in cov or a in skip or _in_delay_slot(m, a, pools): continue
            c, l, ca = m.walk(a)
            if not _clean(m, c, l) or c & cov and not _branches_into(m, c, cov): continue
            m.funcs[a] = dict(code=c, lits=l, calls=ca); added += 1
            cov |= c
            for x, sz in l.items(): cov.update(range(x, x + sz, 2))
        if not added: break
    return m


def signature(m, code):
    """a function's instructions, literals inside the scene area masked (=SELF), other values and branch distances
    exact: equal signatures = the same code, apart from the addresses of the file's own functions and variables"""
    toks = []
    for pc in sorted(code):
        ins = disasm.decode(m.w(pc), pc)
        if ins.lit is not None and m.inside(ins.lit):
            v = m.l(ins.lit) if ins.litsize == 4 else m.w(ins.lit)
            reg = ins.ops.rsplit(',', 1)[1]
            toks.append(f'{ins.mn} =SELF,{reg}' if ins.litsize == 4 and BASE <= v < AREA_END else f'{ins.mn} ={v:#x},{reg}')
        elif ins.target is not None: toks.append(f'{ins.mn} {ins.target - pc:+d}')
        else: toks.append(str(ins))
    return hashlib.md5(' '.join(toks).encode()).hexdigest()[:12]


def self_literals(m, code):
    """[(instruction pc, value)] of the 32-bit literals inside the scene area, in instruction order (the order lines
    two copies of one function up)"""
    out = []
    for pc in sorted(code):
        ins = disasm.decode(m.w(pc), pc)
        if ins.lit is not None and ins.litsize == 4 and m.inside(ins.lit):
            v = m.l(ins.lit)
            if BASE <= v < AREA_END: out.append((pc, v))
    return out


class Scenes:
    """a disc's scene files' functions ({start: dict(end, sig, code, selfs)}), cached in its CACHE; .model: S3's (the
    library's blocks are written from S3's files: the same object when the disc is S3)"""

    def __init__(self, disc=None):
        self.disc = disc or DISC
        self.data = originals(self.disc)
        self.funcs, self.mods = {}, {}
        cache = folders(self.disc)[1]; os.makedirs(cache, exist_ok=True)
        for n, d in self.data.items():
            h = hashlib.md5(d).hexdigest()[:16]
            p = os.path.join(cache, f'{n}.json')
            js = json.load(open(p)) if os.path.exists(p) else None
            if not js or js.get('hash') != h or js.get('version') != VERSION:
                m = find_functions(d)
                fs = {}
                for e, f in m.funcs.items():
                    end = max([pc + 2 for pc in f['code']] + [a + s for a, s in f['lits'].items()])
                    fs[e] = dict(end=end, sig=signature(m, f['code']), size=2 * len(f['code']),
                                 code=sorted(f['code']), selfs=self_literals(m, f['code']))
                js = dict(hash=h, version=VERSION, funcs={f'{e:08X}': v for e, v in fs.items()})
                tmp = p + f'.{os.getpid()}.tmp'                 # whole, then in place: a process reading it
                with open(tmp, 'w') as fh: json.dump(js, fh)    # meanwhile never sees half of it (11 Nov 2026)
                try: os.replace(tmp, p)
                except OSError: os.remove(tmp)                  # held open elsewhere (Windows): the next run writes it
            self.funcs[n] = {int(e, 16): v for e, v in js['funcs'].items()}
        self.by_sig = collections.defaultdict(list)          # sig -> [(file, start)]
        for n, fs in self.funcs.items():
            for e, f in sorted(fs.items()): self.by_sig[f['sig']].append((n, e))
        self.model = self if self.disc == 'S3' else type(self)('S3')

    def copies(self, file, addr):
        f = self.funcs[file].get(addr)
        if not f: sys.exit(f'{file}: no function found at {addr:08X}')
        return self.by_sig[f['sig']]


# ---- the C sources ----------------------------------------------------------------------------------------------
LIB_RE = re.compile(r'^LIB\(\s*(X1\w+)\s*,\s*(0x[0-9A-Fa-f]+)\s*\)\s?(.*)$')
SYM_RE = re.compile(r'^LIBSYM\(\s*(X1\w+)\s*,\s*(0x[0-9A-Fa-f]+)\s*\)\s?(.*)$')
ORIG_RE = re.compile(r'^\s*ORIG\(\s*(0x[0-9A-Fa-f]+)\s*\)', re.M)
TAIL_OWN_RE = re.compile(r'^\s*TAIL\(\s*(0x[0-9A-Fa-f]+)\s*\)', re.M)     # a TAIL() line in a scene's own C
TAIL_RE = re.compile(r'^LIBTAIL\(\s*(X1\w+)\s*,\s*(0x[0-9A-Fa-f]+)\s*((?:,\s*\w+\s*)+)\)')


def _decl_name(text):
    """the declared name in `extern T *name;`, `extern T name[N];`, `extern void name(void);`"""
    t = re.sub(r'/\*.*?\*/|//.*', '', text).split('=')[0]
    t = re.split(r'[(\[;]', t.replace('(*', ' '))[0] if '(*' not in t else t.split('(*')[1].split(')')[0]
    ids = re.findall(r'[A-Za-z_]\w*', t)
    return ids[-1] if ids else None


def strip_attributes(text):
    """text without its __attribute__((...)) groups (a LIB line may carry one before the function's name)"""
    while '__attribute__' in text:
        k = text.index('__attribute__'); j = text.find('(', k)
        if j < 0: break
        depth, e = 0, j
        while e < len(text):
            depth += (text[e] == '(') - (text[e] == ')'); e += 1
            if not depth: break
        text = text[:k] + text[e:]
    return text


class Library:
    """lib*.c: prelude lines, LIB blocks and LIBSYM declarations: S3's (decomp/s3/scenes), and for another disc then
    its own (decomp/<disc>/scenes/lib*.c, whose LIB and LIBSYM lines name that disc's files). Each block and LIBSYM
    has the disc its model copy is on ('disc')."""

    def __init__(self, disc=None):
        self.disc = (disc or DISC).upper()
        self.parts, self.blocks, self.syms = [], [], []      # parts: ('text', file, line no, lines) / ('block', i)
        self.tails = []                                      # LIBTAIL lines (tails())
        only = [x.strip() for x in os.environ.get('SCENES_LIBS', '').split(',') if x.strip()]
        for d in ['S3'] + ([self.disc] if self.disc != 'S3' else []):
            self._read(d, disc_src(d), only)

    def _read(self, d, folder, only):
        for fn in sorted(f for f in os.listdir(folder) if f.startswith('lib') and f.endswith('.c')
                         and (not only or f in only)) if os.path.isdir(folder) else []:
            path = os.path.join(folder, fn)
            lines = open(path, encoding='utf-8').read().split('\n')
            i, text, start = 0, [], 1
            while i < len(lines):
                ln = lines[i]
                t = TAIL_RE.match(ln)
                if t:                                       # not in the sources: they stay as they were
                    self.tails.append(dict(disc=d, file=t.group(1) + '.BIN', addr=int(t.group(2), 16), path=path,
                                           line=i + 1, owners=re.findall(r'\w+', t.group(3))))
                    i += 1; continue
                m = LIB_RE.match(ln)
                s = SYM_RE.match(ln)
                if m:
                    if text: self.parts.append(('text', path, start, text)); text = []
                    j = i
                    while j < len(lines) and lines[j].rstrip() != '}': j += 1
                    if j == len(lines): sys.exit(f'{path}:{i + 1}: LIB block without a closing "}}" line')
                    body = [m.group(3)] + lines[i + 1:j + 1]
                    name = re.search(r'(\w+)\s*\(', strip_attributes(m.group(3) or lines[i + 1]))
                    self.blocks.append(dict(disc=d, file=m.group(1) + '.BIN', addr=int(m.group(2), 16), path=path,
                                            line=i + 1,
                                            body=body, name=name.group(1) if name else None))
                    self.parts.append(('block', len(self.blocks) - 1))
                    i = j + 1; start = i + 1
                    continue
                if s:
                    name = _decl_name(s.group(3))
                    if not name: sys.exit(f'{path}:{i + 1}: LIBSYM without a declared name')
                    self.syms.append(dict(disc=d, file=s.group(1) + '.BIN', addr=int(s.group(2), 16), name=name, path=path,
                                          line=i + 1, decl=s.group(3)))
                    ln = s.group(3)
                text.append(ln); i += 1
            if text: self.parts.append(('text', path, start, text))


def resolve(sc, lib, file):
    """for one scene file: {block index: [addresses of the copies compiled]}, {symbol: address}, [problems], [copies
    left original]. A copy that calls a function of another signature where the library calls one of its own (the
    file's variant of a shared caller) stays original: the C would call the wrong function there. A copy at an
    address the file's own C defines (ORIG) is left to that C. The blocks' model copies are S3's (sc.model); on
    another disc a copy whose variables don't line up as the model's (a LIBSYM at two addresses: another layout of
    the scene's variables) stays original too, where in S3 that is a problem (a LIBSYM missing in the library).
    A block of the disc's own library has its model on the disc, so in the model's file the model copy comes first;
    a copy whose variables don't line up as its model's stays original as above (S2 X1S2SRM1's twins, two copies
    each of four functions with two variables swapped). Its literals at a copy of an S3 block go through LIBSYMs, as
    a block's at another file's block do in S3."""
    port = sc.model is not sc
    reff = lambda b: (sc.model if b['disc'] == 'S3' else sc).funcs
    lib_at = {(b['disc'], b['file'], b['addr']): i for i, b in enumerate(lib.blocks)}
    lib_name = {b['name']: i for i, b in enumerate(lib.blocks)}
    sym_at = collections.defaultdict(list)
    for s in lib.syms: sym_at[(s['disc'], s['file'])].append(s)
    copies, problems = {}, []                                   # block -> every copy in this file
    for i, b in enumerate(lib.blocks):
        ref = reff(b)
        if b['file'] not in ref: problems.append(f'LIB {b["name"]}: no file {b["file"]}'); continue
        rf = ref[b['file']].get(b['addr'])
        if not rf: problems.append(f'LIB {b["name"]}: no function at {b["file"]}:{b["addr"]:08X}'); continue
        mine = [e for n, e in sc.by_sig[rf['sig']] if n == file]
        if mine: copies[i] = set(mine)
    own = own_addresses(file, sc.disc)
    present = {i: set(v) - own for i, v in copies.items() if set(v) - own}
    kept = []
    while True:
        syms, probs, drop, aliases = {}, [], set(), {}
        for i in sorted(present):
            b = lib.blocks[i]
            rsel = reff(b)[b['file']][b['addr']]['selfs']
            model = b['addr'] if port and b['disc'] == sc.disc and b['file'] == file else None   # a disc block's model
            for a in sorted(present[i], key=lambda x: (x != model, x)):
                local, calls, forced, why = {}, {}, {}, None
                for (_, vr), (_, vf) in zip(rsel, sc.funcs[file][a]['selfs']):
                    j = lib_at.get((b['disc'], b['file'], vr))
                    if j is not None:                           # a library function: one of its copies, or the
                        if j in copies:                         # file's own variant (no copy here) at that address
                            if vf not in copies[j]:             # (another function where the library has one of
                                forced.setdefault(lib.blocks[j]['name'], set()).add(vf)   # its copies: an alias)
                        else:
                            calls.setdefault(lib.blocks[j]['name'], set()).add(vf)
                        continue
                    best = None
                    for s in sym_at[(b['disc'], b['file'])]:
                        if 0 <= vr - s['addr'] < 0x100 and (best is None or s['addr'] > best['addr']): best = s
                    if best is None:
                        probs.append(f'{b["name"]} at {a:08X}: literal {vr:08X} in {b["file"]} has no LIB or LIBSYM'); continue
                    v = vf - (vr - best['addr'])
                    j = lib_name.get(best['name'])
                    if j is not None and vr == best['addr']:    # a LIBSYM naming a library function (written from
                        if j in copies:                         # another file): as a call to it above
                            if v not in copies[j]:
                                forced.setdefault(best['name'], set()).add(v)
                        else:
                            calls.setdefault(best['name'], set()).add(v)
                        continue
                    local.setdefault(best['name'], set()).add(v)
                # a copy whose names would bind otherwise than the file's other copies (10 Nov 2026, until then left
                # original): it calls another function where the library has one of its copies (S3 X1BTL311's
                # sc_start_waves), the file's own variant other than another copy's (twins: S2 X1BTL227's
                # sc_unit_figure_add), or, on another disc, its variables lie elsewhere than the other copies' (S1
                # X1A_RM01's twins on two tables). Such a copy gets its own alias for each of those names
                # (NAME__vADDR, at the copy's own address for it; source() declares it). Only a name the one copy
                # would need at two addresses keeps it original. In S3 a variable at two places stays a problem (a
                # LIBSYM missing from the library)
                mine_al = {}
                for k, vs in list(forced.items()) + list(calls.items()) + (list(local.items()) if port else []):
                    if len(vs) > 1:
                        why = why or f'{k} would be {" and ".join(f"{v:08X}" for v in sorted(vs))} in this one copy'
                if why:
                    drop.add((i, a, why)); continue
                for k, vs in forced.items(): mine_al[k] = min(vs)
                for k, vs in calls.items():
                    if k in syms and syms[k] != min(vs): mine_al[k] = min(vs)
                    else: syms.setdefault(k, min(vs))
                for k, vs in local.items():
                    for v in vs:
                        if port and k in syms and syms[k] != v: mine_al[k] = v
                        elif syms.setdefault(k, v) != v:
                            probs.append(f'{k}: {syms[k]:08X} and {v:08X} ({b["name"]} at {a:08X})')
                if mine_al: aliases[(i, a)] = mine_al
        if not drop: break
        for i, a, why in drop:
            present[i].discard(a)
            kept.append(f'{lib.blocks[i]["name"]} at {a:08X} left original: {why}')
            if not present[i]: del present[i]
    # two blocks of one signature, told apart only by an address they use (sc_unit_figure_add and _remove, which call
    # two scene functions): where the loop above couldn't tell them apart (a file with one copy, X1KANSHO), the copy
    # is linked once, as the first block; the other's name goes to the same address below (there both line up to the
    # same literals, so they do the same). A copy two blocks could link goes to one that needs no alias for it
    # (resolve()'s aliases would let the other block call its twin's helper under its own helper's name)
    claimed = collections.defaultdict(list)
    for i in sorted(present):
        for a in sorted(present[i]): claimed[a].append(i)
    for a, bs in claimed.items():
        keep = next((i for i in bs if (i, a) not in aliases), bs[0])
        for i in bs:
            if i != keep: present[i].discard(a)
    present = {i: v for i, v in present.items() if v}
    for i in copies:                                            # every copy left original: calls by name go to one
        if i not in present: syms.setdefault(lib.blocks[i]['name'], min(copies[i]))
    linked = {a for v in present.values() for a in v}           # twins: another block links the copy after all
    kept = [k for k in kept if int(k.split(' at ')[1][:8], 16) not in linked]
    COPY_ALIASES[(sc.disc, file)] = {a: al for (i, a), al in aliases.items() if a in present.get(i, ())}
    for a, al in COPY_ALIASES[(sc.disc, file)].items():
        for k, v in al.items(): syms[f'{k}__v{a:08X}'] = v
    return {i: sorted(v) for i, v in present.items()}, syms, problems + sorted(set(probs)), kept


# (disc, file) -> {copy address: {name: its own address}}: the aliases resolve() gave copies that bind names otherwise
# than the file's other copies (source() declares them; the linker gets NAME__vADDR in syms)
COPY_ALIASES = {}


def tails(sc, lib, file, present):
    """the file's copies of the library's LIBTAIL functions that the C covers: every copy of their owner functions
    in the file is linked (present, from resolve()), and nothing else in the file refers into them (no word naming
    an address inside one, no branch or mova into one from code that isn't an owner's); and the TAIL() lines of the
    file's own C (10 Nov 2026: S3 X1DREAM's two far blocks of 0x0605E714, entered only by its long jumps, whose C does
    their work), which its author vouches for"""
    funcs, d = sc.funcs[file], sc.data[file]
    p = own_source(file, sc.disc)
    out = {a for a in map(lambda x: int(x, 16), TAIL_OWN_RE.findall(open(p, encoding='utf-8').read()) if p else [])
           if a in funcs}
    by_name = {b['name']: i for i, b in enumerate(lib.blocks)}
    sig_of = lambda disc, f, a: (sc.model if disc == 'S3' else sc).funcs.get(f, {}).get(a, {}).get('sig')
    for t in lib.tails:
        s = sig_of(t['disc'], t['file'], t['addr'])
        if s is None: sys.exit(f'{t["path"]}:{t["line"]}: LIBTAIL: no function at {t["file"]}:{t["addr"]:08X}')
        cs = [a for a, f in funcs.items() if f['sig'] == s]
        if not cs: continue
        owners, linked = set(), set()
        for n in t['owners']:
            if n not in by_name: sys.exit(f'{t["path"]}:{t["line"]}: LIBTAIL: no LIB function {n}')
            i = by_name[n]; b = lib.blocks[i]
            bs = sig_of(b['disc'], b['file'], b['addr'])
            owners |= {a for a, f in funcs.items() if f['sig'] == bs}
            linked |= set(present.get(i, ()))
        if not owners or not owners <= linked: continue
        words = [struct.unpack_from('>I', d, o)[0] for o in range(0, len(d) - 3, 2)]
        for a in cs:
            e = funcs[a]['end']
            if any(a <= v < e for v in words): continue
            targets = [disasm.decode(struct.unpack_from('>H', d, pc - BASE)[0], pc).target
                       for s2, f in funcs.items() if s2 not in owners for pc in f['code'] if not a <= pc < e]
            if not any(tg is not None and a <= tg < e for tg in targets): out.add(a)
    return out


def own_source(file, disc=None):
    """decomp/s3/scenes/x1<name>.c (another disc's: decomp/<disc>/scenes), unless SCENES_OWN names the files to take
    (comma-separated, or none)"""
    p = os.path.join(disc_src(disc or DISC), file[:-4].lower() + '.c')
    only = os.environ.get('SCENES_OWN')
    if only is not None and os.path.basename(p) not in [x.strip() for x in only.split(',')]: return None
    return p if os.path.exists(p) else None


HAND_RE = re.compile(r'(?<![A-Za-z0-9_])OPT_([A-Z0-9_]+)(?![A-Za-z0-9_])|^[ \t]*(DATA_AT)\(', re.M)   # #if lines and inline tests


def hand_blocks(text):
    """the hand-written blocks in a scene file's C that no tool regenerates: the options its #if lines test (OPT_X),
    and DATA_AT (a data patch) -> sorted names"""
    return sorted({('OPT_' + m.group(1)) if m.group(1) else m.group(2) for m in HAND_RE.finditer(text)})


def guard_hand_blocks(path, force=False, text=None):
    """exit when a tool is about to overwrite PATH (or take TEXT's parts out of it) and the file now holds hand-written
    option blocks (hand_blocks): they would be lost without a trace (13 Nov 2026). force: --force, the caller's choice"""
    if force or not os.path.isfile(path): return
    found = hand_blocks(open(path, encoding='utf-8', errors='replace').read() if text is None else text)
    if found:
        sys.exit(f'{path}: refusing to overwrite; it holds hand-written blocks ({", ".join(found)}) that a regenerated file '
                 'would lose. Merge them by hand, or pass --force to overwrite anyway.')


COND_RE = re.compile(r'\s*#\s*(ifdef|ifndef|if|else|endif)\b[ \t]*(!?)[ \t]*(?:defined[ \t]*\(?[ \t]*)?(OPT_[A-Z0-9_]+)?[ \t]*\)?[ \t]*(?:/\*.*)?$')


def active_text(text):
    """TEXT without the lines of the '#if OPT_X' / '#if !OPT_X' / '#ifdef OPT_X' blocks that the build's switches leave
    out (-DOPT_X[=N] in HYBRID_EXTRA_CFLAGS, else 0 as options.h defaults), so that an own function an option adds
    (FIX_CARRY_ITEM_SHIFT's X1DREAM copy of a library function) takes the library copy's place only with the option on
    (23 Nov 2026). Any other condition counts as true."""
    on = {m.group(1): m.group(2) or '1'
          for m in re.finditer(r'-DOPT_([A-Z0-9_]+)(?:=(\w+))?', os.environ.get('HYBRID_EXTRA_CFLAGS', ''))}
    out, stack = [], []                          # per open block: [this branch is active, the condition is an option's]
    for ln in text.split('\n'):
        d = re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b', ln)
        if d:
            kw = d.group(1)
            if kw in ('if', 'ifdef', 'ifndef'):
                m = COND_RE.match(ln)
                name = m.group(3) if m else None
                if name:
                    val = on.get(name[4:], '0') not in ('0', '')
                    if (m.group(2) == '!') != (kw == 'ifndef'): val = not val
                    stack.append([val, True])
                else:
                    stack.append([True, False])
            elif kw == 'elif' and stack:
                stack[-1][1] = False                 # (not evaluated: the branch counts as active)
                stack[-1][0] = True
            elif kw == 'else' and stack and stack[-1][1]:
                stack[-1][0] = not stack[-1][0]
            elif kw == 'endif' and stack:
                stack.pop()
            out.append(ln)
            continue
        out.append(ln if all(x[0] for x in stack) else '')
    return '\n'.join(out)


def own_addresses(file, disc=None):
    """the addresses a file's own C defines (its ORIG() lines; those inside an option's block only with the option on)"""
    p = own_source(file, disc)
    return {int(x, 16) for x in ORIG_RE.findall(active_text(open(p, encoding='utf-8').read()))} if p else set()


def alias_decl(lib, name):
    """a declaration of name, written with the alias #define in force (source()): the LIBSYM's own, or the library
    function's prototype"""
    for s in lib.syms:
        if s['name'] == name: return s['decl']
    for b in lib.blocks:
        if b['name'] == name: return 'extern ' + ' '.join(b['body']).split('{')[0].strip() + ';'
    sys.exit(f'alias for {name}: no LIBSYM or library function of that name')


def source(sc, lib, file, present):
    """the generated C of one file: the library prelude and present blocks (LIB -> ORIG), the scene's own C, ENTRY()
    for the other function starts, MIDDLE() for the hybrid finder's false starts inside functions"""
    out = [f'/* {file}: generated by tools/decomp/scenes.py from decomp/s3/scenes; do not edit */']
    for p in lib.parts:
        if p[0] == 'text':
            _, path, line, text = p
            out.append(f'#line {line} "{path}"'.replace('\\', '/')); out += text
        elif p[1] not in present:                          # its prototype: a present block may call it (the
            b = lib.blocks[p[1]]                            # file's own variant then, at the address resolve() gave)
            proto = ' '.join(b['body']).split('{')[0].strip()
            out.append(f'#line {b["line"]} "{b["path"]}"'.replace('\\', '/'))
            out.append(f'extern {proto};')
        else:
            b = lib.blocks[p[1]]
            for k, a in enumerate(sorted(present[p[1]])):
                body = list(b['body'])
                if k: body[0] = re.sub(r'\b%s\s*\(' % re.escape(b['name']), f'{b["name"]}__{a:08X}(', body[0], count=1)
                al = COPY_ALIASES.get((sc.disc, file), {}).get(a, {})
                for name in sorted(al):                         # resolve()'s aliases: the name bound to this copy's
                    out.append(f'#define {name} {name}__v{a:08X}')   # own address, declared as the name is
                    out.append(alias_decl(lib, name))
                out.append(f'#line {b["line"]} "{b["path"]}"'.replace('\\', '/'))
                out.append(f'ORIG(0x{a:08X}) ' + body[0]); out += body[1:]
                for name in sorted(al): out.append(f'#undef {name}')
    own = own_source(file, sc.disc)
    if own:
        out.append(f'#line 1 "{own}"'.replace('\\', '/'))
        out += open(own, encoding='utf-8').read().split('\n')
    text = '\n'.join(out)
    orig = {int(x, 16) for x in re.findall(r'ORIG\((0x[0-9A-Fa-f]+)\)', active_text(text))}
    mine = sc.funcs[file]
    out.append('/* the file\'s other functions, so that slots end where they start */')
    out += [f'ENTRY(0x{e:08X})' for e in sorted(mine) if e not in orig]
    own_tails = {int(x, 16) for x in TAIL_OWN_RE.findall(text)}                 # (the own C's are in the text)
    out += [f'TAIL(0x{e:08X})' for e in sorted(tails(sc, lib, file, present)) if e not in orig | own_tails]   # sf3.h
    m = disasm.Module(sc.data[file], BASE); found = m.find_functions()
    inside = {}
    for e, f in mine.items():
        for pc in f['code']:
            if pc != e: inside[pc] = e
    false = sorted(a for a in found if a not in mine and a in inside)
    if false: out += [f'MIDDLE(0x{a:08X})' for a in false]
    return '\n'.join(out) + '\n'


def _build_one(sc, lib, file, report):
    """one scene file's build (hybrid.build of its generated C) -> (file, messages to print, hybrid's report lines, bad,
    built). Nothing is shared between files but the read-only analysis, so files build in any order or at once"""
    import hybrid
    msgs = []
    present, syms, problems, kept = resolve(sc, lib, file)
    for k in kept: msgs.append(f'{file}: {k}')
    own = own_source(file, sc.disc)
    if problems:
        msgs.append(f'{file}: not built:\n  ' + '\n  '.join(problems))
        return file, msgs, [], True, False
    if not present and not own:
        return file, msgs, [], False, False
    c = os.path.join(OUT, 'src', file[:-4] + '.c')
    open(c, 'w', encoding='utf-8', newline='\n').write(aligned_syms(source(sc, lib, file, present), syms))
    log = io.StringIO()
    args = (os.path.join(ORIGINALS, file), BASE, c, os.path.join(OUT, file), os.path.join(OUT, file + '.txt') if report else None,
            OVL)
    kw = dict(includes=[SRC], syms={'_' + k: v for k, v in syms.items()},      # sh-elf C names carry a leading _
              pack=PACK, pack_keep=PACK)
    try:
        with contextlib.redirect_stdout(log):
            hybrid.build(*args, **kw)
    except SystemExit as e:
        # (sync4b, 27 Nov 2026) --pack-keep's refusal (a function carrying switch code finds no place in its file: S1
        # X1BTL115's f_0605E7D4 with the Synchronology's cut) fails this file alone (a worker's exit stopped the whole
        # build, leaving later files unbuilt), and the refused build is made again with its report (HYBRID_REFUSAL_REPORT:
        # the slots and C sizes, no placement), from which relink.py links the file; no packed file is written
        msgs += log.getvalue().splitlines() + [str(e)]
        if PACK and report and 'carries build option code' in str(e) and not os.environ.get('HYBRID_REFUSAL_REPORT'):
            os.environ['HYBRID_REFUSAL_REPORT'] = '1'
            try:
                with contextlib.redirect_stdout(io.StringIO()):
                    hybrid.build(*args, **kw)
            except SystemExit:
                pass
            finally:
                del os.environ['HYBRID_REFUSAL_REPORT']
        return file, msgs, [], True, False
    return file, msgs, log.getvalue().splitlines(), False, True


STATE = ('DISC', 'ORIGINALS', 'OUT', 'CACHE', 'SRC', 'SRCS', 'PACK')     # the module's settings a worker takes over
_W = {}                                                                  # a worker's own: its Scenes, Library, report


def _worker_init(state, report):
    """a pool worker (parjobs.py): the parent's settings, and the disc's analysis and library loaded once"""
    globals().update(state)
    _W.update(sc=Scenes(), lib=Library(), report=report)


def _worker_build(file):
    return _build_one(_W['sc'], _W['lib'], file, _W['report'])


def build(files, report=True, parallel=False):
    """PARALLEL (the command line's `build`, 24 Nov 2026): the files build in SF3_BUILD_JOBS worker processes (parjobs.py),
    their messages and the summary printed in file order as one at a time would"""
    sc = Scenes()
    os.makedirs(os.path.join(OUT, 'src'), exist_ok=True)
    bad = n = done = moved = 0
    over, held = [], []
    names = list(files or sorted(sc.data))
    for file in names:
        if file not in sc.data: sys.exit(f'{file}: no such scene file on {sc.disc}')
    import parjobs
    if parallel and parjobs.jobs() > 1:
        import importlib
        me = importlib.import_module('scenes')          # (run as a script, this file is __main__: the workers import it by name)
        results = parjobs.map_ordered(me._worker_build, names, me._worker_init, ({k: globals()[k] for k in STATE}, report),
                                      what=f'{sc.disc} scene files', cost=lambda f: len(sc.data[f]))
    else:
        lib = Library()
        results = (_build_one(sc, lib, file, report) for file in names)
    for file, msgs, rep, is_bad, built in results:
        for m in msgs: print(m)
        bad += is_bad
        if not built: continue
        n += 1; done += sum('-> kept original' not in r for r in rep[1:])
        over += [f'{file} {r.split()[0]} {r.split()[-3]}' for r in rep[1:] if 'overflow' in r]
        held += [f'{file} {r.split()[0]} C {r.split()[4]} slot {r.split()[2]}' for r in rep[1:] if '-> kept original' in r]
        moved += sum('-> moved' in r for r in rep[1:])
    print(f'{n} files built, {done} functions in C, ' + (f'{moved} moved within their file, {len(held)} kept original'
                                                         if PACK else f'{len(over)} in the overflow area')
          + (':' if over or held else ''))
    for o in (over + held)[:40]: print('  ' + o)
    if bad: sys.exit(f'{bad} files not built')


ARRAY_DECL = re.compile(r'^\s*(?:LIBSYM\([^)]*\)\s*)?extern\s+u8\s+(\w+)\s*\[\s*\]\s*;', re.M)


def aligned_syms(text, syms):
    """the generated source with each variable it declares `extern u8 NAME[];` declared first with the alignment its
    address in this file has (4 or 2). Declared as bytes, a 32-bit read through it, *(volatile u32 *)&NAME, compiled
    to four byte loads and shifts (6 Nov 2026, S1 X1MY_BAR 0x060605E8: 784 bytes of C for a 292-byte slot), and could
    tear where an interrupt writes the variable between them; the address is the linker's (syms), so the alignment
    told is the true one. Names declared with any other type anywhere in the text are left alone."""
    names = set(ARRAY_DECL.findall(text))
    other = {m.group(1) for m in re.finditer(r'\bextern\b[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;', text)
             if not ARRAY_DECL.match(m.group(0))}
    lines = []
    for n in sorted(names - other):
        a = syms.get(n)
        if a is None: continue
        al = 4 if a % 4 == 0 else 2 if a % 2 == 0 else 0
        if al: lines.append(f'extern u8 {n}[] __attribute__((aligned({al})));')
    if not lines: return text
    m = ARRAY_DECL.search(text)
    k = text.rfind('\n', 0, m.start()) + 1
    return text[:k] + '/* the declared variables\' alignment at their addresses (scenes.py aligned_syms) */\n' + \
        '\n'.join(lines) + '\n' + text[k:]


def scan():
    sc = Scenes()
    lib = Library()
    covered = block_sigs(sc, lib)
    nfiles = {s: len({n for n, _ in L}) for s, L in sc.by_sig.items()}
    rows = sorted(((nfiles[s], s, L) for s, L in sc.by_sig.items() if nfiles[s] > 1), key=lambda r: (-r[0], r[2][0]))
    out = [f'{len(sc.data)} files, {sum(len(f) for f in sc.funcs.values())} functions, {len(sc.by_sig)} signatures; '
           f'{sum(1 for s in sc.by_sig if nfiles[s] > 1)} shared by 2+ files', '',
           'files  size  copies  in C  signature     first copy']
    for n, s, L in rows:
        f, e = L[0]
        out.append(f'{n:5d} {sc.funcs[f][e]["size"]:5d} {len(L):7d}  {"yes" if s in covered else "   "}  {s}  {f}:{e:08X}')
    os.makedirs(OUT, exist_ok=True)
    open(os.path.join(OUT, 'scan.txt'), 'w', newline='\n').write('\n'.join(out) + '\n')
    print('\n'.join(out[:3]), f'\n-> {os.path.join(OUT, "scan.txt")}')


def built_copies(file, out=None):
    """{address: (C bytes, where they are)} of a built hybrid's replaced functions, from its report (OUT/<FILE>.txt):
    in the slot, or in the overflow area"""
    out = out or OUT
    hyb = open(os.path.join(out, file), 'rb').read()
    p = os.path.join(out, file + '.ovl')
    ovl = open(p, 'rb').read()[8:] if os.path.exists(p) else b''            # 'OVL1', its address (OVL), the code
    res = {}
    for ln in open(os.path.join(out, file + '.txt'), encoding='utf-8').read().splitlines()[1:]:
        m = re.match(r'([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+\S+(?:\s+-> overflow ([0-9A-F]{8}))?', ln)
        if not m: continue
        a, n = int(m.group(1), 16), int(m.group(3))
        at = int(m.group(4), 16) if m.group(4) else a
        res[a] = (ovl[at - OVL:at - OVL + n] if m.group(4) else hyb[a - BASE:a - BASE + n], at)
    return res


def links(files):
    """every library copy's C against the copy it was written from, word by word: each 32-bit word inside the scene
    area must be the same object in both files, as the two originals' literals line up (that symbol's address in
    each file, plus the same offset), or the copy's own address. Catches what the tests can miss: a LIBSYM resolved
    to the wrong variable in one file, or an address of one file written into the C as a number. A copy GCC compiled
    otherwise (another size; the same size with other instructions, where a callee the file's C defines changes the
    registers it keeps: S1 X1BTL128's sc_obj_wait_script) is listed and left to the tests. On another disc the copy
    it was written from is S3's, as S3's build has it (SCENES_MODEL_OUT, default S3's OUT); where that build has no
    such copy (the model left to its file's own C, or not built), the block's first copy on this disc."""
    sc, lib = Scenes(), Library()
    spans = collections.defaultdict(list)                    # (disc, file) -> [(start, end, block)]: slots and overflow
    def linked(s, file, out):                                # {block: [(file, addr, C bytes, at)]} of a built file
        got = collections.defaultdict(list)
        if not os.path.exists(os.path.join(out, file + '.txt')): return got
        present = resolve(s, lib, file)[0]
        built = built_copies(file, out)
        for i, addrs in present.items():
            for a in addrs:
                if a not in built: continue
                c, at = built[a]
                got[i].append((file, a, c, at))
                spans[(s.disc, file)].append((a, s.funcs[file][a]['end'], i))
                if at != a: spans[(s.disc, file)].append((at, at + len(c), i))
        return got
    copies = collections.defaultdict(list)                   # block -> [(file, addr, C bytes, at)]
    for file in files or sorted(sc.data):
        for i, cs in linked(sc, file, OUT).items(): copies[i] += cs
    models = {}                                              # another disc: the model files as S3's build has them
    if sc.model is not sc:
        model_out = os.environ.get('SCENES_MODEL_OUT') or S3_OUT
        for f in sorted({lib.blocks[i]['file'] for i in copies if lib.blocks[i]['disc'] == 'S3'}):
            models[f] = linked(sc.model, f, model_out)
    def obj(key, v):                                         # (block, offset) of an address inside a library copy
        return next(((i, v - s) for s, e, i in spans[key] if s <= v < e), None)
    word = lambda c, o: struct.unpack_from('>I', c, o)[0] if o + 4 <= len(c) else None
    bad, other, n, alone = [], [], 0, set()
    for i, cs in sorted(copies.items()):
        b = lib.blocks[i]
        if sc.model is sc or b['disc'] != 'S3':               # S3, or a block of the disc's own library
            ref, rs = next((c for c in cs if c[:2] == (b['file'], b['addr'])), cs[0]), sc
        else:
            m = [c for c in models[b['file']].get(i, ()) if c[1] == b['addr']]
            ref, rs = (m[0], sc.model) if m else (cs[0], sc)
            if not m: alone.add(i)
        rf, ra, rc, rat = ref
        rsel = rs.funcs[rf][ra]['selfs']
        for f, a, c, at in cs:
            if rs is sc and (f, a) == (rf, ra): continue
            n += 1
            if len(c) != len(rc) or (at - rat) % 4:              # compiled otherwise (a callee inlined in one file):
                other.append(f'{b["name"]}: {f}:{a:08X} C is {len(c)} bytes at {at:08X}, '   # left to the tests
                             f'{rf}:{ra:08X} {len(rc)} at {rat:08X}')
                continue
            pairs = list(zip((v for _, v in rsel), (v for _, v in sc.funcs[f][a]['selfs'])))
            addrish = lambda v: BASE <= v < AREA_END or OVL <= v < OVL + 0x100000
            odd = next((o for o in range((-rat) % 4, len(rc) - 3, 4) if word(rc, o) != word(c, o)
                        and not addrish(word(rc, o)) and not addrish(word(c, o))), None)
            if odd is not None:                                  # the same size, other instructions (the callees the
                other.append(f'{b["name"]}: {f}:{a:08X} C has other instructions than '    # file's C defines
                             f'{rf}:{ra:08X} (+{odd:X}): left to the tests')     # change GCC's register use)
                continue
            for o in range((-rat) % 4, len(rc) - 3, 4):
                x, y = word(rc, o), word(c, o)
                inside = BASE <= x < AREA_END or x != y and OVL <= x < OVL + 0x100000   # (code can look like one)
                if x == y and not inside: continue
                # a library function, in its slot or overflow code (itself; another; one of twins called by name)
                if inside and obj((rs.disc, rf), x) is not None and obj((rs.disc, rf), x) == obj((sc.disc, f), y): continue
                # a variable: where the originals' closest literal below it lines up, at the same offset (an array's
                # end, a field), or one just above (the C loads an array, the original its element: sc_prop_ang + 2;
                # 10 Nov 2026: up to 0x100 above, as scene_pipe's symbols, where GCC bases a struct's fields on its
                # start: the fixers' asm pins only held GCC to the original's literal)
                below = [(vr, vf) for vr, vf in pairs if vr <= x]
                top = max((vr for vr, _ in below), default=None)
                above = [(vr, vf) for vr, vf in pairs if x < vr < x + 0x100]
                low = min((vr for vr, _ in above), default=None)
                if BASE <= x < AREA_END and any(L and all(x - vr == y - vf for vr, vf in L if vr == k)
                                                for L, k in ((below, top), (above, low))): continue
                near = [(vr, vf) for vr, vf in below if x - vr < 0x100]
                where_ = f'{rs.disc} ' if rs is not sc else ''
                bad.append(f'{b["name"]}: {f}:{a:08X} +{o:X}: {y:08X} where {where_}{rf}:{ra:08X} has {x:08X}'
                           + (f' (originals: {", ".join(f"{vr:08X}->{vf:08X}" for vr, vf in near)})' if near else ''))
    for x in bad: print(x)
    for x in other: print(x)
    # the copies left to the tests, for scene_test --own to test where they are (FILE ADDR a line): it tests a
    # shared block in one file only, and the base library's copies not at all (5 Nov 2026)
    try:
        lines = sorted({m.group(1) + ' ' + m.group(2) for x in other
                        for m in [re.search(r': (X1\w+\.BIN):([0-9A-F]{8}) C ', x)] if m})
        open(os.path.join(OUT, 'links_other.txt'), 'w', encoding='utf-8', newline='\n').write(''.join(l + '\n' for l in lines))
    except OSError:
        pass
    if sc.model is not sc:
        own = sum(1 for i in copies if lib.blocks[i]['disc'] != 'S3')
        print(f'{len(copies) - len(alone) - own} functions checked against S3\'s model copy, {len(alone)} against their '
              f'first copy on {sc.disc} (no model built as the block for S3), {own} of {sc.disc}\'s own library against '
              f'their model copy')
    print(f'{n} library copies checked against the copy they were written from ({len(copies)} functions), '
          f'{len(bad)} problems, {len(other)} compiled to another size (left to the tests)')
    return bad


def block_sigs(sc, lib):
    """the signatures of the library blocks' model copies (S3's, and the disc's own library's on the disc)"""
    out = set()
    for b in lib.blocks:
        fs = (sc.model if b['disc'] == 'S3' else sc).funcs
        if b['addr'] in fs.get(b['file'], {}): out.add(fs[b['file']][b['addr']]['sig'])
    return out


def s3_own(s3, lib):
    """{signature: (file, address)} of S3's functions (s3: S3's Scenes) that are in C only as a scene's own (an ORIG
    in x1<name>.c, no library block), the first such copy"""
    blocks = {s3.funcs[b['file']][b['addr']]['sig'] for b in lib.blocks
              if b['disc'] == 'S3' and b['file'] in s3.funcs and b['addr'] in s3.funcs[b['file']]}
    out = {}
    for f in sorted(s3.funcs):
        for a in sorted(own_addresses(f, 'S3')):
            g = s3.funcs[f].get(a)
            if g and g['sig'] not in blocks: out.setdefault(g['sig'], (f, a))
    return out


def cover(files):
    """per file and in all: functions and code bytes in C (linked to a library block; the file's own C), library
    copies left original, and the rest: on another disc, those whose only C is an S3 scene's own function (a
    candidate for the library) or that match S3 code not in C, and those S3 hasn't -> OUT/cover.txt (and the
    candidates, most copies first, OUT/cover_s3own.txt)"""
    sc, lib = Scenes(), Library()
    s3 = sc.model
    s3sigs = set(s3.by_sig)
    own3 = s3_own(s3, lib) if sc.model is not sc else {}
    kinds = ('lib', 'own', 'kept', 's3own', 's3', 'none')
    total = {k: [0, 0] for k in kinds}
    rows, cands = [], collections.defaultdict(list)
    blocks = block_sigs(sc, lib)
    for file in files or sorted(sc.data):
        present, _, problems, _ = resolve(sc, lib, file)
        linked = {a for v in present.values() for a in v} | tails(sc, lib, file, present)   # a tail: its owners' C
        own = own_addresses(file, sc.disc)
        per = {k: [0, 0] for k in kinds}
        for a, f in sc.funcs[file].items():
            k = ('lib' if a in linked else 'own' if a in own else 'kept' if f['sig'] in blocks
                 else 's3own' if f['sig'] in own3 else 's3' if sc.model is not sc and f['sig'] in s3sigs else 'none')
            per[k][0] += 1; per[k][1] += f['size']
            if k == 's3own': cands[f['sig']].append((file, a))
        for k in kinds:
            total[k][0] += per[k][0]; total[k][1] += per[k][1]
        rows.append((file, per, len(problems)))
    head = ('in C: library blocks linked, own C; left original: library copies (variants, problems), S3 own C only, '
            'matching S3 code not in C, the rest')
    fmt = lambda per: '  '.join(f'{k} {per[k][0]:5d} {per[k][1]:7d}' for k in kinds)
    nf, nb = sum(v[0] for v in total.values()), sum(v[1] for v in total.values())
    inc = total['lib'][1] + total['own'][1]
    summary = (f'{sc.disc}: {len(rows)} files, {nf} functions ({nb} code bytes); in C {total["lib"][0] + total["own"][0]} '
               f'({inc} bytes, {100 * inc / max(nb, 1):.1f}%): library {total["lib"][0]} ({total["lib"][1]} bytes), own '
               f'{total["own"][0]}; left original: library copies {total["kept"][0]} ({total["kept"][1]}), S3 own C only '
               f'{total["s3own"][0]} ({total["s3own"][1]}), other S3 code {total["s3"][0]} ({total["s3"][1]}), '
               f'the rest {total["none"][0]} ({total["none"][1]})')
    out = [summary, head, ''] + [f'{f:14s} {fmt(per)}' + (f'  ({p} problems)' if p else '') for f, per, p in rows]
    os.makedirs(OUT, exist_ok=True)
    open(os.path.join(OUT, 'cover.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    if cands:
        lines = ['copies files  size  S3 own function    copies on ' + sc.disc]
        for s, L in sorted(cands.items(), key=lambda kv: (-len(kv[1]), own3[kv[0]])):
            f, a = own3[s]
            lines.append(f'{len(L):6d} {len({n for n, _ in L}):5d} {s3.funcs[f][a]["size"]:5d}  {f}:{a:08X}  '
                         + ' '.join(f'{n[:-4]}:{e:08X}' for n, e in L[:6]) + (' ...' if len(L) > 6 else ''))
        open(os.path.join(OUT, 'cover_s3own.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print(summary, f'\n-> {os.path.join(OUT, "cover.txt")}')


def where(arg):
    sc, lib = Scenes(), Library()
    if ':' in arg:
        f, a = arg.split(':'); f = f if f.endswith('.BIN') else f + '.BIN'; a = int(a, 16)
        L = sc.copies(f, a)
    else:
        b = next((b for b in lib.blocks if b['name'] == arg), None)
        if not b: sys.exit(f'no LIB function {arg}')
        f, a = b['file'], b['addr']
        L = sc.copies(f, a) if sc.model is sc or b['disc'] != 'S3' else sc.by_sig[sc.model.funcs[f][a]['sig']]
        if sc.model is not sc and b['disc'] == 'S3': f = f'S3 {f}'
    print(f'{f}:{a:08X}: {len(L)} copies in {len({n for n, _ in L})} files' + (f' of {sc.disc}' if sc.model is not sc else ''))
    for n, e in L: print(f'  {n:14s} {e:08X}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['scan', 'build', 'where', 'links', 'cover'])
    ap.add_argument('args', nargs='*')
    ap.add_argument('--disc', help=f'the scene files of {", ".join(DISCS)} (default S3, or SCENES_DISC)')
    ap.add_argument('--pack', action='store_true', help='build: no overflow area (PACK; or SCENES_PACK=1)')
    a = ap.parse_args()
    if a.disc: set_disc(a.disc)
    if a.pack:
        global PACK
        PACK = True
    names = [x if x.endswith('.BIN') else x + '.BIN' for x in a.args]
    if a.cmd == 'scan': scan()
    elif a.cmd == 'build' and os.environ.get('SF3_DATA_ONLY') == '1':      # (dataonly.py: the originals stand for the builds)
        os.makedirs(OUT, exist_ok=True)
        orig = originals(DISC)
        for n in (names or sorted(orig)):
            if n not in orig: sys.exit(f'{n}: no such scene file on {DISC}')
            open(os.path.join(OUT, n), 'wb').write(orig[n])
        print(f'{len(names or orig)} files built, 0 functions in C, 0 moved within their file, 0 kept original (data-only stand-ins: the originals)')
    elif a.cmd == 'build': build(names, parallel=True)
    elif a.cmd == 'links': sys.exit(1 if links(names) else 0)
    elif a.cmd == 'cover': cover(names)
    else:
        for x in a.args: where(x)           # (8 Dec 2026) several at once: fitcheck's scene list asks for every LIB function a switch is in


if os.environ.get('SCENES_DISC'): set_disc(os.environ['SCENES_DISC'])

if __name__ == '__main__':
    main()
