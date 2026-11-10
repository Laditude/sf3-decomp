"""The sound driver's routines in C against the original's, one at a time, in tools/m68kemu.py (10 Nov 2026).

    python -I tools/drv68k/rtest.py [ROUTINE ...] [--state STATE] [--cases 200] [--seed 1]

decomp/drv68k/*.c is built with m68k-elf GCC (tools/drv68k/build_toolchain.sh; -m68000 -O2) and linked at 0x7C000,
in sound RAM the tests don't otherwise touch. Each case starts from a game state's sound RAM (default: battle 301
after 3,000 frames, music playing), with A5 = the chip and A6 = the work area as the driver keeps them. Then the
original routine is called with its inputs in its own registers, and the C function with the same inputs as
ordinary C arguments. Compared afterwards: all of sound RAM (but the stack page and the C's own code) and the
chip's registers, the result (the register the original returns it in against the C's d0) and the status register.

TESTS below: per routine, the original's address, the C function, its inputs (register, how to draw a value), the
result register, and the memory it works on, filled with random bytes for each case (a state's RAM often holds
zeros there, which hides a write to the wrong byte). A pointer input points at 16 random bytes placed at 0x7F000.
"""
import os, sys, random, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, HERE)
from m68kemu import M68K, MAGIC_RET
import tickbench
from paths_drv import TOOLBIN, MINGW_BIN

SRC = os.path.join(ROOT, 'decomp', 'drv68k')
OUT = os.path.join(os.path.dirname(ROOT), '..', 'Work', 'sound_driver', 'c_build')
CODE_AT = 0x7C000
BUF = 0x7F000
STACK_PAGE = (0x9E00, 0xA000)                # the stack (SP 0x9F00 for the calls; the driver's own starts at 0xA000)
STATE = os.path.join(os.path.dirname(ROOT), '..', 'Work', 'runs', 'scenes', 'sc4_end.state')

# routine: (original address, C function, [(input register, draw)], result register or None)
PLAYERS = (0x9900, 0x9900 + 8 * 96)
TESTS = {
    'player_clear_4c': (0x1CDC, 'player_clear_4c', [('d0', lambda r: r.randrange(8))], None, [PLAYERS]),
    'cmd_midi_direct': (0x1E02, 'cmd_midi_direct', [('a0', 'buf')], 'd0', [(0x8A00, 0x8E00)]),
}


def build():
    """compile and link decomp/drv68k/*.c at CODE_AT: (binary, {symbol: address})"""
    os.makedirs(OUT, exist_ok=True)
    env = dict(os.environ, PATH=MINGW_BIN + os.pathsep + os.environ['PATH'])
    gcc = os.path.join(TOOLBIN, 'm68k-elf-gcc.exe')
    objs = []
    for f in sorted(os.listdir(SRC)):
        if not f.endswith('.c'): continue
        o = os.path.join(OUT, f[:-2] + '.o')
        subprocess.run([gcc, '-m68000', '-O2', '-ffreestanding', '-fno-builtin', '-nostdlib', '-Wall', '-c',
                        os.path.join(SRC, f), '-o', o], check=True, env=env)
        objs.append(o)
    elf = os.path.join(OUT, 'drv.elf')
    subprocess.run([gcc, '-m68000', '-nostdlib', '-Wl,-Ttext=0x%X' % CODE_AT, '-Wl,-e,0', '-o', elf] + objs
                   + ['-lgcc'], check=True, env=env)
    binf = os.path.join(OUT, 'drv.bin')
    subprocess.run([os.path.join(TOOLBIN, 'm68k-elf-objcopy.exe'), '-O', 'binary', '-j', '.text', '-j', '.rodata',
                    elf, binf], check=True, env=env)
    syms = {}
    nm = subprocess.run([os.path.join(TOOLBIN, 'm68k-elf-nm.exe'), elf], capture_output=True, text=True, env=env).stdout
    for ln in nm.splitlines():
        p = ln.split()
        if len(p) == 3 and p[1] in 'Tt': syms[p[2]] = int(p[0], 16)
    return open(binf, 'rb').read(), syms


def run_case(ram, code, addr, regs, args, c_func=None, syms=None):
    cpu = M68K(ram)
    cpu.ram[CODE_AT:CODE_AT + len(code)] = code
    cpu.a[5], cpu.a[6], cpu.a[7] = 0x100000, 0x7000, 0x9F00
    cpu.sr = 0x2000
    if c_func is None:
        for r, v in regs.items(): (cpu.d if r[0] == 'd' else cpu.a)[int(r[1])] = v & 0xFFFFFFFF
        cpu.call(addr)
    else:
        for v in reversed(args): cpu.push32(v & 0xFFFFFFFF)
        cpu.call(syms[c_func])
        cpu.a[7] = (cpu.a[7] + 4 * len(args)) & 0xFFFFFFFF
    return cpu


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('routines', nargs='*'); ap.add_argument('--state', default=STATE)
    ap.add_argument('--cases', type=int, default=200); ap.add_argument('--seed', type=int, default=1)
    a = ap.parse_args()
    code, syms = build()
    ram0, _ = tickbench.sound_state(a.state)
    bad = 0
    for name in a.routines or sorted(TESTS):
        addr, fn, ins, res, scramble = TESTS[name]
        rnd = random.Random(a.seed)
        fails = 0
        for k in range(a.cases):
            ram = bytearray(ram0)
            buf = bytes(rnd.randrange(256) for _ in range(16))
            ram[BUF:BUF + 16] = buf
            ram[0x8840] = rnd.randrange(256)                 # the MIDI queue's counter, anywhere in its ring
            for lo, hi in scramble: ram[lo:hi] = bytes(rnd.randrange(256) for _ in range(hi - lo))
            regs, args = {}, []
            for r, draw in ins:
                v = BUF if draw == 'buf' else draw(rnd)
                regs[r] = v; args.append(v)
            o = run_case(bytes(ram), code, addr, regs, args)
            c = run_case(bytes(ram), code, addr, regs, args, fn, syms)
            diffs = []
            for lo, hi in ((0, STACK_PAGE[0]), (STACK_PAGE[1], CODE_AT)):
                if o.ram[lo:hi] != c.ram[lo:hi]:
                    i = next(j for j in range(lo, hi) if o.ram[j] != c.ram[j])
                    diffs.append(f'RAM {i:05X} {o.ram[i]:02X}/{c.ram[i]:02X}')
            if o.scsp != c.scsp: diffs.append('chip registers')
            if res and getattr(o, res[0])[int(res[1])] != c.d[0]:
                diffs.append(f'result {getattr(o, res[0])[int(res[1])]:X}/{c.d[0]:X}')
            if (o.sr & 0xFF00) != (c.sr & 0xFF00): diffs.append(f'SR {o.sr:04X}/{c.sr:04X}')
            if diffs:
                fails += 1
                if fails <= 3: print(f'  {name} case {k}: ' + '; '.join(diffs) + f'  (inputs {regs})')
        bad += fails > 0
        print(f'{name:24s} {addr:06X}  {"same" if not fails else f"DIFFERS in {fails} of {a.cases}"}')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
