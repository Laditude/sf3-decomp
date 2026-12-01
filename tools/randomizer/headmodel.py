"""New heads made from nothing for a combat model (makepack.py: a stage's "head": {"new": {...}}), at the disc's own
level of detail: about a hundred polygons, the hair and the back and sides of the head flat-coloured (gouraud-lit
by the engine from the vertex normals), the face in textured polygons, each with its own small texture painted
for that polygon (as S3's heads have: Synbios's 94 polygons, 22 textures of 8-40 x 3-27 texels).

The head is built in its own frame: x across (+x the model's left, on the viewer's RIGHT as it faces them in the
game: Minto's feather at +x shows right of her face in Beetle, 9 Nov 2026; the review renders before then drew mirror
images, so their "viewer's left" in the notes below is +x, the model's left), y down from the top of the skull (0)
to the chin (H), z from front (-) to back (+), the middle of the skull at x = z = 0. "mirror": true builds the head
with its one-sided parts on the other side (mirror_spec: a spec made the wrong way round against its art).
It is then moved so its chin sits on the host head's chin (makepack.chin_anchor).

  skull   a lattice of rings round the head: r0 the crown, r1-r4 the cranium (CROWN_Y), r5-r7 from r4 down to the
          jaw line (JAW: the chin in front, the jaw's angle under the ears, the nape behind), ten columns (COLS:
          degrees from the face, + toward +x). Its cells are hair or skin by the hairline; hair cells are pushed out
          from the middle ("volume"), skin cells in front (columns within 60 degrees) are the textured face, or,
          with "face", the face is built on a disc face's own polygons in their place (disc_face: a few large
          planes over few points of its own, as the disc's faces are lit).
  face    painted in front view (paint_face: x in half-widths, + the model's left; y in heights), the skin and its
          soft shading on one canvas and the features hard-edged on another, and sampled into each face cell's
          texture through its corners (VDP1 maps a texture's corners A B C D, top left clockwise, onto the polygon's
          four points), "texel" texels a model unit: a feature texel is the feature at the texel's middle (the
          texel grid's hard steps, as the disc's pixel art), a skin texel the mean about it.

Spec (every key optional; sizes of the face in fractions: x of the half-width W/2, y of the height H, z of D/2):
    "size": [W, H, D]  model units, the skull from its top to the chin (3.2, 3.9, 3.5: Synbios's); "scale", "lift"
    "neck": [length, radius]  below the chin (0.3 units) and half-width (0.32 of W): a stub into the body
    "skin": "#rrggbb", "skin_shade": (darker skin: neck, under the jaw, inner ears), "hair": "#rrggbb"
    "volume": 1.14    the hair's distance from the middle of the head, against the skull's
    "tonsure": 2      the crown's first rows of cells bare skin on the skull, the hair a ring round them (a monk's,
                      an old man's bald crown with tufts at the sides)
    "flat_top": {"y": -0.1, "spread": 1.0}   the crown's rows level at y (of H, above the skull's top below 0),
                      their edge straight over row 2's shell (spread of it): a flat-top haircut (hairline front 2)
    "hair_stripe": "#.."  the shell's cells 30 to 60 and 95 to 135 degrees each side in this shade
    "lines": {"count": 5, "spread": 0.6, "width": 0.05, "from": 0.2, "to": 0.6, "colour": darker hair}   strand
                      lines lying on the shell from the front hairline over the crown to the back (Hawel's combed
                      hair), thin strips just off it
    "hairline": {"front": 2, "temple": 3, "side": 4, "back": 7}   rows of cells from the crown that are hair, by
                      column: front (within 30 degrees), temple (60), side (95), back; "behind" (95 to 135, behind
                      the ears) the back's unless given. With "shell": false hair cells are not drawn (free) and the
                      masses must cover them; skin cells under the masses cost a polygon each
    "nose": 0.14, "chin": [x, y, z] the chin's point (JAW[0])
    "ears": "human" | "elf" | {"type": "elf", "length": 0.6, "rise": 0.12, "back": 0.25} | {"type": "human",
            "size": 1.3}
    "jaw": 0.5       the face's outline from the eye line to the chin, between Synbios's slim face (0) and
                      Julian's full one (1); "facet": 0.06 the hair shell's ridges
    "face": "Synbios" | "Synbios:0" (its lowest tier unless said) | {"Synbios": 0.5, "Julian": 0.5}   the face's
                      shape (jaw, cheeks, nose, brow) taken from disc heads (makepack.py reads them into "_face": [(weight, face_ref's triangles)]):
                      the face lattice's points put on them, weighted (Head.fit); "jaw" then unused. The face's
                      polygons are one of these faces' own (disc_face), tried heaviest first, of equals in the order
                      named, until one fits (M.face_mesh which, M.face_rejects why not the others)
    "face_mesh": "Synbios" (that face's polygons only) | false (the lattice's cells, as before 4 Nov)
    "face_sides": 97 the angle the disc face's sides are drawn forward to end at (past 75 degrees; 0 as they are)
    "skin_texel": 8  texels a unit on face polygons with nothing drawn on them (one colour: 8 x 2 texels)
    "shading": 1.0   soft shadows painted in the face (hairline, eye sockets, nose, lip, chin)
    "nape": {"width": 110, "length": 0.35, "segments": 4}   the back hair down to a point over the neck
    "headband": {"y": 0.3, "height": 0.07, "colour": "#..", "tails": 0.5, "ring": false}   painted across the face,
                      flat quads over the hair, tails from a knot behind; "ring": quads over the face too (a bald head)
    "eyes": {"shape": "lens" (pointed corners, the lid thinning to them; most disc faces) | "block" (Julian's,
             Justin's, Irene's), "x": 0.48 (with "face": where its eyes sit), "y": 0.53, "w": 0.54, "h": 0.16, "tilt": 3 (degrees, outer corner up),
             "lid": "#..", "lid_h": 0.32 (the lid's depth over the iris, of h), "lid_ext": 0.12 (past the outer
             corner), "corners": [0.25, 0.0] (lens: the inner and outer corners' heights, v -1 top .. 1 bottom),
             "wrap": 0.5 (block: how far the bar runs down the outer side), "round": 0.3 (the top's arch; block: the
             bottom corners' cut), "iris": "#..", "iris_light": "#..", "iris_dark": (near black), "iris_w": 0.42,
             "iris_x": -0.06, "iris_split": [0.0, 0.55] (lens; block [0.3, 0.68]: near black down to the first,
             colour to the second, light below), "pupil": true, "white": "#..", "white_shade": "#..", "shine": 1.0
             (the highlight block's size), "lower": "dark" | "none" (lens: a thin dark line under the outer part
             by default; block: a dark lower lid), "under": a row of skin shadow under the eye (block's default),
             "runs": [-1, -0.8, -0.6, -0.4, -0.15, 0.15, 0.4, 0.6, 0.8, 1] (the edges' level runs across the eye),
             "iris_right": "#.." (and "iris_light_right", "iris_dark_right": the model's right eye its own, odd
             eyes), "glasses": {"colour": "#..", "r": 0.6 (of the eye's width), "thick": 0.034, "dy": -0.1 (of
             its height), "arms": true, "glint": true} (round rims painted about each eye where it sits)}
             no lashes (docs/ART_STYLE.md). With "face" the eyes go where its own sit (face_ref "eye_at": inside its
             eye polygon, about 0.1 U above the eye line); "x" still sets their spacing
    "brows": {"y": just over the lid, "gap": 0.012, "w": 1.05 of the eye's, "x": 0.02 (shifted out), "thick":
             0.035, "colour": "#..", "tilt": 0 (degrees, outer end up: stern; below 0 gentle), "arch": 0.006,
             "taper": 1.0 (the outer end's thickness, of the inner's)}
    "mouth": {"y": 0.82, "w": 0.1 (half its width, of W/2: the disc's men's 0.15-0.21), "colour": "#.." (a dark
             skin brown), "open": 0.0, "corners": [left, right]
             (each end's step up; "smile" both), "offset": 0.0 (toward the model's left), "gap": 0.0 (a break in the
             middle, of w: two strokes), "thick": 0.02, "lip": 1.0 (the lit lip and chin blocks' strength, 0 none)}
    "nose_mark": "#.." (the block under the nose's tip), "nose_paint": {"y": 0.725 (the tip), "side": "#..", "bridge":
             "#.." (false: none)}
    "eye_lift": -0.1 the eyes' and brows' middle against the eye line, in U (negative up; with "face" read from
             the faces' own eyes, face_ref "eye_mid")
    "blush": "#.." (cheeks), "paint": [{"poly" | "line": [[x, y], ...], "ellipse": [x, y, rx, ry], "colour": "#..",
             "width": 0.03 (lines), "mirror": true}]   (hair over the forehead, marks, a circlet's front)
    "spikes": [{"at": [deg, y], "dir": [x, y, z], "width": 0.25, "root": 0.5, "colour": optional}]   3-sided
                      spikes of hair; "root": a blade, its base trailing that far behind (half-widths)
    "locks":  [{"from": [deg, deg], "y": 0.2, "tip": [deg, y], "out": 0.08, "ridge": 0.1, "swell": 0.3,
               "tip_w": 0.0, "round": 0.03, "tuck": 0.92}]   fringe over the face (two triangles folded along a
                      ridge "swell" of the way down, out "ridge"; 0 one flat triangle), its root inside the shell
                      ("tuck" of its distance out). A thick fringe: broad overlapping locks, ridge 0.2 or more, swell
                      0.45; "tip_w" a blunt, rounded end that wide (of the root's width): a thick clump, not a point
    "sideburns": {"from": 64, "to": 94, "y": 0.7, "tip": 0.45, "out": 0.03, "rows": 2, "sides": [1, -1]}   hair
                      lying down the side of the face in front of the ear from under the shell's side edge (in
                      place of locks hung there, which stood off the face as chevrons)
    "curtain": [{"from": deg, "to": deg, "y": 0.45, "length": 1.4, "flare": 1.25, "segments": 8, "jag": 0.25,
                 "back": 0.0, "stripe": "#..", "lift": 0.0, "lengths": [...], "near": false}]   long hair hanging
                      from the shell, through the back (100 to -100 by 180), every other strand in "stripe"; across
                      the front (-70 to 70), "near" and lifted off the shell, a fringe joined to the hair
    "shell": false   the hair shell's cells not drawn (hair all "clumps" and "masses", covering the skull)
    "masses": [{"cols": [[[deg, y, out] | [x, y, out, "f" | "b"], ...], ...], "facet": 0.0, "mirror": false,
                "closed": false, "hang": 0.62, "near": false, "colour": hair}]   solid sheets of hair (mass): columns
                      of points from root to tip side by side, joined into one surface; the head's own hair shape
                      without the gaps strands leave (the owner, 1 Dec)
    "clumps": [{"path": [[deg, y, out], ...], "width": 0.2, "ridge": 0.05, "hang": 0.62, "near": false,
                "mirror": false, "colour": hair}]   the hair traced lock by lock from the art (clump): each a strip
                      along its spine over the head, a roof along it; over a tight shell (volume about 1.03), each
                      head's own hairstyle in place of the shell, curtains and locks
    "gear": [...]    headgear.py's shapes (braids, ribbons, circlets), their box the skull's and neck's; a "fin"
                      with "paint": {"kind": "feather" | "wing", "light", "dark"} gets drawn detail (paint_piece)
    "crest": {"from": 0.16, "to": 0.6, "width": 0.16, "height": 0.16, "segments": 8, "jag": 0.4, "sweep": 0.25}
                      a mohawk growing out of the scalp along its middle (Sig's); on a helmet, a plume (Gort's)
    "beard": {"colour": hair, "top": 0.8, "side_top": 0.55, "width": 100, "length": 0.35, "out": 0.1, "flare": 1.1,
              "jag": 0.0, "segments": 6, "rows": 3, "under": darker}   a mass over the lower face from its top edge
                      (under the nose in the middle, rising to the sideburns) hanging below the chin, points along its
                      edge; the face's texture under it painted its colour (beard)
    "moustache": {"colour": the beard's, "y": 0.76, "w": 0.42, "thick": 0.06, "droop": 0.06, "out": 0.05, "flat": false}   a strip
                      under the nose standing off the face, its ends pointed (moustache)
    "nose_ball": {"colour": darker skin, "y": 0.7, "w": 0.14, "h": 0.06, "out": 0.08}   a big round nose built
                      out from the face (a dwarf's)
    "neck_colour": "#.."   the neck stub's (a hood or coif over the neck); a helmet is the hair shell in the
                      helmet's colour ("facet" 0), horns and spikes "gear" cones and tubes
    "rim": "#.."     the shell's lowest row of cells in this colour (a helmet's rim, part of the shell: a band of
                      quads over it sank into it where it bulged); across the forehead painted ("paint")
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
STRIPE_COLS = (1, 3, 6, 8)                       # the shell's cells 30-60 and 95-135 degrees each side ("hair_stripe")
EYE_W, EYE_H = 0.54, 0.16                        # the eye's width (of W/2) and height (of H), the lid's flick apart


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
        self.refs, self.fitted, self.meshes = [], {}, []
        if s.get('_face'):
            U, y_e = self.H * (1 - ye), self.H * ye
            zf = self.surface(0, ye)[2]
            tot = sum(w for w, _ in s['_face'])
            for w, tris in s['_face']:
                self.refs.append((w / tot, [tuple((x * U, y_e + y * U, zf + z * U) for x, y, z in t) for t in tris]))
            self.fit_from = (0.0, y_e, 0.0)
            self.snap = 0.2 * U
            for m in s.get('_face_mesh') or []:     # disc faces' own polygons to build the face on (and their eye's place)
                mp, mpolys = m[:2]
                self.meshes.append(([(x * U, y_e + y * U, zf + z * U) for x, y, z in mp], [tuple(q) for q in mpolys],
                                    m[2] if len(m) > 2 else None))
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
    # the eyes' middles against that line: their whites sit low in them (the wedges beside the iris), so the eye,
    # lid to lowest white or black texel, is centred about 0.1 U above it (Synbios -0.11, Medion -0.12, Marky
    # -0.17, Murasame -0.08): new eyes are painted that much higher (headmodel.build, "eye_lift")
    mids, box = [], None
    for side in (1, -1):
        e_ys, e_xs = [], []
        for vs, dirr, tx, _ in tex:
            tw, th, px = textures[tx]
            A, B, C, D = (pts[v] for v in vs)
            for j in range(th):
                for i in range(tw):
                    if not px[j * tw + i] & 0x8000: continue
                    r, g, b = unpack(px[j * tw + i])
                    if not (max(r, g, b) < 70 or (min(r, g, b) > 200 and max(r, g, b) - min(r, g, b) < 50)): continue
                    s_, t_ = (i + 0.5) / tw, (j + 0.5) / th
                    if dirr & 0x10: s_ = 1 - s_
                    if dirr & 0x20: t_ = 1 - t_
                    p = [(1 - s_) * (1 - t_) * A[k] + s_ * (1 - t_) * B[k] + s_ * t_ * C[k] + (1 - s_) * t_ * D[k] for k in range(2)]
                    x, y = side * (p[0] - cx) / U, (p[1] - eye) / U
                    if 0.1 < x < 1.0 and abs(y) < 0.35: e_ys.append(y); e_xs.append(x)
        if len(e_ys) >= 8:
            mids.append((min(e_ys) + max(e_ys)) / 2)
            if side == 1: box = ((min(e_xs) + max(e_xs)) / 2, (min(e_ys) + max(e_ys)) / 2, max(e_xs) - min(e_xs), max(e_ys) - min(e_ys))
    eye_mid = max(-0.2, min(0.0, sum(mids) / len(mids))) if mids else -0.1
    near = lambda c: sum(abs(a - b) for a, b in zip(unpack(c), skin)) < 70
    tris, sel = [], []
    norm = lambda p: ((p[0] - cx) / U, (p[1] - eye) / U, p[2] / U)
    for vs, dirr, tx, colour in polys:
        q = [pts[v] for v in vs]
        cen = [sum(p[i] for p in q) / 4 for i in range(3)]
        if not (dirr & 0xF == 2 or (near(colour) and abs(cen[0] - cx) <= xr and cen[1] <= chin)): continue
        sel.append(vs)
        q = [norm(p) for p in q]
        for t in ((q[0], q[1], q[2]), (q[0], q[2], q[3])):
            if len({tuple(p) for p in t}) == 3: tris.append(t)
    ts = [v for v in (ray_tri((0.0, 0.0, 100.0), (0.0, 0.0, -1.0), t) for t in tris) if v is not None]
    if not ts: raise ValueError('the eye line misses the face')
    zf = 100.0 - max(ts)
    tris = [tuple((x, y, z - zf) for x, y, z in t) for t in tris]
    # the face's own polygons and points (Head.mesh: the face built on them), in the same units
    local = {v: k for k, v in enumerate(dict.fromkeys(v for vs in sel for v in vs))}
    mesh = ([(x, y, z - zf) for x, y, z in (norm(pts[v]) for v in local)], [tuple(local[v] for v in vs) for vs in sel])
    # the model's left eye's middle as a point of the face's polygons (the triangle under it, front-on, and its
    # weights there): the disc paints each eye inside one polygon, no edge across it, and a new eye goes where
    # this point goes when the face is fitted (disc_face), so it too sits in that polygon (5 Nov: ours straddled
    # two or three, their texel grids meeting in teeth along the lids)
    eye_at = None
    if box:
        ex, ey = box[0], box[1]
        mpts = mesh[0]
        for q in mesh[1]:
            for t in ((q[0], q[1], q[2]), (q[0], q[2], q[3])):
                if len(set(t)) < 3: continue
                (x0, y0, z0), (x1, y1, z1), (x2, y2, z2) = (mpts[i] for i in t)
                d = (y1 - y2) * (x0 - x2) + (x2 - x1) * (y0 - y2)
                if abs(d) < 1e-9: continue
                w0 = ((y1 - y2) * (ex - x2) + (x2 - x1) * (ey - y2)) / d
                w1 = ((y2 - y0) * (ex - x2) + (x0 - x2) * (ey - y2)) / d
                w2 = 1 - w0 - w1
                if min(w0, w1, w2) < -1e-6: continue
                z = w0 * z0 + w1 * z1 + w2 * z2
                if eye_at is None or z < eye_at[2]: eye_at = (t, (w0, w1, w2), z)
    return tris, {'eye_line_to_chin': round(U, 3), 'half_width': round(xr / U, 3), 'triangles': len(tris), 'mesh': mesh,
                  'eye_mid': round(eye_mid, 3), 'eye_box': box and tuple(round(v, 3) for v in box),
                  'eye_at': eye_at and eye_at[:2]}


def colgroup(d0, d1):
    a = max(abs(d0), abs(d1)) if (d0, d1) != (180, -135) and (d0, d1) != (-135, 180) else 180
    return 'front' if a <= 30 else 'temple' if a <= 60 else 'side' if a <= 95 else 'behind' if a <= 135 else 'back'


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


class Layer(Canvas):
    """hard-edged features over the skin: None where nothing is drawn. Sampled at each texel's middle with no
    averaging (sample), so the features keep the texel grid's hard steps as the disc's are drawn"""
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]

    def polygon(self, pts, col, alpha=1.0):
        col = tuple(col)
        for y, x0, x1 in self.spans(pts):
            self.px[y][x0:x1 + 1] = [col] * (x1 - x0 + 1)

    def paste(self, other, pts):
        for y, x0, x1 in self.spans(pts):
            self.px[y][x0:x1 + 1] = other.px[y][x0:x1 + 1]


def flat(base, ft):
    """the face as one Canvas: the features over the skin (previews, tests)"""
    out = Canvas(base.w, base.h, (0, 0, 0))
    out.px = [[list(f) if f is not None else list(b) for b, f in zip(rb, rf)] for rb, rf in zip(base.px, ft.px)]
    return out


def mix(a, b, k):
    return tuple(round(x + (y - x) * k) for x, y in zip(a, b))


def paint_face(h, density, ss=4):
    """the face in front view at density * ss pixels a model unit: (the skin with its soft shading, a Canvas; the
    features drawn hard-edged on top, a Layer; that scale). The features are built of blocks and bars as the
    disc's are (docs/ART_STYLE.md, Face painting): no curves, no blended edges"""
    s = h.s
    px_u = density * ss
    CW, CH = round((X1 - X0) * h.W / 2 * px_u), round((Y1 - Y0) * h.H * px_u)
    sk_hex = s.get('skin', '#f8c8a0'); skin = rgb(sk_hex)
    base, ft = Canvas(CW, CH, skin), Layer(CW, CH)
    P = lambda x, y: ((X1 - x) / (X1 - X0) * CW, (y - Y0) / (Y1 - Y0) * CH)   # +x (the model's left) first
    ux, uy = CW / (X1 - X0), CH / (Y1 - Y0)                                    # pixels a half-width, a height
    mirror = lambda pts: [(-x, y) for x, y in pts]

    def poly(pts, col, mir=False, alpha=1.0, cv=ft):
        for q in ([pts, mirror(pts)] if mir else [pts]): cv.polygon([P(*p) for p in q], col, alpha)

    def line(pts, col, width, mir=False):
        for q in ([pts, mirror(pts)] if mir else [pts]): ft.line([P(*p) for p in q], col, width * uy)

    def ellipse(x, y, rx, ry, col, mir=False, alpha=1.0, cv=ft):
        for xx in ([x, -x] if mir else [x]): cv.ellipse(*P(xx, y), rx * ux, ry * uy, col, alpha)

    def rect(x0, y0, x1, y1, col):
        poly([(x0, y0), (x1, y0), (x1, y1), (x0, y1)], col)

    if 'shading' in s:
        # soft shadows in the skin (the only gradients on the face), as S3's faces carry (Masqurin's, Julian's):
        # under the fringe, in the eye sockets and along the chin; stacked faint shapes so the edges fade. Kept off
        # the face's sides, where it meets the flat-coloured skin polygons
        k = s['shading'].get('strength', 1.0) if isinstance(s['shading'], dict) else float(s['shading'])
        dk = rgb(s.get('skin_shade', shade(sk_hex, 0.82)))
        top = CROWN_Y[min(4, h.line_front)] if hasattr(h, 'line_front') else 0.26
        for j in range(4):                                     # under the hairline
            poly([(1.2, top - 0.05), (-1.2, top - 0.05), (-1.2, top + 0.01 + 0.02 * j), (0.0, top + 0.04 + 0.03 * j),
                  (1.2, top + 0.01 + 0.02 * j)], dk, alpha=0.1 * k, cv=base)
        for j in range(3):                                     # eye sockets, toward the nose
            ellipse(0.4, 0.45, 0.2 - 0.04 * j, 0.04 - 0.008 * j, dk, True, 0.07 * k, cv=base)
        for j in range(3):                                     # along the chin
            poly([(0.5, 0.9 + 0.03 * j), (0.0, 0.97 + 0.01 * j), (-0.5, 0.9 + 0.03 * j), (-0.5, 1.08), (0.5, 1.08)], dk,
                 alpha=0.08 * k, cv=base)
    if 'blush' in s:
        for k in range(6): ellipse(0.5, 0.74, 0.2 - 0.025 * k, 0.05 - 0.006 * k, rgb(s['blush']), True, 0.09, cv=base)
    # the nose: a shadow block under its tip on the side away from the light (the viewer's right), a shaded strip
    # down that side (Synbios's, Murasame's, Justin's) and a lit bridge on the other (Medion's). The disc's are
    # 0.1 to 0.15 U wide and 0.15 to 0.2 tall, the tip 0.4 to 0.5 U below the eye line, in two clear tones: ours
    # were a third of that and faint (scratch eyegrid.py, 5 Nov)
    n = s.get('nose_paint', {})
    ny = n.get('y', 0.725)
    rect(-0.005, ny - 0.085, -0.075, ny, rgb(n.get('side', shade(sk_hex, 0.88))))
    rect(0.04, ny, -0.11, ny + 0.028, rgb(s.get('nose_mark', shade(sk_hex, 0.76))))
    br = n.get('bridge', '#%02x%02x%02x' % mix(skin, (255, 255, 255), 0.25))
    if br: rect(0.05, ny - 0.1, 0.005, ny - 0.03, rgb(br))
    if 'mouth' in s: mouth(rect, poly, s['mouth'], skin)
    for pts, c in getattr(h, 'covers', ()):                   # under a beard, moustache or nose built on the face
        poly(pts, rgb(c))
    if 'eyes' in s: eyes(ft, s['eyes'], s.get('brows'), P, skin, h.W / 2 / h.H)
    paint = list(s.get('paint', []))
    if 'headband' in s:
        hb = s['headband']; y0 = hb.get('y', 0.3); y1 = y0 + hb.get('height', 0.07)
        paint.insert(0, {'poly': [(1.2, y0), (-1.2, y0), (-1.2, y1), (1.2, y1)], 'colour': hb['colour']})
    for item in paint:
        col = rgb(item['colour'])
        if 'poly' in item: poly(item['poly'], col, item.get('mirror'))
        elif 'line' in item: line(item['line'], col, item.get('width', 0.03), item.get('mirror'))
        elif 'ellipse' in item: ellipse(*item['ellipse'], col, item.get('mirror'))
    return base, ft, px_u


def mouth(rect, poly, m, skin):
    """the mouth as the disc draws it: straight chunky strokes in a dark skin brown (no curves), a lifted corner a
    step up (Synbios's, Justin's), two strokes with a "gap" (Julian's, Murasame's); a lighter lit block under it
    (the lower lip) and a darker one lower (the chin); or "open": a dark block with a lighter one in its bottom"""
    mc = rgb(m['colour']) if 'colour' in m else (round(skin[0] * 0.62), round(skin[1] * 0.42), round(skin[2] * 0.36))
    y, w, ox = m.get('y', MOUTH_Y), m.get('w', 0.1), m.get('offset', 0.0)
    th, op = m.get('thick', 0.02), m.get('open', 0.0)
    sm = m.get('smile', 0.0); cl, cr = m.get('corners', [sm, sm])      # the model's left (+x) and right corners
    lip = m.get('lip', 1.0)
    if op:
        poly([(ox + w, y - cl), (ox - w, y - cr), (ox - w * 0.6, y + op), (ox + w * 0.6, y + op)], mc)
        rect(ox + w * 0.4, y + op * 0.5, ox - w * 0.4, y + op, mix(mc, (240, 150, 140), 0.45))
        y += op - th
    else:
        g = m.get('gap', 0.0)
        for u0, u1 in ([(-1, -g), (g, 1)] if g else [(-1, 1)]):
            for a, b, lift in ((-1, -0.6, cr), (-0.6, 0.6, 0.0), (0.6, 1, cl)):
                a, b = max(a, u0), min(b, u1)
                if a < b: rect(ox + w * a, y - lift, ox + w * b, y - lift + th, mc)
    if lip:
        rect(ox + w * 0.5, y + th, ox - w * 0.5, y + th + 0.016, mix(skin, mix(skin, (255, 255, 255), 0.3), lip))
        rect(ox + w * 0.35, y + th + 0.04, ox - w * 0.35, y + th + 0.058, mix(skin, rgb(shade('#%02x%02x%02x' % skin, 0.88)), lip))


def eyes(ft, e, b, P, sk, asp=1.6 / 3.9):
    """both eyes and their brows as the disc draws them (docs/ART_STYLE.md, Eyes), hard-edged. "shape": "lens" (the
    default; Synbios's, Medion's, Masqurin's, Murasame's, Marky's): the eye pointed at both corners, the inner one
    lower, a near-black lid thickest over the iris and thinning to the corners, flicking out past the outer one,
    a thin dark line under the outer part of the eye (a "lower": "dark" lid thicker, "none" none). "block"
    (Julian's, Justin's, Irene's): a blocky eye under a solid lid bar about a third of its height, the bar running
    past the outer corner and down its side, open below over a row of skin shadow ("under"). Both: the iris near
    black under the lid with its colour only in its lower rows, a pure-white block high on it (both eyes' toward
    the light, the viewer's left) and a small one low on the other side; grey just under the lid and white below
    in the wedges either side. The brows thick bars on or just above the lid. Every edge is drawn in level runs
    with upright steps between ("runs"), as the disc's pixel art: smooth curves broke into teeth a texel high.
    "iris_right" (and "iris_light_right", "iris_dark_right"): the model's right eye its own colours (odd eyes);
    "glasses": round rims about each eye where it sits, a bridge and arms (asp: a half-width over a height, so the
    rims come out round)"""
    x0, y0, w, h = e.get('x', EYE_X), e.get('y', EYE_Y), e.get('w', EYE_W), e.get('h', EYE_H)
    tilt = math.radians(e.get('tilt', 3))
    lid = rgb(e.get('lid', '#181010'))
    white, grey = rgb(e.get('white', '#f4f4f8')), rgb(e.get('white_shade', '#a4a4b4'))
    iris, light = rgb(e.get('iris', '#3060c0')), rgb(e.get('iris_light', '#88b8f0'))
    dark = rgb(e['iris_dark']) if 'iris_dark' in e else tuple(round(v * 0.15) + 10 for v in iris)
    iw, cu = e.get('iris_w', 0.42), e.get('iris_x', -0.06)    # the iris's half-width (of the eye's half), middle
    lh = e.get('lid_h', 0.32)                                 # the lid bar's depth, of the eye's height
    rd = e.get('round', 0.3)                                  # the top's arch, the bottom corners' cut
    shine = e.get('shine', 1.0)
    under = rgb(shade('#%02x%02x%02x' % sk, 0.84))
    # the edges drawn as the disc's pixel art draws them: flat runs with upright steps between, the long one over
    # the middle (Medion's lid a flat bar stepping down at the corners); smooth curves on the texel grid broke into
    # teeth a texel high, which read as lashes. "runs": the runs' ends across the eye, u -1 (inner) to 1 (outer)
    bins = tuple(e.get('runs', (-1, -0.8, -0.6, -0.4, -0.15, 0.15, 0.4, 0.6, 0.8, 1)))
    def binc(u):
        for u0, u1 in zip(bins, bins[1:]):
            if u <= u1: return (u0 + u1) / 2
        return (bins[-2] + bins[-1]) / 2
    def run(f, a=-1.0, b=1.0, rev=False):
        pts = []
        for u0, u1 in zip(bins, bins[1:]):
            lo, hi = max(u0, a), min(u1, b)
            if lo >= hi: continue
            uc = (u0 + u1) / 2; v = f(min(max(uc, a), b))
            pts += [(lo, v, uc), (hi, v, uc)]
        return pts[::-1] if rev else pts
    lens = e.get('shape', 'lens') == 'lens'
    ext = e.get('lid_ext', 0.12)
    if lens:
        # the corners' heights (v), the top's and bottom's curves (powers of |u|: the top rounder with "round")
        vi, vo = e.get('corners', (0.25, 0.0))
        # the top flat over most of the eye and stepping down at its ends, as the disc's lid bars run (Medion's,
        # Synbios's): rounder curves, drawn on the eye polygon's coarse texels, peaked into a small diamond
        pt, pb = 3.2 - 1.4 * rd, 3.0
        corner = lambda u: vi if u < 0 else vo
        top = lambda u: -1 + (1 + corner(u)) * abs(u) ** pt
        bot = lambda u: 1 - (1 - corner(u)) * abs(u) ** pb
        low = lambda u: min(bot(u) - 0.3, top(u) + 2 * lh * (1 - 0.65 * abs(u) ** 1.5))    # the lid's lower edge
    else:
        top = lambda u: -1 - rd * 0.5 * (1 - u * u)
        low = lambda u: top(u) + 2 * lh                       # the lid bar's bottom
    rc = 0.25 + 0.5 * rd
    cols = {1: (iris, light, dark)}
    if 'iris_right' in e:                                     # odd eyes: the model's right its own
        ir = rgb(e['iris_right'])
        cols[-1] = (ir, rgb(e.get('iris_light_right', '#%02x%02x%02x' % mix(ir, (255, 255, 255), 0.5))),
                    rgb(e['iris_dark_right']) if 'iris_dark_right' in e else tuple(round(v * 0.15) + 10 for v in ir))
    for side in (1, -1):
        iris, light, dark = cols.get(side, cols[1])
        def Q(pts):                      # u -1 inner .. 1 outer corner, v -1 top .. 1 bottom (of h/2)
            # tilted by steps, each run level: (u, v, uc) at its run's middle uc, (u, v) all at the polygon's middle
            um = sum(p[0] for p in pts) / len(pts)
            return [P(side * (x0 + p[0] * w / 2), y0 + p[1] * h / 2 - (p[2] if len(p) > 2 else um) * math.sin(tilt) * w / 2 * 0.6)
                    for p in pts]
        if lens: body = run(top) + run(bot, rev=True)
        else: body = run(top) + [(1, 1 - rc, binc(1)), (1 - rc, 1, binc(1 - rc)), (-1 + rc, 1, binc(-1 + rc)), (-1, 1 - rc, binc(-1))]
        layer = Layer(ft.w, ft.h)
        i0, i1 = cu - iw, cu + iw
        layer.polygon(Q(body), grey)
        # the whites: wedges low beside the iris only, a shadow band under the lid across the eye (4-14% white)
        for a, b_ in ((i0 - 0.34, i0), (i1, i1 + 0.4)):
            layer.polygon(Q([(a, 0.2), (b_, 0.2), (b_, 1.5), (a, 1.5)]), white)
        layer.polygon(Q(run(lambda u: low(u) - 0.1) + [(1, low(1) + 0.3, binc(1)), (-1, low(-1) + 0.3, binc(-1))]), mix(lid, grey, 0.45))
        # near black down to vd, the iris's colour to vc, then its light: the lens's lid comes lower in the middle,
        # so its iris turns to colour higher (Medion's, Synbios's: colour from just under the lid)
        vd, vc = e.get('iris_split', (0.0, 0.55) if lens else (0.3, 0.68))
        layer.polygon(Q([(i0, -2), (i1, -2), (i1, vd), (i0, vd)]), dark)
        layer.polygon(Q([(i0, vd), (i1, vd), (i1, vc), (i0, vc)]), iris)
        layer.polygon(Q([(i0, vc), (i1, vc), (i1, 1.5), (i0, 1.5)]), light)
        if e.get('pupil', True):
            layer.polygon(Q([(cu - 0.22 * iw, vd), (cu + 0.22 * iw, vd), (cu + 0.22 * iw, vc + 0.12), (cu - 0.22 * iw, vc + 0.12)]), dark)
        hc, hw = cu + side * 0.22 * iw, 0.34 * iw * shine          # +u is the viewer's left on the model's left eye
        layer.polygon(Q([(hc - hw, low(hc) - 0.1), (hc + hw, low(hc) - 0.1), (hc + hw, low(hc) + 0.42 * shine),
                         (hc - hw, low(hc) + 0.42 * shine)]), (255, 255, 255))
        lc = cu - side * 0.6 * iw
        layer.polygon(Q([(lc - 0.08, 0.5), (lc + 0.08, 0.5), (lc + 0.08, 0.8), (lc - 0.08, 0.8)]), (255, 255, 255))
        ft.paste(layer, Q(body))
        if lens:
            # the lid: a crescent over the top, thickest over the iris, its outer end flicking out past the corner;
            # a thin dark line along the bottom's outer part, up into the flick
            ft.polygon(Q(run(lambda u: top(u) - 0.06) + [(1 + ext, vo - 0.16, binc(1))] + run(low, rev=True)), lid)
            lw = {'dark': 0.3, 'none': 0.0}.get(e.get('lower'), 0.13)
            if lw:
                # under the outer part only: under the middle it hung a block below the eye on coarse texels
                ft.polygon(Q(run(lambda u: bot(u) - lw, a=0.15) + [(1 + ext * 0.6, vo - 0.05, binc(1))] +
                             run(lambda u: bot(u) + 0.04, a=0.15, rev=True)), lid)
            if e.get('under', False):
                ft.polygon(Q(run(lambda u: bot(u) + 0.06, -0.7, 0.9) + run(lambda u: bot(u) + 0.38, -0.7, 0.9, rev=True)), under)
        else:
            wrap = e.get('wrap', 0.5)
            ft.polygon(Q(run(lambda u: top(u) - 0.04) + [(1 + ext, top(1) + 0.1, binc(1)), (1 + ext, wrap, binc(1)),
                                                              (0.86, wrap, binc(1))] + run(low, b=0.86, rev=True)), lid)
            if e.get('lower') == 'dark':
                ft.polygon(Q([(-0.3, 0.8), (1 - rc * 0.5, 0.8), (1 + ext * 0.5, 0.65), (1 + ext * 0.5, 1.0),
                              (1 - rc * 0.6, 1.14), (-0.3, 1.14)]), lid)
            elif e.get('under', True):
                ft.polygon(Q([(-0.7, 1.0), (0.9, 1.0), (0.9, 1.32), (-0.7, 1.32)]), under)
        if b:
            bc = rgb(b.get('colour', '#3a2010'))
            th, gap = b.get('thick', 0.035), b.get('gap', 0.012)
            by = b.get('y', y0 - h / 2 - gap - th / 2 - rd * 0.5 * h / 2)
            bw, bx = b.get('w', w * 1.05), x0 + b.get('x', 0.02)
            bt, ar, tap = math.radians(b.get('tilt', 0)), b.get('arch', 0.006), b.get('taper', 1.0)
            mid = [(bx - bw / 2 + bw * k / 6, by - math.sin(math.pi * k / 6) * ar - (k / 6 - 0.5) * math.sin(bt) * bw * 0.5)
                   for k in range(7)]                                    # inner end (k 0) to outer
            half = [th / 2 * (1 - (1 - tap) * k / 6) for k in range(7)]
            # six level runs stepping along the brow (as the eye's edges): its arch, tilt and taper in steps
            rs = [(mid[k][0], mid[k + 1][0], (mid[k][1] + mid[k + 1][1]) / 2, (half[k] + half[k + 1]) / 2) for k in range(6)]
            ft.polygon([P(side * x, yy - t) for a, b_, yy, t in rs for x in (a, b_)] +
                       [P(side * x, yy + t) for a, b_, yy, t in reversed(rs) for x in (b_, a)], bc)
        gl = e.get('glasses')
        if gl:
            # round rims about the eye (radius "r" of the eye's width, "thick" half-widths), a bridge to the middle
            # and an arm out to the side, in one dark colour; a small glint high on the lens
            gc = rgb(gl.get('colour', '#2a2020'))
            R, t = gl.get('r', 0.6) * w, gl.get('thick', 0.034)
            cx_, cy_ = side * x0, y0 + gl.get('dy', -0.1) * h
            ring = lambda r_, a: (cx_ + r_ * math.cos(a), cy_ - r_ * math.sin(a) * asp)
            n = 16
            for k in range(n):
                a0, a1 = 2 * math.pi * k / n, 2 * math.pi * (k + 1) / n
                ft.polygon([P(*ring(R, a0)), P(*ring(R, a1)), P(*ring(R - t, a1)), P(*ring(R - t, a0))], gc)
            by_ = cy_ - 0.25 * R * asp
            ft.polygon([P(cx_ - side * (R - t / 2), by_ - t * asp * 0.6), P(0.0, by_ - t * asp * 0.6),
                        P(0.0, by_ + t * asp * 0.6), P(cx_ - side * (R - t / 2), by_ + t * asp * 0.6)], gc)
            if gl.get('arms', True):
                ft.polygon([P(cx_ + side * (R - t / 2), by_ - t * asp * 0.5), P(side * 1.15, by_ - t * asp * 0.5),
                            P(side * 1.15, by_ + t * asp * 0.5), P(cx_ + side * (R - t / 2), by_ + t * asp * 0.5)], gc)
            if gl.get('glint', True):
                gx, gy = cx_ + 0.45 * R, cy_ - 0.55 * R * asp
                ft.polygon([P(gx, gy), P(gx - 0.18 * R, gy), P(gx - 0.18 * R, gy + 0.2 * R * asp), P(gx, gy + 0.2 * R * asp)],
                           (255, 255, 255))


def sample(canvas, px_u, h, corners, density, stats=None):
    """a texture for a polygon of these head-frame corners (A B C D): (w, h, 15-bit words) through the corners'
    bilinear map; canvas (skin, features) from paint_face: each texel the feature at its middle if one is drawn
    there (hard steps on the texel grid, as the disc's), else the mean of 3 x 3 samples of the skin (its soft
    shading). stats: a dict given the number of feature texels ("features")"""
    base, ft = canvas
    L = lambda a, b: math.dist(a, b)
    A, B, C, D = corners
    dx, dy = density if isinstance(density, tuple) else (density, density)     # texels a unit across, down
    tw = min(64, max(8, -(-round(max(L(A, B), L(D, C)) * dx) // 8) * 8))
    th = min(64, max(2, round(max(L(A, D), L(B, C)) * dy)))
    uv = [h.face_xy(p) for p in corners]
    CW, CH = base.w, base.h

    def at(s_, t_):
        x = (1 - s_) * (1 - t_) * uv[0][0] + s_ * (1 - t_) * uv[1][0] + s_ * t_ * uv[2][0] + (1 - s_) * t_ * uv[3][0]
        y = (1 - s_) * (1 - t_) * uv[0][1] + s_ * (1 - t_) * uv[1][1] + s_ * t_ * uv[2][1] + (1 - s_) * t_ * uv[3][1]
        return (min(CH - 1, max(0, int((y - Y0) / (Y1 - Y0) * CH))), min(CW - 1, max(0, int((X1 - x) / (X1 - X0) * CW))))
    out = []
    n = 3
    nf = 0
    for j in range(th):
        for i in range(tw):
            py, px = at((i + 0.5) / tw, (j + 0.5) / th)
            f = ft.px[py][px]
            if f is not None:
                out.append(word(*f)); nf += 1; continue
            acc = [0, 0, 0]
            for sj in range(n):
                for si in range(n):
                    py, px = at((i + (si + 0.5) / n) / tw, (j + (sj + 0.5) / n) / th)
                    c = base.px[py][px]
                    for k in range(3): acc[k] += c[k]
            out.append(word(*(min(255, round(v / n / n)) for v in acc)))
    if stats is not None: stats['features'] = nf
    return tw, th, out


# ---- the mesh ----------------------------------------------------------------------------------------------------
def build(spec):
    """-> (headgear.Mesh in the head frame, its faces' textures numbered from 0, [(w, h, words)], its chin)"""
    if spec.get('mirror'): spec = mirror_spec(spec)
    h = Head(spec)
    s = spec
    # the eyes (and their brows) painted where the copied faces' own are: their middles about 0.1 U above the eye
    # line the face is fitted by (face_ref "eye_mid"; "eye_lift" in U, negative up, sets it)
    lift = s.get('eye_lift', s.get('_eye_lift', 0.0))
    if lift and 'eyes' in s:
        ye = s['eyes'].get('y', EYE_Y)
        s = dict(s, eyes=dict(s['eyes'], y=ye + lift * (1 - ye))); h.s = s
    M = headgear.Mesh()
    col = lambda c: headgear.colour(c)
    skin = s.get('skin', '#f8c8a0'); skin_shade = s.get('skin_shade', shade(skin, 0.82))
    hair = s.get('hair', '#603018')
    stripe = s.get('hair_stripe', hair)         # strand lines: these columns of the shell in a second shade
    rim = s.get('rim')                          # a helmet's rim: the shell's lowest row of cells in this colour
    line = dict(front=2, temple=3, side=4, back=7); line.update(s.get('hairline', {}))
    line.setdefault('behind', line['back'])     # 95 to 135 degrees: behind the ears (the back's unless said)
    h.line_front = line['front']
    n = len(COLS)
    is_hair = lambda b, c: b < line[colgroup(COLS[c], COLS[(c + 1) % n])]
    flat_top = s.get('flat_top')
    tonsure = s.get('tonsure', 0)                  # the crown's first rows bare (skin on the skull), hair round them,
                                                   # growing out from the bare edge (grown there, the bare crown rose
                                                   # to the ring as a cone: Morton's)
    # vertices: grown where every cell about them is hair
    ids = {}
    for r in range(8):
        for c in range(n):
            if r == 0 and c: ids[r, c] = ids[0, 0]; continue
            around = [(b, cc % n) for b in (r - 1, r) if 0 <= b < 7 for cc in (c - 1, c)] if r else [(0, cc) for cc in range(n)]
            p = h.ring(r, COLS[c])
            if around and all(is_hair(b, cc) for b, cc in around) and not (tonsure and r <= tonsure):
                # facets: every other column of the shell out, its neighbours in: ridges running down from the
                # crown like locks, so the gouraud light breaks on them as on the disc's hair (one colour; the
                # shading comes from the faces' angles). Alternating by row as well striped the back across
                f = s.get('facet', 0.0) * ((1.0 if c % 2 else -0.5) if r else 0.0)
                p = h.grow(p, h.volume * (1 + f))
                if flat_top and r <= 1:                 # the crown level, its edge straight over row 2's (a flat-top)
                    q = h.grow(h.ring(2, COLS[c]), h.volume * (1 + f)) if r else p
                    k = flat_top.get('spread', 1.0) if r else 1.0
                    p = (q[0] * k, flat_top.get('y', -0.1) * h.H, q[2] * k)
            ids[r, c] = M.point(p)
    centre_at = lambda y: (0.0, y, 0.0)
    textured = []
    # the crown and the underside are fans: two of their triangles of one colour make one quad (as the disc's heads
    # spend their polygons on the face and the hair's outline, not on what the camera hardly sees)
    u = M.point((0.0, 0.88 * h.H, 0.12 * h.D / 2))
    # "shell": false, the hair all clumps: the skull's hair cells not drawn (under the clumps; through a gap between
    # them the far clumps' backs show, as on the disc's heads, whose hair is its outside only)
    bare = s.get('shell', True) is False
    for c in range(0, n, 2):
        a, b_, d = ids[1, c], ids[1, (c + 1) % n], ids[1, (c + 2) % n]
        if bare and is_hair(0, c) and is_hair(0, c + 1) and not tonsure:
            if s.get('_bare_debug'): M.quad(orient(M, [ids[0, 0], d, b_, a], centre_at(0.3 * h.H)), col(s['_bare_debug']))
        elif is_hair(0, c) == is_hair(0, c + 1):
            M.quad(orient(M, [ids[0, 0], d, b_, a], centre_at(0.3 * h.H)), col(hair if is_hair(0, c) and not tonsure else skin))
        else:
            for cc, q in ((c, [ids[0, 0], b_, a, ids[0, 0]]), (c + 1, [ids[0, 0], d, b_, ids[0, 0]])):
                M.quad(orient(M, q, centre_at(0.3 * h.H)), col(hair if is_hair(0, cc) and not tonsure else skin))
        # the underside is skin all round, as on every disc head: seen from below (a combat camera low in front, the
        # head tilted back) the back hair's underside showed as a plate of hair under the chin (Max's)
        a, b_, d = ids[7, c], ids[7, (c + 1) % n], ids[7, (c + 2) % n]
        M.quad(orient(M, [a, b_, d, u], (0.0, 0.5 * h.H, 0.0)), col(skin_shade))
    cells, top, side = [], set(), set()     # the face's cells; the points under the hair's lower edge; at its sides
    for b in range(1, 7):
        for c in range(n):
            c2 = (c + 1) % n
            q = [ids[b, c], ids[b, c2], ids[b + 1, c2], ids[b + 1, c]]
            hair_cell = is_hair(b, c)
            face = not hair_cell and abs(COLS[c]) <= h.face_cols and abs(COLS[c2]) <= h.face_cols
            if face:
                cells.append(q)
                if is_hair(b - 1, c): top.update(q[:2])
                if abs(COLS[c2]) >= 95: side.update((q[1], q[2]))
                if abs(COLS[c]) >= 95: side.update((q[0], q[3]))
            ymid = sum(M.pts[i][1] for i in q) / 4
            q = orient(M, q, centre_at(ymid))
            if face: textured.append(q)
            elif hair_cell and rim and not is_hair(b + 1, c): M.quad(q, col(rim))       # a helmet's rim: its last row
            elif hair_cell and bare and b >= tonsure:
                if s.get('_bare_debug'): M.quad(q, col(s['_bare_debug']))    # (a review: the cells the clumps must cover)
            else: M.quad(q, col((stripe if c in STRIPE_COLS else hair) if hair_cell and b >= tonsure else skin))
    h.face_mesh, h.face_rejects = None, []
    for k, mesh in enumerate(h.meshes if cells else ()):  # the face on a disc face's own polygons: the first that fits
        built = disc_face(M, h, ids, cells, line, top, side, mesh)
        if built is not None: textured, h.face_mesh = built, k; break
    M.face_mesh, M.face_rejects = h.face_mesh, h.face_rejects     # which (None: the lattice's face); why not others
    # the eyes where the face's own sit, inside its eye polygon (face_ref "eye_at"), unless the spec places them
    ea = getattr(h, 'eye_at', None) if h.face_mesh is not None else None
    if ea and 'eyes' in s:
        e0 = spec['eyes']
        s = dict(s, eyes=dict(s['eyes'], x=e0.get('x', abs(ea[0])), y=e0.get('y', ea[1]))); h.s = s
    M.eyes_at = (s['eyes'].get('x', EYE_X), s['eyes'].get('y', EYE_Y)) if 'eyes' in s else None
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
        M.quad(orient(M, [top[k], top[(k + 1) % 4], bot[(k + 1) % 4], bot[k]], (0.0, h.H, zc)),
               col(s.get('neck_colour', skin_shade)))
    # the head's surface (the face's own polygons too) for what is built on it: beard, moustache, nose
    h.covers = []
    face_tris = head_tris(M, textured) if any(k in s for k in ('beard', 'moustache', 'nose_ball')) else None
    skull = list(M.pts)
    ears(M, h, s.get('ears', 'human'), col(skin), col(skin_shade))
    for sp in s.get('spikes', []): spike(M, h, sp, col(sp.get('colour', hair)))
    for lk in s.get('locks', []): lock(M, h, lk, col(lk.get('colour', hair)))
    if 'sideburns' in s:
        sb = s['sideburns']
        sideburns(M, h, sb, col(sb.get('colour', hair)), h.ring(min(line['side'], 7), 80)[1] / h.H)
    for cu in s.get('curtain', []): curtain(M, h, cu, col(cu.get('colour', hair)))
    for cl in s.get('clumps', []): clump(M, h, cl, col(cl.get('colour', hair)))
    for ms in s.get('masses', []): mass(M, h, ms, col(ms.get('colour', hair)))
    if 'nape' in s: nape(M, h, s['nape'], col(s['nape'].get('colour', hair)))
    if 'lines' in s: hair_lines(M, h, s['lines'], col(s['lines'].get('colour', shade(hair, 0.72))), s.get('facet', 0.0))
    if 'crest' in s: crest(M, h, s['crest'], col(s['crest'].get('colour', hair)))
    if 'beard' in s:
        bd = dict({'colour': hair}, **s['beard'])
        beard(M, h, bd, col(bd['colour']), col(bd.get('under', shade(bd['colour'], 0.7))), face_tris)
    if 'moustache' in s:
        mu = dict({'colour': s.get('beard', {}).get('colour', hair)}, **s['moustache'])
        moustache(M, h, mu, col(mu['colour']), face_tris)
    if 'nose_ball' in s:
        nb = dict({'colour': shade(skin, 0.9)}, **s['nose_ball'])
        nose_ball(M, h, nb, col(nb['colour']), face_tris)
    painted = []                                        # (face number, "paint"): fins with drawn detail
    if s.get('gear'):                                   # headgear.py's shapes, fitted to the skull and neck
        plain = [g for g in s['gear'] if not (g.get('type') == 'fin' and g.get('paint'))]
        G = headgear.build(plain, skull) if plain else headgear.Mesh()
        base = len(M.pts); M.pts += G.pts
        for idx, c, double, out, tex, sort in G.faces: M.quad([base + i for i in idx], c, double, out, tex, sort)
        for g in s['gear']:
            if not (g.get('type') == 'fin' and g.get('paint')): continue
            G = headgear.build([g], skull)
            base = len(M.pts); M.pts += G.pts
            for idx, c, double, out, tex, sort in G.faces:
                painted.append((len(M.faces), dict(g['paint'], colour=g['colour'])))
                M.quad([base + i for i in idx], c, double, out, tex, sort)
    # the face's textures. As the disc's, the eyes' polygons spend their texels across more than down (Synbios's
    # eye 24 x 8 texels on a 1.81 x 1.31 polygon, Medion's and Hazuki's 48 x 14 on 1.6 x 1.0): sharp lid lines
    # across, the vertical stretch softening them; the rest of the face plainer
    density = s.get('texel', 16)
    eye_density = tuple(s.get('eye_texel', (26, 12)))
    base, ft, px_u = paint_face(h, max(density, *eye_density))
    e = s.get('eyes')
    def on_eye(corners):
        if e is None: return False
        xs, ys = zip(*(h.face_xy(p) for p in corners))
        ex, ey, ew, eh = e.get('x', EYE_X), e.get('y', EYE_Y), e.get('w', EYE_W), e.get('h', EYE_H)
        return any(min(xs) < sx * ex + ew / 2 and max(xs) > sx * ex - ew / 2 for sx in (1, -1)) and \
            min(ys) < ey + eh * 0.6 and max(ys) > ey - eh * 0.8
    textures = []
    plain = s.get('skin_texel', 8)
    for q in textured:
        corners = [M.pts[i] for i in q]
        st = {}
        dens = eye_density if on_eye(corners) else (density, density)
        if on_eye(corners) and slant(corners) > 8:
            # rows slanting across the eye or brow (a layout's diagonal there): tall texels would saw the lid's
            # and brow's level edges into teeth, one row's height each; square ones keep the steps small
            dens = (max(dens), max(dens))
        tx = sample((base, ft), px_u, h, corners, dens, st)
        if not st['features']:              # skin only: its soft shading wants fewer texels, one colour the fewest
            tx = sample((base, ft), px_u, h, corners, (plain, plain))
            if len(set(tx[2])) == 1: tx = (8, 2, tx[2][:1] * 16)
        textures.append(tx)
        M.quad(q, 0, tex=len(textures) - 1)
    for k, pt in painted:                                     # the painted fins' textures (their colour inside)
        textures.append(paint_piece(pt))
        f = M.faces[k]
        M.faces[k] = (f[0], 0, f[2], f[3], len(textures) - 1, f[5])
    for k, f in enumerate(M.faces):                           # first three corners turning (bent)
        q = f[0]
        if len(set(q)) == 4 and not bent(M, q):
            r = next((q[j:] + q[:j] for j in range(1, 4) if bent(M, q[j:] + q[:j])), q)
            if f[4] is None: M.faces[k] = (r,) + tuple(f[1:])
    used = sorted({i for f in M.faces for i in f[0]})        # points nothing draws (the lattice's face, replaced)
    if len(used) < len(M.pts):
        new = {o: k for k, o in enumerate(used)}
        M.pts = [M.pts[o] for o in used]
        M.faces = [([new[i] for i in f[0]],) + tuple(f[1:]) for f in M.faces]
    return M, textures, h.ring(7, 0)


def mirror_spec(s):
    """the spec turned over left to right ("mirror": true), what is one-sided put on the other side: painted shapes'
    x, locks' and spikes' angles, curtains' spans (and their lengths' order), headgear's x (a fin's corners the other
    way round, so its face and drawn detail turn over with it), the mouth's corners and offset, odd eyes. The face's
    painted light and shade (nose shadow, eye highlights) stay where every head has them, the light's side"""
    s = dict(s); s.pop('mirror', None)
    neg = lambda v: [-v[0]] + list(v[1:])
    def flip_pts(v):
        if isinstance(v, list) and v and all(isinstance(p, (list, tuple)) and len(p) in (2, 3) and
                                             all(isinstance(c, (int, float)) for c in p) for p in v):
            return [neg(p) for p in v]
        if isinstance(v, list) and len(v) == 3 and all(isinstance(c, (int, float)) for c in v): return neg(v)
        return v
    if 'paint' in s:
        out = []
        for p in s['paint']:
            p = dict(p)
            for k in ('poly', 'line'):
                if k in p: p[k] = [neg(q) for q in p[k]]
            if 'ellipse' in p: p['ellipse'] = neg(p['ellipse'])
            out.append(p)
        s['paint'] = out
    if 'locks' in s:
        s['locks'] = [dict(lk, **{'from': [-lk['from'][1], -lk['from'][0]], 'tip': [-lk['tip'][0], lk['tip'][1]]})
                      for lk in s['locks']]
    if 'spikes' in s:
        s['spikes'] = [dict(sp, at=[-sp['at'][0], sp['at'][1]], dir=neg(sp['dir'])) for sp in s['spikes']]
    if 'curtain' in s:
        cs = []
        for cu in s['curtain']:
            cu = dict(cu, **{'from': -cu.get('to', -100), 'to': -cu.get('from', 100)})
            if cu.get('lengths'): cu['lengths'] = cu['lengths'][::-1]
            cs.append(cu)
        s['curtain'] = cs
    if 'clumps' in s:
        s['clumps'] = [dict(cl, path=[[-p[0]] + list(p[1:]) for p in cl['path']]) for cl in s['clumps']]
    if 'masses' in s:
        s['masses'] = [dict(ms, cols=[[[-p[0]] + list(p[1:]) for p in c] for c in ms['cols']]) for ms in s['masses']]
    if 'gear' in s:
        gs = []
        for g in s['gear']:
            g = {k: flip_pts(v) if k not in ('radius', 'colour', 'paint', 'type') else v for k, v in g.items()}
            if g.get('type') == 'fin' and 'corners' in g: g['corners'] = g['corners'][::-1]
            gs.append(g)
        s['gear'] = gs
    if 'mouth' in s:
        m = dict(s['mouth'])
        if 'corners' in m: m['corners'] = m['corners'][::-1]
        if 'offset' in m: m['offset'] = -m['offset']
        s['mouth'] = m
    if 'eyes' in s and any(k.endswith('_right') for k in s['eyes']):
        e = dict(s['eyes'])
        for k in [k for k in e if k.endswith('_right')]:
            b = k[:-6]
            e[k], e[b] = e.get(b), e[k]
            if e[k] is None: del e[k]
        s['eyes'] = e
    return s


def disc_face(M, h, ids, cells, line, top, side, mesh):
    """the face built on a disc face's own polygons (mesh: points and polygons, from face_ref, its points fitted
    onto "face" as the lattice's are; and its eye's middle on them, "eye_at", carried through the fit to h.eye_at
    for the eyes' place), in place of the lattice's face cells (cells): a few large planes over few
    points, lit by the engine as the disc's (docs/HEAD_STYLE.md, the face under the engine's light). -> the face's
    polygons (point numbers), their corners turned for their textures; None, M untouched, if the face does not fit
    our head (h.face_rejects says why: a polygon folded or turned over, the outline pinched or out of order;
    mostly beasts' and robots' faces, and some under hair as Kate's).
      - its sides past 75 degrees are drawn forward to end at "face_sides" (97: the ears' place; the disc's faces
        reach on behind their hair, past our skull), its points above our hairline brought down onto it (under the
        hair), and these go: its polygons under the jaw facing down and back (the lattice's underside is there),
        those the bringing down turned over or flattened, any piece apart from its main one (textured skin under
        the hair behind);
      - the hairline's points (top: the lattice's points under the hair's lower edge) and the sides' (side: on the
        95 degree columns) into the face's outline: onto its point near them; else the face grows to them where
        they are beyond it, so the hairline and the head's width stay as the spec draws them; where the face
        already reaches over them (a step in the hairline its edge cuts across) onto its edge, the step eased;
        then outline points nearer than that made one;
      - the jaw's points onto the face's outline points between the hairline's and sides', in order, nearest
        overall (by angle round the face would cross over where the outline turns back on itself);
      - the model's left half (+x) kept and mirrored onto the right: the disc's faces are drawn alike on both
        sides, the steps above can come out differently on each;
      - the face's outline points no lattice point took put into the lattice's polygon along that edge, the
        lattice's polygons cut where moving their points folded them; so the two meet exactly, and the face keeps
        its own points and so its own normals"""
    mp, mpolys = mesh[:2]
    fit0 = [h.fit(p) for p in mp]
    deg_of = lambda p: math.degrees(math.atan2(p[0], -p[2]))
    tmax = max(abs(deg_of(p)) for p in fit0)
    sides = h.s.get('face_sides', 97)
    def squeeze(p):
        d = deg_of(p)
        if not sides or tmax <= sides or abs(d) <= 75: return p
        return h.surface(math.copysign(75 + (abs(d) - 75) * (sides - 75) / (tmax - 75), d), p[1] / h.H)
    fitted = [squeeze(p) for p in fit0]
    anchor = mesh[2] if len(mesh) > 2 else None             # the disc eye's middle on these polygons (face_ref)
    eye_at = h.face_xy([sum(w * fitted[i][k] for i, w in zip(*anchor)) for k in range(3)]) if anchor else None
    face_cols = [c for c in range(len(COLS)) if abs(COLS[c]) <= 95 and abs(COLS[(c + 1) % len(COLS)]) <= 95]

    def hair_y(deg):
        """the hairline's height at deg: the row the hair comes down to in that column (by the lattice's points)"""
        a = max(-95.0, min(95.0, deg))
        for c in face_cols:
            d0, d1 = COLS[c], COLS[(c + 1) % len(COLS)]
            if min(d0, d1) <= a <= max(d0, d1):
                r = min(7, line[colgroup(d0, d1)])
                y0, y1 = M.pts[ids[r, c]][1], M.pts[ids[r, (c + 1) % len(COLS)]][1]
                return y0 + (y1 - y0) * (a - d0) / (d1 - d0)
        return 0.0
    P = []
    for p in fitted:
        d, hy = deg_of(p), hair_y(deg_of(p))
        P.append(h.surface(d, hy / h.H) if p[1] < hy else p)
    size = lambda n: math.sqrt(sum(v * v for v in n))
    def turned(q, n0, tiny):
        """a polygon turned over against its normal on the disc n0 (larger than tiny), or a quad folded: a triangle of
        it (either way across) turned over and more than a tenth of its area"""
        dot = lambda n: sum(n[i] * n0[i] for i in range(3))
        whole = newell([P[j] for j in q])
        if size(whole) > tiny and dot(whole) <= 0: return True
        if len(q) == 3: return False
        for t in ((q[0], q[1], q[2]), (q[0], q[2], q[3]), (q[1], q[2], q[3]), (q[1], q[3], q[0])):
            n = newell([P[j] for j in t])
            if dot(n) <= 0 and size(n) > max(tiny, 0.1 * size(whole)): return True
        return False
    polys, dirs = [], []                                    # the polygons, each one's normal on the disc
    for q in mpolys:
        q = list(dict.fromkeys(q))
        if len(q) < 3: continue
        n0 = newell([fit0[i] for i in q])
        if n0[1] > 0.5 * size(n0) and n0[2] > 0: continue                                      # under the jaw
        # brought down onto the hairline and turned over or flattened there: under the hair, gone
        if turned(q, n0, 0.0) or size(newell([P[i] for i in q])) < 0.05 * size(n0): continue
        polys.append(q); dirs.append(n0)
    # one piece: the polygons joined by edges to the most (some faces carry textured skin behind, under the hair)
    group = list(range(len(polys)))
    def root(k):
        while group[k] != k: group[k] = group[group[k]]; k = group[k]
        return k
    by_edge = {}
    for k, q in enumerate(polys):
        for a, b in zip(q, q[1:] + q[:1]): by_edge.setdefault(frozenset((a, b)), []).append(k)
    for ks in by_edge.values():
        for k in ks[1:]: group[root(k)] = root(ks[0])
    from collections import Counter
    main = Counter(root(k) for k in range(len(polys))).most_common(1)[0][0]
    dirs = [n for k, n in enumerate(dirs) if root(k) == main]
    polys = [q for k, q in enumerate(polys) if root(k) == main]
    if not simple(polys):
        h.face_rejects.append('outline not one loop'); return None
    # "eye_band": the eyes and brows on level rows: the face cut along level lines over the brows and under the
    # eyes (in its own planes: its shape unchanged), so the polygons between have level top and bottom edges and
    # their textures' rows run level (a layout's long diagonal across an eye, Synbios's, puts half of it on rows
    # slanting at 40 degrees)
    for c in eye_band(h):
        polys, dirs = hcut(polys, dirs, P, c)
    cut = [pieces(q, P, n) for q, n in zip(polys, dirs)]
    dirs = [n for rs, n in zip(cut, dirs) for r in rs]
    polys = [r for rs in cut for r in rs]

    def boundary():
        """{edge: (polygon, a, b)} of the edges of one polygon, a -> b in its order"""
        cnt = {}
        for k, q in enumerate(polys):
            for a, b in zip(q, q[1:] + q[:1]): cnt.setdefault(frozenset((a, b)), []).append((k, a, b))
        return {e: v[0] for e, v in cnt.items() if len(v) == 1}
    lb = loop_of([list(dict.fromkeys(q)) for q in cells])
    # angles round the face, seen from the middle of the head at the eye line (psi)
    c0 = h.fit_from
    polar = lambda p: (math.atan2(p[0], -p[2]), math.atan2(c0[1] - p[1], math.hypot(p[0], p[2])))
    ph = [polar(P[j])[1] for j in loop_of(polys)]
    mid = (max(ph) + min(ph)) / 2
    psi = lambda p: (lambda t, f: math.atan2(f - mid, t))(*polar(p))
    turn = lambda a, b: (b - a + math.pi) % (2 * math.pi) - math.pi          # signed, the short way round
    gap = lambda a, b: abs(turn(a, b))
    # the hairline into the face's outline: each of its points onto the outline's point near it, else into the
    # outline's edge across its angle round the face: itself where it is beyond the face (the face grows to it), on
    # the edge where the face reaches over it (a step in the hairline the face's edge cuts across: the step eased)
    tol = 0.04 * h.W
    take = {}
    for v in lb:
        if v not in top and v not in side: continue
        pos = M.pts[v]; pv = psi(pos)
        bd = boundary()
        j = min({x for e in bd for x in e}, key=lambda x: math.dist(P[x], pos))
        if math.dist(P[j], pos) < tol: take[v] = j; continue
        def across(e):
            _, a, b = bd[e]
            d = turn(psi(P[a]), psi(P[b]))
            return d != 0 and 0 <= turn(psi(P[a]), pv) / d <= 1
        cand = [e for e in bd if across(e)] or list(bd)
        # (of equals, the edge on the model's left: that half is kept and mirrored below)
        k, a, b = bd[min(cand, key=lambda e: (round(seg_dist(pos, *(P[x] for x in e)), 9), -sum(P[x][0] for x in e)))]
        ray = [pos[i] - c0[i] for i in range(3)]; L = math.sqrt(sum(x * x for x in ray)) or 1
        ray = [x / L for x in ray]
        tris = [(P[r[0]], P[r[i]], P[r[i + 1]]) for r in polys for i in range(1, len(r) - 1)]
        if any(ray_tri(c0, ray, t) is not None for t in tris):
            t = max(0.0, min(1.0, turn(psi(P[a]), pv) / (turn(psi(P[a]), psi(P[b])) or 1)))
            pos = tuple(P[a][i] + (P[b][i] - P[a][i]) * t for i in range(3))
        P.append(tuple(pos)); take[v] = len(P) - 1
        q = polys[k]; i = q.index(a)
        polys[k] = q[:i + 1] + [take[v]] + q[i + 1:]
    cut = [pieces(q, P, n) for q, n in zip(polys, dirs)]
    dirs = [n for rs, n in zip(cut, dirs) for r in rs]
    polys = [r for rs in cut for r in rs]
    if not simple(polys):
        h.face_rejects.append('outline not one loop with the hairline in'); return None
    # neighbouring outline points nearer than tol made one (the one a lattice point took kept): tiny edges make
    # slivers the lattice's straight edges then turn over
    fb = loop_of(polys)
    held = set(take.values())
    weld = {}
    for a, b in zip(fb, fb[1:] + fb[:1]):
        a, b = weld.get(a, a), weld.get(b, b)
        if a != b and math.dist(P[a], P[b]) < tol:
            if b in held and a not in held: a, b = b, a
            weld[b] = a
            for k_, v_ in list(weld.items()):
                if v_ == b: weld[k_] = a
    if weld:
        take = {v: weld.get(j, j) for v, j in take.items()}
        merged = [(list(dict.fromkeys(weld.get(j, j) for j in q)), n) for q, n in zip(polys, dirs)]
        polys, dirs = [q for q, n in merged if len(q) >= 3], [n for q, n in merged if len(q) >= 3]
        if not simple(polys):
            h.face_rejects.append('outline not one loop after welding'); return None
        fb = loop_of(polys)
    # the rest of the lattice's outline onto the face's in order: between each two hairline points (taken above)
    # the lattice's points onto the face's outline points between theirs, keeping their order, nearest overall
    # (by angle round the face would cross over where the face's outline turns back on itself: a notch at the jaw)
    nf = len(fb)
    anchors = [i for i, v in enumerate(lb) if v in take]
    if anchors:
        def runs(f):
            at = {j: i for i, j in enumerate(f)}
            seq = [at[take[lb[i]]] for i in anchors]
            return sum((y - x) % nf for x, y in zip(seq, seq[1:] + seq[:1]))
        if runs(fb[::-1]) < runs(fb): fb = fb[::-1]
        if runs(fb) not in (0, nf):
            h.face_rejects.append('hairline out of order round the face'); return None
        at = {j: i for i, j in enumerate(fb)}
        for i0, i1 in zip(anchors, anchors[1:] + [anchors[0] + len(lb)]):
            inner = [lb[i % len(lb)] for i in range(i0 + 1, i1)]
            if not inner: continue
            p0, p1 = at[take[lb[i0]]], at[take[lb[i1 % len(lb)]]]
            span_ = (p1 - p0) % nf if (p1 - p0) % nf or len(anchors) > 1 else nf
            chain = [fb[(p0 + k) % nf] for k in range(span_ + 1)]
            # cost[k][j]: the best for the first k + 1 points with point k on chain[j]
            cost = [[math.dist(M.pts[inner[0]], P[c]) for c in chain]]
            for v in inner[1:]:
                prev, best_, row = cost[-1], float('inf'), []
                for j, c in enumerate(chain):
                    best_ = min(best_, prev[j])
                    row.append(best_ + math.dist(M.pts[v], P[c]))
                cost.append(row)
            j = min(range(len(chain)), key=lambda j: cost[-1][j])
            for k in range(len(inner) - 1, -1, -1):
                take[inner[k]] = chain[j]
                if k: j = min(range(j + 1), key=lambda jj: cost[k - 1][jj])
    else:
        fpsi = {j: psi(P[j]) for j in fb}
        for v in lb:
            if v not in take: take[v] = min(fb, key=lambda j: gap(fpsi[j], psi(M.pts[v])))
    # one side mirrored onto the other: the disc's faces are drawn alike on both sides, but the steps above (the
    # cuts, the welds, points just on the face's edge) can come out differently on each, so the model's left half
    # (+x) is kept and mirrored, the lattice's points there take the mirrors of their twins' (a face with polygons
    # across its middle is left as it is)
    eps = 1e-6 * h.W
    if not any(min(P[j][0] for j in q) < -eps and max(P[j][0] for j in q) > eps for q in polys):
        cm = {c: COLS.index(-COLS[c]) if -COLS[c] in COLS else c for c in range(len(COLS))}     # 180 its own
        twin = {ids[r, c]: ids[r, cm[c]] for r, c in ids}
        mj = {}
        def mirror(j):
            if abs(P[j][0]) <= eps: return j
            if j not in mj: P.append((-P[j][0], P[j][1], P[j][2])); mj[j] = len(P) - 1
            return mj[j]
        polys0, dirs0 = polys, dirs
        half = [(q, n) for q, n in zip(polys, dirs) if all(P[j][0] >= -eps for j in q)]
        polys = [q for q, n in half] + [[mirror(j) for j in reversed(q)] for q, n in half]
        dirs = [n for q, n in half] + [(-n[0], n[1], n[2]) for q, n in half]
        right = {v: j for v, j in take.items() if (M.pts[v][0] > eps and P[j][0] >= -eps) or
                 (abs(M.pts[v][0]) <= eps and abs(P[j][0]) <= eps)}
        if simple(polys):                               # onto the mirrored outline (its middle can change)
            ring_ = [j for j in loop_of(polys) if P[j][0] >= -eps]
            for v, j in right.items():
                if j not in ring_:
                    on = [k for k in ring_ if abs(P[k][0]) <= eps] if abs(M.pts[v][0]) <= eps else ring_
                    if on: right[v] = min(on, key=lambda k: math.dist(P[k], P[j]))
        for v in lb:
            if v in right: continue
            if M.pts[v][0] < -eps and twin.get(v) in right and P[right[twin[v]]][0] >= -eps:
                right[v] = mirror(right[twin[v]])
            elif abs(M.pts[v][0]) <= eps:                    # on the middle: the face's middle point nearest
                mids = [j for q in polys for j in q if abs(P[j][0]) <= eps]
                if mids: right[v] = min(mids, key=lambda j: math.dist(P[j], M.pts[v]))
        h.face_mirror = (len(right) == len(lb), simple(polys), set(right.values()) <= set(loop_of(polys)) if simple(polys) else None)
        if all(h.face_mirror):
            take = right
            fb = loop_of(polys)
        else: polys, dirs = polys0, dirs0               # as it was
    # the lattice's outline in order should meet the face's in order (a check: h.face_order the steps back); the
    # face's loop turned to run as the lattice's
    pos = {j: i for i, j in enumerate(fb)}
    seq = [pos[take[v]] for v in lb]
    steps = [(y - x) % len(fb) for x, y in zip(seq, seq[1:] + seq[:1])]
    fwd = sum(s for s in steps if s <= len(fb) // 2); back = sum(len(fb) - s for s in steps if s > len(fb) // 2)
    h.face_order = min(fwd, back)
    if back > fwd: fb = fb[::-1]
    # the face's outline points no lattice point took (between two that did): into the lattice's polygon along
    # that edge (hair, side, jaw), at the face's point, so neither side moves (moved onto the lattice's straight
    # edge, inside the curve of the head, a thin face polygon turned over)
    pos = {j: i for i, j in enumerate(fb)}
    between = {}
    for v1, v2 in zip(lb, lb[1:] + lb[:1]):
        a, b = take[v1], take[v2]
        if a == b: continue
        k = (pos[b] - pos[a]) % len(fb)
        mids = [fb[(pos[a] + t) % len(fb)] for t in range(1, k)]
        if mids: between[v1, v2] = mids
    if any(len(m) > 4 for m in between.values()):
        h.face_rejects.append('a lattice edge along more than five of the face outline edges'); return None
    # polygons flattened onto the hairline (their points all on the hair's lower edge, no area left) go
    edge = [(P[take[a]], P[take[b]]) for a, b in zip(lb, lb[1:] + lb[:1]) if a in top and b in top]
    on_edge = lambda j: any(seg_dist(P[j], a, b) < 1e-6 for a, b in edge)
    span = max(math.dist(P[a], P[b]) for q in polys for a in q for b in q)
    thin = lambda q: size(newell([P[j] for j in q])) < 0.02 * max(math.dist(P[a], P[b]) for a in q for b in q) ** 2
    keep = [not (all(on_edge(j) for j in q) and thin(q)) for q in polys]
    polys, dirs = [q for q, k in zip(polys, keep) if k], [n for n, k in zip(dirs, keep) if k]
    # the face must fit: every polygon still facing the way it did on the disc, not folded, and the outlines in order
    bad = [([P[j] for j in q], n0) for q, n0 in zip(polys, dirs) if turned(q, n0, 1e-4 * span ** 2)]
    h.face_bad = bad
    h.face_dbg = (list(P), [list(q) for q in polys], dict(take), list(lb), list(fb), [M.pts[v] for v in lb])
    if h.face_order or bad:
        h.face_rejects.append(f'outline steps back {h.face_order}' if h.face_order else f'{len(bad)} polygons turned in')
        return None
    # the lattice's polygons round the face: their points on the face's, the face's points between put in, each cut
    # where that made it fold (an eased step pulls a hair polygon's corner across it), each piece facing as it did
    saved = (list(M.pts), list(M.faces))
    before = {k: newell([M.pts[i] for i in dict.fromkeys(f[0])]) for k, f in enumerate(M.faces) if set(take) & set(f[0])}
    for v, j in take.items(): M.pts[v] = P[j]
    faces, folded = [], 0
    for k, f in enumerate(M.faces):
        if k not in before: faces.append(f); continue
        grown = list(dict.fromkeys(f[0]))
        for (v1, v2), mids in between.items():
            for i in range(len(grown)):
                a, b = grown[i], grown[(i + 1) % len(grown)]
                if (a, b) in ((v1, v2), (v2, v1)):
                    ins = [M.point(P[j]) for j in (mids if (a, b) == (v1, v2) else mids[::-1])]
                    grown = grown[:i + 1] + ins + grown[i + 1:]
                    break
        q = []                                          # corners now in one place: one
        for i in grown:
            if not q or math.dist(M.pts[i], M.pts[q[-1]]) > 1e-9: q.append(i)
        while len(q) > 1 and math.dist(M.pts[q[0]], M.pts[q[-1]]) <= 1e-9: q.pop()
        if len(q) < 3: continue
        for r in pieces(q, M.pts, before[k]):
            n = newell([M.pts[i] for i in r])
            if sum(n[i] * before[k][i] for i in range(3)) <= 0 and size(n) > 1e-4 * span ** 2:
                folded += 1; h.face_folds = getattr(h, 'face_folds', []) + [[M.pts[i] for i in r]]
            faces.append((r + [r[0]] if len(r) == 3 else r, *f[1:]))
    if folded:                                          # a lattice polygon turned over: not this face
        M.pts, M.faces = saved[0], saved[1]
        h.face_rejects.append(f'{folded} hair or skin polygons turned over'); return None
    M.faces = faces
    tidy(M)
    new, out = {}, []
    for q in polys:
        q = [new.setdefault(i, M.point(P[i])) for i in q]
        if len(q) == 3: q.append(q[0])
        q = orient(M, q, (0.0, sum(M.pts[i][1] for i in q) / 4, 0.0))
        out.append(tex_corners(M, q))
    h.eye_at = eye_at
    h.face_tris = [tuple(M.pts[i] for i in t) for q in out for t in ((q[0], q[1], q[2]), (q[0], q[2], q[3]))
                   if len(set(t)) == 3]
    return out


def slant(corners):
    """how far (degrees, seen from the front) a polygon's texture rows run from level: a quad's A-B and D-C, a
    triangle's (C = D) A-B"""
    A, B, C, D = corners
    ang = lambda u, v: abs(math.degrees(math.atan2(v[1] - u[1], v[0] - u[0])) + 90) % 180 - 90
    rows = [(A, B)] if math.dist(C, D) < 1e-9 else [(A, B), (D, C)]
    return max(abs(ang(u, v)) for u, v in rows if math.dist(u, v) > 1e-9) if rows else 0.0


def eye_band(h):
    """the heights (model units) of the level cuts through the face, over the brows and under the eyes, with
    "eye_band": true (about ten more face polygons; else the slanting rows get square texels: build)"""
    s = h.s
    if 'eyes' not in s or not s.get('eye_band'): return []
    e, b = s['eyes'], s.get('brows') or {}
    y0, eh, rd = e.get('y', EYE_Y), e.get('h', EYE_H), e.get('round', 0.3)
    th, gap = b.get('thick', 0.035), b.get('gap', 0.012)
    by = b.get('y', y0 - eh / 2 - gap - th / 2 - rd * 0.5 * eh / 2) if b else y0 - eh / 2
    return [(by - th / 2 - 0.02) * h.H, (y0 + eh * 0.75 + 0.02) * h.H]


def hcut(polys, dirs, P, c):
    """the polygons cut by the level plane y = c (P grows by the points on it, one per edge cut, shared by the
    polygons either side)"""
    made, out, outd = {}, [], []
    eps = 1e-9
    for q, n in zip(polys, dirs):
        ys = [P[j][1] for j in q]
        if min(ys) >= c - eps or max(ys) <= c + eps: out.append(q); outd.append(n); continue
        up, down = [], []
        for a, b in zip(q, q[1:] + q[:1]):
            ya, yb = P[a][1], P[b][1]
            if ya <= c + eps: up.append(a)
            if ya >= c - eps: down.append(a)
            if (ya - c) * (yb - c) < -eps * eps and abs(ya - c) > eps and abs(yb - c) > eps:
                k = frozenset((a, b))
                if k not in made:
                    t = (c - ya) / (yb - ya)
                    P.append(tuple(P[a][i] + (P[b][i] - P[a][i]) * t for i in range(3))); made[k] = len(P) - 1
                up.append(made[k]); down.append(made[k])
        for r in (up, down):
            r = list(dict.fromkeys(r))
            if len(r) >= 3: out.append(r); outd.append(n)
    return out, outd


def newell(pts):
    """a polygon's normal times twice its area (Newell's method)"""
    n = [0.0, 0.0, 0.0]
    for a, b in zip(pts, pts[1:] + pts[:1]):
        n[0] += (a[1] - b[1]) * (a[2] + b[2]); n[1] += (a[2] - b[2]) * (a[0] + b[0]); n[2] += (a[0] - b[0]) * (a[1] + b[1])
    return n


def seg_dist(p, a, b):
    ab = [b[i] - a[i] for i in range(3)]
    L = sum(v * v for v in ab)
    t = 0.0 if not L else max(0.0, min(1.0, sum((p[i] - a[i]) * ab[i] for i in range(3)) / L))
    return math.dist(p, [a[i] + ab[i] * t for i in range(3)])


def simple(polys):
    """the polygons' outline one loop, no point on it twice"""
    from collections import Counter
    e = Counter(frozenset((a, b)) for q in polys for a, b in zip(q, q[1:] + q[:1]) if a != b)
    deg = Counter(x for k, c in e.items() if c == 1 for x in k)
    return bool(deg) and all(v == 2 for v in deg.values()) and len(loop_of(polys)) == len(deg)


def loop_of(polys):
    """the outline of polygons (point numbers) as one loop of points in order (the longest, if several)"""
    from collections import Counter
    e = Counter(frozenset((a, b)) for q in polys for a, b in zip(q, q[1:] + q[:1]) if a != b)
    nb = {}
    for k, c in e.items():
        if c == 1:
            a, b = tuple(k); nb.setdefault(a, []).append(b); nb.setdefault(b, []).append(a)
    seen, out = set(), []
    for v0 in nb:
        if v0 in seen: continue
        loop, prev, v = [v0], None, v0
        seen.add(v0)
        while True:
            nxt = [w for w in nb[v] if w != prev and w not in seen]
            if not nxt: break
            prev, v = v, nxt[0]; loop.append(v); seen.add(v)
        out.append(loop)
    return max(out, key=len)


def pieces(q, P, n0):
    """a polygon cut into convex quads and triangles where it has more than four corners or is not convex (points
    put into the face's outline: the hairline's step makes a notch): every piece convex and turned as the polygon
    was on the disc (n0), with no other corner inside it; of the ways to cut it, the fewest pieces of those whose
    pieces all face within about 80 degrees of n0, else the one whose worst piece faces most nearly as n0"""
    sub = lambda a, b: [a[i] - b[i] for i in range(3)]
    cross = lambda u, v: (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
    dot = lambda u, v: sum(u[i] * v[i] for i in range(3))
    L0 = math.sqrt(dot(n0, n0)) or 1

    def facing(r):
        n = newell([P[i] for i in r]); L = math.sqrt(dot(n, n))
        return dot(n, n0) / L / L0 if L else -1.0

    def ok(r):
        # each corner turns the way n0 does: a triangle's by at least 3 degrees (no slivers), a quad's may run
        # straight (a point put on an edge: a triangle with a point on its side)
        for k in range(len(r)):
            a, b, c = P[r[k - 1]], P[r[k]], P[r[(k + 1) % len(r)]]
            u, v = sub(b, a), sub(c, b)
            sine = dot(cross(u, v), n0) / ((math.sqrt(dot(u, u) * dot(v, v)) * L0) or 1)
            if sine < (0.05 if len(r) == 3 else -0.02): return False
        for j in q:
            if j in r: continue
            if all(dot(cross(sub(P[r[(k + 1) % len(r)]], P[r[k]]), sub(P[j], P[r[k]])), n0) > 0 for k in range(len(r))):
                return False
        return True
    memo = {}

    def best(r):
        if r in memo: return memo[r]
        n, opts = len(r), []
        if n == 3 or (n == 4 and ok(r)): opts.append((facing(r) if ok(r) else -2.0, [list(r)]))
        for i in range(n if n > 3 else 0):
            for L in (4, 3):
                if L >= n: continue
                a = tuple(r[(i + k) % n] for k in range(L))
                if not ok(a): continue
                sb, pb = best(tuple(r[(i + L - 1 + k) % n] for k in range(n - L + 2)))
                opts.append((min(facing(a), sb), [list(a)] + pb))
        if not opts: opts.append((-2.0, [[r[0], r[k], r[k + 1]] for k in range(1, n - 1)]))
        memo[r] = max(opts, key=lambda o: (o[0] > 0.17, -len(o[1]), o[0]))
        return memo[r]
    return best(tuple(q))[1]


def tidy(M):
    """polygons whose corners met (the lattice's points put on the face's outline): two corners in one place make
    a triangle (its repeated corner last, as orient's), fewer than three places nothing"""
    faces = []
    for idx, *rest in M.faces:
        q = []
        for i in (idx[:3] if idx[3] == idx[0] else idx):
            if all(math.dist(M.pts[i], M.pts[k]) > 1e-9 for k in q): q.append(i)
        if len(q) < 3: continue
        faces.append((q + [q[0]] if len(q) == 3 else q, *rest))
    M.faces = faces


def tex_corners(M, q):
    """the polygon's corners turned (its winding kept) so its texture's rows run across the face, as the eyes, brows
    and mouth are drawn: a quad's A-B the most level edge; a triangle's most level edge as A-B and its apex doubled
    as C and D, so each row runs parallel to that edge (with A = D, the disc's way, the rows fan out from A and a
    level lid or brow crosses them in steps; A = B would do as well but leaves the first three corners, which
    some readers take the polygon's facing from, in a line)"""
    lev = lambda a, b: abs(M.pts[a][0] - M.pts[b][0]) - abs(M.pts[a][1] - M.pts[b][1])
    if len(set(q)) == 3:
        t = list(dict.fromkeys(q))
        k = max(range(3), key=lambda k: lev(t[(k + 1) % 3], t[(k + 2) % 3]))
        return [t[(k + 1) % 3], t[(k + 2) % 3], t[k], t[k]]
    ks = [k for k in range(4) if bent(M, q[k:] + q[:k])] or list(range(4))
    k = max(ks, key=lambda k: lev(q[k], q[(k + 1) % 4]) + lev(q[(k + 3) % 4], q[(k + 2) % 4]))
    return q[k:] + q[:k]


def bent(M, q):
    """the polygon's first three corners turn (not in a line: a quad with a point on an edge has one straight
    corner), so that whatever takes its facing from them gets it right"""
    a, b, c = (M.pts[i] for i in q[:3])
    u = [b[k] - a[k] for k in range(3)]; v = [c[k] - a[k] for k in range(3)]
    cr = math.sqrt(sum(x * x for x in (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])))
    n = newell([M.pts[i] for i in dict.fromkeys(q)])
    return cr >= 0.05 * math.sqrt(sum(x * x for x in n))


def orient(M, q, inside):
    """the polygon's corners in the order that turns it away from `inside` (a triangle keeps its repeated corner
    last)"""
    P = M.pts
    nrm = newell([P[i] for i in dict.fromkeys(q)])
    cen = [sum(P[i][k] for i in q) / 4 for k in range(3)]
    if sum(nrm[k] * (cen[k] - inside[k]) for k in range(3)) >= 0: return q
    return [q[0], q[2], q[1], q[0]] if q[3] == q[0] else [q[0], q[3], q[2], q[1]]


def ears(M, h, e, skin, shade_):
    if isinstance(e, str): e = {'type': e}
    if e.get('type', 'human') == 'none': return
    for side in (1, -1):
        deg = side * 97
        top, bot = h.surface(deg, 0.53), h.surface(deg, 0.71)
        # on a disc face's polygons (disc_face) the face's sides can reach past the skull: the ear out on them
        if getattr(h, 'face_tris', None):
            def out_to_face(p):
                ts = [v for v in (ray_tri((0.0, p[1], p[2]), (side, 0.0, 0.0), t) for t in h.face_tris) if v is not None]
                return (side * (max(ts) + 0.01), p[1], p[2]) if ts and max(ts) > abs(p[0]) else p
            top, bot = out_to_face(top), out_to_face(bot)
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
            cp = (bot[0] + side * 0.04 * k * h.W, bot[1] - 0.03 * h.H, bot[2] + 0.14 * k * h.D / 2)
            dp = (top[0] + side * 0.07 * k * h.W, top[1] - 0.01 * h.H - 0.04 * (k - 1) * h.H, top[2] + 0.16 * k * h.D / 2)
            c, d = M.point(cp), M.point(dp)
            if e.get('inner', True):
                # the hollow: the half next to the head in the shade colour, its outer edge a little forward and
                # out, so from the side the ear shows its inside and a rim (one flat skin piece read as covered
                # over: the owner on Lowe, 9 Nov)
                f = 0.5
                mt = tuple(top[i] + (dp[i] - top[i]) * f for i in range(3))
                mb = tuple(bot[i] + (cp[i] - bot[i]) * f for i in range(3))
                mt, mb = M.point((mt[0] + side * 0.015 * k * h.W, mt[1], mt[2] - 0.03 * k * h.D / 2)), \
                    M.point((mb[0] + side * 0.015 * k * h.W, mb[1], mb[2] - 0.03 * k * h.D / 2))
                M.quad([a, mt, mb, b], shade_, True)
                M.quad([mt, d, c, mb], skin, True)
            else:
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
    # a little into the shell (deeper, a blade's long base trailing back inside it showed through the hair in the
    # painter's order: Max's back blades, 9 Nov)
    sink = [h.middle[i] + (p[i] - h.middle[i]) * sp.get('tuck', 0.97) for i in range(3)]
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


TUCK = 0.92          # hair pieces' roots this far out from the middle of the head, of the shell's: inside it, so each
                     # piece grows out of the hair from every side (on the shell's smooth surface, its faceted cells
                     # left gaps under them: the owner's "float", 9 Nov)


def tucked(h, deg, y, k=TUCK):
    p = h.surface(deg, y, True); m = h.middle
    return tuple(m[i] + (p[i] - m[i]) * k for i in range(3))


def off_face(h, deg, y, out):
    """the skull's point at deg, y put out past the face's own planes (disc_face's can stand out past the skull) and
    out "out" more, along the level line from the head's vertical axis"""
    t = h.surface(deg, y)
    ax = (0.0, t[1], 0.0)
    r = math.dist((t[0], t[2]), (0, 0)) or 1
    far = [v for v in (ray_tri(ax, (t[0] / r, 0.0, t[2] / r), tri) for tri in getattr(h, 'face_tris', ())) if v is not None]
    rt = max([r] + far)
    return (t[0] / r * (rt + out), t[1], t[2] / r * (rt + out))


def lock(M, h, lk, colour):
    """a lock of hair over the face: its root inside the shell ("tuck"), out along a ridge "ridge" ("swell" of the way
    down) to its tip "out" off the face; "tip_w": the tip a blunt end that wide (of the root's width), a thick clump
    with a rounded end rather than a point (two quads: the polygons of the pointed lock's two triangles)"""
    (d0, d1), y0 = lk['from'], lk.get('y', 0.2)
    g0, g1 = h.surface(d0, y0, True), h.surface(d1, y0, True)
    k = lk.get('tuck', TUCK)
    a, b = tucked(h, d0, y0, k), tucked(h, d1, y0, k)
    td, ty = lk['tip']
    out = lk.get('out', 0.08) * h.D / 2
    # on a disc face's polygons (disc_face) its flat planes can stand out past the skull: the tip out from them
    # (Medion's front planes hid Max's fringe at 30 to 45 degrees)
    tip = off_face(h, td, ty, out)
    m = tuple((g0[i] + g1[i]) / 2 for i in range(3))
    rm = math.dist((m[0], m[2]), (0, 0)) or 1
    # "root_out" (a headband under it) lifts the ridge further, so the lock arches over the band
    rg = lk.get('ridge', 0.1)
    rg = (rg + lk.get('root_out', 0.0) if rg else 0.0) * h.D / 2          # (a flat lock stays one triangle)
    sw = lk.get('swell', 0.3)                      # the fold's place along the lock: further down, a fuller clump
    ridge = (m[0] + m[0] / rm * rg, m[1] + (tip[1] - m[1]) * sw, m[2] + m[2] / rm * rg)
    ia, ib = M.point(a), M.point(b)
    inside = (0.0, (a[1] + tip[1]) / 2, 0.0)
    tw = lk.get('tip_w', 0.0)
    if tw:
        # the blunt end across the face at the tip, its middle a little lower (rounded)
        p0, p1 = h.surface(td - 4, ty), h.surface(td + 4, ty)
        ac = [p1[i] - p0[i] for i in range(3)]; L = math.sqrt(sum(v * v for v in ac)) or 1
        half = tw * math.dist(g0, g1) / 2
        tl = M.point(tuple(tip[i] - ac[i] / L * half * (1 if d1 >= d0 else -1) for i in range(3)))
        tr = M.point(tuple(tip[i] + ac[i] / L * half * (1 if d1 >= d0 else -1) for i in range(3)))
        mt = M.point((tip[0], tip[1] + lk.get('round', 0.03) * h.H, tip[2]))
        ir = M.point(ridge if rg else tuple((m[i] + tip[i]) / 2 for i in range(3)))
        M.quad(orient(M, [ia, ir, mt, tl], inside), colour, sort=0xC1)
        M.quad(orient(M, [ir, ib, tr, mt], inside), colour, sort=0xC1)
        return
    it = M.point(tip)
    if not rg:                                                     # one flat triangle
        M.quad(orient(M, [ia, ib, it, ia], inside), colour, sort=0xC1); return
    ir = M.point(ridge)
    M.quad(orient(M, [ia, ir, it, ia], inside), colour, sort=0xC1)
    M.quad(orient(M, [ir, ib, it, ir], inside), colour, sort=0xC1)


def hair_point(h, deg, y, out, hang=0.62):
    """a point "out" (of D/2) off the head at deg and y (of H): out from a centre on the head's axis a quarter of H
    below it (at most 0.45 H down: on the crown it is up), past the face's own planes where they stand out
    (disc_face); below "hang" (of H) the point at "hang" dropped straight down, as hair hangs past the jaw"""
    deg = (deg + 180) % 360 - 180
    p = h.surface(deg, min(y, hang))
    c = (0.0, min(p[1] + 0.25 * h.H, 0.45 * h.H), 0.0)
    d = [p[i] - c[i] for i in range(3)]
    L = math.sqrt(sum(v * v for v in d)) or 1
    d = [v / L for v in d]
    far = [v for v in (ray_tri(c, d, t) for t in getattr(h, 'face_tris', ())) if v is not None]
    L = max([L] + far) + out * h.D / 2
    q = [c[i] + d[i] * L for i in range(3)]
    if y > hang: q[1] = y * h.H
    return tuple(q)


def deg_x(h, xk, y, back=False):
    """the angle (from the face) of the skull's point at height y (of H) whose x is xk (of W/2), on the front or the
    back half; past the skull's width there, its side (90)"""
    x = xk * h.W / 2
    side = 1 if x >= 0 else -1
    if abs(h.surface(side * 90, y)[0]) <= abs(x): return side * 90.0
    lo, hi = 0.0, 90.0
    for _ in range(24):
        m = (lo + hi) / 2
        if abs(h.surface(side * (180 - m if back else m), y)[0]) < abs(x): lo = m
        else: hi = m
    return side * (180 - lo if back else lo)


def clump(M, h, cl, colour):
    """a clump of hair, one lock as the art draws it, laid along a path over the head: "path" [[deg, y, out], ...]
    its spine (deg from the face, + the model's left; y of H, past 1 below the chin; out off the head, of D/2: the
    root's at or under the hair shell's, so it grows out of it), "width" across it, one or one a point (of W/2; a last
    0 ends it in a point), "ridge" its spine stood out over its edges, one or one a point (of D/2: a roof the light
    breaks on; 0 flat, one polygon a step), "hang" (hair_point), "near" (sorted by its nearest corner: drawn over the
    face, a fringe), "mirror" (its twin on the other side as well). The art's locks traced one by one, so each head's
    hair is its own shape (the owner, 30 Nov: not the shell and curtain templates). A point [x, y, out, "f" | "b"]
    is placed by its x (of W/2) on the front or back half instead (deg_x: hair combed straight back, a strand at one
    x over the crown)"""
    path = [(deg_x(h, p[0], p[1], p[3] == 'b'), p[1], p[2]) if len(p) == 4 else tuple(p) for p in cl['path']]
    n = len(path)
    per = lambda v, d: (list(v) + [v[-1]] * n)[:n] if isinstance(v, (list, tuple)) else [v] * n
    wid, rid = per(cl.get('width', 0.2), 0.2), per(cl.get('ridge', 0.05), 0.05)
    hang, srt = cl.get('hang', 0.62), 0xC1 if cl.get('near') else None
    for side in ((1, -1) if cl.get('mirror') else (1,)):
        P = [(d * side, y, o) for d, y, o in path]
        base = [hair_point(h, d, y, o, hang) for d, y, o in P]
        cen = [(0.0, min(b[1] + 0.25 * h.H, 0.45 * h.H), 0.0) for b in base]
        L, S, R = [], [], []
        for k in range(n):
            a, b = base[max(k - 1, 0)], base[min(k + 1, n - 1)]
            t = [b[i] - a[i] for i in range(3)]
            nrm = [base[k][i] - cen[k][i] for i in range(3)]
            ac = [t[1] * nrm[2] - t[2] * nrm[1], t[2] * nrm[0] - t[0] * nrm[2], t[0] * nrm[1] - t[1] * nrm[0]]
            la = math.sqrt(sum(v * v for v in ac)) or 1
            w = wid[k] * h.W / 4
            ends = []
            for sg in (1, -1):
                e = [base[k][i] + ac[i] / la * w * sg for i in range(3)]
                # back onto the head (its own deg and y) and out as the spine is
                ed = math.degrees(math.atan2(e[0], -e[2]))
                ends.append(M.point(hair_point(h, ed, e[1] / h.H, P[k][2], hang)) if w else None)
            spine = M.point(hair_point(h, P[k][0], P[k][1], P[k][2] + rid[k], hang))
            L.append(ends[0] if w else spine); R.append(ends[1] if w else spine); S.append(spine)
        for k in range(n - 1):
            inside = tuple((cen[k][i] + cen[k + 1][i]) / 2 for i in range(3))
            if rid[k] or rid[k + 1]:
                for q in ([L[k], S[k], S[k + 1], L[k + 1]], [S[k], R[k], R[k + 1], S[k + 1]]):
                    q = list(dict.fromkeys(q)); q += [q[0]] * (4 - len(q))
                    if len(set(q)) >= 3: M.quad(orient(M, q, inside), colour, True, sort=srt)
            else:
                q = list(dict.fromkeys([L[k], R[k], R[k + 1], L[k + 1]])); q += [q[0]] * (4 - len(q))
                if len(set(q)) >= 3: M.quad(orient(M, q, inside), colour, True, sort=srt)


def mass(M, h, ms, colour):
    """a sheet of hair, solid: "cols" [[point, ...], ...] lines of points from the root to the tip lying side by side
    across the hair (each point [deg, y, out] or [x, y, out, "f" | "b"], as clump's), every column the same count of
    points; neighbouring columns joined into quads, so the hair is one surface without gaps between its locks (the
    owner, 1 Dec: the clumps' strands showed gaps and bits missing). "facet": every other column out that much more
    (of D/2): ridges along it the light breaks on, the locks without splitting them; "mirror": its twin on the other
    side, joined to it where its first or last column lies on the middle (x 0, deg 0 or 180: one sheet over both
    sides), apart otherwise (a parting); "closed": the last column joined back to the first; "hang", "near" as
    clump's"""
    hang, srt, fac = ms.get('hang', 0.62), 0xC1 if ms.get('near') else None, ms.get('facet', 0.0)
    cols = [[(deg_x(h, p[0], p[1], p[3] == 'b'), p[1], p[2]) if len(p) == 4 else tuple(p) for p in c] for c in ms['cols']]
    n = len(cols[0])
    if any(len(c) != n for c in cols): raise ValueError('mass: every column needs the same count of points')
    mid = lambda c: all(abs((d + 180) % 360 - 180) < 1e-6 or abs(abs((d + 180) % 360 - 180) - 180) < 1e-6 for d, _, _ in c)
    sheets = [cols]
    if ms.get('mirror'):
        neg = [[(-d, y, o) for d, y, o in c] for c in cols]
        if mid(cols[0]): sheets = [neg[:0:-1] + cols]
        elif mid(cols[-1]): sheets = [cols + neg[-2::-1]]
        else: sheets = [cols, neg]
    for sh in sheets:
        m = len(sh)
        P = [[M.point(hair_point(h, d, y, o + (fac if j % 2 and 0 < j < m - 1 else 0.0), hang)) for d, y, o in c]
             for j, c in enumerate(sh)]
        pairs = [(j, j + 1) for j in range(m - 1)] + ([(m - 1, 0)] if ms.get('closed') else [])
        for j0, j1 in pairs:
            for k in range(n - 1):
                q = list(dict.fromkeys([P[j0][k], P[j1][k], P[j1][k + 1], P[j0][k + 1]]))
                if len(q) < 3: continue
                q += [q[0]] * (4 - len(q))
                my = sum(M.pts[i][1] for i in q) / 4
                inside = (0.0, min(my + 0.25 * h.H, max(0.45 * h.H, my)), 0.0)
                M.quad(orient(M, q, inside), colour, True, sort=srt)


def sideburns(M, h, sb, colour, side_row):
    """hair down the side of the face in front of the ear, lying on it: from inside the shell's lower edge at the
    side (side_row: that edge's height, of H) down to "y", from "from" to "to" degrees (toward the ear), "out" off
    the face, narrowing toward the ear to "tip" of its width at the bottom (0: a point); "rows" 2 (a bend half way,
    following the cheek) or 1; "sides" [1, -1] (+1 the model's left). In place of a lock hung beside the face, which
    stood off it as a chevron (the owner, 9 Nov)"""
    d0, d1 = sb.get('from', 64), sb.get('to', 94)
    yb, out = sb.get('y', 0.7), sb.get('out', 0.03) * h.D / 2
    yt = side_row - sb.get('under', 0.08)            # a colour of its own under a cap or band: "under" 0.01
    rows = sb.get('rows', 2)
    tipf = sb.get('tip', 0.45)
    yf = min(yb, 0.84)                               # past the jaw's side (long hair) it hangs straight down
    def low(deg):
        p = off_face(h, deg, yf, out)
        return p if yb <= yf else (p[0] * 1.03, yb * h.H, p[2] * 1.03)
    for side in sb.get('sides', (1, -1)):
        f, e = side * d0, side * d1
        top = [M.point(tucked(h, f, yt, sb.get('tuck', TUCK))), M.point(tucked(h, e, yt, sb.get('tuck', TUCK)))]
        ym = side_row + (yf - side_row) * 0.45
        fb = e + (f - e) * tipf                              # the bottom's front edge, toward the ear's side
        if rows == 2:
            mid = [M.point(off_face(h, f + (fb - f) * 0.4, ym, out)), M.point(off_face(h, e, ym, out))]
        bot = [M.point(low(fb)), M.point(low(e))]
        inside = (0.0, (yt + yb) / 2 * h.H, 0.0)
        if rows == 2:
            M.quad(orient(M, [top[0], top[1], mid[1], mid[0]], inside), colour, sort=0xC1)
            q = [mid[0], mid[1], bot[1], bot[0]] if tipf else [mid[0], mid[1], bot[1], mid[0]]
        else:
            q = [top[0], top[1], bot[1], bot[0]] if tipf else [top[0], top[1], bot[1], top[0]]
        M.quad(orient(M, q, inside), colour, sort=0xC1)


def curtain(M, h, cu, colour):
    stripe = headgear.colour(cu['stripe']) if 'stripe' in cu else colour      # every other strand
    d0, d1 = cu.get('from', 100), cu.get('to', -100)
    n = cu.get('segments', 8)
    span = (d1 - d0) % 360                                       # 100 to -100: through the back
    y, L, fl = cu.get('y', 0.45), cu.get('length', 1.4) * h.H, cu.get('flare', 1.25)
    jag, back = cu.get('jag', 0.25) * h.H, cu.get('back', 0.0) * h.D / 2
    # "lift": its top out off the shell (over a headband); "lengths": each edge's length, of "length" (a fringe
    # swept longer one side); "near": sorted by the nearest corner, drawn over the face (a fringe)
    lift, lens, srt = 1.0 + cu.get('lift', 0.0), cu.get('lengths'), 0xC1 if cu.get('near') else None
    tops, bots = [], []
    for k in range(n + 1):
        deg = d0 + span * k / n
        p = h.surface(deg, y, True)
        p = (p[0] * lift, p[1], p[2] * lift)
        Lk = L * (lens[k] if lens else 1.0)
        # the top inside the shell ("tuck"), so the hair grows out of it: on the shell's smooth surface (or
        # lifted off it) the faceted cells left a gap above the strands from the side ("float")
        tops.append(M.point(tucked(h, deg, y, cu.get('tuck', TUCK))))
        bots.append(M.point((p[0] * fl, p[1] + Lk, p[2] * fl + back)))
    for k in range(n):
        inside = (0.0, M.pts[tops[k]][1] + L / 2, back / 2)
        c = stripe if k % 2 else colour
        M.quad(orient(M, [tops[k], tops[k + 1], bots[k + 1], bots[k]], inside), c, True, sort=srt)
        if jag:
            a, b = M.pts[bots[k]], M.pts[bots[k + 1]]
            tip = M.point(tuple((a[i] + b[i]) / 2 for i in range(3)))
            M.pts[tip] = (M.pts[tip][0], M.pts[tip][1] + jag * (1 if k % 2 else 0.55), M.pts[tip][2])
            M.quad(orient(M, [bots[k], bots[k + 1], tip, bots[k]], inside), c, True, sort=srt)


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
    ring = hb.get('ring')
    for c in range(n):
        c2 = (c + 1) % n
        face = not is_hair(b, c) and abs(COLS[c]) <= h.face_cols and abs(COLS[c2]) <= h.face_cols
        if face and not ring: continue                     # painted there
        # "ring": quads all round, drawn over the face (a bald head: Medion's temple polygon runs from the crown to
        # the cheek there and its texture twists, the painted band on it landing below the rest)
        M.quad(orient(M, [top[c], top[c2], bot[c2], bot[c]], (0.0, (y0 + y1) / 2, 0.0)), colour,
               sort=0xC1 if ring and face else None)
    if hb.get('plate'):
        # a metal plate on the band's front (a circlet's, a promoted hero's): a quad standing off the forehead over
        # the band, taller than it, and its top edge back to the head, so it shows thick from the side
        pl = hb['plate']
        w, ht, po = pl.get('w', 22), pl.get('h', 1.6) * (y1 - y0) / h.H, pl.get('out', 0.05) * h.D / 2
        ym = (y0 + y1) / 2 / h.H
        ya, yb_ = ym - ht / 2, ym + ht / 2
        fl, fr = off_face(h, w, ya, po), off_face(h, -w, ya, po)
        bl, br = off_face(h, w * 1.1, yb_, po), off_face(h, -w * 1.1, yb_, po)
        q = [M.point(p) for p in (fl, fr, br, bl)]
        mid = (0.0, ym * h.H, 0.0)
        pc = col(pl.get('colour', '#e8ecf0'))
        M.quad(orient(M, q, mid), pc, sort=0xC1)
        if pl.get('thick', True):
            back = [M.point(off_face(h, w, ya, 0.0)), M.point(off_face(h, -w, ya, 0.0))]
            M.quad(orient(M, [back[0], back[1], q[1], q[0]], (0.0, ya * h.H + 0.2 * h.H, 0.0)),
                   col(pl.get('edge', shade(pl.get('colour', '#e8ecf0'), 1.12))), sort=0xC1)
    if hb.get('jewel'):
        # a jewel on the band's front where the band is quads (over hair: Karna's circlet round her bouffant): a
        # diamond "w" (of W/2) across and "h" (of H) high, "out" (of D/2) in front of the band
        jw = hb['jewel']
        t0, b0 = M.pts[top[0]], M.pts[bot[0]]
        cx, cy, cz = ((t0[i] + b0[i]) / 2 for i in range(3))
        cz -= jw.get('out', 0.03) * h.D / 2
        hw, hh = jw.get('w', 0.1) * h.W / 2, jw.get('h', 0.1) * h.H / 2
        q = [M.point(p) for p in ((cx, cy - hh, cz), (cx + hw, cy, cz), (cx, cy + hh, cz), (cx - hw, cy, cz))]
        M.quad(orient(M, q, (cx, cy, cz + 1.0)), col(jw.get('colour', '#d02838')), sort=0xC1)
    if hb.get('tails'):
        L = hb['tails'] * h.H
        kd = hb.get('knot', 180)                 # the knot's column: 180 behind, 135 / -135 behind an ear
        knot = M.pts[top[COLS.index(kd)]]
        t = math.radians(kd)
        ou, ac = (math.sin(t), 0.0, -math.cos(t)), (math.cos(t), 0.0, math.sin(t))
        for side in (1, -1):
            a = M.point(tuple(knot[i] + ou[i] * 0.05 for i in range(3)))
            b_ = M.point(tuple(knot[i] + ac[i] * side * 0.08 * h.W + ou[i] * 0.2 * h.D / 2 for i in range(3)))
            c_ = M.point(tuple(knot[i] + ac[i] * side * 0.17 * h.W + ou[i] * 0.16 * h.D / 2 for i in range(3)))
            M.pts[b_] = (M.pts[b_][0], knot[1] + L, M.pts[b_][2])
            M.pts[c_] = (M.pts[c_][0], knot[1] + L * 0.9, M.pts[c_][2])
            M.quad([a, b_, c_, a], colour, True)


def hair_lines(M, h, ln, colour, facet=0.0):
    """strand lines lying on the hair shell from front to back, as combed hair is drawn (Hawel's): "count" thin strips
    ("width" of the half-width) in vertical planes spread across ("spread" of the half-width), each from the front
    hairline ("from", of H) up over the crown and down the back to "to", just off the grown shell (past its facets),
    sorted by their nearest corner (0xC1) so they draw over it. Each point is put on the shell's own polygons (cast
    out from the middle of the head) and lifted "out" off them: on the smooth surface the shell is built from, they
    stood above its flat crown"""
    n, spread, wid = ln.get('count', 5), ln.get('spread', 0.6), ln.get('width', 0.05) * h.W / 2
    y0, y1 = ln.get('from', 0.2), ln.get('to', 0.6)
    lift = 1.0 + ln.get('out', 0.015)
    mid = (0.0, 0.5 * h.H, 0.0)
    shell = [tuple(M.pts[i] for i in t) for f in M.faces if f[4] is None
             for t in ((f[0][0], f[0][1], f[0][2]), (f[0][0], f[0][2], f[0][3])) if len(set(t)) == 3]

    def at(xk, y, back):
        """the grown shell's point at height y whose x is xk, on the front or the back half (None: narrower there)"""
        side = 1 if xk >= 0 else -1
        if abs(h.surface(side * 90, y, True)[0]) < abs(xk): return None
        lo, hi = 0.0, 90.0
        for _ in range(28):
            m = (lo + hi) / 2
            if abs(h.surface(side * (180 - m if back else m), y, True)[0]) < abs(xk): lo = m
            else: hi = m
        q = h.surface(side * (180 - lo if back else lo), y, True)
        d = [q[i] - mid[i] for i in range(3)]; L = math.sqrt(sum(v * v for v in d)) or 1; d = [v / L for v in d]
        ts = [v for v in (ray_tri(mid, d, t) for t in shell) if v is not None]
        if not ts: return None                      # past the shell's edge (the hairline): the line starts after
        return tuple(mid[i] + d[i] * max(ts) * lift for i in range(3))
    sf, sb = ln.get('steps', (5, 6))                 # the strips' steps up the front and down the back
    ys = [(y, False) for y in (y0 - (y0 - 0.02) * k / sf for k in range(sf + 1))] + \
         [(y, True) for y in (0.02 + (y1 - 0.02) * k / sb for k in range(1, sb + 1))]
    for j in range(n):
        xk = (-spread + 2 * spread * j / (n - 1)) * h.W / 2 if n > 1 else 0.0
        rows = []
        for y, back in ys:
            a, b = at(xk - wid / 2, y, back), at(xk + wid / 2, y, back)
            if a and b: rows.append((M.point(a), M.point(b), y))
        for (a, b, ya), (c, d, yb) in zip(rows, rows[1:]):
            M.quad(orient(M, [a, b, d, c], (0.0, (ya + yb) / 2 * h.H, 0.0)), colour, sort=0xC1)


def crest(M, h, cr, colour):
    """a crest of hair growing out of the scalp along its middle from the brow ("from", of H) over the crown to the
    nape ("to"), as a mohawk (Sig's): at each of "segments" places its foot is put on the head's own polygons
    either side of the middle ("width", of the half-width) and its edge out from there ("height", of H), every
    other one lower ("jag") and swept back ("sweep"); two faces a segment, ends closed. On the head's polygons
    it grows out of them: a tube laid over the scalp stood off it in an arch"""
    n, w = cr.get('segments', 8), cr.get('width', 0.16) * h.W / 2
    y0, y1, ht = cr.get('from', 0.16), cr.get('to', 0.6), cr.get('height', 0.16) * h.H
    jag, sweep = cr.get('jag', 0.4), cr.get('sweep', 0.25)
    mid = (0.0, 0.5 * h.H, 0.0)
    head = [tuple(M.pts[i] for i in t) for f in M.faces                  # the face's too: a bald brow is face
            for t in ((f[0][0], f[0][1], f[0][2]), (f[0][0], f[0][2], f[0][3])) if len(set(t)) == 3]

    def on_head(x, y, back):
        side = 1 if x >= 0 else -1
        lo, hi = 0.0, 90.0
        for _ in range(28):
            m = (lo + hi) / 2
            if abs(h.surface(side * (180 - m if back else m), y)[0]) < abs(x): lo = m
            else: hi = m
        q = h.surface(side * (180 - lo if back else lo), y)
        d = [q[i] - mid[i] for i in range(3)]; L = math.sqrt(sum(v * v for v in d)) or 1; d = [v / L for v in d]
        ts = [v for v in (ray_tri(mid, d, t) for t in head) if v is not None]
        return tuple(mid[i] + d[i] * (max(ts) if ts else L) * 0.99 for i in range(3)), d
    # the places: up the front to the crown, then down the back
    ys = [(y0 - (y0 - 0.02) * k / (n // 2), False) for k in range(n // 2 + 1)] + \
         [(0.02 + (y1 - 0.02) * k / (n - n // 2), True) for k in range(1, n - n // 2 + 1)]
    rows = []
    for j, (y, back) in enumerate(ys):
        (cl, d), (cr_, _) = on_head(w / 2, y, back), on_head(-w / 2, y, back)
        c = tuple((cl[i] + cr_[i]) / 2 for i in range(3))
        k = ht * (1.0 if j % 2 else 1.0 - jag) * (0.7 if j in (0, len(ys) - 1) else 1.0)
        top = (c[0] + d[0] * k, c[1] + d[1] * k, c[2] + d[2] * k + sweep * k)
        rows.append((M.point(cl), M.point(cr_), M.point(top), c))
    for (l0, r0, t0, c0), (l1, r1, t1, c1) in zip(rows, rows[1:]):
        for q in ([l0, l1, t1, t0], [r0, t0, t1, r1]):
            M.quad(orient(M, q, tuple((c0[i] + c1[i]) / 2 for i in range(3))), colour)
    for l, r, t_, c in (rows[0], rows[-1]):
        M.quad(orient(M, [l, r, t_, l], mid), colour)


def head_tris(M, extra=()):
    """the head's surface as triangles: its polygons so far and the face's (extra: point numbers, not yet drawn)"""
    out = []
    for q in [f[0] for f in M.faces] + [list(q) for q in extra]:
        for t in ((q[0], q[1], q[2]), (q[0], q[2], q[3])):
            if len(set(t)) == 3: out.append(tuple(M.pts[i] for i in t))
    return out


def on_head(h, tris, deg, y, lift=0.0):
    """the head's surface at deg round it and height y (of H): the lattice's point there cast out level from the
    head's axis onto its polygons (the face's own: the lattice's points lie inside or outside them), then lift
    (units) further out"""
    q = h.surface(deg, y)
    o = (0.0, q[1], 0.0)
    d = [q[i] - o[i] for i in range(3)]; L = math.sqrt(sum(v * v for v in d)) or 1; d = [v / L for v in d]
    ts = [v for v in (ray_tri(o, d, t) for t in tris) if v is not None]
    r = (max(ts) if ts else L) + lift
    return tuple(o[i] + d[i] * r for i in range(3))


def deg_at(h, x, y):
    """the angle round the head (front half) whose surface at height y (of H) is x (of the half-width) across"""
    xk = abs(x) * h.W / 2
    lo, hi = 0.0, 95.0
    for _ in range(26):
        m = (lo + hi) / 2
        if abs(h.surface(m, y)[0]) < xk: lo = m
        else: hi = m
    return lo if x >= 0 else -lo


def beard(M, h, bd, colour, under, tris):
    """a beard as the disc's (Obright's, Donhort's, Unoma's): a mass of flat polygons over the lower face from its
    top edge ("top", of H, in the middle under the nose; rising to "side_top" at the sides, "width" degrees round,
    where it meets the hair by the ears) standing off the face ("out", of H, at its lower edge) and hanging
    "length" (of H) below the chin in the middle, less to the sides, widening ("flare"); every other column
    "jag" (of H) shorter, so the middle and alternate columns hang as points (0: one point, the middle). Closed
    underneath (a fan to under the chin, darker). The face's texture under it is painted its colour (h.covers):
    where the Saturn's sort puts a face polygon over it, beard shows, not skin"""
    n = bd.get('segments', 6); n += n % 2
    R = bd.get('rows', 3)
    wd = bd.get('width', 100)
    yt0, yts = bd.get('top', 0.8), bd.get('side_top', 0.55)
    ln, out, flare, jag = bd.get('length', 0.35), bd.get('out', 0.1) * h.H, bd.get('flare', 1.1), bd.get('jag', 0.0)
    lift = 0.012 * h.H
    cols, edge = [], []
    for j in range(n + 1):
        deg = -wd + 2 * wd * j / n
        a = abs(deg) / wd
        yt = yt0 + (yts - yt0) * a ** 1.5
        yj = h.jaw_at(deg)[1] / h.H                          # the jaw line under the column
        yb = max(yj + 0.05, 1.0 + ln * (1 - a * a)) - (jag if (j - n // 2) % 2 else 0.0)
        col = []
        for k in range(R + 1):
            t = k / R
            y = yt + (yb - yt) * t
            p = on_head(h, tris, deg, min(y, yj), lift + out * t ** 0.8)
            if y > yj:                                       # below the jaw: hanging down, widening
                f = 1 + (flare - 1) * t
                p = (p[0] * f, y * h.H, p[2])
            col.append(M.point(p))
        cols.append(col)
        edge.append(h.face_xy(M.pts[col[0]]))
    for j in range(n):
        for k in range(R):
            q = [cols[j][k], cols[j + 1][k], cols[j + 1][k + 1], cols[j][k + 1]]
            ym = sum(M.pts[i][1] for i in q) / 4
            M.quad(orient(M, q, (0.0, ym, 0.0)), colour)
    # underneath: a fan from the lower edge to a point under the chin, in front of the neck
    bz = sum(M.pts[c[-1]][2] for c in cols) / len(cols)
    ny = max(M.pts[c[-1]][1] for c in cols) * 0.5 + h.H * 0.5
    N = M.point((0.0, ny, 0.12 * h.D / 2 - 0.3 * h.W))
    for j in range(n):
        M.quad(orient(M, [cols[j][-1], cols[j + 1][-1], N, cols[j][-1]], (0.0, 0.7 * h.H, bz)), under)
    # the face's texture painted under it, out past the face's edges
    edge[0] = (edge[0][0] - 0.3 * (1 if edge[0][0] > 0 else -1), edge[0][1])
    edge[-1] = (edge[-1][0] - 0.3 * (1 if edge[-1][0] > 0 else -1), edge[-1][1])
    edge = [(x if abs(x) < 1.6 else math.copysign(1.6, x), y) for x, y in edge]
    h.covers.append((edge + [(edge[-1][0], 1.5), (edge[0][0], 1.5)], bd['colour']))


def moustache(M, h, mu, colour, tris):
    """a moustache built as the disc's (Donhort's, Unoma's): a strip across under the nose ("y", of H, its top in the
    middle) out to "w" (of the half-width) each side, "thick" (of H) in the middle and thinning to a point at
    each end, its tips "droop" (of H) lower (negative: up), bulging "out" (of H) off the face in the middle: two
    rows of faces (its top and its underside) over five columns. Painted under, as a beard"""
    y, w, th = mu.get('y', 0.76), mu.get('w', 0.42), mu.get('thick', 0.06)
    droop, out = mu.get('droop', 0.06), mu.get('out', 0.05) * h.H
    lift = 0.012 * h.H
    xs = (-1.0, -0.5, 0.0, 0.5, 1.0)
    cols, cover_t, cover_b = [], [], []
    for xf in xs:
        a = abs(xf)
        yt = y + droop * a ** 1.5
        tk = th * (1 - 0.55 * a)
        x = xf * w
        if a == 1.0:                                         # the tip: one point
            p = M.point(on_head(h, tris, deg_at(h, x, yt + tk / 2), yt + tk / 2, lift + 0.2 * out))
            cols.append((p, p, p))
        else:
            o = lift + out * (1 - a * a)
            e = lift + (o - lift) * 0.6 if mu.get('flat') else lift      # flat: its edges stood off the face too
            cols.append(tuple(M.point(on_head(h, tris, deg_at(h, x, yy), yy, lf)) for yy, lf in
                              ((yt, e), (yt + tk / 2, o), (yt + tk, e))))
        cover_t.append((x, yt)); cover_b.append((x, yt + tk))
    for (t0, f0, b0), (t1, f1, b1) in zip(cols, cols[1:]):
        # "flat": one row of faces, top edge to bottom over the bulge's line (half the polygons)
        for q in ([t0, t1, b1, b0],) if mu.get('flat') else ([t0, t1, f1, f0], [f0, f1, b1, b0]):
            q = [i for k, i in enumerate(q) if i not in q[:k]]
            q = q + [q[0]] * (4 - len(q))
            ym = sum(M.pts[i][1] for i in q) / 4
            M.quad(orient(M, q, (0.0, ym, 0.0)), colour)
    h.covers.append((cover_t + cover_b[::-1], mu['colour']))


def nose_ball(M, h, nb, colour, tris):
    """a big round nose standing off the face (a dwarf's ball nose; Donhort's is built): a ring of six points on the
    face about its middle ("y", of H; "w" of the half-width and "h" of H its half-sizes), a smaller ring "out"
    (of H) and a tip: six quads and six triangles, lit round by the engine. Painted under, as a beard"""
    y, w, hh, out = nb.get('y', 0.7), nb.get('w', 0.14), nb.get('h', 0.06), nb.get('out', 0.08) * h.H
    base, mid, cover = [], [], []
    for i in range(6):
        a = 2 * math.pi * i / 6
        x, yy = w * math.sin(a), y - hh * math.cos(a)
        base.append(M.point(on_head(h, tris, deg_at(h, x, yy), yy, 0.006 * h.H)))
        x2, y2 = 0.85 * x, y - 0.85 * hh * math.cos(a)
        mid.append(M.point(on_head(h, tris, deg_at(h, x2, y2), y2, 0.7 * out)))
        cover.append((x, yy))
    tip = M.point(on_head(h, tris, 0.0, y + 0.15 * hh, out))
    inside = on_head(h, tris, 0.0, y, -0.3 * h.H)
    for i in range(6):
        j = (i + 1) % 6
        M.quad(orient(M, [base[i], base[j], mid[j], mid[i]], inside), colour)
        M.quad(orient(M, [mid[i], mid[j], tip, mid[i]], inside), colour)
    h.covers.append((cover, nb['colour']))


def paint_piece(pt):
    """a drawn texture for a flat piece of gear ("paint" on a fin): its corners A B C D the texture's top left
    clockwise, so u runs A to B and v A to D. "feather": a kite, root A, tip C: a light shaft from A to C, the vane
    in the fin's colour with darker barbs slanting back from the shaft, a dark tip (Minto's pin). "wing": A the root's
    top, B the tip: three feathers along it, each with a light leading edge and a dark line under it, their ends
    darker (Dawn's circlet). -> (w, h, words)"""
    base = rgb(pt['colour']); dark = rgb(pt.get('dark', shade(pt['colour'], 0.55))); light = rgb(pt.get('light', shade(pt['colour'], 1.45)))
    kind, tw, th = pt.get('kind', 'feather'), pt.get('w', 32), pt.get('h', 16)
    out = []
    for j in range(th):
        for i in range(tw):
            u, v = (i + 0.5) / tw, (j + 0.5) / th
            if kind == 'wing':
                band = min(2, int(v * 3)); f = v * 3 - band
                c = light if f < 0.22 else dark if f > 0.86 else base
                if u > 0.82 - 0.08 * band: c = mix(c, dark, 0.5)
            else:
                if abs(u - v) < 0.08: c = light
                elif ((u + v) * 6 + abs(u - v) * 4) % 1 < 0.28: c = dark
                else: c = base
                if u + v > 1.7: c = mix(c, dark, 0.6)
            out.append(word(*c))
    return tw, th, out


def nape(M, h, na, colour):
    """the back hair brought down to a point over the neck, as Synbios's: a fan from the shell at the nape (from
    -"width" to +"width" degrees through the back) to a point "length" (of H) below it. Each segment spans at most
    60 degrees (the fan narrowed to fit): wider ones' bases cut through the head, and one or two of them across
    95 to 110 degrees stood out below it as a flap to one side"""
    wd, n, y = na.get('width', 110), na.get('segments', 4), na.get('y', 0.78)
    wd = min(wd, 30 * n)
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
