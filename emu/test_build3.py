"""Regression tests for SF3X build 3 (roster) on real SH-2 code, using the original-disc RAM states."""
import struct
from sf3xenv import *
from test_x002 import SEC, ADDR  # noqa (sections of the in-place code; also runs equivalence checks)
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1

# 1. stats-row search: original vs SF3X for every (char, class) in X033's table, both modules
for mod, base, fn, tab in (('X033.BIN', 0x06078000, 0x06078594, 0x06079030), ('X031.BIN', 0x0604C800, 0x0604CD58, 0x0604D7F4)):
    a = sf3x_state(6); b = sf3x_state(6)
    a.write_bytes(base, open(os.path.join(DISC, mod), 'rb').read())
    b.write_bytes(base, open(file_path(mod), 'rb').read())
    bad = 0
    for ch in list(range(0, 60)) + [0x80, 0xFF]:
        for cls in list(range(0, 0x70)) + [0xFF]:
            if a.call(fn, ch, cls) != b.call(fn, ch, cls): bad += 1
    check(bad == 0, f'{mod} stats search identical to original for ids 0..59 ({bad} differences)')
    # extension id 91 (base Synbios): exact class rows and tier fallback
    r00 = a.call(fn, 0, 0x00); r20 = a.call(fn, 0, 0x20); r48 = a.call(fn, 0, 0x48)
    check(b.call(fn, 91, 0x00) == r00 and b.call(fn, 91, 0x20) == r20 and b.call(fn, 91, 0x48) == r48,
          f'{mod}: id 91 uses Synbios rows for classes 0x00/0x20/0x48')
    check(b.call(fn, 91, 0x05) == r00 and b.call(fn, 91, 0x25) == r20, f'{mod}: id 91 falls back to the same-tier row')
    check(b.call(fn, 86, 0x00) == 0, f'{mod}: undefined id 86 has no row')

# 2. face select
c = sf3x_state(3)
for i in range(60): 
    if c.call(0x0608D640, i) != i: check(False, f'face select {i}'); break
else: check(True, 'face select returns the id for 0..59')
check(c.call(0x0608D640, 91) == 0xA9, 'face select 91 -> 0xA9 (masked monk NPC face, same as the enemy)')

# 3. recruit in battle 2
c = sf3x_state(0)
msgs = []
c.stubs[0x060368a8] = lambda cpu: (msgs.append(cpu.r[4]), cpu.r.__setitem__(0, 0))
for a in (0x0601276c, 0x060369d4, 0x0607000c, 0x06070018): c.stubs[a] = ret(0)
boss = c.call(0x0602A084, 128)
c.call(0x0605E06C, 0)
check(c.rb(c.call(0x0602A084, 91)) == 0, 'no recruit while the boss is alive')
c.ww(boss + 0x82, 0)
jul = c.call(0x0602A084, 7); c.ww(jul + 0x2C, 0x0076)
c.call(0x0605E06C, 0)
check(c.rb(c.call(0x0602A084, 91)) == 0, 'no recruit without the Battle Blade')
c.ww(jul + 0x2C, 0x000C)
LOADS.clear()
c.call(0x0605E06C, 0)
r = c.read_bytes(c.call(0x0602A084, 91), 0xB0)
check(r[:11] == b'Masked Mage' and r[0x78] == 0 and r[0x13] == 16, 'recruit: record created (name, class 0x00, level 16)')
check(struct.unpack('>h', r[0x82:0x84])[0] == struct.unpack('>h', r[0x10:0x12])[0] > 0, 'recruit: full HP')
check(c.call(0x0602A630, 91 * 4) == 0x3, 'recruit: joined force 3, active (6 members before him)')
check(msgs == [] and not any(l[0] in ('0x1d7', '0x1ce') for l in LOADS),
      'recruit: joins without swapping X022 in over X012 (build 7: no "joined" message)')
n = c.call(0x0602A9AC, 0, 0x060FF000); check([c.rw(0x060FF000 + 2*k) for k in range(n)][-1] == 91, 'recruit: listed in force members (mode 0)')
check(91 in [c.rw(0x060FF000 + 2*k) for k in range(c.call(0x0602A9AC, 1, 0x060FF000))], 'recruit: in the active party list (mode 1)')
msgs.clear(); c.call(0x0605E06C, 0); check(msgs == [], 'recruit happens only once')
# without the cartridge data the victory handler is the original one (fallback written by the build)
c = sf3x_state(0)
for a in (0x0601276c, 0x060369d4, 0x0607000c, 0x06070018, 0x060368a8): c.stubs[a] = ret(0)
c.wl(0x060367EC, 0); c.ww(c.call(0x0602A084, 128) + 0x82, 0); c.ww(c.call(0x0602A084, 7) + 0x2C, 0x000C)
pcs = []; c.trace = pcs
c.call(0x0605E06C, 0); c.trace = None
check(0x0605E290 in pcs and not any(0x02400000 <= x < 0x02500000 for x in pcs), 'no cartridge data: the original victory handler runs, no cartridge code')
print(f'{fails} failures')
