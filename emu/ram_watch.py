"""A RAM window under the tracing core's watch on an image of ours (22 Dec 2026, wfp3; after emu/split_tmp_watch.py, which
watches the S3 disc's states): every write into [lo, hi) logged (CPU, DMA, DSP: address, writer, pc) and every byte the master
SH-2, the slave or DMA read or ran there marked. For the waterfall's restart copy (decomp/include/split.h SPLIT_RST_ADDR,
0x06001640-0x06001C83: the slave SH-2's stack's depth below the second place's 1,600 bytes, above the depth 0x06001DC0 the
stack reached in emu/split_tmp_watch.py's runs).

    python -I emu/ram_watch.py legs OUT --cue IMAGE.cue [--cart none|4mb] [--lo 0x06001640] [--hi 0x06001C84]
                               [--battle STATE:FRAMES]... [--field STATE:FRAMES]... [--tag NAME]
    python -I emu/ram_watch.py wrap OUT [--lo ..] [--hi ..] --tag NAME -- SCRIPT.py ARGS...

legs: each STATE (a state of the image's own game) run in a fresh core (the tracing core's write-log build):
- --battle (SYNTHETIC driving, as emu/sync_run.py's battles): every 30 frames each force member on the field gets the AI
  flag (record +0x96), so the force acts by itself (moves, attacks, spells: their combat scenes, which the slave renders);
  confirm (Saturn A: the RetroPad's B) tapped every 20 frames for dialogue; the battle preparation screen (battle_prep.h's
  table 'BPRP' up before the fight) left with Start, then Saturn A (its question, as sav_make.py answers it);
- --field: confirm every 20 frames and a walk (Up, Right, Down, Left, 90 frames each in turn): talk, the town's actors.
wrap: SCRIPT (a driver that makes its own libretro_host.Host, such as the helpers' sav_load.py: a power-on, Gabriel's room's
Load; sav_make.py: the battle map's menu and its Save) run as __main__ with every Host it makes on the tracing core, the watch
started at the core's load_game and again at every load_state; the marks of each host reported when the script ends.
A report line per run: the writes in the window (the lowest address, the writers' pc), the reads, the runs. Appends to
OUT/ram_watch.txt; exit 0 when nothing wrote, read or ran in the window (1: something did; 2: a run failed to start)."""
import os, sys, argparse, runpy, ctypes as C
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(os.path.dirname(HERE), 'tools', 'text'), os.path.join(os.path.dirname(HERE), 'tools', 'disc')]
import libretro_host as LH
from libretro_host import PAD

WCORE = 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll'
FLAGS = 2 | 8 | 16 | 32 | 64          # coverage, master reads, slave coverage and reads, DMA reads, the write log (x018_ext_watch)
CHARS, PREP_TABLE, BPREP_PICKS, BPREP_LIVE, MSG = 0x06033BE0, 0x0607BF00, 0x060FC460, 0x424C, 0x06023B04
lines = []


def say(t):
    lines.append(t); print(t, flush=True)


def trace_init(L):
    L.retro_sf3trace_set.argtypes = [C.c_uint]
    L.retro_sf3trace_coverage.restype = C.c_void_p
    L.retro_sf3trace_slave_coverage.restype = C.c_void_p
    L.retro_sf3trace_reads.restype = C.c_void_p; L.retro_sf3trace_reads.argtypes = [C.c_uint]
    L.retro_sf3trace_writelog.restype = C.c_size_t
    L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
    L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]


class Watch:
    """the trace over [lo, hi) on one host's core"""
    def __init__(self, h, lo, hi):
        self.h, self.lo, self.hi, self.on, self.writes, self.frames = h, lo, hi, False, [], 0
        trace_init(h.lib)
        self.buf = (C.c_uint32 * (5 * (1 << 16)))()

    def start(self):
        L = self.h.lib
        L.retro_sf3trace_reset()
        L.retro_sf3trace_writelog_window(self.lo, self.hi)
        L.retro_sf3trace_set(FLAGS)
        L.retro_sf3trace_writelog(C.addressof(self.buf), 1 << 16, 1)
        self.on, self.writes = True, []

    def drain(self):
        n = self.h.lib.retro_sf3trace_writelog(C.addressof(self.buf), 1 << 16, 1)
        for i in range(min(n, 1 << 16)):
            self.writes.append(tuple(self.buf[5 * i:5 * i + 5]))

    def marks(self):
        L, lo, hi = self.h.lib, self.lo, self.hi
        cov = C.string_at(L.retro_sf3trace_coverage(), 0x10000)
        scov = C.string_at(L.retro_sf3trace_slave_coverage(), 0x10000)
        rd = {k: C.string_at(L.retro_sf3trace_reads(i), 0x20000) for i, k in enumerate(('master reads', 'slave reads', 'DMA reads', 'block-copy reads'))}
        out = {}
        for name, bm in (('master runs', cov), ('slave runs', scov)):
            out[name] = [a for a in range(lo, hi, 2) if bm[(a - 0x06000000) >> 4] >> (((a - 0x06000000) >> 1) & 7) & 1]
        for name, bm in rd.items():
            out[name] = [a for a in range(lo, hi) if bm[(a - 0x06000000) >> 3] >> ((a - 0x06000000) & 7) & 1]
        self.drain()
        out['writes'] = [w for w in self.writes if lo <= (w[2] | 0x06000000) < hi]
        return out

    def report(self, tag):
        m = self.marks()
        ws = m.pop('writes')
        low = min(((w[2] | 0x06000000) for w in ws), default=None)
        pcs = sorted({w[1] for w in ws})
        say(f'{tag}: {self.frames} frames watched; in {self.lo:08X}-{self.hi - 1:08X}: {len(ws)} writes'
            + (f' (the lowest {low:08X}; writers pc ' + ', '.join(f'{p:08X}' for p in pcs[:12])
               + '; first: ' + ', '.join(f'{w[2] | 0x06000000:08X} by {w[0] & 0xFF} pc {w[1]:08X}' for w in ws[:6]) + ')' if ws else '')
            + ''.join(f', {k} {len(v)}' + (f' ({v[0]:08X}-{v[-1]:08X})' if v else '') for k, v in m.items()))
        return not ws and not any(m.values())


class TraceHost(LH.Host):
    """a Host on the tracing core whose watch starts at load_game and at every load_state (wrap)"""
    made, lo, hi = [], 0, 0

    def __init__(self, *a, **k):
        k['core'] = WCORE
        if a: a = a[1:]
        super().__init__(*a, **k)
        self.watch = Watch(self, TraceHost.lo, TraceHost.hi)
        TraceHost.made.append(self)

    def load_game(self, path):
        r = super().load_game(path)
        self.watch.start()
        self._from = self.watch.frames
        return r

    def load_state(self, s):
        r = super().load_state(s)
        self.watch.start()
        self._from = self.watch.frames
        return r

    def run(self, frames=1):
        r = super().run(frames)
        self.watch.frames += frames
        if self.watch.on: self.watch.drain()
        if TraceHost.interval and self.watch.on and self.watch.frames - getattr(self, '_from', 0) >= TraceHost.interval:
            self.span()
        return r

    def span(self):
        """(--interval) the marks of the frames since the last span, as a timeline line when anything happened; the watch
        restarted (its write log, its read and run marks cleared)"""
        w, a = self.watch, getattr(self, '_from', 0)
        m = w.marks()
        ws = m.pop('writes')
        if ws or any(m.values()):
            TraceHost.hit = True
            pcs = sorted({x[1] for x in ws})
            say(f'  {TraceHost.tag} frames {a}-{w.frames}: {len(ws)} writes'
                + (' (pc ' + ', '.join(f'{p:08X}' for p in pcs[:8]) + ')' if ws else '')
                + ''.join(f', {k} {len(v)}' + (f' ({v[0]:08X}-{v[-1]:08X})' if v else '') for k, v in m.items() if v))
        self._from = w.frames
        w.start()

    def close(self):
        if not getattr(self, '_reported', False):
            self._reported = True
            TraceHost.ok &= self.watch.report(f'{TraceHost.tag} (host {TraceHost.made.index(self) + 1})')
        super().close()

    ok, tag, interval, hit = True, '', 0, False


def ai_force(h):
    for i in range(60):
        rec = CHARS + 0xB0 * i
        if h.read(rec, 1)[0] and h.read(rec + 0x99, 1)[0] and h.read(rec + 0x97, 1)[0] == 0:
            h.write(rec + 0x96, b'\x01')


def leg(cue, cart, state, frames, battle, lo, hi, out, tag):
    import tempfile, shutil
    sv = tempfile.mkdtemp(prefix='bram_')
    h = LH.Host(core=WCORE, options={'beetle_saturn_cart': {'none': 'None', '4mb': 'Extended RAM (4MB)'}[cart]}, saves=sv)
    h.load_game(cue)
    h.load_state(open(state, 'rb').read())
    h.run(2)
    w = Watch(h, lo, hi); w.start()
    walk = ('UP', 'RIGHT', 'DOWN', 'LEFT')
    prep_since, seen_live, msgs = None, False, set()
    for f in range(frames):
        b = ()
        if battle:
            if f % 30 == 0: ai_force(h)
            live = h.r16(BPREP_PICKS) == BPREP_LIVE
            seen_live = seen_live or live
            if h.read(PREP_TABLE, 4) == b'BPRP' and not live and not seen_live:
                if prep_since is None: prep_since = f; say(f'  {tag}: frame {f}: the battle preparation screen (Start, then Saturn A)')
                t_ = (f - prep_since) % 240
                b = ('START',) if t_ in range(100, 103) else ('B',) if t_ in range(170, 173) else ()
            else:
                prep_since = None
                if f % 20 in range(10, 13): b = ('B',)
        else:
            if f % 20 in range(10, 13): b = ('B',)
            else: b = (walk[(f // 90) % 4],)
        h.buttons = {PAD[x] for x in b}
        h.run(1); w.frames += 1
        w.drain()
        if f % 500 == 0:
            g = h.r32(0x0602A054)
            if 0x06000000 <= g < 0x06100000: msgs.add((h.r16(g + 0x10), h.r16(g + 0x12)))
    try: h.screenshot(os.path.join(out, f'{tag}.png'))
    except Exception: pass
    say(f'  {tag}: scenes passed (sampled every 500 frames): {sorted(msgs)}')
    ok = w.report(tag)
    h.close()
    shutil.rmtree(sv, ignore_errors=True)
    return ok


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'wrap':
        i = sys.argv.index('--')
        ap = argparse.ArgumentParser(); ap.add_argument('mode'); ap.add_argument('out')
        ap.add_argument('--lo', type=lambda x: int(x, 0), default=0x06001640)
        ap.add_argument('--hi', type=lambda x: int(x, 0), default=0x06001C84)
        ap.add_argument('--tag', required=True)
        ap.add_argument('--interval', type=int, default=0, help='a timeline: the marks every N frames (the frames of the '
                        'host since its load_game or load_state), each span with anything in it as a line')
        a = ap.parse_args(sys.argv[1:i])
        os.makedirs(a.out, exist_ok=True)
        TraceHost.lo, TraceHost.hi, TraceHost.tag, TraceHost.interval = a.lo, a.hi, a.tag, a.interval
        LH.Host = TraceHost
        LH.POKE_CORE = WCORE
        script = sys.argv[i + 1]
        say(f'# wrap {a.tag}: {" ".join(sys.argv[i + 1:])}; the window {a.lo:08X}-{a.hi - 1:08X}')
        sys.argv = sys.argv[i + 1:]
        sys.path.insert(0, os.path.dirname(os.path.abspath(script)))
        rc = 0
        try:
            runpy.run_path(script, run_name='__main__')
        except SystemExit as e:
            rc = e.code if isinstance(e.code, int) else (0 if e.code is None else 1)
        say(f'  {a.tag}: the script ended with {rc}')
        for h in TraceHost.made:
            if not getattr(h, '_reported', False):
                h._reported = True
                TraceHost.ok &= h.watch.report(f'{a.tag} (host {TraceHost.made.index(h) + 1})')
        if not TraceHost.made: say(f'{a.tag}: the script made no host'); TraceHost.ok = False
        if TraceHost.hit: TraceHost.ok = False
        say(f'{a.tag}: ' + ('PASS: nothing wrote, read or ran in the window' if TraceHost.ok else 'FAIL'))
        open(os.path.join(a.out, 'ram_watch.txt'), 'a', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
        sys.exit(0 if TraceHost.ok and rc == 0 else 1 if not TraceHost.ok else 2)
    ap = argparse.ArgumentParser()
    ap.add_argument('mode', choices=('legs',)); ap.add_argument('out')
    ap.add_argument('--cue', required=True)
    ap.add_argument('--cart', choices=('none', '4mb'), default='none')
    ap.add_argument('--lo', type=lambda x: int(x, 0), default=0x06001640)
    ap.add_argument('--hi', type=lambda x: int(x, 0), default=0x06001C84)
    ap.add_argument('--battle', action='append', default=[])
    ap.add_argument('--field', action='append', default=[])
    ap.add_argument('--tag', default='legs')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    say(f'# legs {a.tag}: {a.cue} ({a.cart} cartridge); the window {a.lo:08X}-{a.hi - 1:08X}')
    ok = True
    for kind, lst in (('battle', a.battle), ('field', a.field)):
        for k, sp in enumerate(lst):
            state, frames = sp.rsplit(':', 1)
            tag = f'{a.tag}_{kind}{k + 1}'
            if not os.path.isfile(state): say(f'{tag}: no state {state}'); ok = False; continue
            say(f'{tag}: {state}, {frames} frames' + (' (AI-led force, SYNTHETIC driving)' if kind == 'battle' else ' (confirm and a walk)'))
            ok &= leg(a.cue, a.cart, state, int(frames), kind == 'battle', a.lo, a.hi, a.out, tag)
    say(f'{a.tag}: ' + ('PASS: nothing wrote, read or ran in the window' if ok else 'FAIL'))
    open(os.path.join(a.out, 'ram_watch.txt'), 'a', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
