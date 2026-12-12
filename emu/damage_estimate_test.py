"""OPT_DAMAGE_ESTIMATE's HP bar (12 Dec 2026; decomp/include/damage_estimate.h de_paint), sh2emu with funcdiff's Runner on a real battle
state (Work/states/GS-9203_V1.001 b10.state5: S3's battle 10, X011 resident). SYNTHETIC: the unit's HP and the estimate X007 would leave
(DE_KEY / DE_SLOT) are poked; the code that reads them is the build's own X011.

    python -I tools/decomp/hybrid.py <Work>/S3/X011.BIN 0x06068000 decomp/s3/x011.c $OUT/x011_on.bin --opt DAMAGE_ESTIMATE
    OUT=<folder of the build> python -I emu/damage_estimate_test.py

x011_status(unit, side 1) of a monster (no MP: the gauge picture 0x0606ECDC is the HP bar's when it returns); the picture's rows 3-6 read
back: the section's columns must hold colour RAM entries 193-197 (light, main, dark of the fill; main, dark of the empty part) and no
other column; entries 198-202 the colours the bar shows there, 203-207 red / green, 193-197 equal to 198-202 (the fade's start); the key
byte cleared. Without the key nothing is painted. PASS when every case does that."""
import sys, os
ROOT = os.environ.get('SF3SYNC_ROOT', os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')))
sys.path.insert(0, ROOT + '/emu'); sys.path.insert(0, ROOT + '/tools/sh2')
import funcdiff as F
os.chdir(ROOT)
for _k, _v in F.decomp_nargs(True).items(): F.arg_note(_k, _v)
W = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
OUT = os.environ.get('OUT', 'D:/SF3Sync/runs/de')
STATE = os.environ.get('DE_STATE', W + '/states/GS-9203_V1.001 b10.state5')
UNIT = 0x81
REC = lambda u: 0x06033BE0 + u * 0xB0 if u < 60 else 0x0602BAA0 + u * 0xB0
G = 0x0606ECDC
KEY, SLOT = 0x0606FBDD, 0x0606FBDE
C0 = 193


def be(v, n=2):
    return (v & ((1 << (8 * n)) - 1)).to_bytes(n, 'big')


def main():
    path = OUT + '/x011_on.bin'
    img = open(path, 'rb').read()
    extra = []
    if os.path.isfile(path + '.ovl'):
        o = open(path + '.ovl', 'rb').read()                     # 'OVL1', the address, the code
        assert o[:4] == b'OVL1'
        extra = [(int.from_bytes(o[4:8], 'big'), o[8:])]
    R = F.Runner(STATE, 0x06068000, len(img), extra)
    tab = [R.c.rb(0x060BE480 + i) for i in range(64)]
    R.restore()
    cram0 = {i: R.c.rw(0x25F00000 + 2 * i) for i in range(256)}
    fails = []
    # (label, hp, max hp, the estimate, key, the columns of the section in the fill, in the empty part)
    cases = [('damage 20 of 50', 50, 99, 20, 1, range(35, 55), range(0)),
             ('damage past 0 (50 of 30)', 30, 99, 50, 1, range(5, 35), range(0)),
             ('heal 30 at 50 / 99', 50, 99, -30, 1, range(0), range(55, 85)),
             ('heal capped at the most (40 at 80 / 90)', 80, 90, -40, 1, range(0), range(85, 95)),
             ('band 2: 80 of 250 (the band below\'s top)', 250, 300, 80, 1, range(5, 55), range(74, 104)),
             ('no key', 50, 99, 20, 0, range(0), range(0))]
    for label, hp, mx, est, key, fcols, ecols in cases:
        R.fixed = [f for f in R.fixed if not (REC(UNIT) <= f[0] < REC(UNIT) + 0xB0) and f[0] not in (KEY, SLOT, SLOT + 1)]
        R.fixed += [(REC(UNIT) + 0x82 + i, b) for i, b in enumerate(be(hp))]
        R.fixed += [(REC(UNIT) + 0x10 + i, b) for i, b in enumerate(be(mx))]
        R.fixed += [(SLOT + i, b) for i, b in enumerate(be(est))] + [(KEY, 0xDE if key else 0)]
        r = R.run(img, 0x06069B60, (UNIT, 1))                       # x011_status(unit, side 1)
        mem, io = r[1]
        mem = {a: v for a, v in mem.items() if isinstance(v, int)}
        rb = lambda a: mem.get(a, R.c.rb(a))
        cram = dict(cram0)
        for a, sz, v in io:                                         # the run's writes to the colour RAM
            if 0x05F00000 <= (a & 0x0FFFFFFF) < 0x05F00200 and sz == 2: cram[((a & 0x0FFFFFFF) - 0x05F00000) // 2] = v & 0xFFFF
        S = 0x0606F9D0 + 0x108
        m = rb(S + 0xEC + 1)                                       # the shown maximum (s16 at +0xEC)
        w = m + 9 + ((8 - (m + 9) % 8) % 8)
        pic = [[rb(G + y * w + x) for x in range(w)] for y in range(10)]
        sec = sorted({x for y in range(3, 7) for x in range(w) if C0 <= pic[y][x] <= C0 + 4})
        want = sorted(set(fcols) | set(ecols))
        ok = sec == want and rb(KEY) == 0
        msg = []
        if est and key:
            under = [cram[C0 + 5 + i] for i in range(5)]
            ga = [rb(0x0606F8C0 + 4 * k + 3) for k in range(3)]       # x011_gauge_colors' indices (s32, low byte)
            gb = [rb(0x0606FBE0 + 4 * k + 3) for k in range(3)]
            exp_under = [cram0[tab[ga[k]]] for k in range(3)] + [cram0[tab[gb[1]]] if gb[0] else 0] * 2
            tg = [cram[C0 + 10 + i] for i in range(5)]
            exp_tg = ([0x4A3F, cram0[tab[43]], 0x001F, cram0[tab[43]], 0x001F] if est > 0 else
                      [cram0[tab[40]]] * 2 + [cram0[tab[41]], cram0[tab[40]], cram0[tab[41]]])
            live = [cram[C0 + i] for i in range(5)]
            ok = ok and under == exp_under and tg == exp_tg and live == under
            msg.append(f'under {[hex(v) for v in under]} target {[hex(v) for v in tg]}')
            # the fill's pixels: light at column 5, main rows 4-5, dark rows 3 and 6; the empty part main 4-5, dark 3 and 6
            for x in fcols:
                for y in (3, 4, 5, 6):
                    exp = C0 if x == 5 else C0 + 2 if (y in (3, 6) or x == hp % 100 + 4 or x == min(hp, 99) + 4) else C0 + 1
                    if y in (4, 5) and x != 5 and pic[y][x] not in (C0 + 1, C0 + 2): ok = False
            for x in ecols:
                if [pic[y][x] for y in (3, 4, 5, 6)] != [C0 + 4, C0 + 3, C0 + 3, C0 + 4]: ok = False; msg.append(f'empty column {x} {[pic[y][x] for y in range(3, 7)]}')
        print(f'  {label}: section columns {sec[:1]}..{sec[-1:]} ({len(sec)}), expected {want[:1]}..{want[-1:]} ({len(want)}); key after {rb(KEY)}; '
              f'{" ".join(msg)} {"ok" if ok else "FAIL"}')
        if not ok: fails.append(label)
    print('PASS' if not fails else f'FAIL: {fails}')
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
