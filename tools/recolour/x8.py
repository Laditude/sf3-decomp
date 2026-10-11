"""X8PC (combat model) file reader: header of 16-byte entries (offset, size, alloc, 0), each chunk
SF3 word-LZSS compressed."""
import struct
def lzss(d, off, maxw=0x200000):
    w=struct.unpack(f'>{(len(d)-off)//2}H', d[off:off+((len(d)-off)//2)*2])
    out=[]; pos=0; end=False
    while pos<len(w) and not end:
        ctl=w[pos]; pos+=1
        for i in range(16):
            if pos>=len(w): break
            v=w[pos]; pos+=1
            if ctl & (1<<(15-i)):
                if v==0: end=True; break
                n=(v&0x1F)+2; o=v>>5; wp=len(out)-o
                for _ in range(n): out.append(out[wp] if 0<=wp<len(out) else 0); wp+=1
            else: out.append(v)
            if len(out)>maxw: end=True; break
    return out, pos*2
def chunks(d):
    out=[]
    for i in range(0,0x800,16):
        off,size,alloc,z=struct.unpack('>IIII',d[i:i+16])
        if off in (0,0xFFFFFFFF) or off>=len(d): break
        out.append(dict(i=i//16,off=off,size=size,alloc=alloc,z=z))
    return out
def textures(d):
    """texture directory (chunk 0, raw) + texture data (chunk 1, LZSS): VDP1 RGB555 textures.
    directory: +0 header size (0x14), +4 count, +8 total bytes; entries of 8 bytes from 0x14:
    width, height, offset in 8-byte units (VDP1 CMDSRCA), VDP1 CMDSIZE ((w/8)<<8 | h)"""
    c=chunks(d); o0=c[0]['off']
    hs,cnt,total=struct.unpack('>III',d[o0:o0+12])
    ents=[struct.unpack('>HHHH',d[o0+hs+8*k:o0+hs+8*k+8]) for k in range(cnt)]
    w,_=lzss(d,c[1]['off'])
    return ents,w,total
