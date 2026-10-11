import sys
s=open('SFORCE33_01.bin','rb').read()
H=bytearray(open(sys.argv[1],'rb').read())
if len(sys.argv)>2:
    a,b=[int(x,16)-0x06000000 for x in sys.argv[2].split('-')]; H[a:b]=b'\xEE'*(b-a)
H=bytes(H)
def match_len(o,d):
    n=0
    while o+n<len(s) and 0<=d+o+n<len(H) and s[o+n]==H[d+o+n]: n+=1
    return n
runs=[]; off=0; delta=None
while off<len(s):
    if delta is not None:
        n=match_len(off,delta)
        if n>=1: runs[-1][1]=off+n; off+=n; continue
    w=s[off:off+8]; best=None
    if len(set(w))>=3:
        p=H.find(w); c=0
        while p!=-1 and c<200:
            n=match_len(off,p-off)
            if best is None or n>best[1]: best=(p-off,n)
            p=H.find(w,p+1); c+=1
    if best and best[1]>=8: delta=best[0]; runs.append([off,off+best[1],delta]); off+=best[1]
    else: delta=None; off+=1
merged=[]
for a,b,d in runs:
    if merged and merged[-1][2]==d and a-merged[-1][1]<=64: merged[-1][1]=b
    else: merged.append([a,b,d])
for a,b,d in merged:
    if b-a>=8: print(f'save {a:04X}-{b:04X} ({b-a:5X}) -> RAM {0x06000000+d+a:08X}  delta {d:+X}')
