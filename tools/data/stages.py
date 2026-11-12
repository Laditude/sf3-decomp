"""Combat stages and backgrounds (docs/DATA_FORMATS.md §6f): every X2ST stage, BTLENKEI.DAT entry and S1 X4EN background
of a disc as images, geometry (glTF 2.0) and a machine manifest per file; the writer rebuilds every file byte for byte.
Which stage and background a battle or a terrain uses is in the data tables (tools/data/scenery.py).

    python -I tools/data/stages.py [--discs S1,S2,S3,PD] [--out DIR]          # extract + round trip
    python -I tools/data/stages.py --build DIR/<disc>/stages OUTDIR             # rebuild the stages
    python -I tools/data/stages.py --build DIR/<disc>/backgrounds OUTDIR        # rebuild the backgrounds

X2STnnn.BIN (X014 0x0608F754 loads it; decomp/s3/x014.c). A 0x800-byte directory of 3 entries {offset, size, room,
0} (the rest zero); the chunks from 0x800, each in its room (the size rounded up to 0x800, 0xFF after it).
  Chunk 0, the backdrop (x014_backdrop: drawn twice as wide into VDP2's bitmap): 256 colours and 256 x 128 8-bit
    pixels; on S1 a 4-byte header ('0  \\n' / '1  \\n'), 128 or 256 colours and 512 x 128 pixels.
  Chunk 1, the ground's geometry (x014_stage_setup, x014_stage_draw): {u32 placements, u32 parts} (offsets from the
    chunk); placements 32 bytes {s16 part, s16 angle x, y, z (0x10000 a turn), 16.16 position x, y, z, 16.16 scale x,
    y, z} ended by part -1; parts: PDATAs {points, count, polygons, count, attributes} (offsets) ended by -1, the SGL
    tables as in the maps (tools/data/mpdmodel.py); a textured polygon's texture is the stage's texture number.
  Chunk 2, the textures: {0x14, count, bytes, 0, 0}, per texture {width, height, offset / 8, (width / 8) << 8 |
    height}, then one word-LZSS stream of the 16-bit pictures back to back (S1, S2 and a few S3 files: a word in
    front, 0x14 + 8 x count, and the stream's length before it).
BTLENKEI.DAT (S2, S3, PD; X014 0x06090524): 64 KB slots, entry n at n << 16 (S2: after a 0x800-byte directory of
{offset, size, room, 0}): 256 colours, then the 512 x 256 8-bit picture as one word-LZSS stream; the rest of the slot
zero (S2: what the original tool's buffer held). X4ENnnn.BIN (S1): 256 colours and the 512 x 256 picture, plain;
a 'dummy' text where a scenery has none.

The editable form, DIR/<disc>/stages/ and DIR/<disc>/backgrounds/ (DIR = Work/data; game data, never into the repo):
  stages/<FILE>/backdrop.png       the backdrop, 8-bit indexed with its palette
  stages/<FILE>/textures/<n>.png   each texture, RGBA (alpha 255 = bit 15, 0 = colour 0)
  stages/<FILE>/<FILE>.gltf (+ .bin)   the ground: a mesh per part, a node per placement ('stage inst <n>')
  stages/manifests/<FILE>.json     the machine file (directory, sizes, the geometry's layout and what glTF lacks)
  backgrounds/<FILE>_<n>.png       each background, 8-bit indexed with its palette (bit 15 of the colours in the
                                   manifest); backgrounds/manifests/<FILE>.json"""
import os, sys, struct, argparse, hashlib, collections, math, shutil, zlib, base64
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, lzss, manifest, pngio, mpdmodel, mpd                   # noqa: E402
from sprites import png_write, png_read                              # noqa: E402

SECTOR = 0x800
u16 = lambda b, o: struct.unpack_from('>H', b, o)[0]
u32 = lambda b, o: struct.unpack_from('>I', b, o)[0]


def room(n): return (n + SECTOR - 1) // SECTOR * SECTOR


# ------------------------------------------------------------------------------------------------ stage geometry
def angle(raw): return (raw - 65536 if raw >= 32768 else raw) / 32768.0 * math.pi


def mat(ax, ay, az):
    """the Saturn's T Rz Ry Rx S (SGL's slRotZ, slRotY, slRotX in x014_stage_draw), in glTF axes (-x, -y, z)"""
    def rx(t): c, s = math.cos(t), math.sin(t); return [[1, 0, 0], [0, c, -s], [0, s, c]]
    def ry(t): c, s = math.cos(t), math.sin(t); return [[c, 0, s], [0, 1, 0], [-s, 0, c]]
    def rz(t): c, s = math.cos(t), math.sin(t); return [[c, -s, 0], [s, c, 0], [0, 0, 1]]
    mul = lambda A, B: [[sum(A[i][k] * B[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
    R = mul(mul(rz(angle(az)), ry(angle(ay))), rx(angle(ax)))
    G = (-1, -1, 1)
    return [[G[i] * R[i][j] * G[j] for j in range(3)] for i in range(3)]


class StageConv:
    """a placement record [angle x, y, z, x, y, z, scale x, y, z] <-> a glTF node's translation, rotation, scale"""
    @staticmethod
    def node_trs(rec):
        ax, ay, az, x, y, z, sx, sy, sz = rec[:9]
        return ([-x / 65536.0, -y / 65536.0, z / 65536.0], mpdmodel.quat(mat(ax, ay, az)),
                [sx / 65536.0, sy / 65536.0, sz / 65536.0])

    @staticmethod
    def rec_of(t, r, s):
        R = mpdmodel.quat_matrix(r)
        G = (-1, -1, 1)
        R = [[G[i] * R[i][j] * G[j] for j in range(3)] for i in range(3)]          # back to Saturn axes
        ay = math.asin(max(-1.0, min(1.0, -R[2][0])))
        ax = math.atan2(R[2][1], R[2][2]); az = math.atan2(R[1][0], R[0][0])
        raw = lambda a: round(a / math.pi * 32768) & 0xFFFF
        return [raw(ax), raw(ay), raw(az), -round(t[0] * 65536), -round(t[1] * 65536), round(t[2] * 65536)] + \
            [round(v * 65536) for v in s]


CONV = StageConv()


def parse_geometry(c):
    """chunk 1 -> (structure like mpdmodel's, layout)"""
    fp, fl = u32(c, 0), u32(c, 4)
    def off(p, n):
        if not (0 <= p and p + n <= len(c)): raise ValueError(f'offset {p:#x} outside the chunk')
        return p
    places, o = [], fp
    while u16(c, o) != 0xFFFF:
        v = struct.unpack_from('>4h6i', c, o)
        places.append(v); o += 32
        if len(places) > 4096: raise ValueError('placements without end')
    pterm = c[o + 2:o + 4]
    pds, o = [], fl
    while u32(c, o) != 0xFFFFFFFF:
        pds.append(struct.unpack_from('>5I', c, o)); o += 20
    tabs = {'pts': {}, 'polys': {}, 'attrs': {}}
    for pp, np_, qp, nq, ap in pds:
        for kind, p, n, sz in (('pts', pp, np_, 12), ('polys', qp, nq, 20), ('attrs', ap, nq, 12)):
            off(p, sz * n); tabs[kind][p] = max(tabs[kind].get(p, 0), n)
    tix = {kind: {t: i for i, t in enumerate(sorted(tabs[kind]))} for kind in tabs}
    S = dict(insts=[dict(refs=[v[0]], rec=list(v[1:])) for v in places],
             pdatas=[dict(pts=tix['pts'][pp], np=np_, polys=tix['polys'][qp], nq=nq, attrs=tix['attrs'][ap])
                     for pp, np_, qp, nq, ap in pds])
    for kind, sz, fmt in (('pts', 12, '>3i'), ('polys', 20, '>3i4H'), ('attrs', 12, '>BBHHHHH')):
        S[kind] = [[list(struct.unpack_from(fmt, c, t + sz * j)) for j in range(tabs[kind][t])] for t in sorted(tabs[kind])]
    pieces = [(0, -8, 'head', 8), (fp, -(32 * len(places) + 4), 'place', 32 * len(places) + 4),
              (fl, -(20 * len(pds) + 4), 'plist', 20 * len(pds) + 4)]
    for kind, sz in (('pts', 12), ('polys', 20), ('attrs', 12)):
        for t, n in tabs[kind].items(): pieces.append((t, -sz * n, f'{kind}{tix[kind][t]}', sz * n))
    pieces.sort()
    order, gaps, pos, seen = [], {}, 0, set()
    for o, _, nm, n in pieces:
        if nm in seen: continue
        seen.add(nm)
        if o < pos:
            if n == 0: order.append([nm, o - pos]); continue
            raise ValueError(f'{nm} at {o:#x} overlaps the piece before')
        g = c[pos:o]
        if len(g) != -pos % 4 or any(g): gaps[len(order)] = len(g) if not any(g) else g.hex()
        order.append(nm); pos = o + n
    lay = dict(order=order, gaps={str(k): v for k, v in gaps.items()})
    if pterm != b'\0\0': lay['pterm'] = pterm.hex()
    if c[pos:] != bytes(-pos % 4): lay['tail'] = c[pos:].hex()
    return S, lay


def geometry_bytes(S, lay):
    sizes = {'head': 8, 'place': 32 * len(S['insts']) + 4, 'plist': 20 * len(S['pdatas']) + 4}
    for kind, sz in (('pts', 12), ('polys', 20), ('attrs', 12)):
        for i, t in enumerate(S[kind]): sizes[f'{kind}{i}'] = sz * len(t)
    order = list(lay['order']); names = [x if isinstance(x, str) else x[0] for x in order]
    for nm in sizes:
        if nm not in names: order.append(nm); names.append(nm)
    same = names == [x if isinstance(x, str) else x[0] for x in lay['order']]
    gaps = {int(k): v for k, v in lay['gaps'].items()} if same else {}
    offs, pos = {}, 0
    for i, x in enumerate(order):
        nm = x if isinstance(x, str) else x[0]
        if nm not in sizes: continue
        if not isinstance(x, str): offs[nm] = pos + x[1]; continue
        g = gaps.get(i)
        pos += (g if isinstance(g, int) else len(g) // 2) if g is not None else -pos % 4
        offs[nm] = pos; pos += sizes[nm]
    out = bytearray(pos)
    for i, x in enumerate(order):
        g = gaps.get(i)
        if isinstance(g, str) and isinstance(x, str) and x in offs:
            gb = bytes.fromhex(g); out[offs[x] - len(gb):offs[x]] = gb
    put = lambda nm, d: out.__setitem__(slice(offs[nm], offs[nm] + len(d)), d)
    put('head', struct.pack('>II', offs['place'], offs['plist']))
    put('place', b''.join(struct.pack('>4h6i', x['refs'][0], *x['rec'][:9]) for x in S['insts']) + b'\xff\xff' +
        bytes.fromhex(lay.get('pterm', '0000')))
    put('plist', b''.join(struct.pack('>5I', offs[f'pts{p["pts"]}'], p['np'], offs[f'polys{p["polys"]}'], p['nq'],
                                      offs[f'attrs{p["attrs"]}']) for p in S['pdatas']) + b'\xff\xff\xff\xff')
    for kind, fmt in (('pts', '>3i'), ('polys', '>3i4H'), ('attrs', '>BBHHHHH')):
        for i, t in enumerate(S[kind]): put(f'{kind}{i}', b''.join(struct.pack(fmt, *v) for v in t))
    return bytes(out) + (bytes.fromhex(lay['tail']) if 'tail' in lay else bytes(-len(out) % 4))


# ------------------------------------------------------------------------------------------------ stage textures
def textures_read(c):
    """chunk 2 -> (front word or None, count, [(w, h, offset / 8, size word)], pixels (words), note, extra)"""
    front = None; o = 0
    if u32(c, 4) == 0x14 and u32(c, 0) == 0x14 + 8 * u32(c, 8): front = u32(c, 0); o = 4      # S1 / S2 layout
    h0, cnt, total, z1, z2 = struct.unpack_from('>5I', c, o)
    if h0 != 0x14 or z1 or z2: raise ValueError('texture directory head')
    ents = [list(struct.unpack_from('>4H', c, o + 0x14 + 8 * k)) for k in range(cnt)]
    s = o + 0x14 + 8 * cnt
    length = None
    if front is not None:
        if front != 0x14 + 8 * cnt: raise ValueError(f'front word {front:#x}')
        length = u32(c, s); s += 4
    words, end = lzss.decode(c, s)
    raw = c[s:end]
    enc = mpd.lz_encode(words)
    note = '' if enc == raw else lzss.tail_note(words, c, s)
    if note is None: raise ValueError('the texture stream does not re-encode')
    if note: mpd._ENC[(hashlib.sha1(struct.pack(f'>{len(words)}H', *words)).digest(), note)] = bytes(raw)
    return dict(front=front is not None, length=length, total=total, ents=ents, words=words, note=note, end=end)


# ------------------------------------------------------------------------------------------------ one stage
def read_stage(tag, name, b, outdir, st):
    base = name[:-4]; sdir = os.path.join(outdir, base)
    m = dict(format='stage', file=name, length=len(b))
    if len(b) < SECTOR:
        m['dummy'] = b.hex(); st['dummies'] += 1; return m
    ents = []
    for k in range(SECTOR // 16):
        e = struct.unpack_from('>4I', b, 16 * k)
        if e == (0, 0, 0, 0): break
        ents.append(list(e))
    if any(b[16 * len(ents):SECTOR]): raise ValueError('directory past its entries')
    pos = SECTOR
    for k, (o, s, r, z) in enumerate(ents):
        if o != pos or r != room(s) or z: raise ValueError(f'chunk {k}: {o:#x} {s:#x} {r:#x}')
        if b[o + s:o + r] != b'\xff' * (r - s): raise ValueError(f'chunk {k}: fill not 0xFF')
        pos = o + r
    if pos != len(b) or len(ents) != 3: raise ValueError('not three chunks to the end')
    c0, c1, c2 = (b[o:o + s] for o, s, r, z in ents)
    os.makedirs(os.path.join(sdir, 'textures'), exist_ok=True)
    # the backdrop
    if tag == 'S1':
        head = c0[:4]; ncol = (len(c0) - 4 - 0x10000) // 2; pal = list(struct.unpack_from(f'>{ncol}H', c0, 4))
        px = c0[4 + 2 * ncol:]; W = 512
    else:
        head = b''; ncol = 256; pal = list(struct.unpack_from('>256H', c0, 0)); px = c0[0x200:]; W = 256
    if len(px) % W: raise ValueError('backdrop size')
    mpd.png_indexed(os.path.join(sdir, 'backdrop.png'), W, len(px) // W, px, pal + [0] * (256 - len(pal)))
    m['backdrop'] = dict(head=head.hex(), colours=ncol, width=W, hi=mpd.hi_bits(pal + [0] * (256 - ncol)))
    m['backdrop']['bytes'] = len(px)
    # the textures
    T = textures_read(c2)
    data = struct.pack(f'>{len(T["words"])}H', *T['words'])
    texs = []
    for k, (w, h, o8, sz) in enumerate(T['ents']):
        n = w * h
        pix = list(struct.unpack_from(f'>{n}H', data, 8 * o8)) if n else []
        png_write(os.path.join(sdir, 'textures', f'{k:02d}.png'), max(w, 1), max(h, 1), pix or [0])
        texs.append([w, h])
        if o8 != (sum(a * b_ for a, b_ in texs[:-1]) * 2) // 8 or sz != ((w // 8) << 8 | h):
            raise ValueError(f'texture {k}: offset or size word off the rule')
    expect = sum(w * h * 2 for w, h in texs)
    m['textures'] = dict(sizes=texs, front=T['front'], lz=T['note'])
    if len(data) != expect: m['textures']['extra'] = data[expect:].hex()
    if T['total'] != len(data): m['textures']['total'] = T['total']
    if T['length'] is not None:
        m['textures']['length'] = T['length']
    tail2 = c2[T['end']:]
    if tail2: m['textures']['tail'] = tail2.hex()
    st['textures'] += len(texs)
    # the geometry
    S, lay = parse_geometry(c1)
    if geometry_bytes(S, lay) != c1: raise ValueError('the geometry does not rebuild')
    B = mpdmodel.Builder({('', k): f'textures/{k:02d}.png' for k in range(len(texs))})
    part = mpdmodel.add_set(B, 'stage', '', S, CONV)
    B.g.save(os.path.join(sdir, f'{base}.gltf'))
    m['geometry'] = dict(layout=lay, tables=mpdmodel.tables_of(S), kinds=[list(k) for k in B.kinds], **part)
    st['parts'] += len(S['pdatas']); st['placements'] += len(S['insts'])
    st['polygons'] += sum(p['nq'] for p in S['pdatas'])
    st['stages'] += 1
    return m


def build_stage(m, srcdir):
    if 'dummy' in m: return bytes.fromhex(m['dummy'])
    base = m['file'][:-4]; sdir = os.path.join(srcdir, base)
    bd = m['backdrop']
    W, H, px, pal = mpd.read_indexed(os.path.join(sdir, 'backdrop.png'))
    if W != bd['width'] or W * H < bd['bytes']: raise ValueError(f'{base}: the backdrop is {W} x {H}')
    pal = (pal + [(0, 0, 0)] * 256)[:256]
    cols = mpd.with_hi(pal, bd['hi'])[:bd['colours']]
    c0 = bytes.fromhex(bd['head']) + struct.pack(f'>{len(cols)}H', *cols) + bytes(px[:bd['bytes']])
    T = m['textures']
    data = b''
    ents = []
    for k, (w, h) in enumerate(T['sizes']):
        pix = []
        if w * h:
            Wt, Ht, pix = png_read(os.path.join(sdir, 'textures', f'{k:02d}.png'))
            if (Wt, Ht) != (w, h): raise ValueError(f'{base} texture {k}: {Wt} x {Ht}, not {w} x {h}')
        ents.append(struct.pack('>4H', w, h, len(data) // 8, (w // 8) << 8 | h))
        data += struct.pack(f'>{len(pix)}H', *pix)
    data += bytes.fromhex(T.get('extra', ''))
    stream = mpd.lz_write(data, T['lz'])
    head = struct.pack('>5I', 0x14, len(ents), T.get('total', len(data)), 0, 0) + b''.join(ents)
    if T['front']:
        head = struct.pack('>I', 0x14 + 8 * len(ents)) + head + struct.pack('>I', T.get('length', len(stream)))
    c2 = head + stream + bytes.fromhex(T.get('tail', ''))
    G = m['geometry']
    R = mpdmodel.Read(os.path.join(sdir, f'{base}.gltf'))
    S = mpdmodel.read_set(R, 'stage', G, G['tables'], [tuple(x) for x in G['kinds']], [], CONV)
    for x in S['insts']: x['rec'] = x['rec'][:9]
    c1 = geometry_bytes(S, G['layout'])
    out = bytearray(SECTOR); pos = SECTOR; k = 0
    for c in (c0, c1, c2):
        struct.pack_into('>4I', out, 16 * k, pos, len(c), room(len(c)), 0); k += 1
        out += c + b'\xff' * (room(len(c)) - len(c)); pos += room(len(c))
    return bytes(out)


# ------------------------------------------------------------------------------------------------ backgrounds
def read_backgrounds(tag, name, b, outdir, st):
    m = dict(format='background', file=name, length=len(b))
    if name.startswith('X4EN'):
        if len(b) < 0x200: m['dummy'] = b.hex(); st['dummies'] += 1; return m
        pal = list(struct.unpack_from('>256H', b, 0)); px = b[0x200:]
        if len(px) % 512: raise ValueError('picture size')
        mpd.png_indexed(os.path.join(outdir, f'{name[:-4]}_0.png'), 512, len(px) // 512, px, pal)
        m['entries'] = [dict(hi=mpd.hi_bits(pal), bytes=len(px), plain=True)]
        st['backgrounds'] += 1
        return m
    base = 0
    if tag == 'S2':
        base = SECTOR; m['directory'] = True
    n = (len(b) - base) >> 16
    if base + (n << 16) != len(b): raise ValueError('not whole 64 KB slots')
    ents = []
    dirs = []
    for k in range(n):
        o = base + (k << 16); e = b[o:o + 0x10000]
        pal = list(struct.unpack_from('>256H', e, 0))
        words, end = lzss.decode(e, 0x200)
        raw = e[0x200:end]
        enc = mpd.lz_encode(words)
        note = '' if enc == raw else lzss.tail_note(words, e, 0x200)
        if note is None: raise ValueError(f'entry {k}: the stream does not re-encode')
        if note: mpd._ENC[(hashlib.sha1(struct.pack(f'>{len(words)}H', *words)).digest(), note)] = bytes(raw)
        px = struct.pack(f'>{len(words)}H', *words)
        mpd.png_indexed(os.path.join(outdir, f'{name[:-4]}_{k}.png'), 512, len(px) // 512, px, pal)
        en = dict(hi=mpd.hi_bits(pal), bytes=len(px))
        if note: en['lz'] = note
        fill = e[end:]
        if any(fill): en['fill'] = mpd.b64(fill)
        ents.append(en); dirs.append((o, end))
        st['backgrounds'] += 1; st['lz streams'] += 1
    if base:
        want = bytearray(SECTOR)
        for k, (o, end) in enumerate(dirs):
            struct.pack_into('>4I', want, 16 * k, o, end, room(end), 0)
        if bytes(want) != b[:SECTOR]: m['directory_raw'] = b[:SECTOR].hex()
    m['entries'] = ents
    return m


def build_backgrounds(m, srcdir):
    if 'dummy' in m: return bytes.fromhex(m['dummy'])
    name = m['file']; out = bytearray()
    if name.startswith('X4EN'):
        e = m['entries'][0]
        W, H, px, pal = mpd.read_indexed(os.path.join(srcdir, f'{name[:-4]}_0.png'))
        cols = mpd.with_hi((pal + [(0, 0, 0)] * 256)[:256], e['hi'])
        return struct.pack('>256H', *cols) + bytes(px[:e['bytes']])
    d = bytearray()
    base = SECTOR if m.get('directory') else 0
    out = bytearray(base)
    for k, e in enumerate(m['entries']):
        W, H, px, pal = mpd.read_indexed(os.path.join(srcdir, f'{name[:-4]}_{k}.png'))
        if W != 512 or W * H != e['bytes']: raise ValueError(f'{name} entry {k}: {W} x {H}, not 512 x {e["bytes"] // 512}')
        cols = mpd.with_hi((pal + [(0, 0, 0)] * 256)[:256], e['hi'])
        slot = struct.pack('>256H', *cols) + mpd.lz_write(bytes(px), e.get('lz', ''))
        if len(slot) > 0x10000: raise ValueError(f'{name} entry {k}: {len(slot):#x} bytes, more than its 64 KB slot')
        end = len(slot)
        fill = mpd.unb64(e['fill']) if 'fill' in e else b''
        slot += fill if len(fill) == 0x10000 - end else bytes(0x10000 - end)
        if base: struct.pack_into('>4I', out, 16 * k, len(out), end, room(end), 0)
        out += slot
    if 'directory_raw' in m: out[:SECTOR] = bytes.fromhex(m['directory_raw'])
    return bytes(out)


# ------------------------------------------------------------------------------------------------ the run
def build(srcdir, names=None):
    out = {}
    for name, m in manifest.all_in(srcdir).items():
        if names is not None and name not in names: continue
        out[name] = build_stage(m, srcdir) if m['format'] == 'stage' else build_backgrounds(m, srcdir)
    return out


def extract(tag, root):
    d = common.disc(tag)
    lines, ok = [], True
    for kind, sel in (('stages', lambda n: n.startswith('X2ST')),
                      ('backgrounds', lambda n: n == 'BTLENKEI.DAT' or n.startswith('X4EN'))):
        outdir = os.path.join(root, tag, kind)
        if os.path.isdir(outdir): shutil.rmtree(outdir)
        os.makedirs(os.path.join(outdir, 'manifests'), exist_ok=True)
        names = sorted(n for n in d.files if sel(n))
        if not names: continue
        st = collections.Counter(); st['notes'] = []
        for n in names:
            b = d.read(n)
            m = (read_stage if kind == 'stages' else read_backgrounds)(tag, n, b, outdir, st)
            manifest.write(manifest.path(outdir, n), m)
        built = build(outdir)
        bad = [n for n in names if built.get(n) != d.read(n)]
        ok &= not bad
        total = sum(len(d.read(n)) for n in names)
        lines.append(f'{tag} {kind}: {len(names)} files ({total:,} bytes): {len(names) - len(bad)} rebuilt byte-identical'
                     + (f', DIFFERENT: {" ".join(bad[:20])}' if bad else ''))
        if kind == 'stages':
            lines.append(f'    {st["stages"]} stages ({st["dummies"]} dummy files), {st["textures"]} textures, '
                         f'{st["parts"]} parts in glTF ({st["polygons"]} polygons), {st["placements"]} placements')
        else:
            lines.append(f'    {st["backgrounds"]} pictures ({st["dummies"]} dummy files)')
    return lines, ok


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--build', nargs=2, metavar=('SRC', 'OUTDIR'))
    a = ap.parse_args()
    if a.build:
        os.makedirs(a.build[1], exist_ok=True)
        for n, b in build(a.build[0]).items():
            with open(os.path.join(a.build[1], n), 'wb') as f: f.write(b)
            print(n, len(b), hashlib.sha1(b).hexdigest())
        return
    report, ok = [], True
    for tag in a.discs.split(','):
        lines, good = extract(tag, a.out); ok &= good
        print('\n'.join(lines), flush=True); report += lines
    if a.discs == ','.join(common.TAGS):
        with open(os.path.join(a.out, 'stages_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
            f.write('Combat stages and backgrounds: images + glTF + manifests -> files, compared with the disc '
                    '(tools/data/stages.py)\n\n' + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
