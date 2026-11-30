"""The nightly load-time check (30 Nov 2026; tools/nightly.py step load_aio): the V-blanks dark, the CD reads and the seek time
of every scene transition of a recorded run, against a stored baseline.

    python -I emu/load_check.py windows REC.jsonl OUT.json          the transitions of a cdlog_wrap.py record
    python -I emu/load_check.py compare OUT.json BASELINE.json      table; exit 1 when a transition is slower than the limit

A transition (window) is a run of at least --minblack dark frames (luminance <= 3): it starts where the fade began (the picture
fell from its plateau) and ends at the first lit frame. Its kind is read from the attacker word (0x06087E84) as the combat
tools do: combat-in (a unit id appears during the dark), combat-out (it is a unit id before and not after), else the scene
change. Key: KIND:SCENE>SCENE#N, N counting the same key in the run (the harness plays the same inputs, so a run of the
same game state repeats them). Measured per window: dark (V-blanks at luminance <= 3), frames (the whole window), seek_ms (the
drive's seek time, Beetle's model, summed), reads (seeks), sectors, long (seeks of 300 ms or more).

Verdict: a window in both runs is SLOWER when dark or seek_ms grew by more than LIMIT (10 %) and by more than a floor (6 V-blanks,
100 ms: a small window moves by a frame without a cause); FASTER the same way down. FAIL on any SLOWER, or on fewer than
MIN_MATCH windows in common (the run did not reach where the baseline's did). Windows in one run only are listed, not failed.
The harness is deterministic for one image; a different build can shift a combat's place in the run, which shows as unmatched."""
import sys, os, json, argparse

LIMIT, FLOOR_FRAMES, FLOOR_MS, MIN_MATCH = 0.10, 6, 100.0, 5
DARK = 3


def windows(rows, minblack=8):
    rows = [r for r in rows if 'jump' not in r]
    n = len(rows)
    lum = lambda i: rows[i]['lum'] if rows[i]['lum'] is not None else 255
    runs, i = [], 0
    while i < n:
        if lum(i) <= DARK:
            j = i
            while j + 1 < n and lum(j + 1) <= DARK: j += 1
            if j - i + 1 >= minblack: runs.append((i, j))
            i = j + 1
        else: i += 1
    out, seen = [], {}
    valid = lambda v: v < 0x200
    for (i, j) in runs:
        k = i
        while k > 0 and lum(k - 1) < lum(k) + 100 and lum(k - 1) >= lum(k) and i - k < 90: k -= 1
        m = j + 1
        while m < n and lum(m) <= DARK: m += 1
        m = min(m, n - 1)
        before = rows[max(0, k - 1)]['att']; during = [rows[x]['att'] for x in range(i, j + 1)]; after = rows[min(n - 1, m + 2)]['att']
        kind = 'in' if (not valid(before) and any(valid(v) for v in during) and valid(after)) else 'out' if (valid(before) and not valid(after)) else 'scene'
        sc0, sc1 = rows[max(0, i - 2)]['sc'], rows[min(n - 1, m)]['sc']
        key0 = f'{kind}:{sc0}>{sc1}'
        seen[key0] = seen.get(key0, 0) + 1
        sk = [s for x in range(k, m + 1) for s in rows[x]['seeks']]
        out.append(dict(key=f'{key0}#{seen[key0]}', at=k, dark=sum(1 for x in range(k, m + 1) if lum(x) <= DARK), frames=m - k + 1,
                        seek_ms=round(sum(s[2] for s in sk)), reads=len(sk), sectors=sum(rows[x]['sec'] for x in range(k, m + 1)),
                        long=sum(1 for s in sk if s[2] >= 300)))
    return out


def compare(new, base):
    """(rows, failed, text lines); rows: (key, verdict, new, base)"""
    B = {w['key']: w for w in base}; N = {w['key']: w for w in new}
    rows, bad = [], 0
    for k, w in N.items():
        b = B.get(k)
        if not b: continue
        v = 'same'
        for what, floor in (('dark', FLOOR_FRAMES), ('seek_ms', FLOOR_MS)):
            d = w[what] - b[what]
            if d > floor and d > LIMIT * b[what]: v = 'SLOWER'
            elif d < -floor and -d > LIMIT * b[what] and v != 'SLOWER': v = 'faster'
        bad += v == 'SLOWER'
        rows.append((k, v, w, b))
    return rows, bad, [k for k in N if k not in B], [k for k in B if k not in N]


def report(new, base):
    rows, bad, only_new, only_base = compare(new, base)
    L = ['| transition | result | dark V-blanks | seek ms | reads | long seeks |', '|---|---|---|---|---|---|']
    for k, v, w, b in rows:
        L.append(f'| {k} | {v} | {w["dark"]} ({w["dark"] - b["dark"]:+d}) | {w["seek_ms"]} ({w["seek_ms"] - b["seek_ms"]:+d}) | {w["reads"]} ({w["reads"] - b["reads"]:+d}) | {w["long"]} |')
    if only_new: L.append('only in this run: ' + ', '.join(only_new))
    if only_base: L.append('only in the baseline: ' + ', '.join(only_base))
    fail = bad > 0 or len(rows) < MIN_MATCH
    sl = [k for k, v, *_ in rows if v == 'SLOWER']; fa = [k for k, v, *_ in rows if v == 'faster']
    head = (f'{len(rows)} transitions compared, {len(sl)} slower' + (f' ({", ".join(sl[:4])})' if sl else '') +
            f', {len(fa)} faster' + (f' ({", ".join(fa[:4])})' if fa else '') +
            (f'; only {len(rows)} in common (need {MIN_MATCH}): the run did not reach the baseline\'s places' if len(rows) < MIN_MATCH else ''))
    return fail, head, L


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('op', choices=('windows', 'compare')); ap.add_argument('a'); ap.add_argument('b')
    ap.add_argument('--minblack', type=int, default=8)
    a = ap.parse_args()
    if a.op == 'windows':
        rows = [json.loads(l) for l in open(a.a, encoding='utf-8')]
        w = windows(rows, a.minblack)
        json.dump(w, open(a.b, 'w'), indent=0)
        print(f'{len(w)} transitions ({len(rows)} frames) -> {a.b}')
        for x in w: print(f'  {x["key"]:22s} dark {x["dark"]:4d} frames {x["frames"]:4d} seek {x["seek_ms"]:5d} ms reads {x["reads"]:3d} sectors {x["sectors"]:4d} long {x["long"]}')
        return 0
    new = json.load(open(a.a)); base = json.load(open(a.b)) if os.path.isfile(a.b) else None
    if base is None:
        print(f'no baseline {a.b}: this run is the first ({len(new)} transitions)'); return 0
    fail, head, L = report(new, base)
    print('\n'.join(L)); print(('FAIL ' if fail else 'PASS ') + head)
    return 1 if fail else 0


if __name__ == '__main__':
    sys.exit(main())
