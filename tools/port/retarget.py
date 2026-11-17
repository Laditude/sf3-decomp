"""Retarget Scenario 2 scene files (X1*.BIN) at the Scenario 3 engine.

    python -I retarget.py WORK SCENE [SCENE ...] [--out DIR] [--min-conf 0.6]
    python -I retarget.py WORK --all [--out DIR]          # every S2 scene: coverage report only

WORK is the folder extract.py filled (WORK/S2, WORK/S3) and xlate.py wrote WORK/port/xlate_S2_S3.json
into (rebuilt here when missing). For each named scene the tool writes, under --out
(default WORK/port/S2):
    <scene>.BIN          the scene with every engine reference it could map rewritten
    <scene>.json         one record per reference (where, S2 value, S3 value, how it was matched,
                         confidence, status) plus the GFS file ids it loads
    <scene>.txt          the same, readable
With --all only the coverage summary is written (coverage.json / coverage.txt).

What is rewritten
  code literals   32-bit literal-pool words the scene's code loads, whose value is an engine address
                  (xlate.Xlate.translate with the modules resident when that code runs).
  data words      only when the word is exactly a jump-table slot / function entry, or an address
                  engine code itself uses, and the match is confident. Anything else is a look-alike.
  module loads    16/32-bit literal file ids passed to the 1ST file loaders when the id names a
                  module (X0nn.BIN): renumbered to the S3 directory position of the same name.
Not rewritten (reported): other file ids, message ids, flags, character/monster/item ids.

Which modules are resident: always 1ST, X001-X006; battles (header +0x24 -> battle table) X007,
X011, X012, X013, X014, X015; towns X008, X021, X022; plus every module the scene loads itself. X012
and X022 share 0x06070000. In battle files X002 slot 68 ("begin cutscene") swaps X022 in and slot 69
swaps X012 back; the state is followed through each function and into its callees (Port.contexts),
then X022-only slots count as evidence, then a task or callback takes the state where its address is
taken; what is left is assumed X012 and flagged in the report.
"""
import os, sys, json, struct, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
for p in ('tools/sh2',): sys.path.insert(0, os.path.join(ROOT, p))
sys.path.insert(0, HERE)
from disasm import decode, is_ram
from x1scan import Scene, scene_files, reg_of
from xlate import Xlate

ALWAYS = ['1ST', 'X001', 'X002', 'X003', 'X004', 'X005', 'X006']
BATTLE = ['X007', 'X011', 'X012', 'X013', 'X014', 'X015']
TOWN = ['X008', 'X021', 'X022']
CMP = ('cmp/eq', 'cmp/hs', 'cmp/ge', 'cmp/hi', 'cmp/gt', 'tst', 'cmp/pl', 'cmp/pz')


S3_LOADERS = (0x06012238, 0x0601249C, 0x060124BC, 0x060124DC, 0x060124F4, 0x06012510)


class Port:
    def __init__(self, work, min_conf=0.6, src='S2'):
        self.work = work; self.min_conf = min_conf; self.src = src
        xp = os.path.join(work, 'port', f'xlate_{src}_S3.json')
        if not os.path.exists(xp):
            os.makedirs(os.path.dirname(xp), exist_ok=True)
            Xlate.build(work, src=src).save(xp)
        self.x = Xlate.load(xp)
        self.f2 = json.load(open(os.path.join(work, src, 'files.json'), encoding='utf-8'))
        self.f3 = json.load(open(os.path.join(work, 'S3', 'files.json'), encoding='utf-8'))
        self.id2name = {f['dirindex']: f['name'] for f in self.f2}
        self.name2id3 = {f['name']: f['dirindex'] for f in self.f3}
        self.modid = {f['dirindex']: f['name'][:-4] for f in self.f2
                      if f['name'].startswith('X0') and f['name'].endswith('.BIN')}
        x012 = self.x.slot.get('X012', {}); x022 = self.x.slot.get('X022', {})
        self.x012_end = max(x012) + 12 if x012 else 0x06070000
        self.x022_only_funcs = set(self.x.fn.get('X022', {})) - set(self.x.fn.get('X012', {}))
        self.x012_only_funcs = set(self.x.fn.get('X012', {})) - set(self.x.fn.get('X022', {}))
        self.x012_data = {a for a, r in x012.items() if r[6] == 'data'}
        self.x022_slots = set(x022)

    # ---- per-scene analysis ----------------------------------------------------------------
    def reg_flow(self, s):
        """Calls through literal registers with the r4 argument and where r4 came from.
        -> [(pc, func, target, r4 value, r4 source)] ; source ('lit', addr, size) | ('imm',) | None"""
        m = s.m; out = []
        for e, f in m.funcs.items():
            pcs = sorted(f['code']); regs = {}
            for i, pc in enumerate(pcs):
                if i and pcs[i - 1] != pc - 2: regs = {}
                x = decode(m.w(pc), pc)
                def setreg(ins):
                    if ins.mn == 'mov' and ins.ops.startswith('#'):
                        v, r = ins.ops[1:].split(','); regs[r] = (int(v), ('imm',)); return True
                    if ins.lit is not None and m.inside(ins.lit) and ins.mn in ('mov.l', 'mov.w'):
                        v = m.l(ins.lit) if ins.litsize == 4 else m.w(ins.lit)
                        regs[reg_of(ins.ops)] = (v, ('lit', ins.lit, ins.litsize)); return True
                    if ins.mn == 'mov' and ins.ops.split(',')[0] in regs:
                        a, b = ins.ops.split(','); regs[b] = regs[a]; return True
                    if ins.mn in ('extu.w', 'exts.w') and ins.ops.split(',')[0] in regs:
                        a, b = ins.ops.split(','); regs[b] = regs[a]; return True
                    return False
                if x.mn in ('jsr', 'jmp'):
                    nxt = decode(m.w(pc + 2), pc + 2) if pc + 2 in f['code'] else None
                    tgt = regs.get(x.ops[1:], (None, None))[0]
                    if nxt is not None: setreg(nxt)
                    r4 = regs.get('r4', (None, None))
                    out.append((pc, e, tgt, r4[0], r4[1]))
                    for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'): regs.pop(r, None)
                    continue
                if setreg(x): continue
                dst = reg_of(x.ops)
                if dst in regs and x.mn not in CMP: regs.pop(dst)
        return out

    def loads(self, s, flow):
        """File loads: [(pc, loader, file id, source)], loaders found as the 1ST functions some call
        passes a module file id to."""
        loaders = self.known_loaders
        return [(pc, t, v, src) for pc, e, t, v, src in flow if t in loaders]

    def callgraph(self, s):
        calls = collections.defaultdict(set)
        for e, f in s.m.funcs.items():
            for c in f['calls']:
                if c in s.m.funcs: calls[e].add(c)
            for a, sz in f['lits'].items():
                if sz == 4:
                    v = s.m.l(a)
                    if v in s.m.funcs and v != e: calls[e].add(v)
        return calls

    def contexts(self, s, uses, lds):
        """Which module sits at 0x06070000 (X012 or X022) at each code address of a battle file.

        X002 slot 68 (S2 0x0602B6D8) is "begin cutscene": in battle (flag 0x103) it loads X022 over
        X012 and calls X022 slot 1; slot 69 ends the cutscene and reloads X012. So within a function
        the overlay follows those calls (and direct loads of X012/X022); a function with no switch
        of its own inherits the state at its call sites; failing that, X022-only slots it calls are
        evidence; then a function nothing calls but whose address is taken (passed to 1ST's task_add,
        called through a pointer: a task or a callback) inherits the state where its address is taken
        (17 Nov 2026: six S2 battle tasks, added and removed inside a cutscene, kept X012's readings of
        X022 slots, e.g. X1BTL237's victory-cutscene task called S3's say_at for S2's actor getter);
        otherwise X012 is assumed. -> (state_at(func, pc) -> (module, why), entry ctx)"""
        x002 = self.x.mod['X002']['s2_base']            # the source disc's X002 (S1: 0x06028800)
        BEGIN, END = x002 + 68 * 12, x002 + 69 * 12
        m = s.m; trans = collections.defaultdict(list); sites = []
        loadpc = {pc: self.modid[v] for pc, t, v, src in lds if v in self.modid and self.modid[v] in ('X012', 'X022')}
        for e, f in m.funcs.items():
            pcs = sorted(f['code']); regs = {}
            for i, pc in enumerate(pcs):
                if i and pcs[i - 1] != pc - 2: regs = {}
                x = decode(m.w(pc), pc)
                if x.litsize == 4 and m.inside(x.lit): regs[reg_of(x.ops)] = m.l(x.lit); continue
                if x.mn in ('jsr', 'jmp'):
                    t = regs.get(x.ops[1:])
                    if t == BEGIN: trans[e].append((pc, 'X022'))
                    elif t == END: trans[e].append((pc, 'X012'))
                    elif pc in loadpc: trans[e].append((pc, loadpc[pc]))
                    elif t in m.funcs: sites.append((e, pc, t))
                    for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'): regs.pop(r, None)
                    continue
                if x.mn == 'bsr' and x.target in m.funcs: sites.append((e, pc, x.target))
                d = reg_of(x.ops)
                if d in regs and x.mn not in CMP: regs.pop(d)
        ev = {}
        for lit, us in uses.items():
            v = m.l(lit)
            if not 0x06070000 <= v < 0x06080000: continue
            for pc, e, role in us:
                if (v in self.x022_slots and v >= self.x012_end) or v in self.x022_only_funcs: ev.setdefault(e, set()).add('X022')
                elif v in self.x012_only_funcs or v in self.x012_data: ev.setdefault(e, set()).add('X012')
        entry, why = {}, {}
        for e, v in ev.items():
            if len(v) == 1: entry[e] = next(iter(v)); why[e] = 'evidence (slots/functions only that module has)'
        for e, tl in trans.items():         # a function that (re)loads one module ran under the other
            if e not in entry and tl:
                entry[e] = 'X022' if sorted(tl)[0][1] == 'X012' else 'X012'
                why[e] = 'the function switches to the other module later'

        def at(e, pc):
            st = [m_ for p_, m_ in sorted(trans.get(e, ())) if p_ < pc]
            if st: return st[-1], 'cutscene call/load earlier in the function'
            if e in entry: return entry[e], why[e]
            return None, None
        # the places a function's address is taken other than to call it (r4 of task_add / task_remove, a pointer
        # called later): (function, pc, the function taken)
        taken = [(e, pc, m.l(lit)) for lit, us in uses.items() if m.l(lit) in m.funcs
                 for pc, e, role in us if role != 'call' and e != m.l(lit)]
        for _ in range(10):
            calls_in = collections.defaultdict(set); took = collections.defaultdict(set)
            for e, pc, t in sites: calls_in[t].add(at(e, pc)[0])
            for e, pc, t in taken: took[t].add(at(e, pc)[0])
            changed = False
            for t, st in calls_in.items():
                st = st - {None}
                if t not in entry and len(st) == 1:
                    entry[t] = st.pop(); why[t] = 'state at its call sites'; changed = True
            for t, st in took.items():
                st = st - {None}
                if t not in entry and len(st) == 1:
                    entry[t] = st.pop(); why[t] = 'state where its address is taken (a task or callback)'; changed = True
            if not changed: break

        def state(e, pc):
            mod, w = at(e, pc)
            return (mod, w) if mod else ('X012', 'assumed')
        return state, entry

    # ---- one scene -----------------------------------------------------------------------
    def port(self, name, data):
        s = Scene(data, name=name)
        uses = s.literal_uses()
        flow = self.reg_flow(s)
        lds = self.loads(s, flow)
        loaded = []
        for pc, t, v, src in lds:
            if v in self.modid and self.modid[v] not in loaded: loaded.append(self.modid[v])
        battle = s.kind == 'battle'
        base = ALWAYS + (BATTLE if battle else TOWN)
        extra = [m for m in loaded if m not in base]
        if battle: state, ctx = self.contexts(s, uses, lds)
        else: state, ctx = None, {}

        def overlay(func, pc):
            """Module at 0x06070000 for a use at pc in func."""
            if not battle: return 'X022', 'town'
            return state(func, pc)

        def resident(func, pc):
            mods = list(base) + extra
            o, why = overlay(func, pc)
            other = 'X012' if o == 'X022' else 'X022'
            mods = [m for m in mods if m not in ('X012', 'X022')] + [o]
            if battle: mods.append(other)               # last resort (slots only one of them has)
            return mods, why

        out = bytearray(data); refs = []
        for lit, us in sorted(uses.items()):
            v = s.m.l(lit)
            if not is_ram(v) or s.internal(v): continue
            hits = {}; whys = set()
            for pc, e, role in us:
                mods, why = resident(e, pc)
                if battle and why != 'assumed' and self.x.exact_in(mods[-2], v) is not None:
                    mods = mods[:-1]                    # a slot/function of the known resident module: never the other's
                key = tuple(mods); whys.add(why)
                if key not in hits: hits[key] = self.x.translate(v, key)
            dsts = {h.dst for h in hits.values()}
            h = max(hits.values(), key=lambda h: h.conf)
            assumed = False
            if battle and 0x06070000 <= v < 0x06080000 and 'assumed' in whys:
                alt = self.x.translate(v, [m for m in base if m not in ('X012', 'X022')] + ['X022'])
                if alt.dst != h.dst and h.module == 'X012':
                    assumed = True
                    other = f'{alt.dst:08X}' if alt.dst is not None else 'none'
                    h.note = (h.note + '; ' if h.note else '') + \
                        f'overlay assumed X012 (no X022 evidence in the function); X022 reading {other}'
                    h.conf = min(h.conf, 0.65)
            rec = dict(at=f'{lit:08X}', where='code', src=f'{v:08X}', dst=None if h.dst is None else f'{h.dst:08X}',
                       module=h.module, kind=h.kind, method=h.method, conf=round(h.conf, 2), note=h.note,
                       roles=sorted({r for _, _, r in us}), funcs=sorted({f'{e:08X}' for _, e, _ in us}),
                       func=None if h.func is None else f'{h.func:08X}', ctx=sorted({overlay(e, pc)[0] + ':' + overlay(e, pc)[1] for pc, e, _ in us}) if battle else [])
            if len(dsts) > 1:
                rec['status'] = 'conflict'; rec['note'] = (rec['note'] + '; ' if rec['note'] else '') + \
                    'contexts disagree: ' + ', '.join(f'{x.dst:08X}' if x.dst is not None else 'none' for x in hits.values())
            elif h.dst is None: rec['status'] = 'unmapped'
            elif h.conf < self.min_conf: rec['status'] = 'low-confidence'
            elif h.dst == v: rec['status'] = 'unchanged'
            else:
                rec['status'] = 'rewritten'; struct.pack_into('>I', out, lit - s.base, h.dst)
            rec['assumed'] = assumed
            rec['note'] = h.note if rec['status'] != 'conflict' else rec['note']
            refs.append(rec)

        default_ctx = tuple(base + extra)
        for r in s.data_refs():
            v = r['value']; h = self.x.translate(v, default_ctx)
            strong = h.dst is not None and h.conf >= 0.8 and (h.kind in ('slot', 'func') or 'votes' in h.method)
            rec = dict(assumed=False, at=f"{r['at']:08X}", where='data', src=f'{v:08X}', dst=None if h.dst is None else f'{h.dst:08X}',
                       module=h.module, kind=h.kind, method=h.method, conf=round(h.conf, 2), note=h.note,
                       roles=['data'], funcs=[], func=None if h.func is None else f'{h.func:08X}', ctx=[])
            if not strong: rec['status'] = 'lookalike'
            elif h.dst == v: rec['status'] = 'unchanged'
            else:
                rec['status'] = 'rewritten'; struct.pack_into('>I', out, r['at'] - s.base, h.dst)
            refs.append(rec)

        files = []
        lit_users = collections.Counter()
        for pc in s.code:
            x = decode(s.m.w(pc), pc)
            if x.lit is not None: lit_users[x.lit] += 1
        load_by_lit = collections.Counter(src[1] for pc, t, v, src in lds if src and src[0] == 'lit')
        for pc, t, v, src in lds:
            nm = self.id2name.get(v) if isinstance(v, int) else None
            rec = dict(pc=f'{pc:08X}', loader=f'{t:08X}', src_id=v, name=nm, dst_id=self.name2id3.get(nm) if nm else None,
                       source=src[0] if src else None)
            if src and src[0] == 'lit': rec['lit'], rec['size'] = f'{src[1]:08X}', src[2]
            if nm and nm.startswith('X0') and rec['dst_id'] is not None and src and src[0] == 'lit':
                lit, size = src[1], src[2]
                if load_by_lit[lit] == lit_users[lit]:
                    if size == 2: struct.pack_into('>H', out, lit - s.base, rec['dst_id'])
                    else: struct.pack_into('>I', out, lit - s.base, rec['dst_id'])
                    rec['status'] = 'rewritten'
                else: rec['status'] = 'shared literal: not rewritten'
            elif nm and rec['dst_id'] is not None: rec['status'] = 'same name on S3 (not rewritten: data file)'
            elif nm: rec['status'] = 'no S3 file of that name: needs a merged-disc id'
            else: rec['status'] = 'id not resolved statically'
            files.append(rec)
        info = dict(scene=name, kind=s.kind, size=len(data), functions=len(s.m.funcs), swept=len(s.swept),
                    code_bytes=len(s.code) * 2, loaded_modules=loaded,
                    x022_functions=sorted(f'{e:08X}' for e, c in ctx.items() if c and c.startswith('X022')))
        return bytes(out), dict(info=info, refs=refs, files=files)

    known_loaders = set()


def summarize(rep):
    c = collections.Counter(r['status'] for r in rep['refs'])
    code = [r for r in rep['refs'] if r['where'] == 'code']
    return dict(code=len(code), code_ok=sum(r['status'] in ('rewritten', 'unchanged') for r in code),
                data=len(rep['refs']) - len(code), status=dict(c))


def text_report(rep):
    i = rep['info']; L = []
    L.append(f"{i['scene']}: {i['kind']}, {i['size']} bytes, {i['functions']} functions ({i['swept']} by sweep), "
             f"{i['code_bytes']} code bytes; loads modules {', '.join(i['loaded_modules']) or '-'}")
    s = summarize(rep)
    L.append(f"code literals {s['code']}, mapped {s['code_ok']}; data look-alikes/pointers {s['data']}; {s['status']}")
    L.append('')
    L.append(f"{'at':8} {'where':5} {'S2':8} -> {'S3':8}  {'status':15} {'conf':>4}  module/kind  method  [roles]  note")
    for r in rep['refs']:
        L.append(f"{r['at']} {r['where']:5} {r['src']} -> {r['dst'] or '--------'}  {r['status']:15} {r['conf']:4.2f}  "
                 f"{r['module'] or '-'}/{r['kind']}  {r['method']}  [{','.join(r['roles'])}]  {r['note']}")
    if rep['files']:
        L.append(''); L.append('file loads:')
        for f in rep['files']:
            L.append(f"  {f['pc']} loader {f['loader']} id {f['src_id'] if not isinstance(f['src_id'], int) else hex(f['src_id'])} "
                     f"{f['name']} -> {f['dst_id'] if f['dst_id'] is None else hex(f['dst_id'])}  {f['status']}")
    return '\n'.join(L) + '\n'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('scenes', nargs='*'); ap.add_argument('--all', action='store_true')
    ap.add_argument('--out'); ap.add_argument('--min-conf', type=float, default=0.6)
    ap.add_argument('--src', default='S2', help='source disc tag: S2, PD or S1 (WORK/<src>, xlate_<src>_S3.json; S1 scenes from WORK/S1/X1S3)')
    o = ap.parse_args()
    out = o.out or os.path.join(o.work, 'port', o.src); os.makedirs(out, exist_ok=True)
    p = Port(o.work, o.min_conf, o.src)
    sdir = os.path.join(o.work, o.src, 'X1S3' if o.src == 'S1' else 'X1')   # S1: s1layout.py's S3-layout copies
    # loaders: every 1ST function some S2 scene passes a module id to
    seen = collections.Counter()
    for fn, path in scene_files(sdir):
        s = Scene(open(path, 'rb').read(), name=fn)
        for pc, e, t, v, src in p.reg_flow(s):
            if v in p.modid and t is not None and 0x06004000 <= t < 0x06022000: seen[t] += 1
    # plus every 1ST loader entry (scene data loads by id: sprite sheets, ENEMYS.CHP in HQ scenes)
    Port.known_loaders = {t for t, n in seen.items() if n >= 2} | {a for a, v in p.x.fn.get('1ST', {}).items() if v[0] in S3_LOADERS}
    if o.all:
        coverage(p, sdir, out); return
    for sc in o.scenes:
        path = sc if os.path.exists(sc) else os.path.join(sdir, sc)
        name = os.path.basename(path)
        data, rep = p.port(name, open(path, 'rb').read())
        stem = os.path.join(out, name[:-4])
        open(stem + '.BIN', 'wb').write(data)
        json.dump(rep, open(stem + '.json', 'w', encoding='utf-8'), indent=1)
        open(stem + '.txt', 'w', encoding='utf-8').write(text_report(rep))
        s = summarize(rep)
        print(f"{name}: {rep['info']['kind']}, code literals {s['code']} (mapped {s['code_ok']}), {s['status']} -> {stem}.BIN")


def coverage(p, sdir, out):
    """Every S2 scene: counts per status, unmapped references grouped by target."""
    per, unm, low, conf_, tot = [], collections.defaultdict(lambda: [0, set(), None]), \
        collections.defaultdict(lambda: [0, set(), None]), collections.defaultdict(lambda: [0, set(), None]), collections.Counter()
    bymod = collections.defaultdict(collections.Counter)
    uniq = collections.defaultdict(set)
    floads = collections.Counter(); fother = collections.defaultdict(set)
    targets = {}
    for fn, path in scene_files(sdir):
        data, rep = p.port(fn, open(path, 'rb').read())
        for f in rep['files']:
            floads[f['status']] += 1
            if f['status'] != 'rewritten':
                fother[(f['status'], f['name'] or (hex(f['src_id']) if isinstance(f['src_id'], int) else 'register'))].add(fn)
        s = summarize(rep)
        per.append(dict(scene=fn, kind=rep['info']['kind'], **s,
                        unique=len({r['src'] for r in rep['refs'] if r['where'] == 'code'}),
                        unique_bad=len({r['src'] for r in rep['refs'] if r['where'] == 'code' and r['status'] not in ('rewritten', 'unchanged')}),
                        loads=rep['info']['loaded_modules'],
                        files_unmapped=sum(1 for f in rep['files'] if f['status'] != 'rewritten')))
        for r in rep['refs']:
            if r['where'] != 'code':
                tot['data:' + r['status']] += 1; continue
            tot[r['status']] += 1
            if r.get('assumed'): tot['(of which overlay assumed X012)'] += 1
            t = targets.setdefault((r['module'] or 'RAM', r['src'], r['dst'], r['status']),
                                   dict(module=r['module'] or 'RAM', src=r['src'], dst=r['dst'], status=r['status'], kind=r['kind'],
                                        method=r['method'], uses=0, scenes=set(), assumed=0))
            t['uses'] += 1; t['scenes'].add(fn); t['assumed'] += bool(r.get('assumed'))
            bymod[r['module'] or 'RAM'][r['status']] += 1
            uniq[r['status']].add(r['src'])
            key = (r['module'] or 'RAM', r['src'])
            tgt = {'unmapped': unm, 'low-confidence': low, 'conflict': conf_}.get(r['status'])
            if tgt is not None:
                tgt[key][0] += 1; tgt[key][1].add(fn); tgt[key][2] = f"{r['kind']}: {r['method']}" + (f" ({r['note']})" if r['note'] else '')
    def rows(d):
        return [dict(module=k[0], address=k[1], uses=v[0], scenes=len(v[1]), example=sorted(v[1])[0], how=v[2])
                for k, v in sorted(d.items(), key=lambda kv: -kv[1][0])]
    res = dict(file_loads=dict(floads), file_loads_other=[dict(status=k[0], file=k[1], scenes=sorted(v)) for k, v in sorted(fother.items())],
               targets=[dict(v, scenes=len(v['scenes'])) for k, v in sorted(targets.items(), key=lambda kv: (kv[0][0], kv[0][1], kv[0][2] or '', kv[0][3]))],
               totals=dict(tot), unique={k: len(v) for k, v in uniq.items()}, by_module={k: dict(v) for k, v in bymod.items()},
               scenes=per, unmapped=rows(unm), low_confidence=rows(low), conflicts=rows(conf_))
    json.dump(res, open(os.path.join(out, 'coverage.json'), 'w', encoding='utf-8'), indent=1)
    L = [f"S2 scenes: {len(per)}; code-literal references {sum(v for k, v in tot.items() if not k.startswith(('data:', '(')))}",
         'status: ' + ', '.join(f'{k} {v}' for k, v in sorted(tot.items())),
         'unique addresses: ' + ', '.join(f'{k} {len(v)}' for k, v in sorted(uniq.items())), '', 'by module:']
    for m, c in sorted(bymod.items()): L.append(f'  {m:5} ' + ', '.join(f'{k} {v}' for k, v in sorted(c.items())))
    for title, d in (('unmapped', unm), ('low-confidence', low), ('conflicts', conf_)):
        L.append(''); L.append(f'{title} (by target, most used first):')
        for r in rows(d): L.append(f"  {r['module']:5} {r['address']}  {r['uses']:4} uses in {r['scenes']:3} scenes (e.g. {r['example']})  {r['how']}")
    L.append(''); L.append('file loads (1ST loaders): ' + ', '.join(f'{k} {v}' for k, v in sorted(floads.items())))
    for (st, f), sc in sorted(fother.items()): L.append(f'  {st}: {f}  ({len(sc)} scenes, e.g. {sorted(sc)[0]})')
    L.append(''); L.append('per scene: code literals / mapped / unique addresses / unique not mapped')
    for r in per: L.append(f"  {r['scene']:14} {r['kind']:6} {r['code']:5} {r['code_ok']:5} {r['unique']:4} {r['unique_bad']:3}  loads {','.join(r['loads'])}")
    open(os.path.join(out, 'coverage.txt'), 'w', encoding='utf-8').write('\n'.join(L) + '\n')
    print('\n'.join(L[:12 + len(bymod)]))


if __name__ == '__main__':
    main()
