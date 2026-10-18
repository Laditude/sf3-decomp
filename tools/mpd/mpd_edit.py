#!/usr/bin/env python3
"""Edit a Shining Force III map file (MPD): event grid, terrain, surface tiles and heights.

    python -I tools/mpd/mpd_edit.py IN.MPD OUT.MPD EDITS.json      # apply a scene's "map" edits
    python -I tools/mpd/mpd_edit.py --check IN.MPD                 # chunk 5 decodes and re-encodes identically

    sys.path.insert(0, 'tools/mpd'); import mpd_edit
    data, notes = mpd_edit.apply(mpd_bytes, edits)

Edits (scene.json "map"; cell keys "x,z", 0..63; vertex keys "x,z", 0..64):
  events   {cell: byte}   event grid, type << 4 | id (1 exit, 2 step-on, 3 examine/chest, ...); 0 clears
  terrain  {cell: 0..15}  terrain type (the low nibble of the cell word; the battle file's slot-37/38 tables
                          give each type its movement cost and land effect per movement type)
  slope    {cell: 0/1}    flag 0x40: a walking unit may take a steep step between two cells that both have it
  tiles    {cell: word}   surface tile: texture id (low byte, 0xFF none) | 0x1000 H flip | 0x2000 V flip |
                          0x0100/0x0200 rotation (maps with header flag 0x0002 only) | 0x8000 flat
  heights  {vertex: 0..255}  vertex height (1/16 cell); vertex (x, z) is the corner shared by cells
                          (x-1, z-1), (x, z-1), (x-1, z) and (x, z)

The file layout (research 17 Oct 2026, docs/ENGINE_NOTES.md "Painting maps"): chunk 5 is word-LZSS and decodes
to 0x7000 bytes at 0x060B2000: +0x0000 the walk heightmap (4 corner bytes per cell, BR BL TL TR), +0x4000 the
cell words (height << 8 | 0x40 slope | 0x80 blocked (run time only) | terrain 0x0F), +0x6000 the event grid.
The surface block (streaming maps: chunk 2, or chunk 20 with header flag 0x8000; 0xCF00 bytes, uncompressed)
holds the tile words (+0x0000, 4 x 4-tile blocks), vertex normals (+0x2000) and vertex heights (+0xB600, 5 x 5
per block, edges duplicated). Rooms and towns have no surface block: only their event grid, terrain and walk
heights can change.

A height edit keeps the four copies the game keeps consistent: every block copy of the vertex, the walk corner
of the four cells around it, those cells' heights (floor of the mean of their corners, as on every original
map) and the normals of the 3 x 3 vertices around it (the top-right triangle of each neighbouring cell's walk
quad at half height, averaged, as the originals). Chunk 5 is re-encoded with the original encoder (greedy,
nearest match, distance <= 2015: byte-identical on every S3, PD and S1 map), so an unedited map comes out
byte-identical; if it grows, the chunks after it move (they are read through the directory at 0x2000).
Map edges (x or z = 0 or 63) are forced to no-entry by the engine at load: terrain there is ignored.
"""
import argparse, collections, json, math, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'port'))
import wlzss                                       # tools/port/wlzss.py: decompress

BASE = 0x00290000            # MPD load address; directory pointers are BASE + file offset
DIR = 0x2000                 # 32 x {u32 address, u32 size}
MAX_FILE = 0x70000           # the file loads at 0x290000 in low work RAM, which ends at 0x300000
CHUNK5 = 0x7000
SURFACE = 0xCF00
N = 64
FLAT_MAX = 150               # X006 0x06047F84: flat tiles drawn at most


# ------------------------------------------------------------------------------------------- codec

def encode(words, F=33, MAXD=2015):
    """word-LZSS as SF3's own tools wrote it: greedy longest match, the nearest of equal length, distance at
    most 2015 and the source wholly inside the input (byte-identical on S3 98/98, PD 15/15, S1 109/109, S2
    117/119 chunk-5 streams; wlzss.compress is valid but not identical)"""
    n = len(words); items = []; i = 0
    idx = collections.defaultdict(list); added = 0
    while i < n:
        lim = min(i, n - F + 1)
        while added < lim:
            if added + 1 < n: idx[(words[added], words[added + 1])].append(added)
            added += 1
        bl = bd = 0
        if i + 1 < n:
            maxl = min(F, n - i)
            for p in reversed(idx.get((words[i], words[i + 1]), ())):
                if p >= lim: continue
                d = i - p
                if d > MAXD: break
                l = 2
                while l < maxl and words[p + l] == words[i + l]: l += 1
                if l > bl: bl, bd = l, d
                if l == maxl: break
        if bl >= 2: items.append((1, bd << 5 | (bl - 2))); i += bl
        else: items.append((0, words[i])); i += 1
    items.append((1, 0))
    out = []
    for g in range(0, len(items), 16):
        grp = items[g:g + 16]
        out.append(sum(f << (15 - k) for k, (f, v) in enumerate(grp)))
        out += [v for f, v in grp]
    return struct.pack(f'>{len(out)}H', *out)


# ------------------------------------------------------------------------------------------- file

def directory(d): return [list(struct.unpack_from('>II', d, DIR + 8 * k)) for k in range(32)]


def chunk(d, k):
    a, s = struct.unpack_from('>II', d, DIR + 8 * k)
    return (a - BASE, s) if a and s else (None, 0)


def put_chunk(d, k, payload):
    """chunk k replaced by payload; the chunks after it move by a multiple of 4 and the directory follows"""
    d = bytearray(d); ent = directory(d)
    o = ent[k][0] - BASE
    old_end, new_end = (o + ent[k][1] + 3) & ~3, (o + len(payload) + 3) & ~3
    tail = bytes(d[old_end:])
    d[o:] = payload + bytes(new_end - o - len(payload)) + tail
    delta = new_end - old_end
    for j in range(32):
        if j == k: ent[j][1] = len(payload)
        elif ent[j][0] and ent[j][0] - BASE >= old_end: ent[j][0] += delta
    for j in range(32): struct.pack_into('>II', d, DIR + 8 * j, *ent[j])
    return bytes(d)


def header(d):
    """(header offset, flags word 0)"""
    h = struct.unpack_from('>I', d, struct.unpack_from('>I', d, 0)[0] - BASE)[0] - BASE
    return h, struct.unpack_from('>H', d, h)[0]


def surface_chunk(d):
    """the surface block's chunk (2, or 20 with flag 0x8000) on a streaming map (flag 0x0200), else None"""
    _, fl = header(d)
    if not fl & 0x0200: return None
    if chunk(d, 2)[1] >= SURFACE: return 2
    if fl & 0x8000 and chunk(d, 20)[1] >= SURFACE: return 20
    return None


def read_chunk5(d):
    o, s = chunk(d, 5)
    if o is None: raise ValueError('the map has no chunk 5')
    words, _ = wlzss.decompress(d[o:o + s])
    b = struct.pack(f'>{len(words)}H', *words)
    if len(b) != CHUNK5: raise ValueError(f'chunk 5 decodes to {len(b):#x} bytes, not 0x7000')
    return bytearray(b)


def tile_at(x, z): return 2 * ((z >> 2) * 256 + (x >> 2) * 16 + (z & 3) * 4 + (x & 3))   # 16 x 16 blocks of 4 x 4 tiles


def vertex_copies(x, z):
    """(block z, block x, local z, local x) of every copy of vertex (x, z) in the surface block"""
    return [(bz, bx, z - 4 * bz, x - 4 * bx) for bz in range(16) for bx in range(16)
            if 0 <= x - 4 * bx <= 4 and 0 <= z - 4 * bz <= 4]


def info(d):
    """what an editor needs to offer valid paint: surface present, rotation allowed, texture ids loaded and
    the ones not usable on tiles (header +0x38: never loaded; +0x48: 8-bit), flat tiles in use"""
    h, fl = header(d)
    def ids(p):
        out = []
        if not p or p < BASE: return out
        o = p - BASE
        while o + 2 <= len(d) and len(out) < 256 and struct.unpack_from('>H', d, o)[0] != 0xFFFF:
            out.append(struct.unpack_from('>H', d, o)[0]); o += 2
        return out
    count = 0
    for k in range(6, 11):
        o, s = chunk(d, k)
        if o is None: continue
        w, _ = wlzss.decompress(d[o:o + s], maxw=4)
        if w: count += w[0]
    s3 = struct.unpack_from('>I', d, h + 0x44)[0] & 0xFFFF0000 == BASE
    skip = set(ids(struct.unpack_from('>I', d, h + 0x38)[0])) | (set(ids(struct.unpack_from('>I', d, h + 0x48)[0])) if s3 else set())
    sc = surface_chunk(d)
    flat = 0
    if sc is not None:
        o, _ = chunk(d, sc)
        flat = sum(1 for k in range(N * N) if struct.unpack_from('>H', d, o + 2 * k)[0] & 0x8000)
    return dict(flags=fl, surface=sc is not None, rotation=bool(fl & 0x0002), textures=min(count, 255),
                not_on_tiles=sorted(skip), flat_tiles=flat)


def meshes(d):
    """which of the chest (1), locked chest (2) and barrel (3) meshes the map has (header +0x24/+0x28/+0x2C on S3's
    layout; None for another layout)"""
    h, _ = header(d)
    if struct.unpack_from('>I', d, h + 0x44)[0] & 0xFFFF0000 != BASE: return None
    return {k + 1 for k in range(3) if struct.unpack_from('>I', d, h + 0x24 + 4 * k)[0]}


# ------------------------------------------------------------------------------------------- normals

def _cell_normal(c):
    """the top-right-triangle normal of a cell's walk quad at half height; c = [BR, BL, TL, TR] bytes"""
    br, bl, tl, tr = (v / 32.0 for v in c)          # / 16 = cells, half height
    if br == bl == tl == tr: return (0.0, -1.0, 0.0)
    V = [(1, tr, 0), (0, tl, 0), (0, bl, 1), (1, br, 1)]
    a = [V[3][i] - V[0][i] for i in range(3)]; b = [V[1][i] - V[0][i] for i in range(3)]
    n = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
    m = math.sqrt(sum(v * v for v in n)); n = [v / m for v in n]; n[0] = -n[0]
    return tuple(n)


def _normal_words(corners, x, z):
    acc = [_cell_normal(corners[(qz * N + qx) * 4:(qz * N + qx) * 4 + 4])
           for qz, qx in ((z - 1, x - 1), (z - 1, x), (z, x), (z, x - 1)) if 0 <= qz < N and 0 <= qx < N]
    v = [sum(n[i] for n in acc) / len(acc) for i in range(3)]
    m = math.sqrt(sum(c * c for c in v)); v = [c / m for c in v]
    out = []
    for c in v:
        w = max(-32768, min(32767, round(c * 32768))) & 0xFFFF
        out.append(((w << 1) | (w >> 15)) & 0xFFFF)
    return out


# ------------------------------------------------------------------------------------------- edits

def _cells(spec, what, hi=63):
    out = []
    for k, v in (spec or {}).items():
        try: x, z = (int(t, 0) for t in str(k).split(','))
        except ValueError: raise ValueError(f'map {what}: "{k}" is not "x,z"')
        if not (0 <= x <= hi and 0 <= z <= hi): raise ValueError(f'map {what}: {k} is off the map (0..{hi})')
        out.append((x, z, int(v, 0) if isinstance(v, str) else int(v)))
    return out


def apply(d, edits):
    """the map with `edits` (scene.json "map"; see the module notes) -> (bytes, notes)"""
    d = bytes(d); notes = []
    if not edits: return d, notes
    s5 = read_chunk5(d); orig5 = bytes(s5)
    _, fl = header(d)
    sc = surface_chunk(d)
    surf = None
    if sc is not None:
        so, _ = chunk(d, sc); surf = bytearray(d[so:so + SURFACE])
    for x, z, v in _cells(edits.get('events'), 'events'):
        if not 0 <= v <= 0xFF: raise ValueError(f'map events {x},{z}: {v:#x} is not a byte')
        s5[0x6000 + z * N + x] = v
    edge = []
    for x, z, v in _cells(edits.get('terrain'), 'terrain'):
        if not 0 <= v <= 15: raise ValueError(f'map terrain {x},{z}: {v} (0..15)')
        if x in (0, 63) or z in (0, 63): edge.append((x, z)); continue
        o = 0x4000 + 2 * (z * N + x) + 1; s5[o] = (s5[o] & 0x70) | v
    for x, z, v in _cells(edits.get('slope'), 'slope'):
        o = 0x4000 + 2 * (z * N + x) + 1; s5[o] = (s5[o] & 0x3F) | (0x40 if v else 0)
    if edge: notes.append(f'terrain on the map edge ignored (the engine blocks it): {edge}')
    hv = _cells(edits.get('heights'), 'heights', hi=64)
    if hv:
        touched_cells, touched_v = set(), set()
        for x, z, h in hv:
            if not 0 <= h <= 255: raise ValueError(f'map heights {x},{z}: {h} (0..255)')
            for qx, qz, k in ((x - 1, z, 0), (x, z, 1), (x, z - 1, 2), (x - 1, z - 1, 3)):   # BR BL TL TR
                if 0 <= qx < N and 0 <= qz < N: s5[(qz * N + qx) * 4 + k] = h; touched_cells.add((qx, qz))
            if surf is not None:
                for bz, bx, lz, lx in vertex_copies(x, z): surf[0xB600 + (bz * 16 + bx) * 25 + lz * 5 + lx] = h
            touched_v |= {(vx, vz) for vx in range(x - 1, x + 2) for vz in range(z - 1, z + 2) if 0 <= vx <= 64 and 0 <= vz <= 64}
        for qx, qz in touched_cells:                 # cell height = floor(mean of the corners)
            c = s5[(qz * N + qx) * 4:(qz * N + qx) * 4 + 4]
            s5[0x4000 + 2 * (qz * N + qx)] = sum(c) >> 2
        if surf is not None:
            for vx, vz in touched_v:
                w = _normal_words(s5, vx, vz)
                for bz, bx, lz, lx in vertex_copies(vx, vz):
                    struct.pack_into('>3H', surf, 0x2000 + ((bz * 16 + bx) * 25 + lz * 5 + lx) * 6, *w)
        notes.append(f'{len(hv)} vertex heights; map models (trees, houses) keep their own height')
    tl = _cells(edits.get('tiles'), 'tiles')
    if tl:
        if surf is None: raise ValueError('map tiles: this map has no surface tiles (a room or town: its floor is a picture)')
        for x, z, w in tl:
            if not 0 <= w <= 0xFFFF: raise ValueError(f'map tiles {x},{z}: {w:#x} is not a tile word')
            if w & 0x0300 and not fl & 0x0002: raise ValueError(f'map tiles {x},{z}: rotation needs header flag 0x0002, which this map lacks')
            if w & 0x4C00: raise ValueError(f'map tiles {x},{z}: {w:#x}: flags 0x0400, 0x0800 and 0x4000 are not tile flags')
            struct.pack_into('>H', surf, tile_at(x, z), w)
        flat = sum(1 for k in range(N * N) if struct.unpack_from('>H', surf, 2 * k)[0] & 0x8000)
        if flat > FLAT_MAX: raise ValueError(f'map tiles: {flat} flat tiles, the engine draws {FLAT_MAX} at most')
    if surf is not None: so, _ = chunk(d, sc); d = d[:so] + bytes(surf) + d[so + SURFACE:]
    if bytes(s5) != orig5:
        d = put_chunk(d, 5, encode(list(struct.unpack(f'>{CHUNK5 // 2}H', bytes(s5)))))
    if len(d) > MAX_FILE: raise ValueError(f'the edited map is {len(d):#x} bytes, more than {MAX_FILE:#x}')
    return d, notes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('inp'); ap.add_argument('out', nargs='?'); ap.add_argument('edits', nargs='?')
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    d = open(a.inp, 'rb').read()
    if a.check:
        o, s = chunk(d, 5); words, _ = wlzss.decompress(d[o:o + s])
        same = encode(words) == d[o:o + s]
        print(f'{os.path.basename(a.inp)}: chunk 5 re-encodes {"identically" if same else "differently (valid)"}; {info(d)}')
        return
    edits = json.load(open(a.edits, encoding='utf-8'))
    out, notes = apply(d, edits.get('map', edits))
    open(a.out, 'wb').write(out)
    print('\n'.join(notes + [f'{a.out}: {len(d):#x} -> {len(out):#x} bytes']))


if __name__ == '__main__':
    main()
