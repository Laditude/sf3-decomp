"""Cost of SCENE_REREAD_SKIP's checksums (scene-reread, 1 Dec 2026): run one of the project's emulator scripts on the profile core
(P:/sf3-toolchain/beetle-saturn-prof: a per-instruction cycle profile of both SH-2s, flag bit 7) and add up, frame by frame, the master's cycles in
address ranges (the functions of 1ST's relinked layout: s1st_load_job, s1st_load_cb), so that the checksum passes can be set against the
read they save.

    python -I emu/rr_cost.py OUT.json NAME=LO-HI[,NAME=LO-HI...] SCRIPT.py ARGS...        (LO, HI: hex addresses, HI exclusive)

OUT.json: {"clock_hz": ..., "vblank_cycles": ..., "ranges": {NAME: {"total": cycles, "frames": number of frames with cycles, "max": the most in one
frame, "top": [[frame, cycles], ...] the 12 biggest frames}}, "frames": run(1) calls, "scenes": the frames where the scene (game state +0x10) changed}.
The cycles are the core's own clock (memory waits, cache misses and bus stalls included); a V-blank is about 477,700 cycles = 16.68 ms."""
import sys, os, json, runpy, ctypes as C
from array import array

CORE = os.environ.get('SF3_PROF_CORE', 'P:/sf3-toolchain/beetle-saturn-prof/mednafen_saturn_prof_libretro.dll')
HERE = os.path.dirname(os.path.abspath(__file__))
GS = 0x0602A054
CLOCK_HZ = 28636360.0


def main():
    sys.path.insert(0, HERE)
    import libretro_host as LH
    outp = sys.argv[1]
    rngs = {}
    for part in sys.argv[2].split(','):
        n, r = part.split('=')
        lo, hi = (int(x, 16) for x in r.split('-'))
        rngs[n] = (lo, hi)
    script = os.path.abspath(sys.argv[3]); sys.argv = [script] + sys.argv[4:]
    st = dict(f=0, armed=False, scene=None, scenes=[], tot={n: 0 for n in rngs}, fr={n: 0 for n in rngs}, mx={n: 0 for n in rngs}, top={n: [] for n in rngs})
    N = 1 << 20
    hot = {}
    busy = []
    IDLE = ((0x06004070, 0x06004072), (0x0600A41E, 0x0600A42A))   # the master wait loops of this layout (the top addresses of a run: 1ST 0x06004070, 0x0600A41E-0x0600A428)
    buf = (C.c_uint32 * (3 * N))()
    _init = LH.Host.__init__

    def init(self, *a, **k):
        k.pop('core', None); a = a[1:] if a else a
        _init(self, CORE, *a, **k)
    LH.Host.__init__ = init
    _run = LH.Host.run

    def run(self, frames=1):
        if frames != 1: return _run(self, frames)
        L = self.lib
        if not st['armed']:
            L.retro_sf3prof_dump.restype = C.c_size_t
            L.retro_sf3trace_set.argtypes = [C.c_uint]
            L.retro_sf3trace_set(128)
            L.retro_sf3prof_dump(0, buf, N); L.retro_sf3prof_dump(1, buf, N)       # clear
            st['armed'] = True
        _run(self, 1)
        f = st['f']; st['f'] += 1
        n = L.retro_sf3prof_dump(0, buf, N)
        m = array('I', C.string_at(buf, 12 * n))
        L.retro_sf3prof_dump(1, buf, N)                                              # (the slave's profile dropped)
        sums = {k: 0 for k in rngs}
        fb = 0
        for i in range(0, len(m), 3):
            a = m[i]
            if 0x06004000 <= a < 0x06021000:
                hot[a] = hot.get(a, 0) + m[i + 1]
                if not any(lo <= a < hi for lo, hi in IDLE): fb += m[i + 1]
            for k, (lo, hi) in rngs.items():
                if lo <= a < hi: sums[k] += m[i + 1]
        busy.append(fb)
        for k, v in sums.items():
            if v:
                st['tot'][k] += v; st['fr'][k] += 1; st['mx'][k] = max(st['mx'][k], v)
                st['top'][k].append((f, v)); st['top'][k].sort(key=lambda x: -x[1]); del st['top'][k][12:]
        gs = self.r32(GS)
        sc = self.r16(gs + 0x10) if 0x06000000 <= gs < 0x06100000 else None
        if sc != st['scene']:
            st['scene'] = sc; st['scenes'].append((f, sc))
    LH.Host.run = run
    sys.path.insert(0, os.path.dirname(script))
    try:
        runpy.run_path(script, run_name='__main__')
    finally:
        json.dump(dict(clock_hz=CLOCK_HZ, vblank_cycles=477700, frames=st['f'], scenes=st['scenes'], hot_1st=sorted(hot.items(), key=lambda x: -x[1])[:80], busy_1st=busy,
                       ranges={k: dict(total=st['tot'][k], frames=st['fr'][k], max=st['mx'][k], top=st['top'][k]) for k in rngs}),
                  open(outp, 'w', encoding='utf-8'), indent=1)


if __name__ == '__main__':
    main()
