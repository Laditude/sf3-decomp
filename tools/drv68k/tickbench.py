"""The sound driver's tick bench: a driver image run in tools/m68kemu.py one tick at a time from a game's sound RAM,
logging every write to the sound chip's registers and the work area after each tick; two images (the original and
the C build, or the original twice) compared tick by tick. 10 Nov 2026.

    python -I tools/drv68k/tickbench.py STATE [--ticks 600] [--image A] [--against B] [--log OUT.txt]
                                              [--cmd TICK:CODE:PARAMS ...] [--all] [--boot] [--mask ADDR:BITS ...]

STATE: a Beetle state (Work/runs/scenes/*.state); its sound RAM (0x25A00000, 512 KB) and the sound chip's registers
(0x25B00000) are read through the SH-2's view. An image is a SOUND.ENV or a driver .bin:
  - none (A's default): the driver the state holds, i.e. the original as the game runs it;
  - the original's: checked against the state's code (but the cells it writes there and its nops at 0x29DC), then
    the state's own driver is run, with its cells;
  - a C build (tools/drv68k/build_driver.py; its OUT.ENV.syms.json next to it): its vectors (0x000-0x3FF) and code
    range (0x1000-0x6FFF) replace the state's, and the C's cells are set from what the original keeps in its code
    (tools/drv68k/drvdata.py c_cells). The host interface and the work area stay the state's.
With --against, both run from the same RAM and are compared after every tick on what the game and the chip see: the
chip's register writes (address, size, value, in order), the host interface 0x400-0xFFF (0x100-0x3FF are the 68000's
vectors 64-255, image bytes) and the work area 0x7000-0x9DFF (0x9E00-0x9FFF is the stack page). The first difference
is reported (--all: every differing tick, up to 20). --cmd puts a command block in the first free slot at 0x700 before
that tick (CODE and PARAMS in hex, e.g. 1500:02:00 stops song slot 0), the same for both. --mask leaves bits of a
host or work byte out of the comparison (hex, e.g. 0423:40), counting the ticks where only they differ.
--boot: the images start as the SH-2 starts the driver instead (sound RAM cleared, the image's 0x7E00 bytes at 0 and its
area map at 0xA000, the 68000 reset: SP and PC from the vectors, SR 0x2700) and run their resets into the main loop;
what they wrote to the chip on the way, the host interface, the work area (to 0x9FC3: the reset clears that far) and
the chip's registers are compared first. Both --image and --against are needed; STATE is not read.

A tick, as the hardware runs it: the next timer event on a 44.1 kHz sample clock. Timer B is the interrupt (vector
26, reloaded by the driver there: the slots and the eight song players); timer A is polled by the main loop (its
pending bit 6 of 0x421 set, as the chip would). Then one pass of the main loop: the original's from its top (0x10BA
in 2.2.0) until it comes back there; the C's main_loop_pass. Registers as the original keeps them: A5 = 0x100000
(the chip), A6 = 0x7000 (its work area), SP 0x9F00 for each call. The chip is plain memory here (no timers, no slot
playback): both images see the same chip, which is what the comparison needs; the chip's own behaviour is Beetle's to
check. Also reported: the instructions each image ran (a rough cost), its cycles (tools/m68kemu.py's estimate, plus 44
for each interrupt's entry) and its deepest stack below 0x9F00 for the interrupt and for a main-loop pass.
"""
import os, sys, json, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
sys.path.insert(0, HERE)
from m68kemu import M68K, MAGIC_RET
import drvdata

WORK_AREA = (0x7000, 0x9E00)
HOST_AREA = (0x400, 0x1000)
SP = 0x9F00
IRQ_ENTRY = 44                       # the 68000's autovectored interrupt entry, in cycles (m68kemu's estimate leaves it out)
ORIG_CODE = (0x1000, 0x6256)         # the original 2.2.0's code and tables


def sound_state(state):
    """(sound RAM 512 KB, the chip's registers 0x1000) from a Beetle state: the RAM from the state's SCSP section
    (emu/state_patch.py); the registers start at zero (Beetle keeps them in its own form), the same for both images"""
    import state_patch
    blob = state_patch.load_blob(state)
    return state_patch.read(blob, 0x25A00000, 0x80000), bytes(0x1000)


def load_image(path):
    """(the image's bytes, its C symbols or None for an original)"""
    img = open(path, 'rb').read()
    sp = path + '.syms.json'
    return img, (json.load(open(sp)) if os.path.exists(sp) else None)


def original_mask():
    """the original's code-range bytes that a running driver changes: its cells and the nops at 0x29DC"""
    m = [(0x29DC, 0x29E0)]
    for sym, addr, size, kind, _ in drvdata.ITEMS:
        if kind == 'var': m.append((addr, addr + size))
    return m


def install(ram, image, syms):
    """the image put into a state's sound RAM (bytearray), as the module docstring says"""
    if syms is None:
        a, b = bytearray(image[ORIG_CODE[0]:ORIG_CODE[1]]), bytearray(ram[ORIG_CODE[0]:ORIG_CODE[1]])
        for lo, hi in original_mask():
            a[lo - ORIG_CODE[0]:hi - ORIG_CODE[0]] = bytes(hi - lo)
            b[lo - ORIG_CODE[0]:hi - ORIG_CODE[0]] = bytes(hi - lo)
        if a != b: raise SystemExit('the image is not the driver the state runs (another version?)')
        return
    cells = drvdata.c_cells(ram)
    ram[0:0x400] = image[0:0x400]
    ram[0x1000:0x7000] = image[0x1000:0x7000]
    for s, v in cells: ram[syms[s]:syms[s] + len(v)] = v


class Bench:
    def __init__(self, ram, regs, image=None, syms=None, boot=False):
        ram = bytearray(ram)
        if boot:
            ram = bytearray(0x80000)
            ram[0:0x7E00] = image[0:0x7E00]
            if len(image) >= 0x8000: ram[0xA000:0xA200] = image[0x7E00:0x8000]     # a SOUND.ENV's area map
        elif image is not None: install(ram, image, syms)
        self.cpu = M68K(bytes(ram))
        self.cpu.scsp[:] = regs
        self.cpu.log_scsp = True
        self.irq = self.cpu.rl(0x68) & 0xFFFFFF           # level 2 autovector: the timer
        self.pass_fn = syms['main_loop_pass'] if syms else None
        self.top = None if syms else self._loop_top()
        self.steps = {'irq': 0, 'pass': 0}
        self.cycles = {'irq': 0, 'pass': 0}
        self.low = {'irq': SP, 'pass': SP}
        self.clock = self.next_a = self.next_b = 0

    def boot(self):
        """the reset, from the vectors, into the main loop: (the chip writes, the host area, the work area to 0x9FC3)"""
        c = self.cpu
        c.scsp_log = []
        c.a[7], c.pc, c.sr = c.rl(0), c.rl(4), 0x2700
        stop = self.pass_fn if self.pass_fn is not None else self.top
        n = 0
        while c.pc != stop:
            c.step(); n += 1
            if n > 5_000_000: raise RuntimeError('the reset did not reach the main loop')
        return (list(c.scsp_log), bytes(c.ram[HOST_AREA[0]:HOST_AREA[1]]), bytes(c.ram[0x7000:0x9FC4]), n)

    def _loop_top(self):
        """the original's main loop top: where the reset routine's last 'move #0x2000,SR' (interrupts on) leads"""
        r = self.cpu.rl(4)
        for a in range(r, r + 0x200, 2):
            if self.cpu.rw(a) == 0x46FC and self.cpu.rw(a + 2) == 0x2000: return a + 4
        raise RuntimeError('main loop not found')

    def regs(self):
        c = self.cpu
        c.a[5], c.a[6], c.a[7] = 0x100000, 0x7000, SP
        c.sr = 0x2000

    def period(self, reg):
        """a timer's period in samples from its register as the driver last wrote it (0x418 timer A, 0x41A timer B:
        bits 10-8 the prescale, 7-0 the start count; it interrupts on passing 0xFF)"""
        v = int.from_bytes(self.cpu.scsp[reg:reg + 2], 'big')
        return max(1, (256 - (v & 0xFF)) << ((v >> 8) & 7))

    def _run(self, what, pc, irq=False, until=MAGIC_RET):
        c = self.cpu
        self.regs()
        c.push32(MAGIC_RET)
        if irq:
            c.a[7] = (c.a[7] - 2) & 0xFFFFFFFF
            c.write(c.a[7], 2, c.sr)
        c.pc = pc
        lo, n, c0 = c.a[7], 0, c.cycles
        while True:
            c.step(); n += 1
            if c.a[7] < lo: lo = c.a[7]
            if c.pc == until or c.pc == MAGIC_RET: break
            if n > 2_000_000: raise RuntimeError(f'{what} did not end')
        self.steps[what] += n
        self.cycles[what] += c.cycles - c0 + (IRQ_ENTRY if irq else 0)
        self.low[what] = min(self.low[what], lo)

    def tick(self):
        """the next timer event, then one pass of the main loop: (the chip writes, the host area, the work area)"""
        c = self.cpu
        c.scsp_log = []
        if self.next_b <= self.next_a:
            self.clock = self.next_b
            self._run('irq', self.irq, irq=True)
            self.next_b = self.clock + self.period(0x41A)
        else:
            self.clock = self.next_a
            c.scsp[0x421] |= 0x40
            self.next_a = self.clock + self.period(0x418)
        if self.pass_fn is not None:
            self._run('pass', self.pass_fn)
        else:
            self._run('pass', self.top, until=self.top)
        if c.scsp[0x423] & 0x40: c.scsp[0x421] &= ~0x40          # reset by the driver's write to 0x422
        return (list(c.scsp_log), bytes(c.ram[HOST_AREA[0]:HOST_AREA[1]]),
                bytes(c.ram[WORK_AREA[0]:WORK_AREA[1]]))

    def command(self, code, params):
        """a command block in the first free slot at 0x700 (parameters first, then the code, as the host does)"""
        c = self.cpu
        for k in range(8):
            b = 0x700 + 16 * k
            if c.ram[b] == 0:
                c.ram[b + 2:b + 2 + len(params)] = params
                c.ram[b:b + 2] = bytes([code, 0])
                return b
        raise RuntimeError('no free command block')


def first_diff(a, b, base):
    i = next((k for k in range(len(a)) if a[k] != b[k]), None)
    return None if i is None else (base + i, a[i], b[i])


def classify(writes):
    """(slot register writes, key-on writes, other writes)"""
    slot = sum(1 for a, n, v in writes if a < 0x100400)
    keyon = sum(1 for a, n, v in writes if a < 0x100400 and (a & 0x1F) == 0 and n == 2 and v & 0x0800)
    keyon += sum(1 for a, n, v in writes if a < 0x100400 and (a & 0x1F) == 0 and n == 1 and v & 0x08)
    return slot, keyon, len(writes) - slot


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('state'); ap.add_argument('--ticks', type=int, default=600)
    ap.add_argument('--image'); ap.add_argument('--against'); ap.add_argument('--log')
    ap.add_argument('--cmd', action='append', default=[], help='TICK:CODE:PARAMS (hex), e.g. 1500:02:00')
    ap.add_argument('--all', action='store_true', help='go on after a difference (up to 20 reported)')
    ap.add_argument('--boot', action='store_true', help='start both images from their resets (no state)')
    ap.add_argument('--mask', action='append', default=[], help='ADDR:BITS (hex): bits left out of the comparison')
    a = ap.parse_args()
    if a.boot:
        if not (a.image and a.against): sys.exit('--boot needs --image and --against')
        ram, regs = bytes(0x80000), bytes(0x1000)
    else:
        ram, regs = sound_state(a.state)
    A = Bench(ram, regs, *(load_image(a.image) if a.image else (None, None)), boot=a.boot)
    B = Bench(ram, regs, *load_image(a.against), boot=a.boot) if a.against else None
    if a.boot:
        (wa, ha, ra, na), (wb, hb, rb, nb) = A.boot(), B.boot()
        print(f'reset: {na} / {nb} instructions, {len(wa)} / {len(wb)} chip writes; '
              + ('chip writes alike' if wa == wb else 'chip writes DIFFER')
              + ('' if A.cpu.scsp == B.cpu.scsp else ', chip registers DIFFER')
              + ('' if ha == hb else ', host %04X %02X/%02X DIFFERS' % first_diff(ha, hb, HOST_AREA[0]))
              + ('' if ra == rb else ', work %04X %02X/%02X DIFFERS' % first_diff(ra, rb, 0x7000)))
        if wa != wb or ha != hb or ra != rb or A.cpu.scsp != B.cpu.scsp: sys.exit(1)
    cmds = {}
    for s in a.cmd:
        t, code, *p = s.split(':')
        cmds.setdefault(int(t), []).append((int(code, 16), bytes.fromhex(p[0] if p else '')))
    out = open(a.log, 'w') if a.log else None
    totals = [0, 0, 0]
    ndiff = nmasked = 0
    masks = [(int(x.split(':')[0], 16), int(x.split(':')[1], 16)) for x in a.mask]

    def masked(h, r):
        h, r = bytearray(h), bytearray(r)
        for addr, bits in masks:
            if HOST_AREA[0] <= addr < HOST_AREA[1]: h[addr - HOST_AREA[0]] &= ~bits & 0xFF
            if WORK_AREA[0] <= addr < WORK_AREA[1]: r[addr - WORK_AREA[0]] &= ~bits & 0xFF
        return bytes(h), bytes(r)
    for t in range(a.ticks):
        for code, params in cmds.get(t, []):
            A.command(code, params)
            if B: B.command(code, params)
        wa, ha, ra = A.tick()
        for i, x in enumerate(classify(wa)): totals[i] += x
        if out: out.write(f'tick {t}: ' + ' '.join(f'{x:06X}={v:X}' for x, n, v in wa) + '\n')
        if B:
            wb, hb, rb = B.tick()
            if masks and wa == wb and (ha != hb or ra != rb):
                ha2, ra2 = masked(ha, ra)
                hb2, rb2 = masked(hb, rb)
                if ha2 == hb2 and ra2 == rb2:
                    nmasked += 1
                    continue
            if wa != wb or ha != hb or ra != rb:
                ndiff += 1
                msg = [f'tick {t} (sample {A.clock}): differ']
                if wa != wb:
                    i = next((k for k in range(min(len(wa), len(wb))) if wa[k] != wb[k]), min(len(wa), len(wb)))
                    f = lambda w: ('%06X/%d=%X' % w[i]) if i < len(w) else 'none'
                    msg.append(f'chip write {i} of {len(wa)}/{len(wb)}: {f(wa)} / {f(wb)}'
                               + ('' if A.cpu.scsp == B.cpu.scsp else ' (the registers differ after the tick)'))
                d = first_diff(ha, hb, HOST_AREA[0])
                if d: msg.append('host %04X %02X/%02X' % d + f' ({sum(x != y for x, y in zip(ha, hb))} bytes)')
                d = first_diff(ra, rb, WORK_AREA[0])
                if d: msg.append('work %04X %02X/%02X' % d + f' ({sum(x != y for x, y in zip(ra, rb))} bytes)')
                print('; '.join(msg))
                if not a.all or ndiff >= 20: break
    print(f'{t + 1} ticks; A wrote {totals[0]} slot registers ({totals[1]} key-ons) and {totals[2]} others'
          + (f'; {"both images alike" if not ndiff else f"{ndiff} ticks differ"}' if B else '')
          + (f' ({nmasked} ticks differ only in the masked bits)' if nmasked else ''))
    for name, X in (('A', A), ('B', B)):
        if X: print(f'  {name}: {X.steps["irq"]} instructions in interrupts, {X.steps["pass"]} in main-loop passes; '
                    f'cycles {X.cycles["irq"]} / {X.cycles["pass"]}; '
                    f'stack {SP - X.low["irq"]} bytes (interrupt), {SP - X.low["pass"]} (pass)')
    sys.exit(1 if ndiff else 0)


if __name__ == '__main__':
    main()
