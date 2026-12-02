"""SCENE_REREAD_SKIP's counters at the end of a run (scene-reread, 2 Dec 2026): run one of the project's emulator scripts and write what 1ST's
RR_CNT block (0x060FC4A0) holds every 5,000 run calls and at the end.

    python -I emu/rr_counters.py OUT.txt SCRIPT.py ARGS...

Line: run call, skipped reads, skipped read-aheads, passes that differed, reads summed, then the sample passes (number, FRT ticks, mean) and the whole passes
(the same; a tick is 128 SH-2 cycles; 28.6364 MHz). The script runs unchanged otherwise."""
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
        t2, n2 = h.r32(0x060FC4B0), h.r32(0x060FC4B4)
        m = (t / n) if n else 0
        m2 = (t2 / n2) if n2 else 0
        return ('%d skipped %d ahead %d differed %d summed %d | sample passes %d, ticks %d: %.1f ticks = %.0f cycles = %.2f ms | whole passes %d, ticks %d: %.1f ticks = %.0f cycles = %.2f ms'
                % (st['f'], c[0], c[1], c[2], c[3], n, t, m, m * 128, m * 128 / 28636.4, n2, t2, m2, m2 * 128, m2 * 128 / 28636.4))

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
