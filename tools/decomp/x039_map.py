"""X039's allocation table (tools/decomp/x039_map.json, 23 Nov 2026): what in X039's file is live, what our builds place
there, and what is free. Read by relink_modules.py (the reservations stay out of X039's relinked code) and coresident.py
(the free parts of X039's tail); the check holds the table against the C.

    python -I tools/decomp/x039_map.py check               the table against decomp/s3/x039*.c (HELPER and KEEP marks),
                                                           save_unified.h and turn_strip.h (the address macros), and itself
    python -I tools/decomp/x039_map.py free [CODE_END]     the free parts of the code region above CODE_END (hex; default
                                                           the 16 Nov relink's 060C3BBC): around the islands, the pins and
                                                           the reservations

Why (Work/analysis/x039_scrutiny_2026-11-23.md): the relinked layout's "tail" 0x060C3BBC-0x060C7390 is not one block;
four of X039's data islands lie inside it (464 bytes the PCM player reads on every voice clip), the TURN_ORDER_STRIP
pin x039_ts_show sits in it, and the continuation record is reserved at its end.
"""
import os, re, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TABLE = os.path.join(HERE, 'x039_map.json')
X039_C = [os.path.join(ROOT, 'decomp', 's3', f) for f in ('x039.c', 'x039_p1.c', 'x039_p2.c', 'x039_p3.c', 'x039_p4.c')]
HEADERS = [os.path.join(ROOT, 'decomp', 'include', f) for f in ('save_unified.h', 'turn_strip.h', 'save_global.h', 'bookcase_sort.h',
                                                                  'split.h', 'config_page.h', 'single_weapon.h', 'town_song.h', 'weapon_colours.h', 'weather.h', 'battle_prep.h',
                                                                  'reserve_next.h', 'hq_sell.h')]


def h(s): return int(s, 16)


def load(path=TABLE):
    return json.load(open(path, encoding='utf-8'))


def islands(t=None):
    t = t or load()
    return [(h(i['range'][0]), h(i['range'][1]), i['what']) for i in t['islands']]


def reservations(t=None, layout='relinked'):
    t = t or load()
    return [(h(r['range'][0]), h(r['range'][1]), r['name']) for r in t['reservations'] if layout in r['layouts']]


def code_limit(t=None):
    """where X039's relinked code must end: the lowest reservation's start (relink_modules.relink's hi for X039)"""
    t = t or load()
    hi = h(t['code_region'][1])
    return min([s for s, e, _ in reservations(t)] + [hi])


def taken(t=None, code_end=None):
    """[(start, end, what)] inside the code region above code_end: islands, pins (their room), reservations"""
    t = t or load()
    out = islands(t) + reservations(t)
    out += [(h(p['at']), h(p['at']) + p['room'], 'pin ' + p['name']) for p in t['pins']]
    if code_end is not None:
        out = [(max(s, code_end), e, w) for s, e, w in out if e > code_end]
    return sorted(out)


def free_parts(code_end, t=None):
    """[(start, end)] of the code region above code_end that nothing in the table holds (the relinked layout's free
    tail, in pieces)"""
    t = t or load()
    hi = h(t['code_region'][1])
    out, at = [], code_end
    for s, e, w in taken(t, code_end):
        if s > at: out.append((at, s))
        at = max(at, e)
    if hi > at: out.append((at, hi))
    return out


def check(t=None):
    """problems (strings): the table against the C and itself"""
    t = t or load()
    bad = []
    src = {p: open(p, encoding='utf-8').read() for p in X039_C}
    body = '\n'.join(src.values())
    keeps = {int(x, 16) for x in re.findall(r'^\s*KEEP\((0x[0-9A-Fa-f]+)\)', body, re.M)}
    isl = {s for s, e, w in islands(t)}
    # the islands are the C's KEEP marks inside the code region (0x060C7390, the data words, is the region's end)
    lo, hi = h(t['code_region'][0]), h(t['code_region'][1])
    for k in sorted(keeps):
        if lo <= k < hi and k not in isl: bad.append(f'KEEP(0x{k:08X}) in x039 C has no island in the table')
    for s in sorted(isl):
        if s not in keeps: bad.append(f'island {s:08X} has no KEEP mark in the C')
    helpers = {int(x, 16) for x in re.findall(r'^\s*HELPER\((0x[0-9A-Fa-f]+)\)', src[X039_C[0]], re.M)}
    listed = {h(p['at']): p for p in t['pins'] + t['helpers']}
    for a in sorted(helpers - set(listed)): bad.append(f'HELPER(0x{a:08X}) in x039.c is not in the table')
    for a in sorted(set(listed) - helpers): bad.append(f'{listed[a]["name"]} {a:08X} in the table has no HELPER mark')
    macros = {}
    for p in HEADERS:
        for n, v in re.findall(r'#define\s+((?:SU|TS|SG|BC|SP|SW|CFG|WC|WX|BPREP|RL|HQS)_AT_\w+)\s+(0x[0-9A-Fa-f]+)', open(p, encoding='utf-8').read()):
            macros[n] = int(v, 16)
    for p in t['pins']:
        m = p.get('macro')
        if m not in macros: bad.append(f'pin {p["name"]}: macro {m} not found')
        elif macros[m] != h(p['at']): bad.append(f'pin {p["name"]}: {m} is {macros[m]:08X}, the table {p["at"]}')
    pinned_macros = {p.get('macro') for p in t['pins']}
    for m, v in macros.items():
        if lo <= v < hi and m not in pinned_macros: bad.append(f'{m} 0x{v:08X} names X039 but is not a pin in the table')
    # nothing overlaps: islands, pins and helpers at their rooms (the packed layout's slot room), reservations, the
    # live ranges; everything placed inside the code region
    rng = [(s, e, 'island ' + w) for s, e, w in islands(t)]
    rng += [(h(p['at']), h(p['at']) + p['room'], p['name']) for p in t['pins'] + t['helpers']]
    rng += [(h(r['range'][0]), h(r['range'][1]), r['name']) for r in t['reservations']]
    live = [(h(x['range'][0]), h(x['range'][1]), x['what']) for x in t['live']]
    for s, e, w in rng:
        if not (lo <= s < e <= hi): bad.append(f'{w} [{s:08X}-{e:08X}) is not inside the code region')
        for ls, le, lw in live:
            if s < le and ls < e: bad.append(f'{w} [{s:08X}-{e:08X}) overlaps live {lw[:40]}')
    srt = sorted(rng)
    for (s1, e1, w1), (s2, e2, w2) in zip(srt, srt[1:]):
        if s2 < e1:
            # a packed helper's room and a relinked-only reservation may share bytes (the layouts differ), nothing else
            rel = {r['name'] for r in t['reservations'] if r['layouts'] == ['relinked']}
            if not ((w1 in rel) ^ (w2 in rel)):
                bad.append(f'{w1} [{s1:08X}-{e1:08X}) overlaps {w2} [{s2:08X}-{e2:08X})')
    for r in t['reservations']:
        if h(r['range'][1]) - h(r['range'][0]) != r['bytes']: bad.append(f'{r["name"]}: range and bytes differ')
        for s, e, w in islands(t) + [(h(p['at']), h(p['at']) + p['room'], p['name']) for p in t['pins']]:
            if s < h(r['range'][1]) and h(r['range'][0]) < e: bad.append(f'{r["name"]} overlaps {w}')
    return bad


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('check', 'free'): sys.exit(__doc__)
    t = load()
    if sys.argv[1] == 'check':
        bad = check(t)
        for b in bad: print('PROBLEM ' + b)
        print(f'x039_map: {len(t["islands"])} islands, {len(t["pins"])} pins, {len(t["helpers"])} helpers, '
              f'{len(t["reservations"])} reservations; {len(bad)} problems')
        sys.exit(1 if bad else 0)
    ce = h(sys.argv[2]) if len(sys.argv) > 2 else 0x060C3BBC
    parts = free_parts(ce, t)
    for s, e, w in taken(t, ce): print(f'taken {s:08X}-{e:08X} {e - s:6d}  {w}')
    for s, e in parts: print(f'free  {s:08X}-{e:08X} {e - s:6d}')
    print(f'free above {ce:08X}: {sum(e - s for s, e in parts)} bytes in {len(parts)} parts, the largest '
          f'{max((e - s for s, e in parts), default=0)}')


if __name__ == '__main__':
    main()
