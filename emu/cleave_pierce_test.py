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
single: x013_action with no area weapon: the on build writes exactly what the off build writes (an ordinary attack)
cp7 (3 Dec 2026 phase 4; FIX_ON the ATTACK_AREA=1 build): the scene shows the aimed unit alone and the other units' damage is a notice on the battle map
  notes13: x013_action's main script holds the aimed unit's lines only; the side script at the action's +0x20 holds each other unit's (a hit {99, damage}, a miss {98}); each
    damage equals the one an ordinary single-target attack on that unit gives (the same random answers, no critical), a miss for every extra when the roll says so, the unit's own
  counter: x013_area_hits with the aimed unit's counter flag and HP: it stops the effect (no side script, EXP and the snapshot untouched), the aimed unit down (no counter) does not
  notes12: X012's x012_area_notes (the HELPER 0x0607AB00, reached by export 18 with spell -2): arguments set and the sentence shown (its codes read at x003_say) for a hit, the miss's own
    line (0x8CF / 0x8D0 by X014's kind), the unit-down lines; the kind from the weapon's modifier (Cleave / Pierce); a wide line broken in two (the width stubbed 200 / 300 / 301)
  apply: X013's x013_area_apply (the HELPER 0x060818C0): the hits' damage taken off the units' HP (X002 export 55), only for a weapon action with more than one unit
  raw: X003's x003_msg_size on the notice's codes at an address: the width of the sentence with the unit names (the text's own, in the engine's English font)"""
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


# the words each command carries (docs/ENGINE_NOTES.md "Battle Skip": X014's runner), 97 / 98 / 99 this mode's own (the head {EXP, gold} of the other units, a miss, a hit's damage)
CMDW = {c: 0 for c in range(100)}
CMDW.update({c: 1 for c in (0, 2, 4, 25, 26, 3, 10, 30, 31, 34, 35, 36, 37, 38, 39, 48, 49, 99)})
CMDW.update({c: 2 for c in (9, 23, 28, 40, 41, 42, 43, 97, *range(51, 61), 62, 63, 64)})
CMDW[27] = 3


def parse(words):
    """a command script as [(command, words...)] up to the -1"""
    out, i = [], 0
    while i < len(words) and words[i] != -1:
        c = words[i]; n = CMDW.get(c, 0)
        out.append((c,) + tuple(words[i + 1:i + 1 + n])); i += 1 + n
    return out


def side_of(m, act, n=52):
    return parse(act_words(m, act + 0x20, n))


def run_area(rnd=50, ids=None, area=3, counter_unit=None):
    """x013_action on the on build with the planted weapon area (three enemies on a line), random answering rnd; the side script pre-filled with -1 as x007_area_list does"""
    c = Case('X013', 0x06080000)
    R = c.R.c
    cells = {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)}
    ca = Case('X012', 0x06070000)
    ca.R = c.R
    setup(ca, area, cells)
    ids = ids or [ENEMY[1], ENEMY[2], ENEMY[3]]
    act = SCR + 0x2000
    c.plant(act, be(0, 2) + be(0, 2) + be(0, 2) + be(len(ids), 2) + b''.join(be(u, 2) for u in ids) + be(0xFFFF, 2) + bytes(40))
    c.plant(act + 0x20, be(0xFFFF, 2) * 52)
    c.stub(0x060137BC, [rnd] if not isinstance(rnd, list) else rnd)
    c.stub(0x060111C0, [0])
    ro, rh = c.run(0x06080B5C, (ATT, act))
    return c, ro, rh, act


def single_damage(unit, rnd=50):
    """the damage an ordinary attack of the actor on `unit` alone gives: the weapon without an area (the same build), command 27's first word"""
    c = Case('X013', 0x06080000)
    ca = Case('X012', 0x06070000)
    ca.R = c.R
    setup(ca, 0, {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)})
    act = SCR + 0x2000
    c.plant(act, be(0, 2) * 3 + be(1, 2) + be(unit, 2) + be(0xFFFF, 2) + bytes(40))
    c.stub(0x060137BC, [rnd]); c.stub(0x060111C0, [0])
    ro, rh = c.run(0x06080B5C, (ATT, act))
    m = rh[1][0]
    cmds = [x for x in parse(script_of(m)) if x[0] == 27]
    return cmds[0][1] if cmds else None, m


def action_checks():
    print('[action] x013_action, CP7 (the scene shows the aimed unit alone): SYNTHETIC Pierce 1x3 weapon, three enemies on a line north of unit 7')
    c, ro, rh, act = run_area()
    m = rh[1][0]
    hits_n = (m.get(0x06087EB8, 0) << 8) | m.get(0x06087EB9, 0)
    hits = act_words(m, 0x06087EBA, 4)
    check(hits_n == 3 and sorted(hits[:3]) == sorted(ENEMY.values()), f'hit list: {hits_n} units {hits[:3]}')
    exp = (m.get(0x06087E80, 0) << 8) | m.get(0x06087E81, 0)
    check(1 <= exp <= 49, f'EXP {exp} (1..49, summed over three hits, in the scene\'s EXP line)')
    main = parse(script_of(m))
    flat = ' '.join(str(w) for x in main for w in x)
    check(not any(x[0] in (10, 11, 99, 98) for x in main), f'the scene\'s script has no switch to another unit and no extra line: {len(main)} commands')
    print('   main script:', flat[:300])
    side = side_of(m, act)
    units = [x[1] for x in side if x[0] == 10]
    check(units == [ENEMY[2], ENEMY[3]], f'the side script switches to each extra unit: {units}')
    dmg = {}
    cur = None
    for x in side:
        if x[0] == 10: cur = x[1]
        if x[0] == 99: dmg[cur] = x[1]
    print('   side script:', ' '.join(str(w) for x in side for w in x)[:300])
    # x013_area_apply: the other units' HP down by those damages after the results, the aimed unit's alone (the scene's) untouched
    c0 = Case('X013', 0x06080000)
    h0 = {u: c0.R.c.rw(REC(u) + 0x82) for u in ENEMY.values()}
    hp1 = {u: (m.get(REC(u) + 0x82, h0[u] >> 8) << 8) | m.get(REC(u) + 0x83, h0[u] & 255) for u in ENEMY.values()}
    want = {ENEMY[1]: h0[ENEMY[1]], ENEMY[2]: max(0, h0[ENEMY[2]] - dmg.get(ENEMY[2], 0)), ENEMY[3]: max(0, h0[ENEMY[3]] - dmg.get(ENEMY[3], 0))}
    check(hp1 == want, f'HP after the action: {hp1}, expected {want} (the aimed unit {ENEMY[1]:#x} unchanged: the scene applies its damage)')
    # the standard formula: the damage an ordinary single-target attack on that unit gives (the same random answers, no critical)
    for u in (ENEMY[2], ENEMY[3]):
        d, _ = single_damage(u)
        check(d is not None and dmg.get(u) == d, f'unit {u:#x}: the notice\'s damage {dmg.get(u)} == the ordinary attack\'s {d}')
    # every extra misses (random 0: the aimed unit crits at once, the extras roll 1 in 32)
    c, ro, rh, act = run_area(rnd=0)
    m = rh[1][0]
    side = side_of(m, act)
    check([x[0] for x in side if x[0] in (98, 99)] == [98, 98], f'random 0: both extra units miss, each with its own marker 98 (no damage): {[x[0] for x in side if x[0] in (98, 99)]}')
    check(not any(x[0] == 23 for x in parse(script_of(m))), 'the scene\'s script carries no line for them')


def counter_checks():
    print('[counter] x013_area_hits (0x060805AC): the aimed unit counters (flag set, still standing) -> no Cleave / Pierce effect; down -> the others are hit: SYNTHETIC planted snapshot')
    res = {}
    for name, aimed_hp, counter in (('counter', 5, 1), ('aimed down', 0, 1), ('no counter', 5, 0)):
        c = Case('X013', 0x06080000)
        ca = Case('X012', 0x06070000); ca.R = c.R
        setup(ca, 3, {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)})
        act, snap, scr = SCR + 0x2000, SCR + 0x4000, SCR + 0x6000
        ids = [ENEMY[1], ENEMY[2], ENEMY[3]]
        c.plant(act, be(0, 2) * 3 + be(3, 2) + b''.join(be(u, 2) for u in ids) + be(0xFFFF, 2) + bytes(40))
        c.plant(act + 0x20, be(0xFFFF, 2) * 52)
        c.plant(0x06087F4C, be(act)); c.plant(0x06087E84, be(ATT)); c.plant(0x06087EA1, bytes([counter]))
        c.plant(0x06086A0C, be(snap)); c.plant(0x06087E74, be(scr))
        ent = [(ENEMY[1], aimed_hp), (ATT, 30), (ENEMY[2], 30), (ENEMY[3], 30)] + [(0xFFFF, 0)] * 116
        c.plant(snap, b''.join(be(u, 2) + be(h, 2) + bytes(20) for u, h in ent))
        c.stub(0x060137BC, [50]); c.stub(0x060111C0, [0])
        ro, rh = c.run(0x060805AC, ())
        m = rh[1][0]
        res[name] = (side_of(m, act) if any(a in m for a in range(act + 0x20, act + 0x88)) else [], rd32(m, 0x06087E74), act_words(m, 0x06087EBA, 4), (m.get(0x06087E80, 0) << 8) | m.get(0x06087E81, 0))
    check(res['counter'][0] == [] and res['counter'][3] == 0 and not any(res['counter'][2][:1]), 'the aimed unit counters: no side script, no hit, no EXP')
    check(any(x[0] == 99 for x in res['aimed down'][0]), 'the aimed unit down (no counter happens): the others are hit')
    check(any(x[0] == 99 for x in res['no counter'][0]), 'no counter roll: the others are hit')



def decode(c, cpu, a):
    """the notice's codes at address a (u16 each, to the 0): a string with {u} (0x12), {n} (0x16), {wait} (6), {nl} (3)"""
    out = []
    for k in range(80):
        v = cpu.rw(a + 2 * k)
        if v == 0: break
        out.append({0x12: '{u}', 0x16: '{n}', 6: '{wait}', 3: '{nl}'}.get(v, chr(v) if 31 < v < 127 else f'<{v:#x}>'))
    return ''.join(out)


def notes12():
    print('[notes12] X012 x012_area_notes (export 18, spell -2): SYNTHETIC side script and weapon area on battle 10')
    for area, word in ((3, 'Pierce'), (1, 'Cleave')):
        for width in (200, 300, 301):
            c = Case('X012', 0x06070000)
            R = c.R
            cpu = R.c
            setup(c, area, {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)})
            words = [32, 10, ENEMY[2], 0, 20, 11, 0, 10, 99, 17, 36, ENEMY[2], 31, 0x8BD,          # a hit for 17, the unit down
                     32, 10, ENEMY[3], 0, 20, 11, 0, 10, 98, -1]                                     # a miss
            out = SCR + 0x3000
            c.plant(out, b''.join(be(w & 0xFFFF, 2) for w in words))
            log = []
            def stub(addr, name, f=None):
                def g(c_):
                    log.append((name, tuple(c_.r[4:8])))
                    if f: f(c_)
                cpu.stubs[addr] = g
            def say(c_): log[-1] = ('say', (decode(c, c_, c_.r[4]) if c_.r[4] >= 0x06000000 else c_.r[4],))
            def size(c_):
                for k in range(4): c_.wb(c_.r[5] + k, (width >> (8 * (3 - k))) & 255)           # *w (a 32-bit word)
                for k in range(4): c_.wb(c_.r[6] + k, 0 if k < 3 else 16)                        # *h
            def miss(c_): c_.r[0] = 1                                                          # X014's kind: 1 dodges (0 / 2 block)
            stub(0x06036914, 'arg'); stub(0x060368A8, 'say', say); stub(0x06036968, 'size', size); stub(0x060883C0, 'miss', miss)
            R.extra = c.ovl_on
            rh = R.run(c.on, 0x06072438, (ATT, 0xFFFFFFFE, 0, out, ATTR))
            seq = [(n, a[:2] if n == 'arg' else a[:1]) for n, a in log if n in ('arg', 'say')]
            text = ('{u} took {n} ' + word + ' damage from {u}!{wait}') if width <= 300 else ('{u} took {n} ' + word + ' damage{nl}from {u}!{wait}')
            exp = [('arg', (ENEMY[2], 1)), ('arg', (17, 5)), ('arg', (ATT, 1)), ('say', (text,)),
                   ('arg', (ENEMY[2], 1)), ('say', (0x8BD,)),                                  # the unit down: its name and message
                   ('arg', (ENEMY[3], 1)), ('say', (0x8D0,))]                                    # a miss with kind 1: dodges
            check(rh[0][0] == 'ret' and seq == exp, f'{word}, width {width}: the notices in order: {seq}')


def apply13():
    print('[apply] X013 x013_area_apply (0x060818C0): SYNTHETIC side script on battle 10')
    for kind, count, expect in ((0, 3, True), (0, 1, False), (1, 3, False)):
        c = Case('X013', 0x06080000)
        act = SCR + 0x2000
        words = [97, 12, 30, 32, 10, ENEMY[2], 0, 20, 11, 0, 10, 99, 17, 36, ENEMY[2], 31, 0x8BD, 32, 10, ENEMY[3], 0, 20, 11, 0, 10, 98, 32, 10, ENEMY[1], 0, 20, 11, 0, 10, 99, 2, -1]       # (the head {97, EXP, gold} first)
        c.plant(act, be(kind, 2) + be(0, 2) * 2 + be(count, 2) + b''.join(be(u, 2) for u in (ENEMY[1], ENEMY[2], ENEMY[3])) + be(0xFFFF, 2) + bytes(20) + b''.join(be(w & 0xFFFF, 2) for w in words))
        c.plant(0x06087F4C, be(act))
        hp = lambda u: c.R.c.rw(REC(u) + 0x82)
        h0 = {u: hp(u) for u in ENEMY.values()}
        ro, rh = c.run(0x060818C0, ())
        m = rh[1][0]
        got = {u: ((m.get(REC(u) + 0x82, h0[u] >> 8) << 8) | m.get(REC(u) + 0x83, h0[u] & 255)) for u in ENEMY.values()}
        want = {ENEMY[1]: max(0, h0[ENEMY[1]] - 2), ENEMY[2]: max(0, h0[ENEMY[2]] - 17), ENEMY[3]: h0[ENEMY[3]]} if expect else dict(h0)
        check(got == want, f'kind {kind}, {count} unit(s): HP now {got}, expected {want}' + ('' if expect else ' (unchanged)'))


def raw():
    print('[raw] X003: a message given as the address of its codes (x003_open, the notice): x003_msg_size on the sentence, the arguments kept')
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools', 'decomp'))
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools', 'builder'))
    import gen_area_text, area_text
    for name, s in area_text.lines():
        cds, brk = gen_area_text.codes(s)
        c = Case('X003', 0x06036800)
        ptr = SCR + 0x500
        c.plant(ptr, b''.join(be(v, 2) for v in cds))
        for i, (v, t) in enumerate(((ENEMY[2], 1), (17, 5), (ATT, 1))):
            c.plant(0x0603C620 + 4 * i, be(v)); c.plant(0x0603C658 + i, bytes([t]))
        ro, rh = c.run(0x06036968, (ptr, SCR + 0x600, SCR + 0x604))
        m = rh[1][0]
        w = rd32(m, SCR + 0x600)
        text = ''.join(chr(v) if 31 < v < 127 else '.' for v in act_words(m, 0x0603C660, 60) if v)
        kept = [(rd32(m, 0x0603C620 + 4 * i), m.get(0x0603C658 + i)) for i in range(3)]
        check(rh[0][0] == 'ret' and 0 < w < 600 and ' took 17 ' + name.capitalize() + ' damage from ' in text, f'{name}: width {w}, expanded "{text}"')
        check(kept == [(ENEMY[2], 1), (17, 5), (ATT, 1)], f'  the three arguments kept for the message itself: {kept}')
        # the same codes, the break at the space before "from": two lines
        c2 = cds[:]; c2[brk] = 3
        c = Case('X003', 0x06036800)
        c.plant(ptr, b''.join(be(v, 2) for v in c2))
        for i, (v, t) in enumerate(((ENEMY[2], 1), (17, 5), (ATT, 1))):
            c.plant(0x0603C620 + 4 * i, be(v)); c.plant(0x0603C658 + i, bytes([t]))
        ro, rh = c.run(0x06036968, (ptr, SCR + 0x600, SCR + 0x604))
        m = rh[1][0]
        check(rd32(m, SCR + 0x604) > 16 or rd32(m, SCR + 0x604) == 32, f'  with the break (code 3 at {brk}) the message is two lines: height {rd32(m, SCR + 0x604)}')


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


def mains(m):
    """the {9, EXP, gold} the scene's script ends with"""
    return [x for x in parse(script_of(m)) if x[0] == 9]


def exp_checks():
    print('[exp] CP8 B: the scene\'s EXP line counts the aimed unit alone; the other units\' EXP and gold are the side script\'s head {97, EXP, gold}: SYNTHETIC Pierce 1x3, units 2 and 3 monsters planted with 1 HP and 100 / 50 gold')
    one = run_area(ids=[ENEMY[1]])
    m1 = one[1][1][0]
    c, ro, rh, act = run_area(ids=[ENEMY[1], ENEMY[2], ENEMY[3]])
    m3 = rh[1][0]
    c0 = Case('X013', 0x06080000)
    # (the first run has the extras alive, so no gold anywhere)
    s9 = mains(m3)
    s9_1 = mains(m1)
    check(len(s9) == 1 and s9 == s9_1, f'three units hit: the scene\'s {{9, EXP, gold}} {s9} equals the aimed unit alone\'s {s9_1}')
    side = side_of(m3, act)
    check(side and side[0][0] == 97 and side[0][1] >= 1 and side[0][2] == 0, f'the side script\'s head {side[0] if side else None}: the others\' EXP (at least 1), no gold (nobody died)')
    # the extras die: every monster unit 1 HP, gold planted (the aimed unit too: its gold stays the scene's)
    res = {}
    for ids in ([ENEMY[1]], [ENEMY[1], ENEMY[2], ENEMY[3]]):
        c = Case('X013', 0x06080000)
        R = c.R.c
        cells = {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)}
        ca = Case('X012', 0x06070000); ca.R = c.R
        setup(ca, 3, cells)
        for u, gold in ((ENEMY[1], 20), (ENEMY[2], 100), (ENEMY[3], 50)):
            c.plant(REC(u) + 0x82, be(1, 2)); c.plant(REC(u) + 0x48, be(gold, 2))
        act = SCR + 0x2000
        c.plant(act, be(0, 2) * 3 + be(len(ids), 2) + b''.join(be(u, 2) for u in ids) + be(0xFFFF, 2) + bytes(40))
        c.plant(act + 0x20, be(0xFFFF, 2) * 52)
        c.stub(0x060137BC, [50]); c.stub(0x060111C0, [0])
        ro, rh = c.run(0x06080B5C, (ATT, act))
        res[len(ids)] = (mains(rh[1][0]), side_of(rh[1][0], act), rd32(rh[1][0], 0x06087E8C) >> 16)
    (n9, ns, _), (a9, as_, _) = res[1], res[3]
    print('   aimed alone', n9, '; three units', a9, as_[:1])
    bonus = lambda g: g
    check(a9 and n9 and a9[0][2] == n9[0][2] == 20, f'the scene\'s gold word with three monsters down: {a9[0][2] if a9 else None} == the aimed unit\'s alone {n9[0][2] if n9 else None} (20)')
    check(as_ and as_[0][0] == 97 and as_[0][2] == 150, f'the head\'s gold {as_[0] if as_ else None}: 100 + 50 of the two others (no support bonus in this state)')
    check(a9 and n9 and a9[0][1] == n9[0][1], f'the scene\'s EXP {a9[0][1] if a9 else None} == the aimed unit alone\'s {n9[0][1] if n9 else None}')


def map12():
    print('[map] CP8 B: X012 on the map after the notices: the EXP line, the record\'s EXP, the force\'s gold, X031 for a level-up, then the level-up window: SYNTHETIC head {97, 12, 30} planted on battle 10')
    for exp0, spell in ((50, False), (95, False), (95, True)):
        c = Case('X012', 0x06070000)
        R = c.R
        cpu = R.c
        setup(c, 3, {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)})
        c.plant(REC(ATT) + 0x95, bytes([exp0]))
        out = SCR + 0x3000
        words = [97, 12, 30, 32, 10, ENEMY[2], 0, 20, 11, 0, 10, 98, -1]
        c.plant(out, b''.join(be(w & 0xFFFF, 2) for w in words))
        blk = SCR + 0x3400                                                  # X031's result block: level 7, a spell (index 2 or none), gains 4 0 0 0 2
        gl = [7, 2 if spell else -1, 4, 0, 0, 0, 2]
        c.plant(blk, b''.join(be(w & 0xFFFF, 2) for w in gl))
        if spell:
            c.plant(REC(ATT) + 0x28, bytes([0, 0]))                         # (placeholder: spell slot 2's id / level bytes below)
        log = []
        def stub(addr, name, f=None):
            def g(c_):
                log.append((name, tuple(c_.r[4:8])))
                if f: f(c_)
            cpu.stubs[addr] = g
        def say(c_): log[-1] = ('say', (c_.r[4],))
        def width(c_): c_.r[0] = 40
        def winnew(c_): c_.r[0] = 5
        def x031(c_): c_.r[0] = blk
        def miss(c_): c_.r[0] = 1
        for a_, n_ in ((0x06036914, 'arg'), (0x060368A8, 'say'), (0x060883C0, 'miss'), (0x06036968, 'size'), (0x06036908, 'preset'), (0x06036920, 'style'),
                       (0x0603683C, 'close'), (0x060120D8, 'loadwait'), (0x060124BC, 'queue'), (0x0601423C, 'fadeb'), (0x06014284, 'fadew'),
                       (0x06014090, 'fadewait'), (0x060150CC, 'taskoff'), (0x06010BA8, 'cbreset'), (0x0602A00C, 'scene'), (0x060111C0, 'wait')):
            stub(a_, n_, say if n_ == 'say' else None)
        stub(0x060883C0, 'miss', miss); stub(0x0603695C, 'width', width); stub(0x06036824, 'winnew', winnew); stub(0x060368D8, 'textat'); stub(0x0604C800, 'x031', x031)
        R.extra = c.ovl_on
        rh = R.run(c.on, 0x06072438, (ATT, 0xFFFFFFFE, 0, out, ATTR))
        names = [n for n, a in log]
        texts = [(a[0], a[1:]) for n, a in log if n == 'textat']
        r = rh[1][0]
        exp1 = r.get(REC(ATT) + 0x95)
        gold1 = rd32(r, rd32(r, 0x0602A054) + 12) if rd32(r, 0x0602A054) else None
        lvl = exp0 + 12 > 99
        check(rh[0] == ('ret', 1 if lvl else 0), f'EXP {exp0} + 12: export 18 / -2 returns {rh[0]} (1: X031 read, the map to be built again)' if lvl else f'EXP {exp0} + 12: returns {rh[0]}, no X031')
        check([t[0] for t in texts[:2]] == [0x91D, 0x91C], f'  the lines: gold 0x91D then EXP 0x91C: {[hex(t[0]) for t in texts[:2]]}')
        check(exp1 == exp0 + 12, f'  the record\'s EXP {exp0} -> {exp1}')
        check(('x031' in names) == lvl and ('queue' in names) == lvl and (any(n == 'queue' and a[:2] == (0x1DD, 0x0604C800) for n, a in log)) == lvl, f'  X031 (file 0x1DD to 0x0604C800) read only for the level-up: {lvl}')
        check('say' in names and 0x8D0 in [a[0] for n, a in log if n == 'say'], '  the notices still shown before the EXP line (the miss line)')
        if lvl:
            blkw = act_words(r, out, 8)
            check(blkw[:7] == gl and blkw[7] == 1, f'  the result block kept at the script\'s start: {blkw}')
            # the level-up window (export 18 / -3) from those words (the map built again)
            c2 = Case('X012', 0x06070000); R2 = c2.R; cpu2 = R2.c
            setup(c2, 3, {ATT: (27, 29), ENEMY[1]: (27, 28), ENEMY[2]: (27, 27), ENEMY[3]: (27, 26)})
            if spell:
                c2.plant(REC(ATT) + 0x24 + 4, bytes([0x15])); c2.plant(REC(ATT) + 0x25 + 4, bytes([3]))       # spell slot 2: id 0x15, level 3
            c2.plant(out, b''.join(be(w & 0xFFFF, 2) for w in blkw))
            c2.plant(0x060214B0, be(0x0100, 2))                                 # a button pressed (the window waits for one)
            log2 = []
            def stub2(addr, name, f=None):
                def g(c_):
                    log2.append((name, tuple(c_.r[4:8])))
                    if f: f(c_)
                cpu2.stubs[addr] = g
            for a_, n_ in ((0x06036914, 'arg'), (0x06036908, 'preset'), (0x06036920, 'style'), (0x0603683C, 'close'), (0x060111C0, 'wait'), (0x060368D8, 'textat')):
                stub2(a_, n_)
            stub2(0x0603695C, 'width', lambda c_: c_.r.__setitem__(0, 40)); stub2(0x06036824, 'winnew', lambda c_: c_.r.__setitem__(0, 5))
            R2.extra = c2.ovl_on
            rh2 = R2.run(c2.on, 0x06072438, (ATT, 0xFFFFFFFD, 0, out, ATTR))
            lines = [(a[0]) for n, a in log2 if n == 'textat']
            args = [(a[0], a[1]) for n, a in log2 if n == 'arg']
            want = [0x91F] + ([0x921] if spell else []) + [0x924, 0x928]
            print('   -3 result', rh2[0]); check(rh2[0][0] == 'ret' and lines == want, f'  the level-up window (-3): lines {[hex(x) for x in lines]}, expected {[hex(x) for x in want]}')
            check(args[:2] == [(ATT, 1), (7, 5)], f'  the first line\'s arguments: the unit and the level {args[:2]}')
            check(log2.count(('winnew', log2[[n for n, a in log2].index('winnew')][1])) == 1, '  one window for the lines')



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
    which = _argv[1:] or ['geometry', 'reach', 'cells', 'action', 'counter', 'notes12', 'apply', 'raw', 'x007', 'single', 'exp', 'map']
    for w in which:
        {'geometry': geometry, 'reach': reach, 'cells': cells, 'action': action_checks, 'x007': x007, 'single': single, 'modeb': modeb, 'killcredit': killcredit, 'counter': counter_checks, 'notes12': notes12, 'apply': apply13, 'raw': raw, 'exp': exp_checks, 'map': map12}[w]()
    print('RESULT', 'FAIL ' + str(len(fails)) if fails else 'PASS')
    sys.exit(1 if fails else 0)
