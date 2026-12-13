"""The Earth element icon: a 16 x 16 icon made at build time, nothing of any disc or other game's art in the repository.

A STAND-IN FOR NOW (13 Dec 2026, the owner: "the brown Mithril is good as an Earth standin for now"; candidate C1 of
Work/runs/earth_icon_candidates.png). The recipe every build uses (the player's own Scenario 3 disc is read; only the numbers
are here):
    1. S3's X011.BIN u32 at ITEM_ICON_TABLE + 4 * 101 is the byte offset of item 101's (Mithril, a grey ore lump) icon in S3's
       ITEM_CG.DAT: a word-LZSS 24 x 24 picture of X003's colours;
    2. its drop shadow (index 208) is dropped; its greys become stone browns by the largest channel of the colour (>= 240 -> X003
       index 7, >= 190 -> 137, >= 150 -> 138, >= 68 -> 139, else 140: C_RAMP, each looked up in X003's table);
    3. its drawn box (15 x 16) is centred in 16 x 16;
    4. the outer pixels (an opaque pixel with a clear 4-neighbour or on the square's border) become index 75 (104, 48, 0).
Only colours of X003's own table are used (7, 75, 137-140), so there are no added colours: make() returns (icon, []). With no
Scenario 3 ITEM_CG.DAT / X011.BIN (no S3 disc) make() gives (None, reason) and the build keeps the word "Erth".

The earlier route (24 Nov 2026, the owner's choice "E1 rotsprite"; OPEN_ISSUES O61) is kept but used ONLY when the builder is
explicitly given the earth_tile setting (SF3_EARTH_TILE, which the setting sets, or make's `tile` argument): two inputs,
    - Scenario 1's Ice crystal (icon 1 of S1's X017.BIN element icons), read from the player's S1 disc;
    - the Negate tile, a 24 x 24 PNG of another game's art that the project owner supplies (a build input, never in the
      repository): the file `earth_icon_base_blue.png`. It is NOT searched for in the Work folder any more, so a developer's
      build matches a setup's by default.
Its recipe:
    1. the tile's six cloudy blues become earth browns (72,72,192 -> S1's index 72; the four lighter ones -> four added light
       browns by brightness); the gold frame (S1 index 91), the brown (93), the olive ground (an added colour) and the black
       (S1's 16,16,16, index 102) keep their colours;
    2. the tile is scaled 24 -> 9 pixels (the dominant colour of each block, the gold and cloud browns weighing 1.5);
    3. the Ice crystal is recoloured by its brightness into the ramp [S1 74, S1 72, B1, B2, B3];
    4. both are enlarged x8 (Scale2x three times), the tile turned 45 degrees clockwise, the crystal turned 30 degrees clockwise
       and scaled to fit 16 x 16, the tile laid over the crystal centred on the crystal's centroid, the crop centred on the
       crystal's bounding box, and the result reduced by the dominant colour of each 8 x 8 block (RotSprite);
The added colours are written to colour RAM when X003 draws an icon (text_icons.h ICON_EXTRA), at indices whose entries in X003's
table are black and unused; the tile route's `make()` checks that, and gives up (-> None) when they are not.
"""
import os, sys, math, struct

TILE_NAME = 'earth_icon_base_blue.png'
ENV = 'SF3_EARTH_TILE'

# S1's own indices (X003's 224-colour table, the same on S1 and S3)
S1_BROWN, S1_BROWN_DK, S1_GOLD, S1_BROWN_MID, S1_BLACK = 72, 74, 91, 93, 102
# the added colours: CRAM indices (zero in X003's table) and their RGB
OL, B1, B2, B3, B4 = 213, 214, 215, 216, 217
ADDED = {OL: (96, 80, 0), B1: (192, 136, 72), B2: (216, 168, 104), B3: (236, 204, 152), B4: (250, 236, 200)}
KEEP = {(0, 0, 0): S1_BLACK, (224, 192, 64): S1_GOLD, (136, 96, 32): S1_BROWN_MID, (96, 80, 0): OL}
BLUE = {(72, 72, 192): S1_BROWN, (88, 88, 224): B1, (112, 112, 248): B2, (144, 144, 248): B2, (184, 184, 248): B3,
        (216, 216, 248): B4}
CRYSTAL_RAMP = [S1_BROWN_DK, S1_BROWN, B1, B2, B3]
THETA_N, THETA_C, SIDE = 45, 30, 9
CW = 1                                                  # +1 clockwise on screen
TABLE_AT = 0x4780                                       # X003.BIN: the 224-colour table (15-bit words)


def work_dir():
    w = os.environ.get('SF3_WORK')
    if w: return w
    here = os.path.dirname(os.path.abspath(__file__))
    return os.path.normpath(os.path.join(here, '..', '..', '..', '..', 'Work'))


def tile_path(explicit=None):
    """the Negate tile's path: EXPLICIT, else the SF3_EARTH_TILE variable (the builder's earth_tile setting sets it); None if no
    file (13 Dec 2026: the Work folder's user_art is no longer searched: by default every build uses the C1 recipe)"""
    for p in (explicit, os.environ.get(ENV)):
        if p and os.path.isfile(p): return p
    return None


def table_rgb(x003):
    """X003.BIN's colour table -> [rgb tuple per index] (5 bits a channel, <<3), and the raw words"""
    w = [struct.unpack_from('>H', x003, TABLE_AT + 2 * i)[0] for i in range(224)]
    return [((v & 31) << 3, ((v >> 5) & 31) << 3, ((v >> 10) & 31) << 3) for v in w], w


def rgb555(c): return 0x8000 | ((c[2] >> 3) << 10) | ((c[1] >> 3) << 5) | (c[0] >> 3)


def lum(c): return 0.3 * c[0] + 0.59 * c[1] + 0.11 * c[2]


# ---------------------------------------------------------------- the pieces
def tile24(path):
    """the tile's pixels -> the 24 x 24 grid of CRAM indices (pngio, so it runs under python -I without Pillow)"""
    here = os.path.dirname(os.path.abspath(__file__))
    sys.path[:0] = [os.path.join(here, '..', 'data')]
    import pngio
    w, h, px, pal = pngio.read(path)
    if (w, h) != (24, 24): raise ValueError('the Negate tile is not 24 x 24')
    if pal: px = [tuple(pal[i][:3]) + (255,) for i in px]
    g = [[0] * 24 for _ in range(24)]
    for y in range(24):
        for x in range(24):
            q = px[y * 24 + x]
            r, gg, b, a = q[0], q[1], q[2], q[3] if len(q) > 3 else 255
            if a < 128: continue
            c = (r, gg, b)
            if c in BLUE: g[y][x] = BLUE[c]
            elif c in KEEP: g[y][x] = KEEP[c]
            else: raise ValueError('the Negate tile has a colour the recipe does not know: %s' % (c,))
    return g


def crystal16(ice, rgb):
    out = [[0] * 16 for _ in range(16)]
    for y in range(16):
        for x in range(16):
            v = ice[y * 16 + x]
            if v:
                t = (lum(rgb[v]) - 40) / 210
                out[y][x] = CRYSTAL_RAMP[max(0, min(4, int(t * 4 + 0.5)))]
    return out


def downscale_mode(g, n, prefer=(S1_GOLD, S1_BROWN, B1, B2, B3, B4)):
    """dominant colour per block (n x n output from a square grid; the preferred colours weigh 1.5)"""
    m = len(g); out = [[0] * n for _ in range(n)]
    for y in range(n):
        for x in range(n):
            y0, y1 = y * m // n, max((y + 1) * m // n, y * m // n + 1)
            x0, x1 = x * m // n, max((x + 1) * m // n, x * m // n + 1)
            cnt = {}
            for yy in range(y0, y1):
                for xx in range(x0, x1):
                    v = g[yy][xx]; cnt[v] = cnt.get(v, 0) + (1.5 if v in prefer else 1)
            out[y][x] = max(cnt, key=lambda k: cnt[k])
    return out


def epx(g):
    """Scale2x"""
    h, w = len(g), len(g[0]); o = [[0] * (2 * w) for _ in range(2 * h)]
    at = lambda y, x: g[min(max(y, 0), h - 1)][min(max(x, 0), w - 1)]
    for y in range(h):
        for x in range(w):
            P = g[y][x]; A, B, C, D = at(y - 1, x), at(y, x + 1), at(y, x - 1), at(y + 1, x)
            p1 = p2 = p3 = p4 = P
            if C == A and C != D and A != B: p1 = A
            if A == B and A != C and B != D: p2 = B
            if D == C and D != B and C != A: p3 = C
            if B == D and B != A and D != C: p4 = D
            o[2 * y][2 * x], o[2 * y][2 * x + 1], o[2 * y + 1][2 * x], o[2 * y + 1][2 * x + 1] = p1, p2, p3, p4
    return o


def up8(g):
    for _ in range(3): g = epx(g)
    return g


def bbox(g):
    ys = [y for y, r in enumerate(g) if any(r)]; xs = [x for x in range(len(g[0])) if any(r[x] for r in g)]
    return (min(xs), min(ys), max(xs) + 1, max(ys) + 1) if ys else (0, 0, 0, 0)


def centroid(g):
    pts = [(x + .5, y + .5) for y, r in enumerate(g) for x, v in enumerate(r) if v]
    return sum(p[0] for p in pts) / len(pts), sum(p[1] for p in pts) / len(pts)


def rotate(g, deg, scale, size, pivot, dest):
    """nearest-neighbour rotation clockwise by DEG about PIVOT (continuous pixel coordinates), scaled, onto a SIZE square with
    the pivot at DEST"""
    h, w = len(g), len(g[0])
    px, py = pivot; dx, dy = dest
    a = math.radians(deg) * CW; c, s = math.cos(a), math.sin(a)
    o = [[0] * size for _ in range(size)]
    for y in range(size):
        for x in range(size):
            ux, uy = (x + .5 - dx) / scale, (y + .5 - dy) / scale
            sx, sy = ux * c + uy * s + px, -ux * s + uy * c + py
            ix, iy = math.floor(sx), math.floor(sy)
            if 0 <= ix < w and 0 <= iy < h: o[y][x] = g[iy][ix]
    return o


def fit_rotation(g, deg, unit, canvas=16):
    """the largest scale (steps of 0.01 from 1) at which G turned by DEG fits CANVAS icon pixels (UNIT per icon pixel)"""
    pv = centroid(g); big = canvas * unit * 3
    for k in range(60):
        f = 1.0 - 0.01 * k
        r = rotate(g, deg, f, big, pv, (big / 2, big / 2))
        x0, y0, x1, y1 = bbox(r)
        if x1 - x0 <= canvas * unit and y1 - y0 <= canvas * unit: return f
    return 0.4


def down_blocks(g, k=8):
    n = len(g) // k; out = [[0] * n for _ in range(n)]
    for y in range(n):
        for x in range(n):
            cnt = {}
            for yy in range(k):
                for xx in range(k):
                    v = g[y * k + yy][x * k + xx]; cnt[v] = cnt.get(v, 0) + 1
            out[y][x] = max(cnt, key=lambda q: (cnt[q], q != 0))
    return out


def compose(tile, crystal):
    """E1 RotSprite: -> the 16 x 16 grid (CRAM indices, 0 transparent)"""
    u, big = 8, 16 * 8 * 3
    Nu = up8(downscale_mode(tile, SIDE))
    Cu = up8(crystal)
    Nrot = rotate(Nu, THETA_N, 1.0, big, (len(Nu) / 2, len(Nu) / 2), (big / 2, big / 2))
    f = fit_rotation(Cu, THETA_C, u)
    Crot = rotate(Cu, THETA_C, f, big, centroid(Cu), (big / 2, big / 2))
    comp = [[Nrot[y][x] or Crot[y][x] for x in range(big)] for y in range(big)]
    bx = bbox(Crot)
    cx, cy = (bx[0] + bx[2]) / 2, (bx[1] + bx[3]) / 2
    ox, oy = int(round(cx - 16 * u / 2)), int(round(cy - 16 * u / 2))
    out = [[comp[y][x] if 0 <= y < big and 0 <= x < big else 0 for x in range(ox, ox + 16 * u)] for y in range(oy, oy + 16 * u)]
    return down_blocks(out, 8)


# ---------------------------------------------------------------- C1: the default (S3's Mithril item icon in earth browns)
ITEM_ICON_TABLE = 0x3AAC            # S3 X011.BIN: the item icons' byte offsets in ITEM_CG.DAT (tools/data/art.py ITEM_ICONS)
MITHRIL = 101                       # item 101, Mithril: a grey ore lump
SHADOW = 208                        # its drop shadow's index (black)
EDGE = (104, 48, 0)                 # the outer pixels (X003 index 75): the S1 icons' own-hue dark edge, as Fire's
# (the largest channel at least, X003 colour RGB the grey becomes): indices 7, 137, 138, 139, else 140's own table colour below
C_RAMP = ((240, (248, 248, 248)), (190, (224, 200, 152)), (150, (192, 160, 104)), (68, (152, 120, 72)), (0, (104, 80, 32)))


def nearest(rgb, c):
    """the X003 table entry equal to (else nearest to) RGB C (entries 1-223)"""
    return min(range(1, 224), key=lambda i: (sum((a - b) ** 2 for a, b in zip(c, rgb[i])), i))


def outline(icon, idx):
    """the icon's outer pixels (an opaque pixel with a clear 4-neighbour, or on the square's border) -> IDX"""
    out = list(icon)
    for y in range(16):
        for x in range(16):
            if not icon[y * 16 + x]: continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                xx, yy = x + dx, y + dy
                if not (0 <= xx < 16 and 0 <= yy < 16) or not icon[yy * 16 + xx]:
                    out[y * 16 + x] = idx; break
    return out


def mithril_icon(cg, x011, x003):
    """S3's ITEM_CG.DAT CG, X011.BIN X011 and X003.BIN X003 -> the C1 icon (256 X003 indices, 0 clear)"""
    here = os.path.dirname(os.path.abspath(__file__))
    sys.path[:0] = [os.path.join(here, '..', 'data')]
    import lzss
    rgb, _ = table_rgb(x003)
    off = struct.unpack_from('>I', x011, ITEM_ICON_TABLE + 4 * MITHRIL)[0]
    words, _ = lzss.decode(cg, off)
    pic = b''.join(struct.pack('>H', w) for w in words)
    if len(pic) != 576: raise ValueError('the Mithril icon is not 24 x 24')
    swap = {v: 0 if v == SHADOW or v >= 224 else nearest(rgb, next(t for lim, t in C_RAMP if max(rgb[v]) >= lim))
            for v in set(pic) - {0}}
    pts = [(p % 24, p // 24) for p in range(576) if pic[p] and swap[pic[p]]]
    x0, x1 = min(p[0] for p in pts), max(p[0] for p in pts)
    y0, y1 = min(p[1] for p in pts), max(p[1] for p in pts)
    if x1 - x0 > 15 or y1 - y0 > 15: raise ValueError('the Mithril icon does not fit 16 x 16')
    dx, dy = (16 - (x1 - x0 + 1)) // 2 - x0, (16 - (y1 - y0 + 1)) // 2 - y0
    out = [0] * 256
    for x, y in pts: out[(y + dy) * 16 + x + dx] = swap[pic[y * 24 + x]]
    return bytes(outline(out, nearest(rgb, EDGE)))


def make(ice, x003, tile=None, cg=None, x011=None):
    """the Earth icon -> (the 256 bytes, [(CRAM index, 15-bit colour word)] of the added colours it uses) or (None, reason).
    Default (C1): from S3's ITEM_CG.DAT CG and X011.BIN X011 and X003.BIN X003 (ICE, S1's Ice icon, is not used). With a tile
    (the TILE argument or the SF3_EARTH_TILE variable: the earth_tile setting): the old route from ICE, X003 and the tile."""
    p = tile_path(tile)
    if p is None:
        if not cg or not x011 or not x003: return None, 'no Scenario 3 disc ITEM_CG.DAT / X011.BIN / X003.BIN for the Earth stand-in icon'
        try: return mithril_icon(cg, x011, x003), []
        except Exception as e: return None, 'the Earth stand-in icon failed: %s' % e
    rgb, words = table_rgb(x003)
    for i in ADDED:
        if i < 224 and words[i] != 0: return None, 'colour %d is in use in X003\'s table' % i
    g = compose(tile24(p), crystal16(ice, rgb))
    flat = bytes(v for r in g for v in r)
    used = sorted(set(flat) & set(ADDED))
    return flat, [(i, rgb555(ADDED[i])) for i in used]
