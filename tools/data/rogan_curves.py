"""OPT_ROGAN_JOINS (decomp/include/rogan_joins.h): Rogan's (character 41) growth curves are copied from other characters' class rows,
the owner's words of 9 Dec 2026: "use Spiriel's growth curves for Rogan P1/P2 and use Rock's UP curves for UP". The rows are
data/rogan_curves.csv (tier, target character and class, source character and class); nothing is hard-coded here.

(rgn5, 9 Dec 2026) a row may carry target_l5 (HP MP attack defence agility, the base stats the owner wants at level 5): the copied curves are
then shifted per stat (shift_to_target) so that the game's own four level-ups from level 1 average that target.

A class row (123 bytes, 0xFF ends the table; X033 0x1030, X031 0xFF4, X046 0x34D0 in S3's layout) is {character, class, then 5 stats
(hp, mp, attack, defence, agility) of 8 bytes: the promotion bonus and 7 curve values}. The level-up reads the curve of the row of
(character, class) (decomp/s3/x033.c x033_class_row, x033_growth*), so the 40 bytes at +2 are what is copied: the target row's other
fields (spells learnt, specials, luck, resistances, weapon types) stay his own.

    module(name, data)   in place on a module's bytes -> a report line, None for a module with no class rows
Used by hybrid.py (rogan_pass) and banks_build.py (rogan_modules)."""
import os, csv

ROW, STATS_AT, STATS_LEN = 123, 2, 40
PLACES = {'X033.BIN': 0x1030, 'X031.BIN': 0xFF4, 'X046.BIN': 0x34D0}
FLAG = '-DOPT_ROGAN_JOINS=1'
SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'data', 'rogan_curves.csv')


def on(flags):
    return FLAG in (flags.split() if isinstance(flags, str) else flags)


def rows_of(path=SRC):
    out = []
    for r in csv.DictReader(open(path, encoding='utf-8')):
        tg = [int(x) for x in r.get('target_l5', '').split()] if r.get('target_l5', '').strip() else None
        if tg is not None and len(tg) != 5: raise SystemExit(f'{path}: {r["tier"]}: target_l5 is five numbers (HP MP attack defence agility)')
        out.append(dict(tier=r['tier'], tc=int(r['target_char'], 0), tcls=int(r['target_class'], 0) if r['target_class'] else None,
                        sc=int(r['source_char'], 0), scls=int(r['source_class'], 0), target=tg))
    return out


def gain_mean(c1, c2, levels=4):
    """the exact mean of what x033_growth_promoted adds over levels 1 .. LEVELS (the first LEVELS level-ups after level 1, all in the first
    curve segment): each is trunc((((c2 - c1) << 6) + a + b) / 256) with a, b each 0 .. 127 (s1st_random(0x80)); decomp/s3/x033.c"""
    d, tot = (c2 - c1) << 6, 0
    for a in range(128):
        for b in range(128):
            v = d + a + b
            tot += -((-v) // 256) if v < 0 else v // 256         # C's division truncates toward zero
    return levels * tot / (128 * 128)


def shift_to_target(data, a, target, levels=4):
    """(owner, 9 Dec 2026: "regress his stats ... to find his P1L1 stats ... so that his stats when you meet him reflect his average P1L5
    stats") the five stats' curves of the row at A (already Spiriel's) shifted so that the first value (curve point 1, what level 1 gets)
    plus the mean of the four level-ups to level 5 is the target: new point 1 = round(target - mean), every curve point moved by the same
    amount (the growth shape stays, the promotion bonus stays). -> report items [(stat, shift, point 1, mean level-5 value)]"""
    out = []
    for i, t in enumerate(target):
        o = a + STATS_AT + 8 * i
        c = list(data[o + 1:o + 8])
        m = gain_mean(c[0], c[1], levels)
        sh = int(t - m + 0.5) - c[0]
        sh = max(-min(c), min(255 - max(c), sh))        # (kept in a byte: a Growth Randomizer's curve can need a longer way than there is, 1 seed in 670)
        n1 = c[0] + sh
        new = [x + sh for x in c]
        data[o + 1:o + 8] = bytes(new)
        out.append((('HP', 'MP', 'attack', 'defence', 'agility')[i], sh, n1, round(n1 + m, 2)))
    return out


def table(data, at):
    """{(character, class): file offset} of the class rows at AT; {} when it does not look like the table"""
    out, p = {}, at
    while p + ROW <= len(data) and data[p] != 0xFF:
        out[(data[p], data[p + 1])] = p
        p += ROW
    if not out or p >= len(data) or data[p] != 0xFF or data[at] != 0 or data[at + 1] != 0: return {}
    return out


def copy_curves(data, at, spec):
    """the spec's rows copied in the table at AT -> (copied tiers, skipped tiers with the reason)"""
    t = table(data, at)
    done, skipped = [], []
    for s in spec:
        if s['tcls'] is None: skipped.append(f"{s['tier']} (no target class row)"); continue
        a, b = t.get((s['tc'], s['tcls'])), t.get((s['sc'], s['scls']))
        if a is None or b is None: skipped.append(f"{s['tier']} (row {'target' if a is None else 'source'} missing)"); continue
        data[a + STATS_AT:a + STATS_AT + STATS_LEN] = data[b + STATS_AT:b + STATS_AT + STATS_LEN]
        done.append(s['tier'])
        if s.get('target'): done.append(f"{s['tier']} shifted to the level-5 target {s['target']}: {shift_to_target(data, a, s['target'])}")
    return done, skipped


def module(name, data, path=SRC):
    name = name.upper()
    if name not in PLACES: return None
    at = PLACES[name]
    if not table(data, at): return f'{name}: Rogan curves: no class rows at file {at:#x}, left as built'
    done, skipped = copy_curves(data, at, rows_of(path))
    return f'{name}: Rogan curves: copied {done}, not {skipped}'
