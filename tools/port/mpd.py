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


TINT = 3                            # header word 3: {s16 r, g, b} added to the light ramp (word 1) at map init


def zero_tint(d):
    """S3's X006 adds the three halfwords header word 3 points at to every entry of the map's light ramp
    when the map loads (0x060440F6 -> 0x06046760); S2 and S3 maps hold small tints there (or zeros).
    S1's X006 never reads word 3 that way, and 47 of S1's 109 maps hold other values there ((-1, -1,
    -1), (486, -1, 485) for HEYA1: pink rooms, (-1, -1, 43) for HOME: purple). For S1's maps the word
    is pointed at a zero triple, written after the texture-id list of the S3 header (to_s3's free
    space). S3-layout header expected. -> (bytes, changed)"""
    pp, h = header(d)
    w = list(struct.unpack_from('>%dI' % S3_WORDS, d, h))
    o = w[TINT] - BASE
    if d[o:o + 6] == bytes(6): return bytes(d), False
    at = w[18] - BASE + 4                          # after to_s3's list {0xFFFF, 0}
    at = (at + 1) & ~1
    if at + 6 > 0x2000 or d[at:at + 6] != bytes(6):
        raise ValueError(f'no free room for a zero tint at {at:#x}')
    d = bytearray(d)
    struct.pack_into('>I', d, h + 4 * TINT, BASE + at)
    return bytes(d), True


BACKLIGHT = 0x20                    # header byte 0: S2/S3's light mode bit (S3 X006 0x060466AC)


def clear_backlight(d):
    """S2's and S3's per-vertex light (S3 X006 0x06046660, used by slot 11's light cache 0x0604716C)
    takes an extra step when bit 0x20 of the header's first byte is set: vertices facing away from the
    light (angle beyond 0x3FFF) get a lower index; on S1's battle 1 map (header 0x27) that puts every
    vertex of the cache at 0, the darkest ramp entry. S1's X006 (0x0604850C) has no such step and never
    tests the bit, yet 51 of S1's 109 maps set it. Cleared, S3's cache for S1 battle 1 equals S1's own
    (both engines' builders run in sh2emu on their states, 14 Oct 2026). -> (bytes, changed)"""
    pp, h = header(d)
    if not d[h] & BACKLIGHT: return bytes(d), False
    d = bytearray(d); d[h] &= ~BACKLIGHT & 0xFF
    return bytes(d), True


CHUNKS = 0x2000                     # chunk directory: {u32 address (file at 0x00290000), u32 size} per chunk


COPY_AT = 0x060A0000                # X006 copies chunk 20 here (streaming maps without flag 0x80)


def model_chunk(d):
    """S1 streaming maps (header flag 0x02) on S3's engine. Both engines read the model table at
    0x060A000C without flag 0x80 and in place at 0x0029210C with it, but they fill 0x060A0000
    differently: S3's X006 (0x06044280) copies chunk 20 there; S1's X006 (0x06046546) copies chunk 1
    without 0x80 (then chunk 19 over 0x00292100) and chunk 19 with 0x80. S1's scenes all link a
    helper that animates model attributes through the other table (0x80: 0x060A000C, else in place).
    So chunk 20's directory entry takes the chunk S1 copies:
      - no 0x80: chunk 1 (its table's PDATA pointers are 0x060Axxxx); chunk 1 keeps its address with
        size 0, as S3's own streaming maps (49 S1 maps);
      - 0x80 with a chunk 19 laid out for 0x060A0000 (Z_AS.MPD: 3 models X1Z_AS animates).
    No data moves; the surface block stays chunk 2 (X006 reads its address from the directory). Maps
    whose chunk is not laid out for 0x060A0000 are left alone. -> (bytes, None or 'chunk k -> 20')"""
    pp, h = header(d); flag = d[h]
    ent = lambda k: struct.unpack_from('>II', d, CHUNKS + 8 * k)
    if not (flag & 2) or ent(20)[1]: return d, None
    k = 19 if flag & 0x80 else 1
    a, s = ent(k)
    if not s or s > 0x10000: return d, None
    o = a - BASE; n = struct.unpack_from('>H', d, o + 8)[0]
    inside = lambda v: COPY_AT <= v < COPY_AT + s
    if not inside(struct.unpack_from('>I', d, o)[0]) or not n or not inside(struct.unpack_from('>I', d, o + 12)[0]):
        return d, None
    d = bytearray(d)
    struct.pack_into('>II', d, CHUNKS + 8 * 20, a, s)
    if k == 1: struct.pack_into('>II', d, CHUNKS + 8 * 1, a, 0)
    return bytes(d), f'chunk {k} -> 20'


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
