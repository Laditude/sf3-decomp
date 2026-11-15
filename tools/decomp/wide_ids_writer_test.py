"""Phase 3 unit test of OPT_WIDE_MONSTER_IDS (docs/WIDE_MONSTER_IDS.md section 5): x012_monster_init's record bytes.

    python -I tools/decomp/wide_ids_writer_test.py DIR_OFF DIR_ON

DIR_OFF / DIR_ON: build_modules.py outputs (X012.BIN + .ovl) built without and with --opt WIDE_MONSTER_IDS. Runs the
module's x012_monster_init (0x0607534C) in tools/sh2emu.py on a fake row table (row i = bytes 0x40+i...) with the
engine's x002_record stubbed to a fixed record, for ids 0, 40, 211, 255 and 300, and prints the record's +0x72, +0x78,
+0x10.. (copied row) and +0xAF. Switch off: +0x72 stays 0, +0x78 = id. On: +0x72 = id, +0x78 = id below 256, else the
neutral 0xFE. Since phase 4 the rows are a bank written by monsters.py (the fake rows' bytes), so ids 256 and above get
their row too; the switch-off build still reads the fake X019 table.
"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from sh2emu import SH2
sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
import monsters

FUNC, BASE, REC, TAB = 0x0607534C, 0x06070000, 0x06200000, 0x06210000


def run(dirname, mid, bank=False):
    cpu = SH2()
    bin_ = open(os.path.join(dirname, 'X012.BIN'), 'rb').read()
    cpu.map(BASE, (len(bin_) + 0xFFF) & ~0xFFF, bin_)
    ovl = open(os.path.join(dirname, 'X012.BIN.ovl'), 'rb').read()
    oaddr = struct.unpack('>I', ovl[4:8])[0]
    cpu.map(oaddr & 0xFFFFF000, 0x4000)
    for i, b in enumerate(ovl[8:]): cpu.wb(oaddr + i, b)
    cpu.map(0x0602A000, 0x1000)
    for i, b in enumerate(struct.pack('>HHHHI', 0xD001, 0x000B, 0x0009, 0x0009, REC)): cpu.wb(0x0602A084 + i, b)
    cpu.map(0x060A0000, 0x1000)
    cpu.wl(0x060A0000, TAB)
    cpu.map(REC, 0x1000)
    cpu.map(TAB, 0x20000)
    for i in range(0x20000): cpu.wb(TAB + i, (0x40 + i) & 0xFF)
    if bank:        # phase 4: the rows are the battle's bank (tools/data/monsters.py), here of the one type asked for
        row = bytes((0x40 + mid * 76 + i) & 0xFF for i in range(76))
        data = monsters.bank_bytes([dict(type_id=mid, legacy_id=mid if mid < 256 else 0xFE, flags=0, base_id=mid, stats=row)])
        for i, b in enumerate(data): cpu.wb(TAB + i, b)
    for i in range(0xB0): cpu.wb(REC + i, 0xEE)
    cpu.map(0x060FF000, 0x1000)
    cpu.call(FUNC, 0x80, mid, sp=0x060FFFF0)
    g = lambda o, n=1: [cpu.rb(REC + o + k) for k in range(n)]
    return cpu.rw(REC + 0x72), cpu.rb(REC + 0x78), g(0x10, 4), g(0x10 + 74, 2), cpu.rb(REC + 0xAF), cpu.rb(REC), g(1, 8)


def main():
    off, on = sys.argv[1], sys.argv[2]
    bad = 0
    for mid in (0, 40, 211, 255, 300):
        row = [(0x40 + mid * 76 + i) & 0xFF for i in range(75)]
        for name, d in (('off', off), ('on ', on)):
            w, leg, r0, rl, af, b0, z = run(d, mid, name == 'on ')
            if name == 'off': want = (0, mid & 0xFF, True)
            else: want = (mid, mid if mid < 256 else 0xFE, True)
            has_row = (r0 == row[:4] and rl == row[74:75] + [0xEE] if False else r0 == row[:4])
            ok = (w, leg) == want[:2] and (af, b0) == (0xFF, 6) and z == [0] * 8 and (has_row or not want[2]) \
                and (want[2] or r0 == [0] * 4 or name == 'off')
            if name == 'off' and mid >= 256: ok = (w, leg, af, b0) == (0, mid & 0xFF, 0xFF, 6)
            print(f'id {mid:3d} switch {name}: +0x72={w:#06x} +0x78={leg:#04x} row[0:4]={bytes(r0).hex()} '
                  f'row[74]={rl[0]:#04x} +0xAF={af:#04x} +0={b0}  {"ok" if ok else "WRONG"}')
            bad += not ok
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
