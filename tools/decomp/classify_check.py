"""The code/data check (10 Nov 2026): every decision the decomp made about which bytes are code (a function's slot,
which the C build overwrites) and which are data (kept as the original's bytes), checked against what the original
game does, and a register of every segment the evidence doesn't confirm.

    python -I tools/decomp/classify_check.py [--disc S3|S1|S2|PD|all] [--no-modules] [--md docs/CODE_DATA_REGISTER.md]

The decisions:
- scene files (X1*.BIN at 0x0605E000) of the four discs: tools/decomp/scenes.py's function starts (its analysis
  cache, Work/decomp_build/<D>/scenes/cache, read as it is; a file whose cache entry is stale is analysed here, the
  cache left alone), each function's slot as tools/decomp/hybrid.py makes it (its code and literal pool, rounded to
  4, never past the next start; a KEEP(), or the build report's POOL/CKEEP words, ends it); which functions are in C
  from the generated source of the last build (<build>/src/<FILE>.c: ORIG lines);
- the S3 engine modules and 1ST (tools/decomp/build_modules.py's list): hybrid.py's starts (the disassembler's, plus
  the C's ORIG and ENTRY, less MIDDLE), slots as above, KEEP() and the packed build's POOL/CKEEP words.
Everything outside the slots is data (the header's jump stubs are a class of their own: code by nature, kept as the
header).

The evidence:
1. Executed and read bytes from states the game itself made (emu/classify_trace.py, the read-tracing core): every
   load state of each scene file's rows (as emu/scene_cover.py plays them, and with --visit's talks on S3), S3's
   real-play states and a power-on run for the modules and 1ST. Reads exclude PC-relative loads (a function's own
   literal pool is never "read"), but a switch table read through mova is. Reads by the copy routines found to copy
   modules out whole (classify_trace.COPIERS) are kept apart: they say nothing about code.
2. Static references into each segment: calls (bsr, jsr through a literal), jumps (a branch from another function,
   jmp through a literal), reads through a literal's address, other literal pointers, mova, pointer-table words in
   data, header/export stubs; for the modules also words in the other S3 files naming the address.

Classes per segment:
- confirmed code: some instruction executed; nothing read as data but its own literals and switch tables;
- confirmed data: read as data (by either CPU or DMA), never executed;
- conflict: the evidence says the other way, or both (diagnosed: a table taken as a function, data inside a slot,
  an executed literal pool, code entered inside a slot or outside every slot, a function's own code outside its
  slot...); those the C marks or explains (KEEP, MIDDLE, TAIL, NOTES below) are listed apart as kept so on purpose;
- code-only evidence: no runtime evidence; the static references found are recorded (the name is the brief's: what
  the code and data say, not the run);
- unreferenced: nothing points at it (padding between functions, a run of 0x0000/0x0009 under 16 bytes, is counted
  apart as "padding");
- unused area (not inspected): the developer-test and never-loaded scene files the user keeps (classify_trace.UNUSED).

Output: per disc <build>/classify/register.json ({file: [segments]}, each [start, end, decision, in C, class,
evidence, references, diagnosis]) and Work/decomp_build/S3/classify/register_modules.json; with --md the register
document (docs/CODE_DATA_REGISTER.md).
"""
import os, re, sys, json, glob, struct, bisect, hashlib, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
for p in (os.path.join(ROOT, 'tools', 'sh2'), HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'text'),
          os.path.join(ROOT, 'tools', 'disc')):
    sys.path.insert(0, p)
import disasm
from paths import WORK
from classify_trace import UNUSED, COPIERS

SCENE_BASE = 0x0605E000
DISCS = ('S3', 'S1', 'S2', 'PD')
EV_X, EV_SX, EV_R, EV_SR, EV_DR, EV_RC = 1, 2, 4, 8, 16, 32
EXEC, READ = EV_X | EV_SX, EV_R | EV_SR | EV_DR
KIND_BIT = dict(x=EV_X, sx=EV_SX, r=EV_R, sr=EV_SR, dr=EV_DR, rc=EV_RC)
CLASSES = ('confirmed code', 'confirmed data', 'conflict', 'code-only evidence', 'unreferenced', 'padding',
           'unused area (not inspected)')
MARK_RE = re.compile(r'^\s*(ENTRY|MIDDLE|KEEP)\(\s*(0x[0-9A-Fa-f]+)\s*\)', re.M)      # as hybrid.py: at a line's start
# ORIG/ORIG_KEPT/TAIL name a section (hybrid.py reads the object's .orig.* symbols), so they count anywhere on a line
# (`__attribute__((noipa)) ORIG(0x0605510C) void x007_nothing(void)`), outside comments
ORIG_RE = re.compile(r'(?<![\w.])(ORIG|ORIG_KEPT|TAIL)\(\s*(0x[0-9A-Fa-f]+)\s*\)')
COMMENT_RE = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)


def read_marks(text):
    """{mark: set of addresses} of a C source (its local includes appended)"""
    mk = collections.defaultdict(set)
    for k, v in MARK_RE.findall(text): mk[k].add(int(v, 16))
    for line in COMMENT_RE.sub(' ', text).splitlines():
        if line.lstrip().startswith('#'): continue
        for k, v in ORIG_RE.findall(line): mk[k].add(int(v, 16))
    return mk
POOL_RE = re.compile(r'^(pool|ckeep) ([0-9A-F]{8}) (.*?)\s*ends the slot of ([0-9A-F]{8})', re.M)


def keep_marks(mk, rtxt):
    """(the addresses that end a slot, {address: where that comes from}): the C's KEEP() and the build report's POOL
    and CKEEP words (`ckeep 06060000 (named in the C) ends the slot of 0605FB20`)"""
    why = {k: 'the C marks KEEP()' for k in mk['KEEP']}
    for kind, w, mid, _ in POOL_RE.findall(rtxt):
        why.setdefault(int(w, 16), f"the build report's {kind} word" + (f' {mid}' if mid else ''))
    return set(why), why
KEPT_RE = re.compile(r'^([0-9A-F]{8})\s+slot\s+\d+\s+C\s+\d+\s+\S+\s+-> kept original', re.M)


def build_dir(disc):
    if disc == 'S3': return os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes')
    return os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', disc, 'scenes')


def originals_dir(disc):
    return os.path.join(WORK, 'S3', 'scenes') if disc == 'S3' else os.path.join(WORK, 'decomp_build', disc, 'originals')


def in_ram(v):
    v &= 0x1FFFFFFF if v >> 29 == 1 else 0xFFFFFFFF          # a cache-through address names the same byte
    return v if (0x06000000 <= v < 0x06100000 or 0x00200000 <= v < 0x00300000) and v % 2 == 0 else None


class Unit:
    """one file: its bytes, base, function starts (the decision), which are in C, the slot ends"""

    def __init__(self, name, kind, disc, base, data, starts, in_c, keeps, stubs, note=''):
        self.name, self.kind, self.disc, self.base, self.d = name, kind, disc, base, data
        self.end = base + len(data)
        self.starts, self.in_c, self.keeps, self.stubs, self.note = sorted(starts), in_c, keeps, stubs, note
        self.entries, self.middles, self.tails, self.keep_why = set(), set(), set(), {}
        BASES[name] = base
        self.m = disasm.Module(data, base)
        self.f = {}
        for a in self.starts:
            code, lits, _ = self.m.walk(a)
            self.f[a] = dict(code=code, lits=lits)
        nxt = self.starts[1:] + [self.end]
        for a, n in zip(self.starts, nxt):
            f = self.f[a]
            e = max([pc + 2 for pc in f['code']] + [l + s for l, s in f['lits'].items()])
            slot = min((e + 3) & ~3, n)
            for k in keeps:
                if a <= k < slot and k != a: slot = k
            f['slot'] = max(slot, a + 2)

    def inside(self, a): return self.base <= a < self.end


# ---- the decisions ------------------------------------------------------------------------------------------------
def scene_units(disc):
    """[Unit] of a disc's scene files: scenes.py's starts from its cache (stale entries analysed here, not written)"""
    import scenes
    od, build = originals_dir(disc), build_dir(disc)
    cache = scenes.folders(disc)[1]            # (22 Nov 2026: scenes.py's rule, SCENES_CACHE when set, as the builder's runs set it)
    out = []
    for n in sorted(os.listdir(od)):
        if not (n.startswith('X1') and n.endswith('.BIN')): continue
        d = open(os.path.join(od, n), 'rb').read()
        p, js, note = os.path.join(cache, n + '.json'), None, ''
        if os.path.exists(p): js = json.load(open(p))
        if not js or js.get('hash') != hashlib.md5(d).hexdigest()[:16] or js.get('version') != scenes.VERSION:
            starts, note = set(scenes.find_functions(d).funcs), 'analysis cache stale: starts analysed here'
        else:
            starts = {int(e, 16) for e in js['funcs']}
        src = os.path.join(build, 'src', n[:-4] + '.c')
        marks = open(src, encoding='utf-8').read() if os.path.exists(src) else ''
        mk = read_marks(marks)
        rep = os.path.join(build, n + '.txt')
        rtxt = open(rep, encoding='utf-8').read() if os.path.exists(rep) else ''
        keeps, keep_why = keep_marks(mk, rtxt)
        in_c = (mk['ORIG'] | mk['ORIG_KEPT'] | mk['TAIL']) - {int(x, 16) for x in KEPT_RE.findall(rtxt)}
        if not marks: note = (note + '; ' if note else '') + 'no build source: nothing counted in C'
        stubs = []
        k = 0
        while 12 * k + 12 <= len(d):
            w = struct.unpack_from('>III', d, 12 * k)
            if w[0] == 0xD001402B: stubs.append((SCENE_BASE + 12 * k, w[2]))
            elif not SCENE_BASE <= w[0] < SCENE_BASE + len(d): break
            k += 1
        out.append(Unit(n, 'scene', disc, SCENE_BASE, d, starts - {a for a, _ in stubs}, in_c & starts, keeps, stubs, note))
        out[-1].tails = mk['TAIL'] & starts                 # code the C makes unreachable (sf3.h TAIL, scenes.py tails())
        out[-1].keep_why = keep_why
    return out


def export_stubs(d, base, starts):
    """[(address, target)] of a module's export table: disasm.exports()' stubs (it looks at the first 0x400 bytes), then
    every 12-byte entry after the first stub up to the first function that is a stub too (X022's 107 entries run to
    0x0607050C; some entries between are empty)"""
    out = disasm.exports(d)
    if out:
        first = min((a - base for a in starts if a - base > out[0][0]), default=len(d))
        have = {o for o, _ in out}
        for off in range(out[0][0], first - 11, 12):
            if off not in have and d[off:off + 8] == STUB: out.append((off, struct.unpack_from('>I', d, off + 8)[0]))
    return sorted((base + off, t) for off, t in out)


def module_units():
    """[Unit] of 1ST and the S3 engine modules, as hybrid.py splits them (packed build reports for POOL/CKEEP)"""
    import build_modules, hybrid
    out = []
    for m, (base, _) in sorted(build_modules.MODULES.items()):
        d = open(os.path.join(WORK, 'S3', m + '.BIN'), 'rb').read()
        c = os.path.join(ROOT, 'decomp', 's3', m.lower() + '.c')
        text = open(c, encoding='utf-8').read() if os.path.exists(c) else ''
        marks = text + hybrid.local_includes(c, text) if text else ''
        mk = read_marks(marks)
        found = disasm.Module(d, base).find_functions()
        starts = ((set(found) - mk['MIDDLE']) | mk['ORIG'] | mk['ORIG_KEPT'] | mk['ENTRY'])
        starts = {a for a in starts if base <= a < base + len(d)}
        rep = os.path.join(WORK, 'decomp_build', 'S3', 'modules_packed', m + '.BIN.txt')
        rtxt = open(rep, encoding='utf-8').read() if os.path.exists(rep) else ''
        keeps, keep_why = keep_marks(mk, rtxt)
        in_c = (mk['ORIG'] | mk['ORIG_KEPT']) - {int(x, 16) for x in KEPT_RE.findall(rtxt)}
        stubs = export_stubs(d, base, starts)
        name = '1ST.BIN' if m == '1ST' else m + '.BIN'
        out.append(Unit(name, '1st' if m == '1ST' else 'module', 'S3', base, d, starts - {a for a, _ in stubs},
                        in_c, keeps, stubs))
        out[-1].entries = mk['ENTRY'] - set(found)          # starts only the C declares (ENTRY), not the disassembler
        out[-1].middles = mk['MIDDLE']                      # the disassembler's starts the C says are inside a function
        out[-1].keep_why = keep_why
    return out


# ---- static references ----------------------------------------------------------------------------------------------
_READ_RE = re.compile(r'@\(?(?:-?\w+,)?(r\d+)\)?\+?,')


def references(u):
    """[(target, kind, source)] into the file: kind call, jump, read, ptr, mova, table, stub; source the function start
    (or the data word's address) it comes from. Also u.lit_words / u.data_words: {address: value} for other files"""
    refs, lit_words, data_words = [], {}, {}
    m = u.m
    for s, f in u.f.items():
        regs = {}
        used = {}
        for pc in sorted(f['code']):
            ins = disasm.decode(m.w(pc), pc)
            if ins.kind == 'call' and ins.target is not None and u.inside(ins.target): refs.append((ins.target, 'call', s))
            elif ins.kind in ('br', 'cbr') and ins.target is not None and u.inside(ins.target) and ins.target not in f['code']:
                refs.append((ins.target, 'jump', s))
            elif ins.mn == 'mova' and u.inside(ins.target) and ins.target not in f['lits']:
                refs.append((ins.target, 'mova', s))
            op = ins.ops or ''
            if ins.mn in ('jsr', 'jmp') and op.strip('@') in regs:
                la, v = regs[op.strip('@')]; used[la] = 'call' if ins.mn == 'jsr' else 'jump'
            r = _READ_RE.match(op)
            if r and r.group(1) in regs and ins.mn.startswith('mov'):
                la, v = regs[r.group(1)]; used.setdefault(la, 'read')
            dst = op.rsplit(',', 1)[-1]
            if re.fullmatch(r'r\d+', dst): regs.pop(dst, None)
            if ins.lit is not None and ins.litsize == 4 and u.inside(ins.lit) and ins.lit + 4 <= u.end:
                regs[dst] = (ins.lit, m.l(ins.lit))
        for la, sz in f['lits'].items():
            if sz != 4 or la + 4 > u.end: continue
            v = in_ram(m.l(la))
            if v is None: continue
            lit_words[la] = v
            if u.inside(v): refs.append((v, used.get(la, 'ptr'), s))
    slots = [(a, u.f[a]['slot']) for a in u.starts]
    code_any = set().union(*[f['code'] for f in u.f.values()]) if u.f else set()
    lits_any = {a + k for f in u.f.values() for a, sz in f['lits'].items() for k in range(sz)}
    for off in range(0, len(u.d) - 3, 2):
        a = u.base + off
        if a in code_any or a + 2 in code_any or a in lits_any or a + 2 in lits_any: continue
        v = in_ram(struct.unpack_from('>I', u.d, off)[0])
        if v is None: continue
        if off % 4 == 0: data_words[a] = v
        if u.inside(v): refs.append((v, 'table' if off % 4 == 0 else 'word', a))   # word: a pointer at 2 mod 4
    for at, t in u.stubs:
        if u.inside(t): refs.append((t, 'stub', at))
    u.lit_words, u.data_words, u.code_any, u.lits_any = lit_words, data_words, code_any, lits_any
    return refs


# ---- runtime evidence ------------------------------------------------------------------------------------------------
class Ev:
    def __init__(self, size):
        self.b = bytearray(size)
        self.edges = set()
        self.states = set()


def load_evidence(paths):
    """{file name: Ev} merged from classify_trace.py's results"""
    out = {}
    for p in paths:
        R = json.load(open(p, encoding='utf-8'))
        sts = {s[0] for s in R.get('states', []) if s[1]}
        for n, f in R.get('files', {}).items():
            e = out.get(n)
            if e is None: e = out[n] = Ev(f['size'])
            e.states |= sts
            for k, bit in KIND_BIT.items():
                for s, t in f.get(k, ()):
                    for o in range(s, min(t, len(e.b))): e.b[o] |= bit
            for t in f.get('edges', ()): e.edges.add(tuple(t))
    return out


def evidence_paths(disc, modules=False):
    b = build_dir(disc)
    ps = glob.glob(os.path.join(b, 'classify', 'trace', '*.json')) + glob.glob(os.path.join(b, 'classify', 'trace_visit', '*.json'))
    if disc == 'S3' or modules:
        ps += glob.glob(os.path.join(WORK, 'decomp_build', 'S3', 'classify', 'play', '*.json'))
    return ps


# ---- classification ---------------------------------------------------------------------------------------------------
def rng(lo, hi): return f'{lo:08X}-{hi:08X}'


def runs(addrs):
    out = []
    for a in sorted(addrs):
        if out and a <= out[-1][1]: out[-1][1] = a + 1
        else: out.append([a, a + 1])
    return out


def fmt_runs(addrs, n=3):
    r = runs(addrs)
    return ', '.join(rng(a, b) for a, b in r[:n]) + (f' (+{len(r) - n} more)' if len(r) > n else '')


def ref_summary(refs):
    """{kind: [sources]} -> 'call 2 (0605E2A4, 0605F010), table 1 (...)'"""
    parts = []
    for k in ('stub', 'call', 'jump', 'read', 'ptr', 'mova', 'table', 'word', 'ext'):
        if refs.get(k):
            srcs = sorted(set(refs[k]), key=str)
            parts.append(f'{k} {len(srcs)} (' + ', '.join(s if isinstance(s, str) else f'{s:08X}' for s in srcs[:3])
                         + (' ...' if len(srcs) > 3 else '') + ')')
    return '; '.join(parts)


STUB = bytes.fromhex('d001402b00090009')


def site_str(u, s, o):
    """where a recorded call or jump came from: this file's address, another file's name and offset, or RAM's address"""
    if s == u.name: return f'{o + u.base:08X}'
    if s == 'RAM': return f'RAM {o:08X}'
    return f'{s[:-4] if s.endswith(".BIN") else s}+{o:X}'


def text_at(u, lo, hi):
    """' "..."' when the bytes from lo are NUL-terminated printable text (strings taken for code), else ''"""
    b = u.d[lo - u.base:hi - u.base]
    z = b.find(b'\0')
    if z < 1 or any(not (32 <= c < 127) for c in b[:z]): return ''
    return ' "' + b[:z].decode('ascii')[:24] + '"'


BASES = {}          # file name -> load address, for the sites the traces name (filled as the units are made)
# SHC's block move's main entry (the library's sc_movmem, S3 X1AHIRU 0x06060DDC): the 16-word copy, then `bf` to
# sc_movmem_tail and `bra` back; the same 76 bytes in every copy
MOVMEM = bytes.fromhex('505f140f505e140e505d140d505c140c505b140b505a140a5059140950581408505714075056140650551405505414045053'
                       '140350521402505114015050140076f046158bac7540afda7440')


MOVMEM_NOTE = (" (SHC's block move's main entry: a copy of the library's sc_movmem that scenes.py doesn't take as a "
               "function start here, so resolve() leaves it original and the C's calls, by name or by its address, go to "
               "these bytes)")
MOVMEM_SHORT = " (sc_movmem's copy, as above)"


def movmem_note(u, lo):
    return MOVMEM_NOTE if u.d[lo - u.base:lo - u.base + len(MOVMEM)] == MOVMEM else ''


def static_code(u, lo, hi):
    """the end of the valid code a walk from lo finds inside [lo, hi) (no undefined instruction; a return or branch in
    it), rounded up to 4 and never past hi; None when the bytes don't walk as code"""
    code, lits, _ = u.m.walk(lo)
    cin = sorted(pc for pc in code if lo <= pc < hi)
    if not cin or cin[0] != lo: return None
    ins = [disasm.decode(u.m.w(pc), pc) for pc in cin]
    if any(i.kind == 'bad' for i in ins) or not any(i.kind in ('ret', 'br', 'jumpr') for i in ins): return None
    e = max([cin[-1] + 2] + [l + s for l, s in lits.items() if lo <= l < hi])
    return min((e + 3) & ~3, hi)


def real_site(u, s, o):
    """(site file, offset) of a recorded call or jump, re-attributed to u when the site lies in u's own walked code:
    the trace names a site by the first resident file whose range holds it, and overlays share addresses (X003
    0x06036800-0x0603B62C and X009 0x06037000-0x0603D3CC: with X009 loaded, X003's first bytes still match, so X009's
    own switch jumps were named "X003+40AE")"""
    if s == u.name: return s, o
    x = o if s == 'RAM' else (BASES[s] + o if s in BASES else None)
    if x is not None and u.inside(x) and x in u.code_any: return u.name, x - u.base
    return s, o


def owner_of(u, pc):
    """the function whose slot holds pc, else one whose walked code does (code outside its slot), else None"""
    i = bisect.bisect_right(u.starts, pc) - 1
    if i >= 0 and pc < u.f[u.starts[i]]['slot']: return u.starts[i]
    return next((s for s in u.starts if pc in u.f[s]['code']), None)


def who_reads(ev, lo, hi, base):
    k = 0
    for o in range(lo - base, hi - base): k |= ev.b[o] if ev else 0
    return '/'.join(n for n, b in (('master', EV_R), ('slave', EV_SR), ('DMA', EV_DR)) if k & b) or '-'


def classify(u, refs, ev, ext=None, unused=False):
    """[segment dict] of one file"""
    by_target = collections.defaultdict(lambda: collections.defaultdict(list))
    tsorted = []
    for t, kind, src in refs:
        by_target[t][kind].append(src)
    for t, srcs in (ext or {}).items():
        by_target[t]['ext'].extend(srcs)
    tsorted = sorted(by_target)
    B = lambda a: ev.b[a - u.base] if ev is not None and u.inside(a) else 0

    def refs_in(lo, hi, own=None):
        out = collections.defaultdict(list)
        for t in tsorted[bisect.bisect_left(tsorted, lo):bisect.bisect_left(tsorted, hi)]:
            for k, srcs in by_target[t].items():
                for s in srcs:
                    if own is not None and isinstance(s, int) and own[0] <= s < own[1] and k != 'stub': continue
                    out[k].append(s)
        return out

    segs = []
    # stubs (header / export table)
    stub_ranges = [(at, at + 12) for at, _ in u.stubs]
    merged = []
    for lo, hi in sorted(stub_ranges):
        if merged and merged[-1][1] == lo: merged[-1][1] = hi; merged[-1][2] += 1
        else: merged.append([lo, hi, 1])
    for lo, hi, n in merged:
        nx = sum(1 for at in range(lo, hi, 12) if any(B(a) & EXEC for a in range(at, at + 12, 2)))
        segs.append(dict(start=lo, end=hi, decision='stubs', in_c=False,
                         cls='confirmed code' if nx else 'code-only evidence',
                         ev=f'{nx} of {n} stubs executed', refs=f'{n} jump stubs (header/export table)', diag='',
                         rk={'stub': n}))
    stub_set = {a for lo, hi in stub_ranges for a in range(lo, hi)}
    # functions
    starts = u.starts
    for i, a in enumerate(starts):
        f = u.f[a]; slot = f['slot']
        code = {pc for pc in f['code'] if a <= pc < slot} | {pc for pc in u.code_any if a <= pc < slot}
        lits = {x for x in u.lits_any if a <= x < slot}
        own_lits = {l + k for l, sz in f['lits'].items() for k in range(sz)}
        lits |= {x for x in own_lits if a <= x < slot}
        code_b = {pc + k for pc in code for k in (0, 1) if pc + k < slot}
        hole = set(range(a, slot)) - code_b - lits
        x_code = {pc for pc in code if B(pc) & EXEC}
        r_code = {x for x in code_b if B(x) & READ}
        x_lit = {x for x in lits if B(x) & EXEC}
        x_hole = {x for x in hole if x % 2 == 0 and B(x) & EXEC}
        # the function's own tables outside its walked pool: a run of the slot's other bytes that one of its own movas
        # points into (a switch table the disassembler didn't take: X003 0x06039900's `mova; add r1,r1; mov.w
        # @(r0,r1)`), read by the function itself
        movas = {disasm.decode(u.m.w(pc), pc).target for pc in code | x_hole if disasm.decode(u.m.w(pc), pc).mn == 'mova'}
        own_tab = set()
        for lo_, hi_ in runs(hole - {x + k for x in x_hole for k in (0, 1)}):
            if any(lo_ <= t < hi_ for t in movas): own_tab.update(range(lo_, hi_))
        r_hole = {x for x in hole if B(x) & READ} - own_tab
        rc_any = {x for x in range(a, slot) if B(x) & EV_RC}
        rf = refs_in(a, slot, own=(a, slot))
        rstart = refs_in(a, a + 2)
        in_c = a in u.in_c
        evs = []
        if x_code: evs.append(f'{len(x_code)} of {len(code)} instructions run' + (' (slave)' if all(B(pc) & EXEC == EV_SX for pc in x_code) else ''))
        if r_code: evs.append(f'{len(r_code)} code bytes read ({who_reads(ev, min(r_code), max(r_code) + 1, u.base)})')
        if x_lit: evs.append(f'{len(x_lit)} literal-pool bytes executed')
        if r_hole: evs.append(f'{len(r_hole)} bytes in the slot outside code and pool read')
        if x_hole: evs.append(f'{len(x_hole)} instructions outside the walked code run')
        if rc_any: evs.append(f'{len(rc_any)} bytes copied out by a block copy')
        diag, cls = '', None
        entered = sorted({(e[0] + u.base,) + real_site(u, e[2], e[3]) for e in (ev.edges if ev else ())
                          if a <= e[0] + u.base < slot})
        outside = [e for e in entered if not (e[1] == u.name and a <= e[2] + u.base < slot)]
        outside_entries = [e for e in outside if e[0] in x_hole]
        # entered inside its walked code from elsewhere (a call or jump the run made): a second entry, which a slot
        # filled with C can't keep (listed apart: a split to check, not a code/data conflict)
        def tail_note(s, o):
            # TAIL(): code the C build never runs (sf3.h), so an entry it makes, or one into it, doesn't happen there
            if a in u.tails: return ' (into a TAIL() block)'
            w = owner_of(u, o + u.base) if s == u.name else None
            return ' (from a TAIL() block)' if w in u.tails else ''
        mid = [f'{t:08X} from {site_str(u, s, o)}{tail_note(s, o)}' for t, s, o in outside if t != a and t in code]
        if r_code and not x_code:
            cls = 'conflict'
            txt = text_at(u, a, slot)
            diag = (f'read as data, never executed: {"text" + txt if txt else "a table"} taken as a function '
                    + ('(a start the C declares with ENTRY()) ' if a in u.entries else '')
                    + ('in C: its C is written over data the game reads' if in_c else
                       'left original (its bytes stay in the hybrid, but it counts as code to write and link)')
                    + f' ({fmt_runs(r_code)} read'
                    + (f'; its address is loaded by {ref_summary({k: v for k, v in rf.items() if k in ("read", "ptr", "mova", "table")})}'
                       if any(rf.get(k) for k in ('read', 'ptr', 'mova', 'table')) else '') + ')')
        elif r_code:
            rx = {x for x in r_code if B(x & ~1) & EXEC}
            cls = 'conflict'
            if rx == r_code:
                diag = f'executed code also read as data ({fmt_runs(r_code)}): code read as bytes (a copy or a check), not a table'
            else:
                diag = (f'part of the walked code is read and never executed ({fmt_runs(r_code - rx)}): the walk ran on into '
                        f'data (a table after the code)')
        if x_lit:
            cls = 'conflict'
            diag = (diag + '; ' if diag else '') + f'literal-pool or switch-table bytes executed ({fmt_runs(x_lit)}): code the walk took for its pool'
        if r_hole:
            cls = 'conflict'
            diag = (diag + '; ' if diag else '') + (f'data inside the slot read ({fmt_runs(r_hole)}, by {who_reads(ev, min(r_hole), max(r_hole) + 1, u.base)})'
                    + (': the slot is in C, so its C overwrites that data unless a KEEP() ends the slot there' if in_c
                       else ': the slot is original (not in C) now; a KEEP() is needed before its C goes in'))
        if outside_entries:
            cls = 'conflict'
            diag = (diag + '; ' if diag else '') + ('code inside the slot outside the walk, entered from outside the function at '
                    + ', '.join(f'{t:08X} (from {site_str(u, s, o)})' for t, s, o in outside_entries[:3])
                    + ': a function start the finder missed')
            if a in u.tails:
                srcs = sorted({owner_of(u, o + u.base) for t, s, o in outside_entries if s == u.name} - {None})
                diag += ('; deliberately so: the C marks TAIL(' + f'{a:08X}' + ')'
                         + (', code ' + ', '.join(f'{x:08X}' + (' (in C)' if x in u.in_c else ' (original)') for x in srcs)
                            + ' jumps to and whose C does its work' if srcs else ''))
        if cls is None:
            if x_code: cls = 'confirmed code'
            elif rc_any and not x_code: cls = 'code-only evidence'
            elif rf or rstart: cls = 'code-only evidence'
            else: cls = 'unreferenced'
            if x_hole: diag = f'instructions outside the walked code run ({fmt_runs(x_hole, 2)}), entered from inside: the walk is incomplete'
        segs.append(dict(start=a, end=slot, decision='code', in_c=in_c, cls=cls, ev='; '.join(evs),
                         refs=ref_summary(rf), diag=diag, rk={k: len(set(v)) for k, v in rf.items() if v}, mid=mid))
    # data: every byte outside the slots and stubs, split at referenced addresses
    covered = bytearray(len(u.d))
    for a in starts:
        for x in range(a, u.f[a]['slot']): covered[x - u.base] = 1
    for x in stub_set: covered[x - u.base] = 1
    cuts = set(tsorted)
    o, parts = 0, []
    while o < len(u.d):
        if covered[o]: o += 1; continue
        e = o + 1
        while e < len(u.d) and not covered[e] and (u.base + e not in cuts or e - o < 4): e += 1
        lo, hi = u.base + o, u.base + e
        ex = {x for x in range(lo, hi) if x % 2 == 0 and B(x) & EXEC}
        rd = {x for x in range(lo, hi) if B(x) & READ}
        rc = {x for x in range(lo, hi) if B(x) & EV_RC}
        rf = refs_in(lo, hi)
        key = 'x' if ex else 'r' if rd else 'f' if rf else 'u'
        if parts and parts[-1][1] == lo and parts[-1][6] == key:     # one segment per class run
            q = parts[-1]; q[1] = hi; q[2] |= ex; q[3] |= rd; q[4] |= rc
            for k, v in rf.items(): q[5][k].extend(v)
        else:
            parts.append([lo, hi, ex, rd, rc, collections.defaultdict(list, rf), key])
        o = e
    # static evidence: data that walked code calls or jumps to at its first byte, and whose bytes walk as valid code
    # (no undefined instruction, a return or branch): code taken as data, run or not (S1 X1S_RM04 0x060618AC, SHC's block
    # move's main entry, which the C calls by name). Split off at the walk's end.
    split = []
    for p in parts:
        lo, hi = p[0], p[1]
        kinds = by_target.get(lo, {})
        e = static_code(u, lo, hi) if (kinds.get('call') or kinds.get('jump')) else None
        if e is None:
            split.append(p); continue
        split.append([lo, e, {x for x in p[2] if x < e}, {x for x in p[3] if x < e}, {x for x in p[4] if x < e},
                      refs_in(lo, e), 's'])
        if e < hi:
            ex2, rd2, rf2 = {x for x in p[2] if x >= e}, {x for x in p[3] if x >= e}, refs_in(e, hi)
            split.append([e, hi, ex2, rd2, {x for x in p[4] if x >= e}, rf2,
                          'x' if ex2 else 'r' if rd2 else 'f' if rf2 else 'u'])
    parts = split
    for lo, hi, ex, rd, rc, rf, key in parts:
        o, e = lo - u.base, hi - u.base
        evs = []
        if rd: evs.append(f'{len(rd)} of {hi - lo} bytes read ({who_reads(ev, lo, hi, u.base)})')
        if ex: evs.append(f'{len(ex)} instructions run')
        if rc and not rd: evs.append(f'{len(rc)} bytes copied out by a block copy')
        diag = ''
        owners = sorted({s for s in starts if ex & u.f[s]['code']}) if ex else []
        own_all = bool(owners) and ex <= set().union(*[u.f[s]['code'] for s in owners])
        if ex and own_all:
            # a function's own code outside its slot: its walk reaches these bytes by its own branch, but a slot runs from
            # the start up (SHC's block move: sc_movmem's remainder branches back to the computed jump before the 16-word
            # copy, 0x06061604 in S3 X1D_PORT)
            cls = 'conflict'
            o_ = owners[0]
            mv = u.d[lo - u.base:lo - u.base + 12]
            what = (" (SHC's block move: the computed jump into its 16-word copy)" if mv[:2] == b'\x75\x40' and
                    mv[4:12] == bytes.fromhex('4608306c402b7440') else '')
            se = u.f[o_]['slot']
            cut = (f'; its slot ends at {se:08X}, inside its code ({u.keep_why[se]})' if se in u.keep_why and se <= lo
                   else '')
            diag = (f'code of the function {o_:08X} outside its slot{what}, reached by its own code ({fmt_runs(ex, 2)}){cut}: '
                    + ('the function is in C, whose code does this work, so the C build never runs these bytes (they '
                       'stay as dead original bytes; relink.py drops them)' if o_ in u.in_c else
                       'the function is original, so these bytes have to stay beside it (normal linking: one block)'))
            if o_ in u.in_c and (not cut or u.keep_why.get(se, '').endswith('KEEP()')):
                diag = diag.replace(': the function is in C', ': deliberately so: the function is in C', 1)
        elif ex:
            cls = 'conflict'
            ent = sorted({(e_[0] + u.base,) + real_site(u, e_[2], e_[3]) for e_ in (ev.edges if ev else ())
                          if lo <= e_[0] + u.base < hi})
            nstub = sum(1 for x in range(lo + (-lo) % 4, hi - 11, 4) if u.d[x - u.base:x - u.base + 8] == STUB)
            ents = sorted({t for t, _, _ in ent})
            diag = ((f"{nstub} jump stubs outside the export table taken as data" if nstub else
                     'executed, but outside every function: code taken as data' + movmem_note(u, lo))
                    + f' ({fmt_runs(ex, 2)})'
                    + (f'; entered at {len(ents)} points, ' + ', '.join(f'{t:08X} from {site_str(u, s, so)}' for t, s, so in ent[:3])
                       + (' ...' if len(ent) > 3 else '') if ent else '') + ('; also read as data' if rd else '')
                    + ": kept as the original's bytes (right in the slotted build), but under normal linking they would not be relocated")
            why = [f'KEEP({k:08X})' if u.keep_why.get(k, '').endswith('KEEP()') else f'{k:08X} ({u.keep_why.get(k, "kept")})'
                   for k in sorted(u.keeps) if lo - 4 <= k < hi]
            why += [f'MIDDLE({k:08X})' for k in sorted(u.middles) if lo <= k < hi]
            if why:
                diag += '; deliberately so: the C marks ' + ', '.join(why[:4]) + (' ...' if len(why) > 4 else '')
        elif key == 's':
            cls = 'conflict'
            srcs = sorted({s for k in ('call', 'jump') for s in by_target.get(lo, {}).get(k, ()) if isinstance(s, int)})
            diag = ('called by code (' + ', '.join(f'{s:08X}' + (' in C' if s in u.in_c else ' original')
                                                    for s in srcs[:3]) + ') and valid code, but outside every function: '
                    'code taken as data' + movmem_note(u, lo) + '; no run executed it' + ('; also read as data' if rd else '')
                    + ": kept as the original's bytes (right in the slotted build), but under normal linking they would "
                    'not be relocated')
        elif rd: cls = 'confirmed data'
        elif rf: cls = 'code-only evidence'
        else:
            body = u.d[o:e]
            pad = (e - o < 16 and all(body[k:k + 2] in (b'\0\0', b'\0\x09') for k in range(0, len(body) - 1, 2)))
            cls = 'padding' if pad else 'unreferenced'
        if ex and not own_all:
            prev = max((x for x in starts if x < lo), default=None)
            if prev is not None:
                diag += (f' (after the function {prev:08X}, ' + ('in C' if prev in u.in_c else 'original') + ')')
        segs.append(dict(start=lo, end=hi, decision='data', in_c=False, cls=cls, ev='; '.join(evs), refs=ref_summary(rf),
                         diag=diag, rk={k: len(set(v)) for k, v in rf.items() if v}))
    if unused:
        for s in segs: s['cls'] = 'unused area (not inspected)'; s['diag'] = ''
    segs.sort(key=lambda s: s['start'])
    return segs


def external_refs(units):
    """{unit name: {address: [source file names]}}: words in the other files (their literal pools and data) that name
    an address inside the unit (S3: modules, 1ST and the scene files; bases shared by overlays make this a maybe)"""
    out = collections.defaultdict(lambda: collections.defaultdict(list))
    spans = [(u.base, u.end, u.name) for u in units]
    for src in units:
        for a, v in list(src.lit_words.items()) + list(src.data_words.items()):
            for lo, hi, n in spans:
                if n != src.name and lo <= v < hi: out[n][v].append(src.name[:-4])
    return out


def run_disc(disc, ev_paths=None):
    units = scene_units(disc)
    ev = load_evidence(ev_paths if ev_paths is not None else evidence_paths(disc))
    reg = {}
    for u in units:
        refs = references(u)
        reg[u.name] = dict(segments=classify(u, refs, ev.get(u.name), unused=u.name[:-4] in UNUSED[disc]),
                           states=len(ev[u.name].states) if u.name in ev else 0, note=u.note,
                           unused=u.name[:-4] in UNUSED[disc])
    apply_notes(disc, reg)
    return reg, units


def run_modules(scene_units_s3):
    units = module_units()
    ev = load_evidence(evidence_paths('S3', modules=True))
    for u in units: references(u)
    ext = external_refs(units + list(scene_units_s3))
    reg = {}
    for u in units:
        refs = references(u)
        reg[u.name] = dict(segments=classify(u, refs, ev.get(u.name), ext=ext.get(u.name)),
                           states=len(ev[u.name].states) if u.name in ev else 0, note=u.note, unused=False)
    apply_notes('S3', reg)
    return reg, units


def save(reg, path):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    js = {n: dict(states=r['states'], note=r['note'], unused=r['unused'],
                  segments=[[f'{s["start"]:08X}', f'{s["end"]:08X}', s['decision'], s['in_c'], s['cls'], s['ev'],
                             s['refs'], s['diag'], s.get('rk', {})] + ([s['mid']] if s.get('mid') else [])
                            for s in r['segments']]) for n, r in reg.items()}
    json.dump(js, open(path, 'w', encoding='utf-8', newline='\n'), indent=0)


def counts(reg):
    c = collections.OrderedDict((k, [0, 0]) for k in CLASSES)
    for r in reg.values():
        for s in r['segments']:
            c[s['cls']][0] += 1; c[s['cls']][1] += s['end'] - s['start']
    return c


# ---- the register document ------------------------------------------------------------------------------------------
# what a conflict or a family of them is, by hand: (disc, file, first, end, kept so on purpose, text), applied to every
# conflict inside the range (the modules and 1ST are S3's)
NOTES = [
    ('S3', '1ST.BIN', 0x06004000, 0x06004030, True, "1ST's entry point, jumped to from the BIOS: SR, the stack, GBR, then "
     "the boot 0x0601019C. Hand-written; SGL part 1 (1st_sgl1.c) starts at 0x06004030"),
    ('S3', '1ST.BIN', 0x06004030, 0x06004D54, True, "code words SGL part 1 keeps on purpose: the code, or a scene's debug "
     "DMA test, rewrites them by address (1st_sgl1.c)"),
    ('S3', '1ST.BIN', 0x0600A738, 0x0600A7A4, True, "sgl_atan2's eight octant routines, reached through the jump table at "
     "0x0600A784 (1st_sgl2.c marks them MIDDLE; the C does their work, the tables stay)"),
    ('S3', '1ST.BIN', 0x0600E984, 0x0600EAC4, False, "the polygon-command handler 0x0600E984, left original (1st_sgl4.c). "
     "DMA reads the same 32 bytes 0x0600EA90-0x0600EAB0 in every run (its pool area: the addresses 0x06021488, "
     "0x060FFEFC... and the word 0x8600EA92), and 16 bytes at 0x06015BAC-0x06015BCC in the cache-on routine, whose code "
     "there also runs: a transfer (or an SCU indirect-DMA table read) with its source in 1ST's code, not traced to its "
     "set-up. Harmless while the slot is original; before its C goes in, find what that DMA does with the bytes (a KEEP() "
     "at 0x0600EA90 keeps them)"),
    ('S3', '1ST.BIN', 0x0600F5F4, 0x0600FAB4, True, 'the polygon clipper 1st_sgl5.c keeps as the original ("never run in '
     'the traces", jump tables into its middle, its entry a table word at 0x060057DC): these runs did run it, from '
     '0x060057C0, so the comment is out of date'),
    ('S3', '1ST.BIN', 0x0600FFC0, 0x06010000, True, "the slave CPU's start, kept: it sets r15 (1st_sgl5.c)"),
    ('S3', '1ST.BIN', 0x06013224, 0x060137BC, True, 'the real-time gouraud library, kept as the original (ENGINE_NOTES '
     '"The program, 1ST"), called by X014'),
    ('S3', '1ST.BIN', 0x060153D8, 0x06016F6C, True, "SGL's hand-written assembly (ENGINE_NOTES); 1st_sgl5.c keeps the "
     "command dispatcher and its handlers (0x060157E4-0x06016E03: the argument in r0, the stream returned in r4), the "
     "cache-on routine 0x06015B80 and others as the original"),
    ('S3', '1ST.BIN', 0x060170F0, 0x06017278, True, "SGL's other assembly block (ENGINE_NOTES), kept"),
    ('S3', '1ST.BIN', 0x06020C6C, 0x06020E10, True, "the compiler's helpers (shifts entered at the shift count, "
     "divisions), kept as the original"),
    ('S3', '1ST.BIN', 0x06021024, 0x060210B0, True, "the compiler's unsigned divide (fs1_udiv in 1st_fs1.c), kept"),
    ('S3', '1ST.BIN', 0x0602137C, 0x06021480, True, 'the exception and interrupt entry stubs (`mov #n,r0; bra` to a '
     'common handler), entered from the vector glue at 0x06000924; kept'),
] + [('S3', 'X011.BIN', a, a + 1, False, 'a string inside the code range that x011.c marks ENTRY() as a slot bound ("text '
        'inside the code range (strings the text calls take; slot bounds)": 0x06068E98, 0x06069AC4, 0x0606A290, '
        '0x0606A294, 0x0606A298, 0x0606B7EC, 0x0606B7F0; X017 and X021 do the same). The bytes stay original, so the '
        'build is right, but ENTRY() makes each a function start: code to write and link under normal linking. KEEP() '
        'at the string ends the slot the same way and says data')
       for a in (0x06068E98, 0x06069AC4, 0x0606A290, 0x0606A294, 0x0606A298, 0x0606B7EC, 0x0606B7F0)] + [
    ('S3', 'X017.BIN', a, a + 1, False, "a string inside the code range that x017.c marks ENTRY() as a slot bound "
     "(0x060881C0, 0x06088C9C, 0x060894D0, 0x0608B560, 0x0608B9C0, 0x0608BED4, 0x0608D064), as X011's: KEEP() would "
     "say data")
    for a in (0x060881C0, 0x06088C9C, 0x060894D0, 0x0608B560, 0x0608B9C0, 0x0608BED4, 0x0608D064)] + [
    ('S3', 'X1DLMANT.BIN', 0x06060000, 0x060600B4, False, "a false CKEEP: hybrid.py's c_keep() took the number in "
     "`x022_actor_walk_to(7, 0x39c0000, 0x6060000)` (a position, 16.16, not an address) for data the C reads at "
     "0x06060000 and ended 0x0605FB20's slot there. Harmless now (the function is in C, the bytes left are dead), but "
     "the slot loses 176 bytes; x1dlman2.c has the same number"),
    ('S2', 'X1BTL219.BIN', 0x06063C48, 0x06063D00, False, "a false CKEEP: c_keep() took 0x6063c48 in "
     "`*(int *)(param_1 + 0x6063c48)` (a table's base before an offset index; the table proper starts later) for data "
     "the C reads there and ended 0x06063BC8's slot inside its code"),
    ('PD', 'X1ILLUST.BIN', 0x0605E084, 0x0605E1B4, False, "0x0605E152 is a function of its own (`mov #31,r1; and r1,r4` "
     "... rts; called by jsr from 0x0605EA74, and by the C as f_0605E152 at its raw address), placed between 0x0605E084's "
     "code and the literal pool the two share (0x0605E1A0-0x0605E1AC), so scenes.py keeps it inside 0x0605E084's slot. "
     "Both are original now, so the build is right; 0x0605E084 (the library's sc_mayain_0605E084 copy) can't go to C "
     "without a KEEP() at 0x0605E152, and normal linking needs a symbol for it"),
    ('S3', 'X022.BIN', 0x06075C1C, 0x06075CC8, True, "SHC's block-copy routine, linked after the module's last function and "
     "kept as it is (x022.c's header; only 0x060741DC's 164-byte copy calls it). It is position-independent (a mova-relative "
     "jump into its unrolled 16-word copy), so normal linking needs only a symbol for its address"),
    ('S3', 'X032.BIN', 0x0608DBDC, 0x0608DCA8, True, "SHC's block-copy routine, kept as it is (x032.c's header: "
     "x032_copy, CALLF 0x0608DC3C); position-independent, as X022's"),
]
RK = dict(stub='s', call='c', jump='j', read='r', ptr='p', mova='m', table='t', word='w', ext='x')


def evidence_stats(paths):
    files, states, frames = 0, set(), 0
    for p in paths:
        R = json.load(open(p, encoding='utf-8'))
        files += 1
        for st in R.get('states', []):
            if st[1]: states.add((os.path.basename(os.path.dirname(p)), R.get('file', ''), st[0])); frames += st[1]
    return files, len(states), frames


def note_for(disc, file, a):
    """(text, kept on purpose) of the hand note covering a conflict at a, or ('', False)"""
    return next(((t, k) for d, f, lo, hi, k, t in NOTES if d == disc and f == file and lo <= a < hi), ('', False))


def apply_notes(disc, reg):
    """the hand notes into the conflicts' diagnoses (so the JSON has them too)"""
    for n, r in reg.items():
        for s in r['segments']:
            if s['cls'] != 'conflict': continue
            t, k = note_for(disc, n, s['start'])
            if t: s['diag'] += ('; deliberately so: ' if k and 'deliberately so' not in s['diag'] else '; ') + t


def token(s):
    d = ('F' if s['decision'] == 'code' and s['in_c'] else 'f' if s['decision'] == 'code' else
         'S' if s['decision'] == 'stubs' else 'D')
    rk = s.get('rk') or {}
    refs = ''.join(f'{RK[k]}{rk[k]}' for k in RK if rk.get(k)) or '-'
    return f'{s["start"]:08X}+{s["end"] - s["start"]} {d} {refs}'


def write_md(results, path):
    L = []
    W = L.append
    W(PREAMBLE.strip() + '\n')
    W('## The runs\n')
    for d in DISCS:
        if d not in results: continue
        f, n, fr = evidence_stats(evidence_paths(d))
        W(f'- {d}: {f} trace files, {n} state runs, {fr:,} frames'
          + (' (with the real-play states and the power-on run)' if d == 'S3' else ''))
    W('')
    if RUNS_TEXT.strip(): W(RUNS_TEXT.strip() + '\n')
    W('## Counts\n')
    W('Segments (and bytes) per class.\n')
    W('| | ' + ' | '.join(CLASSES) + ' |')
    W('|' + '---|' * (len(CLASSES) + 1))
    for d in list(DISCS) + ['modules']:
        if d not in results: continue
        c = counts(results[d])
        W(f'| {d if d != "modules" else "modules and 1ST"} | '
          + ' | '.join(f'{v[0]:,} ({v[1]:,} B)' for v in c.values()) + ' |')
    W('')
    for d in DISCS:
        if d not in results: continue
        fc = [s for r in results[d].values() if not r['unused'] for s in r['segments'] if s['decision'] == 'code']
        inc = [s for s in fc if s['in_c']]
        W(f'- {d}: {len(fc):,} functions ({len(inc):,} in C): ' + ', '.join(
            f'{k} {sum(1 for s in fc if s["cls"] == k):,} ({sum(1 for s in inc if s["cls"] == k):,} in C)'
            for k in CLASSES[:5] if k != 'confirmed data'))
    W('')
    if 'modules' in results:
        W('Per module and 1ST (segments; the states count every state run that had the file resident):\n')
        W('| file | states | ' + ' | '.join(CLASSES[:6]) + ' |')
        W('|' + '---|' * 8)
        for n, r in sorted(results['modules'].items()):
            c = counts({n: r})
            W(f'| {n[:-4]} | {r["states"]} | ' + ' | '.join(str(v[0]) for k, v in c.items() if k != CLASSES[6]) + ' |')
        W('')
    W('## Conflicts\n')
    if CONFLICT_TEXT.strip(): W(CONFLICT_TEXT.strip() + '\n')
    mv_seen = False
    for d in list(DISCS) + ['modules']:
        if d not in results: continue
        rows = [(n, s) for n, r in sorted(results[d].items()) if not r['unused'] for s in r['segments']
                if s['cls'] == 'conflict']
        todo = [(n, s) for n, s in rows if 'deliberately so' not in s['diag']]
        kept = [(n, s) for n, s in rows if 'deliberately so' in s['diag']]
        W(f'### {d if d != "modules" else "Modules and 1ST"}: {len(rows)} conflicts'
          + (f' ({len(todo)} to decide, {len(kept)} kept so on purpose)' if rows else '') + '\n')
        if not rows: W('None.\n'); continue
        for label, part in (('To decide', todo), ('Kept so on purpose (marked in the C, or the C says so)', kept)):
            if not part: continue
            W(f'{label}:\n')
            prev = ''
            for n, s in part:
                dec = ('function' + (' (in C)' if s['in_c'] else ' (original)')) if s['decision'] == 'code' else s['decision']
                t, _ = note_for(d if d != 'modules' else 'S3', n, s['start'])
                dg = s['diag'].replace(t, 'the note above') if t and t == prev else s['diag']
                prev = t
                if MOVMEM_NOTE in dg:
                    if mv_seen: dg = dg.replace(MOVMEM_NOTE, MOVMEM_SHORT)
                    mv_seen = True
                W(f'- **{n[:-4]} {s["start"]:08X}-{s["end"]:08X}** {dec}: {dg}.'
                  + (f' Evidence: {s["ev"]}.' if s['ev'] else '') + (f' References: {s["refs"]}.' if s['refs'] else ''))
            W('')
    W('## Functions entered inside (a split to check)\n')
    W(MID_TEXT.strip() + '\n')
    for d in list(DISCS) + ['modules']:
        if d not in results: continue
        rows = [(n, s) for n, r in sorted(results[d].items()) if not r['unused'] for s in r['segments']
                if s.get('mid') and s['decision'] == 'code']
        if not rows: continue
        W(f'- {d if d != "modules" else "modules and 1ST"} ({len(rows)}): ' + '; '.join(
            f'{n[:-4]} {s["start"]:08X}{" (C)" if s["in_c"] else ""} at ' + ', '.join(s['mid'][:3])
            + (' ...' if len(s['mid']) > 3 else '') for n, s in rows))
    W('')
    W('## Files no run reached\n')
    W('No state of the game itself loads them (or none of their rows has a load state), so they have only static '
      'evidence: every segment is code-only evidence or unreferenced.\n')
    for d in list(DISCS) + ['modules']:
        if d not in results: continue
        zs = [n[:-4] for n, r in sorted(results[d].items()) if not r['unused'] and not r['states']]
        W(f'- {d if d != "modules" else "modules and 1ST"} ({len(zs)}): ' + (', '.join(zs) if zs else 'none'))
    W('')
    W('## Unused areas (not inspected)\n')
    for d in DISCS:
        if d not in results: continue
        us = [(n, r) for n, r in sorted(results[d].items()) if r['unused']]
        if us: W(f'- {d}: ' + ', '.join(f'{n[:-4]} ({len(r["segments"])} segments)' for n, r in us))
    W('')
    W('## Unconfirmed segments\n')
    W(UNCONF_TEXT.strip() + '\n')
    for d in list(DISCS) + ['modules']:
        if d not in results: continue
        W(f'### {d if d != "modules" else "Modules and 1ST"}\n')
        for n, r in sorted(results[d].items()):
            if r['unused']: continue
            co = [s for s in r['segments'] if s['cls'] == 'code-only evidence']
            un = [s for s in r['segments'] if s['cls'] == 'unreferenced']
            if not co and not un: continue
            line = f'`{n[:-4]}` ({r["states"]} states)'
            for label, segs in (('code-only', co), ('unreferenced', un)):
                if not segs: continue
                groups = collections.OrderedDict()
                for s in segs:
                    t = token(s).split(' ', 1)
                    groups.setdefault(t[1], []).append(t[0])
                line += f' **{label} {len(segs)}**: ' + '; '.join(f'{k}: ' + ' '.join(v) for k, v in groups.items())
            W(line + '\n')
    open(path, 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')
    print('->', path)


PREAMBLE = '''# Code/data register

Every piece of the original game in C was first split into functions and data. A function's **slot** (its code and
literal pool, up to the next function) is where the hybrid build writes the compiled C; everything else keeps the
original's bytes. A wrong split is silent: a data table taken for a function gets compiled code written over it (S3
X1BTL304 0x06064EF4 before 10 Nov 2026), and the function tests can't see it when nothing calls it; code taken for data
is kept as raw bytes, which normal linking (phase 2) won't relocate. This register checks every split of the scene
files of all four discs, the S3 engine modules and 1ST against what the original game does, and lists what the
evidence doesn't confirm. It is generated: `tools/decomp/classify_check.py --md docs/CODE_DATA_REGISTER.md`; the text
sections are in that file. Nothing here is fixed: conflicts are diagnosed and left for a decision.

## How it is made

**The decisions checked.** Scene files: `tools/decomp/scenes.py`'s function starts (its analysis cache, read as it
is), each function's slot as `tools/decomp/hybrid.py` makes it (code and literal pool, rounded up to 4, never past the
next start; a `KEEP()` or the build report's POOL/CKEEP words end it), "in C" from the last build's generated source
(`<build>/src/<FILE>.c`: its ORIG and TAIL marks). Modules and 1ST: hybrid.py's starts (the disassembler's, plus the
C's ORIG and ENTRY, less MIDDLE), the same slots, KEEP() and the packed build's POOL/CKEEP. The marks are read as
hybrid.py reads them: ORIG anywhere on a line (it names a section: `__attribute__((noipa)) ORIG(0x0605510C) void
x007_nothing(void)`), ENTRY, MIDDLE and KEEP at a line's start. Everything outside the slots is a data decision; the
header's and export tables' jump stubs (`d001 402b 0009 0009 ADDR`, every 12-byte entry up to the first function:
X022's table runs past 0x400 bytes) are their own kind.

**Runtime evidence** (`emu/classify_trace.py`). A third build of the tracing core, `mednafen_saturn_reads_libretro.dll`
(`tools/tracecore`), marks every instruction each SH-2 executes, every byte each SH-2 reads as data (PC-relative loads
excluded: a function's own literal pool is never "read"; a switch table read through `mova` is) and every byte DMA
reads, in work RAM. Emulation is unchanged with all of it on (RAM and picture equal to the official core's on 600 of
600 frames of three states: `python -I emu/classify_trace.py validate`). The plays: each scene file from every load
state of its rows, as `emu/scene_cover.py` plays them (confirm tapped, battles by the AI, the random seed held, up to
3,000 frames, until another file replaces it), S3 again with `--visit` (every talk target of a field room talked to);
on S3 the modules and 1ST are marked too, by which module is resident; then S3's real-play states (random pad input,
1,200 frames each) and one power-on run (12,000 frames through the logos, title, file menu, name entry and new game).
A mark counts for a file only where its whole 16-byte line still holds the file's bytes when the marks are collected,
and a module whose first 32 bytes aren't its own over that window gets none (the battle modules' area holds combat
code and data during a combat scene; single bytes of that matched X012's and X013's code by chance). Reads by 1ST's
`s1st_fb_copy` (0x06011740), which copies the battle modules out to VDP1's frame buffer and back, are kept apart: a
block copy says nothing about code (classify_trace.COPIERS; found with the core's read log).

**Static evidence.** References into each segment: calls (bsr, jsr through a literal), jumps (a branch from another
function, jmp through a literal), reads through a literal's address, other literal pointers (callbacks, addresses
handed on), mova, pointer words in data (4-aligned, or at 2 mod 4), header and export stubs; for the modules also
words in the other S3 files naming the address (modules sharing a base make that a maybe).

**Classes.** *Confirmed code*: some instruction run, nothing read as data but its own literals. *Confirmed data*: read
as data (by either CPU or DMA), never run. *Conflict*: the evidence says the other way, or both: a function read as
data and never run (a table taken as a function), a function's walked code partly read and never run (the walk ran
into data), data inside a slot read (the slot's C overwrites it unless a KEEP() ends the slot), literal-pool bytes run,
code inside a slot entered from outside the function (a missed start), or bytes outside every slot run: a function's
own code outside its slot (its walk reaches it by its own branch, but a slot runs from the start up and ends at a KEEP
or the next start) or code taken as data. Static evidence alone makes one too: data that walked code calls or jumps to
at its first byte and whose bytes walk as valid code (no undefined instruction, a return or branch) is code taken as
data whether a run reached it or not. A conflict the C marks or explains (KEEP(), MIDDLE(), TAIL(), a hand-written
routine it keeps, a function's own code its C replaces) is listed apart as kept so on purpose; the rest are to decide.
The check of the check: with S3 X1BTL304's decision as it was before 10 Nov 2026 (0x06064EF4 taken as a function) the
check reports exactly that, "a table taken as a function in C: its C is written over data the game reads".
*Code-only evidence*: no runtime evidence; the static references found are listed. *Unreferenced*: nothing
points at it and nothing ran it (dead library code mostly). *Padding*: a run of 0x0000/0x0009 under 16 bytes between
slots. *Unused area (not inspected)*: the developer-test files and the files no row loads, which the build keeps
(counted only).

**Rerun** (heavy runs through the job queue):

```
python -I emu/classify_trace.py validate                      # the core against the official one
python -I tools/jobq.py add cls_S3 --slots 2 -- python -I emu/classify_trace.py scenes --disc S3 --jobs 2
python -I tools/jobq.py add cls_S3v --slots 2 -- python -I emu/classify_trace.py scenes --disc S3 --visit --jobs 2
python -I tools/jobq.py add cls_play --slots 2 -- python -I emu/classify_trace.py play --jobs 2
python -I tools/jobq.py add cls_S1 --slots 2 -- python -I emu/classify_trace.py scenes --disc S1 --jobs 2   # S2, PD alike
python -I tools/decomp/classify_check.py --md docs/CODE_DATA_REGISTER.md
```

The traces (`<build>/classify/trace*/`, `Work/decomp_build/S3/classify/play/`) depend only on the original files and
the states, so a changed decision needs only the last line (seconds). Results: `<build>/classify/register.json` per
disc, `Work/decomp_build/S3/classify/register_modules.json`.

**Limits.** No runtime evidence for what the states never run (most battle AI branches, menus not opened, story
branches the saves don't reach); the slave SH-2 is traced in the core's default cache mode only; a variable inside a
file that the game has changed by collection time loses its marks; S1, S2 and PD are their ported bank files on the
unified image (S3's engine with SF3X), so their modules aren't attributed there (the S3 modules are checked from the S3
disc); reads of code by the original game itself that aren't table use (a debug print reading through a stray
pointer) would show as conflicts and are diagnosed as such.
'''
MID_TEXT = '''Not a code/data question, but the same runs show it: functions whose walked code a call or jump from another
function (or file) entered somewhere other than the start. A slot filled with C keeps only the start, so a caller
entering inside reaches the middle of other code (the stale calls of decomp/README.md, hand-written code with several
entries). "(C)" marks those in C; an entry into or from a TAIL() block (code the C build never runs: SHC's block
move's 16-word copy, X1DREAM's far blocks) is marked so, and needs nothing.'''
RUNS_TEXT = '''The runs of 10-11 Nov 2026 went through the job queue at 2 slots each, beside the decomp's round 12: S3's real-play
states and the power-on run 4 minutes, S3's scene files 1 h 50 min, S3 again with --visit 1 h 14 min, S1 44 min, S2 47
min, PD 6.5 min (22:27 to 02:25, some side by side). The check itself, all discs with the modules, takes about 2
minutes. Every scene file in scope has load states and ran (S3 159, S1 147, S2 191, PD 28 files; the others are the
unused files below).'''
CONFLICT_TEXT = '''Each conflict with its diagnosis: what the decision is (a function in C or left original, data, stubs), what
the evidence says, the references into it. In the slotted (hybrid) build every one of them runs as the original does
except where a diagnosis says the C overwrites something; "under normal linking" is about phase 2, where bytes kept as
data are not relocated.'''
UNCONF_TEXT = '''Every segment classed code-only evidence or unreferenced, per file (the states that ran with it resident in
brackets), grouped as `DECISION REFERENCES: START+LENGTH ...` (length in bytes). DECISION: F a function in C, f a
function left original, D data, S jump stubs. REFERENCES (counts of distinct sources): s stub, c call, j jump (a branch
from another function, or jmp through a literal), r read through a literal's address, p another literal pointer (a
callback, an address handed on), m mova, t a pointer word in data (4-aligned), w one at 2 mod 4, x a word in another
file (modules); `-` none. The full detail (each reference's source) is in the register JSON files.'''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', default='all')
    ap.add_argument('--no-modules', action='store_true')
    ap.add_argument('--md', help='write the register document here (docs/CODE_DATA_REGISTER.md)')
    a = ap.parse_args()
    discs = DISCS if a.disc.lower() == 'all' else (a.disc.upper(),)
    results, s3_units = {}, None
    for d in discs:
        reg, units = run_disc(d)
        if d == 'S3': s3_units = units
        save(reg, os.path.join(build_dir(d), 'classify', 'register.json'))
        results[d] = reg
        c = counts(reg)
        print(d + ': ' + ', '.join(f'{k} {v[0]}' for k, v in c.items()), flush=True)
    if not a.no_modules:
        if s3_units is None: s3_units = scene_units('S3'); [references(u) for u in s3_units]
        reg, _ = run_modules(s3_units)
        save(reg, os.path.join(WORK, 'decomp_build', 'S3', 'classify', 'register_modules.json'))
        results['modules'] = reg
        c = counts(reg)
        print('modules and 1ST: ' + ', '.join(f'{k} {v[0]}' for k, v in c.items()), flush=True)
    if a.md:
        write_md(results, a.md)


if __name__ == '__main__':
    main()
