"""X026 (HQ party screen) with SF3X build 4: open with no reserves, blank moves, extension faces.
Runs the screen's real set-up code and its cursor / A-button handlers in the HQ state (7)."""
import struct
from sf3xenv import *
import roster_fixture as R
MM = R.MASKED_MAGE                     # build 81: build 3-10's Masked Mage (91), defined by the test at a free id
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1

LOADED[7] = [('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800), ('X008.BIN', 0x06054500), ('X017.BIN', 0x06088000)]
GRID = 0x0607F1D0
def grid(c): return [[struct.unpack('>h', c.read_bytes(GRID + 14 * r + 2 * k, 2))[0] for k in range(7)] for r in range(3)]
def st(c): return c.rb(0x0607EDA0), c.rb(0x0607EDA1), c.rw(0x0607EDA2), c.rw(0x0607EDA4)
HOOK = lambda c, lit: c.rl(lit)          # call through the module's (patched) literal

def open_screen(c):
    c.write_bytes(0x06078000, open(file_path('X026.BIN'), 'rb').read())
    for a in (0x0607824C, 0x06078CAC, 0x06078D78, 0x060790A4, 0x06079160): c.call(a)

def setup(reserve=()):
    c = sf3x_state(7)
    gs = c.rl(0x0602A054)
    R.masked_mage(c)
    r = clone_char(c, 0, MM, b'Masked Mage'); c.wb(r + 0x78, 0)
    # the sandbox's HQ state: Julian's force 7, 31, 32, 40, 42, 44 and the Masked Mage, these in reserve
    R.set_force(c, 3, active=[i for i in (7, 31, 32, 40, 42, 44, MM) if i not in reserve], reserve=reserve)
    # use the base character's face for him here (build 10 gives him his own portrait's face, see
    # test_faces.py), to test the copy from another force's FACE32 file
    c.write_bytes(R.meta_at(c, MM) + 0x1C, bytes([0xFF] * 3))
    return c

def press(c, a): return c.call(HOOK(c, 0x060781F8), a)
def move(c, d): return c.call(0x06079290, d)

# 1. open with no reserves; Masked Mage listed with a face
c = setup(); LOADS.clear(); open_screen(c)
g = grid(c)
print('grid', g, 'loads', LOADS)
check([x for x in g[0][:4] + g[1][:4] + g[2][:4] if x >= 0] == [7, 31, 32, 40, 42, 44, MM], 'active cells: force 3 members + Masked Mage')
check(all(x == -1 for row in g for x in row[4:]), 'reserve cells empty')
ft = c.rl(0x0607832C)
row91 = struct.unpack('>4i', c.read_bytes(ft + MM * 16, 16))
print('face table at', hex(ft), 'row', MM, row91)
check(ft == 0x02450000 and row91[0] > 0 and (row91[0] + 0x06090000) & 0xFFF00000 == 0x22400000,
      f'face table moved to the cartridge; id {MM} has a face (copied from FACE32A, Synbios)')
src = (row91[0] + 0x06090000) & 0xFFFFFFFF
a = paths.disc_file('FACE32A.DAT'); cc = paths.disc_file('FACE32C.DAT')
o = struct.unpack('>i', a[0:4])[0]
def decode(c, blob):
    c.write_bytes(0x060A0000, blob); c.write_bytes(0x060B0000, bytes(0x400))
    c.call(0x06012FF8, 0x060A0000, 0x060B0000); return c.read_bytes(0x060B0000, 0x400)
orig = decode(c, a[o:o + 0x1000])
mine = c.read_bytes(src, 0x500)
got = decode(c, mine)
pa = struct.unpack('>256H', a[0x400:0x600]); pc = struct.unpack('>256H', cc[0x400:0x600])
def d(x, y): return sum((((x >> s) & 31) - ((y >> s) & 31)) ** 2 for s in (0, 5, 10))
mp = [0] + [min(range(1, 256), key=lambda k: (d(pa[i] & 0x7FFF, pc[k] & 0x7FFF), k)) for i in range(1, 256)]
check(got == bytes(mp[x] for x in orig), 'face image = Synbios tier-0 face from FACE32A, recoloured to FACE32C\'s palette')
check(c.read_bytes(0x06090000, 0x400) == paths.disc_file('FACE32C.DAT')[:0x400], 'force file (FACE32C) restored')
check(st(c) == (1, 0, 0, 0), 'cursor on the first active cell')

# 2. leaders (Julian, and 31 as in the original) can't be picked; member 32 -> reserve with no partner
press(c, 1); check(st(c)[1] == 0, 'A on Julian (leader): refused')
move(c, 1); press(c, 1); check(st(c)[1] == 0, 'A on 31 (protected in the original too): refused')
move(c, 1); check(st(c)[2:] == (2, 0), 'cursor on 32')
press(c, 1)
check(st(c)[:2] == (2, 1) and grid(c)[0][4] == 0x7FFF, 'A on 32 with no reserves: target mode, marker in the first reserve cell')
press(c, 1)
g = grid(c); print('after move', g, st(c))
check(c.call(0x0602A630, 32 * 4) == 0xB, '32 is in reserve (nibble 0xB)')
check(g[0][4] == 32 and [x for x in g[0][:4] + g[1][:4] + g[2][:4] if x >= 0] == [7, 31, 40, 42, 44, MM], 'grid: 32 in reserve, actives closed up')
check(st(c) == (2, 0, 4, 0), 'back to pick mode, cursor on 32 in the reserve')
check(0x7FFF not in sum(grid(c), []), 'no marker left')

# 3. reserve -> active without a partner (active has 6 < 12)
press(c, 1)
s = st(c); print('picking reserve 32 ->', s, grid(c))
check(s[:2] == (1, 1) and grid(c)[1][2] == 0x7FFF, 'A on 32 in reserve: marker on the first free active cell (index 6)')
for d in (3, 1, 1): move(c, d)                      # (0,0) -> (0,1) -> (2,1): the marker
print('cursor', st(c))
press(c, 1)
check(c.call(0x0602A630, 32 * 4) == 0x3, '32 active again')
check([x for x in grid(c)[0][:4] + grid(c)[1][:4] if x >= 0] == [7, 31, 40, 42, 44, MM, 32] and grid(c)[0][4] == -1, 'grid: 32 appended to the actives')

# 4. B cancels target mode and clears the marker
move(c, 0); press(c, 1); check(grid(c)[0][4] == 0x7FFF, 'marker shown'); press(c, 0)
check(st(c)[1] == 0 and 0x7FFF not in sum(grid(c), []), 'B: back to pick mode, marker cleared')

# 5. normal swap still works (the Masked Mage to reserve first, then swap him <-> 40)
c = setup(reserve=[MM]); open_screen(c)
print('with', MM, 'in reserve', grid(c))
check(grid(c)[0][4] == MM, 'Masked Mage shown in the reserve')
move(c, 1); move(c, 1); move(c, 1); press(c, 1); press(c, 1)   # pick 40 (cell 3), target = first reserve = MM
check(c.call(0x0602A630, MM * 4) == 3 and c.call(0x0602A630, 40 * 4) == 0xB, f'swap 40 <-> {MM} (original code)')
check(0x7FFF not in sum(grid(c), []), 'marker cleared after a swap')

# 6. no cartridge data: original behaviour (literal -> original function)
c = setup(); c.wl(0x060367EC, 0); open_screen(c)
check(c.rl(0x0607832C) == 0x0607EDC0, 'no cartridge data: face table stays in X026')
print(f'{fails} failures')
