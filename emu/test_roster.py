"""Test roster and placeholders (build 6): every defined extra character (91 + 35 placeholders)
joins as a reserve when a save is loaded; 12 of them on the field all get sprites (enemy-set slots,
then unused party-set entries)."""
import struct
from sf3xenv import *
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1
def csym(name):
    for line in open('/home/claude/sf3/patches/sf3x/bin/cart_symbols.txt'):
        a, _, n = line.split()
        if n.lstrip('_') == name: return int(a, 16)
    raise KeyError(name)
DEFINED = list(range(61, 86)) + list(range(91, 127))
LOADED[0] = [('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800), ('X1BTL302.BIN', 0x0605E000),
             ('X007.BIN', 0x06054500), ('X011.BIN', 0x06068000), ('X012.BIN', 0x06070000), ('X013.BIN', 0x06080000)]
FILES.update({0x68 + k: f'CBP{k:02d}.CHP' for k in range(60)})
c = sf3x_state(0)
for a in (0x0601276c, 0x060369d4, 0x0607000c, 0x06070018, 0x060368a8): c.stubs[a] = ret(0)
gs = c.rl(0x0602A054); force = c.rb(gs + 0x102); leader = c.rb(gs + 0x100)
lv = c.rb(c.call(0x0602A084, leader) + 0x13)
check(all(c.rb(c.rl(0x060367EC) + (i - 60) * 32) == 1 for i in DEFINED), f'{len(DEFINED)} extra characters defined (the Masked Mage + the whole recruit list)')

c.call(csym('cart_test_roster'))
check(all(c.rb(c.call(0x0602A084, i)) == 0 for i in DEFINED), 'test roster off by default: nobody joins')
c.wl(0x02431020, 1)                                  # data file flag (build option --test-roster)
c.call(csym('cart_test_roster'))
nib = {i: c.call(0x0602A630, i * 4) for i in DEFINED}
check(all(nib[i] == force | 8 for i in DEFINED), f'all {len(DEFINED)} joined force {force} as reserves')
check(all(c.rb(c.call(0x0602A084, i) + 0x13) == lv for i in DEFINED), f'at the leader\'s level ({lv})')
r92 = c.call(0x0602A084, 92)
print('  92:', c.read_bytes(r92, 14).split(b'\0')[0], 'class', hex(c.rb(r92 + 0x78)) if False else '', 'HP', c.rw(r92 + 0x82))
check(c.read_bytes(r92, 6) == b'Steel\0' and c.rw(r92 + 0x82) > 0, 'id 92 (Steel, base Edmund) named and set up with HP')
n_res = c.call(0x0602A0F0, 2, 0x060FF000)
res = [c.rw(0x060FF000 + 2 * k) for k in range(n_res)]
total = c.call(0x0602A0F0, 2, 0)
check(n_res == min(total, 60) and total >= len(DEFINED) and all(i in res for i in DEFINED if i < 92 or len(res) < 60),
      f'game member list (mode 2): {total} reserves, lists the first 60 (callers\' buffers hold 60)')
before = {i: c.read_bytes(c.call(0x0602A084, i), 0xB0) for i in DEFINED}
c.call(csym('cart_test_roster'))
check(all(c.read_bytes(c.call(0x0602A084, i), 0xB0) == before[i] for i in DEFINED), 'loading again changes nobody already joined')

# on the field: everyone gets a sprite set. 12 is the deploy limit; 20 here to run the 16
# enemy-set slots out (this state's enemies use none of them)
c.call(c.rl(0x06057030))
party0 = {k: c.rl(0x0605D840 + 4 * k) != 0 for k in range(60)}
field = DEFINED[:20]
for k, i in enumerate(field):
    r = c.call(0x0602A084, i)
    c.wb(r + 0x98, c.rb(gs + 0x101)); c.wb(r + 0x99, 1); c.wb(r + 0x7C, k); c.wb(r + 0x7E, 1)
c.call(c.rl(0x06057030))
ok = [i for i in field if c.call(0x0603C90C, i) != 0]
used_party = [k for k in range(60) if c.rl(0x0605D840 + 4 * k) and not (c.call(0x0602A630, 4 * k) & 7)]
print('  registered', ok, 'enemy slots', sum(1 for k in range(16) if c.rl(0x0605D930 + 4 * k)), 'borrowed party entries', used_party)
check(ok == field, f'all {len(field)} on the field have a registered sprite set')
check(len(used_party) > 0, 'enemy-set slots ran out and unused party-set entries were borrowed')
check(all(c.rl(0x0605D840 + 4 * k) != 0 for k in range(60) if party0[k]), 'party members\' own sprite sets untouched')
# every other character, 12 at a time (the deploy limit): every look monster's set loads (or falls
# back to the base's); the preload runs again for each group, as at the start of a battle
for i in field:
    c.wb(c.call(0x0602A084, i) + 0x99, 0)
rest = DEFINED[20:]; ok2 = []
for g in range(0, len(rest), 12):
    grp = rest[g:g + 12]
    for i in DEFINED: c.wb(c.call(0x0602A084, i) + 0x99, 0)
    for k, i in enumerate(grp):
        r = c.call(0x0602A084, i)
        c.wb(r + 0x98, c.rb(gs + 0x101)); c.wb(r + 0x99, 1); c.wb(r + 0x7C, k); c.wb(r + 0x7E, 2)
    c.call(c.rl(0x06057030))
    ok2 += [i for i in grp if c.call(0x0603C90C, i) != 0]
diag = [c.rl(0x02463100 + 4 * k) for k in range(4)]
check(ok2 == rest, f'the other {len(rest)}, 12 at a time, all get a registered sprite set (load counters {diag})')
print('roster fails:', fails)
