"""friendship_pairs: how fast each pair of characters becomes friends (X013, a signed byte per pair, 60 ids);
support_bonuses: each support type's bonus at friendship levels 0-4 (X013: a pointer per type to a 5-level row);
friendship_levels: the points each level needs (X013); element_bonus: the magic bonus rows per element (X013);
weapon_ranks: the attack and magic bonus by weapon rank and skill level (X002, X013). docs/DATA_TABLES.md.

    python -I friendship.py [TAG ...]      round trip"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Field, Layout, Table, ArrayTable, Patch, info, disc, number, round_trip, TAGS, ELEMENTS

PAIRS = dict(S1=0x06087530, S2=0x06087484, S3=0x0608736C, PD=0x06087248)      # 1,770 bytes: 60 ids
N = 60
# support value rows: the pointer table (15 x u32, one per type) follows the rows; the rows follow the support types
SUPPORT_PTRS = dict(S1=0x060874F4, S2=0x06087448, S3=0x06087330, PD=0x0608720C)
SUPPORT_TYPES_N = 15
# the friendship level thresholds: 5 bytes, 8 before the support types (x013_friend_level 0x06085EC0)
LEVELS = dict(S1=0x0608747C, S2=0x06087388, S3=0x06087270, PD=0x0608714C)
# element bonus rows (X013 0x06081A54 magic bonus): S1 holds 8 u32 a row, the others 8 bytes
ELEMENT_ROWS = dict(S1=(0x06086E70, 20, 4), S2=(0x06086EC8, 32, 1), S3=(0x06086A40, 75, 1), PD=(0x06086914, 76, 1))
ATTACK_RANKS = dict(S1=0x0602B1F8, S2=0x0602CD00, S3=0x0602D39C, PD=0x0602D44C)      # X002, 5 x 4 signed bytes
MAGIC_RANKS = dict(S1=0x060870F0, S2=0x06086FC8, S3=0x06086D04, PD=0x06086BE0)       # X013, 5 x 4
# support types the code names (decomp/s3/x013.c, ENGINE_NOTES "Support (friendship) bonuses"); others by number
SUPPORT_NAMES = {2: 'Critical', 4: 'EXP', 8: 'Crit Evade', 10: 'Counter', 12: 'Luck'}


def pair_index(a, b):
    a, b = min(a, b), max(a, b)
    return b * (b - 1) // 2 + a


class FriendshipPairs(Table):
    name = 'friendship_pairs'
    key = ('a', 'b')

    def columns(self, tag=None):
        return [Col('a', 'x', 1, desc='the lower character id of the pair', ref='characters'), info('a_name'),
                Col('b', 'x', 1, desc='the higher character id', ref='characters'), info('b_name'),
                Col('rate', 's', 1, desc='friendship points the pair gains when they fight side by side',
                    where='X013 0x0608736C + b (b - 1) / 2 + a (x013 0x06086014)')]

    def read(self, d):
        data = d.ram('X013', PAIRS[d.tag], N * (N - 1) // 2)
        return [dict(a=f'0x{a:02X}', a_name=d.name('characters', a), b=f'0x{b:02X}', b_name=d.name('characters', b),
                     rate=str(struct.unpack('>b', data[pair_index(a, b):pair_index(a, b) + 1])[0]))
                for b in range(1, N) for a in range(b)]

    def write(self, d, rows):
        out = bytearray(N * (N - 1) // 2)
        seen = set()
        for r in rows:
            a, b = number(r['a']), number(r['b'])
            if not (0 <= a < b < N): raise ValueError(f'friendship_pairs: pair {a}, {b} (a < b < {N})')
            out[pair_index(a, b)] = number(r['rate']) & 0xFF; seen.add((a, b))
        if len(seen) != len(out): raise ValueError(f'friendship_pairs: {len(out) - len(seen)} pairs missing')
        return [Patch('X013.BIN', d.off('X013', PAIRS[d.tag]), bytes(out))]


class SupportBonuses(Table):
    """one row per support type; a type points at one 8-byte row of 5 signed levels (types may share a row)"""
    name = 'support_bonuses'
    key = ('type',)

    def columns(self, tag=None):
        return ([Col('type', 'u', 1, desc='support type (characters\' support1/support2); 0 none', where='X013 0x06087330 + 4 x type'),
                 info('type_name', 'the types the code names: 2 Critical, 4 EXP, 8 Crit Evade, 10 Counter, 12 Luck'),
                 Col('value_row', 'u', 1, desc='which value row it points at (types sharing a row share the values)',
                     where='X013 0x06087330 + 4 x type: a pointer to 0x060872F0 + 8 x row')]
                + [Col(f'level{k}', 's', 1, desc=f'its bonus at friendship level {k}', where=f'value row +{k}') for k in range(5)]
                + [Col('row_pad', 'raw', 3, desc='the row\'s 3 bytes after the levels (not read)', where='value row +5')])

    def rows_at(self, d):
        p = SUPPORT_PTRS[d.tag]
        ptrs = [d.u32('X013', p + 4 * t) for t in range(SUPPORT_TYPES_N)]
        first = min(ptrs)
        return ptrs, first, (p - first) // 8

    def read(self, d):
        ptrs, first, n = self.rows_at(d)
        out = []
        for t, a in enumerate(ptrs):
            v = d.ram('X013', a, 8)
            out.append(dict(type=str(t), type_name=SUPPORT_NAMES.get(t, ''), value_row=str((a - first) // 8),
                            **{f'level{k}': str(struct.unpack('>b', v[k:k + 1])[0]) for k in range(5)}, row_pad=v[5:].hex()))
        return out

    def write(self, d, rows):
        ptrs, first, n = self.rows_at(d)
        region = [None] * n
        table = bytearray(4 * SUPPORT_TYPES_N)
        by = {number(r['type']): r for r in rows}
        for t in range(SUPPORT_TYPES_N):
            r = by[t]
            k = number(r['value_row'])
            if not 0 <= k < n: raise ValueError(f'support_bonuses: value_row {k} (0..{n - 1})')
            v = bytes(number(r[f'level{j}']) & 0xFF for j in range(5)) + bytes.fromhex(r['row_pad'])
            if region[k] is not None and region[k] != v:
                raise ValueError(f'support_bonuses: types on value row {k} disagree: give one a free row')
            region[k] = v
            struct.pack_into('>I', table, 4 * t, first + 8 * k)
        if None in region: raise ValueError(f'support_bonuses: value row {region.index(None)} is not used by any type')
        return [Patch('X013.BIN', d.off('X013', first), b''.join(region) + bytes(table))]


class FriendshipLevels(Table):
    name = 'friendship_levels'
    key = ('level',)

    def columns(self, tag=None):
        return [Col('level', 'u', 1, desc='friendship level 0-4 (Partner .. Soulmate); 5-7: padding'),
                Col('points', 'u', 1, desc='points the level needs (taken relative to level 0\'s)',
                    where='X013 0x06087270 + level (x013_friend_level 0x06085EC0)')]

    def read(self, d):
        v = d.ram('X013', LEVELS[d.tag], 8)
        return [dict(level=str(k), points=str(v[k])) for k in range(8)]

    def write(self, d, rows):
        by = {number(r['level']): r for r in rows}
        return [Patch('X013.BIN', d.off('X013', LEVELS[d.tag]), bytes(number(by[k]['points']) for k in range(8)))]


class ElementBonus(ArrayTable):
    name = 'element_bonus'
    id_col = Col('row', 'u', 1, desc='row number: class rows +0x69 and monster records +0x40 name it')

    def layout(self, d):
        size = ELEMENT_ROWS[d.tag][2]
        return Layout(8 * size, [Field(Col(e, 's', size, desc=f'magic bonus for {e} spells' +
                                           (' (not read: no eighth element)' if e == 'unused' else '') +
                                           (' (S1 keeps each as a 32-bit word)' if size == 4 else ''),
                                           where='X013 0x06086A40 + 8 x row (S1 0x06086E70 + 32 x row); X013 0x06081A54'),
                                       size * k) for k, e in enumerate(ELEMENTS)]).check()

    def where(self, d):
        a, n, size = ELEMENT_ROWS[d.tag]
        return [('X013.BIN', d.off('X013', a))], n


class WeaponRanks(Table):
    name = 'weapon_ranks'
    key = ('rank',)

    def columns(self, tag=None):
        return ([Col('rank', 'u', 1, desc='an item\'s attack_rank / spell_rank (0-4)')]
                + [Col(f'attack_skill{k}', 's', 1, desc=f'attack added at weapon skill level {k}',
                       where=f'X002 0x0602D39C + 4 x rank + {k} (recompute)') for k in range(4)]
                + [Col(f'magic_skill{k}', 'u', 1, desc=f'magic bonus at weapon skill level {k} (by the weapon\'s spell_rank)',
                       where=f'X013 0x06086D04 + 5 x skill level + rank (x013_weapon_table 0x06081A54)') for k in range(4)])

    def read(self, d):
        a, m = d.ram('X002', ATTACK_RANKS[d.tag], 20), d.ram('X013', MAGIC_RANKS[d.tag], 20)
        sb = lambda b: str(struct.unpack('>b', bytes([b]))[0])
        return [dict(rank=str(r), **{f'attack_skill{k}': sb(a[4 * r + k]) for k in range(4)},
                     **{f'magic_skill{k}': str(m[5 * k + r]) for k in range(4)}) for r in range(5)]

    def write(self, d, rows):
        by = {number(r['rank']): r for r in rows}
        att = bytes(number(by[r][f'attack_skill{k}']) & 0xFF for r in range(5) for k in range(4))
        mag = bytes(number(by[r][f'magic_skill{k}']) & 0xFF for k in range(4) for r in range(5))
        return [Patch('X002.BIN', d.off('X002', ATTACK_RANKS[d.tag]), att),
                Patch('X013.BIN', d.off('X013', MAGIC_RANKS[d.tag]), mag)]


TABLES = [FriendshipPairs(), SupportBonuses(), FriendshipLevels(), ElementBonus(), WeaponRanks()]

if __name__ == '__main__':
    for t in sys.argv[1:] or TAGS:
        d = disc(t)
        for tb in TABLES:
            print(t, tb.name, round_trip(tb, d) if tb.available(d) else 'not on this disc')
