"""Scene states in the story's own context, from a set of S3 saves (emu/scene_states.py --save): for every scene a
save was made in, a state entered with the first and the last such save applied (sc<N>_s<play minutes>_load/end), and,
with --complete FILE:RECORD, every scene row entered with that save (sc<N>_complete_*).

    python -I emu/story_states.py SAVES_DIR [--complete FILE:RECORD] [--frames 2400] [--out Work/runs/scenes]

SAVES_DIR: backup RAM images (SSF .bin, mednafen .bkr/.bcr) holding SFORCE33 saves; each save's scene is its game
state's +16 word, its time the play time (+4, frames). A save carries the event flags, the force and its records,
so a scene runs the branches it runs at that point of the story (2 Nov 2026: the user's chapter saves).
"""
import os, sys, struct, argparse, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import scene_states


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('saves'); ap.add_argument('--complete'); ap.add_argument('--frames', default='2400')
    ap.add_argument('--out', default=os.path.join(scene_states.WORK, 'runs', 'scenes'))
    a = ap.parse_args()
    rows = scene_states.scene_files()
    by_scene = collections.defaultdict(dict)        # scene -> {play time: (file, record)}
    for fn in sorted(os.listdir(a.saves)):
        if fn.endswith('.txt'): continue
        p = os.path.join(a.saves, fn)
        try:
            recs = scene_states.save_records(p)
        except (SystemExit, Exception):          # not an image, or one the parser can't read
            continue
        for name, buf in recs:
            if len(buf) < 0x20: continue
            scene, t = struct.unpack_from('>H', buf, 12 + 16)[0], struct.unpack_from('>I', buf, 12 + 4)[0]
            if scene in rows: by_scene[scene].setdefault(t, (p, name))
    jobs = []
    for scene, saves in sorted(by_scene.items()):
        ts = sorted(saves)
        for t in sorted({ts[0], ts[-1]}):
            jobs.append((scene, f'{saves[t][0]}:{saves[t][1]}', f's{t // 3600:04d}'))
    if a.complete:
        jobs += [(n, a.complete, 'complete') for n in sorted(rows)]
    print(f'{len(by_scene)} scenes with saves; {len(jobs)} states to make', flush=True)
    for scene, save, tag in jobs:
        r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'scene_states.py'), str(scene), '--frames',
                            a.frames, '--out', a.out, '--save', save, '--tag', tag], capture_output=True, text=True)
        print((r.stdout + r.stderr).strip().splitlines()[-1] if (r.stdout + r.stderr).strip() else f'{scene} {tag}: ?',
              flush=True)


if __name__ == '__main__':
    main()
