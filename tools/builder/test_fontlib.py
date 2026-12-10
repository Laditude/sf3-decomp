"""Tests for fontlib.py (standard library only): python tools/builder/test_fontlib.py (prints OK).
The font here is made by hand (an empty font with one drawn square); no glyph data from a disc is used."""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fontlib as F

# a synthetic font: every glyph empty, width 8; 'A' (0x41) a 4 x 4 square at columns 2-5, font rows 3-6
font = bytearray()
for c in range(32, 256):
    rows = [0] * 12
    if c == 0x41:
        for r in range(3, 7):
            rows[r] = 0b0011110000000000
    font += struct.pack('>H12H', 8, *rows)
F.load_font(bytes(font))

assert F.width(0x41) == 8 and F.code_of('A') == 0x41 and F.code_of('*') == 63

m = F.mask(0x41)
assert len(m) == 14 and len(m[0]) == 16
assert sum(sum(r) for r in m) == 16 and m[4][2] and m[7][5] and not m[3][2], 'rows go to texture rows 1-12'

t = F.texture(0x41, False)
assert t[4][2] == 1 and t[0][0] == 0

# trace: one square of 3 x 3 cells is one loop of 12 corner points, 9 unit area
sq = [[False] * 5 for _ in range(5)]
for y in range(1, 4):
    for x in range(1, 4):
        sq[y][x] = True
loops = F.trace(sq)
assert len(loops) == 1 and len(loops[0]) == 12, loops


def area(p):
    return sum(p[i][0] * p[(i + 1) % len(p)][1] - p[(i + 1) % len(p)][0] * p[i][1] for i in range(len(p))) / 2
assert abs(abs(area(loops[0])) - 9) < 1e-9

# raster: a source-pixel square (2, 2)-(5, 5) covers 9 source pixels = 9 * SPS * SPS samples
r = F.raster([[(2.0, 2.0), (5.0, 2.0), (5.0, 5.0), (2.0, 5.0)]])
assert len(r) == F.CH * F.SPS and len(r[0]) == F.CW * F.SPS
assert sum(sum(row) for row in r) == 9 * F.SPS * F.SPS
assert sum(sum(row) for row in F.raster([[(2.0, 2.0), (2.0, 5.0), (5.0, 5.0), (5.0, 2.0)]])) == 9 * F.SPS * F.SPS, 'either way round'

# smooth_loop keeps the square corners (a square's four corners are corners, so its sides stay straight)
P = [(x / 12, 0.0) for x in range(0, 48)] + [(4.0, y / 12) for y in range(0, 48)] \
    + [(4 - x / 12, 4.0) for x in range(0, 48)] + [(0.0, 4 - y / 12) for y in range(0, 48)]
S = F.smooth_loop(P, 12, 0.9)
assert len(S) == len(P) and all(abs(a[0] - b[0]) < 1e-9 and abs(a[1] - b[1]) < 1e-9 for a, b in zip(S, P))

# hires_b: a square has no diagonal steps, so it is the square, whole
hb = F.hires_b(m, sps=F.TRACE_SPS)
assert sum(sum(row) for row in hb) == 16 * F.TRACE_SPS ** 2

# layers: (a) is X003's texture; (c) of a square keeps its area; the shadow is the fill moved one pixel down-right
La = F.layers('a', 0x41, 1, True)
assert La['fill'][4 + 2][2 + 2] == 1.0 and len(La['fill']) == F.CH
Lc = F.layers('c', 0x41, 1, True)
fill = sum(sum(r) for r in Lc['fill'])
assert abs(fill - 16) < 0.5, fill
assert abs(sum(sum(r) for r in Lc['shadow']) - fill) < 1e-9
Ld = F.layers('d', 0x41, 2, False)
assert len(Ld['fill']) == F.CH * 2 and abs(sum(sum(r) for r in Ld['fill']) / 4 - 16) < 1.0

# composite: full fill on a grey picture gives the colour
img = [[[0.5, 0.5, 0.5] for _ in range(F.CW)] for _ in range(F.CH)]
F.composite(img, La, (1.0, 0.0, 0.0), 0, 0)
assert img[6][4] == [1.0, 0.0, 0.0] or img[6][4][0] > 0.9
print('OK')
