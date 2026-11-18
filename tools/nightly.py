"""The overnight regression run (17 Nov 2026): long tests on the user's own CPU through scripts, one summary to read.

    python -I tools/nightly.py queue [--date YYYY-MM-DD] [--quick] [--only STEP,..] [--skip STEP,..]
    python -I tools/jobq.py run                       (the job queue starts the jobs as the CPU allows; --budget, --target)
    python -I tools/nightly.py summary [--date D]     -> Work/nightly/<date>/SUMMARY.md (also printed)

`queue` adds one job a step to tools/jobq.py (Work/jobq; each job's log Work/jobq/nt-<step>.log) and writes
Work/nightly/<date>/plan.json. Each job is `python -I tools/nightly.py step --date D STEP`: it runs the step's checks and
writes Work/nightly/<date>/<step>/result.json, the checks' logs beside it (<check>.log). Everything a job builds or writes
is inside Work/nightly/<date>/ (TMP too: tmp/<step>), never in a folder other work uses (Work/banks, Work/decomp_build ...);
only the tools' own content-keyed caches are shared. `summary` reads the results (and the queue, for a job that was
dropped or never ended) and writes SUMMARY.md: the verdict line, a table of every check with PASS / FAIL / SKIP / NOT RUN
and a one-line reason, then the failures' last log lines. `queue --quick` is the short run (fast, planted, wide, prison,
fixbatch: about 30 minutes); `accept` makes the last run's switch-off module hashes the baseline of `ident`.

Steps (slots: what the job gives the queue's CPU budget):
  fast      1  build_tools_test, builder test_codespace, catalog --check, wording check, codespace --check,
               check_templates --structure (Work/templates' columns against their target files, the example rows)
  ext       1  build_modules.py --pack --pack-keep X002 X003 X013 X017 X031 X033 off and with EXTENDED_SPECIALS; ext_specials_probe,
               _class, _names, _recompute, _tables tests (docs/EXTENDED_SPECIALS.md section 6)
  wide      1  X012 / X019 / X003 / the look modules built off and with WIDE_MONSTER_IDS (and FIX_KRAKEN_SLOW,
               EXTENDED_SPECIALS, SCENARIO_BANKS as each test's docstring names); wide_ids_writer, bank, look, name tests
  prison    1  S2's X1BTL221 built off and with FIX_PRISON_GLITCH (scenes.py); prison_stash_test the original's way and --fix
  fixbatch  1  the 14 modules of emu/fixbatch_test.py built off and with the Definitive preset (+ the batch B switches);
               its cases poison snapshot guests queue hud
  ident     1  the 35 modules packed (--pack --pack-keep) with no switch on: each file's hash against the baseline
               (Work/nightly/baseline/ident.json, `nightly.py accept`); the first run writes it. Not the originals'
               bytes (the C is a rewrite, not a match): a change of the switch-off build shows as a differing module
  img_s1    3  tools/builder/build.py definitive-s1 --force into Work/nightly/<date>/img_s1, then boot_check --cart none
  img_s2    3  the same for definitive-s2
  img_s3    3  emu/alltest_build.py definitive (the Definitive preset's switches the builder's S3 recipe would apply; the
               recipe itself refuses while the template lists items it can't build yet), then boot_check
  play_s1   1  emu/standalone_battle.py: S1's image from power-on to its field, battle 1's row requested there (synthetic:
               S1's new game starts in a field), AI-led to the end                                    (after img_s1)
  play_s2   1  the same for S2 (battle 201)                                                                (after img_s2)
  story_s3  1  emu/story_run.py on the S3 image, 60,000 frames                                             (after img_s3)
  all_build_on, all_build_off   3  emu/alltest_build.py all / base: the all-switches and the no-switch S3 images from HEAD
  all_on_k, all_off_k (k 0-2)   1  emu/alldrive.py over a third of the S3 battle rows on each image (12,000 frames a row)
  all_report 1  emu/alltest_summary.py: new problem rows (crash, stall >= 900 frames, driver error) in the all-on run
               that the no-switch run doesn't have

A step's checks run one after another; a step whose image build fails drops its dependants (jobq --if-ok), which the summary
lists as NOT RUN. Rerunning `queue` for the same date adds the steps again (a finished step's results are overwritten).
Not included: wide_ids_look_battle_test (needs a test disc holding the monster bank: a scratch disc, Work/tmp/widemon5);
the ext_specials_battle_test and wide_ids_battle_test lockstep runs; the scene-file identity of the scenario builds
(banks_build.py compare, a frozen HEAD copy)."""
import os, sys, re, json, time, hashlib, argparse, subprocess, traceback

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, 'emu'))
from paths import WORK

PY = sys.executable
NIGHTLY = os.path.join(WORK, 'nightly')
DEC, BLD = 'tools/decomp/', 'tools/builder/'
BUILD_MODULES = DEC + 'build_modules.py'
B_EXTRA = 'FIX_BATTLE_START_QUEUE,FIX_TURN_LIST_SIZE,FIX_HUD_FACE_CURSOR,FIX_DEAD_GUESTS_LIST,FIX_PARTY_STATUS_NIBBLES,FIX_POISON_FLOOR'
FIX_MODULES = 'X002 X003 X005 X006 X007 X008 X013 X014 X022 X023 X024 X027 X032 X045'.split()
FIX_CASES = ['poison', 'snapshot', 'guests', 'queue', 'hud']
STATES = 'E:/RetroArch-Win64/states/Beetle Saturn/GS-9203_V1.001.state'
START_STATE = os.path.join(WORK, 'runs', 'x018', 'dbg_0.state')       # alldrive's start: the original disc's battle debug menu
DRIVE_PARTS, DRIVE_FRAMES, STORY_FRAMES = 3, 12000, 60000

# step: (slots, after, in the quick run)
STEPS = {
    'fast': (1, [], True), 'ext': (1, [], True), 'wide': (1, [], True), 'prison': (1, [], True), 'fixbatch': (1, [], True),
    'ident': (1, [], False),
    'img_s1': (3, [], False), 'img_s2': (3, [], False), 'img_s3': (3, [], False),
    'play_s1': (1, ['img_s1'], False), 'play_s2': (1, ['img_s2'], False), 'story_s3': (1, ['img_s3'], False),
    'all_build_on': (3, [], False), 'all_build_off': (3, [], False),
    'all_report': (1, [], False),
}
for _k in range(DRIVE_PARTS):
    STEPS[f'all_on_{_k}'] = (1, ['all_build_on'], False)
    STEPS[f'all_off_{_k}'] = (1, ['all_build_off'], False)
STEPS['all_report'] = (1, [f'all_{t}_{k}' for t in ('on', 'off') for k in range(DRIVE_PARTS)], False)
# builds that share a work folder run one after another (the first night, 17 Nov 2026: img_s1 and img_s2 raced on the
# builder's banks_cache entry for S3, and all_build_on and img_s3 on decomp_build/S3/scenes/image); waiting only, so
# one failing doesn't drop the next (no --if-ok)
SERIAL = {'img_s2': ['img_s1'], 'all_build_off': ['img_s3'], 'all_build_on': ['all_build_off']}
ORDER = ['img_s1', 'img_s2', 'img_s3', 'all_build_on', 'all_build_off', 'fast', 'ext', 'wide', 'prison', 'fixbatch', 'ident',
         'play_s1', 'play_s2', 'story_s3'] + [f'all_{t}_{k}' for k in range(DRIVE_PARTS) for t in ('on', 'off')] + ['all_report']


# ---------------------------------------------------------------- running a step

class Step:
    """one step's folder, environment and the checks it records"""
    def __init__(self, date, name):
        self.date, self.name = date, name
        self.dir = os.path.join(NIGHTLY, date, name)
        self.tmp = os.path.join(NIGHTLY, date, 'tmp', name)
        os.makedirs(self.dir, exist_ok=True); os.makedirs(self.tmp, exist_ok=True)
        self.root = os.path.join(NIGHTLY, date)
        self.checks = []
        self.env = dict(os.environ, TMP=self.tmp, TEMP=self.tmp, TMPDIR=self.tmp, PYTHONIOENCODING='utf-8', PYTHONUNBUFFERED='1')

    def log(self, name):
        return os.path.join(self.dir, re.sub(r'[^A-Za-z0-9_.-]+', '_', name) + '.log')

    def run(self, name, cmd, env=None, ok=None, timeout=4 * 3600, cwd=ROOT):
        """one check: cmd run from the repository, its output in <name>.log; PASS when it exits 0 (and ok(output), a
        (bool, reason) function, agrees), else FAIL; the reason is the last line that says something"""
        t = time.time()
        e = dict(self.env); e.update(env or {})
        try:
            r = subprocess.run([str(c) for c in cmd], cwd=cwd, env=e, capture_output=True, text=True, errors='replace', timeout=timeout)
            out, rc = r.stdout + (('\n' + r.stderr) if r.stderr.strip() else ''), r.returncode
        except subprocess.TimeoutExpired as ex:
            out, rc = (ex.stdout or '') if isinstance(ex.stdout, str) else '', -1
            out += f'\nTIMEOUT after {timeout} s'
        with open(self.log(name), 'w', encoding='utf-8', newline='\n') as f:
            f.write('$ ' + ' '.join(str(c) for c in cmd) + '\n' + out)
        why = last_line(out)
        good = rc == 0
        if good and ok:
            good, why2 = ok(out)
            why = why2 or why
        if not good and rc != 0 and not why: why = f'exit {rc}'
        why = re.sub(r' -> \S.*$', '', why) if re.match(r'\d+ modules built', why) else why
        return self.add(name, 'PASS' if good else 'FAIL', why, time.time() - t, out)

    def add(self, name, status, why, secs=0.0, out=''):
        self.checks.append(dict(name=name, status=status, reason=why[:240], seconds=round(secs), log=os.path.basename(self.log(name)),
                                tail=out.strip().splitlines()[-14:] if status == 'FAIL' else []))
        print(f'{status:4s} {name}: {why[:200]}', flush=True)
        return status == 'PASS'

    def skip(self, name, why):
        self.add(name, 'SKIP', why)
        return False

    def build(self, name, args, env=None, pack=False):
        """build_modules.py into <step dir>/<name>"""
        out = os.path.join(self.dir, name)
        ok = self.run('build ' + name, [PY, '-I', BUILD_MODULES, '--out', out] + (['--pack', '--pack-keep'] if pack else []) + list(args), env=env,
                      ok=lambda o: (' 0 problems' in o, ''))
        return out if ok else None


def last_line(out):
    for ln in reversed(out.strip().splitlines()):
        ln = ln.strip()
        if ln and not ln.startswith('info '): return ln
    return ''


def read_json(p, default=None):
    try: return json.load(open(p, encoding='utf-8'))
    except (OSError, ValueError): return default


def need(s, name, *dirs):
    """True when every build folder exists; else the check is skipped (its build failed)"""
    if all(dirs): return True
    return s.skip(name, 'a build it needs failed')


def py(path, *args): return [PY, '-I', path] + [str(a) for a in args]


# ---------------------------------------------------------------- the steps

def step_fast(s):
    s.run('build_tools_test', py(DEC + 'build_tools_test.py'), ok=lambda o: (last_line(o) == 'ok', ''))
    s.run('builder test_codespace', py(BLD + 'test_codespace.py'), ok=lambda o: ('OK' in o, ''))
    s.run('catalog --check', py(BLD + 'catalog.py', '--check'))
    s.run('wording check', py(BLD + 'wording.py', 'check'))
    s.run('codespace --check', py(DEC + 'codespace.py', '--check'))
    s.run('check_templates --structure', py('tools/data/check_templates.py', '--structure'))


def step_ext(s):
    s.run('ext_specials_probe', py(DEC + 'ext_specials_probe.py'))
    off = s.build('ext_off', 'X002 X003 X013 X031 X033'.split(), pack=True)
    on = s.build('ext_on', ['--opt', 'EXTENDED_SPECIALS'] + 'X002 X003 X013 X017 X031 X033'.split(), pack=True)
    if need(s, 'ext_specials_class_test', on, off):
        s.run('ext_specials_class_test', py(DEC + 'ext_specials_class_test.py', on, off))
    if need(s, 'ext_specials_names_test', on):
        s.run('ext_specials_names_test', py(DEC + 'ext_specials_names_test.py', on))
    if need(s, 'ext_specials_recompute_test', on, off):
        s.run('ext_specials_recompute_test', py(DEC + 'ext_specials_recompute_test.py', on, off))
    if need(s, 'ext_specials_tables_test', on):
        s.run('ext_specials_tables_test', py(DEC + 'ext_specials_tables_test.py', on))


def step_wide(s):
    off = s.build('wide_off', ['X012'])
    w = s.build('wide_w', ['--opt', 'WIDE_MONSTER_IDS', 'X012'])
    full = s.build('wide_on', ['--opt', 'WIDE_MONSTER_IDS,FIX_KRAKEN_SLOW,EXTENDED_SPECIALS', 'X012'])
    only = s.build('wide_only', ['--opt', 'WIDE_MONSTER_IDS,FIX_KRAKEN_SLOW', 'X012'])
    kraken = s.build('wide_kraken', ['--opt', 'FIX_KRAKEN_SLOW', 'X019'])
    look = s.build('wide_look', ['--opt', 'WIDE_MONSTER_IDS'] + 'X005 X007 X008 X013 X014 X017'.split())
    name = s.build('wide_name', ['--opt', 'WIDE_MONSTER_IDS', 'X003'])
    items = None
    lay = os.path.join(WORK, 'banks', 'layer', 'banks_map.h')
    if os.path.isfile(lay):                  # the item marks need a decl-only banks_map.h on the include path: a copy of the
        inc = os.path.join(s.dir, 'inc')     # layer's, in a path without spaces (HYBRID_EXTRA_CFLAGS is split at them)
        os.makedirs(inc, exist_ok=True)
        open(os.path.join(inc, 'banks_map.h'), 'wb').write(open(lay, 'rb').read())
        items = s.build('wide_items', ['--opt', 'SCENARIO_BANKS,WIDE_MONSTER_IDS', 'X003'],
                        env={'HYBRID_EXTRA_CFLAGS': '-I ' + os.path.relpath(inc, ROOT).replace('\\', '/')})
    else:
        s.skip('build wide_items', 'Work/banks/layer/banks_map.h is missing (the scenario layer was never built)')
    if need(s, 'wide_ids_writer_test', off, w):
        s.run('wide_ids_writer_test', py(DEC + 'wide_ids_writer_test.py', off, w))
    if need(s, 'wide_ids_bank_test', off, full, kraken, only):
        s.run('wide_ids_bank_test', py(DEC + 'wide_ids_bank_test.py', off, full, kraken, '--wide-only', only))
    if need(s, 'wide_ids_look_test', look):
        s.run('wide_ids_look_test', py(DEC + 'wide_ids_look_test.py', look))
    if need(s, 'wide_ids_name_test', name, items):
        s.run('wide_ids_name_test', py(DEC + 'wide_ids_name_test.py', name, items))
    s.skip('wide_ids_look_battle_test', 'needs a test disc holding the monster bank (scratch Work/tmp/widemon5/bankdisc.cue): not part of the run')


def step_prison(s):
    s.run('prison_stash_test (the original)', py(DEC + 'prison_stash_test.py'))
    outs = {}
    for tag, flags in (('off', ''), ('on', '-DOPT_FIX_PRISON_GLITCH=1')):
        d = os.path.join(s.dir, 'scene_' + tag)
        ok = s.run('build scene ' + tag, py(DEC + 'scenes.py', '--disc', 'S2', 'build', 'X1BTL221.BIN'),
                   env={'SCENES_OUT': d, 'HYBRID_EXTRA_CFLAGS': flags}, ok=lambda o: (True, ''))
        f = os.path.join(d, 'X1BTL221.BIN')
        outs[tag] = f if ok and os.path.isfile(f) else None
    if outs['off'] and outs['on']:
        s.run('prison_stash_test --fix', py(DEC + 'prison_stash_test.py', '--fix', outs['off'], outs['on']),
              ok=lambda o: ('FAIL ' not in o, ''))
    else:
        s.skip('prison_stash_test --fix', 'a scene build it needs failed')


def step_fixbatch(s):
    off = s.build('fixoff', FIX_MODULES)
    on = s.build('fixon', ['--preset', 'decomp/presets/definitive.txt', '--opt', B_EXTRA] + FIX_MODULES)
    if not need(s, 'fixbatch_test', off, on): return
    # emu/fixbatch_test.py reads $TMP/fixoff and $TMP/fixon: the step's folder is its TMP for the cases
    for case in FIX_CASES:
        s.run('fixbatch_test ' + case, py('emu/fixbatch_test.py', case), env={'TMP': s.dir, 'TEMP': s.dir, 'TMPDIR': s.dir},
              ok=lambda o, case=case: (not re.search(r'Traceback', o)) and golden(s, 'fixbatch_' + case, o) or (False, 'a traceback'))


def golden(s, key, out):
    """a test that prints what differs between off and on without a verdict of its own: this run's output against the
    baseline of the last accepted run (Work/nightly/baseline/<key>.txt; the first run writes it; `nightly.py accept`)"""
    text = '\n'.join(l.rstrip() for l in out.strip().splitlines()) + '\n'
    open(os.path.join(s.dir, f'golden_{key}.txt'), 'w', encoding='utf-8', newline='\n').write(text)
    bp = os.path.join(NIGHTLY, 'baseline', key + '.txt')
    if not os.path.isfile(bp):
        os.makedirs(os.path.dirname(bp), exist_ok=True)
        open(bp, 'w', encoding='utf-8', newline='\n').write(text)
        return True, f'baseline written, nothing compared: {last_line(out)[:120]}'
    old = open(bp, encoding='utf-8').read()
    if old == text: return True, f'same as the baseline: {last_line(out)[:110]}'
    a, b = old.splitlines(), text.splitlines()
    i = next((k for k in range(min(len(a), len(b))) if a[k] != b[k]), min(len(a), len(b)))
    return False, f'differs from the baseline at line {i + 1}: now "{(b[i] if i < len(b) else "-")[:110]}" (was "{(a[i] if i < len(a) else "-")[:60]}")'


def hashes(d):
    return {f: hashlib.sha1(open(os.path.join(d, f), 'rb').read()).hexdigest() for f in sorted(os.listdir(d)) if f.endswith(('.BIN', '.ovl'))}


def step_ident(s):
    out = s.build('modules', [], pack=True)
    if not out: return
    h = hashes(out)
    json.dump(h, open(os.path.join(s.dir, 'hashes.json'), 'w'), indent=1)
    base_p = os.path.join(NIGHTLY, 'baseline', 'ident.json')
    base = read_json(base_p)
    if base is None:
        os.makedirs(os.path.dirname(base_p), exist_ok=True)
        json.dump(h, open(base_p, 'w'), indent=1)
        s.add('switch-off identity', 'PASS', f'no baseline yet: this run\'s {len(h)} files written as the baseline (nothing compared)')
        return
    diff = sorted(f for f in set(h) | set(base) if h.get(f) != base.get(f))
    if diff:
        s.add('switch-off identity', 'FAIL', f'{len(diff)} of {len(h)} files differ from the baseline: ' + ', '.join(diff[:12])
              + ' (if intended: python -I tools/nightly.py accept)')
    else:
        s.add('switch-off identity', 'PASS', f'{len(h)} packed switch-off files equal the baseline')


def find_cue(d):
    for r, _, fs in os.walk(d):
        if 'build_work' in r: continue
        for f in fs:
            if f.endswith('.cue'): return os.path.join(r, f)


def step_image(s, template):
    out = s.dir
    if template == 'definitive-s3':
        ok = s.run('build ' + template, py('emu/alltest_build.py', 'definitive', out))
        cue = os.path.join(out, 'alltest_definitive.cue')
    else:
        ok = s.run('build ' + template, py(BLD + 'build.py', template, '--out', out, '--replace', '--force'),
                   ok=lambda o: (find_cue(out) is not None and 'done after' in o, ''))
        cue = find_cue(out)
    if not ok or not cue or not os.path.isfile(cue):
        if ok: s.add('boot_check', 'FAIL', 'no image was written')
        else: s.skip('boot_check', 'the build failed')
        return
    json.dump({'cue': cue}, open(os.path.join(s.dir, 'image.json'), 'w'))
    cart, label = [], 'boot_check'
    if template != 'definitive-s3':       # no cartridge, unless the build record says the image needs it (GFS's table on it)
        rec = read_json(os.path.splitext(cue)[0] + '.sf3sync.json', {})
        if rec.get('needs_cart') is False: cart = ['--cart', 'none']; label = 'boot_check --cart none'
        else: cart = ['--cart', '4mb']; label = 'boot_check --cart 4mb (the image needs the cartridge)'
    s.run(label, py(BLD + 'boot_check.py', cue, *cart), ok=lambda o: ('PASS' in o.splitlines()[-1] if o.strip() else False, ''))


def image_of(date, step):
    j = read_json(os.path.join(NIGHTLY, date, step, 'image.json'))
    return j['cue'] if j and os.path.isfile(j['cue']) else None


def step_play(s, scen, img):
    cue = image_of(s.date, img)
    if not cue: return s.skip('standalone_battle', f'no image from {img}')
    s.run('standalone_battle ' + scen, py('emu/standalone_battle.py', cue, scen, os.path.join(s.dir, 'run')),
          ok=lambda o: (last_line(o).startswith('PASS'), ''))


def step_story(s):
    cue = image_of(s.date, 'img_s3')
    if not cue: return s.skip('story_run s3', 'no image from img_s3')
    out = os.path.join(s.dir, 'run')

    def verdict(o):
        md = os.path.join(out, 'story_s3.md')
        if not os.path.isfile(md): return False, 'no story_s3.md written'
        t = open(md, encoding='utf-8').read()
        faults = len(re.findall(r'\|[^|\n]*fault[^|\n]*\|\s*$', t, re.I | re.M))
        m = re.search(r'Story battles reached: (\d+) of (\d+)', t)
        steps = len(re.findall(r'^\| \d+ \|', t, re.M))
        return faults == 0, f'{STORY_FRAMES} frames, {steps} scenes, story battles reached {m.group(1) + " of " + m.group(2) if m else "?"}, {faults} faults'
    s.run('story_run s3', py('emu/story_run.py', os.path.splitext(cue)[0], 's3', out, '--frames', STORY_FRAMES, '--vanilla', '--work', WORK),
          ok=verdict)


def battle_rows():
    """the S3 scene rows that are battles (alldrive's own rule)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5ranges
    return sorted(k for k, loc, x1, x5 in x5ranges.scene_table('S3') if x1.upper().startswith('X1BTL'))


def step_all_build(s, mode):
    out = s.dir
    s.run('build ' + mode, py('emu/alltest_build.py', mode, out), ok=lambda o: (os.path.isfile(os.path.join(out, 'alltest_%s.cue' % ('on' if mode == 'all' else 'off'))), ''))


def step_all_drive(s, tag, k):
    cue = os.path.join(NIGHTLY, s.date, 'all_build_' + tag, f'alltest_{tag}.cue')
    plan = read_json(os.path.join(NIGHTLY, s.date, 'plan.json'), {})
    rows = plan.get('drive_rows', [])[k::DRIVE_PARTS]
    if not os.path.isfile(cue): return s.skip('alldrive', 'no image from all_build_' + tag)
    if not rows: return s.skip('alldrive', 'no battle rows in the plan')
    res = os.path.join(NIGHTLY, s.date, 'all_runs')
    os.makedirs(res, exist_ok=True)
    if not os.path.isfile(START_STATE): return s.skip('alldrive', 'start state ' + START_STATE + ' is missing')
    # a rerun of the step plays its rows again: alldrive skips a row whose JSON is there, so a queued rerun would only
    # re-read the old rows (17 Nov 2026); this part's old results and pictures go first
    old = [f for f in os.listdir(res) if any(f == f'{tag}_r{r}.json' or f.startswith(f'{tag}_r{r}_') for r in rows)]
    for f in old: os.remove(os.path.join(res, f))

    def done(o):
        n = sum(os.path.isfile(os.path.join(res, f'{tag}_r{r}.json')) for r in rows)
        return n == len(rows), f'{n} of {len(rows)} rows have a result (rows {rows[0]}-{rows[-1]}, {DRIVE_FRAMES} frames each)'
    # alldrive exits 1 when a row crashed: that is a finding for all_report, not a failure of the run
    r = s.run('alldrive ' + tag, py('emu/alldrive.py', cue, tag, res, ','.join(map(str, rows)), '--start', START_STATE, '--frames', DRIVE_FRAMES),
              ok=None)
    s.checks[-1]['status'], s.checks[-1]['reason'] = ('PASS' if done('')[0] else 'FAIL'), done('')[1]


def step_all_report(s):
    sys.path.insert(0, os.path.join(ROOT, 'emu'))
    import alltest_summary
    res = os.path.join(NIGHTLY, s.date, 'all_runs')
    plan = read_json(os.path.join(NIGHTLY, s.date, 'plan.json'), {})
    ok, why, table = alltest_summary.verdict(res, expect=plan.get('drive_rows'))
    open(os.path.join(s.dir, 'table.md'), 'w', encoding='utf-8', newline='\n').write(table + '\n')
    s.add('all-switches battle sweep', 'PASS' if ok else 'FAIL', why + ' (table.md)')


def run_step(date, name):
    s = Step(date, name)
    t = time.time()
    try:
        if name == 'fast': step_fast(s)
        elif name == 'ext': step_ext(s)
        elif name == 'wide': step_wide(s)
        elif name == 'prison': step_prison(s)
        elif name == 'fixbatch': step_fixbatch(s)
        elif name == 'ident': step_ident(s)
        elif name in ('img_s1', 'img_s2', 'img_s3'): step_image(s, 'definitive-' + name[-2:])
        elif name in ('play_s1', 'play_s2'): step_play(s, name[-2:].upper(), 'img_' + name[-2:])
        elif name == 'story_s3': step_story(s)
        elif name.startswith('all_build_'): step_all_build(s, 'all' if name.endswith('on') else 'base')
        elif name == 'all_report': step_all_report(s)
        elif name.startswith('all_on_') or name.startswith('all_off_'):
            _, tag, k = name.split('_'); step_all_drive(s, tag, int(k))
        else: raise SystemExit('no step ' + name)
    except Exception:
        s.add('step crashed', 'FAIL', traceback.format_exc().strip().splitlines()[-1], 0, traceback.format_exc())
    bad = any(c['status'] == 'FAIL' for c in s.checks)
    json.dump(dict(step=name, status='FAIL' if bad else 'PASS', seconds=round(time.time() - t), finished=time.strftime('%Y-%m-%d %H:%M:%S'),
                   checks=s.checks), open(os.path.join(s.dir, 'result.json'), 'w'), indent=1)
    return 1 if bad else 0


# ---------------------------------------------------------------- queue, summary

def queue(a):
    date = a.date or time.strftime('%Y-%m-%d')
    pick = [k for k in ORDER if STEPS[k][2]] if a.quick else list(ORDER)
    if a.only:
        want = [x.strip() for x in a.only.split(',') if x.strip()]
        pick = [k for k in ORDER if any(k == w or k.startswith(w + '_') for w in want)]
    if a.skip:
        no = [x.strip() for x in a.skip.split(',') if x.strip()]
        pick = [k for k in pick if not any(k == w or k.startswith(w + '_') for w in no)]
    bad = [k for k in pick if k not in STEPS]
    if bad or not pick: sys.exit(f'no such step(s) {bad}; steps: {", ".join(ORDER)}')
    nd = os.path.join(NIGHTLY, date)
    os.makedirs(nd, exist_ok=True)
    plan = read_json(os.path.join(nd, 'plan.json'), {}) if not a.fresh else {}
    plan['date'] = date
    plan['steps'] = sorted(set(plan.get('steps', [])) | set(pick), key=ORDER.index)
    if any(k.startswith('all_') for k in pick):
        plan['drive_rows'] = battle_rows()
    for k in pick:                                  # a rerun of a step: its old result goes
        try: os.remove(os.path.join(nd, k, 'result.json'))
        except OSError: pass
    json.dump(plan, open(os.path.join(nd, 'plan.json'), 'w'), indent=1)
    jobq = os.path.join(HERE, 'jobq.py')
    for k in pick:
        slots, after, _ = STEPS[k]
        after = [x for x in after if x in pick]
        cmd = [PY, '-I', jobq, 'add', 'nt-' + k, '--slots', str(slots)]
        if after: cmd += ['--after', ','.join('nt-' + x for x in after)] + ([] if k == 'all_report' else ['--if-ok'])
        elif [x for x in SERIAL.get(k, []) if x in pick]:
            cmd += ['--after', ','.join('nt-' + x for x in SERIAL[k] if x in pick)]
        cmd += ['--', 'python', '-I', 'tools/nightly.py', 'step', '--date', date, k]
        subprocess.run(cmd, cwd=ROOT)
    print(f'\n{len(pick)} jobs queued for {date}. Next: python -I tools/jobq.py run   then   python -I tools/nightly.py summary --date {date}')


def jobq_states():
    return {j['name']: j for j in (read_json(os.path.join(WORK, 'jobq', 'queue.json'), []) or [])}


def git(*args):
    r = subprocess.run(['git'] + list(args), cwd=ROOT, capture_output=True, text=True)
    return r.stdout.strip()


def summary(a):
    date = a.date
    if not date:
        days = sorted(d for d in os.listdir(NIGHTLY) if os.path.isfile(os.path.join(NIGHTLY, d, 'plan.json'))) if os.path.isdir(NIGHTLY) else []
        if not days: sys.exit('no nightly run queued (Work/nightly/<date>/plan.json)')
        date = days[-1]
    nd = os.path.join(NIGHTLY, date)
    plan = read_json(os.path.join(nd, 'plan.json'), {})
    jq = jobq_states()
    rows, details, counts = [], [], dict(PASS=0, FAIL=0, SKIP=0, **{'NOT RUN': 0})
    total = 0
    for k in plan.get('steps', []):
        res = read_json(os.path.join(nd, k, 'result.json'))
        if not res:
            j = jq.get('nt-' + k, {})
            why = {'dropped': 'dropped: a step it depends on failed', 'failed': 'the job failed before its result (Work/jobq/nt-%s.log)' % k,
                   'running': 'still running', 'queued': 'still queued'}.get(j.get('state'), 'no result (job not queued or not finished)')
            if j.get('state') == 'done': why = 'the job ended without a result (Work/jobq/nt-%s.log)' % k
            rows.append((k, 'NOT RUN', why)); counts['NOT RUN'] += 1
            continue
        total += res['seconds']
        for c in res['checks']:
            rows.append((f'{k}: {c["name"]}', c['status'], c['reason'])); counts[c['status']] += 1
            if c['status'] == 'FAIL':
                details.append(f'### {k}: {c["name"]}\n\nLog: `{k}/{c["log"]}`\n\n```\n' + '\n'.join(c.get('tail', [])) + '\n```\n')
    head = git('rev-parse', '--short', 'HEAD')
    dirty = [l for l in git('status', '--porcelain', '-uno').splitlines()]
    verdict = ('ALL PASS' if not counts['FAIL'] and not counts['NOT RUN'] else
               f'{counts["FAIL"]} FAIL' + (f', {counts["NOT RUN"]} NOT RUN' if counts['NOT RUN'] else ''))
    out = [f'# Nightly {date}: {verdict}', '',
           f'{counts["PASS"]} PASS, {counts["FAIL"]} FAIL, {counts["SKIP"]} SKIP, {counts["NOT RUN"]} NOT RUN. '
           f'HEAD {head}, {len(dirty)} tracked files modified in the working tree (tested as they were). '
           f'Steps ran {total // 60} minutes in all (jobs overlap).', '',
           '| check | result | why |', '|---|---|---|']
    for name, st, why in rows:
        out.append(f'| {name} | **{st}** | {why.replace("|", "/")} |')
    if details:
        out += ['', '## Failures', ''] + details
    out += ['', '## Files', '', f'Work/nightly/{date}/<step>/result.json and <check>.log; the queue log of a job: Work/jobq/nt-<step>.log; '
            'the battle sweep\'s table: all_report/table.md.', '']
    text = '\n'.join(out)
    open(os.path.join(nd, 'SUMMARY.md'), 'w', encoding='utf-8', newline='\n').write(text)
    print(text)
    print(f'-> {os.path.join(nd, "SUMMARY.md")}')
    return 1 if counts['FAIL'] else 0


def accept(a):
    """the date's (default: the latest run's) switch-off hashes and the fixbatch outputs become the baselines"""
    n = 0
    for step, pat, mk in (('ident', 'hashes.json', lambda f: 'ident.json'), ('fixbatch', 'golden_', lambda f: f[len('golden_'):])):
        days = sorted(d for d in os.listdir(NIGHTLY) if os.path.isdir(os.path.join(NIGHTLY, d, step)))
        days = [d for d in days if any(f.startswith(pat) or f == pat for f in os.listdir(os.path.join(NIGHTLY, d, step)))]
        if a.date: days = [d for d in days if d == a.date]
        if not days: continue
        d = os.path.join(NIGHTLY, days[-1], step)
        for f in os.listdir(d):
            if f.startswith(pat) or f == pat:
                dst = os.path.join(NIGHTLY, 'baseline', mk(f))
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                open(dst, 'wb').write(open(os.path.join(d, f), 'rb').read()); n += 1
                print(f'baseline {os.path.basename(dst)} <- {os.path.join(d, f)}')
    if not n: sys.exit('no ident or fixbatch run to take baselines from')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='op', required=True)
    p = sub.add_parser('queue'); p.add_argument('--date'); p.add_argument('--quick', action='store_true', help='fast, planted, wide, prison, fixbatch')
    p.add_argument('--only'); p.add_argument('--skip'); p.add_argument('--fresh', action='store_true', help='forget the date\'s earlier plan')
    p = sub.add_parser('step'); p.add_argument('--date', required=True); p.add_argument('name')
    p = sub.add_parser('summary'); p.add_argument('--date')
    p = sub.add_parser('accept'); p.add_argument('--date')
    a = ap.parse_args()
    if a.op == 'queue': queue(a)
    elif a.op == 'step': sys.exit(run_step(a.date, a.name))
    elif a.op == 'summary': sys.exit(summary(a))
    else: accept(a)


if __name__ == '__main__':
    main()
