"""Does the engine still fit? (25 Nov 2026, O73.) The scenario builds' engine pieces compiled and laid out, no image: run it
before merging any C or text change, instead of finding out 20 minutes into an image build.

    python -I tools/decomp/fitcheck.py [S1 S2 ALL ...] [--off] [--ident] [--out DIR] [--parallel N]
    python -I tools/builder/build.py fitcheck [the same]

For each target (S1 S2 and ALL, the all-in-one; the PD Standalone's engine has no room reservations: not covered) with its template's default switches (the Definitive preset:
`definitive-s1`, `definitive-s2`, `definitive`, as build.py chooses them): banks_build.py's copy, layer,
`new modules` (the packed engine, no switch), `new modules --opt` (the switches on) and `relink` (every module laid out
with room for what follows its code: BANK_ITEM_TEXT_AT's hole in X003, X007's and X013's room, X014's tail for S2's stage
lists, X002's rows ...). One line a
module that is over: unit, bytes over, the limit address; then the tightest modules' spare bytes (always X003's). Exit
code 1 when a module doesn't fit. The builds are the image build's own (the builder's analysis cache, SF3_BUILD_JOBS
workers), in DIR/<target>/ (default SF3_FITCHECK_OUT, else D:/SF3Sync/tmp/fitcheck/<checkout> when D:/SF3Sync exists, else
Work/tmp/fitcheck/<checkout>; <checkout> the repository folder's name and a hash of its path); the image is not part of it.
(22 Dec 2026) After the relink the 'on' run also writes the bank files (banks_build.py `banks`: S1's or S2's, both for ALL,
about 10 s each), as the image does: a resident part or new game past the layer's buffer (BUFFER_BYTES) gets a DOES NOT FIT
line, each bank file a line with its measure; a room check of the bank's own builds that fails fails the step.
Scene files (26 Nov 2026, wide352p1b): with --with / --enable, the scene files whose C tests one of the switches the run
adds (option_index; S1 / S2: the target's disc's, ALL: S1's, S2's and S3's) are built as the image builds them
(banks_build.py `new <disc> --opt --files`: packed, then relinked) and get a line each: FIT when the packed build keeps
every function in C or the file was relinked (the image takes the relink), else DOES NOT FIT. The plain run builds no
scene file (the defaults' scene files are the images' own concern); a --with run costs about a minute more a target.
  --off    also the target's relink with no switch on (the scenario layer's own changes only)
  --ident  also the switches-off packed modules' hashes against the nightly's ident baseline (Work/nightly/baseline/ident.json):
           a parity break shows now, not the next night
  --parallel N   targets at a time (default 2; each compiles in SF3_BUILD_JOBS workers)
  --with A,B     switches added to the template's defaults (a switch off by default, e.g. a Tweak, checked for room)
  (3 Dec 2026) the plain run (no --enable, no --sync) also runs `pc_compile`, beside the Saturn builds: SF3PC's tools/pc_check.py
           --changed-since <merge base with main> (PLATFORM_PC; ~5 s a unit warm, 13-18 min cold); "skipped (no SF3PC)" when missing
  --sync   ALL with the Synchronology (BANKS_SYNC=1, its 'on' run; 27 Nov 2026): the all-in-one images the builder makes
  --developer, --target T   the plan as build.py --developer / --target T makes it (planned items, cartridge items; 18 Dec 2026)
  --enable ITEM[,ITEM]   catalog items on beside the template's defaults (x018room, 25 Nov 2026: `--enable retail-debug-mode`,
           the Tweak that keeps the debug code: DEBUG_PAD1 on, STRIP_DEBUG off; O83). Unlike --with, an item's plan can
           also turn a default switch off
A module with an extension (relink_modules.EXT: X018) shows its region's spare bytes and the extension's, used or not.
"""
import os, sys, re, json, time, shutil, hashlib, argparse, subprocess, threading
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
if HERE not in sys.path: sys.path.insert(0, HERE)
import app_paths

TEMPLATES = {'S1': ('definitive-s1', 'S1'), 'S2': ('definitive-s2', 'S2'), 'ALL': ('definitive', 'S1')}
NEAR = 300                                           # a module with fewer bytes spare is listed
lock = threading.Lock()


def plan_switches(template, enable=(), developer=False, target=None):
    """the plan's switches as build.py makes them: DEVELOPER as its --developer (the planned items are in the plan: without it an
    --enable of a planned item such as extended-spells was dropped and never fit-checked, xsfit 18 Dec 2026), TARGET as its --target"""
    import server
    s = app_paths.load_settings()
    if developer: s['show_developer'] = True        # this run only, as build.py --developer
    cat = server.get_catalog()
    tm = cat.items.get(template) or {}
    bad = [i for i in enable if i not in cat.items]
    if bad: sys.exit(f'--enable: no such catalog item {bad}')
    sel = {'template': template, 'enabled': list(dict.fromkeys(list(tm.get('defaults') or []) + list(enable))), 'disabled': []}
    if target: sel['target'] = target
    plan = server.make_plan(sel, s)
    if plan.get('template') != template: sys.exit(f'{template}: no such template')
    # (xsfit) a planned item --enable'd without --developer was left out of the plan unseen: now an error (an item the template
    # doesn't apply to, e.g. sync-emblem on a scenario's own Definitive, is still left out quietly, as the builder does)
    held = [i for i in enable if i in (plan.get('planned_held') or [])]
    if held: sys.exit(f'--enable {",".join(held)}: planned (in development); the builder takes them only with --developer')
    return list(plan['switches'])


def switch_families():
    """the switch names each catalog setting sets together (an item's setting_switches: the setting's switch and its "also"
    switches), as sets"""
    import server
    fams = []
    for it in server.get_catalog().items.values():
        for spec in (it.get('setting_switches') or {}).values():
            fam = {spec.get('switch')} | {x.get('switch') for x in spec.get('also') or []}
            fam.discard(None)
            if len(fam) > 1: fams.append(fam)
    return fams


def run(cmd, env, log):
    with open(log, 'ab') as f:
        return subprocess.run(cmd, cwd=ROOT, env=env, stdout=f, stderr=subprocess.STDOUT).returncode


def hashes(d):
    return {f: hashlib.sha1(open(os.path.join(d, f), 'rb').read()).hexdigest() for f in sorted(os.listdir(d)) if f.endswith(('.BIN', '.ovl'))}


def over_line(unit, why):
    """one line for a module the relink couldn't lay out: bytes over and the limit, from the tool's error"""
    m = re.search(r'functions need (\d+) bytes plus (\d+) of islands in the (\d+) left', why)
    lim = re.search(r'the code must end before ([0-9A-F]{8})', why)
    if m:
        over = int(m.group(1)) + int(m.group(2)) - int(m.group(3))
        return f'{unit}: OVER by {over} bytes (its code must end before {lim.group(1) if lim else "its region\'s end"})'
    m = re.search(r'\((\d+) bytes\) finds no (?:free )?(?:part|place)', why)
    if m: return f'{unit}: OVER (a {m.group(1)}-byte function finds no free part): {why[:200]}'
    return f'{unit}: NOT LAID OUT: {why[:240]}'


def gen_headers(sw, d):
    """the generated data headers a real build writes before it compiles (4 Dec 2026, x14t): the builder's own steps
    recipes.with_friend_rates / with_weapon_colours / with_bookcase_sections / with_restored_friends, run with the linked discs and the switches, into
    DIR/gen, which the compiler finds through CPATH. Without them the C's switch-on code compiles with no data (the weapon
    colours' header is about 6 KB of X014: fitcheck saw 6,512 bytes spare where the image build had 323). -> (the folder or None, an error or None): a failure fails the target, as the build would"""
    import server, recipes
    class Job:
        env = None
        def say(self, *x): pass
    job = Job(); job.env = {}
    ctx = {'discs': server.disc_report(), 'output_dir': d, 'prefix': 'gen'}
    try:
        for wrap in (recipes.with_friend_rates, recipes.with_weapon_colours, recipes.with_bookcase_sections, recipes.with_restored_friends):
            wrap(lambda job, plan, ctx: 0)(job, {'switches': list(sw)}, ctx)
    except Exception as ex:
        return None, f'the generated headers: {type(ex).__name__}: {ex}'
    return job.env.get('CPATH'), None


def check_one(target, a, out, results):
    template, scen = TEMPLATES[target]
    if a.template: template = a.template                # (10 Dec 2026, mrg9) another edition's plan (base-edition, enhanced) on the same target
    on = set(plan_switches(template, a.enable, a.developer, a.target))
    # (9 Dec 2026, coordinator) a --with switch replaces the template's switch of the same name (NAME or NAME=value): the
    # Definitive plan's SPECIALS_RAM=1 (its auto step 16) stayed beside --with SPECIALS_CART=1,SPECIALS_RAM=0 and the
    # cartridge fits stopped on registry_specials.h's assertion
    given_names = {w.split('=')[0] for w in a.with_}
    # ... and the switches one catalog setting sets together (setting_switches: the switch and its "also" ones, e.g. the
    # Specials step's SPECIALS_CART, SPECIALS_RAM, SPECIALS_TABLE) are one family: naming one in --with drops the template's
    # others of that family, so the merges' usual --with SPECIALS_CART=1 still means "the 136 cartridge step"
    drop = set(given_names)
    for fam in switch_families():
        if fam & given_names: drop |= fam
    on = {s for s in on if s.split('=')[0] not in drop}
    names = [('on', sorted(on | set(a.with_)))] + ([('off', [])] if a.off else [])
    # the switches this run adds to the template's defaults (--with, and what --enable's items turn on): the scene files
    # whose C tests one are built too (scene_check)
    given = sorted(set(a.with_) | ((on - set(plan_switches(template, (), a.developer, a.target))) if a.enable else set()))
    base = os.path.join(out, target)
    os.makedirs(base, exist_ok=True)
    for mode, sw in names:
        t0 = time.time()
        d = os.path.join(base, mode)
        banks, copy, tmp = (os.path.join(d, n) for n in ('banks', 'copy', 'tmp'))
        # (2 Dec 2026) the copy fresh each run, as the builder's own (its work folder is removed first): banks_build's copy
        # step takes tools/ and emu/ from BANKS_REF only when they are missing, so this folder kept the tools of its first run
        # (24 Nov) for every later fitcheck and branch; a scene file rebuild then ran those tools, and cachestamp.require
        # inside the copy saw their hash as a stale port (combat-fast's --enable retail-debug-mode --sync run)
        if os.path.isdir(copy): shutil.rmtree(copy)
        os.makedirs(tmp, exist_ok=True)
        log = os.path.join(d, 'log.txt')
        open(log, 'wb').close()
        env = dict(os.environ, SF3_WORK=app_paths.WORK, BANKS_DIR=banks, BANKS_NEW=copy, BANKS_REF=ROOT, BANKS_COPY_DIRS='tools,emu',
                   BANKS_TMP=tmp, TMP=tmp, TEMP=tmp, TMPDIR=tmp, BANKS_CACHE=os.path.join(app_paths.DATA_DIR, 'banks_cache', 'analysis'))
        cpath, gen_err = gen_headers(sw, d) if sw else (None, None)
        if cpath: env['CPATH'] = cpath
        tool = [sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'banks_build.py')]
        every = ['--scenario', scen, '--switches', ','.join(sw)]
        eall = dict(env, BANKS_ALL='1') if target == 'ALL' else env
        if target == 'ALL':                          # (27 Nov 2026) --sync: the all-in-one with the Synchronology (its
            eall['BANKS_SYNC'] = '1' if a.sync and mode == 'on' else '0'   # switches, the split battles), as the builder's default
        steps = [(['copy'] + every, env)]
        steps += [(['layer', '--scenario', s, '--switches', ','.join(sw)], env) for s in (['S1'] if scen == 'S1' else ['S1', scen])]
        if target == 'ALL': steps += [(['layer'] + every, eall)]
        steps += [(['new', 'modules'] + every, eall), (['new', 'modules', '--opt'] + every, eall), (['relink'] + every, eall)]
        # (22 Dec 2026, wfi1) then the bank files as the image writes them (banks_build.py `banks`, each scenario bank of the
        # target, the 'on' run): their resident part and new game against the layer's buffer (BUFFER_BYTES) and the room
        # checks of the scenario's own builds (X007's battle block, X013, X014, X023 ...). S2's bank with the waterfall's ends
        # passed every fit check and stopped the image ("S2's new game ends past the buffer (6160)", wfp1_img)
        if mode == 'on':
            steps += [(['banks', '--scenario', s, '--switches', ','.join(sw)], eall) for s in (['S1', 'S2'] if target == 'ALL' else [scen])]
        bad = gen_err
        nocheck = None
        for args, e in ([] if gen_err else steps):
            if run(tool + args, e, log):
                # (22 Dec 2026, wfi1) a bank file that can't be built for a missing input of SF3_WORK (a fit seed without the
                # scenario's tables: fit_work_r4cfg has no data/S1 or S2: scenes.csv for HQ_BESTIARY's map, the Bestiary's
                # monsters.csv and warps.csv) is not checked,
                # not a failure: one line says what is missing (the image build checks the bank files)
                # (the main log's last line, and a sub-step's own log when that line names one: the Bestiary's data.log)
                tail = lambda f: ([ln for ln in open(f, encoding='utf-8', errors='replace').read().splitlines() if ln.strip()] or [''])[-1]
                last = tail(log)
                subs = [f for f in re.findall(r'([A-Za-z]:[^\s:]*\.log)\b', last) if os.path.isfile(f)]
                miss = None
                for ln in [last] + [tail(f) for f in subs]:
                    miss = miss or re.search(r"FileNotFoundError: .*No such file or directory: '([^']+)'", ln)
                if args[0] == 'banks' and miss and os.path.normcase(os.path.abspath(miss.group(1))).startswith(
                        os.path.normcase(os.path.abspath(app_paths.WORK or '?')) + os.sep):
                    nocheck = (f'{args[2]} bank file: NOT CHECKED: SF3_WORK has no {os.path.relpath(miss.group(1), app_paths.WORK)} '
                               '(a fit seed without the scenario\'s tables: the bank files are built and checked with it, else by '
                               'the image build)')
                    break
                bad = ' '.join(args[:3])
                break
            if args[:2] == ['new', 'modules'] and len(args) == 2 + len(every) and a.ident and mode == 'on' and target == (a.targets[0]):
                ident(os.path.join(banks, 'new', 'modules'), results, target)
        secs = time.time() - t0
        rep = report(target, mode, banks, log, bad, secs)
        if nocheck: rep = (rep[0], rep[1][:-1] + [nocheck] + rep[1][-1:])
        if mode == 'on' and given and (bad is None or not bad.startswith(('copy', 'layer'))):
            t1 = time.time()
            ok, lines = scene_check(target, sw, given, banks, env, eall, os.path.join(d, 'scenes_log.txt'), a.scene)
            if lines:
                rep = (rep[0] and ok, rep[1][:-1] + lines + [f'{secs / 60:.1f} min, the scene files {(time.time() - t1) / 60:.1f} min'])
        with lock:
            results.append((target + ('' if mode == 'on' else ' (switches off)'), rep))


# the discs whose scene files a target's image rebuilds with the switches: S1 / S2 their own (banks_build.py `new S1|S2
# --opt`, then relinked), the all-in-one also S3's that test a switch (banks_build.all_s3_scenes). The PD Standalone is
# no target (its X1 files: `new PD --opt`, not covered)
SCENE_DISCS = {'S1': ('S1',), 'S2': ('S2',), 'ALL': ('S1', 'S2', 'S3')}


def scene_files(target, given, env=None, errs=None):
    """{disc: [NAME.BIN]} of the target's scene files that a switch GIVEN (the switches --with / --enable add) changes: those whose
    own C tests one (option_index scenes) and (8 Dec 2026, xs6c) those that carry a library function that tests one (option_index
    lib_funcs: a LIB block is linked into every file with a copy of it, `scenes.py where` lists them; Extended Spells phase 5's
    spell icon read in s1_rinoin_06062238 reached X1S_RM23 and the fitcheck never built it). ENV: the environment the scene
    builds run in (the analysis cache, the work folder); None: the carriers are not asked (only the files with their own C).
    A failed `where` is added to ERRS (a list) and the run fails: a file we can't rule out is not skipped"""
    import option_index
    idx, out = option_index.index(), {}
    for o in given:
        for disc, names in ((idx.get(o.split('=')[0]) or {}).get('scenes') or {}).items():
            if disc in SCENE_DISCS[target]:
                out.setdefault(disc, set()).update(n + '.BIN' for n in names)
    if env is not None:
        libs = option_index.lib_funcs()
        for disc in SCENE_DISCS[target]:
            fns = sorted({f for o in given for d, L in (libs.get(o.split('=')[0]) or {}).items() if d in ('S3', disc) for f in L})
            if not fns: continue
            # one `where` a function (scenes.py takes one name; it is a port-stamp file: an edit of it makes every port stale, 8 Dec 2026)
            for fn in fns:
                r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'scenes.py'), '--disc', disc, 'where', fn],
                                   cwd=ROOT, env=dict(env, SCENES_CACHE=env.get('BANKS_CACHE', env.get('SCENES_CACHE', ''))),
                                   capture_output=True, text=True)
                if r.returncode:
                    if errs is not None: errs.append(f'{disc}: scenes.py where {fn} failed: {(r.stdout + r.stderr).strip()[-300:]}')
                    continue
                for ln in r.stdout.splitlines():
                    m = re.match(r'^\s+(X1\w+\.BIN)\s+[0-9A-F]{8}\s*$', ln)
                    if m: out.setdefault(disc, set()).add(m.group(1))
    return {k: sorted(v) for k, v in sorted(out.items())}


def scene_check(target, sw, given, banks, env, eall, log, extra=()):
    """(26 Nov 2026, wide352p1b) the scene files whose C tests a switch --with / --enable adds, built as the target's
    image builds them (banks_build.py `new <disc> --opt --files`: packed with the run's flags, then relinked: S1 / S2
    each file, S3 the files the packing keeps functions of original, as all_s3_scenes): (ok, lines), one line a file.
    A file fits when its packed build keeps every function in C, or its relink was made (the image then takes that).
    Scene files no given switch changes are not built (the plain fitcheck builds none)"""
    errs = []
    files = scene_files(target, given, eall if target == 'ALL' else env, errs)
    if errs: return False, [f'scene files: NOT LISTED: {e}' for e in errs]
    for x in extra:                                  # --scene DISC:NAME: built as well
        disc, _, n = x.partition(':')
        if disc in SCENE_DISCS[target] and n == '*': files[disc] = ['*']       # the whole disc, as the image builds it
        elif disc in SCENE_DISCS[target] and n:
            files[disc] = sorted(set(files.get(disc, [])) | {n if n.endswith('.BIN') else n + '.BIN'})
    if not files: return True, [f'scene files: none of {TEMPLATES[target][1] if target != "ALL" else "S1, S2, S3"} tests {", ".join(given)}']
    open(log, 'wb').close()
    tool = [sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'banks_build.py')]
    ok, lines = True, []
    for disc, names in files.items():
        scen = TEMPLATES[target][1] if disc == 'S3' else disc
        if names == ['*']:       # (8 Dec 2026, xs6c) every file at once, in the build's worker pool: a file can fail there and not alone
            rc = run(tool + ['new', disc, '--opt', '--scenario', scen, '--switches', ','.join(sw)], eall if target == 'ALL' else env, log)
            bl = os.path.join(banks, 'new_opt', disc, 'build.log')
            tail = open(bl, encoding='utf-8', errors='replace').read().strip().splitlines()[-1:] if os.path.isfile(bl) else ['no build.log']
            ok &= rc == 0
            lines.append(f'scene {disc} (the whole disc): {"FIT" if rc == 0 else "FAILED (" + str(tail[0])[:120] + "; see " + bl + ")"}')
            continue
        run(tool + ['new', disc, '--opt', '--files', ','.join(names), '--scenario', scen, '--switches', ','.join(sw)],
            eall if target == 'ALL' else env, log)
        out = os.path.join(banks, 'new_opt', disc + '_files')
        for n in names:
            ln, fit = scene_line(disc, n, out)
            ok &= fit
            lines.append(ln)
    return ok, lines


def scene_line(disc, name, out):
    """(the report line of scene file NAME of DISC built into OUT, fits)"""
    p, r = os.path.join(out, name), os.path.join(out, 'relink', name)
    # (8 Dec 2026, O173) a file whose packed build refuses ("a function with switch code finds no place") writes no packed .BIN, only its
    # report, while its relink is made (the image takes the relinked file): that is built, not "NOT BUILT"
    if not os.path.isfile(p) and not os.path.isfile(r):
        return f'scene {disc} {name[:-4]}: NOT BUILT (see {os.path.join(out, "build.log")})', False
    rep = open(p + '.txt', encoding='utf-8', errors='replace').read() if os.path.isfile(p + '.txt') else ''
    head = rep.split('\n', 1)[0]
    free = re.search(r'(\d+) bytes of the slots free \(the largest part (\d+)\)', head)
    kept = re.findall(r'^([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+\S+\s+-> kept original', rep, re.M)
    packed = (f'packed: {len(kept)} kept original (' + ', '.join(f'{a} {c} bytes of C for {s}' for a, s, c in kept) + ')'
              if kept else f'packed: all C, {free.group(1)} bytes of the slots free (largest part {free.group(2)})' if free else 'packed')
    if os.path.isfile(r):
        m = open(r + '.map', encoding='utf-8', errors='replace').read() if os.path.isfile(r + '.map') else ''
        g = re.search(r'^grown: (\d+) bytes', m, re.M)
        rel = f'relinked, grown {g.group(1)} bytes past its end' if g else 'relinked within its region'
        return f'scene {disc} {name[:-4]}: FIT ({packed}; {rel})', True
    if not kept:
        return f'scene {disc} {name[:-4]}: FIT ({packed})', True
    return f'scene {disc} {name[:-4]}: DOES NOT FIT ({packed}; not relinked: see {out})', False


def ident(modules, results, target):
    bp = os.path.join(app_paths.WORK, 'nightly', 'baseline', 'ident.json')
    if not os.path.isfile(bp):
        results.append(('ident', (True, ['no baseline (Work/nightly/baseline/ident.json): nothing compared'])))
        return
    h, base = hashes(modules), json.load(open(bp))
    # the baseline also holds the relinked engine's hashes (engine/..., written by the nightly's ident step since the
    # relayout, 25 Nov); fitcheck builds only the packed modules, so it compares those
    diff = sorted(f for f in set(h) | {k for k in base if not k.startswith('engine/')} if h.get(f) != base.get(f))
    results.append(('ident', (not diff, [f'{len(h)} switches-off packed modules equal the nightly baseline' if not diff else
                                         f'{len(diff)} of {len(h)} differ from the baseline: ' + ', '.join(diff[:12])])))


def report(target, mode, banks, log, bad, secs):
    """(ok, lines) from a target's log and the relink's manifest"""
    text = open(log, encoding='utf-8', errors='replace').read()
    lines, ok = [], True
    over = re.findall(r'^(X\w+|1ST): NOT RELINKED: (.*)$', text, re.M)
    for u, why in over: lines.append(over_line(u, why)); ok = False
    for m in re.finditer(r'^(X\w+|1ST): FAILED (.*)$', text, re.M): lines.append(f'{m.group(1)}: FAILED in the packed build: {m.group(2)[:200]}'); ok = False
    mf = os.path.join(banks, 'new_opt', 'relinked', 'manifest.json')
    # (22 Dec 2026, wfi1) the bank files (the banks step): a resident part or new game past the layer's buffer, else each one's measure
    for m in re.finditer(r"^\s*(S\d)'s (resident part is \d+ bytes: more than the buffer's \d+|new game ends past the buffer \(\d+\))", text, re.M):
        lines.append(f'{m.group(1)} bank file: DOES NOT FIT: {m.group(2)} (banks_build.BUFFER_BYTES: the layer reads the resident part '
                     'and the new game in one read)'); ok = False
    for m in re.finditer(r"^\s*(S\d) bank file: \d+ bytes, resident (\d+) .*?; new game to (\d+) of the buffer's (\d+)", text, re.M):
        lines.append(f'{m.group(1)} bank file: resident part {m.group(2)} bytes, its new game ends at {m.group(3)} of the buffer\'s '
                     f'{m.group(4)} ({int(m.group(4)) - int(m.group(3))} spare)')
    if bad and not over and ok:
        last = [ln.strip() for ln in text.splitlines() if ln.strip()][-1:] if bad.startswith('banks') else []
        lines.append(f'step `{bad}` failed (see {log})' + (f': {last[0][:200]}' if last else '')); ok = False
    if os.path.isfile(mf) and not bad:
        import relink_modules
        man = json.load(open(mf))
        # (x018room) an extension the module didn't need is spare room too: the relink takes it when the region is full
        exts = relink_modules.EXT
        # (sync4b, 27 Nov 2026) the room a module's code must leave at its region's end (relink_modules.ROOM: X007's for S1's
        # battle functions and the battle block, X013's, X002's rows, the icon tables; X039's reservations) is no spare
        # room: `free` counts it (X007 showed 3,038 bytes spare where its code had 342)
        spare = lambda m: m['free'] - m.get('room', 0) + (0 if m.get('ext') or m['module'] not in exts else exts[m['module']][1] - exts[m['module']][0])
        for m in sorted(man, key=spare):
            if m['module'] in ('X003', 'X014', 'X018') or spare(m) < NEAR or len(m.get('hole') or ()) > 2:   # (X014 always: its tail for S2's stage lists)
                what = "items' text hole" if len(m.get('hole') or ()) < 3 else 'reserved (zeros; spell slots)'
                hole = f', {what} {m["hole"][0]:08X}+{m["hole"][1]}' if m.get('hole') else ''
                ext = exts.get(m['module'])
                if m.get('ext'):
                    hole += (f'; with its extension {m["ext"][0]:08X}-{m["ext"][1]:08X} (EXT: {m["ext_code"]} bytes of code there, '
                             f'the file {m["size"]} bytes)')
                elif ext:
                    hole += f'; {spare(m) - m["free"]} of them its extension {ext[0]:08X}-{ext[1]:08X} (EXT), unused'
                if m.get('room'): hole += f'; its last {m["room"]} bytes another file\'s or reserved'
                if m['module'] == 'X014' and m.get('room'): hole += " (Scenario 2's stage lists: banks_build.S2_X014_ROOM)"
                lines.append(f'{m["module"]}: {spare(m)} bytes spare (region {m["lo"]:08X}-{m["hi"]:08X}, code ends {m["end"]:08X}{hole})')
    lines.append(f'{secs / 60:.1f} min')
    return ok, lines


def pc_compile(root=None, pcdir=None, base_ref='main'):
    """(ok, lines): the PLATFORM_PC compile of the units this branch changed (3 Dec 2026; DECISIONS S5 a: one repo's game C for
    both platforms). SF3PC's tools/pc_check.py (read only, run as it is) with --changed-since the merge base with main, on the
    checkout fitcheck builds from; a failed unit is one line. Skipped when the SF3PC project or the script is missing."""
    root = root or ROOT
    if not pcdir:
        # a worktree outside SF3Sync (D:\SF3Sync\wt\..., Work\tmp\...\wt) finds no Work folder of its own: jobq sets SF3_WORK
        if not app_paths.WORK: return False, ['no Work folder (set SF3_WORK; jobq sets it for its jobs): the SF3PC check was not run']
        pcdir = os.path.normpath(os.path.join(app_paths.WORK, '..', 'SF3PC'))
    script = os.path.join(pcdir, 'tools', 'pc_check.py')
    if not os.path.isfile(script): return True, ['skipped (no SF3PC)']
    mb = subprocess.run(['git', '-C', root, 'merge-base', 'HEAD', base_ref], capture_output=True, text=True)
    base = mb.stdout.strip()
    if mb.returncode or not base: return False, ['no merge base with main: ' + (mb.stderr.strip() or 'empty')[:200]]
    out_dir = os.environ.get('SF3_PC_CHECK_OUT') or (r'D:\SF3Sync\pc_check' if os.path.isdir(r'D:\SF3Sync') else '')
    r = subprocess.run([sys.executable, '-I', script, '--src', root, '--changed-since', base, '--jobs', '2']
                       + (['--out', out_dir] if out_dir else []),
                       capture_output=True, text=True, timeout=2 * 3600)
    out = [ln.rstrip() for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]
    if r.returncode == 0: return True, [f'PLATFORM_PC compile of the units changed since {base[:8]}: ok'] + out[-1:]
    return False, out[:20] if r.returncode == 1 else [f'pc_check exit {r.returncode}'] + out[-5:]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('targets', nargs='*', default=[], help='S1 S2 ALL (default S1 S2 ALL)')
    ap.add_argument('--off', action='store_true')
    ap.add_argument('--template', default='', help='a catalog template for the targets instead of the Definitive family (base-edition, enhanced, ...)')
    ap.add_argument('--ident', action='store_true')
    # (7 Dec 2026) the default left P: (the owner: the HDD was loud): a fitcheck writes a full copy and its builds there
    # (13 Dec 2026, review) a folder per checkout: each run empties and copies <out>/<target>/<mode>, so two checkouts' runs at once
    # built each other's code
    mine = re.sub(r'[^A-Za-z0-9._-]+', '_', os.path.basename(ROOT)) + '_' + hashlib.sha1(os.path.normcase(os.path.abspath(ROOT)).encode()).hexdigest()[:6]
    out_default = os.environ.get('SF3_FITCHECK_OUT') or os.path.join(r'D:\SF3Sync\tmp\fitcheck' if os.path.isdir(r'D:\SF3Sync')
                                                                     else os.path.join(app_paths.WORK, 'tmp', 'fitcheck'), mine)
    ap.add_argument('--out', default=out_default)
    ap.add_argument('--parallel', type=int, default=2)
    ap.add_argument('--with', dest='with_', default='', help='switches added to the defaults (comma-separated)')
    ap.add_argument('--enable', default='', help='ITEM[,ITEM]: catalog items on beside the defaults (retail-debug-mode)')
    ap.add_argument('--developer', action='store_true', help="the plan as build.py --developer makes it: planned items (extended-spells, "
                    "spell-looks) can be --enable'd (18 Dec 2026, xsfit: without it they were left out of the plan unseen)")
    ap.add_argument('--target', choices=('none', 'cart', 'emulator'), help="the plan's target as build.py --target (the cartridge items need cart)")
    ap.add_argument('--scene', default='', help='DISC:NAME[,DISC:NAME]: scene files (X1S_RM23) built as well as the listed ones, with the --with / --enable '
                    'switches on (a file the list should have named: the proof the list is wrong; 8 Dec 2026)')
    ap.add_argument('--sync', action='store_true', help='ALL with the Synchronology (banks_build.py BANKS_SYNC=1: the catalog item '
                    'chronological-cut, on by default in the builder): its switch tables, cuts and split battles (the '
                    'continuation record in X007) laid out too')
    a = ap.parse_args(argv)
    a.enable = [i.strip() for i in a.enable.split(',') if i.strip()]
    a.targets = [t.upper() for t in a.targets] or ['S1', 'S2', 'ALL']
    a.with_ = [w.strip().upper() for w in a.with_.split(',') if w.strip()]
    a.scene = [x.strip().upper() for x in a.scene.split(',') if x.strip()]
    for t in a.targets:
        if t not in TEMPLATES: ap.error(f'{t}: one of {" ".join(TEMPLATES)}')
    if a.sync:                                       # (30 Nov 2026) the bank build's table rules, at once (b3_img stopped on one)
        import json
        tj = json.load(open(os.path.join(ROOT, 'data', 'sync', 'phase1_switches.json'), encoding='utf-8'))
        for sw in tj['switches'] + tj.get('retry', []):
            if sw.get('hold') and sw['target'] != 'resume':
                print(f'fitcheck: switch {sw["seq"] + 1}: "hold" needs the target "resume" (banks_build.sync_blocks), not "{sw["target"]}"')
                return 1
    t0 = time.time()
    results, pending = [], list(a.targets)
    running = []

    def work():
        while True:
            with lock:
                if not pending: return
                t = pending.pop(0)
            try: check_one(t, a, a.out, results)
            except Exception as ex:
                with lock: results.append((t, (False, [f'fitcheck itself failed: {ex!r}'])))
    # (3 Dec 2026) the PC compile runs beside the Saturn builds: once a branch, in the plain run only
    pcres = []
    def pcwork():
        try: pcres.append(pc_compile())
        except Exception as ex: pcres.append((False, [f'pc_compile itself failed: {ex!r}']))
    pcth = None
    if not a.enable and not a.sync and not a.template: pcth = threading.Thread(target=pcwork); pcth.start()
    ths = [threading.Thread(target=work) for _ in range(max(1, min(a.parallel, len(a.targets))))]
    for th in ths: th.start()
    for th in ths: th.join()
    # (2 Dec 2026) the narrow forms of the widened ids: a new site fails before a merge (narrow_lint.py, ~5 s; allowlist
    # tools/decomp/narrow_lint_allow.json; docs/WIDE_IDS.md "Before moving or widening anything")
    nl = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'narrow_lint.py')], cwd=ROOT,
                        capture_output=True, text=True)
    results.append(('narrow_lint', (nl.returncode == 0, [ln for ln in (nl.stdout + nl.stderr).splitlines() if ln.strip()][-3:])))
    if pcth:
        pcth.join()
        results.append(('pc_compile', pcres[0]))
    bad = False
    for name, (ok, lines) in sorted(results):
        print(f'fitcheck {name}: {"FIT" if ok else "DOES NOT FIT"}')
        for ln in lines: print('   ' + ln)
        bad |= not ok
    print(f'fitcheck {"FAILED" if bad else "passed"} in {(time.time() - t0) / 60:.1f} min ({" ".join(a.targets)}{" +off" if a.off else ""}'
          f'{" +ident" if a.ident else ""}{" +" + ",".join(a.enable) if a.enable else ""}{" +" + ",".join(a.with_) if a.with_ else ""})')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
