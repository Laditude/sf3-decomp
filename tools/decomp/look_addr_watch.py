"""Phase 5 look block: a write watch over long battle runs (the tracing core with the write log, tools/tracecore).

    python -I tools/decomp/look_addr_watch.py OUT.json CUE STATE... [--frames 6000] [--lo 0x060F5000] [--hi 0x060F9DA8]
                                              [--keep 0x060F6700,0x060F9DA8] [--cart "Extended RAM (4MB)"]
                                              [--spells "2:4,6:4,17:4;3:4,28:3,13:2"] [--hp-scale 4] [--manual] [--mash]

Each state is loaded and played `--frames` frames with confirm tapped every 20 frames; unless --manual, the units of
side 0 on the field (S3 records 0x06033BE0 + 0xB0 * id) get the AI flag, full MP and the next spell set every 30 frames and
the monsters' HP is multiplied (emu/autobattle.py's method), so the battle runs long, with spells and combat scenes.
The write log (flags bit 6) covers [lo, hi) every frame: every write by either SH-2, a DMA channel, the SCU's DMA or its
DSP. The result per state: the frames run, the combat scenes seen (X014's model-load state machine leaving 0), the
battle's end (X014 / X012 gone from RAM), and every distinct writer (who, instruction, size) with the lowest and highest
address it wrote and how often; `keep_hits` lists the writes into the --keep range (the candidate for the look block),
which is what must stay empty.
--mash: no AI hook (the original S1 / S2 engines keep their records elsewhere): random pad presses instead.
--scene N: first request scene N from a field state (combat_test.py's way) and play 600 frames before the watch.
"""
import os, sys, json, struct, random, ctypes as C
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [os.path.join(ROOT, 'emu')]
from libretro_host import Host, PAD
from beetle import rzip
import gzip

WRITES = 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll'
CHARS, REC, MONS = 0x06033BE0, 0xB0, 0x0602BAA0 + 0xB0 * 0x80
X014_BASE, X014_STATE, X012_BASE = 0x06088000, 0x0609A524, 0x06070000
MASH = [PAD['A'], PAD['A'], PAD['A'], PAD['B'], PAD['UP'], PAD['DOWN'], PAD['LEFT'], PAD['RIGHT'], PAD['L'], PAD['R']]
MAXREC = 1 << 18
WHO = {0: 'master', 1: 'slave', 2: 'sh2dma', 4: 'scudma', 5: 'dsp'}


def loadouts(spec):
    sets = []
    for s in filter(None, spec.split(';')):
        pairs = [tuple(int(x, 0) for x in p.split(':')) for p in s.split(',') if p]
        sets.append((pairs + [(0, 0)] * 3)[:3])
    return sets


class Watch:
    def __init__(self, cue, cart, lo, hi):
        self.h = Host(core=WRITES, options={'beetle_saturn_cart': cart})
        L = self.L = self.h.lib
        L.retro_sf3trace_writelog.restype = C.c_size_t
        L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
        L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]
        L.retro_sf3trace_set.argtypes = [C.c_uint]
        self.buf = (C.c_uint32 * (5 * MAXREC))()
        self.h.load_game(cue)
        self.lo, self.hi = lo, hi

    def drain(self, agg, keep, f):
        n = self.L.retro_sf3trace_writelog(C.addressof(self.buf), MAXREC, 1)
        if n >= MAXREC: agg['overflow'] = agg.get('overflow', 0) + 1
        b = self.buf
        for i in range(n):
            who, pc, addr, val, pr = b[5 * i:5 * i + 5]
            size, who = who >> 8, who & 0xFF
            key = f'{WHO.get(who, who)}:{pc:08X}:{size}'
            e = agg['w'].get(key)
            if e is None: agg['w'][key] = [addr, addr, 1, f, pr]
            else:
                if addr < e[0]: e[0] = addr
                if addr > e[1]: e[1] = addr
                e[2] += 1
            if keep and keep[0] <= addr + size and addr < keep[1]:
                if len(agg['keep']) < 200: agg['keep'].append([f, key, addr, val, pr])
                agg['keep_n'] += 1

    def play(self, path, frames, sets, hp_scale, keep, manual, shift, mash=False, scene=None):
        h, L = self.h, self.L
        d = open(path, 'rb').read()                       # RetroArch's compressed states (gzip, RZIP) too
        if d[:2] == bytes((0x1F, 0x8B)): d = gzip.decompress(d)
        if d[:6] == b'#RZIPv': d = rzip(d)
        h.load_state(d); h.run(1)
        if scene is not None:                              # a battle row requested from a field state (combat_test.py's go)
            gs = h.r32(0x0602A054)
            h.write(gs + 0x10, struct.pack('>HH', scene, 0)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
            for _ in range(600): h.buttons = {PAD['B']} if _ % 20 in range(10, 13) else set(); h.run(1)
        head14 = h.read(X014_BASE, 16)
        agg = dict(w={}, keep=[], keep_n=0)
        L.retro_sf3trace_set(64); L.retro_sf3trace_writelog_window(self.lo, self.hi)
        L.retro_sf3trace_writelog(C.addressof(self.buf), MAXREC, 1)
        given = {}
        if not manual and hp_scale > 1:
            for i in range(0x3C):
                r = MONS + REC * i
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] != 0:
                    mx = min(999, h.r16(r + 0x10) * hp_scale)
                    h.write(r + 0x10, struct.pack('>H', mx)); h.write(r + 0x82, struct.pack('>H', mx))
        combats = 0; in_c = False; ended = None; seen14 = False
        rnd = random.Random(shift); cur = set()
        for f in range(frames):
            if mash:                                       # native S1 / S2 battles: no AI hook, so random pad presses
                if f % 6 == 0: cur = {rnd.choice(MASH)} if rnd.random() < 0.7 else set()
                h.buttons = cur if f % 6 < 3 else set()
            else:
                h.buttons = {PAD['B']} if f % 20 in range(10, 13) else set()
            if not manual and f % 30 == 0:
                for cid in range(60):
                    r = CHARS + REC * cid
                    if not (h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82)): continue
                    if cid not in given and sets:
                        s = sets[(shift + len(given)) % len(sets)]; given[cid] = s
                        h.write(r + 0x24, bytes(b for p in s for b in p))
                    h.write(r + 0x96, b'\x01'); h.write(r + 0x84, h.read(r + 0x12, 1))
            h.run(1)
            self.drain(agg, keep, f)
            if f % 10 == 0:
                has14 = h.read(X014_BASE, 16) == head14
                seen14 |= has14
                st = h.r32(X014_STATE) if has14 else None
                c = st is not None and st != 0 and st < 0x01000000 and not st & 0xFFFF
                if c and not in_c: combats += 1
                in_c = c
                if seen14 and not has14 and ended is None: ended = f
        L.retro_sf3trace_set(0)
        return dict(frames=frames, combats=combats, x014_gone_at=ended, units_ai=len(given), keep_n=agg['keep_n'],
                    keep_hits=agg['keep'], overflow=agg.get('overflow', 0),
                    writers={k: dict(lo=f'{v[0]:08X}', hi=f'{v[1]:08X}', n=v[2], first=v[3], pr=f'{v[4]:08X}')
                             for k, v in sorted(agg['w'].items(), key=lambda kv: kv[1][0])})


def main():
    argv, opt = [], {'--frames': '6000', '--lo': '0x060F5000', '--hi': '0x060F9DA8', '--keep': '0x060F6700,0x060F9DA8',
                     '--cart': 'Extended RAM (4MB)', '--spells': '2:4,6:4,17:4;3:4,28:3,13:2;4:4,10:3,16:2;5:3,19:3,22:2',
                     '--hp-scale': '4', '--scene': ''}
    mash = '--mash' in sys.argv
    manual = '--manual' in sys.argv or mash
    it = iter(a for a in sys.argv[1:] if a not in ('--manual', '--mash'))
    for a in it:
        if a in opt: opt[a] = next(it)
        else: argv.append(a)
    out, cue, paths = argv[0], argv[1], argv[2:]
    keep = tuple(int(x, 0) for x in opt['--keep'].split(',')) if opt['--keep'] else None
    w = Watch(cue, opt['--cart'], int(opt['--lo'], 0), int(opt['--hi'], 0))
    sets = loadouts(opt['--spells'])
    res = json.load(open(out)) if os.path.exists(out) else {}
    for k, p in enumerate(paths):
        r = w.play(p, int(opt['--frames']), sets, int(opt['--hp-scale']), keep, manual, 3 * k, mash, int(opt['--scene'], 0) if opt['--scene'] else None)
        res[os.path.basename(p)] = r
        json.dump(res, open(out, 'w'), indent=1)
        print(os.path.basename(p), 'frames', r['frames'], 'combats', r['combats'], 'ai', r['units_ai'], 'x014 gone', r['x014_gone_at'],
              'keep writes', r['keep_n'], 'overflow', r['overflow'], flush=True)
        top = [(k_, v['hi']) for k_, v in r['writers'].items()]
        top.sort(key=lambda t: t[1]); print('   highest writers:', top[-3:], flush=True)


if __name__ == '__main__':
    main()
