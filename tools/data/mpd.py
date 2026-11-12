"""Maps (*.MPD, docs/DATA_FORMATS.md §6e): every map of a disc as CSV (what a user paints: cells, tiles, heights),
images (textures, animation frames, ground and sky planes), geometry (glTF 2.0: the models, tools/data/mpdmodel.py)
and a machine manifest per map; the writer rebuilds every map byte for byte.

    python -I tools/data/mpd.py [--discs S1,S2,S3,PD] [--files PREFIX] [--out DIR]     # extract + round trip
    python -I tools/data/mpd.py --build DIR/<disc>/maps OUTDIR                         # rebuild from edited files

The file (loaded at 0x00290000; pointers are 0x00290000 + file offset). 0x0000-0x2000: the header area: u32 at 0
points at the header's pointer, which points at the header; the header (0x58 bytes on S1 / S2, 0x60 on S3 / PD:
flags, pointers to the light palette and direction, the palette adjustment, model switch groups, the texture
animations, the gradient, the ground animation, the chest, locked chest and barrel models, the ignored and 8-bit
texture lists, the ground, sky and texture palettes (256 colours each), the ground plane's place, the camera and
battle boundaries; sf3tools' MPD_Header) and the small tables it points at. 0x2000: the chunk directory, 32 x {u32
address, u32 size} (20 entries used on S1, 22 on S2 on, the rest zero; an empty chunk: size 0 at the running
address). The chunks follow from 0x2100 back to back, each on 4 bytes (zero fill), the file ends with the last one.
Chunks: 1 models (read in place, pointers 0x0029xxxx; S2 on: models kept low or extra models), 2 the surface model
(0xCF00 bytes: tile words, vertex normals, vertex heights), 3 the animated textures' frames (word-LZSS streams back to
back on 4 bytes), 5 the surface data (word-LZSS, 0x7000 bytes: walk corner heights, cell words, event grid), 6-10
the textures (word-LZSS: u16 count, u16 first id, {u8 width, u8 height, u16 offset} each, the pixels: 16-bit, or
8-bit on S3 / PD where the header's list says so), 11-13 the chest, locked chest and barrel textures, 14-15 the
ground (or background) plane (512-wide 8-bit picture, or 8 x 8 tiles with flag 0x1000), 16 and 19 its tile maps,
17-18 the sky (or foreground tiles), 19 on S1 maps with flag 0x0080 the Titan's model (chunk 10 its textures), 20
the models copied to 0x060A0000 (pointers 0x060Axxxx) or the surface model (flag 0x8000), 21 extra textures.

The editable form, DIR/<disc>/maps/ (DIR = Work/data; game data, never into the repository):
  <MAP>/cells.csv        the 64 x 64 cells (chunk 5): terrain type, flags (0x40 a steep step allowed), event byte
                         (type << 4 | id: the scene file says what each id does), height, the four corner heights
  <MAP>/tiles.csv        the surface tiles (maps with a surface model): texture, rotation, flips, flat
  <MAP>/vertices.csv     the surface model's 65 x 65 vertex heights
  <MAP>/textures/<chunk>_<id>.png   each texture: RGBA (16-bit colours: alpha 255 = bit 15, 0 = colour 0, 128 a
                         colour without bit 15) or indexed (8-bit, the texture palette as a copy)
  <MAP>/frames/<n>.png   the animated textures' frames (chunk 3), the same way
  <MAP>/planes/<chunks>.png   ground, background and sky planes: 8-bit indexed with their palette (a tiled plane's
                         8 x 8 tiles 64 to a row); <MAP>/planes/tilemap_<chunk>.csv its tile maps (tile numbers)
  <MAP>/<MAP>.gltf (+ .bin)   the models (tools/data/mpdmodel.py)
  map_settings.csv       one row per map: the header's settings a user changes (view distance, ground plane place,
                         light direction, camera and battle boundaries)
  manifests/<MAP>.MPD.json   the machine file: the header area's bytes (the parts the files above hold left out),
                         the directory, per chunk its kind and layout, LZSS notes, palettes' bit 15, the vertex
                         normals, the texture animations' table"""
import os, sys, struct, argparse, hashlib, zlib, base64, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, lzss, manifest, pngio                                  # noqa: E402
from sprites import png_write, png_read                              # noqa: E402

BASE, HIGH = 0x00290000, 0x060A0000
DIR, FIRST, HEAD_END = 0x2000, 0x2100, 0x2000
N = 64
SURFACE = 0xCF00
u16 = lambda b, o: struct.unpack_from('>H', b, o)[0]
s16 = lambda b, o: struct.unpack_from('>h', b, o)[0]
u32 = lambda b, o: struct.unpack_from('>I', b, o)[0]
TERRAIN = ['no entry', 'air', 'grassland', 'dirt', 'dark grass', 'forest', 'brown mountain', 'desert',
           'grey mountain', 'water', "can't stay", 'sand', 'enemy only', 'player only', 'unknown E', 'unknown F']
EVENTS = {1: 'exit', 2: 'step-on', 3: 'examine', 5: 'prefetch exit', 8: 'examine', 9: 'examine', 10: 'examine',
          11: 'examine'}
FLAG_TILED_GROUND, FLAG_TILED_FG = 0x1000, 0x0010


# ------------------------------------------------------------------------------------------------ the header
def layout(tag):
    """the header's fields (offsets from the header) on a disc's layout (sf3tools MPD_Header; S1 and S2 share one)"""
    L = dict(lightpal=0x04, lightpos=0x08, adjust=0x0C, view=0x10, switch=0x14, anims=0x18, gradient=0x1C,
             groundanim=0x20, chest=0x24, lchest=0x28, barrel=0x2C, rot=0x30, ignored=0x38, pal1=0x3C, pal2=0x40)
    if tag in ('S3', 'PD'): L.update(pal3=0x44, indexed=0x48, ground=0x4C, bounds=0x5C, size=0x60)
    else: L.update(ground=0x44, bounds=0x54, size=0x58)
    return L


def header_at(b):
    hp = u32(b, 0) - BASE
    if not 0 <= hp < HEAD_END - 4: raise ValueError('no header pointer')
    h = u32(b, hp) - BASE
    if not 0 <= h < HEAD_END: raise ValueError('no header')
    return hp, h


def ptr(b, h, L, name):
    """a header pointer's file offset inside the header area, or None"""
    if name not in L: return None
    v = u32(b, h + L[name])
    return v - BASE if BASE <= v < BASE + HEAD_END else None


# the settings a user edits (map_settings.csv): (column, where, offset, signed)
def settings_fields(tag):
    L = layout(tag)
    out = [('view_distance', 'h', L['view'], False), ('models_rot_y', 'h', L['rot'], True),
           ('view_angle_min', 'h', L['rot'] + 2, True), ('view_angle_max', 'h', L['rot'] + 4, True),
           ('ground_x', 'h', L['ground'], True), ('ground_y', 'h', L['ground'] + 2, True),
           ('ground_z', 'h', L['ground'] + 4, True), ('ground_angle', 'h', L['ground'] + 6, False),
           ('background_x', 'h', L['ground'] + 0x0A, True), ('background_y', 'h', L['ground'] + 0x0C, True),
           ('light_pitch', 'lightpos', 0, True), ('light_yaw', 'lightpos', 2, True)]
    for k, nm in enumerate(('camera_x1', 'camera_y1', 'camera_x2', 'camera_y2', 'battle_x1', 'battle_y1', 'battle_x2',
                            'battle_y2')):
        out.append((nm, 'bounds', 2 * k, True))
    return out


SETTINGS_COLS = ['map', 'flags'] + [f[0] for f in settings_fields('S3')]


def settings_places(b, tag, h, L):
    """{column: (offset, signed)} of the settings this map has"""
    out = {}
    for nm, where, o, sg in settings_fields(tag):
        if where == 'h': out[nm] = (h + o, sg)
        else:
            p = ptr(b, h, L, where)
            if p is not None: out[nm] = (p + o, sg)
    return out


# ------------------------------------------------------------------------------------------------ colours
E5 = lambda c: (c << 3) | (c >> 2)


def rgb(v): return (E5(v & 31), E5(v >> 5 & 31), E5(v >> 10 & 31))
def from_rgb(c): return (c[2] >> 3) << 10 | (c[1] >> 3) << 5 | c[0] >> 3


def palette_at(b, o):
    return list(struct.unpack_from('>256H', b, o))


def grey(): return [(i, i, i) for i in range(256)]


def png_indexed(path, w, h, px, pal):
    pngio.write(path, w, h, px, [rgb(v) for v in pal] if pal else grey())


def read_indexed(path, w=None, h=None):
    W, H, px, pal = pngio.read(path)
    if pal is None: raise ValueError(f'{path}: an indexed (palette) PNG is needed')
    if w is not None and (W, H) != (w, h): raise ValueError(f'{path}: {W} x {H}, not {w} x {h}')
    return W, H, px, pal


def hi_bits(pal):
    """the palette's bit 15 as a note: 'set', 'clear' or a hex mask (bit k = colour k)"""
    m = sum(1 << k for k, v in enumerate(pal) if v & 0x8000)
    return 'set' if m == (1 << len(pal)) - 1 else 'clear' if m == 0 else f'{m:064x}'


def with_hi(cols, note):
    m = (1 << 256) - 1 if note == 'set' else 0 if note == 'clear' else int(note, 16)
    return [from_rgb(c) | (0x8000 if m >> k & 1 else 0) for k, c in enumerate(cols)]


# ------------------------------------------------------------------------------------------------ LZSS
_ENC = {}


def lz_encode(words, note=''):
    """word-LZSS (tools/data/lzss.py), remembered per input in this process"""
    k = (hashlib.sha1(struct.pack(f'>{len(words)}H', *words)).digest(), note)
    if k not in _ENC: _ENC[k] = lzss.encode(words, note)
    return _ENC[k]


def lz_read(c):
    """a chunk that is one word-LZSS stream -> (bytes, note), or None"""
    try: words, end = lzss.decode(c, 0)
    except ValueError: return None
    if end != len(c): return None
    enc = lz_encode(words)
    note = '' if enc == c else lzss.tail_note(words, c)
    if note is None: return None
    if note: _ENC[(hashlib.sha1(struct.pack(f'>{len(words)}H', *words)).digest(), note)] = bytes(c)
    return struct.pack(f'>{len(words)}H', *words), note


def lz_write(data, note):
    if len(data) & 1: raise ValueError('word-LZSS needs an even length')
    return lz_encode(list(struct.unpack(f'>{len(data) // 2}H', data)), note)


# ------------------------------------------------------------------------------------------------ chunk 5: cells
CELL_COLS = ['x', 'z', 'terrain', 'terrain_name', 'flags', 'event', 'event_kind', 'height', 'tl', 'tr', 'bl', 'br']


def cells_read(d):
    rows = []
    for z in range(N):
        for x in range(N):
            i = z * N + x
            br, bl, tl, tr = d[4 * i:4 * i + 4]
            w = u16(d, 0x4000 + 2 * i); ev = d[0x6000 + i]
            rows.append(dict(x=x, z=z, terrain=w & 15, terrain_name=TERRAIN[w & 15], flags=f'0x{w & 0xF0:02X}',
                             event=f'0x{ev:02X}', event_kind=(EVENTS.get(ev >> 4, f'type {ev >> 4}') + f' {ev & 15}') if ev else '',
                             height=w >> 8, tl=tl, tr=tr, bl=bl, br=br))
    return rows


def cells_write(rows):
    d = bytearray(0x7000); seen = set()
    for r in rows:
        x, z = int(r['x']), int(r['z'])
        if not (0 <= x < N and 0 <= z < N): raise ValueError(f'cells.csv: cell {x},{z} is off the map')
        i = z * N + x; seen.add(i)
        n = lambda c, hi=255: _byte(r, c, hi)
        d[4 * i:4 * i + 4] = bytes((n('br'), n('bl'), n('tl'), n('tr')))
        fl = n('flags')
        if fl & 0x0F: raise ValueError(f'cells.csv {x},{z}: flags {fl:#x} (the high nibble only: 0x10-0xF0)')
        struct.pack_into('>H', d, 0x4000 + 2 * i, n('height') << 8 | fl | n('terrain', 15))
        d[0x6000 + i] = n('event')
    if len(seen) != N * N: raise ValueError(f'cells.csv: {N * N - len(seen)} cells missing')
    return bytes(d)


def _byte(r, c, hi=255):
    v = common.number(r[c])
    if not 0 <= v <= hi: raise ValueError(f'{c} {v} out of range 0..{hi} (cell {r.get("x")},{r.get("z")})')
    return v


# ------------------------------------------------------------------------------------------------ the surface model
TILE_COLS = ['x', 'z', 'texture', 'rotation', 'flip_h', 'flip_v', 'flat', 'other']
VERT_COLS = ['x', 'z', 'height']


def tile_at(x, z): return 2 * ((z >> 2) * 256 + (x >> 2) * 16 + (z & 3) * 4 + (x & 3))


def copies(x, z):
    """the surface model's copies of vertex (x, z): indices into the 256 x 25 per-block arrays"""
    return [(bz * 16 + bx) * 25 + (z - 4 * bz) * 5 + (x - 4 * bx) for bz in range(16) for bx in range(16)
            if 0 <= x - 4 * bx <= 4 and 0 <= z - 4 * bz <= 4]


def surface_read(c):
    """-> (tiles rows, vertex rows, manifest part)"""
    tiles = []
    for z in range(N):
        for x in range(N):
            w = u16(c, tile_at(x, z)); f = w >> 8
            tiles.append(dict(x=x, z=z, texture=w & 0xFF, rotation=f & 3, flip_h=f >> 4 & 1, flip_v=f >> 5 & 1,
                              flat=f >> 7 & 1, other=f'0x{f & 0x4C:02X}' if f & 0x4C else ''))
    verts, odd, normals = [], [], bytearray()
    for z in range(N + 1):
        for x in range(N + 1):
            cs = copies(x, z)
            hs = [c[0xB600 + i] for i in cs]
            v = max(hs)
            verts.append(dict(x=x, z=z, height=v))
            odd += [[i, h] for i, h in zip(cs, hs) if h != v]
            ns = {bytes(c[0x2000 + 6 * i:0x2006 + 6 * i]) for i in cs}
            if len(ns) != 1: raise ValueError(f'vertex {x},{z}: its copies have different normals')
            normals += ns.pop()
    return tiles, verts, dict(height_copies=odd, normals=b64(bytes(normals)))


def surface_write(tiles, verts, m):
    c = bytearray(SURFACE)
    seen = set()
    for r in tiles:
        x, z = int(r['x']), int(r['z'])
        if not (0 <= x < N and 0 <= z < N): raise ValueError(f'tiles.csv: tile {x},{z} is off the map')
        seen.add((x, z))
        t = _byte(r, 'texture'); rot = _byte(r, 'rotation', 3)
        f = rot | _byte(r, 'flip_h', 1) << 4 | _byte(r, 'flip_v', 1) << 5 | _byte(r, 'flat', 1) << 7
        o = common.number(r['other']) if r.get('other', '').strip() else 0
        if o & ~0x4C: raise ValueError(f'tiles.csv {x},{z}: other {o:#x} (bits 0x04, 0x08, 0x40 only)')
        struct.pack_into('>H', c, tile_at(x, z), (f | o) << 8 | t)
    if len(seen) != N * N: raise ValueError(f'tiles.csv: {N * N - len(seen)} tiles missing')
    normals = unb64(m['normals'])
    hv = {}
    for r in verts:
        x, z = int(r['x']), int(r['z'])
        if not (0 <= x <= N and 0 <= z <= N): raise ValueError(f'vertices.csv: vertex {x},{z} is off the map')
        hv[x, z] = _byte(r, 'height')
    if len(hv) != (N + 1) ** 2: raise ValueError(f'vertices.csv: {(N + 1) ** 2 - len(hv)} vertices missing')
    k = 0
    for z in range(N + 1):
        for x in range(N + 1):
            for i in copies(x, z):
                c[0xB600 + i] = hv[x, z]
                c[0x2000 + 6 * i:0x2006 + 6 * i] = normals[6 * k:6 * k + 6]
            k += 1
    for i, h in m.get('height_copies', []): c[0xB600 + i] = h
    return bytes(c)


def b64(b): return base64.b64encode(zlib.compress(b, 9)).decode()
def unb64(s): return zlib.decompress(base64.b64decode(s))


# ------------------------------------------------------------------------------------------------ textures
def textures_read(d, indexed=()):
    """a texture chunk's content -> (first id, [(id, w, h, bpp, pixels)], tail bytes)"""
    cnt, first = u16(d, 0), u16(d, 2)
    if 4 + 4 * cnt > len(d): raise ValueError('texture table past the chunk')
    out, pos = [], 4 + 4 * cnt
    for t in range(cnt):
        w, h, off = d[4 + 4 * t], d[5 + 4 * t], u16(d, 6 + 4 * t)
        if off != pos: raise ValueError(f'texture {first + t} at {off:#x}, not {pos:#x}')
        nxt = u16(d, 10 + 4 * t) if t + 1 < cnt else len(d)
        if not w * h: bpp = 2
        elif nxt - off in (w * h, 2 * w * h): bpp = (nxt - off) // (w * h)
        elif t + 1 == cnt: bpp = 1 if (first + t) in indexed else 2
        else: raise ValueError(f'texture {first + t}: {nxt - off} bytes for {w} x {h}')
        if bpp not in (1, 2): raise ValueError(f'texture {first + t}: {bpp} bytes a pixel')
        n = w * h
        px = list(d[off:off + n]) if bpp == 1 else list(struct.unpack_from(f'>{n}H', d, off))
        if len(px) != n: raise ValueError(f'texture {first + t} runs past the chunk')
        out.append((first + t, w, h, bpp, px)); pos = off + n * bpp
    return first, out, d[pos:]


def textures_write(first, texs, tail):
    head = struct.pack('>HH', len(texs), first); body = b''; pos = 4 + 4 * len(texs)
    for tid, w, h, bpp, px in texs:
        if pos > 0xFFFF: raise ValueError(f'texture {tid}: past the 64 KB a texture chunk addresses')
        head += struct.pack('>BBH', w, h, pos)
        body += bytes(px) if bpp == 1 else struct.pack(f'>{len(px)}H', *px)
        pos += w * h * bpp
    return head + body + tail


def texture_png(path, w, h, bpp, px, pal):
    if bpp == 2: png_write(path, max(w, 1), max(h, 1), px if w * h else [0])
    else: png_indexed(path, max(w, 1), max(h, 1), px if w * h else [0], pal)


def texture_from_png(path, w, h, bpp):
    if bpp == 2:
        W, H, px = png_read(path)
    else:
        W, H, px, _ = read_indexed(path)
    if not w * h: return []
    if (W, H) != (w, h): raise ValueError(f'{path}: {W} x {H}, not {w} x {h} (a texture keeps its size)')
    return px


# ------------------------------------------------------------------------------------------------ planes
def tiles_to_image(d):
    """8 x 8 tiles back to back -> a 512-wide picture, 64 tiles to a row"""
    nt = len(d) // 64; rows = -(-nt // 64)
    img = bytearray(512 * 8 * rows)
    for t in range(nt):
        tx, ty = t % 64 * 8, t // 64 * 8
        for y in range(8): img[(ty + y) * 512 + tx:(ty + y) * 512 + tx + 8] = d[64 * t + 8 * y:64 * t + 8 * y + 8]
    return bytes(img)


def image_to_tiles(img, n):
    d = bytearray(n)
    for t in range(n // 64):
        tx, ty = t % 64 * 8, t // 64 * 8
        for y in range(8): d[64 * t + 8 * y:64 * t + 8 * y + 8] = img[(ty + y) * 512 + tx:(ty + y) * 512 + tx + 8]
    return bytes(d)


def tilemap_read(d):
    """a tile map chunk -> (CSV rows (a 64-wide block's rows, blocks 4 across), the manifest note)"""
    w = struct.unpack(f'>{len(d) // 2}H', d)
    halved = not any(v & 1 for v in w)
    nb = len(w) // 4096
    if nb * 4096 != len(w) or not nb: cols, grid = 64, [w[k:k + 64] for k in range(0, len(w), 64)]
    else:
        cols = 64 * min(4, nb); rows_n = 64 * -(-nb // 4)
        grid = [[0] * cols for _ in range(rows_n)]
        for k, v in enumerate(w):
            blk, cell = divmod(k, 4096)
            grid[blk // 4 * 64 + cell // 64][blk % 4 * 64 + cell % 64] = v
    rows = [{f'{c}': (v >> 1 if halved else v) for c, v in enumerate(r)} for r in grid]
    return rows, dict(words=len(w), halved=halved, cols=cols)


def tilemap_write(rows, m):
    n, cols, halved = m['words'], m['cols'], m['halved']
    grid = [[common.number(r[str(c)]) * (2 if halved else 1) for c in range(cols)] for r in rows]
    w = [0] * n
    if cols == 64 and (n % 4096 or n == 0) or n < 4096:
        flat = [v for r in grid for v in r]
        w = flat[:n]
    else:
        for k in range(n):
            blk, cell = divmod(k, 4096)
            w[k] = grid[blk // 4 * 64 + cell // 64][blk % 4 * 64 + cell % 64]
    if len(w) != n: raise ValueError('tile map: cells missing')
    for v in w:
        if not 0 <= v <= 0xFFFF: raise ValueError(f'tile map value {v} out of range')
    return struct.pack(f'>{n}H', *w)


# ------------------------------------------------------------------------------------------------ texture animations
def anims_read(b, at, wide):
    """the texture animation table at `at` -> ([{tex, w, h, timer, frames: [[offset, time]]}], its end, end words)"""
    sz = 4 if wide else 2; get = (lambda o: u32(b, o)) if wide else (lambda o: u16(b, o))
    END, NEXT = (0xFFFFFFFF, 0xFFFFFFFE) if wide else (0xFFFF, 0xFFFE)
    out, o = [], at
    while get(o) != END:
        a = dict(tex=get(o), w=get(o + sz), h=get(o + 2 * sz), timer=get(o + 3 * sz), frames=[]); o += 4 * sz
        while get(o) != NEXT:
            a['frames'].append([get(o), get(o + sz)]); o += 2 * sz
            if len(a['frames']) > 4096: raise ValueError('animation without end')
        o += sz; out.append(a)
        if len(out) > 256: raise ValueError('animation table without end')
    o += sz
    ends = 1
    if get(o) == END and (wide or o + sz <= HEAD_END): ends = 2; o += sz
    return out, o, ends


def anims_bytes(anims, wide, ends):
    f = '>I' if wide else '>H'; END, NEXT = (0xFFFFFFFF, 0xFFFFFFFE) if wide else (0xFFFF, 0xFFFE)
    out = b''
    for a in anims:
        out += b''.join(struct.pack(f, a[k]) for k in ('tex', 'w', 'h', 'timer'))
        for off, t in a['frames']: out += struct.pack(f, off) + struct.pack(f, t)
        out += struct.pack(f, NEXT)
    return out + struct.pack(f, END) * ends


# ------------------------------------------------------------------------------------------------ one map
CHUNK_NAMES = {1: 'models', 2: 'surface model', 3: 'frames', 5: 'surface', 6: 'textures', 7: 'textures', 8: 'textures',
               9: 'textures', 10: 'textures', 11: 'chest textures', 12: 'locked chest textures', 13: 'barrel textures',
               14: 'ground', 15: 'ground', 16: 'tile map', 17: 'sky', 18: 'sky', 19: 'tile map', 20: 'models',
               21: 'textures'}


def read_map(tag, name, b, outdir, st, settings_rows):
    """-> the map's manifest; writes the map's files"""
    import mpdmodel
    base = name[:-4]
    mdir = os.path.join(outdir, base)
    m = dict(format='mpd', file=name, length=len(b))
    hp, h = header_at(b)
    L = layout(tag)
    fl = u16(b, h)
    nent = max(k for k in range(32) if u32(b, DIR + 8 * k)) + 1
    if any(b[DIR + 8 * nent:FIRST]): raise ValueError('directory entries past the used ones')
    ents = [(u32(b, DIR + 8 * k) - BASE, u32(b, DIR + 8 * k + 4)) for k in range(nent)]
    pos = FIRST
    for k, (o, s) in enumerate(ents):
        if o != pos: raise ValueError(f'chunk {k} at {o:#x}, not {pos:#x}')
        pos2 = (pos + s + 3) & ~3
        if any(b[pos + s:pos2]): raise ValueError(f'chunk {k}: fill not zero')
        pos = pos2 if s else pos
    if pos != len(b): raise ValueError(f'the file ends at {len(b):#x}, the chunks at {pos:#x}')
    m['entries'] = nent
    holes = []                                                       # (offset, length) of the header area the files hold
    ok_layout = ptr(b, h, L, 'lightpal') == 0x0C and L['size'] + h <= HEAD_END
    pals = {}
    if ok_layout:
        for p in ('pal1', 'pal2', 'pal3'):
            o = ptr(b, h, L, p)
            if o is not None and o + 0x200 <= HEAD_END: pals[p] = o
    indexed = set()
    io = ptr(b, h, L, 'indexed') if ok_layout else None
    if io is not None:
        o = io
        while u16(b, o) != 0xFFFF and len(indexed) < 256: indexed.add(u16(b, o)); o += 2
    # chunks
    chunks, done = [], {}
    wide = tag in ('S3', 'PD')
    anim_at = ptr(b, h, L, 'anims') if ok_layout else None
    anims = None
    if anim_at is not None:
        try: anims, aend, ends = anims_read(b, anim_at, wide)
        except (ValueError, struct.error): anims = None
    for k, (o, s) in enumerate(ents):
        c = b[o:o + s]
        if not s: chunks.append(dict(kind='empty')); continue
        e = None
        try:
            e = read_chunk(tag, base, mdir, k, c, fl, b, pals, indexed, anims, st)
        except (ValueError, struct.error, IndexError, KeyError) as ex:
            st['notes'].append(f'{name} chunk {k}: kept as it is ({ex})')
        if e is None:
            os.makedirs(os.path.join(mdir, 'chunks'), exist_ok=True)
            with open(os.path.join(mdir, 'chunks', f'{k:02d}.bin'), 'wb') as f: f.write(c)
            e = dict(kind='raw', file=f'chunks/{k:02d}.bin'); st['raw chunks'] += 1
        e['size'] = s
        chunks.append(e)
    m['chunks'] = chunks
    # the planes' palettes: each owned by the first picture that shows it (the others carry a copy)
    taken = set(); m['palettes'] = {}
    for e in chunks:
        if e.get('kind') == 'plane' and e.get('palette') and pals[e['palette']] not in taken:
            e['owns'] = e['palette']; taken.add(pals[e['palette']]); m['palettes'][e['palette']] = pals[e['palette']]
            holes.append((pals[e['palette']], 0x200))
    if anims is not None and any(e.get('kind') == 'frames' for e in chunks):
        m['anims'] = dict(at=anim_at, wide=wide, ends=ends, table=anims)
        holes.append((anim_at, aend - anim_at))
    # the settings
    if ok_layout:
        places = settings_places(b, tag, h, L)
        row = dict(map=base, flags=f'0x{fl:04X}')
        for nm, (o, sg) in places.items():
            row[nm] = s16(b, o) if sg else u16(b, o); holes.append((o, 2))
        settings_rows.append(row)
        m['settings_at'] = {nm: [o, sg] for nm, (o, sg) in places.items()}
    # the models (chunks and the header's chest models)
    mpdmodel.extract_models(tag, name, b, m, mdir, st, holes)
    # the header area without the holes
    area = bytearray(b[:HEAD_END])
    for o, n in holes: area[o:o + n] = bytes(n)
    end = len(area.rstrip(b'\0'))
    m['head'] = bytes(area[:end]).hex()
    m['holes'] = sorted([o, n] for o, n in set(holes))
    m['header'] = h
    st['maps'] += 1
    return m


def read_chunk(tag, base, mdir, k, c, fl, b, pals, indexed, anims, st):
    import mpdmodel
    if k in (1, 19, 20) and not (k in (2, 20) and len(c) == SURFACE):
        e = mpdmodel.chunk_kind(tag, k, c, fl)
        if e is not None: return e
    if k in (2, 20) and len(c) == SURFACE:
        tiles, verts, sm = surface_read(c)
        common.write_csv(os.path.join(mdir, 'tiles.csv'), TILE_COLS, tiles)
        common.write_csv(os.path.join(mdir, 'vertices.csv'), VERT_COLS, verts)
        st['surface models'] += 1
        return dict(kind='surface model', **sm)
    if k == 3:
        return frames_read(mdir, c, anims, pals.get('pal3') and palette_at(b, pals['pal3']), st)
    r = lz_read(c)
    if r is None: return None
    d, note = r
    e = dict(lz=note)
    st['lz streams'] += 1; st['lz notes'] += bool(note)
    if k == 5:
        if len(d) != 0x7000: raise ValueError(f'the surface data is {len(d):#x} bytes')
        common.write_csv(os.path.join(mdir, 'cells.csv'), CELL_COLS, cells_read(d))
        e['kind'] = 'cells'; st['cell grids'] += 1
        return e
    if 6 <= k <= 13 or k == 21:
        first, texs, tail = textures_read(d, indexed if 6 <= k <= 10 else ())
        pal = palette_at(b, pals['pal3']) if 'pal3' in pals else None
        os.makedirs(os.path.join(mdir, 'textures'), exist_ok=True)
        tl = []
        for tid, w, h, bpp, px in texs:
            texture_png(os.path.join(mdir, 'textures', f'{k:02d}_{tid:03d}.png'), w, h, bpp, px, pal)
            tl.append([tid, w, h, bpp])
        st['textures'] += len(texs)
        e.update(kind='textures', first=first, textures=tl)
        if tail: e['tail'] = tail.hex()
        return e
    if k in (14, 15, 17, 18):
        tiled = bool(fl & (FLAG_TILED_GROUND if k < 17 else FLAG_TILED_FG))
        img = tiles_to_image(d) if tiled else d
        if len(img) % 512: img = img + bytes(-len(img) % 512)
        p = 'pal1' if k < 17 else 'pal2'
        pal = palette_at(b, pals[p]) if p in pals else None
        os.makedirs(os.path.join(mdir, 'planes'), exist_ok=True)
        png_indexed(os.path.join(mdir, 'planes', f'{k:02d}.png'), 512, len(img) // 512, img, pal)
        e.update(kind='plane', bytes=len(d), tiled=tiled)
        if pal is not None:
            e['palette'] = p; e['hi'] = hi_bits(pal)
        st['planes'] += 1
        return e
    if k in (16, 19):
        rows, tm = tilemap_read(d)
        os.makedirs(os.path.join(mdir, 'planes'), exist_ok=True)
        common.write_csv(os.path.join(mdir, 'planes', f'tilemap_{k:02d}.csv'), [str(i) for i in range(tm['cols'])], rows)
        e.update(kind='tile map', **tm); st['tile maps'] += 1
        return e
    return None


def frames_read(mdir, c, anims, pal, st):
    """chunk 3: word-LZSS streams back to back on 4 bytes; their sizes from the animation table"""
    dims = {}
    for a in anims or []:
        bpp = 1 if a['tex'] & 0x100 else 2
        for off, t in a['frames']: dims.setdefault(off, (a['w'], a['h'], bpp))
    p, out = 0, []
    os.makedirs(os.path.join(mdir, 'frames'), exist_ok=True)
    while p < len(c):
        words, e = lzss.decode(c, p)
        raw = c[p:e]
        enc = lz_encode(words)
        note = '' if enc == raw else lzss.tail_note(words, raw)
        if note is None: raise ValueError(f'frame at {p:#x}: no note reproduces it')
        if note: _ENC[(hashlib.sha1(struct.pack(f'>{len(words)}H', *words)).digest(), note)] = bytes(raw)
        d = struct.pack(f'>{len(words)}H', *words)
        w, h, bpp = dims.get(p, (len(d) // 2, 1, 2))
        if w * h * bpp != len(d): w, h, bpp = len(d) // 2, 1, 2
        px = list(d) if bpp == 1 else list(struct.unpack(f'>{len(d) // 2}H', d))
        n = len(out)
        texture_png(os.path.join(mdir, 'frames', f'{n:03d}.png'), w, h, bpp, px, pal)
        fr = dict(at=p, w=w, h=h, bpp=bpp)
        if note: fr['lz'] = note
        e2 = (e + 3) & ~3
        if any(c[e:e2]): fr['fill'] = c[e:e2].hex()           # the original tool's buffer held these
        out.append(fr)
        p = e2
        st['frames'] += 1; st['lz streams'] += 1
    return dict(kind='frames', frames=out)


# ------------------------------------------------------------------------------------------------ the writer
def build_map(m, srcdir, settings):
    import mpdmodel
    base = m['file'][:-4]
    mdir = os.path.join(srcdir, base)
    head = bytearray(HEAD_END)
    hb = bytes.fromhex(m['head']); head[:len(hb)] = hb
    tag_layout = m.get('layout')
    chunks = []
    frame_offsets = {}
    pals = {}
    for k, e in enumerate(m['chunks']):
        kind = e['kind']
        if kind == 'empty': chunks.append(b''); continue
        if kind == 'raw':
            with open(os.path.join(mdir, e['file']), 'rb') as f: chunks.append(f.read()); continue
        if kind == 'cells':
            chunks.append(lz_write(cells_write(common.read_csv(os.path.join(mdir, 'cells.csv'))[1]), e['lz'])); continue
        if kind == 'surface model':
            chunks.append(surface_write(common.read_csv(os.path.join(mdir, 'tiles.csv'))[1],
                                        common.read_csv(os.path.join(mdir, 'vertices.csv'))[1], e)); continue
        if kind == 'textures':
            texs = [(tid, w, h, bpp, texture_from_png(os.path.join(mdir, 'textures', f'{k:02d}_{tid:03d}.png'), w, h, bpp))
                    for tid, w, h, bpp in e['textures']]
            chunks.append(lz_write(textures_write(e['first'], texs, bytes.fromhex(e.get('tail', ''))), e['lz'])); continue
        if kind == 'plane':
            W, H, px, pal = read_indexed(os.path.join(mdir, 'planes', f'{k:02d}.png'))
            if W != 512: raise ValueError(f'{base} plane {k}: 512 pixels wide')
            img = bytes(px)
            d = image_to_tiles(img, e['bytes']) if e['tiled'] else img[:e['bytes']]
            if len(d) != e['bytes']: raise ValueError(f'{base} plane {k}: the picture is too small')
            if e.get('owns'):
                pals[e['owns']] = with_hi(pal + [(0, 0, 0)] * (256 - len(pal)), e['hi'])
            chunks.append(lz_write(d, e['lz'])); continue
        if kind == 'tile map':
            rows = common.read_csv(os.path.join(mdir, 'planes', f'tilemap_{k:02d}.csv'))[1]
            chunks.append(lz_write(tilemap_write(rows, e), e['lz'])); continue
        if kind == 'frames':
            c = bytearray()
            for n, fr in enumerate(e['frames']):
                px = texture_from_png(os.path.join(mdir, 'frames', f'{n:03d}.png'), fr['w'], fr['h'], fr['bpp'])
                d = bytes(px) if fr['bpp'] == 1 else struct.pack(f'>{len(px)}H', *px)
                frame_offsets[fr['at']] = len(c)
                c += lz_write(d, fr.get('lz', ''))
                fill = bytes.fromhex(fr.get('fill', ''))
                c += fill if len(fill) == -len(c) % 4 else bytes(-len(c) % 4)
            chunks.append(bytes(c)); continue
        if kind == 'models':
            chunks.append(mpdmodel.build_chunk(m, k, e, mdir, head)); continue
        raise ValueError(f'{base} chunk {k}: unknown kind {kind}')
    # the header area: palettes, the animation table, the settings, the chest models
    for p, cols in pals.items():
        o = m['palettes'][p]
        struct.pack_into('>256H', head, o, *cols)
    if 'anims' in m:
        A = m['anims']
        tb = [dict(a, frames=[[frame_offsets.get(off, off), t] for off, t in a['frames']]) for a in A['table']]
        data = anims_bytes(tb, A['wide'], A['ends'])
        span = [n for o, n in m['holes'] if o == A['at']]
        if span and len(data) != span[0]: raise ValueError(f'{base}: the texture animation table changed size')
        head[A['at']:A['at'] + len(data)] = data
    if settings is not None:
        for nm, (o, sg) in m.get('settings_at', {}).items():
            v = common.number(settings[nm])
            struct.pack_into('>h' if sg else '>H', head, o, v)
    mpdmodel.build_head_models(m, mdir, head)
    # the directory and the chunks
    out = bytearray(head) + bytes(FIRST - HEAD_END)
    pos = FIRST
    for k, c in enumerate(chunks):
        struct.pack_into('>II', out, DIR + 8 * k, BASE + pos, len(c))
        out += c; out += bytes(-len(out) % 4); pos = len(out)
    return bytes(out)


def build(srcdir, names=None):
    out = {}
    sp = os.path.join(srcdir, 'map_settings.csv')
    settings = {r['map']: r for r in common.read_csv(sp)[1]} if os.path.exists(sp) else {}
    for name, m in manifest.all_in(srcdir).items():
        if names is not None and name not in names: continue
        out[name] = build_map(m, srcdir, settings.get(name[:-4]))
    return out


# ------------------------------------------------------------------------------------------------ the run
def extract(tag, root, prefix=''):
    import shutil
    d = common.disc(tag); outdir = os.path.join(root, tag, 'maps')
    os.makedirs(os.path.join(outdir, 'manifests'), exist_ok=True)
    names = sorted(n for n in d.files if n.endswith('.MPD') and n.startswith(prefix))
    st = collections.Counter(); st['notes'] = []
    srows = []
    for n in names:
        mdir = os.path.join(outdir, n[:-4])
        if os.path.isdir(mdir): shutil.rmtree(mdir)
        b = d.read(n)
        try:
            m = read_map(tag, n, b, outdir, st, srows)
        except (ValueError, struct.error) as ex:
            os.makedirs(mdir, exist_ok=True)
            st['notes'].append(f'{n}: kept whole ({ex})'); st['whole'] += 1
            with open(os.path.join(mdir, n), 'wb') as f: f.write(b)
            m = dict(format='mpd', file=n, length=len(b), whole=n)
        manifest.write(manifest.path(outdir, n), m)
    p = os.path.join(outdir, 'map_settings.csv')
    keep = [r for r in common.read_csv(p)[1] if not r['map'].startswith(prefix)] if prefix and os.path.exists(p) else []
    common.write_csv(p, SETTINGS_COLS, sorted(keep + srows, key=lambda r: r['map']))
    built = {}
    bad = []
    for n in names:
        try: built[n] = build(outdir, {n})[n]
        except Exception as ex:                         # noqa: BLE001  (the report names it)
            st['notes'].append(f'{n}: the writer failed: {ex!r}'); bad.append(n); continue
        if built[n] != d.read(n): bad.append(n)
    total = sum(len(d.read(n)) for n in names)
    lines = [f'{tag}: {len(names)} maps ({total:,} bytes): {len(names) - len(bad)} rebuilt byte-identical'
             + (f', DIFFERENT: {" ".join(bad[:20])}' if bad else ''),
             f'    {st["cell grids"]} cell grids, {st["surface models"]} surface models, {st["textures"]} textures, '
             f'{st["frames"]} animation frames, {st["planes"]} plane chunks, {st["tile maps"]} tile maps; '
             f'{st["lz streams"]} LZSS streams ({st["lz notes"]} tail notes)',
             f'    {st["model chunks"]} model chunks ({st["instances"]} instances, {st["pdatas"]} meshes, '
             f'{st["polygons"]} polygons, {st["walls"]} walls), {st["head models"]} chest / barrel model sets; '
             f'{st["raw chunks"]} chunks kept as they are, {st["whole"]} maps kept whole']
    lines += ['    note: ' + x for x in st['notes'][:40]]
    return lines, not bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--files', default='')
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--report', default='maps_report_{disc}.txt')
    ap.add_argument('--build', nargs=2, metavar=('SRC', 'OUTDIR'))
    a = ap.parse_args()
    if a.build:
        os.makedirs(a.build[1], exist_ok=True)
        for n, b in build(a.build[0]).items():
            with open(os.path.join(a.build[1], n), 'wb') as f: f.write(b)
            print(n, len(b), hashlib.sha1(b).hexdigest())
        return
    ok = True
    for tag in a.discs.split(','):
        lines, good = extract(tag, a.out, a.files); ok &= good
        print('\n'.join(lines), flush=True)
        if not a.files:
            with open(os.path.join(a.out, a.report.format(disc=tag)), 'w', encoding='utf-8', newline='\n') as f:
                f.write('Maps: CSV + images + glTF + manifests -> files, compared with the disc (tools/data/mpd.py)\n\n'
                        + '\n'.join(lines) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
