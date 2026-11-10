"""The sound driver's tick bench: a driver image run in tools/m68kemu.py one tick at a time from a game's sound RAM,
logging every write to the sound chip's registers and the work area after each tick; two images (the original and
the C build, or the original twice) compared tick by tick. 10 Nov 2026.

    python -I tools/drv68k/tickbench.py STATE [--ticks 600] [--image A.bin] [--against B.bin] [--log OUT.txt]

STATE: a Beetle state (Work/runs/scenes/*.state); its sound RAM (0x25A00000, 512 KB) and the sound chip's registers
(0x25B00000) are read through the SH-2's view. --image replaces the driver's 0x7E00 bytes at sound RAM 0 (default:
what the state holds, i.e. the original). With --against, both images run from the same RAM and the first tick
where their register writes or work area differ is reported.

A tick, as the hardware runs it: the timer interrupt (vector 0x68: 0x16E0 in 2.2.0, which reloads the timer and
runs the slots and the eight song players, 0x4852), then one pass of the main loop from its top (0x10BA in 2.2.0:
the songs' sequence ticks it owes, 0x29C2, the command blocks at 0x700, the slower timer's work), stopped when it
comes back to the top. Registers as the driver keeps them: A5 = 0x100000 (the chip), A6 = 0x7000 (its work area).
The chip is plain memory here (no timers, no slot playback): both images see the same chip, which is what the
comparison needs; the chip's own behaviour is Beetle's to check.
"""
import os, sys, argparse, struct, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
from m68kemu import M68K, MAGIC_RET

WORK_AREA = (0x7000, 0x3000)


def sound_state(state):
    """(sound RAM 512 KB, the chip's registers 0x1000) from a Beetle state: the RAM from the state's SCSP section
    (emu/state_patch.py); the registers start at zero (Beetle keeps them in its own form), the same for both images"""
    import state_patch
    blob = state_patch.load_blob(state)
    return state_patch.read(blob, 0x25A00000, 0x80000), bytes(0x1000)


class Bench:
    def __init__(self, ram, regs, image=None):
        ram = bytearray(ram)
        if image: ram[:len(image)] = image
        self.cpu = M68K(bytes(ram))
        self.cpu.scsp[:] = regs
        self.cpu.log_scsp = True
        vec = self.cpu.rl
        self.irq = vec(0x68) & 0xFFFFFF           # level 2 autovector: the timer
        self.top = self._loop_top()

    def _loop_top(self):
        """the main loop's top: where the reset routine's last 'move #0x2000,SR' (interrupts on) leads"""
        r = self.cpu.rl(4)
        for a in range(r, r + 0x200, 2):
            if self.cpu.rw(a) == 0x46FC and self.cpu.rw(a + 2) == 0x2000: return a + 4
        raise RuntimeError('main loop not found')

    def regs(self):
        c = self.cpu
        c.a[5], c.a[6], c.a[7] = 0x100000, 0x7000, 0x9F00
        c.sr = 0x2000

    def period(self, reg):
        """a timer's period in samples from its register as the driver last wrote it (0x418 timer A, 0x41A timer B:
        bits 10-8 the prescale, 7-0 the start count; it interrupts on passing 0xFF)"""
        v = int.from_bytes(self.cpu.scsp[reg:reg + 2], 'big')
        return max(1, (256 - (v & 0xFF)) << ((v >> 8) & 7))

    clock = 0          # samples
    next_a = next_b = 0

    def tick(self):
        """the next timer event on a 44.1 kHz sample clock: timer B, the interrupt (the driver reloads it there);
        timer A, polled by the main loop (its pending bit 6 of 0x420 set, as the chip would). Then one pass of the
        main loop. (writes to the chip, the work area after)"""
        c = self.cpu
        c.scsp_log = []
        if self.next_b <= self.next_a:
            self.clock = self.next_b
            self.regs(); c.call_irq(self.irq)
            self.next_b = self.clock + self.period(0x41A)
        else:
            self.clock = self.next_a
            c.scsp[0x421] |= 0x40
            self.next_a = self.clock + self.period(0x418)
        self.regs()
        c.push32(MAGIC_RET)
        c.pc = self.top
        c.step()
        n = 0
        while c.pc != self.top:
            c.step(); n += 1
            if n > 2_000_000: raise RuntimeError('main loop pass did not end')
        c.a[7] = (c.a[7] + 4) & 0xFFFFFFFF
        if c.scsp[0x423] & 0x40: c.scsp[0x421] &= ~0x40          # reset by the driver's write to 0x422
        return list(c.scsp_log), bytes(c.ram[WORK_AREA[0]:WORK_AREA[0] + WORK_AREA[1]])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('state'); ap.add_argument('--ticks', type=int, default=600)
    ap.add_argument('--image'); ap.add_argument('--against'); ap.add_argument('--log')
    a = ap.parse_args()
    ram, regs = sound_state(a.state)
    img = open(a.image, 'rb').read() if a.image else None
    A = Bench(ram, regs, img)
    B = Bench(ram, regs, open(a.against, 'rb').read()) if a.against else None
    out = open(a.log, 'w') if a.log else None
    writes = 0
    for t in range(a.ticks):
        wa, ra = A.tick()
        writes += len(wa)
        if out: out.write(f'tick {t}: ' + ' '.join(f'{x:06X}={v:X}' for x, n, v in wa) + '\n')
        if B:
            wb, rb = B.tick()
            if wa != wb or ra != rb:
                i = next((k for k in range(min(len(wa), len(wb))) if wa[k] != wb[k]), min(len(wa), len(wb)))
                d = next((k for k in range(len(ra)) if ra[k] != rb[k]), None)
                print(f'tick {t}: differ' + (f' at chip write {i} ({wa[i:i + 1]} / {wb[i:i + 1]})' if wa != wb else '')
                      + (f', work area {WORK_AREA[0] + d:04X}' if d is not None else ''))
                sys.exit(1)
    print(f'{a.ticks} ticks, {writes} writes to the chip' + (', both images alike' if B else ''))


if __name__ == '__main__':
    main()
