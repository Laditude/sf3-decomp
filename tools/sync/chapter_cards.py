"""The Synchronology's two new chapter title cards, made at build time from the player's Scenario 1 disc (16 Dec 2026; the
owner's answer SYC1 "A)": "All four in Scenario 1's card style: Chapters 1 and 2 are its own cards unchanged; new cards in the
same parchment and lettering for Chapter 3 "Uninvited Guests" and Chapter 4 "The Plans of Traitors" (a sample for your approval
first).")

    python -I tools/sync/chapter_cards.py [--disc S1_IMAGE] [--out DIR] [--png]

The cards: STTL1.SPR (S1 file 0x132, 442,368 bytes = 8 blocks of 0xD800 bytes). Block n (1-7) is chapter n's card: a "stile" of
288 x 96 dots of 16-bit colour (bit 15 set, then 5 bits each of blue, green, red), every dot opaque. Block 0 holds the "End" mark:
48 x 48 dots of the same format at offset 0 (0x1200 bytes; the block's other 0xC600 bytes are 11 more copies of it). The card
routine (S3 lib_town3.c sc_title_card, X1BARRIE 0x06060D28; S1's own copies are binary library code in each scene file, e.g. the
chapter end's X1END3 0x0605FA08 and X1ASPI_H 0x0605F044, decomp/s1/scenes/lib_scnpipe_s1.c) loads stile n (n clamped to 1-7) to
VDP1 memory and draws it centred 16 dots above the screen's centre; with its "end" argument it also loads the End mark (offset 0,
0x1200 bytes) and draws it as a separate sprite centred 64 dots below the centre. The lettering is painted into each stile (no
font is drawn over it); "End" is not part of any stile. So a new card is one stile; its End form is the same stile with the
disc's own End mark below it.

The US Scenario 1 disc's stiles 1-6 are the English cards (stile 7 is an unused Japanese advertisement). Each card is the same
parchment with its title drawn over it: white letters anti-aliased against black (every lettering dot has equal red, green and
blue: no parchment shows through) and a soft black glow around them (parchment * (1 - s), s falling from about 0.85 next to a
letter to 0 five dots away). A new card is made from these six stiles alone:
- the parchment: every dot that some stile has more than four dots away from its lettering, the value most of those stiles agree
  on; of the dots every stile covers, those under a light glow in one stile read through it (the dot / (1 - its glow), kept
  when near the clean dots around it), the rest (the middle of the title band, the word "Chapter") filled from their neighbours
  (the new lettering and its glow cover them);
- the "Chapter N" line: chapter N's own line from stile N (3 or 4: a two-line card), moved down to the one-line cards' place
  (the baseline of stiles 2 and 5, row 37);
- the title: letters cut from the S1 titles (WORDS: our own list of where each word lies and where its letters part; the parting
  line between two letters is found on the disc's pixels as the darkest path near our slanted line), set on the one-line cards'
  baseline (row 69) and centred as theirs are (the ink's middle at x 143.5); spaced as S1's own letters stand (each letter as
  close to the last as its solid dots allow, touching at the nearest row as most of S1's pairs do; 6 clear columns at a word
  space; a little more room around v and after T: EXTRA_GAP);
- the glow: made again around the whole new lettering by our model (GLOW_LUT, fitted to the six cards: a blur of the lettering
  looked up in a table), so the letters' glows join as the originals' do.
Capital U and P are on no S1 card. P is S1's R without its leg (CONSTRUCTED). U is one of U_SHAPES, for the owner to choose
(16 Dec 2026): S1's lowercase u made as tall as the capitals and three columns wider (u_tall, the default until then), S1's n
turned 180 degrees and made a capital (n_turned), or our own drawing (drawn, U_DRAWN).
Checked by tools/sync/test_chapter_cards.py: the six English cards made again from the parchment, their own lettering and the glow
model come out 85-91 % of dots the same and 98-99 % within 3 steps of 31.

Nothing of the disc is in the repository: the stiles are made when the build runs, from the player's disc."""
import os, sys, struct, argparse, hashlib
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for _p in (os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc'), os.path.join(ROOT, 'tools', 'data')):
    if _p not in sys.path: sys.path.insert(0, _p)

NAME, FILE_ID = 'STTL1.SPR', 0x132                  # Scenario 1's directory index of the cards' file
W, H = 288, 96                                      # a stile
STILE = W * H * 2                                   # 0xD800 bytes
BLOCKS = 8                                          # block 0 the End mark (and its copies), 1-7 the cards
FILE_SIZE = STILE * BLOCKS                          # 442,368 bytes
END_W = END_H = 48                                  # the End mark: block 0's first 0x1200 bytes
END_BYTES = END_W * END_H * 2
STTL1_SHA1 = '3701c0d3b9896656d987ff26dcbc7ba95b53c13e'   # the US S1 disc's file (MK-81383 V1.001)
ENGLISH = range(1, 7)                               # the US S1 disc's English cards (stile 7: a Japanese advertisement)
CARDS = {3: 'Uninvited Guests', 4: 'The Plans of Traitors'}   # the owner's titles (SYC1 "A)", 16 Dec 2026)

# the screen as the card routine draws it (sc_title_card: VDP1's local origin is the 320 x 240 screen's centre; a TV shows lines
# 8-231): the stile's top-left and the End mark's top-left in a 320 x 224 picture of the shown lines
SCREEN_W, SCREEN_H = 320, 224
STILE_AT = (160 - W // 2, 120 - 16 - H // 2 - 8)                 # (16, 48)
END_AT = (160 - END_W // 2, 120 + 64 - END_H // 2 - 8)           # (136, 152)

# ---- our measurements of the S1 cards (positions and fitted numbers only) --------------------------------------------------------
INNER = (4, 92, 12, 276)                            # rows y0..y1-1, columns x0..x1-1 where lettering can be (inside the burnt edge)
FILL_MIN = 4                                        # a lettering dot: grey, at least 4 of 31 (darker grey dots are the black core)
CLEAN_R2 = 25                                       # a stile's dot is clean parchment when no lettering dot is within distance 5
SLANT = 0.27                                        # the italic: dots to the right per row up (fitted on the six cards)
ONE_LINE_CHAPTER_BASE = 37                          # the "Chapter N" line's baseline on the one-line cards (stiles 2 and 5)
ONE_LINE_TITLE_BASE = 69                            # their title's baseline
INK_MIDDLE2 = 287                                   # a line's leftmost + rightmost ink column (every card centres on 143.5)
LETTER_GAP = 0                                      # clear columns between two letters' solid dots where they come closest
WORD_GAP = 6                                        # the same between two words (S1: "Tower Ruins" 7, "Ruins of" 6)
# the "Chapter N" line of a two-line card: (rows y0..y1 inclusive, its baseline, columns x0..x1 inclusive)
CHAPTER_LINE = {1: (13, 34, 28, 95, 195), 3: (12, 33, 27, 95, 195), 4: (14, 35, 28, 95, 195)}
# the glow: s = GLOW_LUT at (blur(max(F over the dot and its four neighbours), sigma 1.5) * 32), F = lettering grey / 31; fitted on
# the six cards' parchment dots near their lettering (the median s of each step; tools/sync/test_chapter_cards.py checks the fit)
GLOW_SIGMA = 1.5
GLOW_LUT = (0.0, 0.17, 0.279, 0.362, 0.459, 0.532, 0.596, 0.652, 0.702, 0.745, 0.78, 0.81, 0.845, 0.872, 0.889, 0.895, 0.918,
            0.918, 0.918, 0.937, 0.937, 0.937, 0.937, 0.937, 0.937, 0.937, 0.937, 0.937, 0.937, 0.937, 0.937, 0.937)

# the source words: name -> (stile, letters, baseline, top row, bottom row, the cuts' columns at the baseline: one before each letter
# and one after the last). Each cut is our slanted line (SLANT); the parting used is the darkest path within CUT_FREEDOM of it.
WORDS = {
    'Tower': (5, 'Tower', 69, 55, 75, [30, [(55, 44), (60, 42)], 54, 68, 78, 90]),
    'Ruins': (5, 'Ruins', 69, 55, 75, [93, 109, 121, 126, 136, 145]),
    'of': (5, 'of', 69, 55, 75, [149, 158, 168]),
    'Lookover': (5, 'L', 69, 55, 75, [173, 184]),            # the L only: its stem's top for U_SHAPES' n_turned
    'Railway': (2, 'Railway', 69, 55, 76, [185, 201, 211, 216, 221, 235, 245, 259]),
    'Revolt': (4, 'Revolt', 60, 46, 63, [89, 105, 113, 122, 131, 137, 145]),
    'the': (4, 'the', 60, 46, 63, [172, 178, 189, 199]),
    'Guardian': (3, 'Guardian', 75, 61, 80, [20, 34, 45, 56, 62, 76, 82, 94, 106]),
}
# which source letters each letter (or run of letters) of a title is: text -> (word name, index of its first letter); a run is
# set as it stands in its word (the titles' "of" is Scenario 1's own "of")
PICK = {
    'of': ('of', 0),
    'T': ('Tower', 0), 'o': ('Tower', 1), 'e': ('Tower', 3), 'r': ('Tower', 4),
    'u': ('Ruins', 1), 'i': ('Ruins', 2), 'n': ('Ruins', 3), 's': ('Ruins', 4),
    'a': ('Railway', 1), 'l': ('Railway', 3),
    'v': ('Revolt', 2), 't': ('Revolt', 5),
    'h': ('the', 1),
    'G': ('Guardian', 0), 'd': ('Guardian', 4),
}
CUT_FREEDOM = 2
CUT_STRAY = 0.25                                    # the cost of a column away from the line, against a lettering dot's grey / 31


# ---- the disc ----------------------------------------------------------------------------------------------------------------------
def read_sttl1(disc=None):
    """the bytes of STTL1.SPR (file 0x132) of the S1 disc: DISC (an image's .cue or track 1, or an installed folder) or the project's
    / player's S1 (tools/text/x5lib.DISCS, SF3_DISCS); ValueError if it isn't the US S1's cards"""
    import x5lib
    path = x5lib.track1(disc) if disc else x5lib.DISCS[x5lib.original('S1')]
    iso, files = x5lib.disc_files(path)
    hit = [e for e in files if e['name'] == NAME]
    if not hit: raise ValueError(f'{path}: no {NAME} (not a Shining Force III Scenario 1 disc)')
    e = hit[0]
    if e.get('dirindex') != FILE_ID:
        raise ValueError(f'{path}: {NAME} is file {e.get("dirindex")!r}, not {FILE_ID:#x} (not the US Scenario 1 disc)')
    data = iso.read(e['lba'], e['size'])
    check_sttl1(data)
    return data


def check_sttl1(data):
    """ValueError unless DATA is the US Scenario 1 disc's STTL1.SPR (our WORDS positions are measured on exactly that file: the
    Japanese disc's file has the same size and place, with Japanese lettering)"""
    if len(data) != FILE_SIZE: raise ValueError(f'{NAME} is {len(data):,} bytes, not {FILE_SIZE:,}')
    if hashlib.sha1(data).hexdigest() != STTL1_SHA1:
        raise ValueError(f'{NAME} is not the US Scenario 1 disc\'s (its English cards are what the new cards are cut from)')
    st = stiles(data)
    for k in ENGLISH:
        if any(not (v & 0x8000) for row in st[k] for v in row):
            raise ValueError(f'{NAME} stile {k} has transparent dots (not a chapter card)')
    for name, (k, letters, base, y0, y1, cuts) in WORDS.items():
        g = grey_layer(st[k])
        x0, x1 = at_base(cuts[0]), min(W, at_base(cuts[-1]) + 6)
        ink = sum(1 for y in range(y0, y1 + 1) for x in range(x0, x1) if g[y][x] >= 16)
        if ink < 6 * len(letters):
            raise ValueError(f'{NAME} stile {k} has no lettering where "{letters}" is on the US Scenario 1 disc')


def stiles(data):
    """{block: rows of 16-bit words} for blocks 1-7 (288 x 96)"""
    out = {}
    for n in range(1, BLOCKS):
        w = struct.unpack_from(f'>{W * H}H', data, n * STILE)
        out[n] = [list(w[y * W:(y + 1) * W]) for y in range(H)]
    return out


def end_mark(data):
    """the End mark's 48 x 48 words (block 0, offset 0)"""
    w = struct.unpack_from(f'>{END_W * END_H}H', data, 0)
    return [list(w[y * END_W:(y + 1) * END_W]) for y in range(END_H)]


def stile_bytes(rows):
    return struct.pack(f'>{W * H}H', *[v for row in rows for v in row])


# ---- pixels ----------------------------------------------------------------------------------------------------------------------
def rgb(v): return v & 31, (v >> 5) & 31, (v >> 10) & 31


def word(r, g, b): return 0x8000 | b << 10 | g << 5 | r


def inner(y, x): return INNER[0] <= y < INNER[1] and INNER[2] <= x < INNER[3]


def grey_layer(rows):
    """the lettering of a stile: [y][x] = its grey (0-31) where the dot is grey inside INNER, else -1"""
    out = [[-1] * W for _ in range(H)]
    for y in range(INNER[0], INNER[1]):
        r_ = rows[y]; o = out[y]
        for x in range(INNER[2], INNER[3]):
            v = r_[x]; r = v & 31
            if r == (v >> 5) & 31 == (v >> 10) & 31: o[x] = r
    return out


def disc_offsets(r2):
    r = int(r2 ** 0.5) + 1
    return [(dy, dx) for dy in range(-r, r + 1) for dx in range(-r, r + 1) if dy * dy + dx * dx < r2]


def dilate(mask, offs):
    out = [[False] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            if not mask[y][x]: continue
            for dy, dx in offs:
                yy, xx = y + dy, x + dx
                if 0 <= yy < H and 0 <= xx < W: out[yy][xx] = True
    return out


def blur(a, sigma):
    """a separable Gaussian blur of a [y][x] float grid (zero outside)"""
    import math
    r = int(math.ceil(sigma * 3))
    k = [math.exp(-i * i / (2 * sigma * sigma)) for i in range(-r, r + 1)]
    s = sum(k); k = [v / s for v in k]
    tmp = [[0.0] * W for _ in range(H)]
    for y in range(H):
        row = a[y]; t = tmp[y]
        for x in range(W):
            acc = 0.0
            for i, kv in enumerate(k):
                xx = x + i - r
                if 0 <= xx < W: acc += kv * row[xx]
            t[x] = acc
    out = [[0.0] * W for _ in range(H)]
    for y in range(H):
        o = out[y]
        for i, kv in enumerate(k):
            yy = y + i - r
            if not 0 <= yy < H: continue
            t = tmp[yy]
            for x in range(W): o[x] += kv * t[x]
    return out


def glow(fill):
    """s ([y][x], 0-1) around lettering of coverage FILL ([y][x] 0-1): the cards' glow model"""
    m = [[0.0] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            v = fill[y][x]
            for dy, dx in ((-1, 0), (1, 0), (0, -1), (0, 1)):
                yy, xx = y + dy, x + dx
                if 0 <= yy < H and 0 <= xx < W and fill[yy][xx] > v: v = fill[yy][xx]
            m[y][x] = v
    b = blur(m, GLOW_SIGMA)
    n = len(GLOW_LUT)
    out = [[0.0] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            t = b[y][x] * n - 0.5
            if t <= 0: s = GLOW_LUT[0] if t < -0.49 else GLOW_LUT[0]
            elif t >= n - 1: s = GLOW_LUT[-1]
            else:
                i = int(t); f = t - i
                s = GLOW_LUT[i] * (1 - f) + GLOW_LUT[i + 1] * f
            out[y][x] = s
    return out


# ---- the parchment ---------------------------------------------------------------------------------------------------------------
def parchment(st):
    """the cards' parchment without lettering -> (rows of words, known [y][x]): each dot the value most of the stiles that are clean
    there agree on (ties: the lowest value; known True); dots no stile shows clean read through a light glow (unshadow; known
    None) or filled from their neighbours (known False)"""
    offs = disc_offsets(CLEAN_R2)
    near = {}; grey = {}
    for k in ENGLISH:
        grey[k] = grey_layer(st[k])
        near[k] = dilate([[v >= FILL_MIN for v in row] for row in grey[k]], offs)
    B = [[0] * W for _ in range(H)]
    known = [[False] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            vals = [st[k][y][x] for k in ENGLISH if not near[k][y][x]]
            if vals:
                c = Counter(vals)
                B[y][x] = min(c, key=lambda v: (-c[v], v)); known[y][x] = True
    unshadow(st, grey, B, known)
    fill_unknown(B, known)
    return B, known


DESHADOW_MAX = 0.35                                 # a dot under at most this much of a stile's glow is read through it
DESHADOW_OFF = 4                                    # ... when it comes within 4 steps (each colour) of the clean dots around it


def unshadow(st, grey, B, known):
    """the dots no stile shows clean, read through the glow where one stile's is light: the stile's dot / (1 - its glow by our
    model), from the stile whose glow there is lightest (at most DESHADOW_MAX; S1's own known dots read so are off by about one
    step of 31 at s < 0.4, two at 0.4-0.6). The dots set are not marked known (fill_unknown leaves them)"""
    todo = [(y, x) for y in range(H) for x in range(W) if not known[y][x]]
    if not todo: return []
    s = {k: glow([[max(0, v) / 31.0 for v in row] for row in grey[k]]) for k in ENGLISH}
    done = []
    for y, x in todo:
        best = None
        for k in ENGLISH:
            if grey[k][y][x] >= 0: continue
            if s[k][y][x] <= DESHADOW_MAX and (best is None or s[k][y][x] < s[best][y][x]): best = k
        if best is None: continue
        f = 1.0 - s[best][y][x]
        est = [min(31, int(c / f + 0.5)) for c in rgb(st[best][y][x])]
        near_clean = [rgb(B[yy][xx]) for yy in range(y - 4, y + 5) for xx in range(x - 4, x + 5)
                      if 0 <= yy < H and 0 <= xx < W and known[yy][xx] is True]
        if not near_clean: continue
        mean = [sum(c[i] for c in near_clean) / len(near_clean) for i in range(3)]
        if any(abs(est[i] - mean[i]) > DESHADOW_OFF for i in range(3)): continue    # a glow our model misses (an i's dot)
        B[y][x] = word(*est)
        done.append((y, x))
    for y, x in done: known[y][x] = None             # read through a glow: kept by fill_unknown, not counted as clean
    return done


def fill_unknown(B, known):
    """fill the dots no stile shows clean: each round, every unknown dot with known neighbours (8) takes their mean colour, until
    none is left (the middle of the title band and of the word "Chapter": the new lettering and its glow cover them)"""
    have = [[v is not False for v in row] for row in known]
    todo = [(y, x) for y in range(H) for x in range(W) if not have[y][x]]
    while todo:
        done = []
        for y, x in todo:
            acc = [0, 0, 0]; n = 0
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    yy, xx = y + dy, x + dx
                    if (dy or dx) and 0 <= yy < H and 0 <= xx < W and have[yy][xx]:
                        r, g, b = rgb(B[yy][xx]); acc[0] += r; acc[1] += g; acc[2] += b; n += 1
            if n >= 2: done.append((y, x, word(*[(a + n // 2) // n for a in acc])))
        if not done:                                # isolated: take any neighbour
            done = [(y, x, B[y][x]) for y, x in todo]
        for y, x, v in done:
            B[y][x] = v; have[y][x] = True
        todo = [(y, x) for y, x in todo if not have[y][x]]


# ---- letters -----------------------------------------------------------------------------------------------------------------------
def cut_path(g, y0, y1, c, base):
    """{row: column} of the parting at baseline column C: the column x where dots x-1 and x part, along our slanted line, moved at
    most CUT_FREEDOM to the darkest path (one column a row at most)"""
    rows = list(range(y0, y1 + 1))
    INF = float('inf')
    def ideal(y): return c + SLANT * (base - y)
    cost = []; back = []
    for i, y in enumerate(rows):
        lo = int(round(ideal(y))) - CUT_FREEDOM
        cand = list(range(lo, lo + 2 * CUT_FREEDOM + 1))
        def here(x):
            a = max(0, g[y][x - 1]) if 0 < x <= W else 0
            b = max(0, g[y][x]) if 0 <= x < W else 0
            return (a + b) / 31.0 + CUT_STRAY * abs(x - ideal(y))
        if i == 0:
            cost.append({x: here(x) for x in cand}); back.append({})
            continue
        cc = {}; bb = {}
        for x in cand:
            best = INF; bx = None
            for px in (x - 1, x, x + 1):
                v = cost[-1].get(px, INF)
                if v < best or (v == best and bx is not None and abs(px - x) < abs(bx - x)): best, bx = v, px
            cc[x] = best + here(x); bb[x] = bx
        cost.append(cc); back.append(bb)
    x = min(cost[-1], key=lambda v: (cost[-1][v], abs(v - ideal(rows[-1]))))
    path = {}
    for i in range(len(rows) - 1, -1, -1):
        path[rows[i]] = x
        if i: x = back[i][x]
    return path


class Glyph:
    """a letter's lettering dots {(row - baseline, column - left cut): grey} and its advance (the next cut - this one)"""
    def __init__(self, dots, advance, name=''):
        self.dots, self.advance, self.name = dots, advance, name

    def solid(self, at=16):
        return {p for p, v in self.dots.items() if v >= at}


def cut_spec(g, y0, y1, c, base):
    """the parting for a cut of WORDS: a column (one slanted line) or [(first row, column), ...] (a line for each stretch of rows,
    from its first row to the next one's: where a letter reaches over its neighbour, as the T's bar over the o)"""
    if isinstance(c, int): return cut_path(g, y0, y1, c, base)
    path = {}
    for j, (r0, cj) in enumerate(c):
        r1 = c[j + 1][0] - 1 if j + 1 < len(c) else y1
        path.update(cut_path(g, max(y0, r0), r1, cj, base))
    return path


def at_base(c):
    """a cut's column at the baseline (its last stretch's)"""
    return c if isinstance(c, int) else c[-1][1]


def cut_word(st, name):
    """the letters of source word NAME -> [Glyph]"""
    k, letters, base, y0, y1, cuts = WORDS[name]
    g = grey_layer(st[k])
    paths = [cut_spec(g, y0, y1, c, base) for c in cuts]
    cuts = [at_base(c) for c in cuts]
    out = []
    for i, ch in enumerate(letters):
        L, R = paths[i], paths[i + 1]; c0 = cuts[i]
        dots = {}
        for y in range(y0, y1 + 1):
            for x in range(L[y], R[y]):
                if 0 <= x < W and g[y][x] >= 0 and lettering(g, y, x): dots[(y - base, x - c0)] = g[y][x]
        out.append(Glyph(dots, cuts[i + 1] - c0, f'{name}[{i}]={ch}'))
    return out


def lettering(g, y, x):
    """a grey dot that belongs to the lettering: a lettering dot, or a dark one touching one (the black core)"""
    if g[y][x] >= FILL_MIN: return True
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            yy, xx = y + dy, x + dx
            if 0 <= yy < H and 0 <= xx < W and g[yy][xx] >= FILL_MIN: return True
    return False


def join(parts, name=''):
    """the glyphs PARTS as they stand together in their word: one Glyph"""
    dots = {}; pen = 0
    for p in parts:
        for (dy, dx), v in p.dots.items(): dots[(dy, pen + dx)] = v
        pen += p.advance
    return Glyph(dots, pen, name)


def glyphs(st, u_shape=None):
    """{text: Glyph} for every letter or run PICK names, plus the CONSTRUCTED capitals and the U of U_SHAPES[u_shape or
    U_SHAPE]"""
    words = {}
    out = {}
    for text, (name, i) in PICK.items():
        if name not in words: words[name] = cut_word(st, name)
        out[text] = join(words[name][i:i + len(text)], f'{name}[{i}:{i + len(text)}]')
    for ch, (make, src) in CONSTRUCTED.items():
        name, i = src
        if name not in words: words[name] = cut_word(st, name)
        out[ch] = make(words[name][i])
    shape = u_shape or U_SHAPE
    if shape not in U_SHAPES: raise ValueError(f'no U shape {shape!r} (one of {", ".join(U_SHAPES)})')
    make, srcs = U_SHAPES[shape]
    for name, i in srcs:
        if name not in words: words[name] = cut_word(st, name)
    out['U'] = make(*[words[name][i] for name, i in srcs])
    return out


# ---- the capitals no S1 card has (U, P): made from S1's own letters ------------------------------------------------------------
def leg_off(r, rows=4):
    """P from R: the R with its leg taken off. In the bottom ROWS + 1 rows (the leg's, below the bowl's join with the stem) only
    the stem stays: each row's first run of solid dots and one dot of its edge after it"""
    dots = {}
    for (dy, dx), v in r.dots.items():
        if dy < -rows: dots[(dy, dx)] = v
    for dy in range(-rows, 1):
        row = sorted(dx for (y, dx) in r.dots if y == dy)
        if not row: continue
        solid = [dx for dx in row if r.dots[(dy, dx)] >= 16]
        if not solid: continue
        end = solid[0]
        while end + 1 in solid: end += 1
        for dx in row:
            if dx <= end + 1: dots[(dy, dx)] = r.dots[(dy, dx)]
    return Glyph(dots, r.advance, 'P = R without its leg')


U_WIDER = 3                                         # U: the tall u this many columns wider (else it reads as "ll")


def tall(u, add=4, keep_top=2):
    """U from u: the lowercase u made as tall as the capitals (ADD rows more: S1's capitals stand 13 rows, its x-height 9). Its top
    KEEP_TOP rows (the serifs) move up by ADD rows (and right by the italic's slant over them); the rows between repeat the stems' first
    row below the serifs, each moved right by the slant over its height; the bowl and the foot stay as they are"""
    top = min(dy for dy, dx in u.dots)
    first = top + keep_top                          # the first row below the serifs
    dots = {}
    for (dy, dx), v in u.dots.items():
        if dy >= first: dots[(dy, dx)] = v
        else: dots[(dy - add, dx + int(round(SLANT * add)))] = v
    base_row = {dx: v for (dy, dx), v in u.dots.items() if dy == first}
    for k in range(1, add + 1):
        sh = int(round(SLANT * k))
        for dx, v in base_row.items(): dots[(first - k, dx + sh)] = v
    return widen(Glyph(dots, u.advance, 'U = u made tall'), U_WIDER)


def solid_runs(g, dy, at=16):
    """[[first, last] column] of each run of solid dots (at least AT) in row DY of G"""
    runs = []
    for dx in sorted(dx for (y, dx), v in g.dots.items() if y == dy and v >= at):
        if runs and dx == runs[-1][1] + 1: runs[-1][1] = dx
        else: runs.append([dx, dx])
    return runs


def widen(g, n=1, at=-4, bowl=False):
    """G made N columns wider through its counter: the counter's middle found in row AT (between the first two runs of solid
    dots), followed up and down the italic's slant; each row's dots from there on move right by N, the new columns taking the
    darker of their two neighbours (black in the counter, the letter in the bowl). BOWL: in the rows where nothing dark lies
    between the two stems (the bowl's join, however thin) the new columns take the lighter one, so the join stays whole"""
    runs = solid_runs(g, at)
    if len(runs) < 2: return g
    mid = (runs[0][1] + runs[1][0] + 1) // 2
    dots = {}
    for (dy, dx), v in g.dots.items():
        split = mid + int(round(SLANT * (at - dy)))
        dots[(dy, dx + n if dx >= split else dx)] = v
    for dy in {dy for dy, dx in g.dots}:
        split = mid + int(round(SLANT * (at - dy)))
        a, b = g.dots.get((dy, split - 1)), g.dots.get((dy, split))
        if a is not None and b is not None:
            r = solid_runs(g, dy)
            join = bowl and (len(r) < 2 or all(g.dots.get((dy, x), 0) >= 8 for x in range(r[0][1] + 1, r[1][0])))
            for k in range(n): dots[(dy, split + k)] = max(a, b) if join else min(a, b)
    return Glyph(dots, g.advance + n, g.name + f', {n} wider')


def turned(g):
    """G turned 180 degrees in its own box (its rows from the top to the baseline; the italic's slant stays the same way)"""
    d = {(dy, dx): v for (dy, dx), v in g.dots.items() if dy <= 0}
    top = min(dy for dy, dx in d)
    xs = [dx for dy, dx in d]; s = min(xs) + max(xs)
    return Glyph({(top - dy, s - dx): v for (dy, dx), v in d.items()}, g.advance, g.name + ' turned')


def stretch(g, add=4, keep_top=2):
    """G made ADD rows taller: its top KEEP_TOP rows move up by ADD rows (and right by the italic's slant over them); the rows
    between repeat its first row below them, each moved right by the slant over its height (as tall())"""
    top = min(dy for dy, dx in g.dots)
    first = top + keep_top
    dots = {}
    for (dy, dx), v in g.dots.items():
        if dy >= first: dots[(dy, dx)] = v
        else: dots[(dy - add, dx + int(round(SLANT * add)))] = v
    base_row = {dx: v for (dy, dx), v in g.dots.items() if dy == first}
    for k in range(1, add + 1):
        sh = int(round(SLANT * k))
        for dx, v in base_row.items(): dots[(first - k, dx + sh)] = v
    return Glyph(dots, g.advance, g.name + ' tall')


def capital_serif(g, cap, rows=2):
    """G with its left stem's top ROWS rows replaced by those of the capital CAP's stem (S1's L), lined up on the stems' left
    edge in the row below them"""
    top = min(dy for dy, dx in g.dots); ctop = min(dy for dy, dx in cap.dots)
    runs = solid_runs(g, top + rows)
    left = runs[0][0]; mid = (runs[0][1] + runs[1][0] + 1) // 2
    cleft = solid_runs(cap, ctop + rows)[0][0]
    dots = {(dy, dx): v for (dy, dx), v in g.dots.items()
            if not (dy < top + rows and dx < mid + int(round(SLANT * (top + rows - dy))))}
    for (dy, dx), v in cap.dots.items():
        if dy < ctop + rows: dots[(top + dy - ctop, dx - cleft + left)] = v
    return Glyph(dots, g.advance, g.name + ", L's stem top")


def n_turned(n, cap):
    """U from n (candidate for the owner, 16 Dec 2026): S1's n turned 180 degrees (its arch the U's foot), made as tall as the
    capitals, U_WIDER columns wider (keeping the foot's join whole), its left stem topped as S1's capitals' (the L's)"""
    g = widen(stretch(turned(n)), U_WIDER, bowl=True)
    return capital_serif(Glyph(g.dots, g.advance, 'U = n turned'), cap)


# our own U, drawn for these cards (helper sycc, 16 Dec 2026): an outline in S1's capitals' weights (a left stem of about 3.5
# dots as the G's and C's curves, a right stem of 2.5, a bowl of about 1.5 at its foot as the G's, a short outstroke at the
# baseline, flat top serifs), leaned by SLANT and drawn with anti-aliased edges. One row each from the capitals' top (row -12)
# to the baseline; '.' no dot, '0'-'9' 'A'-'V' the white's level 0-31 (the black edge, the glow: the script's, as for S1's
# letters). Not taken from any disc
U_DRAWN = (
    '..MVVVT8.1SVVS2',
    '..9VVV7...GVU1.',
    '..HVVT....OVN..',
    '..QVVK...1VVF..',
    '.3VVVC...9VV6..',
    '.CVVV4...IVT...',
    '.KVVR....QVK...',
    '.SVVI...4VVC...',
    '6VVVA...CVV4...',
    'AVVV5...OVQ....',
    '5VVVB..FVVI....',
    '.KVVTGMVVVG....',
    '..FQVUNOVVVE...',
)
LEVELS = '0123456789ABCDEFGHIJKLMNOPQRSTUV'


def drawn_u():
    """U_DRAWN as a Glyph"""
    top = 1 - len(U_DRAWN)
    dots = {(top + r, c): LEVELS.index(ch) for r, row in enumerate(U_DRAWN) for c, ch in enumerate(row) if ch != '.'}
    return Glyph(dots, len(U_DRAWN[0]) - 2, 'U drawn')


CONSTRUCTED = {'P': (leg_off, ('Ruins', 0))}
# the U candidates shown to the owner (16 Dec 2026; the owner chooses): name -> (how, the source letters it takes)
U_SHAPES = {
    'u_tall': (tall, [('Ruins', 1)]),                       # S1's u made tall and U_WIDER wider (the first samples' U)
    'n_turned': (n_turned, [('Ruins', 3), ('Lookover', 0)]),  # S1's n turned, made tall, L's stem top
    'drawn': (drawn_u, []),                                 # our own drawing, U_DRAWN
}
U_SHAPE = 'drawn'                                           # (17 Dec 2026) the owner's SYC6 A: the drawn U (U_A_drawn.png)
# letters given more room (columns before, after): the v's thin right arm; the T's bar, which S1's "To" keeps 3 columns from the o
EXTRA_GAP = {'v': (1, 1), 'T': (0, 2)}


# ---- setting a line ---------------------------------------------------------------------------------------------------------------
def set_line(text, gl):
    """{(row - baseline, column): grey} of TEXT set from glyphs GL, starting at column 0. Each letter (or run) is placed as close
    to the line so far as the cards' own letters stand: LETTER_GAP clear columns between their solid dots at the closest rows
    (a row and its neighbours), WORD_GAP after a space"""
    layer = {}
    right = {}                                      # row -> the rightmost solid column so far
    runs = sorted(gl, key=len, reverse=True)
    i = 0; gap = LETTER_GAP
    while i < len(text):
        if text[i] == ' ':
            gap = WORD_GAP; i += 1; continue
        key = next(r for r in runs if text.startswith(r, i) and (len(r) == 1 or text[i:i + len(r) + 1].strip() == r
                                                                 and (i == 0 or text[i - 1] == ' ')))
        i += len(key)
        gph = gl[key]
        gap += EXTRA_GAP.get(key, (0, 0))[0]
        left = {}
        for dy, dx in gph.solid():
            if dx < left.get(dy, dx + 1): left[dy] = dx
        need = [right[dy + ey] + 1 + gap - lx for dy, lx in left.items() for ey in (-1, 0, 1) if dy + ey in right]
        pen = max(need) if need else 0
        for (dy, dx), v in gph.dots.items():
            p = (dy, pen + dx)
            if p not in layer or v > layer[p]: layer[p] = v
        for dy, dx in gph.solid():
            if pen + dx > right.get(dy, -10 ** 6): right[dy] = pen + dx
        gap = LETTER_GAP + EXTRA_GAP.get(key, (0, 0))[1]
    return layer


def centre(layer, base):
    """LAYER placed on BASE with its ink's middle on the cards' (INK_MIDDLE2) -> {(y, x): grey}"""
    xs = [x for (dy, x), v in layer.items() if v >= 10]
    shift = (INK_MIDDLE2 - min(xs) - max(xs)) // 2
    return {(base + dy, x + shift): v for (dy, x), v in layer.items()}


def chapter_line(st, n):
    """chapter N's "Chapter N" line from its own stile, moved to the one-line cards' row -> {(y, x): grey}"""
    y0, y1, base, x0, x1 = CHAPTER_LINE[n]
    g = grey_layer(st[n])
    dy = ONE_LINE_CHAPTER_BASE - base
    return {(y + dy, x): g[y][x] for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if g[y][x] >= 0 and lettering(g, y, x)}


# ---- a card ------------------------------------------------------------------------------------------------------------------------
def compose(B, layer):
    """the stile: LAYER's grey dots as they are, every other dot the parchment B darkened by the glow of LAYER"""
    fill = [[0.0] * W for _ in range(H)]
    for (y, x), v in layer.items():
        if 0 <= y < H and 0 <= x < W: fill[y][x] = v / 31.0
    s = glow(fill)
    out = []
    for y in range(H):
        row = []
        for x in range(W):
            v = layer.get((y, x))
            if v is not None:
                row.append(word(v, v, v))
            else:
                k = 1.0 - s[y][x]
                r, g, b = rgb(B[y][x])
                row.append(word(int(r * k + 0.5), int(g * k + 0.5), int(b * k + 0.5)))
        out.append(row)
    return out


def make_cards(data, u_shape=None):
    """{chapter: stile bytes (0xD800)} for CARDS from the bytes of the US S1 disc's STTL1.SPR (U: U_SHAPES[u_shape or U_SHAPE])"""
    check_sttl1(data)
    st = stiles(data)
    B, _ = parchment(st)
    gl = glyphs(st, u_shape)
    out = {}
    for n, title in CARDS.items():
        layer = chapter_line(st, n)
        for p, v in centre(set_line(title, gl), ONE_LINE_TITLE_BASE).items():
            if p not in layer or v > layer[p]: layer[p] = v
        out[n] = stile_bytes(compose(B, layer))
    return out


# ---- pictures (previews) -------------------------------------------------------------------------------------------------------------
def to_rgb8(v):
    r, g, b = rgb(v)
    return (r * 255 // 31, g * 255 // 31, b * 255 // 31)


def screen(stile, end=None):
    """the 320 x 224 picture the card routine shows: STILE (bytes) on black, with END (the End mark's rows) below it when given"""
    pic = [[(0, 0, 0)] * SCREEN_W for _ in range(SCREEN_H)]
    w = struct.unpack(f'>{W * H}H', stile)
    for y in range(H):
        for x in range(W): pic[STILE_AT[1] + y][STILE_AT[0] + x] = to_rgb8(w[y * W + x])
    if end:
        for y in range(END_H):
            for x in range(END_W): pic[END_AT[1] + y][END_AT[0] + x] = to_rgb8(end[y][x])
    return pic


def write_png(path, pic):
    import pngio
    pngio.write(path, len(pic[0]), len(pic), [p for row in pic for p in row])


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--disc', help='the S1 disc (an image .cue or track 1); default the project\'s / SF3_DISCS\' S1')
    ap.add_argument('--out', default='.', help='folder for STTL1_CH<n>.BIN (one stile each, 0xD800 bytes)')
    ap.add_argument('--png', action='store_true', help='also write each card and its End form as the game shows them (PNG)')
    ap.add_argument('--u', choices=sorted(U_SHAPES), default=U_SHAPE, help=f'the capital U (default {U_SHAPE})')
    a = ap.parse_args()
    try: data = read_sttl1(a.disc)
    except (OSError, ValueError) as e: sys.exit(f'chapter_cards: {e}')
    cards = make_cards(data, a.u)
    os.makedirs(a.out, exist_ok=True)
    end = end_mark(data)
    for n, b in cards.items():
        p = os.path.join(a.out, f'STTL1_CH{n}.BIN')
        with open(p, 'wb') as f: f.write(b)
        print(f'chapter {n} "{CARDS[n]}": {p} ({len(b):,} bytes)')
        if a.png:
            write_png(os.path.join(a.out, f'STTL1_CH{n}.png'), screen(b))
            write_png(os.path.join(a.out, f'STTL1_CH{n}_end.png'), screen(b, end))


if __name__ == '__main__':
    main()
