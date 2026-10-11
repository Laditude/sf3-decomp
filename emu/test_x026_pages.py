"""X026 reserve pages: a force with 14 reserves (extension test characters 92..105)."""
import struct
from sf3xenv import *
exec(open('test_x026.py').read().split('# 1. open')[0].split('fails = 0')[1].split('def setup')[0])  # helpers
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1
def press(c, a): return c.call(c.rl(0x060781F8), a)
def move(c, d): return c.call(c.rl(0x060781E0), d)
def free_slots(c): return sum(1 for i in range(0x280) if c.call(0x06013BEC, i) == 0x25C00000)

c = sf3x_state(7)
meta = c.rl(0x060367EC)
base_meta = c.read_bytes(meta + 31 * 32, 32)   # the Masked Mage (91)
ids = list(range(92, 106))
for k, i in enumerate([91] + ids):
    m = bytearray(base_meta); nm = b'Test%02d' % i if i != 91 else b'Masked Mage'
    m[8:23] = nm.ljust(15, b'\0'); m[1] = [0, 1, 7, 31, 40][k % 5]       # different bases
    c.write_bytes(meta + (i - 60) * 32, bytes(m))
    r = clone_char(c, 0, i, nm); c.wb(r + 0x78, 0)
    c.call(0x0602A678, i * 4, 0xB)                                     # force 3, reserve
c.call(0x0602A678, 91 * 4, 3)
slots0 = free_slots(c)
open_screen(c)
g = grid(c)
res_all = [c.rw(0x02400000 + 0x50000 + 0x12000 + 2 * k) for k in range(c.rl(0x02400000 + 0x50000 + 0x12100))]
print('grid', g, 'full', res_all)
check(len(res_all) == 14 and [x for row in g for x in row[4:]] == res_all[:9], 'page 1: first 9 of 14 reserves')
for d in (1, 1, 1, 1, 3, 3): move(c, d)            # to the reserve side, bottom row
print('cursor', st(c))
move(c, 3)
g = grid(c)
print('page 2', g, st(c))
check([x for row in g for x in row[4:] if x >= 0] == res_all[9:] and st(c)[2:] == (4, 0), 'Down on the bottom row: page 2 (5 reserves), cursor on its first cell')
ents = [c.rw(0x0607E640 + 0x4C * k) for k in range(21)]
check(all(i in ents for i in res_all[9:]) and not any(i in ents for i in res_all[:9]), 'loaded members: page 2 in, page 1 out')
e = 0x0607E640 + 0x4C * ents.index(res_all[9])
check(c.rl(e + 8) != 0 and c.rl(e + 0x1C) != 0, 'page 2 member has face and icons uploaded')
move(c, 2); g = grid(c)
check([x for row in g for x in row[4:]] == res_all[:9], 'Up on the top row: back to page 1')
# blank move from active to reserve: last page has room
for d in (0, 0, 0, 0): move(c, d)                   # to the active side
print('cursor', st(c), grid(c))
while grid(c)[st(c)[3]][st(c)[2]] in (7, 31): move(c, 1)
who = grid(c)[st(c)[3]][st(c)[2]]
press(c, 1); print('target mode', st(c), grid(c))
for _ in range(4):                                  # page 1 is full: Down to the last page
    if any(0x7FFF in row for row in grid(c)): break
    move(c, 3)
mark = [(r, k) for r in range(3) for k in range(4, 7) if grid(c)[r][k] == 0x7FFF]
print('mark', mark, st(c))
for _ in range(10):
    if (st(c)[3], st(c)[2]) == mark[0]: break
    move(c, 1 if st(c)[2] < mark[0][1] else 3 if st(c)[3] < mark[0][0] else 0)
press(c, 1)
full = [c.rw(0x02400000 + 0x50000 + 0x12000 + 2 * k) for k in range(c.rl(0x02400000 + 0x50000 + 0x12100))]
check(full[-1] == who and len(full) == 15 and c.call(0x0602A630, who * 4) & 8, f'member {who} moved to the end of the reserve (page 2)')
# close the screen: graphics freed
c.call(0x0607A418)
print('free slots before', slots0, 'after', free_slots(c))
check(free_slots(c) == slots0, 'all graphics slots freed after closing')

# exactly 9 reserves: moving one more in needs a new (empty) page
c = sf3x_state(7)
for k, i in enumerate([91] + ids[:9]):
    m = bytearray(base_meta); m[8:23] = (b'Test%02d' % i).ljust(15, b'\0')
    c.write_bytes(meta + (i - 60) * 32, bytes(m))
    r = clone_char(c, 0, i, b'Test%02d' % i); c.wb(r + 0x78, 0)
    c.call(0x0602A678, i * 4, 0xB if i != 91 else 3)
open_screen(c)
move(c, 1); move(c, 1)                              # active cell 2 (id 32)
press(c, 1)
for _ in range(4):
    if any(0x7FFF in row for row in grid(c)): break
    move(c, 3)
print('empty page', grid(c), st(c))
check(grid(c)[0][4] == 0x7FFF and all(x == -1 for row in grid(c) for x in row[5:]), 'full last page: Down opens an empty page with the marker')
if grid(c)[st(c)[3]][st(c)[2]] != 0x7FFF: move(c, 2)
press(c, 1)
full = [c.rw(0x02450000 + 0x12000 + 2 * k) for k in range(c.rl(0x02450000 + 0x12100))]
check(full[-1] == 32 and len(full) == 10, 'moved to the new page: 10 reserves')
print(f'{fails} failures')

# every reserve is on the party screen, past the game member list's 60 ids (build 7)
c = sf3x_state(7)
meta = c.rl(0x060367EC)
base_meta = c.read_bytes(meta + 31 * 32, 32)
for i in list(range(61, 91)) + list(range(92, 127)):
    m = bytearray(base_meta); m[8:23] = (b'Test%02d' % i).ljust(15, b'\0')
    c.write_bytes(meta + (i - 60) * 32, bytes(m))
    r = clone_char(c, 0, i, b'Test%02d' % i); c.wb(r + 0x78, 0)
    c.call(0x0602A678, i * 4, 0xB)
want = [i for i in range(127) if i != 60 and c.call(0x0602A630, i * 4) & 0xF == 0xB]
open_screen(c)
full = [c.rw(0x02450000 + 0x12000 + 2 * k) for k in range(c.rl(0x02450000 + 0x12100))]
check(len(want) > 60 and full == want, f'party screen: all {len(want)} reserves listed (game member list stops at 60)')

# test builds: opening the Reserves screen also runs the test roster (build 7)
c = sf3x_state(7)
c.wl(0x02431020, 1)                                   # data file flag (--test-roster)
meta = c.rl(0x060367EC)
defined = [i for i in range(61, 127) if c.rb(meta + (i - 60) * 32)]
open_screen(c)
full = [c.rw(0x02450000 + 0x12000 + 2 * k) for k in range(c.rl(0x02450000 + 0x12100))]
check(defined and all(i in full for i in defined), f'test roster on: opening Reserves lists all {len(defined)} extra characters')
