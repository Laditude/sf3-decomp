"""Save states inside each S3 scene, for testing scene files (tools/decomp/scenes.py, emu/scene_test.py).

    python -I emu/scene_states.py [SCENE[,SCENE...]] [--frames 2400] [--out Work/runs/scenes]

From the battle debug menu state (Work/runs/x018/dbg_0.state, the menu on Scn; debug mode) each scene row is reached
through X018's scene select (decomp/s3/x018.c x018_scenes): the game state's scene word (+16) is set to the row
first, Saturn A opens the select and Saturn A again picks it (entry 0, mode 999 in the field state), and Saturn B
held closes the debug menu so that the battle loop takes the request (2 Nov 2026: without it nothing loads). Saved:
OUT/sc<N>_load.state at the first frame end with the row's scene file (90% of its bytes, header exact) at
0x0605E000, OUT/sc<N>_end.state FRAMES later (confirm tapped every 40 frames from the load on, so start events
run), and OUT/sc<N>_end.png. Default: every row of S3's scene table (169). About 25 s a scene.
"""
import os, sys, time, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
from libretro_host import Host, PAD
from sf3trace import blob_of
from paths import WORK
import x5ranges, x5lib

START = os.path.join(WORK, 'runs', 'x018', 'dbg_0.state')
CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'     # the trace core (sf3trace.py)


def scene_files():
    """{row: X1 file name} of S3's scene table"""
    return {k: x1 for k, loc, x1, x5 in x5ranges.scene_table('S3')}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('scenes', nargs='?')
    ap.add_argument('--frames', type=int, default=2400)
    ap.add_argument('--out', default=os.path.join(WORK, 'runs', 'scenes'))
    a = ap.parse_args()
    rows = scene_files()
    todo = [int(x, 0) for x in a.scenes.split(',')] if a.scenes else sorted(rows)
    os.makedirs(a.out, exist_ok=True)
    originals = os.path.join(WORK, 'S3', 'scenes')
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue')
    start = blob_of(START)
    for n in todo:
        t0 = time.time()
        fdata = open(os.path.join(originals, rows[n]), 'rb').read()
        h.load_state(start)
        gs = h.r32(0x0602A054)
        h.write(gs + 16, n.to_bytes(2, 'big')); h.write(gs + 18, b'\0\0')
        loaded = None
        for f in range(a.frames + 4000):
            tap = f in range(30, 36) or f in range(126, 132)
            hold = f >= 200 and loaded is None
            if loaded is not None: tap = (f - loaded) % 40 in (0, 1, 2)
            h.buttons = {PAD['B']} if tap else ({PAD['A']} if hold else set())
            h.run(1)
            if loaded is None and f > 100 and h.read(0x0605E000, 0x6C) == fdata[:0x6C] and (
                    sum(x == y for x, y in zip(h.read(0x0605E000, len(fdata)), fdata)) > 0.9 * len(fdata)):
                loaded = f
                h.save_state(os.path.join(a.out, f'sc{n}_load.state'))
            if loaded is not None and f - loaded >= a.frames: break
        h.save_state(os.path.join(a.out, f'sc{n}_end.state')); h.screenshot(os.path.join(a.out, f'sc{n}_end.png'))
        print(f'scene {n} {rows[n]}: loaded at frame {loaded}, end frame {f}, {time.time() - t0:.0f} s', flush=True)


if __name__ == '__main__':
    main()
