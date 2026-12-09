"""OPT_ROGAN_JOINS (decomp/include/rogan_joins.h): Rogan's (character 41) growth curves are copied from other characters' class rows,
the owner's words of 9 Dec 2026: "use Spiriel's growth curves for Rogan P1/P2 and use Rock's UP curves for UP". The rows are
data/rogan_curves.csv (tier, target character and class, source character and class); nothing is hard-coded here.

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
        out.append(dict(tier=r['tier'], tc=int(r['target_char'], 0), tcls=int(r['target_class'], 0) if r['target_class'] else None,
                        sc=int(r['source_char'], 0), scls=int(r['source_class'], 0)))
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
    return done, skipped


def module(name, data, path=SRC):
    name = name.upper()
    if name not in PLACES: return None
    at = PLACES[name]
    if not table(data, at): return f'{name}: Rogan curves: no class rows at file {at:#x}, left as built'
    done, skipped = copy_curves(data, at, rows_of(path))
    return f'{name}: Rogan curves: copied {done}, not {skipped}'
