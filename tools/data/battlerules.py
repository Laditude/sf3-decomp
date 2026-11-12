"""The battle files' rule tables (docs/DATA_TABLES.md §9d): terrain costs and land effects by movement type, the AI's
per-movement-type target lists, the map objects' lists by front and the monster sets a battle adds, as data tables
(tools/data/common.py: per disc, raw values, the round trip; the placement tables are tools/data/battles.py).

S2, S3 and PD battle files carry the rules in their own data, read by header hooks that are the same code in every
file (decomp/s3/scenes/lib_battle1.c): slot 37 a unit's terrain costs and slot 38 its land effect from one table, 16
bytes per movement type (unit record +0x51; low nibble the cost / 32, high nibble the land-effect class, 0xFF
impassable); slot 39 a tied target's rank from a list per movement type and slot 40 a score bonus from a row per
movement type (each slot reads an array of 16 pointers, one per movement type). S1 keeps the same rules once, in X012
(0x06070F4C = slot 37, 0x06071048 = 39, 0x060710A8 = 40; its slot-40 lists are key / value pairs by class). Each table
is found from the literal its hook loads (S1: X012's functions); a file whose hook reads no table (S3 X1BTL330-339,
PD X1BTLP05: slot 37 is the scene's own code) has no terrain rows (its unread copy stays as the disc has it).

Slot 32 (S2, S3, PD) points at four words, one per front (game state +0x101), each 0 or an actor list (the actors
table's records: X007 0x0605B67C places them) -> battle_objects. Slot 42 (S3, PD) is code: the scene's units for
X007's list; the ids with bit 12 set (0x1000 | id) are monster sets loaded beside the sheet in mode 4
(ENGINE_NOTES.md "Monster sets beside the sheet"); they are 16-bit literals of that function -> battle_extra_sets.

Every table keeps its place: the writers take the places from the manifests (Work/data/<disc>/battle_rules/
manifests/<FILE>.json, written when the tables are read) and patch the original file."""
import os, sys, struct, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Table, Patch, info, number, TAGS, WORK_DATA, MOVEMENT     # noqa: E402
import manifest                                                                    # noqa: E402
import scenefiles as sf                                                            # noqa: E402
from scenefiles import X, U, hx, u32, u16                                          # noqa: E402

S1_X012 = dict(name='X012.BIN', base=0x06070000, terrain=0x06070F4C, ranks=0x06071048, bonus=0x060710A8)
SLOTS = dict(terrain=37, effect=38, ranks=39, bonus=40, objects=32, sets=42)
TYPES = 16                          # the pointer arrays' entries (movement types)


def leaf_lits(x, base, a, maxn=256):
    """the words a small function loads with mov.l @(disp,PC) up to its first rts"""
    o, out = a - base, []
    for _ in range(maxn):
        if not 0 <= o <= len(x) - 2: break
        w = u16(x, o)
        if w & 0xF000 == 0xD000:
            la = (o & ~3) + 4 + (w & 0xFF) * 4
            if la + 4 <= len(x): out.append(u32(x, la))
        if w == 0x000B: break
        o += 2
    return out


def mdir(tag): return os.path.join(WORK_DATA, tag, 'battle_rules')


def stub(x, k):
    """the target of header slot k's jump stub, or None"""
    return u32(x, 12 * k + 8) if 12 * k + 12 <= len(x) and u32(x, 12 * k) == sf.STUB else None


def rules_of(x, base, f37, f39, f40):
    """{terrain: {at, rows} or None, ranks, bonus, lists: [{at, size, kinds}]} from the three hooks' literals"""
    inside = lambda v: base <= v < base + len(x)
    # the table: the hook's in-file literal past its code (S1's X012 functions also load the attribute getter's address)
    one = lambda a: max((v for v in leaf_lits(x, base, a) if inside(v) and v > a), default=None) if a else None
    t, r, b = one(f37), one(f39), one(f40)
    if r is None or b is None: return None
    ptr = lambda a: [u32(x, a - base + 4 * k) for k in range(TYPES)]
    pr, pb = ptr(r), ptr(b)
    if not all(inside(v) for v in pr + pb): return None
    kinds = collections.defaultdict(set)
    for v in pr: kinds[v].add('rank')
    for v in pb: kinds[v].add('bonus')
    bounds = sorted(set(kinds) | {r, b} | ({t} if t else set()) | {base + len(x)})
    lists = [dict(at=a, size=bounds[bounds.index(a) + 1] - a, kinds=' '.join(sorted(kinds[a]))) for a in sorted(kinds)]
    out = dict(ranks=r, bonus=b, lists=lists, terrain=None)
    if t:
        first = min(set(kinds) | {r, b})
        n, rest = divmod(first - t, 16)
        if first > t and not rest and 1 <= n <= TYPES: out['terrain'] = dict(at=t, rows=n)
    return out


def sets_of(d, name, x, base, entry):
    """[{site, value, loads}] the 16-bit literals with bit 12 set (0x1000-0x1FFF) the function at entry loads"""
    sf.tool_paths()
    from x1scan import Scene
    from disasm import decode
    try: m = Scene(x, base, name).m
    except Exception: return []
    fn = m.funcs.get(entry)
    if not fn: return []
    allloads = collections.Counter()
    for f in m.funcs.values():
        for pc in f['code']:
            i = decode(m.w(pc), pc)
            if i.lit is not None and i.litsize == 2: allloads[i.lit] += 1
    out = {}
    for pc in sorted(fn['code']):
        i = decode(m.w(pc), pc)
        if i.lit is None or i.litsize != 2 or not m.inside(i.lit): continue
        v = u16(x, i.lit - base)
        if v & 0xF000 == 0x1000: out.setdefault(i.lit, dict(site=i.lit, value=v, loads=[]))['loads'].append(pc)
    for s in out.values(): s['shared'] = allloads[s['site']] > len(s['loads'])
    return list(out.values())


_DONE = {}


def found(d):
    """{file: its rules} (the manifests written once per disc)"""
    if d.tag in _DONE: return _DONE[d.tag]
    out = collections.OrderedDict()
    problems = []
    if d.tag == 'S1':
        g = S1_X012
        if d.has(g['name']):
            x = d.read(g['name'])
            r = rules_of(x, g['base'], g['terrain'], g['ranks'], g['bonus'])
            if r: out[g['name']] = dict(r, base=g['base'], objects=None, sets=[])
            else: problems.append('S1 X012: the terrain rules are not where the notes say')
    for f in sf.scan(d).kind_files('battle'):
        if f['layout'] != 'S3': continue
        name, base = f['name'], f['base']
        x = d.read(name)
        r = rules_of(x, base, stub(x, 37), stub(x, 39), stub(x, 40))
        if r is None:
            problems.append(f'{name}: slots 39 / 40 read no pointer arrays'); continue
        if r['terrain'] is None and stub(x, 37) and any(base <= v < base + len(x) for v in leaf_lits(x, base, stub(x, 37))):
            problems.append(f'{name}: slot 37 reads a table the scan does not take')
        hdr = sf.header(x, base)
        r['objects'] = u32(x, 12 * 32) if len(hdr) > 32 and hdr[32] == 'D' else None
        r['sets'] = sets_of(d, name, x, base, stub(x, 42)) if len(hdr) > 42 and hdr[42] == 'S' else []
        out[name] = dict(r, base=base)
    os.makedirs(mdir(d.tag), exist_ok=True)
    for name, r in out.items(): manifest.write(manifest.path(mdir(d.tag), name), r)
    with open(os.path.join(mdir(d.tag), 'problems.txt'), 'w', encoding='utf-8', newline='\n') as fo:
        fo.write(''.join(p + '\n' for p in problems))
    _DONE[d.tag] = out
    return out


def manifests(tag):
    m = manifest.all_in(mdir(tag))
    if not m: raise ValueError(f'{mdir(tag)}: no manifests (read the battle rules first)')
    return m


def groups(rows, keys):
    g = collections.OrderedDict()
    for r in rows: g.setdefault(tuple(str(r[k]).strip() for k in keys[:1]), []).append(r)
    return g


def byte_list(s, size, what):
    """space-separated hex bytes -> exactly size bytes (zeros after a shorter list)"""
    v = [int(t, 16) for t in (s or '').split()]
    if any(not 0 <= k <= 255 for k in v): raise ValueError(f'{what}: a value outside 00-FF')
    if len(v) > size: raise ValueError(f'{what}: {len(v)} bytes, the list has room for {size}')
    return bytes(v) + bytes(size - len(v))


# ----------------------------------------------------------------------------------------------- the tables
TERW = 'the terrain table (header slots 37 / 38: lib_battle1.c sc_terrain_costs, sc_land_effect; S1 X012 0x0607B65C)'


class Terrain(Table):
    name = 'battle_terrain'
    merge = 'stack'
    doc = 'terrain costs and land effects by movement type: a byte per terrain'

    def columns(self, tag=None):
        return [Col('file', 'text', 0, desc='the battle file (S1: X012.BIN, its one table for every battle)'),
                U('type', 1, desc='the movement type (unit record +0x51)'),
                info('movement', 'the movement type\'s name (common.MOVEMENT)')] + \
               [X(f't{k}', 1, desc=f'terrain {k}: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, '
                  'else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others',
                  where=TERW + f' +{k}') for k in range(16)]

    def available(self, d): return any(r.get('terrain') for r in found(d).values())

    def read(self, d):
        rows = []
        for name, r in found(d).items():
            if not r.get('terrain'): continue
            x, o = d.read(name), r['terrain']['at'] - r['base']
            for t in range(r['terrain']['rows']):
                row = dict(file=name, type=t, movement=MOVEMENT.get(t, ''))
                row.update({f't{k}': f'0x{x[o + 16 * t + k]:02X}' for k in range(16)})
                rows.append(row)
        return rows

    def write(self, d, rows):
        g, out = groups(rows, ('file',)), []
        for name, r in manifests(d.tag).items():
            if not r.get('terrain'): continue
            rs = sf.ordered(g.pop((name,), []), 'type')
            n = r['terrain']['rows']
            if len(rs) != n: raise ValueError(f'battle_terrain {name}: {len(rs)} rows, the table has {n} movement types')
            data = bytes(number(row[f't{k}']) for row in rs for k in range(16))
            out.append(Patch(name, r['terrain']['at'] - r['base'], data))
        if g: raise ValueError(f'battle_terrain: no table in {list(g)[:3]}')
        return out


LW = 'header slots 39 / 40 (lib_battle1.c sc_target_rank, sc_score_bonus; S1 X012 0x06071048, 0x060710A8)'


class TypeLists(Table):
    name = 'battle_type_lists'
    merge = 'stack'
    doc = 'the AI\'s lists by movement type: the rank list and the bonus list each type reads'

    def columns(self, tag=None):
        return [Col('file', 'text', 0, desc='the battle file (S1: X012.BIN)'),
                U('type', 1, desc='the movement type (unit record +0x51)'),
                info('movement', 'the movement type\'s name (common.MOVEMENT)'),
                X('rank_list', 4, desc='its rank list (battle_lists): slot 39 gives a tied target its place in the first 40 '
                  'bytes (0 when not there)', where=LW + ': the first array', width=8),
                X('bonus_list', 4, desc='its bonus list (battle_lists): slot 40 adds the byte for a character victim (S2, S3, '
                  'PD: a byte per character id; S1: key / value pairs by class)', where=LW + ': the second array', width=8)]

    def available(self, d): return bool(found(d))

    def read(self, d):
        rows = []
        for name, r in found(d).items():
            x, b = d.read(name), r['base']
            for t in range(TYPES):
                rows.append(dict(file=name, type=t, movement=MOVEMENT.get(t, ''), rank_list=hx(u32(x, r['ranks'] - b + 4 * t)),
                                 bonus_list=hx(u32(x, r['bonus'] - b + 4 * t))))
        return rows

    def write(self, d, rows):
        g, out = groups(rows, ('file',)), []
        for name, r in manifests(d.tag).items():
            rs = sf.ordered(g.pop((name,), []), 'type')
            if len(rs) != TYPES: raise ValueError(f'battle_type_lists {name}: the {TYPES} movement types are needed')
            for col, at in (('rank_list', r['ranks']), ('bonus_list', r['bonus'])):
                out.append(Patch(name, at - r['base'], b''.join(struct.pack('>I', number(row[col])) for row in rs)))
        if g: raise ValueError(f'battle_type_lists: no table in {list(g)[:3]}')
        return out


class Lists(Table):
    name = 'battle_lists'
    merge = 'stack'
    doc = 'the AI\'s rank and bonus lists (their bytes)'

    def columns(self, tag=None):
        return [Col('file', 'text', 0, desc='the battle file (S1: X012.BIN)'),
                X('list', 4, desc='the list\'s address (battle_type_lists names it)', width=8),
                info('kinds', 'rank (slot 39) and / or bonus (slot 40): what battle_type_lists uses it as'),
                info('size', 'its bytes (up to the next list or table)'),
                Col('values', 'text', 0, desc='its bytes in hex, space-separated (a rank list: unit ids, 0 after the end; a '
                    'bonus list: S2, S3, PD a byte per character id, S1 class / value pairs ended by 0xFF 0xFF); shorter '
                    'is filled with zeros', where=LW)]

    def available(self, d): return bool(found(d))

    def read(self, d):
        rows = []
        for name, r in found(d).items():
            x, b = d.read(name), r['base']
            for l in r['lists']:
                rows.append(dict(file=name, list=hx(l['at']), kinds=l['kinds'], size=l['size'],
                                 values=' '.join(f'{v:02X}' for v in x[l['at'] - b:l['at'] - b + l['size']])))
        return rows

    def write(self, d, rows):
        g = {(str(r['file']).strip(), number(r['list'])): r for r in rows}
        out = []
        for name, r in manifests(d.tag).items():
            for l in r['lists']:
                row = g.pop((name, l['at']), None)
                if row is None: raise ValueError(f'battle_lists: {name} {hx(l["at"])} missing')
                out.append(Patch(name, l['at'] - r['base'], byte_list(row['values'], l['size'], f'{name} {hx(l["at"])}')))
        if g: raise ValueError(f'battle_lists: no such list {list(g)[:3]}')
        return out


OW = 'header slot 32 (+0x180): four words by front (X007 0x06055114 statics_create)'


class Objects(Table):
    name = 'battle_objects'
    merge = 'stack'
    doc = 'the map objects\' list for each front (the lists themselves are rows of actors)'

    def columns(self, tag=None):
        return [Col('file', 'text', 0, desc='the battle file'), U('front', 1, desc='the front (1-4: game state +0x101)'),
                X('list', 4, desc='its objects: an actor list (actors, source "map objects"), 0 none', where=OW, width=8)]

    def available(self, d): return any(r.get('objects') for r in found(d).values())

    def read(self, d):
        rows = []
        for name, r in found(d).items():
            if not r.get('objects'): continue
            x = d.read(name)
            rows += [dict(file=name, front=k + 1, list=hx(u32(x, r['objects'] - r['base'] + 4 * k))) for k in range(4)]
        return rows

    def write(self, d, rows):
        g, out = groups(rows, ('file',)), []
        for name, r in manifests(d.tag).items():
            if not r.get('objects'): continue
            rs = g.pop((name,), [])
            if sorted(number(x['front']) for x in rs) != [1, 2, 3, 4]: raise ValueError(f'battle_objects {name}: fronts 1-4 needed')
            rs = sorted(rs, key=lambda x: number(x['front']))
            out.append(Patch(name, r['objects'] - r['base'], b''.join(struct.pack('>I', number(x['list'])) for x in rs)))
        if g: raise ValueError(f'battle_objects: no slot 32 in {list(g)[:3]}')
        return out


class ExtraSets(Table):
    name = 'battle_extra_sets'
    merge = 'stack'
    doc = 'the monster sets a battle\'s slot-42 hook adds (code literals)'

    def columns(self, tag=None):
        return [Col('file', 'text', 0, desc='the battle file'),
                X('site', 4, desc='the literal\'s address (a 16-bit pool word of the slot-42 function)', width=8),
                X('value', 2, desc='0x1000 | the id of a monster set loaded beside the sheet when the scene row\'s mode is 4 '
                  '(X007 0x06054A30)', where='header slot 42 (the scene\'s units for X007\'s list): its pool word', width=4),
                info('loads', 'the instructions that load it (another load elsewhere: "shared")')]

    def available(self, d): return any(r.get('sets') for r in found(d).values())

    def read(self, d):
        return [dict(file=name, site=hx(s['site']), value=f'0x{s["value"]:04X}',
                     loads=' '.join(hx(p) for p in s['loads']) + (' shared' if s['shared'] else ''))
                for name, r in found(d).items() for s in r.get('sets', [])]

    def write(self, d, rows):
        g = {(str(r['file']).strip(), number(r['site'])): r for r in rows}
        out = []
        for name, r in manifests(d.tag).items():
            for s in r.get('sets', []):
                row = g.pop((name, s['site']), None)
                if row is None: raise ValueError(f'battle_extra_sets: {name} {hx(s["site"])} missing')
                v = number(row['value'])
                if not 0 <= v <= 0xFFFF: raise ValueError(f'battle_extra_sets {name}: {v:#x} is no 16-bit value')
                out.append(Patch(name, s['site'] - r['base'], struct.pack('>H', v)))
        if g: raise ValueError(f'battle_extra_sets: no such literal {list(g)[:3]}')
        return out


TABLES = [Terrain(), TypeLists(), Lists(), Objects(), ExtraSets()]
NATURAL = dict(battle_terrain=('file', 'type'), battle_type_lists=('file', 'type'), battle_lists=('file', 'list'),
               battle_objects=('file', 'front'), battle_extra_sets=('file', 'site'))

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
        with open(os.path.join(mdir(tag), 'problems.txt'), encoding='utf-8') as fi:
            for p in fi: print('  ', p.rstrip())
