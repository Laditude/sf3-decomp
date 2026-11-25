"""X018's extension (tools/decomp/relink_modules.py EXT: 0x0608AEC0-0x0608C000, past X018's file and BSS) is unused while
X018 is loaded: the S3 disc's own engine in the user's real-play states, the tracing core with every mark (x018room, 25 Nov
2026; OPEN_ISSUES O83).

    python -I emu/x018_ext_watch.py OUT [--states 12,22,4,6,15] [--debug 2,12,4] [--lo 0x0608AEC0] [--hi 0x0608E998]

The core (tools/tracecore: the write-watch build, which has every export) marks over [lo, hi), from the frame X018 is found
at 0x06088000 until the frame its bytes there change (the overlay it was loaded over loaded back): the master SH-2's and the
slave's executed instructions, the bytes either reads as data, the bytes DMA reads (SCU and both SH-2 controllers), the
master's block copies' reads, and every write (the write log: CPU, DMA, DSP). Nothing may be marked: the range holds X017's
or X014's bytes then, and whatever used them would meet X018's code once the extension holds some.
- --states (the retail way; the debug byte 0x06023A1E written 0: the user's session ran in debug mode): a field state (12,
  22: the user's states where the options open) Saturn B until Start (the options button, GS +0x110: X008 x008_field queues
  X018 over X017) opens X018; Down x3, Right, Left, Up x3, Saturn B (leave); X017 is loaded back. A battle state (4, 6, 15;
  5 and 9 reach no free cursor with this driver): confirm until a force member's move phase (config_page_play's rule),
  Saturn B (the free cursor, x007_map_look), Start (X018 over X014), Down x2, Up x2, Saturn B; the free cursor moved (Right
  x2, Left x2, 120 frames) and left with Saturn B (x007_map_look queues X014 and X015 back);
- --debug (the state's own debug byte, 1): Start opens X003's debug menu with X018 queued over X017 (the field) or X014
  (a battle's free cursor), its Flg (export 1) and Snd (export 2, a song) opened and left, the menu left.
Each state's cached GFS directory is pointed at the disc first (state_patch.gfs_dir_writes: the states were saved with an
older image, whose files sit elsewhere). The disc is the image the states were made on (x5lib TEST_DISC, S3: X018 there is
the original's byte for byte). Writes OUT/x018_ext_watch.txt; exit 0 when nothing is marked in any run."""
import os, sys, argparse, ctypes as C
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc')]
from libretro_host import Host, PAD
from paths import WORK
import x5lib, state_patch

CORE = 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll'
STATE_DIR = 'E:/RetroArch-Win64/states/Beetle Saturn'
FLAGS = 2 | 8 | 16 | 32 | 64          # coverage, master reads, slave coverage and reads, DMA reads, the write log
COPIERS = [(0x06011740, 0x06011878)]  # 1ST s1st_fb_copy (classify_trace.COPIERS): its reads go to reads(3)
BASE, OPTS, DEBUG = 0x06088000, 0x060895C8, 0x06023A1E
BATTLES = (4, 5, 6, 9, 15)
lines = []


def say(t):
    lines.append(t); print(t, flush=True)


class Run:
    def __init__(self, cue, state):
        self.h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
        self.h.load_game(cue)
        blob = state_patch.load_blob(state)
        self.h.load_state(state_patch.patch(blob, state_patch.gfs_dir_writes(blob, x5lib.track1(cue))[1]))
        L = self.L = self.h.lib
        L.retro_sf3trace_set.argtypes = [C.c_uint]
        L.retro_sf3trace_coverage.restype = C.c_void_p
        L.retro_sf3trace_slave_coverage.restype = C.c_void_p
        L.retro_sf3trace_reads.restype = C.c_void_p; L.retro_sf3trace_reads.argtypes = [C.c_uint]
        L.retro_sf3trace_copier.argtypes = [C.c_uint32, C.c_uint32, C.c_uint]
        L.retro_sf3trace_writelog.restype = C.c_size_t
        L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
        L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]
        for lo, hi in COPIERS: L.retro_sf3trace_copier(lo, hi, 1)
        self.buf = (C.c_uint32 * (5 * (1 << 16)))()
        self.writes = []
        self.frames = 0

    def run(self, n=1, b=()):
        for _ in range(n):
            self.h.buttons = {PAD[x] for x in b}
            self.h.run(1)
            self.frames += 1
            if self.on: self.drain()

    on = False

    def tap(self, b, wait=14):
        self.run(4, (b,)); self.run(wait)

    def drain(self):
        n = self.L.retro_sf3trace_writelog(C.addressof(self.buf), 1 << 16, 1)
        for i in range(min(n, 1 << 16)):
            self.writes.append(tuple(self.buf[5 * i:5 * i + 5]))

    def start(self, lo, hi):
        self.L.retro_sf3trace_reset()
        self.L.retro_sf3trace_writelog_window(lo, hi)
        self.L.retro_sf3trace_set(FLAGS)
        self.L.retro_sf3trace_writelog(C.addressof(self.buf), 1 << 16, 1)
        self.on, self.writes = True, []

    def marks(self, lo, hi):
        """{kind: [addresses marked in [lo, hi)]} and the writes logged there"""
        L = self.L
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
        self.L.retro_sf3trace_set(0); self.on = False
        return out

    def x018_up(self, x018):
        return self.h.read(OPTS, 64) == x018[OPTS - BASE:OPTS - BASE + 64] and self.x018_head(x018)

    def x018_head(self, x018):
        """X018's first export stub at 0x06088000 (a load back over it writes from the file's start: the window ends at its
        first sector)"""
        return self.h.read(BASE, 16) == x018[:16]

    def close(self):
        self.h.close()


def disc_file(cue, name):
    from iso import Iso
    iso = Iso(x5lib.track1(cue))
    f = {e['name']: e for e in iso.walk()}[name]
    return iso.read(f['lba'], f['size'])


def wait_for(r, cond, limit, b=()):
    for i in range(limit):
        if cond(): return i
        r.run(1, b)
    return None


def to_move_phase(r, limit=20000):
    """config_page_play.to_move_phase's rule: confirm tapped until a force member under the player's control shows its range"""
    still = 0
    for f in range(limit):
        g = r.h.r32(0x0602A054)
        i = r.h.r16(g + 0x2A)
        u = r.h.r16(g + 0x2C + 2 * i) if i < 64 else 0xFFFF
        if f % 10 == 0:
            mv = sum(1 for v in r.h.read(0x060B9000, 4096) if v == 1)
            rec = 0x06033BE0 + 0xB0 * u if u < 60 else 0
            win = any(r.h.r32(0x0603BEC0 + 56 * k + 4) for k in range(12))
            if f >= 300 and win and u < 60 and mv and not r.h.read(rec + 0x96, 1)[0] and r.h.read(rec + 0x97, 1)[0] in (0, 7):
                still += 10
                if still >= 60: return f
            else: still = 0
        r.run(1, ('B',) if (f % 20 in range(10, 13) and not (u < 60 and still)) else ())
    return None


def report(tag, m, frames, back):
    """BACK: the overlay loaded back's bytes from 0x06088000: its writes (GFS's CPU copy, fs_cpu_copy 0x0601D7D0, of
    those bytes) end the window and are not marks"""
    ws = m.get('writes', [])
    reload = [w for w in ws if 0x0601D7D0 <= w[1] < 0x0601D810 and back[(w[2] | 0x06000000) - BASE:(w[2] | 0x06000000) - BASE + 4]
              == w[3].to_bytes(4, 'big')]
    m['writes'] = [w for w in ws if w not in reload]
    if reload: say(f'{tag}: {len(reload)} writes of the overlay loaded back at the window\'s end (fs_cpu_copy, its bytes)')
    bad = {k: v for k, v in m.items() if v}
    say(f'{tag}: {frames} frames with X018 loaded; ' + ('nothing marked in the range' if not bad else
        'MARKED: ' + '; '.join(f'{k} {len(v)} ({", ".join(f"{a:08X}" if isinstance(a, int) else "w " + f"{a[2] | 0x06000000:08X} by {a[0] & 0xFF} pc {a[1]:08X}" for a in v[:6])})' for k, v in bad.items())))
    return not bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--states', default='12,22,4,6,15')
    ap.add_argument('--lo', type=lambda x: int(x, 0), default=0x0608AEC0)
    ap.add_argument('--hi', type=lambda x: int(x, 0), default=0x0608E998)
    ap.add_argument('--debug', default='2,12,4', help='states for the debug menu run (their own debug byte); "" none')
    ap.add_argument('--state-dir', default=STATE_DIR)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    cue = x5lib.cue(x5lib.TEST_DISC)
    x018 = open(os.path.join(WORK, 'S3', 'X018.BIN'), 'rb').read()
    say(f'disc {cue}; the range {a.lo:08X}-{a.hi:08X} ({a.hi - a.lo} bytes); X018 {len(x018)} bytes, its file and BSS to 0608AEC0')
    ok = True
    runs = [(int(n), False) for n in a.states.split(',') if n.strip()] + [(int(n), True) for n in a.debug.split(',') if n.strip()]
    for n, dbg in runs:
        tag = f'state {n}' + (' debug menu' if dbg else '')
        state = os.path.join(a.state_dir, f'GS-9203_V1.001.state{n}')
        if not os.path.isfile(state): say(f'{tag}: no state {state}'); ok = False; continue
        r = Run(cue, state)
        r.run(30)
        battle = n in BATTLES
        if battle:
            f = to_move_phase(r)
            if f is None: say(f'{tag}: no move phase'); ok = False; r.close(); continue
            r.tap('A', 30)                                     # Saturn B: the free cursor
        r.h.write(DEBUG, b'\x01' if dbg else b'\x00')
        up = None
        for _ in range(10):                                    # (a state in a talk or a menu: Saturn B closes it first)
            r.run(4, ('START',))
            up = wait_for(r, lambda: r.x018_up(x018), 300)
            if up is not None: break
            r.tap('A', 30); r.tap('A', 30)
        if up is None:
            say(f'{tag}: X018 never loaded'); r.h.screenshot(os.path.join(a.out, f's{n}{"d" if dbg else ""}_no_x018.png')); ok = False; r.close(); continue
        r.start(a.lo, a.hi)
        t0 = r.frames
        r.run(90)
        r.h.screenshot(os.path.join(a.out, f's{n}{"d" if dbg else ""}_x018.png'))
        if dbg:                                                # the debug menu: Flg (row 1), leave; Snd (row 6), play, leave
            r.tap('DOWN'); r.tap('B', 60)
            r.h.screenshot(os.path.join(a.out, f's{n}d_flg.png'))
            r.tap('A', 60)
            for _ in range(5): r.tap('DOWN')
            r.tap('B', 60); r.tap('B', 120)
            r.h.screenshot(os.path.join(a.out, f's{n}d_snd.png'))
            r.tap('A', 60); r.tap('A', 60)
        else:
            for b in ('DOWN', 'DOWN', 'DOWN', 'RIGHT', 'LEFT', 'UP', 'UP', 'UP') if not battle else ('DOWN', 'DOWN', 'UP', 'UP'):
                r.tap(b)
            r.tap('A', 60)                                     # Saturn B: the options left
        if battle:
            for b in ('RIGHT', 'RIGHT', 'LEFT', 'LEFT'): r.tap(b, 20)
            r.run(120)
            r.tap('A', 30)                                     # Saturn B: the free cursor left
        gone = wait_for(r, lambda: not r.x018_head(x018), 3000)
        m = r.marks(a.lo, a.hi)
        if gone is None: say(f'{tag}: X018 still loaded after 3,000 frames (the window ends here)')
        ok &= report(tag, m, r.frames - t0, disc_file(cue, 'X014.BIN' if battle else 'X017.BIN'))
        r.h.screenshot(os.path.join(a.out, f's{n}{"d" if dbg else ""}_after.png'))
        r.close()
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'x018_ext_watch.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
