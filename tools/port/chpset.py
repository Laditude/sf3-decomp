"""Sprite sets (.CHP/.CHR, docs/MONSTER_GRAPHICS_S2.md, patches/sf3x/RECOLOUR.md): entries of 0x18 bytes
{u16 id, u16 w, u16 h, u8 directions, ..., u32 frame table at +0x10, u32 animation table at +0x14} until
id 0xFFFF; an animation table lists u32 script offsets (0 end), a script {u16 frame, u16 time} pairs up to a
command >= 0xF0; a frame table lists u32 frame offsets (0 end). Offsets count from the file (sheet) start.

A frame: u32 offset of its bit feed (from the frame), colour bytes (bit 7 clear: one of 125 recent colours
or 0x0000/0x8000/0x7FFF at 0x7D-0x7F; set: a literal colour word), each followed by an Elias-gamma run
length read from the bit feed.

S3's battle-HUD figures (ENEMY.CHP) are the monster's map sprite set (ENEMYS.CHP) with more frames and a
third animation; a map set becomes a HUD set by adding a third animation (here: the second, the walk)."""
import struct

rd16 = lambda d, o: struct.unpack_from('>H', d, o)[0]
rd32 = lambda d, o: struct.unpack_from('>I', d, o)[0]


def entries(s):
    o, out = 0, []
    while o + 0x18 <= len(s) and rd16(s, o) != 0xFFFF:
        out.append(dict(at=o, id=rd16(s, o), w=rd16(s, o + 2), h=rd16(s, o + 4), ft=rd32(s, o + 0x10), at_=rd32(s, o + 0x14)))
        o += 0x18
    return out


def offsets(s, o):
    out = []
    while o + 4 <= len(s) and rd32(s, o): out.append(rd32(s, o)); o += 4
    return out


def decode(s, off):
    """-> (pixels, bytes the frame takes)"""
    feed = [rd32(s, off)]; pos = off + 4; end = off + feed[0]
    buf = [0] * 0x80; buf[0x7E] = 0x8000; buf[0x7F] = 0x7FFF; bp = 0; out = []; st = [0x8000]
    def bit():
        if st[0] == 0x8000: st[0] = (s[off + feed[0]] << 8) | 0x80; feed[0] += 1
        b = st[0] & 0x8000; st[0] = (st[0] << 1) & 0xFFFF; return 1 if b else 0
    while pos < end:
        b = s[pos]; pos += 1
        if b & 0x80: v = (b << 8) | s[pos]; pos += 1; buf[bp] = v; bp = (bp + 1) % 0x7D
        else: v = buf[b]
        n = 1
        while bit(): n += 1
        c = 1
        for _ in range(n - 1): c = (c << 1) | bit()
        out += [v] * c
    return out, max(feed[0], end - off)


def hud_set(sheet, entry_id):
    """The sheet's set for sprite id entry_id as a stand-alone HUD set (one entry, three animations), or
    None. Every frame is checked to decode as the original."""
    e = next((x for x in entries(sheet) if x['id'] == entry_id), None)
    if e is None: return None
    scripts = offsets(sheet, e['at_']); frames = offsets(sheet, e['ft'])
    if not scripts or not frames or e['at_'] < min(scripts): return None
    lo = min(scripts); body = bytearray(sheet[lo:e['at_']])            # the scripts, as they are
    if len(scripts) < 3: scripts = scripts + [scripts[-1]] * (3 - len(scripts))
    out = bytearray(sheet[e['at']:e['at'] + 0x18]) + bytearray(b'\xff\xff' + bytes(0x16)) + body
    out += bytes(-len(out) % 4)
    at = len(out); out += b''.join(struct.pack('>I', 0x30 + x - lo) for x in scripts) + bytes(4)
    ft = len(out); out += bytes(4 * len(frames) + 4)
    new = {}
    for k, f in enumerate(frames):
        if f not in new:
            px, n = decode(sheet, f)
            new[f] = len(out); out += sheet[f:f + n] + bytes(-n % 4)
        struct.pack_into('>I', out, ft + 4 * k, new[f])
    struct.pack_into('>II', out, 0x10, ft, at)
    out += bytes(-len(out) % 16)
    for k, f in enumerate(frames):
        if decode(bytes(out), rd32(out, ft + 4 * k))[0] != decode(sheet, f)[0]: raise SystemExit(f'hud_set {entry_id:#x}: frame {k} differs')
    return bytes(out)


def frame_set(s, entry_id=None):
    """all decoded frames of a set (its first entry, or entry_id) as a set of tuples"""
    es = entries(s)
    e = es[0] if entry_id is None else next((x for x in es if x['id'] == entry_id), None)
    return {tuple(decode(s, f)[0]) for f in offsets(s, e['ft'])} if e else set()
