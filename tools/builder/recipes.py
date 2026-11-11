"""How each preset is built: a preset manifest names its recipe ("recipe": "s3-reference"); this file says what the
recipe needs before it can start (check) and what it runs (run). A preset whose recipe isn't here shows as one the
builder can't make yet. Pass 1 has one recipe, the Reference image (decomp_image.py, unchanged).

Every finished image gets a build record beside its .cue: <name>.sf3sync.json (what was built, from which discs,
with which mods and settings). The Discs and Patch tabs read it to recognise the builder's own images.

Build options (decomp/include/options.h; a mod's manifest names them in "options"): the engine modules whose C tests
an option are rebuilt with the chosen ones on (tools/decomp/build_modules.py --pack --pack-keep --profile), into
<output folder>/build_work/<image name>/modules; the other modules are the project's packed builds, copied beside
them into .../merged with the rebuilt ones over them (manifest.json kept consistent), and decomp_image.py reads that
folder (--modules). With no option chosen the plain Reference build runs, as before. The scene C uses no option today
(checked when a build starts: a scene file naming one would stop the build).
"""
import os, re, sys, json, time, shutil, datetime

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths
from jobs import Failed

RECORD_EXT = '.sf3sync.json'


def _work(*p):
    return os.path.join(app_paths.WORK, *p) if app_paths.WORK else None


def _when(path):
    return datetime.datetime.fromtimestamp(os.path.getmtime(path)).strftime('%d %b %Y %H:%M').lstrip('0')


# ---------------------------------------------------------------------------------------------------------------
# s3-reference: Scenario 3 on the rebuilt engine, every option off. The engine modules and scene files are the ones
# the project last compiled (Work/decomp_build/S3), which have no options on; decomp_image.py puts them on a copy of
# the player's Scenario 3 image.

def s3_reference_parts():
    """[(label, path, ok)] of what the Reference build reads besides the disc"""
    if not app_paths.REPO or not app_paths.WORK: return []
    man = _work('decomp_build', 'S3', 'modules_packed', 'manifest.json')
    scenes = _work('decomp_build', 'S3', 'scenes')
    n = len([f for f in os.listdir(scenes) if f.upper().startswith('X1') and f.upper().endswith('.BIN')]) if os.path.isdir(scenes) else 0
    tool = app_paths.repo_path('tools', 'decomp', 'decomp_image.py')
    return [('The rebuilt engine', man, os.path.isfile(man)),
            ('The rebuilt scenes', scenes, n > 0),
            ('The image tool', tool, os.path.isfile(tool))]


def s3_reference_check(plan):
    if not app_paths.REPO:
        return ['This copy of the builder can\'t build images yet: it needs the SF3Sync project folder.']
    out = []
    for label, path, ok in s3_reference_parts():
        if not ok: out.append(f'{label} hasn\'t been compiled on this computer yet.')
    return out


def s3_reference_info():
    """facts the Build tab shows under the summary"""
    out = []
    for label, path, ok in s3_reference_parts():
        if label == 'The image tool': continue
        out.append({'label': label, 'text': f'compiled {_when(path)}' if ok else 'not compiled yet', 'ok': ok})
    return out


def option_modules(options):
    """{module: [options]} of the engine modules whose C (decomp/s3/<module>.c) tests one of OPTIONS; Failed when
    other C (a scene file) names one: that build isn't supported yet"""
    out, root = {}, app_paths.repo_path('decomp')
    for d, _, files in os.walk(root):
        for f in sorted(files):
            if not f.endswith('.c'): continue
            path = os.path.join(d, f)
            txt = open(path, encoding='utf-8', errors='replace').read()
            hit = [o for o in options if re.search('(?<![A-Za-z0-9_])OPT_' + re.escape(o) + '(?![A-Za-z0-9_])', txt)]
            if not hit: continue
            if os.path.dirname(path) == os.path.join(root, 's3') and re.fullmatch(r'(x\d+|1st)\.c', f):
                out.setdefault(f[:-2].upper(), []).extend(hit)
            else:
                raise Failed(f'The option {hit[0]} is used by {f}, which this builder doesn\'t rebuild for options yet.')
    for o in options:
        if not any(o in v for v in out.values()):
            raise Failed(f'The option {o} changes no engine part this builder knows how to rebuild.')
    return out


def build_with_options(job, options, work):
    """rebuilds the modules the OPTIONS touch and merges them over the project's packed ones; returns the merged
    folder (decomp_image.py --modules)"""
    mods = option_modules(options)
    packed = _work('decomp_build', 'S3', 'modules_packed')
    rebuilt, merged = os.path.join(work, 'modules'), os.path.join(work, 'merged')
    for d in (rebuilt, merged):
        if os.path.isdir(d): shutil.rmtree(d)
        os.makedirs(d)
    profile = os.path.join(work, 'options.txt')
    with open(profile, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# the options of this build (decomp/include/options.h)\n' + ''.join(o + '\n' for o in sorted(options)))
    job.say(f'Rebuilding {len(mods)} engine part{"s" if len(mods) != 1 else ""} with {len(options)} change'
            f'{"s" if len(options) != 1 else ""} on ({", ".join(sorted(mods))}). This takes a few minutes.')
    rc = job.run([sys.executable, '-I', app_paths.repo_path('tools', 'decomp', 'build_modules.py'), '--pack', '--pack-keep',
                  '--profile', profile, '--out', rebuilt] + sorted(mods), cwd=app_paths.REPO,
                 on_line=lambda ln: job.say(f'{ln.split(":")[0]} rebuilt.') if re.match(r'X\w+: built', ln) or ln.startswith('1ST: built') else None)
    if rc: raise Failed('Rebuilding the engine parts stopped with an error. The lines above say where.')
    man = json.load(open(os.path.join(packed, 'manifest.json')))
    new = {m['module']: m for m in json.load(open(os.path.join(rebuilt, 'manifest.json')))}
    for f in os.listdir(packed):
        if f == 'manifest.json': continue
        mod = f.split('.')[0]                       # X013.BIN, X013.BIN.txt: the rebuilt module's own files
        src = os.path.join(rebuilt if mod in new else packed, f)
        if not os.path.exists(src): continue
        dst = os.path.join(merged, f)
        try: os.link(src, dst)
        except OSError: shutil.copy2(src, dst)
    json.dump([new.get(m['module'], m) for m in man], open(os.path.join(merged, 'manifest.json'), 'w'), indent=1)
    return merged


def s3_reference_run(job, plan, ctx):
    d = ctx['discs']['S3']
    cue = d.get('cue')
    if not cue: raise Failed('Your Scenario 3 image has no .cue file beside it; the build needs one.')
    out_dir, prefix = ctx['output_dir'], ctx['prefix']
    os.makedirs(out_dir, exist_ok=True)
    job.say(f'Building {plan["output_name"]} from {d.get("game")}.')
    job.say('This copies your disc and puts the rebuilt game\'s code into the copy. It can take a minute.')
    t = time.time()
    extra = []
    if plan.get('options'):
        work = os.path.join(out_dir, 'build_work', os.path.basename(prefix))
        extra = ['--modules', build_with_options(job, plan['options'], work)]

    def progress(ln):                       # the tool's lines, in plain words (its own words stay in the tool output)
        m = re.match(r'S3 scene files: (\d+) relinked, (\d+) packed, (\d+) original .*modules: (\d+)', ln)
        if m:
            job.say(f'Rebuilt game ready: {int(m.group(1)) + int(m.group(2))} scene files and {m.group(4)} engine parts. '
                    'Writing the image...')
        m = re.match(r'(\d+) files \(.*?(\d+) replaced\)', ln)
        if m: job.say(f'Image written: {m.group(2)} of its {m.group(1)} files replaced by the rebuilt ones.')
    rc = job.run([sys.executable, '-I', os.path.join(HERE, 'run_decomp_image.py'), '--s3-cue', cue, '--out', prefix] + extra,
                 cwd=app_paths.REPO, on_line=progress)
    if rc: raise Failed('The build stopped with an error. The lines above say where.')
    if not os.path.isfile(prefix + '.cue'): raise Failed('The build ended but no image was written.')
    write_record(prefix, plan, ctx)
    job.result = {'image': prefix + '.cue', 'folder': out_dir, 'seconds': round(time.time() - t)}
    job.say(f'Done in {round(time.time() - t)} seconds: {os.path.basename(prefix)}.cue', 'ok')


def complete_s3_check(plan):
    out = s3_reference_check(plan)
    if out: return out
    import catalog
    cat = catalog.load()
    for i in plan.get('on', []):
        m = cat.items.get(i)
        if m and m['kind'] == 'mod' and not m['options']:
            out.append(m['name'] + ' can' + chr(39) + 't be built into this edition yet: this builder only applies the engine options.')
    return out


RECIPES = {
    's3-reference': {'check': s3_reference_check, 'run': s3_reference_run, 'info': s3_reference_info},
    # Complete: Scenario 3 (its manifest is "planned" until the other changes can be built): the engine options only
    'complete-s3': {'check': complete_s3_check, 'run': s3_reference_run, 'info': s3_reference_info},
}


def checks():
    return {k: r['check'] for k, r in RECIPES.items()}


def info(name):
    r = RECIPES.get(name)
    return r['info']() if r and 'info' in r else []


def write_record(prefix, plan, ctx):
    cat = ctx['catalog']
    rec = {'format': 1, 'builder': app_paths.VERSION, 'built': datetime.datetime.now().isoformat(timespec='seconds'),
           'image': os.path.basename(prefix) + '.cue', 'preset': plan['preset'],
           'preset_name': cat.items[plan['preset']]['name'], 'target': plan.get('target'), 'mods': plan['on'],
           'options': plan['options'],
           'settings': plan['settings'],
           'discs': {s: {k: d.get(k) for k in ('product', 'version', 'title', 'translated', 'translation_version')}
                     for s, d in ctx['discs'].items() if s in [x['slot'] for x in plan['discs']]}}
    with open(prefix + RECORD_EXT, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(rec, f, indent=1)


def builds(folder):
    """the build records in FOLDER: [{record..., path, image_ok}] newest first"""
    out = []
    if not folder or not os.path.isdir(folder): return out
    for f in os.listdir(folder):
        if not f.endswith(RECORD_EXT): continue
        p = os.path.join(folder, f)
        try: r = json.load(open(p, encoding='utf-8'))
        except (OSError, ValueError): continue
        r['path'] = p
        r['image_path'] = os.path.join(folder, r.get('image', ''))
        r['image_ok'] = os.path.isfile(r['image_path'])
        out.append(r)
    return sorted(out, key=lambda r: r.get('built', ''), reverse=True)
