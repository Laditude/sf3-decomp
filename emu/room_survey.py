"""Room survey (room1, 8 Dec 2026): where more module room could come from. Two measurements on the write-watch core, S3's
original-engine states (the user's real-play states) on the S3 disc; no engine change.

    python -I emu/room_survey.py watch OUT.json STATE... [--frames N] [--seeds K] [--bias menu|plain]
    python -I emu/room_survey.py phases OUT.json STATE... [--frames N] [--seeds K]
    python -I emu/room_survey.py merge OUT.json IN.json...
    python -I emu/room_survey.py report IN.json            (text for the handover)

watch: what lives after an overlay's file while it is loaded. Every frame the overlays at the shared load addresses
(0x06068000, 0x06070000, 0x06078000, 0x06080000, 0x06088000, 0x060A0000) are identified by their first 32 bytes (sf3trace's
rule); each stretch of frames with the same set is an interval. For each overlay NAME at BASE the marks of the intervals it
was loaded in are added, over its watch range [BASE + file size, the next region's start): the instructions either SH-2
ran, the bytes either SH-2 and both DMAs read as data, and every write (CPU, DMA, DSP; the write log, drained every frame).
Writes by 1ST's GFS copy (fs_cpu_copy 0x0601D7D0-0x0601D810) are a load's own and counted apart ('load writes'). A byte that
is marked is in use while that overlay is loaded; the first marked byte after the file's end bounds how far it could grow
without moving anything; unmarked runs are free in that context. The pad is a seeded random sequence like sf3trace's
(--bias menu presses the confirm button more, so menus go deeper).

phases: which functions run when. Every frame the call targets (BSR/BSRF/JSR; JMP too, flagged) the master SH-2 made are
filed by the resident module and offset; the frame is classed combat (a call into X015, which only a combat scene makes),
else battle (X007 resident), else field (X008), else other; and steady (the resident set unchanged for 90 frames or more)
or not. Per (module, offset): the frames it ran in per class, steady or not, the episodes (runs of consecutive frames) and
its calls. A function that never runs in a steady field or combat frame is a candidate for a rarely loaded block.
"""
import os, sys, json, random, argparse, ctypes as C
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc'), os.path.join(ROOT, 'tools', 'sh2')]
from libretro_host import Host, PAD

CORE = os.environ.get('SF3_WRITES_CORE', 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll')
BASES = (0x06068000, 0x06070000, 0x06078000, 0x06080000, 0x06088000, 0x060A0000)
LIMIT = {0x06068000: 0x06078000, 0x06070000: 0x06080000, 0x06078000: 0x06088000, 0x06080000: 0x06088000,
         0x06088000: 0x060A0000, 0x060A0000: 0x060B4000}
WIN = (0x06068000, 0x060B4000)                     # the write log's window
HEAD = 32
LOAD_PC = (0x0601D7D0, 0x0601D810)                 # 1ST fs_cpu_copy: a file's bytes copied in
STATE_DIR = 'E:/RetroArch-Win64/states/Beetle Saturn'
CART = {'beetle_saturn_cart': 'Extended RAM (4MB)'}


def say(*a): print(*a, flush=True)


class Resident:
    """which module of BASES sits at each base (sf3trace's head rule; identical heads: the longest match decides)"""
    def __init__(self, mods):
        self.by_head, self.size = {}, {}
        for n, b, d in mods:
            if n.startswith('X0'):
                self.by_head.setdefault((b, d[:HEAD]), []).append((n[:-4], d)); self.size[n[:-4]] = len(d)
        self.bases = sorted({b for b, _ in self.by_head})
        self.seen = {}

    def at(self, h):
        out = {}
        for b in self.bases:
            try: head = h.read(b, HEAD)
            except ValueError: continue
            hit = self.seen.get(b)
            if hit and hit[0] == head:
                name = hit[1]
            else:
                c = self.by_head.get((b, head)); name = None
                if c:
                    if len(c) > 1:
                        ram = h.read(b, 0x400)
                        c = sorted(c, key=lambda nd: -next((i for i in range(min(len(nd[1]), 0x400)) if nd[1][i] != ram[i]), 0x400))
                    name = c[0][0]
                self.seen[b] = (head, name)
            if name: out[b] = name
        return out


class Core:
    def __init__(self, cue, flags):
        self.h = Host(core=CORE, options=CART)
        self.h.load_game(cue)
        L = self.L = self.h.lib
        L.retro_sf3trace_set.argtypes = [C.c_uint]
        L.retro_sf3trace_coverage.restype = C.c_void_p
        L.retro_sf3trace_slave_coverage.restype = C.c_void_p
        L.retro_sf3trace_reads.restype = C.c_void_p; L.retro_sf3trace_reads.argtypes = [C.c_uint]
        L.retro_sf3trace_copier.argtypes = [C.c_uint32, C.c_uint32, C.c_uint]
        L.retro_sf3trace_writelog.restype = C.c_size_t
        L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
        L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]
        L.retro_sf3trace_edges.restype = C.c_size_t
        L.retro_sf3trace_copier(0x06011740, 0x06011878, 1)          # 1ST s1st_fb_copy
        self.flags = flags
        self.buf = (C.c_uint32 * (5 * (1 << 16)))()

    def arm(self):
        L = self.L
        L.retro_sf3trace_reset(); L.retro_sf3trace_writelog_window(*WIN); L.retro_sf3trace_set(self.flags)
        L.retro_sf3trace_writelog(C.addressof(self.buf), 1 << 16, 1)

    def drain(self):
        n = self.L.retro_sf3trace_writelog(C.addressof(self.buf), 1 << 16, 1)
        b = self.buf
        return [tuple(b[5 * i:5 * i + 5]) for i in range(min(n, 1 << 16))]

    def marks(self, lo, hi):
        """{kind: set of addresses in [lo, hi)} from the marks since the last reset"""
        L = self.L
        cov = C.string_at(L.retro_sf3trace_coverage(), 0x10000)
        scov = C.string_at(L.retro_sf3trace_slave_coverage(), 0x10000)
        rd = [C.string_at(L.retro_sf3trace_reads(i), 0x20000) for i in range(4)]
        out = {}
        for name, bm in (('master runs', cov), ('slave runs', scov)):
            out[name] = {a for a in range(lo, hi, 2) if bm[(a - 0x06000000) >> 4] >> (((a - 0x06000000) >> 1) & 7) & 1}
        for name, bm in zip(('master reads', 'slave reads', 'DMA reads', 'block-copy reads'), rd):
            out[name] = {a for a in range(lo, hi) if bm[(a - 0x06000000) >> 3] >> ((a - 0x06000000) & 7) & 1}
        return out


def runs(addrs, gap=1):
    out = []
    for a in sorted(addrs):
        if out and a - out[-1][1] <= gap: out[-1][1] = a
        else: out.append([a, a])
    return out


class Pad:
    def __init__(self, seed, bias):
        self.rnd = random.Random(seed)
        self.choices = (['B'] * 6 + ['A'] * 2 if bias == 'menu' else ['B'] * 3 + ['A']) + ['UP', 'DOWN', 'LEFT', 'RIGHT', 'START', 'WAIT']
        self.left, self.btn = 0, None

    def next(self):
        if self.left <= 0:
            btn = self.rnd.choice(self.choices)
            self.hold = self.rnd.randint(2, 8); self.left = self.hold + self.rnd.randint(4, 30); self.btn = btn
            self.t = 0
        self.t = getattr(self, 't', 0)
        pressed = set() if self.btn == 'WAIT' or self.t >= self.hold else {PAD[self.btn]}
        self.t += 1; self.left -= 1
        return pressed


CHARS, CHAR_REC = 0x06033BE0, 0xB0


def ai_poke(h):
    """autobattle.py's rule (SYNTHETIC: the player's side AI-led): each character on the field gets the AI flag (+0x96) and full MP"""
    for cid in range(60):
        r = CHARS + CHAR_REC * cid
        if not (h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82)): continue
        h.write(r + 0x96, b''); h.write(r + 0x84, h.read(r + 0x12, 1))


def pad_for(args, pad, f, h):
    if args.ai:
        if f % 30 == 0: ai_poke(h)
        return {PAD['B']} if f % 20 in range(10, 13) else set()
    return pad.next()


def load(core, state):
    import state_patch, x5lib
    if state == 'boot':                                  # power-on: the game as it starts (the core's fresh state)
        return                                           # (only as the first and only run of the process: the core starts fresh)
    blob = state_patch.load_blob(state)
    core.h.load_state(state_patch.patch(blob, state_patch.gfs_dir_writes(blob, x5lib.track1(CUE))[1]))


CUE = None


def setup():
    global CUE
    import x5lib, sf3trace
    CUE = x5lib.cue(x5lib.TEST_DISC)
    return sf3trace.modules(x5lib.track1(CUE), 's3')


def new_key(): return dict(frames=0, intervals=0, states=[], lo=0, hi=0, size=0,
                          marks={}, writes={}, load_writes=0, load_pcs={})


def watch(args):
    mods = setup(); res = Resident(mods)
    core = Core(CUE, 2 | 8 | 16 | 32 | 64)
    agg = {}
    for state in args.states:
        for seed in range(args.seeds):
            load(core, state)
            core.h.run(3)
            pad = Pad(os.path.basename(state) + '#%d' % seed, args.bias)
            core.arm(); cur = res.at(core.h); t0 = 0; writes = []; tag = os.path.basename(state) + ('#%d' % seed if seed else '')
            f = 0

            def close(f):
                nonlocal writes, t0
                ws = writes; writes = []
                if f - t0 <= 0: core.L.retro_sf3trace_reset(); return
                for b, name in cur.items():
                    if b not in LIMIT: continue
                    size = res.size[name]; lo, hi = b + size, LIMIT[b]
                    if lo >= hi: continue
                    k = agg.setdefault('%08X %s' % (b, name), new_key())
                    k.update(lo=lo, hi=hi, size=size)
                    k['frames'] += f - t0; k['intervals'] += 1
                    if tag not in k['states']: k['states'].append(tag)
                    others = [(b2, b2 + res.size[n2]) for b2, n2 in cur.items() if b2 != b]    # co-resident modules' own files: theirs, not this tail's
                    inside = lambda a: any(x <= a < y for x, y in others)
                    k.setdefault('masked', set()).update(others)
                    for kind, s in core.marks(lo, hi).items():
                        m = k['marks'].setdefault(kind, set()); m |= {a for a in s if not inside(a)}
                    for who, pc, a, v, _ in ws:
                        a |= 0x06000000
                        if not (lo <= a < hi) or inside(a): continue
                        if LOAD_PC[0] <= pc < LOAD_PC[1]:
                            k['load_writes'] += 1; k['load_pcs'][pc] = k['load_pcs'].get(pc, 0) + 1
                        else:
                            w = k['writes'].setdefault(a, [pc, 0]); w[1] += 1
                core.L.retro_sf3trace_reset(); t0 = f

            while f < args.frames:
                core.h.buttons = pad_for(args, pad, f, core.h)
                core.h.run(1); f += 1
                writes += core.drain()
                now = res.at(core.h)
                if now != cur:
                    close(f); cur = now
            close(f)
            say(f'{tag}: {f} frames; overlays seen: ' + ', '.join(sorted(k for k in agg if tag in agg[k]['states'])))
    out = {}
    for key, k in agg.items():
        out[key] = dict(k, masked=sorted(k.get('masked', ())), marks={kind: sorted(s) for kind, s in k['marks'].items()},
                        writes={'%08X' % a: v for a, v in sorted(k['writes'].items())},
                        load_pcs={'%08X' % a: v for a, v in k['load_pcs'].items()})
    json.dump(dict(mode='watch', frames=args.frames, seeds=args.seeds, bias=args.bias, overlays=out),
              open(args.out, 'w', encoding='utf-8', newline='\n'))
    say('wrote', args.out)


def phases(args):
    import sf3trace
    mods = setup(); res = Resident(mods)
    allm = {n: (b, len(d)) for n, b, d in mods if n.startswith('X0') or n == '1ST.BIN'}
    core = Core(CUE, 1)
    stat = {}; meta = dict(states=[], class_frames={})
    for state in args.states:
        for seed in range(args.seeds):
            load(core, state)
            core.h.run(3)
            pad = Pad(os.path.basename(state) + '#%d' % seed, 'menu' if args.bias == 'menu' else 'plain')
            core.L.retro_sf3trace_reset(); core.L.retro_sf3trace_set(1)
            cur = res.at(core.h); age = 0; prev = set()
            tag = os.path.basename(state) + ('#%d' % seed if seed else '')
            meta['states'].append(tag)
            for f in range(args.frames):
                core.h.buttons = pad_for(args, pad, f, core.h)
                core.h.run(1)
                now = res.at(core.h)
                if now != cur: cur, age = now, 0
                else: age += 1
                n = core.L.retro_sf3trace_edges(None, 0)
                ents = {}
                if n:
                    buf = (C.c_uint32 * (4 * n))(); core.L.retro_sf3trace_edges(buf, n)
                    for i in range(n):
                        s, t, kd, c = buf[4 * i:4 * i + 4]
                        if kd > 3: continue
                        a = t & 0x1FFFFFFF | 0x06000000 if (t & 0x1FFFFFFF) >= 0x06000000 else t & 0x1FFFFFFF
                        ents[(a, kd == 3)] = ents.get((a, kd == 3), 0) + c
                core.L.retro_sf3trace_reset()
                names = set(cur.values())
                modname = lambda a: ('1ST', a - 0x06004000) if 0x06004000 <= a < 0x06004000 + 124272 else next(
                    ((nm, a - b) for b, nm in cur.items() if b <= a < b + res.size[nm]), None)
                keyed = {}
                for (a, j), c in ents.items():
                    m = modname(a)
                    if m: keyed[(m[0], m[1], j)] = keyed.get((m[0], m[1], j), 0) + c
                cls = 'combat' if any(k[0] == 'X015' for k in keyed) else 'battle' if 'X007' in names else 'field' if 'X008' in names else 'other'
                steady = age >= 90
                cf = meta['class_frames']; ck = cls + ('-steady' if steady else '-moving'); cf[ck] = cf.get(ck, 0) + 1
                for k, c in keyed.items():
                    s = stat.setdefault('%s %X %d' % (k[0], k[1], k[2]), dict(calls=0, frames={}, episodes=0))
                    s['calls'] += c; s['frames'][ck] = s['frames'].get(ck, 0) + 1
                    if k not in prev: s['episodes'] += 1
                prev = set(keyed)
            say(f'{tag}: {args.frames} frames')
    json.dump(dict(mode='phases', meta=meta, entries=stat), open(args.out, 'w', encoding='utf-8', newline='\n'))
    say('wrote', args.out)


def merge(args):
    acc = None
    for p in args.ins:
        d = json.load(open(p, encoding='utf-8'))
        if acc is None: acc = d; continue
        if d['mode'] == 'phases':
            acc['meta']['states'] += d['meta']['states']
            for k, v in d['meta']['class_frames'].items(): acc['meta']['class_frames'][k] = acc['meta']['class_frames'].get(k, 0) + v
            for key, s in d['entries'].items():
                a = acc['entries'].setdefault(key, dict(calls=0, frames={}, episodes=0))
                a['calls'] += s['calls']; a['episodes'] += s['episodes']
                for k, v in s['frames'].items(): a['frames'][k] = a['frames'].get(k, 0) + v
        else:
            for key, k in d['overlays'].items():
                a = acc['overlays'].setdefault(key, k)
                if a is k: continue
                a['frames'] += k['frames']; a['intervals'] += k['intervals']; a['states'] += [s for s in k['states'] if s not in a['states']]
                for kind, s in k['marks'].items(): a['marks'][kind] = sorted(set(a['marks'].get(kind, [])) | set(s))
                for ad, v in k['writes'].items():
                    w = a['writes'].setdefault(ad, [v[0], 0]); w[1] += v[1]
                a['load_writes'] += k['load_writes']
                a['masked'] = sorted({tuple(m) for m in a.get('masked', [])} | {tuple(m) for m in k.get('masked', [])})
    json.dump(acc, open(args.out, 'w', encoding='utf-8', newline='\n'))
    say('merged', len(args.ins), '->', args.out)


def report(args):
    d = json.load(open(args.ins[0], encoding='utf-8'))
    if d['mode'] == 'watch':
        for key, k in sorted(d['overlays'].items()):
            lo, hi = k['lo'], k['hi']
            marked = set()
            for s in k['marks'].values(): marked |= set(s)
            marked |= {int(a, 16) for a in k['writes']}
            first = min(marked) if marked else None
            for x, y in k.get('masked', []): marked |= set(range(max(x, lo), min(y, hi)))      # co-resident modules' files: occupied
            print(f'{key}: file {k["size"]} B, loaded {k["frames"]} frames in {k["intervals"]} intervals ({len(k["states"])} runs); range {lo:08X}-{hi:08X}')
            print(f'   load writes (GFS copy) {k["load_writes"]}; first marked byte ' + (f'{first:08X} (+{first - lo} past the file)' if first else 'none: the whole range is clear'))
            for kind, s in k['marks'].items():
                if s: print(f'   {kind}: {len(s)} bytes, runs ' + ' '.join(f'{a:08X}-{b:08X}' for a, b in runs(s, 4)[:8]))
            if k['writes']:
                ws = sorted(k['writes'].items())
                print('   writes (non-load): ' + ' '.join(f'{a}(pc {v[0]:08X} x{v[1]})' for a, v in ws[:10]) + (' ...' if len(ws) > 10 else ''))
            clear = [(a, b) for a, b in free_runs(marked, lo, hi) if b - a >= 256]
            print('   unmarked runs >= 256 B: ' + ', '.join(f'{a:08X}-{b:08X} ({b - a})' for a, b in clear[:8]))
    else:
        phase_report(d, args)


SIZES = {'1ST': (0x06004000, '1ST'), 'X002': (0x0602A000, 'X002'), 'X003': (0x06036800, 'X003'), 'X012': (0x06070000, 'X012'),
         'X013': (0x06080000, 'X013'), 'X014': (0x06088000, 'X014'), 'X015': (0x0609D800, 'X015')}


def functions(unit):
    """{original address: (C name, original size, C size)} of a unit: its decomp's ORIG(addr) functions (names) and
    tools/builder/data/codespace.json's measured sizes"""
    import re, glob
    names = {}
    pat = os.path.join(ROOT, 'decomp', 's3', '1st*.c' if unit == '1ST' else unit.lower() + '.c')
    for p in glob.glob(pat):
        for ln in open(p, encoding='utf-8', errors='replace'):
            m = re.match(r'\s*ORIG\((0x[0-9A-Fa-f]+)\)[^(]*?\b(\w+)\s*\(', ln)
            if m: names[int(m.group(1), 16)] = m.group(2)
    rec = json.load(open(os.path.join(ROOT, 'tools', 'builder', 'data', 'codespace.json'), encoding='utf-8'))['units'][unit]
    return {a: (names.get(a, '?'), so, sc) for a, so, sc in rec['funcs']}


def phase_report(d, args):
    cf = d['meta']['class_frames']
    print('frames by class: ' + ', '.join(f'{k} {v}' for k, v in sorted(cf.items())) + f'; runs {len(d["meta"]["states"])}')
    seen = {}
    for key, s in d['entries'].items():
        mod, off, j = key.split(); seen.setdefault(mod, {})[int(off, 16)] = (s, j)
    hotc = ('field-steady', 'field-moving', 'combat-steady', 'combat-moving')
    for unit in ('1ST', 'X002', 'X003', 'X012', 'X013', 'X014'):
        base = SIZES[unit][0]; fs = functions(unit)
        tot = {'n': 0, 'b': 0}; groups = {}
        for a, (nm, so, sc) in sorted(fs.items()):
            hit = seen.get(unit, {}).get(a - base)
            if hit is None: g = 'not called in this run'
            else:
                fr = hit[0]['frames']
                hot = sum(v for k, v in fr.items() if k in hotc); bat = sum(v for k, v in fr.items() if k.startswith('battle'))
                oth = sum(v for k, v in fr.items() if k.startswith('other'))
                g = ('hot (a field or combat frame)' if hot else 'battle map / other frames only')
            x = groups.setdefault(g, {'n': 0, 'b': 0, 'items': []}); x['n'] += 1; x['b'] += sc; x['items'].append((a, nm, sc, hit))
            tot['n'] += 1; tot['b'] += sc
        print(f'{unit}: {tot["n"]} functions, {tot["b"]} C bytes')
        for g, x in sorted(groups.items()):
            print(f'   {g}: {x["n"]} functions, {x["b"]} bytes')
            if g != 'hot (a field or combat frame)' and getattr(args, 'list', False):
                for a, nm, sc, hit in sorted(x['items'], key=lambda t: -t[2])[:40]:
                    print(f'      {a:08X} {nm} {sc} B' + (f' frames {hit[0]["frames"]} episodes {hit[0]["episodes"]}' if hit else ''))


def free_runs(marked, lo, hi):
    out, cur = [], lo
    for a in sorted(marked):
        if a > cur: out.append((cur, a))
        cur = max(cur, a + 1)
    if cur < hi: out.append((cur, hi))
    return out


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    for n in ('watch', 'phases'):
        p = sub.add_parser(n); p.add_argument('out'); p.add_argument('states', nargs='+')
        p.add_argument('--frames', type=int, default=3000); p.add_argument('--seeds', type=int, default=1)
        p.add_argument('--bias', default='menu'); p.add_argument('--ai', action='store_true', help='battle states: the player side AI-led (autobattle rule; SYNTHETIC)')
    p = sub.add_parser('merge'); p.add_argument('out'); p.add_argument('ins', nargs='+')
    p = sub.add_parser('report'); p.add_argument('ins', nargs=1); p.add_argument('--list', action='store_true')
    a = ap.parse_args()
    {'watch': watch, 'phases': phases, 'merge': merge, 'report': report}[a.cmd](a)


if __name__ == '__main__':
    main()
