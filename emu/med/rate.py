import sys, time, struct
from medrun import *
U = '/root/.claude/uploads/44555794-dd55-5421-bd23-1280366313c5/'
def rd16(s, a): o = a - 0x06000000; return struct.unpack('>H', s.h[o:o + 2])[0]
def rates(raw, secs=8, tag='x'):
    put_state(raw); time.sleep(1)
    a = save(f'/tmp/claude-0/samp/{tag}a.gz'); time.sleep(secs); b = save(f'/tmp/claude-0/samp/{tag}b.gz')
    vb = (rd16(b, 0x060FFC22) - rd16(a, 0x060FFC22)) % 65536
    out = {'vblanks': vb}
    for c in (0x0601583C, 0x06021530, 0x0603B372):
        out[hex(c)] = round(((rd16(b, c) - rd16(a, c)) % 65536) / vb, 3)
    return out
if __name__ == '__main__':
    raw = raw_state(U + '104c1785-GS-9203_V1.001.state2')
    print('as is      ', rates(raw, tag='n'))
    print('meta off   ', rates(poke(raw, {0x060367EC: b'\0\0\0\0'}), tag='m'))
