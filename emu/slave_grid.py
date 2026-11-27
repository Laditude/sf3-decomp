"""SYNTHETIC inputs for emu/slave_test.py --grid (27 Nov 2026): each of the slave's handlers (decomp/s3/1st_sgl7.c)
called through the trampolines with its argument, its command's words and the work-area fields it reads from a seeded
generator (edge values and the ranges real frames use: emu/slave_test.py's --queues states), the original against
the C (slave_test.Rig). The pieces of the object command (the 128 modes' depth, order and command pieces) and the
fit and sprite helpers are reached through the commands, as in the original (its pieces jump to one another).
Scratch memory 0x060E2000-0x060E7EFF: the far end of the command records' buffer, which no frame fills."""
import random, struct
import funcdiff as F

GBR = 0x060FFC00
M32 = 0xFFFFFFFF
SCR = 0x060E2000
STREAM = SCR              # the command's words
VERTS = SCR + 0x100       # 12 bytes a point, up to 40
POLYS = SCR + 0x300       # 20 bytes a polygon, up to 24
ATTRS = SCR + 0x500       # 12 bytes a polygon
TEXT = SCR + 0x640        # 32 textures x 8 bytes
VREC = SCR + 0x800        # the vertex records, 16 bytes, up to 41
BUCKETS = SCR + 0xC00     # 256 depth lists
CMDS = SCR + 0x1000       # the records, 36 bytes, up to 64
SHADE = SCR + 0x2000      # 3 KB of shading tables
LISTS = SCR + 0x3000      # the frame end's 2 KB of depth and sort lists
DMA = SCR + 0x3800        # the frame end's DMA table (12-byte entries)
CT = 0x20000000           # the stream's cache-through bit


class Mem(dict):
    def b(self, a, v): self[a & M32] = v & 0xFF
    def h(self, a, v):
        for i, x in enumerate(struct.pack('>H', v & 0xFFFF)): self[(a + i) & M32] = x
    def w(self, a, v):
        for i, x in enumerate(struct.pack('>I', v & M32)): self[(a + i) & M32] = x
    def fill(self, a, n, rnd, alphabet=None):
        for i in range(n): self[(a + i) & M32] = rnd.choice(alphabet) if alphabet else rnd.randrange(256)


def e32(rnd):
    return rnd.choice((0, 1, 2, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000000, 0x10000, 0xFFFF, 0x8000, 0xFFFF0000,
                       rnd.randrange(0x10000), rnd.randrange(1 << 32), rnd.randrange(1 << 32)))


def s16(rnd, lo, hi):
    return rnd.randrange(lo, hi) & 0xFFFF


def screen(m, rnd):
    """the centre, size, margin and the screen range as real frames have them, or random"""
    if rnd.randrange(3):
        m.w(GBR + 148, 0x00A00070); m.w(GBR + 816, 0x014000E0); m.w(GBR + 908, rnd.choice((0, 0x14, 20)))
        m.w(GBR + 156, 0x01E00270); m.w(GBR + 140, 0x03C004E0)
    else:
        m.w(GBR + 148, rnd.randrange(400) << 16 | rnd.randrange(300)); m.w(GBR + 816, e32(rnd))
        m.w(GBR + 908, rnd.randrange(64)); m.w(GBR + 156, e32(rnd)); m.w(GBR + 140, e32(rnd))


def setters(rnd, fn):
    m = Mem()
    m.b(GBR + 169, rnd.randrange(256))
    for k in range(4): m.w(STREAM + 4 * k, e32(rnd))
    a = e32(rnd)
    if fn == 0x060158A0: a = rnd.choice((0x06016F42, 0x0600E590))
    return a, m


def window(rnd):
    m = Mem()
    for k in range(3): m.w(STREAM + 4 * k, e32(rnd) if rnd.randrange(3) == 0 else (rnd.randrange(-400, 400) & 0xFFFF) << 16 | (rnd.randrange(-400, 400) & 0xFFFF))
    m.w(0x060FFF04, rnd.choice((0x02000140, e32(rnd))))
    return rnd.choice((0, 0x10000, 0x10800, 0x3FFF, 0x13FFF)) | rnd.choice((0, rnd.randrange(256) << 16)) | rnd.randrange(0x10000) * rnd.randrange(2), m


def window_sel(rnd):
    m = Mem()
    m.fill(0x060FFEFC, 0x70, rnd)
    m.w(0x060FFF04, rnd.choice((0x02000140, e32(rnd))))
    m.b(GBR + 169, rnd.randrange(256))
    m.w(GBR + 64, rnd.choice((0, 0x8000, e32(rnd))))
    return rnd.choice((0, 1, 0x40000000, 0xC0000000, 2, e32(rnd))), m


def link_list(rnd):
    m = Mem()
    m.fill(CMDS, 36 * 12, rnd)
    for k in range(12):
        m.h(CMDS + 36 * k + 30, rnd.choice((rnd.randrange(0x4000), rnd.randrange(0x10000), 0x7FFF, 0x8000, 0)))
    m.fill(BUCKETS, 0x400, rnd)
    m.w(GBR + 56, BUCKETS + rnd.choice((0, 0x200)))
    m.b(GBR + 169, rnd.randrange(256))
    n = rnd.randrange(1, 10)
    m.w(STREAM, n); m.w(STREAM + 4, e32(rnd))
    return CMDS + 36 * rnd.randrange(n - 1, 12), m


def frame_end(rnd):
    m = Mem()
    m.w(0x0602148C, LISTS); m.w(0x06021488, DMA)
    for k in range(0x200): m.b(LISTS + k, 0)
    for k in range(0x200, 0x800): m.b(LISTS + k, 0)
    nrec = rnd.randrange(0, 30)
    m.fill(CMDS, 36 * 30, rnd)
    lists = {}
    for k in range(nrec):
        b = rnd.choice((rnd.randrange(128, 256), rnd.randrange(0, 256), 255, 128, 0))    # window 0's lists 128-255
        lists.setdefault(b, []).append(k)
        m.h(CMDS + 36 * k + 30, rnd.choice((rnd.randrange(0x10000), rnd.randrange(0x4000), (b - 128) << 8 | rnd.randrange(256))))
    for b, ks in lists.items():
        m.w(LISTS + 4 * b, CMDS + 36 * ks[0])
        for i, k in enumerate(ks): m.w(CMDS + 36 * k + 32, CMDS + 36 * ks[i + 1] if i + 1 < len(ks) else 0)
    m.fill(DMA, 12 * 40, rnd)
    m.b(GBR + 169, rnd.choice((0, 0x10, 0x20, 0x31, rnd.randrange(256))))
    m.b(0x060FFCB0, rnd.choice((0x81, 0x01, 0x80, rnd.randrange(256))))
    m.fill(0x060FFEFC, 0x40, rnd)
    m.w(GBR + 64, rnd.choice((0, 0x8000)))
    return 0, m


def sprite(rnd, four):
    m = Mem()
    screen(m, rnd)
    m.w(GBR + 52, CMDS + 36 * rnd.randrange(4)); m.fill(CMDS, 36 * 6, rnd)
    m.fill(BUCKETS, 0x400, rnd); m.w(GBR + 56, BUCKETS + rnd.choice((0, 0x200)))
    m.w(GBR + 60, TEXT); m.fill(TEXT, 32 * 8, rnd)
    for k in range(32):
        m.h(TEXT + 8 * k, rnd.choice((8, 16, 24, 32, 64, rnd.randrange(1, 128), rnd.randrange(0x10000))))
        m.h(TEXT + 8 * k + 2, rnd.choice((8, 16, 32, rnd.randrange(1, 128), rnd.randrange(0x10000))))
    m.h(GBR + 160, rnd.choice((0x3FFF, 0x800, rnd.randrange(0x10000))))
    m.b(GBR + 169, rnd.randrange(256))
    zp = rnd.randrange(16)
    ctrl = (rnd.randrange(16) << 12) | (zp << 8) | rnd.randrange(256)
    depth = rnd.choice((rnd.randrange(0x800), rnd.randrange(0x4000), rnd.randrange(0x10000)))
    if rnd.randrange(4) == 0:                                # on the depth range's edge
        depth = (struct.unpack('>H', bytes((m[GBR + 160], m[GBR + 161])))[0] + rnd.choice((-1, 0, 0, 1))) & 0xFFFF
    xs = lambda: (rnd.randrange(-500, 700) << 16 | rnd.randrange(0x10000)) & M32 if rnd.randrange(6) else e32(rnd)
    m.w(STREAM, rnd.randrange(32) << 16 | rnd.randrange(0x10000))
    m.w(STREAM + 4, e32(rnd))
    m.w(STREAM + 8, xs()); m.w(STREAM + 12, xs())
    m.w(STREAM + 16, rnd.choice((0x10000, 0x8000, 0x18000, 0x20000, rnd.randrange(0x40000), e32(rnd))))
    if four:
        import math
        t = rnd.random() * 6.2832
        c, s = (int(math.cos(t) * 65536) & M32, int(math.sin(t) * 65536) & M32) if rnd.randrange(4) else (e32(rnd), e32(rnd))
        m.w(STREAM + 20, c); m.w(STREAM + 24, s)
    return ctrl << 16 | depth, m


def objects(rnd, k):
    """an object: k picks the polygons' modes (k, k + 37, ... mod 128), so the runs cover all 128"""
    import math
    m = Mem()
    n = rnd.choice((1, 2, 3, 4, 5, 8, 12, 20, rnd.randrange(1, 41)))
    npoly = rnd.choice((1, 2, 3, 6, 12, rnd.randrange(1, 25)))
    screen(m, rnd)
    m.w(GBR + 40, VREC); m.fill(VREC, 16 * 41, rnd)
    for i in range(41):                                    # the record past the last: a stale depth, some 0
        m.w(VREC + 16 * i + 12, rnd.choice((rnd.randrange(0x100000, 0x8000000), 0, e32(rnd))))
    g108 = rnd.choice((0x02000000, 0x01000000, 0x00C00000, 0x04000000, e32(rnd)))
    m.w(GBR + 108, g108)
    m.b(GBR + 173, rnd.choice((1, 2, 2, 3, 4)))
    m.w(GBR + 892, rnd.choice((0, 1, 1, e32(rnd))))
    m.w(GBR + 900, rnd.choice((0, 0, 1, 0xFFFFFFFF, rnd.randrange(-50, 50) & M32, e32(rnd))))
    m.w(GBR + 52, CMDS); m.fill(CMDS, 36 * 26, rnd, (0xEE,))
    m.fill(BUCKETS, 0x400, rnd); m.w(GBR + 56, BUCKETS + rnd.choice((0, 0x200, 0x100)))
    m.w(GBR + 60, TEXT - 4 * 0); m.fill(TEXT, 32 * 8, rnd)
    m.w(GBR + 100, SHADE); m.fill(SHADE, 0xC00, rnd, (0, 1, 15, 16, 30, 31, 0x7F, 0x80, 0xFF) if rnd.randrange(2) else None)
    lx = [rnd.randrange(-0x10000, 0x10000) for _ in range(3)] if rnd.randrange(3) else [e32(rnd) for _ in range(3)]
    for i, v in enumerate(lx): m.w(GBR + 88 + 4 * i, v)
    m.h(GBR + 160, rnd.choice((0x3FFF, 0x800, 0x2000, rnd.randrange(0x10000))))
    m.h(GBR + 136, rnd.randrange(0x10000))
    m.b(GBR + 169, rnd.randrange(256))
    m.w(0x0601621C, rnd.choice((0, 0, 1, e32(rnd))))
    m.h(0x06016D08, rnd.choice((0xFFE0, 0xFFE0, 0xFE40, 0xFE20, rnd.randrange(0x10000))))
    # the matrix: a rotation (16.16) and a translation in front, or random words
    if rnd.randrange(5):
        a, b, c = (rnd.random() * 6.2832 for _ in range(3))
        R = [[math.cos(a) * math.cos(b), -math.sin(a), math.sin(b)], [math.sin(a), math.cos(a) * math.cos(c), -math.sin(c)],
             [-math.sin(b), math.sin(c), math.cos(b) * math.cos(c)]]
        sc = rnd.choice((1.0, 1.0, 0.5, 2.0, 4.0))
        tz = rnd.choice((rnd.randrange(0x200000, 0x8000000), rnd.randrange(0x10000, 0x400000), rnd.randrange(-0x400000, 0x400000),
                         rnd.randrange(0x10000000, 0x40000000)))      # (the last: depths whose high byte passes 0x7F)
        T = [rnd.randrange(-0x2000000, 0x2000000), rnd.randrange(-0x1800000, 0x1800000), tz]
        mat = []
        for r in range(3): mat += [int(R[r][j] * sc * 65536) & M32 for j in range(3)] + [T[r] & M32]
    else:
        mat = [e32(rnd) for _ in range(12)]
    big = rnd.randrange(6) == 0
    for i in range(n):
        for j in range(3):
            m.w(VERTS + 12 * i + 4 * j, (rnd.randrange(-0x4000000, 0x4000000) if big else rnd.randrange(-0x600000, 0x600000)) & M32)
    if rnd.randrange(4) == 0:
        # on the depth tests' edges: an identity rotation and points at z = 0, so every z' is the translation exactly:
        # half the bias (the near-clipped family's near test), the range's far edge (16.16 and whole parts), each +-1
        m.w(0x0601621C, 0)
        g173 = m[GBR + 173]
        bias = (g108 >> 16) >> g173
        far = struct.unpack('>H', bytes((m[GBR + 160], m[GBR + 161])))[0]
        far = far - 0x10000 if far & 0x8000 else far
        tz = rnd.choice((((bias << 16) & M32) >> 1, ((far + bias) << 16) & M32, ((far + bias) << 16 | 0xFFFF) & M32,
                         (bias + 1) << 16, g108 >> (g173 + 2))) + rnd.choice((-1, 0, 0, 1))
        mat = [0x10000, 0, 0, rnd.randrange(-0x100000, 0x100000) & M32, 0, 0x10000, 0, rnd.randrange(-0x100000, 0x100000) & M32,
               0, 0, 0x10000, tz & M32]
        for i in range(n):
            m.w(VERTS + 12 * i + 8, 0)
        if rnd.randrange(2):
            # points on the screen test's edges: z' = the numerator makes the quotient 1.0, so a point's offsets are its
            # x', y' whole parts: x on centre + offset + margin = width + 2 x margin, y on centre + offset = height + margin
            mat[11] = g108 & M32
            cx, cy = struct.unpack('>hh', bytes(m[GBR + 148 + i] for i in range(4)))
            wh = struct.unpack('>HH', bytes(m[GBR + 816 + i] for i in range(4)))
            mg = struct.unpack('>I', bytes(m[GBR + 908 + i] for i in range(4)))[0]
            mat[3] = mat[7] = 0
            for i in range(n):
                ex = (wh[0] + 2 * mg - mg - cx + rnd.choice((-1, 0, 0, 1))) & 0xFFFF
                ey = (wh[1] + mg - cy + rnd.choice((-1, 0, 0, 1))) & 0xFFFF
                ex = ex - 0x10000 if ex & 0x8000 else ex
                ey = ey - 0x10000 if ey & 0x8000 else ey
                m.w(VERTS + 12 * i, ((ex if rnd.randrange(2) else rnd.randrange(-100, 100)) << 16 | rnd.choice((0, 0x8000))) & M32)
                m.w(VERTS + 12 * i + 4, ((ey if rnd.randrange(2) else rnd.randrange(-100, 100)) << 16 | rnd.choice((0, 0x8000))) & M32)
    for p in range(npoly):
        nx = [rnd.randrange(-0x10000, 0x10001) for _ in range(3)] if rnd.randrange(4) else [e32(rnd) for _ in range(3)]
        for j in range(3): m.w(POLYS + 20 * p + 4 * j, nx[j])
        for j in range(4): m.h(POLYS + 20 * p + 12 + 2 * j, rnd.choice((rnd.randrange(n), rnd.randrange(n), n if rnd.randrange(20) == 0 else 0)))
        mode = (k + 37 * p) % 128 if rnd.randrange(4) else rnd.randrange(128)
        m.h(ATTRS + 12 * p, mode | (rnd.randrange(2) << 8) | (rnd.randrange(128) << 9 if rnd.randrange(3) == 0 else 0))
        m.h(ATTRS + 12 * p + 2, rnd.randrange(32))
        m.h(ATTRS + 12 * p + 4, rnd.choice((0, 4, 0x08, 0x28, 0x2C, 0x0C, 0x88, rnd.randrange(0x10000))))
        m.h(ATTRS + 12 * p + 6, rnd.randrange(0x10000))
        m.h(ATTRS + 12 * p + 8, rnd.randrange(0x10000))
        m.h(ATTRS + 12 * p + 10, rnd.randrange(0x10000))
    m.w(STREAM, VERTS); m.w(STREAM + 4, npoly); m.w(STREAM + 8, POLYS); m.w(STREAM + 12, ATTRS)
    for j, v in enumerate(mat): m.w(STREAM + 16 + 4 * j, v)
    return n, m


def screen_cmd(rnd):
    m = Mem()
    if rnd.randrange(3) == 0:                               # s1st_hook_set's command in place of the clear sprite
        m.w(0x06015A70, SCR + 0x40 + 4 * rnd.randrange(16))
    return (e32(rnd) if rnd.randrange(3) == 0 else 4 * rnd.randrange(32)), m


def ramp(rnd):
    m = Mem()
    m.w(GBR + 72, (0x260EE300 + 4 * rnd.randrange(64)) if rnd.randrange(4) else e32(rnd))
    m.h(0x06016D0A, rnd.choice((0xFFE0, rnd.randrange(0x10000))))
    return rnd.choice((0xFE40, 0xFFE0, 0, e32(rnd))), m


def run(rig, runs, seed, only):
    """every handler runs times; returns the number that differ"""
    rnd = random.Random(seed)
    P = STREAM | CT
    cases = [(fn, 'h', lambda fn=fn: setters(rnd, fn)) for fn in
             (0x0601589C, 0x060158A0, 0x06015934, 0x06015948, 0x0601595A, 0x06015966, 0x0601596A, 0x0601596E)]
    cases += [(0x060158CC, 'TR2', lambda: (SCR + 4 * rnd.randrange(64), Mem())),
              (0x060158DE, 'void', lambda: (SHADE, Mem())),
              (0x06015B80, 'void', lambda: (0, Mem())),
              (0x06015972, 'h', lambda: screen_cmd(rnd)),
              (0x06016CE6, 'c', lambda: ramp(rnd)),
              (0x06016CF4, 'cv', lambda: ramp(rnd)),         # (r0: the original leaves an address, type 48 ignores it)
              (0x06016D00, 'c', lambda: ramp(rnd)),
              (0x06015A7E, 'h', lambda: window(rnd)),
              (0x06015AF2, 'h', lambda: window_sel(rnd)),
              (0x06015B10, 'h', lambda: window_sel(rnd)),
              (0x06016DD0, 'h', lambda: link_list(rnd)),
              (0x0600E984, 'h', lambda: frame_end(rnd)),
              (0x0600EB22, 'h', lambda: sprite(rnd, False)),
              (0x0600EB88, 'h', lambda: sprite(rnd, True))]
    cases += [(0x06015D58, 'h', None)]
    bad = 0
    for fn, kind, mk in cases:
        if only and fn not in only: continue
        diffs, ends = [], {}
        for k in range(runs):
            rnd.seed(seed * 1000003 + fn * 7919 + k)
            arg, pokes = objects(rnd, k) if fn == 0x06015D58 else mk()
            rig.R.pokes = sorted(pokes.items())
            if kind == 'h':
                ro, rh = rig.pair_handler(fn, arg, P)
            elif kind in ('c', 'cv'):                           # ordinary C calling convention in both
                ro, rh = rig.pair_plain(fn, arg)
            else:
                ro, rh = rig.pair_helper(fn, (arg,), 'TR2' if kind == 'TR2' else 'TO')
            ends[ro[0][0]] = ends.get(ro[0][0], 0) + 1
            void = kind in ('void', 'cv')
            if not F.same(ro, rh, void):
                diffs.append(f'run {k} arg {arg:#x}: {F.detail(ro, rh, void)}')
        rig.R.pokes = []
        bad += bool(diffs)
        print(f'{fn:08X}: ' + (f'same in all {runs} runs (original: ' + ', '.join(f'{v} {k}' for k, v in sorted(ends.items())) + ')'
                               if not diffs else f'DIFFERS in {len(diffs)} of {runs}'), flush=True)
        for d in diffs[:4]: print('   ', d)
    return bad
