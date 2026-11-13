"""The blacksmith's material table (docs/DATA_TABLES.md §9h): what a mithril (or other material) forges, by weapon type, with
the chances and the price, as a data table (tools/data/common.py; per disc, the round trip).

The table is rows of 40 bytes ended by a row with key -1 (ENGINE_NOTES.md "The blacksmith, X027"):
  +0 s16 the material (item 101 Large Mithril, 102, 103, 286), +2 s16 the weapon type the row is for (the item's kind;
  0x81 = any), +4 eight {s16 weapon, s16 weight} pairs (a weapon 0 ends the list), +36 u32 the price in gold.
S3 and the PD: X027 (0x0607D830, file offset 0x5830; X027's TABLE_D968 at 0x0607CEE4 is a second copy) and X023's copy
(TABLE_D968 0x0607D968) hold 58 rows. S1 and S2 have no X027: the same table sits in the files that carry their forge
(S1 31 rows: X1MY_RM, X1MY_RM2, X1RINOIN; S2 33 rows: X023, X024 and the shop scenes, two copies in some). Every copy of
a disc is the same bytes; the writer writes them all. The row count is fixed (the rows keep their places).
The other table the forge's code reads, TABLE_E2A0 (12-byte rows keyed by item), is empty (-1) on every disc."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Table, Patch, info, number, TAGS, WORK_DATA        # noqa: E402
import manifest                                                           # noqa: E402

ROW = 40
PAIRS = 8
KEYS = (101, 102, 103, 286)
SIGNATURE = bytes.fromhex('0065000a006f0032')          # row 0 of every disc: material 101, type 10, weapon 111, weight 50
W = 'material table row (S3 X027 0x0607D830, 40 bytes)'


def s16(x, o): return struct.unpack('>h', x[o:o + 2])[0]


def mpath(tag): return manifest.path(os.path.join(WORK_DATA, tag, 'blacksmith'), 'materials')


def scan(d):
    """[(file, offset)] of every copy of the table in the disc's files, and its row count (each copy: rows with a known
    material key from the signature on, ended by a -1 row); copies must be the same bytes"""
    places, rows = [], None
    for name in sorted(d.files, key=lambda n: (n != 'X027.BIN', n)):
        if d.files[name].get('size', 0) < 0x1000: continue
        x = d.read(name)
        i = x.find(SIGNATURE)
        while i >= 0:
            n = 0
            while i + ROW * n + 2 <= len(x) and s16(x, i + ROW * n) in KEYS: n += 1
            if i + ROW * n + 2 <= len(x) and s16(x, i + ROW * n) == -1 and n >= 20:
                if rows is None: rows = n, x[i:i + ROW * n + 4]
                elif rows != (n, x[i:i + ROW * n + 4]): raise ValueError(f'{d.tag} {name} +{i:#x}: a copy differing from the first')
                places.append((name, i))
            i = x.find(SIGNATURE, i + 1)
    return places, (rows[0] if rows else 0)


def structure(d):
    places, n = scan(d)
    manifest.write(mpath(d.tag), dict(rows=n, copies=[dict(file=f, offset=o) for f, o in places]))
    return places, n


def hexlist(v): return ' '.join(f'0x{i:04X}' for i in v)


def parse(s): return [number(t) for t in (s or '').split()]


class Materials(Table):
    name = 'blacksmith_materials'
    key = ('row',)
    merge = 'stack'
    doc = 'what a material forges: per material and weapon type, the weapons that may come out, their weights and the price'

    def available(self, d): return bool(structure(d)[0])

    def columns(self, tag=None):
        return [Col('row', 'u', 0, stored=False, desc='the row (0 to the last; the rows keep their places)'),
                Col('material', 'x', 2, desc='the item put in (101 Large Mithril, 102, 103, 286): rows of one material follow each other', where=W + ' +0', width=4),
                info('material_name'),
                Col('weapon_type', 'x', 2, desc='the weapon type the row is for: the kind of the weapon or accessory the member wears (item row +2), or 0x81 for any', where=W + ' +2', width=4),
                info('type_name'),
                Col('weapons', 'text', 0, desc='the weapons the row can make, in order (item ids, space-separated, up to 8); the member must be able to equip them', where=W + ' +4, 8 pairs (weapon word)'),
                info('weapon_names'),
                Col('weights', 'text', 0, desc='each weapon\'s weight, in the same order (the chance is its weight over the sum)', where=W + ' +6, each pair\'s second word'),
                info('chances', 'each weapon\'s chance, weight over the row\'s sum (before the member\'s equip test drops some of them)'),
                Col('price', 'u', 4, desc='the gold the smith asks', where=W + ' +36', width=6)]

    def read(self, d):
        places, n = structure(d)
        f, o = places[0]
        x = d.read(f)
        rows = []
        for k in range(n):
            b = x[o + ROW * k:o + ROW * (k + 1)]
            key, typ = s16(b, 0), s16(b, 2)
            pairs = [(s16(b, 4 + 4 * j), s16(b, 6 + 4 * j)) for j in range(PAIRS)]
            n0 = next((j for j in range(PAIRS) if not pairs[j][0]), PAIRS)
            if any(p != (0, 0) for p in pairs[n0:]): raise ValueError(f'row {k}: weapons after a gap')
            used = pairs[:n0]
            tot = sum(p[1] for p in used) or 1
            rows.append(dict(row=k, material=f'0x{key & 0xFFFF:04X}', material_name=d.name('items', key & 0x1FF),
                             weapon_type=f'0x{typ & 0xFFFF:04X}', type_name=d.name('types', typ),
                             weapons=hexlist(p[0] for p in used), weapon_names=', '.join(d.name('items', p[0] & 0x1FF) for p in used),
                             weights=' '.join(str(p[1]) for p in used),
                             chances=' '.join(f'{100 * p[1] / tot:.1f}%' for p in used),
                             price=struct.unpack('>I', b[36:40])[0]))
        return rows

    def write(self, d, rows):
        m = manifest.read(mpath(d.tag))
        if len(rows) != m['rows']: raise ValueError(f'blacksmith_materials: {len(rows)} rows, the table has {m["rows"]} (rows keep their places)')
        data = b''
        for r in sorted(rows, key=lambda r: number(r['row'])):
            ws, gs = parse(r['weapons']), parse(r['weights'])
            if len(ws) != len(gs): raise ValueError(f'blacksmith_materials row {r["row"]}: {len(ws)} weapons, {len(gs)} weights')
            if len(ws) > PAIRS: raise ValueError(f'blacksmith_materials row {r["row"]}: {len(ws)} weapons, at most {PAIRS}')
            b = struct.pack('>hh', number(r['material']), number(r['weapon_type']))
            b += b''.join(struct.pack('>hh', w, g) for w, g in zip(ws, gs)) + bytes(4 * (PAIRS - len(ws)))
            data += b + struct.pack('>I', number(r['price']))
        data += struct.pack('>h', -1)                                 # (the end mark; the bytes after it stay)
        return [Patch(c['file'], c['offset'], data) for c in m['copies']]


TABLES = [Materials()]
NATURAL = dict(blacksmith_materials=('row',))
for _t in TABLES: type(_t).__doc__ = _t.doc


if __name__ == '__main__':
    from common import disc, round_trip, write_csv
    for tag in (sys.argv[1:] or TAGS):
        d = disc(tag)
        for t in TABLES:
            if not t.available(d): print(tag, t.name, 'not on this disc'); continue
            rows = t.read(d)
            ok, msg = round_trip(t, d, rows)
            print(tag, t.name, len(rows), 'OK' if ok else 'FAILS', msg)
