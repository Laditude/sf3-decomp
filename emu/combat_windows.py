"""Combat windows of a CD-log jsonl (combat1, 30 Nov 2026): python -I combat_windows.py CUE JSONL [--v] [--json OUT]
A window = a dark run (luminance <= 3 for >= 20 V-blanks, gaps < 8 joined) widened to the fade: start = last frame before it with
luminance >= 0.8 of the plateau before, end = first frame after it >= 0.8 of the plateau after.  Reads (FAD, sectors, seek ms) whose
start frame falls inside; transfer = sectors / 150 per second (2x), 'other' = window - seeks - transfer (fades, waits, CPU).
Kind: entry (X045 or a stage read), exit (ITEM_CG), other."""
import sys, json, argparse, statistics
sys.path.insert(0, 'P:/Projects/Modding - SF3 Project/Work/tmp/loadtime')
import analyze as A
ap = argparse.ArgumentParser(); ap.add_argument('cue'); ap.add_argument('jsonl'); ap.add_argument('--v', action='store_true')
ap.add_argument('--json', default=None)
o = ap.parse_args()
rows = [json.loads(l) for l in open(o.jsonl) if '"jump"' not in l]
ent = A.files_of(o.cue) if o.cue != '-' else []; starts = [e[0] for e in ent]
nm = (lambda fad: A.name_at(ent, starts, fad)) if ent else (lambda fad: '?')
lum = [r['lum'] if r['lum'] is not None else 0 for r in rows]
n = len(rows)
dark = []; i = 0
while i < n:
    if lum[i] <= 3:
        j = i; last = i
        while j < n and (lum[j] <= 3 or j - last < 8):
            if lum[j] <= 3: last = j
            j += 1
        if last - i + 1 >= 20: dark.append((i, last))
        i = j
    else: i += 1
# merge dark runs closer than 8
res = []
for (a, b) in dark:
    pb = [lum[k] for k in range(max(0, a - 40), a)]; pa = [lum[k] for k in range(b + 1, min(n, b + 41))]
    if not pb or not pa: continue
    Lb = statistics.median(pb); La = statistics.median(pa)
    s = a
    while s > 0 and lum[s - 1] < 0.8 * Lb and a - s < 60: s -= 1
    s = max(0, s - 1) if False else s
    # walk back to last frame >= 0.8*Lb
    k = a
    while k > 0 and lum[k] < 0.8 * Lb and a - k < 60: k -= 1
    s = k
    k = b
    while k < n - 1 and lum[k] < 0.8 * La and k - b < 60: k += 1
    e = k
    prev_e = res[-1]['e'] if res else 0
    pre = [f for f in range(max(prev_e + 1, s - 35), s) if rows[f]['seeks']]
    if pre: s = pre[0]
    reads = []
    for f in range(s, e + 1):
        for sk in rows[f]['seeks']: reads.append((f, sk))
    secs = sum(rows[f]['sec'] for f in range(s, e + 1))
    names = [nm(sk[0]) for f, sk in reads]
    kind = 'exit' if any('ITEM_CG' in x for x in names) else 'entry' if any(x.startswith(('X045', 'X8PC', 'X2ST')) or '/X045' in x or '/X8PC' in x or '/_SF' in x for x in names) else 'other'
    seekms = sum(sk[2] for f, sk in reads)
    evf = [f for f, sk in reads]
    secs_each = []
    for qi, f in enumerate(evf):
        nxt = evf[qi + 1] if qi + 1 < len(evf) else min(e + 1, n)
        secs_each.append(sum(rows[x]['sec'] for x in range(f, nxt)))
    res.append(dict(s=s, e=e, dark=b - a + 1, win=e - s + 1, kind=kind, reads=[(f, nm(sk[0]), sk[0], sk[1], sk[2], secs_each[qi]) for qi, (f, sk) in enumerate(reads)], seek=seekms, sec=secs, sc=(rows[s]['sc'], rows[min(e, n - 1)]['sc'])))
fps = 59.82
for r in res:
    tr = r['sec'] / 150 * 1000
    w = r['win'] / fps * 1000
    print(f"f{r['s']:5d}-{r['e']:5d} {r['kind']:5s} sc {r['sc']} win {r['win']:3d}f {w:5.0f}ms dark {r['dark']:3d}f | reads {len(r['reads'])} sec {r['sec']:4d} seek {r['seek']:5.0f} xfer {tr:5.0f} other {w - r['seek'] - tr:5.0f}")
    if o.v:
        for f, name, fad, d, ms, sc in r['reads']: print(f"        f{f} {name} fad {fad} d {d:+d} seek {ms:.0f}ms sec {sc}")
if o.json: json.dump(res, open(o.json, 'w'))
