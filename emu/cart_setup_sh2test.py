"""The shared cartridge set-up and the ID checks in the SH-2 interpreter (cart2, 6 Dec 2026; decomp/include/cart_map.h cart_setup(),
registry_specials.h spec_block_load()):

    python -I emu/cart_setup_sh2test.py [--out DIR]

A caller compiled with the modules' flags (the same functions 1ST's s1st_cd_init and X002's x002_main use), run in tools/sh2emu.py
with the ID byte 0x24FFFFFF = 0x5C (the 4 MB cartridge) and = 0xFF (none):
1. cart_setup with the cartridge: returns 1; the initialisation word 1 written at 0x257EFFFE, the A-bus set register 0x25FE00B0 =
   0x23301FF0, the refresh 0x25FE00B8 = 0x13, the two end-of-map words written and read back (Technical Bulletin 47);
2. cart_setup without: returns 0 and touches nothing but the ID byte (no read, no write on the A-bus or the SCU);
3. spec_block_load (OPT_SPECIALS_CART 1, the block on the cartridge) with the cartridge: the block's part load (file 1209 to
   0x22410000) and then the clear of a block with no magic; without: no load, no clear, no read or write of the cartridge.
Exit 0 when every check passes. Writes DIR/result.txt (default D:/SF3Sync/tmp/cart2_sh2test)."""
import os, sys, shutil, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp')]
import hybrid
import cart_build
from sh2emu import SH2

CALLER_AT, BLOCK_FILE = 0x06090000, 1209
PART_LOAD, WORD_CLEAR = 0x06012510, 0x0601706C
CALLER = r'''#include "sf3.h"
#include "registry_specials.h"
#include "cart_map.h"
s32 t_setup(void)
{
    return cart_setup();
}
void t_spec(void)
{
    SPEC_BLOCK_LOAD();
}
'''
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, t):
    checks.append(bool(ok)); say(('PASS ' if ok else 'FAIL ') + t)


def caller(work):
    c, o, ld, elf, b = (os.path.join(work, n) for n in ('t.c', 't.o', 't.ld', 't.elf', 't.bin'))
    open(c, 'w', encoding='utf-8', newline='\n').write(CALLER)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DOPT_EXTENDED_SPECIALS=1', '-DOPT_SPECIALS_CART=1', f'-DSPEC_BLOCK_FILE={BLOCK_FILE}',
                '-I', cart_build.INC, '-c', c, '-o', o])
    open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(
        [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        + ['SECTIONS {', f'  . = 0x{CALLER_AT:08X};', '  .text : { *(.text*) }', '  .rodata : { *(.rodata*) }',
           '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']) + '\n')
    hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, o])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', elf, b])
    syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in hybrid.run([hybrid.tool('nm'), elf]).splitlines()) if len(p) == 3}
    return open(b, 'rb').read(), syms


def machine(code, idbyte):
    cpu = SH2()
    cpu.map(0x06000000, 0x100000)
    cpu.map(0x02400000, 0x400000)                  # the cartridge (folded mirror of 0x22400000)
    idr = cpu.map(0x04FFF000, 0x1000)
    idr.b[0xFFF] = idbyte
    cpu.write_bytes(CALLER_AT, code)
    ev = {'w': [], 'r': [], 'load': [], 'clear': []}
    # (only the cartridge, the A-bus and the SCU: not the work RAM, where the code, its literals and its stack are)
    cpu.write_hook = lambda a, n, v: ev['w'].append((a, n, v)) if a < 0x06000000 or a >= 0x07000000 else None
    cpu.read_hook = lambda a, n, v: ev['r'].append((a, n, v)) if a < 0x06000000 or a >= 0x07000000 else None

    def part_load(c):
        ev['load'].append((c.r[4], c.r[5], c.r[6], c.r[7]))
        c.r[0] = 0
    def clear(c):
        ev['clear'].append((c.r[4], c.r[5]))
    cpu.stubs[PART_LOAD] = part_load
    cpu.stubs[WORD_CLEAR] = clear
    cpu.r[15] = 0x06001000
    return cpu, ev


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/tmp/cart2_sh2test')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    work = tempfile.mkdtemp(prefix='cart2t_', dir=a.out)
    try:
        code, syms = caller(work)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    say(f'the caller: {len(code)} bytes at {CALLER_AT:#x}')
    A = lambda ev, kind, lo, hi: [e for e in ev[kind] if lo <= e[0] < hi]
    # 1. set-up with the cartridge
    cpu, ev = machine(code, 0x5C)
    r = cpu.call(syms['_t_setup'])
    w = {a: v for a, n, v in ev['w']}
    check(r == 1, f'cart_setup with the 4 MB cartridge returns {r}')
    check(w.get(0x057EFFFE) == 1 and any(e[:2] == (0x057EFFFE, 2) for e in ev['w']), 'initialisation word 1 written as a word at 0x257EFFFE')
    check(w.get(0x05FE00B0) == 0x23301FF0 and w.get(0x05FE00B8) == 0x13, 'A-bus set register 0x25FE00B0 = 0x23301FF0, refresh 0x25FE00B8 = 0x13')
    check(w.get(0x027F0000) == 0x12345678 and w.get(0x027FFFFC) == 0x9ABCDEF0
          and cpu.rl(0x027F0000) == 0x12345678 and cpu.rl(0x027FFFFC) == 0x9ABCDEF0, 'the two end-of-map words written and read back')
    order = [a for a, n, v in ev['w']]
    check(order.index(0x057EFFFE) < order.index(0x05FE00B0) < order.index(0x05FE00B8) < order.index(0x027F0000), 'in the Bulletin 47 order')
    # 2. without the cartridge
    cpu, ev = machine(code, 0xFF)
    r = cpu.call(syms['_t_setup'])
    check(r == 0 and ev['w'] == [], f'cart_setup without the cartridge (ID byte 0xFF): returns {r}, {len(ev["w"])} writes')
    check([e[0] for e in ev['r']] == [0x04FFFFFF], f'... and reads only the ID byte ({[hex(e[0]) for e in ev["r"]]})')
    # 3. the specials block's own check
    cpu, ev = machine(code, 0x5C)
    cpu.call(syms['_t_spec'])
    check(ev['load'] == [(BLOCK_FILE, 0x22410000, 0, 0x1800)] and len(ev['clear']) == 1,
          f'spec_block_load with the cartridge: part load {[(i, hex(t), o, b) for i, t, o, b in ev["load"]]}, then the clear of a block with no magic ({ev["clear"]})')
    cpu, ev = machine(code, 0xFF)
    cpu.call(syms['_t_spec'])
    check(ev['load'] == [] and ev['clear'] == [] and ev['w'] == [] and [e[0] for e in ev['r']] == [0x04FFFFFF],
          f'spec_block_load without the cartridge: no load, no clear, no write, only the ID byte read ({len(ev["w"])} writes, {len(ev["r"])} reads)')
    ok = all(checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
