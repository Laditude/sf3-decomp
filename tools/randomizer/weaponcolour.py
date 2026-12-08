"""Item colours for weapon models (the owner, 1 Dec 2026): each weapon's model coloured as its item's icon shows it,
its metal, handle and trim, with the details that stand out (a coloured fuller, a jewel in the guard, a crystal
blade's facets, a wand's gem), kept within the polygon limits. Colours only for now; shapes later. Every weapon type
with a weapon part (docs/WEAPON_MODELS.md "Item colours": what each key colours per type).

The engine draws one model per character, tier and weapon slot (X014's x014_model_of_unit, 0x06098AC8:
unit*16 + tier*4 + slot): every sword a character holds is that one model. Until X014 has a per-item hook, this
builds the variants for review; it is also the data that hook would read.

    python tools/randomizer/weaponcolour.py IMAGE OUT_DIR --survey SURVEY [--types Sword ...] [--icons DIR]
        # a review sheet per weapon type: each model's roles (false colour), then each item on the commonest model
        # (--every: on every model, a row each; --primary Type:sig: the model shown first)

data/weapon_models/item_colours.json, one spec per item id (colours '#rrggbb'; all but blade/guard/grip optional):
  blade    the blade's faces                      blade2   its +y half (two-tone facets: a crystal blade)
  tip      the four faces at its point            fuller   a strip down the blade's middle, both sides (+2 polygons:
  guard    the cross-guard                                 on a four-faced blade; a flat middle face is recoloured)
                                                           fuller_width: a four-faced blade's strip, 0.4 of the width
  jewel    the guard's centre (+4 polygons)       grip     the handle
  pommel   the pommel (the guard's colour if not given)
  inner    the item's jewel: a model's inner part (a rod's panel, a jewel drawn on
           a glove's texture: role inner[:plate role], its plate the blade's or that role's colour), else a stud
           where weapon_roles.json "stud" places one (+4 polygons: the back of a glove's fist)
Item details (the item's own model or textures): paint (a part's icon picture on its textures), project (the icon as
the whole weapon's side view: an axe's head, fixings and haft), runes (rune-like glyphs along a part's textures),
mirror (the head's blade on both sides), shape (head and handle proportions), gem (+8 polygons).
Body weapons (no weapon part: Turk's anchor, his sleeve and claw) take the colours by weapon_roles.json "body".
Roles are found by geometry, not by polygon order (the weapon lies in its mount's frame: grip at the origin, blade
along -z). The disc's sword (31 flat polygons, 18 of S3's 20 sword sub-models) takes every key: its blade has a flat
middle face each side (the fuller, 0 polygons); its bar guard's sides split for the jewel (+4). Produn's (a textured
blade: its textures take the blade colour by brightness) takes the colours. docs/WEAPON_MODELS.md "Item colours"."""
import os, sys, json, math, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x8view                                                       # noqa: E402
REPO = os.path.dirname(os.path.dirname(HERE))
SPECS = os.path.join(REPO, 'data', 'weapon_models', 'item_colours.json')
FX = 65536.0


def word(hexs):
    """'#rrggbb' -> the 15-bit colour word (0x8000 set: RGB)"""
    h = hexs.lstrip('#'); r, g, b = (int(h[i:i + 2], 16) for i in (0, 2, 4))
    return 0x8000 | (round(b * 31 / 255) << 10) | (round(g * 31 / 255) << 5) | round(r * 31 / 255)


ROLES = os.path.join(REPO, 'data', 'weapon_models', 'weapon_roles.json')
_OV = {}


def specs():
    with open(SPECS, encoding='utf-8') as f: return json.load(f)['items']


def overrides():
    """data/weapon_models/weapon_roles.json: {"type": {weapon type: {material: role}}, "model": {sig: {polygon:
    role}}}: where the geometry's guess is wrong (a fist weapon's skin kept, a bow's string)"""
    if not _OV:
        _OV['v'] = json.load(open(ROLES, encoding='utf-8')) if os.path.exists(ROLES) else {}
    return _OV['v']


class Weapon:
    """a sub-model's weapon part, editable: points, vertex normals, polygons (vertices, normal, attribute bytes);
    part: a body part instead (a weapon built into the body: Turk's anchor, his sleeve and claw)"""
    def __init__(self, d, part=None):
        self.d = d
        cs = x8view.chunks(d)
        self.m = m = d[cs[2]['off']:cs[2]['off'] + cs[2]['size']]
        recs, wr = _records(m)
        if part is not None: wr = recs[part]
        if wr is None: raise ValueError('no weapon part')
        self.index = len(recs) if part is None else part
        pt, npt, pl, npl, at, vn = struct.unpack_from('>6I', m, wr)
        self.pts = [[v / FX for v in struct.unpack_from('>3i', m, pt + 12 * k)] for k in range(npt)]
        self.vns = [list(struct.unpack_from('>3h', m, vn + 6 * k)) if vn else None for k in range(npt)]
        self.has_vn = bool(vn)
        self.polys = []
        for k in range(npl):
            n = [v / FX for v in struct.unpack_from('>3i', m, pl + 20 * k)]
            vs = list(struct.unpack_from('>4H', m, pl + 20 * k + 12))
            self.polys.append(dict(n=n, vs=vs, attr=bytearray(m[at + 12 * k:at + 12 * k + 12])))

    @staticmethod
    def colno(p): return struct.unpack_from('>H', p['attr'], 6)[0]

    @staticmethod
    def texno(p): return struct.unpack_from('>H', p['attr'], 2)[0]

    @staticmethod
    def textured(p): return struct.unpack_from('>H', p['attr'], 10)[0] & 0xF == 2

    def key(self, p):
        """a polygon's material: 't:<texture>' or 'c:<colour word>'"""
        return f't:{self.texno(p)}' if self.textured(p) else f'c:{self.colno(p):#06x}'

    def corners(self, p): return [self.pts[v] for v in p['vs']]

    def sig(self):
        """the weapon's shape and materials (one id for the same weapon on several characters)"""
        import hashlib
        return hashlib.md5(repr([(tuple(round(v, 1) for c in self.corners(p) for v in c), self.textured(p))
                                 for p in self.polys]).encode()).hexdigest()[:8]

    def metal_keys(self):
        """the materials that look like metal as the disc colours them (grey to white, a little blue: saturation
        under 0.3, value over 0.3; a texture by its texels' mean)"""
        import colorsys
        m = x8view.Model(self.d)
        out = set()
        for p in self.polys:
            k = self.key(p)
            if self.textured(p):
                t = self.texno(p)
                if t >= len(m.textures): continue
                px = [x8view.rgb(v) for v in m.textures[t][2] if v & 0x8000]
                if not px: continue
                rgb = tuple(sum(c[j] for c in px) / len(px) / 255 for j in range(3))
            else:
                rgb = tuple(c / 255 for c in x8view.rgb(self.colno(p)))
            _h, sat, val = colorsys.rgb_to_hsv(*rgb)
            if sat < 0.3 and val > 0.3: out.add(k)
        return out

    def roles(self, wtype=None):
        """[role of each polygon]: blade (the striking part: blade, head), tip (touching the far end), middle (a
        blade's flat middle face), grip (handle, shaft, haft), guard (fittings between grip and head), jewel, pommel
        (past the grip's end), keep (left as it is: data/weapon_models/weapon_roles.json only).
        The weapon lies in its mount's frame, the grip at or near the origin, the striking end toward -z (or +z,
        held the other way round: the side with more polygons past the grip; Gracia's staff's long shaft is behind
        her hand, its head in front). The grip: the thinnest polygons across the
        origin (thin: under a twentieth of the length), or of a thin material on both sides of it within 1 (a shaft
        with a gap at the hand: Masqurin's rod); with none, the nearest thin ones not of a metal-looking
        material (a blade can start at the hand: Edmund's rapier, Jubei's katana); joined by the thin ones of their
        materials along the axis (a shaft). The blade: the materials reaching
        the far end (within a fifth of the length past the grip) or looking like metal on the striking side of
        the grip's middle (an axe head round the haft's end); the pommel:
        past the grip's other end; the rest guard. Overrides by weapon type and material, or by model and polygon."""
        P = self.polys; n = len(P)
        cs = [self.corners(p) for p in P]
        zs = [[c[2] for c in q] for q in cs]
        rad = [max(math.hypot(c[0], c[1]) for c in q) for q in cs]
        metal = self.metal_keys()
        dist = [0.0 if min(z) < 0 < max(z) else min(abs(min(z)), abs(max(z))) for z in zs]
        thin = 0.05 * (max(max(z) for z in zs) - min(min(z) for z in zs))
        cand = [i for i in range(n) if min(zs[i]) < -0.05 and max(zs[i]) > 0.05 and rad[i] <= thin]
        if not cand:                                    # a thin material passing through the hand (a gap there)
            near = lambda i, sgn: rad[i] <= thin and dist[i] <= 1.0 and (max(zs[i]) <= 0.05 if sgn < 0 else min(zs[i]) >= -0.05)
            both = {self.key(P[i]) for i in range(n) if near(i, -1)} & {self.key(P[i]) for i in range(n) if near(i, 1)}
            cand = [i for i in range(n) if self.key(P[i]) in both and rad[i] <= thin and dist[i] <= 1.0]
        if not cand:                                    # nothing thin across the hand: the nearest thin non-metal
            pool = ([i for i in range(n) if rad[i] <= thin and self.key(P[i]) not in metal]
                    or [i for i in range(n) if rad[i] <= thin] or list(range(n)))
            d0 = min(dist[i] for i in pool)
            cand = [i for i in pool if dist[i] <= d0 + 1.5]
        lim = 1.6 * min(rad[i] for i in cand) + 0.08
        grip = {i for i in cand if rad[i] <= lim}
        keys = {self.key(P[i]) for i in grip}
        lo, hi = min(min(zs[i]) for i in grip), max(max(zs[i]) for i in grip)
        grew = True
        while grew:
            grew = False
            for i in range(n):
                if i in grip or self.key(P[i]) not in keys or rad[i] > lim: continue
                if min(zs[i]) <= hi + 0.05 and max(zs[i]) >= lo - 0.05:
                    grip.add(i); lo, hi = min(lo, min(zs[i])), max(hi, max(zs[i])); grew = True
        rest = [i for i in range(n) if i not in grip]
        czs = [sum(zs[i]) / len(zs[i]) for i in rest]
        self.flip = sum(1 for z in czs if z > hi) > sum(1 for z in czs if z < lo)
        if self.flip:
            zs = [[-z for z in q] for q in zs]; lo, hi = -hi, -lo          # held the other way round
        zmin = min(min(z) for z in zs)
        span = max(0.0, lo - zmin)
        cz = [sum(z) / len(z) for z in zs]
        groups = {}
        for i in rest: groups.setdefault(self.key(P[i]), []).append(i)
        far = {k for k, g in groups.items()
               if min(min(zs[i]) for i in g) <= zmin + 0.2 * span
               or k in metal and sum(cz[i] for i in g) / len(g) < (lo + hi) / 2}
        out = []
        for i, p in enumerate(P):
            nn = p['n']; ln = math.sqrt(sum(v * v for v in nn)) or 1.0
            if i in grip: out.append('grip')
            elif cz[i] > hi - 0.25 * (hi - lo) and min(zs[i]) > lo: out.append('pommel')
            elif self.key(p) in far:
                if min(zs[i]) < zmin + 0.05: out.append('tip')
                elif not self.textured(p) and abs(nn[1]) < 0.05 * ln and abs(nn[0]) > 0.9 * ln: out.append('middle')
                else: out.append('blade')
            else:
                u = [self.pts[v] for v in dict.fromkeys(p['vs'])]
                cx, cy = sum(c[0] for c in u) / len(u), sum(c[1] for c in u) / len(u)
                jewel = (len(u) == 3 and abs(nn[1]) < 0.1 * ln and abs(nn[0]) > 0.3 * ln and abs(cy) < 0.3
                         and abs(cx) < 1.5)                   # a pyramid guard's centre faces (the rapier's)
                out.append('jewel' if jewel else 'guard')
        ov = overrides()
        by_key, by_poly = ov.get('type', {}).get(wtype or '', {}), ov.get('model', {}).get(self.sig(), {})
        for i, p in enumerate(P):
            out[i] = by_poly.get(str(i), by_poly.get(self.key(p), by_key.get(self.key(p), out[i])))
        return out

    def section(self, ids, z, axis=1):
        """(low, high) of the polygons' outline along x (0) or y (1) at depth z (their edges crossing it), or None"""
        vals = []
        for i in ids:
            cs = self.corners(self.polys[i])
            for a, b in zip(cs, cs[1:] + cs[:1]):
                if a[2] != b[2] and (a[2] - z) * (b[2] - z) <= 0:
                    t = (z - a[2]) / (b[2] - a[2]); vals.append(a[axis] + t * (b[axis] - a[axis]))
        return (min(vals), max(vals)) if vals else None

    def renormal(self, ids):
        """face normals of the polygons again (their points moved), their points' vertex normals the faces' mean"""
        acc = {}
        for i in ids:
            p = self.polys[i]; q = self.corners(p)
            if len({tuple(c) for c in q}) < 3: continue
            n = _normal(q, p['n']); p['n'] = list(n)
            for v in p['vs']: acc.setdefault(v, []).append(n)
        for v, ns in acc.items():
            m = [sum(n[k] for n in ns) for k in range(3)]; ln = math.sqrt(sum(x * x for x in m)) or 1.0
            self.vns[v] = [round(4096 * x / ln) for x in m]

    def stretch(self, roles, head=1.0, handle=1.0):
        """an item's own proportions: the head past its base (the 'tip' polygons', else the blade's) scaled out from
        there by head, the handle behind the hand (points past the origin) toward it by handle (a lance's longer
        head and shorter handle)"""
        sgn = -1.0 if getattr(self, 'flip', False) else 1.0
        ids = [i for i, r in enumerate(roles) if r == 'tip'] or [i for i, r in enumerate(roles) if r == 'blade']
        base = max(c[2] * sgn for i in ids for c in self.corners(self.polys[i]))
        moved = set()
        for k, c in enumerate(self.pts):
            z = c[2] * sgn
            if z < base - 1e-6: c[2] = (base + (z - base) * head) * sgn; moved.add(k)
            elif z > 1e-6: c[2] = z * handle * sgn; moved.add(k)
        self.renormal([i for i, p in enumerate(self.polys) if moved & set(p['vs'])])

    def gem(self, roles, colour, t=0.05, size=1.5, on=None):
        """a gem (an octahedron, +8 polygons) round the head near its base (t: along the head from its base to its
        point; size: of the head's radius there); on: the role it sits on (default the tip, else the blade: a
        rapier's at the blade's base, by the guard)"""
        sgn = -1.0 if getattr(self, 'flip', False) else 1.0
        ids = ([i for i, r in enumerate(roles) if r == on] if on else []) or               [i for i, r in enumerate(roles) if r == 'tip'] or [i for i, r in enumerate(roles) if r == 'blade']
        zz = [c[2] * sgn for i in ids for c in self.corners(self.polys[i])]
        zc = (max(zz) + t * (min(zz) - max(zz))) * sgn
        sx, sy = self.section(ids, zc, 0), self.section(ids, zc, 1)
        r = max(abs(v) for v in (sx or (0.3, 0.3)) + (sy or (0.3, 0.3))) * size
        ring = [(r, 0.0, zc), (0.0, r, zc), (-r, 0.0, zc), (0.0, -r, zc)]
        attr = bytearray(struct.pack('>BBHHHHH', 0, 0xC3, 0, 0x04C4, word(colour), 0, 4))
        for apex in ((0.0, 0.0, zc - 0.7 * r), (0.0, 0.0, zc + 0.7 * r)):
            for a, b in zip(ring, ring[1:] + ring[:1]):
                q = [apex, a, b]
                mid = [sum(c[k] for c in q) / 3 for k in range(3)]
                n = _normal(q, (mid[0], mid[1], mid[2] - zc))
                vs = [self.add_point(c, n) for c in q]
                self.polys.append(dict(n=list(n), vs=vs + vs[-1:], attr=bytearray(attr)))
                roles.append('gem')

    def gaps(self, roles, colour, t=0.5, size=0.4, count=4):
        """a jewel set between a mace's flanges (8 flanges, at 0, 45, ... degrees round the axis z): flat diamonds
        facing out in alternate gaps (22.5 degrees on, then every 90: from any side one faces the viewer), +4 polygons;
        at t across the head (0 its base, 1 its far end), `size` of the flanges' reach out from the axis (outside the
        core), as wide as the gap allows there and 1.6 times as tall -> the diamonds made. A radial vane in the gap
        (2 Dec's first try) is edge-on or behind a flange from every side"""
        sgn = -1.0 if getattr(self, 'flip', False) else 1.0
        ids = [i for i, r in enumerate(roles) if r == 'blade']
        fl = [i for i in ids if self.polys[i]['attr'][0] & 1] or ids     # the flanges (two-sided): their span
        cs = [c for i in fl for c in self.corners(self.polys[i])]
        zz = [c[2] * sgn for c in cs]
        zc = (max(zz) + t * (min(zz) - max(zz))) * sgn
        r = size * max(math.hypot(c[0], c[1]) for c in cs)
        w = 0.75 * r * math.sin(math.pi / 8); h = 1.6 * w
        attr = bytearray(struct.pack('>BBHHHHH', 0, 0xC3, 0, 0x04C4, word(colour), 0, 4))
        for k in range(count):
            a = math.pi / 8 + k * 2 * math.pi / count
            u, v = (math.cos(a), math.sin(a), 0.0), (-math.sin(a), math.cos(a), 0.0)
            o = [r * u[0], r * u[1], zc]
            q = [(o[0], o[1], zc - h), (o[0] + w * v[0], o[1] + w * v[1], zc), (o[0], o[1], zc + h),
                 (o[0] - w * v[0], o[1] - w * v[1], zc)]
            vs = [self.add_point(c, u) for c in q]
            self.polys.append(dict(n=list(u), vs=vs, attr=bytearray(attr)))
            roles.append('gem')
        return count

    def bands(self, roles, bands):
        """sections of the shaft below the head in their own colours (an arrow's or a quarrel's: the owner, 2 Dec):
        bands [{to, colour}], each from the last's end (the head's end first) to `to`, a fraction of the shaft's length;
        every shaft (grip) face is cut across at each band's end, +1 polygon a face a band (the flat arrows 1, the
        three-finned ones 3) -> polygons added"""
        key = lambda c: tuple(round(v, 4) for v in c)
        ext = [max(p[k] for p in self.pts) - min(p[k] for p in self.pts) for k in range(3)]
        ax = max(range(3), key=lambda k: ext[k])                        # the long axis
        head = [c[ax] for i, r in enumerate(roles) if r in ('blade', 'tip') for c in self.corners(self.polys[i])]
        hc = sum(head) / len(head)
        cut = {}
        def at(a, b, f):                                                 # the point f along the edge a -> b
            k = (key(self.pts[a]), key(self.pts[b]), round(f, 4))
            if k not in cut:
                pa, pb = self.pts[a], self.pts[b]
                n = [round(x + f * (y - x)) for x, y in zip(self.vns[a], self.vns[b])] if self.has_vn else [0, 0, 4096]
                cut[k] = len(self.pts); self.pts.append([pa[j] + f * (pb[j] - pa[j]) for j in range(3)]); self.vns.append(n)
            return cut[k]
        made = 0
        for i in [i for i, r in enumerate(roles) if r == 'grip']:
            p = self.polys[i]; vs = p['vs']
            if len(set(vs)) != 4: continue
            d = [abs(self.pts[v][ax] - hc) for v in vs]
            near = sorted(range(4), key=lambda j: d[j])[:2]
            s = next((j for j in range(4) if j in near and (j + 1) % 4 in near), None)
            if s is None: continue
            q = [vs[(s + j) % 4] for j in range(4)]                     # q0, q1 the head's end; q2, q3 the tail's
            prev = (q[0], q[1]); a0 = p['attr']
            for b in bands:
                nxt = (at(q[0], q[3], b['to']), at(q[1], q[2], b['to']))
                attr = bytearray(a0); struct.pack_into('>H', attr, 6, word(b['colour']))
                self.polys.append(dict(n=list(p['n']), vs=[prev[0], prev[1], nxt[1], nxt[0]], attr=attr))
                roles.append('band'); made += 1; prev = nxt
            p['vs'] = [prev[0], prev[1], q[2], q[3]]
        return made

    def cap(self, roles, colour, f=0.4):
        """a pyramid guard's point turned into a jewel, flush with its faces: each face meeting at the point (where the
        blade leaves the guard) cut across f of the way from the point to its base, the part above a jewel face (role
        gem, its colour), the part below the guard (+1 polygon a face: the Final Rapier, 6) -> faces cut"""
        key = lambda c: tuple(round(v, 3) for v in c)
        ids = [i for i, r in enumerate(roles) if r in ('guard', 'jewel')]
        use = {}
        for i in ids:
            for c in dict.fromkeys(key(self.pts[v]) for v in self.polys[i]['vs']): use.setdefault(c, []).append(i)
        near = [c for c, fs in use.items() if len(fs) >= 3 and math.hypot(c[0], c[1]) < 0.05]
        if not near: return 0
        sgn = -1.0 if getattr(self, 'flip', False) else 1.0
        apex = min(near, key=lambda c: c[2] * sgn)                     # the point toward the blade
        cut = {}
        def at(v, va):                                                 # the cut point on the edge apex -> v
            if v not in cut:
                p, a = self.pts[v], self.pts[va]
                n = [round((x + y) / 2) for x, y in zip(self.vns[v], self.vns[va])] if self.has_vn else [0, 0, 4096]
                cut[v] = len(self.pts); self.pts.append([a[k] + f * (p[k] - a[k]) for k in range(3)]); self.vns.append(n)
            return cut[v]
        made = 0
        for i in use[apex]:
            p = self.polys[i]; vs = p['vs']
            k = next(j for j, v in enumerate(vs) if key(self.pts[v]) == apex)
            ring = [vs[(k + j) % 4] for j in range(4)]                 # apex first, the winding kept
            others = [v for v in dict.fromkeys(ring[1:]) if key(self.pts[v]) != apex]
            if len(others) != 2: continue
            va = ring[0]; A, B = others
            a1, b1 = at(A, va), at(B, va)
            p['vs'] = [A, B, b1, a1] if ring.index(A) < ring.index(B) else [B, A, a1, b1]
            if roles[i] == 'jewel': roles[i] = 'guard'
            attr = bytearray(struct.pack('>BBHHHHH', 0, 0xC3, 0, 0x04C4, word(colour), 0, 4))
            top = [va, a1, b1, va] if ring.index(A) < ring.index(B) else [va, b1, a1, va]
            self.polys.append(dict(n=list(p['n']), vs=top, attr=attr)); roles.append('gem'); made += 1
        return made

    def stud(self, roles, colour, at, n, size=0.5):
        """a jewel set on a face (a four-sided pyramid, +4 polygons: its base sunk a little below the surface at
        `at`, its point out along the normal `n` by 0.7 of `size`, the base's half width)"""
        n = [v / (math.sqrt(sum(x * x for x in n)) or 1.0) for v in n]
        a = [1.0, 0.0, 0.0] if abs(n[0]) < 0.9 else [0.0, 1.0, 0.0]
        u = [n[1] * a[2] - n[2] * a[1], n[2] * a[0] - n[0] * a[2], n[0] * a[1] - n[1] * a[0]]
        ln = math.sqrt(sum(x * x for x in u)); u = [x / ln for x in u]
        v = [n[1] * u[2] - n[2] * u[1], n[2] * u[0] - n[0] * u[2], n[0] * u[1] - n[1] * u[0]]
        base = [at[k] - 0.15 * size * n[k] for k in range(3)]
        ring = [[base[k] + size * (su * u[k] + sv * v[k]) for k in range(3)] for su, sv in ((1, 0), (0, 1), (-1, 0), (0, -1))]
        apex = [at[k] + 0.7 * size * n[k] for k in range(3)]
        attr = bytearray(struct.pack('>BBHHHHH', 0, 0xC3, 0, 0x04C4, word(colour), 0, 4))
        for p, q in zip(ring, ring[1:] + ring[:1]):
            tri = [apex, p, q]
            mid = [sum(c[k] for c in tri) / 3 for k in range(3)]
            nn = _normal(tri, [mid[k] - base[k] for k in range(3)])
            vs = [self.add_point(c, nn) for c in tri]
            self.polys.append(dict(n=list(nn), vs=vs + vs[-1:], attr=bytearray(attr)))
            roles.append('gem')

    def paint(self, words, tex_entry, roles, pt, icon):
        """the icon's picture of a part drawn onto its textures (pt: role, from (the part's grip end in the icon),
        to (its far end), w (half its width in icon pixels; 'fit': each slice's own, from the icon's pixels), flip)"""
        import colorsys
        sgn = -1.0 if getattr(self, 'flip', False) else 1.0
        want = {pt['role']} | ({'tip', 'middle'} if pt['role'] == 'blade' else set())
        ids = [i for i, r in enumerate(roles) if r in want and self.textured(self.polys[i])]
        if not ids: return 0
        zz = [c[2] * sgn for i in ids for c in self.corners(self.polys[i])]
        znear, zfar = max(zz), min(zz)
        (fx0, fy0), (tx0, ty0) = pt['from'], pt['to']
        dx, dy = tx0 - fx0, ty0 - fy0; ln = math.hypot(dx, dy) or 1.0
        ux, uy, px, py = dx / ln, dy / ln, -dy / ln, dx / ln
        bg = lambda rgb: rgb == (0x21, 0x18, 0x5A) or rgb == (0, 0, 0)
        slices = None
        if pt.get('w') == 'fit':                        # the part's own centre and width along it, from its pixels
            slices = []
            for k in range(21):
                tt = k / 20; cx, cy = fx0 + tt * dx, fy0 + tt * dy
                across = [d for d in [x / 4 for x in range(-24, 25)]
                          if 0 <= round(cx + d * px) < 24 and 0 <= round(cy + d * py) < 24
                          and not bg(icon.getpixel((round(cx + d * px), round(cy + d * py))))]
                slices.append(((min(across) + max(across)) / 2, (max(across) - min(across)) / 2) if across else (0.0, 0.0))
        lum = lambda v: (0.3 * (v & 31) + 0.59 * (v >> 5 & 31) + 0.11 * (v >> 10 & 31)) / 31
        done, n = set(), 0
        for i in ids:
            p = self.polys[i]; k = self.texno(p)
            if k in done or k not in tex_entry: continue
            done.add(k)
            tw, th, off = tex_entry[k]
            dirr = struct.unpack_from('>H', p['attr'], 10)[0]
            A, B, C, D = self.corners(p)
            seg = words[off * 4:off * 4 + tw * th]
            vals = [lum(v) for v in seg if v & 0x8000 and v != 0x8000]
            mean = sum(vals) / len(vals) if vals else 1.0
            for tj in range(th):
                for ti in range(tw):
                    v = seg[tj * tw + ti]
                    if not v & 0x8000: continue
                    ci = tw - 1 - ti if dirr & 0x10 else ti; cj = th - 1 - tj if dirr & 0x20 else tj
                    a, b = (ci + 0.5) / tw, (cj + 0.5) / th
                    pos = [(1 - a) * (1 - b) * A[q] + a * (1 - b) * B[q] + a * b * C[q] + (1 - a) * b * D[q] for q in range(3)]
                    t = (znear - pos[2] * sgn) / ((znear - zfar) or 1.0)
                    sec = self.section(ids, pos[2], 1)
                    s = 0.0 if not sec or sec[1] - sec[0] < 1e-6 else (2 * (pos[1] - sec[0]) / (sec[1] - sec[0]) - 1)
                    if pt.get('flip'): s = -s
                    if slices:
                        f = min(19.999, max(0.0, t * 20)); k0 = int(f); fr = f - k0
                        c0 = slices[k0][0] * (1 - fr) + slices[k0 + 1][0] * fr; w0 = slices[k0][1] * (1 - fr) + slices[k0 + 1][1] * fr
                        off_ = c0 + s * w0 * 0.85
                    else:
                        off_ = s * float(pt.get('w', 0.0))
                    x, y = round(fx0 + t * dx + off_ * px), round(fy0 + t * dy + off_ * py)
                    if not (0 <= x < 24 and 0 <= y < 24): continue
                    rgb = icon.getpixel((x, y))
                    if bg(rgb): continue
                    sh = min(1.15, max(0.85, lum(v) / max(mean, 1e-3)))
                    r, g, bb = (min(31, round(c * sh * 31 / 255)) for c in rgb)
                    seg[tj * tw + ti] = 0x8000 | bb << 10 | g << 5 | r; n += 1
            words[off * 4:off * 4 + tw * th] = seg
        return n

    def project(self, words, tex_entry, roles, pj, icon):
        """the icon as a side view of the whole weapon, drawn onto its textures (an axe's head, its fixings and its
        haft each where the icon has them). pj: from (the icon's point for the weapon's butt end, the grip side),
        to (for its far end), roles (only those parts' textures; default all). The icon's head is found from its
        pixels (where it stands out from the haft's line, and on which side) and the model's head from its
        geometry (the blade's polygons wider than the grip), the two fitted along the line piece by piece (butt to
        head, head, head to the far end) and across it by the widest point: icons draw heads larger than the
        model's. A head on both sides of the shaft (a double axe) takes the icon's one head on each side.
        -> (texels drawn, the fit)"""
        sgn = -1.0 if getattr(self, 'flip', False) else 1.0
        want = set(pj.get('roles') or ())
        P = self.polys
        zz = [c[2] * sgn for p in P for c in self.corners(p)]
        znear, zfar = max(zz), min(zz); L = (znear - zfar) or 1.0
        gr = max((abs(c[1]) for i, r in enumerate(roles) if r == 'grip' for c in self.corners(P[i])), default=0.5)
        head = [i for i, r in enumerate(roles) if r in ('blade', 'tip', 'middle', 'fuller')
                and max(abs(c[1]) for c in self.corners(P[i])) > 2 * gr] or \
               [i for i, r in enumerate(roles) if r in ('blade', 'tip')]
        hz = [c[2] * sgn for i in head for c in self.corners(P[i])]
        mt0, mt1 = (znear - max(hz)) / L, (znear - min(hz)) / L
        hy = [c[1] for i in head for c in self.corners(P[i])]
        up, dn = max(0.0, max(hy)), max(0.0, -min(hy))
        double = min(up, dn) > 0.6 * max(up, dn)
        mside, ym = (1.0 if up >= dn else -1.0), (max(up, dn) or 1.0)
        (fx, fy), (ex, ey) = pj['from'], pj['to']
        dx, dy = ex - fx, ey - fy; ln = math.hypot(dx, dy) or 1.0
        px, py = -dy / ln, dx / ln
        bg = lambda rgb: rgb == (0x21, 0x18, 0x5A) or rgb == (0, 0, 0)

        def ext(t, s):                                  # how far the icon's picture reaches from the line, one side
            cx, cy = fx + t * dx, fy + t * dy; last, miss, d = 0.0, 0, 0.0
            while d <= 16:
                x, y = round(cx + s * d * px), round(cy + s * d * py)
                if not (0 <= x < 24 and 0 <= y < 24): break
                if bg(icon.getpixel((x, y))):
                    miss += 1
                    if miss > 2: break
                else: last, miss = d, 0
                d += 0.5
            return last
        ts = [k / 48 for k in range(49)]
        ep, en = [ext(t, 1) for t in ts], [ext(t, -1) for t in ts]
        iside = 1.0 if sum(ep) >= sum(en) else -1.0
        es = ep if iside > 0 else en
        hw = sorted(es)[len(es) // 4]
        hts = [t for t, e in zip(ts, es) if e > hw + 2]
        it0, it1 = pj.get('head') or ((min(hts), max(hts)) if hts else (mt0, mt1))
        k = max([e for t, e in zip(ts, es) if it0 <= t <= it1] or [hw]) / ym * pj.get('scale', 1.0)

        def tmap(t):
            if t <= mt0: return it0 * t / mt0 if mt0 > 1e-6 else it0
            if t >= mt1: return it1 + (1 - it1) * (t - mt1) / (1 - mt1) if mt1 < 1 - 1e-6 else it1
            return it0 + (it1 - it0) * (t - mt0) / ((mt1 - mt0) or 1.0)
        lum = lambda v: (0.3 * (v & 31) + 0.59 * (v >> 5 & 31) + 0.11 * (v >> 10 & 31)) / 31
        done, n = set(), 0
        for i, p in enumerate(P):
            if not self.textured(p) or (want and roles[i] not in want): continue
            kx = self.texno(p)
            if kx in done or kx not in tex_entry: continue
            done.add(kx)
            tw, th, off = tex_entry[kx]
            if min(tw, th) < 3: continue                 # a shading strip (Rock's, Leon's axe heads: one 8 x 1 for
            dirr = struct.unpack_from('>H', p['attr'], 10)[0]   # every face): nowhere to draw, colours only
            A, B, C, D = self.corners(p)
            seg = words[off * 4:off * 4 + tw * th]
            vals = [lum(v) for v in seg if v & 0x8000 and v != 0x8000]
            mean = sum(vals) / len(vals) if vals else 1.0
            for tj in range(th):
                for ti in range(tw):
                    v = seg[tj * tw + ti]
                    if not v & 0x8000: continue
                    ci = tw - 1 - ti if dirr & 0x10 else ti; cj = th - 1 - tj if dirr & 0x20 else tj
                    a, b = (ci + 0.5) / tw, (cj + 0.5) / th
                    pos = [(1 - a) * (1 - b) * A[q] + a * (1 - b) * B[q] + a * b * C[q] + (1 - a) * b * D[q] for q in range(3)]
                    it = tmap((znear - pos[2] * sgn) / L)
                    o = iside * (abs(pos[1]) if double else pos[1] * mside) * k
                    x, y = round(fx + it * dx + o * px), round(fy + it * dy + o * py)
                    if not (0 <= x < 24 and 0 <= y < 24): continue
                    rgb = icon.getpixel((x, y))
                    if bg(rgb): continue
                    sh = min(1.15, max(0.85, lum(v) / max(mean, 1e-3)))
                    r, g, bb = (min(31, round(c * sh * 31 / 255)) for c in rgb)
                    seg[tj * tw + ti] = 0x8000 | bb << 10 | g << 5 | r; n += 1
            words[off * 4:off * 4 + tw * th] = seg
        return n, dict(icon_head=(round(it0, 2), round(it1, 2)), model_head=(round(mt0, 2), round(mt1, 2)),
                       px_per_unit=round(k, 2), double=double)

    def runes(self, words, tex_entry, roles, rn):
        """rune writing drawn on a part's textures (rn: colour; role, default blade; where: 'centre', the textures
        across the blade's middle, or 'faces', every texture at least 7 by 10 texels; step, 5): a row of small
        rune-like glyphs (3 by 5 texels) along each texture's long side, centred across it, the texels' own
        shading kept. Icons draw runes as a few dark pixels, which drawn on from the icon read as blotches"""
        want = {rn.get('role', 'blade')}
        col = word(rn['colour']); cr, cg, cb = col & 31, col >> 5 & 31, col >> 10 & 31
        lum = lambda v: (0.3 * (v & 31) + 0.59 * (v >> 5 & 31) + 0.11 * (v >> 10 & 31)) / 31
        done, n, g = set(), 0, 0
        for i, p in enumerate(self.polys):
            if roles[i] not in want or not self.textured(p): continue
            kx = self.texno(p)
            if kx in done or kx not in tex_entry: continue
            ys = [c[1] for c in self.corners(p)]
            if rn.get('where', 'centre') == 'centre' and not (min(ys) < -0.2 and max(ys) > 0.2): continue
            tw, th, off = tex_entry[kx]
            if min(tw, th) < 7 or max(tw, th) < 10: continue
            done.add(kx)
            seg = words[off * 4:off * 4 + tw * th]
            vals = [lum(v) for v in seg if v & 0x8000 and v != 0x8000]
            mean = sum(vals) / len(vals) if vals else 1.0
            long_u = tw >= th; lg, sh_ = (tw, th) if long_u else (th, tw)
            s0, at = (sh_ - 5) // 2, 2
            while at + 3 <= lg - 2:
                G = RUNES[(g * 7 + kx) % len(RUNES)]; g += 1
                for ry in range(5):
                    for cx in range(3):
                        if G[ry][cx] != 'X': continue
                        a, b = at + cx, s0 + ry
                        idx = b * tw + a if long_u else a * tw + b
                        v = seg[idx]
                        if not v & 0x8000: continue
                        s = min(1.15, max(0.85, lum(v) / max(mean, 1e-3)))
                        seg[idx] = 0x8000 | min(31, round(cb * s)) << 10 | min(31, round(cg * s)) << 5 | min(31, round(cr * s))
                        n += 1
                at += rn.get('step', 5)
            words[off * 4:off * 4 + tw * th] = seg
        return n

    def mirror(self, roles):
        """the head's blade on the other side of the shaft as well (a double-bladed head): the blade's and tip's
        polygons lying wholly on one side of it (y >= 0, reaching past 1; or the other side, whichever has more)
        copied across y = 0, their own points mirrored (+ that many polygons) -> how many"""
        def on(i, s):
            cs = self.corners(self.polys[i])
            return all(c[1] * s >= -1e-3 for c in cs) and max(c[1] * s for c in cs) > 1.0
        cand = [[i for i, r in enumerate(roles) if r in ('blade', 'tip', 'middle') and on(i, s)] for s in (1.0, -1.0)]
        sel = max(cand, key=len)
        pmap = {}
        for i in sel:
            p = self.polys[i]; vs = []
            for v in reversed(p['vs']):
                if v not in pmap:
                    x, y, z = self.pts[v]; vn = self.vns[v]
                    self.pts.append([x, -y, z]); self.vns.append([vn[0], -vn[1], vn[2]] if vn else None)
                    pmap[v] = len(self.pts) - 1
                vs.append(pmap[v])
            nn = p['n']
            self.polys.append(dict(n=[nn[0], -nn[1], nn[2]], vs=vs, attr=bytearray(p['attr'])))
            roles.append(roles[i])
        return len(sel)

    def jewel_band(self, roles, colour, frac=0.22):
        """a band of colour across the middle of a bar guard's flat sides: each of its four side faces (halves of a
        side, meeting at y = 0) split there, the inner part the jewel (+4 polygons, the guard's surface unchanged)"""
        sides = [i for i, r in enumerate(roles) if r == 'guard' and abs(self.polys[i]['n'][0]) > 0.9
                 and abs(self.polys[i]['n'][2]) < 0.1 and len(set(self.polys[i]['vs'])) == 4]
        quads = []
        for i in sides:
            cs = self.corners(self.polys[i])
            peak = sorted([c for c in cs if abs(c[1]) < 0.02], key=lambda c: c[2])
            outer = sorted([c for c in cs if abs(c[1]) >= 0.02], key=lambda c: c[2])
            if len(peak) != 2 or len(outer) != 2: continue
            quads.append((i, peak, outer))
        if len(quads) != 4: return False
        lerp = lambda a, b: tuple(a[k] + frac * (b[k] - a[k]) for k in range(3))
        for i, peak, outer in quads:
            p = self.polys[i]; n = tuple(p['n'])
            mid = [lerp(peak[0], outer[0]), lerp(peak[1], outer[1])]
            self.reshape(p, [mid[0], outer[0], outer[1], mid[1]], n)
            attr = bytearray(p['attr']); struct.pack_into('>H', attr, 6, word(colour))
            self.polys.append(dict(n=list(n), vs=[self.add_point(c, n) for c in (peak[0], mid[0], mid[1], peak[1])],
                                   attr=attr))
            roles.append('jewel')
        return True

    def long_faces(self, roles):
        """the blade's four long faces (a diamond cross-section: ridge at y = 0, edges at x = 0), or None"""
        bl = [i for i, r in enumerate(roles) if r == 'blade' and not self.textured(self.polys[i])]
        if len(bl) != 4: return None
        quads = {}
        for i in bl:
            n = self.polys[i]['n']
            if abs(n[2]) > 0.2 or abs(n[0]) < 0.5: return None
            quads[(n[0] > 0, n[1] > 0)] = i
        return quads if len(quads) == 4 else None

    def add_point(self, xyz, n):
        self.pts.append(list(xyz)); self.vns.append([round(v * 4096) for v in n]); return len(self.pts) - 1

    def reshape(self, p, quad, n):
        """a polygon given new corners: its own points moved if no other polygon uses them, else new points"""
        own = all(sum(v in q['vs'] for q in self.polys) == 1 for v in p['vs']) and len(set(p['vs'])) == 4
        if own:
            for v, c in zip(p['vs'], quad): self.pts[v] = list(c); self.vns[v] = [round(x * 4096) for x in n]
        else:
            p['vs'] = [self.add_point(c, n) for c in quad]
        p['n'] = list(n)

    def fuller(self, roles, colour, width=0.4):
        """the blade's middle as a strip on each side: each side's two long faces become three (edge, strip, edge),
        the strip tapering from width (of the blade's width) at the base to the ridge at the point's start"""
        quads = self.long_faces(roles)
        if quads is None: return False
        for sx in (True, False):
            lo, hi = self.polys[quads[(sx, False)]], self.polys[quads[(sx, True)]]
            cs = self.corners(lo) + self.corners(hi)
            ridge = [c for c in cs if abs(c[1]) < 0.02]
            xr = max(abs(c[0]) for c in ridge); s = 1.0 if sx else -1.0
            zb, zt = max(c[2] for c in ridge), min(c[2] for c in ridge)
            ye = max(abs(c[1]) for c in cs if abs(c[0]) < 0.02 and abs(c[2] - zb) < 0.02)
            w = width * ye
            for p, sy in ((lo, -1.0), (hi, 1.0)):
                e = [c for c in self.corners(p) if abs(c[0]) < 0.02]
                eb = max(e, key=lambda c: c[2]); et = min(e, key=lambda c: c[2])
                quad = [eb, et, (s * xr, 0.0, zt), (s * xr, sy * w, zb)]
                self.reshape(p, quad, _normal(quad, (s, sy * 0.3, 0.0)))
            n = (s, 0.0, 0.0)
            vs = [self.add_point(c, n) for c in ((s * xr, -w, zb), (s * xr, w, zb), (s * xr, 0.0, zt))]
            attr = bytearray(lo['attr']); struct.pack_into('>H', attr, 6, word(colour))
            self.polys.append(dict(n=list(n), vs=vs + vs[-1:], attr=attr))
            roles.append('fuller')
        return True

    def bytes(self):
        bp = b''.join(struct.pack('>3i', *(round(v * FX) for v in c)) for c in self.pts)
        bn = b''.join(struct.pack('>3h', *v) for v in self.vns) if self.has_vn else b''
        bl = b''.join(struct.pack('>3i', *(round(v * FX) for v in p['n'])) + struct.pack('>4H', *p['vs']) for p in self.polys)
        ba = b''.join(bytes(p['attr']) for p in self.polys)
        return len(self.pts), len(self.polys), (bp, bn, bl, ba)


# rune-like glyphs for "runes" (3 wide, 5 tall: stems and branches, after the older futhark's shapes)
RUNES = [['X.X', 'XX.', 'X.X', 'X..', 'X..'], ['XX.', 'X.X', 'X.X', 'X.X', 'X.X'], ['X..', 'XX.', 'X.X', 'XX.', 'X..'],
         ['XX.', 'X.X', 'XX.', 'XX.', 'X.X'], ['..X', '.X.', 'X..', '.X.', '..X'], ['X.X', 'X.X', '.X.', 'X.X', 'X.X'],
         ['XX.', 'X.X', 'XX.', 'X..', 'X..'], ['.X.', '.XX', 'XX.', '.X.', '.X.'], ['.X.', '.X.', '.X.', '.X.', '.X.'],
         ['.XX', '.X.', '.X.', '.X.', 'XX.'], ['.X.', 'X.X', '.X.', '.X.', '.X.'], ['XX.', 'X.X', 'XX.', 'X.X', 'XX.'],
         ['X.X', 'XXX', 'X.X', 'X.X', 'X.X'], ['XX.', 'X.X', 'X..', 'X..', 'X..'], ['.X.', 'X.X', '.X.', 'X.X', 'X.X'],
         ['X.X', 'X.X', '.X.', '.X.', '.X.']]


def _records(m):
    _, _, table, weapon = struct.unpack_from('>4I', m, 0)
    recs, o = [], table
    while o + 24 <= len(m) and struct.unpack_from('>I', m, o)[0] != 0xFFFFFFFF:
        recs.append(o); o += 24
    return recs, (weapon if weapon and weapon + 24 <= len(m) else None)


def _normal(q, hint):
    a, b, c = q[0], q[1], q[2]
    u = [b[i] - a[i] for i in range(3)]; v = [c[i] - a[i] for i in range(3)]
    n = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
    ln = math.sqrt(sum(x * x for x in n)) or 1.0
    n = [x / ln for x in n]
    if sum(n[i] * hint[i] for i in range(3)) < 0: n = [-x for x in n]
    return tuple(n)


def _tint(px, colour):
    """a texture's texels in one colour, each keeping its brightness (the brightest texels near the colour)"""
    h = colour.lstrip('#'); tr, tg, tb = (int(h[i:i + 2], 16) / 255 for i in (0, 2, 4))
    lum = lambda v: (0.3 * (v & 31) + 0.59 * (v >> 5 & 31) + 0.11 * (v >> 10 & 31)) / 31
    ls = sorted(lum(v) for v in px if v & 0x8000 and v != 0x8000)
    ref = ls[int(0.75 * (len(ls) - 1))] if ls else 1.0
    out = []
    for v in px:
        if not v & 0x8000 or v == 0x8000: out.append(v); continue
        k = min(1.3, lum(v) / max(ref, 1e-3))
        r, g, b = (min(31, round(31 * min(1.0, c * k))) for c in (tr, tg, tb))
        out.append(0x8000 | b << 10 | g << 5 | r)
    return out


def _tint_inner(px, gem, plate):
    """a rod head's inner panel (its jewel on a plate, spokes): the jewel's texels (saturated) in the gem colour
    (None: as they are), the plate's in the head's, each keeping its brightness"""
    import colorsys, collections
    hsv = lambda v: colorsys.rgb_to_hsv(*(c / 255 for c in x8view.rgb(v)))
    solid = [v for v in px if v & 0x8000 and v != 0x8000]
    ph, ps, _pv = hsv(collections.Counter(v & 0xFBDE for v in solid).most_common(1)[0][0]) if solid else (0, 0, 0)
    far = lambda h: min(abs(h - ph), 1 - abs(h - ph)) > 0.12
    # the plate grey (a rod's): the jewel is the saturated texels; the plate coloured (Frank's glove band, dark red):
    # the saturated texels of another hue (its green jewel)
    is_gem = [bool(v & 0x8000) and v != 0x8000 and hsv(v)[1] > 0.4 and hsv(v)[2] > 0.15 and (ps < 0.25 or far(hsv(v)[0]))
              for v in px]
    out = list(px)
    for want, colour in ((True, gem), (False, plate)):
        ids = [i for i, g in enumerate(is_gem) if g == want]
        if colour and ids:
            for i, v in zip(ids, _tint([px[i] for i in ids], colour)): out[i] = v
    return out


def colour_of(spec, role, upper=False):
    """the colour an item gives a role (None: left as it is)"""
    if role in ('keep', 'gem', 'band'): return None      # a gem, a band: coloured as they are made
    b2 = spec.get('blade2') if upper else None
    if role == 'tip': return spec.get('tip') or b2 or spec['blade']
    if role == 'middle': return spec.get('fuller') or spec['blade']
    if role == 'blade': return b2 or spec['blade']
    if role == 'fuller': return spec.get('fuller') or spec['blade']
    if role == 'jewel': return spec.get('jewel') or spec['guard']
    if role == 'pommel': return spec.get('pommel') or spec['guard']
    if role.startswith('inner'): return colour_of(spec, role.partition(':')[2] or 'blade')   # its plate (_tint_inner)
    return spec[role]


def _add_textures(d, texs):
    """the sub-model with textures [(w, h, texels)] added at the end of its list -> (bytes, the first's number)"""
    import makepack, wlzss
    cs = x8view.chunks(d); o0 = cs[0]['off']
    hs, cnt, _ = struct.unpack_from('>III', d, o0)
    words = list(wlzss.decompress(d, cs[1]['off'])[0])
    entries = [bytes(d[o0 + hs + 8 * k:o0 + hs + 8 * k + 8]) for k in range(cnt)]
    for w, h, px in texs:                             # the entry's last word: the VDP1 size, (w / 8) << 8 | h
        while len(words) % 4: words.append(0)
        entries.append(struct.pack('>HHHH', w, h, len(words) // 4, (w // 8) << 8 | h)); words += list(px)[:w * h]
    c0 = bytearray(d[o0:o0 + hs]) + b''.join(entries)
    struct.pack_into('>II', c0, 4, len(entries), 2 * len(words))
    out = makepack.replace_chunk(d, 0, bytes(c0))
    return makepack.replace_chunk(out, 1, wlzss.compress_optimal(words)), cnt


def _graft(d, W, g, donor):
    """the donor model's polygons' look (attribute words, textures) onto W's polygons of the same shape: g {"from":
    key, "polys": {polygon: donor polygon}} -> d with the donor's textures added (W's attributes changed in place;
    the flat rods' panels take Grace's jewel)"""
    D = Weapon(donor); dm = x8view.Model(donor)
    used = []
    for k, j in g['polys'].items():
        if D.textured(D.polys[j]) and D.texno(D.polys[j]) not in used: used.append(D.texno(D.polys[j]))
    d, first = _add_textures(d, [dm.textures[t] for t in used])
    for k, j in g['polys'].items():
        a = bytearray(D.polys[j]['attr'])
        if D.textured(D.polys[j]): struct.pack_into('>H', a, 2, first + used.index(D.texno(D.polys[j])))
        W.polys[int(k)]['attr'] = a
    return d


def body_weapons(wtype=None):
    """weapon_roles.json "body": the weapons built into a character's body, {name: {type, slot, parts: {part:
    role or {material: role}}, show}}; a part's materials not named are kept"""
    return {n: e for n, e in overrides().get('body', {}).items() if wtype is None or e['type'] == wtype}


def body_group(d, entry):
    """[(Weapon over a body part, roles)] for a body weapon's parts"""
    out = []
    for part, rl in sorted(entry['parts'].items(), key=lambda x: int(x[0])):
        W = Weapon(d, int(part))
        out.append((W, [rl if isinstance(rl, str) else rl.get(str(i), rl.get(W.key(p), 'keep'))
                        for i, p in enumerate(W.polys)]))
    return out


def apply(d, spec, wtype=None, icon=None, body=None, sub=None):
    """the sub-model d with its weapon in an item's colours -> (bytes, log); wtype: its weapon type (the overrides);
    icon: the item's icon (a PIL image, 24 x 24) for "paint". An item's own shape ("shape": {head, handle}) and an
    added gem ("gem": {colour, t, size}) change the model for that item alone. body: a body weapon's entry
    (body_weapons()): its parts take the colours (no shapes or details: the body's polygons are its own). sub: a
    reader 'Name:tier:slot' -> sub-model bytes, for a model's graft (weapon_roles.json "graft": another model's
    look copied onto polygons of the same shape, its textures read from the disc)"""
    log = []
    if body is not None:
        return _colour(d, body_group(d, body), spec, log), log
    W = Weapon(d)
    roles = W.roles(wtype)
    g = overrides().get('graft', {}).get(W.sig())
    if g and sub is None: log.append(f'graft from {g["from"]}: no sub-model reader given')
    elif g:
        d = _graft(d, W, g, sub(g['from']))
        log.append(f'graft: polygons {sorted(map(int, g["polys"]))} as those of {g["from"]}')
    if spec.get('shape'):
        W.stretch(roles, spec['shape'].get('head', 1.0), spec['shape'].get('handle', 1.0))
    if spec.get('mirror'):
        log.append(f'mirror: the blade on both sides (+{W.mirror(roles)} polygons)')
    if spec.get('gem') and spec['gem'].get('shape') == 'gaps':
        g = spec['gem']; log.append(f'gem: {W.gaps(roles, g["colour"], g.get("t", 0.5), g.get("size", 0.4))} diamonds in the gaps (+4)')
    elif spec.get('gem'):
        g = spec['gem']; W.gem(roles, g['colour'], g.get('t', 0.05), g.get('size', 1.5), g.get('on'))
    if spec.get('bands'):
        log.append(f'bands: +{W.bands(roles, spec["bands"])} polygons')
    if spec.get('cap'):
        log.append(f'cap: the point of the guard a jewel (+{W.cap(roles, spec["cap"]["colour"], spec["cap"].get("f", 0.4))})')
    st = overrides().get('stud', {}).get(W.sig())
    if spec.get('inner') and st and not any(r.startswith('inner') for r in roles):
        W.stud(roles, spec['inner'], st['at'], st['n'], st.get('size', 0.5))
        log.append('stud: the jewel (+4 polygons)')
    if spec.get('fuller') and 'middle' not in roles and not W.fuller(roles, spec['fuller'], spec.get('fuller_width', 0.4)):
        log.append('no fuller: the blade has no flat middle and is not the four-faced kind')
    if spec.get('jewel') and 'jewel' not in roles and not W.jewel_band(roles, spec['jewel']):
        log.append('no jewel: the guard is neither a pyramid nor a bar')

    def detail(words, entry):                         # the item's own drawing on its textures
        if (spec.get('paint') or spec.get('project')) and icon is None: log.append('paint/project: no icon given')
        for pt in (spec.get('paint') or []) if icon is not None else []:     # the icon's detail drawn on
            if not W.paint(words, entry, roles, pt, icon):
                log.append(f'paint {pt["role"]}: no textured polygons of that part')
        if spec.get('project') and icon is not None:  # the icon as the whole weapon's side view
            nt, fit = W.project(words, entry, roles, spec['project'], icon)
            log.append(f'project: {nt} texels, {fit}')
        if spec.get('runes'):
            log.append(f'runes: {W.runes(words, entry, roles, spec["runes"])} texels')
    return _colour(d, [(W, roles)], spec, log, detail), log


def _colour(d, group, spec, log, detail=None):
    """the group's parts [(Weapon, roles)] in an item's colours: flat polygons by role (a +y-facing bevel takes
    blade2), each texture its polygons' commonest role's colour by brightness; a texture other parts draw too is
    copied for the group first. detail(words, entry): drawing on the textures after (paint, project, runes) ->
    the sub-model's bytes"""
    import makepack, wlzss
    m0 = x8view.Model(d)                             # the textures the body draws too
    mine = {W.index for W, _r in group}
    others = set()
    for i, (_pts, polys) in enumerate(m0.parts):
        if i not in mine: others |= {t for _v, dr, t, _c in polys if dr & 0xF == 2}
    tex_roles = {}
    for W, roles in group:
        for p, r in zip(W.polys, roles):
            if W.textured(p):
                tex_roles.setdefault(W.texno(p), []).append((p, r)); continue
            upper = p['n'][1] > 0.05 and abs(p['n'][0]) > 0.3
            c = (spec.get('inner') or colour_of(spec, r) if r.startswith('inner')   # a flat inner part: the jewel
                 else colour_of(spec, r, upper))
            if c: struct.pack_into('>H', p['attr'], 6, word(c))
    # a texture the body draws too gets a copy of its own for the weapon (when the weapon's use of it is coloured)
    cs0 = x8view.chunks(d); o0 = cs0[0]['off']
    hs, cnt, _ = struct.unpack_from('>III', d, o0)
    clones = {}
    for k, prs in sorted(tex_roles.items()):
        rs = [r for _p, r in prs]
        if k in others and colour_of(spec, max(set(rs), key=rs.count)):
            clones[k] = cnt + len(clones)
            for p, _r in prs: struct.pack_into('>H', p['attr'], 2, clones[k])
    tex_roles = {clones.get(k, k): [r for _p, r in prs] for k, prs in tex_roles.items()}
    m = makepack.rebuild_mesh(group[0][0].m, {W.index: W.bytes() for W, _r in group})
    out = makepack.replace_chunk(d, 2, bytes(m))
    if tex_roles:                                     # textures: each the colour of its polygons' commonest role
        words = list(wlzss.decompress(out, cs0[1]['off'])[0])
        entries = [bytes(d[o0 + hs + 8 * k:o0 + hs + 8 * k + 8]) for k in range(cnt)]
        for k, nk in sorted(clones.items(), key=lambda x: x[1]):
            w, h, off, size = struct.unpack_from('>HHHH', d, o0 + hs + 8 * k)
            px = words[off * 4:off * 4 + w * h]
            while len(words) % 4: words.append(0)
            entries.append(struct.pack('>HHHH', w, h, len(words) // 4, size)); words += px
        if clones:
            grew = sum(2 * struct.unpack_from('>H', d, o0 + hs + 8 * k)[0] * struct.unpack_from('>H', d, o0 + hs + 8 * k + 2)[0]
                       for k in clones)
            log.append(f'textures {sorted(clones)} drawn by the body too: copied for the weapon (+{grew} bytes)')
        ent = {k: struct.unpack('>HHHH', e)[:3] for k, e in enumerate(entries)}
        for k, rs in sorted(tex_roles.items()):
            if k in others: continue
            role = max(set(rs), key=rs.count)
            if len(set(rs)) > 1: log.append(f'texture {k} on {sorted(set(rs))}: {role}')
            c = colour_of(spec, role)
            if not c: continue
            w, h, off = ent[k]
            words[off * 4:off * 4 + w * h] = (_tint_inner(words[off * 4:off * 4 + w * h], spec['inner'], c)
                                              if role.startswith('inner') and spec.get('inner')
                                              else _tint(words[off * 4:off * 4 + w * h], c))
        if detail: detail(words, {k: ent[k] for k in tex_roles if k not in others})
        if 2 * len(words) > makepack.TEX_SIDE: log.append(f'textures {2 * len(words):#x} bytes > {makepack.TEX_SIDE:#x}')
        c0 = bytearray(d[o0:o0 + hs]) + b''.join(entries)
        struct.pack_into('>II', c0, 4, len(entries), 2 * len(words))
        out = makepack.replace_chunk(out, 0, bytes(c0))
        out = makepack.replace_chunk(out, 1, wlzss.compress_optimal(words))
    x8view.Model(out)
    return out


# ---- review ----------------------------------------------------------------------------------------------------
ROLE_RGB = dict(blade=(120, 170, 255), tip=(190, 220, 255), middle=(60, 110, 230), grip=(150, 90, 40),
                guard=(240, 190, 40), jewel=(240, 40, 220), pommel=(255, 120, 30), fuller=(60, 110, 230),
                inner=(200, 40, 60))


def render(d, turn=0.55, size=(230, 520), bg=(38, 38, 46), zrange=None, roles=None, body=None):
    """the weapon alone, blade up, seen from its flat side turned by `turn` radians about the blade, lit from the
    upper left (a stand-in for the Saturn's Gouraud light) -> PIL image; zrange (lo, hi): only that stretch of it
    framed, as fractions of its length from the far end (0) to the grip's end (1); roles: the polygons drawn in their
    roles' colours (ROLE_RGB; keep: as they are). body: a body weapon's entry, its "show" parts drawn (roles then
    {part: [role]})"""
    from PIL import Image, ImageDraw
    m = x8view.Model(d)
    if body is None:
        pts, polys = m.parts[m.weapon_part]
        mount = m.markers.get(0x30, (0, 0, 0))
        pts = [(x - mount[0], y - mount[1], z - mount[2]) for x, y, z in pts]
        ns = [p['n'] for p in Weapon(d).polys]
        duals = [p['attr'][0] & 1 for p in Weapon(d).polys]
    else:                                                 # body parts: in model space, drawn together
        pts, polys, ns, rl, duals = [], [], [], [], []
        for part in body.get('show') or sorted(int(k) for k in body['parts']):
            pp, pl = m.parts[part]
            polys += [(tuple(v + len(pts) for v in vs), dr, t, c) for vs, dr, t, c in pl]
            pts = pts + list(pp); ns += [p['n'] for p in Weapon(d, part).polys]
            duals += [p['attr'][0] & 1 for p in Weapon(d, part).polys]
            rl += (roles or {}).get(part) or [None] * len(pl)
        roles = rl if roles else None
    ext = [max(p[k] for p in pts) - min(p[k] for p in pts) for k in range(3)]
    ax = sorted(range(3), key=lambda k: ext[k])          # seen along its thinnest axis, its longest upright
    perm = lambda v: (v[ax[0]], v[ax[1]], v[ax[2]])
    pts = [perm(p) for p in pts]
    both = len(polys) <= 12                              # an open part (an arrow's flat vanes): both sides drawn
    ca, sa = math.cos(turn), math.sin(turn)
    rot = lambda v: (v[0] * ca - v[1] * sa, v[0] * sa + v[1] * ca, v[2])
    L = (-0.6, -0.55, -0.6); ln = math.sqrt(sum(x * x for x in L)); L = tuple(x / ln for x in L)
    vp = [rot(p) for p in pts]
    z0, z1 = min(v[2] for v in vp), max(v[2] for v in vp)
    fr = [v for v in vp if zrange is None or z0 + zrange[0] * (z1 - z0) <= v[2] <= z0 + zrange[1] * (z1 - z0)] or vp
    xs, ys = [v[1] for v in fr], [v[2] for v in fr]
    w, h = size
    s = 0.92 * min(w / max(1e-6, max(xs) - min(xs)), h / max(1e-6, max(ys) - min(ys)))
    ox, oy = w / 2 - s * (max(xs) + min(xs)) / 2, h / 2 - s * (max(ys) + min(ys)) / 2
    scr = lambda v: (ox + s * v[1], oy + s * v[2])
    faces = []
    for k, (vs, dirr, texno, colno) in enumerate(polys):
        n = rot(perm(ns[k]))
        two = both or duals[k]                                # plane flag 1: SGL draws both sides (a rod's panel)
        if n[0] >= 0 and not two: continue                    # facing away (the viewer looks along +x)
        q = [vp[i] for i in vs]
        nl = n[0] * L[0] + n[1] * L[1] + n[2] * L[2]
        lit = 0.45 + 0.65 * max(0.0, abs(nl) if two else nl)
        faces.append((sum(v[0] for v in q) / 4, q, dirr, texno, colno, lit, roles[k] if roles else None))
    im = Image.new('RGB', size, bg); dr = ImageDraw.Draw(im)
    shade = lambda rgb, k: tuple(min(255, round(c * k)) for c in rgb)
    for _, q, dirr, texno, colno, lit, role in sorted(faces, key=lambda f: -f[0]):
        p = [scr(v) for v in q]
        if (role or '').partition(':')[0] in ROLE_RGB:
            dr.polygon(p, fill=shade(ROLE_RGB[role.partition(':')[0]], lit))
        elif dirr & 0xF == 2 and texno < len(m.textures):
            tw, th, px = m.textures[texno]
            fx, fy = dirr & 0x10, dirr & 0x20
            for j in range(th):
                for i in range(tw):
                    c = px[(th - 1 - j if fy else j) * tw + (tw - 1 - i if fx else i)]
                    if not c & 0x8000: continue
                    cell = []
                    for u, v in ((i, j), (i + 1, j), (i + 1, j + 1), (i, j + 1)):
                        a, b = u / tw, v / th
                        cell.append(tuple((1 - a) * (1 - b) * p[0][k] + a * (1 - b) * p[1][k] + a * b * p[2][k]
                                          + (1 - a) * b * p[3][k] for k in range(2)))
                    dr.polygon(cell, fill=shade(x8view.rgb(c), lit))
        else:
            dr.polygon(p, fill=shade(x8view.rgb(colno), lit))
    return im


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--types', nargs='*', help='weapon types (default: every type an item spec names)')
    ap.add_argument('--survey', required=True, help='the weapon model survey (JSON: type, sig, keys per model)')
    ap.add_argument('--icons', help='folder of icon PNGs named <item id>.png, drawn on the sheet')
    ap.add_argument('--fast', action='store_true', help='items on the shown model only (no logs for the others)')
    ap.add_argument('--primary', nargs='*', default=[], help='Type:sig, the model the items are shown on (default: '
                    'the commonest)')
    ap.add_argument('--every', action='store_true', help='the items on every model of the type, a row each (the '
                    'anchors: each holder\'s own shape)')
    a = ap.parse_args()
    primary = dict(x.split(':') for x in a.primary)
    from PIL import Image, ImageDraw
    import makepack, cast, randomize
    from s3_swap import Disc
    disc = Disc(randomize.track1(a.image)); t = cast.Tables(disc)
    os.makedirs(a.out, exist_ok=True)
    sp = specs()
    with open(a.survey, encoding='utf-8') as f: survey = json.load(f)
    types = a.types or sorted({s['type'] for s in sp.values()})
    report = {}
    sub = lambda key: makepack.sub_models(disc, t, _char(key.split(':')[0]), int(key.split(':')[1]))[int(key.split(':')[2]) - 1]
    for T in types:
        models = sorted([m for m in survey if m['type'] == T], key=lambda m: (m['sig'] != primary.get(T), -len(m['keys'])))
        models = [dict(m, d=sub(m['keys'][0]), body=None) for m in models]
        for name, e in body_weapons(T).items():          # weapons built into the body (Turk's anchor)
            keys = [f'{name}:{tr}:{e["slot"]}' for tr in e.get('tiers', [1])]
            models.append(dict(sig=f'{name} (body)', keys=keys, d=sub(keys[0]), body=e))
        if not models: print(f'{T}: no weapon model'); continue
        cells = []
        for mdl in models:                               # the role diagrams: every model of the type
            users = sorted({k.split(':')[0] for k in mdl['keys']})
            rl = ({W.index: r for W, r in body_group(mdl['d'], mdl['body'])} if mdl['body']
                  else Weapon(mdl['d']).roles(T))
            cells.append((f'{mdl["sig"]} roles', ', '.join(users)[:34], mdl['d'], rl, mdl['body']))
        items = [(iid, s) for iid, s in sp.items() if s.get('type') == T]
        icon = lambda iid: (Image.open(os.path.join(a.icons, f'{iid}.png')).convert('RGB')
                            if a.icons and os.path.exists(os.path.join(a.icons, f'{iid}.png')) else None)
        COLS = len(items) + 1 if a.every else 6
        if a.every: cells += [None] * (-len(cells) % COLS)  # each model's row starts a row
        for j, mdl in enumerate(models if a.every else models[:1]):
            cells.append(('stock', mdl['keys'][0], mdl['d'], None, mdl['body']))
            for iid, s in items:
                ic = icon(iid)
                nd, log = apply(mdl['d'], s, T, ic, mdl['body'], sub)
                r = report.setdefault(f'{T} {iid} {s["name"]}', {})
                n = x8view.Model(nd).polygons
                if j == 0: r.update(polygons=n, log=log)
                else: r[mdl['sig']] = log
                cells.append((f'{iid} {s["name"]}', f'{mdl["keys"][0]}: {n} polygons', nd, iid, mdl['body']))
        for mdl in (models[1:] if not a.fast and not a.every else []):   # the other models take them too (logs)
            for iid, s in items:
                try:
                    report[f'{T} {iid} {s["name"]}'][mdl['sig']] = apply(mdl['d'], s, T, icon(iid), mdl['body'], sub)[1]
                except ValueError as e:
                    report[f'{T} {iid} {s["name"]}'][mdl['sig']] = str(e)
        CW, CH = 330, 600
        rows = (len(cells) + COLS - 1) // COLS
        sheet = Image.new('RGB', (CW * COLS, CH * rows), (24, 24, 30)); dr = ImageDraw.Draw(sheet)
        for k, cell in enumerate(cells):
            if cell is None: continue
            lab, sub_lab, nd, extra, body = cell
            x, y = (k % COLS) * CW, (k // COLS) * CH
            roles = extra if isinstance(extra, (list, dict)) else None
            sheet.paste(render(nd, size=(80, 550), roles=roles, body=body), (x, y + 44))
            sheet.paste(render(nd, size=(120, 470), zrange=(0.0, 0.45), roles=roles, body=body), (x + 84, y + 124))
            sheet.paste(render(nd, size=(120, 470), zrange=(0.45, 1.0), roles=roles, body=body), (x + 206, y + 124))
            dr.text((x + 8, y + 8), lab, fill=(235, 235, 235))
            dr.text((x + 8, y + 22), sub_lab, fill=(160, 160, 170))
            if a.icons and isinstance(extra, str) and os.path.exists(os.path.join(a.icons, f'{extra}.png')):
                ic = Image.open(os.path.join(a.icons, f'{extra}.png')).convert('RGB').resize((72, 72), Image.NEAREST)
                sheet.paste(ic, (x + CW - 84, y + 44))
        sheet.save(os.path.join(a.out, f'weapons_{T}.png'))
        print(T, len(models), 'models,', len(items), 'items')
    with open(os.path.join(a.out, 'report.json'), 'w', encoding='utf-8') as f: json.dump(report, f, indent=1)


_RIG = {}


def _char(name):
    """a cast name's character number (the rig survey, Work/rigs/rigs.json)"""
    if not _RIG:
        path = os.path.join(os.path.dirname(os.path.dirname(REPO)), 'Work', 'rigs', 'rigs.json')
        with open(path, encoding='utf-8') as f: _RIG.update(json.load(f))
    return next(e['character'] for e in _RIG.values() if e.get('name') == name)


if __name__ == '__main__':
    main()
