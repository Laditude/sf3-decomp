"""Extract every game-data table from the player's discs, prove each round-trips, and build the merged table set.

    python -I extract.py [--discs S1,S2,S3,PD] [--out DIR] [--no-merge]

For each disc: DIR/<disc>/<table>.csv (default DIR = Work/data; game data, never into the repository), the round
trip of each table (CSV -> binary, byte-identical to the disc's blocks), then tools/data/merge.py: the merged tables
with the project's overrides (data/overrides) applied, DIR/merged/<table>.csv. DIR/report.txt lists row counts per
disc, the round-trip results, the merge's counts and every problem. docs/DATA_TABLES.md describes every column.
Discs (12 Nov 2026): the values from the original discs (x5lib.ORIGINALS: S1US, S2JP, S3JP, PDJP), the name labels
from the fan translation's images (x5lib.DISCS 'S1'..'PD') when they are there (common.Disc)."""
import os, sys, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import disc, round_trip, write_csv, WORK_DATA, TAGS
import items, spells, characters, classes, specials, monsters, friendship, art, scenery, scenefiles, battles, shops
import battlerules, sceneobjects, bookcase, music, voices, blacksmith

ALL = [items.TABLE, spells.TABLE, spells.WEAPON_TABLE, specials.TABLES[0], *specials.TABLES[1:], classes.TABLE, classes.WEAPON_TYPES,
       characters.TABLE, characters.CLASSES_TABLE, characters.PROMOTIONS, characters.HEROES, monsters.TABLE,
       monsters.TABLES[1], *friendship.TABLES, *art.TABLES, *scenery.TABLES, *scenefiles.TABLES, *battles.TABLES,
       *shops.TABLES, *battlerules.TABLES, *sceneobjects.TABLES, *bookcase.TABLES, *music.TABLES,
       *voices.TABLES, *blacksmith.TABLES]
BY_NAME = {t.name: t for t in ALL}


def extract(tags, out, tables=None):
    report, counts, trips = [], collections.defaultdict(dict), collections.defaultdict(dict)
    use = [t for t in ALL if tables is None or t.name in tables]       # (TABLES: the check run's few)
    for tag in tags:
        d = disc(tag)
        for t in use:
            if not t.available(d):
                counts[t.name][tag] = '-'; trips[t.name][tag] = 'not on this disc'; continue
            rows = t.read(d)
            write_csv(os.path.join(out, tag, t.name + '.csv'), t.header(tag), rows)
            counts[t.name][tag] = len(rows)
            if t.name in ('classes', 'weapon_types'):
                trips[t.name][tag] = 'no binary (text and code)'
                continue
            ok, msg = round_trip(t, d, rows)
            trips[t.name][tag] = ('OK ' if ok else 'FAILS ') + msg
        print(f'{tag}: {len(use)} tables written')
    w = max(len(t.name) for t in use)
    report.append('Rows per disc')
    report.append(f'{"table":{w}}  ' + '  '.join(f'{t:>5}' for t in tags))
    for t in use:
        report.append(f'{t.name:{w}}  ' + '  '.join(f'{str(counts[t.name].get(g, "")):>5}' for g in tags))
    report.append('')
    report.append('Round trips (CSV -> binary, compared with the disc)')
    for t in use:
        for g in tags:
            report.append(f'{t.name:{w}}  {g:3}  {trips[t.name].get(g, "")}')
    return report, counts, trips


def constant_columns(tags, out):
    """stored columns with one value on every row of every disc (worth knowing: a field nothing uses)"""
    from common import read_csv
    lines = []
    for t in ALL:
        vals = collections.defaultdict(set)
        cols = [c.name for c in t.columns('S3') if c.stored]
        for g in tags:
            p = os.path.join(out, g, t.name + '.csv')
            if not os.path.exists(p): continue
            _, rows = read_csv(p)
            for r in rows:
                for c in cols:
                    if c in r: vals[c].add(r[c])
        const = [f'{c}={next(iter(v))}' for c, v in vals.items() if len(v) == 1 and len(rows) > 1]
        if const: lines.append(f'{t.name}: ' + ', '.join(const))
    return lines


def snapshot(out):
    """keep a copy of the merged tables (Work/data/snapshots/merged_<date>_<time>) unless the newest is the same: the
    base tools/data/diff_overrides.py compares an edited copy with"""
    import shutil, time, filecmp
    src, snaps = os.path.join(out, 'merged'), os.path.join(out, 'snapshots')
    os.makedirs(snaps, exist_ok=True)
    have = sorted(os.listdir(snaps))
    files = sorted(f for f in os.listdir(src) if f.endswith('.csv'))
    if have:
        last = os.path.join(snaps, have[-1])
        if sorted(os.listdir(last)) == files and all(filecmp.cmp(os.path.join(src, f), os.path.join(last, f), shallow=False)
                                                     for f in files):
            return last + ' (unchanged)'
    dst = os.path.join(snaps, 'merged_' + time.strftime('%Y-%m-%d_%H%M%S'))
    shutil.copytree(src, dst)
    return dst


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--discs', default=','.join(TAGS))
    ap.add_argument('--out', default=WORK_DATA)
    ap.add_argument('--no-merge', action='store_true')
    ap.add_argument('--tables', help='only these tables, NAME,NAME (and the merge of them: the same rows as the full run makes; `build.py --check`)')
    a = ap.parse_args()
    tags = [t.strip() for t in a.discs.split(',') if t.strip()]
    only = {n.strip() for n in a.tables.split(',') if n.strip()} if a.tables else None
    if only and only - set(BY_NAME): ap.error('--tables: no such table: ' + ', '.join(sorted(only - set(BY_NAME))))
    report, counts, trips = extract(tags, a.out, only)
    if not only: report += ['', 'Stored columns with one value on every disc'] + constant_columns(tags, a.out)
    bad = [f'{t} {g}' for t, v in trips.items() for g, m in v.items() if m.startswith('FAILS')]
    if not a.no_merge:
        import merge
        mr = merge.build(a.out, tags)
        report += [''] + mr
        report.append('snapshot of the merged tables: ' + snapshot(a.out))
    report += ['', f'round trips failing: {len(bad)}'] + bad
    with open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(report) + '\n')
    print('\n'.join(report))
    if not bad and not a.no_merge and len(tags) == len(TAGS) and not only:
        sys.path.insert(0, os.path.join(HERE, '..'))
        import cachestamp, x5lib            # (tools/cachestamp.py: what made the tables; banks_build's check reads it)
        cachestamp.write(a.out, 'data', {t: x5lib.DISCS[t] for t in tags if t in x5lib.DISCS})
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
