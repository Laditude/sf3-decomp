"""funcdiff's runner (emu/funcdiff.py) on 1ST's real-time Gouraud library in C (decomp/s3/1st_sgl6.c, 0x06013224-
0x060135A2: the point, the direction, the init, the shading, the draw, the flush, the ramp setters and the two table
builders): the original 1ST against a built one, on SYNTHETIC inputs built here (a seeded grid with edge values) in a
state with 1ST resident. The captured calls of the real game (X014's and X044's) are run by emu/funcdiff.py itself
(--captures); this file is the grid and the S bit.

    python -I emu/gouraud1st_test.py [--hyb HYBRID_1ST.BIN] [--runs 300] [--state STATE] [--only ADDR,...] [--sbit]

For every routine the variable block (0x06013630-0x060137AB), an object (SGL's PDATA: the point count, polygons with
their four vertex indices, attributes with the Gouraud flag, the normals), the light, the current matrix (GBR+28) and
the colour planes' pointer (GBR+100) are filled with random values from a seeded generator, edge values included
(the largest normals and lights: the 32-bit sum of three 16 x 16 products overflows then, which is where the S bit
would show), the call made with the original and the C in sh2emu, and the results, every byte written and every call
out compared (funcdiff's pair()). One line a routine; exit 1 when any differ.

--sbit: SR's S bit set (1) in both runs. The game never sets it (no `sets` in any module's code; all states S = 0),
the C makes the sums an S = 0 MAC makes, so a difference is expected exactly where the saturated sum gives another result: MAC.W's
32-bit sum leaving the signed range (the shading, 0x060132A8), MAC.L's 48-bit sum leaving its range (the point and
the direction). The test computes from the inputs which runs must differ (shade_expect, mac48_expect) and checks that exactly those do;
it fails when a difference has none, or when a run that must differ does not (the original not saturating = the
emulator's S bit not working). The in-place calls (the output over the input) are left out of this mode.
"""
import os, sys, random, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
import funcdiff as F
from paths import WORK

BASE = 0x06004000
G = 0x06013630                                   # the variable block
MAT, V, OUT, LIGHT = 0x060E2000, 0x060E2100, 0x060E2200, 0x060E2300
OBJ, NORMALS, POLYS, ATTRS = 0x060E3000, 0x060E3100, 0x060E3500, 0x060E3A00
VERTS, SHADE, RAMP, PLANES, CMDQ = 0x060E4000, 0x060E4800, 0x060E5000, 0x060E6000, 0x060E7000
M32 = 0xFFFFFFFF


def put32(b, a, v): b[a:a + 4] = struct.pack('>I', v & M32)
def put16(b, a, v): b[a:a + 2] = struct.pack('>H', v & 0xFFFF)
def s16(v): v &= 0xFFFF; return v - 0x10000 if v & 0x8000 else v
def s32(v): v &= M32; return v - 0x100000000 if v & 0x80000000 else v


def edge32(rnd):
    return rnd.choice((0, 1, -1, 0x10000, -0x10000, 0x7FFFFFFF, -0x80000000, 0x00020000, 0xFFFF, rnd.randrange(-0x20000, 0x20000),
                       rnd.randrange(-0x80000000, 0x80000000), rnd.randrange(-0x80000000, 0x80000000)))


def edge16(rnd, big):
    if not big: return rnd.randrange(-0x400, 0x401)
    return rnd.choice((0, 1, -1, 0x7FFF, -0x8000, -0x8000, 0x7FFF, 0x4000, -0x4000, rnd.randrange(-0x8000, 0x8000), rnd.randrange(-0x8000, 0x8000)))


def scene(rnd, big, gbr):
    """{address: bytes} for one trial; the numbers the S-bit check needs come back as the second value"""
    npts, npoly = rnd.randrange(1, 17), rnd.randrange(1, 13)
    base = rnd.choice((0, 100, 0x1000, rnd.randrange(0x10000)))
    v = bytearray(0x17C)
    put32(v, 0, rnd.choice((0, 1, 1, 3)))                       # the dirty flag (bit 0: the flush copies the table)
    put32(v, 4, base)
    put32(v, 8, VERTS)
    put32(v, 12, base + npoly)
    put32(v, 16, rnd.choice((RAMP, RAMP, G + 60, RAMP + 0x20)))
    put32(v, 20, SHADE)
    put32(v, 24, rnd.choice((0, 0, rnd.randrange(0, 8))))
    put32(v, 28, rnd.choice((0xFFFFFFFF, 0xFFFFFFFF, rnd.randrange(0, 12))))
    for i in range(3): put32(v, 32 + 4 * i, rnd.choice((0, 0, 3, 31, rnd.randrange(0, 32), rnd.randrange(0, 40))))
    light = [edge16(rnd, big) for _ in range(3)]
    thr = not big and rnd.randrange(3) == 0           # the shading's thresholds: sums at +-0x200000 and at each step of 0x10000, +-2
    if thr: light = [1024, 1, 0]
    for i in range(3): put16(v, 44 + 2 * i, light[i])
    for i in range(32): put16(v, 60 + 2 * i, rnd.choice((i * 0x421, rnd.randrange(0x10000))))
    for i in range(128): put16(v, 124 + 2 * i, rnd.randrange(0x10000))
    out = {G: bytes(v)}
    out[LIGHT] = b''.join(struct.pack('>h', x) for x in light)
    out[RAMP] = bytes(rnd.randrange(256) for _ in range(64))
    mat = bytearray(48)
    for i in range(12): put32(mat, 4 * i, edge32(rnd) if big else rnd.randrange(-0x20000, 0x20001))
    out[MAT] = bytes(mat)
    vec = bytearray(12)
    for i in range(3): put32(vec, 4 * i, edge32(rnd) if big else rnd.randrange(-0x20000, 0x20001))
    out[V] = bytes(vec)
    obj = bytearray(0x20)
    put32(obj, 0, 0); put32(obj, 4, npts); put32(obj, 8, POLYS); put32(obj, 12, npoly); put32(obj, 16, ATTRS)
    put32(obj, 20, rnd.choice((NORMALS, NORMALS, NORMALS, 0)))
    out[OBJ] = bytes(obj)
    nr = bytearray(6 * npts + 8)
    ns = []
    for i in range(3 * npts):
        x = edge16(rnd, big)
        if thr:                                       # normal (a, b, junk): 1024 a + b = the target
            if i % 3 == 0:
                t = rnd.choice((0x200000, -0x200000, rnd.randrange(-34, 35) * 0x10000)) + rnd.randrange(-2, 3)
                x = t >> 10
            elif i % 3 == 1:
                x = t - ((t >> 10) << 10)
        ns.append(x); put16(nr, 2 * i, x)
    out[NORMALS] = bytes(nr)
    po = bytearray(20 * npoly)
    for k in range(npoly):
        for j in range(4):
            put16(po, 20 * k + 12 + 2 * j, rnd.choice((rnd.randrange(npts), rnd.randrange(npts), rnd.randrange(0, 0x100), rnd.randrange(0x8000, 0x8100))))
    out[POLYS] = bytes(po)
    at = bytearray(12 * npoly)
    for k in range(npoly):
        at[12 * k + 1] = rnd.choice((0x80, 0x80, 0xC0, 0x00, 0x7F, 0x8F))
        put16(at, 12 * k + 8, base + rnd.choice((k, k, rnd.randrange(0, npoly + 2))))
    out[ATTRS] = bytes(at)
    out[SHADE - 0x200] = bytes(rnd.randrange(256) for _ in range(0x300))
    out[VERTS] = bytes(rnd.randrange(256) for _ in range(0x400))
    # the work area: the current matrix, the colour planes' pointer, and what the command queue (the draw) reads
    w = {gbr + 28: MAT, gbr + 100: PLANES, gbr + 72: CMDQ, gbr + 116: 0, gbr + 136: 0xFFFFFFFF}
    for a, x in w.items(): out[a] = struct.pack('>I', x)
    return out, (light, ns, npts, [(struct.unpack('>i', out[MAT][4 * i:4 * i + 4])[0]) for i in range(12)],
                 [(struct.unpack('>i', out[V][4 * i:4 * i + 4])[0]) for i in range(3)],
                 struct.unpack('>I', out[OBJ][20:24])[0] != 0)


def pokes(parts):
    return [(a + i, x) for a, d in parts.items() for i, x in enumerate(d)]


def shade_expect(info):
    """would MAC.W with S = 1 (a 32-bit sum saturating at each add) give another table entry than the wrapped sum the C
    makes? The entry is chosen by the sum's clamp and its bits 16-20 (0x060132A8), so a saturation that stays inside the
    same clamp makes no difference"""
    light, ns, npts, _, _, has_normals = info
    if not has_normals: return False                   # (the normals' pointer 0: the BIOS ROM, the same sums in both)
    def entry(d):
        d = s32(d)
        return 31 if d >= 0x200000 else 0 if d <= -0x200000 else ((d & M32) >> 17) + 16 & 31
    for k in range(npts):
        wrap, sat = 0, 0
        for j in range(3):
            p = ns[3 * k + j] * light[j]
            wrap += p
            sat = max(-0x80000000, min(0x7FFFFFFF, sat + p))
        if entry(wrap) != entry(sat): return True
    return False


def mac48_expect(info, kind):
    """the same for MAC.L with S = 1 (a 48-bit saturating sum): would any row's stored value differ from the 64-bit
    sum's? (kind 'point': the long, 'dir': the halfword)"""
    _, _, _, m, v, _ = info
    for r in range(3):
        wrap, sat = 0, 0
        for j in range(3):
            p = v[j] * m[4 * r + j]
            wrap += p
            sat = max(-(1 << 47), min((1 << 47) - 1, sat + p))
        f = (lambda x: (x >> 16) & M32) if kind == 'point' else (lambda x: (-((((x >> 16) & M32) >> 8) * 2)) & 0xFFFF)
        if f(wrap) != f(sat): return True
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--runs', type=int, default=300)
    ap.add_argument('--state', default=os.path.join(WORK, 'runs', 'capture', 'x014a_s3_4', 'f56.state'))
    ap.add_argument('--hyb', default=os.path.join(WORK, 'decomp_build', 'S3', 'modules_packed', '1ST.BIN'),
                    help='the packed 1ST: python -I tools/decomp/build_modules.py --pack --pack-keep 1ST')
    ap.add_argument('--only'); ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--sbit', action='store_true')
    ap.add_argument('--verbose', action='store_true')
    a = ap.parse_args()
    orig = open(os.path.join(WORK, 'S3', '1ST.BIN'), 'rb').read()
    hyb = open(a.hyb, 'rb').read()
    ovl = F.overflow(a.hyb)
    R = F.Runner(os.path.normpath(a.state), BASE, len(orig), extra=ovl)
    R.steps = 500000
    F.QUICK[0] = True
    gbr = R.regs[4]
    if a.sbit: R.regs = R.regs[:3] + (R.regs[3] | 2,) + R.regs[4:]
    rnd = random.Random(a.seed)
    only = {int(x, 16) for x in a.only.split(',')} if a.only else None
    c32 = lambda: rnd.choice((rnd.randrange(0x8000), rnd.randrange(M32 + 1), 0, 0x7FFF, 0xFFFFFFFF, 0x7FFF * 3, rnd.randrange(0x8000), rnd.randrange(0x8000)))
    # (function, argument maker, S-bit overflow predicate or None)
    funcs = [
        (0x06013224, lambda: (V, OUT if a.sbit else rnd.choice((OUT, OUT, V)), 0, 0), lambda i: mac48_expect(i, 'point')),
        (0x0601324C, lambda: (V, OUT if a.sbit else rnd.choice((OUT, V)), 0, 0), lambda i: mac48_expect(i, 'dir')),
        (0x06013274, lambda: (VERTS, rnd.randrange(0, 40), rnd.choice((0, 100, rnd.randrange(0x10000))), SHADE), None),
        (0x060132A8, lambda: (OBJ, LIGHT, 0, 0), shade_expect),
        (0x06013374, lambda: (OBJ, V, 0, 0), None),
        (0x060133CC, lambda: (0, 0, 0, 0), None),
        (0x06013424, lambda: (rnd.choice((RAMP, G + 60, rnd.randrange(0x060E0000, 0x060E8000))), 0, 0, 0), None),
        (0x0601342A, lambda: (c32(), 0, 0, 0), None),
        (0x060134A2, lambda: (c32(), 0, 0, 0), None),
        (0x060134C6, lambda: (c32(), 0, 0, 0), None),
        (0x060135A2, lambda: (c32(), 0, 0, 0), None),
        # the row builder's second entry (24 Nov 2026): a colour into a caller's table (the battle libraries' own)
        (0x060135AC, lambda: (c32(), rnd.choice((CMDQ, VERTS, G + 124)), 0, 0), None),
    ]
    bad = 0
    for fn, mk, ovf in funcs:
        if only and fn not in only: continue
        if a.sbit and ovf is None: continue
        diffs, ends, n, unexplained, missed, expl, agree = [], {}, 0, [], [], 0, 0
        for k in range(a.runs):
            rnd.seed(a.seed * 1000003 + fn * 7919 + k)             # (a run alone repeats with --only)
            parts, info = scene(rnd, k % 3 == 0, gbr)
            R.pokes = pokes(parts)
            args = mk()
            ro, rh = F.pair(R, orig, hyb, fn, args, True)
            ends[ro[0][0]] = ends.get(ro[0][0], 0) + 1
            n += 1
            d = not F.same(ro, rh, True)
            if a.sbit:
                o = ovf(info)
                if d and o: expl += 1
                elif d: unexplained.append(f'run {k}: {F.detail(ro, rh, True)}')
                elif o: missed.append(k)
                elif ro[0][0] == 'ret': agree += 1
            elif d:
                diffs.append(f'run {k} args {tuple(hex(x) for x in args)}: {F.detail(ro, rh, True)}')
        R.pokes = []
        if a.sbit:
            ok = not unexplained and not missed
            bad += not ok
            print(f'{fn:08X}: S=1: {expl} of {n} runs differ, each where the saturated sum gives another result; the other {agree} agree; '
                  f'unexplained differences {len(unexplained)}, saturation expected but no difference {len(missed)}' + ('' if ok else '  <-- CHECK'), flush=True)
            for u in unexplained[:5]: print('   ', u)
            if a.verbose and missed: print('    expected but equal: runs', missed)
            continue
        bad += bool(diffs)
        print(f'{fn:08X}: ' + (f'same in all {n} runs (original: ' + ', '.join(f'{v} {k}' for k, v in sorted(ends.items())) + ')'
                                if not diffs else f'DIFFERS in {len(diffs)} of {n}'), flush=True)
        for d in diffs[:5]: print('   ', d)
    print(f'{bad} routines differ' if not a.sbit else f'{bad} routines unexplained')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
