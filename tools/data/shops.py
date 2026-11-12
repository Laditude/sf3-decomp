"""The shops (docs/DATA_TABLES.md §9c): X023's stock lists, the deals and the rare items each town offers, and the
scenes' calls that open a shop, as data tables (tools/data/common.py; per disc, the round trip).

X023 (0x06078000 on every disc; ENGINE_NOTES.md "The shops, X023") reaches three pointer tables through literals
(S3 0x2F70 / 0x10C8 / 0x1184, the PD 0x2F78 / 0x10D0 / 0x118C, S2 0x2DC0 / 0x0F80 / 0x103C, S1 0x2C5C / 0x0F68 /
0x1024), each a row of pointers ended by 0:
  shops   40 lists of u32 item words ended by 0; list = shop id % 100, + 20 for shop ids from 100 (item shops);
          several shop ids may share a list's bytes;
  deals   one list per town (the deals of towns 0 to k open when a shop of town k is entered): S3 and the PD a u32
          story flag first, then u32 items ended by 0;
  rare    one list per town of {u32 item, u32 flag} pairs ended by item 0 (the offer on leaving; each item once,
          its flag set). The PD's and S3's list 0 points at shop list 0 (no town 0): not a list of its own.
The lists keep their places (they are packed one after another): a list may get shorter, not longer.
Scenes open a shop with X023 export 1 (weapons) or 2 (items) and (keeper actor, shop id, first line, first label):
the values are in the scene's code, as literals or immediates; shop_calls holds them, and its writer patches those
places (in the disc's scene files: a decomp build has the values in its C)."""
import os, sys, struct, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Table, Patch, info, number, TAGS, WORK_DATA        # noqa: E402
import manifest                                                           # noqa: E402
import scenefiles as sf                                                   # noqa: E402
from scenefiles import X, U, u32                                          # noqa: E402

X023 = 0x06078000
LITS = dict(S1=(0x2C5C, 0x0F68, 0x1024), S2=(0x2DC0, 0x0F80, 0x103C), S3=(0x2F70, 0x10C8, 0x1184),
            PD=(0x2F78, 0x10D0, 0x118C))
DEAL_FLAG = ('S3', 'PD')
CALLS = {0x0607800C: 'weapon', 0x06078018: 'item'}
W = 'X023 (0x06078000)'


def pointers(x, lit):
    t, out = u32(x, lit) - X023, []
    while X023 <= u32(x, t + 4 * len(out)) < X023 + len(x): out.append(u32(x, t + 4 * len(out)))
    return t, out


def words(x, o, step):
    n = 0
    while u32(x, o + step * n): n += 1
    return n


def names(d, items): return ', '.join(d.name('items', i & 0x1FF) or f'0x{i:X}' for i in items)


def hexlist(v, w=4): return ' '.join(f'0x{i:0{w}X}' for i in v)


def parse_list(s): return [number(t) for t in (s or '').split()]


def mpath(tag): return manifest.path(os.path.join(WORK_DATA, tag, 'shops'), 'X023.BIN')


def structure(d):
    """the three pointer tables and their lists: {kind: [{at, size}] by list}"""
    x = d.read('X023.BIN')
    out = {}
    shops = pointers(x, LITS[d.tag][0])[1]
    for kind, lit in zip(('shops', 'deals', 'rare'), LITS[d.tag]):
        t, ps = pointers(x, lit)
        ls = []
        for p in ps:
            o = p - X023
            if kind == 'rare' and p in shops: ls.append(dict(at=p, shop_list=shops.index(p))); continue
            head = 4 if kind == 'deals' and d.tag in DEAL_FLAG else 0
            step = 8 if kind == 'rare' else 4
            ls.append(dict(at=p, size=head + step * words(x, o + head, step) + 4))
        out[kind] = dict(table=X023 + t, lists=ls)
    manifest.write(mpath(d.tag), out)
    return out


def load(tag):
    p = mpath(tag)
    if not os.path.exists(p): raise ValueError(f'{p} is missing (read the shop tables first)')
    return manifest.read(p)


class ShopTable(Table):
    merge = 'stack'
    kind = ''
    def available(self, d): return d.has('X023.BIN')

    def place(self, tag, k, lst):
        """(offset, room) of list k; lists sharing bytes are written once, the same"""
        return lst['at'] - X023, lst['size']

    def emit(self, tag, rows, pack):
        """patches of every list from its row (rows by list id; lists that share bytes must agree)"""
        m = load(tag)[self.kind]['lists']
        by = {number(r['list']): r for r in rows}
        missing = [k for k, l in enumerate(m) if 'size' in l and k not in by]
        if missing or any(k >= len(m) for k in by): raise ValueError(f'{self.name}: lists {missing} missing, or an unknown list')
        done, out = {}, []
        for k, l in enumerate(m):
            if 'size' not in l: continue
            data = pack(by[k])
            if l['at'] in done:
                if done[l['at']] != data: raise ValueError(f'{self.name}: list {k} shares its bytes with another list: they must be the same')
                continue
            done[l['at']] = data
            if len(data) > l['size']: raise ValueError(f'{self.name}: list {k} needs {len(data)} bytes, it has {l["size"]}')
            out.append(Patch('X023.BIN', l['at'] - X023, data + bytes(l['size'] - len(data))))
        return out


class ShopLists(ShopTable):
    name = 'shop_lists'
    kind = 'shops'
    doc = 'what each shop sells'

    def columns(self, tag=None):
        w = W + ' shop lists (S3 the pointers at 0x0607D718; X023 0x0607AF70 the literal)'
        return [U('list', 1, desc='the list: shop id % 100, + 20 for shop ids from 100 (shop_calls.shop)'),
                Col('items', 'text', 0, desc='the items for sale, in order (u32 item words, space-separated)', where=w),
                info('item_names'), info('shared', 'other lists whose bytes are the same list (they must stay equal)'),
                info('opened_by', 'the scene calls that open it (shop_calls)')]

    def read(self, d):
        s = structure(d); x = d.read('X023.BIN'); rows = []
        ls = s['shops']['lists']
        opened = collections.defaultdict(list)
        for r in ShopCalls().read(d):
            sid = number(r['shop'])
            opened[sid % 100 + (20 if sid >= 100 else 0)].append(f'{r["file"]} ({r["kind"]} {sid})')
        for k, l in enumerate(ls):
            o = l['at'] - X023
            it = [u32(x, o + 4 * i) for i in range(l['size'] // 4 - 1)]
            rows.append(dict(list=k, items=hexlist(it), item_names=names(d, it),
                             shared=' '.join(str(j) for j, m in enumerate(ls) if m['at'] == l['at'] and j != k),
                             opened_by='; '.join(opened.get(k, []))))
        return rows

    def write(self, d, rows):
        return self.emit(d.tag, rows, lambda r: b''.join(struct.pack('>I', i) for i in parse_list(r['items']) + [0]))


class ShopDeals(ShopTable):
    name = 'shop_deals'
    kind = 'deals'
    doc = 'the deals: items sold back to the shops, offered again (by town)'

    def columns(self, tag=None):
        w = W + ' deal lists (S3 0x0607D7BC)'
        return [U('list', 1, desc='the town (the shops of town k open deal lists 0 to k)'),
                X('flag', 4, desc='the story flag the list waits for (S3, PD; blank on S1 and S2)', where=w, width=4),
                Col('items', 'text', 0, desc='the items (u32 item words, space-separated)', where=w), info('item_names')]

    def read(self, d):
        s = structure(d); x = d.read('X023.BIN'); rows = []
        head = d.tag in DEAL_FLAG
        for k, l in enumerate(s['deals']['lists']):
            o = l['at'] - X023 + (4 if head else 0)
            it = [u32(x, o + 4 * i) for i in range((l['size'] - (4 if head else 0)) // 4 - 1)]
            rows.append(dict(list=k, flag=f'0x{u32(x, l["at"] - X023):04X}' if head else '', items=hexlist(it),
                             item_names=names(d, it)))
        return rows

    def write(self, d, rows):
        head = d.tag in DEAL_FLAG
        return self.emit(d.tag, rows, lambda r: (struct.pack('>I', number(r['flag'])) if head else b'') +
                         b''.join(struct.pack('>I', i) for i in parse_list(r['items']) + [0]))


class ShopRare(ShopTable):
    name = 'shop_rare'
    kind = 'rare'
    doc = 'the rare items a town\'s shops may offer on leaving (one time in eight), each once'

    def columns(self, tag=None):
        w = W + ' rare-item lists (S3 0x0607D7F8; offered by 0x0607A004)'
        return [U('list', 1, desc='the town (S3: town 14 uses list 7, town 15 list 10)'),
                Col('items', 'text', 0, desc='the items (u32, space-separated)', where=w),
                Col('flags', 'text', 0, desc='each item\'s flag, in the same order (set once it was offered)', where=w),
                info('item_names')]

    def read(self, d):
        s = structure(d); x = d.read('X023.BIN'); rows = []
        for k, l in enumerate(s['rare']['lists']):
            if 'size' not in l: continue                 # (list 0: shop list 0's bytes)
            o = l['at'] - X023
            n = l['size'] // 8
            it = [u32(x, o + 8 * i) for i in range(n)]; fl = [u32(x, o + 8 * i + 4) for i in range(n)]
            rows.append(dict(list=k, items=hexlist(it), flags=hexlist(fl), item_names=names(d, it)))
        return rows

    def write(self, d, rows):
        def pack(r):
            it, fl = parse_list(r['items']), parse_list(r['flags'])
            if len(it) != len(fl): raise ValueError(f'shop_rare list {r["list"]}: {len(it)} items, {len(fl)} flags')
            return b''.join(struct.pack('>II', a, b) for a, b in zip(it, fl)) + b'\0\0\0\0'
        return self.emit(d.tag, rows, pack)


# ----------------------------------------------------------------------------------------------- the scenes' calls
ARGS = (('r4', 'keeper', 'the shopkeeper (an actor id: their portrait and lines)'),
        ('r5', 'shop', 'the shop id (its list: shop_lists; 101 doesn\'t buy back)'),
        ('r6', 'first_line', 'the first of the shop\'s lines (a message id; +0 greeting ... +45, ENGINE_NOTES.md)'),
        ('r7', 'first_label', 'the first of its labels (a message id)'))


def calls_in(d, name, f):
    """[(pc, kind, {arg: (value, site)})] of the shop calls in a scene file; site ('pool', address, size, shared) or
    ('imm', pc) or None (computed)"""
    x = d.read(name)
    if not any(struct.pack('>I', a) in x for a in CALLS): return []
    cs = sf.call_sites(d, name, f['base'])
    fid = d.files['X023.BIN']['dirindex']
    if not any(c['regs'].get('r4') == fid for c in cs): return []      # (X026 and the churches load there too)
    sf.tool_paths()
    import scenario
    loads = scenario.pool_loads(x, f['base'], name)
    out = []
    for c in cs:
        if c['target'] not in CALLS or not all(isinstance(c['regs'].get(r), int) for r, _, _ in ARGS): continue
        args = {}
        for r, col, _ in ARGS:
            v = c['regs'][r]
            if r in c['src']:
                a, size, pc = c['src'][r]
                args[col] = (v, ('pool', a, size, len(set(loads.get(a, []))) > 1))
            elif r in c['imm']: args[col] = (v, ('imm', c['imm'][r]))
            else: args[col] = (v, None)
        out.append((c['pc'], CALLS[c['target']], args))
    return out


class ShopCalls(Table):
    name = 'shop_calls'
    merge = 'stack'
    doc = 'the scenes\' calls that open a shop: who keeps it, which shop, its lines'
    _cache = {}

    def columns(self, tag=None):
        w = 'the scene\'s call of X023 export 1 / 2 (0x0607800C / 0x06078018): r4-r7'
        return [Col('file', 'text', 0, desc='the scene file'),
                X('call', 4, desc='the call\'s address (its jsr) in the scene', width=8),
                info('kind', 'weapon (export 1) or item (export 2)')] + \
               [Col(c, 's' if r in ('r4', 'r5') else 'x', 4, desc=desc, where=w + f' {r}', width=4) for r, c, desc in ARGS] + \
               [info('list', 'the shop list it opens (shop id % 100, + 20 from 100)'),
                info('sites', 'where each value is: pool (a literal word; "shared" when other code loads it too) or imm '
                     '(an 8-bit immediate: -128..127)')]

    def found(self, d):
        if d.tag not in self._cache:
            out = []
            for name, f in sf.scan(d).files.items():
                if f['kind'] == 'other': continue
                for pc, kind, args in calls_in(d, name, f): out.append((name, f['base'], pc, kind, args))
            self._cache[d.tag] = out
            m = {f'{n}:{pc:08X}': {k: s for k, (v, s) in a.items()} for n, b, pc, k, a in out}
            manifest.write(manifest.path(os.path.join(WORK_DATA, d.tag, 'shops'), 'shop_calls'),
                           dict(base={n: b for n, b, _, _, _ in out}, calls=m))
        return self._cache[d.tag]

    def available(self, d): return d.has('X023.BIN') and bool(self.found(d))

    def read(self, d):
        rows = []
        for name, base, pc, kind, args in self.found(d):
            sid = args['shop'][0]
            def site(s):
                if not s: return 'computed'
                return f'imm {s[1]:08X}' if s[0] == 'imm' else f'pool {s[1]:08X}' + (' shared' if s[3] else '')
            cols = {c.name: c for c in self.columns(d.tag)}
            rows.append(dict(file=name, call=f'0x{pc:08X}', kind=kind, **{k: cols[k].fmt_value(v & 0xFFFFFFFF if cols[k].fmt == 'x' else v)
                                                                          for k, (v, _) in args.items()},
                             list=sid % 100 + (20 if sid >= 100 else 0),
                             sites='; '.join(f'{k} {site(s)}' for k, (v, s) in args.items())))
        return rows

    def write(self, d, rows):
        m = manifest.read(manifest.path(os.path.join(WORK_DATA, d.tag, 'shops'), 'shop_calls'))
        out, seen = [], set()
        for r in rows:
            key = f'{r["file"].strip()}:{number(r["call"]):08X}'
            sites = m['calls'].get(key)
            if sites is None: raise ValueError(f'shop_calls: no shop call {key}')
            base = m['base'][r['file'].strip()]
            for _, col, _ in ARGS:
                v, s = number(r[col]), sites[col]
                if s is None: continue                        # (computed: kept as the code has it)
                if s[0] == 'imm':
                    if not -128 <= v <= 127: raise ValueError(f'shop_calls {key} {col}: {v} needs -128..127 (an immediate)')
                    out.append(Patch(r['file'].strip(), s[1] - base + 1, bytes([v & 0xFF])))
                else:
                    a, size = s[1], s[2]
                    lim = (-0x8000, 0x7FFF) if size == 2 else (-0x80000000, 0xFFFFFFFF)
                    if not lim[0] <= v <= lim[1]: raise ValueError(f'shop_calls {key} {col}: {v} out of range')
                    if (a, r['file']) in seen: continue
                    seen.add((a, r['file']))
                    out.append(Patch(r['file'].strip(), a - base, (v & ((1 << 8 * size) - 1)).to_bytes(size, 'big')))
        return out


TABLES = [ShopLists(), ShopDeals(), ShopRare(), ShopCalls()]
NATURAL = dict(shop_lists=('list',), shop_deals=('list',), shop_rare=('list',), shop_calls=('file', 'call'))


for _t in TABLES:                      # each table's key (the merged sf3sync_id) and its line in DATA_TABLES.md §11
    _t.key = NATURAL[_t.name]
    type(_t).__doc__ = _t.doc


def merged(m): return sf.stacked(m, TABLES, NATURAL)


if __name__ == '__main__':
    from common import disc, round_trip
    for tag in (sys.argv[1:] or TAGS):
        d = disc(tag)
        for t in TABLES:
            if not t.available(d): print(tag, t.name, 'not on this disc'); continue
            rows = t.read(d)
            ok, msg = round_trip(t, d, rows)
            print(tag, t.name, len(rows), 'OK' if ok else 'FAILS', msg)
