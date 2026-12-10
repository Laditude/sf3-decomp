"""Tests for fontttf.py (standard library only): python tools/builder/test_fontttf.py (prints OK).
The font here is made by hand (an empty font with one drawn square); no glyph data from a disc is used."""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fontttf as T
import fontlib as F

# a synthetic font: every glyph empty, width 8; 'A' (0x41) a 4 x 4 square at columns 2-5, font rows 3-6; 'B' (0x42) the same square with a 2 x 2 hole
font = bytearray()
for c in range(32, 256):
    rows = [0] * 12
    if c == 0x41:
        for r in range(3, 7):
            rows[r] = 0b0011110000000000
    if c == 0x42:
        for r in range(2, 8):
            rows[r] = 0b0111111000000000 if r in (2, 7) else 0b0110011000000000
    font += struct.pack('>H12H', 8 if c != 0x42 else 9, *rows)
ttf = T.make_ttf(bytes(font))

tabs = T.read_tables(ttf)                       # the directory's checksums and the whole file's sum are checked
assert sorted(tabs) == sorted(['OS/2', 'cmap', 'glyf', 'head', 'hhea', 'hmtx', 'loca', 'maxp', 'name', 'post']), sorted(tabs)
assert struct.unpack_from('>I', tabs['head'], 12)[0] == 0x5F0F3CF5 and struct.unpack_from('>H', tabs['head'], 18)[0] == T.EM
n = struct.unpack_from('>H', tabs['maxp'], 4)[0]
assert n == len(T.codes()) + 1 and struct.unpack_from('>H', tabs['hhea'], 34)[0] == n
assert len(tabs['loca']) == 4 * (n + 1) and len(tabs['hmtx']) == 4 * n

cm = T.read_cmap(tabs['cmap'])
assert cm[0x41] == T.codes().index(0x41) + 1 and cm[0x20] == 1
assert ord('*') not in cm and ord('<') not in cm and ord('\\') not in cm, 'the font has no letter for these'
assert 0x2605 in cm and 0x2192 in cm and 0xE9 not in cm
assert len(cm) == len(T.codes())

# advance widths are fontlib's, in units
hm = struct.unpack('>%dH' % (2 * n), tabs['hmtx'])
assert hm[2 * cm[0x41]] == 8 * T.UNIT and hm[2 * cm[0x42]] == 9 * T.UNIT

# the square: one loop, its box 4 source pixels wide and high, clockwise (area < 0 with y up), the baseline 13 pixels below the cell's top
g = T.read_glyph(tabs, cm[0x41])
assert len(g) == 1
xs, ys = [p[0] for p in g[0]], [p[1] for p in g[0]]
assert abs((max(xs) - min(xs)) - 4 * T.UNIT) <= 8 and abs((max(ys) - min(ys)) - 4 * T.UNIT) <= 8, (min(xs), max(xs), min(ys), max(ys))
assert T._area(g[0]) < 0
assert min(ys) == (T.BASE - 8) * T.UNIT or abs(min(ys) - (T.BASE - 8) * T.UNIT) <= 8      # font rows 3-6 are texture rows 4-7: the box's bottom is at y = 8
# the ring has two loops, the hole the other way round
g = T.read_glyph(tabs, cm[0x42])
assert len(g) == 2 and T._area(g[0]) * T._area(g[1]) < 0
assert not T.read_glyph(tabs, cm[0x20])            # the space has no outline

# the checksum catches a changed byte
bad = bytearray(ttf)
bad[-10] ^= 1
try:
    T.read_tables(bytes(bad))
    raise SystemExit('FAIL: a changed byte was not caught')
except AssertionError:
    pass
print('OK')
