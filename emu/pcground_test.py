"""funcdiff's runner (emu/funcdiff.py) on the small hand-written 1ST pieces put into C for the PC groundwork (26 Nov
2026, branch pc-ground-1; Work/sf3pc/requests_for_saturn_session.md item 5): the original 1ST against a built one, on
SYNTHETIC inputs built here (a seeded grid with edge values: arguments, and the work-area words each piece reads) in a
state with 1ST resident. The game's own calls are run by emu/funcdiff.py itself (--captures: sgl_sc0/sc4/sc47,
st_battle, st_town, lib1st_sc0); this file is the grid.

    python -I emu/pcground_test.py [--hyb HYBRID_1ST.BIN] [--runs 400] [--state STATE] [--only ADDR,...] [--rt]

Each piece: arguments and the bytes it reads filled from a seeded generator, both versions called in sh2emu, the
results, every byte written and every call out compared (funcdiff's pair()); one line a piece, exit 1 when any differ.
--rt: the compiler's runtime (decomp/s3/1st_rt.c) as its PLATFORM_PC C: the same C the PC compiles, here compiled for
the SH-2 with -DPLATFORM_PC_TEST (all of 1st_rt.c's functions) and linked at 0x060E8000 (free RAM in the states), each
call made with the original at its address and with the C there, from the same memory (no hybrid: --hyb is not used);
the three ___ashiftrt_r4_N entries return in r4, so their runs compare the original's r4 with the C's r0.
"""
import os, sys, random, struct, argparse, subprocess, tempfile, re
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
import funcdiff as F
from paths import WORK

RT_AT = 0x060E8000                                             # where --rt links 1st_rt.c's C
R4_ENTRIES = (0x06020DF6, 0x06020DFC, 0x06020E00)               # result in r4
TRAMP = {}                                                     # their trampolines (rt_blob)


def rt_blob():
    """1st_rt.c compiled for the SH-2 as hybrid.py compiles (its flags, -DPLATFORM_PC_TEST) and linked at RT_AT, the
    fixed shifts GCC calls resolved to 1ST's chain as hybrid.py does: (bytes, {original address: C address})"""
    import hybrid
    root = os.path.normpath(os.path.join(HERE, '..'))
    src = os.path.join(root, 'decomp', 's3', '1st_rt.c')
    tmp = tempfile.mkdtemp(prefix='pcg_rt_', dir=os.environ.get('TMP'))
    obj, elf, out = (os.path.join(tmp, n) for n in ('rt.o', 'rt.elf', 'rt.bin'))
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DPLATFORM_PC_TEST', '-I', os.path.join(root, 'decomp', 'include'),
                '-I', os.path.dirname(src), '-c', src, '-o', obj])
    lds = os.path.join(tmp, 'rt.ld')
    open(lds, 'w').write('\n'.join(f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items())
                         + f'\nSECTIONS {{ . = 0x{RT_AT:08X}; .text : {{ *(.orig.*) *(.text) *(.rodata*) }} }}\n')
    hybrid.run([hybrid.tool('ld'), '-T', lds, '-o', elf, obj])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', elf, out])
    syms = hybrid.run([hybrid.tool('objdump'), '-t', elf])
    names = dict(re.findall(r'^([0-9a-f]{8})\s.*\s(_rt_\w+)$', syms, re.M))
    names = {v: int(k, 16) for k, v in names.items()}
    fmap = {}
    for m in re.finditer(r'ORIG\((0x[0-9A-Fa-f]+)\)\s+[\w\s\*]*?\b(rt_\w+)\s*\(', open(src, encoding='utf-8').read()):
        if '_' + m.group(2) in names: fmap[int(m.group(1), 16)] = names['_' + m.group(2)]
    blob = bytearray(open(out, 'rb').read())
    # a call of each fixed shift through a trampoline that hands its r4 back in r0: mov.l @(12,pc),r0; sts.l pr,@-r15;
    # jsr @r0; nop; lds.l @r15+,pr; rts; mov r4,r0; nop; .long the entry
    for e in R4_ENTRIES:
        while len(blob) % 4: blob += bytes((0x00, 0x09))
        TRAMP[e] = RT_AT + len(blob)
        blob += struct.pack('>8HI', 0xD003, 0x4F22, 0x400B, 0x0009, 0x4F26, 0x000B, 0x6043, 0x0009, e)
    return bytes(blob), fmap

BASE = 0x06004000
M32 = 0xFFFFFFFF
BUF_A, BUF_B, BUF_C = 0x060E2000, 0x060E3000, 0x060E4000      # scratch areas the states don't use (as gouraud1st_test)
VDP2 = 0x25E7F000                                             # VDP2 VRAM: funcdiff records writes there in order


def edge32(rnd):
    return rnd.choice((0, 1, 2, 3, 0xFFFFFFFF, 0xFFFFFFFE, 0x7FFFFFFF, 0x80000000, 0x80000001, 0x10000, 0xFFFF, 0x8000,
                       0x7FFF, 0xFFFF0000, rnd.randrange(0x10000), rnd.randrange(1 << 20), rnd.randrange(1 << 32),
                       rnd.randrange(1 << 32), rnd.randrange(1 << 32)))


def gbr_pokes(gbr, rnd, offsets):
    """random bytes at GBR + each offset (n bytes each: {offset: n})"""
    out = {}
    for o, n in offsets.items():
        for k in range(n): out[gbr + o + k] = rnd.choice((0, 0xFF, 0x80, 0x7F, 1, rnd.randrange(256), rnd.randrange(256)))
    return out


def sqrt_args(rnd):
    k = rnd.randrange(8)
    if k == 0:                                      # perfect squares and their neighbours
        r = rnd.randrange(1 << 32); v = r * r + rnd.choice((-1, 0, 1))
        v &= (1 << 64) - 1
        return v >> 32, v & M32
    if k == 1: return 0, edge32(rnd)
    if k == 2: return edge32(rnd), 0
    if k == 3:
        b = rnd.randrange(64); v = (1 << b) + rnd.choice((-1, 0, 1))
        v &= (1 << 64) - 1
        return v >> 32, v & M32
    return edge32(rnd), edge32(rnd)


def bytes_rand(rnd, n, alphabet=None):
    if alphabet: return bytes(rnd.choice(alphabet) for _ in range(n))
    return bytes(rnd.randrange(256) for _ in range(n))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--runs', type=int, default=400)
    ap.add_argument('--state', default=os.path.join(WORK, 'runs', 'capture', 'sgl_sc4', 'f10.state'))
    ap.add_argument('--hyb', help='a packed 1ST (build_modules.py --pack --pack-keep 1ST); not with --rt')
    ap.add_argument('--only'); ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--rt', action='store_true')
    a = ap.parse_args()
    orig = open(os.path.join(WORK, 'S3', '1ST.BIN'), 'rb').read()
    fmap = None
    if a.rt:
        blob, fmap = rt_blob()
        hyb, extra = orig, [(RT_AT, blob)]
    else:
        if not a.hyb: ap.error('--hyb is needed (or --rt)')
        hyb, extra = open(a.hyb, 'rb').read(), F.overflow(a.hyb)
    R = F.Runner(os.path.normpath(a.state), BASE, len(orig), extra=extra)
    R.steps = 400000
    F.QUICK[0] = True
    gbr = R.regs[4]
    rnd = random.Random(a.seed)
    only = {int(x, 16) for x in a.only.split(',')} if a.only else None

    def plain(off):                                  # the setters: no memory read but the work area they write
        return lambda: ((edge32(rnd), edge32(rnd), 0, 0), {})
    def half():
        return lambda: ((edge32(rnd), 0, 0, 0), {})
    def feac():
        p = gbr_pokes(gbr, rnd, {248: 2, 234: 2, 255: 1, 206: 2})
        return (edge32(rnd), 0, 0, 0), p
    def attr24():
        i = rnd.choice((0, 1, 2, 5, 10, 100, -1, -2, rnd.randrange(-50, 300)))
        base = rnd.choice((BUF_A, BUF_A + 1, BUF_B + 0x100))
        p = {}                                      # eight entries around entry i
        for k, b in enumerate(bytes_rand(rnd, 24 * 8)): p[(base + (i - 3) * 24 + k) & M32] = b
        return (i & M32, base, 0, 0), p

    funcs = [
        (0x0600A234, plain(304), False), (0x0600A23E, plain(320), False), (0x0600A268, plain(320), False),
        (0x0600D114, half(), False), (0x0600D11C, half(), False), (0x0600D124, half(), False),
        (0x0600FAB4, lambda: (sqrt_args(rnd) + (0, 0), {}), False),
        (0x0600FEAC, feac, False),
        (0x0601C8BC, attr24, False),
    ]
    if a.rt: funcs = rt_funcs(rnd)
    bad = 0
    for fn, mk, r4res in funcs:
        if only and fn not in only: continue
        diffs, ends, n = [], {}, 0
        for k in range(a.runs):
            rnd.seed(a.seed * 1000003 + fn * 7919 + k)
            args, pokes = mk()
            R.pokes = sorted(pokes.items())
            if fmap is not None:
                if fn not in fmap: sys.exit(f'{fn:08X}: no C for it in 1st_rt.c')
                ro, rh = rt_pair(R, orig, fn, fmap[fn], args, r4res)
            else:
                ro, rh = F.pair(R, orig, hyb, fn, args, False)
            ends[ro[0][0]] = ends.get(ro[0][0], 0) + 1
            n += 1
            if not F.same(ro, rh, False):
                diffs.append(f'run {k} args {tuple(hex(x) for x in args)}: {F.detail(ro, rh, False)}')
        R.pokes = []
        bad += bool(diffs)
        print(f'{fn:08X}: ' + (f'same in all {n} runs (original: ' + ', '.join(f'{v} {k}' for k, v in sorted(ends.items())) + ')'
                                if not diffs else f'DIFFERS in {len(diffs)} of {n}'), flush=True)
        for d in diffs[:5]: print('   ', d)
    print(f'{bad} pieces differ')
    sys.exit(1 if bad else 0)


def rt_pair(R, orig, fn, cfn, args, r4res):
    """the original at fn and the C at cfn, from the same memory (funcdiff's run: writes, calls out, r0); r4res: the
    original's result is in r4 (the ___ashiftrt_r4_N entries), compared with the C's r0"""
    out = []
    for at in ((TRAMP[fn] if r4res else fn), cfn):
        out.append(R.run(orig, at, args))
    return out[0], out[1]


def rt_funcs(rnd):
    """the --rt pieces: (address, argument maker, result in r4)"""
    def shift():
        return (edge32(rnd), rnd.choice(list(range(0, 33)) + [33, 40, 63, 64, 100, 0xFFFFFFFF, 0x80000000, rnd.randrange(1 << 32)]), 0, 0), {}
    def div():
        d = rnd.choice((0, 1, 2, 3, 7, 10, 0xFFFFFFFF, 0xFFFFFFFE, 0x80000000, 0x7FFFFFFF, 0x10000, edge32(rnd), rnd.randrange(1, 1000)))
        return (edge32(rnd), d, 0, 0), {}
    def one():
        return (edge32(rnd), 0, 0, 0), {}
    def mset():
        n = rnd.choice((0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17, 31, 32, 33, 100, rnd.randrange(300), 0xFFFFFFFF, 0x80000000))
        dst = (VDP2 if rnd.randrange(4) == 0 else BUF_A) + rnd.randrange(8)     # VDP2 VRAM: the stores in order, by width
        p = {BUF_A + k: 0xEE for k in range(0, 0x140, 1)}
        return (dst, edge32(rnd), n, 0), p
    def mcpy():
        n = rnd.choice((0, 1, 2, 3, 4, 5, 7, 8, 9, 12, 15, 16, 17, 20, 31, 32, 33, 64, 100, rnd.randrange(300), 0xFFFFFFFF))
        dst, src = (VDP2 if rnd.randrange(4) == 0 else BUF_A) + rnd.randrange(8), BUF_B + rnd.randrange(8)
        p = {BUF_A + k: 0xEE for k in range(0x140)}
        for k, b in enumerate(bytes_rand(rnd, 0x140)): p[BUF_B + k] = b
        return (dst, src, n, 0), p
    def mcmp(kind):
        def f():
            n = rnd.choice((0, 1, 2, 3, 5, 8, 12, 16, 31, rnd.randrange(64), 0xFFFFFFFF, 0x80000000))
            s1, s2 = BUF_A + rnd.randrange(4), BUF_B + rnd.randrange(4)
            alpha = (0, 1, 0x41, 0x42, 0x7F, 0x80, 0xFF) if kind else None
            body = bytes_rand(rnd, 0x60, alpha)
            other = bytearray(body)
            for _ in range(rnd.choice((0, 0, 1, 2))):
                other[rnd.randrange(len(other))] = rnd.choice((0, 0x41, 0x80, 0xFF, rnd.randrange(256)))
            p = {}
            for k, b in enumerate(body): p[s1 + k] = b
            for k, b in enumerate(other): p[s2 + k] = b
            return (s1, s2, n, 0), p
        return f
    def scpy():
        n = rnd.choice((0, 1, 2, 3, 5, 8, 12, 16, 31, rnd.randrange(64), 0xFFFFFFFF))
        dst, src = BUF_A + rnd.randrange(4), BUF_B + rnd.randrange(4)
        body = bytearray(bytes_rand(rnd, 0x60, (0x41, 0x42, 0x80, 0xFF, 1)))
        if rnd.randrange(3): body[rnd.randrange(0x40)] = 0
        p = {BUF_A + k: 0xEE for k in range(0x80)}
        for k, b in enumerate(body): p[src + k] = b
        return (dst, src, n, 0), p
    def scu():
        return (rnd.choice((0xFFFFFFFF, 0, 0xFFFF7FFF, 0xFFFFFFFE, edge32(rnd))), rnd.choice((0, 1, 0x8000, 0x10000, edge32(rnd))), 0, 0), \
               {0x06000348 + k: b for k, b in enumerate(struct.pack('>I', edge32(rnd)))}
    return [
        (0x06020C6C, shift, False), (0x06020D3C, shift, False),
        (0x06020DF6, one, True), (0x06020DFC, one, True), (0x06020E00, one, True),
        (0x06020E14, div, False), (0x06021024, div, False),
        (0x06020EB4, mset, False), (0x06020F08, mcpy, False),
        (0x060210B0, mcmp(0), False), (0x060210CC, mcmp(1), False), (0x060210F0, scpy, False),
    ]


if __name__ == '__main__':
    main()
