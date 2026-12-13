"""monsters: every monster record of a disc (X019, 0x4C bytes: the unit record from +0x10, copied at a battle's start by
X012 0x0607534C) with the creature lists the weapon triangle tests (X013; S3 and the PD); monster_aliases: the
monster -> sprite index and monster -> combat model pairs (X005, X014; S3 and the PD). The merged table of enemy types
(one row per distinct type, its id on each disc) is made by tools/data/merge.py. docs/DATA_TABLES.md, MONSTER_BANKS.md.

    python -I monsters.py [TAG ...]      round trip"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import (Col, Field, Layout, Table, ArrayTable, Patch, info, disc, number, round_trip, TAGS, ELEMENTS, RES_POISON_NOTE,
                    MOVEMENT, read_csv, WORK_DATA)

# X019 file offset of the records and their count (scenario.py SCENARIOS)
RECORDS = dict(S1=(0x0C, 142), S2=(0x0C, 191), S3=(0xEB0, 212), PD=(0xEB0, 212))
# X013 creature lists (0-ended monster ids; X013 0x06081754 tests the defender's +0x78 for effectiveness types 5-8)
CREATURES = dict(S3=[0x06086C98, 0x06086CB8, 0x06086CDC, 0x06086CF8, 0x06086D04],
                 PD=[0x06086B74, 0x06086B94, 0x06086BB8, 0x06086BD4, 0x06086BE0])
CREATURE_COLS = ('creature_magic', 'creature_holy', 'creature_demon', 'creature_vandal')
# monster -> sprite index (X005; literal 0x0604141C) and monster -> model (X014; literal 0x06099E00): byte pairs, 0xFF ends
ALIASES = dict(S3=dict(sprite=('X005', 0x06041824), model=('X014', 0x0609CED0)),
               PD=dict(sprite=('X005', 0x06041834), model=('X014', 0x0609CF78)))
W = 'X019 monster record (0x060A0EB0 + 0x4C x id; X012 0x0607534C copies +0..+0x4A to unit +0x10..)'


def _layout():
    c = lambda *a, **k: Col(*a, **k)
    u = lambda n, o, d, **k: Field(c(n, desc=d, where=W + f' +{o:#04x} (unit +{0x10 + o:#04x})', **k), o)
    item = lambda n, o, d: Field(c(n, 'x', 2, desc=d + ' (item word: id, 0x4000 cracked)', where=W + f' +{o:#04x}',
                                   ref='items', width=4), o)
    f = [Field(c('max_hp', 'u', 2, desc='maximum HP', where=W + ' +0x00'), 0),
         u('max_mp', 2, 'maximum MP'), u('level', 3, 'level (EXP for a kill is worked out from the levels)'),
         u('attack', 4, 'attack'), u('defence', 5, 'defence'), u('agility', 6, 'agility'), u('move', 7, 'movement points'),
         u('luck', 8, 'luck'), u('turns', 9, 'turns a round'), u('hp_regen', 0x0A, 'HP regained each turn'),
         u('mp_regen', 0x0B, 'MP regained each turn')]
    for k, e in enumerate(ELEMENTS):
        f.append(Field(c(f'res_{e}', 's', desc=f'{e} resistance, percent' + (RES_POISON_NOTE if e == 'poison' else ''),
                         where=W + f' +{0x0C + k:#04x}'), 0x0C + k))
    for k in range(3):
        f += [Field(c(f'spell{k + 1}', 'x', 1, desc=f'spell slot {k + 1}', where=W + f' +{0x14 + 2 * k:#04x}', ref='spells'), 0x14 + 2 * k),
              u(f'spell{k + 1}_level', 0x15 + 2 * k, 'its level (1-4)')]
    f += [Field(c('weapon_spell', 'x', 1, desc='weapon spell (characters: from the weapon; monsters: as set here)',
                  where=W + ' +0x1A', ref='spells'), 0x1A),
          u('weapon_spell_level', 0x1B, 'its level'),
          item('weapon', 0x1C, 'weapon worn'), item('accessory', 0x1E, 'accessory worn')]
    f += [item(f'item{k + 1}', 0x20 + 2 * k, f'item {k + 1} carried') for k in range(4)]
    for k in range(12):
        d = f'special {k + 1}' + (' (a monster\'s four specials)' if k < 4 else
                                  ' (the record\'s character special slots 5-12: monsters use only 1-4; 0 on every disc)')
        f.append(Field(c(f'special{k + 1}', 'x', 1, desc=d, where=W + f' +{0x28 + k:#04x}', ref='specials'), 0x28 + k))
    f += [u('caster_kind', 0x34, 'caster kind (unit +0x44: 0-3; what the AI casts; meaning of each value not confirmed)'),
          Field(c('ai_flags', 'x', 1, desc='AI and movement flags (unit +0x45; bits not all named)', where=W + ' +0x35'), 0x35),
          u('never_missed', 0x36, 'unit +0x46: 1 for map objects (barrels, gates: never missed); name from the unit record'),
          Field(c('reinforcement', 'x', 1, desc='reinforcement bits (unit +0x47; 0 in every record: set by battles)',
                  where=W + ' +0x37'), 0x37),
          Field(c('gold', 'u', 2, desc='gold for the kill', where=W + ' +0x38 (unit +0x48)'), 0x38),
          item('drop_item', 0x3A, 'item it may drop'),
          Field(c('unit_type', 'u', 2, desc='unit type (14: X013 halves damage, no counter)', where=W + ' +0x3C (unit +0x4C)'), 0x3C),
          u('slow_pct', 0x3E, 'Slow %'), u('boost_pct', 0x3F, 'Boost %'),
          Field(c('element_row', desc='row of element_bonus', where=W + ' +0x40', ref='element_bonus'), 0x40),
          u('movement_type', 0x41, 'movement type (5 flying, 6 floating, 7 sea; terrain costs)'),
          u('ai_class', 0x42, 'AI class (unit +0x52: the turn handler X012 picks)'),
          u('ai_weight', 0x43, 'AI action weights (unit +0x53)')]
    f += [u(f'ai_slot{k + 1}', 0x44 + k, f'AI action slot {k + 1} (unit +{0x54 + k:#x})') for k in range(6)]
    f += [Field(c('weapon_type1', 'x', 1, desc='unit +0x5A, the first weapon type (copied; 0 on every disc)',
                  where=W + ' +0x4A'), 0x4A),
          Field(c('pad', 'x', 1, desc='not copied (X012 copies 0x4B bytes); 0 on every disc', where=W + ' +0x4B'), 0x4B)]
    return Layout(0x4C, f).check()


LAYOUT = _layout()


class Monsters(ArrayTable):
    name = 'monsters'
    merge = 'types'
    id_col = Col('id', 'x', 1, desc='monster id on this disc (unit record +0x78 holds it; battles place by it)',
                 where='battle placement slot +0')

    def layout(self, d): return LAYOUT

    def where(self, d):
        o, n = RECORDS[d.tag]
        return [('X019.BIN', o)], n

    def info_cols(self):
        return ([(None, info('name', 'English name (message monsters + id)')),
                 (None, info('sprite_index', 'map sprite index (alias or the id; S3/PD)')),
                 (None, info('model', 'combat model alias or the id (S3/PD)')),
                 ('movement_type', info('movement_name'))]
                + [(f'special{k + 1}', info(f'special{k + 1}_name')) for k in range(4)]
                + [(f'spell{k + 1}', info(f'spell{k + 1}_name')) for k in range(3)]
                + [('drop_item', info('drop_name'))]
                + [('pad', Col(n, 'u', 1, desc=f'1: on X013\'s creature list {k + 5} ({n[9:]}: effectiveness type {k + 5} '
                               'applies); S3 and the PD', where=f'X013 {CREATURES["S3"][k]:#010x} (0-ended)'))
                   for k, n in enumerate(CREATURE_COLS)])

    def info(self, d, i, rec):
        out = dict(name=d.name('monsters', i), movement_name=MOVEMENT.get(rec[0x41], ''))
        for k in range(4): out[f'special{k + 1}_name'] = d.name('specials', rec[0x28 + k]) if rec[0x28 + k] else ''
        for k in range(3): out[f'spell{k + 1}_name'] = d.name('spells', rec[0x14 + 2 * k]) if rec[0x14 + 2 * k] else ''
        w = struct.unpack_from('>H', rec, 0x3A)[0] & 0x1FF
        out['drop_name'] = d.name('items', w) if w else ''
        if d.tag in CREATURES:
            lists = creature_lists(d)
            for k, n in enumerate(CREATURE_COLS): out[n] = '1' if i in lists[k] else '0'
            al = aliases(d)
            out['sprite_index'] = f"0x{al['sprite'].get(i, i):02X}"
            out['model'] = f"0x{al['model'].get(i, i):02X}"
        return out

    def write(self, d, rows):
        out = super().write(d, rows)
        if d.tag in CREATURES:
            a = CREATURES[d.tag]
            region = bytearray()
            for k, n in enumerate(CREATURE_COLS):
                ids = sorted(number(r['id']) for r in rows if number(r.get(n) or '0'))
                room = a[k + 1] - a[k]
                if len(ids) + 1 > room: raise ValueError(f'monsters: creature list {n} holds {room - 1}, {len(ids)} given')
                region += bytes(ids) + bytes(room - len(ids))
            out.append(Patch('X013.BIN', d.off('X013', a[0]), bytes(region)))
        return out


def creature_lists(d):
    a = CREATURES[d.tag]
    out = []
    for k in range(4):
        data = d.ram('X013', a[k], a[k + 1] - a[k])
        out.append(list(data[:data.index(0)]))
    return out


def alias_pairs(d, kind):
    m, a = ALIASES[d.tag][kind]
    data = d.read(m + '.BIN')
    o, out = d.off(m, a), []
    while data[o] != 0xFF:
        out.append((data[o], data[o + 1])); o += 2
    return out


def aliases(d):
    return {k: dict(alias_pairs(d, k)) for k in ('sprite', 'model')}


class MonsterAliases(Table):
    name = 'monster_aliases'
    key = ('kind', 'order')

    def available(self, d): return d.tag in ALIASES

    def columns(self, tag=None):
        return [Col('kind', 'raw', 0, desc='sprite (X005 0x06041824: the map sprite index a monster draws) or model (X014 '
                    '0x0609CED0: the combat model it uses); monsters not listed use their own id'),
                Col('order', 'u', 1, stored=False, desc='position in the list (the CSV\'s order is written)'),
                Col('monster', 'x', 1, desc='monster id', ref='monsters'), info('monster_name'),
                Col('alias', 'x', 1, desc='the sprite index / model it takes (another monster\'s)'), info('alias_name')]

    def read(self, d):
        rows = []
        for kind in ('sprite', 'model'):
            for k, (m, a) in enumerate(alias_pairs(d, kind)):
                rows.append(dict(kind=kind, order=str(k), monster=f'0x{m:02X}', monster_name=d.name('monsters', m),
                                 alias=f'0x{a:02X}', alias_name=d.name('monsters', a)))
        return rows

    def write(self, d, rows):
        out = []
        for kind in ('sprite', 'model'):
            m, a = ALIASES[d.tag][kind]
            pairs = [r for r in rows if r['kind'] == kind]
            data = b''.join(bytes((number(r['monster']), number(r['alias']))) for r in pairs) + b'\xFF'
            if len(pairs) > len(alias_pairs(d, kind)):
                raise ValueError(f'monster_aliases: the {kind} list has room for {len(alias_pairs(d, kind))} pairs')
            out.append(Patch(m + '.BIN', d.off(m, a), data))
        return out


TABLE = Monsters()
TABLES = [TABLE, MonsterAliases()]


# ----------------------------------------------------------------------------------------------- the per-battle bank
# docs/WIDE_MONSTER_IDS.md sections 5 (phase 4) and 6: the resolved stats rows of the types one battle uses, built from the
# master table (monster_types.csv). ONE format for the safe route's per-battle bank and the wide patch (the engine side:
# decomp/include/registry_monsters.h, read by x012_monster_init). Big-endian.
#
#   +0  'MBNK'   +4 u16 version (1)   +6 u16 count   +8 u16 row size (84 in phase 4, 104 with the look columns, 108 with
#   the specials' high bits)   +10 u16 index offset (16)   +12 u16 rows offset   +14 u16 0 (or the names' offset)
#   index  count x {u16 type_id, u16 row}, sorted by type_id (rows stay in the order given: stable)
#   rows   count x 84: +0 u16 type_id, +2 u8 legacy_id, +3 u8 0, +4 u16 flags, +6 u16 base_id, +8 76 bytes: the X019 row
#
# The bank FILE (the disc builder's _MBANK.BIN) is one slot of BANK_SLOT bytes per battle number (BANK_BATTLES slots), so the
# engine reads a battle's bank with one part-file read at battle * BANK_SLOT. Fields the later phases add (name message,
# look, sound ...) append to the row and raise the row size; the header says how big a row is. The row size stays a
# multiple of 4: the look columns' s32 scale (+96) is read as a word, which the SH-2 must find aligned in every row.
BANK_MAGIC, BANK_VERSION = b'MBNK', 1
BANK_STATS = 84                                              # the row's first 84 bytes: phase 4 (ids, flags, the 76-byte stats row)
BANK_ROW = 108                                               # phase 5 appends the look columns (BANK_LOOK, 20 bytes at +84);
                                                             # OPT_EXTENDED_SPECIALS phase 3 the specials' high bits (+104, 4 bytes)
BANK_SLOT, BANK_BATTLES = 0x2000, 128
BANK_ROWS_MAX = (BANK_SLOT - 16) // (BANK_ROW + 4)          # 73 rows in a slot (X019's rows area is 16,112 bytes)
# The specials' high bits (OPT_EXTENDED_SPECIALS, docs/EXTENDED_SPECIALS.md 3.2; registry_specials.h MON_ROW_SPEC_HI): at
# +104 of a bank row, u8 = the record's +0x7F (bits 2k, 2k + 1: bits 8-9 of special k, k = 0-3), then 3 bytes 0. The stats
# row keeps each special's low byte, so a special past 255 (S2's Tybalt: Flame Prison, 0x100) packs. x012_monster_init
# copies it with the switch on (a row size past 104); with the switch off the engine never reads it, and a monster with a
# special past 255 then has only its low byte (0x100 reads as 0, none)
SPEC_HI_AT = 104
SPEC_IDS = 0x400                                             # registry_specials.h SPEC_COUNT_WIDE: special ids 0-1023
# The look columns (phase 5, docs/WIDE_MONSTER_IDS.md section 6's type row), at +84 of a bank row, big-endian:
#   +84 u16 name_msg  +86 u16 sprite_sheet  +88 u16 hud_figure  +90 u16 model  +92 u16 categories (bit k: X013's list 5 + k)
#   +94 u8 sound  +95 u8 portrait  +96 s32 scale  +100 u8 miss_kind  +101 3 bytes 0
# A column the writer could not derive (a type no disc table names) holds its UNSET value and the engine falls back to
# its own table for that column: 0xFFFF (u16s), 0xFF (sound, portrait, miss_kind), 0 (scale; a real scale is 0x10000-ish).
# The sentinels of the original lists (0xFF ends the byte pairs, 0 ends the category lists, 999 and -1 end the portrait
# list) do not exist in the bank: a column per type has no end (8.5).
LOOK_STRUCT = '>HHHHHBBiBxxx'
LOOK_AT, LOOK_SIZE = BANK_STATS, 20
LOOK_UNSET = dict(name_msg=0xFFFF, sprite_sheet=0xFFFF, hud_figure=0xFFFF, model=0xFFFF, categories=0, sound=0xFF,
                  portrait=0xFF, scale=0, miss_kind=0xFF)
LOOK_ORDER = ('name_msg', 'sprite_sheet', 'hud_figure', 'model', 'categories', 'sound', 'portrait', 'scale', 'miss_kind')
assert struct.calcsize(LOOK_STRUCT) == LOOK_SIZE and LOOK_AT + LOOK_SIZE == SPEC_HI_AT and SPEC_HI_AT + 4 == BANK_ROW
assert BANK_ROW % 4 == 0
KRAKEN_SLOW = {'S3': (0xA4, 0xCA), 'S2': (0xA4, 0xA5), 'PD': (0xA4, 0x49), 'S1': ()}   # banks_build.py's list
NEUTRAL_LEGACY = 0xFE                                        # registry_monsters.h MON_LEGACY_NEUTRAL


def master_types(path=None):
    """{sf3sync_id: row} of the master table (Work/data/merged/monster_types.csv unless PATH)"""
    head, rows = read_csv(path or os.path.join(WORK_DATA, 'merged', 'monster_types.csv'))
    return {number(r['sf3sync_id']): r for r in rows}


def disc_ids(row, tag):
    """the type's monster ids on a disc (the space-separated ids of its `<tag>_id` cell)"""
    return [number(t) for t in (row.get(tag + '_id') or '').split()]


def kraken_types(master):
    """the types that are one of KRAKEN_SLOW's parts on any disc (OPT_FIX_KRAKEN_SLOW, banks_build.py)"""
    return {t for t, r in master.items() for tag, ids in KRAKEN_SLOW.items() if set(ids) & set(disc_ids(r, tag))}


# ----------------------------------------------------------------------------------------------- the look columns
# Derived from each disc's own tables (the engine's first-match semantics), keyed by the type's id on that disc:
#   sprite_sheet / hud_figure  X005's alias pairs {id, sheet} (S3, PD; 0xFF ends), else the id itself; the HUD table is
#                              indexed by the same value (X007 0x0605CCE0 + alias x 4). S1 and S2 have no such table
#                              in the data layer: the master's sprite_index column, else UNSET.
#   model                      X014's pairs {id, model} (S3, PD), else the id; S1/S2: the master's `model` column, else UNSET.
#   sound                      X007's pairs {id, music} (S3, PD; not listed: 5) or its per-id byte table (S1, S2).
#   portrait                   the FACE64M slot (the group's number: the groups are split by 999 in X017 / X008's list);
#                              not listed: UNSET (0xFF = the engine's -1).
#   categories                 the master's creature_magic / holy / demon / vandal (X013's lists 5-8, S3 and PD).
#   scale, miss_kind           from the model: X014's {model key, scale} list (0x0609AF64) and its model list (0x0609AEFC),
#                              S3's (model numbers are the project's own); miss_kind as x014_miss_kind works it out: the
#                              model (0 past the 210 monster models) | 0x2000, the four remaps, in the list 1, the models
#                              0x203F, 0x2041, 0x203B 2.
#   name_msg                   0x648 + the id for the S3 types; a type from 212 up with a name in the bank: 0x6400 + the id
#                              (bank_bytes' names; the engine reads the message from the id, MON_NAME_MSG), else UNSET.
LOOK_DISC_ORDER = ('S3', 'PD', 'S2', 'S1')
_look_cache = {}
MODEL_COUNT = 0x425 - 0x353
MODEL_REMAP = {0x2070: 0x2F4, 0x2080: 0x2A4, 0x209C: 0x384, 0x20A7: 0x324}


def _first_pairs(data, o):
    out = {}
    while data[o] != 0xFF:
        out.setdefault(data[o], data[o + 1]); o += 2
    return out


def disc_tables(tag):
    """the disc's own look tables, parsed: {sprite, model: {id: value}} (S3, PD), {sound: {id: music} or a list},
    {portrait: {class: slot}}"""
    if tag in _look_cache: return _look_cache[tag]
    import music, art
    d = disc(tag)
    t = {}
    if tag in ALIASES:
        t['sprite'] = _first_pairs(d.read(ALIASES[tag]['sprite'][0] + '.BIN'), d.off(*ALIASES[tag]['sprite']))
        t['model'] = _first_pairs(d.read(ALIASES[tag]['model'][0] + '.BIN'), d.off(*ALIASES[tag]['model']))
    x = d.read('X007.BIN')
    if tag in music.PAIRS: t['sound'] = _first_pairs(x, music.PAIRS[tag] - music.X007_BASE[tag])
    elif tag in music.MONSTER:
        a, n = music.MONSTER[tag]
        o = a - music.X007_BASE[tag]
        t['sound_by_id'] = list(x[o:o + n])
    f, o = art.MONSTER_PORTRAITS[tag][0]
    xf, port, g = d.read(f), {}, 0
    while True:
        v = struct.unpack_from('>h', xf, o)[0]; o += 2
        if v == -1: break
        if v == 999: g += 1
        else: port.setdefault(v, g)
    t['portrait'] = port
    _look_cache[tag] = t
    return t


def x014_lists():
    """S3's X014 model-keyed lists: the miss-kind models (s16, -1 ended) and the scale pairs (s32 {key, scale}, -1 ended)"""
    if 'x014' in _look_cache: return _look_cache['x014']
    d = disc('S3')
    miss, o = [], 0
    raw = d.ram('X014', 0x0609AEFC, 0x200)
    while struct.unpack_from('>h', raw, o)[0] != -1: miss.append(struct.unpack_from('>H', raw, o)[0] | 0x2000); o += 2
    raw = d.ram('X014', 0x0609AF64, 0x400)
    scale, o = {}, 0
    while struct.unpack_from('>i', raw, o)[0] != -1:
        scale.setdefault(struct.unpack_from('>i', raw, o)[0], struct.unpack_from('>i', raw, o + 4)[0]); o += 8
    _look_cache['x014'] = (miss, scale)
    return miss, scale


def model_miss_scale(model):
    """x014_miss_kind and x014_model_scale_of for a monster whose (alias-resolved) model is MODEL"""
    miss, scale = x014_lists()
    mid = (model if model < MODEL_COUNT else 0) | 0x2000
    mid = MODEL_REMAP.get(mid, mid)
    kind = 1 if mid in miss else 0
    if mid in (0x203F, 0x2041, 0x203B): kind = 2
    return kind, scale.get(0x2000 | model, 0x10000)


def type_look(t, master, scenario='S3'):
    """the look columns of type T (a dict of LOOK_ORDER's names): from the first disc (SCENARIO's, then S3, PD, S2, S1)
    whose tables name the type; a column no table gives is left out (UNSET)"""
    row = master[t]
    look = {}
    cats = 0
    for k, c in enumerate(CREATURE_COLS):
        if number(row.get(c) or '0'): cats |= 1 << k
    look['categories'] = cats
    for tag in dict.fromkeys((scenario,) + LOOK_DISC_ORDER):
        ids = disc_ids(row, tag)
        if not ids: continue
        i, tb = ids[0], disc_tables(tag)
        if 'sprite' in tb:
            look['sprite_sheet'] = look['hud_figure'] = tb['sprite'].get(i, i)
            look['model'] = tb['model'].get(i, i)
        else:
            sp, md = row.get('sprite_index'), row.get('model')
            if sp: look['sprite_sheet'] = look['hud_figure'] = number(sp)
            if md: look['model'] = number(md)
        if 'sound' in tb: look['sound'] = tb['sound'].get(i, 5)
        elif i < len(tb['sound_by_id']): look['sound'] = tb['sound_by_id'][i]
        if i in tb['portrait']: look['portrait'] = tb['portrait'][i]
        if tag == 'S3': look['name_msg'] = 0x648 + i
        break
    if 'model' in look:
        look['miss_kind'], look['scale'] = model_miss_scale(look['model'])
    return look


def split_specials(row):
    """a master row's specials as the record holds them: (the row with each special's low byte, the +0x7F byte of their
    high bits). A monster has four (special1-4, k = 0-3: bits 2k, 2k + 1); special5-12 are one byte (0 on every disc).
    Ids past 1023 are refused (docs/EXTENDED_SPECIALS.md 3.2)"""
    row, hi = dict(row), 0
    for k in range(12):
        c = f'special{k + 1}'
        v = number(row.get(c) or '0')
        if v < 256: continue
        if k >= 4: raise ValueError(f'{c} = {v:#x}: a monster\'s specials 5-12 are one byte')
        if v >= SPEC_IDS: raise ValueError(f'{c} = {v:#x}: special ids are 0-{SPEC_IDS - 1:#x}')
        row[c] = f'{v & 0xFF:#04x}'
        hi |= (v >> 8) << (2 * k)
    return row, hi


CRITICAL_HIT = 1          # special id 1 (X013: the default when nothing qualifies; names message 0x71C)


def enemy_criticals(rec):
    """OPT_ENEMY_CRITICALS (decomp/include/options.h): one 76-byte monster record with Critical Hit in its first special
    when all four specials (+0x28..+0x2B) are blank; map objects (+0x36 = 1: barrels, gates; they never attack) and every
    record with a special stay as they are. The engine's chance by the number of specials then applies."""
    if rec[0x28:0x2C] != bytes(4) or rec[0x36] == 1: return bytes(rec)
    out = bytearray(rec); out[0x28] = CRITICAL_HIT
    return bytes(out)


def enemy_criticals_table(recs):
    """a table of 76-byte records (record 0 first) with enemy_criticals applied to each"""
    return b''.join(enemy_criticals(recs[o:o + 76]) for o in range(0, len(recs), 76))


def bank_rows(types, master, scenario='S3', kraken_slow=False, base=None, flags=None, criticals=False, poison=False):
    """[dict(type_id, legacy_id, flags, base_id, stats, spec_hi)] for the type ids TYPES (duplicates dropped, order kept).
    The stats are the master row packed as an X019 record (all 76 bytes), each special's low byte; spec_hi the high bits of
    the four specials (the record's +0x7F: OPT_EXTENDED_SPECIALS; 0 for a type whose specials are all below 256).
    legacy_id: the type's id on SCENARIO's disc (the first, where a type has several: `ambiguous`), else the neutral id for
    a type with none; a type id below 256 with no id on that disc is its own. kraken_slow: OPT_FIX_KRAKEN_SLOW's 20 / 20 in
    the parts whose Slow and Support are 0 / 0. BASE and FLAGS map type id -> base type id / flag bits (variants, later:
    default the type itself, 0). poison: OPT_POISON_ELEMENT's Poison resistance (0 -> the average of Dark, Wind and Ice: poison_res.py)"""
    kraken = kraken_types(master) if kraken_slow else set()
    out, seen = [], set()
    for t in types:
        if t in seen: continue
        seen.add(t)
        if t not in master: raise ValueError(f'monster type {t:#x} is not in the master table')
        row, hi = split_specials(master[t])
        st = bytearray(LAYOUT.pack(row))
        if t in kraken and st[0x3E:0x40] == bytes(2): st[0x3E:0x40] = bytes((20, 20))
        if criticals and not hi: st = bytearray(enemy_criticals(st))     # (13 Dec 2026, review) a special of 256 and up has a low byte
                                                                         # of 0 there: it has one (Tybalt's Flame Prison, 0x100)
        if poison:
            import poison_res
            st = bytearray(poison_res.monster_record(st))
        ids = disc_ids(master[t], scenario)
        legacy = ids[0] if ids else (t if t < 256 else NEUTRAL_LEGACY)
        out.append(dict(type_id=t, legacy_id=legacy, flags=(flags or {}).get(t, 0), base_id=(base or {}).get(t, t),
                        stats=bytes(st), spec_hi=hi, ambiguous=len(ids) > 1, look=type_look(t, master, scenario)))
    return out


NAME_MARK, NAME_FIRST, NAME_ROW, NAME_CODES, NAME_MAX = 0x6400, 212, 36, 16, 48     # registry_monsters.h's MON_NAME_*


def name_codes(name):
    """a name's text codes (u16, 0-ended, at most NAME_CODES - 1 characters): text with {XXXX} escapes, or a list of codes"""
    if isinstance(name, str):
        sys.path.insert(0, os.path.join(HERE, '..', 'text'))
        import x5lib
        name = x5lib.text_to_codes(name)
    codes = [c & 0xFFFF for c in name]
    codes = codes[:codes.index(0)] if 0 in codes else codes
    if len(codes) > NAME_CODES - 1: raise ValueError(f'a name holds {NAME_CODES - 1} characters, {len(codes)} given')
    return codes + [0] * (NAME_CODES - len(codes))


def bank_bytes(rows, names=None):
    """one battle's bank: the format above. NAMES {type_id: text or codes} are the names of the types from NAME_FIRST up
    (message NAME_MARK + id; the engine's name block holds NAME_MAX): header +14 is their section's offset (0 none)"""
    n = len(rows)
    if n > BANK_ROWS_MAX: raise ValueError(f'a bank holds {BANK_ROWS_MAX} types, {n} given')
    if len({r['type_id'] for r in rows}) != n: raise ValueError('a type twice in one bank')
    names = names or {}
    if len(names) > NAME_MAX: raise ValueError(f'a battle shows {NAME_MAX} new names at most, {len(names)} given')
    for t in names:
        if t < NAME_FIRST: raise ValueError(f'type {t}: ids below {NAME_FIRST} keep the original names (message 0x648 + id)')
        if not t < 0x400: raise ValueError(f'type {t}: the marks cover 1024 ids')
    ix = 16
    rows_off = ix + 4 * n
    names_off = (rows_off + n * BANK_ROW + 3) & ~3 if names else 0
    out = bytearray(BANK_MAGIC) + struct.pack('>HHHHHH', BANK_VERSION, n, BANK_ROW, ix, rows_off, names_off)
    for k, r in sorted(enumerate(rows), key=lambda e: e[1]['type_id']):
        out += struct.pack('>HH', r['type_id'], k)
    for r in rows:
        assert len(r['stats']) == 76
        lk = dict(LOOK_UNSET, **r.get('look', {}))
        if r['type_id'] in names: lk['name_msg'] = NAME_MARK + r['type_id']
        out += struct.pack('>HBBHH', r['type_id'], r['legacy_id'], 0, r['flags'], r['base_id']) + r['stats']
        out += struct.pack(LOOK_STRUCT, *[lk[k] for k in LOOK_ORDER])
        out += struct.pack('>B3x', r.get('spec_hi', 0))
    if names:
        out += bytes(names_off - len(out)) + struct.pack('>HH', len(names), 0)
        for t in sorted(names): out += struct.pack('>HH%dH' % NAME_CODES, t, 0, *name_codes(names[t]))
    return bytes(out)


def parse_names(data):
    """-> {type_id: codes (to the 0)} of a bank's names section"""
    off = struct.unpack_from('>H', data, 14)[0]
    if not off: return {}
    n = struct.unpack_from('>H', data, off)[0]
    out = {}
    for k in range(n):
        v = struct.unpack_from('>HH%dH' % NAME_CODES, data, off + 4 + k * NAME_ROW)
        out[v[0]] = list(v[2:v[2:].index(0) + 2])
    return out


def parse_bank(data):
    """-> [dict(type_id, legacy_id, flags, base_id, stats, look, spec_hi)] in row order (look and spec_hi when the rows
    have them), and the index [(type_id, row)] (read back)"""
    magic, ver, n, rsize, ix, ro, _ = struct.unpack_from('>4sHHHHHH', data, 0)
    if magic != BANK_MAGIC or ver != BANK_VERSION: raise ValueError('not a monster bank')
    rows = []
    for k in range(n):
        o = ro + k * rsize
        t, leg, _, fl, base = struct.unpack_from('>HBBHH', data, o)
        row = dict(type_id=t, legacy_id=leg, flags=fl, base_id=base, stats=bytes(data[o + 8:o + 8 + 76]))
        if rsize >= SPEC_HI_AT: row['look'] = dict(zip(LOOK_ORDER, struct.unpack_from(LOOK_STRUCT, data, o + LOOK_AT)))
        if rsize > SPEC_HI_AT: row['spec_hi'] = data[o + SPEC_HI_AT]
        rows.append(row)
    return rows, [struct.unpack_from('>HH', data, ix + 4 * k) for k in range(n)]


def bank_file(banks):
    """the bank file: {battle number: one battle's bank} -> BANK_BATTLES slots of BANK_SLOT bytes (battles with no bank:
    zeros, which the engine reads as no rows)"""
    if any(not 0 <= b < BANK_BATTLES for b in banks): raise ValueError(f'battle numbers are 0-{BANK_BATTLES - 1}')
    out = bytearray()
    for b in range(BANK_BATTLES):
        d = banks.get(b, b'')
        if len(d) > BANK_SLOT: raise ValueError(f'battle {b}: bank of {len(d)} bytes, a slot is {BANK_SLOT}')
        out += d + bytes(BANK_SLOT - len(d))
    return bytes(out)


def battle_types(unit_rows, file):
    """the monster type ids a battle file places (the battle_units rows' `unit`: 0xFFFF is a force member's place)"""
    out = []
    for r in unit_rows:
        if r['file'] == file:
            u = number(r['unit'])
            if u != 0xFFFF and u not in out: out.append(u)
    return out

def bank_main(argv):
    """python -I monsters.py bank OUT_FILE [--scenario S3] [--kraken-slow] [--master CSV] BATTLE=BATTLEFILE[+TYPE,TYPE..] ...
    writes the bank file (one slot a battle number): each battle's types are the monster ids its battle file places
    (battle_units.csv of the merged tables), plus any listed after '+' (a battle that takes stored allies or makes
    monsters later must list them). The master table's ids are S3's for S3 (the types' own ids); other scenarios name their
    battles' types by their disc ids, so give --scenario and the disc ids are looked up: a placement id P of that disc is
    the type whose `<scenario>_id` holds P."""
    import argparse
    ap = argparse.ArgumentParser(prog='monsters.py bank')
    ap.add_argument('out')
    ap.add_argument('battles', nargs='+', help='NUMBER=X1BTLnnn.BIN[+0x51,0xA8]')
    ap.add_argument('--scenario', default='S3', choices=TAGS)
    ap.add_argument('--kraken-slow', action='store_true', help="OPT_FIX_KRAKEN_SLOW's values")
    ap.add_argument('--master')
    ap.add_argument('--units')
    a = ap.parse_args(argv)
    master = master_types(a.master)
    by_disc = {i: t for t, r in master.items() for i in disc_ids(r, a.scenario)}
    head, units = read_csv(a.units or os.path.join(WORK_DATA, 'merged', 'battle_units.csv'))
    units = [r for r in units if r['scenario'] == a.scenario]
    banks = {}
    for spec in a.battles:
        num, _, rest = spec.partition('=')
        fname, _, extra = rest.partition('+')
        ids = battle_types(units, fname) + [number(x) for x in extra.split(',') if x]
        types = [by_disc[i] for i in ids]
        rows = bank_rows(types, master, a.scenario, a.kraken_slow)
        banks[int(num)] = bank_bytes(rows)
        print(f'battle {num} ({fname}): {len(rows)} types, {len(banks[int(num)])} bytes'
              + (f', ambiguous legacy ids: {[hex(r["type_id"]) for r in rows if r["ambiguous"]]}' if any(r['ambiguous'] for r in rows) else ''))
    open(a.out, 'wb').write(bank_file(banks))
    print(f'{a.out}: {BANK_BATTLES} slots of {BANK_SLOT} bytes')


if __name__ == '__main__':
    if sys.argv[1:2] == ['bank']:
        bank_main(sys.argv[2:])
        sys.exit(0)
    for t in sys.argv[1:] or TAGS:
        d = disc(t)
        for tb in TABLES:
            print(t, tb.name, round_trip(tb, d) if tb.available(d) else 'not on this disc')
