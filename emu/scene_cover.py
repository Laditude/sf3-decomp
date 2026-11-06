"""Which scene functions the scene tests ever run: each file's original played from every load state of its rows as
scene_lockstep.py plays it (confirm tapped, battles by the AI, the random seed held; 3,000 frames), the tracing core
marking every instruction the master SH-2 executes, until another file replaces it at 0x0605E000. A function is
'run' when any of its instructions ran in some state. The rest of the C has only the function tests (the grid's
made-up arguments, and captured calls where some state calls it), so this is how far lockstep vouches for the C, and
which scenes need more states (5 Nov 2026).

    python -I emu/scene_cover.py [--disc D] [FILE...] [--jobs 2] [--frames 3000] [--states load|all] [--visit]
    python -I emu/scene_cover.py --disc D --report [--visit]   the summary of the last runs, the functions in C

Results: <build>/cover/<FILE>.json ({start: instructions run, ...} for every function of the file, and the states;
per_state: {state file: [function starts]}, the functions each state ran, a function counting from its start up to
the next function's start, the bytes before the first function as the file's start: the spans
scene_lockstep.py --impact hashes the hybrid by, 5 Nov 2026), the report <build>/cover/report.txt: per file the
functions in C, those run, the C nothing runs. Results from before 5 Nov have no per_state.
--visit: played as scene_lockstep.py --visit plays it (emu/npc_visit.py: in field rooms every talk target talked to in
turn, the menus backed out of; until the room idles and in battles the confirm taps); results in <build>/cover_visit/,
whose report also gives each file's count without visits (cover/) and the functions only the visits ran.
"""
import os, re, sys, json, bisect, struct, argparse, ctypes as C, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
import verify_cache, scene_lockstep, scene_states

BASE = 0x0605E000
CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'


def play(cue, orig, states, frames, visit=False):
    """{instruction address: 1} run in the scene file while it was resident, per state: [(state, frames played)]
    (with visit, [(state, frames played, the visits' summary)]), {state: {instruction address}} (each state's own)"""
    from libretro_host import Host, PAD
    from sf3trace import blob_of
    import lockstep
    if visit: import npc_visit
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    L = h.lib
    L.retro_sf3trace_coverage.restype = C.c_void_p
    h.load_game(cue)
    probes = [o for o in (len(orig) // 4 & ~3, len(orig) // 2 & ~3, 3 * len(orig) // 4 & ~3) if o + 16 <= len(orig)]
    def resident():                                       # the head, or (the scene rewrites words in it) two of
        if h.read(BASE, 32) == orig[:32]: return True     # three 16-byte samples from inside (sf3trace.py's rule)
        return sum(1 for o in probes if h.read(BASE + o, 16) == orig[o:o + 16]) >= 2
    run, played, per = set(), [], {}
    for st in states:
        h.load_state(blob_of(st))
        here = per[os.path.basename(st)] = set()
        if not resident(): played.append((os.path.basename(st), 0)); continue
        seed = h.read(lockstep.RNG_SEED, 4)
        L.retro_sf3trace_reset(); L.retro_sf3trace_set(3)
        f = 0
        vs = npc_visit.Visit() if visit else None
        for f in range(frames):
            h.buttons = {PAD['B']} if f % 20 in range(10, 13) else set()
            if vs is not None:
                npc_visit.step(h, f, vs)                   # lockstep.py --visit: the buttons, the player placed
            if f % 30 == 0:                                # lockstep.py --auto: the AI plays every unit
                for cid in range(60):
                    r = 0x06033BE0 + 0xB0 * cid
                    if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                        h.write(r + 0x96, b'\x01')
            h.run(1)
            h.write(lockstep.RNG_SEED, seed)
            if f % 4 == 3 and not resident(): break        # another scene's file: what ran so far is this one's
        cov = C.string_at(L.retro_sf3trace_coverage(), 0x10000)  # 0x06000000-0x060FFFFF, a bit per halfword
        L.retro_sf3trace_set(0); L.retro_sf3trace_reset()
        lo, hi = (BASE - 0x06000000) // 16, (BASE + len(orig) - 0x06000000 + 15) // 16
        for i in range(lo, hi):
            v = cov[i]
            if v:
                for bit in range(8):
                    if v >> bit & 1:
                        a = 0x06000000 + i * 16 + bit * 2
                        if BASE <= a < BASE + len(orig): here.add(a)
        run |= here
        played.append((os.path.basename(st), f + 1) + ((vs.summary(),) if vs is not None else ()))
    return run, played, per


def one(file, s, rows, a, funcs):
    orig = open(os.path.join(s['originals'], file), 'rb').read()
    scene_lockstep.STATES = s['states']
    sts = scene_lockstep.states_of(file, rows, a.states)
    out = dict(states=[], funcs={})
    if sts:
        run, played, per = play(s['cue'], orig, sts, a.frames, a.visit)
        out['states'] = played
        out['funcs'] = {f'{x:08X}': sum(1 for pc in fn['code'] if pc in run) for x, fn in funcs.items()}
        spans = sorted({BASE} | {x for x in funcs if BASE < x < BASE + len(orig)})
        out['per_state'] = {st: sorted({f'{spans[bisect.bisect_right(spans, pc) - 1]:08X}' for pc in pcs})
                            for st, pcs in per.items()}
    p = os.path.join(s['build'], 'cover_visit' if a.visit else 'cover', file + '.json')
    json.dump(out, open(p, 'w'), indent=0)
    n = sum(1 for v in out['funcs'].values() if v)
    visits = ('; visits: ' + ' / '.join(f'{x[0]}: {x[2]}' for x in out['states'] if len(x) > 2)) if a.visit else ''
    return f'{file:14s} {len(sts)} states, {n} of {len(funcs)} functions run{visits}' if sts else f'{file:14s} no state'


def report(disc, s, visit=False):
    """visit: the report of cover_visit/, each file's count without visits (cover/) beside it"""
    import scenes
    cdir = os.path.join(s['build'], 'cover_visit' if visit else 'cover')
    scenes.set_disc(disc)
    sc, lib = scenes.Scenes(disc), scenes.Library(disc)
    rows, tot = [], dict(c=0, cr=0, cb=0, crb=0, nostate=0)
    lines = []
    for file in sorted(sc.funcs):
        p = os.path.join(cdir, file + '.json')
        if not os.path.exists(p): continue
        js = json.load(open(p))
        p0 = os.path.join(s['build'], 'cover', file + '.json')
        js0 = json.load(open(p0)) if visit and os.path.exists(p0) else None
        present = scenes.resolve(sc, lib, file)[0]
        inc = {x for v in present.values() for x in v} | scenes.own_addresses(file, disc)
        ran = {int(k, 16) for k, v in js['funcs'].items() if v}
        c = [x for x in sc.funcs[file] if x in inc]
        cr = [x for x in c if x in ran]
        cb, crb = sum(sc.funcs[file][x]['size'] for x in c), sum(sc.funcs[file][x]['size'] for x in cr)
        tot['c'] += len(c); tot['cr'] += len(cr); tot['cb'] += cb; tot['crb'] += crb
        if not js['states']: tot['nostate'] += 1
        notrun = sorted(set(c) - set(cr))
        plain = ''
        if js0 is not None:
            ran0 = {int(k, 16) for k, v in js0['funcs'].items() if v}
            cr0 = [x for x in c if x in ran0]
            tot['cr0'] = tot.get('cr0', 0) + len(cr0); tot['f0'] = tot.get('f0', 0) + 1
            plain = f'  (without visits {len(cr0)}; only with them {len(set(cr) - set(cr0))})'
        lines.append(f'{file:14s} {len(cr):4d} of {len(c):4d} in C run ({100 * crb / max(cb, 1):5.1f}% of their bytes)'
                     + plain + ('  NO STATE' if not js['states'] else '')
                     + (('  not run: ' + ' '.join(f'{x:08X}' for x in notrun[:12]) + (' ...' if len(notrun) > 12 else ''))
                        if notrun else ''))
    head = (f'{disc}: {tot["cr"]} of {tot["c"]} functions in C run by some test state ({100 * tot["crb"] / max(tot["cb"], 1):.1f}% '
            f'of their code bytes); {tot["nostate"]} files without a state'
            + (f'; without visits {tot["cr0"]} in the {tot["f0"]} files measured both ways' if tot.get('f0') else ''))
    open(os.path.join(cdir, 'report.txt'), 'w', encoding='utf-8', newline='\n').write(
        head + '\n\n' + '\n'.join(lines) + '\n')
    print(head)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--disc', default=os.environ.get('SCENES_DISC') or 'S3')
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--frames', type=int, default=3000)
    ap.add_argument('--states', default='all', choices=['load', 'all'])
    ap.add_argument('--report', action='store_true')
    ap.add_argument('--visit', action='store_true', help='every talk target of a field room talked to in turn '
                    '(emu/npc_visit.py); results in cover_visit/')
    a = ap.parse_args()
    disc = a.disc.upper()
    s = verify_cache.setup(disc)
    os.makedirs(os.path.join(s['build'], 'cover_visit' if a.visit else 'cover'), exist_ok=True)
    if a.report: return report(disc, s, a.visit)
    import scenes
    scenes.set_disc(disc)
    sc = scenes.Scenes(disc)
    rows = scene_states.scene_files() if disc == 'S3' else scene_states.disc_setup(disc)['rows']
    files = [f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files] or sorted(sc.funcs)
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        futs = [ex.submit(lambda f: subprocess_one(f, disc, a), f) for f in files]
        for fu in futs: print(fu.result(), flush=True)
    report(disc, s, a.visit)


def subprocess_one(file, disc, a):
    """one file in its own process (the core is one instance per process)"""
    import subprocess
    r = subprocess.run([sys.executable, '-I', os.path.abspath(__file__), '--worker', file, '--disc', disc,
                        '--frames', str(a.frames), '--states', a.states] + (['--visit'] if a.visit else []),
                       capture_output=True, text=True)
    return (r.stdout.strip() or ('FAILED ' + file + ': ' + r.stderr.strip()[-300:]))


if __name__ == '__main__':
    if '--worker' in sys.argv:
        i = sys.argv.index('--worker'); file = sys.argv[i + 1]; del sys.argv[i:i + 2]
        ap = argparse.ArgumentParser()
        ap.add_argument('--disc'); ap.add_argument('--frames', type=int); ap.add_argument('--states')
        ap.add_argument('--visit', action='store_true')
        a = ap.parse_args()
        disc = a.disc.upper()
        s = verify_cache.setup(disc)
        import scenes
        scenes.set_disc(disc)
        sc = scenes.Scenes(disc)
        rows = scene_states.scene_files() if disc == 'S3' else scene_states.disc_setup(disc)['rows']
        print(one(file, s, rows, a, sc.funcs[file]))
    else:
        main()
