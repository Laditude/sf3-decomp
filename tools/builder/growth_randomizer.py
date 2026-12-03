"""Growth Randomizer, party part (3 Dec 2026, catalog growth-randomizer): a builder-time pass over the class rows' growth curves and
promotion bonuses, seeded like Single Weapon's draw (the seed is the build's; the same seed gives the same result; seed 0 = off).

    randomize(data, at, seed, method, level_cap, promo_cap)   the class rows at file offset AT of a module's bytes (a bytearray,
                                                              changed in place) -> a report dict
    apply_to_module(name, data, seed, ...)                    the same at the S3-layout places of X033 / X031 / X046

The rows (X033 class row, 123 bytes {character, class, 5 x (promotion bonus, 7 curve values) ...}, docs/DATA_TABLES.md
character_classes) and what the engine does with them (decomp/s3/x033.c x033_growth / x033_growth_promoted / x033_level_up):
  - curve value k is the stat's value at the row's level k+1 of the tier's list (unpromoted 1 5 10 12 14 17 30, promoted 1 5 10 15 20
    30 99); the level-up gives, within each of the six segments between two values, (difference / segment length) per level plus a
    random 0..1. So a SEGMENT's difference is what the pass moves; curve value 1 (the stat the character joins with) stays;
  - the promotion bonus (byte +2 + 8 x stat) is added once when the character is promoted INTO the row's class.
The five stats are hp, mp, attack, defence, agility.

The owner's answers (round 84, 3 Dec 2026) and what is built; the readings they leave open are constants, the recommended one set:
    GR1 B  POOL            'nonmp'  a character's hp, attack, defence and agility growth is ONE budget pooled across those four stats (a
                                    stat may gain what another loses); MP is OUT of the pool for every character: a caster's MP keeps its
                                    own budget, a character with no MP gets no MP growth (nor a promotion bonus). ('stat' = the old
                                    per-stat budgets, MP included)
    GR2 A  KEPT_LAST       1        the budget is dealt equally likely over each tier's brackets (the six segments between two curve values:
                                    unpromoted 1-5-10-12-14-17-30, promoted 1-5-10-15-20-30-99) EXCEPT the last of each tier (17-30 /
                                    30-99), which keeps its own growth; the pool is then the first five brackets' gains. ('levels'
                                    in SEGMENT_CHANCE weights a bracket by its length instead)
    GR3 A  scope           BRACKET  shuffle: each bracket's growth is swapped among the characters of a promotion tier by its own
                                    permutation (a character's brackets can come from different donors); TIER = whole curves swapped as
                                    one block (the setting GROWTH_SCOPE 1 / 2). The last bracket is left out of the shuffle too (the
                                    handover asks); MP gains travel only among the rows that have MP, so nobody gains or loses MP.
    TOTAL  the gain of a stat = the sum of its segments' rises (a fall counts 0); curve value 1 (the stat the character joins with) stays
The caps: LEVEL_CAP (7 by default) on a stat's gain per level (a segment's difference at most cap x its length), PROMO_CAP (15) on
a stat's promotion bonus."""
import struct

M32 = 0xFFFFFFFF
STATS = ('hp', 'mp', 'attack', 'defence', 'agility')
U_LEVELS, P_LEVELS = (1, 5, 10, 12, 14, 17, 30), (1, 5, 10, 15, 20, 30, 99)
ROW = 123
POOL = 'nonmp'
SEGMENT_CHANCE = 'segments'
LEVEL_CAP, PROMO_CAP = 7, 15
BUDGET, SHUFFLE = 1, 2                      # GROWTH_METHOD
BRACKET, TIER = 1, 2                        # GROWTH_SCOPE (shuffle: within each growth bracket / whole curves within a promotion tier)
MP_PROMO_DEAL = 1                           # GR6 B: MP's promotion bonus re-dealt among the rows that have MP (per tier)
KEPT_LAST = 1                               # GR2: the last of a tier's six brackets keeps its own growth (not dealt, not shuffled)

# the S3 layout (S3 itself, the PD-made bases and the PD bank's tables): the class rows' file offsets (tools/data/characters.py PLACES)
MODULES = {'X033.BIN': 0x1030, 'X031.BIN': 0xFF4, 'X046.BIN': 0x34D0}
# (grz2, 3 Dec 2026) the scenarios' own discs: the same 123-byte rows at their own places (tools/data/characters.py PLACES); S1 has 32 rows
# and S2 65, classes 0-44 / 0-51 (no second promotion). The Definitive's S1 and S2 banks and the Standalones run S3's X033 / X031 with
# S1's / S2's start rows only (banks_build.py), so their class rows ARE S3's (the S3 places above, the pass of hybrid.growth_pass); these
# places serve a build that uses a scenario's own module (tests, a future per-scenario variant)
SCENARIO_MODULES = {'S3': MODULES,
                    'PD': {'X033.BIN': 0x1204, 'X031.BIN': 0x11BC, 'X046.BIN': 0x34C8},
                    'S2': {'X033.BIN': 0xF08, 'X031.BIN': 0xEB4, 'X046.BIN': 0x2FA4},
                    'S1': {'X033.BIN': 0xDA4, 'X031.BIN': 0xD74, 'X046.BIN': 0x331C}}


def tier(cls, tag='S3'):
    """promotion tier of a class id: S3's and the PD's rule (X002 0x0602B044: > 71, > 31), S1's and S2's (0x20, 0x40)"""
    if tag in ('S1', 'S2'): return 0 if cls < 0x20 else 1 if cls < 0x40 else 2
    return 0 if cls <= 31 else 1 if cls <= 71 else 2


# ------------------------------------------------------------------------------------------------ the generator
def mix(*vals):
    """a 32-bit hash of the values (no division, so a C twin is as short as single_weapon's)"""
    h = 0x811C9DC5
    for v in vals:
        h = (h ^ (v & M32)) & M32
        h = (h * 0x9E3779B1) & M32
        h ^= h >> 15
        h = (h * 0x85EBCA6B) & M32
        h ^= h >> 13
    return h


class Rng:
    """splitmix32: the same numbers on any Python and in C"""
    def __init__(self, *key): self.s = mix(*key)

    def next(self):
        self.s = (self.s + 0x9E3779B9) & M32
        z = ((self.s ^ (self.s >> 16)) * 0x85EBCA6B) & M32
        z = ((z ^ (z >> 13)) * 0xC2B2AE35) & M32
        return z ^ (z >> 16)

    def below(self, n): return (self.next() * n) >> 32        # 0 .. n-1 (no modulo bias worth the name for n < 2^16)

    def shuffle(self, a):
        for i in range(len(a) - 1, 0, -1):
            j = self.below(i + 1)
            a[i], a[j] = a[j], a[i]


# ------------------------------------------------------------------------------------------------ the rows
def row_offsets(data, at):
    """the file offsets of the class rows at AT (0xFF ends); a table that does not look like one gives []"""
    out, p = [], at
    while p + ROW <= len(data) and data[p] != 0xFF:
        out.append(p)
        p += ROW
    if not out or data[at] != 0 or data[at + 1] != 0 or p >= len(data) or data[p] != 0xFF: return []
    return out


def curve(data, p, s): return list(data[p + 3 + 8 * s:p + 10 + 8 * s])
def promo(data, p): return [data[p + 2 + 8 * s] for s in range(5)]
def lengths(t): L = P_LEVELS if t else U_LEVELS; return [L[k + 1] - L[k] for k in range(6)]
def incs(c): return [max(0, c[k + 1] - c[k]) for k in range(6)]     # (a dip, Garosh's HP before FIX_GAROSH_GROWTH, counts 0)


def put_curve(data, p, s, base, inc, rep):
    v = base
    for k in range(6):
        v += inc[k]
        if v > 255: rep['clipped'] += v - 255; v = 255
        data[p + 4 + 8 * s + k] = v


def distribute(total, caps, weights, rng):
    """total units into slots: each unit to a random slot with room (chance by weights); a total past the room is cut (counted second)"""
    out, room = [0] * len(caps), list(caps)
    for _ in range(total):
        w = sum(weights[i] for i in range(len(caps)) if room[i] > 0)
        if not w: break
        r = rng.below(w)
        for i in range(len(caps)):
            if room[i] > 0:
                if r < weights[i]: out[i] += 1; room[i] -= 1; break
                r -= weights[i]
    return out, total - sum(out)


def randomize(data, at, seed, method=BUDGET, level_cap=LEVEL_CAP, promo_cap=PROMO_CAP, tag='S3', scope=BRACKET):
    """the pass; seed 0 changes nothing. -> {'rows', 'curves' (stat curves changed), 'promos' (rows' bonuses changed), 'cut' (units of
    a total that did not fit under a cap, so not kept), 'clipped' (values past 255), 'dips' (a curve's falls, counted 0)}.
    The six segments of a curve are its brackets; the first five are dealt / shuffled, the last of each tier is left as it is (GR2)"""
    rep = dict(rows=0, curves=0, promos=0, cut=0, clipped=0, dips=0, method=method, scope=scope)
    if not seed: return rep
    offs = row_offsets(data, at)
    if not offs: return None
    rep['rows'] = len(offs)
    info = {p: (data[p], data[p + 1], tier(data[p + 1], tag), [curve(data, p, s) for s in range(5)]) for p in offs}
    D = 6 - KEPT_LAST                                   # the brackets that are dealt / shuffled: 0 .. D-1
    for p in offs:
        rep['dips'] += sum(max(0, c[k] - c[k + 1]) for c in info[p][3] for k in range(6))
    if method == BUDGET:
        for p in offs:
            ch, cl, t, cv = info[p]
            ln = lengths(t)
            caps = [level_cap * n for n in ln[:D]]
            wts = [1] * D if SEGMENT_CHANCE == 'segments' else ln[:D]
            inc = [incs(c) for c in cv]
            new = [None] * 5
            have = [s for s in range(5) if any(cv[s])]                      # the stats the row has (a non-caster has no MP)
            pooled = [s for s in have if s != 1] if POOL == 'nonmp' else []
            if pooled:                                                      # GR1: hp, attack, defence, agility as one budget
                flat, cut = distribute(sum(sum(inc[s][:D]) for s in pooled), caps * len(pooled), wts * len(pooled), Rng(seed, 1, ch, cl, 9))
                rep['cut'] += cut
                for i, s in enumerate(pooled): new[s] = flat[D * i:D * i + D]
            for s in have:                                                  # MP (out of the pool), or every stat when POOL is 'stat'
                if s in pooled: continue
                new[s], cut = distribute(sum(inc[s][:D]), caps, wts, Rng(seed, 1, ch, cl, s))
                rep['cut'] += cut
            for s in have:
                put_curve(data, p, s, cv[s][0], new[s] + inc[s][D:], rep); rep['curves'] += 1
    else:
        for t in (0, 1, 2):
            rows = sorted((info[p][0], info[p][1], p) for p in offs if info[p][2] == t)
            if len(rows) < 2: continue
            ln = lengths(t)
            # (a) hp, attack, defence, agility travel together; (b) mp among the rows that have it (never to a row without)
            for stats, only_mp in (((0, 2, 3, 4), False), ((1,), True)):
                idx = [i for i, (_, _, p) in enumerate(rows) if not only_mp or any(info[p][3][1])]
                if len(idx) < 2: continue
                # GR3: scope BRACKET = each bracket has its own permutation (a character's brackets can come from different donors);
                # scope TIER = one permutation for the whole curve
                perms = []
                for k in range(D if scope == BRACKET else 1):
                    perm = list(idx)
                    Rng(seed, 2, t, 1 if only_mp else 0, k if scope == BRACKET else 9).shuffle(perm)
                    perms.append(perm)
                for pos, dst in enumerate(idx):
                    pd_ = rows[dst][2]
                    for s in stats:
                        mine = incs(info[pd_][3][s])
                        inc = list(mine)
                        for k in range(D):
                            src = perms[k if scope == BRACKET else 0][pos]
                            inc[k] = incs(info[rows[src][2]][3][s])[k]
                            if inc[k] > level_cap * ln[k]: rep['cut'] += inc[k] - level_cap * ln[k]; inc[k] = level_cap * ln[k]
                        put_curve(data, pd_, s, info[pd_][3][s][0], inc, rep)
                        rep['curves'] += 1
    # promotion bonuses (both methods): the row's total reallocated among hp / attack / defence / agility, at most promo_cap each (a stat the
    # row never had stays out); MP's bonus is out of that pool (GR1) and is re-dealt on its own (GR6, below)
    for p in offs:
        ch, cl, t, cv = info[p]
        if not t: continue
        b = promo(data, p)
        if not sum(b): continue
        poolable = (0, 2, 3, 4) if POOL == 'nonmp' else (0, 1, 2, 3, 4)
        elig = [s for s in poolable if b[s] or any(cv[s])]
        new, cut = distribute(sum(b[s] for s in poolable), [promo_cap] * len(elig), [1] * len(elig), Rng(seed, 3, ch, cl))
        rep['cut'] += cut
        for s in poolable: data[p + 2 + 8 * s] = 0
        for s, n in zip(elig, new): data[p + 2 + 8 * s] = n
        rep['promos'] += 1
    if POOL == 'nonmp' and MP_PROMO_DEAL:
        # (r85 GR6 B, the owner: "MP's promotion bonus re-dealt at random, only among characters that have MP") per promotion tier, the MP
        # bonuses of the rows that have MP (an MP curve) are one total, dealt again over those rows, at most promo_cap each; a row without
        # MP keeps 0. The rows are taken in (character, class) order so each copy of the table (X033, X031, X046) gets the same deal
        for t in (1, 2):
            rows = sorted((info[p][0], info[p][1], p) for p in offs if info[p][2] == t and any(info[p][3][1]))
            tot = sum(data[p + 2 + 8] for _, _, p in rows)
            if not tot: continue
            new, cut = distribute(tot, [promo_cap] * len(rows), [1] * len(rows), Rng(seed, 4, t))
            rep['cut'] += cut
            for (_, _, p), n in zip(rows, new):
                if data[p + 2 + 8] != n: rep['promos'] += 1
                data[p + 2 + 8] = n
    return rep


def apply_to_module(name, data, seed, method=BUDGET, level_cap=LEVEL_CAP, promo_cap=PROMO_CAP, tag='S3', scope=BRACKET):
    """the pass on module NAME's bytes (a bytearray) of scenario TAG's layout (default S3's, which every build's modules have): None
    for another module or one without class rows at the place (the PD-made X046 may lie elsewhere), else randomize's report"""
    at = SCENARIO_MODULES[tag].get(name.upper())
    if at is None: return None
    return randomize(data, at, seed, method, level_cap, promo_cap, tag, scope)
