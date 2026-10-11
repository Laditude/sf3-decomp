"""HQ (state 2) -> stairs -> Battle 2, in Mednafen."""
import sys, subprocess
from walk import *
def to_battle2(raw, tag):
    put_state(raw); time.sleep(0.8)
    press('KP_5', hold=0.15, after=1.0)
    hold('a', 0.5); hold('s', 3.0, after=2.0)
    hold('d', 2.0); hold('w', 2.0, after=1.0)
    fs = []
    for i in range(16):
        for j in range(6): press('KP_3', after=0.5)
        f = f'/tmp/claude-0/{tag}{i:02d}.png'; shot(f); fs.append(f)
    subprocess.run(['convert'] + fs + ['-resize', '40%', '+append', f'/tmp/claude-0/{tag}.png'])
    return save(f'/tmp/claude-0/samp/{tag}.gz')
if __name__ == '__main__':
    raw = open(sys.argv[1], 'rb').read()
    s = to_battle2(raw, sys.argv[2])
    r, pc, ctrl, sysr = s.cpu()
    print('pc', hex(pc), 'pr', hex(sysr[2]), 'err', s.h[0x21550], 'scene word', hex(s.rl(0x0605E008)))
    print('queue busy', [(k, hex(s.rl(0x06024400 + 32 * k)), hex(s.rl(0x06024400 + 32 * k + 8))) for k in range(16) if s.rl(0x06024400 + 32 * k + 24)])
    print('DIAG', [s.rl(0x02463100 + 4 * k) if False else None for k in range(0)])
