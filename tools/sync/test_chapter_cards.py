"""Tests for the Synchronology's new chapter cards (tools/sync/chapter_cards.py): python -I tools/sync/test_chapter_cards.py
(prints OK). The first part needs no disc (SYNTHETIC stiles: flat colours and a made-up letter). With the Scenario 1 disc linked
(x5lib.DISCS, or SF3_DISCS for a player's) the real cards are made and checked: two stiles of 0xD800 bytes, every dot 16-bit
opaque, the same bytes on every run, the lettering where the one-line cards have theirs, and our parchment and glow model
checked by making S1's own six English cards again from them."""
import os, sys, struct, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import chapter_cards as C


def raises(f, *a):
    try: f(*a)
    except ValueError: return True
    return False


# ---- without a disc (SYNTHETIC) --------------------------------------------------------------------------------------------------
assert C.STILE == 0xD800 and C.FILE_SIZE == 442368 and C.END_BYTES == 0x1200
assert C.STILE_AT == (16, 48) and C.END_AT == (136, 152)        # sc_title_card: centred at (0, -16) and (0, 64), lines 8-231 shown
assert raises(C.check_sttl1, bytes(C.FILE_SIZE - 2))            # the wrong size
assert raises(C.check_sttl1, bytes(C.FILE_SIZE))                # transparent dots (no card)
flat = struct.pack('>H', C.word(28, 24, 16)) * (C.FILE_SIZE // 2)
assert raises(C.check_sttl1, flat)                              # opaque, but no lettering where S1's words are

# the glow: none far from a letter, darkest next to it, never above the table's last value
fill = [[0.0] * C.W for _ in range(C.H)]
for y in range(40, 50):
    for x in range(100, 104): fill[y][x] = 1.0
s = C.glow(fill)
assert s[45][110] == 0.0 and s[20][20] == 0.0
assert s[45][104] > s[45][105] > s[45][106] > s[45][107] and max(max(r) for r in s) <= C.GLOW_LUT[-1]

# compose: the letter's dots grey as given, every other dot the parchment darkened, bit 15 on every dot
B = [[C.word(28, 24, 16)] * C.W for _ in range(C.H)]
layer = {(y, x): 31 for y in range(40, 50) for x in range(100, 104)}
out = C.compose(B, layer)
assert out[45][101] == C.word(31, 31, 31) and out[20][20] == B[20][20]
assert all(v & 0x8000 for row in out for v in row)
r, g, b = C.rgb(out[45][104]); assert r < 28 // 2 and g < 24 // 2

# setting a line: letters as close as their solid dots allow (LETTER_GAP), a word space WORD_GAP; centred on the cards' middle
bar = C.Glyph({(dy, dx): 31 for dy in range(-9, 1) for dx in range(3)}, 4, 'bar')
gl = {'l': bar, 'i': bar}
line = C.set_line('li i', gl)
cols = sorted({x for (dy, x), v in line.items() if v >= 16})
assert cols == [0, 1, 2, 3 + C.LETTER_GAP, 4 + C.LETTER_GAP, 5 + C.LETTER_GAP] + \
    [6 + C.LETTER_GAP + C.WORD_GAP + k for k in range(3)], cols
placed = C.centre(line, 69)
xs = [x for (y, x), v in placed.items() if v >= 10]
assert abs(min(xs) + max(xs) - C.INK_MIDDLE2) <= 1 and {y for y, x in placed} == set(range(60, 70))

# the made capitals: P keeps no leg (only the stem in the bottom rows), U is taller than u and U_WIDER columns wider
R = C.Glyph({**{(dy, 0): 31 for dy in range(-12, 1)}, **{(dy, 1): 31 for dy in range(-12, 1)},
             **{(-12, dx): 31 for dx in range(2, 7)}, **{(dy, 6): 31 for dy in range(-11, -6)},
             **{(-6, dx): 31 for dx in range(2, 6)}, **{(dy, 3 + (dy + 5) // 2): 31 for dy in range(-5, 1)}}, 9, 'R')
P = C.leg_off(R)
assert all(dx <= 2 for (dy, dx) in P.dots if dy >= -4) and any(dx >= 5 for (dy, dx) in P.dots if dy < -6)
u = C.Glyph({**{(dy, 0): 31 for dy in range(-8, 1)}, **{(dy, 6): 31 for dy in range(-8, 1)},
             **{(0, dx): 31 for dx in range(7)}}, 9, 'u')
U = C.tall(u)
assert min(dy for dy, dx in U.dots) == -12 and U.advance == u.advance + C.U_WIDER

# the U candidates (the owner chooses): our drawing is well formed, capital height, on the baseline; n turned is upside down
assert C.U_SHAPE in C.U_SHAPES and len({len(r) for r in C.U_DRAWN}) == 1 and len(C.U_DRAWN) == 13
assert all(ch == '.' or ch in C.LEVELS for r in C.U_DRAWN for ch in r)
Ud = C.drawn_u()
assert min(dy for dy, dx in Ud.dots) == -12 and max(dy for dy, dx in Ud.dots) == 0 and max(Ud.dots.values()) == 31
assert len(C.solid_runs(Ud, -6)) == 2 and len(C.solid_runs(Ud, -1)) == 1  # two stems, joined at the foot
n = C.Glyph({**{(dy, 0): 31 for dy in range(-8, 1)}, **{(dy, 6): 31 for dy in range(-8, 1)},
             **{(-8, dx): 31 for dx in range(7)}, (0, 8): 20}, 9, 'n')
tn = C.turned(n)
assert set(tn.dots) == {(-8 - dy, 8 - dx) for dy, dx in n.dots}
st_ = C.stretch(tn).dots
assert st_.get((-12, 3)) == 31 and st_.get((-12, 1)) == 20 and min(dy for dy, dx in st_) == -12

# ---- the real cards, from the Scenario 1 disc ------------------------------------------------------------------------------------
try:
    data = C.read_sttl1()
except (OSError, ValueError, KeyError) as e:
    data = None
    print(f'(no Scenario 1 disc: {e}; the real cards are not checked)')
if data:
    assert len(data) == C.FILE_SIZE
    assert raises(C.check_sttl1, data[:-2] + bytes(2))          # another file of the same size (as the Japanese disc's)
    # block 0: the End mark, 48 x 48 opaque dots, and 11 copies of it
    assert all(data[k * C.END_BYTES:(k + 1) * C.END_BYTES] == data[:C.END_BYTES] for k in range(C.STILE // C.END_BYTES))
    end = C.end_mark(data)
    assert len(end) == C.END_H and all(len(row) == C.END_W and all(v & 0x8000 for v in row) for row in end)

    t = time.time()
    cards = C.make_cards(data)
    took = time.time() - t
    assert sorted(cards) == [3, 4] and C.CARDS == {3: 'Uninvited Guests', 4: 'The Plans of Traitors'}
    st = C.stiles(data)

    def lines(rows):
        """[(top row, bottom row, first column, last column)] of the solid lettering of the "Chapter N" line and of the title"""
        g = C.grey_layer(rows); out = []
        for y0, y1 in ((10, 45), (48, 82)):
            p = [(y, x) for y in range(y0, y1 + 1) for x in range(C.W) if g[y][x] >= 16]
            out.append((min(y for y, x in p), max(y for y, x in p), min(x for y, x in p), max(x for y, x in p)))
        return out
    one_line = lines(st[2])                                     # S1's one-line card (Chapter 2): (24, 42, ...), (57, 74, ...)
    for n, b in cards.items():
        assert isinstance(b, bytes) and len(b) == C.STILE, (n, len(b))
        w = struct.unpack(f'>{C.W * C.H}H', b)
        assert all(v & 0x8000 for v in w), n                   # 16-bit colour, every dot opaque (as S1's stiles)
        rows = [list(w[y * C.W:(y + 1) * C.W]) for y in range(C.H)]
        # two lines where S1's one-line card has them ("Chapter N" and the capitals' tops within 2 rows; the title's baseline
        # row 69, its bottom no lower than a descender's), both centred as S1's lines (the ink's middle at 143.5)
        (ct, cb, cx0, cx1), (tt, tb, tx0, tx1) = lines(rows)
        assert abs(ct - one_line[0][0]) <= 2 and abs(cb - one_line[0][1]) <= 2, (n, ct, cb)
        assert abs(tt - one_line[1][0]) <= 2 and C.ONE_LINE_TITLE_BASE <= tb <= one_line[1][1], (n, tt, tb)
        for x0, x1 in ((cx0, cx1), (tx0, tx1)):
            assert abs(x0 + x1 - C.INK_MIDDLE2) <= 3 and C.INNER[2] + 8 <= x0 and x1 < C.INNER[3] - 8, (n, x0, x1)
        # the burnt edge and the parchment far from the lettering are S1's own
        same = sum(1 for y in range(C.H) for x in range(C.W) if not C.inner(y, x) and rows[y][x] == st[2][y][x])
        edge = sum(1 for y in range(C.H) for x in range(C.W) if not C.inner(y, x))
        assert same >= 0.95 * edge, (n, same, edge)
    assert C.make_cards(data) == cards                          # the same bytes on every run
    assert took < 30, took
    # every U candidate: the same card but for the title line, Chapter 4 untouched
    for shape in C.U_SHAPES:
        other = C.make_cards(data, shape)
        assert other[4] == cards[4] and len(other[3]) == C.STILE
        diff = [i // 2 for i in range(0, C.STILE, 2) if other[3][i:i + 2] != cards[3][i:i + 2]]
        assert (shape == C.U_SHAPE) == (not diff), shape
        assert all(48 <= i // C.W <= 82 for i in diff), shape      # the title line only (re-centred: another width)
    assert raises(C.make_cards, data, 'nonesuch')

    # our parchment and glow model: S1's six English cards made again from the parchment and their own lettering
    B, known = C.parchment(st)
    assert sum(1 for row in known for v in row if v is True) >= 24000
    for k in C.ENGLISH:
        g = C.grey_layer(st[k])
        layer = {(y, x): g[y][x] for y in range(C.H) for x in range(C.W) if g[y][x] >= 0 and C.lettering(g, y, x)}
        out = C.compose(B, layer)
        d = [max(abs(a - b) for a, b in zip(C.rgb(out[y][x]), C.rgb(st[k][y][x]))) for y in range(C.H) for x in range(C.W)]
        n = len(d)
        assert sum(1 for v in d if v == 0) >= 0.80 * n, (k, sum(1 for v in d if v == 0) / n)
        assert sum(1 for v in d if v <= 3) >= 0.97 * n, (k, sum(1 for v in d if v <= 3) / n)
print('OK')
