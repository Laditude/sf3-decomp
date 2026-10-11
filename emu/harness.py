import sys, struct
sys.path.insert(0, '/home/claude/sf3/tools')
from sh2emu import SH2, StopEmu, MAGIC_RET
S = '/home/claude/sf3/states/'
SF3X = '/home/claude/sf3/patches/sf3x/'
CART = 0x02400000

def load_state(i):
    c = SH2()
    c.map(0x06000000, 0x100000, open(S + f'h{i}.bin', 'rb').read())
    c.map(0x00200000, 0x100000, open(S + f'l{i}.bin', 'rb').read())
    c.map(CART, 0x400000)
    c.map(0x25C00000, 0x80000)   # VDP1 VRAM
    c.map(0x25E00000, 0x80000)   # VDP2 VRAM
    c.map(0x25F00000, 0x1000)    # VDP2 CRAM
    c.r[15] = 0x060FFB00
    return c

def ret(v=0):
    def f(cpu): cpu.r[0] = v & 0xFFFFFFFF
    return f

def install_getchar(c):
    gc = open(SF3X + 'bin/getchar.bin', 'rb').read()
    c.write_bytes(0x0602A3F8, gc)
    c.wl(0x060367F0, CART + 0x1000)     # XV_EXT_CHARS
    c.wl(0x060367F4, CART)              # XV_CART

def rec(c, i): return c.rl(0x0602A054) and c.call(0x0602A3F8, i)

def clone_char(c, src, dst, name=b'MaskedMage'):
    a = c.call(0x0602A3F8, src); b = c.call(0x0602A3F8, dst)
    c.write_bytes(b, c.read_bytes(a, 0xB0))
    c.write_bytes(b, name.ljust(15, b'\0')[:15])
    return b

# functions that wait on hardware / time / CD: return immediately
COMMON_STUBS = {
    0x060111C0: ret(0),   # wait N frames
    0x060120D8: ret(0),   # wait for pending loads?
    0x060124F4: ret(0), 0x060124BC: ret(0), 0x060124DC: ret(0), 0x06012238: ret(0), 0x06012510: ret(0),
    0x060128E8: ret(0),   # sound
}
