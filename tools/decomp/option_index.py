"""Which C tests which build switch (13 Nov 2026; docs/BUILDER_CAPABILITIES.md section 1).

    python -I tools/decomp/option_index.py [SWITCH ...]     the listing (all switches, or those named)
    python -I tools/decomp/option_index.py --json           the index as JSON

Scans decomp/**/*.c for OPT_<NAME> (as a whole word; the headers' own uses, like OPT_SCENARIO_BANKS in banks.h, are not
counted: they are the layer's). index() gives {NAME: {'modules': [X013, ...], 'scenes': {'S1': [X1BTL114, ...], ...},
'libs': [file, ...], 'effects': [E23, ...], 'other': [file, ...]}}:
  modules  the engine modules decomp/s3/x<nn>.c, 1st.c (build_modules.py's names)
  scenes   per disc (S3: decomp/s3/scenes, S1/S2/PD: decomp/<d>/scenes) the scene files x1*.c (name as the .BIN, no ext)
  libs     the scene libraries' files (lib*.c): their C is in many scene files, so a build can't rebuild "just those"
  effects  the EFFECT.BIN blocks decomp/s3/effect/e<nn>.c (tools/decomp/effects.py builds them with HYBRID_EXTRA_CFLAGS)
  other    any other .c (banks.c ...)
options.h's own definitions are not uses. The scan is cached by the files' hashes (CACHE, a json file; the builder
passes one under its work folder).
"""
import os, re, sys, json, hashlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
DECOMP = os.path.join(ROOT, 'decomp')
DISCS = ('S3', 'S1', 'S2', 'PD')
OPT_RE = re.compile(r'(?<![A-Za-z0-9_])OPT_([A-Z0-9_]+)(?![A-Za-z0-9_])')


def _kind(rel):
    """(kind, disc, name) of a .c file by its path under decomp/ (forward slashes)"""
    p = rel.split('/')
    f = p[-1]
    if len(p) == 2 and p[0] == 's3' and re.fullmatch(r'(x\d+|1st)\.c', f):
        return 'module', None, f[:-2].upper()
    g = len(p) == 2 and p[0] == 's3' and re.fullmatch(r'(x\d+)_p\d+\.c|(1st)_\w+\.c|(x\d+)_lib\.c', f)
    if g:                                    # a part file the module's C includes (x039_p2.c, 1st_cd.c): the module's
        return 'module', None, (g.group(1) or g.group(2) or g.group(3)).upper()
    if len(p) == 3 and p[0] == 's3' and p[1] == 'effect' and re.fullmatch(r'e\d+\.c', f):
        return 'effect', None, f[:-2].upper()
    if len(p) == 3 and p[1] == 'scenes' and p[0].upper() in DISCS:
        if re.fullmatch(r'x1\w*\.c', f) and not f.startswith('lib'):
            return 'scene', p[0].upper(), f[:-2].upper()
        return 'lib', p[0].upper(), f
    return 'other', None, rel


def _files(root=DECOMP):
    for d, dirs, files in os.walk(root):
        dirs[:] = [x for x in dirs if x != '__pycache__']
        for f in sorted(files):
            if f.endswith('.c'):
                yield os.path.join(d, f), os.path.relpath(os.path.join(d, f), root).replace(os.sep, '/')


def file_hash(path):
    return hashlib.sha1(open(path, 'rb').read()).hexdigest()


def index(cache=None, root=DECOMP):
    """the index (see the module doc); CACHE: path of a json file keeping each file's hash and the switches it tests"""
    old = {}
    if cache and os.path.isfile(cache):
        try: old = json.load(open(cache, encoding='utf-8'))
        except (OSError, ValueError): old = {}
    new, out = {}, {}
    for path, rel in _files(root):
        h = file_hash(path)
        e = old.get(rel)
        if e and e.get('sha1') == h: opts = e['options']
        else: opts = sorted(set(OPT_RE.findall(open(path, encoding='utf-8', errors='replace').read())))
        new[rel] = {'sha1': h, 'options': opts}
        kind, disc, name = _kind(rel)
        for o in opts:
            r = out.setdefault(o, {'modules': [], 'scenes': {}, 'libs': [], 'effects': [], 'other': []})
            if kind == 'module': r['modules'].append(name)
            elif kind == 'scene': r['scenes'].setdefault(disc, []).append(name)
            elif kind == 'effect': r['effects'].append(name)
            elif kind == 'lib': r['libs'].append(f'{disc}/{name}')
            else: r['other'].append(name)
    if cache and new != old:
        os.makedirs(os.path.dirname(os.path.abspath(cache)), exist_ok=True)
        json.dump(new, open(cache, 'w', encoding='utf-8', newline='\n'), indent=0, sort_keys=True)
    return {k: out[k] for k in sorted(out)}


def tested(idx, name):
    """True when some C tests the switch NAME"""
    r = idx.get(name)
    return bool(r and (r['modules'] or r['scenes'] or r['libs'] or r['effects'] or r['other']))


def scene_hash(disc, name, root=DECOMP):
    """sha1 of a scene file's C (name as in the index)"""
    return file_hash(os.path.join(root, disc.lower(), 'scenes', name.lower() + '.c'))


def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    idx = index()
    if '--json' in sys.argv:
        print(json.dumps(idx, indent=1)); return
    for o, r in idx.items():
        if a and o not in a: continue
        print(f'OPT_{o}')
        if r['modules']: print('  modules: ' + ' '.join(r['modules']))
        for d in DISCS:
            if r['scenes'].get(d): print(f'  scenes {d}: ' + ' '.join(r['scenes'][d]))
        if r['libs']: print('  scene libraries: ' + ' '.join(r['libs']))
        if r['effects']: print('  effect blocks: ' + ' '.join(r['effects']))
        if r['other']: print('  other C: ' + ' '.join(r['other']))
    if a:
        for o in a:
            if o not in idx: print(f'OPT_{o}: no C tests it')


if __name__ == '__main__':
    main()
