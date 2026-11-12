"""The battle placement tables (docs/DATA_TABLES.md §9c, docs/BATTLE_TABLES.md): every battle scene file's units, AI
orders and triggers, regions, AI points, paths, spawn points and side masks, as data tables (tools/data/common.py;
the scene files' other tables: tools/data/scenefiles.py).

A battle file's header word P (slot 3, +0x24; S1 and X1BTL99 slot 2, +0x18) points at {Q, 0, spawn flags, attack
masks, support masks}: Q five table pointers (fronts 1-4, 5 the flag-0x244 alternate), the spawn flags five pointers
to byte arrays (one per spawn point), the masks u16[16] by side. A placement table (S3 layout 0x1022 bytes; S1 and
X1BTL99 72 slots, 0x142A):
  +0 s16 counts: slots, regions, points, paths, spawn points; +0x0A the 52-byte slots (S1 72);
  regions (S3 +0xA9A, S1 +0xEAA) 16 x 18; points 32 x 4; paths 32 x 22; spawn points 72 x 4; S3: 8 bytes, zero.
Rows are the entries below each count (what the engine reads). Everything else in a table (the slots, regions,
points, paths and spawn points past the counts: leftovers of earlier layouts, 0xFF fill) is kept in the file's
manifest (scenes/manifests/<FILE>.json "battle"), and the writers lay it back. Write battle_units before the AI
tables (a slot past the disc's count gets no AI until its order and trigger rows say so)."""
import os, sys, struct, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Table, Patch, info, number, TAGS          # noqa: E402
import scenefiles as sf                                           # noqa: E402
from scenefiles import X, S, U, hx, u32, s16                      # noqa: E402

LAY = dict(S3=dict(slots=52, reg=0xA9A, size=0x1022), S1=dict(slots=72, reg=0xEAA, size=0x142A))
SLOT = 0x34
POINTS, PATHS, SPAWNS = 0x120, 0x1A0, 0x460          # from the regions' start
W = 'the placement table (BATTLE_TABLES.md §1; X012 0x06075818 the slot, 0x06074EC0 deployment)'


def runs(buf, mask):
    """[[offset, hex]] of the nonzero bytes of buf where mask is set"""
    out, i = [], 0
    while i < len(buf):
        if not (mask[i] and buf[i]): i += 1; continue
        j = i
        while j < len(buf) and mask[j] and (buf[j] or any(mask[k] and buf[k] for k in range(j, min(j + 4, len(buf))))): j += 1
        out.append([i, bytes(buf[i:j]).hex()]); i = j
    return out


def unruns(rs, size):
    b = bytearray(size)
    for o, h in rs or []: v = bytes.fromhex(h); b[o:o + len(v)] = v
    return b


def ranges_patches(name, base_off, buf, ranges):
    """patches of buf over the given [start, end) ranges (adjacent ones joined)"""
    out = []
    for a, b in sorted(ranges):
        if out and out[-1][1] >= a: out[-1][1] = max(out[-1][1], b)
        else: out.append([a, b])
    return [Patch(name, base_off + a, bytes(buf[a:b])) for a, b in out]


def parse(d, f):
    """a battle file's structure: {layout, tables: {t: at}, sides: {attack, support}, spawn_flags: {t: {at, size}}}"""
    x, base = d.read(f['name']), f['base']
    lt = f['layout']
    L = LAY[lt]
    p = f['p'] - base
    q, z, sp, ma, ms = struct.unpack_from('>5I', x, p)
    tabs = {t + 1: u32(x, q - base + 4 * t) for t in range(5) if u32(x, q - base + 4 * t)}
    for t, a in tabs.items():
        if not base <= a <= base + len(x) - L['size'] or not 0 <= s16(x, a - base) <= L['slots']:
            raise ValueError(f'{f["name"]}: table {t} at {a:#x} is no placement table')
    spf = {t + 1: u32(x, sp - base + 4 * t) for t in range(5)} if sp else {}
    spf = {t: a for t, a in spf.items() if a}
    known = sorted({f['p'], q, sp, ma, ms} | set(tabs.values()) | set(spf.values()) | {base + len(x)})
    flags = {}
    for t, a in spf.items():
        nxt = min(k for k in known if k > a)
        flags[t] = dict(at=a, size=min(72, nxt - a))
    return dict(layout=lt, p=f['p'], tables={t: dict(at=a) for t, a in tabs.items()},
                sides=dict(attack=ma, support=ms), spawn_flags=flags, p4=z)


_DONE = {}


def battles(d):
    """{file: its battle structure} with each table's original counts and leftovers (the manifests written once)"""
    if d.tag in _DONE: return _DONE[d.tag]
    sc = sf.scan(d)
    out = collections.OrderedDict()
    for f in sc.kind_files('battle'):
        try: b = parse(d, f)
        except ValueError as e:
            sc.problems.append(str(e)); continue
        x, base = d.read(f['name']), f['base']
        L = LAY[b['layout']]
        for t, tb in b['tables'].items():
            o = tb['at'] - base
            blk = x[o:o + L['size']]
            n = [s16(blk, 2 * i) for i in range(5)]
            tb['count'] = n
            mask = bytearray(L['size'])
            R = L['reg']
            for i in range(n[0], L['slots']): mask[10 + SLOT * i:10 + SLOT * (i + 1)] = b'\x01' * SLOT
            for i in range(n[1], 16): mask[R + 18 * i:R + 18 * (i + 1)] = b'\x01' * 18
            for i in range(n[2], 32): mask[R + POINTS + 4 * i:R + POINTS + 4 * i + 4] = b'\x01' * 4
            for i in range(n[3], 32): mask[R + PATHS + 22 * i:R + PATHS + 22 * (i + 1)] = b'\x01' * 22
            for i in range(n[4], 72): mask[R + SPAWNS + 4 * i:R + SPAWNS + 4 * i + 4] = b'\x01' * 4
            tb['rest'] = runs(blk, mask)
            if t in b['spawn_flags']:
                s = b['spawn_flags'][t]
                fb = x[s['at'] - base:s['at'] - base + s['size']]
                s['rest'] = runs(fb, bytearray(min(n[4], s['size'])) + b'\x01' * (s['size'] - min(n[4], s['size'])))
        out[f['name']] = dict(b, base=base)
        sf.update_manifest(d.tag, f['name'], 'battle', dict(b, tables={str(k): v for k, v in b['tables'].items()},
                                                              spawn_flags={str(k): v for k, v in b['spawn_flags'].items()}))
    _DONE[d.tag] = out
    return out


def structures(d):
    """{file: battle structure} from the manifests (the writers' source)"""
    return {n: dict(m['battle'], base=m['base'], tables={int(k): v for k, v in m['battle']['tables'].items()},
                    spawn_flags={int(k): v for k, v in m['battle']['spawn_flags'].items()})
            for n, m in sf.manifests(d.tag).items() if m.get('battle')}


def lay(b): return LAY[b['layout']]


# ----------------------------------------------------------------------------------------------- the tables
class BattleTable(Table):
    merge = 'stack'
    idx = ''                         # the per-table index column
    natural = ()

    def lead(self):
        return [Col('file', 'text', 0, desc='the battle\'s scene file (X1*.BIN)'),
                U('table', 1, desc='the placement table: 1-4 the fronts (the active one: game state +0x101), 5 the '
                  'alternate layout under flag 0x244 (S3 X1BTL311)', where='P+0 (Q[table - 1])')]

    def available(self, d): return bool(battles(d))

    def groups(self, rows, keys=('file', 'table')):
        g = collections.defaultdict(list)
        for r in rows: g[(str(r['file']).strip(), number(r['table']))].append(r)
        return g


def put(buf, o, col, v):
    v = col.parse(v) if isinstance(v, str) else v
    if v is None: raise ValueError(f'{col.name}: empty')
    n = int(col.size)
    if not col.lo <= v <= col.hi: raise ValueError(f'{col.name}: {v} out of range')
    buf[o:o + n] = (v & ((1 << 8 * n) - 1)).to_bytes(n, 'big')


def get(buf, o, col):
    return col.fmt_value(int.from_bytes(buf[o:o + int(col.size)], 'big', signed=col.fmt == 's'))


UNIT_FIELDS = [
    (0, X('unit', 2, 'who: a monster id (its X019 record), or 0xFFFF a force member\'s place (filled in order), 0xFFFE a '
          'placeholder, 0xFFFD an override slot (front 4: the character id at +12, or the n-th monster), 0x5B a guest '
          '(character +12), 0x5F a barrel (side 9)', W + ' +0', 4)),
    (2, S('x', 2, 'the cell (0xFFFF in x: the slot unused)', W + ' +2')),
    (4, S('y', 2, 'the cell', W + ' +4')),
    (6, X('item', 2, 'the item it holds and drops (0 none; given to the unit at deployment, record +0x4A)', W + ' +6', 4)),
    (8, S('drop', 2, 'to record +0x4C: barrels 1 (it drops the item)', W + ' +8')),
    (10, S('group', 2, 'the reinforcement group: once one of a group arrives in a round only its group follows', W + ' +10')),
    (12, X('character', 1, 'the character of a 0x5B guest or 0xFFFD override slot', W + ' +12')),
    (13, X('arrival', 1, 'low 7 bits: how it arrives (0 at the start; 1 again after falling, up to `returns` times; 2 when '
           'its triggers fire; 3 both; 4 and 5 when the scene\'s hook 22 says); bit 7: placed near its arrival_mode\'s '
           'target, not on its own cell (X012 export 24, 0x060755A0)', W + ' +13')),
    (14, X('arrival_mode', 1, 'bits 5-7: the AI mode whose order target an arrival with bit 7 is placed near', W + ' +14')),
    (15, X('ai_mode', 1, 'low nibble: the AI mode at the start (0-3 its orders; 15 free attack) -> record +0x74', W + ' +15')),
    (16, X('facing', 1, 'bits 5-7 the facing (record +0x80 = n x 0x2000); bit 4 a boss (skipped by the default-target '
           'search)', W + ' +16')),
    (17, U('side', 1, 'the side (record +0x97; 0 an AI ally: +0x96 = 1); who fights whom: battle_sides', W + ' +17')),
    (18, U('returns', 1, 'how often an arrival kind 1 or 3 comes back after falling', W + ' +18')),
    (47, X('unused47', 1, '0 on every disc', W + ' +47')),
    (48, X('flags', 2, 'AI flags: 0x40 inert (no turns, not counted for victory), 0x100 a guest keeps its place, 0x1000 '
           'no full heal at deployment, 0x8 no moves until flag `param`, 0x2 never moves, 0x4 / 0x400 / 0x10 target '
           'preferences, 0x80, 0x200, 0x800, 0x2000, 0x4000 (BATTLE_TABLES.md "Slot flags")', W + ' +48', 4)),
    (50, X('param', 2, 'with flag 0x8 / 0x2000 the event flag that wakes it; with 0x10 / 0x400 the preferred target; '
           'barrels the "broken" flag; target byte 2\'s unit', W + ' +50', 4))]


class Units(BattleTable):
    name = 'battle_units'
    doc = 'who a battle places where: monsters, the force\'s places, guests'

    def columns(self, tag=None):
        return self.lead() + [U('slot', 1, desc='the slot (0 first; monster units are numbered 0x80 + their order across '
                                                  'fronts 1-4, guests 0x5B not counted)')] + \
            [c for _, c in UNIT_FIELDS][:1] + [info('unit_name', 'the monster\'s or character\'s name')] + \
            [c for _, c in UNIT_FIELDS][1:]

    def read(self, d):
        rows = []
        for name, b in battles(d).items():
            x = d.read(name)
            for t, tb in b['tables'].items():
                o = tb['at'] - b['base']
                for i in range(tb['count'][0]):
                    s = x[o + 10 + SLOT * i:o + 10 + SLOT * (i + 1)]
                    r = dict(file=name, table=t, slot=i)
                    for off, c in UNIT_FIELDS: r[c.name] = get(s, off, c)
                    u = s16(s, 0)
                    r['unit_name'] = (d.name('characters', s[12]) if u in (0x5B, -3) else 'force member' if u == -1
                                      else 'placeholder' if u == -2 else d.name('monsters', u) if u >= 0 else '')
                    rows.append(r)
        return rows

    def write(self, d, rows):
        g, out = self.groups(rows), []
        for name, b in structures(d).items():
            L = lay(b)
            for t, tb in b['tables'].items():
                tr = sf.ordered(g.pop((name, int(t)), []), 'slot')
                n, n0 = len(tr), tb['count'][0]
                if n > L['slots']: raise ValueError(f'{name} table {t}: {n} slots, the table holds {L["slots"]}')
                buf = unruns(tb['rest'], L['size'])
                buf[0:2] = struct.pack('>h', n)
                rg = [(0, 2)]
                for i, r in enumerate(tr):
                    so = 10 + SLOT * i
                    for off, c in UNIT_FIELDS: put(buf, so + off, c, r[c.name])
                    rg += [(so, so + 19), (so + 47, so + SLOT)]
                    if i >= n0:            # a new slot: no AI until its rows say so
                        buf[so + 19:so + 35] = b'\xFF' * 16; buf[so + 35:so + 47] = b'\xFF\xFF\x00' * 4
                        rg.append((so + 19, so + 47))
                rg += [(10 + SLOT * i, 10 + SLOT * (i + 1)) for i in range(n, L['slots'])]
                out += ranges_patches(name, tb['at'] - b['base'], buf, rg)
        if g: raise ValueError(f'{self.name}: no such table: {list(g)[:3]}')
        return out


class SlotPart(BattleTable):
    """a slot's 4 AI triggers or 4 AI orders: rows for the ones set"""
    part = 0; rec = 0; unset = b''; what = ''

    def fields(self): raise NotImplementedError

    def columns(self, tag=None):
        return self.lead() + [U('slot', 1, desc='the unit\'s slot (battle_units)'),
                              U(self.what, 1, desc=self.whatdesc)] + [c for _, c in self.fields()]

    def read(self, d):
        rows = []
        for name, b in battles(d).items():
            x = d.read(name)
            for t, tb in b['tables'].items():
                o = tb['at'] - b['base']
                for i in range(tb['count'][0]):
                    for k in range(4):
                        a = o + 10 + SLOT * i + self.part + self.rec * k
                        e = x[a:a + self.rec]
                        if e == self.unset: continue
                        r = {'file': name, 'table': t, 'slot': i, self.what: k}
                        for off, c in self.fields(): r[c.name] = get(e, off, c)
                        rows.append(r)
        return rows

    def write(self, d, rows):
        g, out = self.groups(rows), []
        for name, b in structures(d).items():
            for t, tb in b['tables'].items():
                tr = g.pop((name, int(t)), [])
                n0 = tb['count'][0]
                by = collections.defaultdict(dict)
                for r in tr:
                    i, k = number(r['slot']), number(r[self.what])
                    if not (0 <= k < 4 and 0 <= i < lay(b)['slots']): raise ValueError(f'{name} {t}: slot {i} {self.what} {k}')
                    if k in by[i]: raise ValueError(f'{name} table {t} slot {i}: {self.what} {k} twice')
                    by[i][k] = r
                buf, rg = bytearray(lay(b)['size']), []
                for i in sorted(set(range(n0)) | set(by)):
                    a = 10 + SLOT * i + self.part
                    for k in range(4):
                        e = bytearray(self.unset)
                        if k in by[i]:
                            for off, c in self.fields(): put(e, off, c, by[i][k][c.name])
                        buf[a + self.rec * k:a + self.rec * (k + 1)] = e
                    rg.append((a, a + 4 * self.rec))
                out += ranges_patches(name, tb['at'] - b['base'], buf, rg)
        if g: raise ValueError(f'{self.name}: no such table: {list(g)[:3]}')
        return out


TW = 'slot +19 + 4 k (X012 0x06076740 region_check, 0x060768D0)'


class Triggers(SlotPart):
    name = 'battle_ai_triggers'
    doc = 'what switches a unit\'s AI mode: a player\'s unit in a region'
    part, rec, unset, what = 19, 4, b'\xFF' * 4, 'trigger'
    whatdesc = 'the trigger (0-3; fired ones are kept in the AI word\'s bits 8-11)'

    def fields(self):
        return [(0, X('region', 1, 'low 7 bits: the region (battle_regions) a live side-0 unit must stand in; bit 7: '
                      'fires again each time the region is entered anew (0xFF none)', TW + ' +0')),
                (1, X('action', 1, 'low nibble the action (1: the param is the new mode, followed by ai_decide); 0x10 '
                      'switch to `mode`', TW + ' +1')),
                (2, X('param', 1, 'the action\'s value', TW + ' +2')),
                (3, X('mode', 1, 'the AI mode it switches to (0-3, 15)', TW + ' +3'))]


OW = 'slot +35 + 3 m (X012 0x06073954, ai_follow_order 0x060781CC)'


class Orders(SlotPart):
    name = 'battle_ai_orders'
    doc = 'where a unit goes in each AI mode'
    part, rec, unset, what = 35, 3, b'\xFF\xFF\x00', 'mode'
    whatdesc = 'the AI mode (0-3) whose order this is'

    def fields(self):
        return [(0, X('target', 1, 'the target byte: 0 the force leader\'s cell, 1 the unit\'s focus, 2 the unit in '
                      'param, 3-49 a character, 50-82 an AI point (battle_points, n - 50), 128-160 monster unit 0x80 + '
                      'n - 128, 192-224 a path (battle_paths, n - 192); 0xFF none (free attack)', OW + ' +0')),
                (1, X('p1', 1, 'high nibble: the next mode when done; bits 2-3 when it is done (8 on arrival, 4 when '
                      'the guarded monster fell, 0 never); bit 1 march (heads for the target itself)', OW + ' +1')),
                (2, U('p2', 1, 'how far from the target it may fight: 0 no limit, 1 within 2 cells (4 when hurt), 2 '
                      'within 4, 3 a move from it, 4 two moves', OW + ' +2'))]


class Entries(BattleTable):
    """regions, points, paths, spawn points: count k of the table header, entries of rec bytes at reg + start"""
    k = 0; start = 0; rec = 0; maxn = 0

    def fields(self): raise NotImplementedError

    def columns(self, tag=None):
        return self.lead() + [U(self.idx, 1, desc=self.idxdesc)] + [c for _, c in self.fields()]

    def extra(self, d, b, t, i, row, x): pass
    def put_extra(self, d, name, b, t, rows, out): pass

    def read(self, d):
        rows = []
        for name, b in battles(d).items():
            x = d.read(name)
            for t, tb in b['tables'].items():
                o = tb['at'] - b['base'] + lay(b)['reg'] + self.start
                for i in range(tb['count'][self.k]):
                    e = x[o + self.rec * i:o + self.rec * (i + 1)]
                    r = {'file': name, 'table': t, self.idx: i}
                    for off, c in self.fields(): r[c.name] = get(e, off, c)
                    self.extra(d, b, t, i, r, x)
                    rows.append(r)
        return rows

    def write(self, d, rows):
        g, out = self.groups(rows), []
        for name, b in structures(d).items():
            for t, tb in b['tables'].items():
                tr = sf.ordered(g.pop((name, int(t)), []), self.idx)
                if len(tr) > self.maxn: raise ValueError(f'{name} table {t}: {len(tr)} {self.idx}s, at most {self.maxn}')
                buf = unruns(tb['rest'], lay(b)['size'])
                buf[2 * self.k:2 * self.k + 2] = struct.pack('>h', len(tr))
                a = lay(b)['reg'] + self.start
                for i, r in enumerate(tr):
                    for off, c in self.fields(): put(buf, a + self.rec * i + off, c, r[c.name])
                out += ranges_patches(name, tb['at'] - b['base'], buf,
                                      [(2 * self.k, 2 * self.k + 2), (a, a + self.rec * self.maxn)])
                self.put_extra(d, name, b, t, tr, out)
        if g: raise ValueError(f'{self.name}: no such table: {list(g)[:3]}')
        return out


RW = 'regions (S3 table +0xA9A, S1 +0xEAA; X012 region_check 0x06076130)'


class Regions(Entries):
    name = 'battle_regions'
    doc = 'the map areas the AI triggers test (and region flags 0x200 + r: a player\'s unit stood there)'
    idx, idxdesc, k, start, rec, maxn = 'region', 'the region (0-15): AI triggers name it', 1, 0, 18, 16

    def fields(self):
        f = [(0, U('kind', 1, '3 a triangle (corners 1-3), else a quad of the four corners (X012 tests it as two '
                   'triangles; 4 on the discs)', RW + ' +0')),
             (1, U('unused', 1, '0 on every disc', RW + ' +1'))]
        for c in range(4):
            f += [(2 + 4 * c, S(f'x{c + 1}', 2, f'corner {c + 1}', RW)), (4 + 4 * c, S(f'y{c + 1}', 2, f'corner {c + 1}', RW))]
        return f


class Points(Entries):
    name = 'battle_points'
    doc = 'the AI points orders aim at'
    idx, idxdesc, k, start, rec, maxn = 'point', 'the point (0-31): order target 50 + n', 2, POINTS, 4, 32

    def fields(self):
        w = 'AI points (S3 table +0xBBA; X012 0x06073ACC)'
        return [(0, S('x', 2, 'the cell', w)), (2, S('y', 2, 'the cell', w))]


class Paths(Entries):
    name = 'battle_paths'
    doc = 'the routes orders follow'
    idx, idxdesc, k, start, rec, maxn = 'path', 'the path (0-31): order target 192 + n', 3, PATHS, 22, 32

    def fields(self):
        w = 'paths (S3 table +0xC3A; X012 0x0607AB88)'
        f = [(0, S('stop', 2, '1: the unit stops at the end; 0: back to the first point', w + ' +0')),
             (2, S('unused', 2, '-1 on every disc', w + ' +2')),
             (4, S('count', 2, 'how many of the four points it has', w + ' +4'))]
        for c in range(4):
            f += [(6 + 4 * c, S(f'x{c + 1}', 2, f'point {c + 1}', w)), (8 + 4 * c, S(f'y{c + 1}', 2, f'point {c + 1}', w))]
        return f


class Spawns(Entries):
    name = 'battle_spawns'
    doc = 'where units moved in from another front or held back appear (X012 export 25)'
    idx, idxdesc, k, start, rec, maxn = 'spawn', 'the spawn point (0-71)', 4, SPAWNS, 4, 72

    def fields(self):
        w = 'spawn points (S3 table +0xEFA; X012 export 25 0x06075D0C)'
        return [(0, S('x', 2, 'the cell', w)), (2, S('y', 2, 'the cell', w))]

    def columns(self, tag=None):
        return super().columns(tag) + [X('flag', 1, desc='who may appear there (P+8\'s byte array for the table; blank: '
                                         'the battle has none): low nibble a group, 0x20 any, 0x40 side-0 units, 0x80 others',
                                         where='P+8[table - 1][spawn]')]

    def extra(self, d, b, t, i, row, x):
        s = b['spawn_flags'].get(t)
        row['flag'] = f'0x{x[s["at"] - b["base"] + i]:02X}' if s and i < s['size'] else ''

    def put_extra(self, d, name, b, t, rows, out):
        s = b['spawn_flags'].get(t)
        if not s:
            if any((r.get('flag') or '').strip() for r in rows):
                raise ValueError(f'battle_spawns: the battle\'s table {t} has no spawn flags')
            return
        if len(rows) > s['size']: raise ValueError(f'battle_spawns: table {t} has spawn flags for {s["size"]} points')
        buf = unruns(s.get('rest'), s['size'])
        for i, r in enumerate(rows): buf[i] = number(r['flag'])
        out.append(Patch(name, s['at'] - b['base'], bytes(buf)))


class Sides(Table):
    name = 'battle_sides'
    merge = 'stack'
    doc = 'who fights whom: per side, the sides it doesn\'t attack and the sides it supports'

    def columns(self, tag=None):
        w = 'P+0x0C / P+0x10 u16[16] (X012 0x06074038, 0x06074058; BATTLE_TABLES.md §2)'
        return [Col('file', 'text', 0, desc='the battle\'s scene file'), U('side', 1, desc='the side (slot +17)'),
                X('no_attack', 2, desc='bit s: side s is not a target of this side (side 3 never is)', where=w, width=4),
                X('support', 2, desc='bit s: this side heals and buffs side s (its own always)', where=w, width=4)]

    def available(self, d): return bool(battles(d))

    def read(self, d):
        rows = []
        for name, b in battles(d).items():
            x = d.read(name)
            a, s = b['sides']['attack'] - b['base'], b['sides']['support'] - b['base']
            for i in range(16):
                rows.append(dict(file=name, side=i, no_attack=f'0x{struct.unpack_from(">H", x, a + 2 * i)[0]:04X}',
                                 support=f'0x{struct.unpack_from(">H", x, s + 2 * i)[0]:04X}'))
        return rows

    def write(self, d, rows):
        g, out = collections.defaultdict(list), []
        for r in rows: g[r['file'].strip()].append(r)
        for name, b in structures(d).items():
            rs = sf.ordered(g.pop(name, []), 'side')
            if len(rs) != 16: raise ValueError(f'{name}: battle_sides needs the 16 sides')
            for k in ('no_attack', 'support'):
                at = b['sides']['attack' if k == 'no_attack' else 'support'] - b['base']
                out.append(Patch(name, at, b''.join(struct.pack('>H', number(r[k])) for r in rs)))
        if g: raise ValueError(f'battle_sides: no battle {list(g)[:3]}')
        return out


TABLES = [Units(), Triggers(), Orders(), Regions(), Points(), Paths(), Spawns(), Sides()]
NATURAL = dict(battle_units=('file', 'table', 'slot'), battle_ai_triggers=('file', 'table', 'slot', 'trigger'),
               battle_ai_orders=('file', 'table', 'slot', 'mode'), battle_regions=('file', 'table', 'region'),
               battle_points=('file', 'table', 'point'), battle_paths=('file', 'table', 'path'),
               battle_spawns=('file', 'table', 'spawn'), battle_sides=('file', 'side'))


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
        for p in sf.scan(d).problems: print('  ', p)
