"""The cartridge code block in the SH-2 interpreter (cart1, 6 Dec 2026; decomp/include/cart_map.h "the code block"): the block
tools/decomp/cart_build.py makes, loaded where x002_main loads it, and called the way a module calls it.

    python -I emu/cart_code_sh2test.py [--out DIR]

1. _CART.BIN built (cart_build.py: header, table, the test function's checks);
2. a caller compiled with the modules' flags from cart_map.h's own macros (t_load: CART_CODE_LOAD as x002_main has it;
   t_call: CART_CODE_READY and CART_CALL as x013_turn_end has them), linked in work RAM-H;
3. tools/sh2emu.py: work RAM-H, the 4 MB cartridge (0x02400000; the interpreter folds the cache-through mirror 0x22400000 onto it)
   and the cartridge's ID byte (0x24FFFFFF). 1ST's whole-file load (0x060124F4) is a stub that copies the file (id 1208) to its
   address. With the ID byte 0x5C: t_load loads the block once, to 0x22424000; t_call(64 bytes) returns their sum; the same
   function called at its cached address, its cache-through address and from a copy in work RAM-H returns the same; the
   instructions each takes are counted (sh2emu is not cycle-accurate: instructions, not cycles). With the ID byte 0xFF (no
   cartridge): t_load loads nothing and t_call returns -1 without reading the block.
Exit 0 when every check passes. Writes DIR/result.txt (default D:/SF3Sync/tmp/cart1_sh2test)."""
import os, sys, struct, shutil, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp')]
import hybrid
import cart_build
from sh2emu import SH2, s32

LOAD_FILE, FILE_ID, CALLER_AT, DATA_AT, COPY_AT = 0x060124F4, 1208, 0x06090000, 0x06092000, 0x06093000
CALLER = r'''#include "sf3.h"
#include "cart_map.h"
#include "cart_test.h"
s32 t_call(const u8 *p, s32 n)
{
    if (!CART_CODE_READY()) return -1;
    return CART_CALL(cart_test_sum, s32, (const u8 *, s32))(p, n);
}
void t_load(void)
{
    CART_CODE_LOAD();
}
'''
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, t):
    checks.append(bool(ok)); say(('PASS ' if ok else 'FAIL ') + t)


def caller(work):
    """the caller linked at CALLER_AT -> (bytes, {symbol: address})"""
    c, o, ld, elf, b = (os.path.join(work, n) for n in ('t.c', 't.o', 't.ld', 't.elf', 't.bin'))
    open(c, 'w', encoding='utf-8', newline='\n').write(CALLER)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, f'-DCART_CODE_FILE={FILE_ID}', '-I', cart_build.INC, '-c', c, '-o', o])
    open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(
        [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        + ['SECTIONS {', f'  . = 0x{CALLER_AT:08X};', '  .text : { *(.text*) }', '  .rodata : { *(.rodata*) }',
           '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']) + '\n')
    hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, o])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', elf, b])
    syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in hybrid.run([hybrid.tool('nm'), elf]).splitlines()) if len(p) == 3}
    return open(b, 'rb').read(), syms


def machine(block, code, idbyte):
    cpu = SH2()
    cpu.map(0x06000000, 0x100000)
    cpu.map(0x02400000, 0x400000)
    idr = cpu.map(0x04FFF000, 0x1000)
    idr.b[0xFFF] = idbyte
    cpu.write_bytes(CALLER_AT, code)
    loads = []

    def load_file(c):
        loads.append((c.r[4], c.r[5]))
        if c.r[4] == FILE_ID: c.write_bytes(c.r[5], block)
        c.r[0] = 16
    cpu.stubs[LOAD_FILE] = load_file
    cpu.r[15] = 0x06001000
    return cpu, loads


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/tmp/cart1_sh2test')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    path = cart_build.build(os.path.join(a.out, 'block'))
    block = open(path, 'rb').read()
    H = cart_build.H
    work = tempfile.mkdtemp(prefix='cartt_', dir=a.out)
    try:
        code, syms = caller(work)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    say(f'the block: {len(block)} bytes ({struct.unpack_from(">I", block, 8)[0]} used); the caller: {len(code)} bytes at {CALLER_AT:#x}')
    data = bytes((i * 37 + 11) & 0xFF for i in range(64))
    want = sum(data)
    # 1. with the cartridge
    cpu, loads = machine(block, code, 0x5C)
    cpu.write_bytes(DATA_AT, data)
    cpu.call(syms['_t_load'])
    check(loads == [(FILE_ID, H['CART_CODE_ADDR'])], f'CART_CODE_LOAD with the cartridge: one whole-file load of file {FILE_ID} to '
          f'{H["CART_CODE_ADDR"]:#x} ({[(i, hex(t)) for i, t in loads]})')
    got = cpu.read_bytes(H['CART_CODE_ADDR'], len(block))
    check(got == block, 'the cartridge holds the block byte for byte (read through the cache-through mirror)')
    fn = cpu.rl(H['CART_CODE_RUN'] + H['CART_CODE_HDR'])
    s0 = cpu.steps
    r = cpu.call(syms['_t_call'], DATA_AT, 64)
    n_call = cpu.steps - s0
    check(r == want, f't_call (CART_CODE_READY, CART_CALL through the table entry {fn:#x}) returns {r}, the sum is {want} ({n_call} instructions)')
    tsz = next((int(p[1], 16) for p in (ln.split() for ln in open(os.path.join(a.out, 'block', 'cart.map')))
                if len(p) == 4 and p[3] == '_cart_test_sum'), None)
    cpu.write_bytes(COPY_AT, cpu.read_bytes(fn, H['CART_TEST_COPY']))
    res = {}
    for name, at in (('cached mirror', fn), ('cache-through mirror', fn | 0x20000000), ('copy in work RAM-H', COPY_AT)):
        s0 = cpu.steps
        res[name] = (cpu.call(at, DATA_AT, 64), cpu.steps - s0)
    say('the test function called directly: ' + '; '.join(f'{k} {v[0]} ({v[1]} instructions)' for k, v in res.items()))
    check(all(v[0] == want for v in res.values()), f'the same sum from the three places ({tsz} bytes of code)')
    check(len({v[1] for v in res.values()}) == 1, 'the same instructions from the three places (the bytes are position-independent)')
    # 2. without the cartridge
    cpu, loads = machine(block, code, 0xFF)
    cpu.write_bytes(DATA_AT, data)
    reads = []
    cpu.read_hook = lambda ad, n, v: reads.append(ad) if 0x02400000 <= ad < 0x02800000 else None
    cpu.call(syms['_t_load'])
    check(loads == [], 'CART_CODE_LOAD without the cartridge (ID byte 0xFF): nothing loaded')
    r = s32(cpu.call(syms['_t_call'], DATA_AT, 64))
    check(r == -1 and not reads, f't_call without the cartridge: -1 (CART_CODE_READY false), no read of the cartridge ({len(reads)})')
    ok = all(checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
