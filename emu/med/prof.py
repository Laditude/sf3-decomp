"""Run one master-CPU game frame from a Mednafen/Beetle state in the Python SH-2 emulator and
count instructions per code region (poor man's profiler)."""
import sys, struct, collections
sys.path.insert(0, '/home/claude/sf3/tools')
from sh2emu import SH2, StopEmu
from medstate import load, swap16
def machine(path):
    s = load(path); c = SH2()
    m = s['MAIN']
    c.map(0x06000000, 0x100000, swap16(m['WorkRAMH'])); c.map(0x00200000, 0x100000, swap16(m['WorkRAML']))
    c.map(0x02400000, 0x200000, swap16(s['CART_EXTRAM']['LO'])); c.map(0x02600000, 0x200000, swap16(s['CART_EXTRAM']['HI']))
    c.map(0x05C00000, 0x80000, swap16(s['VDP1']['VRAM'])); c.map(0x05E00000, 0x80000, swap16(s['VDP2']['VRAM']))
    c.map(0x05F00000, 0x1000, swap16(s['VDP2']['CRAM']))
    c.map(0x05C80000, 0x40000)                      # VDP1 framebuffer
    c.map(0x06100000 - 0x100000 + 0x100000, 0x1000) # placeholder
    c.map(0x05A00000, 0x80000); c.map(0x05B00000, 0x1000)   # sound RAM / SCSP
    c.map(0x05D00000, 0x100); c.map(0x05F80000, 0x200); c.map(0x05FE0000, 0x100)  # VDP1/VDP2/SCU regs
    c.map(0xFFFFFE00, 0x200)
    cpu = s['SH2-M']
    c.r[:] = list(struct.unpack('<16I', cpu['R'][:64])); c.pc = struct.unpack('<I', cpu['PC'])[0]
    c.sr, c.gbr, c.vbr = struct.unpack('<3I', cpu['CtrlRegs']); c.mach, c.macl, c.pr = struct.unpack('<3I', cpu['SysRegs'])
    return c, s
REGIONS = [(0x06004000, 0x0602A000, '1ST'), (0x0602A000, 0x06036800, 'X002'), (0x06036800, 0x06054500, 'X003'),
           (0x06054500, 0x0605E000, 'X007/X008'), (0x0605E000, 0x06070000, 'scene/map'), (0x06070000, 0x06078000, '0607'),
           (0x06078000, 0x06088000, '0607 8'), (0x06088000, 0x060A0000, '0608'), (0x060A0000, 0x06100000, '060A+'),
           (0x02400000, 0x02800000, 'CART'), (0x00200000, 0x00300000, 'LWRAM')]
def region(pc):
    pc &= 0x1FFFFFFF
    for a, b, n in REGIONS:
        if a <= pc < b: return n
    return hex(pc)
def frame(c, stop_pcs, budget=3_000_000):
    hist = collections.Counter(); fine = collections.Counter()
    def hook(pc): hist[region(pc)] += 1; fine[pc & ~0x3F] += 1
    c.exec_hook = hook; c.max_steps = c.steps + budget
    def stop(cpu): raise StopEmu('frame end')
    for a in stop_pcs: c.stubs[a] = stop
    try:
        while True: c.step()
    except StopEmu as e: why = str(e)
    return why, hist, fine
if __name__ == '__main__':
    c, s = machine(sys.argv[1])
    print('pc', hex(c.pc), 'gbr', hex(c.gbr))
    c.wb(c.gbr + 19, 0x80)          # vblank came: leave the wait loop
    why, hist, fine = frame(c, [0x0600E74E], int(sys.argv[2]) if len(sys.argv) > 2 else 3_000_000)
    print(why, sum(hist.values()))
    for k, v in hist.most_common(15): print(f'  {k:12} {v}')
    for k, v in fine.most_common(25): print(f'  {k:08X} {v}')
