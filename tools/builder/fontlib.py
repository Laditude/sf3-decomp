"""The SF3 text font drawn larger or finer: X003's glyph routine and the tracing of its shapes (standard library only).

One importable module for the builder's traced Saturn font, PC Native's font pack and a web font. It holds ALGORITHMS only:
the font bytes come in as a parameter (`load_font`, the caller's own disc), and nothing is embedded or read from a fixed
path. Plain lists and bytearrays in and out; no numpy, no Pillow.

The font: 224 glyphs (codes 32-255) of 26 bytes, a big-endian width then 12 rows of 16 bits (the bank's table at
*0x00200000, identical in every bank). `load_font` also redraws '=' (0x3D) as two 5-pixel bars, since the disc's is a
solid block; this is the one glyph not taken from the font bytes.

Every style gives, for a glyph code, an output scale s and the Message Shadow on / off, four coverage layers (0..1) on a
canvas of CW x CH source pixels, its origin (X0, Y0) relative to the glyph cell's top left, s output pixels a source pixel:
    fill    the text colour
    faint   the text colour at 7/32 (X003's outline dots)
    shadow  black
    sfaint  black at 7/32
A layer is a list of CH * s rows of CW * s floats. Styles: a nearest (X003's own texture), b corner rules, c traced,
d traced and grid-snapped, e traced with X003's faint edge and the shadow redrawn. (The pen-stroke style f of the draft
code is not ported.)
"""
import math
import struct
from bisect import bisect_left

SPS = 24                            # samples a source pixel for the smooth styles (24 = 2 x 12 = 3 x 8 = 4 x 6)
X0, Y0, CW, CH = -2, -2, 20, 18     # the canvas, in source pixels: the 16 x 14 cell at (0, 0) and a margin
FAINT = 7 / 32
BLOCK = set(b'*\\]^`{|}')           # solid blocks in this font
SYM = {'★': 0x80, '↓': 0x81, '↑': 0x82, '←': 0x83, '→': 0x84}
TRACE_SPS = 12

F = b''                             # the 224 x 26-byte base font, set by load_font


# ---- the glyph source: X003 (0x06038CA8 x003_glyph, 0x06038E80 outline, 0x06038E60 shade, 0x0603ABC4 expand1) -------
def load_font(font_bytes):
    """Use these font bytes (5,824: from the caller's disc). '=' is redrawn as two bars. Returns the module's font."""
    global F
    if len(font_bytes) < 224 * 26:
        raise ValueError('the font is 224 x 26 bytes')
    f = bytearray(font_bytes[:224 * 26])
    eq = [0] * 12
    eq[5] = 0b0011111 << 9
    eq[8] = 0b0111110 << 9
    struct.pack_into('>H12H', f, (0x3D - 32) * 26, 8, *eq)
    F = bytes(f)
    _HI.clear()
    return F


_load_x003 = load_font


def code_of(ch):
    c = SYM.get(ch, ord(ch))
    if c < 32 or c > 126 and c not in SYM.values() or c in BLOCK:
        c = 63
    return c


def font_rows(code):
    o = (code - 32) * 26
    w = struct.unpack_from('>H', F, o)[0]
    return w, [0] + list(struct.unpack_from('>12H', F, o + 2))


def width(c):
    return font_rows(c)[0]


def _expand1(buf, off, g, fill):
    for row in range(13):
        v = g[row] << 16
        p = off + row * 16
        while v & 0xFFFFFFFF:
            if v & 0x80000000:
                buf[p] = fill
            v = (v << 1) & 0xFFFFFFFF
            p += 1


def _x003_outline(buf, fill, out):
    for i in range(0xE0):
        n = 0xE0 - i
        if not (n & 15) or buf[i] != fill:
            continue

        def g(k):
            return buf[k] if 0 <= k < len(buf) else 0
        if n < 0xD1 and g(i - 17) == fill:
            if not g(i - 16) and g(i - 1) != fill:
                buf[i - 16] = out
            if not g(i - 1) and g(i - 16) != fill:
                buf[i - 1] = out
        if g(i + 15) == fill:
            if not g(i - 1) and g(i + 16) != fill:
                buf[i - 1] = out
            if not g(i + 16) and g(i - 1) != fill:
                buf[i + 16] = out


def _shade(buf, d):
    for i in range(0xF0):
        v = buf[i + 17]
        if v:
            buf[i] = v + d


def _glyph(code, shadow=True, bold=False):
    w, g = font_rows(code)
    buf = [0] * 272
    k = (1 if bold else 0) | (2 if shadow else 0)
    if k == 0:
        _expand1(buf, 0, g, 1)
        _x003_outline(buf, 1, 2)
    elif k == 1:
        _expand1(buf, 0, g, 1)
        _expand1(buf, 1, g, 1)
        _x003_outline(buf, 1, 2)
    elif k == 2:
        _expand1(buf, 17, g, 3)
        _x003_outline(buf, 3, 4)
        _shade(buf, -2)
    else:
        _expand1(buf, 18, g, 3)
        _expand1(buf, 17, g, 3)
        _x003_outline(buf, 3, 4)
        _shade(buf, -2)
    return w + (1 if bold else 0), [buf[r * 16:(r + 1) * 16] for r in range(16)]


def mask(c):
    """The glyph's pixels: 14 rows of 16 bools, row 0 empty (X003 puts the 12 font rows at rows 1-12)."""
    _, g = font_rows(c)
    m = [[False] * 16 for _ in range(14)]
    for y in range(13):
        for x in range(16):
            m[y][x] = bool(g[y] >> (15 - x) & 1)
    return m


def texture(c, shadow):
    """X003's texture: 14 rows of 16 values: 0 none, 1 fill, 2 faint, 3 shadow, 4 shadow faint."""
    _, rows = _glyph(c, shadow=shadow)
    return [list(r) for r in rows[:14]]


# ---- helpers --------------------------------------------------------------------------------------------------------

def grid(sps):
    return [X0 + (i + 0.5) / sps for i in range(CW * sps)], [Y0 + (i + 0.5) / sps for i in range(CH * sps)]


def _zeros(h, w):
    return [[0.0] * w for _ in range(h)]


def down(hi, s):
    """Mean of a hi-res grid (rows of bytes / floats) in blocks of SPS // s: rows of floats."""
    b = SPS // s
    h, w = len(hi), len(hi[0])
    out = []
    inv = 1.0 / (b * b)
    for by in range(h // b):
        rows = hi[by * b:(by + 1) * b]
        out.append([sum(sum(r[bx * b:(bx + 1) * b]) for r in rows) * inv for bx in range(w // b)])
    return out


def shift(a, k):
    h, w = len(a), len(a[0])
    o = _zeros(h, w)
    for y in range(h):
        for x in range(w):
            o[y][x] = a[y - k][x - k] if y >= k and x >= k else 0.0
    return o


def ring1(f):
    """A ring one output pixel wide around coverage f (4 neighbours whole, diagonals at 0.6)."""
    h, w = len(f), len(f[0])

    def at(y, x):
        return f[y][x] if 0 <= y < h and 0 <= x < w else 0.0
    o = _zeros(h, w)
    for y in range(h):
        for x in range(w):
            n4 = max(at(y - 1, x), at(y + 1, x), at(y, x - 1), at(y, x + 1))
            dg = max(at(y - 1, x - 1), at(y - 1, x + 1), at(y + 1, x - 1), at(y + 1, x + 1))
            o[y][x] = min(1.0, max(0.0, max(n4, 0.6 * dg) - f[y][x]))
    return o


def padded(m):
    p = [[False] * CW for _ in range(CH)]
    for y in range(14):
        for x in range(16):
            p[y - Y0][x - X0] = bool(m[y][x])
    return p


# ---- (a) nearest ----------------------------------------------------------------------------------------------------
def layers_a(c, s, shadow):
    t = [[0] * CW for _ in range(CH)]
    tx = texture(c, shadow)
    for y in range(14):
        for x in range(16):
            t[y - Y0][x - X0] = tx[y][x]
    out = {}
    for name, v in (('fill', 1), ('faint', 2), ('shadow', 3), ('sfaint', 4)):
        rows = []
        for y in range(CH):
            r = []
            for x in range(CW):
                r += [1.0 if t[y][x] == v else 0.0] * s
            rows += [list(r) for _ in range(s)]
        out[name] = rows
    return out


# ---- (b) corner rules -----------------------------------------------------------------------------------------------
def hires_b(m, tf=0.70, tc=0.30, sps=SPS):
    """Each source pixel's 4 corners looked at with their 3 neighbours (side H, side V, diagonal D):
       - an empty pixel whose H and V are filled and D empty (the gap of a diagonal step, where X003 puts its faint
         dot) gets a triangle of side tf filled in that corner;
       - a filled pixel whose H, V and D are empty (an outer corner) loses a triangle of side tc when the pixel steps
         on diagonally at right angles to that corner (a pure diagonal link: both pixels between empty);
       - all other corners (stroke ends, serifs, inside corners, crossings) stay square.
       tf + tc = 1 makes the cut and the filled triangle one straight 45-degree edge.
    Returns CH * sps rows of CW * sps bytes (1 inside)."""
    p = padded(m)

    def at(dx, dy, x, y):
        return p[(y + dy) % CH][(x + dx) % CW]

    def link(ex, ey, x, y):
        return at(ex, ey, x, y) and not at(ex, 0, x, y) and not at(0, ey, x, y)

    gx, gy = grid(sps)
    corners = ((-1, -1), (1, -1), (-1, 1), (1, 1))
    out = [bytearray(CW * sps) for _ in range(CH * sps)]
    for y in range(CH):
        for x in range(CW):
            base = 1 if p[y][x] else 0
            flags = []
            for dx, dy in corners:
                hn, vn, dn = at(dx, 0, x, y), at(0, dy, x, y), at(dx, dy, x, y)
                fill_c = (not p[y][x]) and hn and vn and not dn
                cut_c = p[y][x] and not hn and not vn and not dn and (link(dx, -dy, x, y) or link(-dx, dy, x, y))
                flags.append((dx, dy, fill_c, cut_c))
            active = [f for f in flags if f[2] or f[3]]
            if not active:
                if base:
                    for j in range(sps):
                        out[y * sps + j][x * sps:(x + 1) * sps] = b'\x01' * sps
                continue
            for j in range(sps):
                ys = gy[y * sps + j]
                fy = ys - math.floor(ys)
                row = out[y * sps + j]
                for i in range(sps):
                    xs = gx[x * sps + i]
                    fx = xs - math.floor(xs)
                    v = base
                    for dx, dy, fill_c, cut_c in flags:
                        dist = abs(fx - (1 if dx > 0 else 0)) + abs(fy - (1 if dy > 0 else 0))
                        if fill_c and dist < tf:
                            v = 1
                        if cut_c and dist < tc:
                            v = 0
                    row[x * sps + i] = v
    return out


# ---- (c) traced outlines --------------------------------------------------------------------------------------------
def trace(m):
    """Closed paths along the edges of a boolean grid (rows of bools / bytes; corner points, unit steps), filled side on
    the right (y down). Where two cells touch only at a corner the path turns left, so they stay joined."""
    h, w = len(m), len(m[0])

    def f(x, y):
        return 0 <= x < w and 0 <= y < h and m[y][x]
    out = {}
    kinds = ((lambda x, y: not f(x, y - 1), lambda x, y: ((x, y), (x + 1, y), (1, 0))),
             (lambda x, y: not f(x + 1, y), lambda x, y: ((x + 1, y), (x + 1, y + 1), (0, 1))),
             (lambda x, y: not f(x, y + 1), lambda x, y: ((x + 1, y + 1), (x, y + 1), (-1, 0))),
             (lambda x, y: not f(x - 1, y), lambda x, y: ((x, y + 1), (x, y), (0, -1))))
    cells = [(x, y) for y in range(h) if any(m[y]) for x in range(w) if m[y][x]]
    for test, mk in kinds:
        for x, y in cells:
            if test(x, y):
                a, b, d = mk(x, y)
                out.setdefault(a, []).append((b, d))
    used, loops = set(), []
    for v0 in sorted(out):
        for e0 in out[v0]:
            if (v0, e0[0]) in used:
                continue
            first = (v0, e0[0])
            used.add(first)
            path, (v, d) = [v0], e0
            while True:
                cands = out[v]
                nxt = cands[0] if len(cands) == 1 else [c for c in cands if c[1] == (d[1], -d[0])][0]
                if (v, nxt[0]) == first:
                    break
                path.append(v)
                used.add((v, nxt[0]))
                v, d = nxt
            loops.append(path)
    return loops


def _pad_odd(q, r):
    """numpy's pad(mode='reflect', reflect_type='odd') of a list of 2-tuples by r at both ends."""
    left, right = list(q), list(q)
    lp = rp = r
    cur = list(q)
    while lp > 0 or rp > 0:
        n = len(cur)
        pre, post = [], []
        if lp > 0:
            ch = min(n - 1, lp)
            pre = [(2 * cur[0][0] - cur[j][0], 2 * cur[0][1] - cur[j][1]) for j in range(ch, 0, -1)]
            lp -= ch
        if rp > 0:
            ch = min(n - 1, rp)
            post = [(2 * cur[-1][0] - cur[n - 1 - j][0], 2 * cur[-1][1] - cur[n - 1 - j][1]) for j in range(1, ch + 1)]
            rp -= ch
        cur = pre + cur + post
    return cur


def _gauss(seg, sg, closed):
    """2 G(p) - G(G(p)): a Gaussian of sg samples along the path that hardly shrinks curves (its response is
    1 - (1 - g)^2). An open piece is padded by odd reflection, which keeps its ends where they are."""
    r = int(3 * sg) + 1
    k = [math.exp(-0.5 * (j / sg) ** 2) for j in range(-r, r + 1)]
    tot = math.fsum(k)
    k = [v / tot for v in k]
    n = len(seg)

    def g(q):
        nq = len(q)
        e = [q[(i - r) % nq] for i in range(nq + 2 * r)] if closed else _pad_odd(q, r)
        o = []
        for i in range(nq):
            sx = sy = 0.0
            for j, kv in enumerate(k):
                ex, ey = e[i + j]
                sx += kv * ex
                sy += kv * ey
            o.append((sx, sy))
        return o
    g1 = g(seg)
    g2 = g(g1)
    return [(2 * a[0] - b[0], 2 * a[1] - b[1]) for a, b in zip(g1, g2)]


def smooth_loop(P, sps, sigma, corner_deg=60.0):
    """P: a list of (x, y). Corners: points where the path turns at least corner_deg over 0.4 pixels either side (the
    square corners (b) keeps; its 45-degree bevels turn less); between corners the path is smoothed with sigma pixels."""
    n = len(P)
    k = max(2, round(0.4 * sps))
    if n < 2 * k + 3:
        return P
    ang = []
    for i in range(n):
        a = (P[i][0] - P[i - k][0], P[i][1] - P[i - k][1])
        b = (P[(i + k) % n][0] - P[i][0], P[(i + k) % n][1] - P[i][1])
        cos = (a[0] * b[0] + a[1] * b[1]) / (math.hypot(*a) * math.hypot(*b) + 1e-12)
        ang.append(math.degrees(math.acos(min(1.0, max(-1.0, cos)))))
    corners = []
    for i in range(n):
        before = max(ang[(i - j) % n] for j in range(1, k + 1))
        after = max(ang[(i + j) % n] for j in range(1, k + 1))
        if ang[i] >= corner_deg and ang[i] > before and ang[i] >= after:
            corners.append(i)
    sg = sigma * sps
    if not corners:
        return _gauss(P, sg, True)
    out = list(P)
    for i, c0 in enumerate(corners):
        c1 = corners[(i + 1) % len(corners)]
        L = (c1 - c0) % n or n
        if L < 3:
            continue
        idx = [(c0 + j) % n for j in range(L + 1)]
        sm = _gauss([P[j] for j in idx], sg, False)
        for j in range(1, L):
            out[idx[j]] = sm[j]
    return out


def raster(polys, sps=SPS):
    """Non-zero winding fill of closed polylines (source pixels) on the sample grid: CH * sps rows of CW * sps bytes."""
    gx, gy = grid(sps)
    rows = [[] for _ in gy]                      # per row: (first column the edge does not cover, +-1)
    for poly in polys:
        n = len(poly)
        for i in range(n):
            x0, y0 = poly[i]
            x1, y1 = poly[(i + 1) % n]
            if y0 == y1:
                continue
            lo, hi, sg = (y0, y1, 1) if y0 < y1 else (y1, y0, -1)
            r0, r1 = bisect_left(gy, lo), bisect_left(gy, hi)
            for r in range(r0, r1):
                xc = x0 + (gy[r] - y0) * (x1 - x0) / (y1 - y0)
                rows[r].append((bisect_left(gx, xc), sg))
    out = []
    for ev in rows:
        row = bytearray(len(gx))
        if ev:
            ev.sort()
            wind = sum(s for _, s in ev)         # the winding at column 0 (every edge with n > 0 counts)
            col = 0
            for nx, s in ev:
                if wind != 0 and nx > col:
                    row[col:nx] = b'\x01' * (nx - col)
                col = max(col, nx)
                wind -= s
        out.append(row)
    return out


def outline(c, sigma=0.9):
    """(b)'s shape traced at 1/12 pixel and smoothed between its square corners: the polygons, in source pixels."""
    hb = hires_b(mask(c), sps=TRACE_SPS)
    polys = []
    for path in trace(hb):
        P = [(x / TRACE_SPS + X0, y / TRACE_SPS + Y0) for x, y in path]
        polys.append(smooth_loop(P, TRACE_SPS, sigma)[::2])
    return polys


def snap_grid(P, s, tol_deg=12.0):
    """Hinting for (d): where the outline runs within tol_deg of horizontal its points move to the nearest output
    pixel row line (1/s of a source pixel), within tol_deg of vertical to the nearest column line; the moves are
    blended into the curved and slanted parts between, so the outline stays whole."""
    n = len(P)
    ang = []
    for i in range(n):
        tx = P[(i + 2) % n][0] - P[(i - 2) % n][0]
        ty = P[(i + 2) % n][1] - P[(i - 2) % n][1]
        ang.append(math.degrees(math.atan2(abs(ty), abs(tx))))      # 0 horizontal, 90 vertical
    out = [list(p) for p in P]
    for axis, sel in ((1, [a <= tol_deg for a in ang]), (0, [a >= 90 - tol_deg for a in ang])):
        known = [i for i in range(n) if sel[i]]
        if not known:
            continue
        d = {i: round(P[i][axis] * s) / s - P[i][axis] for i in known}
        xs = [j - n for j in known] + known + [j + n for j in known]
        ys = [d[j] for j in known] * 3
        fade = _fade(known, n, 6)
        for i in range(n):
            out[i][axis] += _interp(i, xs, ys) * fade[i]
    return [tuple(p) for p in out]


def _interp(x, xs, ys):
    if x <= xs[0]:
        return ys[0]
    if x >= xs[-1]:
        return ys[-1]
    j = bisect_left(xs, x)
    if xs[j] == x:
        return ys[j]
    t = (x - xs[j - 1]) / (xs[j] - xs[j - 1])
    return ys[j - 1] + (ys[j] - ys[j - 1]) * t


def _fade(known, n, w):
    """1 at the snapped points, falling to 0 over w points away from them (so far-away parts do not move)."""
    out = []
    for i in range(n):
        dist = min(min(abs(i - j), n - abs(i - j)) for j in known)
        out.append(min(1.0, max(0.0, 1 - dist / w)))
    return out


# ---- the styles -----------------------------------------------------------------------------------------------------
_HI = {}


def _hi(key, fn):
    if key not in _HI:
        _HI[key] = fn()
    return _HI[key]


def _smooth(hi, s, shadow, sharpen=0.0):
    f = down(hi, s)
    if sharpen:
        f = [[min(1.0, max(0.0, (v - 0.5) * (1 + sharpen) + 0.5)) for v in r] for r in f]
    z = _zeros(len(f), len(f[0]))
    return {'fill': f, 'faint': z, 'shadow': shift(f, s) if shadow else z, 'sfaint': z}


def hires_c(c):
    return _hi(('c', c), lambda: raster(_hi(('o', c), lambda: outline(c))))


def E_SHADOW(s):
    return max(1, round(s / 2))


def layers(style, c, s, shadow):
    if style == 'a':
        return layers_a(c, s, shadow)
    if style == 'b':
        return _smooth(_hi(('b', c), lambda: hires_b(mask(c))), s, shadow)
    if style == 'c':
        return _smooth(hires_c(c), s, shadow)
    if style == 'd':
        return _smooth(_hi(('d', c, s), lambda: raster([snap_grid(P, s) for P in _hi(('o', c), lambda: outline(c))])),
                       s, shadow, sharpen=1.0)
    if style == 'e':
        f = down(hires_c(c), s)
        z = _zeros(len(f), len(f[0]))
        sh = shift(f, E_SHADOW(s)) if shadow else z
        return {'fill': f, 'faint': ring1(f), 'shadow': sh, 'sfaint': ring1(sh) if shadow else z}
    raise KeyError(style)


STYLES = [
    ('a', 'Nearest', "X003's own texture, each texel an s x s block (the reference)"),
    ('b', 'Corner rules', 'an edge-directed pixel upscale: diagonal steps filled / trimmed, square corners kept'),
    ('c', 'Traced', "(b)'s shape traced into outlines, smoothed between its square corners, anti-aliased"),
    ('d', 'Traced, grid-snapped', '(c) hinted to the output pixel grid, with firmer edges'),
    ('e', 'Traced, edge + shadow redrawn', "(c) with X003's faint edge redrawn and the shadow half a pixel down-right"),
]


# ---- drawing --------------------------------------------------------------------------------------------------------
def composite(img, L, colour, ox, oy):
    """Draw layers L (canvas origin at output pixel ox, oy) on img (H rows of W [r, g, b] float lists), colour (r, g, b)."""
    h, w = len(L['fill']), len(L['fill'][0])
    H, W = len(img), len(img[0])
    for y in range(max(oy, 0), min(oy + h, H)):
        for x in range(max(ox, 0), min(ox + w, W)):
            px = img[y][x]
            ly, lx = y - oy, x - ox
            a = L['sfaint'][ly][lx] * FAINT
            px[:] = [v * (1 - a) for v in px]
            a = L['shadow'][ly][lx]
            px[:] = [v * (1 - a) for v in px]
            a = L['faint'][ly][lx] * FAINT
            px[:] = [v + (c - v) * a for v, c in zip(px, colour)]
            a = L['fill'][ly][lx]
            px[:] = [v + (c - v) * a for v, c in zip(px, colour)]


def text_width(s):
    return sum(width(code_of(ch)) for ch in s)


def draw_text(img, style, text, x, y, s, colour, shadow=True):
    """A line of text with its top left at (x, y) in source pixels: every glyph's layers gathered first (max), then
    drawn once, so one glyph's shadow never covers the glyph before."""
    n = text_width(text)
    acc = None
    pen = 0
    for ch in text:
        c = code_of(ch)
        if c != 32:
            L = layers(style, c, s, shadow)
            if acc is None:
                acc = {k: _zeros(CH * s, (n + CW) * s) for k in L}
            for k in L:
                for yy in range(CH * s):
                    a, b = acc[k][yy], L[k][yy]
                    for xx in range(CW * s):
                        if b[xx] > a[pen * s + xx]:
                            a[pen * s + xx] = b[xx]
        pen += width(c)
    if acc is not None:
        composite(img, acc, colour, (x + X0) * s, (y + Y0) * s)
