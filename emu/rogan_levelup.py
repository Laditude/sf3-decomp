"""Rogan's later level-ups (OPT_ROGAN_JOINS, rgn5, 9 Dec 2026): the game's own routine on the game's own state.

    python -I emu/rogan_levelup.py JOINED.state [--levels 5] [--seed N]

JOINED.state is the one emu/rogan_joins_play.py saves at the frame the departure joins him (X033 is loaded at 0x06078000 then, his record
made). SYNTHETIC steps: his EXP (+0x95) is set to 100 before each call, and the call is made on the Python SH-2 (tools/sh2emu.py, the
state's RAM) instead of by a battle's end: the routine is the game's own, X033 export 3 (0x06078024, "apply pending EXP": the level-up when
EXP is past 99, x033_level_up with the growth reading Rogan's Commander row), with the game's own random numbers (1ST's generator: its
state is in the saved RAM; the seed option changes it). Each level's gains are compared with the shifted row's next steps, from the row in
RAM: levels 5-9 the step is ((curve[3] - curve[2]) << 8) / 5 per level (HP (54 - 42) / 5 = 2.4 a level), plus two random 0-127, / 256.
Prints PASS / FAIL lines, exit 0 when all pass."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from beetle import load

REC, CHARS, ROWS = 0xB0, 0x06033BE0, 0x06079030
EXP_CHECK = 0x06078024                                   # X033 export 3
bad = []


def check(ok, what):
    print(('PASS ' if ok else 'FAIL ') + what)
    if not ok: bad.append(what)


def tr(v): return -((-v) // 256) if v < 0 else v // 256


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('state'); ap.add_argument('--levels', type=int, default=5); ap.add_argument('--seed', type=int, default=None)
    a = ap.parse_args()
    c, _ = load(a.state)
    c.max_steps = 20_000_000
    rec = CHARS + REC * 41
    row, p = None, ROWS
    for _ in range(200):
        b = c.read_bytes(p, 123)
        if b[0] == 0xFF: break
        if (b[0], b[1]) == (41, 0x35): row = b
        p += 123
    check(row is not None, 'Rogan\'s Commander row (41, 0x35) is in the X033 in RAM at 0x06078000 + 0x1030')
    b0 = c.read_bytes(rec, REC)
    print(f'before: class {b0[0x78]:#x} level {b0[0x13]} HP {struct.unpack_from(">H", b0, 0x10)[0]} MP {b0[0x12]} atk {b0[0x14]} def {b0[0x15]} agi {b0[0x16]}')
    check(b0[0x78] == 0x35 and b0[0x13] == 5, 'the state has Rogan at class 0x35 level 5')
    tot = [0] * 5
    names = ('HP', 'MP', 'attack', 'defence', 'agility')
    for n in range(b0[0x13], b0[0x13] + a.levels):
        assert c.read_bytes(rec + 0x13, 1)[0] == n
        c.wb(rec + 0x95, 100)                               # SYNTHETIC: EXP past 99
        before = c.read_bytes(rec, REC)
        c.call(EXP_CHECK, 41)
        after = c.read_bytes(rec, REC)
        got = [struct.unpack_from('>H', after, 0x10)[0] - struct.unpack_from('>H', before, 0x10)[0]] + [after[o] - before[o] for o in (0x12, 0x14, 0x15, 0x16)]
        seg = ((3, 2), (4, 3), (5, 4))[0 if n <= 9 else 1 if n <= 14 else 2]       # the curve points the level's step is read from
        den = 5                                              # levels 5-19: the step is divided by 5
        lohi = []
        for i in range(5):
            cv = row[2 + 8 * i:10 + 8 * i]
            d = ((cv[seg[0]] - cv[seg[1]]) << 8) // den
            lohi.append((tr(d), tr(d + 254)))
        ok = after[0x13] == n + 1 and all(lohi[i][0] <= got[i] <= lohi[i][1] for i in range(5))
        check(ok, f'level {n} -> {after[0x13]}: gains HP {got[0]} MP {got[1]} atk {got[2]} def {got[3]} agi {got[4]}; the row allows {lohi}; EXP now {after[0x95]}')
        tot = [tot[i] + got[i] for i in range(5)]
    cv = [row[2 + 8 * i:10 + 8 * i] for i in range(5)]
    step = [(cv[i][3] - cv[i][2]) / 5 for i in range(5)]
    print(f'{a.levels} level-ups, total gains {dict(zip(names, tot))}; the row\'s own step a level {dict(zip(names, [round(x, 2) for x in step]))} '
          f'(x {a.levels}: {[round(x * a.levels, 1) for x in step]})')
    final = c.read_bytes(rec, REC)
    print(f'after: class {final[0x78]:#x} level {final[0x13]} HP {struct.unpack_from(">H", final, 0x10)[0]} MP {final[0x12]} atk {final[0x14]} def {final[0x15]} agi {final[0x16]}')
    print(('PASS' if not bad else 'FAIL') + f' rogan_levelup: {len(bad)} failed')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
