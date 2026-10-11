"""Game frames per vblank: count the main frame routine's calls to the vblank wait (1ST literal 0x06011484)."""
import time, struct, sys
from medrun import *
from medstate import load, swap16
FC = open('/home/claude/sf3/emu/med/fcount/fc.bin', 'rb').read()
def fps(raw, secs=8, tag='f', actions=None):
    raw = poke(raw, {0x02790F00: FC, 0x02791000: b'\0' * 4, 0x06011484: struct.pack('>I', 0x02790F00)})
    put_state(raw); time.sleep(1)
    if actions: actions()
    a = save(f'/tmp/claude-0/samp/{tag}a.gz'); time.sleep(secs); b = save(f'/tmp/claude-0/samp/{tag}b.gz')
    def get(s):
        hi = swap16(s.s['CART_EXTRAM']['HI'])
        return struct.unpack('>I', hi[0x191000:0x191004])[0], s.h[0xFFC22] << 8 | s.h[0xFFC23]
    (fa, va), (fb, vb) = get(a), get(b)
    return round((fb - fa) / ((vb - va) % 65536), 3), (fb - fa), (vb - va) % 65536
if __name__ == '__main__':
    U = '/root/.claude/uploads/44555794-dd55-5421-bd23-1280366313c5/'
    for f in sys.argv[1:]:
        print(f[:12], fps(raw_state(U + f)))
