"""Combat model meshes and animations (X8PC chunks 2, 3 and 4 on; docs/DATA_FORMATS.md §6d): the chunks decoded, a glTF
2.0 file per model (tools/data/gltf.py) with what glTF cannot say kept in the model's manifest, and the writers that
rebuild every chunk byte for byte. tools/data/models.py calls this for every container.

The mesh chunk (chunk 2). {u32 list table, u32 hierarchy}; the list table: u32 offsets of the part lists, -1 ended
(list 0 the body, list 1 the weapon, lists 2-3 on a few fighters' models: sf3tools, a monk's unarmed arm); a part
list: 24-byte records {points,
count, polygons, count, attributes, vertex normals} ended by -1. Points 16.16 x, y, z (y down, the model facing -z);
vertex normals 3 x s16 (1.0 = 4096); polygons 20 bytes {16.16 face normal, 4 u16 corners} (a triangle repeats a
corner); attributes 12 bytes {u8 flag (1 two-sided), u8 sort and options (bit 2 texture, 3 lit, 6 near clip, 7
Gouraud, bits 0-1 the sort point), u16 texture, u16 VDP1 mode, u16 colour (bit 15 + 15-bit BGR), u16 Gouraud table,
u16 direction (low nibble 2 textured, 4 flat; 0x10 / 0x20 flip the texture)}. The pieces lie in the order: header,
list table, per part points, normals, polygons, attributes, the part lists, the hierarchy. The hierarchy: 0xFD a bone
(push), 0xFE its end (the last one ends the root), 0x00 the next body part, 0x80 the next as an alternate (hidden at
rest), 0x01-0x7F a marker at the next 4-byte boundary: 3 words (16.16 position), 0x30 (the weapon mount) and 0x81 10
words (position, quaternion x y z w, scale; most mounts (0, 0, 0, 1) and 1.0, a few turn or scale the weapon).

The animation chunk (chunk 3). {16.16 centre x 3, half size x 3, u32 keyframe table}; from +0x1C 12-byte
definitions {u16 start frame (| 0x1000: loaded on demand), u16 frames, u16 id, u16 distance, u32 commands} ended by
0xFFFF; per definition its commands {u16 frame, u16 command} ended by 0xFFFF; per bone its keys: frame lists (u16)
for position, rotation, scale, then position x, y, z (16.16), rotation x, y, z, w (s16, 1.0 = 16384; 16.16 in two
early files), scale x, y, z (16.16); the keyframe table: per bone 64 bytes {3 counts, 3 frame lists, 3 position, 4
rotation, 3 scale arrays}, -1 ended. The keys of all resident definitions share one timeline (each definition a window
of it). Chunks 4 on: one per definition flagged 0x1000, in order: the same keyframe area (u32 table offset first) as
16-bit words packed by X014 0x06099D24's scheme ({u32 words, u32 bit stream offset from +4}, literals from +8, two
channels in turn, each sample a zigzag delta from the channel's prediction (2 x last - the one before), a literal or,
after a small one (< 0x249), a code in the bit stream: n ones, a zero, 3n bits + (8^n - 1) / 7).

glTF (Y up, facing +Z: Saturn x, -y, -z): a node per bone ('<seq> bone <n>'), body part ('<seq> part <n>'; an
alternate: '... alternate'), marker ('<seq> marker 0x30'); the weapon's parts ('list1 part <n>') under the weapon
mount; a mesh per part, a primitive per material (flat / textured, one- / two-sided); textured polygons map their
whole texture on the container's sheet (textures/<FILE>_<n>.png), flat ones carry their colour as COLOR_0. One
animation per definition ('<index> <name>', 30 frames a second, times from the definition's start). In the manifest:
which corners repeat, the polygons' order across the materials, the sort, VDP1 mode and option bits, the face
normals, which glTF vertex is which point, the chunks' gaps off the fill rule, the packer's choices."""
import struct, zlib, hashlib, re, math, collections
import gltf

FPS = 30
ANIM_NAMES = {0x00: 'Idle', 0x10: 'Hurt', 0x20: 'Block', 0x30: 'Attack close', 0x40: 'Magic', 0x50: 'Item',
              0x60: 'Attack at range', 0x70: 'Counter', 0x80: 'Special 1', 0x90: 'Special 2', 0xA0: 'Special 3',
              0xE0: 'Death', 0xF0: 'Weapon special', 0xF1: 'Extra'}
ANIM_IDS = {v.lower(): k for k, v in ANIM_NAMES.items()}
# sf3tools' names for the animation commands (PCAnimationCmdType); 0xFFnn plays sound effect nn
COMMANDS = {0x00: 'hold start', 0x01: 'hold end', 0x02: 'weapon swoosh on', 0x03: 'weapon swoosh off',
            0x04: 'special freeze start', 0x05: 'special freeze end', 0x06: 'hit', 0x07: 'dust poof', 0x08: 'stop if dead',
            0x0A: 'unused hold', 0x16: 'shield on', 0x17: 'shield off', 0x18: 'glowing eyes on', 0x19: 'glowing eyes off',
            0x1A: 'hand impact on', 0x1B: 'hand impact off', 0x1C: 'muzzle flash on', 0x1D: 'muzzle flash off'}
MATERIALS = ('flat', 'flat two-sided', 'textured', 'textured two-sided')
CH = ('pos', 'rot', 'scale')
_PATTERNS = []


def _patterns():
    """the 15 ways 4 corners can repeat, as first-occurrence tuples ((0,1,2,3) a quad); shape letters a-o"""
    if not _PATTERNS:
        def rec(p, m):
            if len(p) == 4: _PATTERNS.append(tuple(p)); return
            for v in range(m + 2): rec(p + [v], max(m, v))
        rec([0], 0)
        _PATTERNS.sort(key=lambda p: (-max(p), p))
    return _PATTERNS


def pattern(c):
    seen = {}
    return tuple(seen.setdefault(v, len(seen)) for v in c)


def shape_char(p): return 'abcdefghijklmno'[_patterns().index(p)]
def shape_of(ch): return _patterns()['abcdefghijklmno'.index(ch)]


KIND_CH = '0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'
u32 = lambda b, o: struct.unpack_from('>I', b, o)[0]
u16 = lambda b, o: struct.unpack_from('>H', b, o)[0]


# ------------------------------------------------------------------------------------------------ layouts
def find_gaps(b, places, aligns):
    """places [(offset, length)] in file order -> ({piece: bytes before it, where they are not the zero fill to the
    piece's alignment}, end of the last piece); ValueError when pieces overlap or go backwards"""
    gaps, pos = {}, 0
    for i, ((o, n), al) in enumerate(zip(places, aligns)):
        if o < pos: raise ValueError(f'piece {i} at {o:#x} before the end of the one before ({pos:#x})')
        if o - pos != (-pos) % al or any(b[pos:o]): gaps[i] = bytes(b[pos:o])
        pos = o + n
    return gaps, pos


def lay(sizes, aligns, gaps, pos=0):
    """the offsets the pieces get: the zero fill to each one's alignment, or its stored gap"""
    offs = []
    for i, (n, al) in enumerate(zip(sizes, aligns)):
        g = gaps.get(i)
        pos += len(g) if g is not None else (-pos) % al
        offs.append(pos); pos += n
    return offs, pos


def assemble(datas, offs, gaps, total):
    out = bytearray(total)
    for i, (d, o) in enumerate(zip(datas, offs)):
        g = gaps.get(i)
        if g: out[o - len(g):o] = g
        out[o:o + len(d)] = d
    return out


def gaps_json(g): return {str(k): v.hex() for k, v in g.items()}
def gaps_load(g): return {int(k): bytes.fromhex(v) for k, v in (g or {}).items()}


# ------------------------------------------------------------------------------------------------ the mesh chunk
def stream_read(b, o):
    toks, depth = [], 0
    while True:
        if o >= len(b): raise ValueError('the hierarchy runs past the chunk')
        c = b[o]; o += 1
        if c == 0xFD: toks.append(('push',)); depth += 1
        elif c == 0xFE:
            toks.append(('pop',)); depth -= 1
            if depth < 0: return toks, o
        elif c in (0x00, 0x80): toks.append(('part', c))
        else:
            a = (o + 3) & ~3
            if any(b[o:a]): raise ValueError('a marker\'s fill is not zero')
            n = 10 if c in (0x30, 0x81) else 3
            toks.append(('marker', c, list(struct.unpack_from(f'>{n}i', b, a)))); o = a + 4 * n


def stream_write(toks, at):
    out = bytearray()
    for t in toks:
        if t[0] == 'push': out.append(0xFD)
        elif t[0] == 'pop': out.append(0xFE)
        elif t[0] == 'part': out.append(t[1])
        else:
            out.append(t[1]); out += bytes(-(at + len(out)) % 4)
            out += struct.pack(f'>{len(t[2])}i', *t[2])
    return bytes(out)


def mesh_read(b):
    """the mesh chunk -> {lists: [[part]], stream, gaps, tail}; part: {points, normals, polys: (nx, ny, nz, c0..c3),
    attrs: (flag, sort, texno, atrb, colno, gstb, dir)}"""
    lo, rig = u32(b, 0), u32(b, 4)
    if lo != 8: raise ValueError(f'list table at {lo:#x}')
    at = []; o = lo
    while u32(b, o) != 0xFFFFFFFF: at.append(u32(b, o)); o += 4
    places, aligns = [(0, 8), (lo, o + 4 - lo)], [4, 4]
    lists, recs = [], []
    for L in at:
        o = L; rs = []
        while u32(b, o) != 0xFFFFFFFF: rs.append(struct.unpack_from('>6I', b, o)); o += 24
        recs.append(rs)
    for rs in recs:
        parts = []
        for pt, npt, pl, npl, ab, vn in rs:
            parts.append(dict(points=[struct.unpack_from('>3i', b, pt + 12 * k) for k in range(npt)],
                              normals=[struct.unpack_from('>3h', b, vn + 6 * k) for k in range(npt)],
                              polys=[struct.unpack_from('>3i4H', b, pl + 20 * k) for k in range(npl)],
                              attrs=[struct.unpack_from('>BBHHHHH', b, ab + 12 * k) for k in range(npl)]))
            places += [(pt, 12 * npt), (vn, 6 * npt), (pl, 20 * npl), (ab, 12 * npl)]; aligns += [4, 4, 4, 4]
        lists.append(parts)
    for L, rs in zip(at, recs): places.append((L, 24 * len(rs) + 4)); aligns.append(4)
    toks, send = stream_read(b, rig)
    places.append((rig, send - rig)); aligns.append(1)
    gaps, end = find_gaps(b, places, aligns)
    tail = b[end:]
    return dict(lists=lists, stream=toks, gaps=gaps, tail=None if tail == bytes(-end % 4) else tail)


def mesh_write(M):
    lists, gaps = M['lists'], M.get('gaps') or {}
    sizes, aligns = [8, 4 * (len(lists) + 1)], [4, 4]
    for parts in lists:
        for p in parts:
            n, q = len(p['points']), len(p['polys'])
            sizes += [12 * n, 6 * n, 20 * q, 12 * q]; aligns += [4, 4, 4, 4]
    for parts in lists: sizes.append(24 * len(parts) + 4); aligns.append(4)
    offs, end = lay(sizes, aligns, gaps)
    hi = len(sizes)
    hat = end + len(gaps[hi]) if hi in gaps else end
    hs = stream_write(M['stream'], hat)
    offs.append(hat); end = hat + len(hs)
    lofs = offs[2 + 4 * sum(len(p) for p in lists):hi]
    datas = [struct.pack('>II', offs[1], hat), struct.pack(f'>{len(lists) + 1}I', *lofs, 0xFFFFFFFF)]
    k = 2; recs = []
    for parts in lists:
        rs = []
        for p in parts:
            pt, vn, pl, ab = offs[k:k + 4]; k += 4
            datas += [b''.join(struct.pack('>3i', *v) for v in p['points']),
                      b''.join(struct.pack('>3h', *v) for v in p['normals']),
                      b''.join(struct.pack('>3i4H', *v) for v in p['polys']),
                      b''.join(struct.pack('>BBHHHHH', *v) for v in p['attrs'])]
            rs.append(struct.pack('>6I', pt, len(p['points']), pl, len(p['polys']), ab, vn))
        recs.append(b''.join(rs) + b'\xff\xff\xff\xff')
    datas += recs + [hs]
    tail = M.get('tail')
    if tail is None: tail = bytes(-end % 4)
    return bytes(assemble(datas, offs, gaps, end)) + tail


# ------------------------------------------------------------------------------------------------ keyframe areas
def keys_read(b, kt, start, rot_bytes=None):
    """the keyframe table at kt and the arrays it points at -> (bones, rot_bytes, places, aligns, table end); a bone:
    {pos: [(frame, (x, y, z))], rot: [(frame, (x, y, z, w))], scale: [...]}"""
    recs = []; o = kt
    while u32(b, o) != 0xFFFFFFFF:
        recs.append(struct.unpack_from('>16I', b, o)); o += 64
    tend = o + 4
    if rot_bytes is None:             # 16.16 rotations (S1's X8PC700): arrays 4 bytes a key apart, judged on a bone
        rot_bytes = 2                 # with two keys or more (one key may have room for two, S2's X8PC889)
        for e in sorted(recs, key=lambda e: -e[1]):
            if e[1]:
                rot_bytes = 4 if e[11] - e[10] == 4 * e[1] and e[10] - e[9] == 4 * e[1] else 2
                break
    rc = 'i' if rot_bytes == 4 else 'h'
    bones, places, aligns = [], [], []
    for e in recs:
        n = e[0:3]
        if any(x > 0x4000 for x in n): raise ValueError('a key count past 0x4000')
        fr = [struct.unpack_from(f'>{c}H', b, off) for c, off in zip(n, e[3:6])]
        px = [struct.unpack_from(f'>{n[0]}i', b, off) for off in e[6:9]]
        rx = [struct.unpack_from(f'>{n[1]}{rc}', b, off) for off in e[9:13]]
        sx = [struct.unpack_from(f'>{n[2]}i', b, off) for off in e[13:16]]
        bones.append(dict(pos=list(zip(fr[0], zip(*px))) if n[0] else [], rot=list(zip(fr[1], zip(*rx))) if n[1] else [],
                          scale=list(zip(fr[2], zip(*sx))) if n[2] else []))
        sz = [2 * n[0], 2 * n[1], 2 * n[2]] + [4 * n[0]] * 3 + [rot_bytes * n[1]] * 4 + [4 * n[2]] * 3
        al = [4, 2, 2, 4, 4, 4] + [rot_bytes] * 4 + [4, 4, 4]
        places += list(zip(e[3:16], sz)); aligns += al
    places.append((kt, tend - kt)); aligns.append(4)
    return bones, rot_bytes, places, aligns


def keys_sizes(bones, rot_bytes):
    sizes, aligns = [], []
    for bn in bones:
        n = [len(bn[c]) for c in CH]
        sizes += [2 * n[0], 2 * n[1], 2 * n[2]] + [4 * n[0]] * 3 + [rot_bytes * n[1]] * 4 + [4 * n[2]] * 3
        aligns += [4, 2, 2, 4, 4, 4] + [rot_bytes] * 4 + [4, 4, 4]
    sizes.append(64 * len(bones) + 4); aligns.append(4)
    return sizes, aligns


def keys_datas(bones, rot_bytes, offs):
    """the arrays' and the table's bytes, given the pieces' offsets (offs: the arrays' then the table's)"""
    rc = 'i' if rot_bytes == 4 else 'h'
    datas, table = [], bytearray()
    k = 0
    for bn in bones:
        n = [len(bn[c]) for c in CH]
        fr = [struct.pack(f'>{len(bn[c])}H', *[f for f, _ in bn[c]]) for c in CH]
        col = lambda c, j, fmt: struct.pack(f'>{len(bn[c])}{fmt}', *[v[j] for _, v in bn[c]])
        arrs = fr + [col('pos', j, 'i') for j in range(3)] + [col('rot', j, rc) for j in range(4)] + \
            [col('scale', j, 'i') for j in range(3)]
        datas += arrs
        table += struct.pack('>16I', *n, *offs[k:k + 13]); k += 13
    datas.append(bytes(table) + b'\xff\xff\xff\xff')
    return datas


def anim_read(b):
    """the animation chunk -> {center, half, defs: [(start, frames, id, distance, [(frame, cmd)])], bones, rot_bytes,
    gaps, tail}"""
    center = list(struct.unpack_from('>3i', b, 0)); half = list(struct.unpack_from('>3i', b, 12)); kt = u32(b, 0x18)
    defs = []; o = 0x1C
    while u16(b, o) != 0xFFFF:
        defs.append(struct.unpack_from('>HHHHI', b, o)); o += 12
    places, aligns = [(0, 0x1C), (0x1C, 12 * len(defs) + 2)], [4, 4]
    out = []
    for i, (s, n, aid, dist, co) in enumerate(defs):
        cmds = []; q = co
        while u16(b, q) != 0xFFFF:
            cmds.append(struct.unpack_from('>HH', b, q)); q += 4
        places.append((co, q + 2 - co)); aligns.append(4 if i == 0 else 2)
        out.append((s, n, aid, dist, cmds))
    bones, rb, kp, ka = keys_read(b, kt, None)
    places += kp; aligns += ka
    gaps, end = find_gaps(b, places, aligns)
    tail = b[end:]
    return dict(center=center, half=half, defs=out, bones=bones, rot_bytes=rb, gaps=gaps,
                tail=None if tail == bytes(-end % 4) else tail)


def anim_write(A):
    defs, bones, rb, gaps = A['defs'], A['bones'], A['rot_bytes'], A.get('gaps') or {}
    sizes = [0x1C, 12 * len(defs) + 2] + [4 * len(d[4]) + 2 for d in defs]
    aligns = [4, 4] + [4 if i == 0 else 2 for i in range(len(defs))]
    ks, ka = keys_sizes(bones, rb)
    offs, end = lay(sizes + ks, aligns + ka, gaps)
    nd = 2 + len(defs)
    datas = [struct.pack('>3i3iI', *A['center'], *A['half'], offs[-1]),
             b''.join(struct.pack('>HHHHI', s, n, aid, dist, offs[2 + i]) for i, (s, n, aid, dist, _) in enumerate(defs))
             + b'\xff\xff']
    datas += [b''.join(struct.pack('>HH', *c) for c in d[4]) + b'\xff\xff' for d in defs]
    datas += keys_datas(bones, rb, offs[nd:])
    tail = A.get('tail')
    if tail is None: tail = bytes(-end % 4)
    return bytes(assemble(datas, offs, gaps, end)) + tail


def loadable_read(u, rot_bytes=None):
    """an unpacked on-demand animation (bytes) -> {bones, rot_bytes, gaps, tail}; rot_bytes: the model's (its
    animation chunk's), else judged from the arrays"""
    kt = u32(u, 0)
    bones, rb, kp, ka = keys_read(u, kt, rot_bytes)
    gaps, end = find_gaps(u, [(0, 4)] + kp, [4] + ka)
    tail = u[end:]
    return dict(bones=bones, rot_bytes=rb, gaps=gaps, tail=None if not tail else tail)


def loadable_write(L):
    ks, ka = keys_sizes(L['bones'], L['rot_bytes'])
    gaps = L.get('gaps') or {}
    offs, end = lay([4] + ks, [4] + ka, gaps)
    datas = [struct.pack('>I', offs[-1])] + keys_datas(L['bones'], L['rot_bytes'], offs[1:])
    return bytes(assemble(datas, offs, gaps, end)) + (L.get('tail') or b'')


# ------------------------------------------------------------------------------------------------ the on-demand packer
_BASES = [0]
while len(_BASES) < 12: _BASES.append(_BASES[-1] * 8 + 1)


def unpack(src):
    """a packed on-demand animation -> (16-bit words, literal bytes used, bit-stream words read)"""
    if len(src) < 8: raise ValueError('shorter than its header')
    n, boff = struct.unpack_from('>II', src, 0)
    raw, bitp, buf = 8, 4 + boff, 0x80000000
    out = []; app = out.append
    pred = [0, 0]; last = [0, 0]; comp = [False, False]
    words = 0
    for i in range(n):
        ch = i & 1
        if comp[ch]:
            k = 0; base = 0
            while True:
                b = buf >> 31; buf = (buf << 1) & 0xFFFFFFFF
                if b and not buf:
                    w = int.from_bytes(src[bitp:bitp + 4], 'big'); bitp += 4; words += 1
                    if bitp > len(src): raise ValueError('the bit stream runs past the chunk')
                    b = w >> 31; buf = ((w << 1) | 1) & 0xFFFFFFFF
                if not b: break
                base = base * 8 + 1; k += 3
            v = 0
            for _ in range(k):
                b = buf >> 31; buf = (buf << 1) & 0xFFFFFFFF
                if b and not buf:
                    w = int.from_bytes(src[bitp:bitp + 4], 'big'); bitp += 4; words += 1
                    if bitp > len(src): raise ValueError('the bit stream runs past the chunk')
                    b = w >> 31; buf = ((w << 1) | 1) & 0xFFFFFFFF
                v = v * 2 + b
            zz = v + base
        else:
            if raw + 2 > len(src): raise ValueError('the literals run past the chunk')
            zz = src[raw] << 8 | src[raw + 1]; raw += 2
        v = (((zz >> 1) ^ -(zz & 1)) + pred[ch]) & 0xFFFF
        app(v)
        pred[ch] = (2 * v - last[ch]) & 0xFFFF; last[ch] = v
        comp[ch] = zz < 0x249
    return out, raw, words


def pack(words, boff=None):
    """16-bit words -> the packed chunk the discs hold: literals from +8, the bit stream on the next 4-byte boundary
    (or at 4 + boff), its last word filled with zero bits"""
    lits = bytearray(); bits = []
    pred = [0, 0]; last = [0, 0]; comp = [False, False]
    for i, v in enumerate(words):
        ch = i & 1
        d = (v - pred[ch]) & 0xFFFF
        if d & 0x8000: d -= 0x10000
        zz = ((d << 1) ^ (d >> 15)) & 0xFFFF
        if comp[ch]:
            n = 0
            while zz >= _BASES[n + 1]: n += 1
            bits.append('1' * n + '0' + (format(zz - _BASES[n], f'0{3 * n}b') if n else ''))
        else:
            lits += zz.to_bytes(2, 'big')
        pred[ch] = (2 * v - last[ch]) & 0xFFFF; last[ch] = v
        comp[ch] = zz < 0x249
    s = ''.join(bits)
    s += '0' * (-len(s) % 32)
    bs = int(s, 2).to_bytes(len(s) // 8, 'big') if s else b''
    start = 8 + len(lits)
    at = start + (-start % 4) if boff is None else 4 + boff
    head = struct.pack('>II', len(words), at - 4)
    body = bytes(head + lits)
    if at >= len(body): body += bytes(at - len(body))
    else: body = body[:at]
    return body + bs


# ------------------------------------------------------------------------------------------------ glTF: build
def s2g(v, scale): return (v[0] / scale, -v[1] / scale, -v[2] / scale)
def g2s(v, scale): return (round(v[0] * scale), -round(v[1] * scale), -round(v[2] * scale))
def f32(x): return struct.unpack('<f', struct.pack('<f', x))[0]


def exact(ints, scale):
    return all(round(f32(v / scale) * scale) == v for v in ints)


def lin(c5): return gltf.srgb_to_linear(((c5 << 3) | (c5 >> 2)) / 255.0)


def colour_of(rgb):
    return 0x8000 | sum(max(0, min(31, round(gltf.linear_to_srgb(c) * 31.0))) << (5 * k) for k, c in enumerate(rgb[:3]))


def anim_name(i, aid): return f'{i:02d} {ANIM_NAMES.get(aid, f"0x{aid:02X}")}'


def build_gltf(name, M, tex, A=None, loads=None):
    """the model's glTF (gltf.Gltf) and the mesh's manifest. tex: {png, W, H, rects} or None; A: anim_read's (or None);
    loads: {definition index: (bones, base)} of the on-demand animations decoded"""
    g = gltf.Gltf('SF3Sync tools/data/models.py')
    mats = {}

    def material(key):
        if key not in mats:
            textured, two = key >= 2, key & 1
            m = dict(name=MATERIALS[key], pbrMetallicRoughness=dict(baseColorFactor=[1, 1, 1, 1], metallicFactor=0,
                                                                     roughnessFactor=1), doubleSided=bool(two))
            if textured:
                if not g.j.get('textures'):
                    g.add('images', dict(uri=f'../{tex["png"]}'))
                    g.add('samplers', dict(magFilter=gltf.NEAREST, minFilter=gltf.NEAREST, wrapS=gltf.CLAMP, wrapT=gltf.CLAMP))
                    g.add('textures', dict(sampler=0, source=0))
                m['pbrMetallicRoughness']['baseColorTexture'] = dict(index=0)
                m['alphaMode'] = 'MASK'; m['alphaCutoff'] = 0.5
            mats[key] = g.add('materials', m)
        return mats[key]

    kinds, kind_ix = [], {}
    parts_man, meshes = [], []
    for li, parts in enumerate(M['lists']):
        for pi, p in enumerate(parts):
            pts, nrm = p['points'], p['normals']
            if not exact([c for v in pts for c in v], 65536): raise ValueError('a point float32 cannot hold')
            prims = {}
            mat_s, shp_s, knd = [], [], []
            for qi, (poly, at) in enumerate(zip(p['polys'], p['attrs'])):
                flag, sort, texno, atrb, colno, gstb, dirr = at
                textured = (dirr & 0xF) == 2
                if textured and colno or not textured and (texno or dirr & 0x30 or not colno & 0x8000) or flag > 1:
                    raise ValueError(f'polygon {qi}: attributes outside the rule ({at})')
                if textured and (not tex or texno >= len(tex['rects'])): raise ValueError(f'polygon {qi}: no texture {texno}')
                if bool(sort & 4) != textured: raise ValueError(f'polygon {qi}: the texture bit and the direction disagree')
                mk = (2 if textured else 0) + flag
                kd = (sort, atrb, gstb, dirr & ~0x30 & 0xFFFF)
                if kd not in kind_ix: kind_ix[kd] = len(kinds); kinds.append(kd)
                knd.append(kind_ix[kd]); mat_s.append(str(mk))
                pr = prims.setdefault(mk, dict(vix={}, vp=[], pos=[], nrm=[], uv=[], col=[], tris=[]))
                c = poly[3:]
                P = pattern(c); shp_s.append(shape_char(P))
                if textured:
                    x, y, w, h = tex['rects'][texno]
                    xs, ys = [x, x + w, x + w, x], [y, y, y + h, y + h]
                    if dirr & 0x10: xs = [2 * x + w - v for v in xs]
                    if dirr & 0x20: ys = [2 * y + h - v for v in ys]
                    extra = [(xs[j], ys[j]) for j in range(4)]
                else:
                    extra = [colno] * 4

                def vert(j, uniq=False):
                    key = (c[j], extra[j]) + ((qi, j) if uniq else ())
                    v = pr['vix'].get(key)
                    if v is None:
                        v = pr['vix'][key] = len(pr['vp'])
                        pr['vp'].append(c[j]); pr['pos'].append(s2g(pts[c[j]], 65536.0))
                        pr['nrm'].append(s2g(nrm[c[j]], 4096.0))
                        if textured: pr['uv'].append((extra[j][0] / tex['W'], extra[j][1] / tex['H']))
                        else: pr['col'].append(tuple(lin(colno >> (5 * k) & 31) for k in range(3)))
                    return v
                k = max(P) + 1
                if k == 4:
                    vs = [vert(j) for j in range(4)]
                    pr['tris'] += [(vs[0], vs[1], vs[2]), (vs[0], vs[2], vs[3])]
                elif k == 3:
                    pr['tris'].append(tuple(vert(P.index(x)) for x in range(3)))
                else:
                    pr['tris'].append(tuple(vert(j, True) for j in range(3)))
            mesh = dict(name=f'list{li} part {pi:02d}', primitives=[])
            vpoint = []
            for mk in sorted(prims):
                pr = prims[mk]
                at = dict(POSITION=g.accessor(pr['pos'], 'VEC3', minmax=True, target=gltf.ARRAY_BUFFER),
                          NORMAL=g.accessor(pr['nrm'], 'VEC3', target=gltf.ARRAY_BUFFER))
                if mk >= 2: at['TEXCOORD_0'] = g.accessor(pr['uv'], 'VEC2', target=gltf.ARRAY_BUFFER)
                else: at['COLOR_0'] = g.accessor(pr['col'], 'VEC3', target=gltf.ARRAY_BUFFER)
                big = len(pr['vp']) > 0xFFFF
                ix = g.accessor([v for t in pr['tris'] for v in t], 'SCALAR', gltf.UINT if big else gltf.USHORT,
                                target=gltf.ELEMENT_ARRAY_BUFFER)
                mesh['primitives'].append(dict(attributes=at, indices=ix, material=material(mk), mode=4))
                vpoint.append(pr['vp'])
            if not mesh['primitives']:          # a part without polygons: its points as a point cloud
                if pts:
                    at = dict(POSITION=g.accessor([s2g(v, 65536.0) for v in pts], 'VEC3', minmax=True),
                              NORMAL=g.accessor([s2g(v, 4096.0) for v in nrm], 'VEC3'))
                    mesh['primitives'].append(dict(attributes=at, mode=0))
            meshes.append(g.add('meshes', mesh) if mesh['primitives'] else None)
            fn = b''.join(struct.pack('>3i', *q[:3]) for q in p['polys'])
            parts_man.append(dict(mat=''.join(mat_s), shape=''.join(shp_s),
                                  kind=''.join(KIND_CH[x] for x in knd) if len(kinds) <= len(KIND_CH) else knd,
                                  fn=fn.hex(), vpoint=vpoint, crc=f'{zlib.crc32(_pts_bytes(pts, nrm)):08x}'))
    # nodes
    nodes = g.j['nodes']

    def node(nm, **kw):
        nodes.append(dict(name=nm, **kw)); return len(nodes) - 1
    root = node(name, children=[])
    g.j['scenes'][0]['nodes'] = [root]
    stack, bones, seq = [root], [], 0
    n0 = len(M['lists'][0]) if M['lists'] else 0
    pk = 0; mounts = []
    for t in M['stream'][:-1]:
        seq += 1
        if t[0] == 'push':
            n = node(f'{seq:03d} bone {len(bones):02d}', children=[])
            nodes[stack[-1]]['children'].append(n); stack.append(n); bones.append(n)
        elif t[0] == 'pop':
            stack.pop()
            if not stack: raise ValueError('the hierarchy closes the root early')
        elif t[0] == 'part':
            if pk >= n0: raise ValueError('more parts in the hierarchy than in list 0')
            kw = dict(mesh=meshes[pk]) if meshes[pk] is not None else {}
            n = node(f'{seq:03d} part {pk:02d}' + (' alternate' if t[1] == 0x80 else ''), **kw); pk += 1
            nodes[stack[-1]]['children'].append(n)
        else:
            vals = t[2]
            if not exact(vals, 65536): raise ValueError('a marker value float32 cannot hold')
            kw = dict(translation=list(s2g(vals[:3], 65536.0)))
            if len(vals) == 10:
                q = vals[3:7]
                kw['rotation'] = [q[0] / 65536.0, -q[1] / 65536.0, -q[2] / 65536.0, q[3] / 65536.0]
                kw['scale'] = [v / 65536.0 for v in vals[7:10]]
            n = node(f'{seq:03d} marker 0x{t[1]:02X}', children=[], **kw)
            nodes[stack[-1]]['children'].append(n)
            if t[1] == 0x30: mounts.append(n)
    if len(stack) != 1 or M['stream'][-1] != ('pop',): raise ValueError('the hierarchy does not end with the root')
    k = n0
    for li, parts in enumerate(M['lists']):
        for pi in range(len(parts)):
            ix = sum(len(x) for x in M['lists'][:li]) + pi
            if li == 0 and pi < pk: continue
            kw = dict(mesh=meshes[ix]) if meshes[ix] is not None else {}
            n = node(f'list{li} part {pi:02d}', **kw)
            parent = mounts[0] if li == 1 and mounts else root
            nodes[parent]['children'].append(n)
    for n in nodes:
        if n.get('children') == []: del n['children']
    man = dict(lists=[len(x) for x in M['lists']], kinds=[list(x) for x in kinds], parts=parts_man)
    if M['gaps']: man['gaps'] = gaps_json(M['gaps'])
    if M['tail'] is not None: man['tail'] = M['tail'].hex()
    # animations
    hashes = {}
    if A is not None:
        if len(A['bones']) != len(bones): raise ValueError(f'{len(A["bones"])} keyed bones, {len(bones)} in the hierarchy')
        res = [(i, d) for i, d in enumerate(A['defs']) if not d[0] & 0x1000]
        covered = set()
        for i, d in res:
            win = range(d[0], d[0] + d[1])
            hashes[str(i)] = add_anim(g, anim_name(i, d[2]), A['bones'], bones, d[0], win, A['rot_bytes'])
            covered.update(win)
        allk = {f for bn in A['bones'] for c in CH for f, _ in bn[c]}
        if allk - covered:
            raise ValueError(f'resident keys outside every resident definition: {sorted(allk - covered)[:6]}')
        for i, (lb, base, rb) in sorted((loads or {}).items()):
            d = A['defs'][i]
            add_anim(g, anim_name(i, d[2]), lb, bones, base, None, rb)
    return g, man, hashes


def _pts_bytes(pts, nrm):
    return b''.join(struct.pack('>3i', *v) for v in pts) + b''.join(struct.pack('>3h', *v) for v in nrm)


def keys_hash(bones, lo, hi):
    """a fingerprint of the keys in frames lo..hi (the writer tells an edited animation from an untouched one)"""
    h = hashlib.sha1()
    for k, bn in enumerate(bones):
        for c in CH:
            for f, v in bn[c]:
                if lo <= f <= hi: h.update(struct.pack(f'>HHB{len(v)}i', k, f, CH.index(c), *v))
    return h.hexdigest()[:16]


def add_anim(g, nm, keyed, bones, base, window, rot_bytes):
    ch, sm = [], []
    rs = 16384.0 if rot_bytes == 2 else 65536.0
    lo, hi = (window.start, window.stop - 1) if window is not None else (0, 0xFFFF)
    for k, bn in enumerate(keyed):
        for c in CH:
            ks = [(f, v) for f, v in bn[c] if lo <= f <= hi]
            if not ks: continue
            times = [(f - base) / FPS for f, _ in ks]
            if c == 'pos':
                if not exact([x for _, v in ks for x in v], 65536): raise ValueError('a position key float32 cannot hold')
                out = [s2g(v, 65536.0) for _, v in ks]; ty = 'VEC3'; path = 'translation'
            elif c == 'rot':
                out = [(v[0] / rs, -v[1] / rs, -v[2] / rs, v[3] / rs) for _, v in ks]; ty = 'VEC4'; path = 'rotation'
                if rot_bytes == 4 and not exact([x for _, v in ks for x in v], 65536): raise ValueError('a rotation float32 cannot hold')
            else:
                if not exact([x for _, v in ks for x in v], 65536): raise ValueError('a scale key float32 cannot hold')
                out = [tuple(x / 65536.0 for x in v) for _, v in ks]; ty = 'VEC3'; path = 'scale'
            si = len(sm)
            sm.append(dict(input=g.accessor(times, 'SCALAR', minmax=True), output=g.accessor(out, ty), interpolation='LINEAR'))
            ch.append(dict(sampler=si, target=dict(node=bones[k], path=path)))
    if ch: g.add('animations', dict(name=nm, channels=ch, samplers=sm))
    return keys_hash(keyed, lo, hi)


# ------------------------------------------------------------------------------------------------ glTF: read back
NODE = re.compile(r'^(?:\d+ )?(bone|part|marker 0x([0-9A-Fa-f]{2})|list(\d+) part)(?: (\d+))?( alternate)?')


class Read:
    """a model's glTF read back: the hierarchy, the parts' meshes, the bones' animations"""
    def __init__(self, path, name):
        self.g, self.bufs = gltf.load(path)
        j = self.g
        nodes = j.get('nodes', [])
        scene = j.get('scenes', [{}])[j.get('scene', 0)].get('nodes', [])
        root = next((i for i in scene if nodes[i].get('name') == name), scene[0] if scene else 0)
        self.stream, self.body, self.extra, self.bones, self.notes = [], [], collections.defaultdict(list), [], []

        def walk(i):
            for c in nodes[i].get('children', []):
                n = nodes[c]; m = NODE.match(n.get('name', ''))
                kind = m.group(1) if m else None
                if kind == 'bone':
                    self.bones.append(c); self.stream.append(('push',)); walk(c); self.stream.append(('pop',))
                elif kind == 'part' or kind is None and 'mesh' in n:
                    self.stream.append(('part', 0x80 if m and m.group(5) else 0)); self.body.append(n.get('mesh'))
                    if kind is None: self.notes.append(f'node {n.get("name")!r} taken as a body part')
                elif kind and kind.startswith('marker'):
                    code = int(m.group(2), 16)
                    t = n.get('translation', [0, 0, 0])
                    vals = list(g2s(t, 65536.0))
                    if code in (0x30, 0x81):
                        q = n.get('rotation', [0, 0, 0, 1]); s = n.get('scale', [1, 1, 1])
                        vals += [round(q[0] * 65536), -round(q[1] * 65536), -round(q[2] * 65536), round(q[3] * 65536)]
                        vals += [round(v * 65536) for v in s]
                    self.stream.append(('marker', code, vals))
                    for cc in n.get('children', []):
                        mm = NODE.match(nodes[cc].get('name', ''))
                        if mm and mm.group(3) is not None:
                            self.extra[int(mm.group(3))].append((int(mm.group(4) or 0), nodes[cc].get('mesh')))
                elif kind and kind.startswith('list'):
                    self.extra[int(m.group(3))].append((int(m.group(4) or 0), n.get('mesh')))
                else:
                    self.notes.append(f'node {n.get("name")!r} ignored')
        walk(root)
        self.stream.append(('pop',))
        nl = max([0] + [k + 1 for k in self.extra])
        self.lists = [list(self.body)] + [[] for _ in range(nl - 1)] if nl > 1 else [list(self.body)]
        for li, items in sorted(self.extra.items()):
            for _, mesh in sorted(items, key=lambda x: x[0]):
                self.lists[li].append(mesh)
        self.anims = {a.get('name', ''): a for a in j.get('animations', [])}

    def prims(self, mesh):
        """[(material key, {attribute: rows}, triangles)] of a mesh index"""
        if mesh is None: return []
        j = self.g; out = []
        for pr in j['meshes'][mesh]['primitives']:
            mat = j['materials'][pr['material']] if 'material' in pr else {}
            textured = 'baseColorTexture' in mat.get('pbrMetallicRoughness', {})
            key = (2 if textured else 0) + (1 if mat.get('doubleSided') else 0)
            at = {k: gltf.values(j, self.bufs, v) for k, v in pr['attributes'].items()}
            mode = pr.get('mode', 4)
            if mode == 0: out.append((None, at, [])); continue
            if mode != 4: raise ValueError(f'mesh {mesh}: primitive mode {mode} (triangles only)')
            ix = gltf.scalars(j, self.bufs, pr['indices']) if 'indices' in pr else list(range(len(at['POSITION'])))
            ix = [int(v) for v in ix]
            out.append((key, at, [tuple(ix[k:k + 3]) for k in range(0, len(ix) - 2, 3)]))
        return out

    def anim_keys(self, nm, base, rot_bytes):
        """an animation's keys per bone: [{pos: [(frame, ints)], ...}] (frames = base + time x 30)"""
        a = self.anims.get(nm)
        if a is None: return None
        out = [dict(pos=[], rot=[], scale=[]) for _ in self.bones]
        bix = {n: k for k, n in enumerate(self.bones)}
        rs = 16384 if rot_bytes == 2 else 65536
        for c in a['channels']:
            k = bix.get(c['target'].get('node'))
            if k is None: continue
            s = a['samplers'][c['sampler']]
            ts = gltf.scalars(self.g, self.bufs, s['input'])
            vs = gltf.values(self.g, self.bufs, s['output'])
            if s.get('interpolation') == 'CUBICSPLINE': vs = vs[1::3]
            path = c['target']['path']
            if path == 'translation': out[k]['pos'] = [(base + round(t * FPS), g2s(v, 65536.0)) for t, v in zip(ts, vs)]
            elif path == 'rotation':
                out[k]['rot'] = [(base + round(t * FPS), (round(v[0] * rs), -round(v[1] * rs), -round(v[2] * rs),
                                                          round(v[3] * rs))) for t, v in zip(ts, vs)]
            elif path == 'scale':
                out[k]['scale'] = [(base + round(t * FPS), tuple(round(x * 65536) for x in v)) for t, v in zip(ts, vs)]
        return out


def find_anim(R, i):
    pre = f'{i:02d} '
    return next((n for n in R.anims if n.startswith(pre)), None)


# ------------------------------------------------------------------------------------------------ the definitions (CSV)
DEF_COLS = ['file', 'container', 'anim', 'id', 'id_name', 'start', 'frames', 'distance', 'loadable', 'commands',
            'command_names', 'gltf']


def def_row(name, i, k, d):
    s, n, aid, dist, cmds = d
    return dict(file=name, container=str(i), anim=str(k), id=f'0x{aid:02X}', id_name=ANIM_NAMES.get(aid, ''),
                start=str(s & 0xFFF), frames=str(n), distance=str(dist), loadable='yes' if s & 0x1000 else '',
                commands=' '.join(f'{f}:0x{c:02X}' for f, c in cmds),
                command_names=', '.join(f'{f} ' + (f'sound 0x{c & 0xFF:02X}' if c >> 8 == 0xFF else COMMANDS.get(c, f'0x{c:02X}'))
                                        for f, c in cmds),
                gltf=anim_name(k, aid))


def _num(s):
    s = s.strip()
    return int(s, 16) if s.lower().startswith('0x') else int(s)


def def_parse(r):
    """a CSV row -> (start | 0x1000 when loaded on demand, frames, id, distance, [(frame, command)]); the id may be a
    name (Idle, Hurt, Attack close, ...) or a number"""
    aid = r['id'].strip()
    aid = ANIM_IDS[aid.lower()] if aid.lower() in ANIM_IDS else _num(aid)
    start = _num(r['start'])
    if not 0 <= start <= 0xFFF: raise ValueError(f'start {start} outside 0..4095')
    cmds = []
    for t in r.get('commands', '').split():
        f, _, c = t.partition(':')
        cmds.append((_num(f), _num(c)))
    return (start | (0x1000 if r.get('loadable', '').strip().lower() in ('yes', 'y', '1', 'true') else 0),
            _num(r['frames']), aid, _num(r['distance']), cmds)


def anims_from(R, man, defs):
    """{chunk index: bytes}: the animation chunk and the on-demand chunks the manifest decoded, from the glTF's
    animations and the definitions (def_parse). Resident definitions share one timeline: a frame two of them hold
    takes the edited one's key (the one whose keys differ from the extractor's fingerprint)."""
    rb = man['rot_bytes']
    merged = [{c: {} for c in CH} for _ in R.bones]
    for i, d in enumerate(defs):
        if d[0] & 0x1000: continue
        nm = find_anim(R, i)
        if nm is None: continue
        ks = R.anim_keys(nm, d[0], rb)
        ed = keys_hash(ks, d[0], d[0] + d[1] - 1) != man.get('hash', {}).get(str(i))
        for k, bn in enumerate(ks):
            for c in CH:
                for f, v in bn[c]:
                    cur = merged[k][c].get(f)
                    if cur is None or ed and not cur[1]: merged[k][c][f] = (v, ed)
    bones = [{c: sorted((f, v) for f, (v, _) in m[c].items()) for c in CH} for m in merged]
    same = len(defs) == man['defs'] and len(bones) == man['bones']
    A = dict(center=man['center'], half=man['half'], defs=defs, bones=bones, rot_bytes=rb,
             gaps=gaps_load(man.get('gaps')) if same else {}, tail=bytes.fromhex(man['tail']) if 'tail' in man and same else None)
    out = {3: anim_write(A)}
    lm = {x['defn']: x for x in man.get('loadable', [])}
    flagged = [i for i, d in enumerate(defs) if d[0] & 0x1000]
    for k, i in enumerate(flagged):
        x = lm.get(i)
        nm = find_anim(R, i)
        if x is None and nm is None: continue           # no chunk of its own (S1), or kept as it is
        x = x or dict(rot_bytes=rb)
        base = x.get('base', defs[i][0] & 0xFFF)
        ks = R.anim_keys(nm, base, x['rot_bytes']) if nm else [dict(pos=[], rot=[], scale=[]) for _ in R.bones]
        L = dict(bones=ks, rot_bytes=x['rot_bytes'], gaps=gaps_load(x.get('gaps')) if len(ks) == man['bones'] else {},
                 tail=bytes.fromhex(x['tail']) if 'tail' in x else None)
        u = loadable_write(L)
        out[x.get('chunk', 4 + k)] = pack(struct.unpack(f'>{len(u) // 2}H', u))
    return out


def mesh_from(R, man, tex):
    """the mesh chunk's structure from the glTF read back and the manifest: the manifest's corner and vertex maps
    where the glTF still has the extractor's layout, else rebuilt from the triangles (an edited model)"""
    kinds = [tuple(k) for k in man['kinds']]
    rects = {}
    if tex:
        for t, (x, y, w, h) in enumerate(tex['rects']): rects.setdefault((x, y, w, h), t)
    lists, edited = [], []
    first = [sum(man['lists'][:li]) for li in range(len(man['lists']))]
    for li, meshes in enumerate(R.lists):
        parts = []
        for pi, mesh in enumerate(meshes):
            pm = man['parts'][first[li] + pi] if li < len(man['lists']) and pi < man['lists'][li] else None
            prims = R.prims(mesh)
            p = None
            if pm is not None:
                try: p = part_exact(prims, pm, kinds, rects, tex)
                except (ValueError, IndexError, KeyError): p = None
            if p is None:
                p = part_rebuilt(prims, pm, kinds, rects, tex); edited.append(f'list{li} part {pi}')
            parts.append(p)
        lists.append(parts)
    same = [len(x) for x in lists] == man['lists']
    M = dict(lists=lists, stream=R.stream, gaps=gaps_load(man.get('gaps')) if same else {},
             tail=bytes.fromhex(man['tail']) if 'tail' in man and same else None)
    return M, edited


def _texattr(uvs, c0, rects, tex):
    """texture number and flips from the corners' UVs (on the sheet's pixels)"""
    W, H = tex['W'], tex['H']
    px = [(round(u * W), round(v * H)) for u, v in uvs]
    x0, x1 = min(p[0] for p in px), max(p[0] for p in px)
    y0, y1 = min(p[1] for p in px), max(p[1] for p in px)
    t = rects.get((x0, y0, x1 - x0, y1 - y0))
    if t is None:          # the rectangle nearest the UVs' box
        t = min(range(len(tex['rects'])), key=lambda i: sum(abs(a - b) for a, b in zip(tex['rects'][i], (x0, y0, x1 - x0, y1 - y0))))
    x, y, w, h = tex['rects'][t]
    cx, cy = round(c0[0] * W), round(c0[1] * H)
    return t, (0x10 if w and cx == x + w else 0) | (0x20 if h and cy == y + h else 0)


def part_exact(prims, pm, kinds, rects, tex):
    mats, shapes = pm['mat'], pm['shape']
    kind = [KIND_CH.index(ch) for ch in pm['kind']] if isinstance(pm['kind'], str) else pm['kind']
    present = sorted({int(m) for m in mats})
    if [pr[0] for pr in prims] != present or len(prims) != len(pm['vpoint']): raise ValueError('materials changed')
    byk = {pr[0]: (pr, vp) for pr, vp in zip(prims, pm['vpoint'])}
    for (key, at, tris), vp in zip(prims, pm['vpoint']):
        if len(at['POSITION']) != len(vp): raise ValueError('vertices changed')
    nxt = collections.Counter()
    polys, attrs = [], []
    npts = 1 + max([v for vp in pm['vpoint'] for v in vp], default=-1)
    points, normals = [None] * npts, [None] * npts
    fn = bytes.fromhex(pm['fn'])
    for qi, (mch, sch) in enumerate(zip(mats, shapes)):
        mk = int(mch); (key, at, tris), vp = byk[mk]
        P = shape_of(sch); kk = max(P) + 1
        t = nxt[mk]
        if kk == 4:
            t0, t1 = tris[t], tris[t + 1]; nxt[mk] += 2
            if t1[0] != t0[0] or t1[1] != t0[2]: raise ValueError('a quad\'s triangles changed')
            cv = [t0[0], t0[1], t0[2], t1[2]]
        elif kk == 3:
            t0 = tris[t]; nxt[mk] += 1
            cv = [t0[P[j]] for j in range(4)]
        else:
            t0 = tris[t]; nxt[mk] += 1
            cv = [t0[0], t0[1], t0[2], t0[P.index(P[3])]]
        corners = [vp[v] for v in cv]
        for v in set(cv):
            i = vp[v]
            if points[i] is None:
                points[i] = g2s(at['POSITION'][v], 65536.0); normals[i] = g2s(at['NORMAL'][v], 4096.0)
        sort, atrb, gstb, drest = kinds[kind[qi]]
        textured, two = mk >= 2, mk & 1
        if textured:
            uvs = [at['TEXCOORD_0'][v] for v in (t0 if kk < 4 else cv)]
            texno, flips = _texattr(uvs, at['TEXCOORD_0'][cv[0]], rects, tex)
            colno = 0
        else:
            texno, flips = 0, 0
            colno = colour_of(at['COLOR_0'][cv[0]])
        polys.append(struct.unpack('>3i', fn[12 * qi:12 * qi + 12]) + tuple(corners))
        attrs.append((two, sort, texno, atrb, colno, gstb, drest | flips))
    for key, at, tris in prims:
        if nxt[key] != len(tris): raise ValueError('triangles added or removed')
    if any(p is None for p in points): raise ValueError('a point no polygon uses')
    p = dict(points=points, normals=normals, polys=polys, attrs=attrs)
    if f'{zlib.crc32(_pts_bytes(points, normals)):08x}' != pm['crc']:
        p['polys'] = [face_normal(points, q[3:]) + q[3:] for q in polys]      # moved points: the normals recomputed
    return p


def face_normal(points, c):
    P = [points[i] for i in c]
    sub = lambda a, b: [a[k] - b[k] for k in range(3)]
    cross = lambda a, b: [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
    if len(set(c)) == 4: n = cross(sub(P[2], P[0]), sub(P[3], P[1]))
    else:                                       # a triangle: its distinct corners in order
        D = [points[i] for k, i in enumerate(c) if i not in c[:k]] + [P[0]] * 2
        n = cross(sub(D[1], D[0]), sub(D[2], D[0]))
    ln = math.sqrt(sum(float(x) ** 2 for x in n))
    return tuple(int(round(x / ln * 65536)) for x in n) if ln else (0, 0, 0)


FLIP_ORDER = ((0, 0x00), (1, 0x10), (3, 0x20), (2, 0x30))   # the rectangle corner (A B C D) a polygon's first corner
                                                            # takes under each flip; the corners then follow round


def textured_polys(at, tris, rects, tex):
    """textured polygons from triangles as a modeller exports them: two triangles that share an edge and whose UVs
    span one texture's four corners become a quad again; a lone triangle a polygon with a repeated corner. The corner
    order follows the triangles' winding; the first corner and the flips come from where each UV sits on the
    texture's rectangle (the Saturn maps the whole texture: A B C D to the four corners)."""
    W, H = tex['W'], tex['H']
    uv = [(round(u * W), round(v * H)) for u, v in at['TEXCOORD_0']]
    pos = at['POSITION']
    key = lambda v: (tuple(round(x * 65536) for x in pos[v]), uv[v])
    used = [False] * len(tris)
    out = []
    for i, t in enumerate(tris):
        if used[i]: continue
        used[i] = True
        kt = [key(v) for v in t]
        ring = list(t)
        for j in range(i + 1, min(len(tris), i + 256)):
            if used[j]: continue
            ku = [key(v) for v in tris[j]]
            shared = [k for k in kt if k in ku]
            if len(shared) != 2: continue
            quad = set(kt) | set(ku)
            us = {k[1][0] for k in quad}; vs = {k[1][1] for k in quad}
            if len(quad) != 4 or len(us) != 2 or len(vs) != 2 or len({k[1] for k in quad}) != 4: continue
            d = next(v for v, k in zip(tris[j], ku) if k not in kt)
            for e in range(3):                          # insert the other triangle's corner into the shared edge
                p, q = kt[e], kt[(e + 1) % 3]
                if p in shared and q in shared:
                    ring = list(t[:e + 1]) + [d] + list(t[e + 1:]); break
            used[j] = True
            break
        out.append(_order(ring, uv, rects, tex))
    return out


def _order(ring, uv, rects, tex):
    """(4 corners, texture, flips) for a ring of 3 or 4 vertices in winding order"""
    px = [uv[v] for v in ring]
    x0, x1 = min(p[0] for p in px), max(p[0] for p in px)
    y0, y1 = min(p[1] for p in px), max(p[1] for p in px)
    t = rects.get((x0, y0, x1 - x0, y1 - y0))
    if t is None:
        t = min(range(len(tex['rects'])), key=lambda i: sum(abs(a - b) for a, b in zip(tex['rects'][i], (x0, y0, x1 - x0, y1 - y0))))
    rc = [(x0, y0), (x1, y0), (x1, y1), (x0, y1)]       # A B C D
    corner = lambda p: min(range(4), key=lambda k: abs(rc[k][0] - p[0]) + abs(rc[k][1] - p[1]))
    cs = [corner(p) for p in px]
    if len(ring) == 3:                                  # the missing corner repeats the one before it
        miss = next(k for k in range(4) if k not in cs)
        for s in range(3):
            if (cs[s] + 1) % 4 == miss or (cs[s] - 1) % 4 == miss:
                nxt = cs[(s + 1) % 3]
                if (cs[s] + 1) % 4 == miss and (miss + 1) % 4 == nxt or (cs[s] - 1) % 4 == miss and (miss - 1) % 4 == nxt:
                    ring = ring[:s + 1] + [ring[s]] + ring[s + 1:]; cs = cs[:s + 1] + [miss] + cs[s + 1:]; break
        else:
            ring = ring + [ring[-1]]; cs = cs + [miss]
    step = 1 if (cs[1] - cs[0]) % 4 == 1 else -1        # round the rectangle forwards (no flip, both) or back (one)
    for first, flips in FLIP_ORDER:
        if flips in (0x10, 0x20) and step == -1 or flips in (0, 0x30) and step == 1:
            order = [(first + step * k) % 4 for k in range(4)]
            if order[0] in cs:
                s = cs.index(order[0])
                rot = ring[s:] + ring[:s]; rcs = cs[s:] + cs[:s]
                if rcs == order: return rot, t, flips
    return ring, t, 0


def part_rebuilt(prims, pm, kinds, rects, tex):
    """a part from triangles alone (an edited model): points merged by position and normal, two triangles that share
    the first and the diagonal as the extractor writes a quad become a quad again, the commonest attributes of the
    part (or the usual ones) for the rest"""
    kind = ([KIND_CH.index(ch) for ch in pm['kind']] if isinstance(pm['kind'], str) else pm['kind']) if pm else []
    common = {}
    if pm:
        for mch, kx in zip(pm['mat'], kind):
            common.setdefault(int(mch) >= 2, collections.Counter())[kx] += 1
    pidx, points, normals, polys, attrs = {}, [], [], [], []
    for key, at, tris in prims:
        if key is None: continue
        nr = at.get('NORMAL')
        vmap = []
        for v, ps in enumerate(at['POSITION']):
            pt = g2s(ps, 65536.0); n = g2s(nr[v], 4096.0) if nr else (0, 0, 0)
            if (pt, n) not in pidx: pidx[pt, n] = len(points); points.append(pt); normals.append(n)
            vmap.append(pidx[pt, n])
        textured, two = key >= 2, key & 1
        if textured and common.get(True): kd = kinds[common[True].most_common(1)[0][0]]
        elif not textured and common.get(False): kd = kinds[common[False].most_common(1)[0][0]]
        else: kd = (0xC7, 0x4AC, 0, 2) if textured else (0xC3, 0x4C4, 0, 4)
        sort, atrb, gstb, drest = kd
        if textured != bool(sort & 4):
            sort ^= 4; drest = (drest & ~0xF) | (2 if textured else 4)
        if textured and tex:
            for cv, texno, flips in textured_polys(at, tris, rects, tex):
                polys.append(tuple(vmap[v] for v in cv)); attrs.append((two, sort, texno, atrb, 0, gstb, drest | flips))
            continue
        t = 0
        while t < len(tris):
            t0 = tris[t]
            if t + 1 < len(tris) and tris[t + 1][0] == t0[0] and tris[t + 1][1] == t0[2]:
                cv = [t0[0], t0[1], t0[2], tris[t + 1][2]]; t += 2
            else:
                cv = [t0[0], t0[1], t0[2], t0[2]]; t += 1
            colno = colour_of(at['COLOR_0'][cv[0]]) if 'COLOR_0' in at else 0xFFFF
            polys.append(tuple(vmap[v] for v in cv)); attrs.append((two, sort, 0, atrb, colno, gstb, drest))
    polys = [face_normal(points, c) + c for c in polys]
    if not polys: raise ValueError('a part without polygons (the engine needs one)')
    return dict(points=points, normals=normals, polys=polys, attrs=attrs)
