"""A user state with the current build's code put in place of build 8's (RAM overlays, X001 code,
cartridge data file)."""
import struct, os
from medrun import raw_state, poke
from medstate import load, swap16
from disc import Disc
B8 = '/tmp/claude-0/out_build8_backup/'; NEW = '/home/claude/sf3/patches/sf3x/out/'
BASES = {'X007.BIN': 0x06054500, 'X008.BIN': 0x06054500, 'X012.BIN': 0x06070000, 'X013.BIN': 0x06080000,
         'X014.BIN': 0x06088000, 'X017.BIN': 0x06088000, 'X024.BIN': 0x0028C000, 'X026.BIN': 0x06078000,
         'X032.BIN': 0x06088000, 'X044.BIN': 0x06078000, 'X1BTL302.BIN': 0x0605E000, 'X002.BIN': 0x0602A000}
def upgrade(src, verbose=True):
    raw = raw_state(src); st = load(src)
    h = swap16(st['MAIN']['WorkRAMH']); l = swap16(st['MAIN']['WorkRAML']); lo = swap16(st['CART_EXTRAM']['LO'])
    mem = lambda a, n: (h[a - 0x06000000:a - 0x06000000 + n] if a >= 0x06000000 else l[a - 0x00200000:a - 0x00200000 + n])
    w = {}
    for n, base in BASES.items():
        a = open(B8 + n, 'rb').read(); b = open(NEW + n, 'rb').read()
        if a == b: continue
        ram = mem(base, len(a)); same = sum(1 for i in range(0, len(a), 4) if ram[i:i + 4] == a[i:i + 4]) / (len(a) / 4)
        if same < 0.9: continue
        k = 0
        for i in range(len(a)):
            if a[i] != b[i] and ram[i] == a[i]: w[base + i] = bytes([b[i]]); k += 1
        if verbose: print(f'  {n} in RAM ({same:.0%} match): {k} bytes updated')
    x = open(NEW + 'X001.BIN', 'rb').read()
    w[0x060F9300] = x[0x3300:]
    df = bytearray(open(NEW + 'BIBLIOGR.TXT', 'rb').read()); df[0x20:0x28] = lo[0x31020:0x31028]
    meta = struct.unpack('>I', df[0x0C:0x10])[0]
    w[0x02431000] = bytes(df); w[0x060367EC] = struct.pack('>I', 0x02431000 + meta)
    return poke(raw, w)
