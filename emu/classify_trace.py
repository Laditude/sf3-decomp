"""Runtime evidence for the code/data check (tools/decomp/classify_check.py, 10 Nov 2026): which bytes of the scene
files, the engine modules and 1ST the original game executes and which it reads as data, from states the game itself
made. The read-tracing core (tools/tracecore/sf3trace.patch, READS_CORE below) sets a bit for every instruction each
SH-2 executes and for every byte each SH-2 reads as data in work RAM (PC-relative loads, the functions' own literal
pools, don't count) and for every byte DMA reads (the SCU's and both SH-2s' DMA controllers).

    python -I emu/classify_trace.py scenes --disc D [FILE...] [--jobs 3] [--frames 3000] [--visit]
    python -I emu/classify_trace.py play [--jobs 3] [--frames 1200] [--boot 12000]

scenes: each scene file's original played from every load state of its rows as emu/scene_cover.py plays it (confirm
tapped, battles by the AI, the random seed held; until another file replaces it at 0x0605E000), --visit as
scene_cover.py --visit (every talk target of a field room talked to). The unused (developer-test) files are left out
(classify_check.UNUSED). On S3 the engine modules and 1ST are attributed too, by which module is resident (as
emu/sf3trace.py tells them); the other discs run on the unified image, whose modules carry SF3X's patches, so only
their scene file counts there.
play: S3 only, for the modules and 1ST: the player's real-play states of the S3 disc (sf3trace.py's random pad input,
FRAMES frames each) and one power-on run of BOOT frames (emu/bootstep.py --title --auto's input: the logos, the
title, the file menu, the name entry and the new game), an empty backup RAM.

A mark counts for a file only where the whole 16-byte line around it still holds the file's own bytes when the
bitmaps are collected (every 120 frames, and whenever the resident set or a resident module's first 32 bytes change),
and a module whose first 32 bytes aren't its own over that window gets none (1ST always counts): X013's first 4 KB
holds combat data during a combat scene, which the game reads; those reads aren't X013's (and single bytes of that
data matched X012's and X013's code by chance). So a variable inside a file that the game has changed by then loses
its marks (evidence lost, never evidence made up).

Results: <build>/classify/trace[_visit]/<FILE>.json and Work/decomp_build/S3/classify/play/<NAME>.json:
{"states": [[state, frames played], ...], "files": {name: {"base": hex, "size": n, "x": ranges, "sx": ..., "r": ...,
"sr": ..., "dr": ..., "edges": [[target offset, kind, site file, site offset], ...]}}}: x executed by the master SH-2 (halfwords), sx by the slave, r read as data by the master
(bytes), sr by the slave, dr by DMA, rc by a block copy (COPIERS); ranges [[start offset, end offset], ...].
"""
import os, re, sys, json, glob, random, argparse, tempfile, subprocess, ctypes as C, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
from paths import WORK
import build_paths                  # (tools/; paths.py puts it on the path): this PC's emulator files

READS_CORE = build_paths.EMU['reads_core']
FLAGS = 1 | 2 | 8 | 16 | 32         # master calls and jumps, coverage, reads; slave coverage and reads; DMA reads
BASE = 0x0605E000
KINDS = ('x', 'sx', 'r', 'sr', 'dr', 'rc')
# block copies (the core's copier marks): the master's reads by these instructions are kept apart ("rc"), since they
# copy code and data alike. 1ST's s1st_fb_copy stashes the battle modules (0x06070000-0x0607FFFF, X012's area, and
# others) in VDP1's frame buffer during a combat scene and copies them back after (found 10 Nov 2026 with the core's
# read log: 64 KB read from 0x06070000 by 0x060117AC in sc7_s0194_load)
COPIERS = [(0x06011740, 0x06011878, '1ST s1st_fb_copy')]
FLUSH = 120
PLAY_STATES = [build_paths.EMU['play_states'] + '/GS-9203_V1.001.state*',
               os.path.join(WORK, '..', 'Emulators', 'Retroarch', 'states', 'GS-9203_V1.001.state*')]
# the files the scope leaves out (10 Nov 2026, the user: the developer-test rows and the files no row loads stay in
# the build, not inspected): tools/decomp/classify_check.py counts them as "unused area"
UNUSED = {
    'S1': {'X1SAMPLE', 'X1SHOP_T', 'X1BTL198', 'X1BTL199', 'X1TWN08B', 'X1BTL02', 'X1BTL03', 'X1BTL04A', 'X1HEYA2',
           'X1TANIDA', 'X1DAM', 'X1HNSN00'},
    'S2': {'X1SAMPLE', 'X1SHOP_T', 'X1TEST01', 'X1TM_OC', 'X1HOR'},
    'S3': {'X1KANSHO', 'X1SAMPLE', 'X1SHOP_T', 'X1RYUTA', 'X1ZEEE', 'X1ZOKU', 'X1YSKI00', 'X1FIELD', 'X1BTL99',
           'X1BTL399'},
    'PD': set(),
}


class Marks:
    """the core's bitmaps, collected into per-file offsets: {name: {kind: set of offsets}}"""

    def __init__(self, h):
        self.h, L = h, h.lib
        L.retro_sf3trace_coverage.restype = C.c_void_p
        L.retro_sf3trace_slave_coverage.restype = C.c_void_p
        L.retro_sf3trace_reads.restype = C.c_void_p; L.retro_sf3trace_reads.argtypes = [C.c_uint]
        L.retro_sf3trace_edges.restype = C.c_size_t
        L.retro_sf3trace_copier.argtypes = [C.c_uint32, C.c_uint32, C.c_uint]
        for lo, hi, _ in COPIERS: L.retro_sf3trace_copier(lo, hi, 1)
        self.L = L
        self.acc = {}

    def start(self):
        self.L.retro_sf3trace_reset(); self.L.retro_sf3trace_set(FLAGS)

    def stop(self):
        self.L.retro_sf3trace_set(0); self.L.retro_sf3trace_reset()

    @staticmethod
    def _region(addr):
        if 0x06000000 <= addr < 0x06100000: return 0, addr - 0x06000000
        if 0x00200000 <= addr < 0x00300000: return 1, addr - 0x00200000
        return None, None

    def collect(self, files):
        """files: [(name, base, original bytes)] resident now; their marks where RAM still holds their bytes; then
        the bitmaps are cleared"""
        L = self.L
        cov = C.string_at(L.retro_sf3trace_coverage(), 0x20000)
        scov = C.string_at(L.retro_sf3trace_slave_coverage(), 0x20000)
        rds = [C.string_at(L.retro_sf3trace_reads(k), 0x40000) for k in range(4)]
        n = L.retro_sf3trace_edges(None, 0)
        edges = []
        if n:
            buf = (C.c_uint32 * (4 * n))(); L.retro_sf3trace_edges(buf, n)
            edges = [tuple(buf[4 * i:4 * i + 3]) for i in range(n)]
        L.retro_sf3trace_reset()
        spans = [(b, b + len(d), nm) for nm, b, d in files]
        def site(x):
            x &= 0x1FFFFFFF
            for lo_, hi_, nm in spans:
                if lo_ <= x < hi_: return nm, x - lo_
            return 'RAM', x
        for name, base, orig in files:
            reg, off = self._region(base)
            if reg is None: continue
            size = len(orig)
            ram = self.h.read(base, size)
            # a mark counts where the whole 16-byte line still holds the file's bytes (a byte alone matched combat
            # data by chance: scattered single bytes of X012 and X013's code "read", 10 Nov 2026)
            eq = [ram[i:i + 16] == orig[i:i + 16] for i in range(0, size, 16)]
            ok = lambda o: eq[o >> 4]
            a = self.acc.setdefault(name, {k: set() for k in KINDS})
            a['base'], a['size'] = base, size
            ein = a.setdefault('in', set())
            for st, tg, kind in edges:
                o = (tg & 0x1FFFFFFF) - base
                if 0 <= o < size - 1 and ok(o): ein.add((o, kind) + site(st))
            for kind, bm in (('x', cov), ('sx', scov)):
                lo = reg * 0x10000 + off // 16
                hi = reg * 0x10000 + (off + size + 15) // 16
                chunk = bm[lo:hi]
                if not any(chunk): continue
                s = a[kind]
                for m in re.finditer(rb'[^\x00]', chunk):
                    i = m.start(); v = chunk[i]
                    for b in range(8):
                        if v >> b & 1:
                            o = (lo - reg * 0x10000 + i) * 16 + 2 * b - off
                            if 0 <= o < size - 1 and ok(o): s.add(o)
            for kind, bm in (('r', rds[0]), ('sr', rds[1]), ('dr', rds[2]), ('rc', rds[3])):
                lo = reg * 0x20000 + off // 8
                hi = reg * 0x20000 + (off + size + 7) // 8
                chunk = bm[lo:hi]
                if not any(chunk): continue
                s = a[kind]
                for m in re.finditer(rb'[^\x00]', chunk):
                    i = m.start(); v = chunk[i]
                    for b in range(8):
                        if v >> b & 1:
                            o = (lo - reg * 0x20000 + i) * 8 + b - off
                            if 0 <= o < size and ok(o): s.add(o)

    def result(self):
        out = {}
        for n, a in sorted(self.acc.items()):
            out[n] = dict(base=f'{a["base"]:08X}', size=a['size'],
                          **{k: ranges(a[k], 2 if k in ('x', 'sx') else 1) for k in KINDS},
                          edges=sorted(list(e) for e in a.get('in', ())))
        return out


def ranges(offs, step):
    out = []
    for o in sorted(offs):
        if out and o <= out[-1][1]: out[-1][1] = max(out[-1][1], o + step)
        else: out.append([o, o + step])
    return out


class Residency:
    """S3: which modules are resident (emu/sf3trace.py's Tracer.resident(): each file's first 32 bytes at its base, or
    two of three samples from inside), kept to the files the check classifies"""

    def __init__(self, h, image, keep):
        import sf3trace
        mods = [(n, b, d) for n, b, d in sf3trace.modules(image, 's3')]
        t = sf3trace.Tracer.__new__(sf3trace.Tracer)        # its residency logic on our host (no second core)
        t.h = h
        t.mods = {n: (b, len(d)) for n, b, d in mods}
        t.by_head, t.at_base = {}, {}
        for n, b, d in mods:
            t.by_head.setdefault((b, d[:sf3trace.HEAD]), []).append((n, d))
            probes = [o for o in (len(d) // 4 & ~3, len(d) // 2 & ~3, 3 * len(d) // 4 & ~3) if o + sf3trace.PROBE <= len(d)]
            t.at_base.setdefault(b, []).append((n, [(o, d[o:o + sf3trace.PROBE]) for o in probes]))
        t.bases = sorted({b for _, b, _ in mods})
        t.seen = {}
        self.t = t
        self.data = {n: (b, d) for n, b, d in mods}
        self.keep = keep

    def now(self):
        """(resident names kept, their heads equal to the files' or not): a change of either is a collection point"""
        res = tuple(n for n in self.t.resident() if self.keep(n))
        heads = tuple(self.t.h.read(self.data[n][0], 32) == self.data[n][1][:32] for n in res)
        return res, heads

    def files(self, res, skip=()):
        """the files marks are collected for over a window: the resident ones whose first 32 bytes are the file's (a
        module partly overwritten, as X013 by combat data, is left out while its head is; 1ST always counts)"""
        names, heads = res
        return [(n, self.data[n][0], self.data[n][1]) for n, ok in zip(names, heads)
                if (ok or n == '1ST.BIN') and n not in skip]


def module_names():
    import build_modules
    return {('1ST.BIN' if m == '1ST' else m + '.BIN') for m in build_modules.MODULES}


def s3_image():
    import x5lib
    return x5lib.DISCS['S3']


# ---- scenes -------------------------------------------------------------------------------------------------------
def scene_one(file, disc, frames, visit):
    import verify_cache, scene_lockstep, scene_states, lockstep
    from libretro_host import Host, PAD
    from sf3trace import blob_of
    if visit: import npc_visit
    s = verify_cache.setup(disc)
    orig = open(os.path.join(s['originals'], file), 'rb').read()
    rows = scene_states.scene_files() if disc == 'S3' else scene_states.disc_setup(disc)['rows']
    scene_lockstep.STATES = s['states']
    sts = scene_lockstep.states_of(file, rows, 'all')
    out = dict(disc=disc, file=file, states=[], files={})
    if sts:
        h = Host(core=READS_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
        h.load_game(s['cue'])
        mk = Marks(h)
        names = module_names()
        rz = Residency(h, s3_image(), lambda n: n in names or n == file) if disc == 'S3' else None
        probes = [o for o in (len(orig) // 4 & ~3, len(orig) // 2 & ~3, 3 * len(orig) // 4 & ~3) if o + 16 <= len(orig)]

        def resident():                                       # scene_cover.py's rule
            if h.read(BASE, 32) == orig[:32]: return True
            return sum(1 for o in probes if h.read(BASE + o, 16) == orig[o:o + 16]) >= 2

        def files_now(res, scene=True):
            """the modules as Residency.files() gives them, and the scene file while scene_cover.py's rule holds"""
            return (rz.files(res, skip=(file,)) if rz else []) + ([(file, BASE, orig)] if scene else [])

        for st in sts:
            h.load_state(blob_of(st))
            if not resident(): out['states'].append([os.path.basename(st), 0]); continue
            seed = h.read(lockstep.RNG_SEED, 4)
            mk.start()
            res = rz.now() if rz else ((), ())
            vs = npc_visit.Visit() if visit else None
            f = 0
            for f in range(frames):
                h.buttons = {PAD['B']} if f % 20 in range(10, 13) else set()
                if vs is not None: npc_visit.step(h, f, vs)
                if f % 30 == 0:
                    for cid in range(60):
                        r = 0x06033BE0 + 0xB0 * cid
                        if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                            h.write(r + 0x96, b'\x01')
                h.run(1)
                h.write(lockstep.RNG_SEED, seed)
                gone = f % 4 == 3 and not resident()
                now = rz.now() if rz else res
                if gone or now != res or f % FLUSH == FLUSH - 1:
                    mk.collect(files_now(res))                     # the line rule drops what another file put there
                    res = now
                if gone: break
            mk.collect(files_now(res, resident()))
            mk.stop()
            out['states'].append([os.path.basename(st), f + 1] + ([vs.summary()] if vs is not None else []))
        out['files'] = mk.result()
    d = os.path.join(s['build'], 'classify', 'trace_visit' if visit else 'trace')
    os.makedirs(d, exist_ok=True)
    json.dump(out, open(os.path.join(d, file + '.json'), 'w', encoding='utf-8', newline='\n'), separators=(',', ':'))
    sc = out['files'].get(file, {})
    n = sum(e - s_ for s_, e in sc.get('x', [])) // 2
    rd = sum(e - s_ for s_, e in sc.get('r', []))
    return f'{file:14s} {len(sts)} states, {n} instructions run, {rd} bytes read' if sts else f'{file:14s} no state'


# ---- real play and power-on (S3) ----------------------------------------------------------------------------------
def play_one(path, frames, boot):
    """one real-play state (sf3trace.py's pad input) or, path 'BOOT', a power-on run (bootstep.py --title --auto)"""
    from libretro_host import Host, PAD
    from sf3trace import blob_of
    from lockstep import GAME_FRAME
    image = s3_image()
    cue = os.path.splitext(image)[0] + '.cue'
    saves = tempfile.mkdtemp(dir=os.path.join(WORK, 'classify_scratch'))
    h = Host(core=READS_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'}, saves=saves)   # as the player's states
    h.load_game(cue)
    mk = Marks(h)
    names = module_names()
    rz = Residency(h, image, lambda n: n in names or (n.startswith('X1') and n.endswith('.BIN')))
    if path != 'BOOT': h.load_state(blob_of(path))
    mk.start()
    res = rz.now()
    n = boot if path == 'BOOT' else frames
    rnd = random.Random(os.path.basename(path))
    g, raw, stall = 0, None, 0
    plan = []
    for f in range(n):
        if path == 'BOOT':                            # bootstep.py --title --auto, in game frames
            h.buttons = {PAD['B']} if g % 20 in range(10, 13) else set()
            if g > 900 and g % 120 in range(60, 64): h.buttons = h.buttons | {PAD['START']}
            if f % 30 == 0:
                for cid in range(60):
                    r = 0x06033BE0 + 0xB0 * cid
                    if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                        h.write(r + 0x96, b'\x01')
        else:                                         # sf3trace.py's: a random button held 2-8 frames, 4-30 idle
            if not plan:
                btn = rnd.choice(['B', 'B', 'B', 'A', 'UP', 'DOWN', 'LEFT', 'RIGHT', 'START', 'WAIT'])
                hold, idle = rnd.randint(2, 8), rnd.randint(4, 30)
                plan = [set() if btn == 'WAIT' else {PAD[btn]}] * hold + [set()] * idle
            h.buttons = plan.pop(0)
        h.run(1)
        if path == 'BOOT':
            cur = h.r32(GAME_FRAME)
            d = 0 if raw is None else (cur - raw) & 0xFFFFFFFF
            raw = cur
            g += d if d <= 8 else 1
            stall = 0 if d else stall + 1
            if stall >= 8 and stall % 2 == 0: g += 1
        now = rz.now()
        if now != res or f % FLUSH == FLUSH - 1:
            mk.collect(rz.files(res)); res = now
    mk.collect(rz.files(res))
    mk.stop()
    out = dict(disc='S3', states=[[os.path.basename(path), n]], files=mk.result())
    d = os.path.join(WORK, 'decomp_build', 'S3', 'classify', 'play')
    os.makedirs(d, exist_ok=True)
    json.dump(out, open(os.path.join(d, re.sub(r'[^\w.]+', '_', os.path.basename(path)) + '.json'), 'w',
                        encoding='utf-8', newline='\n'), separators=(',', ':'))
    return f'{os.path.basename(path)}: {n} frames, {len(out["files"])} files marked'


# ---- the core's check: emulation unchanged --------------------------------------------------------------------------
OFFICIAL = build_paths.EMU['official_core']
VALIDATE = [  # (image, state, cart): an S1 real-play state (the patch's first check), an S3 field and an S3 battle load
    (os.path.join(WORK, '..', 'SF3Sync', 'Shining Force III (USA).cue'),
     os.path.join(WORK, '..', 'Emulators', 'Retroarch', 'states', 'Shining Force III (USA).state1'), 'Backup Memory'),
    (os.path.join(WORK, '..', 'SF3Sync', 'GS-9203_V1.001.cue'), os.path.join(WORK, 'runs', 'scenes', 'sc1_load.state'),
     'Extended RAM (4MB)'),
    (os.path.join(WORK, '..', 'SF3Sync', 'GS-9203_V1.001.cue'), os.path.join(WORK, 'runs', 'scenes', 'sc7_load.state'),
     'Extended RAM (4MB)')]


def validate_one(core, cue, state, cart, frames, out):
    """per-frame hashes of work RAM and the picture, the core traced with every flag (or not: the official core)"""
    import hashlib
    from libretro_host import Host, PAD
    from sf3trace import blob_of
    h = Host(core=core, options={'beetle_saturn_cart': cart})
    h.load_game(cue)
    h.load_state(blob_of(state))
    traced = core != OFFICIAL
    if traced:
        mk = Marks(h); h.lib.retro_sf3trace_reset(); h.lib.retro_sf3trace_set(FLAGS | 1 | 4)
        h.lib.retro_sf3trace_watch(0x0605E000, 1)
    L = h.lib
    L.retro_get_memory_data.restype = C.c_void_p; L.retro_get_memory_size.restype = C.c_size_t
    rnd, plan, lines = random.Random(os.path.basename(state)), [], []
    for f in range(frames):
        if not plan:
            btn = rnd.choice(['B', 'B', 'B', 'A', 'UP', 'DOWN', 'LEFT', 'RIGHT', 'START', 'WAIT'])
            plan = [set() if btn == 'WAIT' else {PAD[btn]}] * rnd.randint(2, 8) + [set()] * rnd.randint(4, 30)
        h.buttons = plan.pop(0)
        h.run(1)
        ram = C.string_at(L.retro_get_memory_data(2), L.retro_get_memory_size(2))
        lines.append(hashlib.sha1(ram).hexdigest()[:16] + ' ' + hashlib.sha1(h.frame[0] if h.frame else b'').hexdigest()[:16])
    stats = ''
    if traced:
        cov = C.string_at(L.retro_sf3trace_coverage(), 0x20000)
        scov = C.string_at(L.retro_sf3trace_slave_coverage(), 0x20000)
        rd = [C.string_at(L.retro_sf3trace_reads(k), 0x40000) for k in range(3)]
        bits = lambda b: sum(bin(x).count('1') for x in b)
        stats = (f'master instructions {bits(cov)}, slave instructions {bits(scov)}, bytes read: master {bits(rd[0])}, '
                 f'slave {bits(rd[1])}, DMA {bits(rd[2])}')
    open(out, 'w').write('\n'.join(lines) + '\n' + stats + '\n')


def validate(frames):
    ok = True
    for cue, state, cart in VALIDATE:
        outs = []
        for core in (OFFICIAL, READS_CORE):
            out = os.path.join(WORK, 'classify_scratch', f'validate_{os.path.basename(state)}_{os.path.basename(core)}.txt')
            r = subprocess.run([sys.executable, '-I', os.path.abspath(__file__), '--validate-worker', core, cue, state, cart,
                                str(frames), out], capture_output=True, text=True)
            if r.returncode: print('FAILED', core, state, r.stderr[-400:]); ok = False; break
            outs.append(open(out).read().splitlines())
        if len(outs) < 2: continue
        a, b = outs[0][:frames], outs[1][:frames]
        same = sum(x == y for x, y in zip(a, b))
        print(f'{os.path.basename(state)}: RAM and picture equal on {same}/{frames} frames; {outs[1][-1]}')
        ok &= same == frames
    print('emulation unchanged' if ok else 'DIFFERENCES')


def worker(argv):
    cmd = [sys.executable, '-I', os.path.abspath(__file__)] + argv
    r = subprocess.run(cmd, capture_output=True, text=True)
    return r.stdout.strip() or ('FAILED ' + ' '.join(argv) + ': ' + r.stderr.strip()[-400:])


def main():
    if sys.argv[1:2] == ['--scene-worker']:
        file, disc, frames, visit = sys.argv[2], sys.argv[3], int(sys.argv[4]), sys.argv[5] == '1'
        print(scene_one(file, disc, frames, visit)); return
    if sys.argv[1:2] == ['--play-worker']:
        print(play_one(sys.argv[2], int(sys.argv[3]), int(sys.argv[4]))); return
    if sys.argv[1:2] == ['--validate-worker']:
        validate_one(*sys.argv[2:6], int(sys.argv[6]), sys.argv[7]); return
    if sys.argv[1:2] == ['validate']:
        validate(int(sys.argv[2]) if len(sys.argv) > 2 else 600); return
    ap = argparse.ArgumentParser()
    ap.add_argument('what', choices=['scenes', 'play'])
    ap.add_argument('files', nargs='*')
    ap.add_argument('--disc', default='S3')
    ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--frames', type=int)
    ap.add_argument('--visit', action='store_true')
    ap.add_argument('--boot', type=int, default=12000)
    a = ap.parse_args()
    jobs = []
    if a.what == 'scenes':
        import verify_cache
        disc = a.disc.upper()
        s = verify_cache.setup(disc)
        allf = sorted(f for f in os.listdir(s['originals']) if f.startswith('X1') and f.endswith('.BIN'))
        files = [f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files] or \
                [f for f in allf if f[:-4] not in UNUSED[disc]
                 and not (a.visit and 'BTL' in f)]     # a battle never idles: --visit's input is the plain run's there
        jobs = [['--scene-worker', f, disc, str(a.frames or 3000), '1' if a.visit else '0'] for f in files]
    else:
        paths = sorted({p for pat in PLAY_STATES for p in glob.glob(pat) if re.search(r'\.state\d*$', p)})
        paths = [p for p in paths if not a.files or os.path.basename(p) in a.files]
        jobs = ([['--play-worker', 'BOOT', '0', str(a.boot)]] if a.boot and (not a.files or 'BOOT' in a.files) else []) \
            + [['--play-worker', p, str(a.frames or 1200), '0'] for p in paths]
    print(f'{len(jobs)} runs', flush=True)
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for r in ex.map(worker, jobs): print(r, flush=True)


if __name__ == '__main__':
    main()
