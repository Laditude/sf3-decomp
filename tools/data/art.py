"""The art mappings (docs/DATA_TABLES.md §9a): which picture, sprite sheet or model belongs to which character, tier,
NPC, monster, item or spell. Data tables like the others (tools/data/common.py: per disc, raw ids, the round trip;
tools/data/extract.py writes them, tools/data/merge.py merges them under the project's ids). A picture is named by its
asset: '<FILE>:<n>' (a KAO block, a FACE64 slot, an icon, a sprite sheet, a model's sub-model).

The tables' bytes in the modules hold more than the mapping: file ids, byte offsets, sectors and sizes. The writers work
those out from where the assets are (the KAO, ITEM_CG and sprite files as built: their blocks, pictures and sheets),
so moving a picture never needs a CSV edit; what is neither mapping nor derivable (the 'none' forms a few entries
use, row orders, S2's first model files) is kept in a machine file per table,
Work/data/<disc>/art/<table>.json, written when the table is read.

    python -I tools/data/art.py [TAG ...]      round trip of every table (needs Work/data/<disc>/sprites/manifests
                                               from tools/data/sprites.py for speed; it parses the files otherwise)"""
import os, sys, struct, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import (Col, Field, Layout, Table, ListTable, Patch, info, disc, number, round_trip, WORK_DATA,  # noqa
                    TAGS)
import manifest                                                                                          # noqa

ASSET = lambda name, desc, where='': Col(name, 'raw', 0, desc=desc + ' (an asset name, \'<FILE>:<n>\'; empty: none)',
                                          where=where)

# ------------------------------------------------------------------------------------------------ places (file offsets)
FACES_N = dict(S1=256, S2=256, S3=300, PD=300)                     # X022's face table: its last N x 12 bytes
NPC_FACES = dict(S1=(0x2A0C, 4), S2=(0x2D14, 4), S3=(0x33B0, 6), PD=(0x3460, 6))     # X002, -1 ended
PORTRAITS = dict(S1=[('X017.BIN', 0x5680), ('X008.BIN', 0x6B74), ('X032.BIN', 0x7F78)],
                 S2=[('X017.BIN', 0x58B0), ('X008.BIN', 0x6DCC), ('X025.BIN', 0x149C)],
                 S3=[('X017.BIN', 0x58C8), ('X008.BIN', 0x6E74), ('X025.BIN', 0x1894)],
                 PD=[('X017.BIN', 0x58D0), ('X008.BIN', 0x6E7C), ('X025.BIN', 0x1894)])
MONSTER_PORTRAITS = dict(S1=[('X017.BIN', 0x6680), ('X008.BIN', 0x7B74), ('X032.BIN', 0x8F78)],
                         S2=[('X017.BIN', 0x68B0), ('X008.BIN', 0x7DCC)],
                         S3=[('X017.BIN', 0x68C8), ('X008.BIN', 0x7E74)],
                         PD=[('X017.BIN', 0x68D0), ('X008.BIN', 0x7E7C)])
# sprite rows, 28 bytes: (module, offset, rows; -1: rows to a -1 end mark)
SPRITE_ROWS = dict(party=dict(S2=('X007.BIN', 0x7EAC, 38), S3=('X007.BIN', 0x8150, 60), PD=('X007.BIN', 0x8110, 60)),
                   field=dict(S2=('X022.BIN', 0x54E4, 20), S3=('X022.BIN', 0x5EE0, 60), PD=('X022.BIN', 0x5EE0, 60)),
                   leader=dict(S2=('X008.BIN', 0x6B84, -1), S3=('X008.BIN', 0x6BF4, -1), PD=('X008.BIN', 0x6BFC, -1)))
SPRITE_COLS = dict(party=('battle_sprite', 'hud_figure'), field=('field_sprite_small', 'field_sprite'),
                   leader=('walk_sprite_small', 'walk_sprite'))
FIGURES = dict(S2=('X007.BIN', 0x82D4), S3=('X007.BIN', 0x87E0), PD=('X007.BIN', 0x87A0))      # 192 x {sector, size}
MSPRITES = dict(S2=('X007.BIN', 0x85D4), S3=('X007.BIN', 0x8AE0), PD=('X007.BIN', 0x8AA0))
MONSTER_SETS = 192
# icon offsets: the items' (absolute) and the spells' (from the first spell icon), the copies in other modules
ITEM_ICONS = dict(S1=[('X011.BIN', 0x3960), ('X021.BIN', 0x1FD8)],
                  S2=[('X011.BIN', 0x3A78), ('X021.BIN', 0x20EC), ('X026.BIN', 0x5884)],
                  S3=[('X011.BIN', 0x3AAC), ('X021.BIN', 0x2124), ('X026.BIN', 0x5758)],
                  PD=[('X011.BIN', 0x3AB4), ('X021.BIN', 0x2124), ('X026.BIN', 0x24D4)])
SPELL_ICONS = dict(S1=[('X011.BIN', 0x3894), ('X021.BIN', 0x1F0C), ('X032.BIN', 0x7D00)],
                   S2=[('X011.BIN', 0x3984), ('X021.BIN', 0x1FF8), ('X026.BIN', 0x5790), ('X032.BIN', 0x82DC)],
                   S3=[('X011.BIN', 0x3980), ('X021.BIN', 0x1FF8), ('X026.BIN', 0x562C), ('X032.BIN', 0x8488)],
                   PD=[('X011.BIN', 0x3988), ('X021.BIN', 0x1FF8), ('X026.BIN', 0x23A8), ('X032.BIN', 0x8538)])
# combat models (X014)
PACKS = dict(S3=('X014.BIN', 0x12A00, 59), PD=('X014.BIN', 0x12AB4, 60))      # S3's row 59 would be the next table
SETS_S2 = ('X014.BIN', 0x125C4, 40)
FILES_S1 = ('X014.BIN', 0xF5A8, 21 * 8 + 145)
MONSTER_MODELS_S2 = ('X014.BIN', 0x12528)
NONE32 = 0xFFFFFFFF


def cname(d, c): return d.name('characters', c) if 0 <= c < 60 else ''


# ------------------------------------------------------------------------------------------------ where the assets are
class Assets:
    """per disc: the places of the pictures and sheets the tables point at, from the built files (default: the disc's
    own) or, for the sprite files, their manifests (Work/data/<disc>/sprites/manifests) when there"""
    def __init__(self, d, files=None, root=WORK_DATA):
        self.d, self.files, self.root = d, files or {}, root
        self._kao, self._icons, self._sheets = {}, {}, {}

    def data(self, name): return self.files.get(name) or self.d.read(name)
    def fid(self, name): return self.d.files[name]['dirindex']

    def kao(self, name):
        """[(offset, slot size)] of a KAO file's blocks"""
        if name not in self._kao:
            import lzss
            b = self.data(name); out, off = [], 0
            while off < len(b):
                _, end = lzss.decode(b, off); slot = (end - off + 0x7FF) // 0x800 * 0x800
                out.append((off, slot)); off += slot
            self._kao[name] = out
        return self._kao[name]

    def icons(self, name):
        if name not in self._icons:
            import icons
            self._icons[name] = icons.offsets(self.data(name))
        return self._icons[name]

    def sheets(self, name):
        """[(offset, size the rows count)] of a sprite file's sheets"""
        if name not in self._sheets:
            import sprites
            mp = manifest.path(os.path.join(self.root, self.d.tag, 'sprites'), name)
            if name not in self.files and os.path.exists(mp):
                self._sheets[name] = sprites.sheet_places(manifest.read(mp))
            else:
                self._sheets[name] = sprites.sheet_places(data=self.data(name))
        return self._sheets[name]

    def stride(self, name):
        """a model file's pack stride: its containers' spacing, or the file's length for one container"""
        mp = manifest.path(os.path.join(self.root, self.d.tag, 'models'), name)
        if name not in self.files and os.path.exists(mp):
            m = manifest.read(mp); offs = [c['offset'] for c in m.get('containers', [])]; n = m['length']
        else:
            import models
            b = self.data(name); offs = [c[0] for c in models.containers(b)] if len(b) >= 0x800 else []; n = len(b)
        return offs[1] - offs[0] if len(offs) > 1 else n

    def find(self, places, off):
        return next((k for k, p in enumerate(places) if p[0] == off), None)


_ASSETS = {}


def assets(d):
    if d.tag not in _ASSETS: _ASSETS[d.tag] = Assets(d)
    return _ASSETS[d.tag]


def asset_of(s, where, tag=None):
    """'<FILE>:<n>' (or '<disc>/<FILE>:<n>' as the merged tables write it: this disc's only; another disc's picture
    must be copied into this disc's file first, the builder's job) -> (FILE, n)"""
    s = (s or '').strip()
    if '/' in s:
        t, s = s.split('/', 1)
        if tag and t != tag: raise ValueError(f'{where}: {t}/{s} is another disc\'s asset')
    a = manifest.parse_asset(s)
    if a is None or a[1] is None: raise ValueError(f'{where}: {s!r} is no asset (\'<FILE>:<n>\')')
    return a


# ------------------------------------------------------------------------------------------------ the tables
class ArtTable(Table):
    """an art table: read() also writes its machine file (what is neither mapping nor derivable), write() reads it"""
    def ipath(self, d): return os.path.join(WORK_DATA, d.tag, 'art', self.name + '.json')
    def save(self, d, obj): manifest.write(self.ipath(d), obj)

    def load(self, d):
        p = self.ipath(d)
        if not os.path.exists(p): raise ValueError(f'{self.name}: {p} is missing (read the table first)')
        return manifest.read(p)

    def mod(self, d, f): return d.read(f)


FW = 'X022 face table (the module\'s last 300 x 12 bytes on S3 and the PD, 256 on S1 and S2; 0x060765B0 on S3): ' \
     '{KAO file id, the block\'s offset, its slot size}, worked out from the asset'


class DialogueFaces(ArtTable):
    name = 'dialogue_faces'
    key = ('face',)

    def columns(self, tag=None):
        return [Col('face', 'x', 2, desc='face id: a character\'s c + 60 x tier (S1, S2: one promotion), NPC faces above',
                    where='X022 say_face, X002 export 67 portrait_id', width=3),
                info('character'), info('tier'), info('character_name'),
                ASSET('portrait', 'the dialogue face: a KAO block (\'KAO005.DAT:1\')', FW)]

    def place(self, d):
        x = d.read('X022.BIN'); n = FACES_N[d.tag]
        return len(x) - 12 * n, n

    def read(self, d):
        a = assets(d); o, n = self.place(d); x = d.read('X022.BIN')
        rows, raw = [], {}
        for k in range(n):
            f, off, size = struct.unpack_from('>III', x, o + 12 * k)
            name = d.by_index.get(f) if f != NONE32 else None
            blk = a.find(a.kao(name), off) if name and name.startswith('KAO') else None
            port = ''
            if blk is not None and a.kao(name)[blk][1] == size: port = manifest.asset(name, blk)
            elif (f, off, size) != (NONE32, NONE32, NONE32): raw[str(k)] = [f, off, size]
            tiers = 3 if d.tag in ('S3', 'PD') else 2
            c, t = (k % 60, k // 60) if k < 60 * tiers else (None, None)
            rows.append(dict(face=f'0x{k:03X}', character='' if c is None else str(c), tier='' if t is None else str(t),
                             character_name=cname(d, c) if c is not None else '', portrait=port))
        self.save(d, dict(none='every face without a portrait is {-1, -1, -1} except these (face: [file, offset, size])',
                          raw=raw))
        return rows

    def write(self, d, rows):
        a = assets(d); o, n = self.place(d); raw = self.load(d)['raw']
        by = {number(r['face']): r for r in rows}
        if sorted(by) != list(range(n)): raise ValueError(f'{self.name}: faces 0..{n - 1} needed')
        out = bytearray()
        for k in range(n):
            p = by[k]['portrait']
            if p:
                f, blk = asset_of(p, f'{self.name} face {k:#x}')
                off, size = a.kao(f)[blk]
                out += struct.pack('>III', a.fid(f), off, size)
            else: out += struct.pack('>III', *raw.get(str(k), (NONE32,) * 3))
        return [Patch('X022.BIN', o, bytes(out))]

    def merged(self, m): return m.plain(self.name, self.key)


NW = 'X002 NPC face list (x002_portrait 0x0602B918: 0x0602D3B0 on S3, -1 ended)'


class NpcFaces(ListTable):
    name = 'npc_faces'
    key = ('key',)
    end = b'\xFF\xFF'

    def layout(self, d):
        c = lambda *a, **k: Col(*a, **k)
        w = 1 if d.tag in ('S1', 'S2') else 2
        return Layout(2 + 2 * w, [
            Field(c('key', 'x', 2, desc='the sprite\'s key (its sprite data +0x22: a room sprite code, a battle sprite '
                    '0xC8 + n, ...)', where=NW + ' +0', width=3), 0),
            Field(c('face', 'x', w, desc='its dialogue face (dialogue_faces)', where=NW + ' +2', width=3), 2),
            Field(c('face_b', 'x', w, desc='a second face (S3\'s portrait code reads only the first; on the discs the '
                    'two are equal or 0)', where=NW + f' +{2 + w}', width=3), 2 + w)]).check()

    def where(self, d): return [('X002.BIN', NPC_FACES[d.tag][0])]
    def merged(self, m): return m.plain(self.name, self.key)


PW = 'X017 FACE_OFF 0x0608D8C8 (S3) [file][character][tier] u32 byte offsets (copies X008, X025 / X032); x017_face_draw'
F64 = ('FACE64A', 'FACE64B', 'FACE64C', 'FACE64D')


class PortraitSlots(ArtTable):
    name = 'portrait_slots'
    key = ('row',)

    def columns(self, tag=None):
        return [Col('row', 'x', 2, desc='file x 64 + index: character c\'s status portrait is row (c / 20) x 64 + c '
                    '(FACE64A-C); the rows from 0xC0 are FACE64D\'s', width=3),
                info('file', 'the FACE64 file the row\'s offsets point into'), info('index'), info('character_name')] + \
            [Col(f'tier{t}', 'u', 1, desc=f'promotion tier {t}: the slot in the row\'s FACE64 file (empty: none)',
                 where=PW + f' +{4 * t}') for t in range(4)]

    def read(self, d):
        f0, o = PORTRAITS[d.tag][0]; x = d.read(f0); rows, raw = [], {}
        for i in range(256):
            f, k = divmod(i, 64)
            r = dict(row=f'0x{i:03X}', file=F64[f], index=str(k), character_name=cname(d, k))
            for t in range(4):
                v = struct.unpack_from('>I', x, o + 16 * i + 4 * t)[0]
                if v == NONE32: r[f'tier{t}'] = ''
                elif v % 0x2000 == 0: r[f'tier{t}'] = str(v // 0x2000)
                else: r[f'tier{t}'] = ''; raw[f'{i}.{t}'] = v
            rows.append(r)
        self.save(d, dict(none='an empty cell is -1, except these (row.tier: value)', raw=raw))
        return rows

    def write(self, d, rows):
        raw = self.load(d)['raw']; by = {number(r['row']): r for r in rows}
        if sorted(by) != list(range(256)): raise ValueError(f'{self.name}: rows 0..255 needed')
        vals = []
        for i in range(256):
            for t in range(4):
                s = by[i][f'tier{t}'].strip()
                vals.append(int(s) * 0x2000 if s else raw.get(f'{i}.{t}', NONE32))
        data = struct.pack('>1024I', *vals)
        return [Patch(f, o, data) for f, o in PORTRAITS[self.d_tag(d)]]

    def d_tag(self, d): return d.tag
    def merged(self, m): return m.plain(self.name, self.key)


MW = 'X017 NPC_FACES 0x0608E8C8 (S3; s16 classes, a group per FACE64M slot split by 999, -1 ended; copy in X008)'


class MonsterPortraits(Table):
    name = 'monster_portraits'
    key = ('slot',)

    def columns(self, tag=None):
        return [Col('slot', 'u', 1, desc='the FACE64M slot (portrait 0x80 | slot)', where=MW),
                Col('classes', 'raw', 0, desc='the monster classes (record +0x78) shown with it, space-separated hex',
                    where=MW), info('class_names')]

    def values(self, d):
        f, o = MONSTER_PORTRAITS[d.tag][0]; x = d.read(f); out = []
        while True:
            v = struct.unpack_from('>h', x, o)[0]; o += 2; out.append(v)
            if v == -1: return out

    def read(self, d):
        groups = [[]]
        for v in self.values(d)[:-1]:
            if v == 999: groups.append([])
            else: groups[-1].append(v)
        return [dict(slot=str(k), classes=' '.join(f'0x{v:02X}' for v in g),
                     class_names=', '.join(d.name('classes', v) for v in g)) for k, g in enumerate(groups)]

    def write(self, d, rows):
        by = {number(r['slot']): r for r in rows}
        if sorted(by) != list(range(len(by))): raise ValueError('monster_portraits: slots must run 0..n-1')
        vals = []
        for k in range(len(by)):
            if k: vals.append(999)
            vals += [number(v) for v in by[k]['classes'].split()]
        data = struct.pack(f'>{len(vals) + 1}h', *vals, -1)
        if len(data) > 2 * len(self.values(d)):
            raise ValueError(f'monster_portraits: {len(data)} bytes, the disc has room for {2 * len(self.values(d))}')
        return [Patch(f, o, data) for f, o in MONSTER_PORTRAITS[d.tag]]

    def merged(self, m): return m.plain(self.name, self.key)


SW = 'sprite rows, 28 bytes {s16 character, u16 file, per tier two {u16 sector, u16 size / 16}}: X007 0x0605C650 ' \
     '(party), X022 0x06075EE0 (field), X008 0x0605B0F4 (leaders) on S3; sector and size from the sheet'


class CharacterSprites(ArtTable):
    name = 'character_sprites'
    key = ('character', 'tier')

    def columns(self, tag=None):
        return ([Col('character', 'x', 1, desc='character id', ref='characters', width=2),
                 Col('tier', 'u', 1, desc='promotion tier (X002 export 37)'), info('character_name')] +
                [ASSET(c, d, SW) for c, d in (
                    ('battle_sprite', 'the battle map sprite set (party row, CBPnn sheet)'),
                    ('hud_figure', 'the combat HUD figure (party row, CBPnn sheet)'),
                    ('field_sprite_small', 'the small field set, variant 0 (field row, CBFnn sheet)'),
                    ('field_sprite', 'the full field set, variant 1 (field row, CBFnn sheet)'),
                    ('walk_sprite_small', 'the leader\'s first set (leader row, CBWnn sheet)'),
                    ('walk_sprite', 'the leader\'s field-walk set (leader row, CBWnn sheet; x008_char_sprite)'))])

    def available(self, d): return d.tag in SPRITE_ROWS['party']

    def rows_of(self, d, kind):
        f, o, n = SPRITE_ROWS[kind][d.tag]; x = d.read(f); out = []
        while n < 0 and struct.unpack_from('>h', x, o + 28 * len(out))[0] != -1 or len(out) < n:
            out.append(x[o + 28 * len(out):o + 28 * (len(out) + 1)])
        return out

    def read(self, d):
        a = assets(d); cells = collections.OrderedDict(); internals = {}
        for kind, cols in SPRITE_COLS.items():
            order, raw = [], {}
            for j, rec in enumerate(self.rows_of(d, kind)):
                c, fid = struct.unpack_from('>hH', rec); name = d.by_index.get(fid); order.append(c)
                for t in range(3):
                    for s, col in enumerate(cols):
                        sec, size = struct.unpack_from('>HH', rec, 4 + 8 * t + 4 * s)
                        pl = a.sheets(name) if name else []
                        k = a.find(pl, sec * 0x800)
                        cell = cells.setdefault((c, t), {})
                        if k is not None and pl[k][1] == size * 16: cell[col] = manifest.asset(name, k)
                        else: raw[f'{j}.{t}.{s}'] = [sec, size]
                if not name: raw[f'{j}.file'] = fid
            internals[kind] = dict(characters=order, raw=raw)
        self.save(d, dict(note='the rows\' characters in order per table; raw: cells that are no sheet (row.tier.set: '
                               '[sector, size])', **internals))
        return [dict(character=f'0x{c:02X}', tier=str(t), character_name=cname(d, c), **v) for (c, t), v in cells.items()]

    def write(self, d, rows):
        a = assets(d); it = self.load(d); by = {(number(r['character']), int(r['tier'])): r for r in rows}
        out = []
        for kind, cols in SPRITE_COLS.items():
            f, o, n = SPRITE_ROWS[kind][d.tag]; raw = it[kind]['raw']; data = bytearray()
            for j, c in enumerate(it[kind]['characters']):
                files, cells = set(), []
                for t in range(3):
                    for s, col in enumerate(cols):
                        v = (by.get((c, t)) or {}).get(col, '')
                        if v:
                            fn, k = asset_of(v, f'{self.name} {c:#x} tier {t} {col}')
                            off, size = a.sheets(fn)[k]
                            files.add(fn); cells.append((off // 0x800, size // 16))
                        elif f'{j}.{t}.{s}' in raw: cells.append(tuple(raw[f'{j}.{t}.{s}']))
                        else: raise ValueError(f'{self.name}: character {c:#x} tier {t}: {col} empty')
                if len(files) > 1: raise ValueError(f'{self.name}: character {c:#x}\'s {kind} sheets are in several files {files}')
                fid = a.fid(files.pop()) if files else raw[f'{j}.file']
                data += struct.pack('>hH', c, fid) + b''.join(struct.pack('>HH', *x) for x in cells)
            if n < 0: data += b'\xff\xff'
            out.append(Patch(f, o, bytes(data)))
        return out

    def merged(self, m):
        return m.merge_entities(self.name, self.key, lambda tag, r: (m.pid('characters', tag, r['character']), r['tier']),
                                order_key=lambda r: (number(r['character']), int(r['tier'])))


MSW = 'X007 monster sprite sets, 192 x {u16 sector, u16 size / 16} (0x0605CCE0 HUD figures, 0x0605CFE0 map sets on S3)'


class MonsterSpriteSets(ArtTable):
    name = 'monster_sprite_sets'
    key = ('sprite',)
    TABLES = (('hud_figure', FIGURES, 'ENEMY.CHP'), ('map_sprite', MSPRITES, 'ENEMYS.CHP'))

    def columns(self, tag=None):
        return [Col('sprite', 'x', 1, desc='the monster sprite index (X005 export 39 of the class)', width=2),
                ASSET('hud_figure', 'the HUD figure (an ENEMY.CHP sheet)', MSW),
                ASSET('map_sprite', 'the map sprite set (an ENEMYS.CHP sheet; ENEMYS2.CHP is the same file, loaded by '
                      'turns)', MSW)]

    def available(self, d): return d.tag in FIGURES

    def read(self, d):
        a = assets(d); rows = [dict(sprite=f'0x{i:02X}') for i in range(MONSTER_SETS)]; raw = {}
        for col, places, fn in self.TABLES:
            f, o = places[d.tag]; x = d.read(f); pl = a.sheets(fn)
            for i in range(MONSTER_SETS):
                sec, size = struct.unpack_from('>HH', x, o + 4 * i)
                k = a.find(pl, sec * 0x800)
                if k is not None and pl[k][1] == size * 16: rows[i][col] = manifest.asset(fn, k)
                else: rows[i][col] = ''; raw[f'{col}.{i}'] = [sec, size]
        self.save(d, dict(raw=raw))
        return rows

    def write(self, d, rows):
        a = assets(d); raw = self.load(d)['raw']; by = {number(r['sprite']): r for r in rows}; out = []
        for col, places, fn in self.TABLES:
            data = bytearray()
            for i in range(MONSTER_SETS):
                v = by[i].get(col, '')
                if v:
                    f2, k = asset_of(v, f'{self.name} {i:#x}')
                    off, size = a.sheets(f2)[k]; data += struct.pack('>HH', off // 0x800, size // 16)
                else: data += struct.pack('>HH', *raw[f'{col}.{i}'])
            out.append(Patch(places[d.tag][0], places[d.tag][1], bytes(data)))
        return out

    def merged(self, m): return m.plain(self.name, self.key)


class ItemIcons(ArtTable):
    name = 'item_icons'
    key = ('item',)

    def columns(self, tag=None):
        return [Col('item', 'x', 2, desc='item id', ref='items', width=3), info('item_name'),
                ASSET('icon', 'its icon (\'ITEM_CG.DAT:<n>\')', 'X011 item icon offsets (u32, the picture\'s byte '
                      'offset in ITEM_CG.DAT; copies in X021 and X026 (S2 on))')]

    def count(self, d):
        import icons
        return icons.item_count(d.tag)

    def read(self, d):
        a = assets(d); f, o = ITEM_ICONS[d.tag][0]; x = d.read(f); pl = [(p,) for p in a.icons('ITEM_CG.DAT')]
        rows, raw = [], {}
        for i in range(self.count(d)):
            v = struct.unpack_from('>I', x, o + 4 * i)[0]; k = a.find(pl, v)
            if k is None: raw[str(i)] = v
            rows.append(dict(item=f'0x{i:03X}', item_name=d.name('items', i),
                             icon=manifest.asset('ITEM_CG.DAT', k) if k is not None else ''))
        self.save(d, dict(raw=raw))
        return rows

    def write(self, d, rows):
        a = assets(d); raw = self.load(d)['raw']; by = {number(r['item']): r for r in rows}; vals = []
        for i in range(self.count(d)):
            v = by[i]['icon']
            if v:
                fn, k = asset_of(v, f'{self.name} {i:#x}'); vals.append(a.icons(fn)[k])
            else: vals.append(raw[str(i)])
        data = struct.pack(f'>{len(vals)}I', *vals)
        return [Patch(f, o, data) for f, o in ITEM_ICONS[d.tag]]

    def merged(self, m):
        def key(tag, r):
            p = m.idmap['items'][tag].get(number(r['item']))
            return None if p is None else (f'0x{p:03X}',)
        return m.merge_entities(self.name, self.key, key, order_key=lambda r: number(r['item']))


class SpellIcons(ArtTable):
    name = 'spell_icons'
    key = ('spell',)
    COUNT = dict(S1=51, S2=61, S3=75, PD=75)

    def columns(self, tag=None):
        return [Col('spell', 'x', 1, desc='spell id', ref='spells', width=2), info('spell_name'),
                ASSET('icon', 'its icon (\'ITEM_CG.DAT:<n>\')', 'X011 spell icon offsets (u32 from the first spell icon, '
                      'the picture after the item icons; copies in X021, X026 (S2 on), X032); the first spell icon\'s own '
                      'offset is a literal in nine modules (the builder\'s)')]

    def base(self, d):
        import icons
        return assets(d).icons('ITEM_CG.DAT')[icons.item_count(d.tag)]

    def read(self, d):
        a = assets(d); f, o = SPELL_ICONS[d.tag][0]; x = d.read(f); b = self.base(d)
        pl = [(p,) for p in a.icons('ITEM_CG.DAT')]; rows, raw = [], {}
        for i in range(self.COUNT[d.tag]):
            v = struct.unpack_from('>I', x, o + 4 * i)[0]; k = a.find(pl, b + v)
            if k is None: raw[str(i)] = v
            rows.append(dict(spell=f'0x{i:02X}', spell_name=d.name('spells', i),
                             icon=manifest.asset('ITEM_CG.DAT', k) if k is not None else ''))
        self.save(d, dict(raw=raw))
        return rows

    def write(self, d, rows):
        a = assets(d); raw = self.load(d)['raw']; b = self.base(d); by = {number(r['spell']): r for r in rows}; vals = []
        for i in range(self.COUNT[d.tag]):
            v = by[i]['icon']
            if v:
                fn, k = asset_of(v, f'{self.name} {i:#x}'); vals.append(a.icons(fn)[k] - b)
            else: vals.append(raw[str(i)])
        data = struct.pack(f'>{len(vals)}I', *vals)
        return [Patch(f, o, data) for f, o in SPELL_ICONS[d.tag]]

    def merged(self, m):
        return m.merge_entities(self.name, self.key, lambda tag, r: (m.pid('spells', tag, r['spell']),),
                                order_key=lambda r: number(r['spell']))


MDW = 'X014 combat models: S3 / PD packs 0x0609AA00 {X8PCnnX file, stride, a bit per tier x 4 + slot}, S2 sets ' \
      '0x0609A5C4 {first X8PCnnA-H file, a nibble per tier x 4 + slot}, S1 0x060975A8 {u32 file per character x 8 + ' \
      'tier x 4 + slot}'


class CombatModels(ArtTable):
    name = 'combat_models'
    key = ('character', 'tier', 'slot')

    def columns(self, tag=None):
        return [Col('character', 'x', 1, desc='character id', ref='characters', width=2),
                Col('tier', 'u', 1, desc='model tier (S3 / PD 0-2 by class tier; S1 / S2 0-1)'),
                Col('slot', 'u', 1, desc='slot 0-3 (X002 export 64: the weapon\'s look)'), info('character_name'),
                ASSET('model', 'its combat model: S3 / PD a sub-model of the character\'s pack (\'X8PC05X.BIN:<n>\', n '
                      'counting the present ones in tier x 4 + slot order); S1 / S2 a file (\'X8PC05C.BIN:0\')', MDW)]

    def read(self, d):
        rows, it = [], {}
        add = lambda c, b, v: rows.append(dict(character=f'0x{c:02X}', tier=str(b // 4), slot=str(b % 4),
                                               character_name=cname(d, c), model=v))
        if d.tag in PACKS:
            f, o, n = PACKS[d.tag]; x = d.read(f); a = assets(d); raw = {}
            for c in range(n):
                fid, size, mask = struct.unpack_from('>III', x, o + 12 * c)
                name = d.by_index.get(fid); k = 0
                if not mask or not name or a.stride(name) != size: raw[str(c)] = [fid, size]
                for b in range(16):
                    if mask >> b & 1:
                        add(c, b, manifest.asset(name, k)); k += 1
            it = dict(note='packs whose file or stride the mapping does not give (character: [file id, stride]); the '
                           'others\' stride is their model file\'s container spacing', raw=raw)
        elif d.tag == 'S2':
            f, o, n = SETS_S2; x = d.read(f); first = {}
            for c in range(n):
                fid, nib = struct.unpack_from('>II', x, o + 8 * c); first[str(c)] = fid
                for b in range(8):
                    v = nib >> (4 * b) & 15
                    if v != 15: add(c, b, manifest.asset(d.by_index.get(fid + v, f'#{fid + v}'), 0))
            it = dict(note='per character: the first file id the nibbles count from', first=first)
        else:
            f, o, n = FILES_S1; x = d.read(f)
            for k in range(168):
                fid = struct.unpack_from('>I', x, o + 4 * k)[0]
                if fid != NONE32: add(k // 8, k % 8, manifest.asset(d.by_index[fid], 0))
        self.save(d, it)
        return rows

    def write(self, d, rows):
        it = self.load(d); by = collections.defaultdict(dict)
        for r in rows: by[number(r['character'])][int(r['tier']) * 4 + int(r['slot'])] = r['model']
        fid = lambda v: d.files[asset_of(v, self.name)[0]]['dirindex']
        if d.tag in PACKS:
            f, o, n = PACKS[d.tag]; data = bytearray()
            for c in range(n):
                cells = by.get(c, {}); mask = 0; files = set()
                for k, b in enumerate(sorted(cells)):
                    fn, idx = asset_of(cells[b], f'{self.name} {c:#x}')
                    if idx != k: raise ValueError(f'{self.name}: character {c:#x} slot {b}: sub-model {idx}, the pack order gives {k}')
                    mask |= 1 << b; files.add(fn)
                if len(files) > 1: raise ValueError(f'{self.name}: character {c:#x} in several files {files}')
                if str(c) in it['raw'] and not files: pf, size = it['raw'][str(c)]
                else:
                    fn = files.pop() if files else None
                    if fn is None: raise ValueError(f'{self.name}: character {c:#x} has no model')
                    pf, size = d.files[fn]['dirindex'], assets(d).stride(fn)
                    if str(c) in it['raw']: size = it['raw'][str(c)][1]
                data += struct.pack('>III', pf, size, mask)
            return [Patch(f, o, bytes(data))]
        if d.tag == 'S2':
            f, o, n = SETS_S2; data = bytearray()
            for c in range(n):
                first = it['first'][str(c)]; nib = 0
                for b in range(8):
                    v = by.get(c, {}).get(b)
                    k = fid(v) - first if v else 15
                    if v and not 0 <= k < 15: raise ValueError(f'{self.name}: character {c:#x}: {v} is not within 14 files of the first')
                    nib |= k << (4 * b)
                data += struct.pack('>II', first, nib)
            return [Patch(f, o, bytes(data))]
        f, o, n = FILES_S1
        vals = [fid(by[k // 8][k % 8]) if k % 8 in by.get(k // 8, {}) else NONE32 for k in range(168)]
        return [Patch(f, o, struct.pack('>168I', *vals))]

    def merged(self, m):
        return m.merge_entities(self.name, self.key,
                                lambda tag, r: (m.pid('characters', tag, r['character']), r['tier'], r['slot']),
                                order_key=lambda r: (number(r['character']), int(r['tier']), int(r['slot'])))


class MonsterModelFiles(ArtTable):
    name = 'monster_model_files'
    key = ('model',)

    def columns(self, tag=None):
        return [Col('model', 'x', 1, desc='the monster model (0x2000 | model reads entry 168 + model)', width=2),
                ASSET('file', 'its X8PC file (\'X8PC700.BIN:0\')', 'X014 S1 0x060975A8 + 4 x (168 + model); S2, S3 and '
                      'the PD find the file by a rule (file id 0x353 + model on S3)')]

    def available(self, d): return d.tag == 'S1'

    def read(self, d):
        f, o, n = FILES_S1; x = d.read(f); rows = []
        for m in range(n - 168):
            fid = struct.unpack_from('>I', x, o + 4 * (168 + m))[0]
            rows.append(dict(model=f'0x{m:02X}', file=manifest.asset(d.by_index[fid], 0) if fid != NONE32 else ''))
        self.save(d, {})
        return rows

    def write(self, d, rows):
        f, o, n = FILES_S1; by = {number(r['model']): r for r in rows}
        vals = [d.files[asset_of(by[m]['file'], self.name)[0]]['dirindex'] if by[m]['file'] else NONE32
                for m in range(n - 168)]
        return [Patch(f, o + 4 * 168, struct.pack(f'>{len(vals)}I', *vals))]

    CHAIN = (0x06091F4A, 0x06092022)                 # S1 X014's monster -> model chain, before Titan's test (0x06092024)

    @classmethod
    def chain(cls, d):
        """{monster: model} of S1's compare chain, read from the disc's code (S1 X014, ENGINE_NOTES "S1's monster ->
        model"): in order, each step `mov r8,r0; cmp/eq #n,r0` or `mov.w @lit,r1; cmp/eq r1,r8` (n = the value r8 holds
        at that step: an earlier step's model counts), then `mov #m,r8` (or `movt r8`: 1). Only monsters whose model
        differs are listed; monster 0x6A (Titan) takes 0x4003 / 0x4004 from its record, which the file table doesn't see"""
        x, base = d.read('X014.BIN'), 0x06088000
        lo, hi = cls.CHAIN; steps = []; cur = None
        for a in range(lo, hi, 2):
            w = struct.unpack_from('>H', x, a - base)[0]
            if w >> 8 == 0x88: cur = w & 0xFF
            elif w >> 12 == 9: cur = struct.unpack_from('>H', x, (a + 4 + 2 * (w & 0xFF)) - base)[0]
            elif w >> 12 == 0xE and (w >> 8 & 15) == 8 and cur is not None: steps.append((cur, w & 0xFF)); cur = None
            elif w == 0x0829 and cur is not None: steps.append((cur, 1)); cur = None
        assert len(steps) == 27, f'S1 X014 model chain: {len(steps)} steps, not 27'
        out = {}
        for mon in range(0x100):
            r8 = mon
            for k, mdl in steps:
                if r8 == k: r8 = mdl
            if r8 != mon and mon != 0x6A: out[mon] = r8
        return out

    def merged(self, m):
        """the file a *monster* is drawn with: the table is read by model (0x2000 | model reads entry 168 + model), and S1
        reaches the model through the chain, so a chained monster's row (0x80 Spiriel -> model 0x54: X8PC784, not the
        6-byte dummy X8PC828 of entry 0x80) takes the file of its model's entry (22 Nov 2026; S2, S3 and the PD have no
        table here). The per-disc S1/monster_model_files.csv stays by model: it is what write() puts back"""
        cols, rows = m.plain(self.name, self.key)
        by = {number(r['model']): r for r in rows}
        for mon, mdl in self.chain(disc('S1')).items():
            if mon in by and mdl in by: by[mon]['file'] = by[mdl]['file']
        return cols, rows


class MonsterModelsS2(ListTable):
    """S2's monster -> model exceptions (u16 pairs to 0xFFFF; S3's and the PD's byte pairs are monster_aliases)"""
    name = 'monster_models_s2'
    key = ('monster',)
    end = b'\xFF\xFF'
    W = 'X014 S2 0x0609A528 (u16 pairs to 0xFFFF); not listed: the monster\'s own id'

    def layout(self, d):
        return Layout(4, [Field(Col('monster', 'x', 2, desc='the monster id (S2\'s own)', where=self.W + ' +0', width=2), 0),
                          Field(Col('model', 'x', 2, desc='its model: X8PC(700 + model)', where=self.W + ' +2', width=2), 2)]).check()

    def where(self, d): return [MONSTER_MODELS_S2] if d.tag == 'S2' else None
    def info_cols(self): return [('monster', info('monster_name'))]
    def info(self, d, rec): return dict(monster_name=d.name('monsters', rec[1]))
    def merged(self, m): return m.plain(self.name, self.key)


TABLES = [DialogueFaces(), NpcFaces(), PortraitSlots(), MonsterPortraits(), CharacterSprites(), MonsterSpriteSets(),
          ItemIcons(), SpellIcons(), CombatModels(), MonsterModelFiles(), MonsterModelsS2()]
NATURAL = {t.name: t.key for t in TABLES}


def asset_bytes(d, name, n):
    """the bytes of asset '<name>:<n>' on disc d: a KAO block, a FACE64 slot, an icon's stream, a sprite sheet, a model
    container (a dummy model file: the file)"""
    a = assets(d); b = a.data(name)
    if name.startswith('KAO'):
        off, size = a.kao(name)[n]; return b[off:off + size]
    if name.startswith('FACE64'): return b[n * 0x2000:(n + 1) * 0x2000]
    if name in ('ITEM_CG.DAT', 'BOTAN_CG.DAT'):
        offs = a.icons(name); return b[offs[n]:offs[n + 1] if n + 1 < len(offs) else len(b)]
    if name.endswith(('.CHP', '.CHR')):
        off, size = a.sheets(name)[n]; return b[off:off + size]
    if name.startswith('X8PC'):
        import models
        cs = models.containers(b) if len(b) >= 0x800 else []
        if not cs: return b
        o, _, _, end = cs[n]; return b[o:end]
    return b


_HASH = {}


def asset_hash(cell):
    """sha1 of the bytes a merged table's asset cell names ('<disc>/<FILE>:<n>'), None for any other value"""
    s = (cell or '').strip()
    if s not in _HASH:
        h = None
        if '/' in s:
            tag, rest = s.split('/', 1)
            a = manifest.parse_asset(rest)
            if tag in TAGS and a and a[1] is not None:
                try:
                    import hashlib
                    h = hashlib.sha1(asset_bytes(disc(tag), *a)).hexdigest()
                except (KeyError, IndexError, ValueError, OSError):
                    h = None
        _HASH[s] = h
    return _HASH[s]


def same_asset(col, a, b):
    """two merged cells name the same picture, sheet or model: equal text, or two discs' assets with the same bytes"""
    if a == b: return True
    ha = asset_hash(a)
    return ha is not None and ha == asset_hash(b)


def merged(m):
    """the merged art tables (tools/data/merge.py calls this): {name: (header, rows)}. In the merged set an asset names
    its disc ('S1/ITEM_CG.DAT:5': S1's picture), so a row whose discs use their own pictures shows them in its
    '<column>@<disc>' cells; two discs' assets with the same bytes count as the same ('same')"""
    for t in TABLES:
        m.same[t.name] = same_asset
    for t in TABLES:
        cols = [c.name for c in t.columns('S3') if c.fmt == 'raw' and c.stored and c.name != 'classes']
        for tag in m.tags:
            for r in m.rows(tag, t.name) or []:
                for c in cols:
                    if r.get(c) and '/' not in r[c]: r[c] = f'{tag}/{r[c]}'
    return {t.name: t.merged(m) for t in TABLES}


if __name__ == '__main__':
    for tag in sys.argv[1:] or TAGS:
        d = disc(tag)
        for t in TABLES:
            if not t.available(d): print(f'{tag} {t.name:20} not on this disc'); continue
            print(f'{tag} {t.name:20}', round_trip(t, d))
