"""Own faces and portraits (build 10): cart/x026.c (Reserves 32x32 faces) and cart/facegen.c.

  - a character with an NPC portrait (Masked Mage, M41) gets FACE64M entry 41 halved (2x2 average),
    in the screen's palette (the current force's FACE32 file);
  - a character whose look monster has no portrait (Wolf Baron, 0x18) gets a face made from the
    monster's battle-HUD figure (ENEMY.CHP frame 0: 32x32 window over the top of the figure on a
    blue backdrop), checked against a Python model of the same steps (tools/recolour/chp.py decoder);
  - status/equipment portraits: sf3x_face_select gives 0x100 | id for a made portrait; the face draw
    wrapper notes the id and draws NPC portrait 0, and face_queue answers that disc read with the
    made 64x64 portrait (the same window doubled) and runs the draw's callback;
  - other reads pass through to the game's queue."""
import os, struct, sys
from sf3xenv import *
sys.path.insert(0, os.path.join(paths.TOOLS, 'recolour'))
import chp
import roster_fixture as R
# build 81: build 10's test characters, defined by the test at ids the roster leaves free: the Masked Mage
# (look 0x9F, NPC portrait 41) and a "Wolf Baron" (look 0x18, which has no portrait: made from its figure)
MM, WB = R.FREE[0], R.FREE[1]
def test_chars(c):
    R.masked_mage(c, MM)
    R.define(c, WB, base=0, name='Wolf Baron', look=0x18, portraits=(0xFE, 0xFE, 0xFE))
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1
def csym(name):
    for line in open(os.path.join(paths.SF3X, 'bin', 'cart_symbols.txt')):
        a, _, n = line.split()
        if n.lstrip('_') == name: return int(a, 16)
    raise KeyError(name)

# ---- Python models ---------------------------------------------------------------------------
def rgb(v): return (v & 31, v >> 5 & 31, v >> 10 & 31)
def half(p64):
    out = []
    for y in range(32):
        for x in range(32):
            q = [p64[(2 * y + dy) * 64 + 2 * x + dx] for dy in (0, 1) for dx in (0, 1)]
            r = (sum(v & 31 for v in q) + 2) >> 2; g = (sum(v >> 5 & 31 for v in q) + 2) >> 2; b = (sum(v >> 10 & 31 for v in q) + 2) >> 2
            out.append(b << 10 | g << 5 | r)
    return out
def backdrop(y): return 0x8000 | (12 - y // 8) << 10 | (6 - y // 16) << 5 | (4 - y // 16)
def made(look, mon_sprite):
    x007 = paths.disc_file('X007.BIN'); enemy = paths.disc_file('ENEMY.CHP')
    n = mon_sprite(look)
    sec, sz = struct.unpack('>HH', x007[0x87E0 + 4 * n:0x87E4 + 4 * n])
    s = enemy[sec * 0x800:sec * 0x800 + sz * 16]
    e = chp.entries(s)[0]; w, h = e['w'], e['h']
    px = (chp.decode(s, chp.frames(s, e)[0]) + [0] * (w * h))[:w * h]
    op = [(x, y) for y in range(h) for x in range(w) if px[y * w + x] & 0x8000]
    x0 = min(x for x, _ in op); x1 = max(x for x, _ in op); y0 = min(y for _, y in op)
    sx = max(0, min((x0 + x1) // 2 - 16, w - 32)); sy = max(0, min(y0 - 2, h - 32))
    f32, p64 = [], [0] * 4096
    for y in range(32):
        for x in range(32):
            fx, fy = sx + x, sy + y
            v = px[fy * w + fx] if fx < w and fy < h else 0
            c = v if v & 0x8000 else backdrop(2 * y)
            p64[2 * y * 64 + 2 * x] = p64[2 * y * 64 + 2 * x + 1] = c | 0x8000
            p64[(2 * y + 1) * 64 + 2 * x] = p64[(2 * y + 1) * 64 + 2 * x + 1] = (v | 0x8000) if v & 0x8000 else backdrop(2 * y + 1)
            f32.append(c & 0x7FFF)
    return f32, p64
def to_palette(cols, pal, cache):
    """the cart's 4:4:4 colour table: the first colour seen with a given 4-bit key decides that key
    for the rest of the screen (cache shared across faces, in the order the screen makes them)"""
    def d(a, b): return sum(((a >> s & 31) - (b >> s & 31)) ** 2 for s in (0, 5, 10))
    out = []
    for c in cols:
        q = (c >> 11 & 15) << 8 | (c >> 6 & 15) << 4 | (c >> 1 & 15)
        if q not in cache: cache[q] = min(range(1, 256), key=lambda k: (d(c & 0x7FFF, pal[k] & 0x7FFF), k))
        out.append(cache[q])
    return bytes(out)

# ---- the Reserves screen ---------------------------------------------------------------------
def open_screen(c):
    c.write_bytes(0x06078000, open(file_path('X026.BIN'), 'rb').read())
    for a in (0x0607824C, 0x06078CAC, 0x06078D78, 0x060790A4, 0x06079160): c.call(a)
def decode(c, blob):
    c.write_bytes(0x060A0000, blob); c.write_bytes(0x060B0000, bytes(0x400))
    c.call(0x06012FF8, 0x060A0000, 0x060B0000); return c.read_bytes(0x060B0000, 0x400)

LOADED[7] = [('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800), ('X008.BIN', 0x06054500), ('X017.BIN', 0x06088000)]
c = sf3x_state(7)
test_chars(c)
r = clone_char(c, 0, MM, b'Masked Mage'); c.wb(r + 0x78, 0); c.call(0x0602A678, MM * 4, 3)
r = clone_char(c, 0, WB, b'Wolf Baron'); c.wb(r + 0x78, 0); c.call(0x0602A678, WB * 4, 3)
LOADS.clear(); open_screen(c)
ft = c.rl(0x0607832C)
pal = struct.unpack('>256H', c.read_bytes(0x06090400, 0x200))
def face_of(i):
    o = struct.unpack('>i', c.read_bytes(ft + i * 16, 4))[0]
    return decode(c, c.read_bytes((o + 0x06090000) & 0xFFFFFFFF, 0x500)) if o > 0 else None
m64 = paths.disc_file('FACE64M.DAT')
f32, p64 = made(0x18, lambda m: c.call(0x0603CAD4, m))
lut = {}
exp91 = to_palette(half(struct.unpack('>4096H', m64[41 * 0x2000:42 * 0x2000])), pal, lut)   # the screen makes
exp68 = to_palette(f32, pal, lut)                       # the faces in id order: the Masked Mage's first
check(face_of(MM) == exp91, 'Masked Mage (portrait M41): face = FACE64M entry 41 halved, in the screen palette')
check(any(l[:2] == ('0xd2', 'FACE64M.DAT') and l[3:] == (hex(41 * 0x2000), '0x2000') for l in LOADS),
      'portrait read from the disc (FACE64M offset 41 x 0x2000; into the cartridge cache since build 78)')
check(face_of(WB) == exp68, 'Wolf Baron (no portrait in the game): face made from his battle-HUD figure')
check(any(l[0] == '0xc3' for l in LOADS) and any(l[0] == '0x1ca' for l in LOADS), 'figure read from ENEMY.CHP (table from X007.BIN)')
n_loads = len(LOADS); LOADS.clear()
c.call(0x0607A418)                                      # close it first, as the game does (its windows)
open_screen(c)
check(not any(l[0] in ('0xc3', '0x1ca', '0xd2') for l in LOADS), 'second opening: faces from the cartridge cache, no disc reads')

# ---- status / equipment portraits ------------------------------------------------------------
c = sf3x_state(3); test_chars(c)
r = clone_char(c, 0, WB, b'Wolf Baron'); c.wb(r + 0x78, 0)
r = clone_char(c, 0, MM, b'Masked Mage'); c.wb(r + 0x78, 0)
sel = c.call(0x0608D640, WB, 0x0608E8C8)
check(sel == 0x100 | WB, f'face select (X017): Wolf Baron -> made portrait (0x{sel:X})')
check(c.call(0x0608D640, MM, 0x0608E8C8) == 0x80 | 41, 'face select: Masked Mage -> NPC portrait 41')
check(c.call(0x0608D640, 7, 0x0608E8C8) == 7, 'face select: Julian unchanged')
drawn = []
def orig_draw(cpu): drawn.append(cpu.r[6]); cpu.r[0] = 0
c.stubs[0x0608D690] = orig_draw
draw = c.rl(0x0608805C)
c.call(draw, 0x0608F000, 0x0608EFA0, 0x100 | WB, 32, stack_args=(0, 0))
check(drawn == [0x80] and c.rl(0x02462208) == WB, f'face draw wrapper: notes id {WB}, draws NPC portrait 0')
del c.stubs[0x0608D690]
queued, cbs = [], []
def fake_queue(cpu): queued.append((cpu.r[4], cpu.r[5], cpu.r[6], cpu.r[7])); cpu.r[0] = 0
c.stubs[0x06012238] = fake_queue
c.stubs[0x0608D5EC] = lambda cpu: cbs.append(cpu.r[4])
q = c.rl(0x0608D7D8)
check(q != 0x06012238, 'X017 face draw read goes to face_queue (hook literal)')
c.call(q, 0xD2, 0x060B4000, 0, 0x2000, stack_args=(0x0608D5EC, 0x1234))
got = struct.unpack('>4096H', c.read_bytes(0x060B4000, 0x2000))
check(list(got) == p64 and cbs == [0x1234] and not queued and c.rl(0x02462208) == 0,
      'face_queue: made 64x64 portrait put in the buffer, callback run, no disc read, note cleared')
c.call(q, 0xD2, 0x060B4000, 41 * 0x2000, 0x2000, stack_args=(0x0608D5EC, 0x1234))
check(queued == [(0xD2, 0x060B4000, 41 * 0x2000, 0x2000)], 'other face reads go to the game\'s queue')
q8 = c.rl(0x0605B090); cbs.clear(); queued.clear(); c.wl(0x02462208, WB)
c.call(q8, 0xD2, 0x060B4000, 0, 0x2000, stack_args=(0x0608D5EC, 0x99))
check(q8 != 0x06012238 and cbs == [0x99] and not queued, 'X008 face draw read hooked the same way')
print(f'{fails} failures')
