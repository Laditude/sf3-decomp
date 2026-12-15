"""F2b for the engine modules and 1ST (11 Nov 2026): a module whose game functions are all C linked normally, its
functions laid out one after another, with no ORIG slots and no original code bytes. The module counterpart of
tools/decomp/relink.py (the scene files).

    python -I tools/decomp/relink_modules.py scan [--out DIR]
    python -I tools/decomp/relink_modules.py build [MODULE ...] [--out DIR] [--packed DIR]

**scan** (the reference scan, first): everything that would go stale when a module's code moves.
  - numbers in any C source (decomp/s3, the scene C of every disc, decomp/include) naming an address inside a
    module's code that isn't an export stub (base + 12k in its export table): C function starts (fixable in the
    module's own C by a symbol, FN() / the relink's own symbolisation; elsewhere the function must stay put), the
    middle of code (a stale call: no fix), original code the build keeps;
  - words in the original files' data (every module, 1ST, the S3 scene files, the S3 X5 banks) and in the literal
    pools of their code that stays original, naming a module's code: export tables, task, callback and jump tables;
  - code in other files calling into a module by direct address (a literal word of theirs, or a C number);
  - what a module's own data needs at a fixed address (the islands: data between functions, KEEP/POOL/CKEEP words,
    strings marked ENTRY).
  Writes DIR/scan.txt and DIR/scan.json (default DIR Work/decomp_build/S3/modules_relinked). scan.json holds a digest of
  what the scan read (scan_inputs: the C's lines naming a module's file by number, the packed build's functions, the
  module files, the scan's rules); `build` and banks_build.py's `relink` take their PINs through scan_pins(), which
  scans again when the digest differs (16 Nov 2026: an 11 Nov scan missed the layer's later calls into X002 and X008,
  so the relink moved them).

**build**: the relinked modules (relink()), DIR/<MODULE>.BIN (the original's size: a drop-in file), .map, and
DIR/manifest.json in modules12p's shape (each entry: relinked true, the code region and the old -> new map). The
module's C (and its "..." includes) is copied with every number naming one of its own C function starts written
FN(0x...) (symbolise(); nothing in the repo changes) and compiled with -DFN_LINKED; the functions follow one another
in the original's order from the code region's start (layout(): each at its section's alignment, around the islands
and the PINs, which keep their addresses; a function only where the files that overwrite the module there are among
those that overwrite its own slot, hybrid.pack_parts); then the export stubs and every 4-aligned word outside the new
code naming a C function's start get the new address. A function the packed build keeps original is linked as C.
1ST doesn't relink (scan.txt: 207 of its functions are named by address from outside it, 100 of them with C over
their slot): its relink is the whole-system link.

Tests: emu/system_lockstep.py --modules DIR [--image IMAGE.cue] (whole-file installs, emu/relink_norm.py), the
power-on runs (emu/bootstep.py on an image with the modules), emu/relink_funcdiff.py (funcdiff on a relinked module).
"""
import os, re, sys, json, random, struct, bisect, hashlib, argparse, collections, subprocess, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for p in (os.path.join(ROOT, 'tools', 'sh2'), HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'text')):
    if p not in sys.path: sys.path.insert(0, p)
import disasm, hybrid, build_modules
from paths import WORK

OUT = os.path.join(WORK, 'decomp_build', 'S3', 'modules_relinked')
PACKED = os.path.join(WORK, 'decomp_build', 'S3', 'modules12p')       # the packed build the relink follows
STUB = bytes.fromhex('d001402b00090009')
MARK_RE = re.compile(r'^\s*(ENTRY|MIDDLE|KEEP|KEEPR0|SAVEMAC|HELPER)\(\s*(0x[0-9A-Fa-f]+)\s*\)', re.M)
REPORT_RE = re.compile(r'^([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+(\S+)(.*)$', re.M)
POOL_RE = re.compile(r'^(pool|ckeep) ([0-9A-F]{8}) .*?ends the slot of ([0-9A-F]{8})', re.M)
COMMENT_RE = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
MARKER_CALL_RE = re.compile(r'\b(ORIG|ORIG_KEPT|ENTRY|KEEP|KEEPR0|MIDDLE|SAVEMAC|HELPER|LIB|LIBSYM|LIBTAIL|TAIL)\s*\([^)]*\)')
NUM_RE = re.compile(r'(?<![\w.])0[xX]([0-9A-Fa-f]{6,8})(?![\w.])')
# the scan's reading of the C (scan_c); a scan.json made under other rules is redone (scan_pins). 2 (16 Nov 2026): the
# overlays' own addresses (OVERLAY_C), numbers read as data (DATA_RE, OFFSET_RE) and the inputs digest
SCAN_RULES = 2
# C of a file loaded over the modules' code that isn't a module: its numbers inside its own load area name its own code
# and variables (as a module's own C naming an address of its own file). The effect blocks (tools/decomp/effects.py:
# 32 KB at 0x06048D00, over X031, X048 and X049) name their variables and their hand-written SGL code there
OVERLAY_C = [('decomp/s3/effect/', 0x06048D00, 0x06048D00 + 0x8000)]
# a number read as data: under a data pointer cast ((u16 *), (byte *volatile *), (s16 (*)[2]); not a function pointer's)
# or a memory macro (MEM32( ...), or a base with an offset added (BANK_X026_ITEM_ICONS (0x0607D758 - 72))
DATA_RE = re.compile(r'(\(\s*\w[\w\s]*\*[\w\s\*]*\)|\(\s*\w+\s*\(\s*\*\s*\)\s*\[[^\]]*\]\s*\)|\bMEMS?(8|16|32)\s*\()\s*$')
OFFSET_RE = re.compile(r'\s*[-+]\s*(0[xX][0-9A-Fa-f]+|\d+)\b')


def overlay_own(rel, v):
    """the C file (path from the repository's root) is an overlay's (OVERLAY_C) and v lies in its load area"""
    return any(rel.startswith(d) and lo <= v < hi for d, lo, hi in OVERLAY_C)


def _unused_re():
    """the scene C of the developer-test files no row loads (classify_trace.UNUSED), by disc folder"""
    from classify_trace import UNUSED
    alts = [f'{d.lower()}/scenes/{n.lower()}' for d, ns in UNUSED.items() for n in ns]
    return re.compile(r'decomp/(' + '|'.join(re.escape(a) for a in alts) + r')\.c$')
UNUSED_RE = _unused_re()


def ram(v):
    """an address as work RAM names it (cache-through 0x2xxxxxxx folded), or None"""
    if v >> 28 == 2: v &= 0x0FFFFFFF
    return v if 0x06000000 <= v < 0x06100000 or 0x00200000 <= v < 0x00300000 else None


def blank_comments(text):
    """the text with comments replaced by spaces (newlines kept, so line numbers hold)"""
    return COMMENT_RE.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text)


def includes_of(c_file):
    """[paths] of the C file and the files it includes with "..." from its folder, recursively (hybrid.local_includes)"""
    out, todo = [], [os.path.normpath(c_file)]
    while todo:
        p = todo.pop(0)
        if p in out or not os.path.exists(p): continue
        out.append(p)
        t = open(p, encoding='utf-8').read()
        for n in re.findall(r'^\s*#\s*include\s+"([^"]+)"', t, re.M):
            todo.append(os.path.normpath(os.path.join(os.path.dirname(p), n)))
    return out


class Mod:
    """one module as the packed build splits it: export stubs, the C functions with their slots (the packed build's
    report: KEEP, POOL and CKEEP already end them), original code that stays (starts the C doesn't define: SGL's and
    the libraries' hand-written routines under option C, the compiler's helpers), and everything else (data)"""

    def __init__(self, name, packed=PACKED):
        self.name = name
        self.base, _ = build_modules.MODULES[name]
        self.data = open(os.path.join(build_modules.originals(), name + '.BIN'), 'rb').read()   # S3's (or BUILD_ORIGINALS)
        self.end = self.base + len(self.data)
        self.c_file = os.path.join(ROOT, 'decomp', 's3', name.lower() + '.c')
        self.sources = includes_of(self.c_file)
        marks = '\n'.join(open(p, encoding='utf-8').read() for p in self.sources)
        mk = collections.defaultdict(set)
        for k, v in MARK_RE.findall(marks): mk[k].add(int(v, 16))
        self.marks = mk
        rep = open(os.path.join(packed, name + '.BIN.txt'), encoding='utf-8').read()
        self.report = rep
        self.c = {}                               # C start -> dict(slot=end, size, sec, kept, moved)
        for m in REPORT_RE.finditer(rep):
            a = int(m.group(1), 16)
            self.c[a] = dict(slot=a + int(m.group(2)), size=int(m.group(3)), sec=m.group(4),
                             kept='kept original' in m.group(5), moved='-> moved' in m.group(5))
        self.pools = [(k, int(w, 16), int(s, 16)) for k, w, s in POOL_RE.findall(rep)]
        self.dm = disasm.Module(self.data, self.base)
        found = self.dm.find_functions()
        starts = (set(found) - mk['MIDDLE']) | set(self.c) | mk['ENTRY']
        self.stubs = self.export_stubs(starts)
        stub_at = {a for a, _ in self.stubs}
        starts = {a for a in starts if self.base <= a < self.end and a not in stub_at}
        self.starts = sorted(starts)
        # every start's slot as hybrid.py makes it (code and pool, never past the next start; KEEP ends it); the C
        # functions' from the report (the build's own, POOL and CKEEP included)
        sl = hybrid.slots(self.data, self.base, sorted(set(self.c) | mk['ENTRY']), mk['MIDDLE'])
        for k in mk['KEEP']:
            for a in sl:
                if a <= k < sl[a]: sl[a] = k
        self.slot = {a: self.c[a]['slot'] if a in self.c else sl.get(a, a + 2) for a in self.starts}
        self.orig_code = [a for a in self.starts if a not in self.c]          # code that stays original

    def export_stubs(self, starts):
        """[(stub address, target)]: the 12-byte entries d001 402b 0009 0009 ADDR from the first one disasm.exports()
        finds up to the first function (classify_check.export_stubs' rule: X022's 107 entries)"""
        out = disasm.exports(self.data)
        if not out: return []
        first = min((a - self.base for a in starts if a - self.base > out[0][0]), default=len(self.data))
        have = {o for o, _ in out}
        for off in range(out[0][0], first - 11, 12):
            if off not in have and self.data[off:off + 8] == STUB:
                out.append((off, struct.unpack_from('>I', self.data, off + 8)[0]))
        return sorted((self.base + o, t) for o, t in out)

    def where(self, v):
        """what the module has at address v: ('stub', entry), ('start', a) a C function's start, ('inside', a) inside
        a C function's slot, ('orig-start', a) / ('orig-inside', a) original code that stays, ('data', None)"""
        for a, t in self.stubs:
            if a <= v < a + 12: return ('stub', a)
        i = bisect.bisect_right(self.starts, v) - 1
        if i >= 0:
            a = self.starts[i]
            if v < self.slot[a]:
                if a in self.c: return ('start' if v == a else 'inside', a)
                return ('orig-start' if v == a else 'orig-inside', a)
        return ('data', None)


MODS, MODS_PACKED = None, None


def mods(packed=PACKED):
    global MODS, MODS_PACKED
    if MODS is None:
        MODS, MODS_PACKED = {m: Mod(m, packed) for m in sorted(build_modules.MODULES)}, packed
    return MODS


def candidates(v, ms):
    """[(module, where)] for the modules whose file holds v (overlays sharing a base: each one)"""
    return [(m, x.where(v)) for m, x in ms.items() if x.base <= v < x.end]


RANK = {'stub': 0, 'start': 1, 'orig-start': 1, 'data': 2, 'orig-inside': 3, 'inside': 3}


def resolve(cands):
    """the reading of an address that several overlays' files hold: an export stub of one is a call through its
    exports (the C's and the original's usual call), a function start a call, data a variable; the middle of code
    only when every file has code there. [(module, where)] of the best rank (several when equally good)"""
    if not cands: return []
    best = min(RANK[w[0]] for m, w in cands)
    return [(m, w) for m, w in cands if RANK[w[0]] == best]


# ---- the reference scan -------------------------------------------------------------------------------------------
def c_sources():
    """[(path, owners)]: every C source and header of the decomp, owners the modules whose build includes it (empty:
    a scene file's C or a shared header)"""
    owners = collections.defaultdict(set)
    for m in build_modules.MODULES:
        for p in includes_of(os.path.join(ROOT, 'decomp', 's3', m.lower() + '.c')): owners[p].add(m)
    out = []
    for d, _, fs in os.walk(os.path.join(ROOT, 'decomp')):
        if 'drv68k' in d: continue
        for f in sorted(fs):
            if f.endswith(('.c', '.h')):
                p = os.path.normpath(os.path.join(d, f))
                out.append((p, owners.get(p, set())))
    return out


C_NUMBERS = None


def c_numbers():
    """[(path, owners, {address})]: the work RAM addresses each C source names by number (comments and the markers
    left out), read once (helper_pins)"""
    global C_NUMBERS
    if C_NUMBERS is None:
        C_NUMBERS = []
        for path, owners in c_sources():
            body = blank_comments(open(path, encoding='utf-8', errors='replace').read())
            body = MARKER_CALL_RE.sub(lambda m: ' ' * len(m.group(0)), body)
            C_NUMBERS.append((path, owners, {v for v in (ram(int(n, 16)) for n in NUM_RE.findall(body)) if v}))
    return C_NUMBERS


def helper_pins(x):
    """the module's HELPER() functions that C outside the module's own sources names by address: magic_range.h's
    x012_spell_ring 0x06077790 (X007) and x012_ring_shade 0x060793B0 (X006), turn_strip.h's x039_ts_show, x039_ts_select
    and x039_ts_step (X007; X012's until 23 Nov 2026) and x012_ts_open, x012_ts_head (X039), FIRST_PERSON's x003_fp_sky and x003_fp_kind (X006) and x006_fp_ceiling (X003). The callers
    are other builds, which this relink doesn't rewrite, so such a helper keeps its address (its C fits there: the
    packed build put it in its host's dead tail). The reference scan can't list them (the option-off packed build has
    no helpers), and a helper is only compiled with its option, so a build without one is unchanged. A number in a
    module's own C at an address of that module's file names its own thing (an overlay sharing the address)"""
    hs = {a for a, v in x.c.items() if v.get('helper')}
    if not hs: return set()
    own, ms, out = set(x.sources), mods(), set()
    for path, owners, nums in c_numbers():
        if path in own: continue
        rel = os.path.relpath(path, ROOT).replace('\\', '/')
        for v in nums & hs:
            if x.name not in owners and any(ms[o].base <= v < ms[o].end for o in owners if o in ms): continue
            if overlay_own(rel, v): continue                 # (an effect block's own address)
            out.add(v)
    return out


def scan_c(ms):
    """[dict]: each number in the C naming an address inside a module's code (not a stub, not data)"""
    out = []
    for path, owners in c_sources():
        text = open(path, encoding='utf-8', errors='replace').read()
        body = blank_comments(text)
        body = MARKER_CALL_RE.sub(lambda m: ' ' * len(m.group(0)), body)
        rel = os.path.relpath(path, ROOT).replace('\\', '/')
        for ln, line in enumerate(body.splitlines(), 1):
            for mt in NUM_RE.finditer(line):
                v = ram(int(mt.group(1), 16))
                if v is None or overlay_own(rel, v): continue
                cands = candidates(v, ms)
                if not cands: continue
                if owners & {m for m, _ in cands}: cands = [(m, w) for m, w in cands if m in owners]
                else: cands = resolve(cands)
                code = [(m, w) for m, w in cands if w[0] not in ('stub', 'data')]
                if not code: continue
                fn = line[max(0, mt.start() - 3):mt.start()] == 'FN('
                plus = bool(re.match(r'\s*\+', line[mt.end():]))
                # a call (CALLF, a cast to a function pointer, a Ghidra FUN_ name) or a value / variable (a pointer
                # to data: a module's variables past its file's end lie over another module's code, X008's at
                # 0x0605C5B0 over X007's)
                call = bool(re.search(r'CALLF\s*\(\s*$|\(\s*\*\s*\)\s*\([^()]*\)\s*\)\s*$', line[:mt.start()])
                            or re.search(r'#\s*define\s+(FUN_|\w+_fn\b|x\d{3}_)\w*\s', line[:mt.start()]))
                # data (a variable or a value: an effect block's over X049's code, X026's icon table over X044's)
                data = bool(DATA_RE.search(line[:mt.start()]) or OFFSET_RE.match(line[mt.end():]))
                out.append(dict(file=rel, line=ln, value=v, own=bool(owners & {m for m, _ in cands}),
                                owners=sorted(owners), fn=fn, plus=plus, call=call and not data, data=data,
                                text=text.splitlines()[ln - 1].strip()[:140],
                                targets=[[m, w[0], w[1]] for m, w in cands]))
    return out


def file_units():
    """[(name, kind, base, data, {start: dict(code, lits, in_c)} or None)]: the S3 files whose words can name a
    module's code: the modules and 1ST (functions in C or kept original), the scene files (their packed build's C,
    classify_check's reading), the X5 banks (data only)"""
    import classify_check
    out = []
    for m, x in mods().items():
        fs = {}
        for a in x.starts:
            code, lits, _ = x.dm.walk(a)
            fs[a] = dict(code=code, lits=lits, in_c=a in x.c and not x.c[a]['kept'])
        out.append((m, 'module', x.base, x.data, fs, x))
    for u in classify_check.scene_units('S3'):
        fs = {a: dict(code=u.f[a]['code'], lits=u.f[a]['lits'], in_c=a in u.in_c) for a in u.starts}
        out.append((u.name[:-4], 'scene', u.base, u.d, fs, None))
    x5 = os.path.join(WORK, 'S3', 'X5')
    for n in sorted(os.listdir(x5)):
        if n.endswith('.BIN'): out.append((n[:-4], 'x5', 0x00200000, open(os.path.join(x5, n), 'rb').read(), None, None))
    return out


def scan_words(ms):
    """[dict]: words in the files naming a module's code (not its stubs, not data): from data (outside every code
    walk and literal pool), or from a literal pool of code that stays original (in C: superseded by the C's numbers,
    counted apart)"""
    out = []
    for name, kind, base, data, fs, own in file_units():
        code_any, lit_owner = set(), {}
        if fs:
            for s, f in fs.items():
                code_any |= f['code']
                for la, sz in f['lits'].items():
                    for k in range(sz): lit_owner.setdefault(la + k, s)
        for off in range(0, len(data) - 3, 2):
            a = base + off
            v = ram(struct.unpack_from('>I', data, off)[0])
            if v is None: continue
            if a in code_any or a + 2 in code_any: continue
            src = lit_owner.get(a)
            if src is None and off % 4: kind_w = 'word2'               # a data word at 2 mod 4
            elif src is None: kind_w = 'data'
            else:
                if fs[src]['lits'].get(a) != 4: continue
                kind_w = 'lit-C' if fs[src]['in_c'] else 'lit-orig'
            cands = candidates(v, ms)
            if own is not None and name in {m for m, _ in cands}: cands = [(m, w) for m, w in cands if m == name]
            else: cands = resolve(cands)
            for m, w in cands:
                if w[0] in ('stub', 'data'): continue
                if kind_w == 'lit-C': continue          # code its C replaces: the C's numbers count (scan_c)
                call = kind_w == 'lit-orig' and a in called_lits(data, base, fs[src])
                out.append(dict(src=name, src_kind=kind, at=a, word=kind_w, func=src, value=v, module=m,
                                where=w[0], target=w[1], same=(m == name), call=call))
    return out


def called_lits(data, base, f):
    """the literal addresses of a function that a jsr or jmp uses (mov.l @(disp,pc),rN then jsr @rN)"""
    if '_calls' in f: return f['_calls']
    dm, regs, out = disasm.Module(data, base), {}, set()
    for pc in sorted(f['code']):
        if not base <= pc < base + len(data) - 1: continue
        ins = disasm.decode(dm.w(pc), pc)
        op = ins.ops or ''
        if ins.mn in ('jsr', 'jmp') and op.strip('@') in regs: out.add(regs[op.strip('@')])
        dst = op.rsplit(',', 1)[-1]
        if re.fullmatch(r'r\d+', dst): regs.pop(dst, None)
        if ins.lit is not None and ins.litsize == 4: regs[dst] = ins.lit
    f['_calls'] = out
    return out


def overlap(a, b, ms):
    """the files of modules a and b share bytes (overlays: a module's variables past its file's end, or a pointer
    to an overlay that isn't resident, can name the other's code)"""
    if a not in ms or b not in ms or a == b: return False
    return ms[a].base < ms[b].end and ms[b].base < ms[a].end


def orig_branches(x):
    """[(pc, kind, target, where)]: branches (bra, bsr, bt, bf) and mova of the module's original code that stays
    into a C function's slot: a branch can't be relocated by rewriting a word, so the function must stay where it is
    (or the reference is stale)"""
    out = []
    for s in x.orig_code:
        code, lits, _ = x.dm.walk(s)
        for pc in sorted(code):
            if not x.base <= pc < x.end - 1: continue
            if x.where(pc)[0] in ('start', 'inside'):               # its walk ran into C (hybrid.pool_keep's rule)
                # falling into a C function's start from original code that stays (11 Nov 2026: 1ST's 0x06009A64 and
                # 0x06009ADC, 10 bytes each, call the sine/cosine and fall into 0x06009A6E / 0x06009AE6, the matrix
                # rotations; 0x0601C8BC's two instructions fall into 0x0601C8C0): the function keeps its address, as a
                # branch's target does. The whole-game link had moved them: no rotation, no field map drawn
                if x.where(pc)[0] == 'start' and pc - 2 in code and x.where(pc - 2)[0] not in ('start', 'inside'):
                    prev = disasm.decode(x.dm.w(pc - 2), pc - 2)
                    prev2 = disasm.decode(x.dm.w(pc - 4), pc - 4) if pc - 4 in code else None
                    ends = prev.mn in ('bra', 'braf', 'jmp', 'rts', 'rte') or (
                        prev2 is not None and prev2.mn in ('bra', 'braf', 'jmp', 'rts', 'rte'))   # its delay slot
                    if not ends: out.append((pc - 2, 'falls into', pc, x.where(pc)))
                continue
            ins = disasm.decode(x.dm.w(pc), pc)
            if ins.target is None or ins.mn not in ('bra', 'bsr', 'bt', 'bf', 'bt/s', 'bf/s', 'mova'): continue
            w = x.where(ins.target)
            if w[0] in ('start', 'inside'): out.append((pc, ins.mn, ins.target, w))
    return out


def islands_of(x):
    """[(lo, hi, what)]: the module's bytes inside its code region that aren't a C function's slot: data between
    functions, KEEP/POOL/CKEEP remainders, original code that stays"""
    lo, hi = min(x.starts), max(x.slot[a] for a in x.starts)
    out, cur = [], lo
    for a in sorted(x.c):
        if a > cur: out.append((cur, a))
        cur = max(cur, x.c[a]['slot'])
    if cur < hi: out.append((cur, hi))
    res = []
    for s, e in out:
        oc = [a for a in x.orig_code if s <= a < e]
        res.append((s, e, f'original code {" ".join(f"{a:08X}" for a in oc[:6])}{" ..." if len(oc) > 6 else ""}'
                    if oc else 'data'))
    return lo, hi, res


def scan_inputs(ms):
    """a digest of what the scan's PINs follow: each line of the C (comments and markers left out) naming a work RAM
    address inside a module's file, with its file and the modules that build it; each module's file, C functions and
    slots (the packed build's report), pools, marks and export stubs; SCAN_RULES. A scan.json with another digest is
    older than the C it should cover (scan_pins). (Not followed: which functions of the S3 scene builds are C, whose
    literal words scan_words reads; a scene function moved into C brings its numbers into the C, which is.)"""
    h = hashlib.sha1(f'rules {SCAN_RULES}\n'.encode())
    spans = [(x.base, x.end) for x in ms.values()]
    for path, owners in c_sources():
        rel = os.path.relpath(path, ROOT).replace('\\', '/')
        body = blank_comments(open(path, encoding='utf-8', errors='replace').read())
        body = MARKER_CALL_RE.sub(lambda m: ' ' * len(m.group(0)), body)
        for line in body.splitlines():
            vs = [v for v in (ram(int(n, 16)) for n in NUM_RE.findall(line)) if v]
            if any(b <= v < e for v in vs for b, e in spans):
                h.update(f'{rel}|{",".join(sorted(owners))}|{line.strip()}\n'.encode())
    for m in sorted(ms):
        x = ms[m]
        fs = sorted((a, v['slot'], v['size'], v['kept']) for a, v in x.c.items() if not v.get('helper'))
        h.update(repr((m, x.base, hashlib.md5(x.data).hexdigest(), fs, sorted(x.pools),
                       sorted((k, sorted(v)) for k, v in x.marks.items()), x.stubs)).encode())
    return h.hexdigest()


def scan_pins(scan_dir):
    """{module: [addresses to pin]} from scan_dir/scan.json, scanned first (into scan_dir) when there is none or its
    digest (scan_inputs) is not that of the C, the packed build (mods()) and the module files now: a relink never
    follows a scan older than what it relinks (16 Nov 2026: Work/decomp_build/S3/modules_relinked/scan.json of 11 Nov
    had none of the layer's calls into X002 and X008, so every Definitive S1 and S2 image called the middle of other code)"""
    ms = mods()
    sj = os.path.join(scan_dir, 'scan.json')
    now = scan_inputs(ms)
    js = json.load(open(sj)) if os.path.exists(sj) else None
    why = ('no scan' if js is None else 'a scan without the inputs digest (made before 16 Nov 2026)' if 'inputs' not in js
           else 'older than the C, the packed build or the module files it covers' if js['inputs'] != now else None)
    if why:
        print(f'{sj}: {why}: scanning again', flush=True)
        scan(scan_dir, now)
        js = json.load(open(sj))
    return {m: v.get('pins', []) for m, v in js['modules'].items()}


def scan(out_dir, inputs=None):
    ms = mods()
    nums = scan_c(ms)
    words = scan_words(ms)
    os.makedirs(out_dir, exist_ok=True)
    js = dict(modules={}, inputs=inputs or scan_inputs(ms), rules=SCAN_RULES, packed=MODS_PACKED)
    lines = ['# Reference scan for the module relink (tools/decomp/relink_modules.py scan)', '',
             'Per module: what names its code by address. FIX = the relink handles it (a symbol for the C\'s own '
             'number, the word rewritten); KEEP = original code that stays where it is (option C), fine while it does; '
             'PIN = another file (its C, its data, its original code) or a branch names a C function\'s start, so the '
             'function keeps its address (or every such file is relinked against the new map); STALE = the middle of '
             'a C function\'s code is named: no relink can keep that (the packed build doesn\'t either: its slot holds '
             'other bytes). Overlays sharing a base: an address read as the stub, start or variable of the file that '
             'has one there (resolve()); other readings in brackets.', '']
    for m, x in ms.items():
        lo, hi, isl = islands_of(x)
        mine_n = [n for n in nums if any(t[0] == m for t in n['targets'])]
        mine_w = [w for w in words if w['module'] == m]
        br = orig_branches(x)
        def tgt(n, m=m):
            return [t for t in n['targets'] if t[0] == m][0]
        cat = collections.defaultdict(list)          # (category, what) -> items
        for n in mine_n:
            t = tgt(n)
            ovl = any(overlap(o, m, ms) for o in n['owners'])
            note = ''
            if t[1] in ('orig-start', 'orig-inside'): c = 'KEEP'
            elif n.get('data') and not n['own']:
                c, note = 'INFO', ', read as data (a data pointer cast, a memory macro, a base with an offset), not a call'
            elif t[1] == 'inside' and not n['call']: c, note = 'INFO', ', a value or variable, not a call'
            elif not n['own'] and not n['call'] and ovl:
                c, note = 'INFO', f', a variable of {"/".join(n["owners"])} (a file over this one\'s code)'
            elif t[1] == 'inside': c = 'STALE'
            elif n['own']: c = 'FIX'
            else: c = 'PIN'
            unused = UNUSED_RE.search(n['file'])
            cat[(c, ('own C' if n['own'] else 'other C') + (' FN()' if n['fn'] else '') + ', ' + t[1] + note
                 + (' (base + offset)' if n['plus'] else '')
                 + (' (a developer-test scene no row loads)' if unused else ''))].append(n)
        for w in mine_w:
            note = ''
            if w['where'] in ('orig-start', 'orig-inside'): c = 'KEEP'
            elif w['where'] == 'inside' and w['value'] % 2: continue           # odd: no code address
            elif w['src_kind'] == 'x5': c, note = 'INFO', ' (a data bank: compressed or table bytes)'
            elif not w['same'] and not w.get('call') and overlap(w['src'], m, ms):
                c, note = 'INFO', f' (a variable of {w["src"]}\'s, a file over this one\'s code)'
            elif w['same'] and w['where'] == 'inside' and any(lo <= w['value'] < hi for lo, hi, _ in hybrid.S3_DATA):
                c, note = 'INFO', ' (into the combat data laid over the module\'s head during a combat scene)'
            elif w['where'] == 'inside' and not w['same'] and w['word'] != 'lit-orig': c, note = 'INFO', ' (likely data)'
            elif w['where'] == 'inside': c = 'STALE'
            elif w['same']: c = 'FIX'
            else: c = 'PIN'
            cat[(c, ('own ' if w['same'] else 'other file\'s (' + w['src_kind'] + ') ') + w['word'] + ', '
                 + w['where'] + note)].append(w)
        for pc, mn, t, (wh, a) in br:
            cat[('PIN' if wh == 'start' else 'STALE', f'own original code: {mn} into a C function, {wh}')].append(
                dict(pc=pc, mn=mn, target=t, func=a))
        pins = sorted({(n['value']) for k, v in cat.items() if k[0] == 'PIN' and 'developer-test' not in k[1]
                       for n in v if 'value' in n}
                      | {b['target'] for k, v in cat.items() if k[0] == 'PIN' for b in v if 'pc' in b})
        fix_c = sorted({n['value'] for k, v in cat.items() if k[0] == 'FIX' and 'C' in k[1] for n in v if not n['fn']})
        js['modules'][m] = dict(base=x.base, size=len(x.data), stubs=len(x.stubs), c=len(x.c),
                                kept=sum(v['kept'] for v in x.c.values()), orig_code=x.orig_code, lo=lo, hi=hi,
                                islands=isl, pins=pins, fix_c=fix_c,
                                stale=[(it.get('file') or it.get('src') or 'own code', it.get('line') or it.get('at') or it.get('pc'),
                                        it.get('value', it.get('target'))) for k, v in cat.items() if k[0] == 'STALE' for it in v],
                                counts={f'{c}: {w}': len(v) for (c, w), v in cat.items()})
        lines.append(f'## {m} (base {x.base:08X}, {len(x.data)} bytes): {len(x.stubs)} export stubs, {len(x.c)} C '
                     f'functions ({sum(v["kept"] for v in x.c.values())} kept original in the packed build), '
                     f'{len(x.orig_code)} original code starts the C doesn\'t define; code region {lo:08X}-{hi:08X}, '
                     f'{len(isl)} islands ({sum(e - s for s, e, _ in isl)} bytes); '
                     f'{len(pins)} C functions to PIN, {len(fix_c)} own numbers to symbolise')
        for (c, what) in sorted(cat, key=lambda k: ('FIX', 'KEEP', 'INFO', 'PIN', 'STALE').index(k[0])):
            items = cat[(c, what)]
            lines.append(f'- {c} {what}: {len(items)}')
            show = 12 if c in ('FIX', 'KEEP', 'INFO') else 60
            for it in items[:show]:
                if 'file' in it:
                    t = tgt(it)
                    lines.append(f'    {it["file"]}:{it["line"]} {it["value"]:08X} ({t[1]} {t[2]:08X})   `{it["text"]}`'
                                 + (f' [other readings: {", ".join(f"{a} {b}" for a, b, _ in it["targets"] if a != m)}]'
                                    if len(it['targets']) > 1 else ''))
                elif 'src' in it:
                    lines.append(f'    {it["src"]} {it["at"]:08X} ({it["word"]}' + (f' in {it["func"]:08X}' if it['func'] else '')
                                 + f') = {it["value"]:08X} ({it["where"]} {it["target"]:08X})')
                else:
                    lines.append(f'    {it["pc"]:08X} {it["mn"]} {it["target"]:08X} (C function {it["func"]:08X})')
            if len(items) > show: lines.append(f'    ... {len(items) - show} more')
        # a pinned function keeps its address only if its C fits the original's slot there
        over = [(p, x.c[p]['slot'] - p, x.c[p]['size']) for p in pins if p in x.c and x.c[p]['size'] > x.c[p]['slot'] - p]
        js['modules'][m]['pins_over'] = over
        if pins:
            lines.append(f'- PINNED functions whose C is larger than their slot (they can\'t keep their address): '
                         f'{len(over)} of {len(pins)}, {sum(c - s for _, s, c in over)} bytes over'
                         + (': ' + ', '.join(f'{p:08X} {c}/{s}' for p, s, c in over) if over else ''))
        lines.append('- islands: ' + ', '.join(f'{s:08X}-{e:08X} {w}' for s, e, w in isl[:40]) + (' ...' if len(isl) > 40 else ''))
        lines.append('')
    # 1ST: what its relink needs (the whole-system link, the next stage: every module's and scene's C built against one
    # symbol map, 1ST's callers included)
    f = js['modules'].get('1ST')
    if f:
        c = f['counts']
        n_c = sum(v for k, v in c.items() if k.startswith('PIN: other C') and 'developer-test' not in k)
        n_t = sum(v for k, v in c.items() if k.startswith('PIN: other C') and 'developer-test' in k)
        n_lit = sum(v for k, v in c.items() if k.startswith('PIN: other file') and 'lit-orig' in k)
        n_dat = sum(v for k, v in c.items() if k.startswith('PIN: other file') and ('data' in k or 'word2' in k))
        n_br = sum(v for k, v in c.items() if k.startswith('PIN: own original code'))
        head = ['## 1ST: what its relink needs', '',
                f'1ST has no export table: everything calls it by address. {len(f["pins"])} of its C functions are named '
                f'from outside it: {n_c} numbers in the C of the modules and scenes (and {n_t} in developer-test '
                f'scenes no row loads), {n_lit} literal words in original code that stays (scene functions not in C, '
                f'the packed modules\' kept functions), {n_dat} data words (X012 0x0607AE24/2C, X017 0x0608B384, the '
                f'scenes\' tables), {n_br} branch of its own hand-written code. {len(f["pins_over"])} of those '
                f'{len(f["pins"])} have C larger than their slot ({sum(cc - s for _, s, cc in f["pins_over"])} bytes '
                f'over), so they can\'t keep their addresses and 1ST can\'t be relinked on its own. Its relink is the '
                f'whole-system link: every module\'s and scene\'s C built against one symbol map (1ST\'s callers '
                f'included), and the original code and data words above relinked or rewritten. The list of the '
                f'functions: the PIN lines in its section below; the scan.json entry "pins" and "pins_over".', '']
        lines[2:2] = head
    open(os.path.join(out_dir, 'scan.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    json.dump(js, open(os.path.join(out_dir, 'scan.json'), 'w'), indent=0)
    print(f'scan: {len(nums)} numbers in the C, {len(words)} words in the files -> {out_dir}/scan.txt')


# ---- the relink ----------------------------------------------------------------------------------------------------
class RelinkError(Exception):
    pass


def symbolise(x, work):
    """copies of the module's C and its "..." includes in WORK, each number naming one of the module's own C function
    starts written FN(0x...) (sf3.h: a symbol under FN_LINKED, the number itself in a slotted build), as
    tools/decomp/symbolize.py did for the scene files; returns (the main copy, {address text: address} of every FN,
    [(file, line, address)] symbolised)"""
    starts = set(x.c)
    done, fns = [], {}
    for p in x.sources:
        text = open(p, encoding='utf-8').read()
        blank = MARKER_CALL_RE.sub(lambda m: ' ' * len(m.group(0)), blank_comments(text))
        out, last = [], 0
        lines_at = [0] + [i + 1 for i, ch in enumerate(text) if ch == '\n']
        for mt in NUM_RE.finditer(blank):
            v = int(mt.group(1), 16)
            if v not in starts: continue
            ls = blank.rfind('\n', 0, mt.start()) + 1
            if re.match(r'\s*#\s*(if|elif)\b', blank[ls:]): continue            # no symbols in #if
            if blank[max(0, mt.start() - 3):mt.start()] == 'FN(': continue      # already one
            out.append(text[last:mt.start()] + f'FN(0x{v:08X})')
            last = mt.end()
            done.append((os.path.relpath(p, ROOT).replace('\\', '/'), bisect.bisect_right(lines_at, mt.start()), v))
        out.append(text[last:])
        new = ''.join(out)
        fns.update(hybrid.fn_refs(new))
        dst = os.path.join(work, os.path.basename(p))
        if os.path.exists(dst): raise RelinkError(f'two sources named {os.path.basename(p)}')
        open(dst, 'w', encoding='utf-8', newline='\n').write(new)
    return os.path.join(work, os.path.basename(x.c_file)), fns, done


def save_mac_asm(x, obj, work):
    """the SAVEMAC wrappers (hybrid.py's): MACH, MACL and PR pushed, the C called, popped; first in the function's
    section. Returns the assembled object or None"""
    if not x.marks['SAVEMAC']: return None
    syms = {}
    for m in re.finditer(r'^[0-9a-f]{8}\s.{6}F\s+(\S+)\s+[0-9a-f]+\s+(\S+)$', hybrid.run([hybrid.tool('objdump'), '-t', obj]), re.M):
        syms[m.group(1)] = m.group(2)
    asm = []
    for a in sorted(x.marks['SAVEMAC']):
        n = f'.orig.0x{a:08X}'
        if n not in syms: raise RelinkError(f'SAVEMAC(0x{a:08X}): no function')
        asm += [f'\t.section {n},"ax",@progbits', '\t.align 2', '\tsts.l\tmach,@-r15', '\tsts.l\tmacl,@-r15',
                '\tsts.l\tpr,@-r15', f'\tmov.l\t.Lsavemac_{a:08X},r0', '\tjsr\t@r0', '\tnop', '\tlds.l\t@r15+,pr',
                '\tlds.l\t@r15+,macl', '\trts', '\tlds.l\t@r15+,mach', '\t.align 2', f'.Lsavemac_{a:08X}:\t.long\t{syms[n]}']
    s = os.path.join(work, 'savemac.s'); open(s, 'w').write('\n'.join(asm) + '\n')
    o = os.path.join(work, 'savemac.o')
    hybrid.run([hybrid.tool('as'), '-big', '-o', o, s])
    return o


ROOM = {}                                            # module -> bytes of its region's end the code must leave free (relink())
# module -> (address, bytes) of a hole inside the region that another build step fills (banks_build.py: X003's items' text at
# BANK_ITEM_TEXT_AT), kept out of the layout like an island but written as nops. Before 25 Nov 2026 that text's start ended
# X003's code (ROOM: everything from there to the region's end, 2,296 bytes, 692 of them free after the island at
# 0x0603ACA4); with a hole the code goes on after it (O73). A third element (5 Dec 2026, spell slots: 1ST's SS_EXT_AT) makes it a
# reservation of RAM instead: written as zeros, not nops, and nothing fills it at build time (the game's own data at run time)
HOLE = {}
# module -> (start, end) of an extension of its code region past its file and BSS (x018room, 25 Nov 2026, OPEN_ISSUES O83),
# used only when the module's code fits no layout of its own region (so every module that relinked before is laid out and
# written exactly as before). The extension's functions are laid out with the others, the original's data and BSS between
# the region's end and the extension's start kept like an island (zeros past the file's end), and the file goes on to the
# end of the code placed there: a longer file, loaded whole by its loaders (GFS reads the size from the disc's directory;
# build_disc moves a file that outgrew its sectors to the track's end). X018 (the options menu and the debug tools, 9,576
# bytes; ENGINE_NOTES "The options menu (X018)"): its BSS is the sliders' handles and records 0x0608A568-0x0608A6C0 and the
# windows' palette buffer 0x0608A6C0-0x0608AEC0; it is loaded only over X017 (the field: X008 x008_field loads X017
# again right after), X014 (the battle map's free cursor: x007_map_look loads X017 there in the same loop and queues X014
# back when it leaves) and X032 (the Campaign select's Options: campsel.c loads X032 again right after), each 27,032 bytes
# or more from 0x06088000; and nothing reads, runs or DMAs 0x0608AEC0-0x0608C000 while X018 is loaded (Beetle's read core
# on the original disc: Work/runs/agents/2026-11-25_x018room.md). 0x0608C000 ends the file at 16 KB (8 sectors)
EXT = {'X018': (0x0608AEC0, 0x0608C000)}
SOFT_PINS = set()                                  # relink(): pins only for a fall-through
# Linker relaxation (23 Nov 2026; the user, round 22: "minor timing differences are acceptable and fall within parity";
# Work/analysis/shrink_levers_2026-11-22.md lever 1): the C compiled with -mrelax and linked with --relax, so a call
# `mov.l @(d,pc),rN; jsr @rN` to a function within bsr's reach (+-4 KB) becomes `bsr`, its pool word dropped when nothing
# else loads it: 2 to 6 bytes a call. ld's other SH relaxation, swapping neighbouring instructions to align loads, is
# turned off, and a function with a switch table keeps its calls (the table's distances are numbers the assembler
# fixed, which a deletion between the table and a case would break): tools/decomp/sh_noalign.py, found by base_lockstep
# (X005 and X012 relaxed ran into an illegal instruction). The instructions keep the compiler's order. Only the relinked (switch-on) builds turn it on (banks_build.py relink: BANKS_RELAX,
# default on; `build --relax` here); every packed and slotted build, the switch-off identity build too, is unchanged.
# A section's relaxed size depends on where it and its callees land, so relink() lays the module out with the unrelaxed
# sizes, links, lays it out again with the sizes that link measured and links again, until no section of the link is
# bigger than the place the layout gave it (RELAX_TRIES)
RELAX = False
RELAX_TRIES = 12
SECTION_RE = re.compile(r'^\s*\d+\s+(\.orig\.\S+)\s+([0-9a-f]+)\s', re.M)


def section_sizes(elf):
    """{section: size} of the .orig.* sections of a linked ELF"""
    return {n: int(sz, 16) for n, sz in SECTION_RE.findall(hybrid.run([hybrid.tool('objdump'), '-h', elf]))}


def pin_grows(x, a, sz, hi, islands, lab):
    """a pinned function whose C is larger than its original slot stays at its address when the bytes after the slot are
    free to take: inside the region, no island there, and overwritten by the same files as its own slot (the other pins
    are checked once all are placed, check_pins); the function after it moves on, as any other does. (15 Nov 2026 for
    X013's x013_ko, removed with no user left; again 16 Nov 2026: the layer calls X002's x002_count_set 0x0602C1A0,
    136 bytes with OPT_SCENARIO_BANKS's own items in a 128-byte slot)"""
    end = a + sz
    return end <= hi and not any(s < end and a < e for s, e, _ in islands) and lab(a, end) <= lab(a, x.c[a]['slot'])


def check_pins(fixed, pins, place):
    """no two fixed ranges (islands, pinned functions) overlap"""
    for (s1, e1), (s2, e2) in zip(fixed, fixed[1:]):
        if s2 < e1: raise RelinkError(f'pinned functions or islands overlap: {s1:08X}-{e1:08X} and {s2:08X}-{e2:08X}')


# Jump pins (24 Nov 2026, the relayout: OPEN_ISSUES O17). A pinned function whose C can't stay at its address (larger than
# the bytes up to the next pinned function, island or overwritten part, or needing an alignment its address lacks) keeps
# only a jump there, as the packed builds' moved functions do (hybrid.pack_stub: `bra; nop` within the bra's reach, else
# `mov.l @(d,pc),r0; jmp @r0; nop` and the target word, r0 being free at a function's entry; KEEPR0's form pushes it);
# its code goes wherever the layout puts the unpinned ones, and the module's own calls reach it directly. A jump
# reserves the long form where those bytes are free, else only the bra's 4 bytes, and the code must then land within
# the bra's reach. Callers outside the module, the original code that stays and data words still name the pin's
# address. Only pins that would otherwise stop the relink (RelinkError) become jumps: a module that relinked before is
# laid out exactly as before. 1ST (89 of its 228 pins on 24 Nov 2026) is what needs it.
PIN_JUMPS = True


def decide_jumps(x, secs, pins, hi, islands, lab):
    """{section: (pin, bytes reserved for its jump, needs the bra's reach)} for the pins that can't keep their C at their
    address (PIN_JUMPS); every other pin as layout() places it"""
    if not PIN_JUMPS: return {}
    at = sorted(int(n.split('.')[2], 16) for n in secs if int(n.split('.')[2], 16) in pins)
    isl = sorted((s, e) for s, e, _ in islands)
    out = {}
    for i, a in enumerate(at):
        n = f'.orig.0x{a:08X}'
        sz, al = secs[n]
        slot = x.c[a]['slot'] - a
        nxt = at[i + 1] if i + 1 < len(at) else hi
        # (5 Dec 2026) the room up to the next pin too: two HELPERs in one host's slot (X003's x003_spec_in_list 0x06038710,
        # 120 bytes, and FIRST_PERSON's x003_fp_sky 0x06038740) share the host's slot end, so `slot` alone let the first keep
        # its 120 bytes over the second (check_pins then stopped the relink: Definitive + FIRST_PERSON never built). A pin
        # whose C reaches the next pin becomes a jump; a layout that relinked before is unchanged (its pins never overlapped)
        if not a % al and (sz <= min(slot, nxt - a) or (pin_grows(x, a, sz, hi, islands, lab) and a + sz <= nxt)): continue
        if a % al == 0 and sz > slot and a in SOFT_PINS: continue          # (a fall-through pin: not pinned, layout() says so)
        stop = min([nxt, hi] + [s for s, e in isl if s >= x.c[a]['slot']])
        long_ = len(hybrid.stub(a, 0, a in x.marks['KEEPR0']))
        fits = lambda r: (r <= slot or a + r <= stop) and lab(a, a + r) <= lab(a, x.c[a]['slot'])
        if fits(long_): out[n] = (a, long_, False)
        elif fits(4): out[n] = (a, 4, True)
        else: raise RelinkError(f'{a:08X} is pinned (named by address elsewhere) and has no room for a jump ({slot} bytes)')
    return out


def layout(x, secs, pins, lo, hi, islands):
    """{section: address}: the C functions one after another in the original's order from lo, each at its section's
    alignment, around the islands (fixed bytes) and the pinned functions (at their own addresses). A function goes
    only where the files that overwrite the module there are among those that overwrite its own slot
    (hybrid.pack_parts: X012's end under X023, X005's under X046, X013's head under combat data), so it is resident
    whenever its old slot was"""
    parts = hybrid.pack_parts(x.base, len(x.data))
    lab = lambda a, b: frozenset(w for s, e, w in parts if s < b and a < e)
    fixed = sorted([(s, e) for s, e, _ in islands])
    place = {}
    for n, (sz, al) in secs.items():
        a = int(n.split('.')[2], 16)
        if a in pins:
            if a % al: raise RelinkError(f'{a:08X} is pinned (named by address elsewhere) but its C needs {al}-alignment')
            if sz > x.c[a]['slot'] - a:
                if a in SOFT_PINS: print(f'{a:08X}: original code falls into it, but its C ({sz} bytes) is larger '
                                         f'than its slot ({x.c[a]["slot"] - a}): not pinned'); continue
                if not pin_grows(x, a, sz, hi, islands, lab):
                    raise RelinkError(f'{a:08X} is pinned (named by address elsewhere) but its C ({sz} bytes) is larger '
                                      f'than its slot ({x.c[a]["slot"] - a})')
            place[n] = a
            fixed.append((a, a + sz))
    fixed.sort()
    check_pins(fixed, pins, place)
    starts = [s for s, _ in fixed]
    at = lo
    for n, (sz, al) in sorted(secs.items(), key=lambda kv: int(kv[0].split('.')[2], 16)):
        a = int(n.split('.')[2], 16)
        if n in place: continue
        own = lab(a, x.c[a]['slot'])
        p = at
        while True:
            p = (p + al - 1) // al * al
            if p + sz > hi:
                raise RelinkError(f'{a:08X} ({sz} bytes) finds no place before {hi:08X}: the code needs more than the '
                                  f'region holds')
            i = bisect.bisect_right(starts, p + sz - 1) - 1
            hit = next(((s, e) for s, e in fixed[max(0, i - 2):i + 1] if s < p + sz and p < e), None)
            if hit: p = hit[1]; continue
            bad = lab(p, p + sz) - own
            if bad:                                     # past the part another file overwrites
                p = min(e for s, e, w in parts if w in bad and s < p + sz and p < e); continue
            break
        place[n] = p
        at = p + sz
    return place


def layout_backfill(x, secs, pins, lo, hi, islands, by_size=False):
    """{section: address} as layout()'s (the original's order, the same alignment and overwrite rules), but a part the
    layout skipped (before an island or a pinned function, or a part another file overwrites, because the next function
    didn't fit there) is kept and the later functions that fit go into it first, in order. For a region that
    layout() leaves with gaps and layout_fit() fills worse (X013 with the Definitive set, 16 Nov 2026: S1's AI search
    needs 1,920 bytes at the end of its code)"""
    parts = hybrid.pack_parts(x.base, len(x.data))
    lab = lambda a, b: frozenset(w for s, e, w in parts if s < b and a < e)
    fixed = sorted([(s, e) for s, e, _ in islands])
    place = {}
    for n, (sz, al) in secs.items():
        a = int(n.split('.')[2], 16)
        if a in pins:
            if a % al: raise RelinkError(f'{a:08X} is pinned (named by address elsewhere) but its C needs {al}-alignment')
            if sz > x.c[a]['slot'] - a:
                if a in SOFT_PINS: continue
                if not pin_grows(x, a, sz, hi, islands, lab):
                    raise RelinkError(f'{a:08X} is pinned (named by address elsewhere) but its C ({sz} bytes) is larger '
                                      f'than its slot ({x.c[a]["slot"] - a})')
            place[n] = a
            fixed.append((a, a + sz))
    fixed.sort()
    check_pins(fixed, pins, place)
    starts = [s for s, _ in fixed]
    gaps = []                                          # [start, end): skipped, free
    at = lo
    for n, (sz, al) in sorted(secs.items(), key=lambda kv: ((-kv[1][0]) if by_size else 0, int(kv[0].split('.')[2], 16))):
        a = int(n.split('.')[2], 16)
        if n in place: continue
        own = lab(a, x.c[a]['slot'])
        done = False
        for g in gaps:                                 # the first skipped part it fits
            p = (g[0] + al - 1) // al * al
            if p + sz <= g[1] and lab(p, p + sz) <= own and not any(s < p + sz and p < e for s, e in fixed):
                place[n] = p
                gaps.remove(g)
                if p > g[0]: gaps.append([g[0], p])
                if p + sz < g[1]: gaps.append([p + sz, g[1]])
                gaps.sort()
                done = True
                break
        if done: continue
        p = at
        while True:
            q = (p + al - 1) // al * al
            if q > p: gaps.append([p, q]); p = q
            if p + sz > hi:
                raise RelinkError(f'{a:08X} ({sz} bytes) finds no place before {hi:08X}: the code needs more than the '
                                  f'region holds')
            i = bisect.bisect_right(starts, p + sz - 1) - 1
            hit = next(((s, e) for s, e in fixed[max(0, i - 2):i + 1] if s < p + sz and p < e), None)
            if hit:
                if hit[0] > p: gaps.append([p, hit[0]])
                p = hit[1]; continue
            bad = lab(p, p + sz) - own
            if bad:
                q = min(e for s, e, w in parts if w in bad and s < p + sz and p < e)
                gaps.append([p, q]); p = q; continue
            break
        place[n] = p
        at = p + sz
    return place


def layout_fit(x, secs, pins, lo, hi, islands, near=None):
    """layout_fit_(), and when a function finds no free part, again with each function put first into the parts only
    the files that overwrite it also overwrite (retail debug mode, 30 Nov 2026, O178: X003's functions an overlay
    overwrites took the best-fitting free parts, among them the resident ones that the head's functions need), and
    when that fails too, with the most constrained functions (the fewest files overwriting their slot) placed first
    into the lowest part they fit, then the same with the functions of one constraint in a seeded random order
    (x3p, 4 Dec 2026: X003 with the debug mode and WIDE_MONSTER_IDS: at 15,368 bytes to place in 15,400 the best-fit
    orders left pieces of 8 bytes that no function fits, and the class order places it; each try is deterministic,
    the first that places is used. Where it still fails the message gives the bytes to place against the free bytes)"""
    try:
        return layout_fit_(x, secs, pins, lo, hi, islands, near)
    except RelinkError as e:
        if 'finds no free part' not in str(e): raise
        need, room = FIT_STATS[0]
        for mode in [True, 'class'] + [('shuffle', i) for i in range(1, SHUFFLE_TRIES + 1)]:
            try:
                return layout_fit_(x, secs, pins, lo, hi, islands, near, specific=mode)
            except RelinkError:
                pass
        try:
            layout_fit_(x, secs, pins, lo, hi, islands, near, specific='dump')     # (the failed layout's inputs to $TMP/layout_fail_<base>.json)
        except RelinkError:
            pass
        raise RelinkError(f'{e}; {SHUFFLE_TRIES + 2} other orders tried too (the functions an overlay '
                          f'overwrites first, the most constrained first, seeded shuffles): the functions still to place need '
                          f'{need} bytes and the free parts hold {room} (the relaxed sizes grow when '
                          f'they move apart (bsr to jsr))')


SHUFFLE_TRIES = 40
FIT_STATS = [(0, 0)]                                # layout_fit_'s last (bytes still to place, bytes in the free parts)


def layout_fit_(x, secs, pins, lo, hi, islands, near=None, specific=False):
    """{section: address} as layout()'s, but the functions placed biggest first, each into the free part (between
    the islands and the pinned functions) it fits best: for a region cut into many parts by islands, where the
    original's order leaves a gap before each island that the functions after it can't use (1ST: 84 islands, SGL's
    hand-written code among its C). The same alignment and overwrite rules. near ({section: pin}, jump pins with room
    for a bra only): those go first, each within the bra's reach of its pin"""
    near = near or {}
    parts = hybrid.pack_parts(x.base, len(x.data))
    lab = lambda a, b: frozenset(w for s, e, w in parts if s < b and a < e)
    fixed = sorted([(s, e) for s, e, _ in islands])
    place = {}
    for n, (sz, al) in secs.items():
        a = int(n.split('.')[2], 16)
        if a in pins:
            if a % al: raise RelinkError(f'{a:08X} is pinned (named by address) but its C needs {al}-alignment')
            if sz > x.c[a]['slot'] - a:
                if a in SOFT_PINS: print(f'{a:08X}: original code falls into it, but its C ({sz} bytes) is larger '
                                         f'than its slot ({x.c[a]["slot"] - a}): not pinned'); continue
                if not pin_grows(x, a, sz, hi, islands, lab):
                    raise RelinkError(f'{a:08X} is pinned (named by address) but its C ({sz} bytes) is larger than its '
                                      f'slot ({x.c[a]["slot"] - a})')
            place[n] = a
            fixed.append((a, a + sz))
    fixed.sort()
    check_pins(fixed, pins, place)
    # the free parts, cut where the files overwriting the module change (each part one overwrite set)
    cuts = sorted({lo, hi} | {c for s, e, w in parts for c in (s, e) if lo < c < hi})
    free, cur = [], lo
    for s, e in fixed + [(hi, hi)]:
        if s > cur:
            for c0, c1 in zip(cuts, cuts[1:]):
                a0, a1 = max(cur, c0), min(s, c1)
                if a0 < a1: free.append([a0, a1])
        cur = max(cur, e)
    FIT_STATS[0] = (sum(v[0] for k, v in secs.items() if k not in place), sum(g[1] - g[0] for g in free))
    if specific == 'dump':                             # the inputs of a layout no order places, for an offline search (ssr2, 8 Dec 2026)
        items = [[n, sz, al, sorted(map(str, lab(int(n.split('.')[2], 16), x.c[int(n.split('.')[2], 16)]['slot']))),
                  near.get(n)] for n, (sz, al) in secs.items() if n not in place]
        json.dump({'base': x.base, 'lo': lo, 'hi': hi, 'free': [[g[0], g[1], sorted(map(str, lab(g[0], g[1])))] for g in free],
                   'items': items}, open(os.path.join(os.environ.get('TMP') or tempfile.gettempdir(), f'layout_fail_{x.base:08X}.json'), 'w'))
        raise RelinkError('finds no free part: dumped')
    if isinstance(specific, tuple) and FIT_STATS[0][0] > FIT_STATS[0][1]:
        raise RelinkError('finds no free part: the functions need more than the free parts hold')   # (no shuffle helps)
    if isinstance(specific, tuple) or specific == 'class':   # (the functions with the fewest overwriting files first)
        rnd = random.Random(specific[1]) if isinstance(specific, tuple) else None
        cls = {n: len(lab(int(n.split('.')[2], 16), x.c[int(n.split('.')[2], 16)]['slot'])) for n in secs}
        order = sorted(secs.items(), key=lambda kv: (kv[0] not in near, cls[kv[0]], rnd.random() if rnd else -kv[1][0],
                                                     int(kv[0].split('.')[2], 16)))
    else:
        order = sorted(secs.items(), key=lambda kv: (kv[0] not in near, -kv[1][0], int(kv[0].split('.')[2], 16)))
    for n, (sz, al) in order:
        if n in place: continue
        a = int(n.split('.')[2], 16)
        own = lab(a, x.c[a]['slot'])
        best = None
        for g in free:
            p = (g[0] + al - 1) // al * al
            if n in near:                              # the first place in this part within the bra's reach
                p = max(p, (near[n] + 4 - 4096 + al - 1) // al * al)
                if not hybrid.near(near[n], p): continue
            if p + sz > g[1] or not lab(g[0], g[1]) <= own: continue
            if isinstance(specific, tuple) or specific == 'class': k = (p,)          # the lowest part it fits
            else: k = (-len(lab(g[0], g[1])) if specific else 0, g[1] - p - sz, p)
            if best is None or k < best[0]: best = (k, g, p)
        if best is None:
            raise RelinkError(f'{a:08X} ({sz} bytes) finds no free part' + (f' within a bra of its pin' if n in near else '')
                              + f': {sum(g[1] - g[0] for g in free)} bytes left in '
                              f'{len(free)} parts, the largest {max((g[1] - g[0] for g in free), default=0)}')
        _, g, p = best
        place[n] = p
        free.remove(g)
        if p > g[0]: free.append([g[0], p])
        if p + sz < g[1]: free.append([p + sz, g[1]])
    return place


def relink(name, out_dir, pins=(), verbose=False, game=None):
    """the module linked normally; returns a dict for the manifest (raises RelinkError where it can't).
    game (the whole-game link, tools/decomp/link_game.py): dict(map_dir=the folder holding 1st_map.h, first={old:
    new} 1ST's functions): the C compiled with GAME_LINKED (sf3.h's FN1ST() names 1ST's functions at their linked
    addresses), and words outside the new code naming a moved function of 1ST get its new address too"""
    x = mods()[name]
    lo = min(x.starts)
    hi = max(x.slot[a] for a in x.starts)
    _, _, isl = islands_of(x)
    islands = [(s, e, w) for s, e, w in isl]
    hole = HOLE.get(name)
    if hole:
        if not (lo <= hole[0] and hole[0] + hole[1] <= hi): raise RelinkError(f'the hole {hole[0]:08X}+{hole[1]} is outside the region')
        if any(s < hole[0] + hole[1] and hole[0] < e for s, e, _ in islands):
            raise RelinkError(f'an island lies in the hole {hole[0]:08X}-{hole[0] + hole[1]:08X}')
        islands.append((hole[0], hole[0] + hole[1], 'hole (reserved, zeros)' if len(hole) > 2 else 'hole (filled by the banks step)'))
        islands.sort()
    # the C functions the module's own original code (hand-written, kept under option C) branches to: a bsr or bra
    # can't be relocated, so they keep their addresses (1ST: SGL's 0x0600FEB2 bsr 0x0600FF3E)
    ob = orig_branches(x)
    pins = {p for p in pins if p in x.c} | {f for pc, mn, t, (wh, f) in ob if wh == 'start'}
    # a fall-through pin whose C doesn't fit its slot is dropped with a note (1ST's 0x0601571A: two bytes nothing calls
    # any more, 1st_sgl5.c), not an error
    SOFT_PINS.clear(); SOFT_PINS.update(f for pc, mn, t, (wh, f) in ob if mn == 'falls into' and f not in
                                        {g for pc2, mn2, t2, (wh2, g) in ob if mn2 != 'falls into'})
    if verbose:
        for pc, mn, t, (wh, f) in ob:
            print(f'{name}: original code {pc:08X} {mn} {t:08X} ({wh} of C {f:08X})'
                  + (': pinned' if wh == 'start' else ': the middle of C, left as it is (stale)'))
    first = min(x.c)                                   # the first function stays at the region's start anyway
    work = tempfile.mkdtemp(prefix='relinkmod_')
    try:
        main_c, fns, symbolised = symbolise(x, work)
        fn_h = os.path.join(work, '_fn.h')
        open(fn_h, 'w').write(''.join(f'extern char _fn_0x{t}[];\n' for t in fns))
        obj = os.path.join(work, 'c.o')
        gflags = ['-DGAME_LINKED'] if game and name != '1ST' else []
        gcc = [hybrid.tool('gcc'), *hybrid.CFLAGS, *(['-mrelax'] if RELAX else []), '-DFN_LINKED', *gflags, '-include', fn_h,
               '-I', os.path.join(ROOT, 'decomp', 'include'), '-I', work, '-I', os.path.dirname(x.c_file),
               *(['-I', game['map_dir']] if gflags else [])]
        post = None
        if RELAX:                                      # the call relaxation only: not ld's load alignment, not in a
            import sh_noalign                          # function with a switch table (sh_noalign.py)
            post = sh_noalign.relax_safe
        bc = hybrid._bc()                              # the object is kept by what the compiler sees (buildcache.py)
        if bc: bc.cc_obj(gcc, main_c, obj, post, ('sh_noalign.py',))
        else:
            hybrid.run([*gcc, '-c', main_c, '-o', obj])
            if post: post(obj)
        heads = hybrid.run([hybrid.tool('objdump'), '-h', obj])
        secs = {n: (int(sz, 16), 1 << int(al)) for n, sz, al in
                re.findall(r'^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s+[0-9a-f]+\s+[0-9a-f]+\s+[0-9a-f]+\s+2\*\*(\d+)', heads, re.M)}
        stray = [n for n, (sz, al) in secs.items() if sz and (n in ('.text', '.data', '.rodata', '.bss') or n.startswith('.rodata.'))]
        if stray: raise RelinkError(f'code or data outside ORIG() sections: {stray}')
        secs = {n: v for n, v in secs.items() if n.startswith('.orig.')}
        wrap = save_mac_asm(x, obj, work)
        if wrap:
            for a in x.marks['SAVEMAC']:
                n = f'.orig.0x{a:08X}'; secs[n] = (secs[n][0] + 24, max(4, secs[n][1]))
        # HELPER() functions (a build option's code that is not an original function, hybrid.helper_slots): the option-off
        # packed build the relink follows has no report line for them, so the module gets one here, its slot the tail of
        # the function that holds it. Placed freely like any other function, unless another build names it by address
        # (helper_pins: X007's and X006's calls into X012's, FIRST_PERSON's between X003 and X006): then pinned
        for n in secs:
            h = int(n.split('.')[2], 16)
            if h in x.marks['HELPER'] and h not in x.c:
                host = max((a for a in x.c if a < h), default=None)
                if host is None or h >= x.c[host]['slot']:
                    raise RelinkError(f'HELPER(0x{h:08X}) is not inside the slot of a C function')
                x.c[h] = dict(slot=x.c[host]['slot'], size=secs[n][0], sec=n, kept=False, moved=False, helper=True)
        hpins = helper_pins(x)
        pins |= hpins
        if verbose and hpins: print(f'{name}: HELPERs named by address elsewhere, pinned: '
                                    + ' '.join(f'{a:08X}' for a in sorted(hpins)))
        missing = sorted(set(x.c) - {int(n.split('.')[2], 16) for n in secs})
        if missing: raise RelinkError(f'the packed build has functions this C doesn\'t: {" ".join(f"{a:08X}" for a in missing[:6])}')
        extra = sorted({int(n.split('.')[2], 16) for n in secs} - set(x.c))
        if extra: raise RelinkError(f'C functions the packed build doesn\'t have: {" ".join(f"{a:08X}" for a in extra[:6])}')
        # ROOM (banks_build.relink): the last bytes of the region are another file's (X007: S1's battle functions and the
        # battle block of OPT_SCENARIO_BANKS follow the code; X013: S1's AI search). The layout is told the
        # region ends there; the original's order, which leaves a gap before an island (a part skipped for a big function),
        # then fails and layout_fit fills the gaps. What still doesn't fit is reported with its sizes, never dropped
        hi_lay = hi - ROOM.get(name, 0)
        if name == 'X039':                             # X039's reservations (the continuation record) end its code:
            import x039_map                            # tools/decomp/x039_map.json (23 Nov 2026)
            hi_lay = min(hi_lay, x039_map.code_limit())

        parts = hybrid.pack_parts(x.base, len(x.data))
        lab = lambda a, b: frozenset(w for s, e, w in parts if s < b and a < e)
        jumped = {}                                    # {section: (pin, reserved, bra only)}: decide_jumps, per layout

        def arrange(secs):
            jumped.clear(); jumped.update(decide_jumps(x, secs, pins, hi_lay, islands, lab))
            if not jumped: return arrange2(secs, pins, islands)
            pins_j = pins - {a for a, r, nb in jumped.values()}
            isl_j = sorted(islands + [(a, a + r, 'jump') for a, r, nb in jumped.values()])
            near = {n: a for n, (a, r, nb) in jumped.items() if nb}
            place, how = arrange2(secs, pins_j, isl_j)
            if any(not hybrid.near(a, place[n]) for n, a in near.items()):
                place, how = layout_fit(x, secs, pins_j, lo, hi_lay, isl_j, near), 'biggest first into the free parts (layout_fit)'
            return place, how

        def arrange2(secs, pins, islands):
            try:
                return layout(x, secs, pins, lo, hi_lay, islands), "in the original's order"
            except RelinkError:                        # the order wastes the gaps before the islands: fill them
                first_err = None
                try:
                    return layout_fit(x, secs, pins, lo, hi_lay, islands), 'biggest first into the free parts (layout_fit)'
                except RelinkError as ex:
                    if hi_lay >= hi: raise                 # (no ROOM; or the region with its EXT)
                    first_err = str(ex)
                try:                                   # (only under ROOM: the other builds' layouts don't change)
                    try:
                        return (layout_backfill(x, secs, pins, lo, hi_lay, islands),
                                "in the original's order, later functions into the parts it skipped (layout_backfill)")
                    except RelinkError:                # biggest first, the smaller ones into what it skips
                        return (layout_backfill(x, secs, pins, lo, hi_lay, islands, by_size=True),
                                'biggest first from the start, smaller ones into the parts it skipped (layout_backfill)')
                except RelinkError:
                    raise RelinkError(f'{first_err}; the code must end before {hi_lay:08X} (ROOM: {hi - hi_lay} of the '
                                      f'region holds {hi - lo} bytes, the rest is another file\'s) but its functions need '
                                      f'{sum(v[0] for v in secs.values())} bytes plus {sum(e - s for s, e, _ in islands)} '
                                      f'of islands in the {hi_lay - lo} left')

        elf = os.path.join(work, 'c.elf')

        def link(place):
            new = {int(n.split('.')[2], 16): a for n, a in place.items()}
            lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
            lds += [f'PROVIDE(__fn_0x{t} = 0x{new.get(a, a):08X});' for t, a in fns.items()]
            lds += ['SECTIONS {'] + [f'  {n} 0x{a:08X} : {{ *({n}) }}' for n, a in sorted(place.items(), key=lambda kv: kv[1])]
            lds += [f'  /DISCARD/ : {{ *(.comment) *(.note*) *(.eh_frame*) {hybrid.DATA_AT_DISCARD} }}', '}']
            ld = os.path.join(work, 'c.ld'); open(ld, 'w').write('\n'.join(lds) + '\n')
            # (relaxed: a section that came out bigger than its place would overlap the next one; the sizes are checked
            # below instead, so ld's own overlap check is off for these links)
            hybrid.run([hybrid.tool('ld'), '-EB', *(['--relax', '--no-check-sections'] if RELAX else []), '-T', ld, '-o', elf,
                        *([wrap] if wrap else []), obj])
            return new

        def first_layout():
            try:
                return arrange(secs)
            except RelinkError:
                if not RELAX: raise
            # (o73, 25 Nov 2026) the first layout uses the unrelaxed sizes, so a module whose unrelaxed code doesn't fit
            # (X003: 16,096 bytes in its room, 15,860 relaxed) failed although its relaxed code does. Link the sections one
            # after another once (no region, no islands) to measure the relaxed sizes and lay those out: the loop below
            # then settles them as before, and fails with the layout's message if they don't fit either
            at, scratch = lo, {}
            for n, (sz, al) in sorted(secs.items()):
                at = (at + al - 1) // al * al
                scratch[n] = at; at += sz
            link(scratch)
            rs = section_sizes(elf)
            return arrange({n: (min(rs[n], sz), al) for n, (sz, al) in secs.items()})

        ext = None                                     # EXT's (start, end) once the region alone holds no layout
        try:
            place, how = first_layout()
        except RelinkError as ex:
            if name not in EXT: raise
            ext = EXT[name]
            if not (hi <= x.end <= ext[0] < ext[1]): raise RelinkError(f'EXT {ext[0]:08X}-{ext[1]:08X} is not past the file\'s end {x.end:08X}')
            islands.append((hi, ext[0], 'ext-gap: the data and BSS before the extension'))
            islands.sort()
            hi_lay = ext[1]
            try:
                place, how = first_layout()
            except RelinkError as ex2:
                raise RelinkError(f'{ex2} (the region and its extension {ext[0]:08X}-{ext[1]:08X}, EXT)')
            how += f' into the region and its extension {ext[0]:08X}-{ext[1]:08X} (EXT; the region alone: {str(ex)[:120]})'
        top = ext[1] if ext else hi                    # the end of the code's room
        new = link(place)
        relaxed = None
        if RELAX:                                      # the sizes the relaxed link measures, until they hold
            unrelaxed = sum(v[0] for v in secs.values())
            res = dict(secs)
            for it in range(RELAX_TRIES):
                sz = section_sizes(elf)
                for _ in range(3):                     # (8 Dec 2026, dcp7) objdump -h of the same file sometimes lists fewer sections (st5's
                    if all(n in sz for n in res): break    # X025, dcp7's S1 switches-off X017: KeyError '.orig.0x0608875C'): read again
                    sz = section_sizes(elf)
                if it == 0:                            # (each no bigger than unrelaxed: the first layout holds them)
                    res = {n: (sz[n], al) for n, (s, al) in res.items()}
                else:
                    over = [n for n in res if sz[n] > res[n][0]]
                    if not over: break
                    for n in over: res[n] = (sz[n], res[n][1])
                place, how = arrange(res)
                new = link(place)
            else:
                raise RelinkError(f'relaxation: the sections\' sizes did not settle in {RELAX_TRIES} layouts')
            # (7 Dec 2026, st6) `sz` is the settled link's sizes already (the loop broke on them). st5's S2 switches-off fitcheck
            # died here with KeyError '.orig.0x0607800C' (X025) from a second objdump of that same file; the same relink then
            # passed four times. Read again only if a section is missing, and name it instead of a KeyError
            lost = [n for n in secs if n not in sz]
            if lost:
                sz = section_sizes(elf)
                lost = [n for n in secs if n not in sz]
                if lost: raise RelinkError(f'the relaxed link {elf} lacks {len(lost)} of the module\'s sections ({lost[:3]}): objdump lists {len(sz)}')
            secs = {n: (sz[n], al) for n, (s, al) in secs.items()}
            relaxed = (unrelaxed, sum(v[0] for v in secs.values()), it)
        img = os.path.join(work, 'c.bin')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '--wildcard', '-j', '.orig.*', elf, img])
        code = open(img, 'rb').read()
        vlo = min(place.values())
        # an FN or a function the C calls by its own name that isn't in the module: a number left over
        und = re.findall(r'^\s+U\s+(\S+)$', hybrid.run([hybrid.tool('nm'), elf]), re.M)
        if und: raise RelinkError(f'undefined symbols: {und[:6]}')
        data = bytearray(x.data)
        if ext: data += bytes(ext[1] - x.base - len(data))  # (EXT: the BSS before the extension zero; trimmed below)
        isl_at = lambda a: any(s <= a < e for s, e, _ in islands)
        for a in list(range(lo, hi, 2)) + (list(range(ext[0], ext[1], 2)) if ext else []):   # the code region: nop, but the
            if not isl_at(a) or (hole and hole[0] <= a < hole[0] + hole[1]): data[a - x.base:a - x.base + 2] = b'\x00\x09'   # islands keep their bytes
        if hole and len(hole) > 2: data[hole[0] - x.base:hole[0] - x.base + hole[1]] = bytes(hole[1])    # (a reservation: zeros)
        used = bytearray(top - lo)
        for n, a in place.items():
            sz = secs[n][0]
            if a < lo or a + sz > top: raise RelinkError(f'{n} placed outside the region')
            if any(used[a - lo:a - lo + sz]) or any(isl_at(b) for b in range(a, a + sz, 2)):
                raise RelinkError(f'{n} at {a:08X} overlaps other code or an island')
            used[a - lo:a - lo + sz] = b'\1' * sz
            data[a - x.base:a - x.base + sz] = code[a - vlo:a - vlo + sz]
        jumps = []                                     # the jump pins: a jump at the pin to where its code went
        for n, (p, r, nb) in sorted(jumped.items(), key=lambda kv: kv[1][0]):
            j = hybrid.pack_stub(p, place[n], p in x.marks['KEEPR0'])
            if len(j) > r: raise RelinkError(f'the jump at {p:08X} needs {len(j)} bytes, {r} reserved')
            if any(used[p - lo:p - lo + len(j)]) or any(isl_at(b) for b in range(p, p + len(j), 2)):
                raise RelinkError(f'the jump at {p:08X} overlaps code or an island')
            used[p - lo:p - lo + len(j)] = b'\1' * len(j)
            data[p - x.base:p - x.base + len(j)] = j
            jumps.append((p, place[n], len(j)))
        jpins = {p for p, t, k in jumps}
        # words outside the new code naming a C function's start: the export stubs and every pointer in data or in
        # the original code that stays (4-aligned); one at 2 mod 4, or naming the middle of a C function, is listed
        fixed, odd, middle = [], [], []
        outside = [(x.base, lo)] + [(s, e) for s, e, w in islands if not w.startswith(('hole', 'ext-gap'))] + [(hi, x.end)]   # (a hole holds nops)
        stub_words = {a + 8 for a, _ in x.stubs}
        for s, e in outside:
            for a in range(s, e - 3, 2):
                v = struct.unpack_from('>I', x.data, a - x.base)[0]
                if v in new:
                    if a % 4: odd.append((a, v)); continue
                    if new[v] != v: struct.pack_into('>I', data, a - x.base, new[v])
                    fixed.append((a, v, new[v], a in stub_words))
                elif a % 4 == 0 and x.where(v)[0] == 'inside' and v % 2 == 0:
                    middle.append((a, v))
        # the whole-game link: words outside the new code naming a moved function of 1ST (the module's data and the
        # original code that stays: X012 0x0607AE24/2C, X017 0x0608B384); and any word in the new code naming one,
        # which would be a number the C still has (symbolize_1st.py turns them into FN1ST()): listed
        first_fixed, first_left = [], []
        if game and game.get('first') and name != '1ST':
            moved1 = {o: n for o, n in game['first'].items() if o != n}
            for s, e in outside:
                for a in range((s + 3) & ~3, e - 3, 4):
                    v = struct.unpack_from('>I', data, a - x.base)[0]
                    if v in moved1:
                        struct.pack_into('>I', data, a - x.base, moved1[v]); first_fixed.append((a, v, moved1[v]))
            news = set(game['first'].values())        # (an old start that is another function's new one is a name)
            for n, a in place.items():
                for o in range((a + 3) & ~3, a + secs[n][0] - 3, 4):
                    v = struct.unpack_from('>I', data, o - x.base)[0]
                    if v in moved1 and v not in news and v not in new: first_left.append((o, v))
        if hole and bytes(data[hole[0] - x.base:hole[0] - x.base + hole[1]]) != (bytes(hole[1]) if len(hole) > 2 else b'\x00\x09' * (hole[1] // 2)):
            raise RelinkError(f'the hole {hole[0]:08X}+{hole[1]} is not all nops (the banks step writes there)')
        # the original code that stays: a branch of its into a C function (it can't be rewritten)
        br = [(pc, mn, t) for pc, mn, t, (wh, f) in orig_branches(x) if (new.get(f, f) != f and f not in jpins and not (mn == 'falls into' and f in SOFT_PINS)) or wh == 'inside']
        if br: raise RelinkError(f'original code that stays branches into C that moves: ' +
                                 ', '.join(f'{pc:08X} {mn} {t:08X}' for pc, mn, t in br[:4]))
        end = max(a + secs[n][0] for n, a in place.items())
        # DATA_AT (a build option's data, hybrid.py): over the module's data, outside the code region
        data_at = hybrid.put_data_at(data, x.base, obj, work, [(lo, hi)] + ([ext] if ext else []))
        ext_code = 0
        if ext:                                        # the file ends with the code placed in the extension
            ext_code = sum(secs[n][0] for n, a in place.items() if a >= ext[0])
            ext_end = max([a + secs[n][0] for n, a in place.items() if a >= ext[0]], default=x.end)
            del data[max(len(x.data), (ext_end - x.base + 3) & ~3):]
        os.makedirs(out_dir, exist_ok=True)
        out = os.path.join(out_dir, name + '.BIN')
        if not (os.path.exists(out) and open(out, 'rb').read() == bytes(data)):
            open(out, 'wb').write(data)
        free = ((hi - lo) + (ext[1] - ext[0] if ext else 0) - sum(secs[n][0] for n in place)
                - sum(e - s for s, e, w in islands if not w.startswith('ext-gap')) - sum(k for p, t, k in jumps))
        isl_kept = [i for i in islands if not i[2].startswith('ext-gap')]
        dead = sum(1 for s, e, w in islands if w.startswith('original code'))
        moved = sum(1 for o, a in new.items() if o != a)
        head = (f'{name}: {len(place)} functions linked {how} from {lo:08X} (the region {lo:08X}-{hi:08X}, {hi - lo} bytes; '
                f'the code ends at {end:08X}, {top - end} bytes free at the end, {free} free in all), {moved} at a new '
                f'address, {len({p_ for p_ in pins if new.get(p_) == p_})} pinned ({" ".join(f"{p:08X}" for p in sorted({p_ for p_ in pins if new.get(p_) == p_}))}); '
                f'{len(isl_kept)} islands kept ({sum(e - s for s, e, _ in isl_kept)} bytes, {dead} of them original code '
                f'that stays); {sum(1 for f in fixed if f[3])} export stubs and {sum(1 for f in fixed if not f[3])} '
                f'other words updated; {len(symbolised)} numbers in the C symbolised'
                + (f'; {len(jumps)} pins reached through a jump at their address ({sum(1 for p, t, k in jumps if k == 4)} '
                   f'a bra, {sum(k for p, t, k in jumps)} bytes)' if jumps else '')
                + (f'; {len(first_fixed)} words naming 1ST updated' if game and name != '1ST' else '')
                + (f'; {len(first_left)} words in the new code still name a moved 1ST function (numbers left?)'
                   if first_left else '')
                + (f'; {len(data_at)} DATA_AT runs over its data' if data_at else '')
                + (f'; relaxed: {relaxed[0] - relaxed[1]} bytes smaller than unrelaxed ({relaxed[0]} -> {relaxed[1]}, '
                   f'{relaxed[2] + 1} layouts)' if relaxed else '')
                + (f'; EXT: the extension {ext[0]:08X}-{ext[1]:08X} holds {ext_code} bytes of code, the file {len(data)} bytes '
                   f'(the original {len(x.data)})' if ext else ''))
        with open(out + '.map', 'w', encoding='utf-8', newline='\n') as m:
            m.write(head + '\n')
            m.write('islands: ' + ', '.join(f'{s:08X}-{e:08X} {w}' for s, e, w in islands) + '\n')
            for o, a in sorted(new.items()): m.write(f'{o:08X} -> {a:08X}  {secs[f".orig.0x{o:08X}"][0]:5d} bytes'
                                                    + ('  pinned' if o in pins else '') + '\n')
            for a, v, w, st in fixed:
                if v != w: m.write(f'{"stub" if st else "word"} at {a:08X}: {v:08X} -> {w:08X}\n')
            for a, v in odd: m.write(f'not updated (2 mod 4): word at {a:08X} = {v:08X}\n')
            for a, v in middle: m.write(f'not updated (names the middle of a C function): word at {a:08X} = {v:08X}\n')
            for f, ln, v in symbolised: m.write(f'symbolised: {f}:{ln} 0x{v:08X}\n')
            for a, v, w in first_fixed: m.write(f'1ST word at {a:08X}: {v:08X} -> {w:08X}\n')
            for ln in data_at: m.write(ln + '\n')
            for p, t, k in jumps: m.write(f'jump at {p:08X} ({k} bytes) -> {t:08X}\n')
            for a, v in first_left: m.write(f'in the new code, a word naming 1ST\'s moved {v:08X} at {a:08X}\n')
        print(head, flush=True)
        if verbose:
            for a, v in odd: print(f'  2 mod 4: word at {a:08X} = {v:08X} (not updated)')
            for a, v in middle: print(f'  names the middle of a C function: word at {a:08X} = {v:08X}')
        return dict(module=name, base=x.base, size=len(data), ovl=None, relinked=True, lo=lo, hi=hi, end=end,
                    free=free, pinned=sorted({p_ for p_ in pins if new.get(p_) == p_}), map=[[o, a, secs[f'.orig.0x{o:08X}'][0]] for o, a in sorted(new.items())],
                    islands=[[s, e] for s, e, w in islands if not w.startswith(('hole', 'ext-gap'))], odd=odd, middle=middle,
                    **({'hole': list(hole)} if hole else {}),
                    # (sync4b, 27 Nov 2026) the region's end the code had to leave (ROOM: another file's; X039's reservations):
                    # inside `free`, which counts the whole region, but not the code's (fitcheck.py's spare leaves it out)
                    **({'room': hi - hi_lay} if not ext and hi_lay < hi else {}),
                    **({'ext': list(ext), 'ext_code': ext_code, 'orig_size': len(x.data)} if ext else {}),
                    **({'jumps': [list(j) for j in jumps]} if jumps else {}),
                    # (cs7, 15 Dec 2026) each function's section alignment where it isn't 4 (the builder's relinked estimate,
                    # tools/decomp/codespace.py --relinked, lays the functions out again with a choice's sizes)
                    align=[[o, secs[f'.orig.0x{o:08X}'][1]] for o in sorted(new) if secs[f'.orig.0x{o:08X}'][1] != 4],
                    **({'relaxed': True, 'unrelaxed': relaxed[0]} if relaxed else {}))
    finally:
        shutil.rmtree(work, ignore_errors=True)


def _worker_init(packed, relax, room, hole=None):
    """a pool worker (parjobs.py; also run in this process with one worker): the settings the caller set on this module,
    and the packed build's modules read once"""
    global PACKED, RELAX
    PACKED, RELAX = packed, relax
    ROOM.clear(); ROOM.update(room)
    HOLE.clear(); HOLE.update(hole or {})
    mods(packed)


def _worker_relink(item):
    """relink(name, out_dir, pins) of ITEM (name, out_dir, pins) -> ('ok', the manifest entry, the lines it printed) or
    ('bad', why it was not relinked, the lines)"""
    import io, contextlib
    name, out_dir, pins = item
    buf = io.StringIO()
    try:
        with contextlib.redirect_stdout(buf):
            return 'ok', relink(name, out_dir, pins), buf.getvalue()
    except (RelinkError, SystemExit) as ex:
        return 'bad', str(ex), buf.getvalue()


def relink_all(names, out_dir, pins_js, what='modules'):
    """the modules NAMES relinked in SF3_BUILD_JOBS worker processes (parjobs.py), as one at a time -> (manifest entries,
    {name: why not}); the lines they printed come out in module order; a module not relinked is printed NOT RELINKED"""
    import importlib, parjobs
    me = importlib.import_module('relink_modules')     # (run as a script, this file is __main__: the workers import it by name)
    res = parjobs.map_ordered(me._worker_relink, [(n, out_dir, tuple(pins_js.get(n, ()))) for n in names], me._worker_init,
                              (PACKED, RELAX, dict(ROOM), dict(HOLE)), what=what)
    man, bad = [], {}
    for n, (kind, v, text) in zip(names, res):
        print(text, end='', flush=True)
        if kind == 'ok': man.append(v)
        else:
            bad[n] = v; print(f'{n}: NOT RELINKED: {v}', flush=True)
    return man, bad


def build(names, out_dir, verbose=False):
    # the PINs come from the scan: without one, or with one older than the C, a function another file calls by address
    # moves (S2 X1BTL221 calls X022 0x06072C3C directly): scan_pins scans again then
    pins_js = scan_pins(out_dir)
    man, bad = [], {}
    for n in names:
        try:
            man.append(relink(n, out_dir, pins_js.get(n, ()), verbose))
        except (RelinkError, SystemExit) as e:
            bad[n] = str(e)
            print(f'{n}: NOT RELINKED: {e}', flush=True)
            for p in (os.path.join(out_dir, n + '.BIN'), os.path.join(out_dir, n + '.BIN.map')):
                if os.path.exists(p): os.remove(p)
    mf = os.path.join(out_dir, 'manifest.json')
    old = [m for m in (json.load(open(mf)) if os.path.exists(mf) else []) if m['module'] not in names]
    json.dump(sorted(old + man, key=lambda m: m['module']), open(mf, 'w'), indent=0)
    print(f'{len(man)} relinked, {len(bad)} not: ' + '; '.join(f'{k}: {v[:160]}' for k, v in bad.items()))
    return man, bad


def main():
    global PACKED
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['scan', 'build'])
    ap.add_argument('modules', nargs='*')
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--packed', default=PACKED)
    ap.add_argument('-v', '--verbose', action='store_true')
    ap.add_argument('--relax', action='store_true', help='linker relaxation (-mrelax, --relax): RELAX')
    ap.add_argument('--hole', action='append', default=[], metavar='MODULE:ADDR:BYTES[:zero]',
                    help='a hole kept out of the module layout (HOLE); :zero makes it a reservation, zero-filled (5 Dec 2026)')
    a = ap.parse_args()
    PACKED = a.packed
    for h in a.hole:
        m, at, n, *z = h.split(':')
        HOLE[m.upper()] = (int(at, 0), int(n, 0), 0) if z == ['zero'] else (int(at, 0), int(n, 0))
    global RELAX
    RELAX = a.relax
    if a.cmd == 'scan':
        mods(a.packed); scan(a.out)
    else:
        mods(a.packed)
        build([m.upper() for m in a.modules] or sorted(build_modules.MODULES), a.out, a.verbose)


if __name__ == '__main__':
    main()
