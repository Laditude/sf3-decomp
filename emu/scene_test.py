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
import os, re, sys, glob, json, shlex, argparse, subprocess, concurrent.futures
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


_SLOTS = {}


def export_slots():
    """({slot: (name, registers)} for X022, the same for X012, {name: address} of scene.h's engine names): the two
    modules at 0x06070000 by their slot tables (Work/S3/X0xx.BIN) and their C's parameters (decomp/s3/x0xx.c)"""
    if _SLOTS: return _SLOTS['x22'], _SLOTS['x12'], _SLOTS['names']
    import struct
    root = os.path.join(HERE, '..')
    def table(mod, cfile):
        d = open(os.path.join(WORK, 'S3', mod + '.BIN'), 'rb').read(); base = 0x06070000
        src = open(os.path.join(root, 'decomp', 's3', cfile), encoding='utf-8').read()
        sig = {}
        for m in re.finditer(r'^ORIG\(0x([0-9A-Fa-f]{8})\)\s+([^;{]*?)\b(\w+)\s*\(([^)]*)\)', src, re.M):
            ps = m.group(4).strip()
            sig[int(m.group(1), 16)] = (m.group(3), 0 if ps in ('', 'void') else ps.count(',') + 1)
        out, n = {}, 0                          # the slots `mov.l @(d,pc),r0; jmp @r0` from the base: X022 has 107
        while d[12 * n] == 0xD0 and d[12 * n + 2:12 * n + 4] == b'\x40\x2b': n += 1   # (unit_sync_grid is 96)
        for i in range(max(96, n)):
            pc = base + 12 * i; w = struct.unpack('>H', d[pc - base:pc - base + 2])[0]
            if w >> 8 != 0xD0: continue
            tgt = struct.unpack('>I', d[((pc + 4) & ~3) + (w & 0xFF) * 4 - base:][:4])[0]
            if tgt in sig: out[pc] = sig[tgt]
        return out
    h = open(os.path.join(root, 'decomp', 's3', 'scenes', 'scene.h'), encoding='utf-8').read()
    # FN1ST()/FN() wraps (11 Nov 2026, round 13: s1st_fade_wait and the other 1ST waits went unmatched, unstubbed)
    names = {m.group(1): int(m.group(2), 16)
             for m in re.finditer(r'#define\s+(\w+)\s+\(\(s32 \(\*\)\(\)\)(?:FN(?:1ST)?\()?0x([0-9A-Fa-f]{8})\)?\)', h)}
    _SLOTS.update(x22=table('X022', 'x022.c'), x12=table('X012', 'x012.c'), names=names)
    return _SLOTS['x22'], _SLOTS['x12'], names


BEGIN, END, WAIT = 0x0602A330, 0x0602A33C, 0x06070000
POINTERS = {0x06070150: 0x060E0000, 0x06070294: 0x060E0000}     # actor_get / unit_path_to, camera_obj: a scratch record
WAITS_1ST = {0x060111C0: 1, 0x060120D8: 0, 0x060124F4: 0, 0x0601276C: 0, 0x06014090: 0}   # wait_frames, load_wait,
                                                    # file_load_wait, jingle_wait, fade_wait: answered, by these registers


def auto_directive(file, body):
    """funcdiff options for a function that waits or starts a cutscene and has no directive of its own (8 Nov 2026:
    such functions ran both versions to the grid's step limit, comparing only their start, and the fixers wrote
    these stubs by hand in nearly every cutscene packet; S2 fixer 21's ten passed with nothing else): every engine
    slot at 0x06070000 it calls answered (0, or a scratch record for the pointer ones) and compared by the export's
    real registers: X022's in a cutscene (it calls cutscene_begin) or a field/town file, X012's in battle code;
    cutscene begin/end answered; captured calls the same (--stub-captured). None when it doesn't apply"""
    x22, x12, names = export_slots()
    called, named = set(), set()
    for nm, a in names.items():
        if 0x06070000 <= a < 0x06070504 or a in (BEGIN, END) or a in WAITS_1ST:
            if re.search(r'\b' + re.escape(nm) + r'\b', body): called.add(a); named.add(a)
    # a slot the C declares itself, CALLF(addr, type, (params)), and names by no scene.h name: compared by those
    # parameters (11 Nov 2026: S3 X1BTL329's AI hooks call X012's occ_get, 2 parameters, through a macro; X022's
    # camera_rotate at that slot compared their r7)
    callf = {}
    for m in re.finditer(r'CALLF\(0x([0-9A-Fa-f]{8}),\s*[^,()]+(?:\([^)]*\))?[^,()]*,\s*\(([^)]*)\)\)', body):
        ps = m.group(2).strip()
        callf[int(m.group(1), 16)] = 0 if ps in ('', 'void') else ps.count(',') + 1
    for m in re.finditer(r'0x(060704[0-7][0-9A-Fa-f]|0607[0-3][0-9A-Fa-f]{3}|0602A33[0C]|060111C0|060120D8|060124F4|'
                         r'0601276C|06014090)\b', body, re.I):
        called.add(int(m.group(1), 16))
    if not (WAIT in called or BEGIN in called or called & set(WAITS_1ST)): return None
    # X022's registers throughout: code that waits is cutscene code, where X022 is loaded (a battle file's helpers
    # called from a cutscene too: X012's cost_fill, 6 registers, at slot 0 compared leftovers, S3 X1BTL91 0x06060A70)
    tab = x22
    stubs, nargs = [], []
    for a in sorted(called):
        if a in (BEGIN, END) or a in WAITS_1ST:
            stubs.append(f'{a:08X}=0'); nargs.append(f'{a:08X}={WAITS_1ST.get(a, 0)}'); continue
        if a not in tab: continue
        stubs.append(f'{a:08X}={POINTERS.get(a, 0):#x}' if a in POINTERS else f'{a:08X}=0')
        nargs.append(f'{a:08X}={min(4, callf[a] if a in callf and a not in named else tab[a][1])}')
    return ['--stub', ','.join(stubs), '--nargs', ','.join(nargs), '--stub-captured'] if stubs else None


def directives(text, file=None):
    """{'0xADDR' (as ORIG writes it): [funcdiff options]} from each ORIG function's first /* funcdiff: ... */
    comment; options outside DIRECTIVE_OPTS are refused (ValueError). With file, a function without one that waits
    or starts a cutscene gets auto_directive's options. It reads the function's body with the macros it names and the
    bodies of the file's functions it calls (by name or address), those again likewise (reached())"""
    out, cur, bodies, names = {}, None, {}, {}
    for ln in text.splitlines():
        m = re.match(r'(?:ORIG|LIB\(\s*\w+\s*,)\s*\(?(0x[0-9A-Fa-f]+)\)', ln.strip())
        if m:
            cur = m.group(1); bodies[cur] = []
            n = re.match(r'ORIG\(0x[0-9A-Fa-f]+\)[^(;{=/]*?(\w+)\s*\(',
                         re.sub(r'__attribute__\s*\(\(.*?\)\)', '', ln.strip()))
            if n: names[n.group(1)] = cur
            if '{' in ln:                           # a body on the ORIG line (`{ switch_press(0); }`)
                bodies[cur].append(ln[ln.index('{'):])
                if ln.count('{') == ln.count('}'): cur = None
            continue
        if cur is None: continue
        if cur not in names.values() and not any('{' in x for x in bodies[cur]):  # a draft's declaration below
            n = re.match(r'[\w\s*]*?\b(\w+)\s*\(', ln)                            # its ORIG line
            if n: names[n.group(1)] = cur
        if ln.rstrip() == '}': cur = None; continue
        bodies[cur].append(ln)
        m = re.search(r'/\*\s*funcdiff:\s*(.*?)\s*\*/', ln)
        if m and cur not in out:
            args = [x.replace('WORK/', WORK.replace('\\', '/') + '/') for x in shlex.split(m.group(1))]  # split first:
                                                                    # the Work path has spaces (quotes optional)
            for x in args:
                if x.startswith('--') and x.split('=')[0] not in DIRECTIVE_OPTS:
                    raise ValueError(f'{cur}: funcdiff option {x} not allowed in a directive')
            out[cur] = args
    if file and AUTO[0]:
        reach = reached(text, bodies, names)
        for a in bodies:
            if a not in out:
                opts = auto_directive(file, reach(a))
                if opts: out[a] = opts
    return out


def reached(text, bodies, names):
    """a function's text as auto_directive reads it: its body, the macros it names (and theirs), and likewise the bodies
    of the file's functions it calls by name or address (11 Nov 2026: S3 X1BTL319's switch_press makes its X022 calls
    inside a macro, SWITCH_TURN, and its nine one-line wrappers call only it; X1BTL328/329's battle-end words start
    their cutscene through a macro; all ran X012's code at X022's slots with their own leftovers, and differed)"""
    macros = {m.group(1): m.group(2) for m in re.finditer(r'^[ \t]*#[ \t]*define[ \t]+(\w+)((?:.*\\\n)*.*)', text, re.M)}
    by_addr = {int(a, 16): a for a in bodies}
    own, refs = {}, {}
    for a, lines in bodies.items():         # each body with its macros, and the functions that names
        parts, todo, seen = [], ['\n'.join(lines)], set()
        while todo:
            t = todo.pop(); parts.append(t)
            for w in set(re.findall(r'\b[A-Za-z_]\w*', t)) - seen:
                seen.add(w)
                if w in macros: todo.append(macros[w])
        own[a] = '\n'.join(parts)
        refs[a] = {names[w] for w in seen if w in names} | {by_addr[int(x, 16)] for x in re.findall(
            r'\b0x(06[0-9A-Fa-f]{6})\b', own[a]) if int(x, 16) in by_addr}
    def reach(a):
        got, todo = [a], [a]
        while todo:
            for b in refs[todo.pop()] - set(got):
                got.append(b); todo.append(b)
        return '\n'.join(own[b] for b in got)
    return reach


AUTO = [True]                                       # --no-auto-directive: auto_directive off


def groups(addrs, text, file=None):
    """[(options, [addrs])]: the functions without a directive together first, then each set of options (with
    file: auto_directive's for those that wait or start a cutscene)"""
    d = directives(text, file)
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


CAPTURE = os.path.join(WORK, 'runs', 'capture')
PORT_CAPTURES = {'S1': 'scenes_pipe_S1', 'S2': 'scenes_pipe_S2', 'PD': 'scenes_pipe_PD'}


def capture_sets(file):
    """[(folder, captures)]: the real calls the merge check compared the file's C on (WORK/runs/capture/scenes_*):
    the pipeline's folders <OWNER>/<FILE>_<state> (a shared function's partner file plays under its owner's folder),
    and on S3 its earlier batches' <FILE>/.../captures.json"""
    roots = [PORT_CAPTURES[DISC]] if DISC in PORT_CAPTURES else sorted(
        d for d in os.listdir(CAPTURE) if d.startswith('scenes_') and d not in PORT_CAPTURES.values())
    stem, out = file[:-4].upper(), []
    for r in roots:
        top = os.path.join(CAPTURE, r)
        ps = set(glob.glob(os.path.join(top, '*', stem + '_*', 'captures.json')))       # the pipeline's
        ps = {p for p in ps if re.fullmatch(re.escape(stem) + r'_sc\d+\w*', os.path.basename(os.path.dirname(p)), re.I)}
        for d in (x for x in os.listdir(top) if x.upper() == stem):                     # S3's earlier batches
            ps |= {p for p in glob.glob(os.path.join(top, d, '**', 'captures.json'), recursive=True)
                   if not os.path.exists(os.path.join(os.path.dirname(p), 'pipe.json'))
                   and not re.fullmatch(r'X1\w+?_sc\d+\w*', os.path.basename(os.path.dirname(p)), re.I)}  # (a
                   # pipeline folder, maybe a partner file's under this owner: the first glob's when it's this file's)
        for p in sorted(ps):
            try:
                caps = json.load(open(p, encoding='utf-8'))
            except (ValueError, OSError):
                continue
            if caps: out.append((os.path.dirname(p), caps))
    return out


def disc_cue():
    if DISC == 'S3':
        import x5lib
        return os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue'
    return scene_states.disc_setup(DISC)['cue']


def ready_set(cd, caps, called, file):
    """a folder whose captures of the called functions have their frame states: cd itself, or (the merge check
    keeps only the states its failed functions need) the same capture run again into WORK/tmp/recapture/ from the
    load state with the settings in pipe.json (capture.py from a state is deterministic); None if it can't be"""
    want = {x[2:].upper().zfill(8) for x in called}
    if all(os.path.exists(os.path.join(cd, c['state'])) for c in caps if c['pc'].upper() in want): return cd
    meta = os.path.join(cd, 'pipe.json')
    m = re.fullmatch(r'\w+?_(sc\d+\w*)', os.path.basename(cd))
    if not (os.path.exists(meta) and m): return None
    js = json.load(open(meta))
    st = os.path.join(STATES, m.group(1) + '.state')
    if not os.path.exists(st): return None
    out = os.path.join(WORK, 'tmp', 'recapture', DISC, os.path.basename(os.path.dirname(cd)), os.path.basename(cd))
    cj = os.path.join(out, 'captures.json')
    if os.path.exists(cj):
        again = json.load(open(cj, encoding='utf-8'))
        if {c['pc'].upper() for c in again} >= {c['pc'].upper() for c in caps if c['pc'].upper() in want} and all(
                os.path.exists(os.path.join(out, c['state'])) for c in again if c['pc'].upper() in want):
            return out
    import shutil
    shutil.rmtree(out, ignore_errors=True)
    r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'capture.py'), out, disc_cue(), st, ','.join(sorted(want)),
                        '--frames', str(js.get('frames', 400)), '--max', str(js.get('max', 5)), '--max-frame', '1',
                        '--auto', '--cart', 'Extended RAM (4MB)'], capture_output=True, text=True, timeout=1800)
    return out if os.path.exists(cj) else None


FUNCDIFF_TIMEOUT = 1800                     # seconds a funcdiff run (one group of functions) may take


def run_funcdiff(cmd):
    """funcdiff's output, or a FAILED line when it runs past FUNCDIFF_TIMEOUT (9 Nov 2026: X1BTL321 0x0605E544 ran
    over two hours, its runs retried at 20,000,000 steps one after another, and held the whole disc's test job)"""
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=FUNCDIFF_TIMEOUT)
        return r.stdout + r.stderr
    except subprocess.TimeoutExpired as e:
        part = e.stdout.decode(errors='replace') if isinstance(e.stdout, bytes) else (e.stdout or '')
        return part + f'\nFAILED: timeout ({FUNCDIFF_TIMEOUT} s)\n'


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
    # a packed build (scenes.py --pack): the functions hybrid.py kept original (no place for their C) run the
    # original's code, so a test of them compares the original with itself; left out, and counted in the result
    rep = os.path.join(BUILD, file + '.txt')
    held = set(re.findall(r'^([0-9A-F]{8})\s+slot.*-> kept original', open(rep, encoding='utf-8').read(), re.M)) \
        if os.path.exists(rep) else set()
    kept = [x for x in addrs if x[2:].upper().zfill(8) in held]
    addrs = [x for x in addrs if x not in kept]
    tail = f'; {len(kept)} kept original' if kept else ''
    if not addrs: return file, 'no functions' + tail, ''
    states = all_states(file, rows, a.state) if a.all_states else [state_of(file, rows, a.state)]
    if not states or not os.path.exists(states[0]): return file, 'FAILED: no state', ''
    n = int(re.match(r'sc(\d+)', os.path.basename(states[0])).group(1))
    host = '' if DISC == 'S3' or rows.get(n) == file else f' (host sc{n}, {rows.get(n)})'
    outs, worst = [], None
    try:
        parts = groups(addrs, text, file)
    except ValueError as e:
        return file, f'FAILED: {e}', ''
    for st in states:
        texts, lines = [], []
        for opts, xs in parts:
            cmd = [FAST_PY, '-I', os.path.join(HERE, 'funcdiff.py'), st,
                   os.path.join(ORIGINALS, file), os.path.join(BUILD, file), '0605E000', '--c', src,
                   '--only', ','.join(x[2:] for x in xs), *extra, *opts]
            out = run_funcdiff(cmd)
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
    if a.captures:
        # the real calls the merge check compared, replayed on this build (6 Nov 2026: the grid's made-up arguments
        # alone vouched for the C after a merge; each captured call runs from the state of its own frame)
        clines, n_fun = [], set()
        base = state_of(file, rows, 'end')
        for cd0, caps in capture_sets(file):
            pcs = {c['pc'].upper() for c in caps}
            called = [x for x in addrs if x[2:].upper().zfill(8) in pcs]
            if not called: continue
            try:
                cd = ready_set(cd0, caps, called, file)
            except subprocess.TimeoutExpired:
                cd = None
            if cd is None:
                outs.append(f'### real calls: {os.path.relpath(cd0, CAPTURE)}: states gone, not captured again\n')
                continue
            texts = []
            for opts, xs in groups(called, text, file):
                o = run_funcdiff([FAST_PY, '-I', os.path.join(HERE, 'funcdiff.py'), base, os.path.join(ORIGINALS, file),
                                  os.path.join(BUILD, file), '0605E000', '--c', src, '--only', ','.join(x[2:] for x in xs),
                                  '--captures', cd, '--quick', '--args', '0,0,0,0', *opts])
                texts.append((f'## with its own options: {" ".join(opts)}\n' if opts else '') + o)
                last = [l for l in o.splitlines() if re.match(r'\d+ functions?, \d+ differ', l)]
                clines.append(last[-1] if last else 'FAILED: ' + (o.strip().splitlines() or ['?'])[-1])
            n_fun.update(called)
            outs.append(f'### real calls: {os.path.relpath(cd0, CAPTURE)}' + (' (captured again)' if cd != cd0 else '')
                        + '\n' + ''.join(texts))
        if clines:
            cl = summary(clines)
            cm, gm = re.match(r'(\d+) functions?, (\d+) differ', cl), re.match(r'(\d+) functions?, (\d+) differ(.*)', worst)
            if not cm: worst = cl + '; grid: ' + worst
            elif gm:      # the real calls' differences in the count verify_cache and main() read
                worst = (f'{gm.group(1)} functions, {int(gm.group(2)) + int(cm.group(2))} differ{gm.group(3)}; '
                         f'real calls: {len(n_fun)} functions, {cm.group(2)} differ')
    os.makedirs(os.path.join(BUILD, 'test'), exist_ok=True)
    open(os.path.join(BUILD, 'test', file + '.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(outs))
    return file, worst + tail + (f' [{len(states)} states]' if len(states) > 1 else '') + host, '\n'.join(outs)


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
    ap.add_argument('--captures', action='store_true',
                    help='also replay the real calls the merge check captured (WORK/runs/capture/scenes_*)')
    ap.add_argument('--no-const-grid', action='store_true',
                    help="the grid without funcdiff's rows from each function's compared values (const_rows)")
    ap.add_argument('--no-auto-directive', action='store_true',
                    help='no automatic stubs for functions that wait or start a cutscene (auto_directive)')
    a = ap.parse_args(argv)
    if a.no_auto_directive: AUTO[0] = False
    # funcdiff --const-grid by default (6 Nov 2026): planted faults behind `param == 0x8E` and `param - 0x81 < 2` went
    # unseen by the plain grid; on all of S3's clean build the rows found no new difference
    if not a.no_const_grid and '--const-grid' not in extra and '--args' not in extra:
        extra = extra + ['--const-grid']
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
