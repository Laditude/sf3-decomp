import os, random, subprocess
from harness import *
ELF = os.path.join(paths.SF3X, 'src', 'x002_inplace.elf')
def sections(elf):
    out = {}
    for name in ('.nib_get', '.nib_set', '.enum'):
        subprocess.run([paths.CROSS + 'objcopy', '-O', 'binary', '-j', name, elf, os.path.join(paths.TMP, 'sf3x_sec.bin')], check=True)
        out[name] = open(os.path.join(paths.TMP, 'sf3x_sec.bin'), 'rb').read()
    return out
SEC = sections(ELF)
ADDR = {'.nib_get': 0x0602A630, '.nib_set': 0x0602A678, '.enum': 0x0602A9AC}
def install_x002(c):
    for k, v in SEC.items(): c.write_bytes(ADDR[k], v)

fails = 0
for st in (0, 3, 7):
    a = load_state(st); b = load_state(st); install_getchar(a); install_getchar(b); install_x002(b)
    for f in range(0, 240):
        x = a.call(0x0602A630, f); y = b.call(0x0602A630, f)
        if x != y: print('get mismatch', st, f, x, y); fails += 1
    rnd = random.Random(st)
    for _ in range(300):
        f = rnd.randrange(0, 240); v = rnd.randrange(0, 16)
        a.call(0x0602A678, f, v); b.call(0x0602A678, f, v)
    if a.read_bytes(0x06030FA0, 64) != b.read_bytes(0x06030FA0, 64): print('set mismatch', st); fails += 1
    for mode in [0, 1, 2, 3, 4, 5, 7, 8, 9, 0x1003]:   # 6: new meaning (reserve count + cart)
        n1 = a.call(0x0602A9AC, mode, 0x060FF000); l1 = [a.rw(0x060FF000 + 2*k) for k in range(n1 + 1)]
        n2 = b.call(0x0602A9AC, mode, 0x060FF000); l2 = [b.rw(0x060FF000 + 2*k) for k in range(n2 + 1)]
        if (n1, l1) != (n2, l2): print('enum mismatch', st, mode, l1, l2); fails += 1
    # no output buffer
    for mode in range(6):
        if a.call(0x0602A9AC, mode, 0) != b.call(0x0602A9AC, mode, 0): print('enum count mismatch', st, mode); fails += 1
    # mode 6: reserve count, +1 with the cartridge (none in these states: getchar installed = cart)
    if b.call(0x0602A9AC, 6, 0) != a.call(0x0602A9AC, 2, 0) + 1: print('mode 6 wrong', st); fails += 1
    b.wl(0x060367F0, 0)
    if b.call(0x0602A9AC, 6, 0) != a.call(0x0602A9AC, 2, 0): print('mode 6 no-cart wrong', st); fails += 1
print('equivalence fails:', fails)
print(('ok:   ' if not fails else 'FAIL: ') + 'X002 nibble get/set and member list: same results as the original (states 0, 3, 7)')

# extension behaviour
c = load_state(0); install_getchar(c); install_x002(c)
gs = c.rl(0x0602A054); grp = c.rb(gs + 0x102)
clone_char(c, 7, 91)
c.call(0x0602A678, 91 * 4, grp)             # join current force
print('ext nibble', hex(c.call(0x0602A630, 91 * 4)), 'flags bytes 30..40 untouched:', c.read_bytes(0x06030FA0 + 30, 10).hex())
print('cart nibble byte', hex(c.rb(CART + 0x1000 + 0x3000 + (91 * 4 >> 3) - 30)))
for mode in range(6):
    n = c.call(0x0602A9AC, mode, 0x060FF000); print('mode', mode, [c.rw(0x060FF000 + 2*k) for k in range(n)])
# undefined ext ids never listed; id 60 never listed
c.call(0x0602A678, 60 * 4, grp); c.call(0x0602A678, 92 * 4, grp)
n = c.call(0x0602A9AC, 0, 0x060FF000); print('mode 0 with 60/92 nibbles set:', [c.rw(0x060FF000 + 2*k) for k in range(n)])
# no cart: ext nibble ignored
c.wl(0x060367F0, 0); print('no cart get', c.call(0x0602A630, 91*4), 'enum0', c.call(0x0602A9AC, 0, 0))
