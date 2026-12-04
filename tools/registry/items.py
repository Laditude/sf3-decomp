"""The item registry (docs/REGISTRY.md): data/registry/items.json holds the ids and where each item comes from; this
reads the values from the player's discs, checks the registry against them and writes the full merged table.

    python -I items.py check [--update]      the registry against the discs (--update stores the row tables' CRCs)
    python -I items.py full [--out DIR]      the merged table with every field, names and differences
                                             (default WORK/registry: game data, never into the repository)
    python -I items.py propose               the merge as the matching rule makes it, for ids not registered yet

Discs: tools/text/x5lib.py DISCS (S1, S2, S3, PD: the translated images a player supplies). Library:
load_registry(), read_disc(tag, src), merge(reg, discs) -> rows of the merged table.

The matching rule (the registry's "_match"): another disc's record is absent when its row is all zero; it is S3's item
at the same id when its English name is S3's name there (its fields may differ: they are listed); it is another S3 id
when that id has the same name and the same row; anything else is an item of its own, which the registry must list."""
import os, sys, json, struct, zlib, csv, argparse, collections

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
for d in ('disc', 'text'): sys.path.insert(0, os.path.join(REPO, 'tools', d))
import x5lib                                         # noqa: E402
from iso import Iso                                  # noqa: E402

REGISTRY = os.path.join(REPO, 'data', 'registry', 'items.json')
WORK = os.path.join(x5lib.PROJECT, 'Work', 'registry')
ORDER = ('S3', 'PD', 'S1', 'S2')                     # S3 first: its values win (values.rule)

# the 24-byte row (docs/WEAPON_TYPES_AUDIT.md 2.1): (name, offset, size, signed)
FIELDS = [('price', 0, 2, 0), ('type', 2, 1, 0), ('flags', 3, 1, 0), ('req', 4, 1, 0), ('range', 5, 1, 0),
          ('attack', 6, 1, 0), ('defence', 7, 1, 0), ('attack_rank', 8, 1, 0), ('spell_rank', 9, 1, 0),
          ('eff1', 10, 1, 0), ('eff1_power', 11, 1, 0), ('eff2', 12, 1, 0), ('eff2_power', 13, 1, 0),
          ('mod1', 14, 1, 0), ('mod1_value', 15, 1, 1), ('mod2', 16, 1, 0), ('mod2_value', 17, 1, 1),
          ('mod3', 18, 1, 0), ('mod3_value', 19, 1, 1), ('mod4', 20, 1, 0), ('mod4_value', 21, 1, 1),
          ('use_spell', 22, 1, 0), ('use_level', 23, 1, 0)]
FLAG_NAMES = [(0x01, 'cursed'), (0x02, 'can crack'), (0x04, 'healing'), (0x08, 'cannot unequip'), (0x10, 'rare'),
              (0x20, 'rare message only'), (0x40, 'healing (higher tier)'), (0x80, 'depot byte counter')]
REQ_NAMES = [(0x01, 'promoted'), (0x02, '2nd promotion'), (0x04, 'hero'), (0x08, 'male'), (0x10, 'female')]
STAT = {1: 'attack', 2: 'defence', 3: 'agility', 4: 'move', 5: 'luck', 6: 'turns', 7: 'HP regen', 8: 'MP regen',
        9: 'res 9', 10: 'fire res', 11: 'ice res', 12: 'spark res', 13: 'wind res', 14: 'light res', 15: 'dark res',
        16: 'res 16', 17: 'weapon spell', 18: 'special', 19: 'critical', 20: 'counter (S1 engine only)',
        21: 'effect 21', 23: 'weapon area'}


def h(s): return int(str(s), 0)


def load_registry(path=REGISTRY):
    return json.load(open(path, encoding='utf-8'))


def text(codes): return x5lib.codes_to_text(codes).replace('\n', ' ').strip()


def field(row, name):
    for n, o, k, sg in FIELDS:
        if n == name: return int.from_bytes(row[o:o + k], 'big', signed=bool(sg))
    raise KeyError(name)


def decode(row):
    return {n: int.from_bytes(row[o:o + k], 'big', signed=bool(sg)) for n, o, k, sg in FIELDS}


class Disc:
    """one source disc's item rows, names, descriptions, type names and icon offsets"""
    def __init__(self, tag, src, path=None):
        self.tag = tag
        iso = Iso(path or x5lib.DISCS[tag])
        fs = {e['name']: e for e in iso.walk()}
        rd = lambda n: iso.read(fs[n]['lba'], fs[n]['size'])
        r = src['rows']; base, addr, n = h(r['base']), h(r['addr']), h(r['count'])
        x2 = rd(r['file'])
        self.table = x2[addr - base:addr - base + 24 * n]
        self.rows = [self.table[24 * i:24 * (i + 1)] for i in range(n)]
        t = src['text']; x5 = x5lib.X5(rd(t['bank']), t['bank'])
        self.names = [text(x5.strings[h(t['names']) + i]) for i in range(n)]
        self.descs = [text(x5.strings[h(t['descs']) + i]) for i in range(n)]
        self.type_names = {k: text(x5.strings[h(t['type_names']) + k]) for k in range(0x82)}
        ic = src['icons']; tbl = rd(ic['offsets']['file'])
        self.icon_offsets = struct.unpack_from('>%dI' % n, tbl, h(ic['offsets']['at']))
        self.crc = '%08X' % (zlib.crc32(self.table) & 0xFFFFFFFF)

    def empty(self, i): return not any(self.rows[i])


def read_discs(reg, tags=None):
    return {t: Disc(t, reg['sources'][t]) for t in (tags or reg['sources'])}


def classify(reg, discs):
    """-> {tag: {record: ('absent' | 'same' | 'moved' | 'own', merged id or None)}}, problems"""
    s3 = discs['S3']
    by_name = collections.defaultdict(list)
    for i, nm in enumerate(s3.names):
        if i and not s3.empty(i): by_name[nm].append(i)
    own = {(it['from'], h(it['record'])): h(it['id']) for it in reg['items']}
    out, problems = {}, []
    for tag, d in discs.items():
        res = {}
        for i in range(len(d.rows)):
            if tag == 'S3':
                res[i] = ('absent', None) if i and s3.empty(i) else ('same', i)
                continue
            if d.empty(i):
                res[i] = ('absent', None)
                if (tag, i) in own: problems.append(f'{tag} {i:#05x}: registered as {own[tag, i]:#05x} but empty on the disc')
                continue
            if i < len(s3.rows) and not s3.empty(i) and d.names[i] == s3.names[i]:
                res[i] = ('same', i)
                if (tag, i) in own: problems.append(f'{tag} {i:#05x}: registered as its own item but it is S3\'s {i:#05x}')
                continue
            moved = [j for j in by_name.get(d.names[i], []) if s3.rows[j] == d.rows[i]]
            if moved:
                res[i] = ('moved', moved[0])
                continue
            if (tag, i) in own:
                res[i] = ('own', own[tag, i])
            else:
                res[i] = ('own', None)
                problems.append(f'{tag} {i:#05x} {d.names[i]!r}: an item of its own with no id in the registry')
        out[tag] = res
    return out, problems


def merge(reg, discs):
    """-> (rows, problems): one dict per merged id that has an item"""
    cls, problems = classify(reg, discs)
    ranges = [(h(r['first']), h(r['last']), r['from'], r.get('record')) for r in reg['ranges']]
    own = {h(it['id']): it for it in reg['items']}
    top = max(h(r['last']) for r in reg['ranges'] if r['from']) + 1
    rows = []
    for mid in range(top):
        rng = next((r for r in ranges if r[0] <= mid <= r[1]), None)
        if mid in own:
            src, rec = own[mid]['from'], h(own[mid]['record'])
        elif rng and rng[3] == 'same':
            src, rec = rng[2], mid
        else:
            problems.append(f'{mid:#05x}: in range {rng} but not listed'); continue
        d = discs[src]
        present = {}
        for tag, res in cls.items():
            recs = [i for i, (k, m) in res.items() if m == mid and k != 'absent']
            if recs: present[tag] = recs
        row = d.rows[rec]
        e = dict(id=mid, hex=f'0x{mid:03X}', key=own.get(mid, {}).get('key', ''), source=src, record=rec,
                 present=present, row=row.hex(), fields=decode(row),
                 names={t: discs[t].names[r[0]] for t, r in present.items()},
                 descs={t: discs[t].descs[r[0]] for t, r in present.items()},
                 icon={'disc': src, 'index': rec, 'offset': d.icon_offsets[rec]},
                 type_name=d.type_names.get(row[2], ''), empty=d.empty(rec))
        diffs = {}
        for t, recs in present.items():
            if t == src: continue
            o = discs[t].rows[recs[0]]
            if o != row:
                a, b = decode(row), decode(o)
                diffs[t] = {k: [a[k], b[k]] for k in a if a[k] != b[k]}
        e['differs'] = diffs
        rows.append(e)
    return rows, problems


def fingerprints_ok(reg, discs):
    bad = []
    for t, d in discs.items():
        want = reg.get('fingerprints', {}).get(t)
        if want and d.crc not in (want if isinstance(want, list) else [want]):
            bad.append(f'{t}: item rows CRC {d.crc}, the registry knows {want}')
    return bad


def counts(reg, rows):
    c = collections.Counter(e['source'] for e in rows)
    shared = collections.Counter(t for e in rows for t in e['present'])
    return c, shared


def cmd_check(a):
    reg = load_registry(); discs = read_discs(reg)
    rows, problems = merge(reg, discs)
    problems += fingerprints_ok(reg, discs)
    by_src, on = counts(reg, rows)
    print('merged ids 0x000-%#05x: %d rows (%s)' % (rows[-1]['id'], len(rows),
          ', '.join(f'{k} {v}' for k, v in sorted(by_src.items()))))
    print('present on: ' + ', '.join(f'{k} {v}' for k, v in sorted(on.items())))
    nd = collections.Counter(t for e in rows for t in e['differs'])
    print('same item, fields differ from the value source: ' + ', '.join(f'{k} {v}' for k, v in sorted(nd.items())))
    for t, d in discs.items(): print(f'  {t} rows CRC {d.crc}')
    if a.update:
        reg['fingerprints'].update({t: [d.crc] for t, d in discs.items()})
        with open(REGISTRY, 'w', encoding='utf-8', newline='\n') as f:
            json.dump(reg, f, indent=2, ensure_ascii=False); f.write('\n')
        print('fingerprints written to', REGISTRY)
    for p in problems: print('PROBLEM', p)
    return 1 if problems else 0


def fmt_flags(v, names): return ', '.join(n for b, n in names if v & b)


def cmd_full(a):
    reg = load_registry(); discs = read_discs(reg)
    rows, problems = merge(reg, discs)
    os.makedirs(a.out, exist_ok=True)
    meta = dict(made_by='tools/registry/items.py full', registry='data/registry/items.json',
                crc={t: d.crc for t, d in discs.items()}, problems=problems)
    json.dump(dict(meta=meta, items=rows), open(os.path.join(a.out, 'items_full.json'), 'w', encoding='utf-8'),
              indent=1, ensure_ascii=False)
    with open(os.path.join(a.out, 'items_full.csv'), 'w', encoding='utf-8-sig', newline='') as f:
        w = csv.writer(f)
        w.writerow(['id', 'key', 'source', 'record', 'on S3', 'on S1', 'on S2', 'on PD', 'name (source)', 'name S1',
                    'description', 'type', 'type name', 'flags', 'requirements'] + [n for n, *_ in FIELDS if n not in
                    ('type', 'flags', 'req')] + ['differs on', 'row'])
        for e in rows:
            fl = e['fields']
            on = lambda t: ','.join(f'{r:#05x}' for r in e['present'].get(t, []))
            w.writerow([e['hex'], e['key'], e['source'], f"{e['record']:#05x}", on('S3'), on('S1'), on('S2'), on('PD'),
                        e['names'].get(e['source'], ''), e['names'].get('S1', ''),
                        e['descs'].get(e['source'], ''), f"{fl['type']:#04x}", e['type_name'],
                        fmt_flags(fl['flags'], FLAG_NAMES), fmt_flags(fl['req'], REQ_NAMES)]
                       + [fl[n] for n, *_ in FIELDS if n not in ('type', 'flags', 'req')]
                       + [' '.join(sorted(e['differs'])), e['row']])
    with open(os.path.join(a.out, 'items_differences.csv'), 'w', encoding='utf-8-sig', newline='') as f:
        w = csv.writer(f)
        w.writerow(['id', 'name', 'disc', 'its record', 'field', 'value used (source)', "the disc's value", 'kind'])
        for e in rows:
            for t, dd in sorted(e['differs'].items()):
                kind = classify_diff(dd)
                for k, (x, y) in dd.items():
                    w.writerow([e['hex'], e['names'].get(e['source'], ''), t, f"{e['present'][t][0]:#05x}", k, x, y, kind])
    with open(os.path.join(a.out, 'items_remap.csv'), 'w', encoding='utf-8-sig', newline='') as f:
        w = csv.writer(f)
        w.writerow(['disc', 'its id', 'merged id', 'how', 'name on the disc'])
        cls, _ = classify(reg, discs)
        for t in ('S1', 'S2', 'PD'):
            for i, (k, m) in sorted(cls[t].items()):
                if k == 'same' and m == i: continue
                w.writerow([t, f'{i:#05x}', '' if m is None else f'{m:#05x}', k, discs[t].names[i]])
    print('wrote', a.out, ':', len(rows), 'items;', len(problems), 'problems')
    for p in problems: print('PROBLEM', p)


def classify_diff(dd):
    """a short label for how a disc's row differs (the kinds docs/REGISTRY.md discusses)"""
    keys = set(dd)
    if keys == {'flags'} and all((x ^ y) == 0x80 for x, y in dd.values()): return 'depot byte counter flag 0x80 (S3 only)'
    mods = {k for k in keys if k.startswith('mod')}
    if mods and keys == mods: return 'stat modifiers (S1: counter, effect 20)'
    return 'values'


def cmd_propose(a):
    reg = load_registry(); discs = read_discs(reg)
    cls, problems = classify(reg, discs)
    nxt = max([h(it['id']) for it in reg['items']] + [h(r['last']) for r in reg['ranges'] if r['from'] == 'S3']) + 1
    for t in ('PD', 'S1', 'S2'):
        for i, (k, m) in sorted(cls[t].items()):
            if k == 'own' and m is None:
                print(f'{{"id": "0x{nxt:03X}", "key": "", "from": "{t}", "record": "0x{i:03X}"}},   # {discs[t].names[i]}')
                nxt += 1
    for p in problems: print('#', p)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sp = ap.add_subparsers(dest='cmd', required=True)
    c = sp.add_parser('check'); c.add_argument('--update', action='store_true')
    f = sp.add_parser('full'); f.add_argument('--out', default=WORK)
    sp.add_parser('propose')
    a = ap.parse_args()
    return {'check': cmd_check, 'full': cmd_full, 'propose': cmd_propose}[a.cmd](a)


if __name__ == '__main__':
    sys.exit(main() or 0)
