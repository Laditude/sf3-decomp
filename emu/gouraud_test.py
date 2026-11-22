"""funcdiff's runner (emu/funcdiff.py) on EFFECT.BIN block 2's Gouraud extension in C (decomp/s3/effect/e02.c: the nine
routines 0x06048D24-0x06049043): the original against the built block, on states the captures of the real effect give
and on SYNTHETIC inputs built here (the game never calls most of these routines: only the lit draw 0x06048E28 is
reached, by variants 3 and 4 of effect type 22, and the viewer's states have no such frame).

    python -I emu/gouraud_test.py [--runs 300] [--state STATE] [--only ADDR,...]

For every routine the variable block (0x0604904C-0x060491C7), an object (SGL's PDATA: points, polygons with their four
vertex indices, attributes with the Gouraud flag and the table record) and the light are filled with random values from
a seeded generator (edge values included: the largest normals and lights, so that the 48-bit MAC saturation would show if
the S bit were set; the game's SR has S = 0, checked on the states), the call made with the original and the C in
sh2emu, and the results, every byte written and every call out compared (funcdiff's pair()). Under PyPy for speed
(emu/paths.py FAST_PY). The summary line is one per routine; the exit code is 1 when any differ.
"""
import os, sys, random, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
import funcdiff as F
from paths import WORK
import effects

VARS = 0x0604904C           # the dirty flag word, then the variables (e02.c E02Gour)
VARS_LEN = 0x17C
RAMP0, TABLE = 0x06049088, 0x060490C8
OBJ, NORMALS, POLYS, ATTRS = 0x060E0000, 0x060E0100, 0x060E0300, 0x060E0700
VERTS, SHADE = 0x060E1000, 0x060E0F00
M32 = 0xFFFFFFFF


def put32(b, a, v): b[a:a + 4] = struct.pack('>I', v & M32)
def put16(b, a, v): b[a:a + 2] = struct.pack('>H', v & 0xFFFF)


def edge32(rnd):
    return rnd.choice((0, 1, -1, 0x10000, -0x10000, 0x7FFFFFFF, -0x80000000, 0x00020000, 0xFFFF, rnd.randrange(-0x20000, 0x20000),
                       rnd.randrange(-0x80000000, 0x80000000), rnd.randrange(-0x80000000, 0x80000000)))


def scene(rnd, big):
    """{address: bytes} for one trial: variables, object, normals, polygons, attributes"""
    npts, npoly = rnd.randrange(1, 17), rnd.randrange(1, 13)
    base = rnd.choice((0, 100, 0x1000, rnd.randrange(0x10000)))
    v = bytearray(VARS_LEN)
    put32(v, 0, rnd.choice((0, 1, 1, 3)))                     # the dirty flag (bit 0 copies the table)
    put32(v, 4, base)
    put32(v, 8, VERTS)
    put32(v, 12, base + npoly)
    put32(v, 16, rnd.choice((RAMP0, RAMP0, TABLE, VERTS + 0x800)))
    put32(v, 20, SHADE)
    hi = rnd.choice((0, 0, rnd.randrange(0, 8)))
    lo = rnd.choice((0xFFFFFFFF, 0xFFFFFFFF, rnd.randrange(0, 12)))
    put32(v, 24, hi); put32(v, 28, lo)
    for i in range(3): put32(v, 32 + 4 * i, rnd.choice((0, 0, 3, 31, rnd.randrange(0, 32))))      # (the setter's 0-31)
    for i in range(3): put32(v, 44 + 4 * i, edge32(rnd) if big else rnd.randrange(-0x10000, 0x10001))
    for i in range(32): put16(v, 60 + 2 * i, rnd.choice((i * 0x421, rnd.randrange(0x10000))))
    for i in range(128): put16(v, 124 + 2 * i, rnd.randrange(0x10000))
    out = {VARS: bytes(v)}
    obj = bytearray(0x20)
    put32(obj, 0, 0); put32(obj, 4, npts); put32(obj, 8, POLYS); put32(obj, 12, npoly); put32(obj, 16, ATTRS)
    put32(obj, 20, rnd.choice((NORMALS, NORMALS, NORMALS, 0)))
    out[OBJ] = bytes(obj)
    nr = bytearray(12 * npts)
    for i in range(3 * npts):
        put32(nr, 4 * i, edge32(rnd) if big else rnd.randrange(-0x10000, 0x10001))
    out[NORMALS] = bytes(nr)
    po = bytearray(20 * npoly)
    for k in range(npoly):
        for j in range(4):
            put16(po, 20 * k + 12 + 2 * j, rnd.choice((rnd.randrange(npts), rnd.randrange(npts), rnd.randrange(-0x100, 0xF0))))
    out[POLYS] = bytes(po)
    at = bytearray(12 * npoly)
    for k in range(npoly):
        at[12 * k + 1] = rnd.choice((0x80, 0x80, 0xC0, 0x00, 0x7F, 0x8F))
        put16(at, 12 * k + 8, base + rnd.choice((k, k, rnd.randrange(0, npoly + 2))))
    out[ATTRS] = bytes(at)
    out[SHADE - 0x200] = bytes(rnd.randrange(32) for _ in range(0x300))      # (an index past the table reads a brightness, not code)
    return out


def pokes(parts):
    return [(a + i, x) for a, d in parts.items() for i, x in enumerate(d)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--runs', type=int, default=300)
    ap.add_argument('--state', default=os.path.join(WORK, 'runs', 'effect', 'cap', 'E02', 't22v0syn_f148.state.gz'))
    ap.add_argument('--only'); ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--verbose', action='store_true', help='the first differing run: every differing byte and the variable block')
    a = ap.parse_args()
    bl = effects.Blocks()
    end = (max(f['end'] for f in bl.funcs['E02'].values()) + 3) & ~3
    orig = bl.data['E02'][:end]
    hyb = open(os.path.join(effects.OUT, 'E02.BIN'), 'rb').read()[:end]
    state = os.path.normpath(a.state)
    R = F.Runner(state, effects.BASE, len(orig))
    R.steps = 500000
    F.QUICK[0] = True
    rnd = random.Random(a.seed)
    only = {int(x, 16) for x in a.only.split(',')} if a.only else None
    # (function, argument maker): the args are r4-r7
    rnd16 = lambda: rnd.randrange(0x10000)
    funcs = [
        (0x06048D24, lambda: (VERTS, rnd.randrange(0, 40), rnd.choice((0, 100, rnd16())), SHADE)),
        (0x06048D68, lambda: (OBJ, 0, 0, 0)),
        (0x06048E28, lambda: (OBJ, VARS + 44, 0, 0)),
        (0x06048E6E, lambda: (0, 0, 0, 0)),
        (0x06048EC6, lambda: (rnd.choice((RAMP0, TABLE, rnd.randrange(0x060E0000, 0x060E8000))), 0, 0, 0)),
        (0x06048ECC, lambda: (rnd.choice((rnd16(), rnd.randrange(M32 + 1), 0, 0x7FFF, 0x421 * 31)), 0, 0, 0)),
        (0x06048F44, lambda: (rnd.choice((rnd16(), rnd.randrange(M32 + 1), 0, 0x7FFF)), 0, 0, 0)),
        (0x06048F68, lambda: (rnd.choice((rnd16(), rnd.randrange(M32 + 1), 0, 0x7FFF, 0x421 * 31)), 0, 0, 0)),
    ]
    bad = 0
    for fn, mk in funcs:
        if only and fn not in only: continue
        diffs, ends, n = [], {}, 0
        for k in range(a.runs):
            rnd.seed(a.seed * 1000003 + fn * 7919 + k)             # (a run alone repeats with --only)
            R.pokes = pokes(scene(rnd, big=k % 3 == 0))
            if fn == 0x06048D24 and k % 4 == 3:
                R.pokes.append((0x0600402C, 0))                        # the check: not 1 -> trapa #9
            args = mk()
            ro, rh = F.pair(R, orig, hyb, fn, args, True)
            ends[ro[0][0]] = ends.get(ro[0][0], 0) + 1
            n += 1
            if not F.same(ro, rh, True):
                diffs.append(f'run {k} args {tuple(hex(x) for x in args)}: {F.detail(ro, rh, True)}')
                if a.verbose and len(diffs) == 1:
                    mo, mh = ro[1][0], rh[1][0]
                    for x in sorted(x for x in set(mo) | set(mh) if mo.get(x) != mh.get(x))[:24]:
                        print(f'      {x:08X}: {mo.get(x)} vs {mh.get(x)}')
                    sc = dict((a_, d_) for a_, d_ in [(p_[0], 0) for p_ in R.pokes[:0]])
                    print('      vars', bytes(v for _, v in R.pokes[:VARS_LEN]).hex())
        R.pokes = []
        bad += bool(diffs)
        print(f'{fn:08X}: ' + (f'same in all {n} runs (original: ' + ', '.join(f'{v} {k}' for k, v in sorted(ends.items())) + ')'
                                if not diffs else f'DIFFERS in {len(diffs)} of {n}'), flush=True)
        for d in diffs[:5]: print('   ', d)
    print(f'{bad} routines differ')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
