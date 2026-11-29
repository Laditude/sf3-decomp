"""A made-up S1/S2-layout map (no disc data): mpd_anims.widen_anims writes the 16-bit texture animation table in 32-bit words, and
a model of S3's x006_texanim_init (0x06044688) finds the animations in the result and none in the original.

    python -I tools/port/test_mpd_anims.py
"""
import os, sys, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mpd, mpd_anims

BASE = mpd.BASE


def made(table):
    """an S2-layout map file: the header pointer at 0, the header at 0x300 (22 words), the 16-bit table at 0x60, the
    chunk directory at 0x2000"""
    d = bytearray(0x2100)
    struct.pack_into('>I', d, 0, BASE + 0x10)
    struct.pack_into('>I', d, 0x10, BASE + 0x300)
    w = [0x11030000, BASE + 0xC, BASE + 0x4C, BASE + 0x50, BASE + 0x40, BASE + 0x58, BASE + 0x60] + [0] * 15
    w[15] = BASE + 0x1000; w[16] = BASE + 0x1200
    struct.pack_into('>22I', d, 0x300, *w)
    d[0x60:0x60 + len(table)] = table
    d[0x40:0x46] = bytes(6)
    d[0x1F00:0x1F04] = b'\x01\x02\x03\x04'                # something nonzero late in the area, so the free room starts after
    return bytes(d)


def s3_count(d):
    """x006_texanim_init's count: the header's word 6 list read in 32-bit words, one animation per -2, -1 ends"""
    pp, h = mpd.header(d)
    a = struct.unpack_from('>I', d, h + 24)[0] - BASE
    n, i = 1, 0
    while True:
        v = struct.unpack_from('>I', d, a + 4 * i)[0]
        if v == 0xFFFFFFFF: return n - 1
        if v == 0xFFFFFFFE: n += 1
        i += 1


def main():
    t = struct.pack('>4H', 0, 0x20, 0x20, 0) + b''.join(struct.pack('>2H', f, 12) for f in (0, 0x5A4, 0xB50, 0x5A4)) + struct.pack('>H', 0xFFFE)
    t += struct.pack('>4H', 0xC, 0x20, 0x20, 1) + struct.pack('>2H', 0x1094, 12) + struct.pack('>2H', 0x16C4, 12) + struct.pack('>H', 0xFFFE)
    t += struct.pack('>H', 0xFFFF) * 2
    d = mpd.to_s3(made(t))
    assert s3_count(d) == 0, 'the 16-bit table reads as no animation'
    o, changed = mpd_anims.widen_anims(d)
    assert changed and len(o) == len(d)
    assert s3_count(o) == 2, s3_count(o)
    pp, h = mpd.header(o)
    a = struct.unpack_from('>I', o, h + 24)[0] - BASE
    words = struct.unpack_from('>26I', o, a)
    assert words[:4] == (0, 0x20, 0x20, 0) and words[4:12] == (0, 12, 0x5A4, 12, 0xB50, 12, 0x5A4, 12) and words[12] == 0xFFFFFFFE, words
    assert words[13:17] == (0xC, 0x20, 0x20, 1), words
    assert words[17:23] == (0x1094, 12, 0x16C4, 12, 0xFFFFFFFE, 0xFFFFFFFF), words
    diff = [i for i in range(len(d)) if d[i] != o[i]]
    assert diff and min(diff) >= 0x300 and max(diff) < 0x2000, (hex(min(diff)), hex(max(diff)))      # the header's word 6 and the new table only
    # three extra ends after a run (S2's _2M012E.MPD): left out
    t2 = struct.pack('>4H', 0, 0x20, 0x20, 0) + struct.pack('>2H', 0, 12) + struct.pack('>H', 0xFFFE) * 4 + struct.pack('>H', 0xFFFF) * 3
    o2, ch2 = mpd_anims.widen_anims(mpd.to_s3(made(t2)))
    assert ch2 and s3_count(o2) == 1, s3_count(o2)
    # a map with no table, and a table that is 32-bit already (S3's): left as they are
    o3, ch3 = mpd_anims.widen_anims(mpd.to_s3(made(struct.pack('>H', 0xFFFF) * 4)))
    assert not ch3
    print('ok: 16-bit table widened (2 animations; 0 before), extra ends dropped, empty table left')


if __name__ == '__main__':
    main()
