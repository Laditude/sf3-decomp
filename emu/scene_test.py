"""funcdiff (emu/funcdiff.py) on the scene hybrids tools/decomp/scenes.py built: every function in C, original against
C, in a save state inside that scene (emu/scene_states.py).

    python -I emu/scene_test.py [FILE...] [--disc S1|S2|PD] [--jobs 2] [--state end|load] [--only ADDR,...] [--own]
                                [-- FUNCDIFF OPTIONS]

FILE: X1*.BIN names (default: every file with a built hybrid). The state is Work/runs/scenes/sc<N>_end.state for the
file's first scene row N; the six files no row loads (X1BTL99, X1BTL399, X1FIELD, X1YSKI00, X1ZEEE, X1ZOKU) run in
another scene's state of their kind (funcdiff writes the file at 0x0605E000 first). One log per file in
Work/decomp_build/S3/scenes/test/<FILE>.txt, a summary line per file here; the exit status is 1 if any differ.
--own: only the functions written outside the finished library (the scene's x1<name>.c and lib_scn*.c blocks): a
batch's own tests, without the ~50 library copies a file carries (tested by the library's agents and the full pass).
--disc S1|S2|PD (or SCENES_DISC): that disc's scene files as the unified build ports them (tools/decomp/scenes.py
--disc): originals Work/decomp_build/<D>/originals, hybrids Work/decomp_build/<D>/scenes (or SCENES_OUT), rows from
originals/index.json, states Work/decomp_build/<D>/scenes/states (emu/scene_states.py --disc: the first of the file's
rows that has one; a file none has runs in the first state of another file of its kind, battle or not, marked
"host scN"), logs in the build's test/.
A function's own test options: a comment `/* funcdiff: OPTIONS */` in its body (the first one) runs it with those
funcdiff options as well, in a run of its own (functions with the same options together). For what the grid can't
give it: the real argument count of an engine function it calls (--nargs ADDR=N), the overlay the scene loads
(--load ADDR=WORK/PD/X032.BIN: WORK/ is the Work folder), a valid structure instead of junk pointers (--args,
--set), callees answering as in the game (--stub). Only those options and --stack-fill, --per-frame, --steps,
--nargs-default are taken (5 Nov 2026: the PD fixers proved such functions the same by hand, and the pipeline could
not merge them).
"""
import os, re, sys, shlex, argparse, subprocess, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
from paths import WORK, FAST_PY
import scene_states

BUILD = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes')   # as scenes.py
STATES = os.path.join(WORK, 'runs', 'scenes')
ORIGINALS = os.path.join(WORK, 'S3', 'scenes')
DISC = 'S3'
OWNERS = {}                                         # lib_scn block -> the file that tests it (--own)
OTHER = set()                                       # (FILE, ADDR) of copies scenes.py links left to the tests
HOSTS = {'battle': 10, 'field': 142}            # X1BTL307's and X1AHIRU's rows host the files no row loads


def set_disc(disc):
    """another disc's folders (scene_states.disc_setup); returns its rows"""
    global BUILD, STATES, ORIGINALS, DISC
    s = scene_states.disc_setup(disc)
    BUILD, STATES, ORIGINALS, DISC = s['build'], s['states'], s['originals'], s['disc']
    return s['rows']


def host_of(file, rows, kind):
    """a ported disc: the first row (another file's) of the file's kind that has a state"""
    battle = file.startswith('X1BTL')
    for k in sorted(rows):
        if rows[k].startswith('X1BTL') == battle and os.path.exists(os.path.join(STATES, f'sc{k}_{kind}.state')):
            return k
    return None


def state_of(file, rows, kind='end'):
    if DISC != 'S3':
        ks = sorted(k for k, f in rows.items() if f == file)
        n = next((k for k in ks if os.path.exists(os.path.join(STATES, f'sc{k}_{kind}.state'))), None)
        if n is None: n = host_of(file, rows, kind)
        return os.path.join(STATES, f'sc{n}_{kind}.state')
    n = min((k for k, f in rows.items() if f == file), default=None)
    if n is None:
        n = HOSTS['battle' if file.startswith('X1BTL') else 'field']
    return os.path.join(STATES, f'sc{n}_{kind}.state')


def all_states(file, rows, kind='end'):
    """every state of the file's scene rows: the debug-select one and those with a save applied (story_states.py)"""
    ns = [k for k, f in rows.items() if f == file] or [HOSTS['battle' if file.startswith('X1BTL') else 'field']]
    if DISC != 'S3' and not any(os.path.exists(os.path.join(STATES, f'sc{k}_{kind}.state')) for k in ns):
        ns = [host_of(file, rows, kind)]
    out = []
    for n in sorted(ns):
        out += sorted(os.path.join(STATES, x) for x in os.listdir(STATES)
                      if re.fullmatch(rf'sc{n}(_\w+?)?_{kind}\.state', x))
    return out


DIRECTIVE_OPTS = {'--nargs', '--nargs-default', '--load', '--set', '--args', '--stub', '--stack-fill', '--per-frame',
                  '--steps', '--stub-captured', '--set-captured', '--load-captured'}


def directives(text):
    """{'0xADDR' (as ORIG writes it): [funcdiff options]} from each ORIG function's first /* funcdiff: ... */
    comment; options outside DIRECTIVE_OPTS are refused (ValueError)"""
    out, cur = {}, None
    for ln in text.splitlines():
        m = re.match(r'(?:ORIG|LIB\(\s*\w+\s*,)\s*\(?(0x[0-9A-Fa-f]+)\)', ln.strip())
        if m: cur = m.group(1); continue
        if cur is None: continue
        if ln.rstrip() == '}': cur = None; continue
        m = re.search(r'/\*\s*funcdiff:\s*(.*?)\s*\*/', ln)
        if m and cur not in out:
            args = [x.replace('WORK/', WORK.replace('\\', '/') + '/') for x in shlex.split(m.group(1))]  # split first:
                                                                    # the Work path has spaces (quotes optional)
            for x in args:
                if x.startswith('--') and x.split('=')[0] not in DIRECTIVE_OPTS:
                    raise ValueError(f'{cur}: funcdiff option {x} not allowed in a directive')
            out[cur] = args
    return out


def groups(addrs, text):
    """[(options, [addrs])]: the functions without a directive together first, then each set of options"""
    d = directives(text)
    g = {}
    for x in addrs: g.setdefault(tuple(d.get(x, ())), []).append(x)
    return sorted(g.items(), key=lambda kv: (len(kv[0]) > 0, kv[0]))


def summary(lines):
    """one funcdiff summary line for several runs' last lines"""
    n = dif = apart = 0
    for line in lines:
        m = re.match(r'(\d+) functions?, (\d+) differ(?:, (\d+) apart only at the step limit)?', line)
        if not m: return line
        n += int(m.group(1)); dif += int(m.group(2)); apart += int(m.group(3) or 0)
    return f'{n} functions, {dif} differ' + (f', {apart} apart only at the step limit' if apart else '')


def lib_copies(text):
    """{ORIG address: (lib file, source line)} of the generated source's functions from a batch's lib_scn file: the
    library block each copy was compiled from (#line markers, counted on to the ORIG line)"""
    out, path, line = {}, '', 0
    for ln in text.splitlines():
        m = re.match(r'#line (\d+) "(.*)"', ln)
        if m: path, line = os.path.basename(m.group(2)).lower(), int(m.group(1)) - 1; continue
        line += 1
        m = re.match(r'ORIG\((0x[0-9A-Fa-f]+)\)', ln)
        if m and path.startswith('lib_scn'): out[m.group(1)] = (path, line)
    return out


def copy_owners(files):
    """{(lib file, line): the file whose run tests that library block}: the first file (by name) holding a copy
    (5 Nov 2026: S1's verification tested ~3,500 copies of ~400 blocks, one in 157 files; scenes.py links proves the
    copies the same code, apart from each file's addresses)"""
    owner = {}
    for f in sorted(files):
        p = os.path.join(BUILD, 'src', f[:-4] + '.c')
        if not os.path.exists(p): continue
        for blk in lib_copies(open(p, encoding='utf-8').read()).values():
            owner.setdefault(blk, f)
    return owner


def own_functions(text):
    """ORIG addresses of the generated source whose #line path is a scene's own C or a batch's lib_scn file"""
    out, path = set(), ''
    for ln in text.splitlines():
        m = re.match(r'#line \d+ "(.*)"', ln)
        if m: path = os.path.basename(m.group(1)).lower()
        m = re.match(r'ORIG\((0x[0-9A-Fa-f]+)\)', ln)
        if m and (path.startswith('x1') or path.startswith('lib_scn')): out.add(m.group(1))
    return out


def run(file, rows, a, extra):
    src = os.path.join(BUILD, 'src', file[:-4] + '.c')
    text = open(src, encoding='utf-8').read()
    addrs = sorted(set(re.findall(r'^ORIG\((0x[0-9A-Fa-f]+)\)', text, re.M)))
    if a.own:
        addrs = own_functions(text) | {x for x in re.findall(r'^ORIG\((0x[0-9A-Fa-f]+)\)', text, re.M)
                                       if (file, x[2:].upper()) in OTHER}     # copies links left to the tests
        if OWNERS:                                  # a library block's copy only in its owner's run
            addrs -= {x for x, blk in lib_copies(text).items()
                  if OWNERS.get(blk, file) != file and (file, x[2:].upper()) not in OTHER}
        addrs = sorted(addrs)
    if a.only: addrs = [x for x in addrs if x[2:].upper() in a.only]
    if not addrs: return file, 'no functions', ''
    states = all_states(file, rows, a.state) if a.all_states else [state_of(file, rows, a.state)]
    if not states or not os.path.exists(states[0]): return file, 'FAILED: no state', ''
    n = int(re.match(r'sc(\d+)', os.path.basename(states[0])).group(1))
    host = '' if DISC == 'S3' or rows.get(n) == file else f' (host sc{n}, {rows.get(n)})'
    outs, worst = [], None
    try:
        parts = groups(addrs, text)
    except ValueError as e:
        return file, f'FAILED: {e}', ''
    for st in states:
        texts, lines = [], []
        for opts, xs in parts:
            cmd = [FAST_PY, '-I', os.path.join(HERE, 'funcdiff.py'), st,
                   os.path.join(ORIGINALS, file), os.path.join(BUILD, file), '0605E000', '--c', src,
                   '--only', ','.join(x[2:] for x in xs), *extra, *opts]
            r = subprocess.run(cmd, capture_output=True, text=True)
            out = r.stdout + r.stderr
            texts.append((f'## with its own options: {" ".join(opts)}\n' if opts else '') + out)
            last = [l for l in out.splitlines() if re.match(r'\d+ functions?, \d+ differ', l)]
            lines.append(last[-1] if last else 'FAILED: ' + (out.strip().splitlines() or ['?'])[-1])
        out = ''.join(texts)
        outs.append(f'### {os.path.basename(st)}\n' + out)
        line = summary(lines)
        m = re.match(r'(\d+) functions?, (\d+) differ', line)
        if worst is None or not m or int(m.group(2)):     # the first state that differs, else the last line
            if worst is None or not re.search(r', [1-9]\d* differ|FAILED', worst):
                worst = line + (f' ({os.path.basename(st)})' if len(states) > 1 and (not m or int(m.group(2))) else '')
    os.makedirs(os.path.join(BUILD, 'test'), exist_ok=True)
    open(os.path.join(BUILD, 'test', file + '.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(outs))
    return file, worst + (f' [{len(states)} states]' if len(states) > 1 else '') + host, '\n'.join(outs)


def main():
    argv = sys.argv[1:]
    extra = argv[argv.index('--') + 1:] if '--' in argv else []
    argv = argv[:argv.index('--')] if '--' in argv else argv
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--state', default='end', choices=['end', 'load'])
    ap.add_argument('--only', type=lambda v: {x.strip().upper().replace('0X', '') for x in v.split(',')})
    ap.add_argument('--own', action='store_true', help="only the scene's own C and lib_scn*.c blocks")
    ap.add_argument('--all-copies', action='store_true',
                    help="--own: every copy of a lib_scn block (by default only in the first file holding it)")
    ap.add_argument('--all-states', action='store_true',
                    help="every state of the file's rows: the debug-select one and those story_states.py made")
    ap.add_argument('--disc', default=os.environ.get('SCENES_DISC') or 'S3',
                    help='S3 (default), or S1, S2, PD: the scene files the unified build ports (scenes.py --disc)')
    a = ap.parse_args(argv)
    rows = set_disc(a.disc) if a.disc.upper() != 'S3' else scene_states.scene_files()
    files = [f if f.endswith('.BIN') else f + '.BIN' for f in a.files] or sorted(
        f[:-2] + '.BIN' for f in os.listdir(os.path.join(BUILD, 'src')) if f.endswith('.c'))
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        lo = os.path.join(BUILD, 'links_other.txt')     # written by scenes.py links on this build
        if a.own and os.path.exists(lo):
            OTHER.update(tuple(l.split()) for l in open(lo, encoding='utf-8') if len(l.split()) == 2)
        if a.own and not a.all_copies and not a.only:
            OWNERS.update(copy_owners(sorted(f[:-2] + '.BIN' for f in os.listdir(os.path.join(BUILD, 'src'))
                                             if f.endswith('.c'))))
        for file, line, out in ex.map(lambda f: run(f, rows, a, extra), files):
            m = re.match(r'(\d+) functions?, (\d+) differ', line)
            if line != 'no functions' and (not m or int(m.group(2))): bad += 1
            print(f'{file:14s} {line}', flush=True)
    print(f'{len(files)} files, {bad} with differences or failures')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
