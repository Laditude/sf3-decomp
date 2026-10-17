#!/usr/bin/env python3
"""Render a Shining Force III map file (MPD) top-down, plus its grids, for the scene/battle editor.

    python tools/mpd/mpd_render.py MPD_FILE OUT_DIR [--scale N] [--shade]

    sys.path.insert(0, 'tools/mpd'); from mpd_render import render
    info = render(mpd_path, out_dir, scale=32)        # -> the grids.json dict

OUT_DIR gets ground.png (the scroll-plane ground and the 64 x 64 surface tiles with their textures),
models.png (RGBA, the map's models, same size and alignment), composite.png (models over ground) and
grids.json (heights, terrain, event grid, tiles, bounds, walls, the pixel mapping). Map files are game
data: keep OUT_DIR outside the repo (Work/editor_cache/maps/...). S1, S2, S3 and PD maps all work.
--scale is pixels per cell (default 32 = one pixel per world unit: 2048 x 2048 images, ~1 s a map);
--shade adds a simple fixed light (off by default: true texture colours).

Format reference: Synival's SF3 Editor (SF3Lib, cited "SF3Lib X.cs"; its OpenGL viewer SF3LibWin,
"SF3LibWin X.cs") and docs/ENGINE_NOTES.md ("Map files (MPD)", "Doors, exits and arrival points").

Coordinates (grids.json "world_to_pixel"): world x, z are map units, 32 per cell, the 64 x 64 grid
spans 0..2048; cell = (x // 32, z // 32), index z * 64 + x. Height is up-positive in the same units
(heightmap byte / 16 = cells). Actor positions (16.16) >> 16 are world units. Model records hold the
negated position (SF3Lib Tile.cs AdoptTree: PositionX = (x + 0.5) * -32). Images:
    px = x * s / 32,   py = (2048 - z) * s / 32        (s = pixels per cell)
so +x is right and +z is up: the far side from the SF3 Editor's default camera (SF3LibWin
MPD_ViewerGLControl_Camera.cs), which looks from low z toward high z. Nothing is mirrored (tile
texts read correctly; exits, arrival points and walls line up with the render).
"""
import argparse, json, math, os, struct, sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'port'))
import wlzss                                                     # tools/port/wlzss.py, word-LZSS

BASE = 0x00290000           # MPD load address: file pointers are BASE + file offset
COPY = 0x060A0000           # chunk 20 (S1: chunk 1 / 19) is copied here; its pointers are 0x060Axxxx
CELL = 32                   # world units per cell
N = 64                      # cells per side
SIZE = N * CELL             # 2048 world units per side
DIR_OFF = 0x2000            # chunk directory: 32 x {u32 address, u32 size} (SF3Lib ChunkLocation.cs)
SURFACE_BLOCK = 0xCF00      # surface model block size (SF3Lib MPD_File.cs c_SurfaceModelChunkSize)

S_SHIP2, S_OTHER, S_S1, S_S2, S_S3 = -1, 0, 1, 2, 3              # SF3Lib ScenarioType.cs (PD = S3)
SCENARIO_NAMES = {-1: 'Ship2', 0: 'Other', 1: 'S1', 2: 'S2', 3: 'S3/PD'}

# SF3Lib Types/TerrainType.cs (low nibble of a HeightTerrainRow word); flag 0x40 = steep slope.
TERRAIN_NAMES = ['no entry', 'air', 'grassland', 'dirt', 'dark grass', 'forest', 'brown mountain',
                 'desert', 'grey mountain', 'water', "can't stay", 'sand', 'enemy only',
                 'player only', 'unknown E', 'unknown F']
# Event grid byte = type << 4 | id (ENGINE_NOTES "Doors, exits and arrival points", X008 0x060552F0).
# Other types occur (0 with an id, 4, 6) but are not described there.
EVENT_TYPES = {1: 'exit', 2: 'step-on event', 3: 'examine (A)', 5: 'prefetch exit',
               8: 'examine (A)', 9: 'examine (A)', 10: 'examine (A)', 11: 'examine (A)'}


def u16(d, o): return struct.unpack_from('>H', d, o)[0]
def s16(d, o): return struct.unpack_from('>h', d, o)[0]
def u32(d, o): return struct.unpack_from('>I', d, o)[0]
def fixed(d, o): return struct.unpack_from('>i', d, o)[0] / 65536.0


def angle(raw):
    """s16 ANGLE -> radians (0x8000 = half a turn; SF3Lib ModelBase.cs CompressedFIXED * pi)."""
    return (raw - 65536 if raw >= 32768 else raw) / 32768.0 * math.pi


def weird_fixed(raw):
    """'Weird' compressed FIXED: the sign is the lowest bit (SF3Lib ByteData.cs GetWeirdCompressedFIXED)."""
    w = (raw & 1) << 15 | raw >> 1
    return (w - 65536 if w >= 32768 else w) / 32768.0


def unpack(raw):
    """Word-LZSS chunk -> bytes (SF3Lib CommonLib Compression.cs; same coder as tools/port/wlzss.py)."""
    words, _ = wlzss.decompress(raw)
    return struct.pack(f'>{len(words)}H', *words)


def abgr1555(px):
    """u16 array (bit 15 opaque, 5-bit b g r from the top) -> uint8 RGBA (SF3Lib PixelConversion.cs)."""
    px = px.astype(np.uint32)
    out = np.empty(px.shape + (4,), np.uint8)
    out[..., 0] = (px & 0x1F) * 255 // 31
    out[..., 1] = (px >> 5 & 0x1F) * 255 // 31
    out[..., 2] = (px >> 10 & 0x1F) * 255 // 31
    out[..., 3] = np.where(px & 0x8000, 255, 0)
    return out


# --------------------------------------------------------------------------------------------- file

class MPD:
    """One map file: header, chunk directory, palettes, textures, surface, models."""

    def __init__(self, path):
        self.path = path
        self.name = os.path.splitext(os.path.basename(path))[0].upper()
        d = self.d = open(path, 'rb').read()
        self.hdr = u32(d, u32(d, 0) - BASE) - BASE                   # word 0 -> header pointer -> header
        self.chunks = [(u32(d, DIR_OFF + 8 * i), u32(d, DIR_OFF + 8 * i + 4)) for i in range(32)]
        self.scenario = self._scenario()
        self._header()
        self._unpacked = {}

    # SF3Lib MPD_File.cs DetectScenario: S3 and the PD share one layout.
    def _scenario(self):
        d, h = self.d, self.hdr
        if u32(d, h + 0x44) & 0xFFFF0000 == BASE: return S_S3      # palette 3 pointer
        if u32(d, 0x20A8): return S_S2                              # chunk 21
        if u32(d, 0x2098): return S_S1                              # chunk 19
        if u32(d, 0x2090): return S_OTHER                           # chunk 18
        return S_SHIP2

    def _header(self):
        """Header fields by scenario (SF3Lib MPDHeaderModel.cs; S3 = 24 words, S2 22, ENGINE_NOTES)."""
        d, h, sc = self.d, self.hdr, self.scenario
        self.flags = u16(d, h)                                     # +0x00 map flags (word 0)
        self.p_light_adjust = u32(d, h + 0x0C) if sc >= S_S2 else 0  # +0x0C tint / light adjustment
        nxt = 0x30 if sc >= S_OTHER else 0x2C                      # after mesh 1..3 (+0x24..+0x2C)
        nxt += 0x0C if sc != S_OTHER else 0x04                     # model angles, texture-anim alt list
        self.p_pal = [u32(d, h + nxt), u32(d, h + nxt + 4), 0]     # palettes 1, 2 (+0x3C, +0x40 on S3)
        has_pal3 = sc >= S_S3 or sc == S_OTHER
        if has_pal3: self.p_pal[2] = u32(d, h + nxt + 8)           # palette 3 (+0x44)
        nxt += 0x0C if has_pal3 else 0x08
        self.p_indexed = 0
        if sc >= S_S3: self.p_indexed = u32(d, h + nxt); nxt += 4  # +0x48 8-bit (palette 3) texture ids
        g = h + nxt                                                # +0x4C on S3
        self.ground_xyz = (s16(d, g), s16(d, g + 2), s16(d, g + 4))  # scroll-plane ground position
        self.ground_angle = weird_fixed(u16(d, g + 6))             # its yaw (0.75 on every S3 map)
        self.p_bounds = u32(d, g + 0x10)                           # +0x5C camera, battle boundaries

    # SF3Lib MPDHeaderModel.cs flag accessors (word 0; ENGINE_NOTES calls its top byte "byte 0").
    @property
    def has_surface(self): return bool(self.flags & 0x0200)       # ENGINE_NOTES: "streaming map"
    @property                                                      # S2+: 0x8000 = models in chunk 1
    def chunk20_is_surface(self): return self.scenario >= S_S2 and self.has_surface and self.flags >= 0x8000
    @property
    def chunk20_is_models(self): return self.scenario >= S_S2 and self.has_surface and self.flags < 0x8000
    @property
    def ground_type(self): return {0x0400: 'repeated', 0x1000: 'tiled'}.get(self.flags & 0x1400)

    def exists(self, i):
        a, s = self.chunks[i]
        return a > 0 and s > 0

    def raw(self, i):
        a, s = self.chunks[i]
        return self.d[a - BASE:a - BASE + s]

    def unpacked(self, i):
        if i not in self._unpacked: self._unpacked[i] = unpack(self.raw(i))
        return self._unpacked[i]

    # ---------------------------------------------------------------------------------- palettes

    def palettes(self):
        """Three 256-colour palettes as RGBA (or None); a palette must end before the header
        (SF3Lib MPD_File.cs MakeTexturePaletteTables)."""
        out = []
        for i, p in enumerate(self.p_pal):
            ok = p >= BASE and (self.hdr + BASE - p) // 2 >= 256 and (i < 2 or self.scenario >= S_S3)
            if not ok: out.append(None); continue
            out.append(abgr1555(np.frombuffer(self.d, '>u2', 256, p - BASE)))
        return out

    def id_list(self, p, limit=0x100):
        """u16 list ending in 0xFFFF (SF3Lib TextureIDTable.cs)."""
        out = []
        if not p or p < BASE: return out
        o = p - BASE
        while len(out) < limit and o + 2 <= len(self.d) and u16(self.d, o) != 0xFFFF:
            out.append(u16(self.d, o)); o += 2
        return out

    def palette3_alpha(self):
        """Palette-3 (8-bit) textures are drawn translucent: 1 - (light adjustment +0x0C & 0x1F) / 31
        (SF3LibWin ModelResources.cs, SF3Lib LightAdjustmentModel.cs)."""
        p = self.p_light_adjust
        if self.scenario < S_S3 or not p or p < BASE: return 0.5
        return 1.0 - (u16(self.d, p - BASE + 0x0C) & 0x1F) / 31.0

    # ---------------------------------------------------------------------------------- textures

    def textures(self, chunk_ids, rgb16_ids=(), pal3_ids=()):
        """Texture chunks -> {id: (RGBA array, format)}. Chunk (word-LZSS): u16 count, u16 first id,
        then {u8 w, u8 h, u16 offset} per texture (SF3Lib TextureCollection.cs, TextureModel.cs).
        Format 0: ABGR1555, for ids in rgb16_ids (surface tiles, model attributes); 3: 8-bit palette 3,
        for pal3_ids (the header's indexed list); otherwise guessed from the gap to the next texture
        (2 bytes per pixel -> 0, 1 -> 8-bit palette 1). 8-bit index 0 is transparent."""
        pals = self.palettes()
        out = {}
        for ci in chunk_ids:
            if not self.exists(ci): continue
            t = self.unpacked(ci)
            if len(t) < 4: continue
            n, first = min(u16(t, 0), (len(t) - 4) // 4), u16(t, 2)
            for k in range(n):
                w, h, off = t[4 + 4 * k], t[5 + 4 * k], u16(t, 6 + 4 * k)
                nxt = u16(t, 10 + 4 * k) if k + 1 < n else len(t)
                tid = first + k
                if not w or not h: continue
                if tid in pal3_ids: fmt = 3
                elif tid in rgb16_ids: fmt = 0
                else: fmt = 0 if nxt - off == 2 * w * h else 1
                if fmt == 0:
                    if off + 2 * w * h > len(t): continue
                    img = abgr1555(np.frombuffer(t, '>u2', w * h, off).reshape(h, w))
                else:
                    pal = pals[fmt - 1] if fmt == 3 else pals[0]
                    if off + w * h > len(t) or pal is None: continue
                    idx = np.frombuffer(t, np.uint8, w * h, off).reshape(h, w)
                    img = pal[idx].copy(); img[..., 3] = np.where(idx == 0, 0, 255)
                out[tid] = (img, fmt)
        return out

    # ----------------------------------------------------------------------------------- surface

    def surface(self):
        """Chunk 5 (word-LZSS, ENGINE_NOTES: unpacked to 0x060B2000; SF3Lib Surface.cs):
          +0x0000 64 x 64 u32 walk heightmap, bytes BR, BL, TL, TR, each / 16 = cells (HeightmapRow.cs)
          +0x4000 64 x 64 u16 height << 8 | flags 0xF0 | terrain type 0x0F (HeightTerrainRow.cs)
          +0x6000 64 x 64 u8 event grid, index z * 64 + x (EventIDRow.cs; ENGINE_NOTES 0x060B8000)."""
        if not self.exists(5): return None
        s = self.unpacked(5)
        if len(s) < 0x7000: s = s + bytes(0x7000 - len(s))
        corners = np.frombuffer(s, np.uint8, 0x4000, 0).reshape(N, N, 4)
        ht = np.frombuffer(s, '>u2', N * N, 0x4000).reshape(N, N)
        ev = np.frombuffer(s, np.uint8, N * N, 0x6000).reshape(N, N)
        return dict(corners=corners, height=(ht >> 8).astype(np.uint8),
                    terrain=(ht & 0x0F).astype(np.uint8), tflags=(ht & 0xF0).astype(np.uint8), event=ev)

    def surface_model_chunk(self):
        """SF3Lib MPD_File.cs GetSurfaceModelChunkIndex: chunk 2, else chunk 20 with flag 0x8000."""
        if not self.has_surface: return None
        if self.exists(2): return 2
        if self.chunk20_is_surface and self.exists(20): return 20
        return None

    def surface_model(self):
        """Surface block (0xCF00 bytes, uncompressed; SF3Lib SurfaceModel.cs):
          +0x0000 tile words, laid out [block y 16][block x 16][y 4][x 4]: id low byte (0xFF none),
                  flags high byte: 0x03 rotation (S3+), 0x30 flip, 0x80 flat (TileTextureRow.cs)
          +0x2000 256 blocks x 5 x 5 vertex normals, 3 'weird' FIXED each (VertexNormalBlock.cs)
          +0xB600 256 blocks x 5 x 5 vertex heights, u8 / 16 = cells (VertexHeightBlock.cs)
        Blocks are 4 x 4 tiles, block = (z // 4) * 16 + x // 4, vertex (x, y) at y * 5 + x."""
        ci = self.surface_model_chunk()
        if ci is None: return None
        b = self.raw(ci)
        if len(b) < SURFACE_BLOCK: return None
        words = np.frombuffer(b, '>u2', N * N, 0).reshape(16, 16, 4, 4)       # by, bx, y, x
        tiles = words.transpose(0, 2, 1, 3).reshape(N, N)                     # [z][x]
        vh = np.frombuffer(b, np.uint8, 256 * 25, 0xB600).reshape(16, 16, 5, 5)  # by, bx, vy, vx
        vn = np.frombuffer(b, '>u2', 256 * 25 * 3, 0x2000).reshape(16, 16, 5, 5, 3)
        return dict(chunk=ci, tiles=tiles, vheight=vh, vnormal=vn)

    # ------------------------------------------------------------------------------------ models

    def primary_texture_chunks(self):
        """Chunks 6-10 (SF3Lib MPD_File.cs PrimaryTextureChunks...; S1 chunk 10 belongs to the chunk-19
        model when flag 0x0080 is set). 11-13 hold the movable models' textures (not drawn)."""
        return range(6, 10) if self.scenario == S_S1 and self.flags & 0x0080 else range(6, 11)

    def model_chunks(self):
        """SF3Lib MPD_File.cs GetModelsChunkIndices -> [(chunk, texture collection)]: chunk 20 on
        streaming maps without 0x8000 (ENGINE_NOTES: copied to 0x060A0000), chunk 1 otherwise (read in
        place) or with 0x4000 (its textures then in chunk 21), S1 chunk 19 with flag 0x0080."""
        out, s2 = [], self.scenario >= S_S2
        if self.exists(20) and self.chunk20_is_models: out.append((20, 'primary'))
        if self.exists(1) and (not self.chunk20_is_models or (s2 and self.flags & 0x4000)):
            out.append((1, 'chunk21' if s2 and self.exists(21) else 'primary'))
        if self.exists(19) and self.scenario == S_S1 and self.flags & 0x0080:
            out.append((19, 'chunk10'))
        return out

    def resolver(self, ci):
        """Pointer -> (buffer, offset) for model chunk ci: 0x060Axxxx points into the chunk itself
        (copied to 0x060A0000), 0x0029xxxx into the file (read in place); None if out of range."""
        c, file = self.raw(ci), self.d

        def at(p, n):
            if p >= COPY: o, buf = p - COPY, c
            elif p >= BASE: o, buf = p - BASE, file
            else: return None
            return (buf, o) if 0 <= o and o + n <= len(buf) else None
        return at

    def models(self, ci):
        """Model table of chunk ci (SF3Lib ModelCollection.cs, Model.cs, PDataModel.cs, VertexModel.cs,
        PolygonModel.cs, AttrModel.cs). Header: u32 collision lines, u32 collision blocks, u16 count;
        then 0x3C-byte models (0x38 on Ship2): 8 PDATA pointers (LOD, 0 = nearest), s16 position
        x y z (+0x20), s16 angles (+0x26), FIXED scale (+0x2C), u16 tag (+0x38), u16 flags (+0x3A).
        PDATA: {vertices, count, polygons, count, attributes}. Vertex 3 FIXED; polygon 3 FIXED normal
        + 4 u16 vertex indices; attribute 12 bytes."""
        c, at = self.raw(ci), self.resolver(ci)
        n = u16(c, 8)
        size = 0x3C if self.scenario >= S_OTHER else 0x38
        pdatas, out = {}, []
        for m in range(n):
            o = 0x0C + m * size
            if o + size > len(c): break
            p0 = u32(c, o)
            pos = (s16(c, o + 0x20), s16(c, o + 0x22), s16(c, o + 0x24))
            ang = (u16(c, o + 0x26), u16(c, o + 0x28), u16(c, o + 0x2A))
            scl = (fixed(c, o + 0x2C), fixed(c, o + 0x30), fixed(c, o + 0x34))
            tag, flags = (u16(c, o + 0x38), u16(c, o + 0x3A)) if size == 0x3C else (0, 0)
            if p0 and p0 not in pdatas: pdatas[p0] = self._pdata(at, p0)
            out.append(dict(id=m, pdata=p0, pos=pos, ang=ang, scale=scl, tag=tag, flags=flags))
        return out, pdatas

    def collision(self, ci):
        """Walls of model chunk ci (SF3Lib ModelCollection.cs, Collision*.cs): header +0x00 -> {u32
        points, u32 lines}; header +0x04 -> 16 x 16 u32 block pointers to u16 line-index lists ending
        0xFFFF (line count = highest index + 1). Point: s16 x, s16 z (world units, not negated).
        Line: u16 point 1, u16 point 2, u16 angle, u8 ?, u8 flag (line ignored while flag + 0x200 set)."""
        c, at = self.raw(ci), self.resolver(ci)
        hdr, blocks = u32(c, 0), u32(c, 4)
        rb, rh = at(blocks, 0x400), at(hdr, 8)
        if not rb or not rh: return None
        top = -1
        for k in range(256):
            r = at(u32(rb[0], rb[1] + 4 * k), 2)
            if not r: continue
            buf, o = r
            for _ in range(4096):
                if o + 2 > len(buf) or u16(buf, o) == 0xFFFF: break
                top = max(top, u16(buf, o)); o += 2
        pts, lns = u32(rh[0], rh[1]), u32(rh[0], rh[1] + 4)
        rl = at(lns, 8 * (top + 1))
        if not rl or top < 0: return None
        lines = [struct.unpack_from('>HHHBB', rl[0], rl[1] + 8 * k) for k in range(top + 1)]
        npt = max(max(a, b) for a, b, *_ in lines) + 1
        rp = at(pts, 4 * npt)
        if not rp: return None
        points = [list(struct.unpack_from('>hh', rp[0], rp[1] + 4 * k)) for k in range(npt)]
        return dict(points=points, lines=[[a, b, ang, unk, (fl + 0x200 if fl else None)]
                                          for a, b, ang, unk, fl in lines])

    @staticmethod
    def _pdata(at, p):
        r = at(p, 0x14)
        if r is None: return None
        buf, o = r
        vp, vn, pp, pn, ap = struct.unpack_from('>5I', buf, o)
        if vn > 4096 or pn > 4096: return None
        rv, rp, ra = at(vp, 12 * vn), at(pp, 20 * pn), at(ap, 12 * pn)
        if not (rv and rp and ra): return None
        verts = np.frombuffer(rv[0], '>i4', 3 * vn, rv[1]).reshape(vn, 3) / 65536.0
        polys = []
        for k in range(pn):
            q = rp[1] + 20 * k
            nrm = np.array(struct.unpack_from('>3i', rp[0], q)) / 65536.0
            vi = struct.unpack_from('>4H', rp[0], q + 12)
            a = ra[1] + 12 * k
            plane, sort, tex, mode, color, _gour, dirf = struct.unpack_from('>BBHHHHH', ra[0], a)
            polys.append(dict(normal=nrm, v=vi, two_sided=bool(plane & 1), textured=bool(sort & 0x04),
                              tex=tex, mode=mode, color=color, dir=dirf))
        return dict(verts=verts, polys=polys)

    # ---------------------------------------------------------------------------- ground planes

    def ground_image(self):
        """Scroll-plane ground (VDP2), 8-bit palette 1, one texel per world unit:
          'repeated' (flag 0x0400): chunks 14, 15 = a 512-wide image;
          'tiled' (flag 0x1000): chunks 14, 15 = 8 x 8 tiles (64 bytes each, 64 per 512-pixel row),
          chunks 16, 19 = u16 cells (tile = value / 2), 64 x 64-cell blocks, 4 blocks across.
        (SF3Lib MPD_File.cs MakeChunkDatas / CreateTiledImageData, MultiChunkTextureIndexed.cs.)"""
        kind = self.ground_type
        pal = self.palettes()[0]
        if kind is None or pal is None: return None
        imgs = [self.unpacked(i) for i in (14, 15) if self.exists(i)]
        if not imgs: return None
        pix = b''.join(x[:len(x) // 512 * 512] for x in imgs)
        h = len(pix) // 512
        if h == 0: return None
        idx = np.frombuffer(pix, np.uint8, 512 * h).reshape(h, 512)
        if kind == 'tiled':
            maps = [self.unpacked(i) for i in (16, 19) if self.exists(i)]
            if not maps: return None
            tiles = np.frombuffer(pix, np.uint8, 512 * h).reshape(-1, 8, 8)     # sequential 8 x 8
            cells = np.frombuffer(b''.join(m[:len(m) // 2 * 2] for m in maps), '>u2') // 2
            nblk = -(-len(cells) // 4096)
            rows = -(-nblk // 4)
            out = np.zeros((rows * 512, 2048), np.uint8)
            for k, t in enumerate(cells):
                if t >= len(tiles): continue                       # flip bits set: SF3Lib skips too
                blk, cell = divmod(k, 4096)
                y = (blk // 4 * 64 + cell // 64) * 8
                x = (blk % 4 * 64 + cell % 64) * 8
                out[y:y + 8, x:x + 8] = tiles[t]
            idx = out
        img = pal[idx].copy()
        img[..., 3] = np.where(idx == 0, 0, 255)                   # VDP2: colour 0 is transparent
        return img


# ------------------------------------------------------------------------------------- rendering

class Canvas:
    """RGBA image with a height buffer (world units, up positive): higher pixels win."""

    def __init__(self, scale):
        self.s = scale
        self.w = self.h = N * scale
        self.rgb = np.zeros((self.h, self.w, 3), np.float32)
        self.a = np.zeros((self.h, self.w), np.float32)
        self.z = np.full((self.h, self.w), -1e9, np.float32)

    def to_px(self, x, z):
        """World (x, z) -> image (px, py)."""
        return x * self.s / CELL, (SIZE - z) * self.s / CELL

    def tri(self, P, Z, UV, tex, color, alpha, shade=1.0):
        """Fill triangle P (3 x 2 pixel coords) with depth Z (3), texture coords UV (3 x 2, 0..1),
        nearest-sampled from tex (RGBA) or flat color; alpha < 1 blends without writing depth."""
        x0, y0 = np.floor(P.min(0)).astype(int)
        x1, y1 = np.ceil(P.max(0)).astype(int)
        x0, y0 = max(x0, 0), max(y0, 0)
        x1, y1 = min(x1, self.w), min(y1, self.h)
        if x0 >= x1 or y0 >= y1: return
        (ax, ay), (bx, by), (cx, cy) = P
        area = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax)
        if abs(area) < 1e-6: return
        X, Y = np.meshgrid(np.arange(x0, x1) + 0.5, np.arange(y0, y1) + 0.5)
        w0 = ((bx - X) * (cy - Y) - (by - Y) * (cx - X)) / area
        w1 = ((cx - X) * (ay - Y) - (cy - Y) * (ax - X)) / area
        w2 = 1.0 - w0 - w1
        e = -1e-4
        inside = (w0 >= e) & (w1 >= e) & (w2 >= e)
        if not inside.any(): return
        zz = w0 * Z[0] + w1 * Z[1] + w2 * Z[2]
        win = self.z[y0:y1, x0:x1]
        m = inside & (zz >= win - 2.0)                             # ties (decals on the ground) draw
        if not m.any(): return
        if tex is not None:
            th, tw = tex.shape[:2]
            u = w0 * UV[0, 0] + w1 * UV[1, 0] + w2 * UV[2, 0]
            v = w0 * UV[0, 1] + w1 * UV[1, 1] + w2 * UV[2, 1]
            tx = np.clip((u * tw).astype(int), 0, tw - 1)
            ty = np.clip((v * th).astype(int), 0, th - 1)
            texel = tex[ty, tx]
            m &= texel[..., 3] > 0                                 # transparent texels draw nothing
            col = texel[..., :3].astype(np.float32)
        else:
            col = np.broadcast_to(np.asarray(color, np.float32), zz.shape + (3,))
        if not m.any(): return
        col = col * shade
        rgb, a = self.rgb[y0:y1, x0:x1], self.a[y0:y1, x0:x1]
        if alpha >= 0.99:
            rgb[m] = col[m]; a[m] = 1.0; win[m] = zz[m]
        else:                                                      # translucent: 'over', keep depth
            da = a[m][:, None]
            out_a = alpha + da[:, 0] * (1 - alpha)
            rgb[m] = (col[m] * alpha + rgb[m] * da * (1 - alpha)) / out_a[:, None]
            a[m] = out_a

    def image(self):
        out = np.zeros((self.h, self.w, 4), np.uint8)
        out[..., :3] = np.clip(self.rgb, 0, 255)
        out[..., 3] = np.clip(self.a * 255, 0, 255)
        return Image.fromarray(out, 'RGBA')


def walk_corners(surf):
    """Walk heightmap (chunk 5 +0x0000) as [z][x][TL, TR, BR, BL] world units (bytes BR, BL, TL, TR;
    T = the high-z edge, L = the low-x edge; SF3Lib HeightmapRow.cs, CornerType.cs)."""
    if surf is None: return None
    c = surf['corners'].astype(np.float32) * (CELL / 16.0)
    return np.stack([c[..., 2], c[..., 3], c[..., 0], c[..., 1]], -1)


def mesh_corners(surf, smodel):
    """Surface mesh corner heights as drawn, [z][x][TL, TR, BR, BL] world units (SF3Lib Tile.cs
    GetSurfaceModelVertexHeights): flat tiles (flag 0x80) take the walk heightmap's bottom-right
    corner on all four, others the surface block's vertex heights (block (z // 4) * 16 + x // 4,
    vertex (x % 4 + right, z % 4 + top); BlockHelpers.cs)."""
    if smodel is None: return walk_corners(surf)
    vh = smodel['vheight'].astype(np.float32) * (CELL / 16.0)
    z, x = np.mgrid[0:N, 0:N]
    bz, bx, lz, lx = z // 4, x // 4, z % 4, x % 4
    m = np.stack([vh[bz, bx, lz + 1, lx], vh[bz, bx, lz + 1, lx + 1],
                  vh[bz, bx, lz, lx + 1], vh[bz, bx, lz, lx]], -1)
    walk = walk_corners(surf)
    if walk is not None:
        flat = (smodel['tiles'] >> 8 & 0x80) != 0
        m[flat] = walk[..., 2][flat][:, None]
    return m


def draw_ground(mpd, cv, surf, smodel, shade):
    """Scroll-plane ground, then the 64 x 64 surface tiles (textures with rotation/flip)."""
    info = {'scroll_plane': None, 'surface_tiles': 0}
    gimg = mpd.ground_image()
    if gimg is not None:
        # SF3LibWin GroundModelResources.cs: a wrapping plane centred on GL (GroundX, -GroundY,
        # -GroundZ) / 32, turned by (angle - 0.25) turns; texel = size / 2 - 32 * local (x, z) in GL
        # units, i.e. one texel per world unit. Inverted here per output pixel.
        gx, gy, gz = mpd.ground_xyz
        th = (mpd.ground_angle - 0.25) * 2 * math.pi
        H, W = gimg.shape[:2]
        py, px = np.mgrid[0:cv.h, 0:cv.w] + 0.5
        wx, wz = px * CELL / cv.s, SIZE - py * CELL / cv.s
        dx = (wx / CELL - N / 2) - gx / CELL                       # GL x = x / 32 - 32
        dz = (N / 2 - wz / CELL) + gz / CELL                       # GL z = 32 - z / 32
        lx = math.cos(th) * dx + math.sin(th) * dz
        lz = -math.sin(th) * dx + math.cos(th) * dz
        tx = np.floor(W / 2 - CELL * lx).astype(int) % W
        ty = np.floor(H / 2 - CELL * lz).astype(int) % H
        texel = gimg[ty, tx]
        cv.rgb[:] = texel[..., :3]; cv.a[:] = texel[..., 3] / 255.0
        # depth stays unset: VDP2 planes sit behind every polygon
        info['scroll_plane'] = dict(type=mpd.ground_type, size=[W, H], header_xyz=[gx, gy, gz],
                                    angle_turns=round(mpd.ground_angle, 4))
    if smodel is None: return info
    tiles = smodel['tiles']
    ids = set(int(t) & 0xFF for t in tiles.flat) - {0xFF}
    tex = mpd.textures(mpd.primary_texture_chunks(), rgb16_ids=ids)
    hz = mesh_corners(surf, smodel)
    s = cv.s
    rot_ok = mpd.scenario >= S_S3                                  # SF3Lib TileTextureRowTable hasRotation
    for z in range(N):
        for x in range(N):
            w = int(tiles[z, x]); tid, fl = w & 0xFF, w >> 8
            if tid == 0xFF or tid not in tex: continue
            img = tex[tid][0]
            # SF3LibWin TextureAtlas.cs GetUVCoordinatesByTextureIDFrame: rotate first, then flip.
            # 1 = 90 deg counter-clockwise ("Rotate270CW"), 2 = 180, 3 = 90 clockwise.
            if rot_ok and fl & 3: img = np.rot90(img, fl & 3)
            if fl & 0x10: img = img[:, ::-1]
            if fl & 0x20: img = img[::-1, :]
            th_, tw_ = img.shape[:2]
            yi = (np.arange(s) * th_ // s); xi = (np.arange(s) * tw_ // s)
            cell = img[yi][:, xi]
            y0, x0 = (N - 1 - z) * s, x * s
            op = cell[..., 3] > 0
            col = cell[..., :3].astype(np.float32)
            if shade is not None: col = col * shade[z, x]
            dst = cv.rgb[y0:y0 + s, x0:x0 + s]
            dst[op] = col[op]
            cv.a[y0:y0 + s, x0:x0 + s][op] = 1.0
            # depth: bilinear over the tile's corner heights (TL, TR, BR, BL)
            fy = (np.arange(s) + 0.5)[:, None] / s; fx = (np.arange(s) + 0.5)[None, :] / s
            tl, tr, br, bl = hz[z, x]
            dep = (tl * (1 - fx) + tr * fx) * (1 - fy) + (bl * (1 - fx) + br * fx) * fy
            cv.z[y0:y0 + s, x0:x0 + s][op] = dep[op]
            info['surface_tiles'] += 1
    return info


def tile_shade(hz):
    """Optional light: a fixed light from up-left-front over the tile planes (not the game's ramp)."""
    dzx = ((hz[..., 1] + hz[..., 2]) - (hz[..., 0] + hz[..., 3])) / (2 * CELL)   # d height / d x
    dzz = ((hz[..., 0] + hz[..., 1]) - (hz[..., 3] + hz[..., 2])) / (2 * CELL)   # d height / d z
    n = np.stack([-dzx, np.ones_like(dzx), -dzz], -1)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    L = np.array([-0.4, 0.8, -0.45]); L /= np.linalg.norm(L)
    return (0.55 + 0.45 * np.clip(n @ L, 0, 1)).astype(np.float32)


def model_matrix(ax, ay, az):
    """Rotation for a model, as SF3LibWin Renderer.cs SetModelAndNormalMatricesForModel builds it
    (OpenTK row vectors in its GL space, GL = (-x, -y, z) native): v_gl . RotX(-ax) . RotY(-ay) .
    RotZ(az). Returns the 3 x 3 matrix for row vectors in that GL space."""
    def rx(t):
        c, s = math.cos(t), math.sin(t); return np.array([[1, 0, 0], [0, c, s], [0, -s, c]])
    def ry(t):
        c, s = math.cos(t), math.sin(t); return np.array([[c, 0, -s], [0, 1, 0], [s, 0, c]])
    def rz(t):
        c, s = math.cos(t), math.sin(t); return np.array([[c, s, 0], [-s, c, 0], [0, 0, 1]])
    return rx(-ax) @ ry(-ay) @ rz(az)


def model_to_world(V, m):
    """Native model vertices (n x 3) -> world (x, height, z): scale, rotate in the viewer's GL space,
    then world = (gl x - pos x, gl y - pos y, -gl z - pos z) (model positions are negated world)."""
    M = model_matrix(*(angle(a) for a in m['ang']))
    g = (V * np.array([-1.0, -1.0, 1.0]) * np.array(m['scale'])) @ M
    px, py, pz = m['pos']
    return np.stack([g[:, 0] - px, g[:, 1] - py, -g[:, 2] - pz], 1)


def draw_models(mpd, cv, shade_on):
    """All placed models of the map's model chunks (movable models 1-3 are script-placed: skipped,
    as SF3LibWin ModelResources.cs does), z-buffered by height."""
    stats = dict(chunks=[], models=0, drawn=0, polygons=0, culled=0, untextured=0, missing_tex=0,
                 sprites=0, tag3000=0, translucent=0, direction_only=0)
    pal3a = mpd.palette3_alpha()
    jobs = []                                                      # (opaque?, args) drawn opaque first
    for ci, coll in mpd.model_chunks():
        models, pdatas = mpd.models(ci)
        stats['chunks'].append(ci)
        stats['models'] += len(models)
        used = set()
        for p in pdatas.values():
            if p: used.update(q['tex'] for q in p['polys'] if q['textured'])
        tchunks = {'primary': mpd.primary_texture_chunks(), 'chunk21': [21], 'chunk10': [10]}[coll]
        pal3 = set(mpd.id_list(mpd.p_indexed)) if coll == 'primary' else set()
        tex = mpd.textures(tchunks, rgb16_ids=used - pal3, pal3_ids=pal3)
        for m in models:
            p = pdatas.get(m['pdata'])
            if not p: continue
            if m['tag'] == 3000: stats['tag3000'] += 1; continue   # red markers the engine removes
            sprite = bool(m['flags'] & 0x08)                       # always faces the camera (trees)
            if m['flags'] & 0x10: stats['direction_only'] += 1     # shown from one camera side only
            stats['drawn'] += 1
            if sprite:
                # Billboard laid flat for the top view: native x -> +x, its height -> +z about the
                # sprite's middle; depth = its height (SF3LibWin Renderer.cs RotateSpritesUp, pitch 90).
                stats['sprites'] += 1
                V = p['verts'] * np.array(m['scale'])
                hgt = -V[:, 1]
                mid = (hgt.min() + hgt.max()) / 2
                px_, py_, pz_ = m['pos']
                W = np.stack([V[:, 0] - px_, hgt - py_, (hgt - mid) - pz_], 1)
            else:
                W = model_to_world(p['verts'], m)                  # x, up, z
            forced = m['tag'] == 2000                              # tag 2000: a half-clear shadow
            for q in p['polys']:
                stats['polygons'] += 1
                vi = q['v']
                if max(vi) >= len(W): continue
                Q = W[list(vi)]
                P = np.stack(cv.to_px(Q[:, 0], Q[:, 2]), 1)
                # cull single-sided polygons facing away from a camera straight above: in the image
                # (y down) they wind clockwise, area > 0, exactly when the stored normal points down
                # (all S3 maps: 6419 of 6421 down-facing and 31478 of 31485 up-facing polygons agree)
                x, y = P[:, 0], P[:, 1]
                cross = float(x @ np.roll(y, -1) - np.roll(x, -1) @ y)   # twice the signed area
                if abs(cross) < 1e-3: continue                     # edge-on from above
                if not q["two_sided"] and not sprite and cross > 0:
                    stats['culled'] += 1; continue
                # SF3LibWin ModelResources.cs: draw mode (mode & 3) 1 shadow / 3 trans = half clear,
                # 2 = half bright; MESH halves again; untextured = colour (ABGR1555).
                dm = q['mode'] & 3
                alpha = 0.5 if dm in (1, 3) or forced else 1.0
                if q['mode'] & 0x100: alpha *= 0.5
                bright = 0.5 if dm == 2 else 1.0
                t, fmt, color = None, None, None
                if q['textured']:
                    e = tex.get(q['tex'])
                    if e is None: stats['missing_tex'] += 1; continue
                    t, fmt = e
                    if fmt == 3: alpha *= pal3a / (0.5 if forced else 1.0)  # palette 3: own clearness
                else:
                    stats['untextured'] += 1
                    c = q['color']
                    color = [(c & 31) * 255 / 31, (c >> 5 & 31) * 255 / 31, (c >> 10 & 31) * 255 / 31]
                if forced and fmt != 3: bright = 0.0               # tag 2000 shadows draw black
                if alpha < 0.99: stats['translucent'] += 1
                # VDP1 corner order A B C D = texture TL TR BR BL; dir 0x10 flips u, 0x20 flips v
                UV = np.array([[0, 0], [1, 0], [1, 1], [0, 1]], np.float32)
                if q['dir'] & 0x10: UV[:, 0] = 1 - UV[:, 0]
                if q['dir'] & 0x20: UV[:, 1] = 1 - UV[:, 1]
                sh = bright
                if shade_on and not sprite:
                    n = np.cross(Q[1] - Q[0], Q[2] - Q[0])
                    if np.linalg.norm(n) > 0:
                        n = n / np.linalg.norm(n) * (1 if n[1] >= 0 else -1)
                        L = np.array([-0.4, 0.8, -0.45]); L /= np.linalg.norm(L)   # (x, up, z)
                        sh *= 0.55 + 0.45 * max(0.0, float(n @ L))
                jobs.append((alpha < 0.99, P, Q[:, 1].astype(np.float32), UV, t, color, alpha, sh))
    # opaque first (depth-tested and written), translucent afterwards (tested, blended)
    for translucent, P, Z, UV, t, color, alpha, sh in sorted(jobs, key=lambda j: j[0]):
        cv.tri(P[[0, 1, 2]], Z[[0, 1, 2]], UV[[0, 1, 2]], t, color, alpha, sh)
        cv.tri(P[[0, 2, 3]], Z[[0, 2, 3]], UV[[0, 2, 3]], t, color, alpha, sh)
    return stats


# ------------------------------------------------------------------------------------------ main

def render(mpd_path, out_dir, scale=32, shade=False):
    """Render one MPD into out_dir; returns the grids.json dict."""
    mpd = MPD(mpd_path)
    os.makedirs(out_dir, exist_ok=True)
    surf, smodel = mpd.surface(), mpd.surface_model()

    ground = Canvas(scale)
    hz = mesh_corners(surf, smodel)
    ginfo = draw_ground(mpd, ground, surf, smodel, tile_shade(hz) if shade and hz is not None else None)
    ground_img = ground.image()
    ground_img.save(os.path.join(out_dir, 'ground.png'))

    # models: depth-tested against the ground's heights, drawn on a clear layer
    layer = Canvas(scale)
    layer.z[:] = ground.z
    mstats = draw_models(mpd, layer, shade)
    models_img = layer.image()
    models_img.save(os.path.join(out_dir, 'models.png'))
    comp = Image.alpha_composite(Image.new('RGBA', ground_img.size, (0, 0, 0, 255)), ground_img)
    comp = Image.alpha_composite(comp, models_img)
    comp.convert('RGB').save(os.path.join(out_dir, 'composite.png'))

    grids = build_grids(mpd, surf, smodel, scale, ginfo, mstats)
    with open(os.path.join(out_dir, 'grids.json'), 'w', encoding='utf-8') as f:
        json.dump(grids, f, separators=(',', ':'))
    return grids


def build_grids(mpd, surf, smodel, scale, ginfo, mstats):
    """The grids.json dict: every 64 x 64 grid is [z][x] (cell index z * 64 + x)."""
    def grid(a): return a.astype(int).tolist() if a is not None else None
    bounds = {}
    if mpd.p_bounds and BASE <= mpd.p_bounds <= BASE + len(mpd.d) - 16:
        o = mpd.p_bounds - BASE                                    # SF3Lib Boundary.cs, BoundaryList.xml
        for k, name in enumerate(('camera', 'battle')):
            x1, z1, x2, z2 = struct.unpack_from('>4h', mpd.d, o + 8 * k)
            bounds[name] = dict(x1=x1, z1=z1, x2=x2, z2=z2)
    collision = None
    for ci, _ in mpd.model_chunks():
        collision = collision or mpd.collision(ci)
    events = []
    if surf is not None:
        for z, x in zip(*np.nonzero(surf['event'])):
            b = int(surf['event'][z, x])
            events.append(dict(cell=[int(x), int(z)], byte=b, type=b >> 4, id=b & 15,
                               kind=EVENT_TYPES.get(b >> 4, f'type {b >> 4} (not in ENGINE_NOTES)')))
    walk, mesh = walk_corners(surf), (mesh_corners(surf, smodel) if smodel is not None else None)
    return {
        'map': mpd.name, 'scenario': SCENARIO_NAMES[mpd.scenario], 'header_flags': f'{mpd.flags:04x}',
        'size': [N, N], 'px_per_cell': scale, 'image_size': [N * scale, N * scale],
        'index': 'every grid is [z][x]; cell index z * 64 + x; cell = world // 32',
        'world_to_pixel': {
            'px': f'x * {scale} / 32', 'py': f'(2048 - z) * {scale} / 32',
            'inverse': f'x = px * 32 / {scale}, z = 2048 - py * 32 / {scale}',
            'cell_rect': f'cell (cx, cz): px [cx * {scale}, (cx + 1) * {scale}), '
                         f'py [(63 - cz) * {scale}, (64 - cz) * {scale})',
            'cell_centre_units': 'u = x / 32 - 0.5 (0 = centre of cell 0): px = (u + 0.5) * s, '
                                 'py = (63.5 - w) * s with w = z / 32 - 0.5',
            'actor': 'actor / arrival positions: 16.16 >> 16 (or s16) = world units, e.g. 0x02700000 -> '
                     '624 -> cell 19 (centre 19.5 * 32 = 624)',
            'model_record': 'map model records hold -x, -height, -z',
            'orientation': '+x right, +z up; nothing mirrored. The SF3 Editor default camera stands '
                           'at low z looking toward +z, so its view has +z away from the viewer.',
        },
        'height': grid(surf['height'] * 2) if surf is not None else None,
        'height_note': 'walk height per cell, world units (HeightTerrainRow high byte / 16 cells)',
        'height_corners': grid(walk),
        'height_corners_note': 'walk heightmap corners [TL, TR, BR, BL] world units; T = high-z edge, '
                               'L = low-x edge (chunk 5 +0x0000)',
        'mesh_corners': grid(np.round(mesh)) if mesh is not None else None,
        'mesh_corners_note': 'surface mesh corners as drawn, same order (surface block +0xB600)',
        'terrain': grid(surf['terrain']) if surf is not None else None,
        'terrain_flags': grid(surf['tflags']) if surf is not None else None,
        'terrain_names': {str(i): n for i, n in enumerate(TERRAIN_NAMES)},
        'terrain_note': 'HeightTerrainRow low nibble (battle movement type, SF3Lib TerrainType.cs); '
                        'flags 0x40 = steep slope. Field maps often leave it 0.',
        'event': grid(surf['event']) if surf is not None else None,
        'event_note': 'chunk 5 +0x6000 (SF3Lib "EventIDRows" = the ENGINE_NOTES event grid at '
                      '0x060B8000): byte = type << 4 | id; '
                      + ', '.join(f'{k} {v}' for k, v in sorted(EVENT_TYPES.items())),
        'events': events,
        'tiles': grid(smodel['tiles']) if smodel is not None else None,
        'tiles_note': 'surface tile words: low byte texture id (255 none); high byte 0x03 rotation (S3+, '
                      '1 = 90 deg anticlockwise), 0x10 h-flip, 0x20 v-flip, 0x80 flat',
        'bounds': bounds,
        'bounds_note': 'world units {x1, z1, x2, z2} (header +0x5C on S3)',
        'collision': collision,
        'collision_note': 'walls from the model chunk: points [x, z] world units; lines [point 1, '
                          'point 2, angle, ?, story flag that removes the wall while set, or null]',
        'notes': [
            'ground.png: the scroll-plane ground (VDP2; flag 0x0400 repeated / 0x1000 tiled) under the '
            '64 x 64 surface tiles (streaming maps, flag 0x0200). Plane colour 0 and tiles without a '
            'texture are transparent.',
            'models.png: the map model chunk (PDATA 0, highest detail) seen from straight above, '
            'z-buffered by height and hidden where below the surface mesh; single-sided polygons facing '
            'down are culled; billboards (flag 0x08, trees) are laid flat, top toward +z; movable models '
            '(header meshes 1-3) and tag-3000 models are not drawn; animated textures show their base '
            'texture; light ramp / Gouraud not applied.',
        ],
        'render': {'ground': ginfo, 'models': mstats},
    }


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('mpd'); ap.add_argument('out_dir')
    ap.add_argument('--scale', type=int, default=32, help='pixels per cell (default 32 = 1 per world unit)')
    ap.add_argument('--shade', action='store_true', help='simple fixed-light shading')
    a = ap.parse_args()
    g = render(a.mpd, a.out_dir, a.scale, a.shade)
    r = g['render']
    print(f"{g['map']}: {g['scenario']} flags {g['header_flags']}, ground {r['ground']}, "
          f"models {dict((k, v) for k, v in r['models'].items())}, {len(g['events'])} event cells")


if __name__ == '__main__':
    main()
