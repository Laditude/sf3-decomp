"""Regression tests for SF3X build 3 (roster) on real SH-2 code (harness: the sandbox states on Beetle saves;
build 81: the test character and the battle-2 recruit from roster_fixture)."""
import struct
from sf3xenv import *
from test_x002 import SEC, ADDR  # noqa (sections of the in-place code; also runs equivalence checks)
import roster_fixture as R
MM = R.MASKED_MAGE         # build 81: build 3-10's Masked Mage (91, base Synbios), defined by the test at a free id
JOIN = R.ext(lambda e: e.get('join', {}).get('battle') == 'X1BTL302.BIN')   # who joins after battle 2 (Piper)
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1

# 1. stats-row search: original vs SF3X for every (char, class) in X033's table, both modules
for mod, base, fn, tab in (('X033.BIN', 0x06078000, 0x06078594, 0x06079030), ('X031.BIN', 0x0604C800, 0x0604CD58, 0x0604D7F4)):
    a = sf3x_state(6); b = sf3x_state(6); R.masked_mage(b)
    a.write_bytes(base, paths.disc_file(mod))
    b.write_bytes(base, open(file_path(mod), 'rb').read())
    bad = 0
    for ch in list(range(0, 60)) + [0x80, 0xFF]:
        for cls in list(range(0, 0x70)) + [0xFF]:
            if a.call(fn, ch, cls) != b.call(fn, ch, cls): bad += 1
    check(bad == 0, f'{mod} stats search identical to original for ids 0..59 ({bad} differences)')
    # an extension character on Synbios's rows: exact class rows and tier fallback
    r00 = a.call(fn, 0, 0x00); r20 = a.call(fn, 0, 0x20); r48 = a.call(fn, 0, 0x48)
    check(b.call(fn, MM, 0x00) == r00 and b.call(fn, MM, 0x20) == r20 and b.call(fn, MM, 0x48) == r48,
          f'{mod}: id {MM} (base Synbios) uses Synbios rows for classes 0x00/0x20/0x48')
    check(b.call(fn, MM, 0x05) == r00 and b.call(fn, MM, 0x25) == r20, f'{mod}: id {MM} falls back to the same-tier row')
    check(b.call(fn, R.UNDEFINED, 0x00) == 0, f'{mod}: undefined id {R.UNDEFINED} has no row')

# 2. face select
c = sf3x_state(3); R.masked_mage(c)
for i in range(60): 
    if c.call(0x0608D640, i) != i: check(False, f'face select {i}'); break
else: check(True, 'face select returns the id for 0..59')
check(c.call(0x0608D640, MM) == 0xA9, f'face select {MM} -> 0xA9 (masked monk NPC face, same as the enemy)')

# 3. recruit in battle 2
c = sf3x_state(0)
msgs = []
c.stubs[0x060368a8] = lambda cpu: (msgs.append(cpu.r[4]), cpu.r.__setitem__(0, 0))
for a in (0x0601276c, 0x060369d4, 0x0607000c, 0x06070018): c.stubs[a] = ret(0)
boss = c.call(0x0602A084, 128)
J = JOIN['id']
c.call(0x0605E06C, 0)
check(c.rb(c.call(0x0602A084, J)) == 0, 'no recruit while the boss is alive')
c.ww(boss + 0x82, 0)
jul = c.call(0x0602A084, 7); c.ww(jul + 0x2C, 0x0076)
c.call(0x0605E06C, 0)
check(c.rb(c.call(0x0602A084, J)) == 0, 'no recruit without the Battle Blade')
c.ww(jul + 0x2C, 0x000C)
LOADS.clear()
c.call(0x0605E06C, 0)
r = c.read_bytes(c.call(0x0602A084, J), 0xB0); lv_boss = c.rb(boss + 0x13)
check(r[:len(JOIN['name'])] == JOIN['name'].encode() and r[0x78] == int(JOIN['class'], 0) and r[0x13] == lv_boss,
      f"recruit: {JOIN['name']} ({J}) created (class {JOIN['class']}, the boss's level {lv_boss})")
check(struct.unpack('>h', r[0x82:0x84])[0] == struct.unpack('>h', r[0x10:0x12])[0] > 0, 'recruit: full HP')
AF = int(str(JOIN['join'].get('announce_flag', 0)), 0)   # build 42: create him, set the flag; a scene joins him
if AF:
    check(c.call(0x0602A630, J * 4) == 0 and c.call(0x0602A090, AF), f'recruit: flag 0x{AF:X} set for the scene that announces him; not in a force yet')
    c.call(0x0602A114, J)                            # what the scene's recruit() does: X002 join
check(c.call(0x0602A630, J * 4) == 0x3, 'recruit: joined force 3, active')
check(msgs == [] and not any(l[0] in ('0x1d7', '0x1ce') for l in LOADS),
      'recruit: joins without swapping X022 in over X012 (build 7: no "joined" message)')
n = c.call(0x0602A9AC, 0, 0x060FF000); check(J in [c.rw(0x060FF000 + 2*k) for k in range(n)], 'recruit: listed in force members (mode 0)')
check(J in [c.rw(0x060FF000 + 2*k) for k in range(c.call(0x0602A9AC, 1, 0x060FF000))], 'recruit: in the active party list (mode 1)')
msgs.clear(); c.call(0x0605E06C, 0); check(msgs == [], 'recruit happens only once')
# without the cartridge data the victory handler is the original one (fallback written by the build)
c = sf3x_state(0)
for a in (0x0601276c, 0x060369d4, 0x0607000c, 0x06070018, 0x060368a8): c.stubs[a] = ret(0)
c.wl(0x060367EC, 0); c.ww(c.call(0x0602A084, 128) + 0x82, 0); c.ww(c.call(0x0602A084, 7) + 0x2C, 0x000C)
pcs = []; c.trace = pcs
c.call(0x0605E06C, 0); c.trace = None
check(0x0605E290 in pcs and not any(0x02400000 <= x < 0x02500000 for x in pcs), 'no cartridge data: the original victory handler runs, no cartridge code')
print(f'{fails} failures')
