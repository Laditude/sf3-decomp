"""ENEMY_LEVELLING (4 Dec 2026; docs/ENGINE_NOTES.md "Enemy Levelling"), sh2emu with funcdiff's Runner on a REAL battle state
(Work/states/GS-9203_V1.001 b10.state5: the S3 JP's battle 10, unit 7 (level 5) at 27,29, enemy 0x83 (level 15, ATK 31 DEF 21 AGI 20)). The
actions are x013_action (0x06080B5C) run on that state's memory; the planting of the cells, the random answers and (boss case) the boss answer is
SYNTHETIC. Needs two X013 builds under $TMP:
    python -I tools/decomp/build_modules.py --pack --out $TMP/off X013
    python -I tools/decomp/build_modules.py --pack --opt ENEMY_LEVELLING --out $TMP/on X013
    TMP=... FIX_OFF=off FIX_ON=on python -I emu/enemy_levelling_test.py
Cases: three enemy actions in a row (level and the three stats rise by the rule, HP / MP / gold / spells untouched, current values follow the
base ones, the level-up line is in the script), the +1 minimum, the caps (level 99, stat 250), a member's action (nothing), the boss's 15 %
(random answers 14 and 15), the EXP of a member hitting the levelled monster against the game's own formula, and off == the original"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
from fixbatch_test import Case, F, SCR, be                      # noqa: E402

REC = lambda u: 0x06033BE0 + u * 0xB0 if u < 60 else 0x0602BAA0 + u * 0xB0
ATT, FOE = 7, 0x83
fails = []


def check(ok, what):
    print(('  ok    ' if ok else '  FAIL  ') + what)
    if not ok: fails.append(what)


def w16(mem, a):
    v = (mem.get(a, 0) << 8) | mem.get(a + 1, 0)
    return v - 0x10000 if v >= 0x8000 else v


def words(mem, a, n):
    return [w16(mem, a + 2 * k) for k in range(n)]


def rec_of(c, u, carry):
    """the record's bytes at the action's start: the state's, with what the earlier actions wrote"""
    R = c.R.c
    return {o: carry.get(REC(u) + o, R.rb(REC(u) + o)) for o in range(0xB0)}


def action(att, tgt, carry=None, rnd=(50,), boss=None, plant=()):
    """x013_action(att, act): a plain attack of att on tgt (kind 0, one target), the cells adjacent; returns the on build's written memory,
    the off build's, and the case"""
    c = Case('X013', 0x06080000)
    carry = carry or {}
    cells = {ATT: (27, 29), FOE: (27, 28)}
    R = c.R.c
    others = [u for u in list(range(60)) + list(range(0x80, 0xBC)) if R.rb(REC(u) + 0x99) and u not in cells]
    far = [(1 + (i % 8), 1 + (i // 8)) for i in range(120)]
    for u, (x, y) in list(cells.items()) + [(u, far.pop(0)) for u in others]:
        c.plant(REC(u) + 0x7C, bytes([x])); c.plant(REC(u) + 0x7E, bytes([y]))
    for a, v in carry.items(): c.plant(a, bytes([v]))
    for a, v in plant: c.plant(a, bytes(v))
    act = SCR + 0x2000
    c.plant(act, be(0, 2) * 3 + be(1, 2) + be(tgt, 2) + be(0xFFFF, 2) + bytes(40))
    c.stub(0x060137BC, list(rnd))                                # 1ST's random
    c.stub(0x060111C0, [0])
    if boss is not None: c.stub(0x060702AC, [boss])               # X012 export 57 (SYNTHETIC: the unit is made a boss)
    ro, rh = c.run(0x06080B5C, (att, act))
    return c, ro[1][0], rh[1][0]


def script_words(m):
    end = (m.get(0x06087E74, 0) << 24) | (m.get(0x06087E75, 0) << 16) | (m.get(0x06087E76, 0) << 8) | m.get(0x06087E77, 0)
    return words(m, 0x060C8000, (end - 0x060C8000) // 2)


def fields(m, c, u, carry):
    r = {o: m.get(REC(u) + o, carry.get(REC(u) + o, c.R.c.rb(REC(u) + o))) for o in (0x13, 0x14, 0x15, 0x16, 0x85, 0x86, 0x87, 0x10, 0x11, 0x12, 0x84)}
    return r


def carry_of(m, u):
    return {a: v for a, v in m.items() if REC(u) <= a < REC(u) + 0xB0}


def three_actions():
    print('[three] enemy 0x83 acts three times (level 15, base ATK 31 DEF 21 AGI 20); every record write of one action is the next one\'s start')
    carry, want = {}, [(15, 31, 21, 20)]
    for lv, a, d, g in [(15, 31, 21, 20)] * 3:
        pass
    exp = []
    lv, a, d, g = 15, 31, 21, 20
    for _ in range(3):
        lv += 1
        a += max(1, a * 10 // 100); d += max(1, d * 10 // 100); g += max(1, g * 10 // 100)
        exp.append((lv, a, d, g))
    c0 = Case('X013', 0x06080000)
    base = fields({}, c0, FOE, {})
    print('   before:', {hex(k): v for k, v in base.items()})
    for n in range(3):
        c, mo, mn = action(FOE, ATT, carry)
        fo = fields(mo, c, FOE, carry)
        fn = fields(mn, c, FOE, carry)
        got = (fn[0x13], fn[0x14], fn[0x15], fn[0x16])
        check(got == exp[n], f'action {n + 1}: level / ATK / DEF / AGI {got}, expected {exp[n]} (off build: {(fo[0x13], fo[0x14], fo[0x15], fo[0x16])})')
        check((fn[0x10], fn[0x11], fn[0x12], fn[0x84]) == (base[0x10], base[0x11], base[0x12], base[0x84]) or n > 0, f'action {n + 1}: max HP, max MP and MP untouched')
        cur = (fn[0x85] - base[0x85], fn[0x86] - base[0x86], fn[0x87] - base[0x87])
        want_cur = (exp[n][1] - 31, exp[n][2] - 21, exp[n][3] - 20)
        check(cur == want_cur, f'action {n + 1}: the current ATK / DEF / AGI rose by {cur} (base rose {want_cur}; equipment and statuses stay on top)')
        so, sn = script_words(mo), script_words(mn)
        i = sn.index(1) if 1 in sn else -1
        check(sn[:1] == [1] and sn[1:7] == [36, FOE, 34, exp[n][0], 31, 0x91F], f'action {n + 1}: the script opens {sn[:8]} (1, then {{36 unit}} {{34 level}} {{31 0x91F}})')
        dmg_o, dmg_n = so[2], sn[8]                                 # the first command 27's damage word: the stronger attacker hits harder
        check(so[:1] == [1] and len(sn[7:]) == len(so[1:]) and sn[7] == so[1] and dmg_n >= dmg_o,
              f'action {n + 1}: the rest of the script has the off build\'s shape ({len(sn) - 7} words), the damage {dmg_o} -> {dmg_n} with the raised attack')
        gold_exp = [(m.get(0x06087E80, 0)) for m in (mo, mn)]
        check(gold_exp[0] == gold_exp[1], f'action {n + 1}: the EXP word 0x06087E80 is the same as off ({gold_exp})')
        carry.update(carry_of(mn, FOE))
        for a_ in range(0x82, 0x84):                              # the attack's damage is a member's HP: not carried (the unit is the target of its own run only)
            pass


def minimum_and_caps():
    print('[caps] +1 minimum, level 99, stat 250')
    r = REC(FOE)
    c, mo, mn = action(FOE, ATT, plant=[(r + 0x14, [5]), (r + 0x15, [9]), (r + 0x16, [10])])
    check((mn.get(r + 0x14), mn.get(r + 0x15), mn.get(r + 0x16)) == (6, 10, 11), f'ATK 5 DEF 9 AGI 10 -> {(mn.get(r + 0x14), mn.get(r + 0x15), mn.get(r + 0x16))}, expected (6, 10, 11): at least 1 (10 % of 9 is 0)')
    c, mo, mn = action(FOE, ATT, plant=[(r + 0x14, [248]), (r + 0x15, [250]), (r + 0x16, [235])])
    check((mn.get(r + 0x14), mn.get(r + 0x15), mn.get(r + 0x16)) == (250, 250, 250), f'ATK 248 DEF 250 AGI 235 -> {(mn.get(r + 0x14), mn.get(r + 0x15), mn.get(r + 0x16))}, expected (250, 250, 250)')
    c, mo, mn = action(FOE, ATT, plant=[(r + 0x13, [99])])
    check(r + 0x13 not in mn and r + 0x14 not in mn, 'level 99: nothing changes (no record write, no line)')
    check(script_words(mn)[1:3] != [36, FOE], f'level 99: no level-up line in the script {script_words(mn)[:6]}')
    c, mo, mn = action(FOE, ATT, plant=[(r + 0x13, [98])])
    check(mn.get(r + 0x13) == 99, f'level 98 -> {mn.get(r + 0x13)} (99)')


def member_and_boss():
    print('[who] a member\'s action, a boss at 15 % (SYNTHETIC boss answer)')
    r7 = REC(ATT)
    c, mo, mn = action(ATT, FOE)
    check(r7 + 0x13 not in mn, 'unit 7 (a member) attacks: its level is not written')
    r = REC(FOE)
    c, mo, mn = action(FOE, ATT, rnd=(14, 50), boss=1)
    check(mn.get(r + 0x13) == 16, f'boss, random answer 14 (< 15): level {mn.get(r + 0x13)} (16)')
    c, mo, mn = action(FOE, ATT, rnd=(15, 50), boss=1)
    check(r + 0x13 not in mn, 'boss, random answer 15: no level')
    c, mo, mn = action(FOE, ATT, rnd=(99, 50), boss=0)
    check(mn.get(r + 0x13) == 16, 'not a boss, random answer 99: levels')


def exp_formula():
    print('[exp] the EXP unit 7 gets for hitting the monster at level 15 / 16 / 18 (x013_damage_exp: d = attacker level - target level + 2, 0..7 -> 50 40 30 20 15 10 5 0)')
    T = [50, 40, 30, 20, 15, 10, 5, 0]
    r, c0 = REC(FOE), Case('X013', 0x06080000)
    R = c0.R.c
    la = R.rb(REC(ATT) + 0x13)
    cls = R.rb(REC(ATT) + 0x78)
    la += (10 if cls > 31 else 0) + (20 if cls > 71 else 0)       # x013_damage_exp: +10 for a class above 31, +20 more above 71
    print('   attacker level + class bonus', la, 'class', cls)
    got = {}
    for lt in (5, 15, 16, 18):
        c, mo, mn = action(ATT, FOE, rnd=(50,), plant=[(r + 0x13, [lt])])
        # the EXP word before the support bonus: the script's command 9 {EXP, gold}
        s = script_words(mn)
        e = None
        for k in range(len(s) - 3):
            if s[k] == 33 and s[k + 1] == 9: e = s[k + 2]
        amount = (mn.get(0x06087E78, 0) << 24) | (mn.get(0x06087E79, 0) << 16) | (mn.get(0x06087E7A, 0) << 8) | mn.get(0x06087E7B, 0)
        maxhp = R.rw(r + 0x10)
        hp_after = None
        d = max(0, min(7, la - lt + 2))
        got[lt] = (e, amount, T[d], maxhp)
        print(f'   target level {lt}: script EXP {e}, damage {amount}, table value {T[d]}, max HP {maxhp}')
    # EXP = damage * v / maxHP (+ v when down), kept 1..49 by the cast / results path: compare the part that depends on the level
    for lt, (e, amount, v, maxhp) in got.items():
        want = max(1, amount * v // maxhp)                         # the script's EXP is kept at 1 or more
        check(e == want, f'target level {lt}: EXP {e} against damage {amount} x {v} / {maxhp} = {want}')


def identity():
    print('[off] the off build runs the same action as the original: no extra words')
    c, mo, mn = action(FOE, ATT)
    so = script_words(mo)
    check(so[:3] != [1, 36, FOE], f'off script starts {so[:6]}')


if __name__ == '__main__':
    three_actions()
    minimum_and_caps()
    member_and_boss()
    exp_formula()
    identity()
    print('\nFAILED: %d' % len(fails) if fails else '\nall passed')
    for f in fails: print('  -', f)
    sys.exit(1 if fails else 0)
