"""funcdiff (emu/funcdiff.py) on the scene hybrids tools/decomp/scenes.py built: every function in C, original against
C, in a save state inside that scene (emu/scene_states.py).

    python -I emu/scene_test.py [FILE...] [--jobs 2] [--state end|load] [--only ADDR,...] [--own] [-- FUNCDIFF OPTIONS]

FILE: X1*.BIN names (default: every file with a built hybrid). The state is Work/runs/scenes/sc<N>_end.state for the
file's first scene row N; the six files no row loads (X1BTL99, X1BTL399, X1FIELD, X1YSKI00, X1ZEEE, X1ZOKU) run in
another scene's state of their kind (funcdiff writes the file at 0x0605E000 first). One log per file in
Work/decomp_build/S3/scenes/test/<FILE>.txt, a summary line per file here; the exit status is 1 if any differ.
--own: only the functions written outside the finished library (the scene's x1<name>.c and lib_scn*.c blocks): a
batch's own tests, without the ~50 library copies a file carries (tested by the library's agents and the full pass).
"""
import os, re, sys, argparse, subprocess, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
from paths import WORK
import scene_states

BUILD = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes')   # as scenes.py
STATES = os.path.join(WORK, 'runs', 'scenes')
HOSTS = {'battle': 10, 'field': 142}            # X1BTL307's and X1AHIRU's rows host the files no row loads


def state_of(file, rows, kind='end'):
    n = min((k for k, f in rows.items() if f == file), default=None)
    if n is None:
        n = HOSTS['battle' if file.startswith('X1BTL') else 'field']
    return os.path.join(STATES, f'sc{n}_{kind}.state')


def all_states(file, rows, kind='end'):
    """every state of the file's scene rows: the debug-select one and those with a save applied (story_states.py)"""
    ns = [k for k, f in rows.items() if f == file] or [HOSTS['battle' if file.startswith('X1BTL') else 'field']]
    out = []
    for n in sorted(ns):
        out += sorted(os.path.join(STATES, x) for x in os.listdir(STATES)
                      if re.fullmatch(rf'sc{n}(_\w+?)?_{kind}\.state', x))
    return out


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
    if a.own: addrs = sorted(own_functions(text))
    if a.only: addrs = [x for x in addrs if x[2:].upper() in a.only]
    if not addrs: return file, 'no functions', ''
    states = all_states(file, rows, a.state) if a.all_states else [state_of(file, rows, a.state)]
    outs, worst = [], None
    for st in states:
        cmd = [sys.executable, '-I', os.path.join(HERE, 'funcdiff.py'), st,
               os.path.join(WORK, 'S3', 'scenes', file), os.path.join(BUILD, file), '0605E000', '--c', src,
               '--only', ','.join(x[2:] for x in addrs), *extra]
        r = subprocess.run(cmd, capture_output=True, text=True)
        out = r.stdout + r.stderr
        outs.append(f'### {os.path.basename(st)}\n' + out)
        last = [l for l in out.splitlines() if re.match(r'\d+ functions?, \d+ differ', l)]
        line = last[-1] if last else 'FAILED: ' + (out.strip().splitlines() or ['?'])[-1]
        m = re.match(r'(\d+) functions?, (\d+) differ', line)
        if worst is None or not m or int(m.group(2)):     # the first state that differs, else the last line
            if worst is None or not re.search(r', [1-9]\d* differ|FAILED', worst):
                worst = line + (f' ({os.path.basename(st)})' if len(states) > 1 and (not m or int(m.group(2))) else '')
    os.makedirs(os.path.join(BUILD, 'test'), exist_ok=True)
    open(os.path.join(BUILD, 'test', file + '.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(outs))
    return file, worst + (f' [{len(states)} states]' if len(states) > 1 else ''), '\n'.join(outs)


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
    ap.add_argument('--all-states', action='store_true',
                    help="every state of the file's rows: the debug-select one and those story_states.py made")
    a = ap.parse_args(argv)
    rows = scene_states.scene_files()
    files = [f if f.endswith('.BIN') else f + '.BIN' for f in a.files] or sorted(
        f[:-2] + '.BIN' for f in os.listdir(os.path.join(BUILD, 'src')) if f.endswith('.c'))
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for file, line, out in ex.map(lambda f: run(f, rows, a, extra), files):
            m = re.match(r'(\d+) functions?, (\d+) differ', line)
            if line != 'no functions' and (not m or int(m.group(2))): bad += 1
            print(f'{file:14s} {line}', flush=True)
    print(f'{len(files)} files, {bad} with differences or failures')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
