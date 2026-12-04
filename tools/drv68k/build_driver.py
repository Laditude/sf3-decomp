"""The sound driver built from its C: a complete SOUND.ENV (10 Nov 2026; decomp/drv68k/README.md "The whole driver").

    python -I tools/drv68k/build_driver.py SOUND.ENV OUT.ENV [--cflags="-Os -flto"] [--work DIR]

SOUND.ENV is the player's own (driver 2.2.0: S2, S3, the PD). Every decomp/drv68k C file and start.S are compiled
with m68k-elf GCC (tools/drv68k/paths_drv.py; -m68000 -fno-tree-loop-distribute-patterns (loops stay loops, not
memset/memcpy calls) and --cflags: -Os -flto by default, the smallest that fits and as fast as -O2 here; -O2 is 3.4 KB
too big: decomp/drv68k/README.md "Speed") and linked with the layout:

    0x0000-0x03FF  the 256 vectors (top.c; 64-255 are where the host interface starts, filled as the original does)
    0x0400-0x0FFF  the host interface: its initial bytes from SOUND.ENV
    0x1000-0x6FFF  the C: start.S first, the code, its constants, the data the original keeps in its code range
                   (tools/drv68k/drvdata.py, made from SOUND.ENV into DIR/drvdata.c: build-only), its variables, and
                   last the 'SEGA' tag the reset checks
    0x7000-0x7DFF  the work area (with the stack below 0xA000): SOUND.ENV's bytes (zeros)
    0x7E00-0x7FFF  SOUND.ENV's area map, as it is

OUT.ENV gets the 0x7E00-byte image plus the area map; OUT.ENV.syms.json the C's symbols (the tick bench and the Beetle
check use them: main_loop_pass, the cells). DIR (default OUT.ENV.build) keeps the objects, drvdata.c, the linker
script, the map and a disassembly. Prints each region's size and the deepest the stack can go (a static walk of the
disassembly: the main loop's deepest call chain plus the timer interrupt's on top), which must stay above the work
area's data (0x9D80).
"""
import os, re, sys, json, glob, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import drvdata
from paths_drv import TOOLBIN, MINGW_BIN

SRC = os.path.join(ROOT, 'decomp', 'drv68k')
IMAGE = 0x7E00                  # the driver's part of SOUND.ENV; the rest is the area map
CODE = (0x1000, 0x7000)
HOST = (0x400, 0x1000)          # 0x100-0x3FF are vectors 64-255
WORK = (0x7000, IMAGE)

LDS = """/* tools/drv68k/build_driver.py: the C driver's layout */
MEMORY {{
    vectors (r)  : ORIGIN = 0x0000, LENGTH = 0x400
    code (rwx)   : ORIGIN = 0x{c0:04X}, LENGTH = 0x{cl:04X}
}}
ENTRY(drv_start)
SECTIONS {{
    .vectors 0 : {{ KEEP(*(.vectors)) }} > vectors
    .text 0x{c0:04X} : {{ KEEP(*(.text.start)) *(.text .text.*) }} > code
    .rodata : {{ *(.rodata .rodata.*) }} > code
    .data : {{ *(.data .data.*) }} > code
    .bss : {{ *(.bss .bss.*) *(COMMON) }} > code
    .tag : {{ KEEP(*(.drvtag)) }} > code
    /DISCARD/ : {{ *(.comment) *(.note .note.*) }}
}}
{aliases}
"""


def tool(name): return os.path.join(TOOLBIN, f'm68k-elf-{name}.exe')


def run(cmd, env):
    r = subprocess.run(cmd, env=env, capture_output=True, text=True)
    if r.returncode: sys.exit(f'{os.path.basename(cmd[0])} failed:\n{r.stdout}{r.stderr}')
    return r


# loops that clear or copy plain memory stay loops (GCC would turn them into memset/memcpy calls, which the driver
# doesn't have)
NO_LIBCALLS = ['-fno-tree-loop-distribute-patterns']
# GCC 14.2's m68k -ffold-mem-offsets (on at -O2 and -Os) dropped a displacement in the Shining Wisdom driver (3 Dec 2026: `move.b
# (2,A1),(0x80,A0)` stored through (A0)); off for every driver compile (rtest, this build, strict_warnings)
NO_FOLD = ['-fno-fold-mem-offsets']
DATA_END = 0x9D80               # the work area's last data: the 32 note records at 0x9C00 (12 bytes each)
_REGS = re.compile(r'%([ad])(\d)(?:-%([ad])(\d))?')


def _nregs(lst):
    n = 0
    for m in _REGS.finditer(lst):
        a = (m.group(1) == 'a') * 8 + int(m.group(2))
        b = (m.group(3) == 'a') * 8 + int(m.group(4)) if m.group(3) else a
        n += b - a + 1
    return n


def stack_depths(dis):
    """{function: the most stack it and its callees use, return addresses included}, from the image's disassembly.
    A linear walk of each function: pushes and pops of the stack pointer, the deepest point and every call on top
    (direct, or through a register: the function addresses the walk has seen loaded into registers and frame slots,
    copied from one to another; a register whose load the walk hasn't passed, in another branch or an earlier round
    of a loop, stands for every function address it is loaded with anywhere in the function, the deepest counting);
    after a return or a tail jump the walk goes on at the depth the prologue left (GCC's code has one frame per
    function). Conservative for this code: no recursion, no calls through tables"""
    funcs, at, cur = {}, {}, None
    for ln in dis.splitlines():
        m = re.match(r'^([0-9a-f]+) <([\w.]+)>:$', ln)
        if m:
            cur = funcs.setdefault(m.group(2), []); at[int(m.group(1), 16)] = m.group(2); continue
        m = re.match(r'^\s+[0-9a-f]+:\t[0-9a-f ]+\t(.*)$', ln)
        if m and cur is not None: cur.append(m.group(1).strip().replace('%fp', '%a6'))    # objdump's name for A6
    memo, why = {}, {}

    def target(t):
        m = re.search(r'<([\w.]+)>', t)
        if m: return m.group(1) if '+' not in m.group(1) and m.group(1) in funcs else None
        m = re.match(r'#(\d+),', t)
        return at.get(int(m.group(1))) if m else None

    def loads(f):
        """{register: the function addresses it is loaded with anywhere in f} (for a call through a register whose
        load the linear walk didn't pass on its way: another branch, an earlier round of a loop)"""
        out = {}
        for ins in funcs[f]:
            op, _, arg = ins.partition(' ')
            dst = arg.rsplit(',', 1)[-1] if ',' in arg else ''
            if op in ('lea', 'moveal', 'movel') and re.fullmatch(r'%a\d', dst) and target(arg):
                out.setdefault(dst, set()).add(target(arg))
            if op in ('movel', 'moveal') and re.fullmatch(r'%[ad]\d', dst) and re.match(r'#\d+,', arg) and target(arg):
                out.setdefault(dst, set()).add(target(arg))
        for ins in funcs[f]:                            # copies from one register to another
            op, _, arg = ins.partition(' ')
            m = re.fullmatch(r'(%[ad]\d),(%a\d)', arg)
            if op in ('moveal', 'movel') and m and m.group(1) in out:
                out.setdefault(m.group(2), set()).update(out[m.group(1)])
        return out

    def depth(f, seen=()):
        if f in memo: return memo[f]
        if f in seen or f not in funcs: return 0
        off, body, worst, val, slot, prologue = 0, 0, 0, {}, {}, True
        anyload = None
        for ins in funcs[f]:
            op, _, arg = ins.partition(' ')
            push = 0
            if arg.endswith('%sp@-'):
                push = 4 * _nregs(arg[:-6]) if op == 'moveml' else 2 if op[-1] in 'wb' else 4
            elif op == 'pea': push = 4
            elif op == 'linkw': push = 4 - int(arg.split('#')[1])
            elif arg.endswith(',%sp') and op in ('subql', 'subqw', 'subaw', 'subal'): push = int(arg[1:].split(',')[0])
            elif arg.endswith(',%sp') and op == 'lea' and '%sp@(-' in arg:
                push = -int(re.search(r'%sp@\((-?\d+)\)', arg).group(1))
            if push:
                off += push
                if prologue: body = off
                worst = max(worst, off)
                continue
            prologue = False
            dst = arg.rsplit(',', 1)[-1] if ',' in arg else ''
            src = arg.rsplit(',', 1)[0] if ',' in arg else ''
            if arg.startswith('%sp@+,'): off -= 4 * _nregs(arg[6:]) if op == 'moveml' else 2 if op[-1] in 'wb' else 4
            elif op == 'unlk': off = 0
            elif dst == '%sp' and op in ('addql', 'addqw', 'addaw', 'addal', 'addw', 'addl'):
                off -= int(src[1:])
            elif dst == '%sp' and op in ('subql', 'subqw', 'subaw', 'subal'):
                off += int(src[1:]); worst = max(worst, off)
            elif dst == '%sp' and op == 'lea':
                off -= int(re.search(r'%sp@\((-?\d+)\)', arg).group(1)); worst = max(worst, off)
            elif op in ('lea', 'moveal', 'movel') and re.fullmatch(r'%[ad]\d', dst):
                if re.fullmatch(r'%[ad]\d', src): val[dst] = val.get(src)
                elif src.startswith('%a6@('): val[dst] = slot.get(src)
                else: val[dst] = target(arg)
            elif op == 'movel' and dst.startswith('%a6@(') and re.fullmatch(r'%[ad]\d', src):
                slot[dst] = val.get(src)
            if op in ('jsr', 'bsrw', 'bsrs', 'bsrl', 'jbsr'):
                t = target(arg) or (val.get(arg[:3]) if re.fullmatch(r'%a\d@', arg) else None)
                ts = [t] if t else []
                if t is None and re.fullmatch(r'%a\d@', arg):
                    if anyload is None: anyload = loads(f)
                    ts = sorted(anyload.get(arg[:3], ()))
                if not ts: raise SystemExit(f'stack check: {f} calls {arg}, not followed')
                for t in ts:
                    if t == 'drv_start': continue  # start.S: the stack set anew (a restart)
                    d = off + 4 + depth(t, seen + (f,))
                    if d > worst: worst, why[f] = d, t
            elif op in ('jmp', 'braw', 'bras', 'bral', 'jra') and target(arg) and target(arg) != f:
                d = off + depth(target(arg), seen + (f,))
                if d > worst: worst, why[f] = d, target(arg)
                off = body
            elif op in ('rts', 'rte'):
                off = body
        memo[f] = worst
        return worst

    def chain(f):
        out = [f]
        while out[-1] in why: out.append(why[out[-1]])
        return out
    return {f: (depth(f), chain(f)) for f in ('drv_reset', 'main_loop_pass', 'timer_b_interrupt')}


def build(env_bytes, work, cflags='-Os -flto', switches=()):
    """(the 0x8000-byte SOUND.ENV, {symbol: address}, {section: (address, size)})"""
    os.makedirs(work, exist_ok=True)
    env = dict(os.environ, PATH=MINGW_BIN + os.pathsep + os.environ['PATH'])
    opt = cflags.split() + [f'-DOPT_{n}=1' for n in switches]
    common = ['-m68000', '-ffreestanding', '-fno-builtin', '-nostdlib', '-Wall', '-Wno-array-bounds'] + NO_LIBCALLS + NO_FOLD
    data_c = os.path.join(work, 'drvdata.c')
    open(data_c, 'w', newline='\n').write(drvdata.c_source(env_bytes))
    objs = []
    for f in sorted(glob.glob(os.path.join(SRC, '*.c'))) + sorted(glob.glob(os.path.join(SRC, '*.S'))):
        o = os.path.join(work, os.path.basename(f).replace('.', '_') + '.o')
        r = run([tool('gcc')] + common + opt + ['-c', f, '-o', o], env)
        if r.stderr.strip(): print(r.stderr.strip())
        objs.append(o)
    o = os.path.join(work, 'drvdata.o')
    run([tool('gcc')] + common + ['-Os', '-c', data_c, '-o', o], env)
    objs.append(o)
    lds = os.path.join(work, 'driver.ld')
    open(lds, 'w', newline='\n').write(LDS.format(c0=CODE[0], cl=CODE[1] - CODE[0],
                                                  aliases='\n'.join(drvdata.link_aliases())))
    elf = os.path.join(work, 'driver.elf')
    r = run([tool('gcc')] + common + opt + ['-T', lds, '-Wl,--gc-sections', '-Wl,--no-warn-rwx-segments', '-Wl,-Map,' + os.path.join(work, 'driver.map'),
                                            '-o', elf] + objs + ['-lgcc'], env)
    if r.stderr.strip(): print(r.stderr.strip())
    binf = os.path.join(work, 'driver.bin')
    run([tool('objcopy'), '-O', 'binary', elf, binf], env)
    dis = run([tool('objdump'), '-d', elf], env).stdout
    open(os.path.join(work, 'driver.dis'), 'w', newline='\n').write(dis)
    syms = {}
    for ln in run([tool('nm'), elf], env).stdout.splitlines():
        p = ln.split()
        if len(p) == 3: syms[p[2]] = int(p[0], 16)
        elif len(p) == 2 and p[0] in 'wvU': sys.exit(f'{p[1]} is not defined (a weak or missing routine)')
    secs = {}
    for ln in run([tool('objdump'), '-h', elf], env).stdout.splitlines():
        p = ln.split()
        if len(p) >= 7 and p[0].isdigit(): secs[p[1]] = (int(p[3], 16), int(p[2], 16))
    img = bytearray(open(binf, 'rb').read())
    if len(img) > CODE[1]: sys.exit(f'the image runs to 0x{len(img):X}, past 0x{CODE[1]:X}')
    img += bytes(IMAGE - len(img))
    img[HOST[0]:HOST[1]] = env_bytes[HOST[0]:HOST[1]]
    img[WORK[0]:WORK[1]] = env_bytes[WORK[0]:WORK[1]]
    if img[0x400:0x1000] != env_bytes[0x400:0x1000] or any(img[0x7000:IMAGE]): sys.exit('layout check failed')
    return bytes(img) + env_bytes[IMAGE:], syms, secs, stack_depths(dis)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('env'); ap.add_argument('out')
    ap.add_argument('--cflags', default='-Os -flto')
    ap.add_argument('--work')
    ap.add_argument('--preset', help='a preset file (decomp/presets/<name>.txt): its OPT_ switches the driver has are turned on')
    ap.add_argument('--opt', action='append', default=[], help='switch names (comma separated), e.g. FIX_SND_HOLD_PEDAL')
    a = ap.parse_args()
    env_bytes = open(a.env, 'rb').read()
    if len(env_bytes) != 0x8000 or env_bytes[0x1020:0x1029] != b'Ver-2.2.0':
        sys.exit(f'{a.env}: not a 32 KB SOUND.ENV with driver 2.2.0')
    hdr = open(os.path.join(ROOT, 'decomp', 'include', 'options.h'), encoding='utf-8').read()
    drv = set(re.findall(r'^#ifndef OPT_(FIX_SND_\w+)', hdr, re.M))
    want = [n.strip() for o in a.opt for n in o.split(',') if n.strip()]
    if a.preset: want += [l.split('#')[0].strip() for l in open(a.preset, encoding='utf-8')]
    bad = [n for n in want if n.startswith('FIX_SND_') and n not in drv]
    if bad: sys.exit(f'unknown driver switches {bad}')
    sw = sorted({n for n in want if n in drv})     # the engine's other switches are not the driver's
    if sw: print('driver switches on:', ', '.join(sw))
    out, syms, secs, depth = build(env_bytes, a.work or a.out + '.build', a.cflags, sw)
    open(a.out, 'wb').write(out)
    json.dump({k: v for k, v in sorted(syms.items())}, open(a.out + '.syms.json', 'w'), indent=0)
    end = max(s[0] + s[1] for n, s in secs.items() if n in ('.text', '.rodata', '.data', '.bss', '.tag'))
    gen = sum(e - s for s, e, *_ in drvdata.groups())
    print(f'vectors      0x0000-0x03FF  {secs[".vectors"][1]:5d} bytes')
    print(f'host         0x0400-0x0FFF  {HOST[1] - HOST[0]:5d} bytes (from {os.path.basename(a.env)})')
    for n in ('.text', '.rodata', '.data', '.bss', '.tag'):
        if n in secs and secs[n][1]:
            s, z = secs[n]
            print(f'{n:12s} 0x{s:04X}-0x{s + z - 1:04X}  {z:5d} bytes')
    print(f'  (of which the data from SOUND.ENV: {gen} bytes, drvdata.py)')
    print(f'free         0x{end:04X}-0x{CODE[1] - 1:04X}  {CODE[1] - end:5d} bytes')
    print(f'work area    0x7000-0x7DFF  (from {os.path.basename(a.env)}), area map 0x7E00-0x7FFF')
    low = 0xA000 - depth['drv_reset'][0] - 6 - depth['timer_b_interrupt'][0]
    print(f"stack        the main loop {depth['drv_reset'][0]} bytes (a pass {depth['main_loop_pass'][0]}), the timer "
          f"interrupt 6 + {depth['timer_b_interrupt'][0]}: down to 0x{low:04X} at worst, the work area's data ends at "
          f"0x{DATA_END:04X}")
    for f in ('drv_reset', 'timer_b_interrupt'): print('  deepest: ' + ' > '.join(depth[f][1]))
    if low < DATA_END: sys.exit("the stack can reach the work area's data")
    print(f'wrote {a.out} ({len(out)} bytes) and {a.out}.syms.json')


if __name__ == '__main__':
    main()
