"""SHOW_HIGH_HP's gauge bands (phase 2, 3 Dec 2026; decomp/include/hp_display.h; docs/ENGINE_NOTES.md "Show High HP: the gauge"), sh2emu with
funcdiff's Runner on a real battle state (Work/states/GS-9203_V1.001 b10.state5: S3's battle 10, X011 and X015 resident). SYNTHETIC: the HP of a
unit record is poked (a real unit with 650 / 850 / 1,200 HP does not exist in real play), the code that reads it is the build's own.

    python -I tools/decomp/hybrid.py <Work>/S3/X015.BIN 0x0609D800 decomp/s3/x015.c $OUT/x015_on.bin --pack --opt SHOW_HIGH_HP   (and x011: X011.BIN 0x06068000)
    OUT=<folder of the builds> python -I emu/hp_gauge_test.py [OFFPREFIX ONPREFIX]

X015: x015_scene_start (HP_SIDE, HP_CLAMP, the CRAM entries), then x015_gauge_draw mode 4 (the whole bar of side 0) into the HUD buffer; the pixels of the
bar's rows are read back and looked up in the colour RAM (the state's, with the writes of the scene start). X011: x011_status (the window: the
snapshot, x011_gauge_colors, the 12 table bytes after the image, the CRAM entries, x011_gauge into 0x0606ECDC), same read-back. Prints the band, the
fill / outline / end-cap pixel and its RGB, the filled columns; PASS when each case gives the expected band colours."""
import sys, os, struct
ROOT = os.environ.get('SF3SYNC_ROOT', os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')))
sys.path.insert(0, ROOT + '/emu'); sys.path.insert(0, ROOT + '/tools/sh2')
import funcdiff as F
os.chdir(ROOT)
for _k, _v in F.decomp_nargs(True).items(): F.arg_note(_k, _v)
W = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
OUT = os.environ.get('OUT', 'D:/SF3Sync/runs/hpg')
STATE = os.environ.get('HPG_STATE', W + '/states/GS-9203_V1.001 b10.state5')
UNIT = 0x81                                                     # a monster record (0x0602BAA0 + 0xB0 * id, ids 0x80-0xBB)
REC = lambda u: 0x06033BE0 + u * 0xB0 if u < 60 else 0x0602BAA0 + u * 0xB0


def be(v, n=4):
    return (v & ((1 << (8 * n)) - 1)).to_bytes(n, 'big')


# bands: today's six (table indices 0x30.. and 1-3) and the new four, as (light, main, dark) CRAM entries
NEW = {5: (19, 20, 21), 6: (22, 24, 25), 7: (26, 27, 28), 8: (29, 30, 31)}   # orange, purple, teal, white; band 9 = grey = OLD_PIX[5]
OLD_PIX = {0: (0x5A, 0x30, 0x31), 1: (0xB5, 0xB8, 0x3E), 2: (0x73, 0xB2, 0xD2), 3: (0x91, 0x58, 0x4D), 4: (0x26, 0x29, 0x2B), 5: (0x22, 0x25, 0x3B)}
EXPECT_RGB = {19: 0x26FF, 20: 0x021F, 21: 0x0156, 22: 0x7E9B, 24: 0x7133, 25: 0x4C6B, 26: 0x73B1, 27: 0x5AE3, 28: 0x39C0, 29: 0x7FFF, 30: 0x735A, 31: 0x5231}
OVER = int(os.environ.get('HPD_OVER', '9'))                     # the band shown above 999 (HPD_OVER_999_GREY 1: 5, 0: 4)


def rgb(w):
    return ((w & 31) * 8, ((w >> 5) & 31) * 8, ((w >> 10) & 31) * 8)


def setup(mod, base, path, ovl=None):
    img = open(path, 'rb').read()
    R = F.Runner(STATE, base, len(img), [])
    return R, img


def plant_hp(R, hp, mx=None):
    R.fixed = [f for f in R.fixed if not (REC(UNIT) <= f[0] < REC(UNIT) + 0xB0)]
    R.fixed += [(REC(UNIT) + 0x82 + i, b) for i, b in enumerate(be(hp, 2))]
    R.fixed += [(REC(UNIT) + 0x10 + i, b) for i, b in enumerate(be(mx if mx is not None else max(hp, 99), 2))]


LAST = {}


def run(R, img, fn, args):
    r = R.run(img, fn, args)
    mem, io = r[1]
    LAST['cram'] = {i: R.c.rw(0x05F00000 + 2 * i) for i in range(256)}       # the colour RAM as the run leaves it
    return r, {a: v for a, v in mem.items() if isinstance(v, int)}, io


def crammap(R, io):
    """the state's colour RAM 0..255 with the run's writes to it"""
    cram = {i: (R.c.rw(0x25F00000 + 2 * i)) for i in range(256)}
    n = 0
    for a, sz, v in io:
        if 0x25F00000 <= a < 0x25F00200 and sz == 2:
            cram[(a - 0x25F00000) // 2] = v & 0xFFFF; n += 1
    return cram, n


def rows(R, mem, buf, w):
    out = []
    for y in range(10):
        out.append([mem.get(buf + y * w + x, R.c.rb(buf + y * w + x)) for x in range(w)])
    return out


def judge(label, hp, tier, row4, row3, row5, cram, filled, fails):
    """row4: the fill pixel, row3: the outline's, row5: the end cap's; the expected pixels of the band for this HP"""
    t = OVER if hp > 999 else min(hp // 100, 9)
    exp = NEW[t] if 5 <= t <= 8 else OLD_PIX[5 if t == 9 else t]
    got = (row5, row4, row3)
    ok = tier == t and got == (exp[0], exp[1], exp[2]) and all(cram[p] == v for p, v in EXPECT_RGB.items())
    print(f'  {label} hp {hp:5d}: band {tier} (expected {t}), pixels light/main/dark {tuple(hex(x) for x in got)} = {[rgb(cram[p]) for p in got]}, filled columns {filled}'
          f' {"PASS" if ok else "FAIL"}')
    if not ok: fails.append((label, hp))


def x015(offp, onp, fails):
    base = 0x0609D800
    for tag, path in (('off', offp), ('on', onp)):
        R, img = setup('X015', base, path)
        print(f'X015 {tag} ({path})')
        buf = R.c.rl(0x0609FC48)
        for hp in (50, 450, 599, 699, 650, 750, 850, 999, 1200, 5000):
            plant_hp(R, hp)
            r, mem, io = run(R, img, 0x0609D940, (UNIT, -1))             # x015_scene_start
            cram1 = LAST['cram']
            R2 = R
            saved = R.fixed
            R.fixed = saved + [(a, v) for a, v in mem.items()]
            R.fixed += [(0x0609FF08 + i, b) for i, b in enumerate(be(UNIT))]
            tier = mem.get(0x0609FE98, R.c.rb(0x0609FE98))
            r2, mem2, io2 = run(R, img, 0x0609E980, (1, 0x0609FE70, 0x0609FEC0, UNIT, 4))   # x015_gauge_draw, mode 4
            cram = cram1
            ncr = sum(1 for i in range(256) if cram1[i] != R.c.rw(0x05F00000 + 2 * i) and True)
            rw = rows(R, mem2, buf, 8 * ((99 + 5 + 4 + 7) // 8))
            w = len(rw[0])
            # side 0's maximum is the clamped one (99) + 5: the bar from column 5
            # the fill (rows 4, 5), outline (3, 6), end cap (col 5)
            col = 40
            filled = sum(1 for x in range(w) if rw[4][x] == rw[4][col])
            if tag == 'off':
                t_ = min(hp // 100, 5)
                got = (rw[4][5], rw[4][col], rw[3][col])
                ok = tier == t_ and got == OLD_PIX[t_] if hp >= 0 else True
                print(f'  hp {hp:5d}: band {tier} pixels {tuple(hex(x) for x in got)} CRAM writes {ncr} {"(the original's band)" if ok else "UNEXPECTED"}')
                if not ok: fails.append(('off', hp))
            else:
                judge('X015', hp, tier, rw[4][col], rw[3][col], rw[4][5], cram, filled, fails)
                if hp in (650, 5000): print('   CRAM entries after the scene start:', {p: hex(cram[p]) for p in (19, 20, 21, 22, 24, 25, 26, 27, 28, 29, 30, 31)}, 'writes', ncr)
            R.fixed = saved


def x011(offp, onp, fails):
    base = 0x06068000
    G = 0x0606ECDC                                              # the gauge picture x011_gauge draws (10 rows of w bytes)
    for tag, path in (('off', offp), ('on', onp)):
        R, img = setup('X011', base, path)
        print(f'X011 {tag} ({path}): x011_status(unit, side 0), the HP gauge picture read back')
        for hp in (50, 450, 599, 699, 650, 750, 850, 999, 1200, 5000):
            plant_hp(R, hp, 99)
            r, mem, io = run(R, img, 0x06069B60, (UNIT, 0))               # x011_status
            cram = LAST['cram']
            S = 0x0606F9D0
            tier = mem.get(S + 0x101, R.c.rb(S + 0x101))
            w = 112                                                       # 99 + 9 padded: (99 + 9) % 8 = 4 -> pad 4 -> 112
            pic = rows(R, mem, G, w)
            col = 30
            got = (pic[4][5], pic[4][col], pic[3][col])                   # end cap (light), fill (main), outline (dark)
            filled = sum(1 for x in range(w) if pic[4][x] == pic[4][col])
            if tag == 'off':
                t_ = min(hp // 100, 5)
                ok = tier == t_ and got == OLD_PIX[t_]
                print(f'  hp {hp:5d}: band {tier} pixels {tuple(hex(x) for x in got)} {"(the original's band)" if ok else "UNEXPECTED"}')
                if not ok: fails.append(('X011 off', hp))
            else:
                judge('X011', hp, tier, pic[4][col], pic[3][col], pic[4][5], cram, filled, fails)


def x015_update(onp, fails):
    """x015_hp_update (export 4: HP_UPDATE): the bands' run-down (cur 99) / run-up (cur 0) between bands and over 999. SYNTHETIC: a HUD handle and the shown HP, band and
    gauge value planted for the state before the hit, the unit's record for after. side_text (the text redraw) runs as the state's real code."""
    R, img = setup('X015', 0x0609D800, onp)
    print('X015 on: x015_hp_update transitions (old HP, old band) -> new HP: band, gauge value')
    cases = [(650, 6, 850, 8, 0), (850, 8, 650, 6, 99), (1200, 9, 650, 6, 99), (650, 6, 1200, 9, 99), (450, 4, 650, 6, 0), (999, 9, 1000, 9, 99), (1000, 9, 999, 9, 99), (450, 4, 550, 5, 0), (550, 5, 650, 6, 0)]
    for old, otier, new, ntier, ncur in cases:
        R.fixed = []
        plant_hp(R, new, 9999)
        R.fixed += [(0x0609FF08 + i, b) for i, b in enumerate(be(UNIT))] + [(0x0609FF10 + i, b) for i, b in enumerate(be(0x1234))]
        R.fixed += [(0x0609FE90 + i, b) for i, b in enumerate(be(old, 2))] + [(0x0609FE92 + i, b) for i, b in enumerate(be(9999, 2))]
        R.fixed += [(0x0609FE98, otier)]
        R.fixed += [(0x0609FDAC + i, b) for i, b in enumerate(be(99 if old % 100 == 0 or old > 999 else old % 100))]
        r, mem, io = run(R, img, 0x0609DF20, ())
        tier = mem.get(0x0609FE98, otier)
        cur = int.from_bytes(bytes(mem.get(0x0609FDAC + i, 0) for i in range(4)), 'big')
        tgt = int.from_bytes(bytes(mem.get(0x0609FDB4 + i, 0) for i in range(4)), 'big')
        ok = r[0][0] == 'ret' and tier == ntier and (ncur == 99 and cur == 99 or ncur == 0 and cur == 0)
        print(f'  {old:5d} (band {otier}) -> {new:5d}: band {tier} (expected {ntier}), gauge start {cur} (expected {ncur}), result {r[0]} {"PASS" if ok else "FAIL"}')
        if not ok: fails.append(('update', old, new))


def main():
    off15, on15 = OUT + '/x015_off.bin', OUT + '/x015_on.bin'
    off11, on11 = OUT + '/x011_off.bin', OUT + '/x011_on.bin'
    fails = []
    x015(off15, on15, fails)
    x011(off11, on11, fails)
    x015_update(on15, fails)
    print('FAIL' if fails else 'ALL PASS', fails)


if __name__ == '__main__':
    main()
