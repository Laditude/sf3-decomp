"""The check-only run of a Definitive build (30 Nov 2026, SF3PC request 43): `build.py definitive --check`.

It takes the same arguments as a build (--disc, --enable, --disable, --setting) and makes no image. It runs the checks that
the build would stop at after minutes, in the order of their cost, and ends with the problems in plain words (exit code 1)
or with none (exit code 0):

    always     the plan: the discs given and recognised, the mods' own requirements; the free room on the drives
               the build writes to; the room of X003 for the scenarios' own items' text (tools/decomp/banks_check.py:
               the build's own function, seconds)
    tables     the tables the specials block reads (items, specials, classes ...) read from the discs and merged
               (tools/data/extract.py --tables: the build's data merge on those, the same rows, seconds; the whole
               merge is minutes) and the Extended specials block made from them (the build's own
               tools/data/specials_block.py: request 42's stop, "carry other specials"); with the work folder of an
               earlier run for the same discs (workdisc.existing) its tables are read instead.
    the port   not checked, unless the work folder is there (the port is the build's first ten minutes: extracting the
               discs, converting the scenes and maps, the text banks): the text banks' 64 KB (request 40), the maps'
               and sprites' loads (map_check, sprite_check), the directory table's room. A work folder made by an earlier
               run holds a port that passed them (the port stops at the first one that fails), so with one these are
               passed; --with-port makes it (workdisc.prepare, as a build does) and keeps it for the build.
    not here   everything that needs the engine compiled: the engine modules' and scene files' rooms (fitcheck, the
               relink), the image's size. Those depend on the mods chosen, not on the discs; the project's own
               `build.py fitcheck` and its release gates cover them.
"""
import os, sys, json, shutil, time, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths, recipes, workdisc, wording
from jobs import Failed


def _env(given, work):
    return {'SF3_WORK': work, 'SF3_DISCS': json.dumps(given), 'SF3_NO_DEV_DISCS': os.environ.get('SF3_NO_DEV_DISCS', '')}


# the tables the checks read (tools/data/extract.py --tables: the merge of these is the full run's rows, seconds instead of minutes)
CHECK_TABLES = ('items,specials,special_effects,special_chance,effect_types,character_classes,characters,classes,spells,'
                'weapon_types')


def run(job, plan, ctx, with_port=False):
    """the checks; raises Failed with the problems (one line each) when any failed. CTX as the recipes' (discs, output_dir)"""
    problems, skipped, t0 = [], [], time.time()
    given = recipes.linked_discs(ctx['discs'])
    switches = list(plan.get('switches') or [])
    scens = ('S1', 'S2') if plan.get('recipe') == 'definitive' else (recipes.BANK_SCENARIOS.get(plan.get('recipe')),)
    job.say(wording.t('msg.check.start', discs=', '.join(f'{s} {ctx["discs"][s].get("game")}' for s in sorted(given))))
    # the discs
    for s in ('S3',) + tuple(x for x in scens if x):
        if s not in given: problems.append(wording.t('msg.build.banks.disc_missing', disc=wording.t('slot.' + s)))
    if problems:
        raise Failed('\n'.join(problems))                    # nothing else can be read without the discs
    # the room of the drives
    try:
        recipes.space_check(job, [ctx['output_dir'], app_paths.DATA_DIR, os.environ.get('TMP') or ctx['output_dir']], ctx['discs'])
    except Failed as e:
        problems.append(str(e))
    # X003's room for the scenarios' own items' text (the discs alone)
    py = [sys.executable, '-I']
    scratch = os.path.join(ctx['output_dir'], 'check_work')
    if os.path.isdir(scratch): shutil.rmtree(scratch)
    os.makedirs(scratch)
    seen = []
    rc = job.run(py + [app_paths.repo_path('tools', 'decomp', 'banks_check.py')], cwd=app_paths.REPO,
                 env=_env(given, scratch), on_line=seen.append)
    for ln in seen:
        if ln.startswith('problem:'): problems.append(ln[len('problem:'):].strip())
    if rc and not any(ln.startswith('problem:') for ln in seen): problems.append(wording.t('msg.check.tool_failed', tool='banks_check'))
    # the port: made by an earlier run for these discs?
    wk = None if workdisc.use_work_copies() else workdisc.existing('ALL', given)
    if wk:
        job.say(wording.t('msg.check.ported', folder=wk))
    elif with_port:
        tmp = os.path.join(scratch, 'tmp')
        os.makedirs(tmp)
        wk, _ = workdisc.prepare(job, 'ALL', given, tmp)
        job.say(wording.t('msg.check.ported_now'))
    else:
        skipped.append(wording.t('msg.check.skipped_port'))
    # the tables and the specials block
    spbk = 'EXTENDED_SPECIALS' in {recipes.sw_name(o) for o in switches}
    data = os.path.join(wk, 'data') if wk and os.path.isdir(os.path.join(wk, 'data', 'merged')) else None
    if not data:
        data = os.path.join(scratch, 'data')
        job.say(wording.t('msg.check.tables'))
        tags = ','.join(s for s in workdisc.SLOTS if given.get(s))
        # (its own report is long, and the merge's checks of the other tables' columns say "no entry" with them missing: the
        # lines go to a file, shown only when the step fails)
        cmd = py + [app_paths.repo_path('tools', 'data', 'extract.py'), '--discs', tags, '--tables', CHECK_TABLES, '--out', data]
        r = subprocess.run(cmd, cwd=app_paths.REPO, env=dict(os.environ, **_env(given, scratch), PYTHONIOENCODING='utf-8'),
                           capture_output=True, text=True, encoding='utf-8', errors='replace', stdin=subprocess.DEVNULL)
        if r.returncode:
            for ln in (r.stdout + r.stderr).splitlines()[-12:]: job.say(ln, 'out')
            data = None
            problems.append(wording.t('msg.check.tables_failed'))
    if data and spbk:
        job.say(wording.t('msg.check.specials'))
        out = os.path.join(scratch, 'spbk.bin')
        seen = []
        wkdir = os.path.dirname(data)
        cmd = py + [app_paths.repo_path('tools', 'data', 'specials_block.py'), out, '--names', 'discs', '--step',
                    str(recipes.specials_step(switches))] + [f'--disc={s}={p}' for s, p in sorted(given.items())]
        rc = job.run(cmd, cwd=app_paths.REPO, env=_env(given, wkdir), on_line=seen.append)
        probs = [ln[len('problem:'):].strip() for ln in seen if ln.startswith('problem:')]
        problems += [wording.t('msg.check.specials_problem', why=p) for p in probs]
        if rc and not probs: problems.append(wording.t('msg.check.tool_failed', tool='specials_block'))
    shutil.rmtree(scratch, ignore_errors=True)
    for s in skipped: job.say(s, 'out')
    secs = round(time.time() - t0)
    if problems:
        job.say(wording.t('msg.check.found', count=len(problems), seconds=secs), 'bad')
        raise Failed('\n'.join(problems))
    job.result = {'problems': [], 'skipped': skipped, 'seconds': secs}
    job.say(wording.t('msg.check.none', seconds=secs, skipped=len(skipped)), 'ok')
