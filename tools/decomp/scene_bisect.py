"""Which library function makes a scene's lockstep differ: the file built with only part of its library blocks in C
(the rest original), emu/lockstep.py run in one state, halved until one block is left.

    python -I tools/decomp/scene_bisect.py FILE STATE [--frames 3000] [--own] [--disc S1|S2|PD]

FILE: an X1*.BIN name; STATE: a state of one of its rows (Work/runs/scenes/sc<N>_..._load.state). The scene's own C
is left out (SCENES_OWN=none) unless --own. Builds go to Work/decomp_build/S3/scenes_bisect. Assumes one culprit (if
both halves pass but the whole differs, it says so). 4 Nov 2026: X1BTL308/311/325 differed in battle states with the
random seed frozen, with only library C in them. --disc (9 Nov 2026): another disc's scene files (its build, originals
and the unified image they run in; builds to Work/decomp_build/<D>/scenes_bisect). Packed builds with SCENES_PACK=1.
"""
import os, re, sys, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
DISC = (sys.argv[sys.argv.index('--disc') + 1] if '--disc' in sys.argv else 'S3').upper()
WORKDIR = os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))
OUT = os.path.join(WORKDIR, 'decomp_build', DISC, 'scenes_bisect')
os.environ['SCENES_OUT'] = OUT
import scenes
if DISC != 'S3': scenes.set_disc(DISC)

WATCH = '060FA000-060FC43F,06023B04-06023B05'


def build(file, keep):
    """the file with only the library blocks in keep (block indices) in C"""
    real = scenes.resolve
    def resolve(sc, lib, f):
        present, syms, problems, kept = real(sc, lib, f)
        drop = [i for i in present if i not in keep]
        for i in drop:                                  # left original: calls by name go to its first copy
            syms.setdefault(lib.blocks[i]['name'], min(present[i]))
        return {i: v for i, v in present.items() if i in keep}, syms, problems, kept
    scenes.resolve = resolve
    for x in (file, file + '.ovl', file + '.txt'):      # scenes.build skips a file with nothing in C: no stale hybrid
        if os.path.exists(os.path.join(OUT, x)): os.remove(os.path.join(OUT, x))
    try:
        import io, contextlib
        with contextlib.redirect_stdout(io.StringIO()):
            scenes.build([file], report=True)
    finally:
        scenes.resolve = real
    if not os.path.exists(os.path.join(OUT, file)):    # nothing in C: the original
        import shutil
        shutil.copy(os.path.join(scenes.ORIGINALS, file), os.path.join(OUT, file))


def differs(file, state, frames):
    cue = (os.path.join(ROOT, '..', 'GS-9203_V1.001.cue') if DISC == 'S3'
           else os.path.join(WORKDIR, 'images', 'unified131.cue'))
    r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'emu', 'lockstep.py'), cue,
                        os.path.join(scenes.ORIGINALS, file), os.path.join(OUT, file), '0605E000', state,
                        '--frames', str(frames), '--auto', '--freeze-rng', '--watch', WATCH],
                       capture_output=True, text=True)
    line = next((l for l in r.stdout.splitlines() if ': logic ' in l), r.stdout + r.stderr)
    return 'DIFFERS' in line, line


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file'); ap.add_argument('state'); ap.add_argument('--frames', type=int, default=3000)
    ap.add_argument('--own', action='store_true')
    ap.add_argument('--disc', default='S3')
    a = ap.parse_args()
    file = a.file if a.file.endswith('.BIN') else a.file + '.BIN'
    if not a.own: os.environ['SCENES_OWN'] = 'none'
    sc, lib = scenes.Scenes(), scenes.Library()
    allb = sorted(scenes.resolve(sc, lib, file)[0])
    names = lambda bs: ', '.join(lib.blocks[i]['name'] for i in bs)
    build(file, set(allb)); d, line = differs(file, a.state, a.frames)
    print(f'all {len(allb)} blocks: {"DIFFERS" if d else "same"}', flush=True)
    if not d: return
    build(file, set()); d0, _ = differs(file, a.state, a.frames)
    print(f'no blocks: {"DIFFERS (not the library)" if d0 else "same"}', flush=True)
    if d0: return
    cand = allb
    while len(cand) > 1:
        half = cand[:len(cand) // 2]
        build(file, set(half)); dh, _ = differs(file, a.state, a.frames)
        if dh:
            cand = half
        else:
            rest = cand[len(cand) // 2:]
            build(file, set(rest)); dr, _ = differs(file, a.state, a.frames)
            if not dr:
                print(f'neither half alone differs: two blocks together ({names(cand)})'); return
            cand = rest
        print(f'{len(cand)} left: {names(cand)[:300]}', flush=True)
    b = lib.blocks[cand[0]]
    print(f'culprit: {b["name"]} ({os.path.basename(b["path"])}:{b["line"]}, {b["file"]} {b["addr"]:08X})')


if __name__ == '__main__':
    main()
