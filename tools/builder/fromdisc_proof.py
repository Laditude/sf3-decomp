"""The from-disc proof: a build that may read nothing but the player's discs and the repository (25 Nov 2026).

    python -I tools/builder/fromdisc_proof.py build  MODE TEMPLATE NAME [--root DIR]
    python -I tools/builder/fromdisc_proof.py quick  [--root DIR] [--mode deny|log] [--steps port,data,effects]

Both run under a Python whose audit hook (tools/builder/trace_site.py, installed as the sitecustomize of a venv made in
ROOT/tvenv, so every `python -I` child of the build inherits it) refuses (deny) or lists (log) every open under the
project's folders (Work, SF3Sync beside the repository, Discs, Translator, Emulators) except ROOT, the repository this
runs from and the four discs the run names. A tool that reads a developer's working file instead of making it from the
disc then stops (deny) where it reads it, or ends with a list of every such read (log).

build:  the builder (build.py TEMPLATE) with its own data folder and an empty SF3_WORK.
          MODE fromdisc: the allow-list above, plus the owner's own inputs the builder's settings name (the Earth icon's
          Negate tile, only when SF3_EARTH_TILE is given: O98; by default both modes use earth_icon.py's S3 Mithril stand-in); MODE copies: the project's Work folder as the
          baseline (SF3_WORK_COPIES=1).
          The image goes to ROOT/img_<NAME>/, the trace to ROOT/trace_<NAME>.log. About 15 min.
quick:  only the build's input-reading steps, each on its own, in a few minutes: the port of Scenario 1 and 2
          (port_for_banks.py), the data tables (tools/data/extract.py) and the effect block step (effects.py build + image of
          E34, as banks_build.extra_files runs it). The output is ROOT/quick/; the trace ROOT/trace_quick.log.
          Exit 0 when no step failed and the trace holds no read.
The discs: SF3_PROOF_DISCS (JSON {"S1": bin, ...}) or the project's SF3Sync/*.bin set the tools use."""
import os, sys, json, subprocess, shutil, time, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
DISCS = {'S1': 'MK-81383_V1.001', 'S2': 'GS-9188_V2.000', 'S3': 'GS-9203_V1.001', 'PD': '6106979_V1.000'}


def project_root():
    """the folder holding Work and SF3Sync (the repository is in SF3Sync, or a worktree under Work/tmp)"""
    d = REPO
    while True:
        if os.path.isdir(os.path.join(d, 'Work')) and os.path.isdir(os.path.join(d, 'SF3Sync')): return d
        up = os.path.dirname(d)
        if up == d: sys.exit('the project folder (holding Work and SF3Sync) was not found above ' + REPO)
        d = up


def discs(P):
    if os.environ.get('SF3_PROOF_DISCS'): return json.loads(os.environ['SF3_PROOF_DISCS'])
    return {k: os.path.join(P, 'SF3Sync', v + '.bin') for k, v in DISCS.items()}


def venv(root):
    """ROOT/tvenv: a venv whose sitecustomize is trace_site.py (made once)"""
    v = os.path.join(root, 'tvenv')
    py = os.path.join(v, 'Scripts', 'python.exe')
    if not os.path.isfile(py):
        subprocess.check_call([sys.executable, '-I', '-m', 'venv', '--without-pip', v])
    shutil.copyfile(os.path.join(HERE, 'trace_site.py'), os.path.join(v, 'Lib', 'site-packages', 'sitecustomize.py'))
    return py


def trace_env(P, root, given, log, mode, extra_allow=()):
    n = lambda *a: os.path.join(P, *a).replace('\\', '/')
    allow = [root + '/', REPO + '/'] + list(extra_allow)
    for p in given.values(): allow += [p, os.path.splitext(p)[0] + '.cue']
    return {'SF3_TRACE': log, 'SF3_TRACE_MODE': mode,
            'SF3_TRACE_DENY': '|'.join(n(d) + '/' for d in ('Work', 'SF3Sync', 'Discs', 'Translator', 'Emulators')),
            'SF3_TRACE_ALLOW': '|'.join(a.replace('\\', '/') for a in allow)}


def read_trace(log):
    return sorted({ln.split('\t', 1)[1].strip() for ln in open(log, encoding='utf-8')}) if os.path.isfile(log) else []


def do_build(a):
    P, root = project_root(), os.path.abspath(a.root)
    given = discs(P)
    out, data = os.path.join(root, 'img_' + a.name), os.path.join(root, 'data_' + a.name)
    env = dict(os.environ, SF3SYNC_BUILDER_DATA=data, TMP=os.path.join(root, 'tmp'), TEMP=os.path.join(root, 'tmp'),
               TMPDIR=os.path.join(root, 'tmp'))
    os.makedirs(env['TMP'], exist_ok=True)
    py = sys.executable
    if a.mode == 'copies':
        env.update(SF3_WORK_COPIES='1', SF3_WORK=os.path.join(P, 'Work'))
    else:
        hidden = os.path.join(root, 'hidden_work')
        os.makedirs(hidden, exist_ok=True)
        extra = [hidden]
        # (26 Nov 2026, O98) the owner's inputs besides the discs, given as the builder's settings give them: the Negate
        # tile of the Earth icon (tools/text/earth_icon.py; the copies build finds it in Work/reference/user_art, and
        # without it every text bank lacks the icon, 192 bytes, and 1ST.BIN's text-bank words differ)
        tile = os.environ.get('SF3_EARTH_TILE')         # (13 Dec 2026) only when given: by default both modes use the C1 stand-in
        if tile and os.path.isfile(tile):
            env['SF3_EARTH_TILE'] = tile; extra.append(tile.replace('\\', '/'))
        env.update(SF3_WORK=hidden, **trace_env(P, root, given, os.path.join(root, 'trace_%s.log' % a.name), a.trace_mode, extra))
        env.pop('SF3_DISCS', None)
        py = venv(root)
    shutil.rmtree(data, ignore_errors=True)
    cmd = [py, '-I', os.path.join(REPO, 'tools', 'builder', 'build.py'), a.template, '--out', out, '--replace', '--force']
    for k, p in given.items(): cmd += ['--disc', '%s=%s' % (k, p)]
    print(' '.join(cmd), flush=True)
    rc = subprocess.call(cmd, env=env, cwd=REPO)
    if a.mode != 'copies':
        hits = read_trace(env['SF3_TRACE'])
        for h in hits: print('HIDDEN READ', h)
        if hits and not rc: rc = 2
    return rc


def do_quick(a):
    P, root = project_root(), os.path.abspath(a.root)
    given = discs(P)
    q = os.path.join(root, 'quick')
    shutil.rmtree(q, ignore_errors=True)
    os.makedirs(q)
    log = os.path.join(root, 'trace_quick.log')
    if os.path.isfile(log): os.remove(log)
    work = os.path.join(q, 'work')
    os.makedirs(work)
    env = dict(os.environ, SF3_WORK=work, SF3_DISCS=json.dumps(given), TMP=q, TEMP=q, TMPDIR=q,
               **trace_env(P, root, given, log, a.mode))
    py = venv(root)
    py_args = [py, '-I']
    tool = lambda *p: os.path.join(REPO, 'tools', *p)
    steps = {
        'port': [(py_args + [tool('port', 'port_for_banks.py'), work, s], {}) for s in ('S1', 'S2')],
        'data': [(py_args + [tool('data', 'extract.py'), '--discs', 'S1,S2,S3,PD', '--out', os.path.join(work, 'data')], {})],
        # as banks_build.extra_files runs them (EFFECT_OUT is the step's own folder, nothing is written into SF3_WORK)
        'effects': [(py_args + [tool('decomp', 'effects.py'), 'build', 'E34'], {'EFFECT_OUT': os.path.join(q, 'effect')}),
                    (py_args + [tool('decomp', 'effects.py'), 'image', '--out', os.path.join(q, 'effect', 'EFFECT.BIN'), 'E34'],
                     {'EFFECT_OUT': os.path.join(q, 'effect')})],
    }
    bad = []
    for name in a.steps.split(','):
        t = time.time()
        for cmd, ex in steps[name]:
            r = subprocess.run(cmd, env=dict(env, **ex), cwd=REPO, capture_output=True, text=True)
            if r.returncode:
                bad.append(name)
                print('FAILED %s: %s' % (name, ' '.join(os.path.basename(c) for c in cmd[2:])))
                print('\n'.join((r.stdout + r.stderr).strip().splitlines()[-6:]))
                break
        else:
            print('ok   %-8s %4.0f s' % (name, time.time() - t))
    hits = read_trace(log)
    for h in hits: print('HIDDEN READ', h)
    print('quick check: %s' % ('clean' if not bad and not hits else 'a step failed' if bad else 'hidden reads'))
    return 1 if bad or hits else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='op', required=True)
    b = sub.add_parser('build')
    b.add_argument('mode', choices=['fromdisc', 'copies']); b.add_argument('template'); b.add_argument('name')
    b.add_argument('--trace-mode', default='deny', choices=['deny', 'log'])
    q = sub.add_parser('quick')
    q.add_argument('--mode', default='deny', choices=['deny', 'log'])
    q.add_argument('--steps', default='effects,port,data')
    for p in (b, q): p.add_argument('--root', default=os.path.join(project_root(), 'Work', 'tmp', 'fromdisc_proof'))
    a = ap.parse_args()
    sys.exit(do_build(a) if a.op == 'build' else do_quick(a))


if __name__ == '__main__':
    main()
