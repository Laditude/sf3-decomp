import re, os, json, csv
B = json.load(open('bases.json'))
rx = re.compile(r'^\s*([0-9a-f]+):\s+([0-9a-f]{2}) ([0-9a-f]{2})\s+(.*)$')
rows = []
for fn in sorted(B):
    p = 'dis/' + fn + '.dis'
    if not os.path.exists(p): continue
    ins = [(int(m.group(1), 16), m.group(4).replace('\t', ' ')) for m in map(rx.match, open(p)) if m]
    # split functions at rts (+ delay slot)
    funcs, cur = [], []
    for i, (a, t) in enumerate(ins):
        cur.append((a, t))
        if t.startswith('rts'):
            if i + 1 < len(ins): cur.append(ins[i + 1])
            funcs.append(cur); cur = []
    for f in funcs:
        txt = [t for _, t in f]
        calls = sum('! 602a084' in t for t in txt)
        if not calls: continue
        for k, (a, t) in enumerate(f):
            m = re.match(r'(mov #(59|60),(r\d+))|(cmp/eq #(59|60),r0)', t)
            if not m: continue
            ctx = [x for _, x in f[max(0, k - 2):k + 5]]
            nxt = ' | '.join(x for _, x in f[k + 1:k + 4])
            val = int(m.group(2) or m.group(5))
            reg = m.group(3)
            guess = 'unclassified'
            if m.group(4): guess = 'equality test with id 59/60'
            elif reg and re.search(r'cmp/(hi|hs|gt|ge) ' + reg + ',', nxt):
                cm = re.search(r'cmp/(?:hi|hs|gt|ge) ' + reg + r',(r\d+)', nxt)
                other = cm.group(1) if cm else None
                around = ' '.join(x for _, x in f[max(0, k - 4):k + 4])
                if other and re.search(r'add #1,' + other + r'\b', around):
                    guess = 'loop over party ids 0..59' if val == 59 else 'loop bound (< 60)'
                else:
                    guess = 'party-id range check (id <= 59)' if val == 59 else 'count bound (< 60)'
            elif reg and re.search(r'cmp/(hi|hs|gt|ge) r\d+,' + reg, nxt):
                guess = 'reverse compare with ' + str(val)
            rows.append(dict(file=fn, func=f'0x{f[0][0]:08X}', site=f'0x{a:08X}', file_offset=f'0x{a - B[fn]:X}',
                             value=val, getCharacter_calls=calls, guess=guess, context=' ; '.join(ctx)))
with open('roster_limit_sites.csv', 'w', newline='') as fh:
    w = csv.DictWriter(fh, fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)
from collections import Counter
print(len(rows), Counter(r['guess'] for r in rows))
