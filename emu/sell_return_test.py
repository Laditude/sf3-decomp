"""OPT_SELL_RETURN, the Tweak Items retain value (26 Nov 2026, the user, round 37: "the setting is the part of the price you
lose when selling: 25 % as the original (3/4 back), down to 0 % (the full price back)"): X023's three selling prices run in
sh2emu (funcdiff's Runner) on a real-play state, each build against its expected price. Needs the builds (not packed, so the
functions keep their entry addresses):
    python -I tools/decomp/build_modules.py --out $TMP/qs/off X023
    python -I tools/decomp/build_modules.py --opt SELL_RETURN=100 --out $TMP/qs/r100 X023     (setting 0 % lost)
    python -I tools/decomp/build_modules.py --opt SELL_RETURN=80 --out $TMP/qs/r80 X023       (setting 20 % lost)
    python -I emu/sell_return_test.py [STATE] [MEMBER]
STATE: default the user's b10 state3 (Scenario 3, a field, force 3, 2,360 gold), MEMBER its character 7 (Julian, a Medical
Herb in his bag's first slot). The shop's member list (X023's MEMBERS, filled when a shop opens) gets the member; the menus
answer through stubs: the member picker the first member then none, the slot picker the bag's first slot (2) then none,
the question Yes. Checked, per build: x023_sell (0x060795A4) the offer's number (x003_msg_arg_set(price, 5)) and the gold
after (game state +0x0C, x023_gold_add's real code), x023_sell_old (0x06079ED4) the same for the member's weapon (slot 0),
x023_item_info (0x0607BC80, mode 1) the number it draws (x003_number). Prints one line a case and PASS / FAIL."""
import sys, os
ROOT = os.environ.get('SF3SYNC_ROOT', os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/emu'); sys.path.insert(0, ROOT + '/tools/sh2')
import funcdiff as F
from paths import WORK

TMP = os.environ['TMP']
STATE = sys.argv[1] if len(sys.argv) > 1 else WORK + '/states/GS-9203_V1.001 b10.state3'
MEMBER = int(sys.argv[2], 0) if len(sys.argv) > 2 else 7
BASE = 0x06078000
MEMBERS = 0x0607F200
GS_PTR = 0x0602A054
MSG_ARG, NUMBER, ITEM_ROW = 0x06036914, 0x060368E4, 0x0602A1EC
UI = [0x060368A8, 0x060369D4, 0x06036860, 0x06036848, 0x060368D8,           # X003: say, close all, area, clear, text
      0x0607BAA8, 0x0607BBCC, 0x0607C040, 0x0607C0C0, 0x0607BFA0,           # X023: windows, icons, face, gold window
      0x0607B698, 0x0607BC1C, 0x06054590,                                   # the panel, the info line, X008's icons
      0x0602A228, 0x0602A258, 0x0602A1B0]                                    # X002: item removed, deal added, recompute
BUILDS = (('off', 'off (the original 3/4)', lambda p: (p * 3) >> 2), ('r100', 'SELL_RETURN=100 (0 % lost)', lambda p: p),
          ('r80', 'SELL_RETURN=80 (20 % lost)', lambda p: p * 80 // 100))


def word(mem, a, n=4):
    b = [mem.get(a + i) for i in range(n)]
    return None if None in b else int.from_bytes(bytes(b), 'big')


def runner(blob, ovl):
    R = F.Runner(STATE, BASE, len(blob), ovl)
    R.fixed += [(MEMBERS + i, b) for i, b in enumerate(MEMBER.to_bytes(2, 'big') + b'\xff\xff')]
    for a in UI + [MSG_ARG, NUMBER]: R.stub(a, [0])   # (the two recorded under their export address)
    R.stub(0x0607B048, [0, -1])          # x023_member_pick
    R.stub(0x0607C168, [2, -1])          # x023_slot_pick
    R.stub(0x0607C63C, [0])              # x023_question: Yes
    R.stub(0x0607AF80, [1])              # x023_has_items
    R.stub(0x06036824, [0x060E0000])     # x003_export3: a window
    R.stub(0x0607C670, [1])              # x023_usable
    R.steps = 5_000_000
    return R


def main():
    c, _ = F.load(STATE)
    gs = c.rl(GS_PTR)
    gold0 = c.rl(gs + 12)
    rec = 0x06033BE0 + 0xB0 * MEMBER
    herb = ((c.rb(rec + 48) << 8) | c.rb(rec + 49)) & 0x1FF
    weapon = ((c.rb(rec + 44) << 8) | c.rb(rec + 45)) & 0x1FF
    bad = 0
    for d, label, want in BUILDS:
        p = f'{TMP}/qs/{d}/X023.BIN'
        blob, ovl = open(p, 'rb').read(), F.overflow(p)
        R = runner(blob, ovl)
        # the item rows: X002's export 41 answers the row's address; read the price (+0, u16) the way the game does
        rows = {}
        for it in (herb, weapon):
            R2 = F.Runner(STATE, BASE, len(blob), ovl)
            r0 = R2.run(blob, ITEM_ROW, (it,))[0]
            a = r0[1]
            rows[it] = (c.rb(a) << 8) | c.rb(a + 1)
        # 1. x023_sell: the offer and the gold
        r0, (mem, io), calls = R.run(blob, 0x060795A4, ())
        offer = [a[0] for t, a in calls if t == MSG_ARG and len(a) > 1 and a[1] == 5]
        gold = word(mem, gs + 12)
        exp = want(rows[herb])
        ok = r0[0] == 'ret' and offer == [exp] and gold == gold0 + exp
        print(f'[{label}] x023_sell item {herb:#x} price {rows[herb]}: offer {offer}, gold {gold0} -> {gold} '
              f'(+{None if gold is None else gold - gold0}); expected +{exp}: {"ok" if ok else "WRONG"} ({r0[0]})')
        bad += not ok
        # 2. x023_sell_old: the weapon taken off, offered back
        R = runner(blob, ovl)
        r0, (mem, io), calls = R.run(blob, 0x06079ED4, (MEMBER, 0, 0, weapon))
        offer = [a[0] for t, a in calls if t == MSG_ARG and len(a) > 1 and a[1] == 5]
        gold = word(mem, gs + 12)
        exp = want(rows[weapon]) if weapon not in (0x100, 0x12A) and rows[weapon] else 0
        ok = r0[0] == 'ret' and offer == ([exp] if exp else []) and (gold or gold0) == gold0 + exp
        print(f'[{label}] x023_sell_old item {weapon:#x} price {rows[weapon]}: offer {offer}, gold {gold0} -> {gold} '
              f'expected +{exp}: {"ok" if ok else "WRONG"} ({r0[0]})')
        bad += not ok
        # 3. x023_item_info in the sell mode: the number drawn
        R = runner(blob, ovl)
        r0, (mem, io), calls = R.run(blob, 0x0607BC80, (herb, 1, 1, 2))
        nums = [a[0] for t, a in calls if t == NUMBER and len(a) > 1 and a[1] == 7]
        exp = want(rows[herb])
        ok = r0[0] == 'ret' and nums == [exp]
        print(f'[{label}] x023_item_info item {herb:#x} mode 1: drawn {nums}; expected {exp}: {"ok" if ok else "WRONG"} ({r0[0]})')
        bad += not ok
    print('PASS' if not bad else f'FAIL ({bad})')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
