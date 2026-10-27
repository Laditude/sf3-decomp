"""X8PC combat models (one sub-model: a stage and weapon of a character) read and drawn in their rest pose, for the
importer's viewer and the randomizer's checks. Our own reading of the format (27 Oct 2026):

  header: 0x800 bytes of 16-byte chunk entries {u32 offset, u32 size, u32 room, u32 0}, ended by an offset of 0
      or -1. Chunk 0 texture directory, 1 textures (word-LZSS), 2 mesh, 3 animation table and the motions that
      stay resident, 4 on attacks.
  chunk 0: +0 header size, +4 count, +8 bytes; entries of 8 bytes {u16 width, u16 height, u16 offset in 8-byte
      units into chunk 1's words, u16 VDP1 CMDSIZE}. Pixels are 15-bit colours (bit 15 set: opaque).
  chunk 2 (raw): {u32 ?, u32 hierarchy stream, u32 part table, u32 weapon part}; the part table is 24-byte records
      {points, count, polygons, count, attributes, vertex normals} (offsets into the chunk) ended by -1. Points
      are 16.16 x, y, z in model space at the rest pose (y down, feet at 0, facing -z); vertex normals 3 x s16;
      polygons 20 bytes {16.16 normal x 3, 4 vertex indices} (a triangle repeats a corner); attributes 12 bytes
      SGL ATTR {u8 flag, u8 sort, u16 texno, u16 atrb, u16 colno, u16 gstb, u16 dir}: dir & 0xF = 4 a flat
      polygon of colour colno, 2 a textured one (texture texno, 0x10 / 0x20 flip it horizontally / vertically).
  chunk 3: from +0x1C, 12-byte entries {u16 start frame, u16 frames, u16 code, u16 distance, u32 commands} ended
      by 0xFFFF (ENGINE_NOTES "Combat animations in S3's character models").

Limits the engine's side-0 buffers set (ENGINE_NOTES "Summon creatures are X8 combat models"): mesh 0x8000 bytes,
animations 0x18000, textures VDP1 0x1C000 plus 0x10000 overflow. Of S3's 569 models none has more than 512 body
polygons (a note, not a limit: larger ones ran) or 8 attack animations; a mesh of 0x80B8 bytes crashed, Medion's
0x7EBC is the largest original.
"""
import struct, math

MESH_MAX, ANIM_MAX, TEX_MAX, BODY_MAX, ATTACKS_MAX = 0x8000, 0x18000, 0x2C000, 512, 8
ANIM_NAMES = {0x00: 'Idle', 0x10: 'Hurt', 0x20: 'Block', 0x30: 'Attack close', 0x40: 'Magic', 0x50: 'Item',
              0x60: 'Attack at range', 0x70: 'Counter', 0x80: 'Special 1', 0x90: 'Special 2', 0xA0: 'Special 3',
              0xE0: 'Death', 0xF0: 'Weapon special', 0xF1: 'Extra'}


def lzss(d, off):
    """SF3's word-LZSS: 16 control bits a group, a set bit a copy {offset 11 bits, length 5 bits + 2} (0 ends)"""
    n = (len(d) - off) // 2
    w = struct.unpack_from(f'>{n}H', d, off)
    out, pos = [], 0
    while pos < n:
        ctl = w[pos]; pos += 1
        for i in range(16):
            if pos >= n: return out
            v = w[pos]; pos += 1
            if ctl & (0x8000 >> i):
                if v == 0: return out
                k, back = (v & 0x1F) + 2, v >> 5
                for _ in range(k): out.append(out[-back] if back <= len(out) else 0)
            else:
                out.append(v)
    return out


def chunks(d):
    out = []
    for i in range(0, 0x800, 16):
        off, size, room, _ = struct.unpack_from('>IIII', d, i)
        if off in (0, 0xFFFFFFFF) or off >= len(d): break
        out.append(dict(off=off, size=size, room=room))
    return out


def hierarchy(m, at, nparts):
    """the hierarchy stream at `at` -> ({marker: (x, y, z)}, [part flag]). Bytes: 0xFD push, 0xFE pop, 0x00 the next
    part, 0x80 the next part as an alternate (another hat, hair or face, hidden at rest); 0x01-0x7F a marker whose
    words start at the next 4-byte boundary, the first three a 16.16 position: 0x30 the weapon mount (10 words:
    position, rotation, scale, 1.0), 0x10 grip, 0x11 tip, 0x09 chest, 0x20-0x24 effect points (3 words). Every one
    of S3's 384 sub-models parses to its part count this way."""
    out, flags, o = {}, [], at
    while o < len(m):
        b = m[o]
        if b in (0x00, 0x80):
            if len(flags) == nparts: break                  # the padding after the stream
            flags.append(b); o += 1; continue
        o += 1
        if b in (0xFD, 0xFE): continue
        if b > 0x7F: break
        o = (o + 3) & ~3                                    # markers may also follow the last part
        out.setdefault(b, tuple(v / 65536 for v in struct.unpack_from('>3i', m, o)))
        o += 4 * (10 if b == 0x30 else 3)
    return out, flags + [0] * (nparts - len(flags))


class Model:
    """one X8PC sub-model: parts (points, polygons), textures, animations"""
    def __init__(self, d):
        self.d = d
        self.chunks = cs = chunks(d)
        if len(cs) < 4: raise ValueError('not an X8PC model (fewer than 4 chunks)')
        o0 = cs[0]['off']
        hs, cnt, _ = struct.unpack_from('>III', d, o0)
        words = lzss(d, cs[1]['off'])
        self.textures = []
        for k in range(cnt):
            w, h, off, _ = struct.unpack_from('>HHHH', d, o0 + hs + 8 * k)
            px = words[off * 4:off * 4 + w * h]
            self.textures.append((w, h, px + [0] * (w * h - len(px))))
        self.tex_bytes = 2 * len(words)
        m = d[cs[2]['off']:cs[2]['off'] + cs[2]['size']]
        self.mesh_bytes = cs[2]['size']
        _, hier, table, weapon = struct.unpack_from('>4I', m, 0)
        recs, o = [], table
        while o + 24 <= len(m) and struct.unpack_from('>I', m, o)[0] != 0xFFFFFFFF:
            recs.append(struct.unpack_from('>6I', m, o)); o += 24
        self.weapon_part = len(recs)
        self.markers, self.flags = hierarchy(m, hier, len(recs))
        if weapon and weapon + 24 <= len(m): recs.append(struct.unpack_from('>6I', m, weapon)); self.flags.append(0)
        self.alternates = [i for i, f in enumerate(self.flags) if f == 0x80]
        self.parts = []
        for pt, npt, pl, npl, at, _vn in recs:
            if npt > 4096 or npl > 4096 or max(pt, pl, at) >= len(m):
                self.parts.append(([], [])); continue
            pts = [tuple(v / 65536 for v in struct.unpack_from('>3i', m, pt + 12 * k)) for k in range(npt)]
            polys = []
            for k in range(npl):
                vs = struct.unpack_from('>4H', m, pl + 20 * k + 12)
                _flag, _sort, texno, _atrb, colno, _gstb, dirr = struct.unpack_from('>BBHHHHH', m, at + 12 * k)
                polys.append((vs, dirr, texno, colno))
            self.parts.append((pts, polys))
        mount = self.markers.get(0x30)
        if mount and self.weapon_part < len(self.parts):          # the weapon sits at its mount (its own frame)
            pts, polys = self.parts[self.weapon_part]
            self.parts[self.weapon_part] = ([(x + mount[0], y + mount[1], z + mount[2]) for x, y, z in pts], polys)
        self.polygons = sum(len(p) for _, p in self.parts)
        self.body_polygons = sum(len(p) for i, (_, p) in enumerate(self.parts) if i != self.weapon_part)
        c3 = d[cs[3]['off']:cs[3]['off'] + cs[3]['size']]
        self.anim_bytes = cs[3]['size']                 # resident; the attack chunks (4 on) load one at a time
        self.attack_chunks = len(cs) - 4
        self.anims, o = [], 0x1C
        while o + 12 <= len(c3):
            start, n, code, dist, cmds = struct.unpack_from('>HHHHI', c3, o)
            if start == 0xFFFF: break
            self.anims.append(dict(start=start, frames=n, code=code, distance=dist, commands=cmds)); o += 12

    def problems(self):
        """sizes the engine's buffers can't hold, and more attack animations than any disc model has"""
        out = []
        if self.mesh_bytes > MESH_MAX: out.append(f'mesh {self.mesh_bytes:#x} bytes > {MESH_MAX:#x}')
        if self.anim_bytes > ANIM_MAX: out.append(f'animations {self.anim_bytes:#x} bytes > {ANIM_MAX:#x}')
        if self.tex_bytes > TEX_MAX: out.append(f'textures {self.tex_bytes:#x} bytes > {TEX_MAX:#x}')
        if self.attack_chunks > ATTACKS_MAX: out.append(f'{self.attack_chunks} attack animations > {ATTACKS_MAX}')
        return out

    def notes(self):
        """past every disc model but not a known limit: more than 512 body polygons ran in emulators (the modelling
        side's Melody, Forte, Garvin, Steele); what binds is SGL's 1500 polygons a frame for both fighters and the
        stage, past which a model that starts is dropped whole (ENGINE_NOTES "SGL polygon limit")"""
        if self.body_polygons > BODY_MAX:
            return [f'{self.body_polygons} body polygons, more than any disc model ({BODY_MAX}): fine alone, but the '
                    f'frame holds 1500 for both fighters and the stage']
        return []

    def codes(self):
        return sorted({a['code'] for a in self.anims})


def rgb(v):
    return ((v & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v >> 10 & 31) * 255 // 31)


def render(model, yaw=0.0, pitch=-0.35, size=(260, 300), bg=(40, 40, 48), alternates=False):
    """the rest pose drawn with textures (painter's order, each textured quad split into its texels), yaw and pitch
    in radians (0: facing the viewer) -> PIL image. Parts are drawn where the mesh stores them (most in model space;
    a few sit where only an animation would place them, which this doesn't decode)."""
    from PIL import Image, ImageDraw
    cy, sy, cp, sp = math.cos(yaw), math.sin(yaw), math.cos(pitch), math.sin(pitch)

    def view(p):
        x, y, z = p
        x, z = x * cy - z * sy, x * sy + z * cy        # turn about the vertical axis
        y, z = y * cp - z * sp, y * sp + z * cp        # then tilt
        return x, y, z
    faces = []
    allv = []
    for i, (pts, polys) in enumerate(model.parts):
        if i in model.alternates and not alternates: continue
        vp = [view(p) for p in pts]
        allv += vp
        for vs, dirr, texno, colno in polys:
            if max(vs) >= len(vp): continue
            q = [vp[i] for i in vs]
            faces.append((sum(v[2] for v in q) / 4, q, dirr, texno, colno))
    if not allv: return Image.new('RGB', size, bg)
    xs, ys = [v[0] for v in allv], [v[1] for v in allv]
    w, h = size
    s = 0.9 * min(w / max(1e-6, max(xs) - min(xs)), h / max(1e-6, max(ys) - min(ys)))
    ox, oy = w / 2 - s * (max(xs) + min(xs)) / 2, h / 2 - s * (max(ys) + min(ys)) / 2
    scr = lambda v: (ox - s * v[0], oy + s * v[1])     # -x: the model faces -z, so its right is the viewer's left
    im = Image.new('RGB', size, bg); dr = ImageDraw.Draw(im)
    for _, q, dirr, texno, colno in sorted(faces, key=lambda f: -f[0]):   # far first (+z is away)
        p = [scr(v) for v in q]
        if dirr & 0xF == 2 and texno < len(model.textures):
            tw, th, px = model.textures[texno]
            fx, fy = dirr & 0x10, dirr & 0x20
            for j in range(th):
                for i in range(tw):
                    c = px[(th - 1 - j if fy else j) * tw + (tw - 1 - i if fx else i)]
                    if not c & 0x8000: continue                 # transparent texel
                    cell = []
                    for u, v in ((i, j), (i + 1, j), (i + 1, j + 1), (i, j + 1)):
                        a, b = u / tw, v / th                    # VDP1: A top-left, B top-right, C bottom-right, D bottom-left
                        cell.append(tuple((1 - a) * (1 - b) * p[0][k] + a * (1 - b) * p[1][k] + a * b * p[2][k] + (1 - a) * b * p[3][k]
                                          for k in range(2)))
                    dr.polygon(cell, fill=rgb(c))
        else:
            dr.polygon(p, fill=rgb(colno) if colno & 0x8000 else (150, 150, 150))
    return im


def describe(model):
    alt = f' ({len(model.alternates)} alternates)' if model.alternates else ''
    return (f'{len(model.parts)} parts{alt}, {model.polygons} polygons, {len(model.textures)} textures; mesh {model.mesh_bytes:#x}, '
            f'animations {model.anim_bytes:#x}, textures {model.tex_bytes:#x} bytes; animations: '
            + ', '.join(ANIM_NAMES.get(c, f'{c:#04x}') for c in model.codes()))
