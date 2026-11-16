"""How each template is built: a template manifest names its recipe ("recipe": "s3-base"); this file says what the
recipe needs before it can start (check) and what it runs (run). A template whose recipe isn't here shows as one the
builder can't make yet. Pass 1 has one recipe, the Base image (decomp_image.py, unchanged; "s3-reference" is its old name).

Every finished image gets a build record beside its .cue: <name>.sf3sync.json (what was built, from which discs,
with which mods and settings). The Discs and Patch tabs read it to recognise the builder's own images.

Build switches (decomp/include/options.h, the OPT_ macros; a mod's manifest names them in "switches", once "options";
tools/decomp/option_index.py says which C tests each). The engine modules whose C tests a switch are rebuilt with the
chosen ones on (tools/decomp/build_modules.py --pack --pack-keep --preset, a preset file listing the switches) into <output folder>/build_work/<image name>/modules; the
others are the project's packed builds, copied beside them into .../merged with the rebuilt ones over them
(manifest.json kept consistent), and decomp_image.py reads that folder (--modules). The scene files whose C tests an
switch (13 Nov 2026) are rebuilt per disc (tools/decomp/scenes.py build, SCENES_PACK=1, HYBRID_EXTRA_CFLAGS from the
choices) into .../scenes_<disc>, kept in Work/builder/scene_cache by (the file's C, the switches it tests that are on,
the headers and libraries, the original) so the next build with the same choices reuses them, and decomp_image.py lays
them over its scene set (--scenes). A rebuilt scene file must keep every function in C, or the build stops naming the
switch and the file. With no switch chosen the plain Base build runs, as before.
With the Extended specials list (switch EXTENDED_SPECIALS, 16 Nov 2026) the image also carries the specials block,
_SPBK.BIN (tools/data/specials_block.py, the names from the player's discs), added after the disc's own files
(decomp_image.py --add; file 1186 on Scenario 3), and the engine modules are built with its id (-DSPEC_BLOCK_FILE), which
x002_main loads at each start; the build checks that the image gave the block that id.
"""
import os, re, sys, json, time, shutil, datetime

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths
import wording
from jobs import Failed

RECORD_EXT = '.sf3sync.json'


def _work(*p):
    return os.path.join(app_paths.WORK, *p) if app_paths.WORK else None


def _when(path):
    return datetime.datetime.fromtimestamp(os.path.getmtime(path)).strftime('%d %b %Y %H:%M').lstrip('0')


# ---------------------------------------------------------------------------------------------------------------
# s3-base: Scenario 3 on the rebuilt engine, every switch off. The engine modules and scene files are the ones
# the project last compiled (Work/decomp_build/S3), which have no switches on; decomp_image.py puts them on a copy of
# the player's Scenario 3 image.

def s3_base_parts():
    """[(label, path, ok)] of what the Base build reads besides the disc"""
    if not app_paths.REPO or not app_paths.WORK: return []
    man = _work('decomp_build', 'S3', 'modules_packed', 'manifest.json')
    scenes = _work('decomp_build', 'S3', 'scenes')
    n = len([f for f in os.listdir(scenes) if f.upper().startswith('X1') and f.upper().endswith('.BIN')]) if os.path.isdir(scenes) else 0
    tool = app_paths.repo_path('tools', 'decomp', 'decomp_image.py')
    return [(wording.t('msg.build.the_rebuilt_engine'), man, os.path.isfile(man)),
            (wording.t('msg.build.the_rebuilt_scenes'), scenes, n > 0),
            (wording.t('msg.build.the_image_tool'), tool, os.path.isfile(tool))]


def s3_base_check(plan):
    if not app_paths.REPO:
        return [wording.t('msg.build.this_copy_of_the_builder_can')]
    out = []
    for label, path, ok in s3_base_parts():
        if not ok: out.append(wording.t('msg.build.label_hasn_t_been_compiled_on', label=label))
    return out


def s3_base_info():
    """facts the Build tab shows under the summary"""
    out = []
    for label, path, ok in s3_base_parts():
        if label == wording.t('msg.build.the_image_tool'): continue
        out.append({'label': label, 'text': wording.t('msg.build.compiled_when', when=_when(path)) if ok else wording.t('msg.build.not_compiled_yet'), 'ok': ok})
    return out


_index_mod = None


def option_index():
    """tools/decomp/option_index.py's index of the project's C (cached under the builder's data folder)"""
    global _index_mod
    if _index_mod is None:
        d = app_paths.repo_path('tools', 'decomp')
        if d not in sys.path: sys.path.append(d)
        import option_index as oi
        _index_mod = oi
    return _index_mod.index(_work('builder', 'option_index.json'))


def sw_name(o):
    """the switch of a plan's entry: 'NAME' (on) or 'NAME=N' (a valued switch, see catalog.item_switches) -> NAME"""
    return o.split('=')[0]


def sw_flags(switches):
    """the compiler flags of a plan's switches: -DOPT_NAME=1, or -DOPT_NAME=N for 'NAME=N'"""
    return ' '.join(f'-DOPT_{o}' if '=' in o else f'-DOPT_{o}=1' for o in sorted(switches))


def switch_modules(switches):
    """{module: [switches]} of the engine modules whose C (decomp/s3/<module>.c) tests one of SWITCHES; Failed for a
    switch no C tests, or one only a scene library or the layer tests (this builder can't rebuild that)"""
    idx, out = option_index(), {}
    for o in switches:
        r = idx.get(sw_name(o))
        if not r or not (r['modules'] or r['scenes'] or r['libs'] or r['effects'] or r['other']):
            raise Failed(wording.t('msg.build.the_switch_o_changes_nothing_no', o=o))
        if r['libs']:
            raise Failed(wording.t('msg.build.the_switch_o_is_tested_by', o=o, library=r["libs"][0]))
        if r['other'] and all(p.startswith('drv68k/') for p in r['other']) and not (r['modules'] or r['scenes'] or r['effects']):
            continue                                # the sound driver's: built by decomp_image.py --sound-switches
        if r['effects'] and not r['modules'] and not r['scenes']:
            continue                                # effect blocks only: build_effects() rebuilds EFFECT.BIN
        if not r['modules'] and not r['scenes']:
            raise Failed(wording.t('msg.build.the_switch_o_changes_no_engine', o=o))
        for m in r['modules']: out.setdefault(m, []).append(o)
    return out


def switch_scenes(switches, discs):
    """{disc: {X1 name (no extension): [switches it tests]}} of the scene files of DISCS whose C tests one of SWITCHES"""
    idx, out = option_index(), {}
    for o in switches:
        for d, names in idx.get(sw_name(o), {}).get('scenes', {}).items():
            if d in discs:
                for n in names: out.setdefault(d, {}).setdefault(n, []).append(o)
    return out


def build_effects(job, switches, work, plan=None, cat=None):
    """EFFECT.BIN with the blocks whose C tests a switch that is on rebuilt with the switches (tools/decomp/effects.py
    build, then image: the other blocks stay the original's bytes); returns its path, or None when no block is touched.
    A block with no room for the chosen code stops the build naming what to turn off (no_room; PLAN, CAT as
    build_with_switches)"""
    idx = option_index()
    blocks = sorted({b for o in switches for b in (idx.get(sw_name(o)) or {}).get('effects', [])})
    if not blocks: return None
    out = os.path.join(work, 'effect')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    env = {'EFFECT_OUT': out, 'HYBRID_EXTRA_CFLAGS': sw_flags(switches)}
    tool = app_paths.repo_path('tools', 'decomp', 'effects.py')
    job.say(wording.t('msg.build.rebuilding_count_spell_effects_blocks' if len(blocks) != 1 else 'msg.build.rebuilding_count_spell_effect_blocks_one', count=len(blocks), blocks=", ".join(blocks)))
    seen = []
    if job.run([sys.executable, '-I', tool, 'build'] + blocks, cwd=app_paths.REPO, env=env, on_line=seen.append):
        full = [(b, ln) for ln in seen if NO_ROOM_RE.search(ln) for b in blocks if b + '.c' in ln or ln.startswith(b)]
        raise Failed((full and no_room(list(dict(full).items()), plan, cat))
                     or wording.t('msg.build.rebuilding_the_spell_effects_stopped_with'))
    done = [m for m in (re.match(r'(\d+) blocks? built, \d+ functions in C, \d+ moved within their block, (\d+) kept original', ln)
                        for ln in seen) if m]
    if not done or int(done[-1].group(2)):
        held = sorted({ln.split()[0] for ln in seen if re.match(r'\s+E\d+ [0-9A-F]{8} C \d+ slot \d+', ln)})
        raise Failed((held and no_room([(b, 'kept original') for b in held], plan, cat))
                     or wording.t('msg.build.a_spell_effect_could_not_be'))
    img = os.path.join(out, 'EFFECT.BIN')
    if job.run([sys.executable, '-I', tool, 'image', '--out', img] + blocks, cwd=app_paths.REPO, env=env) or not os.path.isfile(img):
        raise Failed(wording.t('msg.build.writing_the_rebuilt_spell_effects_stopped'))
    return img


def build_bestiary(job, switches, work, cue, modules=None):
    """the HQ Bestiary's files (switch HQ_BESTIARY, docs/BESTIARY.md), made from the player's disc data: the chapters'
    block (tools/data/bestiary.py), the overlay that goes on the disc as X004.BIN (tools/decomp/bestiary_build.py, with
    the build's switches and the places its engine modules (MODULES: the merged folder, else the project's packed
    builds) give the two functions it calls that no export reaches) and the HQ map with the bookcase's back showing
    books (tools/data/bestiary.py mpd, from the player's Scenario 3 image). [(disc file name, path)] for decomp_image.py
    --file; [] when the switch is off"""
    if 'HQ_BESTIARY' not in {sw_name(o) for o in switches}: return []
    sys.path.insert(0, app_paths.repo_path('tools', 'disc'))
    import build_disc
    out = os.path.join(work, 'bestiary')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    job.say(wording.t('msg.build.making_the_bestiary'))
    py = [sys.executable, '-I']
    steps = ([app_paths.repo_path('tools', 'data', 'bestiary.py'), '--out', out],
             [app_paths.repo_path('tools', 'data', 'bestiary.py'), 'mpd', '--out', out, '--image', build_disc.parse_cue(cue)[0]['file']],
             [app_paths.repo_path('tools', 'decomp', 'bestiary_build.py'), '--data', os.path.join(out, 'bestiary_data.bin'), '--out', out,
              '--modules', modules or _work('decomp_build', 'S3', 'modules_packed')])
    for st in steps:
        if job.run(py + st, cwd=app_paths.REPO, env={'HYBRID_EXTRA_CFLAGS': sw_flags(switches)}):
            raise Failed(wording.t('msg.build.the_bestiary_could_not_be_made'))
    files = [('X004.BIN', os.path.join(out, 'X004.BIN')), ('S3HONJ.MPD', os.path.join(out, 'S3HONJ.MPD'))]
    for _, p in files:
        if not os.path.isfile(p): raise Failed(wording.t('msg.build.the_bestiary_could_not_be_made'))
    return files


SPBK = '_SPBK.BIN'              # the specials block's file (EXTENDED_SPECIALS: docs/EXTENDED_SPECIALS.md 3.5, 3.6)


def specials_block_id(switches, cue):
    """the file id the specials block gets on the image (added after the disc's own files: build_disc.added_ids, 1186
    on Scenario 3), which X002 is built with (-DSPEC_BLOCK_FILE, x002_main loads it at each start); None when the
    Extension's switch EXTENDED_SPECIALS is off (then nothing is added and X002 is built as before)"""
    if 'EXTENDED_SPECIALS' not in {sw_name(o) for o in switches}: return None
    sys.path.insert(0, app_paths.repo_path('tools', 'disc'))
    import build_disc
    return build_disc.added_ids(cue, [SPBK])[SPBK]


def build_specials_block(job, work):
    """_SPBK.BIN: the build's specials past 255 (the merged tables) with their names from the player's discs
    (tools/data/specials_block.py --names discs); its path, for decomp_image.py --add"""
    out = os.path.join(work, 'specials')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    path = os.path.join(out, SPBK)
    job.say(wording.t('msg.build.making_the_specials_block'))
    if job.run([sys.executable, '-I', app_paths.repo_path('tools', 'data', 'specials_block.py'), path, '--names', 'discs'],
               cwd=app_paths.REPO) or not os.path.isfile(path):
        raise Failed(wording.t('msg.build.the_specials_block_could_not_be_made'))
    return path


def _sha(*parts):
    import hashlib
    h = hashlib.sha1()
    for p in parts:
        h.update(p if isinstance(p, bytes) else str(p).encode())
        h.update(b'\0')
    return h.hexdigest()


def _scene_context(disc):
    """a hash of what a scene file's build reads besides its own C: the headers, the scene libraries"""
    import glob
    root = app_paths.repo_path('decomp')
    files = sorted(glob.glob(os.path.join(root, 'include', '*.h')) + glob.glob(os.path.join(root, 's3', 'scenes', 'lib*.c'))
                   + glob.glob(os.path.join(root, disc.lower(), 'scenes', 'lib*.c')))
    return _sha(*[open(f, 'rb').read() for f in files])


def _scene_key(disc, name, opts, ctx_hash):
    """the cache key of a rebuilt scene file: its C, the switches it tests that are on, and (so a stale file is never
    reused) what it reads besides: the headers, the libraries, the original it is built from"""
    c = app_paths.repo_path('decomp', disc.lower(), 'scenes', name.lower() + '.c')
    orig = _work('S3', 'scenes', name + '.BIN') if disc == 'S3' else _work('decomp_build', disc, 'originals', name + '.BIN')
    return _sha(open(c, 'rb').read(), ','.join(sorted(opts)), ctx_hash, open(orig, 'rb').read() if os.path.isfile(orig) else b'')


def build_scene_switches(job, switches, work, discs):
    """rebuilds the scene files of DISCS whose C tests a switch that is on (tools/decomp/scenes.py build, packed, the
    switches as -DOPT_<NAME>=1), reusing the ones built before with the same choices; returns {disc: folder of the
    rebuilt X1*.BIN (+ .txt)}, {disc: [names]}. A file with a function that stays original stops the build."""
    found = switch_scenes(switches, discs)
    folders, names = {}, {}
    cache_root = _work('builder', 'scene_cache')
    flags = sw_flags(switches)
    for disc, files in sorted(found.items()):
        dst = os.path.join(work, 'scenes_' + disc)
        if os.path.isdir(dst): shutil.rmtree(dst)
        os.makedirs(dst)
        ctx = _scene_context(disc)
        keys = {n: _scene_key(disc, n, o, ctx) for n, o in files.items()}
        have = {n for n, k in keys.items() if os.path.isfile(os.path.join(cache_root, disc, k, n + '.BIN'))}
        miss = sorted(set(files) - have)
        nopt = len({o for v in files.values() for o in v})
        job.say(wording.t('msg.build.rebuilding_files_for_changes',
                          files=wording.t('msg.build.disc_scene_files' if len(files) != 1 else 'msg.build.disc_scene_files_one', count=len(files), disc=disc),
                          changes=wording.t('msg.build.change_count' if nopt != 1 else 'msg.build.change_count_one', count=nopt),
                          built=(' ' + wording.t('msg.build.already_built', count=len(have))) if have else '.'))
        if miss:
            out = os.path.join(work, 'scenes_build_' + disc)
            if os.path.isdir(out): shutil.rmtree(out)
            os.makedirs(out)
            seen = []
            rc = job.run([sys.executable, '-I', app_paths.repo_path('tools', 'decomp', 'scenes.py'), 'build', '--disc', disc]
                         + [n + '.BIN' for n in miss], cwd=app_paths.REPO,
                         env={'SCENES_OUT': out, 'SCENES_PACK': '1', 'HYBRID_EXTRA_CFLAGS': flags}, on_line=seen.append)
            if rc: raise Failed(wording.t('msg.build.rebuilding_the_scene_files_stopped_with'))
            held = [ln.split()[0][:-4] for ln in seen if re.match(r'\s+X1\S+\.BIN \S+ C \d+ slot \d+', ln)]
            done = [m for m in (re.match(r'(\d+) files built, (\d+) functions in C, \d+ moved within their file, (\d+) kept original', ln)
                                for ln in seen) if m]
            if held or not done or int(done[-1].group(3)):
                bad = sorted(set(held)) or miss
                opts = sorted({o for n in bad for o in files.get(n, [])})
                raise Failed(wording.t('msg.build.the_scene_files_files_can_t' if len(bad) != 1 else 'msg.build.the_scene_file_files_can_t_one', files=", ".join(bad), switches=", ".join(opts)))
            for n in miss:
                if not os.path.isfile(os.path.join(out, n + '.BIN')): raise Failed(wording.t('msg.build.the_scene_file_n_wasn_t', n=n))
                kd = os.path.join(cache_root, disc, keys[n])
                os.makedirs(kd, exist_ok=True)
                for ext in ('.BIN', '.BIN.txt'):
                    if os.path.isfile(os.path.join(out, n + ext)): shutil.copy2(os.path.join(out, n + ext), os.path.join(kd, n + ext))
        for n in files:
            for ext in ('.BIN', '.BIN.txt'):
                src = os.path.join(cache_root, disc, keys[n], n + ext)
                if os.path.isfile(src): shutil.copy2(src, os.path.join(dst, n + ext))
        folders[disc], names[disc] = dst, sorted(files)
    return folders, names


NO_ROOM_RE = re.compile(r'--pack|finds no place|stays original|kept original|overflow area full|no room for the jump')


def no_room(units, plan, cat):
    """the message for engine parts (or EFFECT.BIN blocks) the build found no room in, UNITS [(unit, the tool's reason)]:
    for each, what the player can turn off (catalog.space_advice: the optional items, never Core's or an Extension's).
    Nothing is turned off for the player (16 Nov 2026, the user: the builder names the item, the player decides). None
    when there is no plan to name items from"""
    if not plan or not cat: return None
    import catalog
    groups = {}                                 # the parts with the same advice: one sentence for them
    for u, why in dict(units).items():
        kind, ids = catalog.space_advice(cat, u, plan.get('on') or [], plan.get('locked') or [], plan.get('settings') or {}, real=True)
        groups.setdefault((kind, tuple(ids)), []).append(u)
    out = []
    for (kind, ids), us in groups.items():
        parts = [f'{u} ({catalog.unit_name(u)})' for u in us]
        parts = parts[0] if len(parts) == 1 else ', '.join(parts[:-1]) + catalog._and() + parts[-1]
        many = len(us) > 1
        if kind == 'core':
            out.append(wording.t('msg.build.no_room_core_many' if many else 'msg.build.no_room_core', parts=parts)); continue
        names = ', '.join(cat.items[i]['name'] for i in ids if i in cat.items)
        what = 'msg.build.no_room_this' if len(ids) == 1 else {'one': 'msg.build.no_room_one', 'all': 'msg.build.no_room_all'}.get(kind, 'msg.build.no_room_any')
        out.append(wording.t('msg.build.no_room_many' if many else 'msg.build.no_room', parts=parts) + ' ' + wording.t(what, items=names))
    return (' '.join(out) + ' ' + wording.t('msg.build.nothing_turned_off')) if out else None


def build_with_switches(job, switches, work, discs=('S3',), plan=None, cat=None, cflags=''):
    """rebuilds what the OPTIONS touch: the engine modules (merged over the project's packed ones; returns that folder,
    decomp_image.py --modules, or None when no module is touched) and the scene files of DISCS ({disc: folder},
    decomp_image.py --scenes, and {disc: names}). PLAN and CAT (the build's plan and the catalog): a module with no room
    for the chosen code stops the build naming the optional items to turn off (no_room). CFLAGS: more compiler flags for
    the modules (the specials block's file id, -DSPEC_BLOCK_FILE=N)"""
    mods = switch_modules(switches)
    scenes = build_scene_switches(job, switches, work, discs)
    if not mods: return None, scenes
    packed = _work('decomp_build', 'S3', 'modules_packed')
    rebuilt, merged = os.path.join(work, 'modules'), os.path.join(work, 'merged')
    for d in (rebuilt, merged):
        if os.path.isdir(d): shutil.rmtree(d)
        os.makedirs(d)
    preset = os.path.join(work, 'preset.txt')
    with open(preset, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# the switches of this build (decomp/include/options.h)\n' + ''.join(o + '\n' for o in sorted(switches)))
    job.say(wording.t('msg.build.rebuilding_parts_with_changes',
                      parts=wording.t('msg.build.engine_parts' if len(mods) != 1 else 'msg.build.engine_parts_one', count=len(mods)),
                      changes=wording.t('msg.build.change_count' if len(switches) != 1 else 'msg.build.change_count_one', count=len(switches)),
                      list=", ".join(sorted(mods))))
    failed = []

    def on_line(ln):
        f = re.match(r'(X\w+|1ST): FAILED (.*)', ln)
        if f: failed.append((f.group(1), f.group(2)))
        elif re.match(r'X\w+: built', ln) or ln.startswith('1ST: built'):
            job.say(wording.t('msg.build.part_rebuilt', part=ln.split(":")[0]))
    rc = job.run([sys.executable, '-I', app_paths.repo_path('tools', 'decomp', 'build_modules.py'), '--pack', '--pack-keep',
                  '--preset', preset, '--out', rebuilt] + sorted(mods), cwd=app_paths.REPO, on_line=on_line,
                 env={'HYBRID_EXTRA_CFLAGS': cflags} if cflags else None)
    if rc:
        full = [(u, why) for u, why in failed if NO_ROOM_RE.search(why)]
        raise Failed((full and no_room(full, plan, cat)) or wording.t('msg.build.rebuilding_the_engine_parts_stopped_with'))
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
    return merged, scenes


def s3_base_run(job, plan, ctx):
    d = ctx['discs']['S3']
    cue = d.get('cue')
    if not cue: raise Failed(wording.t('msg.build.your_scenario_3_image_has_no'))
    out_dir, prefix = ctx['output_dir'], ctx['prefix']
    os.makedirs(out_dir, exist_ok=True)
    job.say(wording.t('msg.build.building_output_name_from_game', output_name=plan["output_name"], game=d.get("game")))
    job.say(wording.t('msg.build.this_copies_your_disc_and_puts'))
    t = time.time()
    extra, spbk = [], None
    if plan.get('switches'):
        work = os.path.join(out_dir, 'build_work', os.path.basename(prefix))
        spbk = specials_block_id(plan['switches'], cue)          # the Extension on: X002 loads the block by this id
        merged, (scene_dirs, scene_names) = build_with_switches(job, plan['switches'], work, ('S3',), plan, ctx.get('catalog'),
                                                                cflags=f'-DSPEC_BLOCK_FILE={spbk}' if spbk else '')
        if spbk: extra += ['--add', f'{SPBK}={build_specials_block(job, work)}']
        if merged: extra += ['--modules', merged]
        if scene_dirs.get('S3'): extra += ['--scenes', scene_dirs['S3']]
        plan['rebuilt_scenes'] = scene_names
        eff = build_effects(job, plan['switches'], work, plan, ctx.get('catalog'))
        if eff: extra += ['--file', 'EFFECT.BIN=' + eff]
        for name, path in build_bestiary(job, plan['switches'], work, cue, merged):
            extra += ['--file', f'{name}={path}']
        snd = sorted(o for o in plan['switches'] if o.startswith('FIX_SND_') and '=' not in o)
        if snd:
            job.say(wording.t('msg.build.building_the_sound_driver_with_count' if len(snd) != 1 else 'msg.build.building_the_sound_driver_with_count_one', count=len(snd)))
            extra += ['--sound-switches', ','.join(snd)]

    added = {}

    def progress(ln):                       # the tool's lines, in plain words (its own words stay in the tool output)
        m = re.match(r'S3 scene files: (\d+) relinked, (\d+) packed, (\d+) original .*modules: (\d+)', ln)
        if m:
            job.say(wording.t('msg.build.rebuilt_game_ready_scenes_scene_files', scenes=int(m.group(1)) + int(m.group(2)), parts=m.group(4)))
        m = re.match(r'(\d+) files \(.*?(\d+) replaced\)', ln)
        if m: job.say(wording.t('msg.build.image_written_replaced_of_its_files', replaced=m.group(2), files=m.group(1)))
        m = re.match(r'(\S+): added as file (\d+)$', ln)
        if m: added[m.group(1)] = int(m.group(2))
    rc = job.run([sys.executable, '-I', os.path.join(HERE, 'run_decomp_image.py'), '--s3-cue', cue, '--out', prefix] + extra,
                 cwd=app_paths.REPO, on_line=progress)
    if rc: raise Failed(wording.t('msg.build.the_build_stopped_with_an_error'))
    if spbk and added.get(SPBK) != spbk:    # the id the image gave the block is the one X002 was built with
        raise Failed(wording.t('msg.build.the_specials_block_s_file_id', got=added.get(SPBK), want=spbk))
    if not os.path.isfile(prefix + '.cue'): raise Failed(wording.t('msg.build.the_build_ended_but_no_image'))
    write_record(prefix, plan, ctx)
    job.result = {'image': prefix + '.cue', 'folder': out_dir, 'seconds': round(time.time() - t)}
    job.say(wording.t('msg.build.done_in_seconds_seconds_name_cue', seconds=round(time.time() - t), name=os.path.basename(prefix)), 'ok')


def definitive_s3_check(plan):
    out = s3_base_check(plan)
    if out: return out
    import catalog
    cat = catalog.load()
    for i in plan.get('on', []):
        m = cat.items.get(i)
        if m and m['kind'] == 'mod' and not m['switches']:
            out.append(wording.t('msg.build.name_can_t_be_built_into', name=m['name']))
    return out


RECIPES = {
    's3-base': {'check': s3_base_check, 'run': s3_base_run, 'info': s3_base_info},
    # Definitive Edition: Scenario Three (its manifest is "planned" until the other changes can be built): the engine switches only
    'definitive-s3': {'check': definitive_s3_check, 'run': s3_base_run, 'info': s3_base_info},
}
RECIPES['s3-reference'] = RECIPES['s3-base']        # the old recipe name (a player's template may still name it)
RECIPES['complete-s3'] = RECIPES['definitive-s3']   # the old name (15 Nov 2026: the Complete editions became Definitive)
s3_reference_check, s3_reference_run, s3_reference_info = s3_base_check, s3_base_run, s3_base_info    # old names
build_with_options = build_with_switches


def checks():
    return {k: r['check'] for k, r in RECIPES.items()}


def info(name):
    r = RECIPES.get(name)
    return r['info']() if r and 'info' in r else []


def write_record(prefix, plan, ctx):
    cat = ctx['catalog']
    rec = {'format': 1, 'builder': app_paths.VERSION, 'built': datetime.datetime.now().isoformat(timespec='seconds'),
           'image': os.path.basename(prefix) + '.cue', 'template': plan['template'],
           'template_name': cat.items[plan['template']]['name'], 'target': plan.get('target'), 'mods': plan['on'],
           'switches': plan['switches'], 'scene_files_rebuilt': plan.get('rebuilt_scenes') or {},
           'settings': plan['settings'],
           'hardware': {k: plan['hardware'][k] for k in ('runs', 'line', 'with', 'because')} if plan.get('hardware') else None,
           'known_issues': plan.get('known_issues'),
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
        for new, old in (('template', 'edition'), ('template', 'preset'), ('template_name', 'edition_name'),
                         ('template_name', 'preset_name'), ('switches', 'options')):     # records written before 13 Nov 2026
            if new not in r and old in r: r[new] = r[old]
        if r.get('template') in app_paths.TEMPLATE_RENAMES:     # records written before 15 Nov 2026 (Complete -> Definitive)
            r['template'] = app_paths.TEMPLATE_RENAMES[r['template']]
            if r.get('template_name', '').startswith('Complete'): r['template_name'] = 'Definitive' + r['template_name'][len('Complete'):]
        r['image_path'] = os.path.join(folder, r.get('image', ''))
        r['image_ok'] = os.path.isfile(r['image_path'])
        out.append(r)
    return sorted(out, key=lambda r: r.get('built', ''), reverse=True)
