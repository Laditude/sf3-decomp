"""items: every item row of a disc (X002, 24 bytes) with its icon offset (X011, info: the art table item_icons writes
those offsets), and the merged 318-id table the item
registry defines (data/registry/items.json, tools/registry/items.py): S3's values, plus a column per scenario and
field where that scenario's disc has another value (docs/DATA_TABLES.md "items").

    python -I items.py TAG        round trip of one disc's table (S1, S2, S3, PD)"""
import os, sys, json, importlib.util
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Field, Layout, ArrayTable, Patch, info, disc, number, round_trip, EFFECTIVE, REPO, TAGS

_spec = importlib.util.spec_from_file_location('registry_items', os.path.join(REPO, 'tools', 'registry', 'items.py'))
reg_items = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(reg_items)
REGISTRY = reg_items.load_registry()
h = reg_items.h

W = 'X002 item row (x002_item_row 0x0602BC48: 0x0602D54C + 24 x id)'
ITEM = lambda name, desc, **k: Col(name, 'x', 2, desc=desc, where=k.pop('where', ''), ref='items', width=3, **k)


class ModValue(Field):
    """a modifier's value byte: signed for stat kinds, an id (0-255) for kinds 17 and 18"""
    def put(self, rec, v):
        if v is None: raise ValueError(f'{self.col.name}: empty')
        if not -128 <= v <= 255: raise ValueError(f'{self.col.name}: {v} out of range -128..255')
        rec[self.off] = v & 0xFF


class AreaField(Field):
    """(ATTACK_AREA, 3 Dec 2026; the owner's CP1) a weapon's area as a column of its own: 0 none, 1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3. It is
    not stored: it reads and writes the item modifier of kind 23 (one of the four {kind, value} pairs, row +14..+21; docs/DATA_TABLES.md). It
    comes after the modifier columns: an empty cell leaves the modifiers as they are; a value that agrees with the modifiers changes nothing;
    a value on a row with no kind 23 puts one in the first free pair (an error when all four are in use); a row whose modifier columns hold a
    kind 23 and whose area column says something else is an error (change one of the two)"""
    virtual = True

    def __init__(self, col):
        super().__init__(col, 0)

    @staticmethod
    def _slot(rec):
        for k in range(4):
            if rec[14 + 2 * k] == 23: return k
        return None

    def get(self, rec):
        k = self._slot(rec)
        return rec[15 + 2 * k] if k is not None else 0

    def put(self, rec, v):
        if v is None: return
        if not 0 <= v <= 3: raise ValueError(f'area: {v} is not 0 (none), 1 (Cleave), 2 (Pierce 1x2) or 3 (Pierce 1x3)')
        k = self._slot(rec)
        if k is not None:
            if rec[15 + 2 * k] != v:
                raise ValueError(f'area: the area column says {v} but modifier {k + 1} is kind 23 value {rec[15 + 2 * k]}: change one of them')
            return
        if not v: return
        for k in range(4):
            if rec[14 + 2 * k] == 0 and rec[15 + 2 * k] == 0:
                rec[14 + 2 * k], rec[15 + 2 * k] = 23, v
                return
        raise ValueError('area: all four modifier pairs are in use: no room for the area')


AREA_NAMES = {0: '', 1: 'Cleave 3x1', 2: 'Pierce 1x2', 3: 'Pierce 1x3'}


def _layout():
    c = lambda *a, **k: Col(*a, **k)
    f = [Field(c('price', 'u', 2, desc='price in gold (selling: half)', where=W + ' +0'), 0),
         Field(c('type', 'x', 1, desc='item type: 1 consumable, 0-9 not worn, 10-99 weapon types (type / 10 < 10), '
                 '100+ accessory types, 0x81 an accessory any class may wear', where=W + ' +2; X002 0x0602BE40, 0x0602BC84'), 2),
         Field(c('flags', 'x', 1, desc='bits: 1 cursed, 2 can crack, 4 healing, 8 cannot unequip, 0x10 rare (counted when '
                 'sold), 0x20 rare message only, 0x40 healing (higher tier), 0x80 depot byte counter (S3)', where=W + ' +3'), 3),
         Field(c('requires', 'x', 1, desc='equip rules, bits: 1 promoted, 2 second promotion, 4 hero list (hero_list), '
                 '8 male, 0x10 female', where=W + ' +4; x002_can_equip 0x0602BC84'), 4),
         Field(c('range_max', 'u', 0.5, desc='attack range, farthest (cells; 4 and 5 need the Framework item New Attack Targeting, whose reach is the plain diamond: cells within that many steps; 6 and more reach nothing)', where=W + ' +5 high nibble; X012 0x0607337C, diamonds 0x0607B97C'), 5, 'hi'),
         Field(c('range_min', 'u', 0.5, desc='attack range, nearest (cells; at most the farthest; 0 and 1 are the same)', where=W + ' +5 low nibble'), 5, 'lo'),
         Field(c('attack', desc='attack added when worn', where=W + ' +6'), 6),
         Field(c('defence', desc='defence added when worn', where=W + ' +7'), 7),
         Field(c('attack_rank', desc='row of the weapon-skill attack bonus (weapon_ranks): bonus = attack_bonus[rank][skill '
                 'level]', where=W + ' +8; X002 recompute, table 0x0602D39C'), 8),
         Field(c('spell_rank', desc='row of the weapon-skill magic bonus (weapon_ranks)', where=W + ' +9; X013 0x06081A54, '
                 'table 0x06086D04'), 9)]
    for k, o in ((1, 10), (2, 12)):
        f += [Field(c(f'eff{k}', desc=f'effectiveness type {k}: 1 Sword, 2 Lance, 3 Axe/Mace, 4 Bow, 5 Magic, 6 Holy, '
                      '7 Demon, 8 Vandal (the weapon triangle and creature lists)', where=W + f' +{o}; X013 0x06081754'), o),
              Field(c(f'eff{k}_power', desc=f'damage added when effectiveness {k} applies', where=W + f' +{o + 1}'), o + 1)]
    for k in range(4):
        o = 14 + 2 * k
        f += [Field(c(f'mod{k + 1}_kind', desc='stat modifier kind: 1 attack, 2 defence, 3 agility, 4 move, 5 luck, 6 turns, '
                      '7 HP regen, 8 MP regen, 9-16 resistances (earth .. poison), 17 weapon spell (value = weapon_spells row), '
                      '18 weapon special (value = special id), 19 critical, 20 counter (S1 engine only), 21 effect 21, 23 weapon area (needs the '
                      'Framework item New Attack Targeting and its Cleave/Pierce setting: value 1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3)',
                      where=W + f' +{o}; X002 recompute 0x0602AB00'), o),
              ModValue(c(f'mod{k + 1}_value', 's', desc='its value: signed for the stat kinds; for kind 17 the '
                         'weapon_spells row and for kind 18 the special id (written unsigned)', where=W + f' +{o + 1}'), o + 1)]
    f += [Field(c('use_spell', 'x', 1, desc='the spell it casts when used (0 none)', where=W + ' +22', ref='spells'), 22),
          Field(c('use_level', desc='that spell\'s level (1-4)', where=W + ' +23'), 23),
          AreaField(c('area', desc='a weapon area (needs the Framework item New Attack Targeting and its Cleave/Pierce setting): 0 none, '
                      '1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3. Not stored of its own: it is the modifier of kind 23 (an empty cell leaves the '
                      'modifier columns as they are)', where=W + ' +14..+21 (a modifier pair of kind 23)'))]
    return Layout(24, f).check()


LAYOUT = _layout()
FIELD_NAMES = [n for n, *_ in reg_items.FIELDS]


def _flags(v, names): return ', '.join(n for b, n in names if v & b)


class Items(ArrayTable):
    name = 'items'
    key = ('id',)
    merge = 'id'
    id_col = ITEM('id', 'item id (S3 numbering on S3; each disc its own numbering in Work/data/<disc>; the merged table '
                  'uses the registry\'s ids, docs/REGISTRY.md)', where='record words +0x2C/+0x2E/+0x30 (low 9 bits)')

    def layout(self, d): return LAYOUT

    def where(self, d):
        r = REGISTRY['sources'][d.tag]['rows']
        return [(r['file'], h(r['addr']) - h(r['base']))], h(r['count'])

    def info_cols(self):
        return [(None, info('name', 'English name (text bank, message items + id)', 'X5 bank')),
                (None, info('description', 'English description (message descs + id)', 'X5 bank')),
                ('type', info('type_name', 'the type\'s name (message types + type)')),
                ('flags', info('flag_names', 'the flags in words')),
                ('requires', info('requires_names', 'the equip rules in words')),
                ('eff1', info('eff1_name')), ('eff2', info('eff2_name')),
                ('mod1_kind', info('mod1_name')), ('mod2_kind', info('mod2_name')), ('mod3_kind', info('mod3_name')),
                ('mod4_kind', info('mod4_name')),
                ('area', info('area_name', 'the area in words: Cleave 3x1, Pierce 1x2, Pierce 1x3 (empty: none)')),
                ('use_spell', info('use_spell_name')),
                ('use_level', info('icon_offset', 'the icon\'s byte offset in ITEM_CG.DAT, for reading: the writer '
                                   'ignores it; which icon an item shows is the art table item_icons (DATA_TABLES.md '
                                   '§9a), whose writer works these offsets out from ITEM_CG.DAT as built',
                                   'X011 icon offsets (u32 per item; copies in X021, X026)'))]

    def info(self, d, i, rec):
        v = LAYOUT.unpack(rec)
        g = lambda k: number(v[k])
        out = dict(name=d.name('items', i), description=d.name('descs', i) if i < d_count(d) else '',
                   type_name='Item' if g('type') == 1 else d.name('types', g('type')) if g('type') else '',
                   flag_names=_flags(g('flags'), reg_items.FLAG_NAMES), requires_names=_flags(g('requires'), reg_items.REQ_NAMES),
                   eff1_name=EFFECTIVE.get(g('eff1'), ''), eff2_name=EFFECTIVE.get(g('eff2'), ''),
                   use_spell_name=d.name('spells', g('use_spell')) if g('use_spell') else '')
        out['area_name'] = AREA_NAMES.get(LAYOUT.fields[-1].get(rec), '')
        for k in range(1, 5):
            kind, val = g(f'mod{k}_kind'), rec[15 + 2 * (k - 1)]
            out[f'mod{k}_name'] = reg_items.STAT.get(kind, '') if kind else ''
            if kind == 17:
                out[f'mod{k}_value'] = str(val)
                out[f'mod{k}_name'] += f' (row {val})'
            elif kind == 18:
                out[f'mod{k}_value'] = str(val)
                out[f'mod{k}_name'] += f' ({d.name("specials", val)})'
        out['icon_offset'] = f'0x{self.icons(d)[i]:08X}'
        return out

    def icons(self, d):
        ic = REGISTRY['sources'][d.tag]['icons']['offsets']
        n = self.where(d)[1]
        data = d.read(ic['file'])
        o = h(ic['at'])
        return [int.from_bytes(data[o + 4 * k:o + 4 * k + 4], 'big') for k in range(n)]

def d_count(d): return Items().where(d)[1]


TABLE = Items()


# ----------------------------------------------------------------------------------------------- the merged table
def merged():
    """-> (header, rows): one row per registry id; S3's values (an appended item: its own disc's row); for each field
    and scenario where that scenario's disc holds another value for the same item, a column '<field>@<disc>'"""
    discs = reg_items.read_discs(REGISTRY)
    rows, problems = reg_items.merge(REGISTRY, discs)
    differing = {}                      # field -> set of tags
    for e in rows:
        for t, dd in e['differs'].items():
            for k in dd: differing.setdefault(k, set()).add(t)
    col_of = {'req': 'requires'}
    out = []
    for e in rows:
        src = disc(e['source'])
        rec = bytes.fromhex(e['row'])
        r = dict(id=f"0x{e['id']:03X}", key=e['key'], source=e['source'], record=f"0x{e['record']:03X}")
        for t in TAGS:
            r[f'on_{t}'] = ' '.join(f'0x{x:03X}' for x in e['present'].get(t, []))
        r.update(LAYOUT.unpack(rec))
        r.update(TABLE.info(src, e['record'], rec))
        r['name'] = e['names'].get(e['source'], '')
        r['description'] = e['descs'].get(e['source'], '')
        for t, dd in e['differs'].items():
            for k, (_, theirs) in dd.items():
                r[f'{col_of.get(k, k)}@{t}'] = str(theirs)
        out.append(r)
    head = ['id', 'key', 'source', 'record'] + [f'on_{t}' for t in TAGS] + [c.name for c in TABLE.columns('S3')[1:]]
    extra = []
    for k in FIELD_NAMES:
        for t in TAGS:
            if t in differing.get(k, ()): extra.append(f'{col_of.get(k, k)}@{t}')
    return head + extra, out, problems


def pack_merged(rows):
    """the build's item table: 24 bytes per merged id, in id order (ids must run 0..n-1)"""
    by = {number(r['id']): r for r in rows}
    n = max(by) + 1
    missing = [i for i in range(n) if i not in by]
    if missing: raise ValueError(f'items: ids missing {missing[:8]}')
    return b''.join(LAYOUT.pack(by[i]) for i in range(n))


if __name__ == '__main__':
    for t in sys.argv[1:] or TAGS:
        print(t, round_trip(TABLE, disc(t)))
