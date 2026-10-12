"""Convert an S2 map file (MPD) to the S3 engine's header layout.

    python -I mpd.py S2_FILE.MPD OUT.MPD          # one file
    python -I mpd.py --check DISC                 # header layout of every MPD on a disc

MPD files load at 0x00290000. Word 0 points at a pointer to the header; the S3 field engine (X006)
keeps the header address at 0x06048700 and reads it by word offset. S2 headers have 22 words, S3
headers 24: S3 inserts two after word 16 (evidence: S3 X006 0x06045E48 and 0x06044012, docs/PORT_S2.md):

  word 15 (+0x3C)  palette 1, 0x200 bytes -> CRAM +0x800         (both engines)
  word 16 (+0x40)  palette 2, 0x200 bytes -> CRAM +0xA00         (both engines)
  word 17 (+0x44)  palette 3, 0x200 bytes -> CRAM +0x600         (S3 only; used when word 7's list is empty)
  word 18 (+0x48)  halfword list ending in 0xFFFF (texture ids)  (S3 only)
  S2 words 17..21 = S3 words 19..23 (S3 X006 reads +0x4C..+0x5C; +0x5C goes to X005)

Conversion: the header is rewritten in the file's free space below 0x2000 (every S2 map has at least
3.6 KB there) with palette 3 = palette 2 (as 71 of 98 S3 maps have) and an empty texture list, and
the header pointer is re-pointed. Nothing else in the file moves; the old header stays where it was
(S2 maps whose palette-2 pointer points at it keep the same palette bytes).
Only S3-layout maps occur on the S3 disc in scenes (BTL42, MUHASI, SNIOKI are unused S2 leftovers).
"""
import struct, sys, os

BASE = 0x00290000
S2_WORDS, S3_WORDS = 22, 24


def header(d):
    """-> (offset of the header pointer, header offset)."""
    pp = struct.unpack_from('>I', d, 0)[0] - BASE
    return pp, struct.unpack_from('>I', d, pp)[0] - BASE


def layout(d):
    """'S3' if header word 17 is a pointer into the file (palette 3), else 'S2'."""
    pp, h = header(d)
    w17 = struct.unpack_from('>I', d, h + 17 * 4)[0]
    return 'S3' if BASE <= w17 < BASE + len(d) else 'S2'


def to_s3(d):
    """S2-layout MPD bytes -> S3-layout MPD bytes (same size)."""
    if layout(d) == 'S3': return bytes(d)
    pp, h = header(d)
    w = list(struct.unpack_from('>%dI' % S2_WORDS, d, h))
    end = 0x2000
    while end > 0 and d[end - 1] == 0: end -= 1
    new = (end + 0x13) & ~0xF                      # 16-aligned, after a gap
    lst = new + S3_WORDS * 4
    if lst + 4 > 0x2000: raise ValueError('no room below 0x2000 for the S3 header')
    out = w[:17] + [w[16], BASE + lst] + w[17:]
    o = bytearray(d)
    struct.pack_into('>%dI' % S3_WORDS, o, new, *out)
    struct.pack_into('>HH', o, lst, 0xFFFF, 0)
    struct.pack_into('>I', o, pp, BASE + new)
    return bytes(o)


CHUNKS = 0x2000                     # chunk directory: {u32 address (file at 0x00290000), u32 size} per chunk


def model_flag(d):
    """S1 streaming maps (header flag 0x02) keep their models in chunk 1 and the surface block in
    chunk 2 without flag 0x80. S3's field engine (X006 0x060442A0) reads a streaming map's models from
    chunk 1 only with flag 0x80, else from chunk 20 copied to 0x060A0000 (empty here: the engine then
    walks garbage). S3 has the same layout with 0x80 set (BTLA8.MPD). -> (bytes, changed)"""
    pp, h = header(d); flag = d[h]
    size = lambda k: struct.unpack_from('>I', d, CHUNKS + 8 * k + 4)[0]
    if not (flag & 2) or flag & 0x80 or not size(1) or size(20): return d, False
    d = bytearray(d); d[h] |= 0x80
    return bytes(d), True


def main():
    a = sys.argv[1:]
    if not a: print(__doc__); sys.exit(1)
    if a[0] == '--check':
        sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'disc'))
        from iso import Iso
        iso = Iso(a[1]); n = {}
        for e in iso.walk():
            if e['name'].endswith('.MPD'):
                k = layout(iso.read(e['lba'], e['size'])); n.setdefault(k, []).append(e['name'])
        for k, v in n.items(): print(k, len(v), ' '.join(v) if len(v) < 10 else '')
        return
    d = open(a[0], 'rb').read()
    o = to_s3(d)
    open(a[1], 'wb').write(o)
    pp, h = header(o)
    print(f'{a[0]}: {layout(d)} layout -> S3 header at +0x{h:X} (pointer at +0x{pp:X})')


if __name__ == '__main__':
    main()
