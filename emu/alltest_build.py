"""The S3 images of the all-switches battle sweep (emu/alldrive.py), built the way the builder builds an S3 image
(recipes.build_with_switches, build_effects, tools/builder/run_decomp_image.py), from the repository as it is.

    python -I emu/alltest_build.py all|base|definitive OUT_DIR

all: every switch of the Definitive preset (COLOUR_BLIND_PALETTE=3) and FIX_BLAZE_THAW, SNOW_FREEZE, TURN_ORDER_STRIP,
FIRST_PERSON, ENEMY_MOVE_SPEED=4 (the switches the preset leaves off): OUT_DIR/alltest_on.cue, the list in
switches_all.txt. base: no switch: OUT_DIR/alltest_off.cue. definitive: the Definitive preset's switches only (the
builder's Definitive S3 build, which its recipe refuses to start while the template lists items it can't build yet:
tools/nightly.py uses this one for the S3 image check): OUT_DIR/alltest_definitive.cue. The work folders are build_<mode>
in OUT_DIR; nothing outside it is written but the tools' own caches. Exit status 0 when the image was written.
(16 Nov 2026 as Work/tmp/alltest/build_all.py; in emu/ 17 Nov 2026.)"""
import os, sys, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..'))
sys.path.insert(0, os.path.join(REPO, 'tools', 'builder'))
sys.path.insert(0, HERE)
import app_paths, recipes
from paths import DISC

CUE = os.path.splitext(DISC)[0] + '.cue'
DEF = [l.strip() for l in open(os.path.join(app_paths.REPO, 'decomp/presets/definitive.txt')) if l.strip() and not l.startswith('#')]
EXTRA = ['FIX_BLAZE_THAW', 'SNOW_FREEZE', 'TURN_ORDER_STRIP', 'FIRST_PERSON', 'ENEMY_MOVE_SPEED=4']
ALL = [s for s in DEF if not s.startswith('COLOUR_BLIND_PALETTE')] + ['COLOUR_BLIND_PALETTE=3'] + EXTRA


class Job:
    """what the recipes' functions need of a builder job: say() and run()"""
    def say(self, t, kind='step'): print('[say]', t, flush=True)

    def run(self, cmd, cwd=None, env=None, on_line=None):
        e = dict(os.environ, PYTHONUNBUFFERED='1', PYTHONIOENCODING='utf-8')
        if env: e.update(env)
        p = subprocess.Popen(cmd, cwd=cwd, env=e, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL,
                             text=True, encoding='utf-8', errors='replace', bufsize=1)
        for ln in p.stdout:
            ln = ln.rstrip('\r\n'); print(ln, flush=True)
            if on_line: on_line(ln)
        return p.wait()


def main():
    if len(sys.argv) != 3 or sys.argv[1] not in ('all', 'base', 'definitive'): sys.exit(__doc__)
    mode, out = sys.argv[1], os.path.abspath(sys.argv[2])
    os.makedirs(out, exist_ok=True)
    sw = {'all': ALL, 'base': [], 'definitive': DEF}[mode]
    name = {'all': 'on', 'base': 'off', 'definitive': 'definitive'}[mode]
    work, prefix = os.path.join(out, 'build_' + mode), os.path.join(out, 'alltest_' + name)
    open(os.path.join(out, f'switches_{mode}.txt'), 'w').write('\n'.join(sw) + '\n')
    os.makedirs(work, exist_ok=True)
    job = Job()
    extra = []
    if sw:
        merged, (scene_dirs, names) = recipes.build_with_switches(job, sw, work, ('S3',))
        if merged: extra += ['--modules', merged]
        if scene_dirs.get('S3'): extra += ['--scenes', scene_dirs['S3']]
        eff = recipes.build_effects(job, sw, work)
        if eff: extra += ['--file', 'EFFECT.BIN=' + eff]
        snd = sorted(o for o in sw if o.startswith('FIX_SND_') and '=' not in o)
        if snd: extra += ['--sound-switches', ','.join(snd)]
    cmd = [sys.executable, '-I', os.path.join(app_paths.REPO, 'tools/builder/run_decomp_image.py'), '--s3-cue', CUE, '--out', prefix] + extra
    print(cmd, flush=True)
    rc = job.run(cmd, cwd=app_paths.REPO)
    ok = rc == 0 and os.path.isfile(prefix + '.cue')
    print('RC', rc, ok)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
