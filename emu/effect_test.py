"""funcdiff (emu/funcdiff.py) on an EFFECT.BIN block's hybrid (tools/decomp/effects.py build): every function in C, the
original against the C, on the calls emu/effect_capture.py recorded while the block's effects played and on the grid.

    python -I emu/effect_test.py BLOCK [BLOCK...] [--only ADDR,...] [--grid-state STATE] [--no-const-grid]
                                 [-- FUNCDIFF OPTIONS]

The block is given to funcdiff cut at the end of its code (the last function's slot): funcdiff writes the whole module
at the base before every run, and a block's variables lie after its code, so the state's own values of them (the
running effect's) stay as they are. The hybrid must equal the original past that point (checked). Captured calls come
from Work/runs/effect/cap/E<nn> (each from its frame's state; a call where RAM held another block's code is skipped by
funcdiff's own check); the grid runs on the first captured state (--grid-state another). funcdiff runs with
`--quick --steps 500000 --const-grid` (as emu/scene_test.py's passes), under FAST_PY. Logs:
Work/decomp_build/S3/effect/test/E<nn>.txt (--out another folder); the summary line is funcdiff's.
"""
import os, sys, json, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
from paths import WORK, FAST_PY
import effects

CAP = os.path.join(WORK, 'runs', 'effect', 'cap')


def code_end(bl, block):
    fs = bl.funcs[block]
    return (max(f['end'] for f in fs.values()) + 3) & ~3


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('blocks', nargs='+'); ap.add_argument('--only')
    ap.add_argument('--grid-state'); ap.add_argument('--no-const-grid', action='store_true')
    ap.add_argument('--captures', help='the capture folder (default Work/runs/effect/cap/E<nn>)')
    ap.add_argument('--out', help='the log folder (default Work/decomp_build/S3/effect/test)')
    ap.add_argument('--build', help='the build folder holding E<nn>.BIN and src/E<nn>.c (default: effects.py OUT)')
    argv = sys.argv[1:]
    extra = []
    if '--' in argv:
        k = argv.index('--'); argv, extra = argv[:k], argv[k + 1:]
    a = ap.parse_args(argv)
    bl = effects.Blocks()
    out = a.out or os.path.join(effects.OUT, 'test')
    os.makedirs(out, exist_ok=True)
    bad = 0
    for b in a.blocks:
        blk = effects.bname(b)
        orig = bl.data[blk]
        built = a.build or effects.OUT
        hp = os.path.join(built, blk + '.BIN')
        if not os.path.exists(hp): sys.exit(f'{blk}: not built (tools/decomp/effects.py build {blk})')
        hyb = open(hp, 'rb').read()
        end = code_end(bl, blk) - effects.BASE
        if hyb[end:] != orig[end:]: sys.exit(f'{blk}: the hybrid differs from the original past its code ({end:#x})')
        po, ph = os.path.join(out, blk + '.orig.bin'), os.path.join(out, blk + '.hyb.bin')
        open(po, 'wb').write(orig[:end]); open(ph, 'wb').write(hyb[:end])
        cap = a.captures or os.path.join(CAP, blk)
        caps = json.load(open(os.path.join(cap, 'captures.json'))) if os.path.exists(os.path.join(cap, 'captures.json')) else []
        grid = a.grid_state or (os.path.join(cap, caps[0]['state']) if caps else None)
        if not grid: sys.exit(f'{blk}: no captures in {cap} and no --grid-state')
        cmd = [FAST_PY, '-I', os.path.join(HERE, 'funcdiff.py'), grid, po, ph, '%08X' % effects.BASE,
               '--c', os.path.join(built, 'src', blk + '.c'), '--quick', '--steps', '500000']
        if caps: cmd += ['--captures', cap]
        if not a.no_const_grid and '--args' not in extra: cmd += ['--const-grid']
        if a.only: cmd += ['--only', a.only]
        cmd += extra
        log = os.path.join(out, blk + '.txt')
        env = dict(os.environ)
        with open(log, 'w', encoding='utf-8', newline='\n') as fh:
            fh.write(' '.join(cmd) + '\n')
            fh.flush()
            r = subprocess.run(cmd, stdout=fh, stderr=subprocess.STDOUT, env=env)
        last = open(log, encoding='utf-8').read().strip().splitlines()[-1]
        print(f'{blk}: {last}  -> {log}', flush=True)
        bad += r.returncode != 0
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
