"""Recolouring and per-tier looks (build 5): the Blue Monk (125: blue > brown > gold) and the Red Monk
(126: red > pink > white); the Blue Monk's base is Irene since build 6. Checks the cartridge colour map against the integer reference
(tools/recolour/rc.py), the map sprite set and the 40x40 battle set loaded in battle, the combat
model textures through the X014 decompress hook, and the look per promotion tier."""
import sys, struct, json
sys.path.insert(0, '/home/claude/sf3/tools/recolour'); sys.path.insert(0, '/tmp/claude-0/recolor')
from sf3xenv import *
from rc import mapper
import x8 as X8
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
cfg = json.load(open('/home/claude/sf3/patches/sf3x/characters_ext.json'))
GOLD, PINK = mapper(cfg['recolours']['gold']), mapper(cfg['recolours']['pink'])
X007 = open(os.path.join(DISC, 'X007.BIN'), 'rb').read()
ENEMYS = open(os.path.join(DISC, 'ENEMYS.CHP'), 'rb').read(); ENEMY = open(os.path.join(DISC, 'ENEMY.CHP'), 'rb').read()
rd16 = lambda d, o: struct.unpack('>H', d[o:o + 2])[0]; rd32 = lambda d, o: struct.unpack('>I', d[o:o + 4])[0]
def disc_set(data, tab, idx):
    sec = rd16(X007, tab - 0x06054500 + idx * 4); sz = rd16(X007, tab + 2 - 0x06054500 + idx * 4) * 16
    return bytearray(data[sec * 0x800: sec * 0x800 + sz])
def recolour_set(s, f, newid=None):
    o = 0; seen = set()
    while rd16(s, o) != 0xFFFF:
        if newid is not None: s[o:o + 2] = struct.pack('>H', newid)
        ft = rd32(s, o + 0x10)
        while rd32(s, ft):
            off = rd32(s, ft); ft += 4
            if off in seen: continue
            seen.add(off); pos = off + 4; end = off + rd32(s, off)
            while pos < end:
                b = s[pos]
                if b & 0x80:
                    v = f(b << 8 | s[pos + 1]); s[pos] = v >> 8; s[pos + 1] = v & 0xFF; pos += 2
                else: pos += 1
        o += 0x18
    return s

LOADED[0] = [('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800), ('X1BTL302.BIN', 0x0605E000),
             ('X007.BIN', 0x06054500), ('X011.BIN', 0x06068000), ('X012.BIN', 0x06070000), ('X013.BIN', 0x06080000)]
FILES.update({0x68 + k: f'CBP{k:02d}.CHP' for k in range(60)})
c = sf3x_state(0)
for a in (0x0601276c, 0x060369d4, 0x0607000c, 0x06070018, 0x060368a8): c.stubs[a] = ret(0)

# 1. colour map: every opaque colour, cartridge vs reference
for name, f, set_ in (('gold', GOLD, 1), ('pink', PINK, 2)):
    buf = 0x00240000
    c.write_bytes(buf, struct.pack('>32768H', *range(0x8000, 0x10000)))
    c.call(csym('recolour_words'), buf, 0x8000, set_)
    got = struct.unpack('>32768H', c.read_bytes(buf, 0x10000))
    exp = tuple(f(v) for v in range(0x8000, 0x10000))
    bad = sum(1 for a, b in zip(got, exp) if a != b)
    check(bad == 0, f'{name}: all 32,768 opaque colours map as the reference ({bad} differ)')
c.write_bytes(0x00240000, struct.pack('>4H', 0x0000, 0x7FFF, 0x8000, 0x1234))
c.call(csym('recolour_words'), 0x00240000, 4, 1)
check(c.read_bytes(0x00240000, 8) == struct.pack('>4H', 0x0000, 0x7FFF, 0x8000, 0x1234), 'transparent and black colours unchanged')

# 2. both monks join (test roster); set their promotion tier by class
c.wl(0x02431020, 1); c.call(csym('cart_test_roster'))
gs = c.rl(0x0602A054)
r125, r126 = c.call(0x0602A084, 125), c.call(0x0602A084, 126)
def tier(r, cls): c.wb(r + 0x78, cls)
print('  125 class', hex(c.rb(r125 + 0x78)), ' 126 class', hex(c.rb(r126 + 0x78)))
model = lambda i: c.call(csym('x014_model'), i)
for cls, look in ((0x06, 0x50), (0x26, 0x51), (0x4E, 0x50)):
    tier(r125, cls); check(model(125) == (0x2000 | look), f'Blue Monk class 0x{cls:02X} (tier {c.call(0x0602A1BC, 125)}): model of monster 0x{look:02X}')
for cls, look in ((0x03, 0x53), (0x23, 0xA0), (0x4B, 0xA0)):
    tier(r126, cls); check(model(126) == (0x2000 | look), f'Red Monk class 0x{cls:02X} (tier {c.call(0x0602A1BC, 126)}): model of monster 0x{look:02X}')

# 3. in battle: the Red Monk at tier 1 (pink) and the Blue Monk at tier 2 (gold) on the field
tier(r126, 0x23); tier(r125, 0x4E)
for k, r in enumerate((r125, r126)):
    c.wb(r + 0x98, c.rb(gs + 0x101)); c.wb(r + 0x99, 1); c.wb(r + 0x7C, k); c.wb(r + 0x7E, 1)
c.call(c.rl(0x06057030))
def registered_set(i):
    for k in list(range(16)):
        a = c.rl(0x0605D930 + 4 * k)
        if a and c.rw(a | 0x20000000) == i: return a
    for k in range(60):
        a = c.rl(0x0605D840 + 4 * k)
        if a and c.rw(a | 0x20000000) == i: return a
for i, idx, f, nm in ((126, 160, PINK, 'Red Monk tier 1: white monk set, pink'), (125, 80, GOLD, 'Blue Monk tier 2: blue monk set, gold')):
    a = registered_set(i)
    orig = disc_set(ENEMYS, 0x0605CFE0, idx)
    exp = recolour_set(bytearray(orig), f, i)
    got = c.read_bytes(a | 0x20000000, len(exp)) if a else b''
    # the game relocates the table offsets when it registers the set: compare the frame data
    first, o = len(orig), 0
    while rd16(orig, o) != 0xFFFF:
        first = min(first, rd32(orig, rd32(orig, o + 0x10))); o += 0x18
    changed = sum(1 for x, y in zip(orig[first:], exp[first:]) if x != y)
    check(a is not None and got[first:] == bytes(exp[first:]) and changed > 0,
          f'map sprites: {nm} (frame data byte for byte, {changed} bytes changed)')

# 4. 40x40 battle set (ENEMY.CHP): loaded and recoloured
LOADS.clear(); c.call(c.rl(0x0605A6D0), 126)
exp = recolour_set(disc_set(ENEMY, 0x0605CCE0, 160), PINK)
check(c.read_bytes(0x202E8000, len(exp)) == bytes(exp) and LOADS and LOADS[-1][2] == '0x2e8000', '40x40 battle set: pink, loaded synchronously')

# 5. combat model textures: X014 decompress hook (Jane's model from the Jane Sprite Fix patch as data)
c.write_bytes(0x06088000, open(file_path('X014.BIN'), 'rb').read())
hook = c.rl(0x06094CF8)
check(hook != 0x06012FF8, 'X014 texture decompress goes through the hook')
d = open('/home/claude/sf3/trans2/Patches/Jane Sprite Fix/GS-9203/X8PC59X.BIN', 'rb').read()
ch = X8.chunks(d); ents, words, total = X8.textures(d)
c.write_bytes(0x060AE000, d[ch[0]['off']:ch[0]['off'] + ch[0]['size']])
unit = 0x060FD000
c.wl(0x0609CF9C, unit); c.wl(0x0609A52C, 0x060AE000)
for i, f, nm in ((125, GOLD, 'Blue Monk tier 2 (gold)'), (7, None, 'Julian (no rule)')):
    c.write_bytes(0x060A0000, d[ch[1]['off']:ch[1]['off'] + ch[1]['alloc']])
    c.ww(unit + 0x44, i)
    c.call(hook, 0x060A0000, 0x00290000)
    got = struct.unpack(f'>{total // 2}H', c.read_bytes(0x00290000, total))
    exp = tuple(f(w) if f else w for w in words[:total // 2])
    check(got == exp, f'combat textures: {nm}')
# X044 menu model hook is wired the same way
x044 = open(file_path('X044.BIN'), 'rb').read()
check(struct.unpack('>I', x044[0x06079098 - 0x06078000:][:4])[0] != 0x06012FF8, 'X044 menu model texture decompress goes through the hook')
print('recolour fails:', fails)
