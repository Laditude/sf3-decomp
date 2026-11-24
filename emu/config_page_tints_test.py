"""The second config page's Battle Tints row (CONFIG_PAGE with BATTLE_TINTS + PD_BATTLE_TINTS; X014 x014_tint 0x06096004 from
x014_scenery_init 0x060901BC, at each combat scene's start): sh2emu, funcdiff's Runner on the real scenery set-up, as
emu/battle_tints_test.py. Two X014 builds under TMP (FIX_OFF: the tint list with the PD's rows, no page; FIX_ON: the same with
CONFIG_PAGE):
    HYBRID_EXTRA_CFLAGS=-I../../Work/banks/layer python -I tools/decomp/build_modules.py --pack --pack-keep --opt BATTLE_TINTS,PD_BATTLE_TINTS,SCENARIO_BANKS --out $TMP/tp/off X014
    HYBRID_EXTRA_CFLAGS=-I../../Work/banks/layer python -I tools/decomp/build_modules.py --pack --pack-keep --opt BATTLE_TINTS,PD_BATTLE_TINTS,SCENARIO_BANKS,CONFIG_PAGE --out $TMP/tp/on X014
    FIX_OFF=tp/off FIX_ON=tp/on python -I emu/config_page_tints_test.py
Cases (the map, the bank and the page's byte, game state +0x112's high nibble, planted): 0 (the build's default, On) and 2
(On): the page build writes exactly what the build without the page writes (the PD's map tinted); 1 (Off): the PD's map's
ramps are the untinted ones (the S3 bank's run on the same map, which no row matches); S3's SD_30 (map 0x1AC, bank 0) with
the tints Off: still halved, the same as without the page (S3's own row always applies)."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
from fixbatch_test import Case, F                          # noqa: E402
import battle_tints_test as T                              # noqa: E402


def case(bank, map_, nib):
    c = Case('X014', 0x06088000)
    gs = c.R.c.rl(0x0602A054)
    c.plant(gs + 0x1A, map_.to_bytes(2, 'big'))
    c.plant(gs + 0x18, (0x23).to_bytes(2, 'big'))
    c.plant(gs + 0x112, bytes([nib << 4]))
    c.plant(T.BANKB, bytes([bank]))
    c.R.steps = 20_000_000
    return c, c.run(0x060901BC, (map_,))


def main():
    bad = 0
    for nib, lab in ((0, 'the default (On)'), (2, 'On'), (1, 'Off')):
        c, (ro, rh) = case(3, 0x1131, nib)
        wo, wn = T.words(ro, c), T.words(rh, c)
        if nib == 1:
            c2, (r2, _) = case(0, 0x1131, nib)                 # the same map on S3's bank: no row matches (untinted)
            plain = T.words(r2, c2)
            ok = wn == plain and wn != wo
            print(f'[PD map 0x1131, tints {lab}] page build: the untinted ramps ({"ok" if ok else "WRONG"}); ramp 1 '
                  f'{[hex(x) for x in wn[1][:4]]}, tinted {[hex(x) for x in wo[1][:4]]}')
        else:
            ok = F.same(ro, rh)
            print(f'[PD map 0x1131, tints {lab}] page build writes what the build without the page writes: {"SAME" if ok else "DIFFERENT"}; '
                  f'ramp 1 {[hex(x) for x in wn[1][:4]]}')
        bad += not ok
    c, (ro, rh) = case(0, 0x1AC, 1)
    ok = T.words(ro, c) == T.words(rh, c)
    print(f'[S3 SD_30 map 0x1AC, tints Off] still S3\'s own tint (as without the page): {"ok" if ok else "WRONG"}; ramp 1 '
          f'{[hex(x) for x in T.words(rh, c)[1][:4]]}')
    bad += not ok
    print('PASS' if not bad else 'FAIL')
    return bad


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
