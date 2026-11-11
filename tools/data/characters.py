"""characters: one row per character id (the starting row X033 gives a new game or a join, the support types X013
gives friendship bonuses by, names and art references); character_classes: the class rows (X033, 123 bytes, one per
character and class: stat curves, spells learned, specials, resistances, movement, equipment types); promotions: the
second-promotion table (X024; S3 and the PD); hero_list: who may use the items with equip rule 4 (X002).
docs/DATA_TABLES.md.

    python -I characters.py [TAG ...]      round trip"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import (Col, Field, Layout, Table, ListTable, Patch, info, disc, number, round_trip, TAGS, ELEMENTS,
                    MOVEMENT)

# file offsets (tools/randomizer/cast.py TABLES): the first is the one the tables are read from, the others are copies
# written with the same bytes (the round trip checks they are identical)
PLACES = {
    'S3': dict(stats=[('X033.BIN', 0x1030), ('X031.BIN', 0xFF4), ('X046.BIN', 0x34D0)],
               start=[('X033.BIN', 0x54E6), ('X031.BIN', 0x54AA)],
               promo=[('X024.BIN', 0x21F4), ('X018.BIN', 0x1F00), ('X023.BIN', 0x5834), ('X027.BIN', 0x4DB0)]),
    'PD': dict(stats=[('X033.BIN', 0x1204), ('X031.BIN', 0x11BC), ('X046.BIN', 0x34C8), ('X044.BIN', 0x2AC8)],
               start=[('X033.BIN', 0x5734), ('X031.BIN', 0x56EC)],
               promo=[('X024.BIN', 0x21FC), ('X018.BIN', 0x1F00), ('X023.BIN', 0x583C), ('X027.BIN', 0x4DB8)]),
    'S2': dict(stats=[('X033.BIN', 0xF08), ('X031.BIN', 0xEB4), ('X046.BIN', 0x2FA4)],
               start=[('X033.BIN', 0x2EBE), ('X031.BIN', 0x2E6A)], promo=None),
    'S1': dict(stats=[('X033.BIN', 0xDA4), ('X031.BIN', 0xD74), ('X046.BIN', 0x331C)],
               start=[('X033.BIN', 0x1D80), ('X031.BIN', 0x1D50), ('X046.BIN', 0x42F8)], promo=None),
}
# X013 support types: 2 signed bytes per character (x013_support_types 0x06086428), and how many characters
SUPPORT_TYPES = dict(S1=(0x06087484, 24), S2=(0x06087390, 60), S3=(0x06087278, 60), PD=(0x06087154, 60))
# X002 hero list (x002_item_listed 0x0602BC60): bytes ended by 0xFF
HERO_LIST = dict(S1=0x0602B320, S2=0x0602CE94, S3=0x0602D544, PD=0x0602D5F4)
# art references (info only): sprite rows {u16 character, u16 file, ...} (S1: 52-byte rows by position, u32 file),
# dialogue faces (X022, {u32 file, u32 offset, u32 size}, face = id + 60 x tier)
ART = {
    'S3': dict(battle=('X007.BIN', 0x8150, 28), field=('X022.BIN', 0x5EE0, 28), walk=('X008.BIN', 0x6BF4, 28),
               faces=0x65B0, model=('X014.BIN', 0x12A00, 12)),
    'PD': dict(battle=('X007.BIN', 0x8110, 28), field=('X022.BIN', 0x5EE0, 28), walk=('X008.BIN', 0x6BFC, 28),
               faces=0x65B0, model=('X014.BIN', 0x12AB4, 12)),
    'S2': dict(battle=('X007.BIN', 0x7EAC, 28), field=('X022.BIN', 0x54E4, 28), walk=('X008.BIN', 0x6B84, 28),
               faces=0x5754, model=('X014.BIN', 0x125C4, 8)),
    'S1': dict(battle=('X007.BIN', 0x7778, 52), field=('X022.BIN', 0x5170, 52), walk=('X008.BIN', 0x6660, 52),
               faces=0x55BC, model=('X014.BIN', 0xF5A8, 32)),
}
U_LEVELS, P_LEVELS = (1, 5, 10, 12, 14, 17, 30), (1, 5, 10, 15, 20, 30, 99)
STATS = ('hp', 'mp', 'attack', 'defence', 'agility')


def tier(tag, cls):
    """promotion tier of a class id: S3 and the PD by X002 0x0602B044 (> 71: 2, > 31: 1); S1 and S2 0x20 / 0x40"""
    if tag in ('S1', 'S2'): return 0 if cls < 0x20 else 1 if cls < 0x40 else 2
    return 0 if cls <= 31 else 1 if cls <= 71 else 2


# ----------------------------------------------------------------------------------------------- class rows
CW = 'X033 class row (x033_class_row 0x06078594: 0x06079030 + 123 x n, -1 ends)'


def _class_layout():
    c = lambda *a, **k: Col(*a, **k)
    f = [Field(c('character', 'x', 1, desc='character id', where=CW + ' +0', ref='characters'), 0),
         Field(c('class', 'x', 1, desc='class id (the row is found by character and class)', where=CW + ' +1', ref='classes'), 1)]
    for s, stat in enumerate(STATS):
        o = 2 + 8 * s
        f.append(Field(c(f'{stat}_promo_bonus', desc=f'{stat}: added on promotion into this class (level 1 with stats '
                         'already set)', where=CW + f' +{o}; x033_level_up 0x060789BC'), o))
        for k in range(7):
            f.append(Field(c(f'{stat}_curve{k + 1}', desc=f'{stat}: the curve\'s value at its level {k + 1} (unpromoted '
                             'levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat '
                             'of a character who joins in this class', where=CW + f' +{o + 1 + k}; x033_growth 0x06078874 '
                             '/ x033_growth_promoted 0x0607871C'), o + 1 + k))
    for n in range(12):
        o = 0x2A + 3 * n
        f += [Field(c(f'learn{n + 1}_level', desc='character level at which the spell is learned (0: none)',
                      where=CW + f' +{o:#x}'), o),
              Field(c(f'learn{n + 1}_spell', 'x', 1, desc='spell learned', where=CW + f' +{o + 1:#x}', ref='spells'), o + 1),
              Field(c(f'learn{n + 1}_spell_level', desc='its level (1-4)', where=CW + f' +{o + 2:#x}'), o + 2)]
    for j in range(4):
        for i in range(3):
            o = 0x4E + 3 * j + i
            f.append(Field(c(f'slot{j + 1}_special{i + 1}', 'x', 1, desc=f'weapon slot {j + 1} (weapon_type{j + 1}): the '
                             f'special learned at skill level {i + 1}', where=CW + f' +{o:#x} -> record +0x38..+0x43; '
                             'x033_weapon_skill 0x06078E0C', ref='specials'), o))
    f += [Field(c('luck', desc='luck (record +0x18, set only if 0)', where=CW + ' +0x5A'), 0x5A),
          Field(c('move', desc='movement points (record +0x17, set only if 0)', where=CW + ' +0x5B'), 0x5B),
          Field(c('turns', desc='turns a round (record +0x19)', where=CW + ' +0x5C'), 0x5C),
          Field(c('hp_regen', desc='HP regained each turn (record +0x1A)', where=CW + ' +0x5D'), 0x5D),
          Field(c('mp_regen', desc='MP regained each turn (record +0x1B)', where=CW + ' +0x5E'), 0x5E)]
    for k, e in enumerate(ELEMENTS):
        f.append(Field(c(f'res_{e}', 's', desc=f'{e} resistance, percent (record +{0x1C + k:#x})', where=CW + f' +{0x5F + k:#x}'), 0x5F + k))
    f += [Field(c('slow_pct', desc='Slow: defence and agility lowered by this % of the base (record +0x4E)', where=CW + ' +0x67'), 0x67),
          Field(c('boost_pct', desc='Boost (Support): raised by this % (record +0x4F)', where=CW + ' +0x68'), 0x68),
          Field(c('element_row', desc='row of element_bonus (magic bonus per element) (record +0x50)', where=CW + ' +0x69; '
                  'X013 0x06086A40', ref='element_bonus'), 0x69),
          Field(c('movement_type', desc='movement type (terrain costs; 5 and 6 fly): ' + ', '.join(f'{k} {v}' for k, v in
                  MOVEMENT.items()), where=CW + ' +0x6A (record +0x51)'), 0x6A),
          Field(c('ai_class', desc='AI class (record +0x52; zeroed at every battle and forced to 0 for characters)',
                  where=CW + ' +0x6B'), 0x6B),
          Field(c('ai_weight', desc='AI action weights (record +0x53)', where=CW + ' +0x6C'), 0x6C)]
    for k in range(6):
        f.append(Field(c(f'ai_slot{k + 1}', desc='AI action slot (record +0x54..)', where=CW + f' +{0x6D + k:#x}'), 0x6D + k))
    for k in range(4):
        f.append(Field(c(f'weapon_type{k + 1}', 'x', 1, desc=f'weapon type it may wear, slot {k + 1} (the slot picks the '
                         'combat model and the specials row)', where=CW + f' +{0x73 + k:#x} (record +{0x5A + k:#x}); '
                         'x002_can_equip'), 0x73 + k))
    for k in range(4):
        f.append(Field(c(f'accessory_type{k + 1}', 'x', 1, desc='accessory type it may wear', where=CW + f' +{0x77 + k:#x} '
                         f'(record +{0x5E + k:#x})'), 0x77 + k))
    return Layout(123, f).check()


CLASS_LAYOUT = _class_layout()


class CharacterClasses(ListTable):
    name = 'character_classes'
    key = ('character', 'class')

    def layout(self, d): return CLASS_LAYOUT
    def where(self, d): return PLACES[d.tag]['stats']

    def info_cols(self):
        cols = [('character', info('character_name')), ('class', info('class_name')),
                ('class', info('tier', '0 unpromoted, 1 promoted, 2 second promotion (by class id)')),
                ('class', info('curve_levels', 'the character levels of curve1..curve7 for this tier')),
                ('movement_type', info('movement_name'))]
        for j in range(4):
            cols.append((f'slot{j + 1}_special3', info(f'slot{j + 1}_names', 'the three specials\' names')))
        for k in range(4):
            cols.append((f'weapon_type{k + 1}', info(f'weapon_type{k + 1}_name')))
        for n in range(12):
            cols.append((f'learn{n + 1}_spell', info(f'learn{n + 1}_spell_name')))
        return cols

    def info(self, d, rec):
        t = tier(d.tag, rec[1])
        out = dict(character_name=d.name('characters', rec[0]), class_name=d.name('classes', rec[1]), tier=str(t),
                   curve_levels=' '.join(map(str, P_LEVELS if t else U_LEVELS)),
                   movement_name=MOVEMENT.get(rec[0x6A], ''))
        for j in range(4):
            out[f'slot{j + 1}_names'] = ' / '.join(d.name('specials', s) if s else '-' for s in rec[0x4E + 3 * j:0x51 + 3 * j])
        for k in range(4):
            out[f'weapon_type{k + 1}_name'] = d.name('types', rec[0x73 + k]) if rec[0x73 + k] else ''
        for n in range(12):
            s = rec[0x2B + 3 * n]
            out[f'learn{n + 1}_spell_name'] = d.name('spells', s) if s and rec[0x2A + 3 * n] else ''
        return out


# ----------------------------------------------------------------------------------------------- characters
SW = 'X033 start row (x033_new_game 0x0607807C: 0x0607D4E6 + 32 x n, -1 ends)'


def _start_layout():
    c = lambda *a, **k: Col(*a, **k)
    item = lambda n, o, d: Field(c(n, 'x', 2, desc=d + ' (item word: id, 0x4000 cracked)', where=SW + f' +{o}', ref='items',
                                   width=4), o)
    f = [Field(c('start_class', 'x', 1, desc='class it joins in (set_class)', where=SW + ' +1', ref='classes'), 1),
         Field(c('start_level', desc='level it joins at (set_level)', where=SW + ' +2'), 2),
         Field(c('sex', desc='1 male, 2 female (record +0x0F; equip rules 8 / 0x10)', where=SW + ' +3'), 3),
         item('weapon', 4, 'weapon worn'), item('accessory', 6, 'accessory worn')]
    f += [item(f'item{k + 1}', 8 + 2 * k, f'item {k + 1} carried') for k in range(4)]
    for k in range(4):
        o = 16 + 4 * k
        f += [Field(c(f'skill{k + 1}_type', 'x', 1, desc='weapon skill: weapon type (record +0x62 + 4k)', where=SW + f' +{o}'), o),
              Field(c(f'skill{k + 1}_unused', desc='not read (0)', where=SW + f' +{o + 1}'), o + 1),
              Field(c(f'skill{k + 1}_points', 'u', 2, desc='its skill points (70 / 150 / 250 per level; the level is '
                      'raised from them)', where=SW + f' +{o + 2}'), o + 2)]
    return f


START_FIELDS = _start_layout()
START_COLS = [f.col for f in START_FIELDS]


class Characters(Table):
    """one row per character id 0-59: start row (if the disc has one), support types (if the disc's table covers the
    id), name and art references"""
    name = 'characters'
    key = ('id',)

    def columns(self, tag=None):
        return ([Col('id', 'x', 1, desc='character id (0-59: S1 0-19, S2 20-39, S3 40-58, 59 the PD\'s Jane; S2\'s Julian '
                     'is 31, S3\'s 7)', where='record 0x06033BE0 + 0xB0 x id'),
                 info('name', 'English name (message characters + id); renameable: 0, 7, 20'),
                 Col('start_order', 'u', 1, desc='position in the start list (empty: no start row; X033 runs the list in '
                     'this order)', where=SW)]
                + [START_COLS[0], info('start_class_name'), *START_COLS[1:5], info('weapon_name'), START_COLS[5],
                   info('accessory_name'), *START_COLS[6:]]
                + [Col('support1', 's', 1, desc='support (friendship bonus) type it gives (support_bonuses; 0 none)',
                       where='X013 0x06087278 + 2 x id (x013_support_types 0x06086428)', ref='support_bonuses'),
                   Col('support2', 's', 1, desc='second support type', where='X013 0x06087279 + 2 x id', ref='support_bonuses'),
                   info('classes', 'the classes it has rows for (character_classes), tier order'),
                   info('hero', '1 if on the hero list (item rule 4)'),
                   info('battle_sprite', 'battle-map sprite file (X007 sprite row)'),
                   info('field_sprite', 'cutscene sprite file (X022 sprite row)'),
                   info('walk_sprite', 'field-walk sprite file (X008: the force leaders)'),
                   info('dialogue_faces', 'dialogue face files per tier (X022 face table, face = id + 60 x tier)'),
                   info('combat_model_row', 'combat model row (X014; S3/PD {X8PC file, stride, mask}, S2 8 bytes, S1 '
                        '8 file ids)')])

    def start_rows(self, d):
        f, o = PLACES[d.tag]['start'][0]
        recs, _ = terminated(d.read(f), o, 32)
        return recs

    def read(self, d):
        starts = {struct.unpack('>b', r[:1])[0]: (k, r) for k, r in enumerate(self.start_rows(d))}
        sa, sn = SUPPORT_TYPES[d.tag]
        sup = d.ram('X013', sa, 2 * sn)
        heroes = set(HeroList().records_ids(d))
        held = {}
        for r in CharacterClasses().records(d):
            held.setdefault(r[0], []).append(r[1])
        art = self.art(d)
        rows = []
        for c in range(60):
            r = dict(id=f'0x{c:02X}', name=d.name('characters', c))
            if c in starts:
                k, rec = starts[c]
                r['start_order'] = str(k)
                for fd in START_FIELDS:
                    r[fd.col.name] = fd.col.fmt_value(fd.get(rec))
                cls = rec[1]
                r['start_class_name'] = d.name('classes', cls)
                for w in ('weapon', 'accessory'):
                    v = number(r[w]) & 0x1FF
                    r[w + '_name'] = d.name('items', v) if v else ''
            if c < sn:
                r['support1'], r['support2'] = str(struct.unpack('>b', sup[2 * c:2 * c + 1])[0]), str(struct.unpack('>b', sup[2 * c + 1:2 * c + 2])[0])
            r['classes'] = ' '.join(f'0x{x:02X}' for x in sorted(held.get(c, []), key=lambda x: (tier(d.tag, x), x)))
            r['hero'] = '1' if c in heroes and d.tag in ('S3', 'PD') else ''
            r.update(art.get(c, {}))
            rows.append(r)
        return rows

    def art(self, d):
        a = ART[d.tag]
        out = {}
        put = lambda c, k, v: out.setdefault(c, {}).__setitem__(k, v)
        for kind in ('battle', 'field', 'walk'):
            f, o, size = a[kind]
            data = d.read(f)
            for k in range(60):
                at = o + size * k
                if size == 28:
                    c, fid = struct.unpack_from('>HH', data, at)
                    if c == 0xFFFF: break
                else:
                    if kind == 'walk' and k >= 20: break
                    c, fid = k, struct.unpack_from('>I', data, at)[0]
                    if k >= 20: break
                put(c, kind + '_sprite', d.by_index.get(fid, f'file {fid:#x}'))
        x022 = d.read('X022.BIN')
        for c in range(60):
            names = []
            for t in range(3):
                fid, off, size = struct.unpack_from('>III', x022, a['faces'] + 12 * (c + 60 * t))
                names.append(d.by_index.get(fid, '-') if size else '-')
            put(c, 'dialogue_faces', ' / '.join(names))
        f, o, size = a['model']
        data = d.read(f)
        for c in range(60 if size != 32 else 20):
            if o + size * (c + 1) <= len(data):
                put(c, 'combat_model_row', data[o + size * c:o + size * (c + 1)].hex())
        return out

    def write(self, d, rows):
        starts = []
        for r in rows:
            if (r.get('start_order') or '').strip() == '': continue
            rec = bytearray(32)
            rec[0] = number(r['id']) & 0xFF
            for fd in START_FIELDS:
                fd.put(rec, fd.col.parse(r.get(fd.col.name, '')))
            starts.append((number(r['start_order']), bytes(rec)))
        starts.sort()
        if [k for k, _ in starts] != list(range(len(starts))):
            raise ValueError('characters: start_order must run 0, 1, 2 ... without gaps')
        data = b''.join(b for _, b in starts) + b'\xFF'
        room = self.room(d)
        if len(data) > room: raise ValueError(f'characters: {len(starts)} start rows need {len(data)} bytes, room {room}')
        out = [Patch(f, o, data) for f, o in PLACES[d.tag]['start']]
        sa, sn = SUPPORT_TYPES[d.tag]
        sup = bytearray(2 * sn)
        by = {number(r['id']): r for r in rows}
        for c in range(sn):
            for k in range(2):
                v = number(by[c][f'support{k + 1}']) if c in by and by[c].get(f'support{k + 1}', '') != '' else None
                if v is None: raise ValueError(f'characters: id {c:#x} needs support{k + 1} (the table covers ids 0-{sn - 1})')
                sup[2 * c + k] = v & 0xFF
        return out + [Patch('X013.BIN', d.off('X013', sa), bytes(sup))]

    def room(self, d):
        f, o = PLACES[d.tag]['start'][0]
        data = d.read(f)
        e = o + 32 * len(self.start_rows(d)) + 1
        while e < len(data) and data[e] == 0: e += 1
        return e - o


def terminated(data, off, size, end=0xFF):
    out = []
    while data[off] != end:
        out.append(bytes(data[off:off + size])); off += size
    return out, off


# ----------------------------------------------------------------------------------------------- promotions, heroes
PW = 'X024 second-promotion row (church decision 0x0028D628: 0x0028E1F4 + 4 x n, 0xFF ends)'


class Promotions(ListTable):
    name = 'promotions'
    key = ('character', 'from_class')

    def layout(self, d):
        c = lambda *a, **k: Col(*a, **k)
        return Layout(4, [Field(c('character', 'x', 1, desc='character id', where=PW + ' +0', ref='characters'), 0),
                          Field(c('from_class', 'x', 1, desc='its first-promotion class (the first promotion itself is '
                                  'class + 0x20, by rule)', where=PW + ' +1', ref='classes'), 1),
                          Field(c('to_class', 'x', 1, desc='the class it is promoted into (level 20, flag 0x15F)',
                                  where=PW + ' +2', ref='classes'), 2),
                          Field(c('unused', desc='0', where=PW + ' +3'), 3)]).check()

    def where(self, d): return PLACES[d.tag]['promo']

    def info_cols(self):
        return [('character', info('character_name')), ('from_class', info('from_name')), ('to_class', info('to_name'))] + \
            [('unused', info(f'{s}_bonus', f'{s} gained on this promotion: the to_class row\'s {s}_promo_bonus (read-only '
                             'here: edit it in character_classes)')) for s in STATS]

    def info(self, d, rec):
        out = dict(character_name=d.name('characters', rec[0]), from_name=d.name('classes', rec[1]),
                   to_name=d.name('classes', rec[2]))
        row = next((r for r in CharacterClasses().records(d) if r[0] == rec[0] and r[1] == rec[2]), None)
        for k, s in enumerate(STATS):
            out[f'{s}_bonus'] = str(row[2 + 8 * k]) if row else ''
        return out


class HeroList(ListTable):
    name = 'hero_list'
    key = ('position',)

    def layout(self, d):
        return Layout(1, [Field(Col('who', 'x', 1, desc='an id x002_item_listed compares with what the equip check passes '
                                    '(S3/PD: a character id; S1/S2\'s values look like class ids: question)',
                                    where='X002 0x0602D544 (S1 0x0602B320, S2 0x0602CE94, PD 0x0602D5F4)'), 0)])

    def where(self, d): return [('X002.BIN', d.off('X002', HERO_LIST[d.tag]))]

    def columns(self, tag=None):
        return [Col('position', 'u', 1, stored=False, desc='its place in the list (the CSV\'s order is written)')] + \
            super().columns(tag) + [info('character_name'), info('class_name')]

    def read(self, d):
        rows = super().read(d)
        for k, r in enumerate(rows):
            v = number(r['who'])
            r.update(position=str(k), character_name=d.name('characters', v), class_name=d.name('classes', v))
        return rows

    def records_ids(self, d): return [r[0] for r in self.records(d)]


CLASSES_TABLE = CharacterClasses()
TABLE = Characters()
PROMOTIONS = Promotions()
HEROES = HeroList()
TABLES = [TABLE, CLASSES_TABLE, PROMOTIONS, HEROES]

if __name__ == '__main__':
    for t in sys.argv[1:] or TAGS:
        for tb in TABLES:
            d = disc(t)
            print(t, tb.name, round_trip(tb, d) if tb.available(d) else 'not on this disc')
