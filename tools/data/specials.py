"""specials: the weapon specials' parameters (X013 table A, 4 bytes each) with their names and the status lists each
one is on (X013, S3 and the PD); special_effects: the special -> effect descriptor list (X013 table E); special_chance:
a special's trigger chance by how many can fire (X013 table C); effect_types: effect type -> EFFECT.BIN slot (X014 table
F; S3 and the PD). docs/SPECIALS.md, docs/DATA_TABLES.md.

    python -I specials.py [TAG ...]      round trip"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Field, Layout, Table, ArrayTable, Patch, info, disc, number, round_trip, TAGS, ELEMENTS

# table A (X013): address and entries (one per special id; a 0xFF byte follows the last)
POWER = dict(S1=(0x06087104, 188), S2=(0x06086FDC, 201), S3=(0x06086D18, 256), PD=(0x06086BF4, 256))
# status lists (X013 0x06082608 tests membership; 0-ended ascending byte lists): S3 addresses, the PD's are 0x124 lower;
# S1 and S2 keep these rules in code or elsewhere (not located)
LISTS = [('drain', 0x0608711C), ('death1', 0x06087128), ('death2', 0x06087140), ('list_copy', 0x06087148),
         ('freeze', 0x06087150), ('sleep', 0x06087158), ('slow', 0x06087160), ('paralyse', 0x0608716C),
         ('charm', 0x06087180), ('confuse', 0x06087188), ('illusion', 0x0608719C), ('antimagic', 0x060871AC),
         ('poison', 0x060871B4), ('unknown', 0x060871BC), ('penetrate', 0x060871C0), ('monster_ban', 0x060871C8)]
LISTS_END = 0x060871DC
LIST_SHIFT = dict(S3=0, PD=-0x124)
LIST_DESC = dict(drain='drains HP', death1='kills outright, one roll', death2='kills outright, two rolls',
                 list_copy='a copy of the start of the drain list nothing reads (S3)', freeze='freezes', sleep='puts to sleep',
                 slow='slows', paralyse='paralyses', charm='charms', confuse='confuses', illusion='illusion',
                 antimagic='silences (antimagic)', poison='poisons', unknown='an empty list (S3: nothing on it)',
                 penetrate='ignores 30% of the target\'s defence', monster_ban='not used against some monster classes')
# table E: {u16 key, u16 descriptor}, to the end of X013
EFFECTS = dict(S1=0x06087C54, S2=0x06087BCC, S3=0x06087B0C, PD=0x060879F8)
# table C: trigger % by the number of specials that can fire (attack, counter: 8 bytes each)
CHANCE = dict(S1=(0x060873F8, 0x06087400), S2=(0x06087304, 0x0608730C), S3=(0x060871DC, 0x060871E4),
              PD=(0x060870B8, 0x060870C0))
# table F (X014): effect type -> EFFECT.BIN slot, 37 x s16
EFFECT_TYPES = dict(S3=0x0609B164, PD=0x0609B24C)

AW = 'X013 special power row (0x06086D18 + 4 x id; x013 0x060829F0 power, 0x060839D4 candidates)'


def _layout():
    c = lambda *a, **k: Col(*a, **k)
    return Layout(4, [
        Field(c('trigger', 'x', 1, desc='when it can fire, bits: 1 on an attack, 2 on a counter', where=AW + ' +0'), 0),
        Field(c('power1', desc='100: fixed-power mode; else the least power added (random mode)', where=AW + ' +1'), 1),
        Field(c('power2', desc='random mode: the middle power; fixed mode: the element (0-6, the resistance it tests)',
                where=AW + ' +2'), 2),
        Field(c('power3', desc='random mode: the most power; fixed mode: the power (x (100 - resistance) / 100)',
                where=AW + ' +3'), 3)]).check()


LAYOUT = _layout()


class Specials(Table):
    name = 'specials'
    merge = 'id'

    def columns(self, tag=None):
        return ([Col('id', 'x', 1, desc='special id (0 none; 1 Critical Hit, 2 Counter: the defaults)',
                     where='record +0x38..+0x43, +0xAE; class rows +0x4E..; item modifier kind 18; monster record +0x28'),
                 info('name', 'English name (message specials + id)'), info('mode', 'random or fixed (power1 = 100)')]
                + LAYOUT.cols()
                + [Col(n, 'u', 1, desc=f'1: on the {n} list ({LIST_DESC[n]}); S3 and the PD',
                       where=f'X013 {a:#010x} (0-ended list; PD -0x124); x013 0x06082608') for n, a in LISTS])

    def where(self, d): return POWER[d.tag]

    def read(self, d):
        a, n = POWER[d.tag]
        data = d.ram('X013', a, 4 * n)
        member = self.lists(d) if d.tag in LIST_SHIFT else None
        rows = []
        for i in range(n):
            rec = data[4 * i:4 * i + 4]
            r = dict(id=f'0x{i:02X}', name=d.name('specials', i), mode='fixed' if rec[1] == 100 else 'random')
            r.update(LAYOUT.unpack(rec))
            if member is not None:
                for k, _ in LISTS: r[k] = '1' if i in member[k] else '0'
            rows.append(r)
        return rows

    def lists(self, d):
        out = {}
        for k, a in LISTS:
            data = d.ram('X013', a + LIST_SHIFT[d.tag], 64)
            out[k] = list(data[:data.index(0)])
        return out

    def write(self, d, rows):
        a, n = POWER[d.tag]
        by = {number(r['id']): r for r in rows}
        if sorted(by) != list(range(n)): raise ValueError(f'specials: ids must be 0..{n - 1}')
        out = [Patch('X013.BIN', d.off('X013', a), b''.join(LAYOUT.pack(by[i]) for i in range(n)) + b'\xFF')]
        if d.tag in LIST_SHIFT:
            sh = LIST_SHIFT[d.tag]
            starts = [x for _, x in LISTS] + [LISTS_END]
            region = bytearray()
            for j, (k, x) in enumerate(LISTS):
                room = starts[j + 1] - x
                ids = [i for i in range(n) if number(by[i].get(k) or '0')]
                if len(ids) + 1 > room: raise ValueError(f'specials: the {k} list holds {room - 1} ids, {len(ids)} given')
                region += bytes(ids) + bytes(room - len(ids))
            out.append(Patch('X013.BIN', d.off('X013', LISTS[0][1] + sh), bytes(region)))
        return out


class SpecialEffects(Table):
    """table E in its own order (a key is a special id, or a key the engine uses otherwise: 0x103)"""
    name = 'special_effects'
    key = ('order',)

    def columns(self, tag=None):
        return [Col('order', 'u', 2, stored=False, desc='position in the table (the CSV\'s order is written)'),
                Col('key', 'x', 2, desc='special id (the linear search 0x060869CC compares the full u16)',
                    where='X013 0x06087B0C + 4 x n +0', ref='specials'),
                info('name', 'the special\'s name'),
                Col('descriptor', 'x', 2, desc='bits 0-7 effect type (effect_types), 8-11 variant (a per-overlay switch), '
                    '15 set by X014 for specials', where='X013 0x06087B0C + 4 x n +2 -> X014 0x0609D36C'),
                info('effect_type'), info('variant')]

    def read(self, d):
        a = EFFECTS[d.tag]
        data = d.read('X013.BIN')[d.off('X013', a):]
        rows = []
        for k in range(len(data) // 4):
            key, desc = struct.unpack_from('>HH', data, 4 * k)
            rows.append(dict(order=str(k), key=f'0x{key:03X}', name=d.name('specials', key) if key < 0x100 else '',
                             descriptor=f'0x{desc:04X}', effect_type=str(desc & 0xFF), variant=str((desc >> 8) & 0xF)))
        return rows

    def write(self, d, rows):
        data = b''.join(struct.pack('>HH', number(r['key']), number(r['descriptor'])) for r in rows)
        room = len(d.read('X013.BIN')) - d.off('X013', EFFECTS[d.tag])
        if len(data) > room: raise ValueError(f'special_effects: {len(rows)} entries, room for {room // 4} (the count '
                                              'is also in code: 0x060869CC)')
        return [Patch('X013.BIN', d.off('X013', EFFECTS[d.tag]), data)]


class SpecialChance(Table):
    name = 'special_chance'
    key = ('eligible',)

    def columns(self, tag=None):
        return [Col('eligible', 'u', 1, desc='how many of the unit\'s specials can fire (0-4; 5-7 pad)'),
                Col('attack_pct', desc='trigger chance on an attack, % (then + record +0xAA, +-20 effectiveness, '
                    'supports; at most 100)', where='X013 0x060871DC + n (x013 0x06082CE4)'),
                Col('counter_pct', desc='counter chance, %', where='X013 0x060871E4 + n (x013 0x06082DDC)')]

    def read(self, d):
        a, c = CHANCE[d.tag]
        x, y = d.ram('X013', a, 8), d.ram('X013', c, 8)
        return [dict(eligible=str(k), attack_pct=str(x[k]), counter_pct=str(y[k])) for k in range(8)]

    def write(self, d, rows):
        by = {number(r['eligible']): r for r in rows}
        a, c = CHANCE[d.tag]
        return [Patch('X013.BIN', d.off('X013', a), bytes(number(by[k]['attack_pct']) for k in range(8))),
                Patch('X013.BIN', d.off('X013', c), bytes(number(by[k]['counter_pct']) for k in range(8)))]


class EffectTypes(ArrayTable):
    name = 'effect_types'
    id_col = Col('type', 'u', 1, desc='effect type (special descriptors\' bits 0-7; X014 takes it modulo 37)')

    def layout(self, d):
        return Layout(2, [Field(Col('slot', 's', 2, desc='EFFECT.BIN overlay slot (32 KB each, shared with spells)',
                                    where='X014 0x0609B164 + 2 x type (PD 0x0609B24C); X014 0x06098F28'), 0)])

    def where(self, d):
        return ([('X014.BIN', d.off('X014', EFFECT_TYPES[d.tag]))], 37) if d.tag in EFFECT_TYPES else None


TABLE = Specials()
TABLES = [TABLE, SpecialEffects(), SpecialChance(), EffectTypes()]

if __name__ == '__main__':
    for t in sys.argv[1:] or TAGS:
        d = disc(t)
        for tb in TABLES:
            print(t, tb.name, round_trip(tb, d) if tb.available(d) else 'not on this disc')
