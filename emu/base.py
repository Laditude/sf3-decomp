import sys, os
sys.path.insert(0, '/home/claude/sf3/tools')
from sh2emu import SH2, StopEmu, MAGIC_RET
S='/home/claude/sf3/states/'
def load_state(i, cart=False):
    c = SH2()
    c.map(0x06000000, 0x100000, open(S+f'h{i}.bin','rb').read())
    c.map(0x00200000, 0x100000, open(S+f'l{i}.bin','rb').read())
    if cart: c.map(0x02400000, 0x400000)
    c.r[15] = 0x060FFB00
    return c
