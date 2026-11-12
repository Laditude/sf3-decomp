"""The scene objects (docs/DATA_TABLES.md §9d): the props a scene file places from the map's scenery records, as data
tables (tools/data/common.py: per disc, raw values, the round trip).

Every scene file (S1, S2, S3, PD) carries the library's object code (decomp/s3/scenes/lib_objects.c, lib_field1.c).
The scene's start passes an array of 20-byte entries {u32 places, u32 objs, s32 x, y, z (16.16)}, ended by places 0,
to sc_lists_start; each places list is 8-byte records {s16 record (a scenery record of the map, 0x2000 | n the
second table; -2 a free object at the entry's place; -1 ends), s8 parent (-1 none, else a place of the same list; its
record -2: the entry's place), u8 kind (1 a model object, else an X005 object), u32 script (an X005 object's +0)}. objs is the
places' work area (56 bytes each) in the scene's memory past the file: a list can't get more places than it has.

The lists are found from the calls of the file's sc_lists_start (the function whose literals are the scenery tables'
0x0029210C and 0x060A000C; the scene's setup that loads them too passes no list); a call whose r4 the scan does not
resolve is named in Work/data/<disc>/scene_objects/problems.txt. The manifests (scene_objects/manifests/<FILE>.json)
keep each list's place and room; the writers patch the original file."""
import os, sys, struct, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Table, Layout, Field, Patch, info, number, TAGS, WORK_DATA   # noqa: E402
import manifest                                                                     # noqa: E402
import scenefiles as sf                                                             # noqa: E402
from scenefiles import X, S, U, Fix, hx, u32, s16                                   # noqa: E402
from battlerules import leaf_lits                                                   # noqa: E402

SCENERY = (0x0029210C, 0x060A000C)       # the scenery tables sc_lists_start reads (streamed map / copied map)
LIST_END = bytes(20)
PLACE_END = b'\xFF\xFF' + bytes(6)


def mdir(tag): return os.path.join(WORK_DATA, tag, 'scene_objects')


def parse(x, base, a):
    """(the entries' array {at, size, entries}, {places address: count}) of a well-formed object list at a, or None"""
    inside = lambda v, n=0: base <= v and v + n <= base + len(x)
    o, n, places = a - base, 0, {}
    while True:
        if not inside(base + o, 20): return None
        p = u32(x, o)
        if p == 0:
            if x[o:o + 20] != LIST_END: return None
            break
        if not inside(p, 8) or p & 1: return None
        if p not in places:
            q, k = p - base, 0
            while True:
                if q + 8 > len(x): return None
                if s16(x, q) == -1:
                    if x[q:q + 8] != PLACE_END: return None
                    break
                q += 8; k += 1
            places[p] = k
        o += 20; n += 1
    return dict(at=a, size=20 * (n + 1), entries=n), places


def scan_file(d, name, f):
    """{lists: [...], places: [...]}, [the unresolved calls' pcs]"""
    x, base = d.read(name), f['base']
    if struct.pack('>I', SCENERY[0]) not in x: return None, []
    inside = lambda v: isinstance(v, int) and base <= v < base + len(x)
    cs = sf.call_sites(d, name, base)
    cand = {}
    for c in cs:
        t = c['target']
        if inside(t) and t not in cand:
            L = leaf_lits(x, base, t)
            cand[t] = all(v in L for v in SCENERY)
    lists, places, starters = {}, {}, set()
    for c in cs:
        if not cand.get(c['target']) or not inside(c['regs'].get('r4')): continue
        got = parse(x, base, c['regs']['r4'])
        if not got: continue
        lst, pl = got
        lists.setdefault(lst['at'], lst)
        for p, k in pl.items(): places.setdefault(p, dict(at=p, size=8 * (k + 1), count=k))
        starters.add(c['target'])
    # unresolved: calls of the starter without a known r4; in a file with no list found, of any candidate (the starter
    # or the setup that calls it: the scan can't tell them apart there)
    un = [c['pc'] for c in cs if not isinstance(c['regs'].get('r4'), int)
          and (c['target'] in starters or not starters and cand.get(c['target']))]
    if not lists: return None, un
    return dict(base=base, lists=sorted(lists.values(), key=lambda v: v['at']),
                places=sorted(places.values(), key=lambda v: v['at'])), un


_DONE = {}


def found(d):
    """{file: {base, lists, places}} (manifests written once per disc)"""
    if d.tag in _DONE: return _DONE[d.tag]
    out, problems = collections.OrderedDict(), []
    for name, f in sf.scan(d).files.items():
        got, un = scan_file(d, name, f)
        problems += [f'{name}: sc_lists_start (or the setup calling it) called at {pc:#010x} with an r4 the scan does not '
                     f'resolve' + ('' if got else ' (no list found in the file)') for pc in un]
        if got: out[name] = got
    os.makedirs(mdir(d.tag), exist_ok=True)
    for name, m in out.items(): manifest.write(manifest.path(mdir(d.tag), name), m)
    with open(os.path.join(mdir(d.tag), 'problems.txt'), 'w', encoding='utf-8', newline='\n') as fo:
        fo.write(''.join(p + '\n' for p in problems))
    _DONE[d.tag] = out
    return out


def manifests(tag):
    m = manifest.all_in(mdir(tag))
    if not m: raise ValueError(f'{mdir(tag)}: no manifests (read the scene objects first)')
    return m


LW = 'the scene\'s object lists (lib_objects.c sc_lists_start: an argument of the scene\'s start)'
PW = 'a list\'s places (lib_field1.c sc_objs_spawn)'


class ObjectTable(Table):
    merge = 'stack'
    kind = ''              # the manifest's key
    keycol = ''
    end = b''

    def layout(self): raise NotImplementedError
    def lead(self): raise NotImplementedError

    def columns(self, tag=None): return self.lead() + self.layout().cols()
    def available(self, d): return bool(found(d))

    def read(self, d):
        rows, lay = [], self.layout()
        for name, m in found(d).items():
            x = d.read(name)
            for pl in m[self.kind]:
                o = pl['at'] - m['base']
                for i in range((pl['size'] - len(self.end)) // lay.size):
                    r = {'file': name, self.keycol: hx(pl['at']), 'index': i}
                    r.update(lay.unpack(x[o + lay.size * i:o + lay.size * (i + 1)]))
                    rows.append(r)
        return rows

    def check(self, name, pl, rows): pass

    def write(self, d, rows):
        lay, out = self.layout(), []
        g = sf.by_file(rows, ('file', self.keycol))
        g = {(k[0], number(k[1])): v for k, v in g.items()}
        for name, m in manifests(d.tag).items():
            for pl in m[self.kind]:
                rs = sf.ordered(g.pop((name, pl['at']), []), 'index')
                self.check(name, pl, rs)
                data = b''.join(lay.pack(r) for r in rs) + self.end
                out.append(sf.write_list(name, m['base'], pl, data, self.name))
        if g: raise ValueError(f'{self.name}: no such list: {list(g)[:3]}')
        return out


class Lists(ObjectTable):
    name = 'scene_object_lists'
    doc = 'a scene\'s object lists: each list\'s places, work area and place'
    kind, keycol, end = 'lists', 'list', LIST_END

    def lead(self):
        return [Col('file', 'text', 0, desc='the scene file (X1*.BIN)'),
                X('list', 4, desc='the array\'s address (in the scene\'s memory), as the scene passes it', width=8),
                U('index', 2, desc='the entry (0 first)')]

    def layout(self):
        return Layout(20, [
            Field(X('places', 4, 'its places (scene_objects; the same list may serve several entries)', LW + ' +0', 8), 0),
            Field(X('objs', 4, 'its objects\' work area: 56 bytes a place, in the scene\'s memory past the file', LW + ' +4', 8), 4),
            Field(Fix('x', 'the entry\'s place (16.16): where record 0xFFFE objects stand, the origin of a parent whose record is 0xFFFE', LW + ' +8'), 8),
            Field(Fix('y', 'height', LW + ' +12'), 12),
            Field(Fix('z', 'place', LW + ' +16'), 16)]).check()


class Objects(ObjectTable):
    name = 'scene_objects'
    doc = 'a scene object: the map\'s scenery record it takes over, its parent, kind and script'
    kind, keycol, end = 'places', 'places', PLACE_END

    def lead(self):
        return [Col('file', 'text', 0, desc='the scene file (X1*.BIN)'),
                X('places', 4, desc='the places list\'s address (scene_object_lists names it)', width=8),
                U('index', 2, desc='the place (0 first)')]

    def layout(self):
        return Layout(8, [
            Field(X('record', 2, 'the map\'s scenery record it takes (hidden in the map from then on; 0x2000 | n: the second '
                    'table), 0xFFFE a free object at the entry\'s place', PW + ' +0', 4), 0),
            Field(S('parent', 1, 'the place it hangs from (an index of this list; its record 0xFFFE: the entry\'s place), -1 none',
                    PW + ' +2'), 2),
            Field(U('kind', 1, '1 a model object (from the pool of 96), else an X005 object', PW + ' +3'), 3),
            Field(X('script', 4, 'an X005 object\'s script (+0; 0 none)', PW + ' +4', 8), 4)]).check()

    def check(self, name, pl, rows):
        if len(rows) > pl['count']:
            raise ValueError(f'scene_objects {name} {hx(pl["at"])}: {len(rows)} places, its work area holds {pl["count"]}')


TABLES = [Lists(), Objects()]
NATURAL = dict(scene_object_lists=('file', 'list', 'index'), scene_objects=('file', 'places', 'index'))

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
