"""The shared colour hook (OPT_FX_SHARED_HOOK; decomp/s3/effect/fx_hook.h; fx4, 8 Dec 2026) in the SH-2 interpreter: the cartridge
block tools/decomp/cart_build.py makes with the switch on, called at its table entry (CART_FUNCS: fxh_cram, 15 since the R7 merge) the way 1ST's s1st_cram_queue calls it.

    python -I emu/fx_hook_sh2test.py [--out DIR]

For each look row of blocks 1, 27 and 46 (fx_looks.h): 128 pseudo-random colours (bit 15 set, some 0) queued to each CRAM bank
(0x100, 0x180, 0x1A0, 0x200, 0x280) with the state word (the block's header +60) set for that block and look. The colours that
come back must be the row's transform (spell_looks_play.fxl_col, the C written again) at the row's sites' banks and unchanged
elsewhere; state 0 (no effect with a look), a look with no row, a special's code and a block with no row leave the colours alone.
The instructions the call takes are counted (sh2emu counts instructions, not cycles). Exit 0 when every check passes. Writes
DIR/result.txt (default D:/SF3Sync/runs/fx4/sh2test). HYBRID_EXTRA_CFLAGS must carry -DOPT_FX_SHARED_HOOK=1 (this tool sets it)."""
import os, sys, struct, argparse, random
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
os.environ['HYBRID_EXTRA_CFLAGS'] = (os.environ.get('HYBRID_EXTRA_CFLAGS', '') + ' -DOPT_FX_SHARED_HOOK=1').strip()
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp')]
import cart_build
import spell_looks_play as S
from sh2emu import SH2

PAL_AT, STATE = 0x06080000, 0x22424000 + 60
BANKS = {1: (0x200, 0x180), 27: (0x180, 0), 46: (0x200, 0x180)}
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, t):
    checks.append(bool(ok)); say(('PASS ' if ok else 'FAIL ') + t)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/runs/fx4/sh2test')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    path = cart_build.build(os.path.join(a.out, 'block'))
    block = open(path, 'rb').read()
    H = cart_build.H
    fn_i = H['funcs'].index('fxh_cram')
    rows = S.rows()
    rnd = random.Random(7)
    pal = [0 if rnd.random() < 0.05 else 0x8000 | rnd.getrandbits(15) for _ in range(128)]
    say(f'the block: {len(block)} bytes; fxh_cram is table entry {fn_i}')
    sizes = {}
    for ln in open(os.path.join(a.out, 'block', 'cart.map')):
        p = ln.split()
        if len(p) == 4 and p[3] == '_fxh_cram':
            sizes['fxh_cram'] = int(p[1], 16)
    say(f'fxh_cram: {sizes.get("fxh_cram")} bytes of code')

    def call(state, i, n=128, p=pal):
        cpu = SH2()
        cpu.map(0x06000000, 0x100000)
        cpu.map(0x02400000, 0x400000)
        cpu.write_bytes(H['CART_CODE_ADDR'], block)
        cpu.write_bytes(PAL_AT, b''.join(struct.pack('>H', c) for c in p[:n]))
        cpu.wl(STATE, state)
        cpu.r[15] = 0x06001000
        fn = cpu.rl(H['CART_CODE_RUN'] + H['CART_CODE_HDR'] + 4 * fn_i)
        s0 = cpu.steps
        r = cpu.call(fn, PAL_AT, i, n)
        out = list(struct.unpack('>%dH' % n, cpu.read_bytes(PAL_AT, 2 * n)))
        return r, out, cpu.steps - s0

    costs = []
    for (blk, look), row in sorted(rows.items()):
        if blk not in BANKS:
            continue
        st, md, fl, br, stops = row
        banks = [BANKS[blk][0] if st & 1 else 0, BANKS[blk][1] if st & 2 else 0]
        want = [S.fxl_col(row, c, k) for k, c in enumerate(pal)]
        for bank in (0x100, 0x180, 0x1A0, 0x200, 0x280):
            r, out, n = call(0x80000000 | blk << 8 | look, bank)
            hit = bank in banks and bank
            if hit:
                costs.append((n, md))
            ok = out == (want if hit else pal) and r == PAL_AT
            if not ok or bank in (0x180, 0x200):
                check(ok, f'block {blk} look {look} (mode {md}) bank {bank:#x}: {"recoloured" if hit else "untouched"}, {n} instructions')
    for what, state, i in (('no effect (state 0)', 0, 0x200), ('block 99 (no row)', 0x80000000 | 99 << 8 | 1, 0x200),
                           ('look 7 of block 1 (no row)', 0x80000000 | 1 << 8 | 7, 0x200), ('block 1 look 0 packed (never set)', 0x80000000 | 1 << 8, 0x200)):
        r, out, n = call(state, i)
        check(out == pal and r == PAL_AT, f'{what}: untouched, {n} instructions')
    if costs:
        by = {}
        for n, md in costs:
            by.setdefault(md, []).append(n)
        say('instructions for 128 colours (sh2emu: instructions, not cycles): ' + '; '.join(
            f'mode {m} (1 GRAD, 2 SWAP): {min(v)}-{max(v)} ({min(v) / 128:.0f} a colour)' for m, v in sorted(by.items())))
    ok = all(checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
