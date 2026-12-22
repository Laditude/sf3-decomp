"""How each template is built: a template manifest names its recipe ("recipe": "s3-base"); this file says what the
recipe needs before it can start (check) and what it runs (run). A template whose recipe isn't here shows as one the
builder can't make yet. The recipes: the Base image (decomp_image.py, unchanged; "s3-reference" is its old name) and
Definitive Standalone: Scenario Three on it (the engine switches); Definitive Standalone: Scenario One and Two (16 Nov
2026), the scenario layer's pipeline (tools/decomp/banks_build.py) from the player's discs into the build's own work
folder (banks_run, below).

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
them over its scene set (--scenes). A rebuilt scene file must keep every function in C: where the packed build keeps
functions original (no place in its slots), the file is relinked (tools/decomp/relink.py, as the switch-off images do
since O17; 26 Nov 2026, S3 X1HNEND2 with WIDESCREEN_352), and only a file that doesn't relink stops the build naming
the switch and the file. With no switch chosen the plain Base build runs, as before.
With the Extended specials list (switch EXTENDED_SPECIALS, 16 Nov 2026) the image also carries the specials block,
_SPBK.BIN (tools/data/specials_block.py, the names from the player's discs), added after the disc's own files
(decomp_image.py --add; file 1186 on Scenario 3), and the engine modules are built with its id (-DSPEC_BLOCK_FILE), which
x002_main loads at each start; the build checks that the image gave the block that id.
"""
import os, re, sys, glob, json, time, shutil, datetime

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths
import wording
import workdisc
import transl_values
import friend_rates
import bookcase_sections
import weapon_colours
import renames
import restored_friends
import skill_tree
import discs as discs_mod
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


def snow_ground_on(switches):
    """(16 Dec 2026, snow6) the all-in-one gets the snow ground: Changing Weather or Select Weather (not at 0) among the switches
    (banks_build.set_opt_flags sets SNOW_GROUND the same way)"""
    return any(sw_name(o) in ('CHANGING_WEATHER', 'SELECT_WEATHER') and o.split('=', 1)[1:] != ['0'] for o in switches or ())


def sw_name(o):
    """the switch of a plan's entry: 'NAME' (on) or 'NAME=N' (a valued switch, see catalog.item_switches) -> NAME"""
    return o.split('=')[0]


def sw_flags(switches):
    """the compiler flags of a plan's switches: -DOPT_NAME=1, or -DOPT_NAME=N for 'NAME=N'"""
    return ' '.join(f'-DOPT_{o}' if '=' in o else f'-DOPT_{o}=1' for o in sorted(switches))


def switch_modules(switches, discs=None):
    """{module: [switches]} of the engine modules whose C (decomp/s3/<module>.c) tests one of SWITCHES; Failed for a
    switch no C tests, or one a scene library of DISCS (the discs whose scene files this build makes; None: every disc)
    or the layer tests (this builder can't rebuild that). (23 Nov 2026: a library of a disc the build doesn't take, as
    STRIP_DEBUG's S2/lib_scnpipe_s2.c for an S3 image, doesn't stop it)"""
    idx, out = option_index(), {}
    for o in switches:
        if sw_name(o) == effects_all().SWITCH:     # (8 Dec 2026) EFFECTS_FROM_C: build_effects() rebuilds the whole EFFECT.BIN; no C tests it
            continue
        if sw_name(o).startswith('FILM_'):         # (24 Nov 2026) the films: placed by the image step (tools/disc/films.py),
            continue                                # tested by no C, as catalog.load() allows (the S3 recipe stopped here)
        if sw_name(o) == 'EXTENDED_ITEMS_TEST':     # (xit2, 22 Dec 2026) the item block's SYNTHETIC test rows: build_items_block's step
            continue                                # (tools/data/items_block.py --test-rows), tested by no C (catalog BUILD_STEP_SWITCHES)
        r = idx.get(sw_name(o))
        if not r or not (r['modules'] or r['scenes'] or r['libs'] or r['effects'] or r['other']):
            raise Failed(wording.t('msg.build.the_switch_o_changes_nothing_no', o=o))
        libs = [x for x in r['libs'] if discs is None or x.split('/')[0] in discs]
        if libs:
            raise Failed(wording.t('msg.build.the_switch_o_is_tested_by', o=o, library=libs[0]))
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
    fm = films_mod()
    if 'S3' in discs and fm.end_rebuilt(switches):   # (26 Nov 2026) X1ENDING with the compact / No FMV ending's offsets
        out.setdefault('S3', {}).setdefault(fm.END_SCENE, []).extend(  # (scene_cflags: films.end_flags; no C tests these)
            o for o in switches if sw_name(o) in ('FILM_END_S3', fm.NONE_SWITCH))
    return out


def build_effects(job, switches, work, plan=None, cat=None):
    """EFFECT.BIN with the blocks whose C tests a switch that is on rebuilt with the switches (tools/decomp/effects.py
    build, then image: the other blocks stay the original's bytes), or ALL 69 blocks from C when the switch EFFECTS_FROM_C is on
    (the developer item effects-from-c; tools/decomp/effects_all.py holds the default flip); returns its path, or None when no
    block is touched.
    A block with no room for the chosen code stops the build naming what to turn off (no_room; PLAN, CAT as
    build_with_switches)"""
    idx = option_index()
    blocks = effects_all().blocks([sw_name(o) for o in switches], idx)     # every block with EFFECTS_FROM_C (or its default flip)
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
    return added_file_ids(switches, cue)[SPBK]


BPREP = '_BPREP.BIN'            # the battle preparation screen's file (BATTLE_PREP: decomp/include/battle_prep.h)
BSKIP = '_BSKIP.BIN'            # Battle Skip's overlay (MENU_BATTLE_SKIP: decomp/include/battle_skip.h)
CART = '_CART.BIN'              # the cartridge code block (CART_CODE: decomp/include/cart_map.h)
ITEMS = '_XITEMS.BIN'            # (xit2, 22 Dec 2026) Extended items' block (EXTENDED_ITEMS: decomp/include/item_block.h)


def added_file_ids(switches, cue):
    """{name: file id} of every file the switches add after the disc's own (the specials block, the battle preparation
    screen's file): build_disc.added_ids over all of them, as the image gives them (in ISO order)"""
    names = {sw_name(o) for o in switches}
    add = ([SPBK] if 'EXTENDED_SPECIALS' in names else []) + ([BPREP] if 'BATTLE_PREP' in names else []) + ([BSKIP] if 'MENU_BATTLE_SKIP' in names else []) \
        + ([CART] if names & {'CART_CODE', 'CART_CODE_TEST', 'EXTENDED_SPELLS', 'EXTENDED_CHARS', 'RAMCART_CACHE', 'EXTENDED_ITEMS'} else []) \
        + ([ITEMS] if 'EXTENDED_ITEMS' in names else [])   # (rcc2: the read cache's code is the block's; xit2: the item block's read is the block's)
    if not add: return {}
    sys.path.insert(0, app_paths.repo_path('tools', 'disc'))
    import build_disc
    return build_disc.added_ids(cue, add)


def build_bprep(job, switches, work, modules, discs=None, scen='S3'):
    """the battle preparation screen's file (switch BATTLE_PREP; tools/decomp/bprep_build.py): its overlay with the build's
    switches, the 1ST pins checked against MODULES (the image's engine), and the scenario's picture from the player's
    linked Scenario 1 disc (without it: stills of the scenario's own intro film from the linked disc or the PD, BP20; none
    of those: black). Its path, for decomp_image.py --add"""
    out = os.path.join(work, 'bprep')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    job.say(wording.t('msg.build.making_the_battle_preparation_screen'))
    s1, s3 = linked_discs(discs).get('S1'), linked_discs(discs).get('S3')
    cmd = [sys.executable, '-I', app_paths.repo_path('tools', 'decomp', 'bprep_build.py'), '--scenario', scen, '--out', out,
           '--modules', modules] + ([f'--disc=S1={s1}'] if s1 else ['--no-disc']) + ([f'--disc=S3={s3}'] if s3 else [])
    cmd += [f'--film-from={k}={v}' for k, v in sorted(linked_discs(discs).items()) if k in ('S1', 'S2', 'S3', 'PD')]   # BP20: the intro films' stills, when there is no S1 disc
    if job.run(cmd, cwd=app_paths.REPO, env={'HYBRID_EXTRA_CFLAGS': sw_flags(switches)}) or not os.path.isfile(os.path.join(out, BPREP)):
        raise Failed(wording.t('msg.build.the_battle_preparation_screen_could_not'))
    return os.path.join(out, BPREP)


def build_bskip(job, switches, work, modules, scen='S3'):
    """Battle Skip's overlay (switch MENU_BATTLE_SKIP; tools/decomp/bskip_build.py): built with the build's switches, the 1ST pins checked
    against MODULES (the image's engine). Its path, for decomp_image.py --add"""
    out = os.path.join(work, 'bskip')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    cmd = [sys.executable, '-I', app_paths.repo_path('tools', 'decomp', 'bskip_build.py'), '--scenario', scen, '--out', out, '--modules', modules]
    if job.run(cmd, cwd=app_paths.REPO, env={'HYBRID_EXTRA_CFLAGS': sw_flags(switches)}) or not os.path.isfile(os.path.join(out, BSKIP)):
        raise Failed("Battle Skip's overlay could not be made (see the log above)")
    return os.path.join(out, BSKIP)


def build_cart(job, switches, work, modules, cflags=''):
    """the cartridge code block (switch CART_CODE; tools/decomp/cart_build.py): built with the build's switches, the 1ST pins checked
    against MODULES (the image's engine). CFLAGS: more flags (xit2: the item block's file id, -DITEM_BLOCK_FILE). Its path, for
    decomp_image.py --add"""
    out = os.path.join(work, 'cart')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    cmd = [sys.executable, '-I', app_paths.repo_path('tools', 'decomp', 'cart_build.py'), '--out', out, '--modules', modules]
    if 'EXTENDED_SPELLS' in {sw_name(o) for o in switches}:     # the Extended Spells' rows ride in the file after the code
        spl = os.path.join(out, 'spells.bin')
        if job.run([sys.executable, '-I', app_paths.repo_path('tools', 'data', 'spells_block.py'), spl], cwd=app_paths.REPO) or not os.path.isfile(spl):
            raise Failed(wording.t('msg.build.the_spell_block_could_not_be_made'))
        cmd += ['--spells', spl] + (['--spell-icons', os.path.join(out, 'spells.pics')] if os.path.isfile(os.path.join(out, 'spells.pics')) else [])
    if job.run(cmd, cwd=app_paths.REPO, env={'HYBRID_EXTRA_CFLAGS': ' '.join(x for x in (sw_flags(switches), cflags) if x)}) or not os.path.isfile(os.path.join(out, CART)):
        raise Failed(wording.t('msg.build.the_cartridge_code_block_could_not'))
    return os.path.join(out, CART)


def build_items_block(job, switches, work, modules):
    """(xit2, 22 Dec 2026) Extended items' block (switch EXTENDED_ITEMS; tools/data/items_block.py): the rows of ids 300-511 (this path
    builds S3 without the scenario layer: rows 300-317 empty); with EXTENDED_ITEMS_TEST the SYNTHETIC test rows from MODULES' X002 (the
    image's engine). Its path, for decomp_image.py --add"""
    out = os.path.join(work, 'items')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    cmd = [sys.executable, '-I', app_paths.repo_path('tools', 'data', 'items_block.py'), os.path.join(out, ITEMS), '--first', '300']
    if 'EXTENDED_ITEMS_TEST' in {sw_name(o) for o in switches}: cmd += ['--test-rows', os.path.join(modules, 'X002.BIN')]
    if job.run(cmd, cwd=app_paths.REPO) or not os.path.isfile(os.path.join(out, ITEMS)):
        raise Failed(wording.t('msg.build.the_item_block_could_not_be_made'))
    return os.path.join(out, ITEMS)


def linked_discs(discs):
    """{slot: the image's .cue (else its first track)} of the player's linked discs (ctx['discs'], server.disc_report):
    each one the builder identified as that slot's disc"""
    return {s: d.get('cue') or d.get('track1') for s, d in (discs or {}).items()
            if d.get('state') in ('ok', 'other-version') and d.get('slot') == s and (d.get('cue') or d.get('track1'))}


def specials_step(switches):
    """the Extended specials list's cartridge step in a plan's switches ('SPECIALS_CART=N'): 0 (the block in work RAM-H) to 3"""
    return next((int(o.split('=')[1]) for o in switches if sw_name(o) == 'SPECIALS_CART' and '=' in o), 0)


def specials_ram(switches):
    """the small RAM step in a plan's switches ('SPECIALS_RAM=N'): 0 (the 3,584 B block) to 2 (the 16-named blocks)"""
    return next((int(o.split('=')[1]) for o in switches if sw_name(o) == 'SPECIALS_RAM' and '=' in o), 0)


def specials_table(switches):
    """whether the plan's step keeps the full weapon table ('SPECIALS_TABLE=1': the writer's --table)"""
    return any(sw_name(o) == 'SPECIALS_TABLE' and o.partition('=')[2] not in ('', '0') for o in switches)


def specials_args(switches):
    """specials_block.py's step arguments for a plan's switches: --step (the cartridge size), --ram (the 16-named RAM blocks), --table"""
    return ['--step', str(specials_step(switches)), '--ram', str(specials_ram(switches))] + (['--table'] if specials_table(switches) else [])


def build_specials_block(job, work, discs=None, switches=()):
    """_SPBK.BIN: the build's specials past 255 (the merged tables) with their names from the player's discs
    (tools/data/specials_block.py --names discs, given the linked discs DISCS as --disc: 16 Nov 2026, it read the
    project's before); its path, for decomp_image.py --add. SWITCHES: the plan's (the cartridge step: --step)"""
    out = os.path.join(work, 'specials')
    if os.path.isdir(out): shutil.rmtree(out)
    os.makedirs(out)
    path = os.path.join(out, SPBK)
    job.say(wording.t('msg.build.making_the_specials_block'))
    given = [f'--disc={s}={p}' for s, p in sorted(linked_discs(discs).items())]
    if job.run([sys.executable, '-I', app_paths.repo_path('tools', 'data', 'specials_block.py'), path, '--names', 'discs'] + specials_args(switches) + given,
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


def _scene_key(disc, name, opts, ctx_hash, cflags=''):
    """the cache key of a rebuilt scene file: its C, the switches it tests that are on, and (so a stale file is never
    reused) what it reads besides: the headers, the libraries, the original it is built from, the build's other flags
    (CFLAGS: the films' X1ENDING offsets; none keeps the older keys)"""
    c = app_paths.repo_path('decomp', disc.lower(), 'scenes', name.lower() + '.c')
    orig = _work('S3', 'scenes', name + '.BIN') if disc == 'S3' else _work('decomp_build', disc, 'originals', name + '.BIN')
    return _sha(open(c, 'rb').read(), ','.join(sorted(opts)), ctx_hash, open(orig, 'rb').read() if os.path.isfile(orig) else b'',
                *([cflags] if cflags else []))


def relink_scene(job, disc, name, build, flags):
    """NAME (no extension) of DISC relinked from the packed build in BUILD (tools/decomp/relink.py: its generated source
    and report, the same switches FLAGS) into BUILD/relink/NAME.BIN (+ .map); True when it was"""
    out = os.path.join(build, 'relink', name + '.BIN')
    for p in (out, out + '.map'):
        if os.path.exists(p): os.remove(p)
    rc = job.run([sys.executable, '-I', app_paths.repo_path('tools', 'decomp', 'relink.py'), name + '.BIN', '--disc', disc,
                  '--out', out], cwd=app_paths.REPO, env={'SCENES_OUT': build, 'SCENES_PACK': '1', 'HYBRID_EXTRA_CFLAGS': flags})
    return not rc and os.path.isfile(out) and os.path.isfile(out + '.map')


def build_scene_switches(job, switches, work, discs, cflags=''):
    """rebuilds the scene files of DISCS whose C tests a switch that is on (tools/decomp/scenes.py build, packed, the
    switches as -DOPT_<NAME>=1, CFLAGS after them), reusing the ones built before with the same choices; returns {disc: folder of the
    rebuilt X1*.BIN (+ .txt; a relinked one + .map)}, {disc: [names]}. A file whose packed build keeps functions
    original is relinked (relink.py from the same build, every function C, laid out from the file's start: 26 Nov 2026,
    S3 X1HNEND2, whose 0x0605E32C (1,556 bytes of C for a 1,548-byte slot) the packing keeps original with every switch
    off too); one that can't be relinked stops the build."""
    found = switch_scenes(switches, discs)
    folders, names = {}, {}
    cache_root = _work('builder', 'scene_cache')
    flags = ' '.join(x for x in (sw_flags(switches), cflags) if x)
    for disc, files in sorted(found.items()):
        dst = os.path.join(work, 'scenes_' + disc)
        if os.path.isdir(dst): shutil.rmtree(dst)
        os.makedirs(dst)
        ctx = _scene_context(disc)
        keys = {n: _scene_key(disc, n, o, ctx, cflags) for n, o in files.items()}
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
            lines = [ln for ln in seen if re.match(r'\s+X1\S+\.BIN \S+ C \d+ slot \d+', ln)]
            held = sorted({ln.split()[0][:-4] for ln in lines})
            done = [m for m in (re.match(r'(\d+) files built, (\d+) functions in C, \d+ moved within their file, (\d+) kept original', ln)
                                for ln in seen) if m]
            # (26 Nov 2026) a file the packing keeps functions of original: relinked from the same build (its source,
            # report and switches), as the switch-off images take such files (decomp_image.py, O17)
            relinked = {n for n in held if relink_scene(job, disc, n, out, flags)}
            if not done or set(held) - relinked or int(done[-1].group(3)) > len(lines):
                bad = sorted(set(held) - relinked) or miss
                opts = sorted({o for n in bad for o in files.get(n, [])})
                raise Failed(wording.t('msg.build.the_scene_files_files_can_t' if len(bad) != 1 else 'msg.build.the_scene_file_files_can_t_one', files=", ".join(bad), switches=", ".join(opts)))
            for n in miss:
                if not os.path.isfile(os.path.join(out, n + '.BIN')): raise Failed(wording.t('msg.build.the_scene_file_n_wasn_t', n=n))
                kd = os.path.join(cache_root, disc, keys[n])
                if os.path.isdir(kd): shutil.rmtree(kd)
                os.makedirs(kd, exist_ok=True)
                src = os.path.join(out, 'relink') if n in relinked else out
                for ext in ('.BIN', '.BIN.map') if n in relinked else ('.BIN', '.BIN.txt'):
                    if os.path.isfile(os.path.join(src, n + ext)): shutil.copy2(os.path.join(src, n + ext), os.path.join(kd, n + ext))
        for n in files:
            for ext in ('.BIN', '.BIN.txt', '.BIN.map'):
                src = os.path.join(cache_root, disc, keys[n], n + ext)
                if os.path.isfile(src): shutil.copy2(src, os.path.join(dst, n + ext))
        folders[disc], names[disc] = dst, sorted(files)
    return folders, names


NO_ROOM_RE = re.compile(r'--pack|finds no place|stays original|kept original|overflow area full|no room for the jump')


def no_room(units, plan, cat, layout=None):
    """the message for engine parts (or EFFECT.BIN blocks) the build found no room in, UNITS [(unit, the tool's reason)]:
    for each, what the player can turn off (catalog.space_advice: the optional items, never Core's or an Extension's;
    LAYOUT 'relinked': judged as the Definitive builds lay the parts out, (15 Dec 2026, cs7) the measured layout of the
    plan's own build: codespace.relink_target). Nothing is turned off for the player (16 Nov 2026, the user: the builder
    names the item, the player decides). None when there is no plan to name items from"""
    if not plan or not cat: return None
    import catalog, codespace
    target = codespace.relink_target(plan.get('recipe'), SYNC_ITEM in (plan.get('on') or [])) if layout == 'relinked' else None
    groups = {}                                 # the parts with the same advice: one sentence for them
    for u, why in dict(units).items():
        kind, ids = catalog.space_advice(cat, u, plan.get('on') or [], plan.get('locked') or [], plan.get('settings') or {},
                                         real=True, layout=layout, target=target)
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


def relink_engine(job, switches, work, cflags=''):
    """the engine laid out from scratch (24 Nov 2026, OPEN_ISSUES O17): 1ST and the 34 modules linked by
    tools/decomp/relink_modules.py, as banks_build.py relink links the Standalones' modules: every function where the
    layout puts it, those another file names by address at their own (or a jump there), no function kept as the
    original's code. The function list and slots come from the switch-off packed build of the same C (built first into
    WORK/split: Work/decomp_build/S3/modules_packed is whatever the project last compiled), the code from the C with the
    build's SWITCHES and CFLAGS, linker relaxation on (the user, round 22). Returns the folder (decomp_image.py --modules:
    the 35 files and their manifest); a module the layout can't place stops the build"""
    out, split = os.path.join(work, 'engine'), os.path.join(work, 'split')
    for d in (out, split):
        if os.path.isdir(d): shutil.rmtree(d)
        os.makedirs(d)
    if job.run([sys.executable, '-I', app_paths.repo_path('tools', 'decomp', 'build_modules.py'), '--pack', '--pack-keep',
                '--out', split], cwd=app_paths.REPO, env={'HYBRID_EXTRA_CFLAGS': ''}):
        raise Failed(wording.t('msg.build.rebuilding_the_engine_parts_stopped_with'))
    failed = []

    def on_line(ln):
        f = re.match(r'(X\w+|1ST): NOT RELINKED: (.*)', ln)
        if f: failed.append((f.group(1), f.group(2)))
        elif re.match(r'(X\w+|1ST): \d+ functions linked', ln):
            job.say(wording.t('msg.build.part_rebuilt', part=ln.split(":")[0]))
    rc = job.run([sys.executable, '-I', app_paths.repo_path('tools', 'decomp', 'relink_modules.py'), 'build', '--relax',
                  '--packed', split, '--out', out], cwd=app_paths.REPO, on_line=on_line,
                 env={'HYBRID_EXTRA_CFLAGS': ' '.join(x for x in (sw_flags(switches), cflags) if x)})
    man = os.path.join(out, 'manifest.json')
    if rc or failed or not os.path.isfile(man) or len(json.load(open(man))) != len(build_modules_list()):
        raise Failed(wording.t('msg.build.rebuilding_the_engine_parts_stopped_with'))
    return out


def build_modules_list():
    """the engine files relink_engine makes (1ST and the modules: tools/decomp/build_modules.py MODULES)"""
    sys.path.insert(0, app_paths.repo_path('tools', 'decomp'))
    import build_modules
    return sorted(build_modules.MODULES)


def build_with_switches(job, switches, work, discs=('S3',), plan=None, cat=None, cflags='', relink=True, scene_cflags=''):
    """rebuilds what the OPTIONS touch: the engine modules (relink: every one laid out from scratch with the switches,
    relink_engine(); else (packed) merged over the project's packed ones, or None when no module is touched; the folder
    is decomp_image.py's --modules) and the scene files of DISCS ({disc: folder}, decomp_image.py --scenes, and {disc:
    names}). PLAN and CAT (the build's plan and the catalog): a packed module with no room for the chosen code stops the
    build naming the optional items to turn off (no_room). CFLAGS: more compiler flags for the modules (the specials
    block's file id, -DSPEC_BLOCK_FILE=N); SCENE_CFLAGS: for the scene files (26 Nov 2026: the films' X1ENDING offsets,
    films.end_flags; before, the scene files got none of them)"""
    mods = switch_modules(switches, discs)
    scenes = build_scene_switches(job, switches, work, discs, scene_cflags)
    if relink: return relink_engine(job, switches, work, cflags), scenes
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
    # (24 Nov 2026) the rebuilt modules the project's packed folder lacks too: its set (9 Nov) has no X039, so the switches'
    # helpers in X039 (TURN_ORDER_STRIP's x039_ts_*, SAVE_UNIFIED's) never reached an S3 image, which ran the original X039's
    # bytes there (the all-switches sweep's free cursor faulted, the S3 Standalone's title with SAVE_UNIFIED too)
    for f in sorted(set(os.listdir(packed)) | set(os.listdir(rebuilt))):
        if f == 'manifest.json': continue
        mod = f.split('.')[0]                       # X013.BIN, X013.BIN.txt: the rebuilt module's own files
        src = os.path.join(rebuilt if mod in new else packed, f)
        if not os.path.exists(src): continue
        dst = os.path.join(merged, f)
        try: os.link(src, dst)
        except OSError: shutil.copy2(src, dst)
    have = {m['module'] for m in man}
    json.dump([new.get(m['module'], m) for m in man] + [m for k, m in sorted(new.items()) if k not in have],
              open(os.path.join(merged, 'manifest.json'), 'w'), indent=1)
    return merged, scenes


def build_revised_soundtrack(job, switches, work, merged):
    """Revised Soundtrack (REVISED_SOUNDTRACK, 28 Nov 2026) on an S3 build: the CSV's revised battle songs put in S3's own scene and
    front tables of the build's X002 (tools/music/revised_soundtrack.py), written under WORK -> [('X002.BIN', path)] for the
    image step's --file; nothing without the switch. The scenario banks' songs are the banks_build step's (the S1/S2 images)"""
    if 'REVISED_SOUNDTRACK' not in {sw_name(o) for o in switches}: return []
    sys.path.insert(0, app_paths.repo_path('tools', 'music'))
    import revised_soundtrack as rs
    src = os.path.join(merged, 'X002.BIN') if merged else os.path.join(app_paths.WORK, 'S3', 'X002.BIN')
    x2 = bytearray(open(src, 'rb').read())
    try:
        rep = rs.apply_s3(x2)
    except rs.Refused as e:
        raise Failed(wording.t('msg.build.revised_soundtrack_refused', why=str(e)))
    out = os.path.join(work, 'revised_soundtrack')
    os.makedirs(out, exist_ok=True)
    with open(os.path.join(out, 'X002.BIN'), 'wb') as f: f.write(x2)
    job.say(wording.t('msg.build.revised_soundtrack_done', count=len(rep) - 1))
    return [('X002.BIN', os.path.join(out, 'X002.BIN'))]


def item_text_spec(switches):
    """the text step's spec (tools/text/item_text.py parse_spec) for the switches: WEAPON_TEXT=N its mode, else
    RESISTANCE_ICONS the icon block alone, else '' (no step), then '+<key>' for each project line at a shared id whose switch is on
    (tools/text/shared_lines.py: Restored Friendships' Guard line, 2 Dec 2026); the rule is item_text.switch_spec's"""
    d = app_paths.repo_path('tools', 'text')
    if d not in sys.path: sys.path.insert(0, d)
    import item_text
    return item_text.switch_spec(switches or ())


PD_ART_SWITCHES = ('PD_PORTRAITS', 'FIX_SPRITES')


def pd_art_step(job, switches, work, merged, ctx):
    """(1 Dec 2026, core-pd) PD_PORTRAITS and FIX_SPRITES for a Scenario 3 image (tools/data/pd_art.py): the dialogue, status and menu
    faces and sprite sets read from the player's Scenario 3 and Premium Disc images into the build's folder; the arguments
    for decomp_image.py (--file for a file of the disc's size, --bigger for one that gained a sector) and the table words
    X022 needs written into MERGED's copy of it"""
    on = [x for x in PD_ART_SWITCHES if x in {o.split('=')[0] for o in switches}]
    if not on: return []
    out = os.path.join(work, 'pd_art')
    given = {t: (ctx['discs'].get(t) or {}).get('cue') for t in ('S1', 'S2', 'S3', 'PD')}
    cmd = [sys.executable, '-I', app_paths.repo_path('tools', 'data', 'pd_art.py'), 'build', out]
    if 'PD_PORTRAITS' in on: cmd.append('--portraits')
    if 'FIX_SPRITES' in on: cmd.append('--sprites')
    job.say(wording.t('msg.build.pd_art_reading'))
    if job.run(cmd, cwd=app_paths.REPO, env={'SF3_DISCS': json.dumps({k: v for k, v in given.items() if v})}):
        raise Failed(wording.t('msg.build.pd_art_failed'))
    plan = json.load(open(os.path.join(out, 'plan.json')))
    extra = []
    for n, p in sorted(plan['files'].items()): extra += ['--file', f'{n}={p}']
    for n, p in sorted(plan['bigger'].items()): extra += ['--bigger', f'{n}={p}']
    for mod in sorted(plan['patches']):
        if not merged or not os.path.isfile(os.path.join(merged, mod)): raise Failed(wording.t('msg.build.pd_art_failed'))
        patched = os.path.join(work, 'pd_art', mod)
        if job.run([sys.executable, '-I', app_paths.repo_path('tools', 'data', 'pd_art.py'), 'patch', os.path.join(out, 'plan.json'),
                    mod, os.path.join(merged, mod), patched], cwd=app_paths.REPO):
            raise Failed(wording.t('msg.build.pd_art_failed'))
        os.replace(patched, os.path.join(merged, mod))
    return extra


def shop_lists_step(job, plan, work, extra):
    """(14 Dec 2026, the Extended shop lists) a Scenario 3 image's shop lists from the owner's workbook (shop_inventories): the
    build's X023 (EXTRA's --modules folder) with S3's lists laid out anew by tools/data/shop_inventory.py (it may be longer:
    --bigger); nothing without the workbook"""
    g = shop_inventories(plan)
    wb, sets = g[SHOP_ENV], [q for q in g[SHOP_SETS_ENV].split(os.pathsep) if q]
    if not wb and not sets: return []
    mods = extra[extra.index('--modules') + 1] if '--modules' in extra else None
    src = given_file(extra, 'X023.BIN')[1] or (os.path.join(mods, 'X023.BIN') if mods else None)    # (an earlier step's X023 first)
    if not src or not os.path.isfile(src): raise Failed(wording.t('msg.build.shop_lists_failed'))
    out = os.path.join(work, 'shops', 'X023.BIN')
    job.say(wording.t('msg.build.shop_lists', name=', '.join(([os.path.basename(wb)] if wb else []) + [n for n, _ in shop_sets(plan)])))
    if job.run([sys.executable, '-I', app_paths.repo_path('tools', 'data', 'shop_inventory.py'), 'x023', wb or '-', src, out, '--tag', 'S3']
               + [a for q in sets for a in ('--set', q)], cwd=app_paths.REPO) or not os.path.isfile(out):
        raise Failed(wording.t('msg.build.shop_lists_failed'))
    return ['--bigger', f'X023.BIN={out}']


def s3_base_run(job, plan, ctx):
    d = ctx['discs']['S3']
    cue = d.get('cue')
    if not cue: raise Failed(wording.t('msg.build.your_scenario_3_image_has_no'))
    out_dir, prefix = ctx['output_dir'], ctx['prefix']
    os.makedirs(out_dir, exist_ok=True)
    job.say(wording.t('msg.build.building_output_name_from_game', output_name=plan["output_name"], game=d.get("game")))
    job.say(wording.t('msg.build.this_copies_your_disc_and_puts'))
    t = time.time()
    shop_check(job, plan, ('S3',))
    extra, spbk, bprep, bskip, cart, items = ['--layout'], None, None, None, None, None     # (P13) the files placed where their reads happen
    if plan.get('switches'):
        work = os.path.join(out_dir, 'build_work', os.path.basename(prefix))
        spbk = specials_block_id(plan['switches'], cue)          # the Extension on: X002 loads the block by this id
        bprep = added_file_ids(plan['switches'], cue).get(BPREP)  # (BATTLE_PREP) X002 loads the screen's file by this id
        bskip = added_file_ids(plan['switches'], cue).get(BSKIP)  # (MENU_BATTLE_SKIP) X007 reads Battle Skip's overlay by this id
        cart = added_file_ids(plan['switches'], cue).get(CART)    # (CART_CODE) X002 loads the cartridge code block by this id
        items = added_file_ids(plan['switches'], cue).get(ITEMS)  # (EXTENDED_ITEMS, xit2) the code block reads the item block by this id
        end_fl = films_mod().end_flags(plan['switches'], os.path.join(work, 'films'), linked_discs(ctx.get('discs')))   # X1ENDING's offsets
        merged, (scene_dirs, scene_names) = build_with_switches(job, plan['switches'], work, ('S3',), plan, ctx.get('catalog'),
                                                                cflags=' '.join(([f'-DSPEC_BLOCK_FILE={spbk}'] if spbk else [])
                                                                                + ([f'-DBPREP_FILE={bprep}'] if bprep else []) + ([f'-DBSKIP_FILE={bskip}'] if bskip else [])
                                                                                + ([f'-DCART_CODE_FILE={cart}'] if cart else [])
                                                                                + ([f'-DITEM_BLOCK_FILE={items}'] if items else []) + end_fl),
                                                                scene_cflags=' '.join(end_fl))
        if spbk: extra += ['--add', f'{SPBK}={build_specials_block(job, work, ctx.get("discs"), plan["switches"])}']
        if bprep: extra += ['--add', f'{BPREP}={build_bprep(job, plan["switches"], work, merged, ctx.get("discs"))}']
        extra += pd_art_step(job, plan['switches'], work, merged, ctx)       # (core-pd: before --modules is used: it patches X022 in it)
        if bskip: extra += ['--add', f'{BSKIP}={build_bskip(job, plan["switches"], work, merged)}']
        if cart: extra += ['--add', f'{CART}={build_cart(job, plan["switches"], work, merged, f"-DITEM_BLOCK_FILE={items}" if items else "")}']
        if items: extra += ['--add', f'{ITEMS}={build_items_block(job, plan["switches"], work, merged)}']
        if merged: extra += ['--modules', merged]
        if scene_dirs.get('S3'): extra += ['--scenes', scene_dirs['S3']]
        plan['rebuilt_scenes'] = scene_names
        eff = build_effects(job, plan['switches'], work, plan, ctx.get('catalog'))
        if eff: extra += ['--file', 'EFFECT.BIN=' + eff]
        for name, path in build_bestiary(job, plan['switches'], work, cue, merged):
            extra += ['--file', f'{name}={path}']
        for name, path in build_revised_soundtrack(job, plan['switches'], work, merged):
            extra += ['--file', f'{name}={path}']
        # the films (20 Nov 2026): one opening and one logo in S3's places, from the linked disc they belong to
        if any(o.split('=')[0] in films_mod().SWITCHES + (films_mod().NONE_SWITCH,) for o in plan['switches']):   # (No FMV: placeholders)
            f_rep, _, _ = films_mod().placement(plan['switches'], os.path.join(work, 'films'), linked_discs(ctx.get('discs')))
            for name, path in f_rep.items(): extra += ['--film', f'{name}={path}']     # (26 Nov 2026: any size; --file wants the disc's)
        spec = item_text_spec(plan['switches'])
        if spec:                                    # the text banks (tools/text/item_text.py, 24 Nov 2026)
            extra += ['--item-text', spec]
            tile = app_paths.load_settings().get('earth_tile')      # the owner's Negate tile (tools/text/earth_icon.py): the
            if tile: os.environ['SF3_EARTH_TILE'] = tile            # setting, else SF3_EARTH_TILE, else Work/reference/user_art
            elif EARTH_TILE_ENV is None: os.environ.pop('SF3_EARTH_TILE', None)     # (13 Dec 2026, review) a setting cleared since
            else: os.environ['SF3_EARTH_TILE'] = EARTH_TILE_ENV                     # isn't kept: the start's own value, or none
            s1 = (ctx.get('discs') or {}).get('S1') or {}
            if s1.get('cue'): extra += ['--s1-disc', s1['cue']]
        snd = sorted(o for o in plan['switches'] if o.startswith('FIX_SND_') and '=' not in o)
        if snd:
            job.say(wording.t('msg.build.building_the_sound_driver_with_count' if len(snd) != 1 else 'msg.build.building_the_sound_driver_with_count_one', count=len(snd)))
            extra += ['--sound-switches', ','.join(snd)]
        if 'FIX_TITLE_COLUMN' in plan['switches']:      # (15 Dec 2026, R6 P27) S3's title picture, column 0 as column 1 (tools/disc/title_logo.py)
            extra += ['--title-column']
    else:                                   # (24 Nov 2026) no switch: the engine laid out from scratch all the same
        work = os.path.join(out_dir, 'build_work', os.path.basename(prefix))
        extra += ['--modules', relink_engine(job, [], work)]
        eff = build_effects(job, [], work, plan, ctx.get('catalog'))      # (8 Dec 2026) None unless effects_all's default flip is on
        if eff: extra += ['--file', 'EFFECT.BIN=' + eff]
    extra += shop_lists_step(job, plan, work, extra)
    extra += table_pass_step(job, plan, work, extra)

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
    if bprep and added.get(BPREP) != bprep:  # (the same for the battle preparation screen's file)
        raise Failed(wording.t('msg.build.the_battle_preparation_screen_s_file_id', got=added.get(BPREP), want=bprep))
    if bskip and added.get(BSKIP) != bskip:  # (and Battle Skip's overlay)
        raise Failed(f"Battle Skip's overlay file id {added.get(BSKIP)} is not the one X007 was built with ({bskip})")
    if cart and added.get(CART) != cart:    # (and the cartridge code block)
        raise Failed(wording.t('msg.build.the_cartridge_code_block_s_file_id', got=added.get(CART), want=cart))
    if items and added.get(ITEMS) != items:  # (xit2: and Extended items' block)
        raise Failed(wording.t('msg.build.the_item_block_s_file_id', got=added.get(ITEMS), want=items))
    if not os.path.isfile(prefix + '.cue'): raise Failed(wording.t('msg.build.the_build_ended_but_no_image'))
    write_record(prefix, plan, ctx)
    job.result = {'image': prefix + '.cue', 'folder': out_dir, 'seconds': round(time.time() - t)}
    job.say(wording.t('msg.build.done_in_seconds_seconds_name_cue', seconds=round(time.time() - t), name=os.path.basename(prefix)), 'ok')


def switchless_mods(plan):
    """the chosen mods this builder can't build in (no switches: the builder only applies the engine switches).
    (4 Dec 2026) Not refused: the template's core items (its recipe builds them: the campaigns, Synchronology, the opening menu),
    items with settings (their valued switch comes from the setting, or the recipe reads it: Colour-blind colours, Quiet
    Walcuray, Friendship Counter, Film disc space, Rename characters) and, with Developer on, the planned items (the plan lists
    them as a warning)."""
    import catalog
    cat = catalog.load()
    passed = set(plan.get('planned') or []) if plan.get('planned_included') else set()
    passed |= edit_set_ids(plan, cat)          # (16 Dec 2026) edit sets: the X023 and table steps build them in (edit_set_issues refuses the rest)
    return [wording.t('msg.build.name_can_t_be_built_into', name=m['name']) for m in (cat.items.get(i) for i in plan.get('on', []))
            if m and m['kind'] == 'mod' and not m['switches'] and not m['off_switches']
            and not m.get('core') and not m.get('settings') and m['id'] not in passed]


def effects_all():
    """tools/decomp/effects_all.py (which EFFECT.BIN blocks a build takes from C: the switch EFFECTS_FROM_C, the default flip)"""
    d = app_paths.repo_path('tools', 'decomp')
    if d and d not in sys.path: sys.path.insert(0, d)
    import effects_all as m
    return m


def films_mod():
    """tools/disc/films.py (the films: which switch is which disc's film, where a build puts it)"""
    d = app_paths.repo_path('tools', 'disc')
    if d and d not in sys.path: sys.path.insert(0, d)
    import films
    films.CACHE_ROOT = build_cache_dir()          # (the compact film copies are kept with the build cache: every build reuses them)
    return films


def s3_films_check(plan):
    """(20 Nov 2026) the films a Scenario 3 recipe can't place yet: it puts one opening and one logo in S3's places (any
    linked disc's) but has no random pick (X002's OPT_FILM_PICK is built on the Definitive Standalones S1 / S2), no
    'none', and keeps S3's ending film"""
    sw = plan.get('switches') or []
    if not any(s.split('=')[0] in films_mod().SWITCHES for s in sw): return []    # (a build with no Films section)
    f, out = films_mod(), []
    if f.no_fmv(sw): return []                      # No FMV: nothing is placed (placeholders in S3's files)
    if len(f.chosen(sw, 'opening')) != 1: out.append(wording.t('msg.build.films.one_of_kind_opening'))
    if len(f.chosen(sw, 'logo')) != 1: out.append(wording.t('msg.build.films.one_of_kind_logo'))
    # (28 Nov 2026, O174) by name: the ending's switch is valued (FILM_END_S3=2, its Form), so `in sw` never matched
    if 'FILM_END_S3' not in [s.split('=')[0] for s in sw]: out.append(wording.t('msg.build.films.s3_ending_kept'))
    return out


def definitive_s3_check(plan):
    out = s3_base_check(plan)
    if out: return out
    return switchless_mods(plan) + s3_films_check(plan) + shop_problems(plan, ('S3',))


# ---------------------------------------------------------------------------------------------------------------
# definitive-s1 / definitive-s2 (16 Nov 2026): Definitive Standalone: Scenario One / Two, the scenario layer's images
# (docs/SCENARIO_BANKS.md 14). tools/decomp/banks_build.py's steps (copy, layer, the option-off modules, `new modules
# --opt`, relink, S3's scene files, `new S1|S2 --opt`, banks, image; cart1st when the image needs it) run with the
# player's choices (--switches) and the player's discs (SF3_DISCS: their Scenario 3 image, the scenario's, and the other
# scenario's, whose own items the shared item list carries: names and icons from it) into the build's own work folder
# (<output folder>/build_work/<image name>: BANKS_DIR, the copy of the project's code BANKS_NEW, BANKS_TMP); nothing is
# read from or written to the developer's Work/banks or his disc images. The engine modules are linked normally (the
# relink), not packed: X002, X008 and X013 have no packed room for SCENARIO_BANKS with the Definitive set, and the relink
# checks each part's room itself (its error names the function bytes against the room: room_figures). The code space
# bars' packed estimate doesn't apply to it (the plan says so: layouts()). The builds that don't depend on the choices
# (the option-off packed modules the relink follows, S3's scene files) and the scenario's scene files with the same
# choices are kept in <data folder>/banks_cache by what they are built from, so a later build reuses them.
# Read from the project, as the Base build reads its compiled engine: the port of the scenario (Work/port/<S>bank,
# tools/port/port_scenes.py's output), the original engine files (Work/S3, Work/<S>), the analysis of the original scene
# files (Work/decomp_build/<S>/originals).

BANK_SCENARIOS = {'definitive-s1': 'S1', 'definitive-s2': 'S2', 'definitive-pd': 'PD'}
OTHER_SCENARIO = {'S1': 'S2', 'S2': 'S1'}            # (the PD has none: its own disc carries everything it reads)
BANKS_TOOL = ('tools', 'decomp', 'banks_build.py')
SCENE_MINUTES = {'S1': 15, 'S2': 25, 'S3': 15, 'PD': 10}       # the scene builds' time on the developer's machine (16 Nov 2026)
CACHE_KEEP = 3                                       # builds kept per kind in banks_cache
# what the cached builds are made from, in the copy (besides each kind's C): the build tools and what they import
BUILD_TOOLS = tuple(f'tools/decomp/{n}.py' for n in ('scenes', 'hybrid', 'relink', 'build_modules', 'relink_modules',
                                                    'classify_check', 'option_index')) + \
    ('tools/sh2', 'tools/disc/iso.py', 'tools/text/x5lib.py', 'emu/paths.py', 'emu/classify_trace.py', 'tools/build_paths.py')


def banks_parts(scen):
    """[(label, path, ok)] of the project's files the scenario's build reads besides the discs and the C: the tools that
    make the scenario's content from the player's discs (22 Nov 2026), or, with SF3_WORK_COPIES=1, the developer's Work
    folder's copies"""
    if not app_paths.REPO: return []
    if scen == 'PD':                                 # (27 Nov 2026) the PD Standalone: the project's Work folder, as the nightly's
        if not app_paths.WORK: return []
        out = [(wording.t('msg.build.banks.part_port', scenario=wording.t('slot.PD')), _work('pdstand', 'port', 'scenes.json')),
               (wording.t('msg.build.banks.part_engine'), _work('pdstand', 'base', 'X002.BIN')),
               (wording.t('msg.build.banks.part_scenes', scenario=wording.t('slot.PD')), _work('decomp_build', 'PD', 'originals', 'index.json')),
               (wording.t('msg.build.the_image_tool'), app_paths.repo_path(*BANKS_TOOL))]
        return [(label, p, os.path.isfile(p)) for label, p in out]
    if not workdisc.use_work_copies():
        return [(wording.t('msg.build.fromdisc.part_port_tool'), app_paths.repo_path('tools', 'port', 'port_for_banks.py'), True),
                (wording.t('msg.build.the_image_tool'), app_paths.repo_path(*BANKS_TOOL), True)]
    if not app_paths.WORK: return []
    out = [(wording.t('msg.build.banks.part_port', scenario=wording.t('slot.' + scen)), _work('port', scen + 'bank', 'scenes.json')),
           (wording.t('msg.build.banks.part_engine'), _work('S3', 'X002.BIN')),
           (wording.t('msg.build.banks.part_own', scenario=wording.t('slot.' + scen)), _work(scen, 'X033.BIN')),
           (wording.t('msg.build.banks.part_scenes', scenario=wording.t('slot.' + scen)),
            _work('decomp_build', scen, 'originals', 'index.json'))]
    if scen == 'S1': out.append((wording.t('msg.build.banks.part_xlate'), _work('port', 'xlate_S1_S3.json')))
    out.append((wording.t('msg.build.the_image_tool'), app_paths.repo_path(*BANKS_TOOL)))
    return [(label, p, os.path.isfile(p)) for label, p in out]


def banks_ready(plan):
    """what the scenario's build needs before it can start: the project's files, the other scenario's disc"""
    if not app_paths.REPO or (workdisc.use_work_copies() and not app_paths.WORK):
        return [wording.t('msg.build.this_copy_of_the_builder_can')]
    scen = BANK_SCENARIOS[plan['recipe']]
    if scen == 'PD':                                 # the PD's files are made from the developer's Work folder for now
        if not workdisc.use_work_copies() or not app_paths.WORK: return [wording.t('msg.build.pd.needs_work')]
        return [wording.t('msg.build.banks.part_missing', label=label) for label, p, ok in banks_parts(scen) if not ok]
    out = [wording.t('msg.build.banks.part_missing', label=label) for label, p, ok in banks_parts(scen)
           if not (ok if workdisc.use_work_copies() else os.path.isfile(p))]
    other = OTHER_SCENARIO[scen]                     # (the plan lists it among the discs: recipe_discs)
    if not any(d['slot'] == other and d['ok'] for d in plan.get('discs') or []):
        out.append(wording.t('msg.build.banks.needs_other_disc', other=wording.t('slot.' + other)))
    return out


def banks_check(plan):
    scen = BANK_SCENARIOS.get(plan.get('recipe'))
    return banks_ready(plan) or switchless_mods(plan) + (shop_problems(plan, (scen,)) if scen in ('S1', 'S2') else [])


def banks_info(scen):
    """facts the Build tab shows under the summary: when the port was made, how long the build takes"""
    out = []
    if not workdisc.use_work_copies():
        out.append({'label': wording.t('msg.build.banks.part_port', scenario=wording.t('slot.' + scen)), 'ok': True,
                    'text': wording.t('msg.build.fromdisc.info')})
    else:
        for label, path, ok in banks_parts(scen)[:1]:
            out.append({'label': label, 'text': wording.t('msg.build.banks.made_when', when=_when(path)) if ok else
                        wording.t('msg.build.banks.not_made'), 'ok': ok})
    s3 = 0 if scen == 'PD' else SCENE_MINUTES['S3']      # (the PD's image has no S3 scene files)
    out.append({'label': wording.t('msg.build.banks.info_time'), 'ok': True,
                'text': wording.t('msg.build.banks.info_time_text', minutes=SCENE_MINUTES[scen] + s3 + 10,
                                  later=SCENE_MINUTES[scen] + 8)})
    out.append({'label': wording.t('ui.codespace.code_space'), 'ok': True, 'text': wording.t('msg.build.banks.info_room')})
    return out


# The disc's files (17 Nov 2026): GFS's directory table holds a fixed number of entries, so the switches that add a file
# (the HQ Bestiary's, the specials block, ...: banks_build.added_files) can run a scenario's disc out of room. The plan
# shows it as a limit before the build (catalog.plan, 'files'); banks_build's `image` still checks and stops for itself
_ROOM = {'cache': {}}
_ROOM_LOCK = __import__('threading').Lock()


def disc_room(recipe, switches, discs):
    """the directory of a Definitive Standalone S1 / S2 image as banks_build's `image` lays it out, worked out before the
    build: {scenario, files: the entries the image takes (the root's two, S3's places, the scenario's own files and those
    the switches add), place: where the build puts the table ('raml': work RAM-L from 0x0020B400; 'high': from 0x0020B800,
    when a text bank of the port ends past 0x0020B400 and is laid out tight, Scenario 2; 'cart': the 4 MB cartridge, when
    the player's Scenario 3 disc has the original Japanese text banks, which reach past it: banks_build.text_room),
    room: the table's entries there, cart_room: on the cartridge (where `image` puts the table when the files pass
    room), added: [(switch, [file names])]}. None for other recipes; files None (why: 'disc' or
    'port') before the player's Scenario 3 disc is linked (S3's directory is read from it, never the developer's) or
    without the project's port. banks_build's plan() runs in this process with SWITCHES (its globals saved and put back);
    the image's own check stays the final word"""
    scen = BANK_SCENARIOS.get(recipe)
    if not scen or scen == 'PD': return None        # (the PD's directory is S3's order with the layer, its bank file and the screen's)
    unknown = {'scenario': scen, 'files': None, 'why': 'port'}
    if not app_paths.REPO: return unknown
    s3 = linked_discs(discs).get('S3')
    if not s3: return dict(unknown, why='disc')
    wk = app_paths.WORK
    if not workdisc.use_work_copies():              # the port made from the player's discs by an earlier build, if any
        wk = workdisc.existing(scen, linked_discs(discs))
    if not wk: return unknown
    sw = sorted(set(switches or []))
    try:
        port = os.path.join(wk, 'port', scen + 'bank')
        key = (scen, tuple(sw), os.path.normcase(s3)) + tuple(
            os.path.getmtime(os.path.join(port, n)) for n in ('scenes.json', 'report.txt'))
    except OSError:
        return unknown
    if key in _ROOM['cache']: return _ROOM['cache'][key]
    with _ROOM_LOCK:
        for d in ('decomp', 'disc', 'text'):
            d = app_paths.repo_path('tools', d)
            if d not in sys.path: sys.path.insert(0, d)
        try:
            import banks_build as bb
            import iso, x5lib
        except Exception:
            return unknown
        names = ('SCEN', 'SC', 'PORT', 'OUT_BANKS', 'NEW_FILES', 'LAYER', 'OPT_OUT', 'OPT_FLAGS', 's3_files', 'WORK')
        saved = {n: getattr(bb, n) for n in names}
        i = None
        try:                                        # S3's root directory from the player's disc
            i = iso.Iso(x5lib.track1(s3))
            root = list(i.walk())
        except Exception:
            return dict(unknown, why='disc')
        finally:
            if i: i.f.close()

        def s3_files():
            return [(f['dirindex'], f['name']) for f in root]

        def flags(on):
            return ' '.join(['-DOPT_SCENARIO_BANKS=1'] + [f'-DOPT_{o}' if '=' in o else f'-DOPT_{o}=1' for o in on])
        try:
            bb.WORK = wk
            bb.use_scenario(scen)
            bb.PORT = os.path.join(wk, 'port', scen + 'bank')      # (use_scenario takes it from the tool's own WORK)
            bb.s3_files = s3_files
            bb.OPT_FLAGS = flags(sw)
            ids, _, _, _ = bb.plan()
            files = max(ids.values()) + 1           # (image: the root's records, '.', '..' and ids 2 ...)
            every = bb.added_files()
            added = []
            for o in sw:                            # each switch's own files: those that go when it is off
                bb.OPT_FLAGS = flags([x for x in sw if x != o])
                mine = [f for f in every if f not in bb.added_files()]
                if mine: added.append((sw_name(o), mine))
            # the table's place (banks_build.text_room's rule): S3's text banks on the player's disc (the original
            # Japanese ones reach past 0x0020B400: the cartridge), then the port's (X5 headed; one past it is laid out
            # tight and the table goes from 0x0020B800)
            japanese = any(bb.TEXT_AT + f['size'] > bb.DIR_RAML for f in root if f['name'].startswith('X5'))
            tight = False
            for p in glob.glob(os.path.join(bb.PORT, 'mod', '_?T*')):
                with open(p, 'rb') as f:
                    head = f.read(4)
                if len(head) == 4 and int.from_bytes(head, 'big') in bb.X5_HEADS and \
                        bb.TEXT_AT + os.path.getsize(p) > bb.DIR_RAML: tight = True
            place = 'cart' if japanese else 'high' if tight else 'raml'
            out = {'scenario': scen, 'files': files, 'place': place, 'added': added,
                   'room': bb.dir_entries({'cart': bb.DIR_CART, 'high': bb.DIR_HIGH, 'raml': bb.DIR_RAML}[place]),
                   'cart_room': bb.dir_entries(bb.DIR_CART)}
        except (Exception, SystemExit):
            out = unknown
        finally:
            for n, v in saved.items(): setattr(bb, n, v)
    if out is not unknown: _ROOM['cache'][key] = out
    return out


def _tree_sig(root, rels, contents=True, skip=()):
    """a hash of the files under ROOT's RELS (files or folders; SKIP: folders left out): their paths and contents (or,
    CONTENTS false, sizes and modified times)"""
    import hashlib
    h = hashlib.sha1()
    for rel in rels:
        p = os.path.join(root, rel)
        if os.path.isfile(p): files = [p]
        else:
            files = []
            for dp, dn, fn in os.walk(p):
                dn[:] = sorted(d for d in dn if d != '__pycache__' and
                               os.path.relpath(os.path.join(dp, d), root).replace(os.sep, '/') not in skip)
                files += [os.path.join(dp, f) for f in sorted(fn) if not f.endswith('.pyc')]
        for f in files:
            h.update(os.path.relpath(f, root).replace(os.sep, '/').encode() + b'\0')
            if contents:
                with open(f, 'rb') as fh: h.update(fh.read())
            else:
                st = os.stat(f); h.update(f'{st.st_size}:{int(st.st_mtime)}'.encode())
            h.update(b'\0')
    return h.hexdigest()


def _trv_text(job):
    """the generated transl_values_gen.h of this job (with_translation_values), '' when the build has none"""
    d = getattr(job, 'env', {}).get('CPATH') if job else None
    out = ''
    for n in (transl_values.GEN_NAME, friend_rates.GEN_NAME, restored_friends.GEN_VALUES, restored_friends.GEN_TYPES, weapon_colours.GEN_NAME,
              bookcase_sections.GEN_NAME):   # (the friendship rates, the restored types and the bookcase's rows are in the key too)
        p = os.path.join(d, n) if d else None
        if p and os.path.isfile(p): out += open(p, encoding='utf-8').read()
    return out


def _banks_keys(copy, scen, banks, switches, fw=None, trv=None):
    """the cache keys of the three cached builds: what each is built from. FW: the work folder made from the player's
    discs (workdisc): the files read there are hashed by content (the project's own Work folder: by size and time)"""
    tools = _tree_sig(copy, BUILD_TOOLS)
    inc = _tree_sig(copy, ('decomp/include',))
    s3c = _tree_sig(copy, ('decomp/s3/scenes',))
    mods = _tree_sig(copy, ('decomp/s3',), skip=('decomp/s3/scenes',))
    root = fw or app_paths.WORK
    work = lambda *p: _tree_sig(root, ['/'.join(p)], contents=bool(fw))
    own = _tree_sig(copy, (f'decomp/{scen.lower()}/scenes',))
    lmap = open(os.path.join(banks, 'layer', 'banks_map.h'), 'rb').read()
    flags = ','.join(sorted(switches))
    trv = _trv_text(trv)                             # (the translation's engine values: the C reads them in four modules)
    return {'modules': _sha('modules', tools, inc, mods, trv, _tree_sig(root, ['S3'], bool(fw), skip=('S3/scenes', 'S3/X1', 'S3/X5') if fw else ('S3/scenes',))),
            'S3': _sha('S3', tools, inc, s3c, work('S3', 'scenes'), 'relink-all'),   # (8 Dec 2026: banks_build relinks every S3 file that relinks; a build kept before was packed)
            scen: _sha(scen, tools, inc, s3c, own, lmap, flags, work('port', scen + 'bank', 'mod'),
                       work('port', scen + 'bank', 'scenes.json'), work('port', scen + 'bank', 'report.txt'))}


def build_cache_dir():
    """where the compile and link results are kept (tools/decomp/buildcache.py): SF3_BUILD_CACHE as set (a folder, or `off`), else
    <data folder>/build_cache -- beside banks_cache, kept between builds whatever work folder (from-disc folder) a build uses"""
    return os.environ.get('SF3_BUILD_CACHE') or os.path.join(app_paths.DATA_DIR, 'build_cache')


def _cached(job, kind, key, folder, build, say_cached):
    """FOLDER (a build) from <data folder>/banks_cache/<kind>/<key> when it is there, else BUILD() (its exit code) and
    kept there. Returns the exit code (0 when reused)"""
    root = os.path.join(app_paths.DATA_DIR, 'banks_cache', kind)
    d = os.path.join(root, key)
    if os.environ.get('SF3_BUILD_FRESH') == '1' or os.environ.get('SF3_DATA_ONLY') == '1':   # (24 Nov 2026, timing and identity
        return build()                                  # runs: build, neither read nor keep; a data-only build's stand-ins never are kept)
    if os.path.isfile(os.path.join(d, '.done')):
        if os.path.isdir(folder): shutil.rmtree(folder)
        shutil.copytree(d, folder, ignore=shutil.ignore_patterns('.done'))
        os.utime(os.path.join(d, '.done'))
        job.say(say_cached)
        return 0
    rc = build()
    if rc or not os.path.isdir(folder): return rc
    # keeping a copy is only a speed-up: a failure here never fails the build. The temporary copy is this process's
    # own (17 Nov 2026: two builds storing the same key at once raced on one '.tmp' folder and the second build failed)
    tmp = '%s.tmp%d' % (d, os.getpid())
    try:
        if os.path.isdir(tmp): shutil.rmtree(tmp)
        shutil.copytree(folder, tmp)
        with open(os.path.join(tmp, '.done'), 'w') as f: f.write(time.strftime('%Y-%m-%d %H:%M:%S') + ' ' + key)   # (the stamp; the key holds the tools' contents)
        if os.path.isfile(os.path.join(d, '.done')):
            shutil.rmtree(tmp)                      # another build stored the same key meanwhile: keep theirs
        else:
            if os.path.isdir(d): shutil.rmtree(d)
            os.rename(tmp, d)
        old = sorted((os.path.getmtime(os.path.join(root, k, '.done')), k) for k in os.listdir(root)
                     if os.path.isfile(os.path.join(root, k, '.done')))
        for _, k in old[:-CACHE_KEEP]: shutil.rmtree(os.path.join(root, k), ignore_errors=True)
    except OSError:
        shutil.rmtree(tmp, ignore_errors=True)
    return 0


# the relink's and the bank step's room errors (tools/decomp/relink_modules.py RelinkError, banks_build.put_in_region):
# (regex, figures(match) -> (need, room, key))
ROOM_RES = [
    (re.compile(r'functions need (\d+) bytes plus (\d+) of islands in the (\d+) left'),
     lambda m: (int(m.group(1)) + int(m.group(2)), int(m.group(3)), wording.key('msg.build.banks.room_figures'))),
    (re.compile(r'\((\d+) bytes\) finds no free part: \d+ bytes left in \d+ parts, the largest (\d+)'),
     lambda m: (int(m.group(1)), int(m.group(2)), wording.key('msg.build.banks.room_piece'))),
    (re.compile(r'is pinned .*?C \((\d+) bytes\) is larger than its slot \((\d+)\)'),
     lambda m: (int(m.group(1)), int(m.group(2)), wording.key('msg.build.banks.room_pinned'))),
    (re.compile(r'\((\d+) bytes\) finds no place before ([0-9A-F]{8}): the code needs more than the region holds'),
     lambda m: (int(m.group(1)), None, wording.key('msg.build.banks.room_figures'))),
]
PUT_RE = re.compile(r"(.*?): (\d+) bytes at ([0-9A-F]{8}) don't fit after the code \(([0-9A-F]{8})\) in the region "
                    r"\(to ([0-9A-F]{8})\)")


def room_figures(unit, why):
    """one sentence: the bytes UNIT's code needs against its room, from the tool's error WHY; None when it names none"""
    for rx, fig in ROOM_RES:
        m = rx.search(why)
        if m:
            need, room, key = fig(m)
            if room is None: return wording.t('msg.build.banks.room_no_figures', unit=unit, name=catalog_unit_name(unit), need=f'{need:,}')
            return wording.t(key, unit=unit, name=catalog_unit_name(unit), need=f'{need:,}', room=f'{room:,}')
    m = PUT_RE.search(why)
    if m:
        free = int(m.group(5), 16) - ((int(m.group(4), 16) + 3) & ~3)
        return wording.t('msg.build.banks.room_after', unit=unit, name=catalog_unit_name(unit), what=m.group(1),
                         need=f'{int(m.group(2)):,}', room=f'{max(0, free):,}')
    return None


def catalog_unit_name(u):
    import catalog
    return catalog.unit_name(u)


def room_failed(units, plan, cat):
    """the message for engine parts the relink or the bank step found no room in, UNITS [(unit, the tool's error)]: each
    part's figures (room_figures), then what to turn off (no_room, as the packed builds report it)"""
    figs = [f for f in (room_figures(u, why) for u, why in units) if f]
    advice = no_room(units, plan, cat, 'relinked')
    return ' '.join(figs + ([advice] if advice else [])) or None


def relink_modules_step(job, step, plan, ctx, env, fail, scenes=True):
    """banks_build.py's `relink` (the engine modules laid out afresh with the build's switches, each checked for room) -> the
    count laid out. Run twice in a build (25 Nov 2026, O73): right after the engine is compiled (a part with no room stops
    the build there, minutes in, not after S3's scene files, 10 more minutes), and again after them for the files the
    scene build changes. A part with no room raises Failed with its figures"""
    not_relinked, laid = [], []

    def relink_line(ln):
        m = re.match(r'(X\w+|1ST): NOT RELINKED: (.*)', ln)
        if m: not_relinked.append((m.group(1), m.group(2)))
        m = re.match(r'(\d+) relinked, (\d+) not', ln)
        if m: laid.append(int(m.group(1)))
    rc, _ = step(['relink'], say=wording.t('msg.build.banks.relink'), on_line=relink_line,
                 extra={'SCENES_OUT': os.path.join(env['BANKS_DIR'], 'new', 'S3'), 'SCENES_CACHE': env['BANKS_CACHE']} if scenes else None)
    if not_relinked:
        room = [(u, why) for u, why in not_relinked if room_figures(u, why) or NO_ROOM_RE.search(why)]
        if room: raise Failed(room_failed(room, plan, ctx.get('catalog')))
        raise Failed(wording.t('msg.build.banks.not_laid_out', parts=', '.join(f'{u} ({catalog_unit_name(u)})' for u, _ in not_relinked)))
    if rc or not laid: fail('relink')
    return laid


def space_check(job, dirs, discs, extra_gb=1.5):
    """the first thing a build does (25 Nov 2026): the drives the build writes to (DIRS: the output folder, the work folder,
    the temporary folder) have room for it. The image is a copy of the discs' files with more added, and the work folders
    hold the extracted discs and the engine's builds: about twice the discs' size and EXTRA_GB for the drives together
    (P: filled once and a build stopped at its end). Raises Failed naming the drive, what is free and what is needed"""
    size = sum(os.path.getsize(f) for d in (discs or {}).values() for f in [d.get('track1')] if f and os.path.isfile(f))
    need = 2 * size + int(extra_gb * 2 ** 30)
    by = {}
    for d in dirs:
        d = os.path.abspath(d)
        while d and not os.path.isdir(d) and os.path.dirname(d) != d: d = os.path.dirname(d)
        by.setdefault(os.path.splitdrive(d)[0].upper() or d, d)
    for drive, d in by.items():
        free = shutil.disk_usage(d).free
        if free < need:
            raise Failed(wording.t('msg.build.space_low', drive=drive or d, free=f'{free / 2 ** 30:.1f}', need=f'{need / 2 ** 30:.1f}'))
    job.say(wording.t('msg.build.space_ok', free=f'{min(shutil.disk_usage(d).free for d in by.values()) / 2 ** 30:.1f}', need=f'{need / 2 ** 30:.1f}'))


def _banks_run(job, plan, ctx, work, final):
    scen = BANK_SCENARIOS[plan['recipe']]
    pd = scen == 'PD'                                # (27 Nov 2026) the PD Standalone: this recipe's steps without S3's scene files
    sname = wording.t('slot.' + scen)
    given = linked_discs(ctx['discs'])
    for s in ('S3', scen) + (() if pd else (OTHER_SCENARIO[scen],)):
        if s not in given: raise Failed(wording.t('msg.build.banks.disc_missing', disc=wording.t('slot.' + s)))
    out_dir, prefix = ctx['output_dir'], ctx['prefix']
    os.makedirs(out_dir, exist_ok=True)
    space_check(job, [out_dir, app_paths.DATA_DIR, os.environ.get('TMP') or out_dir], ctx['discs'])
    if os.path.isdir(final): shutil.rmtree(final)         # a fresh copy and fresh builds (each stage's stamp is checked)
    if os.path.isdir(work): shutil.rmtree(work)
    banks, copy, tmp = (os.path.join(work, n) for n in ('banks', 'copy', 'tmp'))
    os.makedirs(tmp)
    # the scenario's content: the files, port and tables the tools made from the player's discs (22 Nov 2026: workdisc.py,
    # a folder of the builder's own, kept by the discs it is made from), else (SF3_WORK_COPIES=1) the project's Work folder
    if pd and not workdisc.use_work_copies(): raise Failed(wording.t('msg.build.pd.needs_work'))
    if workdisc.use_work_copies(): fw = fwkey = None
    else: fw, fwkey = workdisc.prepare(job, scen, given, tmp)
    # (SF3_DISC: emu/paths.py's Scenario 3 image, which no step reads today; the player's, so none ever reads the dev's)
    env = {'SF3_WORK': fw or app_paths.WORK, 'SF3_DISCS': json.dumps(given), 'SF3_DISC': ctx['discs']['S3'].get('track1') or '',
           'BANKS_DIR': banks, 'BANKS_NEW': copy,
           'BANKS_REF': app_paths.REPO, 'BANKS_COPY_DIRS': 'tools,emu', 'BANKS_TMP': tmp, 'TMP': tmp, 'TEMP': tmp, 'TMPDIR': tmp,
           'BANKS_CACHE': os.path.join(app_paths.DATA_DIR, 'banks_cache', 'analysis'),
           'SF3_BUILD_CACHE': build_cache_dir(), **shop_inventories(plan), **table_env(plan)}
    switches = list(plan.get('switches') or [])
    if scen in ('S1', 'S2'): shop_check(job, plan, (scen,), fw)
    common = ['--scenario', scen, '--switches', ','.join(switches)]
    tool = [sys.executable, '-I', app_paths.repo_path(*BANKS_TOOL)]
    d3, ds = ctx['discs']['S3'], ctx['discs'][scen]
    job.say(wording.t('msg.build.banks.building', output_name=plan['output_name'], game=d3.get('game'), scenario_game=ds.get('game')))
    job.say(wording.t('msg.build.banks.how', scenario=sname))
    t = time.time()

    def step(args, say=None, on_line=None, extra=None):
        """runs a banks_build step (SAY first, ON_LINE sees its lines; EXTRA: more of its environment) -> (exit code, its lines)"""
        if say: job.say(say)
        seen = []
        def ol(ln):
            seen.append(ln)
            if on_line: on_line(ln)
        rc = job.run(tool + args + common, cwd=app_paths.REPO, env=dict(env, **extra) if extra else env, on_line=ol)
        return rc, seen

    def fail(doing):
        raise Failed(wording.t('msg.build.banks.step_failed', step=wording.t('msg.build.banks.doing.' + doing, scenario=sname)))

    # the copy of the project's code, the layer (S1's layer is the map every build names its entry points by)
    if step(['copy'], wording.t('msg.build.banks.copy'))[0]: fail('copy')
    job.say(wording.t('msg.build.banks.layer', scenario=sname))
    for s in (['S1'] if scen == 'S1' else ['S1', scen]):
        if job.run(tool + ['layer', '--scenario', s, '--switches', ','.join(switches)], cwd=app_paths.REPO, env=env):
            fail('layer')
    # (the PD's builds are not kept by their inputs: the compile cache makes a second build quick all the same)
    keys = None if pd else _banks_keys(copy, scen, banks, switches, fw, job)
    # the engine with no switch (the relink follows its packed report)
    if pd: rc = step(['new', 'modules'], wording.t('msg.build.banks.base_modules'))[0]
    else:
        rc = _cached(job, 'modules', keys['modules'], os.path.join(banks, 'new', 'modules'),
                     lambda: step(['new', 'modules'], wording.t('msg.build.banks.base_modules'))[0],
                     wording.t('msg.build.banks.base_modules_cached'))
    if rc: fail('base')
    # the engine parts with the switches (1ST is the image's; the others are relinked next), then the relink
    nopt = len(switches)
    changes = wording.t('msg.build.change_count' if nopt != 1 else 'msg.build.change_count_one', count=nopt)
    rc, _ = step(['new', 'modules', '--opt'], wording.t('msg.build.banks.modules', changes=changes))
    if rc:
        log = os.path.join(banks, 'new_opt', 'modules', 'build.log')
        lines = open(log, encoding='utf-8', errors='replace').read().splitlines() if os.path.isfile(log) else []
        failed = [(m.group(1), m.group(2)) for m in (re.match(r'(X\w+|1ST): FAILED (.*)', ln) for ln in lines) if m]
        full = [(u, why) for u, why in failed if NO_ROOM_RE.search(why)]
        raise Failed((full and no_room(full, plan, ctx.get('catalog'))) or wording.t('msg.build.banks.step_failed',
                     step=wording.t('msg.build.banks.doing.modules')))
    if not pd:
        relink_modules_step(job, step, plan, ctx, env, fail)       # (the fit check: see its docstring)
        # S3's scene files (no switch: the image's S3 scenes are the boot's), first: the relink reads their build, which functions
        # of the scene files are in C (classify_check.scene_units: SCENES_OUT, and the analysis cache SCENES_CACHE)
        rc = _cached(job, 'S3', keys['S3'], os.path.join(banks, 'new', 'S3'),
                     lambda: step(['new', 'S3'], wording.t('msg.build.banks.s3_scenes', minutes=SCENE_MINUTES['S3']))[0],
                     wording.t('msg.build.banks.s3_scenes_cached'))
        if rc: fail('s3_scenes')
    laid = relink_modules_step(job, step, plan, ctx, env, fail, scenes=not pd)
    job.say(wording.t('msg.build.banks.relinked', count=laid[-1]))
    # (S3's scene files are built before the relink: above)
    ran = []                                                         # (built now, not reused: say how many)
    scenes_dir = os.path.join(banks, 'new_opt_pd' if pd else 'new_opt', scen)     # (banks_build SCENARIOS['PD']: its own folders)
    build_scenes = lambda: ran.append(1) or step(['new', scen, '--opt'], wording.t('msg.build.banks.scenes', scenario=sname,
                                                                                  minutes=SCENE_MINUTES[scen], changes=changes))[0]
    rc = build_scenes() if pd else _cached(job, scen, keys[scen], scenes_dir, build_scenes,
                                           wording.t('msg.build.banks.scenes_cached', scenario=sname))
    log = os.path.join(scenes_dir, 'build.log')        # (banks_build shows only a step's last lines)
    text = open(log, encoding='utf-8', errors='replace').read() if os.path.isfile(log) else ''
    built = [int(m.group(1)) for m in re.finditer(r'^(\d+) files built, \d+ functions in C', text, re.M)]
    if rc:
        bad = sorted({os.path.basename(m.group(1)).upper().replace('.C', '.BIN')
                      for m in re.finditer(r'(\S+\.c): --pack-keep: .*carries build option code', text)})
        if bad:
            idx = option_index()
            sw = sorted({o for o in switches for n in bad if n[:-4] in idx.get(sw_name(o), {}).get('scenes', {}).get(scen, [])})
            raise Failed(wording.t('msg.build.the_scene_files_files_can_t' if len(bad) != 1 else 'msg.build.the_scene_file_files_can_t_one',
                                   files=', '.join(bad), switches=', '.join(sw) or changes))
        fail('scenes')
    if built and ran: job.say(wording.t('msg.build.banks.scenes_built', count=built[-1], scenario=sname))
    # the bank files and the scenario's own builds of the battle modules, then the image (cart1st when it needs it)
    room = []

    def banks_line(ln):
        m = PUT_RE.search(ln)
        if m:
            u = re.search(r'\b(X\d{3})\b', m.group(1))
            if u: room.append((u.group(1), ln))
    rc, _ = step(['banks'], wording.t('msg.build.banks.banks', scenario=sname), banks_line)
    if rc:
        if room: raise Failed(room_failed(room, plan, ctx.get('catalog')))
        fail('banks')
    info_ = {}

    def image_line(ln):
        # (17 Nov 2026) the 1ST for the directory table's place: cart1st (the RAM cartridge) or high1st (work RAM-L after
        # a text bank laid out tight: Scenario 2 from the translation)
        m = re.search(r'run `(cart1st|high1st)` first', ln)
        if m: info_['first'] = m.group(1)
        if 'the RAM CARTRIDGE' in ln: info_['cart'] = True
        m = re.match(r'image: .*\((\d+) S3 files replaced, (\d+) added\)', ln)
        if m: info_['counts'] = (int(m.group(1)), int(m.group(2)))
    rc, _ = step(['image', '--out', prefix], wording.t('msg.build.banks.image', scenario=sname), image_line)
    if rc and info_.get('first'):
        first = info_.pop('first')
        if step([first], wording.t('msg.build.banks.' + first))[0]: fail(first)
        rc, _ = step(['image', '--out', prefix], None, image_line)
    if rc: fail('image')
    if not os.path.isfile(prefix + '.cue'): raise Failed(wording.t('msg.build.the_build_ended_but_no_image'))
    if info_.get('counts'):
        job.say(wording.t('msg.build.banks.image_written', replaced=info_['counts'][0], added=info_['counts'][1], scenario=sname))
    if info_.get('cart'): job.say(wording.t('msg.build.banks.needs_cart'))
    sd = scenes_dir                                                 # (as the S3 recipe's record: {disc: [names]})
    plan['rebuilt_scenes'] = {scen: sorted(f[:-4] for f in os.listdir(sd) if f.startswith('X1') and f.endswith('.BIN'))}
    write_record(prefix, plan, ctx, needs_cart=bool(info_.get('cart')), build=_remap(build_facts(banks, copy, scen), work, final))
    job.result = {'image': prefix + '.cue', 'folder': out_dir, 'seconds': round(time.time() - t), 'needs_cart': bool(info_.get('cart'))}
    job.say(wording.t('msg.build.banks.done', minutes=round((time.time() - t) / 60), name=os.path.basename(prefix)), 'ok')


# ---------------------------------------------------------------------------------------------------------------
# the temporary work folder on the fast disk (1 Dec 2026, sheet IO1): a build's work folder (banks, copy, tmp: its compile
# and link results, the copies of the caches, the work-disc copy) is read and written during the build only; the output
# folder's disk (a hard disk) was its bottleneck. SF3_BUILD_WORK_FAST names a folder on another (fast) disk (default: this PC's,
# tools/build_paths.py FAST_WORK, used only where its parent folder is; empty: off; no such disk: off): the build runs in <it>/<name>.<pid>, and when it ends (done or
# not) the few files other tools read afterwards (layer/, images/, every flags.txt of banks/) are copied to
# <output folder>/build_work/<name>/banks as before, and the fast folder is deleted. Folders of a build that died (older
# than FAST_STALE_HOURS) are swept at the next build. A plain copy, no link: nothing can follow a link into the other disk.

FAST_ENV, FAST_STALE_HOURS = 'SF3_BUILD_WORK_FAST', 12
EARTH_TILE_ENV = os.environ.get('SF3_EARTH_TILE')        # (the Builder's start's own, before any build sets it from the setting)
SHOP_ITEM, SHOP_ENV = 'extended-shop-lists', 'SF3_SHOP_INVENTORIES'
SHOP_ENV_START = os.environ.get(SHOP_ENV)                # (the Builder's start's own, as EARTH_TILE_ENV)
SHOP_SETS_ENV, SHOP_SET_FILE = 'SF3_SHOP_SETS', 'tables/shop_inventories.csv'     # (16 Dec 2026) the data editor's edit sets


def shop_inventories(plan):
    """(14 Dec 2026, the Extended shop lists: tools/data/shop_inventory.py) {SF3_SHOP_INVENTORIES: the owner's shop inventories
    workbook, SF3_SHOP_SETS: the ticked edit sets' shop files} for the steps that build X023: the setting shop_inventories,
    else SF3_SHOP_INVENTORIES as the Builder started with it, and the sets (shop_sets), when the plan has the item on; else
    both '' (every shop list as the disc has it). Never searched for (a developer's build is a setup's build)"""
    p = shop_workbook()
    on = SHOP_ITEM in (plan.get('on') or [])
    return {SHOP_ENV: p if p and on else '', SHOP_SETS_ENV: os.pathsep.join(q for _, q in shop_sets(plan)) if on else ''}


def shop_sets(plan, cat=None):
    """(16 Dec 2026, the data editor: docs/DATA_EDITOR.md) [(name, path)] of the shop files of the player's mods ticked in PLAN
    whose files hold tables/shop_inventories.csv (the edit sets), in the Mods step's order: the load order, then the order and
    name the step shows them by (catalog.tree). A later set's list replaces an earlier one (shop_inventory.combine)"""
    return [(m['name'], q) for m, q in shop_set_mods(plan, cat)]


def shop_set_mods(plan, cat=None):
    """shop_sets' [(the mod, path)]"""
    out = []
    for m in ticked_player_mods(plan, cat):
        for f in m.get('files') or []:
            if f.get('path') == SHOP_SET_FILE and f.get('category') == 'tables' and f.get('action', 'replaces') == 'replaces':
                out.append((m, os.path.join(m['_dir'], *SHOP_SET_FILE.split('/'))))
    return out


def ticked_player_mods(plan, cat=None):
    """the player's mods ticked in PLAN, in the Mods step's order: the load order, then the order and name the step shows them
    by (catalog.tree)"""
    on = plan.get('on') or []
    if not on: return []
    import catalog
    cat = cat or catalog.load()
    ms = [cat.items[i] for i in on if i in cat.items and cat.items[i].get('_user')]
    return sorted(ms, key=lambda m: (cat.load_order(m), m['_sort'], m['name'].lower()))


def table_sets(plan, cat=None):
    """(16 Dec 2026, the data editor) [(name, [(table, path)])] of the ticked player's mods with files of the action "changes"
    (a table's override rows: catalog.table_changes_problems), in the Mods step's order (tools/data/merge.py apply_sets)"""
    out = []
    for m in ticked_player_mods(plan, cat):
        fs = [(f['path'].split('/')[-1][:-4], os.path.join(m['_dir'], *f['path'].split('/')))
              for f in m.get('files') or [] if f.get('action') == 'changes']
        if fs: out.append((m['name'], fs))
    return out


def table_notes(plan, cat=None):
    """(16 Dec 2026) the Mods step's notes before the build: a cell that a later edit set changes again, after data/overrides
    or an earlier set (the later value is the one built: merge.apply_sets), as plan issues (warn: they don't stop the build)"""
    sets = table_sets(plan, cat)
    if not sets: return []
    import csv
    d = app_paths.repo_path('tools', 'data')
    if not d or not os.path.isfile(os.path.join(d, 'merge.py')): return []
    if d not in sys.path: sys.path.insert(0, d)
    import merge
    od = app_paths.repo_path('data', 'overrides')
    srcs = [('data/overrides', [(t, os.path.join(od, t + '.csv')) for t in sorted({t for _, fs in sets for t, _ in fs})])] + sets
    touched, notes = {}, []
    for name, fs in srcs:
        for t, path in fs:
            try: rows = list(csv.DictReader(open(path, encoding='utf-8-sig', newline='')))
            except (OSError, UnicodeDecodeError): continue
            for r in rows:
                k = merge.id_key(r.get('sf3sync_id'))
                for c, v in r.items():
                    if c in ('sf3sync_id', 'note', 'based_on') or not c or not (v or '').strip(): continue
                    was = touched.get((t, k, c))
                    if was and was != name:
                        notes.append(wording.t('msg.plan.edit_set_value_replaced', table=t, id=r['sf3sync_id'], column=c, name=name, was=was))
                    touched[t, k, c] = name
    return [{'level': 'warn', 'text': n, 'tech': 'merge.apply_sets'} for n in notes]


def edit_set_ids(plan, cat=None):
    """the ids of the ticked mods that are edit sets: every file a table's changes (the action "changes") or the shop lists,
    or none in a set the data editor made (its mark x-edit-set: an empty set).
    No engine switches, yet built in (switchless_mods): what a build can't apply of them is refused by name
    (edit_set_issues)"""
    import catalog
    cat = cat or catalog.load()
    return {i for i in plan.get('on') or [] if i in cat.items and cat.items[i].get('_user')
            and (cat.items[i].get('files') or cat.items[i].get('x-edit-set'))      # (an empty edit set: nothing to build, nothing refused)
            and all(f.get('category') == 'tables' and (f.get('action') == 'changes' or f.get('path') == SHOP_SET_FILE)
                    for f in cat.items[i].get('files') or [])}


TABLE_ENV = 'SF3_TABLE_SETS'            # (16 Dec 2026) the ticked edit sets' tables folders: tools/data/table_pass.py


def table_pass_mod():
    d = app_paths.repo_path('tools', 'data')
    if d and d not in sys.path: sys.path.insert(0, d)
    import table_pass
    return table_pass


def table_set_dirs(plan, cat=None):
    """[(mod, tables folder)] of the ticked mods with table changes (the action "changes"), in the Mods step's order"""
    out = []
    for m in ticked_player_mods(plan, cat):
        if any(f.get('action') == 'changes' for f in m.get('files') or []):
            out.append((m, os.path.join(m['_dir'], 'tables')))
    return out


def table_env(plan, cat=None):
    """{SF3_TABLE_SETS: the ticked edit sets' tables folders, os.pathsep between them} for the steps that write the tables
    (banks_build: X002 and the banks' item rows; table_pass_step: a Scenario 3 image's X002); '' without one"""
    return {TABLE_ENV: os.pathsep.join(d for _, d in table_set_dirs(plan, cat))}


def edit_set_issues(plan, cat=None):
    """(16 Dec 2026, the lead's condition 6) what a build can't apply of the ticked edit sets' table changes (the other tables,
    an item's name or description, a scenario's own value, a new entry) and the values outside their columns' ranges
    (tools/data/table_pass.py scan), as plan issues on the set (bad: the build is refused, and the Mods step shows it there)"""
    out = []
    for m, d in table_set_dirs(plan, cat):
        for p in table_pass_mod().scan([d])[0]:
            out.append({'level': 'bad', 'item': m['id'], 'text': wording.t('msg.plan.edit_set_problem', problem=p),
                        'tech': 'tools/data/table_pass.py scan'})
    return out


def given_file(extra, name):
    """(17 Dec 2026, the lead's review) the decomp_image.py argument in EXTRA that gives the disc file NAME, as decomp_image
    takes it (its --file arguments in order, the last one a name has wins, then its --bigger ones): (index of its value in
    EXTRA, path), else (None, None). A step that changes a file an earlier step already gives reads that one"""
    got = (None, None)
    for opt in ('--file', '--bigger'):
        for i in range(len(extra) - 1):
            if extra[i] == opt:
                n, _, p = extra[i + 1].partition('=')
                if n.strip().upper() == name.upper(): got = (i + 1, p)
    return got


def table_pass_step(job, plan, work, extra):
    """(16 Dec 2026) a Scenario 3 image's X002 with the ticked edit sets' item changes (tools/data/table_pass.py x002: the
    table's place from the build's map, only the cells the sets change); nothing without a set. (17 Dec 2026, the lead's
    review) It reads the X002 an earlier step already gives (Revised Soundtrack's --file) and takes that argument's place,
    so the image has one X002 with both; the map is the build's (the songs change data, not where it is)"""
    sets = [q for q in table_env(plan)[TABLE_ENV].split(os.pathsep) if q]
    if not sets: return []
    mods = extra[extra.index('--modules') + 1] if '--modules' in extra else None
    built = os.path.join(mods, 'X002.BIN') if mods else None
    at, src = given_file(extra, 'X002.BIN')
    src = src or built
    if not built or not os.path.isfile(src) or not os.path.isfile(built + '.map') or os.path.getsize(src) != os.path.getsize(built):
        raise Failed(wording.t('msg.build.table_pass_failed'))
    out = os.path.join(work, 'tables', 'X002.BIN')
    job.say(wording.t('msg.build.table_pass', name=', '.join(m['name'] for m, _ in table_set_dirs(plan))))
    if job.run([sys.executable, '-I', app_paths.repo_path('tools', 'data', 'table_pass.py'), 'x002', src, built + '.map', out]
               + [a for q in sets for a in ('--set', q)], cwd=app_paths.REPO) or not os.path.isfile(out):
        raise Failed(wording.t('msg.build.table_pass_failed'))
    if at is not None:
        extra[at] = f'X002.BIN={out}'           # (one X002 argument: the earlier step's, now with the item changes too)
        return []
    return ['--file', f'X002.BIN={out}']


def shop_merged(fw=None):
    """the merged tables a room estimate reads before a build (FW: the build's folder from the discs, else the project's Work):
    the folder, or None (then only the build's own check counts the room)"""
    for w in (fw, app_paths.WORK):
        d = os.path.join(w, 'data', 'merged') if w else None
        if d and os.path.isfile(os.path.join(d, 'shop_lists.csv')): return d
    return None


def shop_notes(plan):
    """(16 Dec 2026) the plan's notes on the shop lists: a list that a later edit set names again (it replaces the earlier
    one), as plan issues (warn: they don't stop the build), shown before the build"""
    g = shop_inventories(plan)
    sets = [q for q in g[SHOP_SETS_ENV].split(os.pathsep) if q]
    if not sets: return []
    d = app_paths.repo_path('tools', 'data')
    if d and d not in sys.path: sys.path.insert(0, d)
    import shop_inventory
    try: notes = shop_inventory.combine(g[SHOP_ENV] or None, sets, moves=True)[1]
    except Exception: return []
    return [{'level': 'warn', 'text': wording.t('msg.plan.edit_set_list_replaced', scenario=tag, list=shop_inventory.shop_name(row), name=name, was=was),
             'tech': 'shop_inventory.combine'} for tag, row, name, was in notes]


def shop_workbook(settings=None):
    """(14 Dec 2026, round 102 SH4) the owner's shop inventories workbook given to the Builder: the setting shop_inventories, else
    SF3_SHOP_INVENTORIES as the Builder started; '' when none. Given, it switches Extended shop lists on (its auto rule "given")"""
    s = settings if settings is not None else app_paths.load_settings()
    return (s.get('shop_inventories') or '').strip() or (SHOP_ENV_START or '').strip()


def shop_problems(plan, tags):
    """the plan's problems with the shop lists for TAGS: the workbook's (a missing file, a name not on the Items sheet, a list
    over the maximum: tools/data/shop_inventory.py read_workbook) and the edit sets' (read_set), and, with an edit set, a bank's room where
    the merged tables are at hand (room_need: the estimate the data editor shows), in the plan's words; [] without either"""
    g = shop_inventories(plan)
    wb, sets = g[SHOP_ENV], [q for q in g[SHOP_SETS_ENV].split(os.pathsep) if q]
    if not wb and not sets: return []
    if wb and not os.path.isfile(wb): return [wording.t('msg.plan.shop_lists_problem', problem=wording.t('msg.plan.shop_lists_missing', path=wb))]
    d = app_paths.repo_path('tools', 'data')
    if d and d not in sys.path: sys.path.insert(0, d)
    import shop_inventory
    try:
        lists, _, problems = shop_inventory.combine(wb or None, sets, tuple(tags))
        merged = shop_merged() if sets else None        # (17 Dec 2026, the lead's review: the workbook alone is checked as on main)
        if merged and not problems:
            rows = shop_inventory.merged_rows(merged)
            problems += [p for t in tags for p in [shop_inventory.room_need(t, lists.get(t, {}), *rows)[1]] if p]
    except Exception as e:                      # (an unreadable file: zip, XML or a missing sheet part)
        problems = [f'{os.path.basename(wb or sets[0])}: {e}']
    key = 'msg.plan.shop_lists_given_problem' if sets else 'msg.plan.shop_lists_problem'     # (the workbook alone: its words as before)
    return [wording.t(key, problem=p) for p in problems]


def shop_check(job, plan, tags, fw=None):
    """the workbook's and the edit sets' lists for TAGS checked before the build starts (names, the per-list maximum, and a
    bank's room estimated from the merged tables when they are at hand: FW, the build's folder from the discs, else the
    project's Work; shop_inventory.py check); a problem stops it here, not after the modules are built. Nothing without either; the room only with an edit set"""
    g = shop_inventories(plan)
    wb, sets = g[SHOP_ENV], [q for q in g[SHOP_SETS_ENV].split(os.pathsep) if q]
    if not wb and not sets: return
    job.say(wording.t('msg.build.shop_lists', name=', '.join(([os.path.basename(wb)] if wb else []) + [n for n, _ in shop_sets(plan)])))
    cmd = [sys.executable, '-I', app_paths.repo_path('tools', 'data', 'shop_inventory.py'), 'check', wb or '-']
    for q in sets: cmd += ['--set', q]
    merged = shop_merged(fw) if sets else None          # (the workbook alone: main's check, no room estimate)
    if merged: cmd += ['--merged', merged]
    for t in tags: cmd += ['--tag', t]
    if job.run(cmd, cwd=app_paths.REPO): raise Failed(wording.t('msg.build.shop_lists_failed'))


def work_name(prefix):
    return re.sub(r'[^A-Za-z0-9._-]+', '_', os.path.basename(prefix)).strip('_')


def fast_work_root(out_dir, ctx=None):
    """the fast disk's folder for temporary work folders, or None (off: the variable empty, no such disk, the output folder on that
    disk already, a data-only or layout-recording build, which read the whole work folder afterwards)"""
    root = os.environ.get(FAST_ENV)
    if root is None:                # (13 Dec 2026, review) the default only where its folder's parent is there (the developer's
        bp = build_paths()          # computer): never a player's D: drive
        root = bp.fast_work_default() if bp else ''
    if not root or (ctx or {}).get('no_fast') or (ctx or {}).get('data_only'): return None
    drive = os.path.splitdrive(root)[0]
    if not drive or not os.path.isdir(drive + os.sep): return None
    if os.path.normcase(os.path.splitdrive(os.path.abspath(out_dir))[0]) == os.path.normcase(drive): return None
    try:
        os.makedirs(root, exist_ok=True)
        for n in os.listdir(root):
            d = os.path.join(root, n)
            if os.path.isdir(d) and time.time() - os.path.getmtime(d) > FAST_STALE_HOURS * 3600: shutil.rmtree(d, ignore_errors=True)
    except OSError:
        return None
    return root


def _remap(build, work, final):
    """the record's build facts with the work folder's path as the output folder's (the files were copied there)"""
    if build and build.get('banks') and work != final:
        b = os.path.abspath(build['banks'])
        if os.path.normcase(b).startswith(os.path.normcase(os.path.abspath(work))):
            build['banks'] = os.path.join(final, b[len(os.path.abspath(work)):].lstrip('\\/'))
    return build


def keep_after_build(work, final):
    """copies what tools read after a build (banks/layer, banks/images, banks/**/flags.txt) from WORK to FINAL, in the same places;
    image_files.json names the folder it was made in: FINAL's"""
    src = os.path.join(work, 'banks')
    # (1 Dec 2026) bankfiles/bprep too: emu/battle_prep_play.py --bprep reads the screen's built overlay map from there
    # (every scenario's own: bankfiles_S2/bprep, bankfiles_PD/bprep, bprep_s3 hold their own pictures)
    # (14 Dec 2026) shops too: the build record names S3's X023 with the workbook's lists there (Extended shop lists)
    subs = ['layer', 'images'] + [os.path.relpath(p, src) for p in glob.glob(os.path.join(src, 'bankfiles*', 'bprep')) + glob.glob(os.path.join(src, 'bprep_s3')) + glob.glob(os.path.join(src, 'bestiary_s3')) + glob.glob(os.path.join(src, 'bankfiles*', 'bskip')) + glob.glob(os.path.join(src, 'bskip_s3')) + glob.glob(os.path.join(src, 'shops'))]
    for sub in subs:
        if os.path.isdir(os.path.join(src, sub)): shutil.copytree(os.path.join(src, sub), os.path.join(final, 'banks', sub), dirs_exist_ok=True)
    for root, _, files in os.walk(src):
        if 'flags.txt' in files:
            rel = os.path.relpath(root, src)
            if rel.split(os.sep)[0] in ('layer', 'images'): continue
            os.makedirs(os.path.join(final, 'banks', rel), exist_ok=True)
            shutil.copy2(os.path.join(root, 'flags.txt'), os.path.join(final, 'banks', rel, 'flags.txt'))
    for p in glob.glob(os.path.join(final, 'banks', 'images', '*', 'image_files.json')):
        try:
            j = json.load(open(p, encoding='utf-8'))
            j['banks'] = os.path.join(final, 'banks')
            with open(p, 'w', encoding='utf-8', newline='\n') as f: json.dump(j, f, indent=1)
        except (OSError, ValueError): pass


def on_fast_disk(run_body):
    """RUN_BODY(job, plan, ctx, work, final) as a recipe's run: its work folder on the fast disk when there is one"""
    def go(job, plan, ctx):
        out_dir = ctx['output_dir']
        final = os.path.join(out_dir, 'build_work', work_name(ctx['prefix']))
        root = fast_work_root(out_dir, ctx)
        if not root: return run_body(job, plan, ctx, final, final)
        work = os.path.join(root, '%s.%d' % (work_name(ctx['prefix']), os.getpid()))
        try:
            return run_body(job, plan, ctx, work, final)
        finally:
            try:
                if os.path.isdir(os.path.join(work, 'banks')): keep_after_build(work, final)
            finally:
                shutil.rmtree(work, ignore_errors=True)
    go.__doc__ = run_body.__doc__
    return go


banks_run = on_fast_disk(_banks_run)


# ---------------------------------------------------------------------------------------------------------------
# definitive (23 Nov 2026): the all-in-one Definitive, S1, S2 and S3 on one disc on S3's engine (docs/SCENARIO_BANKS.md
# section 17). banks_build.py's steps with BANKS_ALL=1: the Standalones' steps for S1 and for S2 (one switch-on engine,
# each scenario's scene files, bank files and per-bank builds, its directory as its Standalone's root), one layer for the
# disc, and the image step that composes S3's root (its own scene files, the Campaign select) with a directory a scenario.
# The work folder made from the player's discs holds both scenarios' ports (workdisc 'ALL').

ALL_SCENARIOS = ('S1', 'S2')
SYNC_ITEM = 'chronological-cut'      # the catalog item (Core > Campaigns, "Synchronology"): the all-in-one gets banks_build's --sync


def definitive_ready(plan):
    """what the all-in-one needs before it can start: the project's files, the three discs"""
    if not app_paths.REPO or (workdisc.use_work_copies() and not app_paths.WORK):
        return [wording.t('msg.build.this_copy_of_the_builder_can')]
    out = []
    for s in ALL_SCENARIOS:
        out += [wording.t('msg.build.banks.part_missing', label=label) for label, p, ok in banks_parts(s)
                if not (ok if workdisc.use_work_copies() else os.path.isfile(p))]
    for s in ('S3',) + ALL_SCENARIOS:
        if not any(d['slot'] == s and d['ok'] for d in plan.get('discs') or []):
            out.append(wording.t('msg.build.banks.disc_missing', disc=wording.t('slot.' + s)))
    return list(dict.fromkeys(out))


def definitive_check(plan):
    return definitive_ready(plan) or switchless_mods(plan) + shop_problems(plan, ('S1', 'S2', 'S3'))


def definitive_info():
    out = [{'label': wording.t('msg.build.banks.part_port', scenario=wording.t('slot.S1')), 'ok': True,
            'text': wording.t('msg.build.fromdisc.info')}]
    out.append({'label': wording.t('msg.build.banks.info_time'), 'ok': True,
                'text': wording.t('msg.build.banks.info_time_text',
                                  minutes=SCENE_MINUTES['S1'] + SCENE_MINUTES['S2'] + SCENE_MINUTES['S3'] + 20,
                                  later=SCENE_MINUTES['S1'] + SCENE_MINUTES['S2'] + 10)})
    out.append({'label': wording.t('ui.codespace.code_space'), 'ok': True, 'text': wording.t('msg.build.banks.info_room')})
    return out


def _definitive_run(job, plan, ctx, work, final):
    given = linked_discs(ctx['discs'])
    for s in ('S3',) + ALL_SCENARIOS:
        if s not in given: raise Failed(wording.t('msg.build.banks.disc_missing', disc=wording.t('slot.' + s)))
    out_dir, prefix = ctx['output_dir'], ctx['prefix']
    os.makedirs(out_dir, exist_ok=True)
    space_check(job, [out_dir, app_paths.DATA_DIR, os.environ.get('TMP') or out_dir], ctx['discs'])
    if os.path.isdir(final): shutil.rmtree(final)
    if os.path.isdir(work): shutil.rmtree(work)
    banks, copy, tmp = (os.path.join(work, n) for n in ('banks', 'copy', 'tmp'))
    os.makedirs(tmp)
    if workdisc.use_work_copies(): fw = None
    else: fw, _ = workdisc.prepare(job, 'ALL', given, tmp)
    env = {'SF3_WORK': fw or app_paths.WORK, 'SF3_DISCS': json.dumps(given), 'SF3_DISC': ctx['discs']['S3'].get('track1') or '',
           'BANKS_DIR': banks, 'BANKS_NEW': copy, 'BANKS_REF': app_paths.REPO, 'BANKS_COPY_DIRS': 'tools,emu',
           'BANKS_TMP': tmp, 'TMP': tmp, 'TEMP': tmp, 'TMPDIR': tmp,
           'BANKS_CACHE': os.path.join(app_paths.DATA_DIR, 'banks_cache', 'analysis'),
           'SF3_BUILD_CACHE': build_cache_dir(), **shop_inventories(plan), **table_env(plan)}
    data_only = ctx.get('data_only')
    if data_only:        # (27 Nov 2026, SF3PC request 37) no compiler: the stand-ins of tools/decomp/dataonly.py, caches of this run's own
        env.update(SF3_DATA_ONLY='1', SF3_LAYOUT=data_only['layout'], SF3_BUILD_CACHE='off',
                   BANKS_CACHE=os.path.join(work, 'analysis_cache'))
        os.environ['SF3_DATA_ONLY'] = '1'
        job.say(wording.t('msg.build.data_only.on'))
    shop_check(job, plan, ('S1', 'S2', 'S3'), fw)
    switches = list(plan.get('switches') or [])
    sync = SYNC_ITEM in (plan.get('on') or [])      # (25 Nov 2026) the Synchronology's phase 1: banks_build --sync, in every flags file
    tool = [sys.executable, '-I', app_paths.repo_path(*BANKS_TOOL)]
    d = ctx['discs']
    job.say(wording.t('msg.build.all.building', output_name=plan['output_name'], s3=d['S3'].get('game'),
                      s1=d['S1'].get('game'), s2=d['S2'].get('game')))
    job.say(wording.t('msg.build.all.how'))
    t = time.time()

    def step(args, scen='S1', say=None, on_line=None, extra=None, every=True):
        """a banks_build step for SCEN (EVERY: with BANKS_ALL, the all-in-one's) -> (exit code, its lines)"""
        if say: job.say(say)
        seen = []
        def ol(ln):
            seen.append(ln)
            if on_line: on_line(ln)
        e = dict(env, **(extra or {}))
        if every: e['BANKS_ALL'] = '1'
        rc = job.run(tool + args + ['--scenario', scen, '--switches', ','.join(switches), '--sync' if sync else '--no-sync'],
                     cwd=app_paths.REPO, env=e, on_line=ol)
        return rc, seen

    def fail(doing, scen='S1'):
        raise Failed(wording.t('msg.build.banks.step_failed', step=wording.t('msg.build.banks.doing.' + doing,
                                                                             scenario=wording.t('slot.' + scen))))

    if step(['copy'], say=wording.t('msg.build.banks.copy'), every=False)[0]: fail('copy')
    # the S1 layer first (the map every layer's entry points are checked against), then the disc's own
    job.say(wording.t('msg.build.all.layer'))
    if step(['layer'], every=False)[0] or step(['layer'])[0]: fail('layer')
    keys = {s: _banks_keys(copy, s, banks, switches + (['@sync'] if sync else []), fw, job) for s in ALL_SCENARIOS}
    lmap = os.path.join(banks, 'layer', 'ALL', 'banks_map.h')       # (each scenario's scene files name the disc's layer)
    for s in ALL_SCENARIOS:
        keys[s][s] = _sha(keys[s][s], 'all-in-one', open(lmap, 'rb').read())
    rc = _cached(job, 'modules', keys['S1']['modules'], os.path.join(banks, 'new', 'modules'),
                 lambda: step(['new', 'modules'], say=wording.t('msg.build.banks.base_modules'))[0],
                 wording.t('msg.build.banks.base_modules_cached'))
    if rc: fail('base')
    nopt = len(switches)
    changes = wording.t('msg.build.change_count' if nopt != 1 else 'msg.build.change_count_one', count=nopt)
    rc, _ = step(['new', 'modules', '--opt'], say=wording.t('msg.build.banks.modules', changes=changes))
    if rc:
        log = os.path.join(banks, 'new_opt', 'modules', 'build.log')
        lines = open(log, encoding='utf-8', errors='replace').read().splitlines() if os.path.isfile(log) else []
        failed = [(m.group(1), m.group(2)) for m in (re.match(r'(X\w+|1ST): FAILED (.*)', ln) for ln in lines) if m]
        full = [(u, why) for u, why in failed if NO_ROOM_RE.search(why)]
        raise Failed((full and no_room(full, plan, ctx.get('catalog'))) or wording.t('msg.build.banks.step_failed',
                     step=wording.t('msg.build.banks.doing.modules')))
    relink_modules_step(job, step, plan, ctx, env, fail)           # (the fit check: see its docstring)
    rc = _cached(job, 'S3', keys['S1']['S3'], os.path.join(banks, 'new', 'S3'),
                 lambda: step(['new', 'S3'], say=wording.t('msg.build.banks.s3_scenes', minutes=SCENE_MINUTES['S3']))[0],
                 wording.t('msg.build.banks.s3_scenes_cached'))
    if rc: fail('s3_scenes')
    laid = relink_modules_step(job, step, plan, ctx, env, fail)
    job.say(wording.t('msg.build.banks.relinked', count=laid[-1]))
    room = []

    def banks_line(ln):
        m = PUT_RE.search(ln)
        if m:
            u = re.search(r'\b(X\d{3})\b', m.group(1))
            if u: room.append((u.group(1), ln))
    for s in ALL_SCENARIOS:
        sname = wording.t('slot.' + s)
        rc = _cached(job, s, keys[s][s], os.path.join(banks, 'new_opt', s),
                     lambda: step(['new', s, '--opt'], s, wording.t('msg.build.banks.scenes', scenario=sname,
                                                                    minutes=SCENE_MINUTES[s], changes=changes))[0],
                     wording.t('msg.build.banks.scenes_cached', scenario=sname))
        if rc: fail('scenes', s)
        rc, _ = step(['banks'], s, wording.t('msg.build.banks.banks', scenario=sname), banks_line)
        if rc:
            if room: raise Failed(room_failed(room, plan, ctx.get('catalog')))
            fail('banks', s)
    # (16 Dec 2026, snow6) the snow sets for the image step's twins (banks_build snow_ground_files); (18 Dec 2026, PSN1 A) also in the PC
    # installer's run (SNOW_PC=1: banks_build snow_pc), data-only, whatever the switches
    if (snow_ground_on(switches) and not data_only) or os.environ.get('SNOW_PC') == '1':
        import snow_sets
        sets = os.path.join(work, 'snow_sets')
        try:
            snow_sets.make(job, ctx['discs'], sets, scratch=os.path.join(tmp, 'snow'))
        except snow_sets.SnowError as e:
            raise Failed(wording.t('msg.build.snow_ground_failed', reason=str(e)))
        env['SF3_SNOW_SETS'] = sets
    info_ = {}

    def image_line(ln):
        m = re.search(r'run `(cart1st|high1st)` first', ln)
        if m: info_['first'] = m.group(1)
        if 'the RAM CARTRIDGE' in ln: info_['cart'] = True
    rc, _ = step(['image', '--out', prefix], say=wording.t('msg.build.all.image'), on_line=image_line)
    if rc and info_.get('first'):
        first = info_.pop('first')
        if step([first], say=wording.t('msg.build.banks.' + first))[0]: fail(first)
        rc, _ = step(['image', '--out', prefix], on_line=image_line)
    if rc: fail('image')
    if not os.path.isfile(prefix + '.cue'): raise Failed(wording.t('msg.build.the_build_ended_but_no_image'))
    if info_.get('cart'): job.say(wording.t('msg.build.banks.needs_cart'))
    plan['rebuilt_scenes'] = {s: sorted(f[:-4] for f in os.listdir(os.path.join(banks, 'new_opt', s))
                                        if f.startswith('X1') and f.endswith('.BIN')) for s in ALL_SCENARIOS}
    write_record(prefix, plan, ctx, needs_cart=bool(info_.get('cart')),
                 built={'campaign_select': True, 'synchronology': sync, 'scenarios': ['S3'] + list(ALL_SCENARIOS)},
                 build=_remap(build_facts(banks, copy, 'all'), work, final))
    if data_only:
        import dataonly_manifest
        dataonly_manifest.write(prefix, data_only['layout'], job.say)
    job.result = {'image': prefix + '.cue', 'folder': out_dir, 'seconds': round(time.time() - t), 'needs_cart': bool(info_.get('cart'))}
    job.say(wording.t('msg.build.banks.done', minutes=round((time.time() - t) / 60), name=os.path.basename(prefix)), 'ok')


definitive_run = on_fast_disk(_definitive_run)

RECIPES = {
    # (24 Nov 2026: the S3 builds' engine is laid out from scratch too, relink_engine)
    's3-base': {'check': s3_base_check, 'run': s3_base_run, 'info': s3_base_info, 'layout': 'relinked'},
    # the all-in-one Definitive (23 Nov 2026): S1, S2 and S3 on one disc, each scenario's directory its own
    'definitive': {'check': definitive_check, 'ready': definitive_ready, 'run': definitive_run, 'info': definitive_info,
                   'layout': 'relinked'},
    # Definitive Edition: Scenario Three (its manifest is "planned" until the other changes can be built): the engine switches only
    'definitive-s3': {'check': definitive_s3_check, 'run': s3_base_run, 'info': s3_base_info, 'layout': 'relinked'},
    # Definitive Standalone: Scenario One / Two (16 Nov 2026; their manifests are "planned" too): the scenario layer's
    # pipeline, the engine relinked (layout 'relinked': the code space bars' packed estimate doesn't apply, the build
    # checks each part's room). 'ready': what the build needs besides the plan's own checks (the CLI's --force keeps it)
    # 'discs': the discs the recipe reads besides the template's (the other scenario's: the shared item list's own items)
    'definitive-s1': {'check': banks_check, 'ready': banks_ready, 'run': banks_run, 'info': lambda: banks_info('S1'),
                      'layout': 'relinked', 'discs': ['S2']},
    'definitive-s2': {'check': banks_check, 'ready': banks_ready, 'run': banks_run, 'info': lambda: banks_info('S2'),
                      'layout': 'relinked', 'discs': ['S1']},
    # Definitive Standalone: Premium Disc (27 Nov 2026; docs/PD_STANDALONE.md 9.4's steps, as tools/nightly.py's img_pd ran
    # them by hand): the same pipeline without S3's scene files, the PD's own port and bases from the project's Work folder
    'definitive-pd': {'check': banks_check, 'ready': banks_ready, 'run': banks_run, 'info': lambda: banks_info('PD'),
                      'layout': 'relinked'},
}
def server_patch_state():
    """the translation's patch folder is linked (the settings' folder, else the default one: discs.patch_folder 'ok')"""
    s = app_paths.load_settings()
    return discs_mod.patch_folder(app_paths.effective_patch_folder(s)).get('state') == 'ok'


def _gen_dir(job, ctx):
    """the folder of this build's generated headers (the compiler's CPATH): the translation's values and the friendship rates share it"""
    d = getattr(job, 'env', {}).get('CPATH')
    if not d:
        d = os.path.join(ctx['output_dir'], 'build_work', re.sub(r'[^A-Za-z0-9._-]+', '_', os.path.basename(ctx['prefix'])).strip('_') + '_trv')
        # (13 Dec 2026, review) emptied once per build: transl_values.h includes transl_values_gen.h whenever it is there, so an earlier
        # build's header (another translation, or one this build doesn't write) would be compiled in
        if not getattr(job, '_gen_dir_fresh', False):
            shutil.rmtree(d, ignore_errors=True)
            job._gen_dir_fresh = True
    os.makedirs(d, exist_ok=True)
    return d


def with_friend_rates(run):
    """a recipe's run with the friendship rates (PD_FRIENDSHIP_RATES, 1 Dec 2026): each pair takes the higher of S3's and the
    Premium Disc's rate, read from the two linked discs' X013 modules and written as friendship_gen.h into the build's header
    folder (friend_rates.py); X013's C includes it. The switch off, or a disc missing: no file, S3's table"""
    def go(job, plan, ctx):
        if 'PD_FRIENDSHIP_RATES' in (plan.get('switches') or ()):
            discs = ctx.get('discs') or {}
            s3, pd = ((discs.get(t) or {}).get('track1') for t in ('S3', 'PD'))
            if s3 and pd:
                try:
                    mods = [transl_values.read_modules(p, ('X013',)).get('X013') for p in (s3, pd)]
                    if not all(mods): raise ValueError('no X013 on the disc')
                    data = friend_rates.table(*mods)
                except (OSError, ValueError, transl_values.Mismatch) as e:
                    raise Failed(wording.t('msg.build.friend_rates_failed', why=str(e)))
                d = _gen_dir(job, ctx)
                friend_rates.write_header(data, os.path.join(d, friend_rates.GEN_NAME))
                if not hasattr(job, 'env'): job.env = {}
                job.env['CPATH'] = d
        return run(job, plan, ctx)
    go.__doc__ = run.__doc__
    return go


def with_bookcase_sections(run):
    """a recipe's run with the bookcase's new sections (BOOKCASE_SECTIONS, 6 Dec 2026): the HQ bookcase's 198 rows (X025's table,
    0x06078C24) read from the player's disc (Scenario 3's X025, else the Premium Disc's: the same table) and put in the sections'
    order of data/bookcase_sections.csv (bookcase_sections.py), written as bookcase_sections_gen.h into the build's header folder;
    X025's C includes it. The switch off: nothing written. A disc whose table is not the one the order names: the build stops"""
    def go(job, plan, ctx):
        if 'BOOKCASE_SECTIONS' in (plan.get('switches') or ()):
            discs = ctx.get('discs') or {}
            imgs = [(discs.get(t) or {}).get('track1') for t in ('S3', 'PD')]
            imgs = [i for i in imgs if i]
            try:
                if not imgs: raise ValueError('neither the Scenario 3 disc nor the Premium Disc is linked')
                x025 = transl_values.read_modules(imgs[0], ('X025',)).get('X025')
                if not x025: raise ValueError('no X025 on the disc')
                data = bookcase_sections.table(x025)
            except (OSError, ValueError, transl_values.Mismatch) as e:
                raise Failed(wording.t('msg.build.bookcase_sections_failed', why=str(e)))
            d = _gen_dir(job, ctx)
            bookcase_sections.write_header(data, os.path.join(d, bookcase_sections.GEN_NAME))
            if not hasattr(job, 'env'): job.env = {}
            job.env['CPATH'] = d
        return run(job, plan, ctx)
    go.__doc__ = run.__doc__
    return go


def with_weapon_colours(run):
    """a recipe's run with the weapon colours' data (WEAPON_COLOURS, 4 Dec 2026): each item's colours (data/weapon_models/item_colours.json) and
    the role of every polygon of each weapon model of the linked Scenario 3 and Premium Disc images (weapon_colours.py: Weapon.roles(), the
    discs' models: game data), written as weapon_colours_gen.h into the build's header folder; X014's C includes it. The switch off, or no
    Scenario 3 disc: no file (the build refuses: the data needs the disc's models)"""
    def go(job, plan, ctx):
        if 'WEAPON_COLOURS' in (plan.get('switches') or ()):
            discs = ctx.get('discs') or {}
            imgs = [(discs.get(t) or {}).get('track1') for t in ('S3', 'PD')]
            imgs = [i for i in imgs if i]
            if not (discs.get('S3') or {}).get('track1'):
                raise Failed(wording.t('msg.build.weapon_colours_failed', why='the Scenario 3 disc is not linked'))
            try:
                pal, rows = weapon_colours.item_tables()
                names, tabs, body = {}, [], {}
                for i in imgs: tabs.append(weapon_colours.models_of(i, names, body))
                models = weapon_colours.merge(*tabs)
            except (OSError, ValueError, KeyError, SystemExit) as e:
                raise Failed(wording.t('msg.build.weapon_colours_failed', why=str(e)))
            weapon_colours.write_header(pal, rows, models, os.path.join(_gen_dir(job, ctx), weapon_colours.GEN_NAME), body)
            if not hasattr(job, 'env'): job.env = {}
            job.env['CPATH'] = _gen_dir(job, ctx)
        return run(job, plan, ctx)
    go.__doc__ = run.__doc__
    return go


def with_restored_friends(run):
    """a recipe's run with the Restored Friendships data (RESTORED_FRIENDSHIPS, 2 Dec 2026): the friendship types' values (types.csv) as
    restored_friends_gen.h, and, when a character has a restored column (characters.csv), X013's support types with those in their
    slots over the originals', read from the build's own X013 (the Scenario 3 disc's; the Premium Disc Standalone's own, Work/pdstand/base), as restored_types_gen.h, both in the build's header folder
    (restored_friends.py). The switch off: nothing written"""
    def go(job, plan, ctx):
        if 'RESTORED_FRIENDSHIPS' in (plan.get('switches') or ()):
            try:
                types, chars = restored_friends.read_types(), restored_friends.read_chars()
                d = _gen_dir(job, ctx)
                restored_friends.write(os.path.join(d, restored_friends.GEN_VALUES), restored_friends.values_header(types))
                if chars:
                    if BANK_SCENARIOS.get(plan.get('recipe')) == 'PD':       # (the PD Standalone's own X013: the PD's rows in S3's places, as the build reads it)
                        f = _work('pdstand', 'base', 'X013.BIN')
                        if not f or not os.path.isfile(f): raise ValueError("the Premium Disc Standalone's own X013 (Work/pdstand/base) is not there")
                        x013 = open(f, 'rb').read()
                    else:
                        s3 = ((ctx.get('discs') or {}).get('S3') or {}).get('track1')
                        if not s3: raise ValueError('the Scenario 3 disc is not linked: its support types are the ones the restored columns fill in')
                        x013 = transl_values.read_modules(s3, ('X013',)).get('X013')
                    if not x013: raise ValueError('no X013 on the disc')
                    restored_friends.write(os.path.join(d, restored_friends.GEN_TYPES),
                                           restored_friends.types_header(restored_friends.merged_types(restored_friends.original_types(x013), chars, plan.get('switches') or ())))
            except (OSError, ValueError, transl_values.Mismatch) as e:
                raise Failed(wording.t('msg.build.restored_friends_failed', why=str(e)))
            if not hasattr(job, 'env'): job.env = {}
            job.env['CPATH'] = d
        return run(job, plan, ctx)
    go.__doc__ = run.__doc__
    return go


def with_skill_tree(run):
    """a recipe's run with the Skill Tree's steps (SKILL_TREE, 6 Dec 2026): the kinds and tiers of data/skills/steps.csv and the owner's
    cost rows as skill_tree_gen.h in the build's header folder (skill_tree.py; the committed decomp/include/skill_tree.h is the same
    text for the default data). The switch off: nothing written"""
    def go(job, plan, ctx):
        if 'SKILL_TREE' in (plan.get('switches') or ()):
            try:
                d = _gen_dir(job, ctx)
                skill_tree.write(os.path.join(d, skill_tree.GEN), skill_tree.header(skill_tree.read_steps()))
                skill_tree.write(os.path.join(d, skill_tree.GEN_TAB), skill_tree.tab_header(skill_tree.read_characters()))
            except (OSError, ValueError, KeyError) as e:
                raise Failed(wording.t('msg.build.skill_tree_failed', why=str(e)))
            if not hasattr(job, 'env'): job.env = {}
            job.env['CPATH'] = d
        return run(job, plan, ctx)
    go.__doc__ = run.__doc__
    return go


def with_translation_values(run):
    """a recipe's run with the translation's engine values (27 Nov 2026, docs/TRANSLATION_CHANGES.md; transl_values.py): the
    player's translated discs' modules are read at the sites data/translation/sites.json lists and written as
    transl_values_gen.h into a folder of this build; every tool of the job then finds it through the compiler's CPATH, so
    the C's TRV(SITE) takes the player's values (decomp/include/transl_values.h). No translated disc, or its values the
    originals': no folder, the C's own values, the images as before"""
    def go(job, plan, ctx):
        discs = ctx.get('discs') or {}
        tr = {s: bool(d.get('translated')) for s, d in discs.items() if d and d.get('track1')}
        # (27 Nov 2026, O158) the translation linked through its patch folder: our own English layout values for the sites
        # no translated image gives (a translated image's own values win)
        patch = ctx.get('patch')
        if patch is None: patch = server_patch_state()
        if any(tr.values()) or patch:
            try:
                values, src = transl_values.extract({s: discs[s]['track1'] for s in tr}, tr, patch=patch)
            except transl_values.Mismatch as e:
                raise Failed(wording.t('msg.build.translation_values_mismatch', why=str(e)))
            dflt = transl_values.defaults()
            changed = sorted(k for k in src if values[k] != dflt[k])
            if changed:
                d = _gen_dir(job, ctx)
                transl_values.write_header(values, os.path.join(d, transl_values.GEN_NAME))
                if not hasattr(job, 'env'): job.env = {}
                job.env['CPATH'] = d
                job.say(wording.t('msg.build.translation_values', count=len(changed), discs=', '.join(sorted(set(wording.t('msg.build.translation_values_from_patch') if src[k] == transl_values.PATCH_FOLDER else wording.t('msg.build.translation_values_from_disc', disc=src[k]) for k in changed)))))
        return run(job, plan, ctx)
    go.__doc__ = run.__doc__
    return go


def with_renames(run):
    """a recipe's run with the names of "Rename characters" (1 Dec 2026; renames.py, tools/text/rename_names.py): the plan's names written
    as a file of this build and named by SF3_RENAMES, which every tool of the job reads (banks_build's rename_root, decomp_image). A
    plan with the item off, or no names, sets nothing: the build is the one without the item"""
    def go(job, plan, ctx):
        names = renames.plan_names(plan)
        if names:
            d = os.path.join(ctx['output_dir'], 'build_work', re.sub(r'[^A-Za-z0-9._-]+', '_', os.path.basename(ctx['prefix'])).strip('_') + '_rn')
            p = renames.write_file(plan, d)
            if not hasattr(job, 'env'): job.env = {}
            job.env['SF3_RENAMES'] = p
            job.say(wording.t('msg.build.renames', count=len(names)))
        return run(job, plan, ctx)
    go.__doc__ = run.__doc__
    return go


def with_jp_font(run):
    """a recipe's run with the Japanese English text font (TEXT_FONT setting japanese_english of the item text-font, 10 Dec 2026; jpfont.py):
    the Latin font block read from the player's own original Japanese disc (Scenario 3, 2 or the Premium Disc) as a file of this build, named by
    SF3_JP_FONT, which the build's image steps read (banks_build.jp_font_banks, decomp_image): every X5 text bank the build writes has its base
    font replaced (the shapes and widths; no code changes). Setting off, or the default: nothing set, the build is the one without the item"""
    def go(job, plan, ctx):
        if (((plan.get('settings') or {}).get('text-font') or {}).get('font')) == 'japanese_english':
            import jpfont
            found = jpfont.find_japanese_disc(ctx.get('discs'))
            if not found: raise Failed(wording.t('msg.build.jp_font_failed', why=wording.t('msg.plan.link_jp_original')))
            try:
                block = jpfont.jp_block_from_disc(found[1])
            except (OSError, ValueError) as e:
                raise Failed(wording.t('msg.build.jp_font_failed', why=str(e)))
            d = os.path.join(ctx['output_dir'], 'build_work', re.sub(r'[^A-Za-z0-9._-]+', '_', os.path.basename(ctx['prefix'])).strip('_') + '_jpf')
            if not hasattr(job, 'env'): job.env = {}
            job.env[jpfont.ENV] = jpfont.save_block(os.path.join(d, 'jpfont.bin'), block)
            job.say(wording.t('msg.build.jp_font_made', slot=found[0]))
        return run(job, plan, ctx)
    go.__doc__ = run.__doc__
    return go


for _r in RECIPES.values(): _r['run'] = with_renames(with_translation_values(_r['run']))
for _r in RECIPES.values(): _r['run'] = with_jp_font(_r['run'])
for _r in RECIPES.values(): _r['run'] = with_friend_rates(_r['run'])
for _r in RECIPES.values(): _r['run'] = with_bookcase_sections(_r['run'])
for _r in RECIPES.values(): _r['run'] = with_weapon_colours(_r['run'])
for _r in RECIPES.values(): _r['run'] = with_skill_tree(_r['run'])
for _r in RECIPES.values(): _r['run'] = with_restored_friends(_r['run'])      # (outermost: it makes the header folder first)
RECIPES['s3-reference'] = RECIPES['s3-base']        # the old recipe name (a player's template may still name it)
RECIPES['complete-s3'] = RECIPES['definitive-s3']   # the old name (15 Nov 2026: the Complete editions became Definitive)
s3_reference_check, s3_reference_run, s3_reference_info = s3_base_check, s3_base_run, s3_base_info    # old names
build_with_options = build_with_switches


def build_paths():
    """tools/build_paths.py (21 Dec 2026, sat1: the one place a build's compilers and this PC's folders are named), or None without
    it (a packaged builder)"""
    t = os.path.normpath(os.path.join(HERE, '..'))
    if not os.path.isfile(os.path.join(t, 'build_paths.py')): return None
    if t not in sys.path: sys.path.append(t)
    import build_paths as bp
    return bp


def build_tool_dirs():
    """(11 Dec 2026, the Saturn toolchain check) where the build's compilers are: {'sh2': the folder of the sh2eb-elf-* programs, 'm68k':
    the m68k-elf-* programs' folder, 'mingw': the runtime DLLs the m68k programs need on the PATH}. Since 21 Dec 2026 (sat1) the build's
    own tools (tools/decomp/hybrid.py TC, tools/drv68k/paths_drv.py TOOLBIN / MINGW_BIN) and this check read the same function,
    tools/build_paths.py dirs(): SF3_SH2_TOOLCHAIN / SF3_M68K_TOOLCHAIN / SF3_MINGW_BIN, else the install's saturn_toolchain folder
    (beside SF3PC_INSTALLER's folder), else this PC's folders (not with SF3_NO_DEV_TOOLCHAIN=1). Tests point it at a missing folder by
    setting SF3_SH2_TOOLCHAIN, or by replacing this function. {} with no checkout (a packaged builder: toolchain_problems then accepts
    only an SF3_SH2_TOOLCHAIN that holds the compiler)."""
    if not app_paths.REPO: return {}
    bp = build_paths()
    return bp.dirs() if bp else {}


def toolchain_problems(plan):
    """the reasons (plain words) the build's compilers are not here, [] when they are: the SH-2 GCC always, and the m68k GCC when the plan's switches
    build the sound driver (the FIX_SND_ switches: decomp_image.py --sound-switches, tools/drv68k/build_driver.py)"""
    try:
        dirs = build_tool_dirs()
    except Exception:
        return [wording.t('msg.plan.no_saturn_tools_sh2')]
    exe = '.exe' if os.name == 'nt' else ''
    if not dirs:                                # no checkout: a packaged builder (the PC download runs from an export). Only a toolchain the
        tc = os.environ.get('SF3_SH2_TOOLCHAIN', '')   # environment names counts (PC Native, 11 Dec: the A2 phase puts one in the bundle and sets it)
        if tc and os.path.isfile(os.path.join(tc, 'sh2eb-elf-gcc' + exe)): return []
        return [wording.t('msg.plan.no_saturn_tools_download')]
    out = []
    if not os.path.isfile(os.path.join(dirs['sh2'], 'sh2eb-elf-gcc' + exe)): out.append(wording.t('msg.plan.no_saturn_tools_sh2'))
    if any(o.startswith('FIX_SND_') and '=' not in o for o in plan.get('switches') or []) \
            and not (os.path.isfile(os.path.join(dirs['m68k'], 'm68k-elf-gcc' + exe)) and os.path.isdir(dirs['mingw'])):
        out.append(wording.t('msg.plan.no_saturn_tools_m68k'))
    return out


def checks():
    return {k: r['check'] for k, r in RECIPES.items()}


def recipe_discs():
    """{recipe: [slots]} of the discs a recipe reads besides its template's own (the plan lists them as needed)"""
    return {k: list(r['discs']) for k, r in RECIPES.items() if r.get('discs')}


def layouts():
    """{recipe: how its engine is laid out}: 'relinked' (the scenario layer's builds: the code space bars' packed estimate
    doesn't apply, the build checks the room), else the packed builds the bars measure"""
    return {k: r.get('layout', 'packed') for k, r in RECIPES.items()}


def info(name):
    r = RECIPES.get(name)
    return r['info']() if r and 'info' in r else []


def source_facts(repo=None, copy=None):
    """(26 Nov 2026, SF3PC's request 21) where the build's code came from: the SF3Sync commit (HEAD of the repository the
    builder ran from; the build copies its working tree, so `changed` lists the tracked files under decomp/, tools/, emu/
    and data/ that differ from that commit, at most 50), and the SHA-1 of the copy's decomp/ (COPY: the C the image was
    compiled from). commit None where there is no git checkout (a packaged builder).
    (26 Nov 2026, SF3PC's request 27) A builder run from an export (`git archive`, no .git) takes the commit from the
    export's stamp: tools/builder/COMMIT, which git archive fills in (.gitattributes export-subst; in a checkout it reads
    `$Format:%H$`), else the export root's `.commit` (SF3PC's nightly_pc.py writes one); `commit_from` says which
    (git, COMMIT, .commit). A checkout counts only when its top level is REPO (not an export inside another repository)"""
    import subprocess
    repo = repo or app_paths.REPO
    out = {'commit': None, 'changed': []}
    def git(*a):
        try:
            r = subprocess.run(['git', '-C', repo, *a], capture_output=True, text=True, timeout=60)
            return r.stdout if r.returncode == 0 else None
        except (OSError, subprocess.SubprocessError):
            return None
    # (22 Dec 2026, PC Native's acceptance check: a setup started git by bare name 13 times) git only where REPO is a checkout
    # or a worktree (its own .git folder or file): an export, a setup's sf3sync_src, never starts a program from PATH
    if repo and os.path.isdir(repo):
        top = git('rev-parse', '--show-toplevel') if os.path.exists(os.path.join(repo, '.git')) else None
        if top and os.path.normcase(os.path.abspath(top.strip())) == os.path.normcase(os.path.abspath(repo)):
            head = git('rev-parse', 'HEAD')
            if head: out['commit'], out['commit_from'] = head.strip(), 'git'
            st = git('status', '--porcelain', '-uno', '--', 'decomp', 'tools', 'emu', 'data')
            if st: out['changed'] = [ln[3:] for ln in st.splitlines() if ln.strip()][:50]
        else:
            for stamp, name in ((os.path.join(repo, 'tools', 'builder', 'COMMIT'), 'COMMIT'), (os.path.join(repo, '.commit'), '.commit')):
                try: c = open(stamp, encoding='ascii', errors='replace').read().strip()
                except OSError: continue
                if re.fullmatch(r'[0-9a-f]{40}', c):
                    out['commit'], out['commit_from'] = c, name
                    break
    if copy and os.path.isdir(os.path.join(copy, 'decomp')):
        out['decomp_sha1'] = _tree_sig(copy, ('decomp',))
    return out


def build_facts(banks, copy=None, scen=None, repo=None):
    """the record's `build` (26 Nov 2026, SF3PC's request 21): source_facts, and the image step's image_files.json
    (tools/decomp/banks_build.py image_files: every built file's stage, its flags on top of hybrid.py's own, its layout,
    its map and digests), the work folder's paths relative to BANKS"""
    out = source_facts(repo, copy)
    p = os.path.join(banks, 'images', (scen or '').lower(), 'image_files.json') if banks else None
    if p and os.path.isfile(p):
        try: out.update({k: v for k, v in json.load(open(p, encoding='utf-8')).items() if k != 'format'})
        except (OSError, ValueError): pass
    return out


def write_record(prefix, plan, ctx, needs_cart=None, built=None, build=None):
    """the image's build record (<prefix>.sf3sync.json). NEEDS_CART (the Definitive Standalone S1 / S2 recipe, 16 Nov
    2026): whether the image needs the 4 MB RAM cartridge (GFS's directory table on it); boot_check.py's default.
    BUILD (26 Nov 2026, SF3PC's request 21; build_facts): the commit, and per built file its stage's flags and layout;
    without it the commit alone (source_facts)"""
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
    # (11 Dec 2026, the owner, BE4) a preset leaves items off to start with; the ones the player turned on are named here
    added = [i for i in plan['on'] if i in cat.items[plan['template']].get('starts_off', [])]
    if added: rec['added_beyond_template'] = added
    wb = shop_inventories(plan)[SHOP_ENV]
    if wb and os.path.isfile(wb):            # (14 Dec 2026, Extended shop lists) the shop inventories workbook the build took
        import hashlib
        rec['shop_inventories'] = {'file': os.path.basename(wb), 'sha1': hashlib.sha1(open(wb, 'rb').read()).hexdigest()}
    sets = [(m, q) for m, q in shop_set_mods(plan) if os.path.isfile(q)] if SHOP_ITEM in (plan.get('on') or []) else []
    if sets:                                 # (16 Dec 2026) the edit sets' shop lists it took, in load order
        import hashlib
        rec['shop_sets'] = [{'set': m['name'], 'id': m['id'], 'sha1': hashlib.sha1(open(q, 'rb').read()).hexdigest()} for m, q in sets]
    tsets = table_set_dirs(plan)
    if tsets:                                # (16 Dec 2026) the edit sets' table changes it took, in load order
        import hashlib
        rec['table_sets'] = [{'set': m['name'], 'id': m['id'], 'files': {f: hashlib.sha1(open(os.path.join(d, f), 'rb').read()).hexdigest()
                                                          for f in sorted(os.listdir(d)) if f.endswith('.csv')}}
                             for m, d in tsets if os.path.isdir(d)]
    if needs_cart is not None: rec['needs_cart'] = needs_cart
    if built: rec['image_has'] = built       # (25 Nov 2026) what the build itself made: build_contents.py checks the catalog plan against it
    rec['build'] = build or source_facts()
    _write(prefix, rec)


def _write(prefix, rec):
    b = rec.get('build') or {}
    if b.get('banks'):                       # (the work folder beside the image: build_work/<name>/banks)
        try: rel = os.path.relpath(b['banks'], os.path.dirname(os.path.abspath(prefix)))
        except ValueError: rel = None
        if rel and not rel.startswith('..'): b['banks_rel'] = rel.replace(os.sep, '/')
    with open(prefix + RECORD_EXT, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(rec, f, indent=1)


def write_tool_record(prefix, template, discs, build, switches=(), needs_cart=False, rebuilt_scenes=None, made_by=None):
    """(26 Nov 2026, SF3PC's request 22) a build record for an image a project tool made without the builder's plan (the
    nightly's Definitive Standalone: Premium Disc, through banks_build.py: the builder has no recipe for it yet), in the
    builder's format, so the tools that read records (boot_check, build_contents, SF3PC's image_units) read it as theirs.
    DISCS {slot: track 1 or .cue}: identified as the builder does (discs.identify)"""
    import catalog, discs as discs_mod
    cat = catalog.load()
    ds = {}
    for s, p in discs.items():
        try: d = discs_mod.identify(p) or {}
        except Exception: d = {}
        ds[s] = {k: d.get(k) for k in ('product', 'version', 'title', 'translated', 'translation_version')}
    rec = {'format': 1, 'builder': app_paths.VERSION, 'built': datetime.datetime.now().isoformat(timespec='seconds'),
           'image': os.path.basename(prefix) + '.cue', 'template': template,
           'template_name': (cat.items.get(template) or {}).get('name'), 'target': None, 'mods': [],
           'switches': list(switches), 'scene_files_rebuilt': rebuilt_scenes or {}, 'settings': {}, 'hardware': None,
           'known_issues': None, 'discs': ds, 'needs_cart': needs_cart, 'made_by': made_by, 'build': build}
    _write(prefix, rec)
    return rec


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
