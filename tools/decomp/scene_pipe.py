"""A scene file's own functions from Ghidra's drafts to tested C without an agent: drafted (tools/decomp/ghidra2c.py),
built and tested in a staging area, those that pass merged into decomp/s3/scenes, a packet left for each that doesn't.

    python -I tools/decomp/scene_pipe.py FILE [FILE...] [--jobs 1] [--only ADDR,...] [--no-merge] [--frames 400]
                                         [--max-calls 5] [--states 3] [--partners 2] [--no-captures] [--build-only]

FILE: an X1*.BIN name (.BIN may be left out). One summary line per file here; the details in STAGE/<FILE>/pipe.log
(STAGE is Work/decomp_build/S3/scenes_pipe). Per file:

1. To do: the file's lines in the batches (Work/decomp_build/S3/scenes/batches/scn_*.txt: OWN, and the PAIR and LIB
   functions a batch writes from its alphabetically first file) not in C yet: no ORIG in decomp/s3/scenes/x1<name>.c
   and no LIB block in any lib*.c with their signature. --only: those addresses alone.
2. Drafts from Ghidra's export (Work/decomp/full/S3SC2/<FILE>): f_<start>, else f_<start+2> when the start is a
   register push (Ghidra took it for a branch's delay slot: the same function), else FUN_<start>. Before ghidra2c's
   conversion (Original.prepare): the function named f_<start>, FUN_ names in the scene area f_ names; PTR_ words and
   DAT_ reads inside code (literal pools, which the hybrid overwrites) folded to their values; the other DAT_ globals
   made memory accesses here (a pointer global by the size of the first access through it in the disassembly, else
   Ghidra's cast; a scalar by its access size, displacements and register arithmetic followed; ghidra2c would read
   most such pointers' elements as u32, fields as bytes, and take x * DAT_y for a pointer); calls of SHC's
   shift helpers (1ST 0x06020DC0-0x06020E0C, the result in r4) made shifts; extraout_r0 (r0 a call left) taken from
   the nearest call before each use; and when a stack local's address is taken, Ghidra's stack locals laid out at
   their offsets in one buffer (Ghidra splits vectors into scalars). A packet's .c (step 6) that differs from the
   draft written there replaces the draft (a fixer's version).
   OWN functions become ORIG() functions of x1<name>.c (Ghidra's names and ghidra.h types, as ghidra2c writes them).
   PAIR/LIB ones become LIB blocks of decomp/s3/scenes/lib_scnpipe.c, the pipeline's own lib file: named
   sc_<name>_<ADDR>; every in-file address through a LIBSYM (one some lib file declares at it or up to 0x100 below,
   else a new scs_<name>_<ADDR>, declared for each of the function's literals); Ghidra's types with a gh_ prefix
   (ghidra.h's own names would reach every file compiled after it); its blocks sit between a diagnostic push and pop.
   A lib file written later must reuse lib_scnpipe.c's LIBSYM names for the same addresses (the first declared wins).
3. Build: scene.h, ghidra.h and the lib files (those SCENES_LIBS names if set, else all; lib_scnpipe.c with the new
   blocks) copied to STAGE/<FILE>/c with x1<name>.c and the drafts appended, built by scenes.py into STAGE/<FILE>/out:
   the file and, for shared functions, up to --partners other files with a copy. A compile, link or LIBSYM error
   drops the draft it belongs to ("compile: ..."); built again until it builds. Overflows are recorded.
4. Test: emu/scene_test.py FILE --own --only <drafts> --jobs 1 -- --quick (in each built file), then captured calls:
   emu/capture.py --auto from each file's sc<N>_load.state and story states sc<N>_s*_load.state (at most --states,
   --frames frames, --max-calls calls a function) into Work/runs/capture/scenes_pipe/<FILE>/, and emu/funcdiff.py
   --captures on each folder. Passed: the same in every run; grid runs "apart at the step limit" count against a
   function only when no call of it was captured ("apart"); "grid only" when none was. Capture states that only
   passed functions use are deleted afterwards.
5. Merge (unless --no-merge), under a lock: the passed drafts appended to x1<name>.c (created with a header if
   missing) and lib_scnpipe.c, then scenes.py build of the file (and of every file with a copy of a new block) with
   the default folders and scenes.py links on them; a draft an error or a links problem names is taken back out.
6. A packet for the rest: Work/decomp_build/S3/scenes/todo/<FILE>_<ADDR>.md (the failure, the draft, the disassembly,
   the commands) and <FILE>_<ADDR>.c (the draft: fix it there, keeping its ORIG()/LIB() line, then run
   `scene_pipe.py FILE --only ADDR`, with --no-merge to try it only). A merged function's packet is deleted.
7. The summary: to do / drafted / passed (with captures, grid only) / failed (compile, differ, apart, untested) / no
   draft (Ghidra's export has no function there: a packet too) / overflows / merged.

Reruns skip what was merged. --jobs N runs N files at once (one emulator process each).
"""
import os, re, io, sys, json, time, glob, bisect, shutil, hashlib, argparse, datetime, tempfile, contextlib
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

_SC = []
_Scenes = scenes.Scenes
def _scenes_once():                                    # one analysis per process (ghidra2c and scenes.py ask often)
    if not _SC: _SC.append(_Scenes())
    return _SC[0]
scenes.Scenes = _scenes_once


_access_sizes = ghidra2c.access_sizes
def access_sizes(m, code):
    """ghidra2c.access_sizes, with the addresses reached from a literal through mov rA,rB / add #imm,rN and
    @(disp,rN) or @rN+ (a field: Ghidra names it DAT_<literal + offset>, which ghidra2c otherwise reads as a byte)"""
    out = _access_sizes(m, code)
    regs = {}
    for pc in sorted(code):
        ins = disasm.decode(m.w(pc), pc)
        s, ops = str(ins), ins.ops or ''
        if ins.lit is not None and ins.litsize == 4 and m.inside(ins.lit):
            regs[ops.rsplit(',', 1)[1]] = m.l(ins.lit); continue
        mo = re.match(r'mov\.([bwl])\s+(?:@\((\d+),(r\d+)\)|@(r\d+)(\+?)),(r\d+)$', s)       # loads
        if mo:
            n = {'b': 1, 'w': 2, 'l': 4}[mo.group(1)]
            base = mo.group(3) or mo.group(4)
            if base in regs:
                out.setdefault(regs[base] + int(mo.group(2) or 0), n)
                if mo.group(5): regs[base] += n
            regs.pop(mo.group(6), None); continue
        mo = re.match(r'mov\.([bwl])\s+r\d+,@(?:\((\d+),(r\d+)\)|(r\d+))$', s)              # stores
        if mo:
            base = mo.group(3) or mo.group(4)
            if base in regs: out.setdefault(regs[base] + int(mo.group(2) or 0), {'b': 1, 'w': 2, 'l': 4}[mo.group(1)])
            continue
        mo = re.match(r'mov\s+(r\d+),(r\d+)$', s)
        if mo:
            if mo.group(1) in regs: regs[mo.group(2)] = regs[mo.group(1)]
            else: regs.pop(mo.group(2), None)
            continue
        mo = re.match(r'add\s+#(-?\d+),(r\d+)$', s)
        if mo:
            if mo.group(2) in regs: regs[mo.group(2)] += int(mo.group(1))
            continue
        dst = re.search(r',(r\d+)$', ops)
        if dst: regs.pop(dst.group(1), None)
        if ins.mn in ('jsr', 'bsr', 'bsrf'):                    # a call: r0-r7 are the callee's
            for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'): regs.pop(r, None)
    return out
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
    """{global: access size} for the globals a function loads a pointer from (Ghidra's *DAT_x, DAT_x[i]): the size of
    the first access through that pointer"""
    out, regs = {}, {}
    for pc in sorted(code):
        ins = disasm.decode(m.w(pc), pc)
        ops = ins.ops or ''
        if ins.lit is not None and ins.litsize == 4 and m.inside(ins.lit):
            regs[ops.rsplit(',', 1)[1]] = ('g', m.l(ins.lit)); continue
        if ins.mn in ('mov.b', 'mov.w', 'mov.l'):
            n = {'mov.b': 1, 'mov.w': 2, 'mov.l': 4}[ins.mn]
            src, dst = split_ops(ops)
            for op in (src, dst):
                mm = MEM.match(op)
                v = regs.get(mm.group(2) or mm.group(3)) if mm else None
                if v and v[0] == 'p': out.setdefault(v[1], n)
            mm = MEM.match(src)
            if mm and re.fullmatch(r'r\d+', dst):
                v = regs.get(mm.group(2) or mm.group(3))
                if v and v[0] == 'g' and n == 4 and mm.group(1) != 'r0':
                    regs[dst] = ('p', v[1] + int(mm.group(1) or 0))
                else:
                    regs.pop(dst, None)
            continue
        mo = re.match(r'mov\s+(r\d+),(r\d+)$', str(ins))
        if mo:
            if mo.group(1) in regs: regs[mo.group(2)] = regs[mo.group(1)]
            else: regs.pop(mo.group(2), None)
            continue
        if ins.mn == 'add':                              # a global plus an offset; a pointer plus an index still
            r = ops.rsplit(',', 1)[1]                    # points into what it pointed at
            mo = re.match(r'add\s+#(-?\d+),(r\d+)$', str(ins))
            v = regs.get(r)
            if v and v[0] == 'g':
                if mo: regs[r] = ('g', v[1] + int(mo.group(1)))
                else: regs.pop(r)
            continue
        dst = re.search(r',(r\d+)$', ops)
        if dst: regs.pop(dst.group(1), None)
        if ins.mn in ('jsr', 'bsr', 'bsrf'):
            for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'): regs.pop(r, None)
    return out


def globals_(text, m, code):
    """Ghidra's DAT_ globals as fixed-address memory, before ghidra2c sees them: a pointer global (dereferenced, not
    multiplied) with the element size of its first access through it (else Ghidra's cast in an assignment to it, a
    local's type, u32); a scalar with its access size (displacements and register arithmetic followed)"""
    sizes, elems = access_sizes(m, code), pointer_elems(m, code)
    T = {1: 'u8', 2: 'u16', 4: 'u32'}
    decl = dict((v, t.strip()) for t, v in re.findall(r'^\s*([\w ]+?)\s*\*\s*(\w+);', text, re.M))
    def conv(mo):
        g, v = mo.group(0), int(mo.group(2), 16)
        unary = re.search(r'(?:^|[^\w)\]\s]|%s)\s*\*\s*%s\b' % (CAST, g), text, re.M) or re.search(r'\b%s\s*\[' % g, text)
        if unary:
            if v in elems: t = T[elems[v]]
            else:
                c = re.search(r'\b%s\s*=\s*\(\s*([A-Za-z_][\w ]*?)\s*\*\s*\)' % g, text)
                lv = re.search(r'(\w+)\s*=\s*%s\s*;' % g, text)
                t = c.group(1) if c else decl.get(lv.group(1), 'u32') if lv else 'u32'
            return f'(*({t} *volatile *)0x{v:08X})'
        return f'(*(volatile {T[sizes.get(v, 4 if mo.group(1) else 1)]} *)0x{v:08X})'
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
    """scenes.py's source folder, build folder, SCENES_LIBS and SCENES_OWN for one step (None: unset)"""
    saved = scenes.SRC, scenes.OUT, {k: os.environ.get(k) for k in ('SCENES_LIBS', 'SCENES_OWN')}
    scenes.SRC = src
    if out: scenes.OUT = out
    for k, v in (('SCENES_LIBS', libs), ('SCENES_OWN', own)):
        if v is None: os.environ.pop(k, None)
        else: os.environ[k] = v
    try:
        yield
    finally:
        scenes.SRC, scenes.OUT = saved[0], saved[1]
        for k, v in saved[2].items():
            if v is None: os.environ.pop(k, None)
            else: os.environ[k] = v


def lib_set():
    """the lib files a build compiles: the caller's SCENES_LIBS, else every lib*.c; lib_scnpipe.c always"""
    only = [x.strip() for x in (USER_LIBS or '').split(',') if x.strip()]
    names = sorted(f for f in os.listdir(SRC) if f.startswith('lib') and f.endswith('.c') and f != LIBFILE
                   and (not only or f in only))
    return names + [LIBFILE]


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
    p = os.path.join(WORK, 'S3SC2', file + '.setup')
    for ln in open(p) if os.path.exists(p) else []:
        q = ln.split()
        if len(q) > 2 and q[0] == 'SIG': engine.setdefault(q[2], int(q[1], 16))
    return engine, known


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
        inside code folded to their values (the hybrid overwrites literal pools), Ghidra's string labels addresses"""
        text = re.sub(r'\b(?:f|FUN)_%08x\b' % g, f'f_{a:08X}', text, flags=re.I)
        def fun(mo):
            v = int(mo.group(1), 16)
            return f'f_{v:08X}' if scenes.BASE <= v < scenes.AREA_END else mo.group(0)
        text = re.sub(r'\bFUN_([0-9a-fA-F]{8})\b', fun, text)
        text = re.sub(r'\bf_([0-9a-fA-F]{8})\b', lambda mo: f'f_{int(mo.group(1), 16):08X}', text)
        def ptr(mo):
            v = int(mo.group(1), 16)
            if self.m.inside(v) and self.in_code(v) and v + 4 <= self.m.end: return f'((u32)0x{self.m.l(v):08X})'
            return f'(*(u8 *volatile *)0x{v:08X})'
        text = re.sub(r'\bPTR_\w*?_([0-9a-fA-F]{8})\b', ptr, text)
        assigned = set(re.findall(r'\b(_?DAT_[0-9a-fA-F]{8})\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)', text))
        def dat(mo):
            v = int(mo.group(2), 16)
            if mo.group(1) + 'DAT_' + mo.group(2) in assigned or not (self.m.inside(v) and self.in_code(v)): return mo.group(0)
            n = self.lits.get(v)
            if n == 4: return f'((s32)0x{self.m.l(v):08X})'
            if n == 2: return f'((s16)0x{self.m.w(v):04X})'
            return mo.group(0)
        text = re.sub(r'(?<![&\w])(_?)DAT_([0-9a-fA-F]{8})\b', dat, text)
        text = globals_(text, self.m, self.funcs[a]['code'])
        text = re.sub(r'\bs_\w*?_([0-9a-f]{8})\b', lambda mo: f'((char *)0x{int(mo.group(1), 16):08X})', text)
        return stack_frame(extraout(fold_shifts(text)))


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


def stack_frame(text):
    """when a stack local's address is taken (a vector, an array handed to a call), every stack local Ghidra named by
    its offset (local_40, iStack_3c, adStack_34[3]) laid out in one buffer at those offsets: Ghidra splits a vector
    into scalars, which GCC needn't keep side by side"""
    if not re.search(r'&\s*(?:local|[a-z]+Stack)_[0-9a-f]+\b', text) and not re.search(
            r'^\s*[A-Za-z_][\w \*]*?\b(?:local|[a-z]+Stack)_[0-9a-f]+\s*\[', text, re.M):
        return text
    lines = text.split('\n')
    decls = {}
    for i, ln in enumerate(lines):
        mo = STACK_DECL.match(ln)
        if mo and '(' not in mo.group(1) and mo.group(1).strip() not in ('return', 'goto'):
            decls[mo.group(2)] = (mo.group(1).strip(), int(mo.group(3), 16), mo.group(4), i)
    if not decls: return text
    top = (max(off for _, off, _, _ in decls.values()) + 3) & ~3
    for name, (t, off, n, i) in decls.items(): lines[i] = None
    k = next((i for i, ln in enumerate(lines) if ln is not None and ln.strip() == '{'), None)
    if k is None: return text
    lines.insert(k + 1, f'  u32 pipe_frame[{top // 4 + 2}];   /* the stack locals at Ghidra\'s offsets */')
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
            with scene_env(SRC, libs=','.join(lib_set())):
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
    out.update(over)
    return out, src


# ---- sources ----------------------------------------------------------------------------------------------------
def fn_name(sig):
    mo = re.search(r'(\w+)\s*\(', sig)
    return mo.group(1) if mo else None


def x1_text(file, chunks, base):
    """x1<name>.c with these ORIG drafts appended (base: its text now, None: a new file) -> (text, {line: addr})"""
    if base is None: base = X1_HEAD.format(file=file)
    if not chunks: return base, {}
    engine, known = engine_names(file)
    every = '\n'.join('\n'.join(c['pre'] + [c['sig']] + c['body']) for c in chunks.values())
    base_defs = set(re.findall(r'^\s*#\s*define\s+(\w+)', base, re.M))
    base_fns = set(re.findall(r'ORIG\(\s*0x[0-9A-Fa-f]+\s*\)[^;{]*?\b(\w+)\s*\(', base))
    mine = {fn_name(c['sig']) for c in chunks.values()}
    lines = base.rstrip('\n').split('\n') + [
        '', f'/* ---- tools/decomp/scene_pipe.py, {TODAY}: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed '
        'the tests; to be named and read ---- */', '#include "ghidra.h"']
    for n in sorted(set(re.findall(r'(\w+)\s*\(', every)) & set(engine) - known - base_defs):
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
    named = {s['addr']: s['name'] for s in lib.syms if s['file'] == file and not s['name'].startswith('scs_')}
    bname = lambda v: named.get(v) or f'sc_{st}_{v:08X}'
    engine, known = engine_names(file)
    lib_at = {(b['file'], b['addr']): b for b in lib.blocks}
    syms = [s for s in lib.syms if s['file'] == file             # in the library's order, as scenes.resolve() reads
            and not (s['addr'] in chunks and s['name'] == f'scs_{st}_{s["addr"]:08X}')]   # them (not one renamed below)
    later = lambda path: os.path.basename(path) > LIBFILE        # compiled after lib_scnpipe.c: declare it again here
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
                near = 0x10 if not x['name'].startswith('scs_') else 0x100
                if 0 <= v - x['addr'] < near and (s is None or x['addr'] > s['addr']): s = x
            if s:
                symfor[v] = (s['name'], s['addr'])
                if later(s['path']): extra.append(open(s['path'], encoding='utf-8').read().split('\n')[s['line'] - 1])
            else:
                n = f'scs_{st}_{v:08X}'; symfor[v] = (n, v)
                extra.append(f'LIBSYM({F}, 0x{v:08X}) extern u8 {n}[];')
        def expr(v, call):
            if v in chunks: e = '&' + bname(v)
            elif (file, v) in lib_at:
                b = lib_at[(file, v)]; e = '&' + b['name']
                if later(b['path']): extra.append('extern ' + ' '.join(b['body']).split('{')[0].strip() + ';')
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
            for n in sorted(set(re.findall(r'(\w+)\s*\(', t)) & set(engine) - known):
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
    renames = {f'scs_{st}_{a:08X}': (bname(a), f'extern {d["sig"]};', f'LIBSYM({F}, 0x{a:08X})') for a, d in done.items()}
    return lines, lmap, fails, {bname(a): a for a in done}, renames


def lib_text(base, section, renames=None):
    """lib_scnpipe.c (base: its text now, None: new) with a section added above its closing pop (and the renames
    lib_section() gives applied to what was there) -> (text, offset)"""
    lines = (base if base is not None else LIB_HEAD + '\n' + LIB_TAIL).rstrip('\n').split('\n')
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
                    '-c', c_file, '-o', obj])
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
    else:
        mo = re.search(r'no original function starts at ([0-9A-F]{8})', err)
        if mo and int(mo.group(1), 16) in amap: found[amap[int(mo.group(1), 16)]] = err.strip()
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
    rows = scene_states.scene_files()
    inv = collections.defaultdict(list)
    for k, f in rows.items(): inv[f].append(k)
    return scene_test, rows, inv


def load_states(f, inv, k):
    """the file's capture start states: each row's sc<N>_load.state, then its story ones (sc<N>_s<min>_load), k at most"""
    ns = sorted(inv.get(f, []))
    load = [os.path.join(STATES, f'sc{n}_load.state') for n in ns]
    story = []
    for n in ns:
        xs = [x for x in os.listdir(STATES) if re.fullmatch(rf'sc{n}_s(\d+)_load\.state', x)]
        story += [os.path.join(STATES, x) for x in sorted(xs, key=lambda x: int(re.search(r'_s(\d+)_', x).group(1)))]
    return [p for p in load + story if os.path.exists(p)][:k]


def capture(owner, f, state, addrs, a, log):
    """captured calls of addrs (f's addresses) from a state: (folder, {addr: calls}); reused when a folder of this
    run's settings already watched them and kept their states"""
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
    code, out = run(cmd)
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
    with scene_env(SRC, libs=None):
        every = scenes.Library()
    covered = {sc.funcs[b['file']][b['addr']]['sig'] for b in every.blocks
               if b['file'] in sc.funcs and b['addr'] in sc.funcs[b['file']]}
    x1 = os.path.join(SRC, x1name(file))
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
        for n in ['scene.h', 'ghidra.h'] + libs[:-1]:
            if os.path.exists(os.path.join(SRC, n)): shutil.copy(os.path.join(SRC, n), src)
        with scene_env(SRC, libs=','.join(libs)):
            lib = scenes.Library()
        sh = {x: c for x, c in chunks.items() if x in shared and x not in fails}
        sec, smap, sfails, names, renames = lib_section(file, sh, kinds, lib)
        fails.update(sfails)
        ltext, off = lib_text(read(os.path.join(SRC, LIBFILE)), sec, renames)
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
        for x, m in new.items(): fails[x] = 'compile: ' + m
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
                          ','.join(f'{e:08X}' for e in sorted(mine)), '--jobs', '1', '--', '--quick'],
                         env=dict(SCENES_OUT=out))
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
            code, text = run([PY, '-I', os.path.join(EMU, 'funcdiff.py'), scene_test.state_of(f, rows, 'end'),
                              os.path.join(WORK, 'S3', 'scenes', f), os.path.join(out, f), '0605E000',
                              '--c', os.path.join(out, 'src', f[:-4] + '.c'), '--only', ','.join(f'{e:08X}' for e in called),
                              '--captures', cd, '--quick', '--args', '0,0,0,0'])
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
        merged = merge(file, {x: chunks[x] for x in passed}, shared, kinds, libs, fails, log)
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
    nfail = ncomp + cnt['differs'] + cnt['apart'] + cnt['untested'] + cnt['merge']
    nweak = len(weaks & {x for x in live if verdict[x] == 'grid'})
    parts = [f'{nd} drafted', f'{cnt["captures"] + cnt["grid"]} passed ({cnt["captures"]} with captures, '
             f'{cnt["grid"]} grid only' + (f', {nweak} of them never returning' if nweak else '') + ')']
    fl = [f'{n} {k}' for n, k in ((ncomp, 'compile'), (cnt['differs'], 'differ'), (cnt['apart'], 'apart'),
                                  (cnt['untested'], 'untested'), (cnt['merge'], 'merge')) if n]
    parts.append(f'{nfail} failed' + (f' ({", ".join(fl)})' if fl else ''))
    parts.append(f'{len(nodraft)} no draft')
    ovp = len(over & set(passed))
    tail = f'; {ovp} passed in the overflow area' + (f'; {len(merged)} merged' if not a.no_merge else '; not merged')
    return f'{file}: {len(todo)} to do: ' + ', '.join(parts) + tail


def merge(file, chunks, shared, kinds, libs, fails, log):
    """appends the passed drafts to x1<name>.c and lib_scnpipe.c, builds the files they reach with the default folders
    and runs scenes.py links on them; a draft an error or a problem names is taken back out -> [merged addrs]"""
    sc = scenes.Scenes()
    x1 = os.path.join(SRC, x1name(file)); lp = os.path.join(SRC, LIBFILE)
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
            with scene_env(SRC, libs=','.join(libs)):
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
                err, text = build_one(f, SRC, DEFAULT_OUT, ','.join(libs) if USER_LIBS else None, None)
                if err is None:
                    nbuilt += 1; continue
                found, other = attribute(err, text, linemap, names, amaps[f], os.path.join(DEFAULT_OUT, 'src', f[:-4] + '.c'), SRC)
                found = {x: m for x, m in found.items() if x in ok}
                log(f'merge build {f}: ' + ('; '.join(f'{x:08X}: {m}' for x, m in found.items()) or 'failed: '
                                            + '; '.join(other[:3])))
                blamed.update(found)
                if not found: broken.append(f)
            log(f'merge build (default folders): {nbuilt} of {len(files)} files built'
                + (f'; {", ".join(broken)} not, for other reasons' if broken else ''))
            if not blamed:
                buf = io.StringIO()
                with scene_env(SRC, DEFAULT_OUT, ','.join(libs) if USER_LIBS else None, None), contextlib.redirect_stdout(buf):
                    bad = scenes.links([f for f in files if f not in broken])
                log('links: ' + (buf.getvalue().strip().splitlines() or ['?'])[-1])
                for ln in bad:
                    hit = [x for n, x in names.items() if ln.startswith(n + ':')]
                    if hit: blamed.setdefault(hit[0], 'links: ' + ln)
                    else: log(f'  links problem not the pipeline\'s: {ln}')
            if file in broken and not blamed:          # the file doesn't build in the default settings: undo all
                for x in ok: fails[x] = 'merge: the file does not build with the default settings'
                ok = {}; break
            if not blamed:
                settled = bool(ok); break
            for x, m in blamed.items():
                fails[x] = 'merge: ' + m; ok.pop(x, None)
            restore()
            if not ok: break
        if not settled:                                # nothing (left) to merge: the files as they were
            restore()
            for x in ok: fails.setdefault(x, 'merge: no build settled')
            ok = {}
    log(f'merged {len(ok)}: ' + ', '.join(f'{x:08X}' for x in sorted(ok)))
    return sorted(ok)


def packet(file, orig, row, kind, why, chunk, source, results, notes, out, rows, scene_test, log):
    """Work/decomp_build/S3/scenes/todo/<FILE>_<ADDR>.md and .c for a function that didn't pass"""
    x = row['addr']
    name = f'{file[:-4]}_{x:08X}'
    shared = row['kind'] != 'OWN'
    end = orig.end(x)
    o = os.path.join(WORK, 'S3', 'scenes', file)
    code, dis = run([PY, '-I', os.path.join(ROOT, 'tools', 'sh2', 'scenedis.py'), o, f'{x:08X}', f'{end:08X}'])
    dis = '\n'.join(ln for ln in dis.splitlines() if re.match(r'[0-9A-F]{8}  ', ln))
    md = [f'# {file} 0x{x:08X} ({kind}, {row["size"]} bytes, batch {row["batch"]}): {why}', '']
    md += ['## Failure', '']
    if why == 'no draft':
        md.append(f'Ghidra\'s export (Work/decomp/full/S3SC2/{file}) has no function at 0x{x:08X} (nor at +2): write it '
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
    md += ['', f'## Draft (from {source or "-"}; the pipeline\'s form{", made a LIB block of lib_scnpipe.c" if shared else ""})', '']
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
           f'    python -I "{os.path.join(ROOT, "tools", "decomp", "scene_pipe.py")}" {file[:-4]} --only {x:08X} --no-merge', '',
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
def main():
    ap = argparse.ArgumentParser(description='Ghidra drafts of scene files to tested C')
    ap.add_argument('files', nargs='+')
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
    files = [f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files]
    if a.jobs > 1 and len(files) > 1 and not a.worker:
        import concurrent.futures
        argv, skip = [], False
        for x in sys.argv[1:]:
            if skip: skip = False; continue
            if x == '--jobs': skip = True; continue
            if x.startswith('--jobs=') or x.upper() in files or x.upper() + '.BIN' in files: continue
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
