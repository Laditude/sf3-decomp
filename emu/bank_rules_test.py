"""BANK_S3_RULES (22 Nov 2026, the user, round 19: "if we know the gaiden will need it, worth resolving now"): S3's battle-id rules of X012, X019,
X023 and X027 apply only in S3's bank with OPT_BANK_BATTLES. sh2emu, funcdiff's Runner, the switch-off build against the switch-on one (BANK_BATTLES=1
with SCENARIO_BANKS), the bank byte (bank_campaign.bank) and the battle id planted:
    python -I tools/decomp/build_modules.py --out $TMP/g1/offo X012 X019 X023 X027
    HYBRID_EXTRA_CFLAGS=-I../../Work/banks/layer python -I tools/decomp/build_modules.py --opt BANK_BATTLES=1,SCENARIO_BANKS --out $TMP/g1/on X012 X019 X023 X027
    FIX_OFF=g1/offo FIX_ON=g1/on python -I emu/bank_rules_test.py
Cases: X012 x012_region_triggers_round (0x06076D90: nothing in battle 90 once game state +0x11F bit 0 is set) and X023 x023_uniques (0x06078F2C: after
flag 0x3EB items 87 and 89 back into the deals), in bank 0 (the same as off) and bank 2 (the rule off: the function does its work on an id S3 keys)."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
from fixbatch_test import Case, F, be                      # noqa: E402

BANKB = 0x06025F04 + 1                                     # bank_campaign.bank (banks_map.h)


def run(mod, base, fn, bank, battle, flag=None, g11f=0):
    c = Case(mod, base)
    gs = c.R.c.rl(0x0602A054)
    c.plant(gs + 24, battle.to_bytes(2, 'big'))
    c.plant(gs + 0x11F, bytes([g11f]))
    c.plant(BANKB, bytes([bank]))
    if flag is not None: c.plant(0x06030FA0 + (flag >> 3), bytes([0xFF]))
    c.R.steps = 5_000_000
    ro, rh = c.run(fn, ())
    return ro, rh


def main():
    bad = 0
    for bank in (0, 2):
        ro, rh = run('X012', 0x06070000, 0x06076D90, bank, 90, g11f=1)
        same = F.same(ro, rh)
        print(f'[X012 region triggers, battle 90, bank {bank}] off result {ro[0]} calls {len(ro[2])}; on result {rh[0]} calls {len(rh[2])}; {"SAME" if same else "differs"}')
        bad += same != (bank == 0)
        ro, rh = run('X023', 0x06078000, 0x06078F2C, bank, 107, flag=0x3EB)
        same = F.same(ro, rh)
        print(f'[X023 uniques, flag 0x3EB, bank {bank}] off calls {len(ro[2])}; on calls {len(rh[2])}; {"SAME" if same else "differs"}')
        bad += same != (bank == 0)
    return bad


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
