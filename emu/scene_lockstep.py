"""Whole scenes played in lockstep (emu/lockstep.py), original against the hybrid tools/decomp/scenes.py built: each
file in every load state of its rows (sc<N>_load.state from the debug scene select, sc<N>_s<min>_load and
sc<N>_complete_load with the user's saves applied: emu/scene_states.py, emu/story_states.py), confirm tapped and
battles played by the AI (--auto), the records, game state, flags, X005's object pool and the current message
compared frame by frame.

    python -I emu/scene_lockstep.py [FILE...] [--disc S1|S2|PD [--image IMAGE]] [--jobs 3] [--frames 3000]
                                    [--states load|all] [--freeze-rng | --counter-rng] [--visit] [--impact]

FILE: X1*.BIN names (default: every file with a built hybrid). One log per file in
Work/decomp_build/S3/scenes/lockstep/<FILE>.txt, a summary line per file here. The function tests (scene_test.py)
call each function on its own; this plays the scene: the functions as the game calls them, in order, with the state
they really see (4 Nov 2026: most scene functions had only grid tests).
--disc S1|S2|PD (or SCENES_DISC): that disc's ported scene files in the unified image (IMAGE.cue, default
Work/images/unified131): originals, hybrids, rows and states as scene_test.py --disc takes them (the load states of
emu/scene_states.py --disc, sc<N>_load and with --states all the story ones sc<N>_st<NNN>_load), logs in the build's
lockstep/.
--counter-rng (22 Nov 2026): lockstep.py --counter-rng: SGL's random a counter generator in both runs, the same number at
the same call whatever the frame (logs in lockstep_counter/); for the files where --freeze-rng leaves differences that follow the C's timing.
--visit: lockstep.py --visit: in field rooms every talk target (people, shopkeepers, priests, examined cells) talked
to in turn (emu/npc_visit.py), the menus backed out of; logs in lockstep_visit/ (5 Nov 2026).
--preload IMAGE [--base-state STATE] (9 Nov 2026): the build on a disc of its own (IMAGE.cue: tools/decomp/
decomp_image.py), each of the file's rows asked for from one field state in both runs, so the game reads the file
from each disc and runs it from its start, set-up included (lockstep.py --request, --hybrid-cue). Nothing is
installed, so no state is "saved inside" the file (S2's load states are; their whole-file results needed this), and a
relinked file is tested as the game would load it. Logs in lockstep_preload/.
--spread N (23 Nov 2026): lockstep.py --spread N: a state that differs is played N times more by the original and by
the hybrid, each run with a small delay (once a game frame or after every V-blank), and counts as different only when
no delay to either run removes the difference: outside the original's own timing spread (lockstep.spread_verdict; the
user's parity rule of 23 Nov 2026). Logs in lockstep_spread/
(lockstep_counter_spread/, lockstep_visit_spread/), so the plain logs and their verify_cache records stay apart.

--impact (5 Nov 2026): only the states a change of the hybrid can affect are played again; the others keep their
stored result. Each state's result is kept in <logs>/<FILE>.states/<state>.<options>.json with what it was played
with: the hybrid's hash per function (each function's span, from its start up to the next start, as
tools/decomp/scenes.py finds them; the bytes before the first function one more), the overflow file <FILE>.ovl's
hash, the functions the hybrid's run executed (lockstep.py --impact-out: the tracing core's instruction coverage)
and what decided the hybrid's install (where it differs from the original, the functions kept original for the
stack, where the state's RAM wasn't the original). A state is played again when it has no stored result, when its key
changed (the original, the state file, the test tools of verify_cache.py's TOOLS, the core, the image, the options),
when the overflow file changed, when a function it ran changed (the hybrid's run, and scene_cover.py's per-state
record of the original's run where the file has one: <build>/cover/<FILE>.json, cover_visit/ with --visit), or when
the changed functions would change what the install writes elsewhere (64-byte gaps merged into a range that RAM
doesn't hold as the original) or which functions it leaves original. Everything else being equal, a run that never
executes a byte that changed is the same run, so the result stands. The log and the summary line are written as
without --impact, a reused state's line ending in "(reused)" (verify_cache.py leaves that out when it compares
logs); a line "  impact FILE: ..." here says how many states were played and why.
"""
import os, re, sys, glob, json, time, bisect, hashlib, argparse, importlib, subprocess, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
from paths import WORK
import scene_states, x5lib

BUILD = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes')
STATES = os.path.join(WORK, 'runs', 'scenes')
ORIGINALS = os.path.join(WORK, 'S3', 'scenes')
CUE = None                                           # S3's disc (x5lib.DISCS), or the unified image with --disc
WATCH = '060FA000-060FC43F,06023B04-06023B05'        # X005's 80 objects (0x74 bytes), the current message id
CALLS = '060128E8=1,0602A09C=1,0602A0A8=1'           # compared in order (6 Nov 2026): 1ST's sound command, X002's
                                                     # flag set and clear (export slots 13, 14), by r4
LOCKSTEP = os.path.join(HERE, 'lockstep.py')
BASE = 0x0605E000
REUSED = '  (reused)'                                # after a reused state's line (--impact)
NOTES = {}                                           # --impact: file -> the line saying what was played


def states_of(file, rows, which):
    out = []
    for n in sorted(k for k, f in rows.items() if f == file):
        pat = rf'sc{n}(_\w+?)?_load\.state' if which == 'all' else rf'sc{n}_load\.state'
        out += sorted(os.path.join(STATES, x) for x in os.listdir(STATES) if re.fullmatch(pat, x))
    return out


TIMEOUT = 40 * 60                                # seconds a lockstep.py run (one file's states) may take (--timeout, minutes)


def sub(cmd):
    """the run's output; a run over TIMEOUT seconds is killed and ends in a 'STUCK' line (20 Nov 2026: S2's lockreg hung
    in one scene from 02:53 until it was killed by hand, the 195 files after it untested)"""
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=TIMEOUT)
        return r.stdout + r.stderr
    except subprocess.TimeoutExpired as e:
        o = [x if isinstance(x, str) else x.decode('utf-8', 'replace') for x in (e.stdout, e.stderr) if x]
        return ''.join(o) + f'\nSTUCK: killed after {TIMEOUT // 60} minutes (' + ' '.join(
            os.path.basename(c) for c in cmd[3:] if c.endswith('.state')) + ')'


def options(a):
    """lockstep.py's options after the states"""
    return (['--frames', str(a.frames), '--auto', '--watch', WATCH, '--calls', CALLS]
            + (['--freeze-rng'] if a.freeze_rng else []) + (['--counter-rng'] if a.counter_rng else [])
            + (['--visit'] if a.visit else []) + (['--spread', str(a.spread)] if a.spread else []))


def log_dir(a):
    """the logs' folder: lockstep/, lockstep_counter/ or lockstep_visit/, with --spread lockstep_spread/ and so on (a
    spread result is another verdict: the plain logs stay as they were)"""
    return os.path.join(BUILD, ('lockstep_visit' if a.visit else 'lockstep_counter' if a.counter_rng else 'lockstep')
                        + ('_spread' if a.spread else ''))


def run_preload(file, rows, a):
    """--preload IMAGE: each row of the file asked for from one field state (--base-state) in both runs, the original
    run reading the disc, the other IMAGE.cue (the build on the disc: tools/decomp/decomp_image.py), so the game loads
    each file itself and runs it from its start (lockstep.py --request, --hybrid-cue). Logs in <build>/lockstep_preload"""
    ns = sorted(k for k, f in rows.items() if f == file)
    if not ns: return file, 'no state (no scene row loads this file)'
    cue = CUE or os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue'
    orig = os.path.join(ORIGINALS, file)
    out, bad, worst = [], 0, []
    for n in ns:
        cmd = [sys.executable, '-I', LOCKSTEP, cue, orig, orig, '0605E000', a.base_state, '--request', str(n),
               '--hybrid-cue', a.preload + '.cue', *options(a)]
        o = sub(cmd).strip().splitlines()
        res = [l for l in o if re.match(r'\d+ states, \d+ with different logic', l)]
        out += [f'row {n}: ' + l if l.startswith(os.path.basename(a.base_state)) else l for l in o if l not in res]
        if not res or not res[-1].startswith('1 states, 0 with'): bad += 1; worst.append(f'row {n}' + (' STUCK' if any(l.startswith('STUCK') for l in o) else ''))
    out.append(f'{len(ns)} states, {bad} with different logic' + (f' ({", ".join(worst)})' if worst else ''))
    logs = os.path.join(BUILD, 'lockstep_preload')
    os.makedirs(logs, exist_ok=True)
    open(os.path.join(logs, file + '.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    return file, out[-1]


def run(file, rows, a):
    if a.preload: return run_preload(file, rows, a)
    sts = states_of(file, rows, a.states)
    if not sts: return file, 'no state (no scene row loads this file)'
    if a.impact and os.path.exists(os.path.join(BUILD, file)): return run_impact(file, sts, a)
    cue = CUE or os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue'
    cmd = [sys.executable, '-I', LOCKSTEP, cue, os.path.join(ORIGINALS, file),
           os.path.join(BUILD, file), '0605E000', *sts, *options(a)]
    out = sub(cmd)
    logs = log_dir(a)
    os.makedirs(logs, exist_ok=True)
    open(os.path.join(logs, file + '.txt'), 'w', encoding='utf-8', newline='\n').write(out)
    return file, result_line(out)


def result_line(out):
    last = [l for l in out.splitlines() if re.match(r'\d+ states, \d+ with different logic', l)]
    worst = [l.split(':')[0] for l in out.splitlines() if 'DIFFERS' in l]       # (--spread: one within has no DIFFERS)
    stuck = [l for l in out.splitlines() if l.startswith('STUCK')]
    return (last[-1] if last else 'FAILED: ' + (stuck or out.strip().splitlines() or ['?'])[-1]) + (
        f' ({", ".join(worst)})' if worst else '')


# --- --impact ---

def lockstep_module():
    """the lockstep script's module (its install helpers)"""
    return importlib.import_module(os.path.splitext(os.path.basename(LOCKSTEP))[0])


def function_starts(file, orig, disc):
    """the file's function starts (module offsets) as tools/decomp/scenes.py finds them: its analysis cache when it
    is of this original, else found again"""
    d = os.path.join(HERE, '..', 'tools', 'decomp')
    if d not in sys.path: sys.path.insert(0, d)
    import scenes
    p = os.path.join(scenes.folders(disc)[1], file + '.json')
    try:
        js = json.load(open(p))
        if js.get('hash') == hashlib.md5(orig).hexdigest()[:16] and js.get('version') == scenes.VERSION:
            return sorted(int(e, 16) - BASE for e in js['funcs'])
    except (OSError, ValueError):
        pass
    return sorted(e - BASE for e in scenes.find_functions(orig).funcs)


def segments(starts, n):
    """[start, ...] of the spans the hybrid is hashed by: the bytes before the first function, then each function from
    its start up to the next"""
    return sorted({0} | {s for s in starts if 0 < s < n})


def seg_hashes(data, segs):
    ends = segs[1:] + [len(data)]
    return {f'{BASE + lo:08X}': hashlib.sha1(data[lo:hi]).hexdigest()[:16] for lo, hi in zip(segs, ends)}


def seg_of(segs, offsets_runs):
    """the spans ([start, end) runs of module offsets) touch, as their hex names"""
    out = set()
    for lo, hi in offsets_runs:
        i = max(bisect.bisect_right(segs, lo) - 1, 0)
        while i < len(segs) and segs[i] < hi:
            out.add(f'{BASE + segs[i]:08X}'); i += 1
    return out


def reusable(rec, key, ovl, hashes, segs, new, orig, ranges, lk, also=(), layout=None):
    """(True, '') when a state's stored result REC still holds for the hybrid NEW (its spans' HASHES, its overflow
    file's hash OVL, its install ranges RANGES); else (False, why). also: more spans the state runs (scene_cover.py's
    record of the original). lk: the lockstep module (install_parts). layout: a packed hybrid's (layout_of()): its
    install leaves slots original by where moved code sits, so a result stands only for the same layout."""
    if rec is None: return False, 'no result'
    if rec.get('key') != key: return False, 'new key'
    if rec.get('covered') is None: return False, 'no coverage'
    if rec.get('ovl') != ovl: return False, 'overflow changed'
    if rec.get('layout') != layout: return False, 'packing changed'
    if len(new) != len(orig): return False, 'size'
    old = rec.get('segs', {})
    changed = {s for s in set(hashes) | set(old) if hashes.get(s) != old.get(s)}
    hit = changed & (set(rec['covered']) | set(also))
    if hit: return False, 'ran ' + ' '.join(sorted(hit)[:4]) + (' ...' if len(hit) > 4 else '')
    if not changed: return True, ''
    n = len(orig)
    dirty = bytearray(n)
    for lo, hi in rec['dirty']: dirty[lo:hi] = b'\1' * (hi - lo)
    def written(rs):
        w = bytearray(n)
        parts, left = lk.install_parts(rs, rec['keep'])
        for lo, hi in parts:
            if 1 not in dirty[lo:hi]: w[lo:hi] = b'\1' * (hi - lo)
        return w, sorted(set(left))
    w_old, _ = written(rec['ranges'])
    w_new, left = written(ranges)
    if left != rec['left']: return False, 'left original: ' + ' '.join(f'{BASE + x:08X}' for x in left)
    ends = segs[1:] + [n]
    for lo, hi in zip(segs, ends):                 # outside the changed spans: the same bytes in RAM after install
        if f'{BASE + lo:08X}' in changed or w_old[lo:hi] == w_new[lo:hi]: continue
        if any(w_old[x] != w_new[x] and (dirty[x] or new[x] != orig[x]) for x in range(lo, hi)):
            return False, f'install differs at {BASE + lo:08X}'
    return True, ''


def layout_of(funcs):
    """a packed hybrid's layout (each function's slot and where its code sits) as a short hash; None: not packed"""
    return None if funcs is None else hashlib.sha1(json.dumps([f[:3] for f in sorted(funcs)]).encode()).hexdigest()[:16]


def run_impact(file, sts, a):
    logs = log_dir(a)
    rdir = os.path.join(logs, file + '.states')
    os.makedirs(rdir, exist_ok=True)
    import verify_cache as vc
    lk = lockstep_module()
    cue = CUE or os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue'
    opts = options(a)
    tag = hashlib.sha1(' '.join(opts).encode()).hexdigest()[:8]
    orig_p, hyb_p = os.path.join(ORIGINALS, file), os.path.join(BUILD, file)
    orig, new = open(orig_p, 'rb').read(), open(hyb_p, 'rb').read()
    ovl = vc.sha(hyb_p + '.ovl')
    segs = segments(function_starts(file, orig, a.disc.upper()), len(orig))
    hashes = seg_hashes(new, segs)
    funcs = lk.packed_funcs(hyb_p)                 # packed: installed a slot at a time (lockstep.install_funcs)
    ranges = lk.diff_ranges(new, orig) if funcs is None else lk.slot_ranges(new, orig, BASE, funcs)
    layout = layout_of(funcs)
    common = '\n'.join(['impact 1', '0605E000', *opts] + [vc.code_sha(p) for p in vc.TOOLS['lockstep']] + [vc.stamp(vc.CORE)]
                       + [vc.stamp(p) for p in vc.image_files(cue)] + [vc.sha(orig_p)])
    cp = os.path.join(BUILD, 'cover_visit' if a.visit else 'cover', file + '.json')
    try: per = json.load(open(cp)).get('per_state', {})
    except (OSError, ValueError): per = {}
    recs, keys, todo, why = {}, {}, [], {}
    for st in sts:
        name = os.path.basename(st)
        keys[name] = hashlib.sha1((common + '\n' + vc.sha(st)).encode()).hexdigest()
        p = os.path.join(rdir, f'{name}.{tag}.json')
        try: rec = json.load(open(p))
        except (OSError, ValueError): rec = None
        also = seg_of(segs, [(int(x, 16) - BASE, int(x, 16) - BASE + 1) for x in per.get(name, [])])
        ok, w = reusable(rec, keys[name], ovl, hashes, segs, new, orig, ranges, lk, also, layout)
        if ok: recs[name] = rec
        else: todo.append(st); why[name] = w
    out = ''
    if todo:
        part = os.path.join(rdir, f'run.{tag}.json')
        if os.path.exists(part): os.remove(part)
        cmd = [sys.executable, '-I', LOCKSTEP, cue, orig_p, hyb_p, '0605E000', *todo, *opts, '--impact-out', part]
        out = sub(cmd)
        try: got = json.load(open(part))
        except (OSError, ValueError): got = {}
        if os.path.exists(part): os.remove(part)
        same = open(hyb_p, 'rb').read() == new and vc.sha(hyb_p + '.ovl') == ovl     # not rebuilt meanwhile
        for name, res in got.items():              # every state it finished, kept even if a later one failed
            if not same: recs[name] = dict(res, played=True); continue
            rec = dict(key=keys[name], ovl=ovl, layout=layout, hybrid=hashlib.sha1(new).hexdigest(), segs=hashes,
                       covered=None if res['ran'] is None else sorted(seg_of(segs, res['ran'])),
                       **{k: res[k] for k in ('ranges', 'keep', 'dirty', 'left', 'lines', 'bad', 'secs')},
                       when=time.strftime('%Y-%m-%d %H:%M'))
            json.dump(rec, open(os.path.join(rdir, f'{name}.{tag}.json'), 'w'))
            recs[name] = dict(rec, played=True)
    names = [os.path.basename(st) for st in sts]
    def block(n):
        ls = list(recs[n]['lines'])
        if not recs[n].get('played'): ls[0] += REUSED
        return ls
    if all(n in recs for n in names) and (not todo or re.search(r'^\d+ states, \d+ with different logic', out, re.M)):
        bad = sum(recs[n]['bad'] for n in names)
        log = '\n'.join([l for n in names for l in block(n)] + [f'{len(names)} states, {bad} with different logic']) + '\n'
    else:                                           # the run failed: as without --impact, its output (after the
        log = ''.join(l + '\n' for n in names if n in recs and not recs[n].get('played') for l in block(n)) + out
    open(os.path.join(logs, file + '.txt'), 'w', encoding='utf-8', newline='\n').write(log)
    saved = sum(recs[n].get('secs', 0) for n in names if n in recs and not recs[n].get('played'))
    reasons = {}
    for st in todo: reasons.setdefault(why[os.path.basename(st)], []).append(os.path.basename(st))
    NOTES[file] = (f'  impact {file}: {len(todo)} of {len(sts)} states played'
                   + (f', {len(sts) - len(todo)} reused (about {saved:.0f} s)' if len(todo) < len(sts) else '')
                   + ''.join(f'; {w}: {" ".join(ns)}' for w, ns in reasons.items()))
    return file, result_line(log)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*'); ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--frames', type=int, default=3000); ap.add_argument('--states', default='all', choices=['load', 'all'])
    ap.add_argument('--freeze-rng', action='store_true', help="1ST's random seed held (lockstep.py): battles where the C's "
                    "other timing draws random numbers on other frames")
    ap.add_argument('--counter-rng', action='store_true', help="lockstep.py --counter-rng: SGL's random (0x0600E820) a "
                    'counter generator in both runs, the same number at the same call whatever the frame (seed '
                    'artefacts of --freeze-rng go; what stays differs in the logic)')
    ap.add_argument('--disc', default=os.environ.get('SCENES_DISC') or 'S3',
                    help='S3 (default), or S1, S2, PD: the scene files the unified build ports (scenes.py --disc)')
    ap.add_argument('--image', help='--disc: the unified image (IMAGE.cue; default Work/images/unified131)')
    ap.add_argument('--timeout', type=int, default=40, help='minutes a file run may take before it is killed and reported STUCK')
    ap.add_argument('--visit', action='store_true', help='lockstep.py --visit: every talk target of a field room '
                    'talked to in turn (emu/npc_visit.py); logs in lockstep_visit/')
    ap.add_argument('--impact', action='store_true', help="only the states a change can affect played again, the "
                    "others' stored results reused (<logs>/<FILE>.states/)")
    ap.add_argument('--spread', type=int, default=0, metavar='N', help="lockstep.py --spread N: a state that differs "
                    "is played N times more by the original and by the hybrid with small delays, and counted only when "
                    "no delay to either run removes it (logs in <logs>_spread/)")
    ap.add_argument('--preload', help='IMAGE (the prefix of IMAGE.cue): the build on its own disc, each row asked for '
                    'from --base-state so the game reads the file itself (logs in lockstep_preload/)')
    ap.add_argument('--base-state', help="--preload: a field state whose field loop takes a scene request at once (S3: "
                    "the town scene 56 after 2,400 frames, sc56_end.state, takes one in 7 frames; S1, S2, PD: the "
                    "states folder's base.state)")
    a = ap.parse_args()
    global TIMEOUT
    TIMEOUT = a.timeout * 60
    global BUILD, STATES, ORIGINALS, CUE
    if a.disc.upper() != 'S3':
        s = scene_states.disc_setup(a.disc, a.image)
        rows, BUILD, STATES, ORIGINALS, CUE = s['rows'], s['build'], s['states'], s['originals'], s['cue']
    else: rows = scene_states.scene_files()
    if a.preload:
        a.base_state = a.base_state or os.path.join(STATES, 'sc56_end.state' if a.disc.upper() == 'S3' else 'base.state')
        if a.impact or a.visit: ap.error('--preload plays every row afresh (no --impact, --visit)')
    files = [f if f.endswith('.BIN') else f + '.BIN' for f in a.files] or sorted(
        f[:-2] + '.BIN' for f in os.listdir(os.path.join(BUILD, 'src')) if f.endswith('.c'))
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for file, line in ex.map(lambda f: run(f, rows, a), files):
            bad += not re.match(r'\d+ states, 0 with', line) and not line.startswith('no state')
            print(f'{file:14s} {line}', flush=True)
            if file in NOTES: print(NOTES[file], flush=True)
    print(f'{len(files)} files, {bad} with different logic or failures')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
