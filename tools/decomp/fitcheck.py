"""Does the engine still fit? (25 Nov 2026, O73.) The scenario builds' engine pieces compiled and laid out, no image: run it
before merging any C or text change, instead of finding out 20 minutes into an image build.

    python -I tools/decomp/fitcheck.py [S1 S2 ALL ...] [--off] [--ident] [--out DIR] [--parallel N]
    python -I tools/builder/build.py fitcheck [the same]

For each target (S1 S2 and ALL, the all-in-one; the PD Standalone's engine has no room reservations: not covered) with its template's default switches (the Definitive preset:
`definitive-s1`, `definitive-s2`, `definitive`, as build.py chooses them): banks_build.py's copy, layer,
`new modules` (the packed engine, no switch), `new modules --opt` (the switches on) and `relink` (every module laid out
with room for what follows its code: BANK_ITEM_TEXT_AT's hole in X003, X007's and X013's room, X002's rows ...). One line a
module that is over: unit, bytes over, the limit address; then the tightest modules' spare bytes (always X003's). Exit
code 1 when a module doesn't fit. The builds are the image build's own (the builder's analysis cache, SF3_BUILD_JOBS
workers), in DIR/<target>/ (default Work/tmp/fitcheck); the S3 scene files, the banks step and the image are not part of it.
  --off    also the target's relink with no switch on (the scenario layer's own changes only)
  --ident  also the switches-off packed modules' hashes against the nightly's ident baseline (Work/nightly/baseline/ident.json):
           a parity break shows now, not the next night
  --parallel N   targets at a time (default 2; each compiles in SF3_BUILD_JOBS workers)
  --with A,B     switches added to the template's defaults (a switch off by default, e.g. a Tweak, checked for room)
  --enable ITEM[,ITEM]   catalog items on beside the template's defaults (x018room, 25 Nov 2026: `--enable retail-debug-mode`,
           the Tweak that keeps the debug code: DEBUG_PAD1 on, STRIP_DEBUG off; O83). Unlike --with, an item's plan can
           also turn a default switch off
A module with an extension (relink_modules.EXT: X018) shows its region's spare bytes and the extension's, used or not.
"""
import os, sys, re, json, time, hashlib, argparse, subprocess, threading
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
if HERE not in sys.path: sys.path.insert(0, HERE)
import app_paths

TEMPLATES = {'S1': ('definitive-s1', 'S1'), 'S2': ('definitive-s2', 'S2'), 'ALL': ('definitive', 'S1')}
NEAR = 300                                           # a module with fewer bytes spare is listed
lock = threading.Lock()


def plan_switches(template, enable=()):
    import server
    s = app_paths.load_settings()
    cat = server.get_catalog()
    tm = cat.items.get(template) or {}
    bad = [i for i in enable if i not in cat.items]
    if bad: sys.exit(f'--enable: no such catalog item {bad}')
    plan = server.make_plan({'template': template, 'enabled': list(dict.fromkeys(list(tm.get('defaults') or []) + list(enable))),
                             'disabled': []}, s)
    if plan.get('template') != template: sys.exit(f'{template}: no such template')
    return list(plan['switches'])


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


def check_one(target, a, out, results):
    template, scen = TEMPLATES[target]
    names = [('on', sorted(set(plan_switches(template, a.enable)) | set(a.with_)))] + ([('off', [])] if a.off else [])
    base = os.path.join(out, target)
    os.makedirs(base, exist_ok=True)
    for mode, sw in names:
        t0 = time.time()
        d = os.path.join(base, mode)
        banks, copy, tmp = (os.path.join(d, n) for n in ('banks', 'copy', 'tmp'))
        os.makedirs(tmp, exist_ok=True)
        log = os.path.join(d, 'log.txt')
        open(log, 'wb').close()
        env = dict(os.environ, SF3_WORK=app_paths.WORK, BANKS_DIR=banks, BANKS_NEW=copy, BANKS_REF=ROOT, BANKS_COPY_DIRS='tools,emu',
                   BANKS_TMP=tmp, TMP=tmp, TEMP=tmp, TMPDIR=tmp, BANKS_CACHE=os.path.join(app_paths.DATA_DIR, 'banks_cache', 'analysis'))
        tool = [sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'banks_build.py')]
        every = ['--scenario', scen, '--switches', ','.join(sw)]
        eall = dict(env, BANKS_ALL='1') if target == 'ALL' else env
        steps = [(['copy'] + every, env)]
        steps += [(['layer', '--scenario', s, '--switches', ','.join(sw)], env) for s in (['S1'] if scen == 'S1' else ['S1', scen])]
        if target == 'ALL': steps += [(['layer'] + every, eall)]
        steps += [(['new', 'modules'] + every, eall), (['new', 'modules', '--opt'] + every, eall), (['relink'] + every, eall)]
        bad = None
        for args, e in steps:
            if run(tool + args, e, log):
                bad = ' '.join(args[:3])
                break
            if args[:2] == ['new', 'modules'] and len(args) == 2 + len(every) and a.ident and mode == 'on' and target == (a.targets[0]):
                ident(os.path.join(banks, 'new', 'modules'), results, target)
        secs = time.time() - t0
        rep = report(target, mode, banks, log, bad, secs)
        with lock:
            results.append((target + ('' if mode == 'on' else ' (switches off)'), rep))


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
    if bad and not over and ok:
        lines.append(f'step `{bad}` failed (see {log})'); ok = False
    if os.path.isfile(mf) and not bad:
        import relink_modules
        man = json.load(open(mf))
        # (x018room) an extension the module didn't need is spare room too: the relink takes it when the region is full
        exts = relink_modules.EXT
        spare = lambda m: m['free'] + (0 if m.get('ext') or m['module'] not in exts else exts[m['module']][1] - exts[m['module']][0])
        for m in sorted(man, key=spare):
            if m['module'] in ('X003', 'X018') or spare(m) < NEAR:
                hole = f', items\' text hole {m["hole"][0]:08X}+{m["hole"][1]}' if m.get('hole') else ''
                ext = exts.get(m['module'])
                if m.get('ext'):
                    hole += (f'; with its extension {m["ext"][0]:08X}-{m["ext"][1]:08X} (EXT: {m["ext_code"]} bytes of code there, '
                             f'the file {m["size"]} bytes)')
                elif ext:
                    hole += f'; {spare(m) - m["free"]} of them its extension {ext[0]:08X}-{ext[1]:08X} (EXT), unused'
                lines.append(f'{m["module"]}: {spare(m)} bytes spare (region {m["lo"]:08X}-{m["hi"]:08X}, code ends {m["end"]:08X}{hole})')
    lines.append(f'{secs / 60:.1f} min')
    return ok, lines


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('targets', nargs='*', default=[], help='S1 S2 ALL (default S1 S2 ALL)')
    ap.add_argument('--off', action='store_true')
    ap.add_argument('--ident', action='store_true')
    ap.add_argument('--out', default=os.path.join(app_paths.WORK, 'tmp', 'fitcheck'))
    ap.add_argument('--parallel', type=int, default=2)
    ap.add_argument('--with', dest='with_', default='', help='switches added to the defaults (comma-separated)')
    ap.add_argument('--enable', default='', help='ITEM[,ITEM]: catalog items on beside the defaults (retail-debug-mode)')
    a = ap.parse_args(argv)
    a.enable = [i.strip() for i in a.enable.split(',') if i.strip()]
    a.targets = [t.upper() for t in a.targets] or ['S1', 'S2', 'ALL']
    a.with_ = [w.strip().upper() for w in a.with_.split(',') if w.strip()]
    for t in a.targets:
        if t not in TEMPLATES: ap.error(f'{t}: one of {" ".join(TEMPLATES)}')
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
    ths = [threading.Thread(target=work) for _ in range(max(1, min(a.parallel, len(a.targets))))]
    for th in ths: th.start()
    for th in ths: th.join()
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
