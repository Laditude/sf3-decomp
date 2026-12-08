"""Which C tests which build switch (13 Nov 2026; docs/BUILDER_CAPABILITIES.md section 1).

    python -I tools/decomp/option_index.py [SWITCH ...]     the listing (all switches, or those named)
    python -I tools/decomp/option_index.py --json           the index as JSON

Scans decomp/**/*.c (comments stripped) for OPT_<NAME> (as a whole word) and for uses of header macros that depend on a switch (below).
index() gives {NAME: {'modules': [X013, ...], 'scenes': {'S1': [X1BTL114, ...], ...},
'libs': [file, ...], 'effects': [E23, ...], 'other': [file, ...]}}:
  modules  the engine modules decomp/s3/x<nn>.c, 1st.c (build_modules.py's names)
  scenes   per disc (S3: decomp/s3/scenes, S1/S2/PD: decomp/<d>/scenes) the scene files x1*.c (name as the .BIN, no ext)
  libs     the scene libraries' files (lib*.c): their C is in many scene files, so a build can't rebuild "just those"
  effects  the EFFECT.BIN blocks decomp/s3/effect/e<nn>.c (tools/decomp/effects.py builds them with HYBRID_EXTRA_CFLAGS)
  other    any other .c (banks.c ...)
options.h's own definitions are not uses. A switch tested only inside a header's macros or inline functions (OPT_WIDE_MONSTER_IDS
in registry_monsters.h: MON_ID, MON_SET_ID, MON_NAME_MSG ...) counts for every .c that uses one of those names: header_names()
maps each name a header defines to the switches its #if/#elif conditions and its text depend on (and, through the names its text
uses, the switches of those); a use of such a name in a .c counts as a use of the switch. (LAYER names switches to leave out; none now:
banks.h counts, so SCENARIO_BANKS lists the modules and scene files that use its macros.) The scan is cached by
the files' hashes and the headers' signature (CACHE, a json file; the builder passes one under its work folder).
"""
import os, re, sys, json, hashlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
DECOMP = os.path.join(ROOT, 'decomp')
DISCS = ('S3', 'S1', 'S2', 'PD')
OPT_RE = re.compile(r'(?<![A-Za-z0-9_])OPT_([A-Z0-9_]+)(?![A-Za-z0-9_])')
# OPT(NAME) (options.h's run-time-ready spelling, 25 Nov 2026) is the switch OPT_NAME: read as that spelling
OPT_CALL_RE = re.compile(r'(?<![A-Za-z0-9_])OPT\(\s*([A-Z0-9_]+)\s*\)')
ID_RE = re.compile(r'[A-Za-z_][A-Za-z0-9_]*')
COMMENT_RE = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
LAYER = frozenset()                            # switches whose header names are not counted as uses (none)
HEADER_SKIP = ('options.h',)                  # defines the switches, tests none


def _kind(rel):
    """(kind, disc, name) of a .c file by its path under decomp/ (forward slashes)"""
    p = rel.split('/')
    f = p[-1]
    if len(p) == 2 and p[0] == 's3' and re.fullmatch(r'(x\d+|1st)\.c', f):
        return 'module', None, f[:-2].upper()
    g = len(p) == 2 and p[0] == 's3' and re.fullmatch(r'(x\d+)_p\d+\.c|(1st)_\w+\.c|(x\d+)_(?:lib|own)\.c', f)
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


def _logical_lines(text):
    """the header's lines with comments blanked and backslash continuations joined"""
    text = OPT_CALL_RE.sub(r'OPT_\1', COMMENT_RE.sub(' ', text))
    return re.sub(r'\\\n', ' ', text).split('\n')


def _add(deps, uses, name, stack, body):
    d = set(OPT_RE.findall(body))
    for c in stack: d |= c
    d -= LAYER
    deps.setdefault(name, set()).update(d)
    uses.setdefault(name, set()).update(ID_RE.findall(body))


# (23 Nov 2026) an attribute group right after `inline` (`static inline __attribute__((always_inline)) u32 f(...)`,
# save_unified.h) is skipped: it was read as a function named __attribute__, so a switch tested in one such function's
# body reached every C that writes __attribute__ (--pack-keep's option check then failed kept functions everywhere)
# (7 Dec 2026) CART_FN too: a cartridge function's body sits in its own header (cart_map.h; skill_tab.h's skill_tab tests
# SKILL_TREE_ALL_VISIBLE), and cart_code.c names it, so the switch counts for cart_code.c
FUNC_RE = re.compile(r'(?:static\s+)?(?:inline|MON_INL|SPEC_INL|CART_FN)\b(?:\s*__attribute__\s*\(\(.*?\)\))?[^;{(]*?\b(\w+)\s*\(')


def header_names(root=DECOMP):
    """{name: frozenset of switches}: each macro and static inline function a header in decomp/include defines, with the switches
    its definition depends on: those of the #if/#ifdef/#elif lines it sits under, those its own text spells, and (closing over
    the names a definition's text uses) those of the header names it uses. Switches in LAYER are left out."""
    inc = os.path.join(root, 'include')
    deps, uses = {}, {}
    if not os.path.isdir(inc): return deps
    for f in sorted(os.listdir(inc)):
        if not f.endswith('.h') or f in HEADER_SKIP: continue
        lines = _logical_lines(open(os.path.join(inc, f), encoding='utf-8', errors='replace').read())
        stack, i = [], 0
        while i < len(lines):
            ln = lines[i].strip()
            i += 1
            if ln.startswith('#'):
                d = re.match(r'#\s*(\w+)\s*(.*)', ln)
                if not d: continue
                k, rest = d.group(1), d.group(2)
                if k in ('if', 'ifdef', 'ifndef'): stack.append(set() if k == 'ifndef' else set(OPT_RE.findall(rest)))
                elif k == 'elif':
                    if stack: stack[-1] |= set(OPT_RE.findall(rest))
                elif k == 'endif':
                    if stack: stack.pop()
                elif k == 'define':
                    m = re.match(r'(\w+)', rest)
                    if m and not m.group(1).startswith('OPT_'): _add(deps, uses, m.group(1), stack, rest[m.end():])
                continue
            m = FUNC_RE.match(ln)
            if m:                                           # a static inline function: its text to the closing brace
                body, depth, started = ln, ln.count('{') - ln.count('}'), '{' in ln
                while (not started or depth > 0) and i < len(lines):
                    nxt = lines[i]
                    body += ' ' + nxt
                    depth += nxt.count('{') - nxt.count('}')
                    started = started or '{' in nxt
                    i += 1
                    if not started and ';' in nxt: break    # a prototype
                _add(deps, uses, m.group(1), stack, body)
    again = True
    while again:                                            # closure over the names a definition's text uses
        again = False
        for n, us in uses.items():
            for u in us:
                if u != n and u in deps and not deps[u] <= deps[n]:
                    deps[n] |= deps[u]; again = True
    return {n: frozenset(d) for n, d in deps.items() if d}


def file_options(text, names):
    """the switches a .c's text tests: OPT_<X> (or OPT(X)) spelt in it, and the switches of the header names it uses"""
    text = OPT_CALL_RE.sub(r'OPT_\1', COMMENT_RE.sub(' ', text))
    out = set(OPT_RE.findall(text))
    for t in set(ID_RE.findall(text)):
        d = names.get(t)
        if d: out |= d
    return sorted(out)


def file_hash(path):
    return hashlib.sha1(open(path, 'rb').read()).hexdigest()


def index(cache=None, root=DECOMP):
    """the index (see the module doc); CACHE: path of a json file keeping each file's hash and the switches it tests"""
    old = {}
    if cache and os.path.isfile(cache):
        try: old = json.load(open(cache, encoding='utf-8'))
        except (OSError, ValueError): old = {}
    new, out = {}, {}
    names = header_names(root)
    # the reading's rules count too (26 Nov 2026: OPT(NAME) read; an entry kept under the older rules is read again)
    sig = hashlib.sha1((json.dumps({n: sorted(d) for n, d in names.items()}, sort_keys=True) + ' rules 3').encode()).hexdigest()
    for path, rel in _files(root):
        h = file_hash(path)
        e = old.get(rel)
        if e and e.get('sha1') == h and e.get('hdr') == sig: opts = e['options']
        else: opts = file_options(open(path, encoding='utf-8', errors='replace').read(), names)
        new[rel] = {'sha1': h, 'hdr': sig, 'options': opts}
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


LIB_RE = re.compile(r'^LIB\(\s*(\w+)\s*,\s*(0x[0-9A-Fa-f]+)\s*\)\s*(.*)$')


def lib_funcs(root=DECOMP, names=None):
    """(8 Dec 2026, xs6c) the library functions that test a switch: {switch: {disc: [function name, ...]}}. A LIB block of a scene
    library (decomp/<d>/scenes/lib*.c; a block runs to the next line that is "}") is linked into every scene file that carries a
    copy of it, so a switch tested inside one changes those files although none of their own C names it (index() lists only
    the library file). `scenes.py where NAME` says which files carry a block (fitcheck.scene_files asks). The name is the
    function's own, as scenes.py's Library reads it (the word before the first parenthesis of the signature, attributes skipped)."""
    names = header_names(root) if names is None else names
    out = {}
    for path, rel in _files(root):
        kind, disc, fn = _kind(rel)
        if kind != 'lib': continue
        lines = open(path, encoding='utf-8', errors='replace').read().split('\n')
        i = 0
        while i < len(lines):
            m = LIB_RE.match(lines[i])
            if not m:
                i += 1; continue
            j = i
            while j < len(lines) and lines[j].rstrip() != '}': j += 1
            sig = re.sub(r'__attribute__\s*\(\(.*?\)\)', ' ', m.group(3) or lines[i + 1])
            nm = re.search(r'(\w+)\s*\(', sig)
            if nm:
                for o in file_options('\n'.join(lines[i:j + 1]), names):
                    out.setdefault(o, {}).setdefault(disc, []).append(nm.group(1))
            i = j + 1
    return out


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
