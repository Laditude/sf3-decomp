"""Emulator environment with the SF3X build applied (build out/ folder: DFR edits + X001 block + data file)."""
import os, struct
from harness import *
OUT = '/home/claude/sf3/patches/sf3x/out'
DISC = '/home/claude/sf3/discs/s3'
FILES = {0x1C4: 'X001.BIN', 0x1C5: 'X002.BIN', 0x1C6: 'X003.BIN', 0x1CE: 'X012.BIN', 0x1D7: 'X022.BIN',
         0x1DD: 'X031.BIN', 0x1DF: 'X033.BIN', 0x12: 'BIBLIOGR.TXT', 0x1D3: 'X017.BIN', 0x1CB: 'X008.BIN',
         0x1DB: 'X026.BIN', 0xC9: 'FACE32A.DAT', 0xCA: 'FACE32B.DAT', 0xCB: 'FACE32C.DAT'}
LOADS = []
def file_path(name):
    p = os.path.join(OUT, name)
    return p if os.path.exists(p) else os.path.join(DISC, name)
FILES.update({0xC3: 'ENEMY.CHP', 0xC4: 'ENEMYS.CHP', 0xC5: 'ENEMYS2.CHP', 0x1CD: 'X011.BIN', 0xD2: 'FACE64M.DAT', 0x1CA: 'X007.BIN'})
_cache = {}
def file_data(idx):
    name = FILES.get(idx)
    if name is None: return None
    if name not in _cache: _cache[name] = open(file_path(name), 'rb').read()
    return _cache[name]
def fake_load_part(cpu):
    """0x06012510 / 0x060124DC (file, dst, byte offset, byte size)"""
    idx, dst, off, size = cpu.r[4], cpu.r[5], cpu.r[6], cpu.r[7]
    d = file_data(idx)
    LOADS.append((hex(idx), FILES.get(idx), hex(dst), hex(off), hex(size)))
    if d is not None: cpu.write_bytes(dst, d[off:off + size])
    cpu.r[0] = 0
def fake_load(cpu):
    idx, dst = cpu.r[4], cpu.r[5]
    name = FILES.get(idx)
    LOADS.append((hex(idx), name, hex(dst)))
    if name is not None:
        cpu.write_bytes(dst, open(file_path(name), 'rb').read())
    cpu.r[0] = 0

def dfr_edits(name):
    p = os.path.join(OUT, name + '.DFR')
    out = []
    if not os.path.exists(p): return out
    for line in open(p):
        f = line.split(';')[0].strip().split(',')
        if len(f) == 3 and f[1] and f[2]:
            out.append((int(f[0], 16), bytes.fromhex(f[1]), bytes.fromhex(f[2])))
    return out

def apply_dfr(c, name, base, check=True):
    for off, old, new in dfr_edits(name):
        cur = c.read_bytes(base + off, len(old))
        if check and cur != old:
            raise SystemExit(f'{name} @{off:X}: RAM has {cur.hex()} expected {old.hex()}')
        c.write_bytes(base + off, new)

def sym(name):
    for line in open('/home/claude/sf3/patches/sf3x/bin/symbols.txt'):
        a, _, n = line.split()
        if n.lstrip('_') == name: return int(a, 16)
    raise KeyError(name)

def boot_sf3x(c):
    """Run the real sf3x_boot: needs X033 resident at 0x06078000 (as at power-on) and the cart id."""
    keep = [(a, c.read_bytes(a, n)) for a, n in ((0x06078000, 0x5C90), (0x060A0000, 0x10000), (0x06036000, 0x800))]
    c.write_bytes(0x06078000, open(file_path('X033.BIN'), 'rb').read())
    c.sparse[0x04FFFFFF] = 0x5C
    saved_index = c.stubs.pop(0x0602C0B4, None)
    c.stubs[0x0602C0B4] = ret(0)        # item index rebuild: not needed here
    c.call(sym('sf3x_boot'))
    st = c.rl(0x060367FC)
    words = [c.rl(0x060367E0 + 4 * i) for i in range(8)]
    for a, b in keep: c.write_bytes(a, b)
    for i, w in enumerate(words): c.wl(0x060367E0 + 4 * i, w)
    del c.stubs[0x0602C0B4]
    if st & 0xFFFFFF00 != 0x53330100: raise SystemExit(f'boot failed: status {st:08X}')
    return st

LOADED = {  # state -> [(file, base)]
    0: [('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800), ('X1BTL302.BIN', 0x0605E000)],
    3: [('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800), ('X008.BIN', 0x06054500), ('X017.BIN', 0x06088000)],
}
def sf3x_state(i):
    c = load_state(i)
    c.stubs.update(COMMON_STUBS)
    c.stubs[0x060124F4] = fake_load; c.stubs[0x060124BC] = fake_load
    c.stubs[0x06012510] = fake_load_part; c.stubs[0x060124DC] = fake_load_part
    for name, base in LOADED.get(i, []):
        apply_dfr(c, name, base)
    blk = open(file_path('X001.BIN'), 'rb').read()
    c.write_bytes(0x060F6000 + 0x6E8, blk[0x6E8:])      # SF3X block (state has the original X001)
    for off, old, new in dfr_edits('X001.BIN'): c.write_bytes(0x060F6000 + off, new)
    boot_sf3x(c)
    return c
