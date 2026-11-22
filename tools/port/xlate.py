"""Engine address translation table between two SF3 discs (built for Scenario 2 -> Scenario 3).

    python -I xlate.py WORK [--src S2] [--dst S3] [--out WORK/port/xlate_S2_S3.json] [--csv FILE]

WORK holds WORK/<TAG>/<module> + <module>.setup (BASE line) for both discs, as written by
extract.py (or tools/ghidra/prepare.py). Nothing here contains game data; the table is rebuilt from
the player's discs.

What the table holds, per module present on both discs:
  functions  every source function -> its destination counterpart (tools/sh2/moddiff.compare pairs
             functions by identical masked signature, then by similarity), with the match kind:
             'bytes' (same code bytes), 'identical' (same instructions, only moved addresses differ),
             'shape' (same mnemonics, some constants differ: renumbered file/message ids or real value
             changes), 'similar' (instructions added/removed; ratio given)
  slots      jump-table slot k (offset/12, the whole table, not just the first 0x400 bytes) of the
             source module -> destination slot holding the counterpart: 'same', 'moved', 'data'
             (pointer entries), 'unexported' (counterpart not in the destination table: call it
             directly), 'none'
  data       source RAM address -> destination address, by votes: in every paired function the two
             instruction streams are aligned and each 32-bit literal the source loads is paired with
             the literal the destination loads at the same instruction. Self-references inside a
             module are kept per module (overlays share addresses); references to other regions are
             kept per voter module, so a query only counts modules resident at the time.
  scene_data independent votes from library functions compiled into the scene files of both discs
             (same masked signature, one consistent literal list per disc); used to confirm or
             contradict the module-derived answer
  scene_pages 4 KB RAM pages scene code on both discs points into (same-layout buffers)
Queries also use exact byte patterns (an address whose surrounding 16-32 bytes occur once in the
destination module), interpolation between voted neighbours, and MANUAL (checked by hand).
Library: Xlate.load(json) / Xlate.build(work, src, dst); .translate(addr, resident_modules) -> Hit
(dst, module, kind slot/func/code/data/ram, method, conf 0-1, note).
"""
import os, sys, json, struct, difflib, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
for p in ('tools/sh2', 'tools/disc'): sys.path.insert(0, os.path.join(ROOT, p))
sys.path.insert(0, HERE)
from disasm import Module, decode, exports, is_ram
from moddiff import compare

SCENE_LO, SCENE_HI = 0x0605E000, 0x06068000      # scene file + its work area (S2/S3)
SCENE_LO_OF = {'S1': 0x0605F000}                   # S1 loads scenes 4 KB higher: below is X008's work memory


def read_base(path):
    for ln in open(path, encoding='utf-8'):
        if ln.startswith('BASE'): return int(ln.split()[1], 16)


CMP = ('cmp/eq', 'cmp/hs', 'cmp/ge', 'cmp/hi', 'cmp/gt', 'tst')


def call_targets(m):
    """Addresses a module's (or scene's) code calls through a register loaded from a literal."""
    out = set()
    for e, f in m.funcs.items():
        pcs = sorted(f['code']); regs = {}
        for i, pc in enumerate(pcs):
            if i and pcs[i - 1] != pc - 2: regs = {}
            x = decode(m.w(pc), pc)
            if x.litsize == 4 and m.inside(x.lit):
                regs[x.ops.rsplit(',', 1)[1]] = m.l(x.lit); continue
            if x.mn in ('jsr', 'jmp') and x.ops[1:] in regs:
                out.add(regs[x.ops[1:]]); continue
            dst = x.ops.rsplit(',', 1)[-1]
            if dst in regs and x.mn not in CMP: regs.pop(dst)
    return out


def clean_entry(m, a):
    """a decodes as a function: no bad opcodes, reaches a return, not in the middle of known code."""
    if not m.inside(a) or a & 1: return False
    for f in m.funcs.values():
        if a in f['code']: return False
    code, lits, calls = m.walk(a)
    return bool(code) and not any(decode(m.w(pc), pc).kind == 'bad' for pc in code) and         any(decode(m.w(pc), pc).kind == 'ret' for pc in code)


STUB = bytes.fromhex('d001402b00090009')

# Checked by hand (instruction listings side by side); applied after the automatic pairing.
# (module, source address) -> (destination address, note)
MANUAL = {
    ('X002', 0x0602A36C): (0x0602A36C, 'slot 73 = slot 73: item counter +1 (S2 byte array 0x06030870, cap 99; '
                                       'S3 packed counters via 0x0602C140/0x0602C1A0)'),
    ('X002', 0x0602A384): (0x0602A384, 'slot 75 = slot 75: item counter -1 (same change of storage as slot 73)'),
    ('1ST', 0x06011548): (0x06011560, 'S3 put `rts` in front of this pad-repeat routine (body now at 0x06011564); '
                                      'S3 scenes call the stub, so ported scenes do too'),
}

# the same, for one source disc only: source disc -> {(module, source address): (destination, note)}
MANUAL_SRC = {
    'S1': {('1ST', 0x06017660): (0x0601700C, 'register a callback (r4 function, r5 argument, r6) in the 20-entry '
                                             'table, interrupts masked: S1 calls set_imask, S3 inlines the SR '
                                             'writes (S1 X1ENDING jumped to 0 without it)'),
           ('1ST', 0x0601A9EC): (0x0601B2D0, 'CD status query (command 0x50; results +2, +4, +6 to r6, r5, r4); '
                                             'the automatic pairing chose 0x0601DCCC by its first 16 bytes'),
           ('X002', 0x06028B6C): (0x0602A36C, 'slot 73 = slot 73: item counter +1 (S1 byte array 0x0602F5F0, cap 99; '
                                              'S3 packed counters). X1BTL114 and X1BTL128 put a leaving character\'s '
                                              'items in the depot; left untranslated, the call faulted (build 66)'),
           ('X002', 0x06028B84): (0x0602A384, 'slot 75 = slot 75: item counter -1 (same storage as slot 73)'),
           ('X022', 0x060700D8): (0x060700D8, 'slot 18 = slot 18 say_keep(who, pflags): the same function (prologue, '
                                              'masks, speaker global, skip flag). The automatic pairing chose slot 25 '
                                              'say_face_keep (0.6), whose face argument r6 S1 never sets: lines before '
                                              'a Yes/No showed a stray portrait (Kahn on Varlant and Medion, build 67)'),
           # X012 slots the automatic pairing left without a counterpart (the code differs). Unpaired, a battle
           # function with no X022 evidence took X022's reading of the slot (17 Oct 2026, docs/ENGINE_NOTES.md)
           ('X012', 0x060702AC): (0x06070294, 'slot 57 = S3 slot 55 occ_build(unit, mode): mode 3 paints every side '
                                              'but 3 into the occupancy map. Read as X022 57 -> X012 74 block_hostiles, '
                                              'the Lookover Wall Golem (X1BTL123) and Titan (X1BTL128) built empty target '
                                              'lists: Tremor, Rockfall and the Titan attacks hit nobody'),
           ('X012', 0x060701EC): (0x060701D4, 'slot 41 = S3 slot 39 ai_approach_attack (X1BTL106, 111, 112; was read '
                                              'as slot 49 ai_strategy_spell)'),
           ('X012', 0x06070270): (0x06070258, 'slot 52 = S3 slot 50 ai_strategy_big (X1BTL111, 112; was slot 60 '
                                              'ai_eval_attack, other arguments)')},
    'S2': {('X012', 0x06070294): (0x06070294, 'slot 55 = slot 55 occ_build(unit, mode). Read as X022 55 -> X012 70 '
                                              'monster_init, the Electric Discharge casters of X1BTL217 reloaded '
                                              'themselves as monster 3 at every scripted cast'),
           ('X012', 0x06070258): (0x06070258, 'slot 50 = slot 50 ai_strategy_big')},
}

# work buffers past a module's file (bss), checked by hand: source disc -> [(lo, hi, destination lo, note)]
RAM_MANUAL = {
    'S1': [(0x0604A800, 0x0604C800, 0x06048D00, 'X006 buffer 0x2000 (S1 0x06049104 / S3 0x06047448 set the pointers)'),
           (0x0604C800, 0x0604CA80, 0x0604AD00, 'X006 map objects: 64 x 10 bytes (flag, position)'),
           (0x0604CA80, 0x0604CF80, 0x0604AF80, 'X006 map objects: 64 x 20 bytes (model)'),
           (0x0604CF80, 0x06051A80, 0x0604B480, 'X006 buffer 0x4B00'),
           (0x0605E658, 0x0605E788, 0x0605D840, 'X007 sprite-set pointers: 60 characters, then 16 more (+0xF0), '
                                               'registered by S1 X007 0x060566C4 (slot 20) / S3 X007 0x06054DB4. The '
                                               'votes gave 0x0605DCC0 (the unit table - 16): the transplanted slot 20 '
                                               'registered a unit object as a sprite sheet when Hayward joined in S1 '
                                               'battle 2 (sprites flickered; the relocation ran away and hung, build 67)')],
}

def jump_table(m):
    """[(k, slot address, 'code'|'data', target or pointer)] by 12-byte index from the module start.
    Most entries are jump stubs; some hold a pointer to an exported variable/table (word + 8 zero
    bytes) and scenes read the pointer through the slot address."""
    ex = exports(m.d)                       # (scans the first 0x400 bytes only)
    if not ex: return []
    end = max(o for o, _ in ex) + 12; out = []
    while end + 12 <= len(m.d) and m.d[end:end + 8] == STUB: end += 12   # X022 runs past 0x400
    for off in range(0, end, 12):
        if m.d[off:off + 8] == STUB:
            out.append((off // 12, m.base + off, 'code', struct.unpack_from('>I', m.d, off + 8)[0]))
        else:
            v = struct.unpack_from('>I', m.d, off)[0]
            if is_ram(v) and m.d[off + 4:off + 12] == bytes(8): out.append((off // 12, m.base + off, 'data', v))
    return out


def load_side(work, tag, scenes=True):
    """Modules of one disc at their load addresses. Function discovery is seeded, besides the jump
    tables, with every address the disc's modules and scene files call through a register (1ST's
    SGL routines and other leaf functions have no prologue for the plain finder to see)."""
    d = os.path.join(work, tag); mods = {}
    for fn in sorted(os.listdir(d)):
        if not (fn.endswith('.BIN') and os.path.exists(os.path.join(d, fn + '.setup'))): continue
        data = open(os.path.join(d, fn), 'rb').read()
        m = Module(data, read_base(os.path.join(d, fn + '.setup')))
        m.name = fn[:-4]
        m.slots = jump_table(m)
        m.find_functions(extra={t for k, a, kind, t in m.slots if kind == 'code' and m.inside(t)})
        mods[m.name] = m
    targets = set()
    for m in mods.values(): targets |= call_targets(m)
    sdir = os.path.join(d, 'X1')
    if scenes and os.path.isdir(sdir):
        from x1scan import Scene, scene_files
        for fn, path in scene_files(sdir):
            targets |= call_targets(Scene(open(path, 'rb').read(), name=fn).m)
    for m in mods.values():
        seeds = {t for t in targets if m.inside(t) and t not in m.funcs and clean_entry(m, t)}
        if seeds:
            m.find_functions(extra=seeds | set(m.funcs))
            m.seeded = seeds
    files = {}
    fj = os.path.join(d, 'files.json')
    if os.path.exists(fj):
        files = {f['name']: f['dirindex'] for f in json.load(open(fj, encoding='utf-8'))}
    return mods, files


def code_bytes(m, e):
    """Function bytes with literal-pool values left out (they hold moved addresses)."""
    return b''.join(m.d[pc - m.base:pc - m.base + 2] for pc in sorted(m.funcs[e]['code']))


def aligned_literals(a, ea, b, eb):
    """[(src literal value, dst literal value)] for 32-bit literals loaded at aligned instructions."""
    pa, pb = sorted(a.funcs[ea]['code']), sorted(b.funcs[eb]['code'])
    sa, sb = a.signature(ea), b.signature(eb)
    out = []
    sm = difflib.SequenceMatcher(None, sa, sb, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != 'equal': continue
        for i, j in zip(range(i1, i2), range(j1, j2)):
            x, y = decode(a.w(pa[i]), pa[i]), decode(b.w(pb[j]), pb[j])
            if x.litsize == 4 and y.litsize == 4 and a.inside(x.lit) and b.inside(y.lit):
                out.append((a.l(x.lit), b.l(y.lit)))
    return out


def neighbour_slots(a, b, srows):
    """Families of near-identical stubs (X022 72-77: "if actor, call X005 slot n") pair badly by
    signature, because the only difference is a masked address. Where the nearest byte-identical
    slots on both sides agree on a shift d, and destination slot k+d holds a function of the same
    instruction shape, take it."""
    bslot = {k: t for k, addr, kind, t in b.slots if kind == 'code'}
    good = {r[0]: r[3] - r[0] for r in srows if r[6] in ('same', 'moved') and r[7] == 'bytes'}
    out = []
    for r in srows:
        k, sa_, t, kk, sb_, c, how, kind = r
        if how in ('data',) or (how in ('same', 'moved') and kind in ('bytes', 'identical')) or not good:
            out.append(r); continue
        lo = max((j for j in good if j < k), default=None); hi = min((j for j in good if j > k), default=None)
        if lo is None or hi is None or good[lo] != good[hi]: out.append(r); continue
        k2 = k + good[lo]; t2 = bslot.get(k2)
        ta = int(t, 16)
        if t2 is None or ta not in a.funcs: out.append(r); continue
        if t2 not in b.funcs: b.find_functions(extra={t2} | set(b.funcs))
        if t2 not in b.funcs: out.append(r); continue
        if [x.split(' ')[0] for x in a.signature(ta)] != [x.split(' ')[0] for x in b.signature(t2)] or                 (kk == k2 and how in ('same', 'moved')):
            out.append(r); continue
        out.append([k, sa_, t, k2, f'{b.base + 12 * k2:08X}', f'{t2:08X}', 'same' if k2 == k else 'moved', 'neighbours'])
    return out


def refine_pairs(a, b, pairs, sa, sb):
    """moddiff.compare breaks ties between functions with the same masked signature by raw offset,
    which goes wrong where code moved (1ST: two text helpers 0x34 bytes apart, code shifted by
    -0x58). Re-pick within each signature group by the local shift of the nearest uniquely paired
    functions (signature unique on both sides)."""
    import bisect
    ga, gb = collections.defaultdict(list), collections.defaultdict(list)
    for e, t in sa.items(): ga[tuple(t)].append(e)
    for c, t in sb.items(): gb[tuple(t)].append(c)
    anchors = sorted((e, c - e) for e, (c, r) in pairs.items()
                     if r == 1.0 and len(ga[tuple(sa[e])]) == 1 and len(gb[tuple(sb[c])]) == 1)
    if not anchors: return pairs
    keys = [x for x, _ in anchors]
    def shift(e):
        i = bisect.bisect_left(keys, e)
        near = sorted(anchors[max(0, i - 2):i + 2], key=lambda x: abs(x[0] - e))
        return near[0][1]
    out = dict(pairs)
    for t, es in ga.items():
        cs = gb.get(t, [])
        if len(es) + len(cs) <= 2 or not cs: continue
        mine = [e for e in es if e in out and out[e][1] == 1.0]
        free = set(cs) - {out[e][0] for e in out if e not in mine and out[e][0] in cs}
        cand = sorted((abs(c - (e + shift(e))), e, c) for e in mine for c in free)
        used_e, used_c = set(), set()
        for d, e, c in cand:
            if e in used_e or c in used_c: continue
            out[e] = (c, 1.0); used_e.add(e); used_c.add(c)
    return out


def scene_pages(work, src, dst):
    """4 KB pages of engine RAM (outside the scene area) that scene code on both discs points into:
    buffers whose layout both engines share unless engine votes in the page say otherwise."""
    from x1scan import Scene, scene_files
    pages = []
    for tag in (src, dst):
        ps = set()
        for fn, path in scene_files(os.path.join(work, tag, 'X1')):
            sc = Scene(open(path, 'rb').read(), name=fn)
            for r in sc.code_refs(): ps.add(r['value'] & ~0xFFF)
        pages.append(ps)
    return sorted(f'{p:08X}' for p in pages[0] & pages[1])


def scene_votes(work, src, dst, log=print, min_tokens=6):
    """Scene files share compiled helper functions (scene init, actor/menu helpers...), the same code in
    every scene of a disc. A masked signature that occurs on both discs with one consistent list of
    engine literals on each side (the same library function, not two look-alikes) pairs those lists
    element by element. Independent of the module pairing: fills gaps (buffers, 1ST variables) and
    checks the module-derived table. Votes count distinct functions, not copies."""
    from x1scan import Scene, scene_files
    def collect(tag):
        groups = collections.defaultdict(collections.Counter)
        lo = SCENE_LO_OF.get(tag, SCENE_LO)                 # S1's scene files load at 0x0605F000
        for fn, path in scene_files(os.path.join(work, tag, 'X1')):
            s = Scene(open(path, 'rb').read(), base=lo, name=fn)
            for e in s.m.funcs:
                t = tuple(s.m.signature(e))
                if len(t) < min_tokens: continue
                vec = []
                for pc in sorted(s.m.funcs[e]['code']):
                    x = decode(s.m.w(pc), pc)
                    if x.litsize == 4 and s.m.inside(x.lit):
                        v = s.m.l(x.lit)
                        vec.append(v if is_ram(v) and not (lo <= v < SCENE_HI) else None)
                if any(v is not None for v in vec): groups[t][tuple(vec)] += 1
        return groups
    ga, gb = collect(src), collect(dst)
    votes = collections.defaultdict(collections.Counter); nf = 0
    for t, va in ga.items():
        vb = gb.get(t)
        if not vb: continue
        def dominant(c):
            (vec, n), total = c.most_common(1)[0], sum(c.values())
            return vec if n == total or (n >= 3 and n >= 0.9 * total) else None
        x, y = dominant(va), dominant(vb)
        if x is None or y is None: continue
        nf += 1
        for p, q in zip(x, y):
            if p is not None and q is not None: votes[p][q] += 1
    log(f'scene votes: {nf} shared scene functions, {len(votes)} engine addresses')
    return {f'{a:08X}': [f'{c.most_common(1)[0][0]:08X}', c.most_common(1)[0][1], sum(c.values()), sum(c.values())]
            for a, c in votes.items()}


class Hit:
    __slots__ = ('src', 'dst', 'module', 'kind', 'method', 'conf', 'note', 'func', 'cands')
    def __init__(self, src, dst=None, module=None, kind='', method='', conf=0.0, note='', func=None, cands=()):
        self.src, self.dst, self.module, self.kind, self.method = src, dst, module, kind, method
        self.conf, self.note, self.func, self.cands = conf, note, func, tuple(cands)
    def as_dict(self):
        return dict(src=f'{self.src:08X}', dst=None if self.dst is None else f'{self.dst:08X}', module=self.module,
                    kind=self.kind, method=self.method, conf=round(self.conf, 2), note=self.note,
                    func=None if self.func is None else f'{self.func:08X}', cands=list(self.cands))


class Xlate:
    def __init__(self, tbl):
        self.t = tbl
        h = lambda s: int(s, 16)
        self.mod = {n: dict(v, s2_base=h(v['src_base']), s3_base=h(v['dst_base'])) for n, v in tbl['modules'].items()}
        self.fn = {n: {h(r[0]): (h(r[1]) if r[1] else None, r[2], r[3], r[4], r[5]) for r in rows}
                   for n, rows in tbl['functions'].items()}          # entry -> (dst, kind, ratio, size_src, size_dst)
        self.fn_sorted = {n: sorted(v) for n, v in self.fn.items()}
        self.slot = {n: {h(r[1]): r for r in rows} for n, rows in tbl['slots'].items()}
        self.mdata = {n: {h(k): v for k, v in d.items()} for n, d in tbl['module_data'].items()}
        self.gdata = {h(k): v for k, v in tbl['global_data'].items()}
        self.gsorted = sorted(self.gdata)
        self.gmod = {n: {h(va): {h(vb): k for vb, k in c.items()} for va, c in v.items()}
                     for n, v in tbl.get('global_data_by_module', {}).items()}
        self._gcache = {}
        self.sdata = {h(k): v for k, v in tbl.get('scene_data', {}).items()}
        self.ssorted = sorted(self.sdata)
        self._bytes = {}
        self.pages = {h(p) for p in tbl.get('scene_pages', [])}

    @classmethod
    def load(cls, path):
        """the table; its modules are read from the work folder the file sits in (WORK/port/xlate_*.json), not the folder
        it was written for: the builder makes a Work folder under a temporary name and renames it (22 Nov 2026: the
        recorded path was gone, the byte matches found nothing, and 224 bytes of S1's battle functions came in as copies)"""
        tbl = json.load(open(path, encoding='utf-8'))
        here = os.path.dirname(os.path.dirname(os.path.abspath(path)))
        if os.path.basename(os.path.dirname(os.path.abspath(path))) == 'port' and os.path.isdir(here): tbl['work'] = here
        return cls(tbl)

    # ---- building -------------------------------------------------------------------------
    @classmethod
    def build(cls, work, src='S2', dst='S3', log=print):
        A, fa = load_side(work, src); B, fb = load_side(work, dst)
        tbl = dict(src=src, dst=dst, work=os.path.abspath(work), modules={}, functions={}, slots={},
                   module_data={}, global_data={})
        slo = SCENE_LO_OF.get(src, SCENE_LO)
        mvotes = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
        gvotes = collections.defaultdict(collections.Counter)
        gmod = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
        for name in sorted(set(A) & set(B)):
            a, b = A[name], B[name]
            tbl['modules'][name] = dict(src_base=f'{a.base:08X}', dst_base=f'{b.base:08X}', src_size=len(a.d),
                                        dst_size=len(b.d), src_slots=len(a.slots), dst_slots=len(b.slots),
                                        src_file_id=fa.get(name + '.BIN'), dst_file_id=fb.get(name + '.BIN'),
                                        src_funcs=len(a.funcs), dst_funcs=len(b.funcs))
            if not a.funcs or not b.funcs:
                log(f'{name}: no code on one side ({len(a.funcs)}/{len(b.funcs)} functions)'); continue
            pairs, removed, added, sa, sb = compare(a, b)
            pairs = refine_pairs(a, b, pairs, sa, sb)
            rows = []
            for e in sorted(a.funcs):
                size_a = len(a.funcs[e]['code']) * 2
                if e not in pairs:
                    rows.append([f'{e:08X}', None, 'none', 0.0, size_a, 0]); continue
                c, r = pairs[e]
                if r == 1.0: kind = 'bytes' if code_bytes(a, e) == code_bytes(b, c) else 'identical'
                elif [t.split(' ')[0] for t in sa[e]] == [t.split(' ')[0] for t in sb[c]]: kind = 'shape'
                else: kind = 'similar'
                rows.append([f'{e:08X}', f'{c:08X}', kind, round(r, 3), size_a, len(b.funcs[c]['code']) * 2])
                for va, vb in aligned_literals(a, e, b, c):
                    if a.inside(va): mvotes[name][va][vb] += 1
                    elif is_ram(va) and not (slo <= va < SCENE_HI): gvotes[va][vb] += 1; gmod[name][va][vb] += 1
            tbl['functions'][name] = rows
            fmap = {int(r[0], 16): (int(r[1], 16) if r[1] else None, r[2]) for r in rows}
            dslots = collections.defaultdict(list); bdata = {}
            for k, sa_, ek, t in b.slots:
                if ek == 'code': dslots[t].append((k, sa_))
                else: bdata[k] = (sa_, t)
            srows = []
            codemap = {}
            for k, sa_, ek, t in a.slots:
                if ek == 'code' and t in fmap and fmap[t][0] in dslots: codemap[k] = min(dslots[fmap[t][0]], key=lambda x: abs(x[0] - k))[0]
            for k, sa_, ek, t in a.slots:
                if ek == 'data' and k not in bdata and codemap:
                    near = min(codemap, key=lambda j: abs(j - k))      # shift of the nearest code slot
                    kk = k + codemap[near] - near
                    if kk in bdata: bdata[k] = bdata.pop(kk) if k not in bdata else bdata[k]
                if ek == 'data':
                    if k in bdata:
                        sb_, tb = bdata[k]
                        srows.append([k, f'{sa_:08X}', f'{t:08X}', (sb_ - b.base) // 12, f'{sb_:08X}', f'{tb:08X}', 'data', 'pointer'])
                        if a.inside(t): mvotes[name][t][tb] += 1
                        elif not (slo <= t < SCENE_HI): gvotes[t][tb] += 1; gmod[name][t][tb] += 1
                    else: srows.append([k, f'{sa_:08X}', f'{t:08X}', None, None, None, 'none', 'pointer'])
                    continue
                c, kind = fmap.get(t, (None, 'none'))
                if c is None: srows.append([k, f'{sa_:08X}', f'{t:08X}', None, None, None, 'none', kind]); continue
                cand = dslots.get(c, [])
                if not cand: srows.append([k, f'{sa_:08X}', f'{t:08X}', None, None, f'{c:08X}', 'unexported', kind]); continue
                kk, sb_ = min(cand, key=lambda x: abs(x[0] - k))
                srows.append([k, f'{sa_:08X}', f'{t:08X}', kk, f'{sb_:08X}', f'{c:08X}', 'same' if kk == k else 'moved', kind])
            srows = neighbour_slots(a, b, srows)
            tbl['slots'][name] = srows
            n = collections.Counter(r[2] for r in rows); s = collections.Counter(r[6] for r in srows)
            log(f'{name}: {len(rows)} functions {dict(n)}; {len(srows)} slots {dict(s)}')
        tbl['module_data'] = {n: {f'{va:08X}': [f'{c.most_common(1)[0][0]:08X}', c.most_common(1)[0][1], sum(c.values())]
                                  for va, c in v.items()} for n, v in mvotes.items()}
        tbl['global_data'] = {f'{va:08X}': [f'{c.most_common(1)[0][0]:08X}', c.most_common(1)[0][1], sum(c.values())]
                              for va, c in gvotes.items()}
        tbl['global_data_by_module'] = {n: {f'{va:08X}': {f'{vb:08X}': k for vb, k in c.items()} for va, c in v.items()}
                                        for n, v in gmod.items()}
        tbl['scene_data'] = scene_votes(work, src, dst, log)
        tbl['scene_pages'] = scene_pages(work, src, dst)
        return cls(tbl)

    def save(self, path):
        json.dump(self.t, open(path, 'w', encoding='utf-8'), indent=0)

    # ---- queries --------------------------------------------------------------------------
    def module_at(self, addr):
        """Source modules whose file image covers addr (overlays: several)."""
        return [n for n, m in self.mod.items() if m['s2_base'] <= addr < m['s2_base'] + m['src_size']]

    def containing_function(self, name, addr):
        es = self.fn_sorted.get(name, [])
        lo, hi = 0, len(es)
        while lo < hi:
            mid = (lo + hi) // 2
            if es[mid] <= addr: lo = mid + 1
            else: hi = mid
        if lo == 0: return None
        e = es[lo - 1]
        return e if addr < e + self.fn[name][e][3] + 0x40 else None   # size + room for its literal pool

    @staticmethod
    def _vote(v):
        dst, n, total = v
        return int(dst, 16), n, total

    def _interp(self, keys, table, addr, window):
        """Neighbouring voted addresses on both sides moved by the same delta: apply it.
        -> (dst, lo, hi, run) with run = how many consecutive voted addresses share that delta."""
        import bisect
        i = bisect.bisect_left(keys, addr)
        lo = keys[i - 1] if i > 0 else None
        hi = keys[i] if i < len(keys) else None
        if lo is None or hi is None or addr - lo > window or hi - addr > window: return None
        delta = lambda k: int(table[k][0], 16) - k
        if delta(lo) != delta(hi): return None
        run, j = 2, i - 2
        while j >= 0 and delta(keys[j]) == delta(lo) and run < 10: run += 1; j -= 1
        j = i + 1
        while j < len(keys) and delta(keys[j]) == delta(lo) and run < 10: run += 1; j += 1
        return addr + delta(lo), lo, hi, run

    def _global(self, modules):
        """Pooled RAM votes from the given voter modules only (None: all): (table, sorted keys).
        RAM outside modules is reused: X009 keeps its variables where battles keep the map."""
        if modules is None or not self.gmod: return self.gdata, self.gsorted
        key = tuple(sorted(set(modules)))
        if key not in self._gcache:
            merged = collections.defaultdict(collections.Counter)
            for m in key:
                for va, c in self.gmod.get(m, {}).items():
                    for vb, k in c.items(): merged[va][vb] += k
            tab = {va: [f'{c.most_common(1)[0][0]:08X}', c.most_common(1)[0][1], sum(c.values())] for va, c in merged.items()}
            self._gcache[key] = (tab, sorted(tab))
        return self._gcache[key]

    def _page(self, addr, modules=None):
        """Same-layout buffer page: scenes of both discs point into it; engine votes inside the page
        (if any) all agree on one delta. -> (dst, note) or None."""
        page = addr & ~0xFFF
        if page not in self.pages: return None
        import bisect
        gdata, gsorted = self._global(modules)
        i = bisect.bisect_left(gsorted, page); deltas = set()
        while i < len(gsorted) and gsorted[i] < page + 0x1000:
            k = gsorted[i]; deltas.add(int(gdata[k][0], 16) - k); i += 1
        if len(deltas) > 1: return None
        d = deltas.pop() if deltas else 0
        return addr + d, (f'page {page:08X} used by scenes on both discs; engine votes in it move {d:+#x}'
                          if deltas or d else f'page {page:08X} used by scenes on both discs, no engine vote moves it')

    def exact_in(self, name, addr):
        """addr is a jump-table slot or function entry of source module `name` -> Hit, else None."""
        man = {**MANUAL, **MANUAL_SRC.get(self.t.get('src'), {})}
        if (name, addr) in man:
            d, note = man[(name, addr)]
            return Hit(addr, d, name, 'slot' if addr < self.mod[name]['s2_base'] + 12 * self.mod[name]['src_slots'] + 0x40
                       and name != '1ST' else 'func', 'manual', 0.9, note=note, func=addr)
        if name in self.slot and addr in self.slot[name]:
            k, _, t, kk, sb, c, how, kind = self.slot[name][addr]
            if how == 'data':
                return Hit(addr, int(sb, 16), name, 'slot', f'data slot {k} -> {kk} (pointer {t} -> {c})', 0.9)
            if how in ('same', 'moved'):
                conf = {'bytes': 1.0, 'identical': 0.95, 'shape': 0.8, 'neighbours': 0.85}.get(kind, 0.6)
                return Hit(addr, int(sb, 16), name, 'slot', f'slot {k} -> {kk} ({kind})', conf, func=int(t, 16))
            if how == 'unexported':
                conf = {'bytes': 0.9, 'identical': 0.85, 'shape': 0.7}.get(kind, 0.5)
                return Hit(addr, int(c, 16), name, 'slot', f'slot {k} -> unexported {c} ({kind})', conf,
                           note='destination function not in the jump table: called directly', func=int(t, 16))
            return Hit(addr, None, name, 'slot', f'slot {k}: no counterpart', 0, func=int(t, 16))
        fn = self.fn.get(name, {})
        if addr in fn:
            c, kind, r, sa, sb = fn[addr]
            pt = self.pattern(name, addr) if kind not in ('bytes', 'identical') else None
            if c is None:
                if pt: return Hit(addr, pt[0], name, 'func', f'function: unpaired, same {pt[1]} found once', 0.75, func=addr)
                return Hit(addr, None, name, 'func', 'function: no counterpart', 0, func=addr)
            conf = {'bytes': 1.0, 'identical': 0.95, 'shape': 0.8}.get(kind, 0.4 + 0.4 * r)
            if pt and pt[0] != c and kind == 'similar' and r < 0.9:
                return Hit(addr, pt[0], name, 'func', f'function: pairing {c:08X} (similar {r:.2f}) overruled by same '
                           f'{pt[1]} found once', 0.75, func=addr)
            return Hit(addr, c, name, 'func', f'function ({kind}{"" if kind != "similar" else f" {r:.2f}"})', conf, func=addr)
        return None

    def module_bytes(self, tag, name):
        k = (tag, name)
        if k not in self._bytes:
            p = os.path.join(self.t.get('work', ''), tag, name + '.BIN')
            self._bytes[k] = open(p, 'rb').read() if os.path.exists(p) else None
        return self._bytes[k]

    def pattern(self, name, addr):
        """Unique exact byte match of the code/data around addr in the destination module:
        (dst, window description) or None."""
        m = self.mod[name]
        a, b = self.module_bytes(self.t['src'], name), self.module_bytes(self.t['dst'], name)
        if a is None or b is None: return None
        off = addr - m['s2_base']
        for lo, hi in ((0, 32), (-32, 0), (-16, 16), (0, 16), (-16, 0)):
            if off + lo < 0 or off + hi > len(a) or hi - lo < 16: continue
            w = a[off + lo:off + hi]
            if len(set(w)) < 4: continue                       # padding, zero runs
            found = []; i = b.find(w)
            while i >= 0 and len(found) < 2:
                if (i - lo) % 2 == 0: found.append(i - lo)
                i = b.find(w, i + 1)
            if len(found) == 1: return m['s3_base'] + found[0], f'bytes [{lo:+d},{hi:+d})'
        return None

    def data_in(self, name, addr):
        """addr inside source module `name` but not a slot/function entry -> Hit (dst may be None)."""
        m = self.mod[name]
        md = self.mdata.get(name, {})
        if addr in md and md[addr][1] == md[addr][2] and md[addr][2] >= 2:
            dst, n, total = self._vote(md[addr])
            return Hit(addr, dst, name, 'data', f'module votes {n}/{total}', 0.9)
        pt = self.pattern(name, addr)
        if pt:
            return Hit(addr, pt[0], name, 'data', f'same {pt[1]} found once', 0.85)
        if addr in md:
            dst, n, total = self._vote(md[addr])
            return Hit(addr, dst, name, 'data', f'module votes {n}/{total}', 0.5 + 0.4 * n / total if total else 0)
        e = self.containing_function(name, addr)
        if e is not None and self.fn[name][e][0] is not None:
            c, kind, r, sa, sb = self.fn[name][e]
            if kind in ('bytes', 'identical', 'shape') and sa == sb:
                return Hit(addr, c + (addr - e), name, 'code', f'inside function {e:08X} +{addr - e:#x} ({kind})',
                           0.7, func=e)
        if md:
            r = self._interp(sorted(md), md, addr, 0x200)
            if r: return Hit(addr, r[0], name, 'data', f'interpolated between {r[1]:08X} and {r[2]:08X} (run of {r[3]})',
                             0.7 if r[3] >= 3 else 0.5)
        if m['s2_base'] == m['s3_base'] and m['src_size'] == m['dst_size']:
            return Hit(addr, addr, name, 'data', 'module same base and size', 0.4)
        return Hit(addr, None, name, 'data', 'module data: no vote', 0)

    def translate_in(self, name, addr):
        return self.exact_in(name, addr) or self.data_in(name, addr)

    def scene_vote(self, addr):
        v = self.sdata.get(addr)
        if not v: return None
        return int(v[0], 16), v[1], v[2], v[3]

    def _ram(self, addr, modules=None):
        """Address outside any resident module: pooled engine votes (from resident modules), scene
        votes, interpolation, same-layout pages."""
        gdata, gsorted = self._global(modules)
        if addr in gdata:
            dst, n, total = self._vote(gdata[addr])
            return Hit(addr, dst, None, 'ram', f'engine votes {n}/{total}', 0.5 + 0.5 * n / total)
        sv = self.scene_vote(addr)
        if sv:
            dst, n, total, nf = sv
            return Hit(addr, dst, None, 'ram', f'scene votes {n}/{total} ({nf} functions)',
                       min(0.95, 0.4 + 0.5 * n / total + 0.05 * min(nf, 2)))
        r = self._interp(gsorted, gdata, addr, 0x200)
        if r: return Hit(addr, r[0], None, 'ram', f'interpolated between {r[1]:08X} and {r[2]:08X} (run of {r[3]})',
                         0.7 if r[3] >= 3 else 0.5)
        r = self._interp(self.ssorted, self.sdata, addr, 0x100)
        if r: return Hit(addr, r[0], None, 'ram', f'interpolated (scene votes) {r[1]:08X}..{r[2]:08X}', 0.45)
        pg = self._page(addr, modules)
        if pg: return Hit(addr, pg[0], None, 'ram', pg[1], 0.6)
        return Hit(addr, None, None, 'ram', 'no vote', 0)

    def translate(self, addr, modules=None):
        """addr: source address. modules: source modules resident when the reference runs, in order of
        preference (None = any module covering addr). Returns the best Hit; scene votes confirm or
        contradict it."""
        for lo, hi, dl, note in RAM_MANUAL.get(self.t.get('src'), ()):
            if lo <= addr < hi: return Hit(addr, dl + addr - lo, None, 'ram', 'manual: ' + note, 0.9)
        allc = self.module_at(addr)
        cands = allc if modules is None else [c for c in modules if c in allc]
        exact = [h for h in (self.exact_in(c, addr) for c in cands) if h is not None]
        if exact:
            # the first resident module's entry with a counterpart. Where retarget only assumes X012 (no
            # evidence either way), an X012 slot without a counterpart takes X022's reading: right for S1
            # X1BTL102's X022 24, wrong for unpaired X012 slots used in battle code (MANUAL_SRC pairs those:
            # S1 41 / 52 / 57, S2 50 / 55). Leaving them unmapped instead broke X1BTL102 (17 Oct 2026).
            best = next((h for h in exact if h.dst is not None), exact[0])
            others = {h.module: h.dst for h in exact if h is not best}
            if any(d != best.dst for d in others.values()):
                best.note = (best.note + '; ' if best.note else '') + 'other resident module: ' +                     ', '.join(f'{k}->{v:08X}' if v is not None else f'{k}->none' for k, v in others.items())
        elif cands:
            best = self.data_in(cands[0], addr)
            if best.method.startswith(('interpolated', 'module same')) or best.dst is None:
                alt = self._ram(addr, modules)
                if alt.dst is not None and alt.conf >= best.conf: alt.module = cands[0]; best = alt
        else:
            best = self._ram(addr, modules)
            if allc: best.note = (best.note + '; ' if best.note else '') + f'inside {"/".join(allc)} (not resident)'
        best.cands = tuple(allc)
        sv = self.scene_vote(addr)
        if sv and best.dst is not None and not best.method.startswith('scene votes'):
            dst, n, total, nf = sv
            readings = {}
            if len(allc) > 1:              # overlay: scene votes mix contexts, check every reading
                for c in allc:
                    h = self.translate_in(c, addr)
                    if h.dst is not None: readings.setdefault(h.dst, c)
            if dst == best.dst:
                best.conf = min(1.0, best.conf + 0.1); best.method += ' +scene-confirmed'
            elif dst in readings:
                best.note = (best.note + '; ' if best.note else '') +                     f'scene votes ({n}/{total}) match the {readings[dst]} reading {dst:08X}'
            elif dst == addr and best.module and self.mod[best.module]['s2_base'] != self.mod[best.module]['s3_base']:
                best.note = (best.note + '; ' if best.note else '') +                     f'scene votes ({n}/{total}) keep {dst:08X}: scenes where {best.module} is not loaded there'
            elif n * 2 > total:
                best.note = (best.note + '; ' if best.note else '') + f'scene votes say {dst:08X} ({n}/{total})'
                # one vote does not overrule a code pairing (S1: 1ST 0x06011B68 -> 0x06011564 by shape, the
                # vote 0x06011560 is the previous function's rts)
                if n >= 2 or not any(f'({k})' in best.method for k in ('bytes', 'identical', 'shape')):
                    best.conf = min(best.conf, 0.3)
        elif sv and best.dst is None:
            dst, n, total, nf = sv
            best.note = (best.note + '; ' if best.note else '') + f'scene votes only: {dst:08X} ({n}/{total})'
        return best


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('--src', default='S2'); ap.add_argument('--dst', default='S3')
    ap.add_argument('--out'); ap.add_argument('--csv')
    o = ap.parse_args()
    out = o.out or os.path.join(o.work, 'port', f'xlate_{o.src}_{o.dst}.json')
    os.makedirs(os.path.dirname(out), exist_ok=True)
    x = Xlate.build(o.work, o.src, o.dst)
    x.save(out)
    print(f'{len(x.t["global_data"])} pooled RAM addresses, '
          f'{sum(len(v) for v in x.t["module_data"].values())} module-internal addresses -> {out}')
    if o.csv:
        with open(o.csv, 'w', encoding='utf-8') as f:
            f.write('module,kind,src,dst,method\n')
            for n, rows in x.t['slots'].items():
                for k, sa, t, kk, sb, c, how, kind in rows:  # noqa
                    f.write(f'{n},slot,{sa},{sb or (c or "")},slot {k}->{kk} {how} {kind}\n')
            for n, rows in x.t['functions'].items():
                for e, c, kind, r, s1, s2 in rows:
                    f.write(f'{n},func,{e},{c or ""},{kind} {r}\n')


if __name__ == '__main__':
    main()
