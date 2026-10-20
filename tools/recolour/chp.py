import struct, colorsys, os, sys
# the Scenario 3 disc's Track 1 (env SF3_DISC; default next to the repository, as emu/paths.py)
_HERE = os.path.dirname(os.path.abspath(__file__))
DISC = os.environ.get('SF3_DISC', os.path.normpath(os.path.join(_HERE, '..', '..', '..', 'GS-9203_V1.001.bin')))
def disc_file(name):
    sys.path.insert(0, os.path.join(_HERE, '..', 'disc'))
    from iso import Iso
    iso = Iso(DISC); e = next(e for e in iso.walk() if e['name'] == name)
    return iso.read(e['lba'], e['size'])
X007=disc_file('X007.BIN'); B7=0x06054500
ENEMYS=disc_file('ENEMYS.CHP')
def rd16(d,o): return struct.unpack('>H',d[o:o+2])[0]
def rd32(d,o): return struct.unpack('>I',d[o:o+4])[0]
def sprite_set(idx):
    sec=rd16(X007,0x0605CFE0-B7+idx*4); sz=rd16(X007,0x0605CFE2-B7+idx*4)*16
    return bytearray(ENEMYS[sec*0x800:sec*0x800+sz])
def entries(s):
    o=0; out=[]
    while o+0x18<=len(s) and rd16(s,o)!=0xFFFF:
        out.append(dict(id=rd16(s,o),w=rd16(s,o+2),h=rd16(s,o+4),dirs=s[o+6],ft=rd32(s,o+0x10))); o+=0x18
    return out
def frames(s,e):
    o=e['ft']; fr=[]
    while o+4<=len(s):
        t=rd32(s,o)
        if t==0: break
        fr.append(t); o+=4
    return fr
def decode(s,off):
    feedpos_next=rd32(s,off); pos=off+4; end=off+feedpos_next
    feed=0x8000; nxt=[feedpos_next]
    buf=[0]*0x80; buf[0x7D]=0; buf[0x7E]=0x8000; buf[0x7F]=0x7FFF; bp=0; out=[]
    st={'feed':0x8000}
    def bit():
        if st['feed']==0x8000:
            fp=nxt[0]; nxt[0]+=1; st['feed']=(s[off+fp]<<8)|0x80
        b=(st['feed']&0x8000)!=0; st['feed']=(st['feed']<<1)&0xFFFF; return b
    while pos<end:
        b=s[pos]; pos+=1
        if not b&0x80: v=buf[b]
        else:
            v=(b<<8)|s[pos]; pos+=1; buf[bp]=v; bp=(bp+1)%0x7D
        n=1
        while bit(): n+=1
        c=1
        for _ in range(n-1): c=(c<<1)|bit()
        out+= [v]*c
    return out
def recolor_stream(s,off,f):
    """transform every literal colour in place; the count bitstream is untouched"""
    pos=off+4; end=off+rd32(s,off); n=0
    while pos<end:
        b=s[pos]
        if b&0x80:
            v=(b<<8)|s[pos+1]; nv=f(v)|0x8000; s[pos]=nv>>8; s[pos+1]=nv&0xFF; pos+=2; n+=1
        else: pos+=1
    return n
def hue(deg, sat=1.0, val=1.0):
    def f(v):
        if v in (0x0000,0x8000,0x7FFF): return v
        r=(v&31)/31; g=((v>>5)&31)/31; b=((v>>10)&31)/31
        h,s_,vv=colorsys.rgb_to_hsv(r,g,b)
        if s_<0.12: return v            # keep greys (metal, cloth highlights)
        r,g,b=colorsys.hsv_to_rgb((h+deg/360)%1, min(1,s_*sat), min(1,vv*val))
        return 0x8000|round(b*31)<<10|round(g*31)<<5|round(r*31)
    return f
