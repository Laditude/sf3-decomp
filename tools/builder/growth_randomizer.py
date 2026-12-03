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

The decision (catalog growth-randomizer x-decided, 12-13 Nov 2026) leaves readings open; each is a constant here, the recommended
one set (docs: the handover's questions):
    POOL            'stat'      a stat's budget is its own total (so a caster's MP stays MP, a non-caster's MP stays 0); 'all' pools
                                the budgets of the stats the row has (hp, attack, defence, agility, and mp when the row has it)
    SEGMENT_CHANCE  'segments'  each unit of a budget goes to a random segment with room, each segment equally likely; 'levels'
                                weights a segment by its length (more late-level gain: the last segment of a promoted row is 69 levels)
    TOTAL           the character's total = a row's curve value 7 minus value 1, per stat (the gain from level 1 to 30 / 99)
    SHUFFLE_BLOCK   the four non-MP stats' gains travel together between characters of one tier (one permutation), MP gains travel
                    among the rows that have MP (a second permutation): nobody loses or gains their MP by it
The caps: LEVEL_CAP (7 by default) on a stat's gain per level (a segment's difference at most cap x its length), PROMO_CAP (15) on
a stat's promotion bonus."""
import struct

M32 = 0xFFFFFFFF
STATS = ('hp', 'mp', 'attack', 'defence', 'agility')
U_LEVELS, P_LEVELS = (1, 5, 10, 12, 14, 17, 30), (1, 5, 10, 15, 20, 30, 99)
ROW = 123
POOL = 'stat'
SEGMENT_CHANCE = 'segments'
LEVEL_CAP, PROMO_CAP = 7, 15
BUDGET, SHUFFLE = 1, 2                      # GROWTH_METHOD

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


def randomize(data, at, seed, method=BUDGET, level_cap=LEVEL_CAP, promo_cap=PROMO_CAP, tag='S3'):
    """the pass; seed 0 changes nothing. -> {'rows', 'curves' (stat curves changed), 'promos' (rows' bonuses changed), 'cut' (units of
    a total that did not fit under a cap, so not kept), 'clipped' (values past 255), 'dips' (shuffle: a donor curve's falls, counted 0)}"""
    rep = dict(rows=0, curves=0, promos=0, cut=0, clipped=0, dips=0, method=method)
    if not seed: return rep
    offs = row_offsets(data, at)
    if not offs: return None
    rep['rows'] = len(offs)
    info = {p: (data[p], data[p + 1], tier(data[p + 1], tag), [curve(data, p, s) for s in range(5)]) for p in offs}
    if method == BUDGET:
        for p in offs:
            ch, cl, t, cv = info[p]
            ln = lengths(t)
            caps = [level_cap * n for n in ln]
            wts = [1] * 6 if SEGMENT_CHANCE == 'segments' else ln
            tot = [max(0, c[6] - c[0]) for c in cv]
            new = [None] * 5
            if POOL == 'stat':
                for s in range(5):
                    if not tot[s]: continue
                    new[s], cut = distribute(tot[s], caps, wts, Rng(seed, 1, ch, cl, s))
                    rep['cut'] += cut
            else:
                st = [s for s in range(5) if tot[s]]
                if st:
                    flat, cut = distribute(sum(tot), caps * len(st), wts * len(st), Rng(seed, 1, ch, cl, 9))
                    rep['cut'] += cut
                    for i, s in enumerate(st): new[s] = flat[6 * i:6 * i + 6]
            for s in range(5):
                if new[s] is not None: put_curve(data, p, s, cv[s][0], new[s], rep); rep['curves'] += 1
    else:
        for t in (0, 1, 2):
            rows = sorted((info[p][0], info[p][1], p) for p in offs if info[p][2] == t)
            if len(rows) < 2: continue
            # (a) hp, attack, defence, agility travel together; (b) mp among the rows that have it
            for stats, only_mp in (((0, 2, 3, 4), False), ((1,), True)):
                idx = [i for i, (_, _, p) in enumerate(rows) if not only_mp or max(info[p][3][1][6] - info[p][3][1][0], 0)]
                if len(idx) < 2: continue
                perm = list(idx)
                Rng(seed, 2, t, 1 if only_mp else 0).shuffle(perm)
                ln = lengths(t)
                for dst, src in zip(idx, perm):
                    pd_, ps = rows[dst][2], rows[src][2]
                    for s in stats:
                        dc = info[ps][3][s]
                        inc = incs(dc)
                        rep['dips'] += sum(max(0, dc[k] - dc[k + 1]) for k in range(6))
                        for k in range(6):                        # the cap, whatever the donor's rate
                            if inc[k] > level_cap * ln[k]: rep['cut'] += inc[k] - level_cap * ln[k]; inc[k] = level_cap * ln[k]
                        put_curve(data, pd_, s, info[pd_][3][s][0], inc, rep)
                        rep['curves'] += 1
    # promotion bonuses (both methods): a row's total reallocated among its stats, at most promo_cap each; a stat the row never had
    # (mp of a non-caster: no bonus, a curve of zeros) stays out
    for p in offs:
        ch, cl, t, cv = info[p]
        if not t: continue
        b = promo(data, p)
        if not sum(b): continue
        elig = [s for s in range(5) if b[s] or any(cv[s])]
        new, cut = distribute(sum(b), [promo_cap] * len(elig), [1] * len(elig), Rng(seed, 3, ch, cl))
        rep['cut'] += cut
        for s in range(5): data[p + 2 + 8 * s] = 0
        for s, n in zip(elig, new): data[p + 2 + 8 * s] = n
        rep['promos'] += 1
    return rep


def apply_to_module(name, data, seed, method=BUDGET, level_cap=LEVEL_CAP, promo_cap=PROMO_CAP, tag='S3'):
    """the pass on module NAME's bytes (a bytearray) of scenario TAG's layout (default S3's, which every build's modules have): None
    for another module or one without class rows at the place (the PD-made X046 may lie elsewhere), else randomize's report"""
    at = SCENARIO_MODULES[tag].get(name.upper())
    if at is None: return None
    return randomize(data, at, seed, method, level_cap, promo_cap, tag)
