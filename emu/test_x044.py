"""X044 (menu 3D model) model id for extension characters, HQ state (7)."""
from sf3xenv import *
import roster_fixture as R
MM = R.MASKED_MAGE    # build 81: build 3-10's Masked Mage (91), defined by the test at a free id
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1
LOADED[7] = [('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800)]
c = sf3x_state(7)
c.write_bytes(0x06078000, open(file_path('X044.BIN'), 'rb').read())
hook = c.rl(0x060783FC)
check(all(c.call(hook, i) == c.call(0x0607CB18, i) for i in range(60)), 'ids 0..59: same model ids as the original')
R.masked_mage(c); r = clone_char(c, 0, MM, b'Masked Mage')
mm = c.call(0x0607DDB0, 0x9F); n = c.call(0x0607CD8C)
exp = (mm if mm < n else 0) | 0x2000
print(MM, '->', hex(c.call(hook, MM)), 'expected', hex(exp), 'original would give', hex(c.call(0x0607CB18, MM)))
check(c.call(hook, MM) == exp, 'Masked Mage: the masked monk model (original gave Synbios\'s)')
print(f'{fails} failures')
