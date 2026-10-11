"""Church second promotion for extension characters (X024 in the church state, 6)."""
from sf3xenv import *
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1
LOADED[6] = [('X003.BIN', 0x06036800), ('X024.BIN', 0x0028C000)]
c = sf3x_state(6)
call = lambda i: (c.call(c.rl(0x0028C05C), i, 0x060FF000), c.rl(0x060FF000))
orig = lambda i: (c.call(0x0028D628, i, 0x060FF000), c.rl(0x060FF000))
same = all(call(i) == orig(i) for i in range(60))
check(same, 'ids 0..59: same results as the original')
r = clone_char(c, 0, 91, b'Masked Mage')
c.wb(r + 0x78, 0x00); c.wb(r + 0x13, 12)
check(call(91) == (0, 0x20), 'unpromoted, level 12: first promotion to 0x20')
c.wb(r + 0x78, 0x20); c.wb(r + 0x13, 25)
flag = c.call(0x0602A090, 0x15F)
c.call(0x0602A09C, 0x15F)
check(call(91) == (0, 0x48), "promoted 0x20, level 25: second promotion from Synbios's row (0x48)")
c.wb(r + 0x13, 15); check(call(91)[0] == 0xFFFFFFFE, 'level 15: too low')
c.wb(r + 0x13, 25); c.wb(r + 0x78, 0x22)
exp = next((t2 for (ch, t1, t2) in [(c.rb(0x0028E1F4 + 4*k), c.rb(0x0028E1F5 + 4*k), c.rb(0x0028E1F6 + 4*k)) for k in range(100)] if t1 == 0x22), None)
check(call(91) == (0, exp), f'class 0x22 (not Synbios\'s): row of a character with that class (0x{exp:02X})')
c.call(0x0602A0A8, 0x15F); check(call(91)[0] == 0xFFFFFFFD, 'second promotion locked before flag 0x15F')
print(f'{fails} failures')
