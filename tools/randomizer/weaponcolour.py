"""Item colours for weapon models (the owner, 1 Dec 2026): each sword's model coloured as its item's icon shows it,
its blade (the metal), handle and trim, with the details that stand out (a coloured fuller, a jewel in the guard, a
crystal blade's facets), kept within the polygon limits. Colours only for now; shapes later.

The engine draws one model per character, tier and weapon slot (X014's x014_model_of_unit, 0x06098AC8:
unit*16 + tier*4 + slot): every sword a character holds is that one model. Until X014 has a per-item hook, this
builds the variants for review; it is also the data that hook would read.

    python tools/randomizer/weaponcolour.py IMAGE OUT_DIR [--who Synbios:0:1 ...]     # review sheets

data/weapon_models/item_colours.json, one spec per item id (colours '#rrggbb'; all but blade/guard/grip optional):
  blade    the blade's faces                      blade2   its +y half (two-tone facets: a crystal blade)
  tip      the four faces at its point            fuller   a strip down the blade's middle, both sides (+2 polygons:
  guard    the cross-guard and knuckle bow                 the blade's cross-section becomes a hexagon, no overlap;
                                                           fuller_width: its share of the blade's width, 0.4)
  jewel    the guard's two centre faces           grip     the handle
  pommel   the pommel (the guard's colour if not given)
A weapon's parts are found by geometry, not by polygon order (the weapon lies in its mount's frame: grip at the
origin, blade along -z): the blade is the colour group reaching the tip, the grip the group across the origin,
the rest trim (pommel past the grip's end on the axis, guard otherwise). The disc's sword (30 flat polygons in
three colours, 17 of S3's 20 sword sub-models) takes every key; Rogan's (a textured blade: its textures take the
blade colour by brightness) and Produn's (a pole sword, no pommel) take the colours."""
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


def specs():
    with open(SPECS, encoding='utf-8') as f: return json.load(f)['items']


class Weapon:
    """a sub-model's weapon part, editable: points, vertex normals, polygons (vertices, normal, attribute bytes)"""
    def __init__(self, d):
        self.d = d
        cs = x8view.chunks(d)
        self.m = m = d[cs[2]['off']:cs[2]['off'] + cs[2]['size']]
        recs, wr = _records(m)
        if wr is None: raise ValueError('no weapon part')
        self.index = len(recs)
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
    def textured(p): return struct.unpack_from('>H', p['attr'], 10)[0] & 0xF == 2

    def key(self, p): return 'tex' if self.textured(p) else self.colno(p)

    def corners(self, p): return [self.pts[v] for v in p['vs']]

    def roles(self):
        """[role of each polygon]: blade, tip, guard, jewel, grip, pommel"""
        P = self.polys
        zs = [[c[2] for c in self.corners(p)] for p in P]
        tip = min(range(len(P)), key=lambda i: min(zs[i]))
        bkey = self.key(P[tip])
        groups = {}
        for i, p in enumerate(P): groups.setdefault(self.key(p), []).append(i)
        span = lambda g: (min(min(zs[i]) for i in g), max(max(zs[i]) for i in g))
        across = [k for k, g in groups.items() if k != bkey and span(g)[0] < 0 < span(g)[1]]
        thick = lambda g: max(max(abs(c[0]), abs(c[1])) for i in g for c in self.corners(P[i]))
        gkey = min(across, key=lambda k: thick(groups[k])) if across else None
        gtop = span(groups[gkey])[1] if gkey is not None else 0.0
        bz = span(groups[bkey]); blen = bz[1] - bz[0]
        out = []
        for i, p in enumerate(P):
            k, cs = self.key(p), self.corners(p)
            u = [self.pts[v] for v in dict.fromkeys(p['vs'])]
            cx, cy = sum(c[0] for c in u) / len(u), sum(c[1] for c in u) / len(u)
            if k == bkey:
                out.append('tip' if max(zs[i]) < bz[0] + 0.1 * blen else 'blade')
            elif k == gkey:
                out.append('grip')
            elif min(zs[i]) >= gtop - 0.05 and all(abs(c[0]) < 0.6 and abs(c[1]) < 0.6 for c in cs):
                out.append('pommel')
            else:
                n = p['n']; ln = math.sqrt(sum(v * v for v in n)) or 1.0
                jewel = abs(n[1]) < 0.1 * ln and abs(n[0]) > 0.3 * ln and abs(cy) < 0.3 and abs(cx) < 1.5
                out.append('jewel' if jewel else 'guard')
        return out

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


def apply(d, spec):
    """the sub-model d with its weapon in an item's colours -> (bytes, log)"""
    import makepack, wlzss
    W = Weapon(d)
    roles = W.roles()
    log = []
    if spec.get('fuller') and not W.fuller(roles, spec['fuller'], spec.get('fuller_width', 0.4)):
        log.append('no fuller: the blade is not the four-faced kind')
    upper = set()
    for i, (p, r) in enumerate(zip(W.polys, roles)):
        if r == 'blade' and spec.get('blade2') and p['n'][1] > 0.05 and abs(p['n'][0]) > 0.3: upper.add(i)
    pick = dict(blade=spec['blade'], tip=spec.get('tip', spec['blade']), guard=spec['guard'],
                jewel=spec.get('jewel', spec['guard']), grip=spec['grip'], pommel=spec.get('pommel', spec['guard']),
                fuller=spec.get('fuller'))
    tex_blade = set()
    for i, (p, r) in enumerate(zip(W.polys, roles)):
        if W.textured(p):
            if r in ('blade', 'tip'): tex_blade.add(struct.unpack_from('>H', p['attr'], 2)[0])
            continue
        c = spec['blade2'] if i in upper else pick[r]
        struct.pack_into('>H', p['attr'], 6, word(c))
    npt, npl, data = W.bytes()
    m = makepack.rebuild_mesh(W.m, {W.index: (npt, npl, data)})
    out = makepack.replace_chunk(d, 2, bytes(m))
    if tex_blade:                                     # a textured blade: its own textures (no other part's) tinted
        mm = x8view.Model(out)
        others = set()
        for i, (_pts, polys) in enumerate(mm.parts):
            if i != mm.weapon_part: others |= {t for _v, dr, t, _c in polys if dr & 0xF == 2}
        own = sorted(tex_blade - others)
        if tex_blade & others: log.append(f'textures {sorted(tex_blade & others)} shared with the body: left')
        cs = x8view.chunks(out); o0 = cs[0]['off']
        hs, cnt, _ = struct.unpack_from('>III', out, o0)
        words = list(wlzss.decompress(out, cs[1]['off'])[0])
        for k in own:
            w, h, off, _ = struct.unpack_from('>HHHH', out, o0 + hs + 8 * k)
            words[off * 4:off * 4 + w * h] = _tint(words[off * 4:off * 4 + w * h], spec['blade'])
        out = makepack.replace_chunk(out, 1, wlzss.compress_optimal(words))
    x8view.Model(out)
    return out, log


# ---- review ----------------------------------------------------------------------------------------------------
def render(d, turn=0.55, size=(230, 520), bg=(38, 38, 46), zrange=None):
    """the weapon alone, blade up, seen from its flat side turned by `turn` radians about the blade, lit from the
    upper left (a stand-in for the Saturn's Gouraud light) -> PIL image; zrange (lo, hi): only that stretch of it
    framed (a close-up: the weapon's frame, grip at 0, blade toward -z)"""
    from PIL import Image, ImageDraw
    m = x8view.Model(d)
    pts, polys = m.parts[m.weapon_part]
    mount = m.markers.get(0x30, (0, 0, 0))
    pts = [(x - mount[0], y - mount[1], z - mount[2]) for x, y, z in pts]
    W = Weapon(d)
    ca, sa = math.cos(turn), math.sin(turn)
    rot = lambda v: (v[0] * ca - v[1] * sa, v[0] * sa + v[1] * ca, v[2])
    L = (-0.6, -0.55, -0.6); ln = math.sqrt(sum(x * x for x in L)); L = tuple(x / ln for x in L)
    vp = [rot(p) for p in pts]
    fr = [v for v in vp if zrange is None or zrange[0] <= v[2] <= zrange[1]] or vp
    xs, ys = [v[1] for v in fr], [v[2] for v in fr]
    w, h = size
    s = 0.92 * min(w / max(1e-6, max(xs) - min(xs)), h / max(1e-6, max(ys) - min(ys)))
    ox, oy = w / 2 - s * (max(xs) + min(xs)) / 2, h / 2 - s * (max(ys) + min(ys)) / 2
    scr = lambda v: (ox + s * v[1], oy + s * v[2])
    faces = []
    for k, (vs, dirr, texno, colno) in enumerate(polys):
        n = rot(W.polys[k]['n'])
        if n[0] >= 0: continue                                # facing away (the viewer looks along +x)
        q = [vp[i] for i in vs]
        lit = 0.45 + 0.65 * max(0.0, n[0] * L[0] + n[1] * L[1] + n[2] * L[2])
        faces.append((sum(v[0] for v in q) / 4, q, dirr, texno, colno, lit))
    im = Image.new('RGB', size, bg); dr = ImageDraw.Draw(im)
    shade = lambda rgb, k: tuple(min(255, round(c * k)) for c in rgb)
    for _, q, dirr, texno, colno, lit in sorted(faces, key=lambda f: -f[0]):
        p = [scr(v) for v in q]
        if dirr & 0xF == 2 and texno < len(m.textures):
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
    ap.add_argument('--who', nargs='*', default=['Synbios:0:1', 'Rogan:1:1', 'Produn:1:1'],
                    help='name:tier:slot sub-models (Work/rigs/rigs.json keys)')
    ap.add_argument('--icons', help='folder of icon PNGs named <item id>.png, drawn on the sheet')
    a = ap.parse_args()
    from PIL import Image, ImageDraw
    import makepack, cast, randomize
    from s3_swap import Disc
    disc = Disc(randomize.track1(a.image)); t = cast.Tables(disc)
    os.makedirs(a.out, exist_ok=True)
    sp = specs()
    report = {}
    for who in a.who:
        name, tier, slot = who.split(':')
        c = _char(name)
        d = makepack.sub_models(disc, t, c, int(tier))[int(slot)]
        cells = [('stock', d, [])]
        for iid, s in sp.items():
            nd, log = apply(d, s)
            cells.append((s['name'], nd, log))
            report[f'{who} {s["name"]}'] = dict(polygons=x8view.Model(nd).polygons, log=log)
        CW, CH = 300, 600
        sheet = Image.new('RGB', (CW * 5, CH * 3), (24, 24, 30)); dr = ImageDraw.Draw(sheet)
        for k, (lab, nd, log) in enumerate(cells):
            x, y = (k % 5) * CW, (k // 5) * CH
            sheet.paste(render(nd, size=(90, 550)), (x, y + 44))
            sheet.paste(render(nd, size=(204, 470), zrange=(-9.0, 4.5)), (x + 92, y + 124))
            dr.text((x + 8, y + 8), lab, fill=(235, 235, 235))
            dr.text((x + 8, y + 22), f'{x8view.Model(nd).polygons} polygons', fill=(160, 160, 170))
            iid = list(sp)[k - 1] if k else None
            if a.icons and iid and os.path.exists(os.path.join(a.icons, f'{iid}.png')):
                ic = Image.open(os.path.join(a.icons, f'{iid}.png')).convert('RGB').resize((72, 72), Image.NEAREST)
                sheet.paste(ic, (x + CW - 84, y + 44))
        sheet.save(os.path.join(a.out, f'swords_{name}_{tier}.png'))
    with open(os.path.join(a.out, 'report.json'), 'w', encoding='utf-8') as f: json.dump(report, f, indent=1)


def _char(name):
    """a cast name's character number (the rig survey, Work/rigs/rigs.json)"""
    path = os.path.join(os.path.dirname(os.path.dirname(REPO)), 'Work', 'rigs', 'rigs.json')
    with open(path, encoding='utf-8') as f: rig = json.load(f)
    return next(e['character'] for e in rig.values() if e.get('name') == name)


if __name__ == '__main__':
    main()
