"""A TrueType web font from fontlib's traced outlines (standard library only): "SF3 Text", the game's text font drawn smooth.

    make_ttf(font_bytes) -> the .ttf file's bytes        (font_bytes: the 224 x 26-byte base font of the player's own disc)

Style d ("Smooth", the PC's default), the text layer only: the outline of every glyph, traced and grid-snapped by fontlib. The shadow
and the faint outline are the page's CSS. Nothing of a disc is embedded in this file: the font bytes are a parameter and the
output is made on the player's machine (theme.py) into the builder's work folder, never into git.

Metrics: 1 source pixel = 64 font units, em = 16 source pixels = 1024 units (a font-size of 16 x S px draws one source pixel as S
px). The baseline is the bottom of a capital letter (13 source pixels below the 16 x 14 cell's top), ascent 13, descent 1, so
line-height normal is the cell's own 14 pixels. Advance widths are fontlib.width (the game's). Contours are the traced loops
with their collinear points taken out, all points on the curve; fonts' implied-curve (off-curve) points are not needed for them.
Tables: head, hhea, maxp, OS/2, hmtx, cmap (format 4), loca, glyf, name, post.

The cmap maps Unicode to the font's codes through fontlib.code_of (ASCII, the star and four arrows) and leaves out what the game
font has no letter for: the solid blocks the font draws for * \\ ] ^ ` { | } and < >, which are a degree sign and a note here.
"""
import os, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fontlib

UNIT = 64                    # font units a source pixel
EM = 16 * UNIT
BASE = 13                    # source pixels from the cell's top to the baseline
ASC, DESC = BASE * UNIT, (14 - BASE) * UNIT
SNAP_SCALE = 2               # fontlib style d snaps to the output grid of this scale (the page draws at 2x and 3x)
FAMILY = 'SF3 Text'
NOTE = "Made from the player's own Shining Force III disc by the SF3Sync builder. Not distributed."
SYMBOLS = {0x2605: 0x80, 0x2193: 0x81, 0x2191: 0x82, 0x2190: 0x83, 0x2192: 0x84}     # fontlib.SYM
NO_LETTER = set(fontlib.BLOCK) | {ord('<'), ord('>')}


def codes():
    """the font codes that get a glyph, in glyph order"""
    return [c for c in list(range(32, 127)) + [0x80, 0x81, 0x82, 0x83, 0x84] if c not in NO_LETTER]


def unicode_of(code):
    for u, c in SYMBOLS.items():
        if c == code:
            return u
    return code


# ---- the contours -----------------------------------------------------------------------------------------------------
def _area(p):
    return sum(p[i][0] * p[(i + 1) % len(p)][1] - p[(i + 1) % len(p)][0] * p[i][1] for i in range(len(p))) / 2


def _simplify(p, tol=1.0):
    """integer points; a point on the line between its neighbours (within tol units) is dropped; repeats are dropped"""
    q = []
    for pt in p:
        if not q or pt != q[-1]:
            q.append(pt)
    if len(q) > 1 and q[0] == q[-1]:
        q.pop()
    changed = True
    while changed and len(q) > 3:
        changed = False
        out = []
        n = len(q)
        for i in range(n):
            a, b, c = q[i - 1], q[i], q[(i + 1) % n]
            dx, dy = c[0] - a[0], c[1] - a[1]
            L = (dx * dx + dy * dy) ** 0.5
            if L and abs(dx * (b[1] - a[1]) - dy * (b[0] - a[0])) / L <= tol and (b[0] - a[0]) * dx + (b[1] - a[1]) * dy >= 0 \
                    and (c[0] - b[0]) * dx + (c[1] - b[1]) * dy >= 0 and len(q) - len(out) > 3 and out and out[-1] == a:
                changed = True
                continue
            out.append(b)
        q = out if len(out) >= 3 else q
    return q


def contours(code, snap=None):
    """a glyph's loops in font units (y up), outer loops clockwise (TrueType's non-zero fill), holes the other way"""
    polys = fontlib.outline(code)
    loops = []
    for P in polys:
        S = fontlib.snap_grid(P, snap or SNAP_SCALE)
        loops.append([(round(x * UNIT), round((BASE - y) * UNIT)) for x, y in S])      # source pixels (y down) to font units (y up)
    loops = [_simplify(p) for p in loops]
    loops = [p for p in loops if len(p) >= 3 and abs(_area(p)) > 0]
    if loops:
        # the tracer's outer loops all run one way and its holes the other: turn them so the biggest loop is clockwise (area < 0 for y up)
        big = max(loops, key=lambda p: abs(_area(p)))
        if _area(big) > 0:
            loops = [p[::-1] for p in loops]
    return loops


def glyph_bytes(loops):
    if not loops:
        return b''
    pts = [p for l in loops for p in l]
    xs, ys = [p[0] for p in pts], [p[1] for p in pts]
    out = struct.pack('>hhhhh', len(loops), min(xs), min(ys), max(xs), max(ys))
    end = -1
    for l in loops:
        end += len(l)
        out += struct.pack('>H', end)
    out += struct.pack('>H', 0)
    flags, xb, yb = bytearray(), bytearray(), bytearray()
    px = py = 0
    for x, y in pts:
        f = 1
        for d, bit_short, bit_same, buf, w in ((x - px, 2, 0x10, xb, 'x'), (y - py, 4, 0x20, yb, 'y')):
            if d == 0:
                f |= bit_same
            elif -255 <= d <= 255:
                f |= bit_short | (bit_same if d > 0 else 0)
                buf.append(abs(d))
            else:
                buf += struct.pack('>h', d)
        flags.append(f)
        px, py = x, y
    return out + bytes(flags) + bytes(xb) + bytes(yb)


# ---- the tables -------------------------------------------------------------------------------------------------------------
def _pad4(b):
    return b + b'\0' * (-len(b) % 4)


def checksum(b):
    b = _pad4(b)
    return sum(struct.unpack('>%dI' % (len(b) // 4), b)) & 0xFFFFFFFF


def _cmap(pairs):
    """format 4 for a sorted list of (unicode, glyph id)"""
    segs = []
    for u, g in pairs:
        if segs and u == segs[-1][1] + 1 and g == segs[-1][2] + (u - segs[-1][0]):
            segs[-1][1] = u
        else:
            segs.append([u, u, g])
    segs.append([0xFFFF, 0xFFFF, 0])
    n = len(segs)
    sr = 2 * (1 << (n.bit_length() - 1))
    body = struct.pack('>HHHH', n * 2, sr, (n.bit_length() - 1), n * 2 - sr)
    body += b''.join(struct.pack('>H', s[1]) for s in segs) + b'\0\0'
    body += b''.join(struct.pack('>H', s[0]) for s in segs)
    body += b''.join(struct.pack('>H', (s[2] - s[0]) & 0xFFFF if s[0] != 0xFFFF else 1) for s in segs)
    body += b'\0\0' * n
    length = 6 + len(body)
    sub = struct.pack('>HHH', 4, length, 0) + body
    return struct.pack('>HH', 0, 1) + struct.pack('>HHI', 3, 1, 12) + sub


def _name(strings):
    recs = sorted(strings.items())
    off, data, rows = 0, b'', []
    for nid, s in recs:
        e = s.encode('utf-16-be')
        rows.append(struct.pack('>HHHHHH', 3, 1, 0x409, nid, len(e), off))
        data += e
        off += len(e)
    return struct.pack('>HHH', 0, len(recs), 6 + 12 * len(recs)) + b''.join(rows) + data


def make_ttfs(font_bytes, snaps):
    """{snap: the font file's bytes} for each output scale in SNAPS: the traced outlines are made once, then grid-snapped to each scale's
    pixel lines (10 Dec 2026: the page draws the game's pixel at k device pixels, k = 1 ... 6, and the outlines have to be snapped to
    THOSE lines or every horizontal and vertical edge falls between two device pixels and looks blurred)"""
    fontlib.load_font(font_bytes)
    fontlib._HI.clear()
    return {k: make_ttf(font_bytes, k, keep=True) for k in snaps}


def make_ttf(font_bytes, snap=None, keep=False):
    """the font file's bytes, its outlines snapped to the grid of SNAP output pixels a source pixel (default SNAP_SCALE)"""
    if not keep:
        fontlib.load_font(font_bytes)
        fontlib._HI.clear()
    order = [None] + codes()                                   # glyph 0 is .notdef
    glyphs, adv, bbox, allloops = [], [], [], []
    for c in order:
        if c is None:                                          # .notdef: a hollow box
            m = 64
            a = 8 * UNIT
            loops = [[(m, 0), (m, 11 * UNIT), (a - m, 11 * UNIT), (a - m, 0)],
                     [(2 * m, m), (a - 2 * m, m), (a - 2 * m, 11 * UNIT - m), (2 * m, 11 * UNIT - m)]]
            loops = [loops[0][::-1], loops[1]]
            adv.append(a)
        else:
            loops = contours(c, snap)
            adv.append(fontlib.width(c) * UNIT)
        glyphs.append(glyph_bytes(loops))
        allloops.append(loops)
        pts = [p for l in loops for p in l]
        bbox.append((min(p[0] for p in pts), min(p[1] for p in pts), max(p[0] for p in pts), max(p[1] for p in pts)) if pts else (0, 0, 0, 0))
    n = len(order)
    glyf, loca = b'', []
    for g in glyphs:
        loca.append(len(glyf))
        glyf += _pad4(g)
    loca.append(len(glyf))
    xmin = min(b[0] for b in bbox); ymin = min(b[1] for b in bbox)
    xmax = max(b[2] for b in bbox); ymax = max(b[3] for b in bbox)
    head = struct.pack('>IIIIHH', 0x00010000, 0x00010000, 0, 0x5F0F3CF5, 0x000B, EM) + struct.pack('>qq', 0, 0) \
        + struct.pack('>hhhhHHhhh', xmin, ymin, xmax, ymax, 0, 8, 2, 1, 0)
    hhea = struct.pack('>IhhhHhhhhhhhhhhhH', 0x00010000, ASC, -DESC, 0, max(adv), 0, 0, xmax, 1, 0, 0, 0, 0, 0, 0, 0, n)
    maxp = struct.pack('>IHHHHHHHHHHHHHH', 0x00010000, n, max(sum(len(l) for l in L) for L in allloops),
                       max(len(L) for L in allloops), 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0)
    ucs = [unicode_of(c) for c in order[1:]]
    os2 = struct.pack('>HhHHH', 4, sum(adv) // n, 400, 5, 0)
    os2 += struct.pack('>hhhhhhhh', 8 * UNIT, 8 * UNIT, 0, 4 * UNIT, 8 * UNIT, 8 * UNIT, 0, 6 * UNIT)   # subscript and superscript size and offset
    os2 += struct.pack('>hhh', 64, 256, 0)                                                              # strikeout size and position, family class
    os2 += bytes(10)                                                                                    # PANOSE: any
    os2 += struct.pack('>IIII', 1, 0, 0, 0)                                                             # Unicode ranges: Basic Latin
    os2 += b'SF3S' + struct.pack('>HHH', 0x40 | 0x80, min(ucs), max(ucs))                               # regular, use the typo metrics
    os2 += struct.pack('>hhhHH', ASC, -DESC, 0, ASC, 4 * DESC)
    os2 += struct.pack('>II', 1, 0)                                                                     # code page Latin 1
    os2 += struct.pack('>hhHHH', 9 * UNIT, 11 * UNIT, 0, 32, 1)                                         # x height, cap height, default, break, context
    assert len(os2) == 96, len(os2)
    cm = _cmap(sorted(zip(ucs, range(1, n))))
    name = _name({0: "Made from the player's own Shining Force III disc. Not for distribution.", 1: FAMILY, 2: 'Regular', 3: FAMILY + ' 1.0', 4: FAMILY, 5: 'Version 1.0',
                  6: 'SF3Text-Regular', 10: NOTE})
    post = struct.pack('>IIhhIIIII', 0x00030000, 0, -64, 64, 0, 0, 0, 0, 0)
    tables = {b'OS/2': os2, b'cmap': cm, b'glyf': glyf, b'head': head, b'hhea': hhea,
              b'hmtx': b''.join(struct.pack('>Hh', a, b[0]) for a, b in zip(adv, bbox)),
              b'loca': struct.pack('>%dI' % len(loca), *loca), b'maxp': maxp, b'name': name, b'post': post}
    tags = sorted(tables)
    nt = len(tags)
    sr = 16 * (1 << (nt.bit_length() - 1))
    out = struct.pack('>IHHHH', 0x00010000, nt, sr, nt.bit_length() - 1, nt * 16 - sr)
    pos = 12 + 16 * nt
    body = b''
    for t in tags:
        d = tables[t]
        out += t + struct.pack('>III', checksum(d), pos + len(body), len(d))
        body += _pad4(d)
    f = bytearray(out + body)
    ho = 12 + 16 * nt + sum(len(_pad4(tables[t])) for t in tags if t < b'head')
    adj = (0xB1B0AFBA - checksum(bytes(f))) & 0xFFFFFFFF
    struct.pack_into('>I', f, ho + 8, adj)
    return bytes(f)


# ---- reading it back (the tests, and a check of what was written) -------------------------------------------------------------
def read_tables(ttf):
    """{tag: bytes} of a font file; the directory's checksums are checked"""
    ver, nt = struct.unpack_from('>IH', ttf, 0)
    out = {}
    for i in range(nt):
        tag, cs, off, ln = struct.unpack_from('>4sIII', ttf, 12 + 16 * i)
        d = ttf[off:off + ln]
        if tag == b'head':
            d0 = d[:8] + b'\0\0\0\0' + d[12:]
            assert checksum(d0) == cs, 'head checksum'
        else:
            assert checksum(d) == cs, 'checksum of ' + tag.decode()
        out[tag.decode()] = d
    assert checksum(ttf) == 0xB1B0AFBA, 'whole-file checksum'
    return out


def read_cmap(tab):
    """{unicode: glyph id} of a format 4 cmap"""
    off = struct.unpack_from('>I', tab, 8)[0]
    fmt, length = struct.unpack_from('>HH', tab, off)
    assert fmt == 4
    n = struct.unpack_from('>H', tab, off + 6)[0] // 2
    base = off + 14
    ends = struct.unpack_from('>%dH' % n, tab, base)
    starts = struct.unpack_from('>%dH' % n, tab, base + 2 * n + 2)
    deltas = struct.unpack_from('>%dH' % n, tab, base + 4 * n + 2)
    out = {}
    for e, s, d in zip(ends, starts, deltas):
        if s == 0xFFFF:
            continue
        for u in range(s, e + 1):
            out[u] = (u + d) & 0xFFFF
    return out


def read_glyph(tabs, gid):
    """(contours as point lists) of glyph gid; the simple glyphs this module writes"""
    loca = struct.unpack('>%dI' % (len(tabs['loca']) // 4), tabs['loca'])
    g = tabs['glyf'][loca[gid]:loca[gid + 1]]
    if not g:
        return []
    nc = struct.unpack_from('>h', g, 0)[0]
    ends = struct.unpack_from('>%dH' % nc, g, 10)
    npt = ends[-1] + 1
    p = 10 + 2 * nc
    p += 2 + struct.unpack_from('>H', g, p)[0]
    flags = []
    while len(flags) < npt:
        f = g[p]; p += 1
        flags.append(f)
        if f & 8:
            flags += [f] * g[p]; p += 1
    xs, ys, cur = [], [], 0
    for f in flags:
        if f & 2:
            d = g[p]; p += 1
            cur += d if f & 0x10 else -d
        elif not f & 0x10:
            cur += struct.unpack_from('>h', g, p)[0]; p += 2
        xs.append(cur)
    cur = 0
    for f in flags:
        if f & 4:
            d = g[p]; p += 1
            cur += d if f & 0x20 else -d
        elif not f & 0x20:
            cur += struct.unpack_from('>h', g, p)[0]; p += 2
        ys.append(cur)
    out, s = [], 0
    for e in ends:
        out.append(list(zip(xs[s:e + 1], ys[s:e + 1])))
        s = e + 1
    return out


if __name__ == '__main__':
    if len(sys.argv) < 3:
        sys.exit('python -I tools/builder/fontttf.py BASE_FONT.bin OUT.ttf    (the 5,824-byte base font of a disc)')
    data = make_ttf(open(sys.argv[1], 'rb').read())
    open(sys.argv[2], 'wb').write(data)
    print(len(data), 'bytes,', len(codes()) + 1, 'glyphs')
