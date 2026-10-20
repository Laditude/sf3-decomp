import sys, struct, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import paths
sys.path.insert(0, paths.TOOLS)
from sh2emu import SH2, StopEmu, MAGIC_RET
S = '/home/claude/sf3/states/'          # the sandbox's RAM dumps, when present
SF3X = paths.SF3X + '/'
CART = 0x02400000

def dfr_edits(name, out=None):
    """(offset, old bytes, new bytes) of a build's .DFR for module `name` (default paths.OUT)"""
    p = os.path.join(out or paths.OUT, name + '.DFR')
    edits = []
    if os.path.exists(p):
        for line in open(p, encoding='utf-8'):
            f = line.split(';')[0].strip().split(',')
            if len(f) == 3 and f[1] and f[2]:
                edits.append((int(f[0], 16), bytes.fromhex(f[1]), bytes.fromhex(f[2])))
    return edits

def original_module(c, name, base):
    """module `name` at `base` as the original disc has it, as in the sandbox's dumps: when it is loaded
    there (its first 64 bytes, outside the build's edits, are the disc's), the build's edits are undone
    (an older SF3X build in a save state edits the same places); else the disc's file is loaded there"""
    orig = paths.disc_file(name)
    edits = dfr_edits(name)
    cover = set(o + k for o, old, _ in edits for k in range(len(old)))
    ram = c.read_bytes(base, 64)
    if all(ram[k] == orig[k] for k in range(64) if k not in cover):
        for o, old, _ in edits: c.write_bytes(base + o, old)
    else:
        c.write_bytes(base, orig)

def load_state(i):
    """state i: the sandbox's RAM dumps h<i>.bin / l<i>.bin if present, else the Beetle save state
    paths.LEGACY_STATES[i] made into what the dumps were: the resident modules X002 and X003 as on the
    original disc, SF3X's state words zero (no SF3X booted), an empty cartridge and debug mode off.
    The tests set up the characters and forces they need themselves (roster_fixture.py)."""
    if not os.path.exists(S + f'h{i}.bin'):
        from beetle import load
        c, _ = load(paths.LEGACY_STATES[i])
        c.r[15] = 0x060FFB00
        c.beetle = True
        for name, base in (('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800)):
            original_module(c, name, base)
        c.write_bytes(0x060367E0, bytes(0x20))          # XV words (X002 BSS gap, zero at boot)
        c.wb(0x06023A1E, 0)                             # debug mode off (the owner's b10 image had the debug patch:
                                                        # X005 then prints a warning and waits for a button)
        for a in (CART, CART + 0x200000):              # the dumps had a blank cartridge
            r = c._find(a)
            if r is not None: r.b[:] = bytes(r.size)
        return c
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
