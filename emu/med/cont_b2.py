import sys, subprocess
from walk import *
raw = open(sys.argv[1], 'rb').read(); tag = sys.argv[2]
put_state(raw); time.sleep(0.5)
fs = []
for i in range(14):
    for j in range(5): press('KP_3', after=0.5)
    f = f'/tmp/claude-0/{tag}{i:02d}.png'; shot(f); fs.append(f)
subprocess.run(['convert'] + fs + ['-resize', '40%', '+append', f'/tmp/claude-0/{tag}.png'])
s = save(f'/tmp/claude-0/samp/{tag}.gz')
r, pc, ctrl, sysr = s.cpu()
from medstate import swap16
import struct
lo = swap16(s.s['CART_EXTRAM']['LO'])
print('pc', hex(pc), 'pr', hex(sysr[2]), 'err', s.h[0x21550])
print('queue busy', [(k, hex(s.rl(0x06024400 + 32 * k)), hex(s.rl(0x06024400 + 32 * k + 8))) for k in range(16) if s.rl(0x06024400 + 32 * k + 24)])
print('DIAG loaded/retried/skipped/nomem', [struct.unpack('>I', lo[0x63100 + 4 * k:0x63104 + 4 * k])[0] for k in range(4)])
