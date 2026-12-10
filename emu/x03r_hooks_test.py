"""x03r (10 Dec 2026): X003's three hooks into the cartridge code block, in sh2emu.

    python -I emu/x03r_hooks_test.py X003.BIN X003.BIN.map _CART.BIN

X003.BIN and its .map: the relinked engine's with OPT_CART_CODE, OPT_EXTENDED_SPELLS and OPT_DEBUG_ROOM on (the fit check's
banks/new_opt/relinked); _CART.BIN: tools/decomp/cart_build.py's with the same switches (its jump table entries 7-9; X013's cart_turn_test is entry 10).
1. x003_spell_x(id, f) for ids -1..300 and f 0..15, and x003_spell_icons(game) for the block's flag states, through the REAL X003 hook and
   the REAL block, on a PLANTED spell block (SYNTHETIC: ext_spells_probe's rows) against registry_spells.h's own spell_x / spell_icon_table
   compiled alone (the reference the probe checks): the same answers, no cartridge read with no cartridge.
2. x003_debug_menu (export 40's address): with the cartridge the nine tests run the calls the original body made, in the order and with the
   arguments of the source (X018's pick, the loads, the flags, the party resize), the menu leaving on -1; with no cartridge (ID byte 0xFF)
   or no block magic nothing is called and nothing past the ID byte is read. SYNTHETIC: the callees are stubs that log their arguments,
   the pick answers a scripted row."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp')); sys.path.insert(0, os.path.join(ROOT, 'tools')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
import tempfile
import ext_spells_probe as P
from sh2emu import SH2

x003_bin, x003_map, cart_bin = sys.argv[1:4]
img = open(x003_bin, 'rb').read()
cart = open(cart_bin, 'rb').read()
new = {}
for a, b in re.findall(r'^([0-9A-F]{8}) -> ([0-9A-F]{8})', open(x003_map, encoding='utf-8').read(), re.M):
    new[int(a, 16)] = int(b, 16)
SPELL_X, SPELL_ICONS, DEBUG_MENU = (new.get(a, a) for a in (0x06038850, 0x06038898, 0x0603ACC8))
EXPORT_40 = 0x06036800 + 12 * 40
STACK = 0x060FFFF0
bad = []


def machine(idbyte=0x5C, block=None, with_cart=True):
    cpu = SH2()
    cpu.map(0x06000000, 0x100000)
    cpu.map(0x02400000, 0x400000)
    idr = cpu.map(0x04FFF000, 0x1000); idr.b[0xFFF] = idbyte
    cpu.write_bytes(0x06036800, img)
    if with_cart: cpu.write_bytes(0x22424000, cart)
    if block is not None: cpu.write_bytes(P.BLOCK, block)
    return cpu


def sgn(v): return v - (1 << 32) if v & 0x80000000 else v


# 1. the spell readers
work = tempfile.mkdtemp(prefix='x03r_')
obj = P.build(1, work)
rimg, rsyms = P.load(obj, work)
blk = P.planted()
withicons = bytearray(blk); withicons[4:6] = (1).to_bytes(2, 'big')
G = 0x0606B980
for tag, idb, b in (('block', 0x5C, blk), ('block + icons', 0x5C, bytes(withicons)), ('no magic', 0x5C, bytes(bytearray(blk)[:0] + b'\0\0\0\0' + blk[4:])),
                    ('1 MB cartridge', 0x5A, blk), ('no cartridge', 0xFF, blk)):
    ref = P.machine(rimg, idb, b)
    cpu = machine(idb, b)
    rcall = lambda f, *a: ref.call(0x06000000 + rsyms[f], *a, sp=STACK) & 0xFFFFFFFF
    n = 0
    for i in list(range(-1, 301)):
        for f in range(16):
            want = rcall('p_x', i & 0xFFFFFFFF, f)
            got = cpu.call(SPELL_X, i & 0xFFFFFFFF, f, sp=STACK) & 0xFFFFFFFF
            n += 1
            if got != want: bad.append(f'{tag}: x003_spell_x({i}, {f}) = {sgn(got)}, wanted {sgn(want)}'); break
    want = rcall('p_icon_blk', G); got = cpu.call(SPELL_ICONS, G, sp=STACK) & 0xFFFFFFFF
    if got != want: bad.append(f'{tag}: x003_spell_icons = {got:#x}, wanted {want:#x}')
    print(f'{tag}: {n} spell_x calls, icons {got:#x}')

# 2. the debug menu
SCRIPT = [3, 0, 2, 4, 5, 6, 7, 8, 1, -1]
EXPECT_BODY = {
    0: [('c', 0x0608803C)], 1: [('c', 0x0608800C)], 2: [('file', 0x1DF, 0x06078000), ('pick', 0, 0)], 3: [('c', 0x06088030)],
    4: [('file', 0x1DE, 0x06088000), ('set', 0x109), ('c', 0x0608806C), ('clear', 0x109), ('queue', 0x1D4, 0x06088000), ('file', 0xE5, 0x002D0000)],
    5: [('queue', 0x1DE, 0x06088000), ('file', 0x1DF, 0x06078000), ('c', 0x06088060), ('queue', 0x1D4, 0x06088000), ('file', 0xE5, 0x002D0000)],
    6: [('c', 0x06088018)], 7: [('resize', 12)], 8: [('c', 0x06088000)]}
want = []
for s in SCRIPT:
    want += [('lw',), ('pick', 1, s), ('lw',), ('fw', 1)]
    if s == -1: break
    want += [('lw',)] + EXPECT_BODY[s]


def run_menu(idbyte, block, with_cart=True):
    cpu = machine(idbyte, block, with_cart)
    log, it = [], iter(SCRIPT)
    st = cpu.stubs
    def mk(name, nargs, ret=0):
        def f(c):
            log.append((name,) + tuple(c.r[4 + k] & 0xFFFFFFFF for k in range(nargs))); c.r[0] = ret
        return f
    st[0x060120D8] = mk('lw', 0); st[0x060111C0] = mk('fw', 1); st[0x060124F4] = mk('file', 2); st[0x060124BC] = mk('queue', 2)
    st[0x0602A09C] = mk('set', 1); st[0x0602A0A8] = mk('clear', 1); st[0x0602A138] = mk('resize', 1)
    for a in (0x0608803C, 0x0608800C, 0x06088030, 0x0608806C, 0x06088060, 0x06088018, 0x06088000): st[a] = (lambda a: lambda c: (log.append(('c', a)), None)[1])(a)
    def pick(c):
        if c.r[4] == 1:
            v = next(it); c.wl(c.r[5], v & 0xFFFFFFFF); log.append(('pick', 1, v))
        else: log.append(('pick', c.r[4], c.r[5]))
    st[0x06088024] = pick
    cpu.wl(0x0602A06C, 0x06050000)
    reads = []
    cpu.read_hook = lambda ad, n, v: reads.append(ad) if 0x02400000 <= ad < 0x02800000 else None
    cpu.call(EXPORT_40, sp=STACK)
    return log, reads, cpu


log, reads, cpu = run_menu(0x5C, blk)
norm = [tuple((x & 0xFFFFFFFF if k and x < 0 else x) for k, x in enumerate(e)) for e in log]
wantn = [tuple((x & 0xFFFFFFFF if k and x < 0 else x) for k, x in enumerate(e)) for e in want]
if norm != wantn: bad.append(f'debug menu with the cartridge: {len(norm)} calls, wanted {len(wantn)}; first difference '
                             + str(next(((i, a, b) for i, (a, b) in enumerate(zip(norm, wantn)) if a != b), None)))
if cpu.rl(0x06050004) != 999: bad.append('debug menu: row 5 did not set 999')
print(f'debug menu with the cartridge: {len(log)} calls')
for tag, idb, b, wc in (('no cartridge', 0xFF, blk, True), ('no block magic', 0x5C, blk, False)):
    log, reads, cpu = run_menu(idb, b, wc)
    if log: bad.append(f'debug menu, {tag}: {len(log)} calls')
    if idb != 0x5C and reads: bad.append(f'debug menu, {tag}: {len(reads)} reads of the cartridge')
    print(f'debug menu, {tag}: {len(log)} calls, {len(reads)} cartridge reads')
print('FAIL' if bad else 'OK')
for b in bad: print('  ', b)
sys.exit(1 if bad else 0)
