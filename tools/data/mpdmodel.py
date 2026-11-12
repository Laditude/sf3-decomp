"""Map models (docs/DATA_FORMATS.md §6e): the MPD model chunks (1, 20, S1's 19) and the header area's chest, locked
chest and barrel models, decoded; a glTF 2.0 file per map; the walls as CSV; the writers that rebuild them byte for
byte. tools/data/mpd.py calls this for every map.

A model chunk (sf3tools ModelChunk, MPD_Writer.Models). {u32 walls header, u32 wall blocks, u16 instances, u16 0},
then the instances, 0x3C bytes each: 8 u32 PDATA pointers (levels of detail; the discs repeat one), s16 position x,
y, z (the world position negated), u16 angles x, y, z (0x8000 = half a turn), 16.16 scale x, y, z, u16 tag, u16
flags (0x08 faces the camera); then u32 0. A PDATA {u32 points, u32 count, u32 polygons, u32 count, u32 attributes}
(SGL: points 3 x 16.16; polygons 16.16 face normal + 4 u16 corners, a triangle repeating one; attributes 12 bytes
{u8 plane (1 two-sided), u8 sort and options, u16 texture, u16 VDP1 mode, u16 colour, u16 Gouraud table, u16
direction (low nibble 2 textured; 0x10 / 0x20 flip the texture)}). The walls: the header {u32 points, u32 lines};
points {s16 x, s16 z}; lines {u16 point, u16 point, u16 angle, u8 ?, u8 flag (the line is off while story flag
0x200 + flag is set)}; the blocks: 16 x 16 u32 pointers to u16 line lists ended by 0xFFFF (which lines a 128-unit
square checks). Pointers are RAM addresses: 0x0029xxxx (the chunk read in place: file offset + 0x00290000) or
0x060Axxxx (copied to 0x060A0000). The pieces' order and the bytes between them vary: the manifest keeps the order
and every gap that is not the zero fill to 4 bytes.

Header models (sf3tools WriteHeaderModels): per instance its points, polygons, attributes and PDATA, then the
instance table at the header's pointer: {u32 PDATA, s16 position x 3, u16 angles x 3, 16.16 scale x 3} (0x1C bytes),
ended by 0x1B zero bytes.

glTF (Y up; the world's x, height, -z): a node per instance under a node per model set ('chunk 20', 'chest', ...),
named '<set> inst <n>', its translation, rotation and scale from the record, its tag and flags in the node's extras;
a mesh per PDATA ('<set> pdata <n>'), a primitive per material: 'texture <id>' (the map's texture PNG, the whole
texture mapped A B C D to the polygon's corners, flips from the direction) or 'flat' (the colour as COLOR_0), each
also '... two-sided'. Mesh vertices are the model's points as (-x, -y, z). What glTF does not hold is in the manifest:
the quads (glTF has triangles), each polygon's attributes past texture and colour, the face normals, which glTF vertex
is which point, the pieces' layout. Unchanged meshes and nodes rebuild from the manifest's maps; edited ones from the
triangles (two triangles a quad again where the extractor split one) and the node's transform."""
import os, struct, zlib, base64, math, re, collections
import common, gltf, manifest
import x8model

BASE, HIGH = 0x00290000, 0x060A0000
u16 = lambda b, o: struct.unpack_from('>H', b, o)[0]
u32 = lambda b, o: struct.unpack_from('>I', b, o)[0]
INST = 0x3C
WALL_COLS = ['line', 'p1', 'p2', 'angle', 'unknown', 'flag']
POINT_COLS = ['point', 'x', 'z']
HEAD_SETS = (('chest', 0x24), ('locked chest', 0x28), ('barrel', 0x2C))
KIND_CH = x8model.KIND_CH


def b64(b): return base64.b64encode(zlib.compress(b, 9)).decode()
def unb64(s): return zlib.decompress(base64.b64decode(s))


# ------------------------------------------------------------------------------------------------ a model chunk
def chunk_ram(k, c, file_off):
    """the RAM address of the chunk's first byte, from its header pointers (low: read in place)"""
    p0, p1 = u32(c, 0), u32(c, 4)
    for p in (p0, p1):
        if p & 0xFFFF0000 == HIGH: return HIGH
        if BASE <= p < BASE + 0x70000: return BASE + file_off
    return None


def parse_chunk(c, ram, ext=None):
    """-> structure: {head pad, insts, pdatas, pts, polys, attrs, walls}, layout: [(kind, key, offset, length)]"""
    def off(p, n):
        o = p - ram
        if not (0 <= o and o + n <= len(c)): raise ValueError(f'pointer {p:#x} outside the chunk')
        return o
    wh, wb, cnt, pad = struct.unpack_from('>IIHH', c, 0)
    if 0x0C + INST * cnt + 4 > len(c): raise ValueError('instance table past the chunk')
    pieces = [('head', 0, 0, 12), ('inst', 0, 0x0C, INST * cnt)]
    pd_at, insts = {}, []
    for i in range(cnt):
        q = 0x0C + INST * i
        v = struct.unpack_from('>8I3h3H3i2H', c, q)
        refs = []
        for p in v[:8]:
            if not p: refs.append(None); continue
            if ext and p in ext and not 0 <= p - ram < len(c): refs.append(tuple(ext[p])); continue
            o = off(p, 0x14)
            if o not in pd_at: pd_at[o] = len(pd_at)
            refs.append(o)
        insts.append(dict(refs=refs, rec=list(v[8:])))
    tabs = {'pts': {}, 'polys': {}, 'attrs': {}}
    pdatas = {}
    for o in sorted(pd_at):
        pp, np_, qp, nq, ap = struct.unpack_from('>5I', c, o)
        if np_ > 0x4000 or nq > 0x4000: raise ValueError('a PDATA count is too large')
        ref = []
        for kind, p, n, sz in (('pts', pp, np_, 12), ('polys', qp, nq, 20), ('attrs', ap, nq, 12)):
            t = off(p, sz * n) if n or p else None
            if t is not None: tabs[kind][t] = max(tabs[kind].get(t, 0), n)
            ref.append(t)
        pdatas[o] = dict(pts=ref[0], np=np_, polys=ref[1], nq=nq, attrs=ref[2])
        pieces.append(('pdata', o, o, 0x14))
    for kind, sz in (('pts', 12), ('polys', 20), ('attrs', 12)):
        for t, n in tabs[kind].items(): pieces.append((kind, t, t, sz * n))
    walls = None
    if wh or wb:
        ho = off(wh, 8); cp, cl = u32(c, ho), u32(c, ho + 4)
        bo = off(wb, 0x400)
        lists, lst_at = [], {}
        for k in range(256):
            lo = off(u32(c, bo + 4 * k), 2); items = []
            while u16(c, lo + 2 * len(items)) != 0xFFFF:
                items.append(u16(c, lo + 2 * len(items)))
                if len(items) > 4096: raise ValueError('wall block list without end')
            lists.append(lo); lst_at[lo] = items
        nl = 1 + max([x for v in lst_at.values() for x in v], default=-1)
        lo_ = off(cl, 8 * nl) if nl else (cl - ram if cl else None)
        lines = [list(struct.unpack_from('>HHHBB', c, lo_ + 8 * k)) for k in range(nl)]
        npt = 1 + max([max(a, b_) for a, b_, *_ in lines], default=-1)
        po = off(cp, 4 * npt) if npt else (cp - ram if cp else None)
        points = [list(struct.unpack_from('>hh', c, po + 4 * k)) for k in range(npt)]
        walls = dict(points=points, lines=lines, blocks=[sorted(lst_at).index(lo) for lo in lists],
                     lists=[lst_at[lo] for lo in sorted(lst_at)], null=[nm for nm, o in (('wpts', po), ('wlines', lo_)) if o is None])
        pieces += [('whead', 0, ho, 8), ('wpts', 0, po, 4 * npt), ('wlines', 0, lo_, 8 * nl), ('wblocks', 0, bo, 0x400)]
        pieces += [('wlist', j, lo, 2 * len(lst_at[lo]) + 2) for j, lo in enumerate(sorted(lst_at))]
    # tables in order of their offsets: their index is their name
    tix = {kind: {t: i for i, t in enumerate(sorted(tabs[kind]))} for kind in tabs}
    pix = {o: i for i, o in enumerate(sorted(pd_at))}
    S = dict(pad=pad, insts=[dict(refs=[None if r is None else list(r) if isinstance(r, tuple) else pix[r] for r in x['refs']],
                                  rec=x['rec']) for x in insts],
             pdatas=[dict(pts=tix['pts'].get(pdatas[o]['pts']), np=pdatas[o]['np'], polys=tix['polys'].get(pdatas[o]['polys']),
                          nq=pdatas[o]['nq'], attrs=tix['attrs'].get(pdatas[o]['attrs'])) for o in sorted(pd_at)],
             walls=walls)
    for kind, sz, fmt in (('pts', 12, '>3i'), ('polys', 20, '>3i4H'), ('attrs', 12, '>BBHHHHH')):
        S[kind] = [[list(struct.unpack_from(fmt, c, t + sz * j)) for j in range(tabs[kind][t])] for t in sorted(tabs[kind])]
    # the layout: pieces in file order (zero-length tables kept at their pointer), their names, the gaps
    named = []
    for kind, key, o, n in pieces:
        if o is None: continue
        nm = kind if kind in ('head', 'inst', 'whead', 'wpts', 'wlines', 'wblocks') else \
            f'{kind}{pix[key] if kind == "pdata" else tix[kind][key] if kind in tix else key}'
        named.append((o, -n, nm, n))
    named.sort()
    order, gaps, pos = [], {}, 0
    seen = set()
    for o, _, nm, n in named:
        if nm in seen: continue
        seen.add(nm)
        if o < pos:
            if n == 0 and o >= 0: order.append([nm, o - pos]); continue        # an empty table inside another
            raise ValueError(f'{nm} at {o:#x} overlaps the piece before (ends {pos:#x})')
        g = c[pos:o]
        if len(g) != -pos % 4 or any(g): gaps[len(order)] = len(g) if not any(g) else g.hex()
        order.append(nm); pos = o + n
    tail = c[pos:]
    lay = dict(order=order, gaps={str(k): v for k, v in gaps.items()})
    global LAST_NAMED; LAST_NAMED = named
    if tail != bytes(-pos % 4): lay['tail'] = tail.hex() if any(tail) else len(tail)
    return S, lay


def chunk_bytes(S, lay, ram, ext=None):
    """ext: {(set, PDATA index): RAM address} of the PDATAs other model sets hold"""
    """the chunk from its structure and layout (pieces missing from the layout go after the last of their kind)"""
    sizes = {'head': 12, 'inst': INST * len(S['insts'])}
    for i in range(len(S['pdatas'])): sizes[f'pdata{i}'] = 0x14
    for kind, sz in (('pts', 12), ('polys', 20), ('attrs', 12)):
        for i, t in enumerate(S[kind]): sizes[f'{kind}{i}'] = sz * len(t)
    W = S.get('walls')
    if W:
        sizes.update(whead=8, wpts=4 * len(W['points']), wlines=8 * len(W['lines']), wblocks=0x400)
        for nm in W.get('null', []):
            if not sizes[nm]: del sizes[nm]
        for j, l in enumerate(W['lists']): sizes[f'wlist{j}'] = 2 * len(l) + 2
    order = list(lay['order'])
    names = [x if isinstance(x, str) else x[0] for x in order]
    for nm in sizes:
        if nm not in names:
            kind = re.match(r'[a-z]+', nm).group(0)
            at = max([i for i, x in enumerate(names) if re.match(r'[a-z]+', x).group(0) == kind], default=len(names) - 1)
            names.insert(at + 1, nm); order.insert(at + 1, nm)
    same = names == [x if isinstance(x, str) else x[0] for x in lay['order']]
    gaps = {int(k): v for k, v in lay['gaps'].items()} if same else {}
    offs, pos = {}, 0
    for i, x in enumerate(order):
        nm = x if isinstance(x, str) else x[0]
        if nm not in sizes: continue
        if not isinstance(x, str):
            offs[nm] = pos + x[1]; continue
        g = gaps.get(i)
        pos += (g if isinstance(g, int) else len(g) // 2) if g is not None else -pos % 4
        offs[nm] = pos; pos += sizes[nm]
    end = pos
    global LAST_OFFS; LAST_OFFS = offs
    out = bytearray(end)
    for i, x in enumerate(order):
        g = gaps.get(i)
        if isinstance(g, str) and isinstance(x, str) and x in offs:
            gb = bytes.fromhex(g); out[offs[x] - len(gb):offs[x]] = gb
    P = lambda nm: ram + offs[nm] if nm in offs else 0
    put = lambda nm, data: out.__setitem__(slice(offs[nm], offs[nm] + len(data)), data)
    put('head', struct.pack('>IIHH', P('whead') if W else 0, P('wblocks') if W else 0, len(S['insts']), S['pad']))
    ref = lambda r: 0 if r is None else ext[tuple(r)] if isinstance(r, list) else P(f'pdata{r}')
    put('inst', b''.join(struct.pack('>8I3h3H3i2H', *[ref(r) for r in x['refs']], *x['rec'])
                         for x in S['insts']))
    for i, p in enumerate(S['pdatas']):
        tp = lambda kind, ix: P(f'{kind}{ix}') if ix is not None else 0
        put(f'pdata{i}', struct.pack('>5I', tp('pts', p['pts']), p['np'], tp('polys', p['polys']), p['nq'], tp('attrs', p['attrs'])))
    for kind, fmt in (('pts', '>3i'), ('polys', '>3i4H'), ('attrs', '>BBHHHHH')):
        for i, t in enumerate(S[kind]): put(f'{kind}{i}', b''.join(struct.pack(fmt, *v) for v in t))
    if W:
        put('whead', struct.pack('>II', P('wpts'), P('wlines')))
        put = lambda nm, data: out.__setitem__(slice(offs[nm], offs[nm] + len(data)), data) if nm in offs else None
        put('wpts', b''.join(struct.pack('>hh', *v) for v in W['points']))
        put('wlines', b''.join(struct.pack('>HHHBB', *v) for v in W['lines']))
        put('wblocks', b''.join(struct.pack('>I', P(f'wlist{j}')) for j in W['blocks']))
        for j, l in enumerate(W['lists']): put(f'wlist{j}', struct.pack(f'>{len(l) + 1}H', *l, 0xFFFF))
    t = lay.get('tail')
    if t is None: out += bytes(-end % 4)
    else: out += bytes(t) if isinstance(t, int) else bytes.fromhex(t)
    return bytes(out)


# ------------------------------------------------------------------------------------------------ header models
def parse_head(b, p):
    """the header area's model set at file offset p -> structure like a chunk's (instances {refs, rec}), its layout"""
    ram = BASE
    insts, k = [], 0
    while True:
        pd = u32(b, p + 0x1C * k)
        if not (BASE <= pd < BASE + 0x2000): break
        insts.append((pd - BASE, list(struct.unpack_from('>3h3H3i', b, p + 0x1C * k + 4)))); k += 1
    if b[p + 0x1C * k:p + 0x1C * k + 0x1B] != bytes(0x1B): raise ValueError('header models: no end')
    pd_at = sorted({o for o, _ in insts})
    tabs = {'pts': {}, 'polys': {}, 'attrs': {}}; pdatas = []
    pieces = []
    for o in pd_at:
        pp, np_, qp, nq, ap = struct.unpack_from('>5I', b, o)
        ref = []
        for kind, q, n, sz in (('pts', pp, np_, 12), ('polys', qp, nq, 20), ('attrs', ap, nq, 12)):
            t = q - ram
            tabs[kind][t] = max(tabs[kind].get(t, 0), n); ref.append(t); pieces.append((t, kind))
        pdatas.append(dict(np=np_, nq=nq, ref=ref)); pieces.append((o, 'pdata'))
    tix = {kind: {t: i for i, t in enumerate(sorted(tabs[kind]))} for kind in tabs}
    S = dict(insts=[dict(refs=[pd_at.index(o)], rec=r) for o, r in insts],
             pdatas=[dict(pts=tix['pts'][p['ref'][0]], np=p['np'], polys=tix['polys'][p['ref'][1]], nq=p['nq'],
                          attrs=tix['attrs'][p['ref'][2]]) for p in pdatas])
    for kind, sz, fmt in (('pts', 12, '>3i'), ('polys', 20, '>3i4H'), ('attrs', 12, '>BBHHHHH')):
        S[kind] = [[list(struct.unpack_from(fmt, b, t + sz * j)) for j in range(tabs[kind][t])] for t in sorted(tabs[kind])]
    lo = min(o for o, _ in pieces)
    hi = p + 0x1C * k + 0x1B
    return S, (lo, hi)


def head_bytes(S, lo, size):
    """the set's bytes from lo, sf3tools' order: per PDATA its points, polygons, attributes, the PDATA; the
    instance table; 0x1B zeros. -> (bytes, the instance table's offset)"""
    out = bytearray(); pdat = {}
    for i, p in enumerate(S['pdatas']):
        ofs = []
        for kind, fmt, ix in (('pts', '>3i', p['pts']), ('polys', '>3i4H', p['polys']), ('attrs', '>BBHHHHH', p['attrs'])):
            ofs.append(lo + len(out)); out += b''.join(struct.pack(fmt, *v) for v in S[kind][ix])
        pdat[i] = lo + len(out)
        out += struct.pack('>5I', BASE + ofs[0], p['np'], BASE + ofs[1], p['nq'], BASE + ofs[2])
    at = lo + len(out)
    for x in S['insts']: out += struct.pack('>I3h3H3i', BASE + pdat[x['refs'][0]], *x['rec'])
    out += bytes(0x1B)
    if len(out) != size: raise ValueError(f'the header models changed size ({len(out)} bytes, the area has {size})')
    return bytes(out), at


# ------------------------------------------------------------------------------------------------ glTF
def s2g(v): return (-v[0] / 65536.0, -v[1] / 65536.0, v[2] / 65536.0)
def g2s(v): return [-round(v[0] * 65536), -round(v[1] * 65536), round(v[2] * 65536)]
def f32(x): return struct.unpack('<f', struct.pack('<f', x))[0]
lin = x8model.lin
colour_of = x8model.colour_of
UVS = ((0, 0), (1, 0), (1, 1), (0, 1))


def angle(raw): return (raw - 65536 if raw >= 32768 else raw) / 32768.0 * math.pi


def rot_matrix(ax, ay, az):
    """column-vector rotation for glTF: the transpose of mpd_render's row-vector rx(-ax) ry(-ay) rz(az)"""
    def rx(t): c, s = math.cos(t), math.sin(t); return [[1, 0, 0], [0, c, s], [0, -s, c]]
    def ry(t): c, s = math.cos(t), math.sin(t); return [[c, 0, -s], [0, 1, 0], [s, 0, c]]
    def rz(t): c, s = math.cos(t), math.sin(t); return [[c, s, 0], [-s, c, 0], [0, 0, 1]]
    mul = lambda A, B: [[sum(A[i][k] * B[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
    M = mul(mul(rx(-angle(ax)), ry(-angle(ay))), rz(angle(az)))
    return [[M[j][i] for j in range(3)] for i in range(3)]


def quat(R):
    t = R[0][0] + R[1][1] + R[2][2]
    if t > 0:
        s = math.sqrt(t + 1) * 2; w = s / 4; x = (R[2][1] - R[1][2]) / s; y = (R[0][2] - R[2][0]) / s; z = (R[1][0] - R[0][1]) / s
    elif R[0][0] > R[1][1] and R[0][0] > R[2][2]:
        s = math.sqrt(1 + R[0][0] - R[1][1] - R[2][2]) * 2; w = (R[2][1] - R[1][2]) / s; x = s / 4
        y = (R[0][1] + R[1][0]) / s; z = (R[0][2] + R[2][0]) / s
    elif R[1][1] > R[2][2]:
        s = math.sqrt(1 + R[1][1] - R[0][0] - R[2][2]) * 2; w = (R[0][2] - R[2][0]) / s; x = (R[0][1] + R[1][0]) / s
        y = s / 4; z = (R[1][2] + R[2][1]) / s
    else:
        s = math.sqrt(1 + R[2][2] - R[0][0] - R[1][1]) * 2; w = (R[1][0] - R[0][1]) / s; x = (R[0][2] + R[2][0]) / s
        y = (R[1][2] + R[2][1]) / s; z = s / 4
    return [x, y, z, w]


def quat_matrix(q):
    x, y, z, w = q
    return [[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
            [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
            [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]]


def angles_of(R):
    """the record's three angles back from a glTF rotation matrix"""
    M = [[R[j][i] for j in range(3)] for i in range(3)]            # row-vector form
    b = math.asin(max(-1.0, min(1.0, -M[0][2])))
    g = math.atan2(M[0][1], M[0][0]); a = math.atan2(M[1][2], M[2][2])
    raw = lambda t: round(t / math.pi * 32768) & 0xFFFF
    return [raw(-a), raw(-b), raw(g)]


def node_trs(rec):
    """the glTF translation, rotation and scale of an instance record [pos x3, angles x3, scale x3 (, tag, flags)]"""
    px, py, pz, ax, ay, az, sx, sy, sz = rec[:9]
    return [-px, -py, pz], quat(rot_matrix(ax, ay, az)), [sx / 65536.0, sy / 65536.0, sz / 65536.0]


def rec_of(t, r, s):
    return [-round(t[0]), -round(t[1]), round(t[2])] + angles_of(quat_matrix(r)) + [round(v * 65536) for v in s]


class MapConv:
    node_trs = staticmethod(lambda rec: node_trs(rec))
    rec_of = staticmethod(lambda t, r, s: rec_of(t, r, s))


MAP_CONV = MapConv()


def close(a, b, eps=1e-5): return all(abs(f32(x) - f32(y)) <= eps * max(1.0, abs(x)) for x, y in zip(a, b))


class Builder:
    """one glTF per map: materials by texture, a mesh per PDATA, the nodes"""
    def __init__(self, texfiles):
        self.g = gltf.Gltf('SF3Sync tools/data/mpdmodel.py')
        self.texfiles = texfiles                     # {(collection, texture id): png path relative to the map}
        self.mats, self.imgs = {}, {}
        self.kinds, self.kind_ix = [], {}
        self.mesh_of, self.pdata_at = {}, {}             # (set, PDATA) -> mesh; RAM address -> (set, PDATA)
        self.g.add('samplers', dict(magFilter=gltf.NEAREST, minFilter=gltf.NEAREST, wrapS=gltf.CLAMP, wrapT=gltf.CLAMP))

    def material(self, coll, tex, two):
        key = (coll, tex, two)
        if key not in self.mats:
            nm = ('flat' if tex is None else f'texture {tex}') + (' two-sided' if two else '')
            if coll and tex is not None: nm += f' ({coll})'
            m = dict(name=nm, pbrMetallicRoughness=dict(baseColorFactor=[1, 1, 1, 1], metallicFactor=0, roughnessFactor=1),
                     doubleSided=bool(two))
            path = self.texfiles.get((coll, tex)) if tex is not None else None
            if path:
                if path not in self.imgs:
                    self.imgs[path] = self.g.add('textures', dict(sampler=0, source=self.g.add('images', dict(uri=path))))
                m['pbrMetallicRoughness']['baseColorTexture'] = dict(index=self.imgs[path])
                m['alphaMode'] = 'MASK'; m['alphaCutoff'] = 0.5
            self.mats[key] = self.g.add('materials', m)
        return self.mats[key]

    def kind(self, kd):
        if kd not in self.kind_ix: self.kind_ix[kd] = len(self.kinds); self.kinds.append(kd)
        return self.kind_ix[kd]

    def mesh(self, name, coll, pts, polys, attrs):
        """-> (mesh index or None, the mesh's manifest part)"""
        g = self.g
        exact = all(round(f32(v / 65536.0) * 65536) == v for p in pts for v in p)
        prims, order = {}, []
        prim_s, shp_s, knd = [], [], []
        for qi, (q, a) in enumerate(zip(polys, attrs)):
            plane, sort, tex, mode, col, gour, dirr = a
            textured = (dirr & 0xF) == 2
            two = plane & 1
            mk = ('t', tex, two) if textured else ('f', None, two)
            kd = (plane, sort, mode, gour, dirr & ~0x30 & 0xFFFF if textured else dirr, col if textured else col & 0x8000,
                  -1 if textured else tex)
            knd.append(self.kind(kd))
            if mk not in prims:
                prims[mk] = dict(vix={}, vp=[], pos=[], uv=[], col=[], tris=[]); order.append(mk)
            pr = prims[mk]; prim_s.append(order.index(mk))
            c = q[3:]
            P = x8model.pattern(c); shp_s.append(x8model.shape_char(P))
            if textured:
                uv = [list(UVS[j]) for j in range(4)]
                if dirr & 0x10: uv = [[1 - u, v] for u, v in uv]
                if dirr & 0x20: uv = [[u, 1 - v] for u, v in uv]
                extra = [tuple(x) for x in uv]
            else:
                extra = [col] * 4

            def vert(j, uniq=False):
                key = (c[j], extra[j]) + ((qi, j) if uniq else ())
                v = pr['vix'].get(key)
                if v is None:
                    if c[j] >= len(pts): raise ValueError(f'{name}: polygon {qi} uses point {c[j]} of {len(pts)}')
                    v = pr['vix'][key] = len(pr['vp']); pr['vp'].append(c[j]); pr['pos'].append(s2g(pts[c[j]]))
                    if textured: pr['uv'].append(extra[j])
                    else: pr['col'].append(tuple(lin(col >> (5 * k) & 31) for k in range(3)))
                return v
            n = max(P) + 1
            if n == 4:
                vs = [vert(j) for j in range(4)]; pr['tris'] += [(vs[0], vs[1], vs[2]), (vs[0], vs[2], vs[3])]
            elif n == 3: pr['tris'].append(tuple(vert(P.index(x)) for x in range(3)))
            else: pr['tris'].append(tuple(vert(j, True) for j in range(3)))
        mesh = dict(name=name, primitives=[])
        vpoint = []
        for mk in order:
            pr = prims[mk]
            at = dict(POSITION=g.accessor(pr['pos'], 'VEC3', minmax=True, target=gltf.ARRAY_BUFFER))
            if mk[0] == 't': at['TEXCOORD_0'] = g.accessor(pr['uv'], 'VEC2', target=gltf.ARRAY_BUFFER)
            else: at['COLOR_0'] = g.accessor(pr['col'], 'VEC3', target=gltf.ARRAY_BUFFER)
            ix = g.accessor([v for t in pr['tris'] for v in t], 'SCALAR', gltf.UINT if len(pr['vp']) > 0xFFFF else gltf.USHORT,
                            target=gltf.ELEMENT_ARRAY_BUFFER)
            mesh['primitives'].append(dict(attributes=at, indices=ix, material=self.material(coll if mk[0] == 't' else None, mk[1], mk[2]), mode=4))
            vpoint.append(pr['vp'])
        used = {v for vp in vpoint for v in vp}
        spare = {str(i): p for i, p in enumerate(pts) if i not in used}
        if spare and not mesh['primitives'] and pts:
            mesh['primitives'].append(dict(attributes=dict(POSITION=g.accessor([s2g(p) for p in pts], 'VEC3', minmax=True)), mode=0))
            vpoint.append(list(range(len(pts)))); spare = {}
        mi = g.add('meshes', mesh) if mesh['primitives'] else None
        fn = b''.join(struct.pack('>3i', *q[:3]) for q in polys)
        man = dict(prim=''.join(KIND_CH[x] for x in prim_s) if len(order) <= len(KIND_CH) else prim_s,
                   shape=''.join(shp_s), kind=knd, fn=b64(fn) if fn else '', vpoint=vpoint, np=len(pts),
                   crc=f'{zlib.crc32(b"".join(struct.pack(">3i", *p) for p in pts)):08x}')
        if spare: man['spare'] = spare
        if not exact: man['points'] = b64(b''.join(struct.pack('>3i', *p) for p in pts))
        return mi, man

    def node(self, name, parent=None, **kw):
        nodes = self.g.j['nodes']; nodes.append(dict(name=name, **kw)); i = len(nodes) - 1
        if parent is None: self.g.j['scenes'][0]['nodes'].append(i)
        else: nodes[parent].setdefault('children', []).append(i)
        return i


def add_set(B, label, coll, S, conv=None):
    """a model set's meshes (one per PDATA, the first PDATA a table's source) and its instance nodes -> manifest part"""
    meshes, mans = [], []
    for i, p in enumerate(S['pdatas']):
        pts = S['pts'][p['pts']] if p['pts'] is not None else []
        polys = S['polys'][p['polys']] if p['polys'] is not None else []
        attrs = S['attrs'][p['attrs']] if p['attrs'] is not None else []
        pts, polys, attrs = pts[:p['np']], polys[:p['nq']], attrs[:p['nq']]
        mi, man = B.mesh(f'{label} pdata {i}', coll, pts, polys, attrs)
        meshes.append(mi); mans.append(man); B.mesh_of[(label, i)] = mi
    root = B.node(label)
    insts = []
    for n, x in enumerate(S['insts']):
        t, r, s = (conv or MAP_CONV).node_trs(x['rec'])
        kw = dict(translation=t, rotation=r, scale=s)
        r0 = x['refs'][0]
        mi = B.mesh_of.get(tuple(r0)) if isinstance(r0, list) else meshes[r0] if r0 is not None else None
        if mi is not None: kw['mesh'] = mi
        if len(x['rec']) > 9: kw['extras'] = dict(tag=x['rec'][9], flags=x['rec'][10])
        B.node(f'{label} inst {n}', root, **kw)
        e = dict(rec=x['rec'][:9])
        if len(set(x['refs'])) > 1: e['refs'] = x['refs']
        else: e['pd'] = x['refs'][0]
        insts.append(e)
    return dict(pdatas=mans, insts=insts)


def tables_of(S):
    """the PDATAs' table references (which PDATA writes which table) for the manifest"""
    return [[p['pts'], p['np'], p['polys'], p['nq'], p['attrs']] for p in S['pdatas']]


# ------------------------------------------------------------------------------------------------ extraction
def texture_files(m):
    """{(collection, id): 'textures/<chunk>_<id>.png'}; collections: '' primary (6-10), 'c10', 'c11', 'c12', 'c13', 'c21'"""
    out = {}
    for k, e in enumerate(m['chunks']):
        if e.get('kind') != 'textures': continue
        for tid, w, h, bpp in e['textures']:
            for coll in ([''] if 6 <= k <= 10 else []) + [f'c{k}']:
                out.setdefault((coll, tid), f'textures/{k:02d}_{tid:03d}.png')
    return out


def collection_of(tag, k, m):
    """which textures a model chunk's polygons use"""
    if tag == 'S1' and k == 19: return 'c10'
    if tag != 'S1' and k == 1 and len(m['chunks']) > 21 and m['chunks'][21].get('kind') == 'textures' and \
            m['chunks'][20].get('kind') in ('raw', 'models') and m['chunks'][20].get('size') != 0xCF00: return 'c21'
    return ''


def chunk_kind(tag, k, c, fl):
    return None                                   # decided by extract_models (needs the whole map)


def extract_models(tag, name, b, m, mdir, st, holes):
    """the map's model chunks (kept 'raw' by mpd.read_map so far) and header models -> glTF + manifest"""
    base = name[:-4]
    B = Builder(texture_files(m))
    sets = {}
    for k, e in enumerate(m['chunks']):
        if k not in (1, 19, 20) or e.get('kind') != 'raw': continue
        path = os.path.join(mdir, e['file'])
        with open(path, 'rb') as f: c = f.read()
        fo = 0x2100 + sum((x.get('size', 0) + 3) & ~3 for x in m['chunks'][:k])
        ram = chunk_ram(k, c, fo)
        if ram is None: continue
        if ram != HIGH and ram != BASE + 0x2100:          # a chunk built for chunk 1's place (MOVSEL, OPPREM)
            try: parse_chunk(c, ram, B.pdata_at)
            except ValueError: ram = BASE + 0x2100
        try:
            S, lay = parse_chunk(c, ram, B.pdata_at)
            back = chunk_bytes(S, lay, ram, {v: k for k, v in B.pdata_at.items()})
            own = {nm: ram + o for nm, o in LAST_OFFS.items() if nm.startswith('pdata')}
        except (ValueError, struct.error, IndexError) as ex:
            st['notes'].append(f'{name} chunk {k}: not read as models ({ex})'); continue
        if back != c:
            st['notes'].append(f'{name} chunk {k}: the model layout does not rebuild; kept as it is'); continue
        coll = collection_of(tag, k, m)
        for nm, a in own.items(): B.pdata_at[a] = (f'chunk {k:02d}', int(nm[5:]))
        try: part = add_set(B, f'chunk {k:02d}', coll, S)
        except (ValueError, IndexError) as ex:
            st['notes'].append(f'{name} chunk {k}: models not in glTF ({ex})'); continue
        os.remove(path)
        try: os.rmdir(os.path.dirname(path))
        except OSError: pass
        st['raw chunks'] -= 1
        ne = dict(kind='models', size=e['size'], ram='high' if ram == HIGH else 'low' if ram == BASE + fo else ram, coll=coll, pad=S['pad'],
                  tables=tables_of(S), layout=lay, **part)
        if S['walls']:
            W = S['walls']
            common.write_csv(os.path.join(mdir, f'wall_points_{k:02d}.csv'), POINT_COLS,
                             [dict(point=i, x=x, z=z) for i, (x, z) in enumerate(W['points'])])
            common.write_csv(os.path.join(mdir, f'walls_{k:02d}.csv'), WALL_COLS,
                             [dict(line=i, p1=l[0], p2=l[1], angle=l[2], unknown=l[3], flag=l[4]) for i, l in enumerate(W['lines'])])
            ne['walls'] = dict(blocks=W['blocks'], lists=W['lists'], crc=walls_crc(W['points'], W['lines']))
            if W['null']: ne['walls']['null'] = W['null']
            st['walls'] += len(W['lines'])
        m['chunks'][k] = ne
        st['model chunks'] += 1; st['instances'] += len(S['insts']); st['pdatas'] += len(S['pdatas'])
        st['polygons'] += sum(p['nq'] for p in S['pdatas'])
    # the header's models
    hp = struct.unpack_from('>I', b, 0)[0] - BASE
    h = m.get('header') or (struct.unpack_from('>I', b, hp)[0] - BASE)
    heads = []
    for label, off in HEAD_SETS:
        if tag == 'S1' and off == 0x2C and False: continue
        p = struct.unpack_from('>I', b, h + off)[0]
        if not (BASE <= p < BASE + 0x2000): continue
        try:
            S, (lo, hi) = parse_head(b, p - BASE)
            data, at = head_bytes(S, lo, hi - lo)
        except (ValueError, struct.error, IndexError) as ex:
            st['notes'].append(f'{name} {label} models: kept in the header area ({ex})'); continue
        if data != b[lo:hi] or at != p - BASE:
            st['notes'].append(f'{name} {label} models: another layout; kept in the header area'); continue
        coll = {'chest': 'c11', 'locked chest': 'c12', 'barrel': 'c13'}[label]
        try: part = add_set(B, label, coll, S)
        except (ValueError, IndexError) as ex:
            st['notes'].append(f'{name} {label} models: not in glTF ({ex})'); continue
        heads.append(dict(set=label, at=lo, size=hi - lo, coll=coll, tables=tables_of(S), **part))
        holes.append((lo, hi - lo)); holes.append((h + off, 4))
        st['head models'] += 1
    if heads: m['head_models'] = heads
    if os.path.exists(os.path.join(mdir, 'tiles.csv')):
        add_surface(B, common.read_csv(os.path.join(mdir, 'tiles.csv'))[1],
                    common.read_csv(os.path.join(mdir, 'vertices.csv'))[1], tag in ('S3', 'PD'))
    if B.g.j['meshes'] or heads:
        m['gltf'] = f'{base}.gltf'
        m['kinds'] = [list(k) for k in B.kinds]
        B.g.save(os.path.join(mdir, f'{base}.gltf'))


def add_surface(B, tiles, verts, rot_ok):
    """the surface tiles as a mesh to look at ('surface (view only)': tiles.csv and vertices.csv are its source, the
    writer does not read it): a quad per tile at its vertices' heights (1/16 cell = 2 units), its texture rotated
    (1 = 90 degrees counter-clockwise, 2, 3) then flipped as the engine draws it"""
    hv = {(int(r['x']), int(r['z'])): int(r['height']) * 2.0 for r in verts}
    prims = collections.defaultdict(lambda: dict(pos=[], uv=[], tris=[]))
    for r in tiles:
        t = int(r['texture'])
        if t == 0xFF: continue
        x, z = int(r['x']), int(r['z'])
        pr = prims[t]; base = len(pr['pos'])
        corners = [(x, z + 1), (x + 1, z + 1), (x + 1, z), (x, z)]            # TL TR BR BL: texture A B C D
        for k, (cx, cz) in enumerate(corners):
            u, v = UVS[k]
            if int(r['flip_h']): u = 1 - u
            if int(r['flip_v']): v = 1 - v
            for _ in range(int(r['rotation']) if rot_ok else 0): u, v = 1 - v, u
            pr['pos'].append((cx * 32.0, hv[cx, cz], -cz * 32.0)); pr['uv'].append((u, v))
        pr['tris'] += [(base, base + 2, base + 1), (base, base + 3, base + 2)]
    if not prims: return
    g = B.g
    mesh = dict(name='surface', primitives=[])
    for t in sorted(prims):
        pr = prims[t]
        mesh['primitives'].append(dict(attributes=dict(POSITION=g.accessor(pr['pos'], 'VEC3', minmax=True, target=gltf.ARRAY_BUFFER),
                                                       TEXCOORD_0=g.accessor(pr['uv'], 'VEC2', target=gltf.ARRAY_BUFFER)),
                                       indices=g.accessor([v for tr in pr['tris'] for v in tr], 'SCALAR', gltf.USHORT,
                                                          target=gltf.ELEMENT_ARRAY_BUFFER),
                                       material=B.material('', t, 0), mode=4))
    B.node('surface (view only)', mesh=g.add('meshes', mesh))


def walls_crc(points, lines):
    return f'{zlib.crc32(repr((points, lines)).encode()):08x}'


# ------------------------------------------------------------------------------------------------ reading back
NODE = re.compile(r'^(.*) inst (\d+)$')
MESH = re.compile(r'^(.*) pdata (\d+)$')


class Read:
    def __init__(self, path):
        self.g, self.bufs = gltf.load(path)
        j = self.g
        self.mesh_ix = {}
        for i, me in enumerate(j.get('meshes', [])):
            mm = MESH.match(me.get('name', ''))
            if mm: self.mesh_ix[(mm.group(1), int(mm.group(2)))] = i
        self.nodes = {}
        for n in j.get('nodes', []):
            mm = NODE.match(n.get('name', ''))
            if mm: self.nodes[(mm.group(1), int(mm.group(2)))] = n

    def prims(self, mi):
        """[(material name, {attribute: rows}, triangles)]"""
        if mi is None: return []
        j = self.g; out = []
        for pr in j['meshes'][mi]['primitives']:
            mat = j['materials'][pr['material']].get('name', '') if 'material' in pr else ''
            at = {k: gltf.values(j, self.bufs, v) for k, v in pr['attributes'].items()}
            mode = pr.get('mode', 4)
            if mode == 0: out.append((None, at, [])); continue
            if mode != 4: raise ValueError(f'mesh {mi}: primitive mode {mode} (triangles only)')
            ix = gltf.scalars(j, self.bufs, pr['indices']) if 'indices' in pr else list(range(len(at['POSITION'])))
            ix = [int(v) for v in ix]
            out.append((mat, at, [tuple(ix[k:k + 3]) for k in range(0, len(ix) - 2, 3)]))
        return out


MAT = re.compile(r'^(flat|texture (\d+))( two-sided)?')


def mat_key(name):
    mm = MAT.match(name or '')
    if not mm: return None
    return (None if mm.group(1) == 'flat' else int(mm.group(2)), 1 if mm.group(3) else 0)


def mesh_exact(prims, pm, kinds):
    """the PDATA's points, polygons, attributes from the glTF primitives and the manifest's maps"""
    prim = [KIND_CH.index(ch) for ch in pm['prim']] if isinstance(pm['prim'], str) else pm['prim']
    if len(prims) != len(pm['vpoint']): raise ValueError('primitives changed')
    for (mat, at, tris), vp in zip(prims, pm['vpoint']):
        if len(at['POSITION']) != len(vp): raise ValueError('vertices changed')
    np_ = pm['np']
    pts = [None] * np_
    for k, p in (pm.get('spare') or {}).items(): pts[int(k)] = list(p)
    nxt = collections.Counter()
    polys, attrs = [], []
    fn = unb64(pm['fn']) if pm['fn'] else b''
    for qi, (pi, sch) in enumerate(zip(prim, pm['shape'])):
        mat, at, tris = prims[pi]; vp = pm['vpoint'][pi]
        mk = mat_key(mat)
        if mk is None: raise ValueError(f'material {mat!r}')
        P = x8model.shape_of(sch); n = max(P) + 1; t = nxt[pi]
        if n == 4:
            t0, t1 = tris[t], tris[t + 1]; nxt[pi] += 2
            if t1[0] != t0[0] or t1[1] != t0[2]: raise ValueError('a quad\'s triangles changed')
            cv = [t0[0], t0[1], t0[2], t1[2]]
        elif n == 3:
            t0 = tris[t]; nxt[pi] += 1; cv = [t0[P[j]] for j in range(4)]
        else:
            t0 = tris[t]; nxt[pi] += 1; cv = [t0[0], t0[1], t0[2], t0[P.index(P[3])]]
        for v in set(cv):
            i = vp[v]
            if pts[i] is None: pts[i] = g2s(at['POSITION'][v])
        plane, sort, mode, gour, drest, col, tex0 = kinds[pm['kind'][qi]]
        if mk[0] is not None:
            u, v_ = at['TEXCOORD_0'][cv[0]]
            flips = (0x10 if round(u) == 1 else 0) | (0x20 if round(v_) == 1 else 0)
            attrs.append([plane, sort, mk[0], mode, col, gour, drest | flips])
        else:
            attrs.append([plane, sort, tex0, mode, colour_of(at['COLOR_0'][cv[0]]) & 0x7FFF | col, gour, drest])
        polys.append(list(struct.unpack_from('>3i', fn, 12 * qi)) + [vp[v] for v in cv])
    for pi, (mat, at, tris) in enumerate(prims):
        if mat is not None and nxt[pi] != len(tris): raise ValueError('triangles added or removed')
    if any(p is None for p in pts): raise ValueError('a point no polygon uses')
    if 'points' in pm:
        orig = [list(struct.unpack_from('>3i', unb64(pm['points']), 12 * i)) for i in range(np_)]
        pts = [o if all(abs(a - b) <= 2 ** -8 * 65536 for a, b in zip(o, p)) else p for o, p in zip(orig, pts)]
    crc = f'{zlib.crc32(b"".join(struct.pack(">3i", *p) for p in pts)):08x}'
    if crc != pm['crc']:
        polys = [list(x8model.face_normal(pts, q[3:])) + q[3:] for q in polys]
    return pts, polys, attrs


def mesh_rebuilt(prims, pm, kinds):
    """a PDATA from triangles alone (an edited mesh): points merged by position, two triangles sharing the first
    corner and the diagonal a quad again; attributes the mesh's commonest of its kind (or the usual ones)"""
    knd = pm['kind'] if pm else []
    common_t = collections.Counter(k for k in knd if kinds[k][4] & 0xF == 2)
    common_f = collections.Counter(k for k in knd if kinds[k][4] & 0xF != 2)
    pidx, pts, polys, attrs = {}, [], [], []
    for mat, at, tris in prims:
        mk = mat_key(mat)
        if mk is None: continue
        vmap = []
        for v, ps in enumerate(at['POSITION']):
            pt = tuple(g2s(ps))
            if pt not in pidx: pidx[pt] = len(pts); pts.append(list(pt))
            vmap.append(pidx[pt])
        textured = mk[0] is not None
        cm = common_t if textured else common_f
        kd = kinds[cm.most_common(1)[0][0]] if cm else ((0, 0x04 | 0x80, 0x0C8, 0, 2, 0, -1) if textured else (0, 0x80, 0x0C0, 0, 4, -1, 0))
        plane, sort, mode, gour, drest, col, tex0 = kd
        plane = (plane & ~1) | mk[1]
        t = 0
        while t < len(tris):
            t0 = tris[t]
            if t + 1 < len(tris) and tris[t + 1][0] == t0[0] and tris[t + 1][1] == t0[2]:
                cv = [t0[0], t0[1], t0[2], tris[t + 1][2]]; t += 2
            else:
                cv = [t0[0], t0[1], t0[2], t0[2]]; t += 1
            if textured:
                u, v_ = at['TEXCOORD_0'][cv[0]] if 'TEXCOORD_0' in at else (0, 0)
                flips = (0x10 if round(u) == 1 else 0) | (0x20 if round(v_) == 1 else 0)
                attrs.append([plane, sort, mk[0], mode, col if col >= 0 else 0, gour, drest | flips])
            else:
                c0 = colour_of(at['COLOR_0'][cv[0]]) & 0x7FFF | (col if col >= 0 else 0x8000) if 'COLOR_0' in at else 0xFFFF
                attrs.append([plane, sort, tex0 if tex0 >= 0 else 0, mode, c0, gour, drest])
            polys.append([vmap[v] for v in cv])
    polys = [list(x8model.face_normal(pts, q)) + q for q in polys]
    return pts, polys, attrs


def read_set(R, label, part, tables, kinds, notes, conv=None):
    """a model set's structure from the glTF (and the manifest)"""
    S = dict(pdatas=[], pts=[], polys=[], attrs=[], insts=[])
    ntab = {k: 1 + max([t[i] for t in tables if t[i] is not None], default=-1) for k, i in (('pts', 0), ('polys', 2), ('attrs', 4))}
    for kind in ('pts', 'polys', 'attrs'): S[kind] = [None] * ntab[kind]
    src = {}
    for i, (tp, np_, tq, nq, ta) in enumerate(tables):
        for kind, ix, n in (('pts', tp, np_), ('polys', tq, nq), ('attrs', ta, nq)):
            if ix is not None and (kind, ix) not in src or ix is not None and n > tables[src[kind, ix]][{'pts': 1, 'polys': 3, 'attrs': 3}[kind]]:
                src[kind, ix] = i
    for i, (tp, np_, tq, nq, ta) in enumerate(tables):
        pm = part['pdatas'][i]
        mi = R.mesh_ix.get((label, i))
        prims = R.prims(mi)
        try: pts, polys, attrs = mesh_exact(prims, pm, kinds)
        except (ValueError, IndexError, KeyError, TypeError):
            pts, polys, attrs = mesh_rebuilt(prims, pm, kinds); notes.append(f'{label} pdata {i} rebuilt from its triangles')
            np_, nq = len(pts), len(polys)
        S['pdatas'].append(dict(pts=tp, np=np_, polys=tq, nq=nq, attrs=ta))
        for kind, ix, data in (('pts', tp, pts), ('polys', tq, polys), ('attrs', ta, attrs)):
            if ix is not None and src[kind, ix] == i: S[kind][ix] = data
    for kind in ('pts', 'polys', 'attrs'):
        S[kind] = [t if t is not None else [] for t in S[kind]]
    mesh_pd = {v: (k[1] if k[0] == label else list(k)) for k, v in R.mesh_ix.items()}
    nref = len(part['insts'][0].get('refs', [0] * 8)) if label in dict(HEAD_SETS) and False else (1 if label in dict(HEAD_SETS) else 8)
    extra = sorted(n for (lb, n) in R.nodes if lb == label and n >= len(part['insts']))
    for n, e in enumerate(part['insts'] + [None] * len(extra)):
        if e is None:                                  # a node added in the glTF: a new instance
            n = extra[n - len(part['insts'])]; node = R.nodes[(label, n)]
            if node.get('mesh') not in mesh_pd: notes.append(f'{label} inst {n}: no PDATA mesh, left out'); continue
            e = dict(pd=mesh_pd[node['mesh']], rec=[0] * 9, new=True)
        node = R.nodes.get((label, n))
        if node is None:
            notes.append(f'{label} inst {n} deleted'); continue
        refs = list(e['refs']) if 'refs' in e else [e['pd']] * nref
        rec = list(e['rec'])
        if node is not None:
            conv = conv or MAP_CONV
            t, r, s = conv.node_trs(rec)
            nt, nr, ns = node.get('translation', [0, 0, 0]), node.get('rotation', [0, 0, 0, 1]), node.get('scale', [1, 1, 1])
            if not (close(t, nt) and close(r, nr, 1e-4) and close(s, ns)):
                rec = conv.rec_of(nt, nr, ns); notes.append(f'{label} inst {n} moved')
            x = node.get('extras') or {}
            mesh = node.get('mesh')
            if mesh is not None and mesh in mesh_pd and refs[0] is not None and mesh_pd[mesh] != refs[0]:
                old = refs[0]; refs = [mesh_pd[mesh] if r_ == old else r_ for r_ in refs]
        else:
            x = {}
        S['insts'].append(dict(refs=refs, rec=rec + [x.get('tag', 0), x.get('flags', 0)]))
    return S


def read_walls(mdir, k, e):
    pts = [[common.number(r['x']), common.number(r['z'])] for r in common.read_csv(os.path.join(mdir, f'wall_points_{k:02d}.csv'))[1]]
    lines = [[common.number(r[c]) for c in ('p1', 'p2', 'angle', 'unknown', 'flag')]
             for r in common.read_csv(os.path.join(mdir, f'walls_{k:02d}.csv'))[1]]
    W = e['walls']
    if walls_crc(pts, lines) == W['crc']:
        return dict(points=pts, lines=lines, blocks=W['blocks'], lists=W['lists'], null=W.get('null', []))
    lists = [[i for i, l in enumerate(lines) if block_checks(pts, l, bx, bz)] for bz in range(16) for bx in range(16)]
    uniq = []
    for l in lists:
        if l not in uniq: uniq.append(l)
    return dict(points=pts, lines=lines, blocks=[uniq.index(l) for l in lists], lists=uniq)


def block_checks(pts, line, bx, bz, pad=63):
    """whether the 128-unit square (bx, bz) checks a wall (sf3tools' rule: the square widened by 63, the segment
    inside it or crossing an edge)"""
    (x1, z1), (x2, z2) = pts[line[0]], pts[line[1]]
    lo_x, hi_x, lo_z, hi_z = bx * 128 - pad, bx * 128 + 128 + pad, bz * 128 - pad, bz * 128 + 128 + pad
    if x1 == x2 and x1 % 128 == 64: hi_x += 1
    if z1 == z2 and z1 % 128 == 64: hi_z += 1
    if x1 < lo_x and x2 < lo_x or x1 > hi_x and x2 > hi_x or z1 < lo_z and z2 < lo_z or z1 > hi_z and z2 > hi_z: return False
    inside = lambda x, z: lo_x <= x <= hi_x and lo_z <= z <= hi_z
    if inside(x1, z1) or inside(x2, z2): return True
    def orient(a, b, c):
        v = (b[1] - a[1]) * (c[0] - b[0]) - (b[0] - a[0]) * (c[1] - b[1])
        return 0 if v == 0 else 1 if v > 0 else 2
    def on(a, b, c): return min(a[0], c[0]) <= b[0] <= max(a[0], c[0]) and min(a[1], c[1]) <= b[1] <= max(a[1], c[1])
    p, q = (x1, z1), (x2, z2)
    sq = [(lo_x, lo_z), (hi_x, lo_z), (hi_x, hi_z), (lo_x, hi_z)]
    for k in range(4):
        r, s = sq[k], sq[(k + 1) % 4]
        o1, o2, o3, o4 = orient(p, q, r), orient(p, q, s), orient(r, s, p), orient(r, s, q)
        if o1 != o2 and o3 != o4: return True
        if o1 == 0 and on(p, r, q) or o2 == 0 and on(p, s, q) or o3 == 0 and on(r, p, s) or o4 == 0 and on(r, q, s): return True
    return False


_READ = {}


def reader(m, mdir):
    p = os.path.join(mdir, m['gltf'])
    key = (p, os.path.getmtime(p), os.path.getsize(p))
    if key not in _READ: _READ.clear(); _READ[key] = Read(p)
    return _READ[key]


def build_chunk(m, k, e, mdir, head):
    R = reader(m, mdir)
    notes = []
    S = read_set(R, f'chunk {k:02d}', e, e['tables'], [tuple(x) for x in m['kinds']], notes)
    S['pad'] = e['pad']
    S['walls'] = read_walls(mdir, k, e) if 'walls' in e else None
    fo = 0x2100 + sum((x.get('size', 0) + 3) & ~3 for x in m['chunks'][:k])
    ram = HIGH if e['ram'] == 'high' else BASE + fo if e['ram'] == 'low' else e['ram']
    ext = _BUILT.setdefault(id(m), {})
    out = chunk_bytes(S, e['layout'], ram, ext)
    for nm, o in LAST_OFFS.items():
        if nm.startswith('pdata'): ext[(f'chunk {k:02d}', int(nm[5:]))] = ram + o
    return out


_BUILT = {}


def build_head_models(m, mdir, head):
    if not m.get('head_models'): return
    R = reader(m, mdir)
    L_off = dict(HEAD_SETS)
    for hm in m['head_models']:
        S = read_set(R, hm['set'], hm, hm['tables'], [tuple(x) for x in m['kinds']], [])
        for x in S['insts']: x['rec'] = x['rec'][:9]
        data, at = head_bytes(S, hm['at'], hm['size'])
        head[hm['at']:hm['at'] + len(data)] = data
        struct.pack_into('>I', head, m['header'] + L_off[hm['set']], BASE + at)
