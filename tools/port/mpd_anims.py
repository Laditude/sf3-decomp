"""(28 Nov 2026, sync7; the build switch FIX_MAP_ANIMS, banks_build.py `map_anims`) S1's and S2's maps with their texture
animation table in 32-bit words, the form S3's X006 reads. In a module of its own, not in mpd.py: mpd.py is one of the
generating files of Work/port (tools/cachestamp.py compares their contents), and this step runs on the port's output at
image time, so the ports stay valid.

    python -I tools/port/test_mpd_anims.py        the made-up map's check (no disc data)
"""
import os, sys, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mpd import header, BASE, TINT, S3_WORDS

ANIMS = 6                           # header word 6 (+0x18): the texture animation table
HEAD_END = 0x2000                   # the header area: the chunk directory follows


def widen_anims(d):
    """(28 Nov 2026) S1's and S2's maps keep their texture animation table (header word 6) in 16-bit words, S3's X006
    (x006_texanim_init 0x06044688, x006_texanim_frame 0x0604473C) reads it in 32-bit words (S1's own X006 0x0604696C
    reads 16 bits, the same fields: {texture handle, width, height, wait, {frame offset, wait} ... 0xFFFE}, 0xFFFF
    ends). On S3's engine a 16-bit table reads as no animation at all (the fountain of Central Saraband stood still);
    the table is written again in 32-bit words in the header area's free space below 0x2000 (after the S3 header, its
    texture list and the zero tint) and word 6 pointed at it; nothing else moves. Idempotent for an S3-layout table
    (a map whose first run's word 0 is a 32-bit field is left). -> (bytes, changed)"""
    pp, h = header(d)
    w = list(struct.unpack_from('>%dI' % S3_WORDS, d, h))
    a = w[ANIMS] - BASE
    if not 0 < a < HEAD_END - 8: return bytes(d), False
    runs, o = [], a
    while struct.unpack_from('>H', d, o)[0] != 0xFFFF:
        if len(runs) > 255 or o + 8 > HEAD_END: raise ValueError('texture animation table without end')
        tex, wd, ht, wait = struct.unpack_from('>4H', d, o); o += 8
        frames = []
        while struct.unpack_from('>H', d, o)[0] != 0xFFFE:
            if len(frames) > 4096 or o + 4 > HEAD_END: raise ValueError('texture animation without end')
            frames.append(struct.unpack_from('>2H', d, o)); o += 4
        o += 2
        while struct.unpack_from('>H', d, o)[0] == 0xFFFE: o += 2         # (_2M012E.MPD: three extra ends, no run: left out)
        runs.append((tex, wd, ht, wait, frames))
    if not runs: return bytes(d), False
    out = b''
    for tex, wd, ht, wait, frames in runs:
        out += struct.pack('>4I', tex, wd, ht, wait) + b''.join(struct.pack('>2I', f, t) for f, t in frames) + struct.pack('>I', 0xFFFFFFFE)
    out += struct.pack('>I', 0xFFFFFFFF)
    last = HEAD_END
    while last > 0 and d[last - 1] == 0: last -= 1
    top = [last, w[18] - BASE + 4]
    if BASE <= w[TINT] < BASE + HEAD_END: top.append(w[TINT] - BASE + 6)      # (zero_tint's triple: zeros, but read)
    new = (max(top) + 15) & ~15
    if new + len(out) > HEAD_END or d[new:new + len(out)] != bytes(len(out)):
        raise ValueError(f'no free room for the 32-bit texture animation table ({len(out)} bytes at {new:#x})')
    o = bytearray(d)
    o[new:new + len(out)] = out
    struct.pack_into('>I', o, h + 4 * ANIMS, BASE + new)
    return bytes(o), True
