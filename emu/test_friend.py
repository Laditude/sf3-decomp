"""Friendship for extension characters (build 5).

A. X002 get/add/set rewritten in place: same results and same save bytes as the original for ids
   0..59, and for every id without the cartridge.
B. With the cartridge (Battle 2 state, the test's Masked Mage joined): pairs with him are stored in the
   cartridge block; X013's friendship code (levels, gain after an action, cap, top-level rate and
   support bonus) works for him."""
import random, subprocess
from sf3xenv import *
import roster_fixture as R
MM, T2 = R.FREE[0], R.FREE[1]   # build 81: test characters at ids the roster leaves free (were 91, 92)
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1

ELF = os.path.join(paths.SF3X, 'src', 'x002_inplace.elf')
ADDR = {'.nib_get': 0x0602A630, '.nib_set': 0x0602A678, '.enum': 0x0602A9AC,
        '.fr_get': 0x0602B074, '.fr_add': 0x0602B0F0, '.fr_set': 0x0602B14C}
SIZE = {'.fr_get': 0x7C, '.fr_add': 0x5C, '.fr_set': 0x58}
SEC = {}
for name in ADDR:
    subprocess.run([paths.CROSS + 'objcopy', '-O', 'binary', '-j', name, ELF, os.path.join(paths.TMP, 'sf3x_sec.bin')], check=True)
    SEC[name] = open(os.path.join(paths.TMP, 'sf3x_sec.bin'), 'rb').read()
for k, n in SIZE.items(): check(len(SEC[k]) <= n, f'{k} fits its slot ({len(SEC[k])} <= {n})')
GET, ADD, SET = 0x0602B074, 0x0602B0F0, 0x0602B14C
TRI = 0x060304E0
s32 = lambda v: v - (1 << 32) if v & 0x80000000 else v

# ---- A. equivalence ----------------------------------------------------------------------------
for st in (0, 3, 7):
    a = load_state(st); b = load_state(st); install_getchar(a); install_getchar(b)
    for k, v in SEC.items(): b.write_bytes(ADDR[k], v)
    for cart in (True, False):
        if not cart: b.wl(0x060367F0, 0)
        rnd = random.Random(st * 2 + cart); bad = 0
        hi = 60 if cart else 128              # with the cartridge, ids above 59 differ on purpose
        for _ in range(3000):
            x, y = rnd.randrange(hi), rnd.randrange(hi)
            if rnd.random() < 0.05: y = x
            op = rnd.randrange(3); v = rnd.randrange(-130, 131) & 0xFFFFFFFF
            fn = (GET, ADD, SET)[op]
            r1 = a.call(fn, x, y, v); r2 = b.call(fn, x, y, v)
            if r1 != r2:
                bad += 1
                if bad < 4: print('  mismatch', st, cart, hex(fn), x, y, s32(v), s32(r1), s32(r2))
        check(bad == 0, f'state {st}, cartridge {"on" if cart else "off"}: get/add/set give the original results ({"ids 0..59" if cart else "ids 0..127"})')
        check(a.read_bytes(TRI, 1770) == b.read_bytes(TRI, 1770), f'state {st}, cartridge {"on" if cart else "off"}: save triangle identical')

# ---- B. extension character -------------------------------------------------------------------
LOADED[0] = [('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800), ('X1BTL302.BIN', 0x0605E000),
             ('X007.BIN', 0x06054500), ('X011.BIN', 0x06068000), ('X012.BIN', 0x06070000), ('X013.BIN', 0x06080000)]
c = sf3x_state(0)
for a_ in (0x0601276c, 0x060369d4, 0x0607000c, 0x06070018, 0x060368a8): c.stubs[a_] = ret(0)
boss = c.call(0x0602A084, 128); c.ww(boss + 0x82, 0)
jul = c.call(0x0602A084, 7); c.ww(jul + 0x2C, 0x000C)
# build 81: the test's own Masked Mage (Synbios's rows) joins Julian's force through X002's join, as the
# battle 2 rule did in builds 3-10 (test_build3.py checks today's rule)
R.masked_mage(c); clone_char(c, 0, MM, b'Masked Mage'); c.call(0x0602A114, MM)
R.define(c, T2, base=1, name='Test2')
r91 = c.call(0x0602A084, MM)
check(r91 != 0 and c.call(0x0602A630, MM * 4) & 7 == c.call(0x0602A630, 7 * 4) & 7, 'Masked Mage recruited into Julian\'s force')
ext = c.rl(0x060367F0)
cell = lambda lo, hi: ext + 0x3100 + hi * (hi - 1) // 2 + lo
tri0 = c.read_bytes(TRI, 1770)
check(s32(c.call(SET, MM, 7, 30)) == 30 and c.rb(cell(7, MM)) == 30, 'set(MM, 7, 30) stored in the cartridge block')
check(c.call(GET, 7, MM) == 30 and c.call(GET, MM, 7) == 30, 'get works both ways')
check(s32(c.call(ADD, 7, MM, 200)) == 100 and s32(c.call(ADD, MM, 7, -300)) == -100, 'add clamps to -100..100')
check(c.read_bytes(TRI, 1770) == tri0, 'party triangle untouched')
c.call(SET, MM, 7, 0)
# a character outside the force: 0, as in the original
c.call(SET, MM, 1, 25)
check(c.call(GET, MM, 1) == (25 if c.call(0x0602A630, 4) & 7 == c.call(0x0602A630, MM * 4) & 7 else 0), 'get gives 0 across forces')
check(s32(c.call(GET, MM, 127)) == -1 and s32(c.call(SET, MM, 127, 5)) == -1, 'id 127 has no friendship')
# a second extension character: pair of two extension ids
c.call(SET, MM, T2, 12); check(c.rb(cell(MM, T2)) == 12, 'pair of two extension ids stored too')
c.call(SET, MM, T2, 0)

# X013 level (0x06085EC0): thresholds 10/20/30/45
c.call(SET, MM, 7, 31); check(c.call(0x06085EC0, MM, 7) == 3, 'X013 level of (MM, 7) at 31 = 3')
# X013 0x060860B4 fills 127 levels now (loop widened): check the entry for MM from Julian's side
buf = 0x060FC000
for i in range(130): c.wl(buf + 4 * i, 0xDEADBEEF)
c.call(0x060860B4, 7, buf)
check(c.rl(buf + MM * 4) == 3 and c.rl(buf + 126 * 4) == 0 and c.rl(buf + 127 * 4) == 0xDEADBEEF, 'level buffer covers ids 0..126 and stops there')

# friendship gain after an action (0x060860EC): Julian hit the boss earlier, the Mage hits it now
c.call(c.rl(0x06080D08))                                 # combat snapshot (cart hook)
c.call(SET, MM, 7, 29)
c.wb(boss + 0xAF, 7)                                     # last unit that acted on the boss
c.wl(0x06087E84, MM)                                     # actor
c.ww(0x06087EB8, 1); c.ww(0x06087EBA, 128)               # targets
cnt = c.rl(0x06087F4C); c.ww(cnt, 0)
print('  0x06081438(128) =', s32(c.call(0x06081438, 128)), ' snapshot HP of 128 =', c.rw(c.rl(0x06086A0C) + c.call(0x060813DC, 128) * 0x18 + 2))
out = 0x060FD000
sp0 = c.r[15]
c.call(0x060860EC, out)
lst = []
for i in range(8):
    v = s32(c.rl(out + 8 * i))
    if v == -1: break
    lst.append((v, c.rl(out + 8 * i + 4)))
v = c.call(GET, MM, 7)
print('  friendship(MM, 7) after the action', v, 'level-ups', lst)
check(v in (30, 31) and (7, 3) in lst, 'the Mage gains friendship with Julian and the level-up is reported')
check(c.r[15] == sp0, 'stack pointer restored (frame 0x400)')
check(c.rb(boss + 0xAF) == MM, 'the boss now records the Mage as the last unit that acted on it')

# top-level rate: X013 table by base character (Synbios = 0)
rate = lambda a, b: s32(c.call(c.rl(0x060860A8), a, b))
check(rate(MM, 7) == s32(c.call(0x06085FDC, 0, 7)) and rate(MM, 7) >= 0, f'top-level rate ({MM}, 7) = Synbios/Julian\'s ({rate(MM, 7)})')
check(rate(7, 3) == s32(c.call(0x06085FDC, 7, 3)), 'rate for party pairs unchanged')
check(rate(MM, 0) == 0, 'rate with his own base character is 0 (as a == b)')
# support bonus list (0x06086428 via hook): Synbios's
b1, b2 = 0x060FD100, 0x060FD200
n1 = c.call(c.rl(0x06086314), MM, b1); n2 = c.call(0x06086428, 0, b2)
check(n1 == n2 and n1 > 0 and c.read_bytes(b1, 12) == c.read_bytes(b2, 12), f'support bonus list of MM = Synbios\'s ({n1} entries)')

# post-battle adjustment (0x0608116C loops over partners, now to 126; 0x06085F28 pulls each
# friendship down to the middle of a band below its level): same result as a party pair
for a_ in (0x06081538, 0x060815C4, 0x06036914, 0x06081508, 0x06081560, 0x0608151C): c.stubs[a_] = ret(0)
same = [i for i in range(60) if i != 7 and c.call(0x0602A630, i * 4) & 7 == c.call(0x0602A630, 28) & 7]
p = same[0]
c.call(SET, MM, 7, 44); c.call(SET, p, 7, 44)
c.call(0x0608116C, 7, 1)
v91, vp = c.call(GET, MM, 7), c.call(GET, p, 7)
check(v91 == vp and v91 != 44, f'post-battle adjustment reaches the Mage: (7, MM) 44 -> {v91}, as (7, {p}) 44 -> {vp}')

# no cartridge data: pairs with MM are -1 again
c.wl(0x060367F0, 0)
check(s32(c.call(GET, MM, 7)) == -1 and s32(c.call(ADD, MM, 7, 1)) == -1, 'without the cartridge: -1, as the original')
print('friend fails:', fails)
