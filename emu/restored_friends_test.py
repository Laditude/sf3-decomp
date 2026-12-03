"""RESTORED_FRIENDSHIPS (phase 1) off against on, in sh2emu (funcdiff's Runner) on a REAL battle state of the original disc (Work/states
GS-9203_V1.001 b10.state5, Battle 2, the user's own play). The state's party units stand far apart and have no friendship worth a level,
so the setup is SYNTHETIC, and labelled so in every line: the units' map cells are put next to each other (record +0x7C x, +0x7E z) and the
pairs' friendship points are set through X002's own export 29 (0x0602A15C), as a pair that fought together would have them; the restored
columns come from a test characters.csv (RESTORED_FRIENDS_DATA, below). Everything else (the records, X002, the spell rows, X013's
own tables) is the state's.

    python -I emu/restored_friends_test.py build        the two X013 builds (switch off; on, with the test characters.csv's types in place), in OUT
    pypy3 -I emu/restored_friends_test.py [CASE ...]    the checks (cases: types regen turn_end exp_gold resist)
OUT is Work/tmp/rfriend/out (the first argument of a run may be --out DIR).
Prints one line a check and ends with RESULT PASS / FAIL (expected numbers worked out here from the CSV values, not read from the build)."""
import sys, os
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
WORK = 'P:/Projects/Modding - SF3 Project/Work'
OUT = os.environ.get('RFR_OUT') or WORK + '/tmp/rfriend/out'     # (2 Dec 2026) RFR_OUT: the nightly's own folder
os.environ['TMP'] = OUT                                     # the builds' folder (fixbatch_test.TMP)
os.environ.setdefault('SF3_WORK', WORK)
os.environ.setdefault('SF3SYNC_ROOT', ROOT)
os.environ.setdefault('FIX_OFF', 'rfr_off')
os.environ.setdefault('FIX_ON', 'rfr_on')
sys.path.insert(0, ROOT + '/emu')

TEST_CHARS = """id,restored_support1,restored_support2,note
7,15,,SYNTHETIC test: HP regen
31,4,5,SYNTHETIC test: EXP and Gold in both slots
32,16,,SYNTHETIC test: MP regen
40,17,,SYNTHETIC test: fire resistance
42,23,,SYNTHETIC test: fire/spark/light resistance
"""


def build():
    """the switch-off and switch-on X013 modules; the on build gets the test characters' merged support types by restored_types_gen.h"""
    import shutil, subprocess
    sys.path.insert(0, ROOT + '/tools/builder')
    import restored_friends as RF
    os.makedirs(OUT + '/testdata', exist_ok=True); os.makedirs(OUT + '/gen', exist_ok=True)
    shutil.copy(ROOT + '/data/restored_friendships/types.csv', OUT + '/testdata/types.csv')
    with open(OUT + '/testdata/characters.csv', 'w', newline='') as f: f.write(TEST_CHARS)
    chars = RF.read_chars(OUT + '/testdata')
    orig = RF.original_types(open(WORK + '/S3/X013.BIN', 'rb').read())
    RF.write(OUT + '/gen/' + RF.GEN_TYPES, RF.types_header(RF.merged_types(orig, chars)))
    py = sys.executable
    for name, extra, env in (('rfr_off', [], {}), ('rfr_on', ['--opt', 'RESTORED_FRIENDSHIPS'], {'CPATH': OUT + '/gen'})):
        r = subprocess.run([py, '-I', ROOT + '/tools/decomp/build_modules.py', '--out', f'{OUT}/{name}'] + extra + ['X013'],
                           cwd=ROOT, env=dict(os.environ, **env))
        if r.returncode: sys.exit(r.returncode)
    print('RESULT PASS (builds)')


if __name__ == '__main__' and sys.argv[1:2] == ['build']:
    build(); sys.exit(0)
import fixbatch_test as T
import funcdiff as F

FAIL = []
REC = lambda i: 0x06033BE0 + 0xB0 * i                       # a unit's record (X002 export 4 returns it; the state's pool)
PTS = (10, 20, 30, 45)                                      # points for friendship levels 1-4 (X013 0x06087270)
REGEN = (1, 3, 5, 8)
RES1, RES2 = (8, 15, 25, 40), (4, 8, 12, 20)                # single-element and grouped resistance
EXPV, GOLDV = (5, 7, 10, 15), (5, 7, 10, 15)                # the original table's rows for types 4 and 5


def check(label, ok, text):
    print(f'  [{"ok" if ok else "FAIL"}] {label}: {text}')
    if not ok: FAIL.append(label)


def case():
    return T.Case('X013', 0x06080000)


def place(c, cells):
    """SYNTHETIC: the units' cells {unit: (x, z)}, one battle group, one height"""
    for u, (x, z) in cells.items():
        c.plant(REC(u) + 0x7C, bytes([x])); c.plant(REC(u) + 0x7E, bytes([z])); c.plant(REC(u) + 0x7D, bytes([10])); c.plant(REC(u) + 0x98, bytes([1]))


def friends(c, pairs):
    """SYNTHETIC: the pairs' friendship points (X002 export 29 adds them), then kept as the state's"""
    R = c.R
    R.restore()
    for (a, b), n in pairs.items(): R.c.call(0x0602A15C, a, b, n)
    R.snap = [bytes(r.b) for r in R.c.regions]
    R.sparse = dict(R.c.sparse)


def u16(mem, a): return None if a not in mem else (mem[a] << 8) | mem[a + 1]


def types_of(res, buf, n):
    mem = res[1][0]
    out = []
    for k in range(n):
        v = [mem.get(buf + 4 * k + j, 0) for j in range(4)]
        w = int.from_bytes(bytes(v), 'big')
        out.append(w - (1 << 32) if w & 0x80000000 else w)
    return out


def support_types():
    print('[the support types table 0x06087278] SYNTHETIC columns: 7: 15 | 32: 16 | 40: 17 | 42: 23 | 31: 4, 5 (the originals fill the blank slot)')
    c = case(); buf = T.SCR + 0x200
    c.plant(buf, bytes(16))
    for u in (7, 31, 32, 40, 42):
        ro, rh = c.run(0x06086428, (u, buf))
        n0, n1 = ro[0][1], rh[0][1]
        print(f'    unit {u}: off {types_of(ro, buf, n0)} (n {n0})  on {types_of(rh, buf, n1)} (n {n1})')
    ro, rh = c.run(0x06086428, (7, buf))
    check('unit 7 gives 15 first', 15 in types_of(rh, buf, rh[0][1]), f'{types_of(rh, buf, rh[0][1])}')
    ro, rh = c.run(0x06086428, (31, buf))
    check('unit 31 gives 4 and 5', types_of(rh, buf, 2) == [4, 5], f'{types_of(rh, buf, 2)}')


def regen():
    print('[HP and MP regeneration] SYNTHETIC: unit 31 at HP 9 of 37 / MP 10 of 39, its partners 7 (HP regen) and 32 (MP regen) next to it, points for levels 1-4')
    for k, pts in enumerate(PTS):
        c = case()
        far = 2 if k == 3 else 1                                      # level 4 reaches 2 cells
        place(c, {31: (10, 10), 7: (10 + far, 10), 32: (10, 10 + far)})
        friends(c, {(7, 31): pts, (31, 32): pts})
        c.plant(REC(31) + 0x84, bytes([10]))
        ro, rh = c.run(0x060815F8, (31,))
        ro2, rh2 = c.run(0x06081658, (31,))
        check(f'level {k + 1} HP regain', ro[0][1] == 0 and rh[0][1] == REGEN[k], f'off {ro[0][1]}, on {rh[0][1]} (expected {REGEN[k]})')
        check(f'level {k + 1} MP regain', ro2[0][1] == 0 and rh2[0][1] == REGEN[k], f'off {ro2[0][1]}, on {rh2[0][1]} (expected {REGEN[k]})')
    c = case()
    place(c, {31: (10, 10), 7: (10, 11), 32: (10, 9)})
    friends(c, {(7, 31): PTS[3], (31, 32): PTS[3]})
    c.plant(REC(31) + 0x82, be16(36)); c.plant(REC(31) + 0x84, bytes([38]))
    ro, rh = c.run(0x060815F8, (31,)); ro2, rh2 = c.run(0x06081658, (31,))
    check('HP regain capped at what is missing (36 of 37)', rh[0][1] == 1, f'on {rh[0][1]} (level 4 gives 8, room 1)')
    check('MP regain capped (38 of 39)', rh2[0][1] == 1, f'on {rh2[0][1]}')
    c = case()
    place(c, {31: (10, 10), 7: (10, 14), 32: (10, 6)})
    friends(c, {(7, 31): PTS[3], (31, 32): PTS[3]})
    ro, rh = c.run(0x060815F8, (31,))
    check('a partner out of reach: nothing', rh[0][1] == 0, f'on {rh[0][1]}')
    c = case()
    place(c, {31: (10, 10), 7: (10, 11), 32: (10, 9)})
    friends(c, {(7, 31): PTS[1], (31, 32): PTS[1]})
    c.plant(REC(31) + 0x84, bytes([10]))
    ro, rh = c.run(0x060812E8, (31,)); ro2, rh2 = c.run(0x06081320, (31,))
    check('regen_due passes for the bonus alone (rate 0)', (ro[0][1], rh[0][1], ro2[0][1], rh2[0][1]) == (0, 1, 0, 1), f'HP off {ro[0][1]} on {rh[0][1]}; MP off {ro2[0][1]} on {rh2[0][1]}')


def be16(v): return int(v).to_bytes(2, 'big')


def turn_end():
    print('[a turn end, x013_turn_end 0x06080F20] SYNTHETIC cells and points as above, level 2 (3 HP, 3 MP); the message calls stubbed')
    c = case()
    place(c, {31: (10, 10), 7: (10, 11), 32: (10, 9)})
    friends(c, {(7, 31): PTS[1], (31, 32): PTS[1]})
    c.plant(REC(31) + 0x84, bytes([10]))
    for a in (0x06036914, 0x060368A8): c.stub(a, [0])
    ro, rh = c.run(0x06080F20, (31,))
    hp = lambda r: u16(r[1][0], REC(31) + 0x82)
    mp = lambda r: r[1][0].get(REC(31) + 0x84)
    print(f'    HP written: off {hp(ro)}, on {hp(rh)} (state 9); MP written: off {mp(ro)}, on {mp(rh)} (state 10); calls off {len(ro[2])}, on {len(rh[2])}')
    check('turn end: +3 HP', hp(rh) == 12 and hp(ro) in (None, 9), f'on {hp(rh)}')
    check('turn end: +3 MP', mp(rh) == 13 and mp(ro) in (None, 10), f'on {mp(rh)}')


def exp_gold():
    print('[EXP and Gold: types 4 and 5, no engine change] SYNTHETIC: 31 gives 4 and 5 (the test column), unit 7 next to it; x013_support_bonus (0x060863E4)')
    for k, pts in enumerate(PTS):
        c = case()
        place(c, {31: (10, 10), 7: (10 + (2 if k == 3 else 1), 10)})
        friends(c, {(7, 31): pts})
        ro4, rh4 = c.run(0x060863E4, (7, 4)); ro5, rh5 = c.run(0x060863E4, (7, 5))
        check(f'level {k + 1}', ro4[0][1] == 0 and ro5[0][1] == 0 and rh4[0][1] == EXPV[k] and rh5[0][1] == GOLDV[k],
              f'EXP off {ro4[0][1]} on {rh4[0][1]} (x(100+n)%, expected {EXPV[k]}); Gold off {ro5[0][1]} on {rh5[0][1]} (expected {GOLDV[k]})')


def spells():
    """spell ids with a power in the state's table: {element: id}, from X002's rows (0x0602F16C + 20 id; byte 2 the element, +7 the level 0 power)"""
    c = case(); c.R.restore(); cpu = c.R.c
    out = {}
    for sid in range(0, 130):
        row = [cpu.rb(0x0602F16C + 20 * sid + k) for k in range(20)]
        if row[2] and row[7] >= 5 and row[2] not in out and row[1] == 0: out[row[2]] = sid
    return out


def resist():
    sp = spells()
    names = {1: 'fire', 2: 'ice', 3: 'spark', 4: 'wind', 5: 'light', 6: 'dark'}
    print(f'[resistance in the spell power] SYNTHETIC: target 32, partners 40 (type 17, fire) and 42 (type 23, fire+spark+light), caster 31; spells by element {sp}')
    for k, pts in enumerate(PTS):
        c = case()
        far = 2 if k == 3 else 1
        place(c, {31: (5, 5), 32: (10, 10), 40: (10 + far, 10), 42: (10, 10 + far)})
        friends(c, {(32, 40): pts, (32, 42): pts})
        for e in range(7): c.plant(REC(32) + 0x8D + e, bytes([0]))
        for e, sid in sorted(sp.items()):
            if e not in names: continue
            add = (RES1[k] if e == 1 else 0) + (RES2[k] if e in (1, 3, 5) else 0)
            for fn, nm in ((0x06081B50, 'formula 0'), (0x06081C20, 'formula 1'), (0x06081CB4, 'formula 2')):
                ro, rh = c.run(fn, (sid, 0, 31, 32))
                v0 = ro[0][1]
                want = v0 * (100 - add) // 100
                if nm == 'formula 0' or e == 1: pass
                check(f'level {k + 1} {names[e]} {nm}', rh[0][1] == want, f'off {v0}, on {rh[0][1]} (resist +{add}% -> {want})')


def special_damage():
    print('[the resistance in a fixed-element special, 0x060829F0] not run: its row and the special shown (0x06087EB4 / EB6) need a battle-script state; the macro is the same one the three spell formulas use')


CASES = dict(types=support_types, regen=regen, turn_end=turn_end, exp_gold=exp_gold, resist=resist)
if __name__ == '__main__':
    for k in (sys.argv[1:] or CASES): CASES[k]()
    print('RESULT ' + ('FAIL ' + ', '.join(FAIL) if FAIL else 'PASS'))
    sys.exit(1 if FAIL else 0)
