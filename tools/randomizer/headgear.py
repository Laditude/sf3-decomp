"""New geometry for a combat model's head (makepack.py "gear"): headbands, caps, helmets, hats, horns, crests and
hair (ponytails, fringes) built from simple shapes fitted to the head and added to the head part, so the head's
animations move them. Flat-coloured polygons like the disc's own (attributes {flag, sort, 0, 0x4C4, colour, 0, 4}:
flag 1 double-sided), each turned outward (the face normal follows (v1 - v0) x (v2 - v0), as every disc polygon's
does), vertex normals 4096 = 1.0.

Model space: y down (the feet at 0), the model faces -z, x to its left. A shape's place and size are fractions of
the head part's box (head_box): x and z from its centre in half-widths, y from its top (0) to its bottom (1).

Gear (a list in a stage's recipe; every item has "colour": "#rrggbb"):
    {"type": "band", "y": 0.3, "height": 0.12, "grow": 1.08}         a ring round the head (headband, circlet),
                                                                      hugging its outline at that height;
                                                                      "flare": 1.4 widens its lower edge (a scarf, a
                                                                      neck guard), "back": true keeps it off the face
                                                                      (a number: from that cosine round the back)
    {"type": "cap", "y": 0.45, "grow": 1.1, "front": 0.0}            a shell over the top down to y (cap, helmet,
                                                                      turban, hood); front > 0 leaves the face open
                                                                      below that height; "dome": 0.4 rounds it off
                                                                      there and drops straight down to y; "hug": true
                                                                      follows the head's outline (a helmet)
    {"type": "cone", "base": [x, y, z], "radius": 0.25, "tip": [x, y, z]}   a horn, a pointed hat, a spike
    {"type": "tube", "path": [[x, y, z], ...], "radius": [r0, r1, ...]}     a ponytail, a braid, a plume
    {"type": "fin", "corners": [[x, y, z] x 4]}                       a flat double-sided piece (feather, crest)
    {"type": "brim", "y": 0.35, "grow": 1.5, "inner": 1.05}           a flat ring (a hat's brim)
    {"type": "mesh", "pts": [[x, y, z], ...], "quads": [[a, b, c, d], ...], "double": true | [..]}   polygons as
                      they are, the points in the frame of the head's own points (not box fractions): a piece
                      taken from another model and fitted to this head beforehand (Stella's hair cage on Sylvia's)
Rings (band, brim, cap) take the head's width at their height unless "size": [x, z] or "fit": y says otherwise.
"""
import math, struct

FLAT = 0x4C4          # attribute mode of the disc's flat polygons
TEXTURED = 0x4AC      # and of its textured ones


def colour(c):
    c = c.lstrip('#'); r, g, b = (int(c[i:i + 2], 16) for i in (0, 2, 4))
    return 0x8000 | (b >> 3) << 10 | (g >> 3) << 5 | r >> 3


def head_box(pts):
    xs, ys, zs = zip(*pts)
    return dict(cx=(min(xs) + max(xs)) / 2, cz=(min(zs) + max(zs)) / 2, top=min(ys), bottom=max(ys),
                hx=(max(xs) - min(xs)) / 2, hz=(max(zs) - min(zs)) / 2, h=max(ys) - min(ys))


def at(box, x, y, z):
    """a point from box fractions"""
    return (box['cx'] + x * box['hx'], box['top'] + y * box['h'], box['cz'] + z * box['hz'])


class Mesh:
    def __init__(self):
        self.pts, self.faces = [], []          # faces: (indices x 4, colour, double-sided, outward hint, texture, sort)

    def point(self, p):
        self.pts.append(p); return len(self.pts) - 1

    def quad(self, idx, col, double=False, out=None, tex=None, sort=None):
        """tex: a texture number (a textured polygon, its corners A B C D the texture's top left clockwise); sort:
        SGL's sort byte (0xC3 the centre's depth, 0xC1 the nearest corner's: drawn over its neighbours)"""
        self.faces.append((list(idx), col, double, out, tex, sort))


def ring_radii(box, pts, y, grow, g=None):
    """the head's half-widths (x, z) at height y (model units), from its points near that height, grown; the item's
    "size": [x, z] (half-widths of the box) or "fit": a height (box fraction) to measure at instead, where ears,
    spikes or a narrow chin mislead"""
    g = g or {}
    if 'size' in g: return g['size'][0] * box['hx'] * grow, g['size'][1] * box['hz'] * grow
    if 'fit' in g: y = box['top'] + g['fit'] * box['h']
    near = [p for p in pts if abs(p[1] - y) < box['h'] * 0.12] or pts
    rx = max(abs(p[0] - box['cx']) for p in near); rz = max(abs(p[2] - box['cz']) for p in near)
    return rx * grow, rz * grow


def outline(box, pts, y, n, grow, g=None):
    """n points (x, z) round the head at height y, hugging it: per direction from the middle of the points near that
    height, the farthest of them in that direction (gaps filled from the neighbours, a lone spike cut to its
    neighbours' reach), grown; "size" / "fit" as ring_radii"""
    g = g or {}
    if 'size' in g:
        rx, rz = ring_radii(box, pts, y, grow, g)
        return [(box['cx'] + rx * math.sin(2 * math.pi * k / n), box['cz'] + rz * math.cos(2 * math.pi * k / n))
                for k in range(n)]
    if 'fit' in g: y = box['top'] + g['fit'] * box['h']
    near = [p for p in pts if abs(p[1] - y) < box['h'] * 0.12] or pts
    mx, mz = sum(p[0] for p in near) / len(near), sum(p[2] for p in near) / len(near)
    r = [0.0] * n
    for p in near:
        dx, dz = p[0] - mx, p[2] - mz
        d = math.hypot(dx, dz)
        if not d: continue
        a = math.atan2(dx, dz) % (2 * math.pi)                  # 0 = +z (the back), as the rings run
        k = round(a / (2 * math.pi / n)) % n
        r[k] = max(r[k], d)
    if not any(r): r = [max(box['hx'], box['hz'])] * n
    while not all(r):                                          # gaps: the mean of the filled neighbours
        r = [v or (lambda a, b: (a + b) / 2 if a and b else a or b)(r[k - 1], r[(k + 1) % n]) for k, v in enumerate(r)]
    r = [min(v, max(r[k - 1], r[(k + 1) % n])) for k, v in enumerate(r)]
    return [(mx + v * grow * math.sin(2 * math.pi * k / n), mz + v * grow * math.cos(2 * math.pi * k / n))
            for k, v in enumerate(r)]


def build(gear, pts):
    """the head part's points -> Mesh of every gear item"""
    box = head_box(pts)
    M = Mesh()
    c0 = (box['cx'], box['top'] + box['h'] / 2, box['cz'])
    for g in gear:
        col = colour(g['colour'])
        t = g['type']
        if t in ('band', 'brim'):
            n = g.get('segments', 14)
            y0 = box['top'] + g['y'] * box['h']
            if t == 'band':
                y1 = y0 + g.get('height', 0.12) * box['h']
                grow = g.get('grow', 1.08)
                o0 = outline(box, pts, y0, n, grow, g)
                if 'flare' in g:                               # the lower edge: the upper one widened about its middle
                    mx, mz = sum(x for x, _ in o0) / n, sum(z for _, z in o0) / n
                    o1 = [(mx + (x - mx) * g['flare'], mz + (z - mz) * g['flare']) for x, z in o0]
                else:
                    o1 = outline(box, pts, y1, n, grow, g)
                ids = [[M.point((x, y, z)) for x, z in o] for y, o in ((y0, o0), (y1, o1))]
                for k in range(n):
                    # back: only the segments behind the face (a helmet's neck guard, a hood's fall)
                    if 'back' in g and math.cos(2 * math.pi * (k + 0.5) / n) < (-0.2 if g['back'] is True else g['back']):
                        continue
                    a, b = ids[0][k], ids[0][(k + 1) % n]; c, d = ids[1][(k + 1) % n], ids[1][k]
                    M.quad((a, b, c, d), col, g.get('double', True),
                           out=(sum(x for x, _ in o0) / n, y0, sum(z for _, z in o0) / n))
            else:
                rx, rz = ring_radii(box, pts, y0, 1.0, g)
                outer = [M.point((box['cx'] + rx * g.get('grow', 1.5) * math.sin(2 * math.pi * k / n), y0,
                                  box['cz'] + rz * g.get('grow', 1.5) * math.cos(2 * math.pi * k / n))) for k in range(n)]
                inner = [M.point((box['cx'] + rx * g.get('inner', 1.05) * math.sin(2 * math.pi * k / n), y0,
                                  box['cz'] + rz * g.get('inner', 1.05) * math.cos(2 * math.pi * k / n))) for k in range(n)]
                for k in range(n):
                    M.quad((inner[k], inner[(k + 1) % n], outer[(k + 1) % n], outer[k]), col, True,
                           out=(box['cx'], y0 - 1, box['cz']))
        elif t == 'cap':
            n, nl = g.get('segments', 12), g.get('rings', 4)
            grow, ybot = g.get('grow', 1.1), box['top'] + g['y'] * box['h']
            # the dome reaches its full width at "dome" (a height) and falls straight from there to y, as a head's
            # widest part is near its middle; without "dome" it curves all the way down to y
            ydome = box['top'] + g['dome'] * box['h'] if 'dome' in g and g['dome'] < g['y'] else ybot
            if g.get('hug'):                                   # the head's own outline (at the dome's height)
                ob = outline(box, pts, ydome, n, grow, g)
                mx, mz = sum(x for x, _ in ob) / n, sum(z for _, z in ob) / n
            else:                                              # an ellipse about the box's middle
                rxb, rzb = ring_radii(box, pts, ybot, grow, g)
                mx, mz = box['cx'], box['cz']
                ob = [(mx + rxb * math.sin(2 * math.pi * k / n), mz + rzb * math.cos(2 * math.pi * k / n)) for k in range(n)]
            front_z = mz - (mz - min(z for _, z in ob)) * 0.3 if g.get('hug') else box['cz'] - box['hz'] * 0.3
            top = box['top'] - g.get('lift', 0.04) * box['h']
            apex = M.point((mx + g.get('dx', 0) * box['hx'], top, mz + g.get('dz', 0) * box['hz']))
            rings = []
            for j in range(1, nl + 1):
                f = j / nl                                         # 0 at the top, 1 at the bottom edge
                y = top + (ydome - top) * (1 - math.cos(f * math.pi / 2))
                s = math.sin(f * math.pi / 2)
                rings.append([M.point((mx + s * (x - mx), y, mz + s * (z - mz))) for x, z in ob])
            if ydome < ybot:
                nl += 1
                rings.append([M.point((x, ybot, z)) for x, z in ob])
            centre = (mx, ybot, mz)
            front = g.get('front', 0.0)
            for k in range(n):
                M.quad((apex, rings[0][k], rings[0][(k + 1) % n], apex), col, g.get('double', True), out=centre)
            for j in range(len(rings) - 1):
                for k in range(n):
                    a, b, c, d = rings[j][k], rings[j][(k + 1) % n], rings[j + 1][(k + 1) % n], rings[j + 1][k]
                    zmid = (M.pts[a][2] + M.pts[b][2]) / 2
                    if front and zmid < front_z and (j + 1) / nl > 1 - front: continue   # the face
                    M.quad((a, b, c, d), col, g.get('double', True), out=centre)
        elif t == 'cone':
            n = g.get('segments', 8)
            b0, tip = at(box, *g['base']), at(box, *g['tip'])
            r = g.get('radius', 0.25) * box['hx']
            ax = [tip[i] - b0[i] for i in range(3)]; L = math.sqrt(sum(v * v for v in ax)) or 1
            ax = [v / L for v in ax]
            u = [ax[1], -ax[0], 0] if abs(ax[2]) < 0.9 else [0, ax[2], -ax[1]]
            ul = math.sqrt(sum(v * v for v in u)) or 1; u = [v / ul for v in u]
            v = [ax[1] * u[2] - ax[2] * u[1], ax[2] * u[0] - ax[0] * u[2], ax[0] * u[1] - ax[1] * u[0]]
            ring = [M.point(tuple(b0[i] + r * (math.cos(2 * math.pi * k / n) * u[i] + math.sin(2 * math.pi * k / n) * v[i])
                                  for i in range(3))) for k in range(n)]
            ti = M.point(tip)
            mid = tuple((b0[i] + tip[i]) / 2 for i in range(3))
            for k in range(n):
                M.quad((ring[k], ring[(k + 1) % n], ti, ring[k]), col, False, out=mid)
            M.quad((ring[0], ring[n // 2], ring[n // 2 + 1] if n > 3 else ring[1], ring[0]), col, True, out=b0)
        elif t == 'tube':
            n = g.get('segments', 8)
            path = [at(box, *p) for p in g['path']]
            rad = g['radius']; rad = rad if isinstance(rad, list) else [rad] * len(path)
            rings = []
            for j, p in enumerate(path):
                q = path[min(j + 1, len(path) - 1)]; o = path[max(j - 1, 0)]
                ax = [q[i] - o[i] for i in range(3)]; L = math.sqrt(sum(x * x for x in ax)) or 1; ax = [x / L for x in ax]
                u = [1.0, 0.0, 0.0] if abs(ax[0]) < 0.9 else [0.0, 1.0, 0.0]
                d = sum(u[i] * ax[i] for i in range(3)); u = [u[i] - d * ax[i] for i in range(3)]
                ul = math.sqrt(sum(x * x for x in u)); u = [x / ul for x in u]
                v = [ax[1] * u[2] - ax[2] * u[1], ax[2] * u[0] - ax[0] * u[2], ax[0] * u[1] - ax[1] * u[0]]
                r = rad[j] * box['hx']
                rings.append([M.point(tuple(p[i] + r * (math.cos(2 * math.pi * k / n) * u[i] + math.sin(2 * math.pi * k / n) * v[i])
                                            for i in range(3))) for k in range(n)])
            for j in range(len(rings) - 1):
                for k in range(n):
                    a, b, c, dd = rings[j][k], rings[j][(k + 1) % n], rings[j + 1][(k + 1) % n], rings[j + 1][k]
                    M.quad((a, b, c, dd), col, False, out=tuple((path[j][i] + path[j + 1][i]) / 2 for i in range(3)))
            end = M.point(path[-1])
            for k in range(n):
                M.quad((rings[-1][k], rings[-1][(k + 1) % n], end, rings[-1][k]), col, False, out=path[-2] if len(path) > 1 else c0)
        elif t == 'fin':
            ids = [M.point(at(box, *p)) for p in g['corners']]
            M.quad(ids, col, True, out=None)
        elif t == 'mesh':
            ids = [M.point(tuple(p)) for p in g['pts']]
            dbl = g.get('double', True)
            for k, q in enumerate(g['quads']):
                M.quad([ids[i] for i in q], col, dbl[k] if isinstance(dbl, list) else dbl, out=None)
        else:
            raise ValueError(f'gear type {t!r} unknown')
    return M


def encode(M, base_index):
    """(point bytes, normal bytes, polygon bytes, attribute bytes) of the Mesh, its indices after base_index points"""
    P = M.pts
    norm = lambda u: (lambda L: [x / L for x in u] if L else [0.0, -1.0, 0.0])(math.sqrt(sum(x * x for x in u)))
    vnorm = [[0.0, 0.0, 0.0] for _ in P]
    polys, attrs = [], []
    def newell(q):                              # the normal of the whole polygon, not its first three corners
        q = [P[i] for i in dict.fromkeys(q)]   # (a quad's first three can lie in a line: a point on an edge)
        n = [0.0, 0.0, 0.0]
        for a, b in zip(q, q[1:] + q[:1]):
            n[0] += (a[1] - b[1]) * (a[2] + b[2]); n[1] += (a[2] - b[2]) * (a[0] + b[0]); n[2] += (a[0] - b[0]) * (a[1] + b[1])
        return n
    for idx, col, double, out, tex, sort in M.faces:
        n = newell(idx)
        if out is not None:
            cen = [sum(P[i][k] for i in idx) / 4 for k in range(3)]
            if sum(n[k] * (cen[k] - out[k]) for k in range(3)) < 0:            # turn it outward
                idx = [idx[0], idx[3], idx[2], idx[1]] if idx[3] != idx[0] else [idx[0], idx[2], idx[1], idx[0]]
                n = newell(idx)
        n = norm(n)
        for i in set(idx):
            for k in range(3): vnorm[i][k] += n[k]
        polys.append(struct.pack('>3i4H', *(round(x * 65536) for x in n), *(base_index + i for i in idx)))
        if tex is None:
            attrs.append(struct.pack('>BBHHHHH', 1 if double else 0, sort or (0xC1 if double else 0xC3), 0, FLAT, col, 0, 4))
        else:                                  # as the disc's textured face polygons: 15-bit colour, gouraud
            attrs.append(struct.pack('>BBHHHHH', 1 if double else 0, sort or 0xC7, tex, TEXTURED, 0, 0, 2))
    pts = b''.join(struct.pack('>3i', *(round(x * 65536) for x in p)) for p in P)
    nrm = b''.join(struct.pack('>3h', *(round(x * 4096) for x in norm(v))) for v in vnorm)
    return pts, nrm, b''.join(polys), b''.join(attrs)


def add_gear(model, gear, part=None):
    """the sub-model with the gear added to its head part (makepack.head_part unless given)"""
    import x8view, makepack
    cs = x8view.chunks(model)
    m = model[cs[2]['off']:cs[2]['off'] + cs[2]['size']]
    M0 = x8view.Model(model)
    hp = makepack.head_part(M0, part)
    if not 0 <= hp < len(M0.parts): raise ValueError(f'no part {hp} ({len(M0.parts)} parts)')
    recs, _ = makepack.part_records(m)
    _, (pt, npt, pl, npl, at_, vn) = recs[hp]
    mesh = build(gear, M0.parts[hp][0])
    bp, bn, bl, ba = encode(mesh, npt)
    old = (m[pt:pt + 12 * npt], m[vn:vn + 6 * npt] if vn else b'', m[pl:pl + 20 * npl], m[at_:at_ + 12 * npl])
    new = makepack.rebuild_mesh(m, {hp: (npt + len(mesh.pts), npl + len(mesh.faces),
                                         (old[0] + bp, old[1] + bn, old[2] + bl, old[3] + ba))})
    if len(new) > x8view.MESH_MAX:
        raise ValueError(f'mesh {len(new):#x} bytes with the gear, over {x8view.MESH_MAX:#x} (0x80B8 crashed)')
    out = bytearray(model[:0x800])
    for i, c in enumerate(cs):
        body = bytes(new) if i == 2 else model[c['off']:c['off'] + c['size']]
        off, room = len(out), (len(body) + 0x7FF) & ~0x7FF
        struct.pack_into('>III', out, 16 * i, off, len(body), room)
        out += body + bytes(room - len(body)); end = off + len(body)
    out = bytes(out[:end])
    x8view.Model(out)
    return out
