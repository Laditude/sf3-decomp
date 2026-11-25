"""Scene function tests and lockstep with a result cache: a file is tested again only when something its test depends
on changed (its hybrid and overflow, its generated C, the original, the disc's states, the image, the test tools,
the arguments); the others report their last result. Each new result is compared with the file's previous one, so a
run says at once what changed (5 Nov 2026: a disc's full lockstep takes hours; after a merge batch only a few files
change).

    python -I emu/verify_cache.py test|lockstep [--disc D] [FILE...] [--jobs N] [--full] [-- TOOL ARGUMENTS]

test       emu/scene_test.py, e.g. `test -- --own -- --quick --steps 500000` (after the first -- as scene_test takes
           them, its own -- and funcdiff's arguments included)
lockstep   emu/scene_lockstep.py, e.g. `lockstep -- --freeze-rng`; with `-- --impact` a file tested again plays only
           the states its change can affect (scene_lockstep.py --impact); a reused state's "(reused)" is left out
           when logs are compared
--full     test every file again (refreshes the cache; before a disc's commit, so the cache never stands alone)
Per file: 'cached' (inputs as at its last test), 'same' (tested again: the same log), 'CHANGED' (old and new result
lines; both logs kept), 'new' (no earlier result). Cache: <build>/verify_cache/<kind>.json, logs in
<build>/verify_cache/<kind>/<FILE>.txt (<FILE>.prev.txt the one before a change).
The key leaves out what the tests never read; a test tool changed without being in TOOLS would leave stale results:
add it there. Since 8 Nov 2026 it is narrower, so that a run after a small change tests only what it touches: a tool
counts by its code (code_sha(): comments and docstrings left out), and a file by its own states (file_states(): its
scene rows', or the host's its tests borrow; before, any state added to a disc tested every file of it again). The
captures scene_test --captures replays are not in it (as before: the capture folders are too big to look over).
Exit status 1 only when a result got worse (worse()) or a lockstep state drifted (DRIFT); a result changed for the
better, or a log changed with the same result line, reports CHANGED and exits 0 (before, any change exited 1, so a
job's "failed" said nothing).
"""
import os, re, sys, ast, json, glob, time, hashlib, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
from paths import WORK
import scene_states, x5lib

_emu = lambda *fs: [os.path.join(HERE, f + '.py') for f in fs]
TOOLS = {                                            # what each kind's results depend on (a change elsewhere keeps them)
    'test': _emu('funcdiff', 'scene_test', 'scene_states', 'beetle', 'harness', 'paths')
            + [os.path.join(ROOT, 'tools', 'sh2emu.py'), os.path.join(ROOT, 'tools', 'sh2', 'disasm.py')],
    'lockstep': _emu('lockstep', 'scene_lockstep', 'scene_states', 'npc_visit', 'libretro_host', 'sf3trace',
                     'state_patch', 'funcdiff', 'paths') + [os.path.join(ROOT, 'tools', 'sh2', 'disasm.py')]}
CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'
CORES = {'test': CORE, 'lockstep': 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_poke_libretro.dll'}   # 9 Nov 2026
SCRIPT = {'test': 'scene_test.py', 'lockstep': 'scene_lockstep.py'}
LOGDIR = {'test': 'test', 'lockstep': 'lockstep'}


def _head():
    """the commit of the tools that made a result (a stamp only: the key above decides what is tested again)"""
    try:
        r = subprocess.run(['git', '-C', ROOT, 'rev-parse', '--short=8', 'HEAD'], capture_output=True, text=True, timeout=30)
        return r.stdout.strip() if r.returncode == 0 else '?'
    except (OSError, subprocess.SubprocessError):
        return '?'


def scene_states_fast_py():
    """the interpreter scene_test runs funcdiff under (paths.FAST_PY): part of the test key"""
    import paths
    return paths.FAST_PY


def sha(p):
    if not p or not os.path.exists(p): return '-'
    h = hashlib.sha1()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()


def src_facts(text):
    """what the function tests read from a generated scene source (9 Nov 2026), so that the key holds only that: the
    function starts funcdiff --c takes (ORIG and ENTRY anywhere in the text, MIDDLE lines), each ORIG's declaration up
    to its body or ';' (funcdiff's void and parameter count), and for each ORIG line the file its #line names
    (scene_test's own functions and library copies), with the line for a lib_scn file (copy_owners). What compiles
    differently shows in the hybrid's own hash; the rest of the text (comments, macros, other blocks' line numbers)
    used to retest every file of every disc when a library file changed. FN(0xADDR) reads as 0xADDR (sf3.h)."""
    t = re.sub(r'\bFN\((0x[0-9A-Fa-f]{8})\)', r'\1', text)
    out = sorted(set(re.findall(r'(?:ORIG|ENTRY)\((0x[0-9A-Fa-f]+)\)', t)))
    out += ['MIDDLE ' + x for x in re.findall(r'^\s*MIDDLE\((0x[0-9A-Fa-f]+)\)', t, re.M)]
    # a function's own test options (scene_test.directives(); 11 Nov 2026: a directive added to C whose code didn't
    # change kept the file's cached result)
    out += ['funcdiff ' + x for x in re.findall(r'/\*\s*funcdiff:\s*(.*?)\s*\*/', t)]
    out += [m.group(0) for m in re.finditer(r'ORIG\((0x[0-9A-Fa-f]+)\)[^{;]*', t)]
    path, line = '', 0
    for ln in t.splitlines():
        m = re.match(r'#line (\d+) "(.*)"', ln)
        if m: path, line = os.path.basename(m.group(2)).lower(), int(m.group(1)) - 1; continue
        line += 1
        m = re.match(r'ORIG\((0x[0-9A-Fa-f]+)\)', ln)
        if m: out.append(f'{m.group(1)} {path}' + (f':{line}' if path.startswith('lib_scn') else ''))
    return out


def src_sha(p):
    """the hash of src_facts() of a generated scene source (the test key's part for it)"""
    if not p or not os.path.exists(p): return '-'
    return hashlib.sha1('\n'.join(src_facts(open(p, encoding='utf-8').read())).encode('utf-8')).hexdigest()


def stamp(p):
    """size and modification time: for the big files (states, image tracks, the core)"""
    try:
        s = os.stat(p); return f'{os.path.basename(p)}:{s.st_size}:{int(s.st_mtime)}'
    except OSError: return f'{os.path.basename(p)}:-'


def code_sha(p):
    """a Python tool's hash by its code: the syntax tree without docstrings (comments aren't in it), so that a note
    written into a tool keeps the results; another file, or one that doesn't parse, by its bytes"""
    if not p.endswith('.py'): return sha(p)
    try: tree = ast.parse(open(p, encoding='utf-8').read())
    except (OSError, SyntaxError, ValueError): return sha(p)
    for node in ast.walk(tree):
        body = getattr(node, 'body', None)
        if (isinstance(node, (ast.Module, ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)) and body
                and isinstance(body[0], ast.Expr) and isinstance(body[0].value, ast.Constant)
                and isinstance(body[0].value.value, str)):
            node.body = body[1:] or [ast.Pass()]
    return hashlib.sha1(ast.dump(tree).encode()).hexdigest()


def state_rows(disc):
    """{row: file} of the disc's scene rows (as scene_test.py and scene_lockstep.py take them)"""
    import scene_test
    return scene_test.set_disc(disc) if disc != 'S3' else scene_states.scene_files()


def file_states(f, rows, names, disc):
    """the names of the states (in the disc's state folder, NAMES) a file's tests can read: every state of its scene
    rows (sc<N>_..., any kind), and of the rows hosting it where its own have none (scene_test.py's HOSTS on S3,
    host_of() on a ported disc). More than either test reads (which states and which kind is theirs to choose), so a
    state the test does read never goes unnoticed."""
    import scene_test
    ns = {k for k, x in rows.items() if x == f}
    if disc == 'S3':
        if not ns: ns = {scene_test.HOSTS['battle' if f.startswith('X1BTL') else 'field']}
    else:
        ns |= {h for h in (scene_test.host_of(f, rows, k) for k in ('end', 'load')) if h is not None}
    pat = re.compile(r'sc(\d+)(?:_\w+?)?_\w+\.state')
    out = []
    for n in names:
        m = pat.fullmatch(n)
        if m and int(m.group(1)) in ns: out.append(n)
    return sorted(out)


COUNT = re.compile(r'(\d+) (?:states|functions?), (\d+) (?:with|differ)')


def worse(old, new):
    """a result line NEW worse than OLD: failing where it didn't, or more functions or states with differences"""
    if old is None: return not (COUNT.match(new) and COUNT.match(new).group(2) == '0') and not new.startswith('no ')
    if new.startswith('FAILED'): return not old.startswith('FAILED')
    mo, mn = COUNT.match(old), COUNT.match(new)
    if not mn: return not new.startswith('no ') and bool(mo)
    if not mo: return False
    return int(mn.group(2)) > int(mo.group(2))


def image_files(cue):
    d = os.path.dirname(cue)
    tracks = re.findall(r'FILE\s+"([^"]+)"', open(cue, encoding='utf-8', errors='replace').read()) if os.path.exists(cue) else []
    return [cue] + [os.path.join(d, t) for t in tracks]


def setup(disc):
    if disc == 'S3':
        build = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes')
        return dict(build=build, originals=os.path.join(WORK, 'S3', 'scenes'), states=os.path.join(WORK, 'runs', 'scenes'),
                    cue=x5lib.cue(x5lib.TEST_DISC))
    s = scene_states.disc_setup(disc)
    return dict(build=s['build'], originals=s['originals'], states=s['states'], cue=s['cue'])


def norm(t):
    """a log as compared and kept: trailing blanks and scene_lockstep --impact's "(reused)" marks left out"""
    return '\n'.join(re.sub(r'  \(reused\)$', '', l.rstrip()) for l in (t or '').strip().splitlines())


EQUAL = re.compile(r'^(\S+\.state): .*?equal on (\d+)/(\d+) frames', re.M)


def drift(prev, log):
    """the states a lockstep log went from nearly identical (99% of frames equal) to far apart (under 90%) since its
    last result, reported, not counted (6 Nov 2026: a planted left-out flag_set and a wait one frame short took
    X1BTL304's sc7_s0203 from 2,997 to about 1,300 of 3,000 and passed as speed; a merge took X1BTL313's
    sc16_complete from 2,998 to 1,617): 'STATE: equal frames A -> B of N'"""
    old = {m.group(1): (int(m.group(2)), int(m.group(3))) for m in EQUAL.finditer(prev or '')}
    out = []
    for m in EQUAL.finditer(log or ''):
        st, n, tot = m.group(1), int(m.group(2)), int(m.group(3))
        if st in old and old[st][1] == tot and old[st][0] >= 0.99 * tot and n < 0.9 * tot:
            out.append(f'{st}: equal frames {old[st][0]} -> {n} of {tot} (was nearly identical)')
    return out


def main():
    argv = sys.argv[1:]
    tool = argv[argv.index('--') + 1:] if '--' in argv else []
    argv = argv[:argv.index('--')] if '--' in argv else argv
    ap = argparse.ArgumentParser()
    ap.add_argument('kind', choices=sorted(SCRIPT))
    ap.add_argument('files', nargs='*')
    ap.add_argument('--disc', default=os.environ.get('SCENES_DISC') or 'S3')
    ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--full', action='store_true')
    ap.add_argument('--packed-only', action='store_true',
                    help='lockstep: only the files whose image copy is the packed build (no relinked build whose '
                         'pre-load test passed: tools/decomp/decomp_image.relink_passed)')
    a = ap.parse_args(argv)
    disc = a.disc.upper()
    s = setup(disc)
    build = s['build']
    files = [f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files] or sorted(
        f[:-2].upper() + '.BIN' for f in os.listdir(os.path.join(build, 'src')) if f.endswith('.c'))
    if a.packed_only:
        # 9 Nov 2026: a file that goes into images relinked (its pre-load test passed) needs no packed lockstep, which
        # only guards the packed build it doesn't ship; their cached results stay as they are
        sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
        import decomp_image
        decomp_image.set_disc(disc)
        rel = [f for f in files if decomp_image.relink_passed(f)]
        files = [f for f in files if f not in rel]
        print(f'{len(rel)} files ship relinked (pre-load passed): not run; {len(files)} to run', flush=True)
    common = hashlib.sha1('\n'.join(
        [a.kind, disc, ' '.join(tool)] + [code_sha(p) for p in TOOLS[a.kind]] + [stamp(CORES[a.kind])]
        + ([os.path.basename(os.path.dirname(scene_states_fast_py()))] if a.kind == 'test' else [])
        + [stamp(p) for p in image_files(s['cue'])]).encode()).hexdigest()
    rows = state_rows(disc)
    names = sorted(os.path.basename(p) for p in glob.glob(os.path.join(s['states'], '*.state')))

    def key(f):
        parts = [common, sha(os.path.join(build, f)), sha(os.path.join(build, f + '.ovl')),
                 sha(os.path.join(s['originals'], f))]
        parts += [stamp(os.path.join(s['states'], n)) for n in file_states(f, rows, names, disc)]
        if a.kind == 'test': parts.append(src_sha(os.path.join(build, 'src', f[:-4] + '.c')))
        return hashlib.sha1('\n'.join(parts).encode()).hexdigest()

    visit = a.kind == 'lockstep' and '--visit' in tool  # scene_lockstep --visit logs to lockstep_visit/: a cache
    # of its own, so the two kinds don't undo each other's; likewise --counter-rng (lockstep_counter/) and --spread
    # (23 Nov 2026: <logs>_spread/, scene_lockstep.log_dir)
    counter = a.kind == 'lockstep' and '--counter-rng' in tool and not visit
    spread = a.kind == 'lockstep' and '--spread' in tool
    suffix = ('_visit' if visit else '_counter' if counter else '') + ('_spread' if spread else '')
    tag = a.kind + suffix
    logdir = LOGDIR[a.kind] + suffix
    cdir = os.path.join(build, 'verify_cache', tag)
    os.makedirs(cdir, exist_ok=True)
    cpath = os.path.join(build, 'verify_cache', tag + '.json')
    cache = json.load(open(cpath)) if os.path.exists(cpath) else {}
    keys = {f: key(f) for f in files}
    todo = [f for f in files if a.full or cache.get(f, {}).get('key') != keys[f]]
    # the biggest files first (9 Nov 2026): the workers take the files in this order, so a big one left for last
    # ran alone while the job's other slots idled (S3's test round: 159 files in 30 minutes, one more for 30).
    # Size: the functions or states the file's last result counted, plus its real calls; a file never tested first.
    def size(f):
        line = cache.get(f, {}).get('line', '')
        n = [int(x) for x in re.findall(r'(\d+) (?:functions?|states)', line)]
        return sum(n) if n else 10 ** 6
    todo.sort(key=lambda f: -size(f))
    print(f'{disc} {a.kind}: {len(files)} files, {len(files) - len(todo)} cached, {len(todo)} to test', flush=True)
    lines = {}
    if todo:
        cmd = [sys.executable, '-I', os.path.join(HERE, SCRIPT[a.kind]), *todo, '--jobs', str(a.jobs)]
        if disc != 'S3': cmd += ['--disc', disc]
        if a.kind == 'test' and '--' in tool:            # scene_test: its options, then -- and funcdiff's
            i = tool.index('--'); cmd = cmd[:3 + len(todo)] + tool[:i] + cmd[3 + len(todo):] + tool[i:]
        else: cmd += tool
        p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        for ln in p.stdout:
            m = re.match(r'(X1\S+\.BIN)\s+(.*)$', ln.rstrip())
            if m and m.group(1) in keys: lines[m.group(1)] = m.group(2)
            elif ln.strip() and not re.match(r'\d+ files, ', ln): print('  ' + ln.rstrip(), flush=True)
        p.wait()
    bad = changed = worse_n = 0
    for f in files:
        old = cache.get(f)
        if f not in todo:
            res, tag = old['line'], 'cached'
        elif f not in lines:
            res, tag = 'FAILED: no result line', 'CHANGED'
        else:
            res = lines[f]
            log = norm(open(os.path.join(build, logdir, f + '.txt'), encoding='utf-8', errors='replace').read()
                       if os.path.exists(os.path.join(build, logdir, f + '.txt')) else '')
            lp = os.path.join(cdir, f + '.txt')
            prev = norm(open(lp, encoding='utf-8').read()) if old and os.path.exists(lp) else None
            if prev is None: tag = 'new'
            elif prev == log and old['line'] == res: tag = 'same'
            else:
                tag = 'CHANGED'
                os.replace(lp, os.path.join(cdir, f + '.prev.txt'))
            open(lp, 'w', encoding='utf-8', newline='\n').write(log + '\n')
            cache[f] = dict(key=keys[f], line=res, commit=_head(), made=time.strftime('%Y-%m-%d %H:%M'))   # (the stamp: what tested it)
        ok = bool(re.match(r'\d+ (states|functions?), 0 (with|differ)', res)) or res.startswith('no ')
        bad += not ok
        changed += tag == 'CHANGED'
        if tag in ('CHANGED', 'new') and worse(old['line'] if old else None, res): worse_n += 1; tag = 'WORSE'
        if tag != 'cached' or not ok:
            print(f'{f:14s} {tag:8s} {res}' + (f'\n{"":24s}was: {old["line"]}' if tag in ('CHANGED', 'WORSE') and old else ''))
        if tag in ('CHANGED', 'WORSE') and a.kind == 'lockstep':
            for note in drift(open(os.path.join(cdir, f + '.prev.txt'), encoding='utf-8').read()
                              if os.path.exists(os.path.join(cdir, f + '.prev.txt')) else '', log):
                print(f'{"":24s}DRIFT {note}'); worse_n += 1
    json.dump(cache, open(cpath, 'w'), indent=0, sort_keys=True)
    print(f'{len(files)} files: {len(todo)} tested, {changed} changed from their last result ({worse_n} worse); '
          f'{bad} with differences or failures (cached ones included)')
    sys.exit(1 if worse_n else 0)


if __name__ == '__main__':
    main()
