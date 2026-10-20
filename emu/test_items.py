"""Item table built at start-up (build 5): the X001 block ships no game data; sf3x_boot copies the
300 original rows from X002 and the icon offsets from X011 on the disc, then applies the recipe.
Compared with the build 4 block, which carried the finished table."""
from sf3xenv import *
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1
ref = open(os.path.join(paths.HERE, 'fixtures', 'X001_build4.BIN'), 'rb').read()
new = open(file_path('X001.BIN'), 'rb').read()
ITEMS, N = 0x060F6740, 400
lo, hi = ITEMS - 0x060F6000, ITEMS - 0x060F6000 + N * 28
check(not any(new[lo:hi]), 'X001 block ships no item rows or icon offsets (all zero)')
LOADS.clear()
c = sf3x_state(0)
check(any(l[0] == '0x1cd' and l[1] == 'X011.BIN' for l in LOADS), 'boot read X011 from the disc for the icon table')
got = c.read_bytes(ITEMS, N * 28)
check(got == ref[lo:hi], 'items 0..399 and icons identical to the build 4 table')
print('items fails:', fails)
