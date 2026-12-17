"""The Bestiary Trackers' state, hits and save block in the SH-2 interpreter (fu3, 8 Dec 2026; decomp/include/bestiary_trackers.h and
the su_bt body of decomp/include/save_unified.h, OPT_BESTIARY_TRACKERS): the engine's own C compiled with the modules' flags and run in
tools/sh2emu.py with the 4 MB cartridge mapped (the interpreter folds the cache-through mirror 0x22400000 onto it), the cartridge's ID byte,
work RAM-H and stubs for 1ST's memcpy / memset.

    python -I emu/bestiary_trackers_sh2test.py [--out DIR]

The hits, the buffer and the ids are a test's own numbers (SYNTHETIC: what X013 would pass, never the disc's); the lists are the build's
(bestiary_ids.h). Checks:
 1. the slots: every listed id of each scenario has a record, an unlisted id and the Premium Disc (3) have none; the three regions do not
    overlap and fill BT_DATA exactly; a power-on cartridge (any bytes) is cleared before the first use;
 2. a hit: Damage Dealt (kind 1) and Damage Taken (kind 2) add the whole amount (overkill included), Defeated counts a kill of the type,
    Losses sets bit n for character n (once however often it fell), the caps are 9,999 / 9,999 / 999, and the same id in another scenario
    keeps its own record (BT5 A);
 3. save: su_bt op 1 writes block {5, version 1, u16 BT_DATA} + the state after its head, every other byte of the file untouched; the mark's
    content bit is 2;
 4. load and carry: op 0 puts the block back (the state cleared first and equal to the saved one after), a block of another size is
    ignored (state cleared), a file with no mark (an original) clears the state; a carry-over is the same op on the next scenario's file;
 5. without the cartridge (ID byte 0xFF): no read or write of the cartridge in any call, bt_rec returns 0, op 1 writes a zero block.
Exit 0 when every check passes. Writes DIR/result.txt (default D:/SF3Sync/tmp/fu3_bt_sh2test)."""
import os, sys, shutil, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp')]
import hybrid
from sh2emu import SH2

CALLER_AT, BUF_AT = 0x06090000, 0x06100000
BT = 0x227F0800                                         # CART_BT_ADDR
ID_BYTE = 0x04FFFFFF
CALLER = r'''#define SU_HELPERS
#include "sf3.h"
#include "banks.h"
#include "save_unified.h"
void t_bt(u8 *buf, s32 op) { su_bt_body(buf, op); }
s32 t_hit(s32 scen, s32 kind, s32 mon, s32 chr, s32 amount, s32 died) { return bt_hit(scen, kind, mon, chr, amount, died); }
u8 *t_rec(s32 scen, s32 id) { return bt_rec(scen, id); }
void t_clear(void) { bt_clear(); }
s32 t_blockbytes(void) { return SU_BT_BLOCK; }
s32 t_blocksat(void) { return SU_BLOCKS_AT; }
'''
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, t):
    checks.append(bool(ok)); say(('PASS ' if ok else 'FAIL ') + t)


def caller(work):
    c, o, ld, elf, b = (os.path.join(work, n) for n in ('t.c', 't.o', 't.ld', 't.elf', 't.bin'))
    open(c, 'w', encoding='utf-8', newline='\n').write(CALLER)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DOPT_BESTIARY_TRACKERS=1', '-DOPT_SAVE_UNIFIED=1', '-I', os.path.join(ROOT, 'decomp', 'include'),
                '-c', c, '-o', o])
    open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(
        [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        + ['SECTIONS {', f'  . = 0x{CALLER_AT:08X};', '  .text : { *(.text*) }', '  .rodata : { *(.rodata*) }',
           '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']) + '\n')
    hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, o])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', elf, b])
    syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in hybrid.run([hybrid.tool('nm'), elf]).splitlines()) if len(p) == 3}
    return open(b, 'rb').read(), syms


class World:
    def __init__(self, code, idbyte=0x5C):
        self.cpu = cpu = SH2()
        cpu.map(0x06000000, 0x200000)
        cpu.map(0x02400000, 0x400000)
        idr = cpu.map(0x04FFF000, 0x1000)
        idr.b[0xFFF] = idbyte
        cpu.write_bytes(CALLER_AT, code)
        cpu.r[15] = 0x06080000
        self.cart_touch = []
        cpu.stubs[0x06020F08] = self._memcpy
        cpu.stubs[0x06020EB4] = self._memset
        if idbyte != 0x5C:
            cpu.read_hook = cpu.write_hook = lambda ad, n, v: self.cart_touch.append(ad) if 0x02400000 <= (ad & 0x1FFFFFFF) < 0x02800000 else None

    def _memcpy(self, c):
        d, s, n = c.r[4], c.r[5], c.r[6]
        c.write_bytes(d, c.read_bytes(s, n)); c.r[0] = d

    def _memset(self, c):
        d, v, n = c.r[4], c.r[5], c.r[6]
        c.write_bytes(d, bytes([v & 0xFF]) * n); c.r[0] = d


def ids_of(name):
    """the build's list from bestiary_ids.h"""
    t = open(os.path.join(ROOT, 'decomp', 'include', 'bestiary_ids.h'), encoding='utf-8').read()
    i = t.index('#define BT_IDS_' + name)
    j = t.index('#define', i + 10) if '#define' in t[i + 10:] else t.index('#endif')
    body = t[i:j].replace(chr(92), ' ')
    return [int(x, 16) for x in body.replace(',', ' ').split() if x.startswith('0x')]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/tmp/fu3_bt_sh2test')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    work = tempfile.mkdtemp(prefix='bt_', dir=a.out)
    try:
        code, syms = caller(work)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    f = lambda n: syms['_' + n]
    hit = lambda cpu, sc, kind, mon, chr_, amount, died: cpu.call(f('t_hit'), sc, kind, mon, chr_, stack_args=(amount, died))
    say(f'the caller: {len(code)} bytes at {CALLER_AT:#x}')
    L = {0: ids_of('S3'), 1: ids_of('S1'), 2: ids_of('S2')}
    total = sum(len(v) for v in L.values())
    W = World(code)
    cpu = W.cpu
    blk, at = cpu.call(f('t_blockbytes')), cpu.call(f('t_blocksat'))
    bd = total * 14
    check(blk == 4 + bd and at == 0x49BC, f'SU_BT_BLOCK {blk} bytes (4 + {bd}: {total} records of 14), the blocks at +{at:#x}')
    check((len(L[0]), len(L[1]), len(L[2])) == (112, 106, 121), f'the lists: S3 {len(L[0])}, S1 {len(L[1])}, S2 {len(L[2])} ids')

    # 1. the slots
    cpu.write_bytes(BT, bytes([0xA5]) * 0x40)                          # a cartridge never written
    r = cpu.call(f('t_rec'), 0, L[0][0])
    check(r == BT + 8 and cpu.rl(BT) == 0x4254524B and cpu.rl(BT + 4) == (1 << 16 | total) and cpu.rb(BT + 8) == 0,
          f'power-on bytes cleared (head {cpu.rl(BT):#x} {cpu.rl(BT + 4):#x}); S3\'s first id has the first record ({r:#x})')
    addrs = {}
    for sc, ids in L.items():
        for i in ids:
            addrs.setdefault(cpu.call(f('t_rec'), sc, i), (sc, i))
    check(len(addrs) == total and min(addrs) == BT + 8 and max(addrs) == BT + 8 + 14 * (total - 1),
          f'{total} listed ids -> {len(addrs)} distinct records, the first at +8, the last at +{max(addrs) - BT:#x} (BT_BYTES {8 + bd})')
    unl = [i for i in range(256) if i not in L[0]][0]
    check(cpu.call(f('t_rec'), 0, unl) == 0 and cpu.call(f('t_rec'), 3, L[0][0]) == 0 and cpu.call(f('t_rec'), 1, 0xFE) == 0,
          'an unlisted id and the Premium Disc (3) have no record')

    # 2. hits
    mon = L[0][5]
    both = [i for i in L[0] if i in L[1]][0]
    cpu.call(f('t_clear'))
    h = hit(cpu, 0, 1, mon, 3, 40, 0)
    rec = cpu.call(f('t_rec'), 0, mon)
    check(h == 1 and cpu.rw(rec) == 40 and cpu.rw(rec + 2) == 0 and cpu.rw(rec + 4) == 0, 'Dealt: a force member does 40 to the type')
    hit(cpu, 0, 1, mon, 3, 90, 1)
    check(cpu.rw(rec) == 130 and cpu.rw(rec + 4) == 1, f'a 90-damage blow that kills (overkill counts whole): Dealt {cpu.rw(rec)} = 130, Defeated {cpu.rw(rec + 4)}')
    hit(cpu, 0, 2, mon, 9, 25, 0)
    check(cpu.rw(rec + 2) == 25 and cpu.rw(rec) == 130, f'Taken: the type hit member 9 for 25 (Taken {cpu.rw(rec + 2)})')
    hit(cpu, 0, 2, mon, 9, 10, 1)
    hit(cpu, 0, 2, mon, 9, 10, 1)
    hit(cpu, 0, 2, mon, 59, 1, 1)
    hit(cpu, 0, 2, mon, 60, 1, 1)                                   # an id past the roster's 60: nothing in Losses
    bits = cpu.read_bytes(rec + 6, 8)
    check(bits[1] == 0x02 and bits[7] == 0x08 and sum(bin(x).count('1') for x in bits) == 2 and cpu.rw(rec + 4) == 1,
          f'Losses: characters 9 and 59 once each ({bits.hex()}); character 9 falling twice is still one bit; Defeated untouched')
    hit(cpu, 0, 1, mon, 3, 9999, 1)
    for _ in range(1100): hit(cpu, 0, 1, mon, 3, 0, 1)
    check(cpu.rw(rec) == 9999 and cpu.rw(rec + 4) == 999, f'caps: Dealt {cpu.rw(rec)} (9,999), Defeated {cpu.rw(rec + 4)} (999)')
    hit(cpu, 0, 2, mon, 3, 60000, 0)
    hit(cpu, 0, 2, mon, 3, 60000, 0)
    check(cpu.rw(rec + 2) == 9999, f'Taken stops at {cpu.rw(rec + 2)} (9,999)')
    r1 = cpu.call(f('t_rec'), 1, both)
    check(r1 != cpu.call(f('t_rec'), 0, both) and cpu.rw(r1) == 0, f'id {both:#x} is in S3 and S1: separate records, S1\'s untouched (BT5 A)')

    # 3. save
    buf = bytearray(0x6200 + 0x1400)
    for i in range(len(buf)): buf[i] = (i * 7 + 3) & 0xFF
    buf[0:4] = (0x5F18 + blk - 8).to_bytes(4, 'big')
    base = bytes(buf)
    cpu.write_bytes(BUF_AT, base)
    saved = cpu.read_bytes(BT, 8 + bd)
    cpu.call(f('t_bt'), BUF_AT, 1)
    out = cpu.read_bytes(BUF_AT, len(base))
    diff = [i for i in range(len(base)) if out[i] != base[i]]
    check(diff and diff[0] == at and diff[-1] < at + blk, f'op 1 wrote only +{at:#x}..+{at + blk - 1:#x} ({len(diff)} bytes differ)')
    check(out[at:at + 4] == bytes([5, 1, bd >> 8, bd & 255]) and out[at + 4:at + blk] == saved[8:],
          f'the block is {{5, version 1, u16 {bd}}} and the {bd} bytes of the state after its head')
    # 4. load and carry
    marked = bytearray(out)
    marked[0x494C:0x4950] = b'SF3D'
    cpu.write_bytes(BUF_AT, bytes(marked))
    cpu.call(f('t_clear'))
    cpu.ww(cpu.call(f('t_rec'), 2, L[2][3]), 77)
    cpu.call(f('t_bt'), BUF_AT, 0)
    check(cpu.read_bytes(BT, 8 + bd) == saved, 'op 0 (a Continue or a carry-over): the state equals the saved one, the junk gone')
    s2 = bytearray(marked); s2[at + 3] = (bd + 1) & 255
    cpu.write_bytes(BUF_AT, bytes(s2))
    cpu.call(f('t_bt'), BUF_AT, 0)
    check(cpu.read_bytes(BT + 8, bd) == bytes(bd) and cpu.rl(BT) == 0x4254524B, 'a block of another size is ignored: the state cleared')
    cpu.write_bytes(BT, saved)
    cpu.write_bytes(BUF_AT, base)
    cpu.call(f('t_bt'), BUF_AT, 0)
    check(cpu.read_bytes(BT + 8, bd) == bytes(bd), 'a file without the mark (an original) clears the state')
    cpu.write_bytes(BT, saved)
    cpu.write_bytes(BUF_AT, base)
    cpu.call(f('t_bt'), BUF_AT, 1)
    m2 = bytearray(cpu.read_bytes(BUF_AT, len(base))); m2[0x494C:0x4950] = b'SF3D'
    cpu.call(f('t_clear'))
    cpu.write_bytes(BUF_AT, bytes(m2))
    cpu.call(f('t_bt'), BUF_AT, 0)
    r0 = cpu.call(f('t_rec'), 0, mon)
    check(cpu.read_bytes(BT, 8 + bd) == saved and cpu.rw(r0) == 9999, 'carry: the next scenario\'s game has every scenario\'s counters')

    # 5. no cartridge
    W2 = World(code, 0xFF)
    cpu = W2.cpu
    cpu.rb(BT); cpu.wb(BT, 0)
    check(len(W2.cart_touch) == 2, 'positive control: the access hooks see a read and a write of the cartridge range')
    W2.cart_touch.clear()
    cpu.write_bytes(BUF_AT, base)
    h = hit(cpu, 0, 1, mon, 3, 40, 1)
    cpu.call(f('t_bt'), BUF_AT, 0)
    check(h == 0 and cpu.call(f('t_rec'), 0, mon) == 0 and not W2.cart_touch,
          f'no cartridge: bt_hit returns {h}, bt_rec 0, op 0 touches nothing ({len(W2.cart_touch)} accesses)')
    cpu.write_bytes(BUF_AT, base)
    cpu.call(f('t_bt'), BUF_AT, 1)
    out2 = cpu.read_bytes(BUF_AT, len(base))
    check(out2[at:at + 4] == bytes([5, 1, bd >> 8, bd & 255]) and out2[at + 4:at + blk] == bytes(bd) and not W2.cart_touch,
          f'no cartridge: op 1 writes the block with {bd} zero bytes (the file keeps its size) and touches no cartridge')
    ok = all(checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
