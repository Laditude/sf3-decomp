"""Map validator: would S3's field engine (X006) load a map file (MPD) without running off its buffers?

    python -I map_check.py PATH...            # MPD files, or folders (every *.MPD in them)
    python -I map_check.py --disc S3|S1|S2|PD # every MPD on the disc (tools/text/x5lib.py's discs; SF3_DISCS)
    python -I map_check.py --self-test

One line per problem, 'file: what', exit 1 when there is any (--quiet: only the problems; the default also prints the
count). --skip NAME,NAME leaves out files by name (known leftovers).

What the engine does (decomp/s3/x006.c; 22 Nov 2026, found with S3's row 77, X1AS_OKU on S1's AS_OKU.MPD): the file is
loaded at 0x00290000; word 0 points at a pointer to the header, the chunk directory is at file 0x2000, 8 bytes {u32
address, u32 size} per chunk (x006's MAP_CHUNK(n) is the address of chunk n / 8). The backdrop code decompresses the
chunks with s1st_decompress (1ST 0x06012FF8, the word LZ of tools/data/lzss.py) into the one buffer at 0x060B0000, a
64 KB window (every result is then DMAed as 0x10000 bytes to VDP2; X039 lies behind it), and reads the 0x200-byte palettes
named by header +60 and +64. The decompressor trusts its input: a pointer past the file reads whatever RAM holds there,
a stream that never ends (or decodes to more than 64 KB) writes over the code behind the buffer, and S3 hangs. Which
chunks are read:

  header byte 0 bit 4 (0x10)      x006_backdrop_ab: palette +60; chunks 14, 15 (backdrop 1), 16, 19 (the pattern tables)
  halfword 0 & 0x0440             x006_backdrop_a (byte 0 bit 2 or byte 1 bit 6): palette +60; chunks 14, 15
  header byte 1 bit 4 (0x10)      x006_backdrop_b: palette +64; chunks 17, 18, 19
  header byte 0 bit 3 (0x08)      x006_backdrop_load when chunk 17 has a size (and the game state +24 is 0): palette +64;
                                  chunks 17, 18

A chunk used is a problem when its address is 0 or outside the file, its size runs past the file, the stream (the whole
stream up to its end mark) leaves the file, never ends, refers back before its start, or decodes to more than 0x10000
bytes. A palette pointer outside the file is one too (x006_backdrop_a's bit-15 loop writes 256 entries into it)."""
import os, struct, sys

BASE = 0x00290000                 # where the file is loaded
DIR = 0x2000                      # the chunk directory
BUF = 0x10000                     # bytes the decompression buffer at 0x060B0000 holds (and the DMAs take)


def lz_size(d, o, end):
    """The word LZ of 1ST 0x06012FF8 run on d from offset o as the engine would, bounded by END (the file's end):
    -> (decoded bytes, stream bytes) or a string naming what went wrong. The output is not kept past what is needed:
    references are checked against the start of the output (the engine would read the buffer's lower neighbour)."""
    n = 0                                   # words out
    p = o
    out = bytearray()
    while True:
        if p + 2 > end: return 'the stream runs out of the file'
        ctl = struct.unpack_from('>H', d, p)[0]; p += 2
        for k in range(16):
            if p + 2 > end: return 'the stream runs out of the file'
            v = struct.unpack_from('>H', d, p)[0]; p += 2
            if ctl & (0x8000 >> k):
                if v == 0: return n * 2, p - o
                off, ln = v >> 5, (v & 31) + 2
                if off > n: return 'a reference reaches back before the output start'
                for _ in range(ln):
                    n += 1
                    if n * 2 > BUF: return 'decodes to more than 0x%X bytes' % BUF
            else:
                n += 1
                if n * 2 > BUF: return 'decodes to more than 0x%X bytes' % BUF


def which(d):
    """-> (problems so far, header offset or None, {chunk: why it is read}, [palette header offsets read])"""
    if len(d) < DIR + 8 * 32: return ['file shorter than its chunk directory (0x%X)' % (DIR + 8 * 32)], None, {}, []
    pp = struct.unpack_from('>I', d, 0)[0] - BASE
    if not 0 <= pp <= len(d) - 4: return ['header pointer 0x%X outside the file' % (pp + BASE)], None, {}, []
    h = struct.unpack_from('>I', d, pp)[0] - BASE
    if not 0 <= h <= len(d) - 24 * 4: return ['header at 0x%X outside the file' % (h + BASE)], None, {}, []
    b0, b1 = d[h], d[h + 1]
    use, pals = {}, []
    if b0 & 0x10:
        for c in (14, 15, 16, 19): use.setdefault(c, 'backdrop (header byte 0 bit 4)')
        pals.append(60)
    if (b0 << 8 | b1) & 0x0440:
        for c in (14, 15): use.setdefault(c, 'backdrop (header halfword 0 & 0x440)')
        if 60 not in pals: pals.append(60)
    if b1 & 0x10:
        for c in (17, 18, 19): use.setdefault(c, 'second backdrop (header byte 1 bit 4)')
        pals.append(64)
    if b0 & 0x08 and struct.unpack_from('>I', d, DIR + 8 * 17 + 4)[0]:
        for c in (17, 18): use.setdefault(c, 'scrolling backdrop (header byte 0 bit 3)')
        if 64 not in pals: pals.append(64)
    return [], h, use, pals


def check(d):
    """problems (strings) of one map file's bytes"""
    bad, h, use, pals = which(d)
    if h is None: return bad
    for o in pals:
        a = struct.unpack_from('>I', d, h + o)[0]
        if not (BASE <= a and a - BASE + 0x200 <= len(d)):
            bad.append('palette (header +%d) at 0x%08X: 0x200 bytes leave the file (%d bytes)' % (o, a, len(d)))
    for c in sorted(use):
        a, s = struct.unpack_from('>II', d, DIR + 8 * c)
        what = 'chunk %d (%s)' % (c, use[c])
        if not a: bad.append('%s: no address (the engine decompresses from 0)' % what); continue
        if a < BASE or a - BASE >= len(d): bad.append('%s: address 0x%08X outside the file (%d bytes)' % (what, a, len(d))); continue
        o = a - BASE
        if o + s > len(d): bad.append('%s: address 0x%08X + size 0x%X past the end (%d bytes)' % (what, a, s, len(d)))
        r = lz_size(d, o, len(d))
        if isinstance(r, str): bad.append('%s: address 0x%08X: %s' % (what, a, r)); continue
        n, used = r
        if s and used > s: bad.append('%s: its stream is 0x%X bytes, its directory size 0x%X' % (what, used, s))
    return bad


def disc_maps(tag):
    """[(name, bytes)] of every MPD on a disc"""
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'text'))
    import x5lib
    iso, files = x5lib.disc_files(tag)
    return [(f['name'], iso.read(f['lba'], f['size'])) for f in files if f['name'].upper().endswith('.MPD')]


def maps_in(paths):
    for p in paths:
        if os.path.isdir(p):
            for n in sorted(os.listdir(p)):
                if n.upper().endswith('.MPD'): yield n, open(os.path.join(p, n), 'rb').read()
        else:
            yield os.path.basename(p), open(p, 'rb').read()


def run(maps, skip=(), label=''):
    """check [(name, bytes)]; prints the problems; -> number of problems"""
    n = bad = 0
    for name, d in maps:
        if name in skip: continue
        n += 1
        for m in check(d):
            bad += 1
            print('%s%s: %s' % (label, name, m))
    print('%s%d maps checked, %d problems' % (label, n, bad))
    return bad


# ------------------------------------------------------------------------------------------------ self-test

def _synthetic(flags=(0x10, 0x00), chunks=(), size=0x20000, pals=True):
    """a small MPD: header at 0x100 (24 words), the directory, the palettes and CHUNKS ({k: stream bytes, or (address,
    size) to place it by hand}) after 0x2100"""
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'port'))
    import wlzss
    d = bytearray(size)
    struct.pack_into('>I', d, 0, BASE + 4)
    struct.pack_into('>I', d, 4, BASE + 0x100)
    d[0x100], d[0x101] = flags
    pal = 0x2100
    if pals: struct.pack_into('>II', d, 0x100 + 60, BASE + pal, BASE + pal)
    at = pal + 0x200
    for k, v in dict(chunks).items():
        if isinstance(v, tuple): struct.pack_into('>II', d, DIR + 8 * k, *v); continue
        d[at:at + len(v)] = v
        struct.pack_into('>II', d, DIR + 8 * k, BASE + at, len(v))
        at += (len(v) + 3) & ~3
    return bytes(d)


def self_test():
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'port'))
    import wlzss
    small = wlzss.compress([i & 0xFF for i in range(0x100)] * 4)          # 2 KB decoded
    big = wlzss.compress(list(range(0x8001)))                              # 0x10002 bytes decoded
    good = {14: small, 15: small, 16: small, 19: small}
    assert check(_synthetic(chunks=good)) == [], check(_synthetic(chunks=good))
    assert check(_synthetic(flags=(0, 0), chunks={})) == []                # no backdrop: nothing is read
    assert check(_synthetic(flags=(0x00, 0x10), chunks={17: small, 18: small, 19: small})) == []
    r = check(_synthetic(chunks={14: small, 15: small, 16: small, 19: (BASE + 0x30000, 0x40)}))   # past the file's end
    assert len(r) == 1 and 'outside the file' in r[0], r
    r = check(_synthetic(chunks={14: small, 15: small, 16: small}))        # chunk 19 missing
    assert len(r) == 1 and 'no address' in r[0], r
    r = check(_synthetic(chunks={14: small, 15: big, 16: small, 19: small}))
    assert len(r) == 1 and 'more than 0x10000' in r[0], r
    r = check(_synthetic(chunks={14: small, 15: small[:-2] + b'\xFF\xFF', 16: small, 19: small}))   # no end mark
    assert r and any('15' in x for x in r), r
    r = check(_synthetic(chunks={14: small, 15: b'\x80\x00\x00\x20' + bytes(4), 16: small, 19: small}))   # reference at the start
    assert len(r) == 1 and 'before' in r[0], r
    r = check(_synthetic(chunks=good, pals=False))                         # palette pointer 0
    assert len(r) == 1 and 'palette' in r[0], r
    r = check(_synthetic(chunks={14: small, 15: small}, flags=(0x04, 0x00)))   # halfword & 0x0440 only reads 14, 15
    assert r == [], r
    print('self-test ok')


def main():
    a = sys.argv[1:]
    if '--self-test' in a: return self_test()
    skip, quiet, paths, discs = set(), False, [], []
    i = 0
    while i < len(a):
        if a[i] == '--skip': skip |= set(a[i + 1].split(',')); i += 2
        elif a[i] == '--disc': discs.append(a[i + 1]); i += 2
        elif a[i] == '--quiet': quiet = True; i += 1
        else: paths.append(a[i]); i += 1
    bad = 0
    for t in discs: bad += run(disc_maps(t), skip, t + ': ')
    if paths: bad += run(maps_in(paths), skip)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
