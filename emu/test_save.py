"""Save hooks now run from the cartridge: X032's BUP wrapper calls -> thunks -> cart code."""
from sf3xenv import *
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1
c = sf3x_state(7)
x032 = open(file_path('X032.BIN'), 'rb').read()
c.write_bytes(0x06088000, x032)
seen = []
def bup_write(cpu): seen.append(('w', cpu.r[4], cpu.r[5], cpu.r[6])); cpu.r[0] = 0
def bup_read(cpu):
    seen.append(('r', cpu.r[4], cpu.r[5], cpu.r[6]))
    cpu.write_bytes(cpu.r[6], c.read_bytes(0x02400000 + 0x21000, 0x2000)); cpu.r[0] = 0
c.stubs[0x0608DF90] = bup_write; c.stubs[0x0608E00C] = bup_read
save = bytearray(0x5F18); save[8:12] = (0x0000F330).to_bytes(4, 'big')
for i in range(0x100, 0x400): save[i] = i & 0xFF
c.write_bytes(0x060A0000, bytes(save))
d = 0x060FF000; c.wl(d + 28, 0x5F18)
r = clone_char(c, 0, 91, b'Masked Mage')
c.call(c.rl(0x06088E54), 0, d, 0x060A0000, 0)
print(seen, hex(c.rl(d + 28)))
check(seen and seen[0][3] == 0x02421000 and c.rl(d + 28) < 0x5F18 and c.rl(0x02421000) == 0x5346335A,
      'save: written compressed from the cart (SF3Z), shorter than the raw save')
# read it back into another buffer
c.write_bytes(0x060A8000, bytes(0x5F18))
seen.clear(); c.call(c.rl(0x06088EB4), 0, 0x060FF100, 0x060A8000)
check(c.read_bytes(0x060A8000, 0x5F18) == bytes(save) and c.rl(0x060367F8) == 1, 'load: decompressed back, extension data staged')
# a builds 3-5 save (layout version 1, extension ids 61..90) is moved to 91..120 when read
P = 0x02401000; STAGE = 0x02409000
tri = lambda a, b: max(a, b) * (max(a, b) - 1) // 2 + min(a, b)
c.write_bytes(P, bytes(0x8000))
rec = bytes((i * 7 + 3) & 0xFF for i in range(0xB0))
c.write_bytes(P + (61 - 60) * 0xB0, rec)
c.wb(P + 0x3000 + (61 >> 1) - 30, 0x30)               # id 61: force 3 (high nibble, odd id)
c.wb(P + 0x3100 + tri(7, 61), 33); c.wb(P + 0x3100 + tri(61, 125), 0xF6)
c.wl(d + 28, 0x5F18); seen.clear(); c.call(c.rl(0x06088E54), 0, d, 0x060A0000, 0)
check(c.rl(0x02421004) == 0x00020000, 'save: layout version 2')
c.wl(0x02421004, 0x00010000)
c.write_bytes(0x060A8000, bytes(0x5F18))
seen.clear(); c.call(c.rl(0x06088EB4), 0, 0x060FF100, 0x060A8000)
st = lambda o, n=1: c.read_bytes(STAGE + o, n)
check(c.read_bytes(0x060A8000, 0x5F18) == bytes(save) and st((91 - 60) * 0xB0, 0xB0) == rec and st((61 - 60) * 0xB0, 0xB0) == bytes(0xB0)
      and st(0x3000 + (91 >> 1) - 30)[0] >> 4 == 3 and st(0x3000 + (61 >> 1) - 30)[0] >> 4 == 0
      and st(0x3100 + tri(7, 91))[0] == 33 and st(0x3100 + tri(91, 125))[0] == 0xF6
      and st(0x3100 + tri(7, 61))[0] == 0 and st(0x3100 + tri(61, 125))[0] == 0,
      'load of a version 1 save: record, force and friendship of 61 now at 91 (SH-2 code)')
c.wl(0x060367EC, 0)                                   # no cartridge data: original wrapper
seen.clear(); c.call(c.rl(0x06088E54), 0, d, 0x060A0000, 0)
check(seen and seen[0][3] == 0x060A0000, 'without the cartridge data the original wrapper gets the raw save')
print(f'{fails} failures')
