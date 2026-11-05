"""Which scene functions the scene tests ever run: each file's original played from every load state of its rows as
scene_lockstep.py plays it (confirm tapped, battles by the AI, the random seed held; 3,000 frames), the tracing core
marking every instruction the master SH-2 executes, until another file replaces it at 0x0605E000. A function is
'run' when any of its instructions ran in some state. The rest of the C has only the function tests (the grid's
made-up arguments, and captured calls where some state calls it), so this is how far lockstep vouches for the C, and
which scenes need more states (5 Nov 2026).

    python -I emu/scene_cover.py [--disc D] [FILE...] [--jobs 2] [--frames 3000] [--states load|all]
    python -I emu/scene_cover.py --disc D --report          the summary of the last runs, the functions in C

Results: <build>/cover/<FILE>.json ({start: instructions run, ...} for every function of the file, and the states),
the report <build>/cover/report.txt: per file the functions in C, those run, the C nothing runs.
"""
import os, re, sys, json, struct, argparse, ctypes as C, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
import verify_cache, scene_lockstep, scene_states

BASE = 0x0605E000
CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'


def play(cue, orig, states, frames):
    """{instruction address: 1} run in the scene file while it was resident, per state: [(state, frames played)]"""
    from libretro_host import Host, PAD
    from sf3trace import blob_of
    import lockstep
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    L = h.lib
    L.retro_sf3trace_coverage.restype = C.c_void_p
    h.load_game(cue)
    probes = [o for o in (len(orig) // 4 & ~3, len(orig) // 2 & ~3, 3 * len(orig) // 4 & ~3) if o + 16 <= len(orig)]
    def resident():                                       # the head, or (the scene rewrites words in it) two of
        if h.read(BASE, 32) == orig[:32]: return True     # three 16-byte samples from inside (sf3trace.py's rule)
        return sum(1 for o in probes if h.read(BASE + o, 16) == orig[o:o + 16]) >= 2
    run, played = set(), []
    for st in states:
        h.load_state(blob_of(st))
        if not resident(): played.append((os.path.basename(st), 0)); continue
        seed = h.read(lockstep.RNG_SEED, 4)
        L.retro_sf3trace_reset(); L.retro_sf3trace_set(3)
        f = 0
        for f in range(frames):
            h.buttons = {PAD['B']} if f % 20 in range(10, 13) else set()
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
                        if BASE <= a < BASE + len(orig): run.add(a)
        played.append((os.path.basename(st), f + 1))
    return run, played


def one(file, s, rows, a, funcs):
    orig = open(os.path.join(s['originals'], file), 'rb').read()
    scene_lockstep.STATES = s['states']
    sts = scene_lockstep.states_of(file, rows, a.states)
    out = dict(states=[], funcs={})
    if sts:
        run, played = play(s['cue'], orig, sts, a.frames)
        out['states'] = played
        out['funcs'] = {f'{x:08X}': sum(1 for pc in fn['code'] if pc in run) for x, fn in funcs.items()}
    p = os.path.join(s['build'], 'cover', file + '.json')
    json.dump(out, open(p, 'w'), indent=0)
    n = sum(1 for v in out['funcs'].values() if v)
    return f'{file:14s} {len(sts)} states, {n} of {len(funcs)} functions run' if sts else f'{file:14s} no state'


def report(disc, s):
    import scenes
    scenes.set_disc(disc)
    sc, lib = scenes.Scenes(disc), scenes.Library(disc)
    rows, tot = [], dict(c=0, cr=0, cb=0, crb=0, nostate=0)
    lines = []
    for file in sorted(sc.funcs):
        p = os.path.join(s['build'], 'cover', file + '.json')
        if not os.path.exists(p): continue
        js = json.load(open(p))
        present = scenes.resolve(sc, lib, file)[0]
        inc = {x for v in present.values() for x in v} | scenes.own_addresses(file, disc)
        ran = {int(k, 16) for k, v in js['funcs'].items() if v}
        c = [x for x in sc.funcs[file] if x in inc]
        cr = [x for x in c if x in ran]
        cb, crb = sum(sc.funcs[file][x]['size'] for x in c), sum(sc.funcs[file][x]['size'] for x in cr)
        tot['c'] += len(c); tot['cr'] += len(cr); tot['cb'] += cb; tot['crb'] += crb
        if not js['states']: tot['nostate'] += 1
        notrun = sorted(set(c) - set(cr))
        lines.append(f'{file:14s} {len(cr):4d} of {len(c):4d} in C run ({100 * crb / max(cb, 1):5.1f}% of their bytes)'
                     + ('  NO STATE' if not js['states'] else '')
                     + (('  not run: ' + ' '.join(f'{x:08X}' for x in notrun[:12]) + (' ...' if len(notrun) > 12 else ''))
                        if notrun else ''))
    head = (f'{disc}: {tot["cr"]} of {tot["c"]} functions in C run by some test state ({100 * tot["crb"] / max(tot["cb"], 1):.1f}% '
            f'of their code bytes); {tot["nostate"]} files without a state')
    open(os.path.join(s['build'], 'cover', 'report.txt'), 'w', encoding='utf-8', newline='\n').write(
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
    a = ap.parse_args()
    disc = a.disc.upper()
    s = verify_cache.setup(disc)
    os.makedirs(os.path.join(s['build'], 'cover'), exist_ok=True)
    if a.report: return report(disc, s)
    import scenes
    scenes.set_disc(disc)
    sc = scenes.Scenes(disc)
    rows = scene_states.scene_files() if disc == 'S3' else scene_states.disc_setup(disc)['rows']
    files = [f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files] or sorted(sc.funcs)
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        futs = [ex.submit(lambda f: subprocess_one(f, disc, a), f) for f in files]
        for fu in futs: print(fu.result(), flush=True)
    report(disc, s)


def subprocess_one(file, disc, a):
    """one file in its own process (the core is one instance per process)"""
    import subprocess
    r = subprocess.run([sys.executable, '-I', os.path.abspath(__file__), '--worker', file, '--disc', disc,
                        '--frames', str(a.frames), '--states', a.states], capture_output=True, text=True)
    return (r.stdout.strip() or ('FAILED ' + file + ': ' + r.stderr.strip()[-300:]))


if __name__ == '__main__':
    if '--worker' in sys.argv:
        i = sys.argv.index('--worker'); file = sys.argv[i + 1]; del sys.argv[i:i + 2]
        ap = argparse.ArgumentParser()
        ap.add_argument('--disc'); ap.add_argument('--frames', type=int); ap.add_argument('--states')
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
