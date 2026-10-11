import re,os,json,collections
B=json.load(open('bases.json'))
rx_imm=re.compile(r'^\s*([0-9a-f]+):\s+([0-9a-f]{2}) ([0-9a-f]{2})\s+(.*)$')
out=[]
for fn in sorted(B):
    p='dis/'+fn+'.dis'
    if not os.path.exists(p): continue
    lines=[rx_imm.match(l) for l in open(p)]
    lines=[m for m in lines if m]
    # function boundaries: rts
    funcs=[]; start=None
    ins=[(int(m.group(1),16), m.group(4)) for m in lines]
    # crude: split at rts+1 instruction
    cur=[]; 
    for i,(a,t) in enumerate(ins):
        cur.append((a,t))
        if t.startswith('rts'):
            if i+1<len(ins): cur.append(ins[i+1])
            funcs.append(cur); cur=[]
    for f in funcs:
        txt=[t for a,t in f]
        calls=sum(1 for t in txt if '! 602a084' in t)
        sites=[(a,t) for a,t in f if re.search(r'(mov\s+#(59|60),r\d+|cmp/eq\s+#(59|60),r0)',t) or re.search(r'mov\.w\s+\S+\s+! (3b|3c)$',t)]
        if calls and sites:
            out.append((fn,hex(f[0][0]),calls,[(hex(a),t) for a,t in sites]))
for o in out: print(o)
print(len(out),'functions call getCharacter and use 59/60')
