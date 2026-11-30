"""The bank file's presence check of OPT_WIDE_MONSTER_IDS (30 Nov 2026, ENGINE_NOTES.md "The bank file is not on the disc"):
registry_monsters.h's mon_bank_load must not call 1ST's part read (0x06012510) for a file the directory doesn't have, or a slot
past the file's end (the read never completes: the original S3 disc has no _MBANK.BIN, its directory ends at id 1185).

    python -I tools/decomp/wide_ids_bankfile_test.py

mon_bank_load is compiled with the decomp's own flags and run in tools/sh2emu.py on a GFS directory table laid out as the
game's (descriptor 0x06024610 {0, capacity, table}, 12-byte records {FAD, bytes, unit, gap, fn, atr}; the unused records
0x01-filled, as measured in the b10 state: record 1186 = 01 x 12) and 1ST's part read replaced by a counter. Exits 1 on any
wrong count.
"""
import os, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import hybrid
from sh2emu import SH2
import wide_ids_probe as P

PROBE = r'''
#include "sf3.h"
#include "registry_monsters.h"
void p_load(s32 battle) { mon_bank_load(battle); }
'''
RD = 0x06012510
TABLE, CAP = 0x06024620, 1300
SLOT = 0x2000


def build(work):
    src, obj = os.path.join(work, 'bf.c'), os.path.join(work, 'bf.o')
    open(src, 'w').write(PROBE)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DOPT_WIDE_MONSTER_IDS=1', '-I', os.path.join(ROOT, 'decomp', 'include'),
                '-c', src, '-o', obj])
    return obj


def run(img, syms, battle, rec, magic):
    """rd's calls for p_load(battle) with record 1186 = rec (12 bytes), the head sector of the slot holding the magic or not"""
    cpu = SH2()
    cpu.map(0x06000000, 0x4000, img)
    cpu.map(0x06020000, 0x9000)                                 # 1ST's variables: load slots 0x060237E4, the directory 0x06024610...
    cpu.map(0x060A0000, 0x1000)
    cpu.map(0x060FD000, 0x3000)
    for i in range(CAP): cpu.write_bytes(TABLE + i * 12, bytes([0, 0, 0, 0x10 + (i & 15), 0, 0, 0x10, 0, 1, 1, 1, 1]))   # real files
    cpu.wl(0x06024610, 0); cpu.wl(0x06024614, CAP); cpu.wl(0x06024618, TABLE)
    cpu.write_bytes(TABLE + 1186 * 12, rec)
    cpu.wl(0x060A0000, 0x060FE000)                              # X019's rows' place (MON_BANK_BASE)
    if magic: cpu.write_bytes(0x060FD540, b'MBNK' + bytes([0, 1]))
    cpu.write_bytes(RD, bytes([0x00, 0x0B, 0x00, 0x09]))        # rts; nop (the stub: the part read)
    calls = []
    cpu.exec_hook = lambda pc: calls.append(pc) if pc == RD else None
    cpu.call(0x06000000 + syms['p_load'], battle, sp=0x060FFFF0)
    return len(calls)


def main():
    bad = []
    be = lambda *v: b''.join(x.to_bytes(4, 'big') for x in v)
    absent = bytes([1] * 12)
    full = be(0x30000, 128 * SLOT) + bytes([0, 0, 0, 0])
    short = be(0x30000, 3 * SLOT) + bytes([0, 0, 0, 0])
    cases = [('original disc: record 1186 is filler', 5, absent, True, 0),
             ('original disc, the magic in RAM anyway', 5, absent, False, 0),
             ('zero record', 5, bytes(12), True, 0),
             ('bank file, slot with the magic', 5, full, True, 2),
             ('bank file, slot without the magic', 5, full, False, 1),
             ('bank file, last slot', 127, full, True, 2),
             ('file ends before the slot', 100, short, True, 0),
             ('file ends inside the slot (first sector in, the slot not)', 2, be(0x30000, 2 * SLOT + 2048) + bytes(4), True, 1),
             ('file holds the slot', 2, short, True, 2),
             ('battle past the slots', 128, full, True, 0)]
    with tempfile.TemporaryDirectory(dir=os.environ.get('TMP')) as work:
        img, syms = P.load(build(work), work)
        for name, battle, rec, magic, want in cases:
            got = run(img, syms, battle, rec, magic)
            print(f'{"ok " if got == want else "BAD"} {name}: {got} part reads (wanted {want})')
            if got != want: bad.append(name)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
