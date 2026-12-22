"""Range watch (scene-reread, 1 Dec 2026): run one of the project's emulator scripts on the tracing core with every mark, and at the end
report what touched a work-RAM range: the master's and the slave's data reads, the SCU / SH-2 DMA reads, and every write (CPU, DMA, DSP).
A free-space claim for a range must hold for its readers as well as its writers.

    python -I emu/range_watch.py OUT.txt LO HI [--from=N] SCRIPT.py ARGS...   (LO, HI: addresses in 0x06000000-0x060FFFFF, HI exclusive;
                                                                          --from: the marks and the log start over at run call N, so that the boot is left out)

The marks accumulate from the reset; the write log is drained every frame (window LO-HI). OUT.txt: one line per kind with the addresses
marked (runs of bytes), then the writes (frame, pc, address, value). Exit status 0: nothing read and nothing written in the range.
(wfw1) RANGE_WATCH_DUMP=PATH: every write in the range into PATH, a line each as the writes above (the frame, the log's 5 words)."""
import sys, os, runpy, ctypes as C

CORE = os.environ.get('SF3_WRITES_CORE', 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll')
HERE = os.path.dirname(os.path.abspath(__file__))
FLAGS = 2 | 8 | 16 | 32 | 64          # coverage, master reads, slave coverage and reads, DMA reads, the write log (x018_ext_watch.py)
COPIERS = [(0x06011740, 0x06011878)]  # 1ST s1st_fb_copy: its reads go to reads(3)


def runs(addrs):
    out, a0, a1 = [], None, None
    for a in addrs:
        if a1 is not None and a == a1 + 1: a1 = a
        else:
            if a0 is not None: out.append((a0, a1))
            a0 = a1 = a
    if a0 is not None: out.append((a0, a1))
    return ['0x%08X-0x%08X' % r for r in out]


def main():
    sys.path.insert(0, HERE)
    import libretro_host as LH
    outp, lo, hi = sys.argv[1], int(sys.argv[2], 0), int(sys.argv[3], 0)
    fr = 0
    if sys.argv[4].startswith('--from='): fr = int(sys.argv[4][7:]); del sys.argv[4]
    script = os.path.abspath(sys.argv[4]); sys.argv = [script] + sys.argv[5:]
    st = dict(armed=False, writes=[], f=0, host=None)
    _init = LH.Host.__init__

    def init(self, *a, **k):
        k.pop('core', None); a = a[1:] if a else a
        _init(self, CORE, *a, **k)
        st['host'] = self
    LH.Host.__init__ = init
    _run = LH.Host.run
    buf = (C.c_uint32 * (5 * (1 << 16)))()

    def run(self, frames=1):
        if frames != 1: return _run(self, frames)
        L = self.lib
        if not st['armed']:
            L.retro_sf3trace_set.argtypes = [C.c_uint]
            L.retro_sf3trace_reads.restype = C.c_void_p; L.retro_sf3trace_reads.argtypes = [C.c_uint]
            L.retro_sf3trace_copier.argtypes = [C.c_uint32, C.c_uint32, C.c_uint]
            L.retro_sf3trace_writelog.restype = C.c_size_t; L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
            L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]
            for a, b in COPIERS: L.retro_sf3trace_copier(a, b, 1)
            L.retro_sf3trace_reset(); L.retro_sf3trace_writelog_window(lo, hi); L.retro_sf3trace_set(FLAGS)
            L.retro_sf3trace_writelog(C.addressof(buf), 1 << 16, 1)
            st['armed'] = True
        _run(self, 1)
        st['f'] += 1
        if st['f'] == fr and st['f']:
            L.retro_sf3trace_reset(); L.retro_sf3trace_writelog_window(lo, hi); L.retro_sf3trace_set(FLAGS)
            L.retro_sf3trace_writelog(C.addressof(buf), 1 << 16, 1); st['writes'] = []
        n = L.retro_sf3trace_writelog(C.addressof(buf), 1 << 16, 1)
        for i in range(min(n, 1 << 16)):
            st['writes'].append((st['f'],) + tuple(buf[5 * i:5 * i + 5]))
    LH.Host.run = run
    sys.path.insert(0, os.path.dirname(script))
    try:
        runpy.run_path(script, run_name='__main__')
    finally:
        h = st['host']
        if h is not None and st['armed']:
            L = h.lib
            rd = {k: C.string_at(L.retro_sf3trace_reads(i), 0x20000) for i, k in enumerate(('master reads', 'slave reads', 'DMA reads', 'block-copy reads'))}
            lines = ['range 0x%08X-0x%08X, %d frames' % (lo, hi, st['f'])]
            bad = 0
            for name, bm in (rd.items() if lo >= 0x06000000 else ()):     # (the read marks cover work RAM-H only)
                m = [a for a in range(lo, hi) if bm[(a - 0x06000000) >> 3] >> ((a - 0x06000000) & 7) & 1]
                lines.append('%s: %s' % (name, ', '.join(runs(m)) or 'none')); bad += len(m)
            w = [x for x in st['writes'] if lo <= ((x[3] | 0x06000000) if lo >= 0x06000000 else (x[3] & 0x0FFFFFFF)) < hi]
            lines.append('writes: %d' % len(w)); bad += len(w)
            hist = {}
            for x in w: hist[x[3] | (0x06000000 if lo >= 0x06000000 else 0)] = hist.get(x[3] | (0x06000000 if lo >= 0x06000000 else 0), 0) + 1
            if len(hist) > 64: lines.append('writes by address: %d addresses, 0x%08X-0x%08X' % (len(hist), min(hist), max(hist)))
            else: lines.append('writes by address: ' + ', '.join('0x%08X x%d' % (a, n) for a, n in sorted(hist.items())))
            pcs = {}
            for x in w: pcs[x[2]] = pcs.get(x[2], 0) + 1
            lines.append('writes by pc (the writing instruction; 0: a DMA): ' + ', '.join('0x%08X x%d' % (a, n) for a, n in sorted(pcs.items(), key=lambda t: -t[1])[:40]))
            import json as _j
            pf = {}
            for x in w: pf.setdefault('0x%08X' % x[2], set()).add(x[0])
            _j.dump({k: sorted(v) for k, v in pf.items()}, open(outp + '.pcf.json', 'w', encoding='utf-8'))      # the frames each writing instruction wrote in
            if os.environ.get('RANGE_WATCH_DUMP'):              # (22 Dec 2026, wfw1) every write, as the lines below: the frame, then
                with open(os.environ['RANGE_WATCH_DUMP'], 'w', encoding='utf-8') as fd:   # the log's 5 words (2nd the pc, 3rd the address)
                    for x in w: fd.write('%d %s\n' % (x[0], ' '.join('%08X' % v for v in x[1:])))
            lines += ['  f%d %s' % (x[0], ' '.join('%08X' % v for v in x[1:])) for x in w[:40]]
            open(outp, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
            print('\n'.join(lines[:8]), flush=True)


if __name__ == '__main__':
    main()
