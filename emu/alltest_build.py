"""The S3 images of the all-switches battle sweep (emu/alldrive.py), built the way the builder builds an S3 image
(recipes.build_with_switches, build_effects, tools/builder/run_decomp_image.py), from the repository as it is.

    python -I emu/alltest_build.py all|base|definitive OUT_DIR [--own-start]

all: every switch of the Definitive preset (COLOUR_BLIND_PALETTE=3) and FIX_BLAZE_THAW, SNOW_FREEZE, TURN_ORDER_STRIP,
FIRST_PERSON, ENEMY_MOVE_SPEED=5 (Instant; build-time only since 30 Nov 2026) (the switches the preset leaves off): OUT_DIR/alltest_on.cue, the list in
switches_all.txt. base: no switch: OUT_DIR/alltest_off.cue. definitive: the Definitive preset's switches only (the
builder's Definitive S3 build, which its recipe refuses to start while the template lists items it can't build yet:
tools/nightly.py uses this one for the S3 image check): OUT_DIR/alltest_definitive.cue. The work folders are build_<mode>
in OUT_DIR; nothing outside it is written but the tools' own caches. Exit status 0 when the image was written.
--own-start (18 Nov 2026): then emu/own_start.py makes the image's own start state for the sweep, OUT_DIR/start/start.state
(a field of the image's new game after battle 301 taking a scene request: emu/alldrive.py --start it --request); its
result is the line "own start: OK|FAILED ..." (not the exit status).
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
EXTRA = ['FIX_BLAZE_THAW', 'SNOW_FREEZE', 'TURN_ORDER_STRIP', 'FIRST_PERSON', 'ENEMY_MOVE_SPEED=5']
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
    args = [x for x in sys.argv[1:] if x != '--own-start']
    if len(args) != 2 or args[0] not in ('all', 'base', 'definitive'): sys.exit(__doc__)
    mode, out = args[0], os.path.abspath(args[1])
    os.makedirs(out, exist_ok=True)
    sw = {'all': ALL, 'base': [], 'definitive': DEF}[mode]
    sw = sw + [x for x in os.environ.get('ALLTEST_EXTRA', '').split(',') if x and x not in sw]   # (23 Nov 2026: a switch under test)
    name = {'all': 'on', 'base': 'off', 'definitive': 'definitive'}[mode]
    work, prefix = os.path.join(out, 'build_' + mode), os.path.join(out, 'alltest_' + name)
    open(os.path.join(out, f'switches_{mode}.txt'), 'w').write('\n'.join(sw) + '\n')
    os.makedirs(work, exist_ok=True)
    job = Job()
    extra = ['--layout']        # (8 Dec 2026, O118) the files placed where their reads happen, as recipes.s3_base_run since P13 (25 Nov)
    if sw:
        fm = recipes.films_mod()           # (26 Nov 2026) the Films section's switches (ALLTEST_EXTRA=FILM_NONE, FILM_END_S3=2 ...)
        fdiscs = {'S3': CUE}
        end_fl = ' '.join(fm.end_flags(sw, os.path.join(work, 'films'), fdiscs))     # X1ENDING's offsets (the scene file)
        merged, (scene_dirs, names) = recipes.build_with_switches(job, sw, work, ('S3',), cflags=end_fl, scene_cflags=end_fl)
        if merged: extra += ['--modules', merged]
        if scene_dirs.get('S3'): extra += ['--scenes', scene_dirs['S3']]
        if any(o.split('=')[0] in fm.SWITCHES or o == fm.NONE_SWITCH for o in sw):
            f_rep, _, f_lines = fm.placement(sw, os.path.join(work, 'films'), fdiscs)
            for ln in f_lines: print(ln, flush=True)
            for name, path in f_rep.items(): extra += ['--film', f'{name}={path}']    # (any size: decomp_image --film)
        eff = recipes.build_effects(job, sw, work)
        if eff: extra += ['--file', 'EFFECT.BIN=' + eff]
        spec = recipes.item_text_spec(sw)
        if spec: extra += ['--item-text', spec]     # (25 Nov 2026) the text banks and the icon block (Resistance Icons, the Earth icon:
        #  the S1 disc and the owner's Negate tile as the builder finds them), as recipes.s3_base_run adds them
        snd = sorted(o for o in sw if o.startswith('FIX_SND_') and '=' not in o)
        if snd: extra += ['--sound-switches', ','.join(snd)]
    else:                       # (24 Nov 2026) the engine laid out from scratch with no switch, as the builder's S3 path
        extra += ['--modules', recipes.relink_engine(job, [], work)]
    cmd = [sys.executable, '-I', os.path.join(app_paths.REPO, 'tools/builder/run_decomp_image.py'), '--s3-cue', CUE, '--out', prefix] + extra
    print(cmd, flush=True)
    rc = job.run(cmd, cwd=app_paths.REPO)
    ok = rc == 0 and os.path.isfile(prefix + '.cue')
    print('RC', rc, ok)
    if ok and '--own-start' in sys.argv:          # the boot check first (25 Nov 2026): 3,600 frames, about a minute, before the
        sys.path.insert(0, os.path.join(app_paths.REPO, 'tools', 'builder'))     # 40,000-frame own start and the sweeps behind it
        import boot_check
        bc = boot_check.check(prefix + '.cue', frames=3600, cart='4mb')
        print('boot check: ' + ('PASS ' if bc['passed'] else 'FAIL ') + bc['message'], flush=True)
        if not bc['passed']: sys.exit('boot check FAILED: ' + bc['message'])
    if ok and '--own-start' in sys.argv:          # the image's own start state for alldrive --request (emu/own_start.py)
        st = os.path.join(out, 'start')
        r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'own_start.py'), prefix + '.cue', st],
                           capture_output=True, text=True, errors='replace')
        last = ((r.stdout + r.stderr).strip().splitlines() or [''])[-1]
        print('own start: ' + ('OK ' if r.returncode == 0 and os.path.isfile(os.path.join(st, 'start.state')) else 'FAILED ') + last, flush=True)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
