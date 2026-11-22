"""PD_START_PROMOTED (X033 x033_new_game 0x0607807C, 22 Nov 2026, the user: "Use the default promotion path / Jane level 10 also /
As a switch"): the new game's start rows at the second promotion, level 10, in the Premium Disc's scenario only. sh2emu, funcdiff's
Runner, the real X002 and X003 of the state. The PD's own start rows and class rows (Work/pdstand/base/X033.BIN, S3's layout) are
planted over the module's data. Builds (S3's originals; the switch-on needs the layer's map):
    python -I tools/decomp/build_modules.py --out $TMP/b1/off_s3 X033
    HYBRID_EXTRA_CFLAGS=-I../../Work/banks/layer python -I tools/decomp/build_modules.py --opt PD_START_PROMOTED,SCENARIO_BANKS --out $TMP/b1/on_s3 X033
    FIX_OFF=b1/off_s3 FIX_ON=b1/on_s3 python -I emu/pd_start_test.py
Cases: the bank byte 3 (the PD): every row of the table at the character's class row of 0x48 or more, level 10; the bank byte 0 (S3) and
the off build: the table's own classes and levels, unchanged against off. Row 59 (22 Nov 2026) is Jane's: the PD Standalone's X033 holds
her start row and class row since pd_base.py CHOICES put them into S3's room for one more of each (before, the new game left her
record blank: the control case plants the table without her rows and prints her record, class 0, level 0, HP 0, in both builds). PD_BASE
names another folder than Work/pdstand/base for the made X033 (pd_base.py make --out DIR)."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
from fixbatch_test import Case, W                          # noqa: E402

BASE = 0x06078000
BANKB = 0x06025F04 + 1                                     # bank_campaign.bank (banks_map.h)
CHAR = lambda i: 0x06033BE0 + i * 0xB0                     # X002's character records


def rows():
    d = open(os.environ.get('PD_BASE', W + '/pdstand/base') + '/X033.BIN', 'rb').read()
    o = 0x0607D4E6 - BASE
    start = []
    while d[o] != 0xFF: start.append(d[o:o + 32]); o += 32
    cls, o = {}, 0x06079030 - BASE
    while d[o] != 0xFF: cls.setdefault(d[o], []).append(d[o + 1]); o += 123
    return d, start, cls


def jane_off(d):
    """the table without her rows: -1 where her class row and her start row are"""
    d, o = bytearray(d), 0x06079030 - BASE
    while d[o] != 0xFF and d[o] != 59: o += 123
    d[o] = 0xFF
    o = 0x0607D4E6 - BASE
    while d[o] != 0xFF and d[o] != 59: o += 32
    d[o] = 0xFF
    return bytes(d)


def rec(r, i):
    b = [r[1][0].get(CHAR(i) + k) for k in (120, 19)]
    return b


def main():
    d, start, cls = rows()
    bad = 0
    for bank in (3, 0):
        c = Case('X033', BASE)
        c.plant(0x06079030, d[0x06079030 - BASE:])                       # the PD's class rows and start rows (to the file's end)
        c.plant(BANKB, bytes([bank]))
        c.R.steps = 40_000_000
        ro, rh = c.run(0x0607807C, ())
        for e in start:
            i = e[0]
            lo, ll = rec(ro, i)
            wc, wl = (max(cls[i]), 10) if bank == 3 else (lo, ll)
            hc, hl = rec(rh, i)
            ok = (hc, hl) == (wc, wl)
            bad += not ok
            if not ok or i in (0, 14, 58, 59):
                print(f'bank {bank} char {i:2}: table class {e[1]:#x} level {e[2]:2}; off ({lo}, {ll}) on ({hc}, {hl}) want ({wc}, {wl})', 'ok' if ok else 'WRONG')
        print(f'bank {bank}: {len(start)} rows checked' + (' (59 is Jane: class 0x6b, level 14 off, 10 on)' if len(start) == 60 else ' (no row for Jane)'))
    # the control: the table without her rows (the Standalone before 22 Nov 2026): her record stays blank
    rd = lambda r, k: r[1][0].get(CHAR(59) + k)
    hp = lambda r: ((rd(r, 16) or 0) << 8) | (rd(r, 17) or 0)
    c = Case('X033', BASE)
    c.plant(0x06079030, jane_off(d)[0x06079030 - BASE:])
    c.plant(BANKB, bytes([3]))
    c.R.steps = 40_000_000
    ro, rh = c.run(0x0607807C, ())
    for tag, r in (('off', ro), ('on', rh)):
        print(f'control (no rows for Jane), {tag}: record 59 class {rd(r, 120)}, level {rd(r, 19)}, HP {hp(r)} (None: never written)')
    # her record with her rows in, switch off and on
    c = Case('X033', BASE)
    c.plant(0x06079030, d[0x06079030 - BASE:])
    c.plant(BANKB, bytes([3]))
    c.R.steps = 40_000_000
    ro, rh = c.run(0x0607807C, ())
    print(f'Jane with her rows: off class {rd(ro, 120):#x} level {rd(ro, 19)} HP {hp(ro)}; on class {rd(rh, 120):#x} level {rd(rh, 19)} HP {hp(rh)}')
    bad += not (rd(ro, 120) == 0x6B and rd(rh, 120) == 0x6B and rd(rh, 19) == 10 and rd(ro, 19) == 14 and hp(ro) and hp(rh))
    bad += definitive(d)
    return bad


def definitive(pd):
    """The Definitive's PD content (22 Nov 2026): bank 3 on S3's engine, where X033 and X031 are S3's own files and the PD bank
    reads the PD's tables through its swap list. The swapped build is pd_base.bank_tables: S3's X033 with the PD base's tables
    from the class rows (0x06079030) to the end. Cases: bank 3 with the swapped build (every row, Jane's included, as the
    Standalone); bank 3 with S3's own X033 (the hole: no record for her); bank 0 with S3's own X033 (unchanged by anything here:
    her record the same off and on, and the same as with no swap). Then the swapped X031's class rows against X033's."""
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools', 'decomp'))
    import pd_base
    s3 = open(W + '/S3/X033.BIN', 'rb').read()
    sw = pd_base.bank_tables('X033.BIN', s3, pd)
    t = 0x06079030 - BASE
    cls3 = {}
    o = t
    while s3[o] != 0xFF: cls3.setdefault(s3[o], []).append(s3[o + 1]); o += 123
    bad = 0
    print('Definitive: swapped X033', len(sw), 'bytes;', sum(a != b for a, b in zip(sw, s3)), 'differ from S3 own; S3 own has',
          len(cls3), 'characters with class rows (no 59:', 59 not in cls3, ')')
    rd = lambda r, k: r[1][0].get(CHAR(59) + k)
    hp = lambda r: ((rd(r, 16) or 0) << 8) | (rd(r, 17) or 0)
    res = {}
    for tag, data, bank in (('bank 3, swapped build', sw, 3), ('bank 3, S3 own X033 (no swap)', s3, 3), ('bank 0, S3 own X033', s3, 0),
                            ('bank 0, swapped build (not reachable: control)', sw, 0)):
        c = Case('X033', BASE)
        c.plant(t + BASE, data[t:])
        c.plant(BANKB, bytes([bank]))
        c.R.steps = 40_000_000
        ro, rh = c.run(0x0607807C, ())
        res[tag] = (ro, rh)
        print(f'{tag}: Jane (59) off class {rd(ro, 120)} level {rd(ro, 19)} HP {hp(ro)}; on class {rd(rh, 120)} level {rd(rh, 19)} HP {hp(rh)}')
    ro, rh = res['bank 3, swapped build']
    ok = rd(ro, 120) == 0x6B and rd(rh, 120) == 0x6B and rd(ro, 19) == 14 and rd(rh, 19) == 10 and hp(ro) and hp(rh)
    print('  bank 3 swapped: class 0x6b, level 14 off / 10 on, HP set:', 'ok' if ok else 'WRONG'); bad += not ok
    ro, rh = res['bank 3, S3 own X033 (no swap)']
    ok = not rd(ro, 120) and not rd(rh, 120) and not hp(ro) and not hp(rh)
    print('  bank 3, no swap: her record blank (the hole the swap closes):', 'ok' if ok else 'WRONG'); bad += not ok
    # S3 bank unchanged: every character 0-58 the same off and on, and the bank 0 records with S3 own file equal those with the swap
    ro, rh = res['bank 0, S3 own X033']
    same = all(rec(ro, i) == rec(rh, i) for i in range(60)) and not rd(rh, 120)
    print('  bank 0, S3 own file: off == on for 60 records, Jane untouched:', 'ok' if same else 'WRONG'); bad += not same
    # X031's copy: the class rows alike in X033 swapped build (the in-combat level-up reads X031's)
    s31 = open(W + '/S3/X031.BIN', 'rb').read()
    b31 = open(os.environ.get('PD_BASE', W + '/pdstand/base') + '/X031.BIN', 'rb').read()
    sw31 = pd_base.bank_tables('X031.BIN', s31, b31)
    a33, a31 = t, 0x1030 - 0x3C
    n = 143 * 123
    same31 = sw[a33:a33 + n] == sw31[a31:a31 + n] and sw31[a31 + n] == 0xFF and sw[a33 + n] == 0xFF
    jane31 = sw31[a31 + 142 * 123:a31 + 143 * 123][:2]
    print(f'  X031 swapped: 143 class rows equal X033: {same31}; her row {jane31.hex()}; S3 own X031 ends the rows at row',
          next(k for k in range(0, 200) if s31[a31 + k * 123] == 0xFF)); bad += not (same31 and jane31 == bytes([59, 0x6B]))
    return bad


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
