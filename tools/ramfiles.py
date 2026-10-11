import os, sys
D = '/home/claude/sf3/discs/s3'
rams = {}
for i in range(8):
    rams[(i,'H')] = open(f'h{i}.bin','rb').read()
    rams[(i,'L')] = open(f'l{i}.bin','rb').read()
BASE = {'H':0x06000000,'L':0x00200000}
res = []
for fn in sorted(os.listdir(D)):
    f = open(os.path.join(D,fn),'rb').read()
    if len(f) < 64: continue
    # choose an anchor window with entropy
    anc = None
    for off in range(0, min(len(f)-32, 4096), 16):
        w = f[off:off+32]
        if len(set(w)) >= 12: anc = off; break
    if anc is None: continue
    w = f[anc:anc+32]
    for (i,r), ram in rams.items():
        p = ram.find(w)
        while p != -1:
            base = p - anc
            if base >= 0:
                n = min(len(f), len(ram)-base)
                same = sum(1 for a,b in zip(f[:n], ram[base:base+n]) if a==b) if n < 400000 else -1
                res.append((i, r, BASE[r]+base, fn, len(f), n, same))
            p = ram.find(w, p+1)
            break
import collections
by = collections.defaultdict(list)
for i,r,a,fn,ln,n,same in res:
    by[i].append((a,fn,ln,same))
for i in range(8):
    print(f'--- state {i}')
    for a,fn,ln,same in sorted(by[i]):
        print(f'  {a:08X}-{a+ln:08X} {fn:14s} len={ln:6X} match={same/ln*100 if same>=0 else -1:5.1f}%')
