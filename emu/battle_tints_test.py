"""BATTLE_TINTS / PD_BATTLE_TINTS (X014 x014_ramp 0x060900F8, x014_scenery_init 0x060901BC, x014_tint; 22 Nov 2026, the user, PD
difference 31: "If we can retain all S3 visuals then build the tint list as described. Have tints as an option for PD."), off against on.
sh2emu, funcdiff's Runner on the real scenery set-up (x014_scenery_init writes the combat lighting's colour ramps 1 and 15):
    python -I tools/decomp/build_modules.py --pack --pack-keep --out $TMP/t1/off5 X014
    HYBRID_EXTRA_CFLAGS=-I../../Work/banks/layer python -I tools/decomp/build_modules.py --opt BATTLE_TINTS,PD_BATTLE_TINTS,SCENARIO_BANKS --out $TMP/t1/on X014
    FIX_OFF=t1/off5 FIX_ON=t1/on python -I emu/battle_tints_test.py
Cases (the map and the bank planted): S3's SD_30 map 0x1AC and other S3 maps: the switch-on run writes exactly the off run's memory (the
ramps included); the PD's maps 0x1131-0x113A on bank 3: the on ramps are the off ramps times the PD table's factors (16.16, X014 of the
PD disc), which the PD's own game never applied; S1/S2 banks and other banks: unchanged."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
from fixbatch_test import Case, F                          # noqa: E402

BANKB = 0x06025F04 + 1                                     # bank_campaign.bank (banks_map.h)
# the PD's table (X014 0x0609A258 of the PD disc, 16.16): map -> (r, g, b)
PD = {0x1131: (0xE666, 0xE666, 0x10000), 0x1132: (0xE666, 0xCCCC, 0xCCCC), 0x1133: (0xE666,) * 3, 0x1134: (0x10000,) * 3,
      0x1135: (0x10000,) * 3, 0x1136: (0xE666, 0x10000, 0xE666), 0x1137: (0x10000, 0x8000, 0x8000), 0x1138: (0x10000, 0xE666, 0x10000),
      0x1139: (0x10000, 0xE666, 0x10000), 0x113A: (0xE666,) * 3}


def ramps(r, c):
    """ramps 1 and 15 (X014 0x0609A91C + 4k pointers): their 32 words each, from the run's writes"""
    out = []
    for k in (1, 15):
        p = c.R.c.rl(0x0609A91C + 4 * k) if False else None
    return out


def case(bank, map_, battle=0):
    c = Case('X014', 0x06088000)
    gs = c.R.c.rl(0x0602A054)
    c.plant(gs + 0x1A, map_.to_bytes(2, 'big'))
    c.plant(gs + 0x18, battle.to_bytes(2, 'big'))
    c.plant(BANKB, bytes([bank]))
    c.R.steps = 20_000_000
    return c, c.run(0x060901BC, (map_,))


def words(res, c):
    """the colour ramps written: {address: 16-bit word} of the 32 words of ramps 1 and 15"""
    mem = res[1][0]
    out = {}
    for k in (1, 15):
        base = int.from_bytes(bytes(mem.get(0x0609A91C + 4 * k + i, c.R.c.rb(0x0609A91C + 4 * k + i)) for i in range(4)), 'big')
        out[k] = [(mem.get(base + 2 * i) << 8 | mem.get(base + 2 * i + 1)) if mem.get(base + 2 * i) is not None else None for i in range(32)]
    return out


def mul(w, f):
    r, g, b = w & 31, (w >> 5) & 31, (w >> 10) & 31
    return (w & 0x8000) | ((b * f[2] >> 16) << 10) | ((g * f[1] >> 16) << 5) | (r * f[0] >> 16)


def main():
    bad = 0
    for name, bank, map_, battle in (('S3 SD_30 (map 0x1AC)', 0, 0x1AC, 0x6E), ('S3 other map', 0, 0x19D, 5), ('S2 bank on 0x1AC', 2, 0x1AC, 3),
                                      ('S1 bank other map', 1, 0xE4, 4), ('PD bank on a S3 map', 3, 0x19D, 0x23)):
        c, (ro, rh) = case(bank, map_, battle)
        ok = F.same(ro, rh)
        wo = words(ro, c)
        halved = all(w is not None for w in wo[1])
        print(f'[{name}] writes {"SAME" if ok else "DIFFERENT: " + F.detail(ro, rh)}; ramp words written {halved}; calls off {len(ro[2])} on {len(rh[2])}')
        if bank in (1, 2) and map_ == 0x1AC:     # the list is S3's: the old rule tinted any scenario's map 0x1AC; now only S3's (the S1/S2 map of that file number is its own)
            wn = words(rh, c)
            ok = all((x & 31) == ((x >> 5) & 31) == ((x >> 10) & 31) for k in wn for x in wn[k])
            print(f'    on: the ramps are the untinted greys (S1/S2 maps are not the SD_30 of S3): {"ok" if ok else "WRONG"}')
        bad += (not ok)
        if name == 'S3 SD_30 (map 0x1AC)':
            w = words(rh, c)
            print('    ramp 1 on:', [hex(x) for x in w[1][:6]], ' off:', [hex(x) for x in wo[1][:6]])
            bad += w != wo
    for map_, f in PD.items():
        c, (ro, rh) = case(3, map_, 0x23)
        wo, wn = words(ro, c), words(rh, c)
        want = {k: [mul(x, f) for x in wo[k]] for k in wo}
        ok = wn == want
        bad += not ok
        print(f'[PD bank map {map_:#x}] on = off x ({f[0]:#x}, {f[1]:#x}, {f[2]:#x}): {"ok" if ok else "WRONG"}')
        if not ok:
            print('   ', [hex(x) for x in wn[1][:4]], [hex(x) for x in want[1][:4]])
    c, (ro, rh) = case(0, 0x1131, 0x23)
    ok = words(ro, c) == words(rh, c)
    bad += not ok
    print(f'[S3 bank, the PD map] unchanged: {"ok" if ok else "WRONG"}')
    return bad


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
