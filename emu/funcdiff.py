"""Differential test of decompiled functions: the original module and a hybrid build (tools/decomp/hybrid.py) run in
sh2emu from the same save state with the same arguments; results, memory writes and calls out of the module must
agree.

    python -I emu/funcdiff.py STATE ORIGINAL.BIN HYBRID.BIN BASE [--only 0609F384,...] [--args "1,2;60,0;..."]
                              [--captures DIR]

--captures DIR (emu/capture.py): every captured call of a replaced function is replayed with its real arguments on
the state from the start of its frame (STATE is then only the fallback), after the grid.

Functions tested: those whose bytes differ between ORIGINAL and HYBRID (the hybrid's replaced slots; function
starts from tools/sh2/disasm.py). Argument sets: --args (';'-separated, up to four comma-separated values for
r4..r7) or a default grid of small numbers, unit ids and pointers into RAM. Per run: the state's memory is restored,
the module written at BASE, the function called; recorded are r0, every write outside the stack, and every call
that leaves the module (target and r4..r7 on arrival). A fault or a step-limit stop is an outcome too: both
versions must end the same way. Waits, CD and sound (emu/harness.py COMMON_STUBS) return at once.
"""
import os, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'sh2'))
from beetle import load
from disasm import Module
from harness import COMMON_STUBS
from sh2emu import StopEmu

M32 = 0xFFFFFFFF
DEFAULT_ARGS = [(0, 0, 0, 0), (1, 1, 1, 1), (2, 0, 1, 0), (59, 1, 0, 0), (60, 0, 2, 0), (0x80, 1, 2, 3), (0x85, 3, 0, 1),
                (0x060B4400, 0, 0, 0), (0x060B4400, 1, 0x40, 2), (0x06030C50, 2, 1, 0), (7, 0x060B4400, 0, 0),
                (0xFFFFFFFF, 0, 0, 0)]


class Runner:
    def __init__(self, state, base, size):
        self.c, _ = load(state)
        self.base, self.end = base, base + size
        self.c.stubs.update(COMMON_STUBS)
        self.snap = [bytes(r.b) for r in self.c.regions]
        self.regs = (list(self.c.r), self.c.pc, self.c.pr, self.c.sr, self.c.gbr, self.c.vbr, self.c.mach, self.c.macl)

    def restore(self):
        c = self.c
        for r, s in zip(c.regions, self.snap): r.b[:] = s
        c.r[:], c.pc, c.pr, c.sr, c.gbr, c.vbr, c.mach, c.macl = list(self.regs[0]), *self.regs[1:]
        c.steps = 0

    def run(self, module, fn, args):
        c = self.restore() or self.c
        c.write_bytes(self.base, module)
        sp = c.r[15] = 0x060FFB00
        writes, calls, last = [], [], [None]
        def wh(a, n, v):
            if not sp - 0x4000 <= a < sp + 0x100: writes.append((a, n, v & M32))
        def eh(pc):
            lp = last[0]; last[0] = pc
            if lp is not None and self.base <= lp < self.end and not self.base <= pc < self.end \
                    and self.base <= c.pr < self.end:
                calls.append((pc, tuple(c.r[4:8])))
        c.write_hook, c.exec_hook, c.max_steps = wh, eh, 2_000_000
        try:
            r0 = ('ret', c.call(fn, *args) & M32)
        except StopEmu as e:
            r0 = ('stop', str(e).split(' at ')[0])
        except Exception as e:
            r0 = ('fault', type(e).__name__)
        c.write_hook = c.exec_hook = None
        return r0, writes, calls


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('state'); ap.add_argument('original'); ap.add_argument('hybrid')
    ap.add_argument('base', type=lambda v: int(v, 16)); ap.add_argument('--only'); ap.add_argument('--args')
    ap.add_argument('--captures')
    a = ap.parse_args()
    orig, hyb = open(a.original, 'rb').read(), open(a.hybrid, 'rb').read()
    starts = sorted(Module(orig, a.base).find_functions())
    changed = sorted({max(s for s in starts if s <= a.base + o) for o in range(len(orig)) if orig[o] != hyb[o]})
    if a.only: changed = [f for f in changed if f'{f:08X}' in a.only.upper().split(',')]
    sets = [tuple(int(x, 0) for x in s.split(',')) for s in a.args.split(';')] if a.args else DEFAULT_ARGS
    R = Runner(a.state, a.base, len(orig))
    bad = 0
    for fn in changed:
        diffs = []
        for args in sets:
            ro = R.run(orig, fn, args); rh = R.run(hyb, fn, args)
            if ro != rh:
                what = [k for k, x, y in zip(('result', 'writes', 'calls'), ro, rh) if x != y]
                diffs.append(f'args {tuple(hex(x) for x in args)}: {", ".join(what)} differ '
                             f'(original {ro[0]}, {len(ro[1])} writes, {len(ro[2])} calls; '
                             f'C {rh[0]}, {len(rh[1])} writes, {len(rh[2])} calls)')
        n = len(sets)
        if a.captures:
            import json
            caps = [c for c in json.load(open(os.path.join(a.captures, 'captures.json'), encoding='utf-8'))
                    if int(c['pc'], 16) == fn]
            runners = {}
            for c in caps:
                st = os.path.join(a.captures, c['state'])
                if st not in runners: runners[st] = Runner(st, a.base, len(orig))
                ro = runners[st].run(orig, fn, tuple(c['args'])); rh = runners[st].run(hyb, fn, tuple(c['args']))
                if ro != rh:
                    what = [k for k, x, y in zip(('result', 'writes', 'calls'), ro, rh) if x != y]
                    diffs.append(f'captured call (frame {c["frame"]}, args {[hex(x) for x in c["args"]]}): '
                                 f'{", ".join(what)} differ (original {ro[0]}, C {rh[0]})')
            n += len(caps)
        bad += bool(diffs)
        print(f'{fn:08X}: ' + (f'same in all {n} runs ({n - len(sets)} captured calls)' if not diffs else 'DIFFERS'), flush=True)
        for d in diffs[:6]: print('   ', d)
    print(f'{len(changed)} functions, {bad} differ')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
