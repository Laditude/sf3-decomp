"""The sound driver's routines in C against the original's, one at a time, in tools/m68kemu.py (10 Nov 2026).

    python -I tools/drv68k/rtest.py [ROUTINE ...] [--tests GROUP] [--src FILE.c ...] [--cases 200] [--seed 1]
                                    [--state STATE]

The C (decomp/drv68k/*.c, or --src only those files) is built with m68k-elf GCC (tools/drv68k/build_toolchain.sh;
-m68000 -O2) and linked at 0x80000, past the 512 KB of sound RAM (the interpreter gets 1 MB). Each case starts from a game
state's sound RAM (default: battle 301 after 3,000 frames, music playing), with A5 = the chip and A6 = the work area
as the driver keeps them. The original routine is called with its inputs in its own registers, the C function with
the same inputs as ordinary C arguments (in the order listed). Compared afterwards: all of sound RAM (but the stack
page and the C's own code), the chip's registers, the results and the status register's upper byte.

The tests: decomp/drv68k/tests_<GROUP>.py, each defining TESTS = {name: spec} (--tests GROUP: only that file's).
A spec is a dict:
    addr      the original routine's address
    func      the C function's name
    inputs    [(register, draw)]: draw is 'buf' (a pointer to 16 random bytes at 0x7F000), an int, or a function of
              a random.Random giving the value
    results   None; one register ('d0', 'a0', ...), compared with the C's return value; 'z' (the original's Z flag,
              compared with the C returning 0); or a list of registers, for which the C gets one more argument, a
              pointer to u32 slots (0x7F800) where it stores them in that order
    scramble  [(lo, hi)]: memory filled with random bytes before each case (the memory the routine reads and writes;
              a state's RAM often holds zeros there, which hides a write to the wrong byte)
    cases     (optional) cases for this routine instead of --cases
    chip      (optional) True: the chip's registers filled with random bytes before each case (the same in both
              runs), so a read-modify-write's mask and a "chip answered" path are compared too (default: zeros)
    code_at   (optional) where the C is linked for this test (default 0x7C000): elsewhere for a routine that writes
              over that memory (0x243A's RAM test runs through 0x10000-0x7FFFF: 0xE000)
    state     (optional) the game state whose sound RAM this test starts from (a routine that only makes sense in
              one: 0x4E28 waits on slots that the default state keeps busy)
    steps     (optional) the instruction limit per call (default 2,000,000)
    sp        (optional) the stack pointer for the calls (default 0x9F00): elsewhere for a routine that clears the
              stack's own page (0x3B4A clears 0x7000-0x9FC3; 0x7EF00 is free sound RAM below the test buffers)
    skip      (optional) [(lo, hi)]: RAM not compared (0x1714: the original nops its own code at 0x29DC, which the C
              doesn't have; its decision is a C variable, compared by `check`)
    check     (optional) fn(original cpu, C cpu, C symbols) -> [differences]: a comparison of its own
    fix       (optional) fn(ram): run on each case's RAM after the scramble, to keep values the driver itself keeps in
              range there (e.g. the mixer fade record's current values, 0-0x7F)
The data the original keeps in its code range (tools/drv68k/drvdata.py) is read by the C through symbols: here they are
the original's addresses, so both read and the scrambles reach the same memory. The C's own copies of what the
original keeps in its code (drv_midi_log: whether 0x29DC is nopped) are set from each case's RAM before both calls.
--cflags=FLAGS builds the C with other flags (the driver image's are -Os -flto, build_driver.py; LTO would inline
the routines away, so --cflags=-Os is the check of its code); the default is -O2.
A test passes when every case is the same; check that it can fail too (plant a wrong offset in the C: a test whose
scramble misses the routine's memory passes anything).
"""
import os, sys, random, argparse, subprocess, tempfile, importlib.util, glob
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, HERE)
from m68kemu import M68K, Z, Stop, Illegal, AddressError
import tickbench, drvdata, build_driver
from paths_drv import TOOLBIN, MINGW_BIN

SRC = os.path.join(ROOT, 'decomp', 'drv68k')
OUT = os.path.join(os.path.dirname(ROOT), '..', 'Work', 'sound_driver', 'c_build')
CODE_AT = 0x80000          # past the 512 KB of sound RAM: the interpreter is given 1 MB (the sound CPU's window)
BUF = 0x7F000
OUTBUF = 0x7F800
STACK_PAGE = (0x9D80, 0xA000)                # the stack (SP 0x9F00 for the calls; the driver's own starts at 0xA000):
                                             # down to the work area's last data (the note records end at 0x9D80), as
                                             # the C's frames go deeper than the original's (-Os: 285 bytes in 0x29C2)
STATE = os.path.join(os.path.dirname(ROOT), '..', 'Work', 'runs', 'scenes', 'sc4_end.state')


def load_tests(group=None):
    tests = {}
    for f in sorted(glob.glob(os.path.join(SRC, 'tests_*.py'))):
        g = os.path.basename(f)[6:-3]
        if group and g != group: continue
        spec = importlib.util.spec_from_file_location('tests_' + g, f)
        m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
        tests.update(m.TESTS)
    return tests


def build(srcs=None, code_at=CODE_AT, cflags='-O2'):
    """compile and link the C (all files: and start.S) at code_at: (binary, {symbol: address})"""
    os.makedirs(OUT, exist_ok=True)
    out = tempfile.mkdtemp(dir=OUT)              # one per run: agents build at the same time
    env = dict(os.environ, PATH=MINGW_BIN + os.pathsep + os.environ['PATH'])
    gcc = os.path.join(TOOLBIN, 'm68k-elf-gcc.exe')
    files = [os.path.join(SRC, f) for f in srcs] if srcs else sorted(glob.glob(os.path.join(SRC, '*.c')))
    if not srcs: files += sorted(glob.glob(os.path.join(SRC, '*.S')))     # start.S goes with top.c (all files)
    opt = cflags.split()
    objs = []
    for f in files:
        o = os.path.join(out, os.path.basename(f).replace('.', '_') + '.o')
        r = subprocess.run([gcc, '-m68000'] + opt + ['-ffreestanding', '-fno-builtin', '-nostdlib', '-Wall']
                           + build_driver.NO_LIBCALLS + build_driver.NO_FOLD + ['-c', f,
                            '-o', o], env=env, capture_output=True, text=True)
        if r.returncode: sys.exit(f'compile {f}:\n{r.stderr}')
        if r.stderr.strip(): print(r.stderr.strip())
        objs.append(o)
    elf = os.path.join(out, 'drv.elf')
    r = subprocess.run([gcc, '-m68000', '-nostdlib', '-Wl,-Ttext=0x%X' % code_at, '-Wl,-e,0', '-o', elf] + objs
                       + drvdata.defsyms() + (opt if '-flto' in opt else []) + ['-lgcc'], env=env, capture_output=True,
                       text=True)
    if r.returncode: sys.exit(f'link:\n{r.stderr}')
    binf = os.path.join(out, 'drv.bin')
    subprocess.run([os.path.join(TOOLBIN, 'm68k-elf-objcopy.exe'), '-O', 'binary', '-j', '.text', '-j', '.rodata',
                    elf, binf], check=True, env=env)
    syms = {}
    nm = subprocess.run([os.path.join(TOOLBIN, 'm68k-elf-nm.exe'), elf], capture_output=True, text=True, env=env).stdout
    for ln in nm.splitlines():
        p = ln.split()
        if len(p) == 3 and p[1] in 'TtDdBbRrA': syms[p[2]] = int(p[0], 16)
    code = open(binf, 'rb').read()
    if code_at == CODE_AT and CODE_AT + len(code) > 0x100000: sys.exit(f'the C ({len(code)} bytes) is past 1 MB')
    return code, syms


def run_case(ram, code, addr, regs, args, c_func=None, syms=None, chip=None, sp=0x9F00, code_at=CODE_AT,
             steps=2_000_000, cells=()):
    cpu = M68K(ram, ram_size=0x100000)
    cpu.max_steps = steps
    cpu.ram[code_at:code_at + len(code)] = code
    for a, v in cells: cpu.ram[a:a + len(v)] = v
    if chip: cpu.scsp[:] = chip
    cpu.a[5], cpu.a[6], cpu.a[7] = 0x100000, 0x7000, sp
    cpu.sr = 0x2000
    if c_func is None:
        for r, v in regs.items(): (cpu.d if r[0] == 'd' else cpu.a)[int(r[1])] = v & 0xFFFFFFFF
        cpu.call(addr)
    else:
        if c_func not in syms: sys.exit(f'{c_func}: not in the C build')
        for v in reversed(args): cpu.push32(v & 0xFFFFFFFF)
        cpu.call(syms[c_func])
        cpu.a[7] = (cpu.a[7] + 4 * len(args)) & 0xFFFFFFFF
    return cpu


def reg(cpu, r): return (cpu.d if r[0] == 'd' else cpu.a)[int(r[1])]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('routines', nargs='*'); ap.add_argument('--tests')
    ap.add_argument('--src', type=lambda s: [x for x in s.split(',') if x], help='C files, comma-separated')
    ap.add_argument('--state', default=STATE)
    ap.add_argument('--cases', type=int, default=200); ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--cflags', default='-O2', help="the C's optimisation flags (the image's: '-Os -flto')")
    a = ap.parse_args()
    tests = load_tests(a.tests)
    builds = {CODE_AT: build(a.src, cflags=a.cflags)}
    rams = {a.state: tickbench.sound_state(a.state)[0]}
    bad = 0
    for name in a.routines or sorted(tests):
        t = tests[name]
        at = t.get('code_at', CODE_AT)
        if at not in builds: builds[at] = build(a.src, at, a.cflags)
        code, syms = builds[at]
        res = t.get('results')
        rnd = random.Random(a.seed)
        st = t.get('state', a.state)
        if st not in rams: rams[st] = tickbench.sound_state(st)[0]
        ram0 = rams[st]
        fails, n = 0, t.get('cases', a.cases)
        for k in range(n):
            ram = bytearray(ram0)
            ram[BUF:BUF + 16] = bytes(rnd.randrange(256) for _ in range(16))
            for lo, hi in t.get('scramble', []): ram[lo:hi] = bytes(rnd.randrange(256) for _ in range(hi - lo))
            if t.get('fix'): t['fix'](ram)
            regs, args = {}, []
            for r, draw in t['inputs']:
                v = BUF if draw == 'buf' else draw if isinstance(draw, int) else draw(rnd)
                regs[r] = v; args.append(v)
            if isinstance(res, list): args.append(OUTBUF)
            chip = bytes(rnd.randrange(256) for _ in range(0x1000)) if t.get('chip') else None
            sp = t.get('sp', 0x9F00)
            cells = [(syms[s], v) for s, v in drvdata.c_cells(ram) if s in syms]
            kw = dict(chip=chip, sp=sp, code_at=at, steps=t.get('steps', 2_000_000), cells=cells)
            try:
                o = run_case(bytes(ram), code, t['addr'], regs, args, **kw)
            except (Stop, Illegal, AddressError) as e:
                print(f'  {name} case {k}: the ORIGINAL stopped: {e}'); fails += 1; continue
            try:
                c = run_case(bytes(ram), code, t['addr'], regs, args, t['func'], syms, **kw)
            except (Stop, Illegal, AddressError) as e:
                fails += 1
                if fails <= 3: print(f'  {name} case {k}: the C stopped: {e}')
                continue
            diffs = []
            stack = STACK_PAGE if sp == 0x9F00 else (sp - 0x100, sp + 0x100)
            skip = sorted([stack, (OUTBUF, OUTBUF + 0x40)] + t.get('skip', []))   # the calls' stack; the C's result slots
            spans, at0 = [], 0
            for s, e in skip: spans.append((at0, s)); at0 = max(at0, e)
            spans.append((at0, 0x80000))
            for lo, hi in spans:
                if lo >= hi: continue
                if o.ram[lo:hi] != c.ram[lo:hi]:
                    i = next(j for j in range(lo, hi) if o.ram[j] != c.ram[j])
                    diffs.append(f'RAM {i:05X} {o.ram[i]:02X}/{c.ram[i]:02X}')
            if o.scsp != c.scsp:
                i = next(j for j in range(len(o.scsp)) if o.scsp[j] != c.scsp[j])
                diffs.append(f'chip register {0x100000 + i:06X} {o.scsp[i]:02X}/{c.scsp[i]:02X}')
            if res == 'z':
                if bool(o.sr & Z) != (c.d[0] == 0): diffs.append(f'Z {bool(o.sr & Z)}/result {c.d[0]:X}')
            elif isinstance(res, list):
                for i, r in enumerate(res):
                    cv = c.rl(OUTBUF + 4 * i)
                    if reg(o, r) != cv: diffs.append(f'{r} {reg(o, r):X}/{cv:X}')
            elif res and reg(o, res) != c.d[0]:
                diffs.append(f'{res} {reg(o, res):X}/{c.d[0]:X}')
            if (o.sr & 0xFF00) != (c.sr & 0xFF00): diffs.append(f'SR {o.sr:04X}/{c.sr:04X}')
            if t.get('check'): diffs += t['check'](o, c, syms)
            if diffs:
                fails += 1
                if fails <= 3: print(f'  {name} case {k}: ' + '; '.join(diffs) + '  (inputs '
                                     + ' '.join(f'{r}={v:X}' for r, v in regs.items()) + ')')
        bad += fails > 0
        print(f'{name:28s} {t["addr"]:06X}  {"same" if not fails else f"DIFFERS in {fails} of {n}"}')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
