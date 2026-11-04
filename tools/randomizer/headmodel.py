"""New heads made from nothing for a combat model (makepack.py: a stage's "head": {"new": {...}}), at the disc's own
level of detail: about a hundred polygons, the hair and the back and sides of the head flat-coloured (gouraud-lit
by the engine from the vertex normals), the face in textured polygons, each with its own small texture painted
for that polygon (as S3's heads have: Synbios's 94 polygons, 22 textures of 8-40 x 3-27 texels).

The head is built in its own frame: x across (+x the model's left, the viewer's left as it faces them), y down
from the top of the skull (0) to the chin (H), z from front (-) to back (+), the middle of the skull at x = z = 0.
It is then moved so its chin sits on the host head's chin (makepack.chin_anchor).

  skull   a lattice of rings round the head: r0 the crown, r1-r4 the cranium (CROWN_Y), r5-r7 from r4 down to the
          jaw line (JAW: the chin in front, the jaw's angle under the ears, the nape behind), ten columns (COLS:
          degrees from the face, + toward +x). Its cells are hair or skin by the hairline; hair cells are pushed out
          from the middle ("volume"), skin cells in front (columns within 60 degrees) are the textured face.
  face    painted on a canvas in front view (paint_face: x in half-widths, + the viewer's left; y in heights) and
          sampled into each face cell's texture through its corners (VDP1 maps a texture's corners A B C D, top
          left clockwise, onto the polygon's four points), "texel" texels a model unit.

Spec (every key optional; sizes of the face in fractions: x of the half-width W/2, y of the height H, z of D/2):
    "size": [W, H, D]  model units, the skull from its top to the chin (3.2, 3.9, 3.5: Synbios's); "scale", "lift"
    "neck": [length, radius]  below the chin (0.3 units) and half-width (0.32 of W): a stub into the body
    "skin": "#rrggbb", "skin_shade": (darker skin: neck, under the jaw, inner ears), "hair": "#rrggbb"
    "volume": 1.14    the hair's distance from the middle of the head, against the skull's
    "hairline": {"front": 2, "temple": 3, "side": 4, "back": 7}   rows of cells from the crown that are hair, by
                      column: front (within 30 degrees), temple (60), side (95), back
    "nose": 0.14, "chin": [x, y, z] the chin's point (JAW[0])
    "ears": "human" | "elf" | {"type": "elf", "length": 0.6, "rise": 0.12, "back": 0.25} | {"type": "human",
            "size": 1.3}
    "jaw": 0.5       the face's outline from the eye line to the chin, between Synbios's slim face (0) and
                      Julian's full one (1); "facet": 0.06 the hair shell's ridges
    "face": "Synbios" | "Synbios:0" (its lowest tier unless said) | {"Synbios": 0.5, "Julian": 0.5}   the face's
                      shape (jaw, cheeks, nose, brow) taken from disc heads (makepack.py reads them into "_face": [(weight, face_ref's triangles)]):
                      the face lattice's points put on them, weighted (Head.fit); "jaw" then unused
    "shading": 1.0   soft shadows painted in the face (hairline, eye sockets, nose, lip, chin)
    "nape": {"width": 110, "length": 0.35, "segments": 4}   the back hair down to a point over the neck
    "headband": {"y": 0.3, "height": 0.07, "colour": "#..", "tails": 0.5}   painted across the face, flat quads
                      over the hair, tails from a knot behind
    "eyes": {"x": 0.48, "y": 0.53, "w": 0.5, "h": 0.14, "iris_w": 0.42, "iris": "#..", "iris_light": "#..", "lid": "#..",
             "white": "#..", "tilt": 4 (degrees, outer corner up),
             "lower": "dark" (a dark lower lid; else a light stroke), "lid_width": 0.45, "top": 0.3 (the upper
             lid's curve: low flat, higher rounder), "bottom": 0.85 (the lower lid's depth, of h/2), "shine": 1.0
             (the highlights' size)}   no lashes (docs/ART_STYLE.md)
    "brows": {"y": eye y - 0.85 h, "w": the eye's, "x": 0.0 (shifted out), "thick": 0.03, "colour": "#..",
             "tilt": 6 (degrees, outer end up: stern; below 0 gentle), "arch": 0.012, "taper": 1.0 (the outer
             end's thickness, of the inner's)}
    "mouth": {"y": 0.82, "w": 0.1, "colour": "#..", "open": 0.0, "smile": 0.006, "corners": [left, right] (each
             corner's lift; "smile" both), "offset": 0.0 (toward the model's left), "gap": 0.0 (a break in the
             middle, of w: two strokes), "thick": 0.012, "lip": 1.0 (the lower lip's strength, 0 none)},
             "nose_mark": "#.." (the shadow under the nose)
    "blush": "#.." (cheeks), "paint": [{"poly" | "line": [[x, y], ...], "ellipse": [x, y, rx, ry], "colour": "#..",
             "width": 0.03 (lines), "mirror": true}]   (hair over the forehead, marks, a circlet's front)
    "spikes": [{"at": [deg, y], "dir": [x, y, z], "width": 0.25, "root": 0.5, "colour": optional}]   3-sided
                      spikes of hair; "root": a blade, its base trailing that far behind (half-widths)
    "locks":  [{"from": [deg, deg], "y": 0.2, "tip": [deg, y], "out": 0.08, "ridge": 0.1}]   fringe over the face
                      (two triangles folded along a ridge; "ridge": 0 one flat triangle)
    "curtain": [{"from": deg, "to": deg, "y": 0.45, "length": 1.4, "flare": 1.25, "segments": 8, "jag": 0.25,
                 "back": 0.0, "stripe": "#.."}]   long hair hanging from the shell, through the back (100 to -100
                      by 180), every other strand in "stripe"
    "gear": [...]    headgear.py's shapes (braids, ribbons, circlets), their box the skull's and neck's
    "texel": 16      texels a model unit on the face; "eye_texel": [26, 12] across and down on the eyes' polygons
"""
import math
import headgear

CROWN_Y = (0.0, 0.1, 0.26, 0.42, 0.57)
CROWN_R = (0.0, 0.62, 0.92, 1.0, 0.97)          # the cranium rings' half-width and half-depth, of the head's
CROWN_Z = (0.12, 0.08, 0.03, 0.0, 0.0)          # the crown sits a little back
COLS = (0, 30, 60, 95, 135, 180, -135, -95, -60, -30)
JAW = ((0, (0.0, 1.0, -0.76)), (30, (0.28, 0.975, -0.68)), (60, (0.58, 0.9, -0.42)), (95, (0.8, 0.78, 0.05)),
       (135, (0.62, 0.8, 0.55)), (180, (0.0, 0.8, 0.62)))
# the face's outline seen from the front, its half-width (of its width at the eye line) from the eye line (0) to
# the chin (1), measured on the disc's front-on renders (docs/HEAD_STYLE.md): Synbios's slim face and Julian's full
# one, the bounds of the "jaw" option (0 slim, 1 full); the jaw line's columns up to 95 degrees are put on it
SLIM = ((0.0, 1.0), (0.25, 0.97), (0.5, 0.86), (0.75, 0.65), (0.9, 0.27), (1.0, 0.0))
FULL = ((0.0, 1.0), (0.25, 0.99), (0.5, 0.97), (0.75, 0.53), (0.9, 0.22), (1.0, 0.0))
LOWER = (0.38, 0.72, 1.0)                        # r5-r7: from r4 toward the jaw line
EYE_Y = 0.53                                     # the eye line, of H
FACE_COLS = 60                                   # the textured face: skin cells within this many degrees (95 on a
                                                 # disc face's shape: theirs reach the sides of the head)
EYE_X = 0.48                                     # the eyes' middles, of W/2: half way out across the disc's faces
MOUTH_Y = 0.82                                   # 0.6 of the way from the eye line to the chin, as the disc's
EYE_W, EYE_H = 0.5, 0.14                         # the eye's width (of W/2) and height (of H), the lid's flick apart


def rgb(c):
    c = c.lstrip('#'); return tuple(int(c[i:i + 2], 16) for i in (0, 2, 4))


def word(r, g, b):
    return 0x8000 | (b >> 3) << 10 | (g >> 3) << 5 | r >> 3


def shade(c, k):
    return '#%02x%02x%02x' % tuple(max(0, min(255, round(v * k))) for v in rgb(c))


class Head:
    def __init__(self, spec):
        self.s = s = spec
        # the size of Synbios's head measured front-on: face 3.0 wide at the eye line, 1.9 from there to the chin,
        # 4.2 from the top of the hair to the chin
        self.W, self.H, self.D = s.get('size', (3.2, 3.9, 3.5))
        self.volume = s.get('volume', 1.14)
        self.nose = s.get('nose', 0.14)
        jw = s.get('jaw', 0.5)
        ye = s.get('eyes', {}).get('y', EYE_Y)
        def outline(t):
            def at(prof):
                for (t0, w0), (t1, w1) in zip(prof, prof[1:]):
                    if t0 <= t <= t1: return w0 + (w1 - w0) * (t - t0) / (t1 - t0)
                return prof[-1][1]
            return at(SLIM) + (at(FULL) - at(SLIM)) * jw
        hw_e = CROWN_R[4] * math.sin(math.radians(95))                  # the face's half-width at the eye line
        self.jaw = [(a, tuple(s['chin']) if a == 0 and 'chin' in s else
                     (outline((p[1] - ye) / (1 - ye)) * hw_e, p[1], p[2]) if 0 < a <= 95 else p) for a, p in JAW]
        self.middle = (0.0, 0.5 * self.H, 0.0)
        # "_face": disc faces (face_ref) to put the face on, weighted; their eye line on ours, their eye line to chin
        # on ours, their front at the eye line on the skull's
        self.refs, self.fitted = [], {}
        if s.get('_face'):
            U, y_e = self.H * (1 - ye), self.H * ye
            zf = self.surface(0, ye)[2]
            tot = sum(w for w, _ in s['_face'])
            for w, tris in s['_face']:
                self.refs.append((w / tot, [tuple((x * U, y_e + y * U, zf + z * U) for x, y, z in t) for t in tris]))
            self.fit_from = (0.0, y_e, 0.0)
            self.snap = 0.2 * U
        self.face_cols = s.get('face_cols', 95 if self.refs else FACE_COLS)

    # ---- the surface -----------------------------------------------------------------------------------------
    def fit(self, p):
        """p (the skull's point) moved onto the disc faces: where the ray to it from the middle of the head at the
        eye line crosses each face (the farthest crossing); where it misses (the jaw line below a narrow chin, the
        sides past the face) the face's nearest point if that is near, else p. Both sides found and meaned (x
        mirrored), so the face stays symmetric; the faces' points weighted"""
        c = self.fit_from
        acc = [0.0, 0.0, 0.0]
        for w, tris in self.refs:
            for sx in (1, -1):
                q = (p[0] * sx, p[1], p[2])
                d = [q[i] - c[i] for i in range(3)]
                L = math.sqrt(sum(v * v for v in d)) or 1
                d = [v / L for v in d]
                ts = [v for v in (ray_tri(c, d, tri) for tri in tris) if v is not None]
                if ts: r = tuple(c[i] + d[i] * max(ts) for i in range(3))
                else:
                    r = min((closest_on_tri(q, tri) for tri in tris), key=lambda v: math.dist(v, q))
                    if math.dist(r, q) >= self.snap: r = q
                for i in range(3): acc[i] += w / 2 * (r[i] * sx if i == 0 else r[i])
        return tuple(acc)

    def jaw_at(self, deg):
        a = abs((deg + 180) % 360 - 180)
        for (a0, p0), (a1, p1) in zip(self.jaw, self.jaw[1:]):
            if a0 <= a <= a1:
                f = (a - a0) / (a1 - a0)
                x, y, z = (p0[i] + (p1[i] - p0[i]) * f for i in range(3))
                return (x if deg >= 0 else -x) * self.W / 2, y * self.H, z * self.D / 2
        raise ValueError(deg)

    def ring(self, r, deg):
        """ring r's point at deg (the skin, not grown): on the disc faces of "_face" (fit) from r2 down, within 95
        degrees of the front"""
        if not self.refs or r < 2 or abs(deg) > 95: return self.shape(r, deg)
        if (r, deg) not in self.fitted: self.fitted[r, deg] = self.fit(self.shape(r, deg))
        return self.fitted[r, deg]

    def shape(self, r, deg):
        """ring r's point at deg as drawn by the tables (CROWN_*, JAW and the outline)"""
        t = math.radians(deg)
        if r <= 4:
            c, s = math.cos(t), math.sin(t)
            k = CROWN_R[r]
            zf = (0.92 * c ** 0.7) if c >= 0 else (-1.08 * (-c) ** 0.9)
            p = [k * self.W / 2 * s, CROWN_Y[r] * self.H, (-k * zf + CROWN_Z[r]) * self.D / 2]
            if r == 4 and deg == 0: p[2] -= 0.05 * self.D / 2              # the bridge of the nose
            return tuple(p)
        p4, j = self.shape(4, deg), self.jaw_at(deg)
        f = LOWER[r - 5]
        p = [p4[i] + (j[i] - p4[i]) * f for i in range(3)]
        if r == 5:
            if deg == 0: p[2] -= self.nose * self.D / 2                     # the nose
            elif abs(deg) < 100: p[0] *= 1.04                               # cheeks
        if r == 6 and deg == 0: p[2] -= 0.02 * self.D / 2
        return tuple(p)

    def grow(self, p, k=None):
        k = self.volume if k is None else k
        m = self.middle
        return tuple(m[i] + (p[i] - m[i]) * k for i in range(3))

    def surface(self, deg, y, grown=False):
        """the skull's (or the hair shell's) point at deg and height y (of H), between the rings about it"""
        pts = [self.ring(r, deg) for r in range(8)]
        y *= self.H
        p = pts[-1]
        for a, b in zip(pts, pts[1:]):
            if a[1] <= y <= b[1] and b[1] > a[1]:
                f = (y - a[1]) / (b[1] - a[1]); p = tuple(a[i] + (b[i] - a[i]) * f for i in range(3)); break
        else:
            if y < pts[0][1]: p = pts[0]
        return self.grow(p) if grown else p

    # ---- the face ----------------------------------------------------------------------------------------------
    def face_xy(self, p):
        """a head-frame point -> the face canvas's (x in half-widths, y in heights)"""
        return p[0] / (self.W / 2), p[1] / self.H


def ray_tri(o, d, tri):
    """the distance along the ray o + t d (d of length 1) to the triangle, or None (Moller-Trumbore, both faces)"""
    a, b, c = tri
    e1 = [b[i] - a[i] for i in range(3)]; e2 = [c[i] - a[i] for i in range(3)]
    p = (d[1] * e2[2] - d[2] * e2[1], d[2] * e2[0] - d[0] * e2[2], d[0] * e2[1] - d[1] * e2[0])
    det = sum(e1[i] * p[i] for i in range(3))
    if abs(det) < 1e-12: return None
    s = [o[i] - a[i] for i in range(3)]
    u = sum(s[i] * p[i] for i in range(3)) / det
    if not -1e-6 <= u <= 1 + 1e-6: return None
    q = (s[1] * e1[2] - s[2] * e1[1], s[2] * e1[0] - s[0] * e1[2], s[0] * e1[1] - s[1] * e1[0])
    v = sum(d[i] * q[i] for i in range(3)) / det
    if v < -1e-6 or u + v > 1 + 1e-6: return None
    t = sum(e2[i] * q[i] for i in range(3)) / det
    return t if t > 0 else None


def closest_on_tri(p, tri):
    """the triangle's point nearest p (Ericson, Real-Time Collision Detection 5.1.5)"""
    a, b, c = tri
    sub = lambda u, v: [u[i] - v[i] for i in range(3)]
    dot = lambda u, v: sum(u[i] * v[i] for i in range(3))
    at = lambda o, u, s, v=None, t=0.0: tuple(o[i] + u[i] * s + (v[i] * t if v else 0.0) for i in range(3))
    ab, ac, ap = sub(b, a), sub(c, a), sub(p, a)
    d1, d2 = dot(ab, ap), dot(ac, ap)
    if d1 <= 0 and d2 <= 0: return tuple(a)
    bp = sub(p, b); d3, d4 = dot(ab, bp), dot(ac, bp)
    if d3 >= 0 and d4 <= d3: return tuple(b)
    vc = d1 * d4 - d3 * d2
    if vc <= 0 and d1 >= 0 and d3 <= 0: return at(a, ab, d1 / (d1 - d3))
    cp = sub(p, c); d5, d6 = dot(ab, cp), dot(ac, cp)
    if d6 >= 0 and d5 <= d6: return tuple(c)
    vb = d5 * d2 - d1 * d6
    if vb <= 0 and d2 >= 0 and d6 <= 0: return at(a, ac, d2 / (d2 - d6))
    va = d3 * d6 - d5 * d4
    if va <= 0 and d4 - d3 >= 0 and d5 - d6 >= 0:
        return at(b, sub(c, b), (d4 - d3) / ((d4 - d3) + (d5 - d6)))
    den = 1.0 / (va + vb + vc)
    return at(a, ab, vb * den, ac, vc * den)


def face_ref(pts, polys, textures):
    """a disc head part's face as a shape for "face" (Head.fit) -> (triangles, report): its textured polygons and
    its flat skin-coloured ones in front of the ears and above the chin, in units of its eye line to chin, from the
    face's middle (x), its eye line (y: the mean height of the eye whites' texels) and its front at the eye line (z).
    pts the part's points (y down, the front at -z), polys [(4 point numbers, dir, texture, colour)] (x8view's),
    textures [(w, h, 15-bit words)]"""
    from collections import Counter
    unpack = lambda v: ((v & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v >> 10 & 31) * 255 // 31)
    tex = [p for p in polys if p[1] & 0xF == 2 and p[2] < len(textures)]
    if not tex: raise ValueError('no textured polygons')
    skin = unpack(Counter(v for p in tex for v in textures[p[2]][2] if v & 0x8000).most_common(1)[0][0])
    tp = [pts[v] for p in tex for v in p[0]]
    cx = (min(p[0] for p in tp) + max(p[0] for p in tp)) / 2
    xr = max(abs(p[0] - cx) for p in tp)
    chin = max(p[1] for p in tp)
    # the eye line: where the whites are (only the eyes hold near-white texels)
    ys = []
    for vs, dirr, tx, _ in tex:
        tw, th, px = textures[tx]
        A, B, C, D = (pts[v] for v in vs)
        for j in range(th):
            for i in range(tw):
                r, g, b = unpack(px[j * tw + i])
                if not (px[j * tw + i] & 0x8000 and min(r, g, b) > 165 and max(r, g, b) - min(r, g, b) < 60): continue
                s_, t_ = (i + 0.5) / tw, (j + 0.5) / th
                if dirr & 0x10: s_ = 1 - s_
                if dirr & 0x20: t_ = 1 - t_
                ys.append((1 - s_) * (1 - t_) * A[1] + s_ * (1 - t_) * B[1] + s_ * t_ * C[1] + (1 - s_) * t_ * D[1])
    if not ys: raise ValueError('no eye whites in the face textures')
    eye = sum(ys) / len(ys)
    U = chin - eye
    near = lambda c: sum(abs(a - b) for a, b in zip(unpack(c), skin)) < 70
    tris = []
    for vs, dirr, tx, colour in polys:
        q = [pts[v] for v in vs]
        cen = [sum(p[i] for p in q) / 4 for i in range(3)]
        if not (dirr & 0xF == 2 or (near(colour) and abs(cen[0] - cx) <= xr and cen[1] <= chin)): continue
        q = [((p[0] - cx) / U, (p[1] - eye) / U, p[2] / U) for p in q]
        for t in ((q[0], q[1], q[2]), (q[0], q[2], q[3])):
            if len({tuple(p) for p in t}) == 3: tris.append(t)
    ts = [v for v in (ray_tri((0.0, 0.0, 100.0), (0.0, 0.0, -1.0), t) for t in tris) if v is not None]
    if not ts: raise ValueError('the eye line misses the face')
    zf = 100.0 - max(ts)
    tris = [tuple((x, y, z - zf) for x, y, z in t) for t in tris]
    return tris, {'eye_line_to_chin': round(U, 3), 'half_width': round(xr / U, 3), 'triangles': len(tris)}


def colgroup(d0, d1):
    a = max(abs(d0), abs(d1)) if (d0, d1) != (180, -135) and (d0, d1) != (-135, 180) else 180
    return 'front' if a <= 30 else 'temple' if a <= 60 else 'side' if a <= 95 else 'back'


# ---- painting ----------------------------------------------------------------------------------------------------
X0, X1, Y0, Y1 = -1.15, 1.15, -0.05, 1.08        # the canvas: x half-widths (the viewer's left first), y heights


class Canvas:
    """an RGB picture filled by polygons (scanlines, pixel centres; no imaging library, so makepack runs under
    python -I): px a list of rows of [r, g, b]"""
    def __init__(self, w, h, col):
        self.w, self.h = w, h
        self.px = [[list(col) for _ in range(w)] for _ in range(h)]

    def spans(self, pts):
        """(y, x0, x1) pixel spans inside the polygon (even-odd)"""
        n = len(pts)
        ys = [p[1] for p in pts]
        for y in range(max(0, int(min(ys))), min(self.h, int(max(ys)) + 2)):
            yc = y + 0.5
            xs = []
            for k in range(n):
                (xa, ya), (xb, yb) = pts[k], pts[(k + 1) % n]
                if (ya <= yc) != (yb <= yc): xs.append(xa + (yc - ya) * (xb - xa) / (yb - ya))
            xs.sort()
            for a, b in zip(xs[::2], xs[1::2]):
                x0, x1 = max(0, int(math.ceil(a - 0.5))), min(self.w - 1, int(math.floor(b - 0.5)))
                if x0 <= x1: yield y, x0, x1

    def polygon(self, pts, col, alpha=1.0):
        for y, x0, x1 in self.spans(pts):
            row = self.px[y]
            for x in range(x0, x1 + 1):
                if alpha >= 1: row[x] = list(col)
                else: row[x] = [row[x][k] + (col[k] - row[x][k]) * alpha for k in range(3)]

    def ellipse(self, cx, cy, rx, ry, col, alpha=1.0, n=24):
        self.polygon([(cx + rx * math.cos(2 * math.pi * k / n), cy + ry * math.sin(2 * math.pi * k / n)) for k in range(n)],
                     col, alpha)

    def line(self, pts, col, width):
        r = max(0.5, width / 2)
        for (xa, ya), (xb, yb) in zip(pts, pts[1:]):
            L = math.hypot(xb - xa, yb - ya) or 1
            nx, ny = -(yb - ya) / L * r, (xb - xa) / L * r
            self.polygon([(xa + nx, ya + ny), (xb + nx, yb + ny), (xb - nx, yb - ny), (xa - nx, ya - ny)], col)
        for x, y in pts: self.ellipse(x, y, r, r, col, n=12)

    def paste(self, other, pts):
        """other's pixels inside the polygon"""
        for y, x0, x1 in self.spans(pts):
            self.px[y][x0:x1 + 1] = [list(c) for c in other.px[y][x0:x1 + 1]]


def paint_face(h, density, ss=4):
    """the face canvas (Canvas) at density * ss pixels a model unit, and that scale"""
    s = h.s
    px_u = density * ss
    CW, CH = round((X1 - X0) * h.W / 2 * px_u), round((Y1 - Y0) * h.H * px_u)
    skin = rgb(s.get('skin', '#f8c8a0'))
    cv = Canvas(CW, CH, skin)
    P = lambda x, y: ((X1 - x) / (X1 - X0) * CW, (y - Y0) / (Y1 - Y0) * CH)   # +x: the viewer's left
    ux, uy = CW / (X1 - X0), CH / (Y1 - Y0)                                    # pixels a half-width, a height
    mirror = lambda pts: [(-x, y) for x, y in pts]

    def poly(pts, col, mir=False, alpha=1.0):
        for q in ([pts, mirror(pts)] if mir else [pts]): cv.polygon([P(*p) for p in q], col, alpha)

    def line(pts, col, width, mir=False):
        for q in ([pts, mirror(pts)] if mir else [pts]): cv.line([P(*p) for p in q], col, width * uy)

    def ellipse(x, y, rx, ry, col, mir=False, alpha=1.0):
        for xx in ([x, -x] if mir else [x]): cv.ellipse(*P(xx, y), rx * ux, ry * uy, col, alpha)

    if 'shading' in s:
        # soft shadows painted into the skin, as S3's faces carry (Masqurin's, Julian's): under the fringe, in the
        # eye sockets, down the nose's shaded side, under the lower lip and along the chin; built of stacked faint
        # shapes so the edges fade. Kept off the face's sides, where it meets the flat-coloured skin polygons
        k = s['shading'].get('strength', 1.0) if isinstance(s['shading'], dict) else float(s['shading'])
        dk = rgb(s.get('skin_shade', shade(s.get('skin', '#f8c8a0'), 0.82)))
        my = s.get('mouth', {}).get('y', MOUTH_Y)
        top = CROWN_Y[min(4, h.line_front)] if hasattr(h, 'line_front') else 0.26
        for j in range(4):                                     # under the hairline
            poly([(1.2, top - 0.05), (-1.2, top - 0.05), (-1.2, top + 0.01 + 0.02 * j), (0.0, top + 0.04 + 0.03 * j),
                  (1.2, top + 0.01 + 0.02 * j)], dk, alpha=0.1 * k)
        for j in range(3):                                     # eye sockets, toward the nose
            ellipse(0.4, 0.45, 0.2 - 0.04 * j, 0.04 - 0.008 * j, dk, True, 0.07 * k)
        for j in range(3):                                     # the nose's shaded side (the viewer's right)
            poly([(-0.02, 0.63), (-0.06 - 0.015 * j, 0.67), (-0.07 - 0.015 * j, 0.73), (-0.01, 0.745)], dk, alpha=0.1 * k)
        for j in range(3):                                     # under the lower lip, the chin
            ellipse(0.0, my + 0.055, 0.12 - 0.025 * j, 0.03 - 0.006 * j, dk, False, 0.12 * k)
            poly([(0.5, 0.9 + 0.03 * j), (0.0, 0.97 + 0.01 * j), (-0.5, 0.9 + 0.03 * j), (-0.5, 1.08), (0.5, 1.08)], dk, alpha=0.08 * k)
    if 'blush' in s:
        for k in range(6): ellipse(0.5, 0.74, 0.2 - 0.025 * k, 0.05 - 0.006 * k, rgb(s['blush']), True, 0.09)
    nm = s.get('nose_mark', shade(s.get('skin', '#f8c8a0'), 0.8))
    poly([(0.0, 0.69), (-0.06, 0.745), (0.02, 0.75)], rgb(nm))                 # the nose's shadow
    if 'mouth' in s:
        m = s['mouth']; mc = rgb(m.get('colour', '#a0503c'))
        y, w = m.get('y', MOUTH_Y), m.get('w', 0.1); op = m.get('open', 0.0)
        # the disc's mouths are seldom symmetric: a mark off to one side (Synbios, Syntesis), one corner up
        # (Medion, Justin), two short strokes (Julian, Murasame), wide and flat (Irene) or a dot (Kate)
        ox = m.get('offset', 0.0)
        sm = m.get('smile', 0.006); cl, cr = m.get('corners', [sm, sm])
        if op:
            poly([(ox + w, y - cl), (ox, y - 0.004), (ox - w, y - cr), (ox - w * 0.5, y + op), (ox + w * 0.5, y + op)], mc)
        else:
            lift = lambda u: (cl if u > 0 else cr) * max(0.0, (abs(u) - 0.4) / 0.6)
            g = m.get('gap', 0.0)
            for us in ([(1, 0.4, g), (-g, -0.4, -1)] if g else [(1, 0.4, -0.4, -1)]):
                line([(ox + w * u, y - lift(u)) for u in us], mc, m.get('thick', 0.012))
        lip = m.get('lip', 1.0)
        if lip and not op:
            # the lower lip: a short shade under the mouth, as the disc's small mouths have it
            line([(ox + w * 0.45, y + 0.022), (ox - w * 0.45, y + 0.022)],
                 tuple(round(b + (a - b) * lip / 3) for a, b in zip(mc, skin)), 0.01)
    if 'eyes' in s: eyes(cv, s['eyes'], s.get('brows'), P, ux, uy, skin)
    paint = list(s.get('paint', []))
    if 'headband' in s:
        hb = s['headband']; y0 = hb.get('y', 0.3); y1 = y0 + hb.get('height', 0.07)
        paint.insert(0, {'poly': [(1.2, y0), (-1.2, y0), (-1.2, y1), (1.2, y1)], 'colour': hb['colour']})
    for item in paint:
        col = rgb(item['colour'])
        if 'poly' in item: poly(item['poly'], col, item.get('mirror'))
        elif 'line' in item: line(item['line'], col, item.get('width', 0.03), item.get('mirror'))
        elif 'ellipse' in item: ellipse(*item['ellipse'], col, item.get('mirror'))
    return cv, px_u


def eyes(cv, e, b, P, ux, uy, sk):
    """both eyes (the model's left at +x) and their brows, as the disc's young faces draw them (docs/ART_STYLE.md,
    Eyes): wide and low, a nearly flat top under a thick dark upper lid that turns down a little past the outer
    corner, no lashes; an iris 0.42 of the eye's width filling its height, dark under the lid and light below, a
    narrow upright pupil, one large highlight high on the iris and a small one low; the white only small shaded
    wedges either side; the lower lid a short light stroke on the outer half, or dark ("lower": "dark")"""
    x0, y0, w, h = e.get('x', EYE_X), e.get('y', EYE_Y), e.get('w', EYE_W), e.get('h', EYE_H)
    tilt = math.radians(e.get('tilt', 4))
    white, lid = rgb(e.get('white', '#eef0f4')), rgb(e.get('lid', '#2a1a14'))
    iris, light = rgb(e.get('iris', '#3060c0')), rgb(e.get('iris_light', '#88b8f0'))
    shadow_w = tuple(round(v * 0.78) for v in white)
    iw = e.get('iris_w', 0.42)    # the iris's width, of the eye's (Synbios, Medion, Hazuki's textures: 0.41-0.43)
    for side in (1, -1):
        def pt(u, v):                    # u -1 inner .. 1 outer corner, v -1 top .. 1 bottom (of h/2)
            return side * (x0 + u * w / 2), y0 + v * h / 2 - u * math.sin(tilt) * w / 2 * 0.6
        n = 14
        us = [-1 + 2 * k / n for k in range(n + 1)]
        tp, bt_ = e.get('top', 0.3), e.get('bottom', 0.85)
        upper = [pt(u, -0.95 * (1 - u * u) ** tp + 0.12 * (1 - u) / 2) for u in us]           # flat top, inner corner low
        lower = [pt(u, bt_ * (1 - u * u) ** 0.55) for u in reversed(us)]
        almond = [P(*p) for p in upper + lower]
        layer = Canvas(cv.w, cv.h, white)
        layer.polygon([P(*p) for p in upper] + [P(*pt(1, -0.45)), P(*pt(-1, -0.45))][::-1], shadow_w)  # under the lid
        cu, cvv = -0.08, 0.1
        rx, ry = iw, 1.2                                  # in u, v units: as wide as iw of the eye, taller than it
        for k in range(24):                               # the iris: bands, dark under the lid to light below
            f0, f1 = k / 24, (k + 1) / 24
            g = max(0.0, (f0 - 0.3) / 0.7)
            col = tuple(round(iris[i] * (0.45 + 0.55 * min(1.0, f0 / 0.3)) if f0 < 0.3 else iris[i] + (light[i] - iris[i]) * g)
                        for i in range(3))
            band = []
            for f in (f0, f1):
                v = cvv - ry + 2 * ry * f
                half = rx * math.sqrt(max(0.0, 1 - ((v - cvv) / ry) ** 2))
                band.append((P(*pt(cu + half, v)), P(*pt(cu - half, v))))
            layer.polygon([band[0][0], band[0][1], band[1][1], band[1][0]], col)
        dark = tuple(v // 5 for v in iris)
        ring = [P(*pt(cu + rx * math.cos(a), cvv + ry * math.sin(a))) for a in (2 * math.pi * k / 24 for k in range(25))]
        layer.line(ring, tuple(v // 3 for v in iris), 0.012 * uy)
        layer.polygon([P(*pt(cu + 0.4 * rx * math.cos(a), cvv - 0.1 + 0.6 * math.sin(a))) for a in
                       (2 * math.pi * k / 16 for k in range(16))], dark)                  # the pupil, narrow, upright
        for hu, hv, r in ((cu + 0.35 * rx, -0.35, 0.22), (cu - 0.3 * rx, 0.55, 0.09)):     # highlights, both eyes alike
            hx, hy = P(*pt(hu, hv)); rr = r * e.get('shine', 1.0) * w / 2 * ux
            layer.ellipse(hx, hy, rr, rr, (255, 255, 255))
        cv.paste(layer, almond)
        lw = e.get('lid_width', 0.45)                   # the upper lid's thickness at its outer end, of h/2
        top = [pt(u, -0.95 * (1 - u * u) ** tp + 0.12 * (1 - u) / 2 - lw * (0.35 + 0.65 * (u + 1) / 2)) for u in us]
        flick = [pt(1.12, -0.3), pt(1.06, 0.1)]       # the lid's dark end turned down past the outer corner
        cv.polygon([P(*p) for p in upper + flick + top[::-1]], lid)
        if e.get('lower') == 'dark':                   # a dark lower lid on the outer part (Medion, Marky)
            cv.line([P(*pt(u, bt_ * max(0.0, 1 - u * u) ** 0.55)) for u in (0.0, 0.35, 0.7, 0.95, 1.06)], lid, 0.016 * uy)
        else:
            cv.line([P(*pt(u, bt_ * (1 - u * u) ** 0.55)) for u in (0.15, 0.45, 0.75, 0.95)],
                    tuple((a + c) // 2 for a, c in zip(lid, sk)), 0.01 * uy)
        if b:
            # bars close over the eyes, often the hair's colour: Medion's broad arcs, Murasame's straight bars sloping
            # down to the nose, Syntesis's and Hayward's long thin arcs, Irene's short blocks
            bc = rgb(b.get('colour', '#3a2010'))
            by, bw, bx = b.get('y', y0 - h * 0.85), b.get('w', w), x0 + b.get('x', 0.0)
            bt, ar = math.radians(b.get('tilt', 6)), b.get('arch', 0.012)
            th, tap = b.get('thick', 0.03), b.get('taper', 1.0)
            mid = [(bx - bw / 2 + bw * k / 6, by - math.sin(math.pi * k / 6) * ar - (k / 6 - 0.5) * math.sin(bt) * bw * 0.5)
                   for k in range(7)]                                    # inner end (k 0) to outer
            half = [th / 2 * (1 - (1 - tap) * k / 6) for k in range(7)]
            cv.polygon([P(side * x, yy - t) for (x, yy), t in zip(mid, half)] +
                       [P(side * x, yy + t) for (x, yy), t in reversed(list(zip(mid, half)))], bc)


def sample(canvas, px_u, h, corners, density):
    """a texture for a polygon of these head-frame corners (A B C D): (w, h, 15-bit words), each texel the mean of
    3 x 3 canvas samples through the corners' bilinear map"""
    L = lambda a, b: math.dist(a, b)
    A, B, C, D = corners
    dx, dy = density if isinstance(density, tuple) else (density, density)     # texels a unit across, down
    tw = min(64, max(8, -(-round(max(L(A, B), L(D, C)) * dx) // 8) * 8))
    th = min(64, max(2, round(max(L(A, D), L(B, C)) * dy)))
    uv = [h.face_xy(p) for p in corners]
    CW, CH = canvas.w, canvas.h
    to_px = lambda x, y: ((X1 - x) / (X1 - X0) * CW, (y - Y0) / (Y1 - Y0) * CH)
    pix = canvas.px
    out = []
    n = 3
    for j in range(th):
        for i in range(tw):
            acc = [0, 0, 0]
            for sj in range(n):
                for si in range(n):
                    s_, t_ = (i + (si + 0.5) / n) / tw, (j + (sj + 0.5) / n) / th
                    x = (1 - s_) * (1 - t_) * uv[0][0] + s_ * (1 - t_) * uv[1][0] + s_ * t_ * uv[2][0] + (1 - s_) * t_ * uv[3][0]
                    y = (1 - s_) * (1 - t_) * uv[0][1] + s_ * (1 - t_) * uv[1][1] + s_ * t_ * uv[2][1] + (1 - s_) * t_ * uv[3][1]
                    cx, cy = to_px(x, y)
                    c = pix[min(CH - 1, max(0, int(cy)))][min(CW - 1, max(0, int(cx)))]
                    for k in range(3): acc[k] += c[k]
            out.append(word(*(min(255, round(v / n / n)) for v in acc)))
    return tw, th, out


# ---- the mesh ----------------------------------------------------------------------------------------------------
def build(spec):
    """-> (headgear.Mesh in the head frame, its faces' textures numbered from 0, [(w, h, words)], its chin)"""
    h = Head(spec)
    s = spec
    M = headgear.Mesh()
    col = lambda c: headgear.colour(c)
    skin = s.get('skin', '#f8c8a0'); skin_shade = s.get('skin_shade', shade(skin, 0.82))
    hair = s.get('hair', '#603018')
    line = dict(front=2, temple=3, side=4, back=7); line.update(s.get('hairline', {}))
    h.line_front = line['front']
    n = len(COLS)
    is_hair = lambda b, c: b < line[colgroup(COLS[c], COLS[(c + 1) % n])]
    # vertices: grown where every cell about them is hair
    ids = {}
    for r in range(8):
        for c in range(n):
            if r == 0 and c: ids[r, c] = ids[0, 0]; continue
            around = [(b, cc % n) for b in (r - 1, r) if 0 <= b < 7 for cc in (c - 1, c)] if r else [(0, cc) for cc in range(n)]
            p = h.ring(r, COLS[c])
            if around and all(is_hair(b, cc) for b, cc in around):
                # facets: every other column of the shell out, its neighbours in: ridges running down from the
                # crown like locks, so the gouraud light breaks on them as on the disc's hair (one colour; the
                # shading comes from the faces' angles). Alternating by row as well striped the back across
                f = s.get('facet', 0.0) * ((1.0 if c % 2 else -0.5) if r else 0.0)
                p = h.grow(p, h.volume * (1 + f))
            ids[r, c] = M.point(p)
    centre_at = lambda y: (0.0, y, 0.0)
    textured = []
    # the crown and the underside are fans: two of their triangles of one colour make one quad (as the disc's heads
    # spend their polygons on the face and the hair's outline, not on what the camera hardly sees)
    u = M.point((0.0, 0.88 * h.H, 0.12 * h.D / 2))
    for c in range(0, n, 2):
        a, b_, d = ids[1, c], ids[1, (c + 1) % n], ids[1, (c + 2) % n]
        if is_hair(0, c) == is_hair(0, c + 1):
            M.quad(orient(M, [ids[0, 0], d, b_, a], centre_at(0.3 * h.H)), col(hair if is_hair(0, c) else skin))
        else:
            for cc, q in ((c, [ids[0, 0], b_, a, ids[0, 0]]), (c + 1, [ids[0, 0], d, b_, ids[0, 0]])):
                M.quad(orient(M, q, centre_at(0.3 * h.H)), col(hair if is_hair(0, cc) else skin))
        a, b_, d = ids[7, c], ids[7, (c + 1) % n], ids[7, (c + 2) % n]
        c1, c2_ = col(hair if is_hair(6, c) else skin_shade), col(hair if is_hair(6, (c + 1) % n) else skin_shade)
        if c1 == c2_:
            M.quad(orient(M, [a, b_, d, u], (0.0, 0.5 * h.H, 0.0)), c1)
        else:
            M.quad(orient(M, [a, b_, u, a], (0.0, 0.5 * h.H, 0.0)), c1)
            M.quad(orient(M, [b_, d, u, b_], (0.0, 0.5 * h.H, 0.0)), c2_)
    for b in range(1, 7):
        for c in range(n):
            c2 = (c + 1) % n
            q = [ids[b, c], ids[b, c2], ids[b + 1, c2], ids[b + 1, c]]
            hair_cell = is_hair(b, c)
            face = not hair_cell and abs(COLS[c]) <= h.face_cols and abs(COLS[c2]) <= h.face_cols
            ymid = sum(M.pts[i][1] for i in q) / 4
            q = orient(M, q, centre_at(ymid))
            if face: textured.append(q)
            else: M.quad(q, col(hair if hair_cell else skin))
    if 'headband' in s: headband(M, h, s['headband'], ids, is_hair, col)
    # the neck: a short wide stub. The disc's head parts end at the chin (the body's collar or scarf brings the
    # rest), so the head is placed by its chin and the neck only reaches a little below it into the body; seen
    # from the front it is about 0.6 of the face's width
    nl, nr = s.get('neck', (0.3, 0.32)); nr *= h.W
    zc = 0.1 * h.D / 2
    top = [M.point((nr * math.cos(a), 0.72 * h.H, zc + nr * math.sin(a))) for a in (0.785, 2.356, 3.927, 5.498)]
    bot = [M.point((nr * math.cos(a), h.H + nl, zc + nr * math.sin(a))) for a in (0.785, 2.356, 3.927, 5.498)]
    for k in range(4):
        if k == 0 and 'nape' in s: continue                # its back, under the nape's hair
        M.quad(orient(M, [top[k], top[(k + 1) % 4], bot[(k + 1) % 4], bot[k]], (0.0, h.H, zc)), col(skin_shade))
    skull = list(M.pts)
    ears(M, h, s.get('ears', 'human'), col(skin), col(skin_shade))
    for sp in s.get('spikes', []): spike(M, h, sp, col(sp.get('colour', hair)))
    for lk in s.get('locks', []): lock(M, h, lk, col(lk.get('colour', hair)))
    for cu in s.get('curtain', []): curtain(M, h, cu, col(cu.get('colour', hair)))
    if 'nape' in s: nape(M, h, s['nape'], col(s['nape'].get('colour', hair)))
    if s.get('gear'):                                   # headgear.py's shapes, fitted to the skull and neck
        G = headgear.build(s['gear'], skull)
        base = len(M.pts); M.pts += G.pts
        for idx, c, double, out, tex, sort in G.faces: M.quad([base + i for i in idx], c, double, out, tex, sort)
    # the face's textures. As the disc's, the eyes' polygons spend their texels across more than down (Synbios's
    # eye 24 x 8 texels on a 1.81 x 1.31 polygon, Medion's and Hazuki's 48 x 14 on 1.6 x 1.0): sharp lid lines
    # across, the vertical stretch softening them; the rest of the face plainer
    density = s.get('texel', 16)
    eye_density = tuple(s.get('eye_texel', (26, 12)))
    canvas, px_u = paint_face(h, max(density, *eye_density))
    e = s.get('eyes')
    def on_eye(corners):
        if e is None: return False
        xs, ys = zip(*(h.face_xy(p) for p in corners))
        ex, ey, ew, eh = e.get('x', EYE_X), e.get('y', EYE_Y), e.get('w', EYE_W), e.get('h', EYE_H)
        return any(min(xs) < sx * ex + ew / 2 and max(xs) > sx * ex - ew / 2 for sx in (1, -1)) and \
            min(ys) < ey + eh * 0.6 and max(ys) > ey - eh * 0.8
    textures = []
    for q in textured:
        corners = [M.pts[i] for i in q]
        textures.append(sample(canvas, px_u, h, corners, eye_density if on_eye(corners) else (density, density)))
        M.quad(q, 0, tex=len(textures) - 1)
    return M, textures, h.ring(7, 0)


def orient(M, q, inside):
    """the polygon's corners in the order that turns it away from `inside` (a triangle keeps its repeated corner
    last)"""
    P = M.pts
    a, b, c = (P[i] for i in q[:3])
    u = [b[k] - a[k] for k in range(3)]; v = [c[k] - a[k] for k in range(3)]
    nrm = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
    cen = [sum(P[i][k] for i in q) / 4 for k in range(3)]
    if sum(nrm[k] * (cen[k] - inside[k]) for k in range(3)) >= 0: return q
    return [q[0], q[2], q[1], q[0]] if q[3] == q[0] else [q[0], q[3], q[2], q[1]]


def ears(M, h, e, skin, shade_):
    if isinstance(e, str): e = {'type': e}
    if e.get('type', 'human') == 'none': return
    for side in (1, -1):
        deg = side * 97
        top, bot = h.surface(deg, 0.53), h.surface(deg, 0.71)
        mid = tuple((top[i] + bot[i]) / 2 for i in range(3))
        out = lambda p, d: (p[0] + side * d, p[1], p[2])
        if e['type'] == 'elf':
            L = e.get('length', 0.6) * h.W
            tip = (mid[0] + side * L, mid[1] - e.get('rise', 0.12) * h.H, mid[2] + e.get('back', 0.25) * h.D / 2)
            crease = out(mid, 0.06 * h.W)
            a, t, c, b = M.point(out(top, 0.02)), M.point(tip), M.point(crease), M.point(out(bot, 0.02))
            M.quad([a, t, c, a], skin, True)
            M.quad([c, t, b, c], shade_, True)
        else:
            k = e.get('size', 1.0)
            a, b = M.point(out(top, 0.0)), M.point(out(bot, 0.0))
            c = M.point((bot[0] + side * 0.04 * k * h.W, bot[1] - 0.03 * h.H, bot[2] + 0.14 * k * h.D / 2))
            d = M.point((top[0] + side * 0.07 * k * h.W, top[1] - 0.01 * h.H - 0.04 * (k - 1) * h.H,
                         top[2] + 0.16 * k * h.D / 2))
            M.quad([a, d, c, b], skin, True)


def tangents(h, deg, y):
    p = h.surface(deg, y, True)
    pa, pb = h.surface(deg + 5, y, True), h.surface(deg, min(1.0, y + 0.03), True)
    u = [pa[i] - p[i] for i in range(3)]; v = [pb[i] - p[i] for i in range(3)]
    nu, nv = math.sqrt(sum(x * x for x in u)) or 1, math.sqrt(sum(x * x for x in v)) or 1
    return p, [x / nu for x in u], [x / nv for x in v]


def spike(M, h, sp, colour):
    deg, y = sp['at']
    p, u, v = tangents(h, deg, y)
    w = sp.get('width', 0.25) * h.W / 2
    sink = [h.middle[i] + (p[i] - h.middle[i]) * 0.97 for i in range(3)]    # a little into the shell
    dx, dy, dz = sp['dir']
    tip_p = (p[0] + dx * h.W / 2, p[1] + dy * h.H, p[2] + dz * h.D / 2)
    if 'root' in sp:
        # a blade, as Synbios's spikes: the base a long narrow triangle along the spike's sweep, its point toward
        # the tip and its wide end trailing behind, so the spike tapers from a broad root into a long point
        nrm = [p[i] - h.middle[i] for i in range(3)]; L = math.sqrt(sum(x * x for x in nrm)) or 1
        nrm = [x / L for x in nrm]
        dvec = [tip_p[i] - p[i] for i in range(3)]
        dn = sum(dvec[i] * nrm[i] for i in range(3))
        along = [dvec[i] - dn * nrm[i] for i in range(3)]; L = math.sqrt(sum(x * x for x in along))
        along = [x / L for x in along] if L > 1e-6 else u
        across = [nrm[1] * along[2] - nrm[2] * along[1], nrm[2] * along[0] - nrm[0] * along[2],
                  nrm[0] * along[1] - nrm[1] * along[0]]
        back = sp['root'] * h.W / 2
        base = [M.point(tuple(sink[i] + along[i] * w * 0.5 for i in range(3))),
                M.point(tuple(sink[i] - along[i] * back + across[i] * w for i in range(3))),
                M.point(tuple(sink[i] - along[i] * back - across[i] * w for i in range(3)))]
    else:
        base = [M.point(tuple(sink[i] + w * (math.cos(a) * u[i] + math.sin(a) * v[i]) for i in range(3)))
                for a in (0.0, 2.094, 4.189)]
    tip = M.point(tip_p)
    axis = tuple((sink[i] * 2 + tip_p[i]) / 3 for i in range(3))
    for k in range(3):
        M.quad(orient(M, [base[k], base[(k + 1) % 3], tip, base[k]], axis), colour)


def lock(M, h, lk, colour):
    (d0, d1), y0 = lk['from'], lk.get('y', 0.2)
    a, b = h.surface(d0, y0, True), h.surface(d1, y0, True)
    td, ty = lk['tip']
    t = h.surface(td, ty)
    out = lk.get('out', 0.08) * h.D / 2
    ax = (0.0, t[1], 0.0)
    r = math.dist((t[0], t[2]), (0, 0)) or 1
    tip = (t[0] + (t[0] / r) * out, t[1], t[2] + (t[2] / r) * out)
    m = tuple((a[i] + b[i]) / 2 for i in range(3))
    rm = math.dist((m[0], m[2]), (0, 0)) or 1
    rg = lk.get('ridge', 0.1) * h.D / 2
    ridge = (m[0] + m[0] / rm * rg, m[1] + (tip[1] - m[1]) * 0.3, m[2] + m[2] / rm * rg)
    ia, ib, it = M.point(a), M.point(b), M.point(tip)
    inside = (0.0, (a[1] + tip[1]) / 2, 0.0)
    if not rg:                                                     # one flat triangle
        M.quad(orient(M, [ia, ib, it, ia], inside), colour, sort=0xC1); return
    ir = M.point(ridge)
    M.quad(orient(M, [ia, ir, it, ia], inside), colour, sort=0xC1)
    M.quad(orient(M, [ir, ib, it, ir], inside), colour, sort=0xC1)


def curtain(M, h, cu, colour):
    stripe = headgear.colour(cu['stripe']) if 'stripe' in cu else colour      # every other strand
    d0, d1 = cu.get('from', 100), cu.get('to', -100)
    n = cu.get('segments', 8)
    span = (d1 - d0) % 360                                       # 100 to -100: through the back
    y, L, fl = cu.get('y', 0.45), cu.get('length', 1.4) * h.H, cu.get('flare', 1.25)
    jag, back = cu.get('jag', 0.25) * h.H, cu.get('back', 0.0) * h.D / 2
    tops, bots = [], []
    for k in range(n + 1):
        deg = d0 + span * k / n
        p = h.surface(deg, y, True)
        tops.append(M.point(p))
        bots.append(M.point((p[0] * fl, p[1] + L, p[2] * fl + back)))
    for k in range(n):
        inside = (0.0, M.pts[tops[k]][1] + L / 2, back / 2)
        c = stripe if k % 2 else colour
        M.quad(orient(M, [tops[k], tops[k + 1], bots[k + 1], bots[k]], inside), c, True)
        if jag:
            a, b = M.pts[bots[k]], M.pts[bots[k + 1]]
            tip = M.point(tuple((a[i] + b[i]) / 2 for i in range(3)))
            M.pts[tip] = (M.pts[tip][0], M.pts[tip][1] + jag * (1 if k % 2 else 0.55), M.pts[tip][2])
            M.quad(orient(M, [bots[k], bots[k + 1], tip, bots[k]], inside), c, True)


def headband(M, h, hb, ids, is_hair, col):
    """a band round the head as Julian's: painted across the face's textures (paint_face), flat quads just off the
    lattice where it passes over hair or the sides (each column's points taken along the lattice's own edges, so
    the band sits on the shell whether a point was grown or not); "tails": two strips hanging from a knot behind"""
    y0, y1 = hb.get('y', 0.3) * h.H, (hb.get('y', 0.3) + hb.get('height', 0.07)) * h.H
    colour = col(hb['colour'])
    n = len(COLS)

    def on_column(c, y):
        pts = [M.pts[ids[r, c]] for r in range(8)]
        for a, b in zip(pts, pts[1:]):
            if a[1] <= y <= b[1] and b[1] > a[1]:
                f = (y - a[1]) / (b[1] - a[1]); q = [a[i] + (b[i] - a[i]) * f for i in range(3)]
                return (q[0] * 1.03, q[1], q[2] * 1.03)
        return pts[-1]
    band_of = lambda y: max(r for r in range(7) if CROWN_Y[min(r, 4)] * h.H <= y) if y < CROWN_Y[4] * h.H else 4
    b = band_of((y0 + y1) / 2)
    top = [M.point(on_column(c, y0)) for c in range(n)]
    bot = [M.point(on_column(c, y1)) for c in range(n)]
    for c in range(n):
        c2 = (c + 1) % n
        face = not is_hair(b, c) and abs(COLS[c]) <= h.face_cols and abs(COLS[c2]) <= h.face_cols
        if face: continue                                  # painted there
        M.quad(orient(M, [top[c], top[c2], bot[c2], bot[c]], (0.0, (y0 + y1) / 2, 0.0)), colour)
    if hb.get('tails'):
        L = hb['tails'] * h.H
        knot = M.pts[top[COLS.index(180)]]
        for side in (1, -1):
            a = M.point((knot[0], knot[1], knot[2] + 0.05))
            b_ = M.point((knot[0] + side * 0.08 * h.W, knot[1] + L, knot[2] + 0.2 * h.D / 2))
            c_ = M.point((knot[0] + side * 0.17 * h.W, knot[1] + L * 0.9, knot[2] + 0.16 * h.D / 2))
            M.quad([a, b_, c_, a], colour, True)


def nape(M, h, na, colour):
    """the back hair brought down to a point over the neck, as Synbios's: a fan from the shell at the nape (from
    -"width" to +"width" degrees through the back) to a point "length" (of H) below it"""
    wd, n, y = na.get('width', 110), na.get('segments', 4), na.get('y', 0.78)
    pts = [h.surface(180 - wd + 2 * wd * k / n, y, True) for k in range(n + 1)]
    mid = h.surface(180, y, True)
    apex = (mid[0], mid[1] + na.get('length', 0.35) * h.H, mid[2] * na.get('in', 0.75))    # in toward the neck
    ia = M.point(apex)
    ids = [M.point(q) for q in pts]
    inside = (0.0, mid[1], 0.0)
    for k in range(n):
        M.quad(orient(M, [ids[k], ids[k + 1], ia, ids[k]], inside), colour)


def placed(spec, anchor):
    """build(spec) moved so its chin sits on anchor (x, y, z, model space: the host head's chin), scaled by "scale"
    about it and raised by "lift" -> (Mesh, textures)"""
    M, textures, neck = build(spec)
    k, lift = spec.get('scale', 1.0), spec.get('lift', 0.0)
    M.pts = [tuple(anchor[i] + (p[i] - neck[i]) * k - (lift if i == 1 else 0) for i in range(3)) for p in M.pts]
    return M, textures
