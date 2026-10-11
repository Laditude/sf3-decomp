import re,sys,json,struct
B=json.load(open('/home/claude/sf3/roster/bases.json'))
def load(fn,base): return (base,open('/home/claude/sf3/discs/s3/'+fn,'rb').read())
def subst(path, fn):
    mods=[load(fn,B[fn])]+[load(f,B[f]) for f in ('1ST.BIN','X002.BIN') if f!=fn]
    def rd(a,n):
        for b,d in mods:
            if b<=a<b+len(d)-n+1: return int.from_bytes(d[a-b:a-b+n],'big')
        return None
    s=open(path).read()
    def r(m):
        kind,a=m.group(1),int(m.group(2),16); v=rd(a,4 if kind=='DWORD' else 2)
        if v is None: return m.group(0)
        return f'0x{v:08x}' if kind=='DWORD' else f'0x{v:04x}'
    s=re.sub(r'\b(DWORD|WORD)_([0-9a-f]{8})\b',r,s)
    open(path.replace('.c','.v.c'),'w').write(s)
subst(sys.argv[1],sys.argv[2])
