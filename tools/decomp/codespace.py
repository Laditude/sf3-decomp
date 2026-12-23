"""Code space (16 Nov 2026; the builder's code space bars, docs/BUILDER_GUIDE.md "The bars"): how much of each engine
module's room for C a packed build uses (hybrid.py --pack --pack-keep: the slots of the functions in C are the room;
build_modules.py, the builder's recipes), measured by building it with no switch on and with each switch it tests on
alone, into tools/builder/data/codespace.json. The builder ships that file and estimates any choice of switches from it
in milliseconds (tools/builder/codespace.py: each function's measured size changes added up, then hybrid.py's own
placement, pack_slots with --pack-keep's rule, run on them). The real build stays the final word.

    python -I tools/decomp/codespace.py [--jobs N] [--all] [UNIT ...]   measure the units whose inputs changed (--all: every
                                                                          one; UNIT: only those) and write the file
    python -I tools/decomp/codespace.py --check                         the units whose measurement is out of date (exit 1)
    python -I tools/decomp/codespace.py --estimate [--preset FILE] [SWITCH ...]   the estimate for those switches
    python -I tools/decomp/codespace.py --verify [--preset FILE] [SWITCH ...]     the estimate against the real build of each
                                                                                    unit the switches touch (exit 1 on a
                                                                                    different verdict)
    python -I tools/decomp/codespace.py --relinked FOLDER [--target NAME] [--template T] [--preset FILE] [SWITCH ...]
                                          the relinked layout's measurement (the Definitive builds) from a banks_build.py
                                          relink output (a fitcheck's <target>/on/banks/new_opt/relinked: its manifest and
                                          cflags.txt) -> tools/builder/data/codespace_relinked.json's target NAME (16 Nov
                                          2026; cs7, 15 Dec 2026: ALL, ALL_nosync, S1, S2, and each module's layout)
    python -I tools/decomp/codespace.py --relinked-check FOLDER [--target NAME] [--preset FILE] [SWITCH ...]   that
                                          estimate against another relink output, built with the switches given: the free
                                          bytes per module

UNIT: an engine module as build_modules.py names it (X013, 1ST, the libraries X009 X039 X049), an EFFECT.BIN block a
switch touches (E34: effects.py builds it) or (17 Nov 2026) a scene file whose C tests a switch the player chooses, as
DISC/NAME (S3/X1ASPI_H: scenes.py's packed build, SCENES_PACK=1; SCENARIO_BANKS alone makes no unit, it is the scenario
templates' own and not a choice; a scene file of S1 or S2 that tests it too is measured with it as one of its switches). SWITCH: NAME or NAME=N (a valued switch); 'all' is every switch options.h
defines, each valued one at its highest value. SCENARIO_BANKS builds read the layer's banks_map.h from Work/banks/layer
(CPATH).

Per unit the file holds the base build (no switch): each function in C [address, slot bytes, C bytes], the ones kept
original, at 2 mod 4 in their own slot (ODD_OK), with KEEPR0, carrying switch code (a kept one fails the build), the
HELPER() marks, the free bytes; and per switch (per value for a valued one) the functions whose slot or C size differ
from the base build (a HELPER the switch defines is new), the ones it no longer defines, its free bytes or why its build
alone fails. The inputs' hash (the unit's C and the files it includes, decomp/include, hybrid.py, the disassembler,
effects.py for a block, this tool's VERSION) says when a unit is out of date: the builder shows that, and --check lists it.

Pairs: two switches that change the same function (or define the same new one) are built together too, and the record
keeps the pair's correction to the first-order sum (code under `#if OPT_A || OPT_B` would be counted twice; the compiler's
register choices). (cs10, 16 Dec 2026) Requires groups: a catalog item with `requires` has its switches built together with
those of the items it requires (followed down; requires_groups), in each unit whose C tests one of each: code under
`#if OPT_A && OPT_B` that no switch alone changes (debug-menu's DEBUG_HOTKEYS: config_page.h CFG_HAS_DK = CONFIG_PAGE &&
DEBUG_HOTKEYS && !STRIP_DEBUG). (xsfit2, 18 Dec 2026) And every two switches the unit's own C (with its folder's includes)
names on one #if, #elif or #define line are a pair (cond_pairs: X003's OPT_DEBUG_ROOM && OPT_CART_CODE). Two switches: a pair as above; three or more: `groups`, the correction to the first-order
sum with the pairs and the smaller groups in it; `requires` the group keys measured (check() compares them with the
catalog's). How far off the estimate can be: three or more switches on one function get only the pairs'
corrections; the functions --pack-keep keeps original are compiled again noipa in the real build, which changes their
callers by a few bytes; and the literal words original code reads from a kept function's neighbours (POOL) are not looked
for again. --verify measures it against real builds: 16 Nov 2026, nine choices (the Definitive preset, every switch, every
switch but SCENARIO_BANKS, six random ones), 225 unit builds, every verdict the same, free bytes exact but for three 4
bytes off (docs/BUILDER_GUIDE.md).
"""
import os, re, sys, json, glob, hashlib, argparse, subprocess, tempfile, shutil, datetime
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
if HERE not in sys.path: sys.path.append(HERE)
import option_index
import build_modules
import hybrid
import build_paths                                 # (tools/; hybrid.py puts it on the path)

VERSION = 3                                       # of what is measured (a new one makes every unit out of date; 3: cs7's per-file digests)
DATA = os.path.join(ROOT, 'tools', 'builder', 'data', 'codespace.json')
HYBRID = os.path.join(HERE, 'hybrid.py')
EFFECTS = os.path.join(HERE, 'effects.py')
INCLUDE = os.path.join(ROOT, 'decomp', 'include')
LAYER = os.path.join(build_modules.WORK, 'banks', 'layer')      # banks_map.h: SCENARIO_BANKS builds name the layer by it
# (4 Dec 2026: ~1,000 builds writing here kept the P: HDD 97 % busy) on the SSD when there is one; SF3_CODESPACE_TMP overrides
SCRATCH = (os.environ.get('SF3_CODESPACE_TMP') or build_paths.dev_scratch('codespace')     # (tools/build_paths.py DEV_SCRATCH)
           or os.path.join(build_modules.WORK, 'tmp', 'codespace'))
LINE = re.compile(r'([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+\S+(?:\s+-> (moved|kept))?')


SCENE_BASE = 0x0605E000                           # a scene file's load address
NOT_A_CHOICE = ('SCENARIO_BANKS',)                # a scene file that only these test makes no unit (see UNIT above)


def c_path(unit):
    if '/' in unit:                               # a scene file: DISC/NAME
        disc, name = unit.split('/')
        return os.path.join(ROOT, 'decomp', disc.lower(), 'scenes', name.lower() + '.c')
    return os.path.join(ROOT, 'decomp', 's3', unit.lower() + '.c')


def units(idx):
    """{unit: 'module' | 'effect' | 'scene'}: the engine modules with C, the EFFECT.BIN blocks a switch touches, and the
    scene files whose C tests a switch the player chooses (17 Nov 2026)"""
    out = {m: 'module' for m in sorted(build_modules.MODULES) if os.path.isfile(c_path(m))}
    for r in idx.values():
        for e in r['effects']: out[e] = 'effect'
    for o, r in sorted(idx.items()):
        if o in NOT_A_CHOICE: continue
        for disc, names in sorted((r.get('scenes') or {}).items()):
            for n in names:
                if os.path.isfile(c_path(f'{disc}/{n}')): out[f'{disc}/{n}'] = 'scene'
    return out


def option_names():
    return re.findall(r'^#ifndef OPT_(\w+)', open(os.path.join(INCLUDE, 'options.h'), encoding='utf-8').read(), re.M)


CATALOG = os.path.join(ROOT, 'tools', 'builder', 'catalog')
_CAT = {}                                         # (cs10) path -> ((mtime, size), the manifest or None)


def catalog_manifests():
    """(cs10, 16 Dec 2026) the catalog's manifests as written (tools/builder/catalog/**/*.json; valued() and requires_groups()
    read them), each file read again only when its time or size changes; a file that is no JSON is left out"""
    out = []
    for f in sorted(glob.glob(os.path.join(CATALOG, '**', '*.json'), recursive=True)):
        st = os.stat(f); sig = (st.st_mtime_ns, st.st_size)
        got = _CAT.get(f)
        if not got or got[0] != sig:
            try: m = json.load(open(f, encoding='utf-8'))
            except ValueError: m = None
            got = _CAT[f] = (sig, m)
        if got[1] is not None: out.append(got[1])
    return out


def valued():
    """{switch: [values]} of the valued switches: the values the catalog's setting_switches map to (but 0), and those
    options.h's range check allows (#if OPT_X < 0 || OPT_X > N); (15 Dec 2026, cs7) a setting's "also" switches' values, and
    GUEST_CHAR_<GUEST> = id + 1 for each character a catalog mod adds for a guest ("guest_characters", tools/builder/catalog.py
    guest_switches()), the value its plan builds with (a guest no mod names stays NAME, measured as 1)"""
    out = {}
    for m in catalog_manifests():
        for s in (m.get('setting_switches') or {}).values() if isinstance(m, dict) else ():
            for v in [s] + list(s.get('also') or []) if isinstance(s, dict) else ():     # (cs7) and the switches it sets besides
                if isinstance(v, dict) and isinstance(v.get('values'), dict):
                    out.setdefault(v['switch'], set()).update(n for n in v['values'].values() if isinstance(n, int) and n > 0)
        for g, c in (m.get('guest_characters') or {}).items() if isinstance(m, dict) else ():
            if isinstance(c, int) and not isinstance(c, bool) and c >= 0:
                out.setdefault('GUEST_CHAR_' + g.upper(), set()).add(c + 1)
    for name, hi in re.findall(r'#if OPT_(\w+) < 0 \|\| OPT_\1 > (\d+)', open(os.path.join(INCLUDE, 'options.h'), encoding='utf-8').read()):
        out.setdefault(name, set()).update(range(1, int(hi) + 1))
    return {k: sorted(v) for k, v in out.items()}


def keys_of(name, vals):
    """the measured keys of a switch: NAME, or NAME=N for each value of a valued one"""
    return [f'{name}={n}' for n in vals[name]] if name in vals else [name]


# (r1st, 23 Dec 2026) BUILT: the defines a build sets itself, not options.h switches a plan names, measured as switch keys of their
# own in the module units whose C tests their marker on an #if or #elif line. Alone they change nothing; the code is measured as
# the pair with each switch they ride (`with`, cond_pairs) and the groups with each switch their code tests inside the marker's
# block (nest_groups). The builder adds the key where the build sets the define (tools/builder/codespace.py BUILT_ON).
# SNOW_GROUND: banks_build.py set_opt_flags sets -DSNOW_GROUND=1 in the all-in-one with Changing Weather or Select Weather
# (snow_ground.h SNOW_ON_GROUND = OPT_CHANGING_WEATHER && SNOW_GROUND). The measure never set it, so codespace.json had none of the
# snow ground's code (1ST's s1st_snow_load 0x060181C0: 464 bytes of C, 508 with RAMCART_CACHE; X002 12): with the snow table's
# reservation (920 bytes, not in the estimate either) the builder said 1ST "fits, free 1,442" for the owner's plan + Changing
# Weather + the read cache, which the build refused 188 bytes short (lint13b_us, 23 Dec 2026)
BUILT = {'SNOW_GROUND': {'define': '-DSNOW_GROUND=1', 'marker': 'SNOW_ON_GROUND', 'with': ['CHANGING_WEATHER', 'SELECT_WEATHER']}}
_BUILT_TESTS = {}                                 # path -> ((mtime, size), [BUILT names its #if lines test])


def built_tests(unit, kind):
    """(r1st) the BUILT names a module unit's own C tests (its marker on an #if or #elif line); [] for the other kinds"""
    if kind != 'module': return []
    p = c_path(unit)
    try: st = os.stat(p); sig = (st.st_mtime_ns, st.st_size)
    except OSError: return []
    got = _BUILT_TESTS.get(p)
    if not got or got[0] != sig:
        t = open(p, encoding='utf-8', errors='replace').read()
        got = _BUILT_TESTS[p] = (sig, sorted(n for n, b in BUILT.items()
                                             if re.search(r'^[ \t]*#[ \t]*(?:if|elif)\b[^\n]*\b%s\b' % b['marker'], t, re.M)))
    return list(got[1])


def unit_switches(idx, unit, kind):
    """the switches whose C the unit's C tests (r1st: and the BUILT defines it tests, built_tests)"""
    if kind == 'scene':
        disc, name = unit.split('/')
        return sorted(o for o, r in idx.items() if name in (r.get('scenes') or {}).get(disc, []))
    return sorted(set(o for o, r in idx.items() if unit in (r['modules'] if kind == 'module' else r['effects']))
                  | set(built_tests(unit, kind)))


_DIGESTS = {}                                     # path -> ((mtime, size), digest): each file read once per check


def _digest(p):
    """the SHA-1 of a file's LF form (line endings are the checkout's (core.autocrlf), not the commit's), b'(none)' hashed
    for a missing one; kept while the file's time and size stay the same (15 Dec 2026, cs7: the export's stale check reads
    each file once, not once per unit that includes it)"""
    try: st = os.stat(p); sig = (st.st_mtime_ns, st.st_size)
    except OSError: return hashlib.sha1(b'(none)').hexdigest()
    got = _DIGESTS.get(p)
    if got and got[0] == sig: return got[1]
    d = hashlib.sha1(open(p, 'rb').read().replace(b'\r\n', b'\n')).hexdigest()
    _DIGESTS[p] = (sig, d)
    return d


def _sha(paths, extra=''):
    """(VERSION 3, 15 Dec 2026) each file's path and digest (_digest), so the same file costs one read in a check"""
    h = hashlib.sha1(f'{VERSION}\n{extra}'.encode())
    for p in sorted(set(paths)):
        h.update(os.path.relpath(p, ROOT).replace(os.sep, '/').encode() + b'\0' + _digest(p).encode() + b'\n')
    return h.hexdigest()


INCLUDE_RE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.M)
_INCLUDES = {}                                    # path -> ((mtime, size), [the names it includes])


def include_closure(path, seen=None):
    """the files PATH includes, and those they include: each name looked for in the including file's folder, then in
    decomp/include (the compiler's order; a name found in neither, a system or generated header, is left out)"""
    seen = set() if seen is None else seen
    st = os.stat(path); sig = (st.st_mtime_ns, st.st_size)
    got = _INCLUDES.get(path)
    if not got or got[0] != sig:
        got = _INCLUDES[path] = (sig, INCLUDE_RE.findall(open(path, encoding='utf-8', errors='replace').read()))
    for name in got[1]:
        for d in (os.path.dirname(path), INCLUDE):
            p = os.path.normpath(os.path.join(d, name))
            if os.path.isfile(p):
                if p not in seen:
                    seen.add(p); include_closure(p, seen)
                break
    return seen


def input_files(unit, kind):
    """the repo files a unit's packed build reads: its C and what it includes (a header no C of the unit includes doesn't
    make it out of date), the packer, the disassembler, options.h"""
    common = [HYBRID, os.path.join(ROOT, 'tools', 'sh2', 'disasm.py'), os.path.join(HERE, 'build_modules.py'),
              os.path.join(INCLUDE, 'options.h')]
    if kind == 'module':
        c = c_path(unit)
        return common + [c] + sorted(include_closure(c))
    if kind == 'scene':                           # its C, the headers and the scene libraries scenes.py builds it with
        c, disc = c_path(unit), unit.split('/')[0]
        libs = glob.glob(os.path.join(ROOT, 'decomp', 's3', 'scenes', 'lib*.c'))
        if disc != 'S3': libs += glob.glob(os.path.join(ROOT, 'decomp', disc.lower(), 'scenes', 'lib*.c'))
        return common + [c, os.path.join(HERE, 'scenes.py')] + sorted(include_closure(c)) + sorted(libs)
    d = os.path.join(ROOT, 'decomp', 's3', 'effect')
    own = glob.glob(os.path.join(d, '*.c')) + glob.glob(os.path.join(d, '*.h'))
    inc = set()
    for f in own: include_closure(f, inc)
    return common + own + sorted(inc) + [EFFECTS, os.path.join(HERE, 'scenes.py')]


def inputs_hash(unit, kind):
    return _sha(input_files(unit, kind), unit)


def parse_report(text):
    """a hybrid.py --pack report -> {ok, free, largest, funcs: {address: [slot, C, '' | 'moved' | 'kept']}}; a refused
    build's report (HYBRID_REFUSAL_REPORT) -> ok False, error, the funcs it packed"""
    lines = text.splitlines()
    m = re.search(r'(\d+) bytes of the slots free \(the largest part (\d+)\)', lines[0] if lines else '')
    funcs = {}
    for ln in lines[1:]:
        f = LINE.match(ln)
        if f: funcs[int(f.group(1), 16)] = [int(f.group(2)), int(f.group(3)), f.group(4) or '']
    refused = re.search(r' -> refused: (.*)', lines[0] if lines else '')
    if refused: return {'ok': False, 'error': refused.group(1)[:400], 'funcs': funcs}
    return {'ok': True, 'free': int(m.group(1)) if m else 0, 'largest': int(m.group(2)) if m else 0, 'funcs': funcs}


def flags(keys):
    f = ' '.join(BUILT[k]['define'] if k in BUILT else f'-DOPT_{k}' if '=' in k else f'-DOPT_{k}=1' for k in sorted(keys))
    # CAMPAIGN_SELECT's room opens the list only with CAMPSEL_FILE set (the builder gives the disc file's id, a number of this size:
    # 28 Nov 2026 O176, a measurement with it 0 left that code out, 100 bytes short)
    if 'CAMPAIGN_SELECT' in keys: f += ' -DCAMPSEL_FILE=1190'
    return f


def scene_original(unit):
    """the original scene file a scene unit's build packs into (scenes.py's folder of the disc's originals)"""
    import scenes
    disc, name = unit.split('/')
    return os.path.join(scenes.folders(disc)[0], name + '.BIN')


def build_scenes(disc, names, keys, work):
    """the packed builds of the scene files NAMES of DISC with the switches KEYS on, in one scenes.py run in WORK ->
    {name: parse_report()'s result with its generated source, or {ok: False, error}}"""
    if os.path.isdir(work): shutil.rmtree(work)
    os.makedirs(work)
    env = dict(os.environ, CPATH=os.pathsep.join(x for x in (LAYER, os.environ.get('CPATH')) if x), HYBRID_REFUSAL_REPORT='1',
               SCENES_OUT=work, SCENES_PACK='1', HYBRID_EXTRA_CFLAGS=flags(keys))
    cmd = [sys.executable, '-I', os.path.join(HERE, 'scenes.py'), 'build', '--disc', disc] + [n + '.BIN' for n in names]
    r = subprocess.run(cmd, capture_output=True, text=True, env=env, encoding='utf-8', errors='replace')
    msg = [ln for ln in (r.stdout + r.stderr).strip().splitlines() if ln.strip()]
    out = {}
    for n in names:
        rep = os.path.join(work, n + '.BIN.txt')
        res = parse_report(open(rep, encoding='utf-8').read()) if os.path.isfile(rep) else None
        if res is None or not res['ok']:
            o = {'ok': False, 'error': ((res or {}).get('error') or (msg[-1] if msg else 'exit %d' % r.returncode))[:400]}
            if res is not None: o['funcs'] = res['funcs']
            out[n] = o
            continue
        src = os.path.join(work, 'src', n + '.c')
        res['src'] = open(src, encoding='utf-8').read() if os.path.isfile(src) else ''
        out[n] = res
    return out


def build(unit, kind, keys, work):
    """the packed build of UNIT with the switches KEYS on, in WORK -> parse_report()'s result, or {ok: False, error}"""
    if kind == 'scene':
        disc, name = unit.split('/')
        return build_scenes(disc, [name], keys, work)[name]
    if os.path.isdir(work): shutil.rmtree(work)
    os.makedirs(work)
    env = dict(os.environ, CPATH=os.pathsep.join(x for x in (LAYER, os.environ.get('CPATH')) if x), HYBRID_REFUSAL_REPORT='1')
    if kind == 'module':
        base = build_modules.MODULES[unit][0]
        out = os.path.join(work, unit + '.BIN')
        rep = out + '.txt'
        opts = sorted(k for k in keys if k not in BUILT)
        cmd = [sys.executable, '-I', HYBRID, os.path.join(build_modules.originals(), unit + '.BIN'), f'{base:08X}', c_path(unit),
               out, '--report', rep, '--pack', '--pack-keep'] + (['--opt', ','.join(opts)] if opts else [])
        env['HYBRID_KEEP'] = ','.join(f'{x:08X}' for x in build_modules.KEEP_ORIGINAL.get(unit, []))
        defs = [BUILT[k]['define'] for k in sorted(keys) if k in BUILT]     # (r1st) a BUILT define: a flag, not an --opt switch
        if defs: env['HYBRID_EXTRA_CFLAGS'] = ' '.join([env.get('HYBRID_EXTRA_CFLAGS', '')] + defs).strip()
    else:
        rep = os.path.join(work, unit + '.txt')
        cmd = [sys.executable, '-I', EFFECTS, 'build', unit]
        env.update(EFFECT_OUT=work, HYBRID_EXTRA_CFLAGS=flags(keys))
        cache = os.path.join(build_modules.WORK, 'decomp_build', 'S3', 'effect', 'cache')
        if os.path.isdir(cache): shutil.copytree(cache, os.path.join(work, 'cache'))     # the blocks' analysis, as effects.py keeps it
    r = subprocess.run(cmd, capture_output=True, text=True, env=env, encoding='utf-8', errors='replace')
    res = parse_report(open(rep, encoding='utf-8').read()) if os.path.isfile(rep) else None
    if r.returncode or res is None or not res['ok']:
        msg = [ln for ln in (r.stdout + r.stderr).strip().splitlines() if ln.strip()]
        out = {'ok': False, 'error': (msg[-1] if msg else f'exit {r.returncode}')[:400]}
        if res is not None and not res['ok']: out.update(error=res['error'], funcs=res['funcs'])    # refused: the sizes it had
        return out
    if kind == 'effect':
        src = os.path.join(work, 'src', unit + '.c')
        res['src'] = open(src, encoding='utf-8').read() if os.path.isfile(src) else ''
    return res


def marks(text, name):
    return sorted({int(x, 16) for x in re.findall(r'^\s*%s\((0x[0-9A-Fa-f]+)\)' % name, text, re.M)})


def run_builds(tasks, jobs):
    """{unit: {key: build()}} for TASKS [(unit, kind, key)]: key '' the base build, 'A' a switch alone, 'A|B' two
    together; every build in one pool. The scene files of one disc with the same key are built in one scenes.py run"""
    def one(t):
        u, kind, k = t
        return t, build(u, kind, k.split('|') if k else [], os.path.join(SCRATCH, 'measure', u, k.replace('=', '_').replace('|', '+') or 'base'))

    def scene_group(g):
        (disc, k), names = g
        work = os.path.join(SCRATCH, 'measure', 'scenes_' + disc, k.replace('=', '_').replace('|', '+') or 'base')
        return disc, k, build_scenes(disc, names, k.split('|') if k else [], work)
    groups = {}
    for u, kind, k in tasks:
        if kind == 'scene': groups.setdefault((u.split('/')[0], k), []).append(u.split('/')[1])
    out = {}
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for (u, kind, k), r in ex.map(one, [t for t in tasks if t[1] != 'scene']):
            out.setdefault(u, {})[k] = r
        for disc, k, res in ex.map(scene_group, sorted(groups.items())):
            for n, r in res.items(): out.setdefault(f'{disc}/{n}', {})[k] = r
    return out


def pairs_to_build(rec):
    """the pairs of switch keys (of two different switches) that change the same function or define the same new one:
    built together, their first-order sum is corrected (tools/builder/codespace.py second_order). (xsfit2, 18 Dec 2026) And
    the record's `cond_pairs` (cond_pairs()) of two switches measured alone"""
    touched = {k: {a for a, s, c in v.get('funcs') or ()} for k, v in rec.get('switches', {}).items()}
    ks = sorted(touched)
    out = [f'{k1}|{k2}' for i, k1 in enumerate(ks) for k2 in ks[i + 1:]
           if k1.split('=')[0] != k2.split('=')[0] and touched[k1] & touched[k2]]
    ok = {k for k, v in rec.get('switches', {}).items() if 'funcs' in v}
    have = set(out)
    return out + [p for p in rec.get('cond_pairs') or () if p not in have and set(p.split('|')) <= ok]


COND = re.compile(r'^[ \t]*#[ \t]*(?:if|elif|define)\b(.*)$', re.M)


def cond_pairs(text, keys):
    """(xsfit2, 18 Dec 2026) the pairs of the switch keys KEYS (two different switches) that the source TEXT names together on
    one #if, #elif or #define line, sorted as pairs_to_build writes them: code under `#if OPT_A && OPT_B` that neither switch
    alone changes, which the same-function rule never built and the requires groups build only for items that require each
    other. X003's x003_debug_menu under OPT_DEBUG_ROOM && OPT_CART_CODE (R8) is 48 bytes where DEBUG_ROOM alone makes it 12 and
    CART_CODE alone leaves the whole menu: the estimate took 12, and PC Native's choice with Retail debug mode was 36 bytes
    short of it. A #define names both for a test elsewhere (X003_MARKS_SHARED)"""
    by = {}
    for k in keys: by.setdefault(k.split('=')[0], []).append(k)
    out = set()
    for m in COND.finditer(re.sub(r'\\\r?\n', ' ', text)):          # (a condition continued over lines: one line)
        ns = sorted(set(re.findall(r'\bOPT_(\w+)', m.group(1))) & set(by))
        for i, n1 in enumerate(ns):
            for n2 in ns[i + 1:]:
                out |= {'|'.join(sorted((k1, k2))) for k1 in by[n1] for k2 in by[n2]}
        for n, b in BUILT.items():                # (r1st) a BUILT define's marker: the define with each switch it rides
            if n in by and re.search(r'\b%s\b' % b['marker'], m.group(1)):
                out |= {'|'.join(sorted((k1, k2))) for w in b['with'] if w in by for k1 in by[w] for k2 in by[n]}
    return sorted(out)


IF_OPEN = re.compile(r'^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b(.*)$')


def nest_groups(text, keys):
    """(r1st, 23 Dec 2026) the groups 'A|B|C' (sorted, as pairs_to_build writes keys) of each BUILT define with a switch it rides
    (`with`) and each switch the code inside its marker's #if block tests (OPT_X anywhere in it), of the switch keys KEYS. That
    code exists only with both the define and its switch on, so neither alone nor their pair shows what X changes in it: 1ST's
    s1st_snow_load (#if SNOW_ON_GROUND) calls the read cache's rc_vdrop under #if OPT_RAMCART_CACHE (44 bytes) and picks the bank
    with OPT_SCENARIO_BANKS. Built as groups (add_groups), not counted as the catalog's requires"""
    by = {}
    for k in keys: by.setdefault(k.split('=')[0], []).append(k)
    out = set()
    for n, b in BUILT.items():
        if n not in by: continue
        withs = [w for w in b['with'] if w in by]
        if not withs: continue
        inner, stack = set(), []                 # stack: per open #if, whether it is (or sits inside) the marker's block
        for ln in re.sub(r'\\\r?\n', ' ', text).splitlines():
            m = IF_OPEN.match(ln)
            if m:
                d, cond = m.group(1), m.group(2)
                if d in ('if', 'ifdef', 'ifndef'):
                    stack.append(bool(stack and stack[-1]) or bool(re.search(r'\b%s\b' % b['marker'], cond)))
                elif d == 'elif' and stack:
                    stack[-1] = bool(len(stack) > 1 and stack[-2]) or bool(re.search(r'\b%s\b' % b['marker'], cond))
                elif d == 'else' and stack:
                    stack[-1] = bool(len(stack) > 1 and stack[-2])   # (the #else of `#if MARKER`: the code without it)
                elif d == 'endif' and stack:
                    stack.pop()
                if d in ('if', 'elif') and stack and stack[-1]: inner |= set(re.findall(r'\bOPT_(\w+)', cond))
                continue
            if stack and stack[-1]: inner |= set(re.findall(r'\bOPT_(\w+)', ln))
        inner &= set(by)
        inner -= {n, *b['with']}
        for w in withs:
            for x in sorted(inner):
                out |= {'|'.join(sorted((kw, kx, k))) for kw in by[w] for kx in by[x] for k in by[n]}
    return sorted(out)


def pair_record(rec, pair, r, est):
    """the corrections of a pair's build R against first_order: {ok, error?, funcs: [[address, slot change, C change]
    (a new function: [address, slot, C, 1]; one gone: [address, 0, 0, -1])]}. (cs10) A requires group of three or more
    switches: against first_order with the record's pairs and smaller groups in it (the builder's second_order) as well"""
    if 'funcs' not in r: return {'ok': False, 'error': r.get('error', '')}
    keys = sorted(pair.split('|'))
    slot, size, _ = est.first_order(rec, keys)
    if len(keys) > 2: est.second_order(rec, keys, slot, size)
    real = {a: (s, c) for a, (s, c, f) in r['funcs'].items()}
    rows = []
    for a in sorted(set(real) | set(size)):
        if a in real and a in size:
            if (real[a][0] - slot[a], real[a][1] - size[a]) != (0, 0): rows.append([a, real[a][0] - slot[a], real[a][1] - size[a]])
        elif a in real: rows.append([a, real[a][0], real[a][1], 1])
        else: rows.append([a, 0, 0, -1])
    out = {'ok': r['ok'], 'funcs': rows}
    if not r['ok']: out['error'] = r['error']
    return out


def add_groups(rec, want, runs, est):
    """(cs10) the requires groups WANT (requires_groups) into the record from their builds RUNS {key: build()}: one of two
    switches is a pair (`pairs`; one that changes the same function is there already, from pairs_to_build), one of three or
    more a group (`groups`), the smaller first (pair_record: each against the pairs and the smaller groups in it); `requires`
    the keys, which check() compares with the catalog's. (r1st) The record's `nest_groups` (nest_groups()) are built and kept
    as groups too, and are not in `requires`"""
    rec.pop('groups', None); rec.pop('requires', None)
    pairs, groups = rec.setdefault('pairs', {}), {}
    for g in sorted(set(want) | set(rec.get('nest_groups') or ()), key=lambda g: (g.count('|'), g)):
        if g.count('|') == 1 and g in pairs: continue
        if g not in runs: continue
        if g.count('|') == 1: pairs[g] = pair_record(rec, g, runs[g], est)
        else:
            rec['groups'] = groups                   # (pair_record's second_order reads the smaller ones)
            groups[g] = pair_record(rec, g, runs[g], est)
    if not groups: rec.pop('groups', None)
    if want: rec['requires'] = sorted(want)


def record(unit, kind, keys, runs):
    """the unit's record from its builds RUNS {key: build()} ('' the base build; the switches alone)"""
    base = runs['']
    if not base['ok']:
        return {'kind': kind, 'error': base['error']}
    if kind == 'module':
        src = open(c_path(unit), encoding='utf-8').read()
        allmarks = src + hybrid.local_includes(c_path(unit), src)
        size = os.path.getsize(os.path.join(build_modules.originals(), unit + '.BIN'))
        addr = build_modules.MODULES[unit][0]
    elif kind == 'scene':                         # the source scenes.py built (its own C with the library's copies)
        src = allmarks = base.get('src') or open(c_path(unit), encoding='utf-8').read()
        size, addr = os.path.getsize(scene_original(unit)), SCENE_BASE
    else:
        src = allmarks = base.get('src', '')
        size, addr = 0x8000, 0x06048D00
    names = option_index.header_names()
    defined = set(base['funcs'])
    for k in keys:
        defined |= set(runs[k].get('funcs') or ())
    carry = hybrid.kept_with_options(src, defined, names)       # a kept one fails the build (hybrid.py, --pack-keep)
    odd_ok = set()
    for r in runs.values():
        if r['ok']: odd_ok |= {a for a, (s, c, f) in r['funcs'].items() if a % 4 and f != 'moved' and f != 'kept'}
    bf = base['funcs']
    pre = [a for a, (s, c, f) in bf.items() if f == 'kept' and c <= s and not (a % 4 and a not in odd_ok)]
    rec = {'kind': kind, 'base': addr, 'size': size, 'inputs': inputs_hash(unit, kind),
           'funcs': [[a, s, c] for a, (s, c, f) in sorted(bf.items())], 'room': sum(s for s, c, f in bf.values()),
           'free': base['free'], 'largest': base['largest'],
           'kept': sorted(a for a, v in bf.items() if v[2] == 'kept'), 'pre_kept': sorted(pre),
           'odd_ok': sorted(odd_ok), 'keep_r0': marks(allmarks, 'KEEPR0'), 'helpers': marks(allmarks, 'HELPER'),
           'options': sorted(carry), 'switches': {}}
    for k in keys:
        r = runs[k]
        if 'funcs' not in r:                            # failed before packing: nothing to estimate from
            rec['switches'][k] = {'ok': False, 'error': r['error']}; continue
        diff = [[a, s, c] for a, (s, c, f) in sorted(r['funcs'].items()) if a not in bf or bf[a][:2] != [s, c]]
        rec['switches'][k] = {'ok': r['ok'], 'funcs': diff, 'gone': sorted(set(bf) - set(r['funcs'])),
                              'kept': sorted(a for a, v in r['funcs'].items() if v[2] == 'kept')}
        if r['ok']: rec['switches'][k].update(free=r['free'], largest=r['largest'])
        else: rec['switches'][k]['error'] = r['error']        # refused alone: the sizes it packed (HYBRID_REFUSAL_REPORT)
    cp = cond_pairs(allmarks, [k for k in keys if 'funcs' in rec['switches'][k]])     # (xsfit2) pairs_to_build builds them
    if cp: rec['cond_pairs'] = cp
    ng = nest_groups(allmarks, [k for k in keys if 'funcs' in rec['switches'][k]])    # (r1st) built as groups (main)
    if ng: rec['nest_groups'] = ng
    return rec


def load():
    if os.path.isfile(DATA):
        try: return json.load(open(DATA, encoding='utf-8'))
        except ValueError: pass
    return {'format': 1, 'units': {}}


def index_files():
    """the files that decide which units there are and which switches each one's C tests: every .c and header under decomp/
    (option_index reads them all), option_index.py and build_modules.py (the modules). This tool's own rules for them
    (units, unit_switches, keys_of) count through VERSION: a change there bumps it"""
    out = []
    for d, dirs, files in os.walk(os.path.join(ROOT, 'decomp')):
        dirs[:] = [x for x in dirs if x != '__pycache__']
        out += [os.path.join(d, f) for f in files if f.endswith(('.c', '.h'))]
    return out + [os.path.join(HERE, f) for f in ('option_index.py', 'build_modules.py')]


def index_stamp(vals=None):
    """(15 Dec 2026, cs7) the measurement stamp's index hash: index_files()' digests and the valued switches' values (the
    catalog's settings). The same hash in a tree (a checkout or an export, no git needed) means the same units testing the same
    switches as when the file was saved, so out_of_date() can take them from the file's stamp instead of reading the C"""
    vals = valued() if vals is None else vals
    # (r1st, 23 Dec 2026) and BUILT: a stamp from before it doesn't list SNOW_GROUND among the switches 1ST, X002 and X013 test, so
    # those units are out of date (the builder can't judge them with the snow ground on) until measured again
    return _sha(index_files(), 'index\n' + json.dumps(vals, sort_keys=True) + ('\n' + json.dumps(BUILT, sort_keys=True) if BUILT else ''))


def tests(idx, us=None, vals=None):
    """{unit: [the switch keys its C tests]} from option_index's IDX (the keys a full measurement builds)"""
    us = units(idx) if us is None else us
    vals = valued() if vals is None else vals
    return {u: sorted({k for o in unit_switches(idx, u, kind) for k in keys_of(o, vals)}) for u, kind in us.items()}


def _setting_keys(m, setting=None, value=None):
    """an item's switch keys as a plan sets them (tools/builder/catalog.py item_switches): its "switches", and each setting's
    switch and "also" switches at the setting's default (SETTING at VALUE instead), NAME=N for a number other than 0. A seed
    setting (any number) is left out"""
    out = list(m.get('switches') or ())
    for sid, v in (m.get('setting_switches') or {}).items():
        if not isinstance(v, dict) or v.get('seed'): continue
        st = next((s for s in m.get('settings') or () if isinstance(s, dict) and s.get('id') == sid), None)
        if not st: continue
        val = value if sid == setting else st.get('default')
        for sw in [v] + list(v.get('also') or []):
            vs = sw.get('values') if isinstance(sw.get('values'), dict) else {}
            n = vs.get(val, vs.get(st.get('default'), 0))
            if isinstance(n, int) and not isinstance(n, bool) and n: out.append(f'{sw["switch"]}={n}')
    return out


def _variants(m):
    """the switch keys an item can be built with: its defaults, then each setting's other values one at a time"""
    out = [_setting_keys(m)]
    for sid, v in (m.get('setting_switches') or {}).items():
        if not isinstance(v, dict) or v.get('seed') or not isinstance(v.get('values'), dict): continue
        st = next((s for s in m.get('settings') or () if isinstance(s, dict) and s.get('id') == sid), None)
        if not st: continue
        out += [_setting_keys(m, sid, val) for val in v['values'] if val != st.get('default')]
    return out


def _tested_key(k, tested):
    """the key K in a unit's form (TESTED: the keys its C tests), or None: NAME and NAME=1 are one build (builder norm_keys)"""
    if k in tested: return k
    if '=' not in k and k + '=1' in tested: return k + '=1'
    if k.endswith('=1') and k[:-2] in tested: return k[:-2]
    return None


def requires_groups(tests_):
    """(cs10, 16 Dec 2026) {unit: [group keys 'A|B|C', sorted]} the requires groups each unit is built with: for each catalog
    item with `requires`, its switches together with those of the items it requires (followed down: what those require too),
    in each unit whose C tests one of the item's and one of theirs (TESTS_: {unit: [the keys its C tests]}, tests()). In a plan
    the items an item requires are on whenever it is (an unmet requirement is a plan problem, tools/builder/catalog.py), with
    their "switches" on and their "off_switches" off (the retail debug mode's STRIP_DEBUG: catalog.off_switches sets it only
    while that item is off), as in the measure's base build, which has every switch off. So code under `#if A && B` that no
    switch alone and no same-function pair shows is measured: debug-menu's DEBUG_HOTKEYS (config_page.h CFG_HAS_DK =
    CONFIG_PAGE && DEBUG_HOTKEYS && !STRIP_DEBUG) with config-page's CONFIG_PAGE and the retail debug mode's DEBUG_PAD1 and
    DEBUG_ROOM. An item with settings: one group for its defaults, one for each other value of a setting (_variants)"""
    items = {}
    for m in catalog_manifests():
        if isinstance(m, dict) and isinstance(m.get('id'), str): items.setdefault(m['id'], m)
    out = {}
    for i, m in sorted(items.items()):
        if not m.get('requires'): continue
        req, todo = set(), list(m['requires'])
        while todo:                                   # the items it requires, followed down
            r = todo.pop()
            if r in items and r not in req and r != i:
                req.add(r); todo += list(items[r].get('requires') or ())
        off = {o for r in req for o in items[r].get('off_switches') or ()}
        on = [k for r in sorted(req) for k in _setting_keys(items[r]) if k.split('=')[0] not in off]
        if not on: continue
        variants = _variants(m)
        for u, t in tests_.items():
            t = set(t)
            rk = {_tested_key(k, t) for k in on} - {None}
            if not rk: continue
            for v in variants:
                sk = {_tested_key(k, t) for k in v} - {None}
                if not sk or sk <= rk or rk <= sk: continue      # (nothing of the item's own, or nothing required beside it)
                out.setdefault(u, set()).add('|'.join(sorted(sk | rk)))
    return {u: sorted(g) for u, g in sorted(out.items())}


def save(data, idx=None):
    """write the file; IDX (option_index's index of this tree) adds the measurement stamp (index_stamp, the units' kinds and
    the switches each one's C tests: what an export checks its own sources against, tools/builder/codespace.py stale())"""
    os.makedirs(os.path.dirname(DATA), exist_ok=True)
    data['made'] = datetime.datetime.now().isoformat(timespec='seconds')
    if idx is not None:
        vals = valued()
        us = units(idx)
        data['stamp'] = {'index': index_stamp(vals), 'kinds': us, 'tests': tests(idx, us, vals)}
    with open(DATA, 'w', encoding='utf-8', newline='\n') as f:
        f.write('{"format": 1, "made": %s, "tool": "tools/decomp/codespace.py", "version": %d,\n'
                % (json.dumps(data['made']), VERSION))
        if data.get('stamp'): f.write('"stamp": ' + json.dumps(data['stamp'], separators=(',', ':'), sort_keys=True) + ',\n')
        f.write('"units": {\n')
        us = sorted(data['units'].items())
        for i, (u, r) in enumerate(us):              # one unit's record a line: readable diffs
            f.write(json.dumps(u) + ': ' + json.dumps(r, separators=(',', ':'), sort_keys=True) + (',\n' if i + 1 < len(us) else '\n'))
        f.write('}}\n')


def check(data, idx=None):
    """(15 Dec 2026, cs7) {'stale': [(unit, why)] of the units whose record is missing or out of date, 'tests': {unit: [the
    switch keys its C tests now]}, 'kinds': {unit: kind}, 'from': 'stamp' | 'index'}. IDX: option_index's index, a function
    giving it, or None (option_index.index() with no cache). When the file's stamp matches this tree (index_stamp) the
    units and their switches are the stamp's and IDX is not needed: only each unit's inputs are hashed (a fraction of a
    second; the builder's export runs this at every fresh start)"""
    vals = valued()
    st = data.get('stamp') or {}
    if st.get('index') and st.get('index') == index_stamp(vals) and st.get('tests') is not None:
        us, want, src = dict(st['kinds']), {u: set(v) for u, v in st['tests'].items()}, 'stamp'
    else:
        if callable(idx): idx = idx()
        if idx is None: idx = option_index.index()
        us = units(idx)
        want, src = {u: set(v) for u, v in tests(idx, us, vals).items()}, 'index'
    groups = requires_groups({u: sorted(v) for u, v in want.items()})     # (cs10) from the catalog's `requires`
    out = []
    for u, kind in us.items():
        r = data['units'].get(u)
        if not r: out.append((u, 'not measured')); continue
        if r.get('inputs') != inputs_hash(u, kind): out.append((u, 'its C or the build tools changed'))
        elif want[u] != set(r.get('switches', {})): out.append((u, 'the switches it tests changed'))
        elif 'error' not in r and set(r.get('requires') or ()) != set(groups.get(u, ())): out.append((u, REQUIRES_WHY))
    out += [(u, 'no longer a unit') for u in data['units'] if u not in us]
    return {'stale': out, 'tests': {u: sorted(v) for u, v in want.items()}, 'kinds': us, 'from': src, 'groups': groups}


REQUIRES_WHY = 'the requires groups changed (the catalog\'s requires; only those are built)'


def out_of_date(data, idx):
    """[(unit, why)] of the units whose record is missing or out of date (check())"""
    return check(data, idx)['stale']


def selection(args):
    """the switches named on the command line (and a preset file's)"""
    names, vals = option_names(), valued()
    out = []
    for a in args.switches:
        if a == 'all': out += [f'{n}={vals[n][-1]}' if n in vals else n for n in names]
        else: out.append(a)
    if args.preset:
        out += [ln.split('#')[0].strip() for ln in open(args.preset, encoding='utf-8') if ln.split('#')[0].strip()]
    return sorted(set(out))


RELINKED = os.path.join(ROOT, 'tools', 'builder', 'data', 'codespace_relinked.json')


def flag_keys(flags, vals=None):
    """(cs7) the switch keys a build's compiler flags turn on, in this file's form: -DOPT_NAME=1 -> NAME, NAME=N for a valued
    switch or another value (a Config start value: CFG_START_WIN_COLOUR_S1=18); =0 is off"""
    vals = valued() if vals is None else vals
    out = {n for n, b in BUILT.items() if b['define'] in flags}      # (r1st) a BUILT define the build set: its key
    for f in flags:
        m = re.match(r'-DOPT_(\w+)(?:=(\S+))?$', f)
        if not m or (m.group(2) or '1') == '0': continue
        v = m.group(2) or '1'
        out.add(f'{m.group(1)}={v}' if m.group(1) in vals or v != '1' else m.group(1))
    return sorted(out)


def measure_relinked(folder, switches, data, plan=None):
    """the relinked layout's measurement (16 Nov 2026; the builder's Definitive estimate, tools/builder/codespace.py
    relinked_estimate) from a `banks_build.py relink` output FOLDER (its manifest.json; a fitcheck's
    <target>/on/banks/new_opt/relinked): per module its room for code (the region less what another file takes at its end
    (relink_modules.ROOM, the manifest's `room`) and its hole), the bytes the relink used (its functions and islands) and this
    file's C bytes for its switches (the estimate adds a choice's change from them). (15 Dec 2026, cs7) The switches: the
    folder's cflags.txt (every -DOPT_ the relink compiled with), else SWITCHES with SCENARIO_BANKS; PLAN (the template's plan
    switches): the ones the build adds to a plan (`added`: the Campaign select, the split battles ...) and leaves out
    (`dropped`). And per module the layout itself (`layout`: the region, the pinned functions, the jumps, the islands, the
    hole, each function's relinked size and alignment), which the builder lays a choice's sizes out on. -> one target's
    record for codespace_relinked.json"""
    import banks_build, relink_modules
    est = estimator()
    vals = valued()
    cf = os.path.join(folder, 'cflags.txt')
    keys_all = (flag_keys(open(cf, encoding='utf-8').read().split(), vals) if os.path.isfile(cf)
                else sorted(set(switches) | {'SCENARIO_BANKS'}))
    if 'SCENARIO_BANKS' not in keys_all: keys_all = sorted(set(keys_all) | {'SCENARIO_BANKS'})
    reserved = {'X007': banks_build.S1_X007_ROOM + banks_build.BATTLE_END - banks_build.BATTLE_ADDR,
                'X013': banks_build.S1_X013_ROOM, 'X002': 24 * banks_build.ITEM_ROWS_N,
                'X008': banks_build.S1_PARTS_N * 52}     # banks_build.relink's ROOM (a manifest from before its `room`)
    out = {}
    for m in json.load(open(os.path.join(folder, 'manifest.json'), encoding='utf-8')):
        u, rec = m['module'], data['units'].get(m['module'])
        if not rec or 'error' in rec: continue
        hole = m.get('hole')
        hole_n = hole[1] if hole else 0           # (X003's items' text: a hole in the layout, counted in `free` as an island)
        ext = relink_modules.EXT.get(u)
        # (cs7) the region's end another file takes: the manifest's `room` (relink_modules.ROOM: X002's item rows, X007's and
        # X013's S1 code, X008's S1 sprite parts, X014's S2 stage lists, the spell icon tables; X039's reservations); before
        # 27 Nov 2026 manifests had none (the table above). A module laid out into its extension (X018) has none
        # (and since cs7 a manifest with `align` has `room` whenever the end is taken: none means none)
        room_end = m.get('room', 0) if ('align' in m or m.get('ext')) else m.get('room', reserved.get(u, 0))
        res = hole_n + room_end
        keys, unknown = est.keys_for(rec, keys_all)
        c, errors = est.c_bytes(rec, keys)
        if errors or unknown: sys.exit(f'{u}: no measurement of {errors or unknown} (measure the unit first)')
        # (x018room, 25 Nov 2026) a module with an extension (relink_modules.EXT: X018) has its room too, which the relink
        # takes when the region alone holds no layout; `free` then counts it (the manifest's "ext")
        room_ext = ext[1] - ext[0] if ext else 0
        used_ext = m['ext'][1] - m['ext'][0] if m.get('ext') else 0
        out[u] = {'room': m['hi'] - m['lo'] - res + room_ext, 'reserved': res, 'used': m['hi'] - m['lo'] + used_ext - m['free'] - hole_n,
                  'c': c, 'keys': keys}
        # (x13r, 4 Dec 2026) the relaxation the layout got: its code unrelaxed less relaxed (the builder's tight test,
        # tools/builder/codespace.py relax_margin): `used` less the islands (X003's hole is in neither). A module that took its
        # extension (X018) has the gap before it in `used` and not in `islands`: no figure (the builder's fallback).
        # (cs7) The functions' relaxed sizes are the map's: `used` less the islands also held the jumps' bytes, which made
        # 1ST's relaxation (604 bytes) 0
        if m.get('unrelaxed') and not m.get('ext'):
            out[u]['relax'] = max(0, m['unrelaxed'] - sum(sz for o, a, sz in m['map']))
        if 'align' in m:                          # (cs7) the layout, from a manifest that has the alignments
            out[u]['layout'] = {'base': rec['base'], 'size': rec['size'], 'lo': m['lo'], 'hi': m['hi'], 'hi_lay': m['hi'] - room_end,
                                'pinned': m.get('pinned') or [], 'jumps': [[p, k] for p, t, k in m.get('jumps') or ()],
                                'islands': m.get('islands') or [], 'hole': hole, 'ext': list(ext) if ext else None,
                                'map': [[o, sz] for o, a, sz in m['map']], 'align': m['align']}
            if u == '1ST':                        # (1ST's hole is the spell slots' RAM, there with some switches only:
                h = open(os.path.join(INCLUDE, 'spell_slots.h'), encoding='utf-8').read()     # banks_build.spell_slots_ext)
                at = re.search(r'#define\s+SS_EXT_AT\s+(0x[0-9A-Fa-f]+)', h)
                n = re.search(r'#define\s+SS_EXT_BYTES\s+(\d+)', h)
                out[u]['layout']['ss_ext'] = {'at': int(at.group(1), 16), 'bytes': int(n.group(1)), 'on': 'SPELL_SLOTS',
                                              'unless': ['CART_CODE', 'CART_CODE_TEST', 'EXTENDED_SPELLS', 'SKILL_TREE', 'EXTENDED_CHARS', 'EXTENDED_ITEMS']}
                # (r1st, 23 Dec 2026) and the snow ground's table (banks_build.first_hole: snow_tab, right below the spell slots'
                # RAM, one reservation with it when both are there), kept with SNOW_GROUND (the all-in-one with Changing Weather):
                # the estimate had only the spell slots', so 1ST's 920 bytes of it were room for code
                h = open(os.path.join(INCLUDE, 'snow_ground.h'), encoding='utf-8').read()
                v = {k: re.search(r'#define\s+%s\s+(0x[0-9A-Fa-f]+|\d+)' % k, h) for k in ('SNOW_TAB_END', 'SNOW_TAB_N', 'SNOW_TAB_HEAD', 'SNOW_TAB_ENTRY')}
                if not all(v.values()): sys.exit('snow_ground.h: SNOW_TAB_END / SNOW_TAB_N / SNOW_TAB_HEAD / SNOW_TAB_ENTRY not found')
                end, n, head, ent = (int(x.group(1), 0) for x in v.values())
                out[u]['layout']['snow_tab'] = {'at': end - head - ent * n, 'bytes': head + ent * n, 'on': 'SNOW_GROUND'}
            # (r1st) the module's HELPERs that other C names by address (relink_modules.helper_pins): the relink pins each one the
            # build compiles, so one too long for its host's tail becomes a jump there (1ST's s1st_snow_load 0x060181C0, named by
            # X002 and the battle preparation). Listed whether this layout compiled them or not: a choice's estimate pins them too
            ap = addr_helpers(u, rec.get('helpers') or ())
            if ap: out[u]['layout']['addr_pins'] = ap
    rec = {'made': datetime.datetime.now().isoformat(timespec='seconds'), 'codespace_made': data.get('made'),
           'switches': keys_all, 'units': out}
    if plan is not None:                          # (a plan's NAME=1 of a switch with no values is the build's NAME)
        pk = {k[:-2] if k.endswith('=1') and k.split('=')[0] not in vals else k for k in plan}
        names = {k.split('=')[0] for k in keys_all}
        rec['added'] = sorted(k for k in keys_all if k not in pk and k != 'SCENARIO_BANKS' and k not in BUILT)   # (r1st: the builder adds BUILT itself)
        rec['dropped'] = sorted({k.split('=')[0] for k in pk if k.split('=')[0] not in names})
    return rec


def addr_helpers(unit, helpers):
    """(r1st, 23 Dec 2026) the HELPERS of the module UNIT that C outside its own sources names by address: the ones the relink
    pins when it compiles them (relink_modules.helper_pins' rule, from the sources alone)"""
    import relink_modules
    hs = set(helpers)
    if not hs: return []
    own = set(relink_modules.includes_of(c_path(unit)))
    span = {m: (b, b + os.path.getsize(os.path.join(build_modules.originals(), m + '.BIN'))) for m, (b, _) in build_modules.MODULES.items()
            if os.path.isfile(os.path.join(build_modules.originals(), m + '.BIN'))}
    out = set()
    for path, owners, nums in relink_modules.c_numbers():
        if path in own: continue
        rel = os.path.relpath(path, ROOT).replace('\\', '/')
        for v in nums & hs:
            if unit not in owners and any(span[o][0] <= v < span[o][1] for o in owners if o in span): continue
            if relink_modules.overlay_own(rel, v): continue
            out.add(v)
    return sorted(out)


def plan_switches(template):
    """the builder's plan switches for TEMPLATE's defaults (fitcheck.plan_switches: the settings of the work folder)"""
    import fitcheck
    return fitcheck.plan_switches(template)


def estimator():
    """tools/builder/codespace.py, the builder's estimate (loaded by path: it is codespace.py too)"""
    import importlib.util
    spec = importlib.util.spec_from_file_location('sf3sync_codespace_estimate', os.path.join(ROOT, 'tools', 'builder', 'codespace.py'))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


def show(est):
    for u, r in sorted(est.items(), key=lambda x: -x[1]['fill']):
        if not r['touched']: continue
        verdict = 'fits' if r['fits'] else 'WON\'T FIT: ' + ', '.join(f'{a:08X}' for a in r['stuck']) + ' find no place'
        print(f'{u:5} takes {r["taken"]:5d} of the spare {r["spare"]:5d} ({r["fill"] * 100:5.1f} %; room {r["room"]})  '
              f'free {r["free"]:5d} (largest {r["largest"]})  {verdict}'
              + (f'  [not measured: {", ".join(r["unknown"])}]' if r['unknown'] else ''))


def real_free(m, rr):
    """(xsfit2, 18 Dec 2026) a relink's free code bytes in a module as the relinked estimate counts them (the room less the code),
    from its manifest entry M and the module's relinked layout RR (--relinked's record): the manifest's `free` less the end
    another file takes (`reserved` less the measured hole). X003's items' text hole is one of the layout's islands and never in
    `free`, so taking it off again (as --relinked-check did) showed X003 1,544 bytes short of a relink that fitted"""
    hole = (rr.get('layout') or {}).get('hole')
    return m['free'] - rr['reserved'] + (hole[1] if hole else 0)


def main():
    ap = argparse.ArgumentParser(description='code space: measure, check, estimate')
    ap.add_argument('switches', nargs='*', help='UNIT names to measure, or with --estimate/--verify the switches')
    ap.add_argument('--all', action='store_true', help='measure every unit, out of date or not')
    ap.add_argument('--jobs', type=int, default=max(2, (os.cpu_count() or 4) // 2))
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--estimate', action='store_true')
    ap.add_argument('--verify', action='store_true')
    ap.add_argument('--preset')
    ap.add_argument('--relinked', metavar='FOLDER', help='the relinked layout\'s measurement from a banks_build.py relink '
                    'output folder built with the switches given (tools/builder/data/codespace_relinked.json)')
    ap.add_argument('--target', default='ALL', help='(cs7) with --relinked / --relinked-check: the layout\'s name (ALL, the '
                    'all-in-one with the Synchronology; ALL_nosync; S1; S2: tools/builder/codespace.py relink_target)')
    ap.add_argument('--template', help='(cs7) with --relinked: the template whose plan the relink was built from (definitive, '
                    'definitive-s1, definitive-s2): the switches the build adds and leaves out are recorded against it')
    ap.add_argument('--relinked-check', metavar='FOLDER', help='the relinked estimate for the switches given against that '
                    'relink output (built with them): each module\'s free bytes, estimated and real')
    a = ap.parse_args()
    idx = option_index.index()
    data = load()
    if a.relinked:
        # (cs7) one target's layout into the file's `targets` (format 2); --template: the plan it is measured against
        rec = measure_relinked(a.relinked, selection(a), data, plan_switches(a.template) if a.template else None)
        old = {}
        if os.path.isfile(RELINKED):
            try: old = json.load(open(RELINKED, encoding='utf-8'))
            except ValueError: old = {}
        targets = old.get('targets') or {}
        targets[a.target] = rec
        r = {'format': 2, 'made': rec['made'], 'targets': dict(sorted(targets.items()))}
        with open(RELINKED, 'w', encoding='utf-8', newline='\n') as f: json.dump(r, f, indent=0, sort_keys=True)
        print(f'{a.target}: {len(rec["units"])} relinked modules measured ({len(rec["switches"])} switches'
              + (f'; the build adds {", ".join(rec["added"]) or "none"}, leaves out {", ".join(rec["dropped"]) or "none"}' if 'added' in rec else '')
              + f') -> {os.path.relpath(RELINKED, ROOT)}')
        return
    if a.relinked_check:
        est_mod = estimator()
        est = est_mod.relinked_estimate(selection(a), data, target=a.target)
        man = {m['module']: m for m in json.load(open(os.path.join(a.relinked_check, 'manifest.json'), encoding='utf-8'))}
        lay = est_mod.relinked_layout(est_mod.relinked_data(), a.target)
        worst = 0
        for u, e in sorted(est.items()):
            if e.get('layout') != 'relinked' or u not in man: continue
            rr = lay['units'][u]
            real = real_free(man[u], rr)
            worst = max(worst, abs((e['free'] - e['need']) - real))
            print(f'{u:5} estimate free {e["free"] - e["need"]:6d}   real {real:6d}   ({(e["free"] - e["need"]) - real:+d})'
                  + ('' if e['fits'] else f'   estimate: can\'t judge (no sizes for {e.get("unknown")})' if e['fits'] is None
                     else '   estimate: NO ROOM' + (f' ({e["placed"][:100]})' if e.get('placed') else '')))
        print(f'largest difference {worst} bytes')
        return
    if a.check:
        bad = out_of_date(data, idx)
        for u, why in bad: print(f'{u}: {why}')
        print(f'{len(bad)} units out of date' + (' (python -I tools/decomp/codespace.py measures them)' if bad else ''))
        sys.exit(1 if bad else 0)
    if a.estimate or a.verify:
        est_mod = estimator()
        sw = selection(a)
        est = est_mod.estimate(sw, data)
        show(est)
        if not a.verify: return
        print('-- the real builds:')
        bad = 0
        touched = [u for u, r in est.items() if r['touched']]
        us = units(idx)

        def real(u):
            rel = [k for k in sw if k in est[u]['switches']]
            return u, build(u, us[u], rel, os.path.join(SCRATCH, 'verify', u))
        with ThreadPoolExecutor(max_workers=a.jobs) as ex:
            for u, r in ex.map(real, touched):
                e = est[u]
                same = r['ok'] == e['fits']
                bad += not same
                print(f'{u:5} real: ' + (f'builds, free {r["free"]} (largest {r["largest"]}); estimate free {e["free"]} ({e["free"] - r["free"]:+d})'
                                         if r['ok'] else f'refused ({r["error"][:160]})') + ('' if same else '  <-- THE VERDICT DIFFERS'))
        sys.exit(1 if bad else 0)
    us = units(idx)
    want = [u.upper() for u in a.switches] or list(us)
    want = [{k.upper(): k for k in us}.get(u, u) for u in want]
    stale = dict(out_of_date(data, idx))
    vals = valued()
    groups = requires_groups(tests(idx, us, vals))       # (cs10) the requires groups each unit is built with
    todo = [u for u in want if u in us and (a.all or a.switches or u in stale)]
    # (cs10) a unit whose record is current but for its requires groups: only those are built (its base build and its
    # switches' builds would give the same sizes: the same inputs)
    only_groups = [u for u in todo if not (a.all or a.switches) and stale.get(u) == REQUIRES_WHY]
    todo = [u for u in todo if u not in only_groups]
    for u in [u for u in data['units'] if u not in us]: del data['units'][u]
    jobs = [(u, us[u], [k for o in unit_switches(idx, u, us[u]) for k in keys_of(o, vals)]) for u in todo]
    print(f'{len(todo)} of {len(us)} units to measure ({sum(len(k) + 1 for _, _, k in jobs)} builds, then the pairs)'
          + (f': {" ".join(todo)}' if todo else '')
          + (f'; {len(only_groups)} only for their requires groups: {" ".join(only_groups)}' if only_groups else ''), flush=True)
    # (xsfit2, 18 Dec 2026) the SCENARIO_BANKS builds include banks_map.h from WORK\banks\layer (LAYER, on CPATH). The remeasures
    # of 17 and 18 Dec ran with SF3_WORK a copy of the fit seed, which has no banks folder: every module's SCENARIO_BANKS build
    # failed ("compilation terminated."), was recorded as a switch that fails alone, and the builder's relinked estimate
    # counted that code as gone (X003 196 bytes, X002 416)
    if any('SCENARIO_BANKS' in keys for _, _, keys in jobs) and not os.path.isfile(os.path.join(LAYER, 'banks_map.h')):
        sys.exit(f'{os.path.join(LAYER, "banks_map.h")} is missing: every SCENARIO_BANKS build would fail. Measure with a work '
                 f'folder (SF3_WORK) that has banks\\layer (copy it from the project\'s Work folder)')
    runs = run_builds([(u, kind, k) for u, kind, keys in jobs for k in [''] + keys], a.jobs)
    for u, kind, keys in jobs:
        data['units'][u] = record(u, kind, keys, runs[u])
    est = estimator()
    pair_tasks = [(u, kind, p) for u, kind, _ in jobs if 'error' not in data['units'][u] for p in pairs_to_build(data['units'][u])]
    group_tasks = []
    for u in [u for u, _, _ in jobs] + only_groups:
        rec = data['units'][u]
        if 'error' in rec: continue
        have = set(pairs_to_build(rec))
        group_tasks += [(u, us[u], g) for g in sorted(set(groups.get(u, ())) | set(rec.get('nest_groups') or ())) if g not in have]
    print(f'{len(pair_tasks)} pair builds, {len(group_tasks)} requires group builds', flush=True)
    pruns = run_builds(pair_tasks + group_tasks, a.jobs)
    for u, kind, keys in jobs:
        rec = data['units'][u]
        if 'error' in rec: print(f'{u}: the base build fails: {rec["error"]}', flush=True); continue
        pp = set(pairs_to_build(rec))
        rec['pairs'] = {p: pair_record(rec, p, r, est) for p, r in sorted((pruns.get(u) or {}).items()) if p in pp}
        add_groups(rec, groups.get(u, ()), pruns.get(u) or {}, est)
        fails = [k for k, v in rec['switches'].items() if not v['ok']]
        print(f'{u}: room {rec["room"]}, free {rec["free"]}, {len(keys)} switch builds, {len(rec["pairs"])} pairs, '
              f'{len(rec.get("requires") or ())} requires groups' + (f'; alone these fail: {", ".join(fails)}' if fails else ''), flush=True)
    for u in only_groups:
        rec = data['units'][u]
        pp = set(pairs_to_build(rec))
        rec['pairs'] = {p: v for p, v in (rec.get('pairs') or {}).items() if p in pp}      # (the same-function pairs stay)
        add_groups(rec, groups.get(u, ()), pruns.get(u) or {}, est)
        bad = [g for g in rec.get('requires') or () if not ((rec.get('groups') or {}).get(g) or rec['pairs'].get(g) or {}).get('ok')]
        print(f'{u}: {len(rec.get("requires") or ())} requires groups ({len(rec.get("groups") or ())} of three or more switches)'
              + (f'; these fail built together: {", ".join(bad)}' if bad else ''), flush=True)
    save(data, idx)
    print(f'-> {os.path.relpath(DATA, ROOT)}')


if __name__ == '__main__':
    main()
