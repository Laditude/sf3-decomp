"""The field first person's outdoor scenes (option FIRST_PERSON_VIEW, the owner's FP1, round 89: towns and outdoor maps only;
indoors B + Y does nothing and an active view is suspended): data/first_person_view_scenes.csv (one row a scene of each
scenario's own scene table, with how it was classed) and decomp/include/first_person_view_scenes.h (the bits the game reads).

    python -I tools/decomp/gen_first_person_view.py --classify     the CSV from the extracted game data (Work/data/<disc>:
                                                                   scenes.csv, warps.csv, maps/<MAP>/cells.csv) and
                                                                   data/first_person_indoor.csv; rows in OVERRIDE win
    python -I tools/decomp/gen_first_person_view.py [--check]      the headers from the CSVs (--check: exit 1 when one differs)

FP8 (round 92): data/first_person_view_night.csv (hand-kept, one row a scene, the reason and the story flag that ends the night)
-> decomp/include/first_person_view_night.h: fpv_night(bank, scene, flags) is 1 where the field's first person shows the night sky.

The map header can't tell indoor from outdoor (ENGINE_NOTES "The battle camera": S1's indoor maps carry the castles' flags),
so the classes come from the scenes' own data, in this order:
  outdoor  terrain   the map has walk terrain in its cells (a map built for battles: fields, plains, most towns and
                     villages, which are battle maps too), unless the map is on the battle first person's indoor list
                     (data/first_person_indoor.csv: castles, caves, ruins, the prison, a train's hold)
  indoor   battle    a battle map on that indoor list
  indoor   shared    a map that five or more scene rows share: the generic interiors (S3HONJ / S2HONJ / HONJIN the HQ,
                     S3CHUR / S2CHUR / MUCHUR the church and shop)
  outdoor  town      a map without terrain (a still map, drawn for the camera above) that a warp joins to one of those
                     shared interiors, from any scene using that map: the town the HQ and church doors open from
  indoor   room      every other still map (a house, a hall, a ship's cabin, a film's backdrop)
The scene numbers are the scenario's own table's (game state +0x10 with its bank active: banks.h BANK_ACTIVE)."""
import os, sys, csv, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
CSV_OUT = os.path.join(REPO, 'data', 'first_person_view_scenes.csv')
H_OUT = os.path.join(REPO, 'decomp', 'include', 'first_person_view_scenes.h')
NIGHT_CSV = os.path.join(REPO, 'data', 'first_person_view_night.csv')
NIGHT_H = os.path.join(REPO, 'decomp', 'include', 'first_person_view_night.h')
BATTLE_INDOOR = os.path.join(REPO, 'data', 'first_person_indoor.csv')
DISCS = (('S3', 0), ('S1', 1), ('S2', 2), ('PD', 3))          # banks.h BANK_S3 0, BANK_S1 1, BANK_S2 2, BANK_PD 3
SHARED = 5
OVERRIDE = {}                                                  # (disc, scene): ('outdoor' | 'indoor', reason)


def work_data():
    sys.path.insert(0, os.path.join(REPO, 'emu'))
    from paths import WORK
    return os.path.join(WORK, 'data')


def classify():
    data = work_data()
    bmaps = {(r['disc'], r['map']) for r in csv.DictReader(open(BATTLE_INDOOR, encoding='utf-8'))}
    rows = []
    for disc, bank in DISCS:
        sc = {int(r['row']): r for r in csv.DictReader(open(os.path.join(data, disc, 'scenes.csv'), encoding='utf-8'))}
        mp = {i: r['mpd_name'].rsplit('.', 1)[0] for i, r in sc.items()}
        terr = {}
        for m in set(mp.values()):
            p = os.path.join(data, disc, 'maps', m, 'cells.csv')
            terr[m] = os.path.exists(p) and any(c['terrain'] != '0' for c in csv.DictReader(open(p, encoding='utf-8')))
        uses = {}
        for m in mp.values(): uses[m] = uses.get(m, 0) + 1
        adj = {}
        for w in csv.DictReader(open(os.path.join(data, disc, 'warps.csv'), encoding='utf-8')):
            a, b = int(w['from_scene']), int(w['scene'])
            adj.setdefault(a, set()).add(b); adj.setdefault(b, set()).add(a)
        town = {}                                              # a still map -> the shared interiors its scenes warp to
        for i in sorted(sc):
            m = mp[i]
            if terr[m] or uses[m] >= SHARED: continue
            hq = {mp[j] for j in adj.get(i, ()) if j in mp and uses[mp[j]] >= SHARED and not terr[mp[j]]}
            if hq: town[m] = town.get(m, set()) | hq
        for i in sorted(sc):
            m = mp[i]
            if (disc, i) in OVERRIDE: kind, why = OVERRIDE[(disc, i)]
            elif terr[m] and (disc, m) not in bmaps: kind, why = 'outdoor', 'terrain'
            elif terr[m]: kind, why = 'indoor', 'battle'
            elif uses[m] >= SHARED: kind, why = 'indoor', 'shared'
            elif m in town: kind, why = 'outdoor', 'town (warps to ' + ' '.join(sorted(town[m])) + ')'
            else: kind, why = 'indoor', 'room'
            rows.append(dict(disc=disc, bank=bank, scene=i, map=m, place=sc[i]['place'], kind=kind, reason=why))
    with open(CSV_OUT, 'w', encoding='utf-8', newline='\n') as f:
        w = csv.DictWriter(f, fieldnames=['disc', 'bank', 'scene', 'map', 'place', 'kind', 'reason'], lineterminator='\n')
        w.writeheader(); w.writerows(rows)
    n = {}
    for r in rows: n[(r['disc'], r['kind'])] = n.get((r['disc'], r['kind']), 0) + 1
    print(f'{CSV_OUT}: ' + ', '.join(f'{d} {n.get((d, "outdoor"), 0)} outdoor / {n.get((d, "indoor"), 0)} indoor' for d, _ in DISCS))


def header():
    words = {}
    for r in csv.DictReader(open(CSV_OUT, encoding='utf-8')):
        b, s = int(r['bank']), int(r['scene'])
        if not 0 <= s < 256: raise SystemExit(f'scene {s} (0-255)')
        if r['kind'] == 'outdoor': words[(b, s >> 5)] = words.get((b, s >> 5), 0) | 1 << (s & 31)
    lit = lambda b, k: f'0x{words.get((b, k), 0):08X}'

    def tree(b, lo, hi):
        if hi - lo == 1: return lit(b, lo)
        mid = (lo + hi) // 2
        return f'(k < {mid} ? {tree(b, lo, mid)} : {tree(b, mid, hi)})'
    banks = [f'    if (bank == {b})\n        m = {tree(b, 0, 8)};' for _, b in DISCS]
    return '\n'.join([
        '/* first_person_view_scenes.h: generated by tools/decomp/gen_first_person_view.py from data/first_person_view_scenes.csv;',
        ' * edit the CSV (or the generator\'s OVERRIDE), not this file. Option FIRST_PERSON_VIEW (the owner\'s FP1, round 89, 4 Dec 2026):',
        ' * fpv_outdoor(bank, scene) is 1 for a town or an outdoor map of that scenario\'s own scene table, where the field\'s first',
        ' * person may be in force. A bit a scene in eight 32-bit words a bank, picked by comparisons; the bit brought down by',
        ' * shifts of 16, 8, 4, 2 and 1 (no shift by a variable: libgcc). No data sections. */',
        '#ifndef FIRST_PERSON_VIEW_SCENES_H',
        '#define FIRST_PERSON_VIEW_SCENES_H',
        '',
        '#include "sf3.h"',
        '',
        'static inline __attribute__((always_inline)) s32 fpv_outdoor(u32 bank, u32 scene)',
        '{',
        '    u32 m = 0, k = scene >> 5;',
        '    if (scene >= 256)',
        '        return 0;'] + banks + [
        '    if (scene & 16) m >>= 16;',
        '    if (scene & 8) m >>= 8;',
        '    if (scene & 4) m >>= 4;',
        '    if (scene & 2) m >>= 2;',
        '    if (scene & 1) m >>= 1;',
        '    return m & 1;',
        '}',
        '',
        '#endif',
        ''])


def night_header():
    """fpv_night: by story flag, the scenes sharing it (night while the flag is clear); constant bit tests (no variable shifts)"""
    outdoor = {(int(r['bank']), int(r['scene'])) for r in csv.DictReader(open(CSV_OUT, encoding='utf-8')) if r['kind'] == 'outdoor'}
    groups = {}
    for r in csv.DictReader(open(NIGHT_CSV, encoding='utf-8')):
        b, sc, f = int(r['bank']), int(r['scene']), int(r['flag_clear'], 0)
        if (b, sc) not in outdoor: raise SystemExit(f'night row {r["disc"]} scene {sc} is not an outdoor scene (FP1)')
        groups.setdefault((b, f), []).append(sc)
    body = []
    for (b, f), scs in sorted(groups.items()):
        t = ' || '.join(f'scene == {x}' for x in sorted(scs))
        body.append(f'    if (bank == {b} && ({t}))\n        return !(fl[0x{f >> 3:X}] & 0x{1 << (f & 7):02X});   /* flag 0x{f:X} */')
    return '\n'.join([
        '/* first_person_view_night.h: generated by tools/decomp/gen_first_person_view.py from data/first_person_view_night.csv; edit the CSV,',
        ' * not this file. Option FIRST_PERSON_VIEW (the owner\'s FP8, round 92, 5 Dec 2026): fpv_night(bank, scene, fl) is 1 where the field\'s',
        ' * first person shows the night sky: the scene is on the list and its story flag (fl = the game state\'s flag bytes, GS +0x350) is clear. */',
        '#ifndef FIRST_PERSON_VIEW_NIGHT_H',
        '#define FIRST_PERSON_VIEW_NIGHT_H',
        '',
        '#include "sf3.h"',
        '',
        'static inline __attribute__((always_inline)) s32 fpv_night(u32 bank, u32 scene, const u8 *fl)',
        '{'] + body + [
        '    return 0;',
        '}',
        '',
        '#endif',
        ''])


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--classify', action='store_true'); ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    if a.classify: classify()
    h = header()
    if a.check:
        old = open(H_OUT, encoding='utf-8').read() if os.path.exists(H_OUT) else ''
        nh = night_header()
        oldn = open(NIGHT_H, encoding='utf-8').read() if os.path.exists(NIGHT_H) else ''
        sys.exit(0 if old == h and oldn == nh else f'{H_OUT} or {NIGHT_H} differs from the CSV: run tools/decomp/gen_first_person_view.py')
    open(H_OUT, 'w', encoding='utf-8', newline='\n').write(h)
    open(NIGHT_H, 'w', encoding='utf-8', newline='\n').write(night_header())
    print(H_OUT); print(NIGHT_H)


if __name__ == '__main__':
    main()
