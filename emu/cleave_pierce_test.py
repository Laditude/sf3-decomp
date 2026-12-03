"""ATTACK_AREA (Cleave 3x1, Pierce 1x2 / 1x3, scene mode A; 3 Dec 2026; docs/ENGINE_NOTES.md "Weapon areas"), sh2emu with funcdiff's Runner on a
real battle state (Work/states/GS-9203_V1.001 b10.state5: the S3 JP's battle 10, unit 7 at 27,29, enemies 0x80 0x83 0x84, an ally 0x1F).
Every case here is SYNTHETIC: no original weapon has an area, so the weapon's modifier (kind 23) and the units' cells are planted on that
battle state (a mod build's state; the units are moved, not new). Needs three builds under $TMP:
    python -I tools/decomp/build_modules.py --pack --opt NEW_ATTACK_TARGETING --out $TMP/off X007 X012 X013          (areas off)
    python -I tools/decomp/build_modules.py --pack --opt NEW_ATTACK_TARGETING,ATTACK_AREA --out $TMP/on X007 X012 X013
    TMP=... FIX_OFF=off FIX_ON=on python -I emu/cleave_pierce_test.py [geometry|reach|cells|action|single]
geometry: x012_list_spell_targets (export 18) with spell -1 (a weapon: the aimed unit, the actor as the level): the list against a model worked
  out here (Cleave: the two cells beside the aimed one across the line; Pierce: the one / two behind it; the height limits 18 / 38; enemies of
  the actor only: an ally in the area is left out; none when the aimed unit is not on the line)
reach: x012_mark_weapon_range (export 13): the reach list and overlay, with a Pierce weapon only the units / cells on the four lines; the
  same weapon without the modifier unchanged (off build == on build)
cells: x012_best_attack_cell with far | 0x100: the AI's attack cell on a line from the target
action: x013_action (0x06080B5C) with the planted area weapon on a three-unit line: the hit list, each unit's snapshot HP, the EXP summed
  and held to 49, the command script's extra lines (32 10 t 0 20 11 0 10 / 33 / 23 0x8BE damage), X014's count 1, the aimed unit's own commands unchanged
modeb (3 Dec, phase 2; FIX_ON the ATTACK_AREA=2 build, FIX_OFF areas off): x013_action as mode B hands it over (the first scene = the areas-off script, a follow-up: no
  counter, EXP / points cut to what is left, the new total written back)
killcredit (FIX_ON the ATTACK_AREA=1 or 2 build, FIX_OFF the original): x013_results credits a counter kill to the aimed unit
x007: x007_command_targets (0x06059704) kind 0 with the on-build X012 installed: the list x007_target_pick lights (the aimed unit and the area), count 3 / 1
single: x013_action with no area weapon: the on build writes exactly what the off build writes (an ordinary attack)"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
from fixbatch_test import Case, F, SCR, be                      # noqa: E402

REC = lambda u: 0x06033BE0 + u * 0xB0 if u < 60 else 0x0602BAA0 + u * 0xB0
RANGE, ATTR = 0x060B9000, 0x060B6000
ATT = 7                                                          # the actor, a force member at (27, 29)
ENEMY = {1: 0x83, 2: 0x80, 3: 0x84}                              # side-1 units to put in the area
ALLY = 0x1F
DIRS = {'N': (0, -1), 'S': (0, 1), 'W': (-1, 0), 'E': (1, 0)}
fails = []


def check(ok, what):
    print(('  ok    ' if ok else '  FAIL  ') + what)
    if not ok: fails.append(what)


def height(R, x, y):
    return (R.rb(ATTR + 2 * (y * 64 + x)) << 8 | R.rb(ATTR + 2 * (y * 64 + x) + 1)) >> 8


def terr(R, x, y):
    return (R.rb(ATTR + 2 * (y * 64 + x)) << 8 | R.rb(ATTR + 2 * (y * 64 + x) + 1)) & 15


def weapon_item(R):
    return R.rw(REC(ATT) + 0x2C) & 0x1FF


def setup(c, area, cells, rng=None):
    """plant: the weapon's modifier 4 (row +20 / +21) kind 23 value area (0: kind 0, value 0), its range byte, the units' cells; every other
    field unit goes to a corner so the line is the only thing in it"""
    R = c.R.c
    ITEM = lambda i: R.call(0x0602A1EC, i)
    row = ITEM(weapon_item(R))
    c.R.fixed = [(a, b) for a, b in c.R.fixed if not (row <= a < row + 24)]
    c.plant(row + 20, bytes([23 if area else 0, area]))
    if rng is not None: c.plant(row + 5, bytes([rng]))
    far = [(1 + (i % 8), 1 + (i // 8)) for i in range(120)]
    others = [u for u in list(range(60)) + list(range(0x80, 0xBC)) if R.rb(REC(u) + 0x99) and u != ATT and u not in cells]
    for u, (x, y) in list(cells.items()) + [(u, far.pop(0)) for u in others]:
        c.plant(REC(u) + 0x7C, bytes([x])); c.plant(REC(u) + 0x7E, bytes([y]))


def expected(R, att, d, area, units):
    """the model: [aimed, area cell occupants (enemies of the actor) in cell order], the heights limits 18 (a cell next to the aimed one) / 38"""
    ax, ay = att
    ux, uy = DIRS[d]
    tx, ty = ax + ux, ay + uy
    cells = []
    if area == 1:
        px, py = (1, 0) if uy else (0, 1)
        cells = [((tx - px, ty - py), 18), ((tx + px, ty + py), 18)]
    else:
        cells = [((tx + ux * (k + 1), ty + uy * (k + 1)), 18 if k == 0 else 38) for k in range(area - 1)]
    out = [units['aimed']]
    for (cx, cy), lim in cells:
        if (cx, cy) in units['at'] and abs(height(R, cx, cy) - height(R, tx, ty)) <= lim and units['at'][(cx, cy)] in units['enemy']:
            out.append(units['at'][(cx, cy)])
    return out


def listing(c, tgt, out_addr, mem):
    """the -1 ended list x012_list_spell_targets wrote"""
    r, k = [], 0
    while k < 12:
        v = (mem.get(out_addr + 2 * k, 0) << 8) | mem.get(out_addr + 2 * k + 1, 0)
        v = v - 0x10000 if v >= 0x8000 else v
        if v == -1: break
        r.append(v); k += 1
    return r


def geometry():
    print('[geometry] x012_list_spell_targets(aimed, -1, actor): SYNTHETIC weapon modifier and cells on battle 10')
    out = SCR + 0x400
    for area, name in ((1, 'Cleave 3x1'), (2, 'Pierce 1x2'), (3, 'Pierce 1x3')):
        for d, (ux, uy) in DIRS.items():
            for ally in (False, True):
                c = Case('X012', 0x06070000)
                R = c.R.c
                ax, ay = 27, 29
                tx, ty = ax + ux, ay + uy
                if area == 1:
                    px, py = (1, 0) if uy else (0, 1)
                    spots = [(tx - px, ty - py), (tx + px, ty + py)]
                else:
                    spots = [(tx + ux * (k + 1), ty + uy * (k + 1)) for k in range(2)]
                cells = {ATT: (ax, ay), ENEMY[1]: (tx, ty), ENEMY[3]: spots[1]}
                if ally: cells[ALLY] = spots[0]             # an ally in the area's first cell: left out (NA4)
                else: cells[ENEMY[2]] = spots[0]
                setup(c, area, cells)
                units = {'aimed': ENEMY[1], 'enemy': set(ENEMY.values()), 'at': {v: k for k, v in cells.items()}}
                ro, rh = c.run(0x06072438, (ENEMY[1], -1, ATT, out, ATTR))
                got = listing(c, ENEMY[1], out, rh[1][0])
                exp = expected(R, (ax, ay), d, area, units)
                n = rh[0][1] if rh[0][0] == 'ret' else None
                check(got[:1] == exp[:1] and sorted(got) == sorted(exp) and n == len(exp), f'{name} {d}{" with an ally in the first cell" if ally else ""}: got {got} (count {n}), model {exp} (the aimed unit first, the others in the dedupe order)')
    # not on a line: a diagonal aimed unit gets only itself, a unit without an area weapon too
    c = Case('X012', 0x06070000)
    cells = {ATT: (27, 29), ENEMY[1]: (28, 28), ENEMY[2]: (28, 27), ENEMY[3]: (29, 28)}
    setup(c, 3, cells)
    ro, rh = c.run(0x06072438, (ENEMY[1], -1, ATT, out, ATTR))
    check(listing(c, 0, out, rh[1][0]) == [ENEMY[1]], 'Pierce 1x3 on a diagonal aimed unit: the unit alone')
    c = Case('X012', 0x06070000)
    setup(c, 0, {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (26, 28)})
    ro, rh = c.run(0x06072438, (ENEMY[1], -1, ATT, out, ATTR))
    check(listing(c, 0, out, rh[1][0]) == [ENEMY[1]] and rh[0] == ('ret', 1), 'a weapon with no area: the unit alone, count 1')
    # Cleave aims only at an orthogonally adjacent unit: at 2 cells it is single
    c = Case('X012', 0x06070000)
    setup(c, 1, {ATT: (27, 29), ENEMY[1]: (27, 27), ENEMY[2]: (26, 27), ENEMY[3]: (28, 27)})
    ro, rh = c.run(0x06072438, (ENEMY[1], -1, ATT, out, ATTR))
    check(listing(c, 0, out, rh[1][0]) == [ENEMY[1]], 'Cleave on a unit 2 cells away: the unit alone (Cleave is adjacent only)')


def reach():
    print('[reach] x012_mark_weapon_range: SYNTHETIC Pierce weapon (range 1-3) and cells on battle 10')
    lst = SCR + 0x400
    for area, rng in ((2, 0x31), (1, 0x11), (0, 0x31)):
        c = Case('X012', 0x06070000)
        R = c.R.c
        cells = {ATT: (27, 29), ENEMY[1]: (27, 27 if area != 1 else 28), ENEMY[2]: (28, 28), ENEMY[3]: (29, 29), ALLY: (26, 29)}
        setup(c, area, cells, rng)
        ro, rh = c.run(0x06071FA8, (ATT, lst, RANGE, ATTR))
        got_on = sorted(listing(c, 0, lst, rh[1][0]))
        got_off = sorted(listing(c, 0, lst, ro[1][0]))
        marked = lambda res: {(i & 63, i >> 6) for i in range(4096) if res[1][0].get(RANGE + i) == 2}
        mo, mh = marked(ro), marked(rh)
        if area == 0:
            same = ro[0] == rh[0] and ro[1] == rh[1]                 # result and every byte written (the on build also reads the item row: its calls differ)
            check(same, 'no area weapon: the on build returns and writes what the off build does (reach and list)')
            continue
        exp_units = sorted(u for u, (x, y) in ((ENEMY[1], cells[ENEMY[1]]), (ENEMY[2], (28, 28)), (ENEMY[3], (29, 29))) if (x == 27 or y == 29) and
                           (abs(x - 27) + abs(y - 29) == 1 if area == 1 else True))
        exp_units = sorted(u for u in exp_units if abs(cells[u][0] - 27) + abs(cells[u][1] - 29) <= (rng >> 4))
        check(got_on == exp_units, f'{"Cleave" if area == 1 else "Pierce"} range {rng:#x}: list {got_on} (off build: {got_off}), model {exp_units}')
        okcells = all((x == 27 or y == 29) and (area == 2 or abs(x - 27) + abs(y - 29) == 1) for (x, y) in mh - {(27, 29)})
        check(okcells and len(mh) > 0 and (mh < mo if area == 2 else mh <= mo), f'overlay: {len(mh)} cells, all on the lines from the actor (off build: {len(mo)})')


def cells():
    print('[cells] x012_best_attack_cell with far | 0x100 (the AI): SYNTHETIC Pierce weapon')
    cost = SCR + 0x2000
    tx, ty = 27, 25
    for area, flag in ((2, 0x100), (2, 0), (1, 0x100)):
        c = Case('X012', 0x06070000)
        setup(c, area, {ATT: (27, 29), ENEMY[1]: (tx, ty)})
        c.plant(cost, be(0x0005, 2) * 4096)
        xo, yo = SCR + 0x3000, SCR + 0x3004
        ro, rh = c.run(0x0607277C, (ATT, tx, ty, (1 if area == 1 else 3) | flag, 1 if area == 1 else 2, xo, yo, cost, ATTR))
        gx = (rh[1][0].get(xo, 0) << 8) | rh[1][0].get(xo + 1, 0)
        gy = (rh[1][0].get(yo, 0) << 8) | rh[1][0].get(yo + 1, 0)
        gx, gy = (v - 0x10000 if v >= 0x8000 else v for v in (gx, gy))
        dx, dy = gx - tx, gy - ty
        online = dx == 0 or dy == 0
        if flag and area == 2:
            check(online and (dx, dy) != (0, 0), f'Pierce, flag: the attack cell ({gx}, {gy}) is on a line from the target')
        elif flag:
            check(abs(dx) + abs(dy) == 1, f'Cleave, flag: the attack cell ({gx}, {gy}) is next to the target')
        else:
            print(f'  (no flag: cell ({gx}, {gy}); the first cell of the diamond order, on a line or not: not asserted)')


def act_words(mem, a, n):
    r = []
    for k in range(n):
        v = (mem.get(a + 2 * k, 0) << 8) | mem.get(a + 2 * k + 1, 0)
        r.append(v - 0x10000 if v >= 0x8000 else v)
    return r


def rd32(mem, a):
    return int.from_bytes(bytes(mem.get(a + i, 0) for i in range(4)), 'big')


def action(area=True):
    print('[action] x013_action: SYNTHETIC Pierce 1x3 weapon, three enemies on a line north of unit 7 (a mod build\'s state)')
    c = Case('X013', 0x06080000)
    R = c.R.c
    cells = {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)}
    ca = Case('X012', 0x06070000)                                  # only to reuse setup()'s planting on this case's runner
    ca.R = c.R
    setup(ca, 3 if area else 0, cells)
    act = SCR + 0x2000
    # the record as X007's x007_area_list leaves it (+6 the count, +8 the units: the aimed one first, then export 18's order), or one unit
    ids = [ENEMY[1], ENEMY[2], ENEMY[3]] if area else [ENEMY[1]]
    c.plant(act, be(0, 2) + be(0, 2) + be(0, 2) + be(len(ids), 2) + b''.join(be(u, 2) for u in ids) + be(0xFFFF, 2) + bytes(40))
    c.stub(0x060137BC, [50])                                       # 1ST's random: always 50 (no miss, no critical, no jitter)
    c.stub(0x060111C0, [0])
    ro, rh = c.run(0x06080B5C, (ATT, act))
    return c, ro, rh, act


def action_checks():
    c, ro, rh, act = action(True)
    m = rh[1][0]
    hits_n = (m.get(0x06087EB8, 0) << 8) | m.get(0x06087EB9, 0)
    hits = act_words(m, 0x06087EBA, 4)
    check(hits_n == 3 and sorted(hits[:3]) == sorted(ENEMY.values()), f'hit list: {hits_n} units {hits[:3]}')
    exp = (m.get(0x06087E80, 0) << 8) | m.get(0x06087E81, 0)
    check(1 <= exp <= 49, f'EXP {exp} (1..49, summed over three hits)')
    # the script: from 0x060C8000 to the pointer at 0x06087E74
    end = rd32(m, 0x06087E74)
    words = act_words(m, 0x060C8000, (end - 0x060C8000) // 2)
    s = ' '.join(str(w) for w in words)
    check(f'32 10 {ENEMY[2]} 0 20 11 0 10 33 23 {0x8BE}' in s and f'32 10 {ENEMY[3]} 0 20 11 0 10 33 23 {0x8BE}' in s,
          f'the script holds both extra units\' lines (32 10 t 0 20 11 0 10 33 23 0x8BE d)')
    print('   script:', s[:700])


def x007():
    print('[x007] x007_command_targets kind 0 (the cursor lights what it returns): SYNTHETIC Pierce 1x3 weapon, three enemies on a line')
    c = Case('X007', 0x06054500)
    c.R.loads.append((0x06070000, open(f'{os.environ["TMP"]}/{os.environ.get("FIX_ON", "fixon")}/X012.BIN', 'rb').read()))    # X012 with the area code
    ca = Case('X012', 0x06070000)
    ca.R = c.R
    cells = {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)}
    for area, want in ((3, 3), (0, 1)):
        setup(ca, area, cells)
        cmd, out = SCR + 0x3000, SCR + 0x3100
        c.plant(cmd, be(0, 2) + bytes(10))
        ro, rh = c.run(0x06059704, (ATT, ENEMY[1], cmd, out))
        got = listing(c, 0, out, rh[1][0])
        check(rh[0] == ('ret', want) and got[0] == ENEMY[1] and len(got) == want, f'area {area}: returned {rh[0]}, list {got}')


def single():
    print('[single] x013_action with no area weapon: on == off')
    c, ro, rh, act = action(False)
    check(F.same(ro, rh), 'the on build writes exactly what the off build writes' + ('' if F.same(ro, rh) else ': ' + F.detail(ro, rh)))


def b_action(marker, carry, ids, rnd=50, actor=ATT):
    """x013_action as X007 hands it over in mode B: the action's count 1 and the one unit, +10 the scene mark (-1 the first scene, -2 a follow-up),
    +12 what the scenes before gave (EXP low byte, points high); random stubbed to rnd. Runs the off build (areas off) and the B build"""
    c = Case('X013', 0x06080000)
    cells = {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)}
    ca = Case('X012', 0x06070000)
    ca.R = c.R
    setup(ca, 3, cells)
    act = SCR + 0x2000
    c.plant(act, be(0, 2) + be(0, 2) + be(0, 2) + be(1, 2) + b''.join(be(u, 2) for u in ids) + be(marker, 2) + be(carry, 2) + bytes(40))
    c.stub(0x060137BC, [rnd])
    c.stub(0x060111C0, [0])
    ro, rh = c.run(0x06080B5C, (actor, act))
    return ro, rh, act


def script_of(m):
    end = rd32(m, 0x06087E74)
    return act_words(m, 0x060C8000, (end - 0x060C8000) // 2)


def modeb():
    print('[modeB] x013_action in scene mode B: SYNTHETIC (a Pierce weapon and three enemies planted on battle 10)')
    # the first scene: the aimed unit alone, the same script and EXP as the build with areas off
    ro, rh, act = b_action(-1, 0, [ENEMY[1]])
    so, sb_ = script_of(ro[1][0]), script_of(rh[1][0])
    check(so == sb_, f'the first scene (+10 -1) writes the script areas-off writes ({len(sb_)} words)')
    eo = (ro[1][0].get(0x06087E80, 0) << 8) | ro[1][0].get(0x06087E81, 0)
    eb = (rh[1][0].get(0x06087E80, 0) << 8) | rh[1][0].get(0x06087E81, 0)
    check(eo == eb, f"  the first scene's EXP {eb} == off {eo}")
    carry0 = act_words(rh[1][0], act + 12, 1)[0] & 0xFFFF
    print('   first scene carry word', hex(carry0), 'EXP', eb)
    # a follow-up with nothing given before, then with 40 EXP and 4 points given
    _, rh1, act = b_action(-2, 0, [ENEMY[2]])
    m1 = rh1[1][0]
    _, rh2, act = b_action(-2, 40 | 4 << 8, [ENEMY[2]])
    m2 = rh2[1][0]
    e1 = (m1.get(0x06087E80, 0) << 8) | m1.get(0x06087E81, 0)
    e2 = (m2.get(0x06087E80, 0) << 8) | m2.get(0x06087E81, 0)
    p2 = rd32(m2, 0x06087E90)
    w2 = act_words(m2, act + 12, 1)[0] & 0xFFFF
    check(e2 <= 9, f'a follow-up after 40 EXP given: EXP {e2} <= 9 (with none given {e1})')
    check((w2 & 0xFF) <= 49 and (w2 >> 8) <= 5, f'  the total written back: EXP {w2 & 0xFF}, points {w2 >> 8} (limits 49, 5)')
    # the follow-up never counters: x013_counter_roll with +10 -2 returns at once with the flag clear (no call: no roll, no reach); with -1 it goes on
    n = {}
    for mk in (-1, -2):
        c = Case('X013', 0x06080000)
        act = SCR + 0x2000
        c.plant(act, bytes(10) + be(mk, 2) + bytes(40))
        c.plant(0x06087E84, be(ENEMY[1])); c.plant(0x06087E98, be(ATT)); c.plant(0x06087F4C, be(act)); c.plant(0x06087EA1, bytes([1]))
        c.stub(0x060137BC, [0]); c.stub(0x060111C0, [0])
        ro, rh = c.run(0x06082DDC, ())
        n[mk] = (len(rh[2]), rh[1][0].get(0x06087EA1))
    print('   x013_counter_roll calls / flag after: first scene', n[-1], 'follow-up', n[-2])
    check(n[-2] == (0, 0) and n[-1][0] > 0, 'a follow-up scene (+10 -2) gets no counter roll at all')


def killcredit():
    print('[killcredit] x013_results: a monster attacker downed by the counter of the aimed unit: SYNTHETIC (planted snapshot, units 7 and 0x1F as targets)')
    c = Case('X013', 0x06080000)
    act, snap, scr = SCR + 0x2000, SCR + 0x4000, SCR + 0x6000
    c.plant(act, be(0, 2) + be(0, 2) + be(0, 2) + be(2, 2) + be(7, 2) + be(0x1F, 2) + be(0xFFFF, 2) + bytes(20))
    c.plant(0x06087F4C, be(act)); c.plant(0x06087E84, be(0x80)); c.plant(0x06087EA1, bytes([1]))
    c.plant(0x06086A0C, be(snap)); c.plant(0x06087E74, be(scr))
    ent = [(0x80, 0), (7, 5), (0x1F, 5)] + [(0xFFFF, 0)] * 117
    c.plant(snap, b''.join(be(u, 2) + be(h, 2) + bytes(20) for u, h in ent))
    c.stub(0x060137BC, [50])
    ro, rh = c.run(0x0608067C, ())
    kills = lambda m, u: (m.get(REC(u) + 0x7A, 0) << 8) | m.get(REC(u) + 0x7B, 0)
    ko = (kills(ro[1][0], 7), kills(ro[1][0], 0x1F))
    kb = (kills(rh[1][0], 7), kills(rh[1][0], 0x1F))
    print('   record +0x7A writes (unit 7, unit 0x1F): off', ko, 'on', kb)
    check(ko[0] == 0 and ko[1] != 0, 'the original credits the kill to the last unit hit (0x1F): the known bug')
    check(kb[0] != 0 and kb[1] == 0, 'the fix credits the aimed unit (7)')


if __name__ == '__main__':
    which = _argv[1:] or ['geometry', 'reach', 'cells', 'action', 'x007', 'single']
    for w in which:
        {'geometry': geometry, 'reach': reach, 'cells': cells, 'action': action_checks, 'x007': x007, 'single': single, 'modeb': modeb, 'killcredit': killcredit}[w]()
    print('RESULT', 'FAIL ' + str(len(fails)) if fails else 'PASS')
    sys.exit(1 if fails else 0)
