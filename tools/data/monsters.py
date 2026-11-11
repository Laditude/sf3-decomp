"""monsters: every monster record of a disc (X019, 0x4C bytes: the unit record from +0x10, copied at a battle's start by
X012 0x0607534C) with the creature lists the weapon triangle tests (X013; S3 and the PD); monster_aliases: the
monster -> sprite index and monster -> combat model pairs (X005, X014; S3 and the PD). The merged table of enemy types
(one row per distinct type, its id on each disc) is made by tools/data/merge.py. docs/DATA_TABLES.md, MONSTER_BANKS.md.

    python -I monsters.py [TAG ...]      round trip"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import (Col, Field, Layout, Table, ArrayTable, Patch, info, disc, number, round_trip, TAGS, ELEMENTS,
                    MOVEMENT)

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
        f.append(Field(c(f'res_{e}', 's', desc=f'{e} resistance, percent' + (' (not read: no eighth element)' if e == 'unused' else ''),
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

if __name__ == '__main__':
    for t in sys.argv[1:] or TAGS:
        d = disc(t)
        for tb in TABLES:
            print(t, tb.name, round_trip(tb, d) if tb.available(d) else 'not on this disc')
