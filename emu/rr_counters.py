"""SCENE_REREAD_SKIP's counters at the end of a run (scene-reread, 2 Dec 2026): run one of the project's emulator scripts and write what 1ST's
RR_CNT block (0x060FC4A0) holds every 5,000 run calls and at the end.

    python -I emu/rr_counters.py OUT.txt SCRIPT.py ARGS...

Line: run call, skipped reads, skipped read-aheads, samples that differed, reads sampled, FRT ticks the samples took (128 SH-2 cycles each), samples
taken, then the mean ticks, cycles and microseconds a sample (28.6364 MHz). The script runs unchanged otherwise."""
import sys, os, runpy

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)


def main():
    import libretro_host as LH
    outp = sys.argv[1]
    script = os.path.abspath(sys.argv[2]); sys.argv = [script] + sys.argv[3:]
    st = dict(f=0, host=None)
    lines = []
    _init = LH.Host.__init__

    def init(self, *a, **k):
        _init(self, *a, **k); st['host'] = self
    LH.Host.__init__ = init
    _run = LH.Host.run

    def snap(h):
        c = [h.r16(0x060FC4A0 + 2 * i) for i in range(4)]
        t, n = h.r32(0x060FC4A8), h.r32(0x060FC4AC)
        m = (t / n) if n else 0
        return '%d %d %d %d %d ticks %d samples %d | per sample %.1f ticks = %.0f cycles = %.0f us' % (st['f'], c[0], c[1], c[2], c[3], t, n, m, m * 128, m * 128 / 28.6364)

    def run(self, frames=1):
        _run(self, frames); st['f'] += frames
        if st['f'] % 5000 == 0: lines.append(snap(self)); print(lines[-1], flush=True)
    LH.Host.run = run
    sys.path.insert(0, os.path.dirname(script))
    try:
        runpy.run_path(script, run_name='__main__')
    finally:
        if st['host'] is not None: lines.append('end ' + snap(st['host']))
        open(outp, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')


if __name__ == '__main__':
    main()
