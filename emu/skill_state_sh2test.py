"""The Skill Tree's state, points and save block in the SH-2 interpreter (st2, 6 Dec 2026; decomp/include/skill_state.h and the su_skill
body of decomp/include/save_unified.h, OPT_SKILL_TREE): the engine's own C compiled with the modules' flags and run in tools/sh2emu.py
with the 4 MB cartridge mapped (the interpreter folds the cache-through mirror 0x22400000 onto it), the cartridge's ID byte, work RAM-H
and stubs for the few calls into the game (X002's record getter and class tier, 1ST's memcpy / memset).

    python -I emu/skill_state_sh2test.py [--out DIR]

The records, the force and the classes are SYNTHETIC (a test's own numbers: what the game's records would hold, never the disc's).
Checks:
 1. points: a level gained in a state never set gives level - 1 (+9 after the first promotion, +19 after the second), counting the
    level reached; the next level gains 1; at 255 the points stay; a power-on cartridge (any bytes) is cleared first;
 2. save: su_skill op 1 writes block {4, version 1, u16 540} + the 540 bytes after the build's other blocks, every other byte of the
    file untouched; the content bit is the mark's (SU_CONTENT_AT) 1;
 3. load and carry: op 0 puts the block back (the state cleared first and equal to the saved one after), a block of another size is
    ignored (state cleared), a file with no mark (an original) clears the state; a carry-over is the same op on the next scenario's
    file: the characters' steps and points come over;
 4. the force's points: op 2 sets them for every character with a force nibble and none for the others, leaves a started character
    alone, and a level gained afterwards gives exactly 1;
 5. without the cartridge (ID byte 0xFF): no read or write of the cartridge in any call, op 1 writes a zero block, op 0 / 2 and
    sk_gained do nothing;
 6. (ssr2, 8 Dec 2026) x002_new_game's clear is the REAL code block's cart_sk_clear (table entry 4 of a _CART.BIN built here
    with the switch on): it leaves the same 544 bytes as sk_clear on state that held other bytes.
Exit 0 when every check passes. Writes DIR/result.txt (default D:/SF3Sync/tmp/st2_sh2test)."""
import os, sys, shutil, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp')]
import hybrid
from sh2emu import SH2

CALLER_AT, REC_AT, BUF_AT = 0x06090000, 0x06092000, 0x06100000
SK = 0x22421000                                         # CART_SKILL_STATE_ADDR
ID_BYTE = 0x04FFFFFF
CALLER = r'''#define SU_HELPERS
#include "sf3.h"
#include "banks.h"
#include "save_unified.h"
void t_skill(u8 *buf, s32 op) { su_skill_body(buf, op); }
void t_gained(s32 c, u8 *r) { sk_gained(c, r); }
void t_ensure(s32 c, u8 *r) { sk_ensure(c, r); }
void t_clear(void) { sk_clear(); }
s32 t_blockbytes(void) { return SU_SKILL_BLOCK; }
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
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DOPT_SKILL_TREE=1', '-DOPT_SAVE_UNIFIED=1', '-I', os.path.join(ROOT, 'decomp', 'include'),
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
    """work RAM-H, the cartridge (or not), the records, the classes and the force of a test"""
    def __init__(self, code, idbyte=0x5C):
        self.cpu = cpu = SH2()
        cpu.map(0x06000000, 0x200000)
        cpu.map(0x02400000, 0x400000)
        idr = cpu.map(0x04FFF000, 0x1000)
        idr.b[0xFFF] = idbyte
        cpu.write_bytes(CALLER_AT, code)
        cpu.r[15] = 0x06080000
        self.cart_touch = []
        self.tier = {}
        cpu.stubs[0x0602A084] = lambda c: setattr_r0(c, REC_AT + 0xB0 * c.r[4])             # X002 export 11: the record
        cpu.stubs[0x0602A1BC] = lambda c: setattr_r0(c, self.tier.get(c.r[4], 0))            # export 37: the class tier
        cpu.stubs[0x06020F08] = self._memcpy                                                  # 1ST memcpy
        cpu.stubs[0x06020EB4] = self._memset                                                  # 1ST memset
        if idbyte != 0x5C:
            cpu.read_hook = cpu.write_hook = lambda ad, n, v: self.cart_touch.append(ad) if 0x02400000 <= (ad & 0x1FFFFFFF) < 0x02800000 else None

    def _memcpy(self, c):
        d, s, n = c.r[4], c.r[5], c.r[6]
        c.write_bytes(d, c.read_bytes(s, n)); c.r[0] = d

    def _memset(self, c):
        d, v, n = c.r[4], c.r[5], c.r[6]
        c.write_bytes(d, bytes([v & 0xFF]) * n); c.r[0] = d

    def record(self, c, level):
        self.cpu.wb(REC_AT + 0xB0 * c + 19, level)

    def state(self):
        return self.cpu.read_bytes(SK, 544)

    def point(self, c):
        return self.cpu.rb(SK + 4 + 9 * c + 8)

    def started(self, c):
        return self.cpu.rb(SK + 4 + 9 * c + 7) & 1


def setattr_r0(c, v):
    c.r[0] = v & 0xFFFFFFFF


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/tmp/st2_sh2test')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    work = tempfile.mkdtemp(prefix='skt_', dir=a.out)
    try:
        code, syms = caller(work)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    f = lambda n: syms['_' + n]
    say(f'the caller: {len(code)} bytes at {CALLER_AT:#x}')
    W = World(code)
    cpu = W.cpu
    blk, at = cpu.call(f('t_blockbytes')), cpu.call(f('t_blocksat'))
    check(blk == 544 and at == 0x49BC, f'SU_SKILL_BLOCK {blk} bytes (4 + 540), the blocks at +{at:#x}')

    # 1. points
    cpu.write_bytes(SK, bytes([0xA5]) * 0x20)                           # a cartridge never written
    W.record(5, 12)
    cpu.call(f('t_gained'), 5, REC_AT + 0xB0 * 5)
    check(cpu.rl(SK) == 0x534B013C and W.started(5) and W.point(5) == 11,
          f'power-on bytes cleared (head {cpu.rl(SK):#x}); a level gained at level 12 unpromoted: points {W.point(5)} (11 = level - 1, counting it)')
    W.record(5, 13)
    cpu.call(f('t_gained'), 5, REC_AT + 0xB0 * 5)
    check(W.point(5) == 12, f'the next level: {W.point(5)} (+1)')
    W.tier[6], W.tier[7] = 1, 2
    W.record(6, 3); W.record(7, 5)
    cpu.call(f('t_gained'), 6, REC_AT + 0xB0 * 6); cpu.call(f('t_gained'), 7, REC_AT + 0xB0 * 7)
    check(W.point(6) == 2 + 9 and W.point(7) == 4 + 19, f'a promoted character at level 3: {W.point(6)} (2 + 9); a second-promoted one at level 5: {W.point(7)} (4 + 19)')
    cpu.wb(SK + 4 + 9 * 8 + 7, 1); cpu.wb(SK + 4 + 9 * 8 + 8, 255)
    cpu.call(f('t_gained'), 8, REC_AT + 0xB0 * 8)
    check(W.point(8) == 255, 'points stay at 255')
    n0 = W.state()
    cpu.call(f('t_gained'), 60, REC_AT)
    check(W.state() == n0, 'a character id past 59 changes nothing')

    # 2. save
    buf = bytearray(0x6200)
    for i in range(len(buf)): buf[i] = (i * 7 + 3) & 0xFF
    buf[0:4] = (0x5F18 + 544 - 8).to_bytes(4, 'big')                  # the head's size - 8
    base = bytes(buf)
    cpu.write_bytes(BUF_AT, base)
    # some steps bought, to see them travel
    cpu.wb(SK + 4 + 9 * 5 + 0, 0x42); cpu.wb(SK + 4 + 9 * 5 + 6, 0x13)
    saved = W.state()
    cpu.call(f('t_skill'), BUF_AT, 1)
    out = cpu.read_bytes(BUF_AT, len(base))
    diff = [i for i in range(len(base)) if out[i] != base[i]]
    check(diff and diff[0] == at and diff[-1] < at + 544, f'op 1 wrote only +{at:#x}..+{at + 543:#x} ({len(diff)} bytes differ)')
    check(out[at:at + 4] == bytes([4, 1, 540 >> 8, 540 & 255]) and out[at + 4:at + 544] == saved[4:],
          'the block is {4, version 1, u16 540} and the 540 bytes of the state after its head')
    # 3. load and carry
    marked = bytearray(out)
    marked[0x494C:0x4950] = b'SF3D'                                       # a unified file's mark
    cpu.write_bytes(BUF_AT, bytes(marked))
    cpu.call(f('t_clear'))
    cpu.wb(SK + 4 + 9 * 9 + 8, 77)                                         # junk the load must replace
    cpu.call(f('t_skill'), BUF_AT, 0)
    check(W.state() == saved, 'op 0 (a Continue or a carry-over): the state equals the saved one, the other characters\' junk gone')
    s2 = bytearray(marked); s2[at + 3] = 99                                  # a block of another size
    cpu.write_bytes(BUF_AT, bytes(s2))
    cpu.call(f('t_skill'), BUF_AT, 0)
    check(W.state()[4:] == bytes(540) and cpu.rl(SK) == 0x534B013C, 'a block of another size is ignored: the state cleared')
    cpu.write_bytes(SK, saved)
    cpu.write_bytes(BUF_AT, base)                                          # no mark: an original file
    cpu.call(f('t_skill'), BUF_AT, 0)
    check(W.state()[4:] == bytes(540), 'a file without the mark (an original) clears the state')
    # the carry: scenario A's file, loaded into the next scenario's new game
    cpu.write_bytes(SK, saved)
    cpu.write_bytes(BUF_AT, base)
    cpu.call(f('t_skill'), BUF_AT, 1)
    carried = cpu.read_bytes(BUF_AT, len(base))
    m2 = bytearray(carried); m2[0x494C:0x4950] = b'SF3D'
    cpu.call(f('t_clear'))                                                   # the next scenario's new game
    cpu.write_bytes(BUF_AT, bytes(m2))
    cpu.call(f('t_skill'), BUF_AT, 0)
    check(W.state() == saved and W.point(5) == 12 and cpu.rb(SK + 4 + 9 * 5) == 0x42, 'carry: the next scenario\'s game has the characters\' steps and points')

    # 4. the force's points
    cpu.call(f('t_clear'))
    for c, (lv, t) in {1: (4, 0), 2: (9, 1), 3: (7, 0), 4: (2, 0)}.items():
        W.record(c, lv); W.tier[c] = t
    for k in range(30): cpu.wb(0x06030FA0 + k, 0)
    cpu.wb(0x06030FA0 + 0, 0x10)                                           # the force nibbles: character 1 (odd: the high nibble of byte 0)
    cpu.wb(0x06030FA0 + 1, 0x01)                                           # and character 2 (even: the low nibble of byte 1); 3 and 4 none
    cpu.wb(SK + 4 + 9 * 2 + 7, 1); cpu.wb(SK + 4 + 9 * 2 + 8, 40)          # char 2 already started with 40 points
    cpu.call(f('t_skill'), BUF_AT, 2)
    check(W.point(1) == 3 and W.started(1), f'force member 1 (level 4): {W.point(1)} points (3)')
    check(W.point(2) == 40, f'a started member keeps its points ({W.point(2)})')
    check(not W.started(3) and W.point(3) == 0 and not W.started(4), 'characters with no force nibble are untouched')
    W.record(1, 5)
    cpu.call(f('t_gained'), 1, REC_AT + 0xB0 * 1)
    check(W.point(1) == 4, f'a level gained after the load gives exactly 1 ({W.point(1)})')

    # 5. no cartridge
    W2 = World(code, 0xFF)
    cpu = W2.cpu
    cpu.rb(SK); cpu.wb(SK, 0)
    check(len(W2.cart_touch) == 2, 'positive control: the access hooks see a read and a write of the cartridge range')
    W2.cart_touch.clear()
    W2.record(5, 12)
    cpu.write_bytes(BUF_AT, base)
    cpu.call(f('t_gained'), 5, REC_AT + 0xB0 * 5)
    cpu.call(f('t_skill'), BUF_AT, 0)
    cpu.call(f('t_skill'), BUF_AT, 2)
    check(not W2.cart_touch, f'no cartridge: sk_gained, op 0 and op 2 read and write nothing of it ({len(W2.cart_touch)} accesses)')
    cpu.write_bytes(BUF_AT, base)
    cpu.call(f('t_skill'), BUF_AT, 1)
    out2 = cpu.read_bytes(BUF_AT, len(base))
    check(out2[at:at + 4] == bytes([4, 1, 540 >> 8, 540 & 255]) and out2[at + 4:at + 544] == bytes(540) and not W2.cart_touch,
          'no cartridge: op 1 writes the block with 540 zero bytes (the file keeps its size) and touches no cartridge')
    # 6. the code block's clear (x002_new_game calls it through the table since 8 Dec 2026)
    import subprocess
    tmp6 = tempfile.mkdtemp(prefix='skt6_', dir=a.out)
    try:
        out6 = os.path.join(tmp6, 'cart')
        src = f'import sys; sys.path.insert(0, {os.path.join(ROOT, "tools", "decomp")!r}); import cart_build; cart_build.build({out6!r})'
        r6 = subprocess.run([sys.executable, '-I', '-c', src], env=dict(os.environ, HYBRID_EXTRA_CFLAGS='-DOPT_SKILL_TREE=1'),
                            capture_output=True, text=True)
        check(r6.returncode == 0, 'the real _CART.BIN builds with the Skill Tree on' + ('' if r6.returncode == 0 else ': ' + (r6.stdout + r6.stderr)[-300:]))
        if r6.returncode == 0:
            cart = open(os.path.join(out6, '_CART.BIN'), 'rb').read()
            ent = int.from_bytes(cart[64 + 4 * 4:68 + 4 * 4], 'big')                     # CART_FUNCS entry 4: cart_sk_clear
            Wa, Wb = World(code), World(code)
            for w_ in (Wa, Wb):
                w_.cpu.write_bytes(SK, bytes((0xA5 ^ k) & 0xFF for k in range(544)))
            Wa.cpu.call(f('t_clear'))
            Wb.cpu.write_bytes(0x22424000, cart)
            Wb.cpu.call(ent)
            check(Wb.state() == Wa.state() and Wb.state()[4:] == bytes(540), 'the code block\'s cart_sk_clear leaves the state sk_clear does (head word, 540 zero bytes)')
    finally:
        shutil.rmtree(tmp6, ignore_errors=True)
    ok = all(checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
