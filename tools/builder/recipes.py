"""How each preset is built: a preset manifest names its recipe ("recipe": "s3-reference"); this file says what the
recipe needs before it can start (check) and what it runs (run). A preset whose recipe isn't here shows as one the
builder can't make yet. Pass 1 has one recipe, the Reference image (decomp_image.py, unchanged).

Every finished image gets a build record beside its .cue: <name>.sf3sync.json (what was built, from which discs,
with which mods and settings). The Discs and Patch tabs read it to recognise the builder's own images.
"""
import os, re, sys, json, time, datetime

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


def s3_reference_run(job, plan, ctx):
    d = ctx['discs']['S3']
    cue = d.get('cue')
    if not cue: raise Failed('Your Scenario 3 image has no .cue file beside it; the build needs one.')
    out_dir, prefix = ctx['output_dir'], ctx['prefix']
    os.makedirs(out_dir, exist_ok=True)
    job.say(f'Building {plan["output_name"]} from {d.get("game")}.')
    job.say('This copies your disc and puts the rebuilt game\'s code into the copy. It can take a minute.')
    t = time.time()

    def progress(ln):                       # the tool's lines, in plain words (its own words stay in the tool output)
        m = re.match(r'S3 scene files: (\d+) relinked, (\d+) packed, (\d+) original .*modules: (\d+)', ln)
        if m:
            job.say(f'Rebuilt game ready: {int(m.group(1)) + int(m.group(2))} scene files and {m.group(4)} engine parts. '
                    'Writing the image...')
        m = re.match(r'(\d+) files \(.*?(\d+) replaced\)', ln)
        if m: job.say(f'Image written: {m.group(2)} of its {m.group(1)} files replaced by the rebuilt ones.')
    rc = job.run([sys.executable, '-I', os.path.join(HERE, 'run_decomp_image.py'), '--s3-cue', cue, '--out', prefix],
                 cwd=app_paths.REPO, on_line=progress)
    if rc: raise Failed('The build stopped with an error. The lines above say where.')
    if not os.path.isfile(prefix + '.cue'): raise Failed('The build ended but no image was written.')
    write_record(prefix, plan, ctx)
    job.result = {'image': prefix + '.cue', 'folder': out_dir, 'seconds': round(time.time() - t)}
    job.say(f'Done in {round(time.time() - t)} seconds: {os.path.basename(prefix)}.cue', 'ok')


RECIPES = {
    's3-reference': {'check': s3_reference_check, 'run': s3_reference_run, 'info': s3_reference_info},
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
