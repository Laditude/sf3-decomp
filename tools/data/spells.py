"""spells: the spell records (X002, 20 bytes: a header and 4 levels) with each spell's combat effect slot (X014, S3 and
the PD); weapon_spells: the spells weapons cast on a hit (X002, 5 bytes: the spell and its level at each weapon-skill
level). docs/DATA_TABLES.md "spells", "weapon_spells".

    python -I spells.py [TAG ...]      round trip"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Field, Layout, ArrayTable, Patch, info, disc, number, round_trip, TAGS, ELEMENTS

W = 'X002 spell record (x002_spell_data, export 39: 0x0602F16C + 20 x id)'
# X002 file offset of the records and their count; the weapon spells follow them (rows, count)
SPELLS = dict(S1=(0x4328, 52), S2=(0x469C, 61), S3=(0x516C, 74), PD=(0x521C, 77))
WEAPON_SPELLS = dict(S1=21, S2=24, S3=31, PD=31)
# X014's spell -> EFFECT.BIN slot table (s16 per spell; 0x06098F28): S1 and S2 not located yet
EFFECT_SLOTS = dict(S3=0x0609B0D0, PD=0x0609B1B0)


def _layout():
    c = lambda *a, **k: Col(*a, **k)
    f = [Field(c('target', desc='1 enemies (attack), 2 allies (heal/support), 3 the caster\'s side as in Blessing 0x46; '
                 'spells are doubled in EXP unless 2', where=W + ' +0; X013 0x060821C8'), 0),
         Field(c('kind', desc='0 damage, 2 healing (X013 0x06081DA8)', where=W + ' +1'), 1),
         Field(c('element', desc='0 earth (none) 1 fire 2 ice 3 spark 4 wind 5 light 6 dark (resistance index)', where=W + ' +2'), 2),
         Field(c('formula', desc='damage formula: 0 magic (power + magic bonus vs resistance), 1 breath, 2 fixed',
                 where=W + ' +3; X013 0x06081AD8'), 3)]
    for lv in range(4):
        o = 4 + 4 * lv
        p = f'L{lv + 1}_'
        f += [Field(c(p + 'range_max', 'u', 0.5, desc=f'level {lv + 1}: farthest target (cells; at most 3: X012\'s diamond '
                      'table, 5 with the Framework item New Attack Targeting; 9/8 = Tremor\'s and Rockfall\'s scene markers)', where=W + f' +{o} high nibble; X012 0x060733FC'), o, 'hi'),
              Field(c(p + 'range_min', 'u', 0.5, desc='nearest target (cells)', where=W + f' +{o} low nibble'), o, 'lo'),
              Field(c(p + 'area', desc='area: 1 one cell, 2 plus (5), 3 diamond radius 2 (13), 4 everyone; an unused level reads '
                      'range 0, area 1, MP 0, power 0', where=W + f' +{o + 1}; X012 0x06072450, shapes 0x0607B9D8'), o + 1),
              Field(c(p + 'mp', desc='MP cost', where=W + f' +{o + 2}'), o + 2),
              Field(c(p + 'power', desc='power (damage or healing; Attack/Resist buffs: not used, the engine adds 15 / 30)',
                      where=W + f' +{o + 3}'), o + 3)]
    return Layout(20, f).check()


LAYOUT = _layout()


def levels(rec):
    return max((lv + 1 for lv in range(4) if rec[4 + 4 * lv] or rec[6 + 4 * lv] or rec[7 + 4 * lv]), default=0)


class Spells(ArrayTable):
    name = 'spells'
    merge = 'id'
    id_col = Col('id', 'x', 1, desc='spell id (one byte everywhere: record +0x24.., learn lists, item +22, monster slots)',
                 where='record +0x24..+0x29')

    def layout(self, d): return LAYOUT

    def where(self, d):
        o, n = SPELLS[d.tag]
        return [('X002.BIN', o)], n

    def info_cols(self):
        return [(None, info('name', 'English name (message spells + id)')),
                (None, info('levels', 'levels defined (a level with a range, MP or power)')),
                ('element', info('element_name')),
                ('L4_power', Col('effect_slot', 's', 2, desc='EFFECT.BIN overlay slot of its combat animation (shared: '
                                 'Tornado/Wind Storm, Heal/Aura, ...); S3 and the PD only', where='X014 0x0609B0D0 + 2 x id '
                                 '(PD 0x0609B1B0); X014 0x06098F28'))]

    def info(self, d, i, rec):
        out = dict(name=d.name('spells', i), levels=str(levels(rec)),
                   element_name=ELEMENTS[rec[2]] if rec[2] < len(ELEMENTS) else str(rec[2]))
        if d.tag in EFFECT_SLOTS:
            out['effect_slot'] = str(int.from_bytes(d.ram('X014', EFFECT_SLOTS[d.tag] + 2 * i, 2), 'big', signed=True))
        return out

    def write(self, d, rows):
        out = super().write(d, rows)
        if d.tag in EFFECT_SLOTS:
            by = {number(r['id']): r for r in rows}
            n = self.where(d)[1]
            data = b''.join((number(by[i]['effect_slot']) & 0xFFFF).to_bytes(2, 'big') for i in range(n))
            out.append(Patch('X014.BIN', d.off('X014', EFFECT_SLOTS[d.tag]), data))
        return out


WS = 'X002 weapon-spell row (0x0602F734 + 5 x row; item modifier kind 17)'


class WeaponSpells(ArrayTable):
    name = 'weapon_spells'
    merge = 'id'
    id_col = Col('row', 'x', 1, desc='row number: the value of an item\'s modifier of kind 17 (row 0 is empty)',
                 where='item row +14.. (kind 17)')

    def layout(self, d):
        c = lambda *a, **k: Col(*a, **k)
        f = [Field(c('spell', 'x', 1, desc='the spell cast on a hit', where=WS + ' +0', ref='spells'), 0)]
        f += [Field(c(f'level_skill{k}', desc=f'its level while the wielder\'s skill in the weapon type is {k} (0 = none)',
                      where=WS + f' +{k + 1}; X002 recompute -> record +0x2A/+0x2B'), k + 1) for k in range(4)]
        return Layout(5, f).check()

    def where(self, d):
        o, n = SPELLS[d.tag]
        return [('X002.BIN', o + 20 * n)], WEAPON_SPELLS[d.tag]

    def info_cols(self):
        return [('spell', info('spell_name'))]

    def info(self, d, i, rec):
        return dict(spell_name=d.name('spells', rec[0]) if rec[0] else '')


TABLE = Spells()
WEAPON_TABLE = WeaponSpells()
TABLES = [TABLE, WEAPON_TABLE]

if __name__ == '__main__':
    for t in sys.argv[1:] or TAGS:
        for tb in TABLES: print(t, tb.name, round_trip(tb, disc(t)))
