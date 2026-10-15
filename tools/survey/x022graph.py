import re,struct,sys
sys.path.insert(0,'.')
from scene import disasm, X022_EXPORTS, DISC
B=0x06070000
ins=disasm(DISC+'X022.BIN',B)
at={a:k for k,(a,*_) in enumerate(ins)}
# functions: export targets + call targets
funcs=set(X022_EXPORTS.values())
for a,op,r,l in ins:
    if op=='bsr': funcs.add(int(r,16))
    if l and B<=l<B+0x73C0 and l in at:
        k=at[l]
        if ins[k][1] in('sts.l','mov.l') and '@-r15' in ins[k][2]: funcs.add(l)
funcs=sorted(f for f in funcs if f in at)
end=B+0x73C0
calls={}
for i,f in enumerate(funcs):
    stop=funcs[i+1] if i+1<len(funcs) else end
    k=at[f]; regs={}; out=set()
    while k<len(ins) and ins[k][0]<stop:
        a,op,r,l=ins[k]
        if op=='mov.l' and l is not None and re.match(r'0x[0-9a-f]+,(r\d+)$',r): regs[r.split(',')[1]]=l
        if op=='jsr': t=regs.get(r[1:]); out.add(t)
        if op=='bsr': out.add(int(r,16))
        if op=='jmp': out.add(regs.get(r[1:]))
        k+=1
    calls[f]=out
SPECIAL={0x0605450C:'lookup',0x0605453C:'addr_of',0x06054518:'place',0x06054524:'cutscene_place',0x06054530:'alloc',
         # build 66: X002 slot 67 (actor -> face, stub and target) looks actors 61+ up; X022's portrait
         # functions call it, so a battle cutscene's NPC speaker needs their frames too
         0x0602A324:'lookup',0x0602B918:'lookup'}
memo={}
def uses(f,seen=()):
    if f in memo: return memo[f]
    if f in seen: return set()
    r=set()
    for t in calls.get(f,()):
        if t in SPECIAL: r.add(SPECIAL[t])
        elif t in calls: r|=uses(t,seen+(f,))
    memo[f]=r; return r
if __name__=='__main__':
    n=0
    for e,t in sorted(X022_EXPORTS.items()):
        u=uses(t)
        if u: n+=1; print(hex(e),hex(t),sorted(u))
    print(n,'of',len(X022_EXPORTS))
