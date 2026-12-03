"""RESTORED_FRIENDSHIPS (phase 1) off against on, in sh2emu (funcdiff's Runner) on a REAL battle state of the original disc (Work/states
GS-9203_V1.001 b10.state5, Battle 2, the user's own play). The state's party units stand far apart and have no friendship worth a level,
so the setup is SYNTHETIC, and labelled so in every line: the units' map cells are put next to each other (record +0x7C x, +0x7E z) and the
pairs' friendship points are set through X002's own export 29 (0x0602A15C), as a pair that fought together would have them; the restored
columns come from a test characters.csv (RESTORED_FRIENDS_DATA, below). Everything else (the records, X002, the spell rows, X013's
own tables) is the state's.

    python -I emu/restored_friends_test.py build        the two X013 builds (switch off; on, with the test characters.csv's types in place), in OUT
    pypy3 -I emu/restored_friends_test.py [CASE ...]    the checks (cases: types regen turn_end exp_gold resist guard tab pd)
OUT is Work/tmp/rfriend/out (override: RF_OUT). Phase 2 (2 Dec 2026): the cases guard (decomp/include/rf_guard.h, the same header X007 includes, compiled
into a small wrapper planted in the state: rf_guard_pick and rf_guard_sprites run over the state's own X002, X013 export 6 and X007 object function; the
random draw is stubbed so the chance's edges are exact) and tab (X017's x017_page_friends part 4 over a fake X013 export 6; its draws recorded). They need
OUT/rfr_off, rfr_on (X013) and OUT/off, ovl (python -I tools/decomp/build_modules.py [--opt RESTORED_FRIENDSHIPS] --out OUT/off|ovl X017).
Prints one line a check and ends with RESULT PASS / FAIL (expected numbers worked out here from the CSV values, not read from the build)."""
import sys, os
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
WORK = 'P:/Projects/Modding - SF3 Project/Work'
OUT = os.environ.get('RFR_OUT') or os.environ.get('RF_OUT') or WORK + '/tmp/rfriend/out'     # (2 Dec 2026) RFR_OUT: the nightly's own folder; RF_OUT the branch's runs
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
REGEN = (1, 2, 4, 6)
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


be, word = T.be, T.word


def turn_end():
    print('[a turn end, x013_turn_end 0x06080F20] SYNTHETIC cells and points as above, level 2 (2 HP, 2 MP, the 1/2/4/6 rates); the message calls stubbed')
    c = case()
    place(c, {31: (10, 10), 7: (10, 11), 32: (10, 9)})
    friends(c, {(7, 31): PTS[1], (31, 32): PTS[1]})
    c.plant(REC(31) + 0x84, bytes([10]))
    for a in (0x06036914, 0x060368A8): c.stub(a, [0])
    ro, rh = c.run(0x06080F20, (31,))
    hp = lambda r: u16(r[1][0], REC(31) + 0x82)
    mp = lambda r: r[1][0].get(REC(31) + 0x84)
    print(f'    HP written: off {hp(ro)}, on {hp(rh)} (state 9); MP written: off {mp(ro)}, on {mp(rh)} (state 10); calls off {len(ro[2])}, on {len(rh[2])}')
    check('turn end: +2 HP', hp(rh) == 11 and hp(ro) in (None, 9), f'on {hp(rh)}')
    check('turn end: +2 MP', mp(rh) == 12 and mp(ro) in (None, 10), f'on {mp(rh)}')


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
# ---- phase 2: Guard and the friendship tab ------------------------------------------------------------------------------------------------------

WRAP_AT = 0x060E4000                                        # the wrapper's code in the state's scratch RAM
WRAP_C = """#define OPT_RESTORED_FRIENDSHIPS 1
#include "sf3.h"
#define RF_REC(id)          CALLF(0x0602A084, u8 *, (s32))(id)
#define RF_TARGET           (*(s16 *)0x060E3F00)
#define RF_RANDOM(n)        CALLF(0x060137BC, s32, (s32))(n)
#define RF_PAIR(a, b, out)  CALLF(0x06080048, s32, (s32, s32, s32 *))(a, b, out)
#define RF_OBJ(id)          CALLF(0x0605B9F4, u8 *, (s32))(id)
#include "rf_guard.h"
s32 test_pick(s32 sub, s32 t) { return rf_guard_pick(sub, t); }
void test_sprites(s32 a, s32 b) { rf_guard_sprites(a, b); }
"""
TARGET_WORD = 0x060E3F00
STATUSES = ((0x9E, 'asleep'), (0xA2, 'paralysed'), (0xA4, 'charmed'), (0xA8, 'berserk'), (0xA9, 'with frozen feet'))     # record bytes, ENGINE_NOTES "Statuses"


def wrapper():
    """rf_guard.h compiled as X007 includes it (the five macros over the state's functions), linked at WRAP_AT: (bytes, {name: address})"""
    import subprocess
    sys.path.insert(0, ROOT + '/tools/decomp')
    import hybrid
    d = OUT + '/gen'; os.makedirs(d, exist_ok=True)
    with open(d + '/guard_wrap.c', 'w', newline='\n') as f: f.write(WRAP_C)    # closed before gcc reads it (PyPy does not flush at once)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-I', ROOT + '/decomp/include', '-c', d + '/guard_wrap.c', '-o', d + '/guard_wrap.o'])
    hybrid.run([hybrid.tool('ld'), '-Ttext=0x%X' % WRAP_AT, '-e', 'test_pick', '-o', d + '/guard_wrap.elf', d + '/guard_wrap.o'])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', d + '/guard_wrap.elf', d + '/guard_wrap.bin'])
    syms = {}
    for ln in hybrid.run([hybrid.tool('nm'), d + '/guard_wrap.elf']).splitlines():
        p = ln.split()
        if len(p) == 3 and p[2].lstrip('_') in ('test_pick', 'test_sprites'): syms[p[2].lstrip('_')] = int(p[0], 16)
    with open(d + '/guard_wrap.bin', 'rb') as f: return f.read(), syms


def guard_case(random_value, level_pts, cells, side_attacker=1, hp_friend=20, extra_friends=()):
    """SYNTHETIC: attacker (the state's first living monster, side set to side_attacker), target 31 at cells['t'], friend 7 giving type 13
    (table byte planted) at cells['f'] with the friendship points level_pts; extra_friends [(unit, cell, pts)] more givers of 13; the draw
    stubbed to random_value. Returns (case, attacker id, wrapper symbols)"""
    os.environ['FIX_OFF'], os.environ['FIX_ON'] = 'rfr_off', 'rfr_on'
    c = case()
    code, syms = wrapper()
    c.plant(WRAP_AT, code)
    c.R.restore()
    att = next(i for i in range(0x80, 0xBC) if c.R.c.call(0x0602A084, i) and c.R.c.rb(c.R.c.call(0x0602A084, i) + 0x83) is not None
               and c.R.c.rw(c.R.c.call(0x0602A084, i) + 0x82) > 0)
    ra = c.R.c.call(0x0602A084, att)
    c.plant(ra + 0x97, bytes([side_attacker]))
    cs = {31: cells['t'], 7: cells['f']}
    for u, cell, pts in extra_friends: cs[u] = cell
    place(c, cs)
    for u in cs: c.plant(REC(u) + 0x97, bytes([0])); c.plant(REC(u) + 0x82, be16(max(1, hp_friend if u != 31 else 30)))
    for u in [7] + [e[0] for e in extra_friends]: c.plant(0x06087278 + 2 * u, bytes([13, 0]))
    pairs = {(7, 31): level_pts}
    for u, cell, pts in extra_friends: pairs[(u, 31)] = pts
    friends(c, pairs)
    c.stub(0x060137BC, [random_value])
    return c, att, syms


def cell_of(res, u, home=(10, 10)):
    """the unit's cell after the run (a byte not written is the planted one: `home`)"""
    mem = res[1][0]
    return (mem.get(REC(u) + 0x7C, home[0]), mem.get(REC(u) + 0x7E, home[1]))


def guard():
    print('[Guard, rf_guard.h as X007 includes it] SYNTHETIC: unit 31 (target) and 7 (friend giving type 13, table byte planted) on cells, friendship points set through X002 '
          'export 29, side bytes planted; the attacker is the state\'s own first living monster; the random draw is stubbed')
    VAL = (15, 17, 20, 25)
    for k, pts in enumerate(PTS):                           # the chance at each level: a draw of value-1 passes, value does not
        far = 2 if k == 3 else 1
        for draw, want_hit in ((VAL[k] - 1, True), (VAL[k], False)):
            c, att, syms = guard_case(draw, pts, dict(t=(10, 10), f=(10 + far, 10)))
            ro, rh = c.run(syms['test_pick'], (att, 31))
            hit = rh[0][1] == 7
            swapped = (cell_of(rh, 31), cell_of(rh, 7, (10 + far, 10))) == (((10 + far), 10), (10, 10))
            check(f'level {k + 1}: draw {draw} of 100 against {VAL[k]} %', hit == want_hit and (swapped if hit else cell_of(rh, 31) == (10, 10)),
                  f'result {rh[0][1] if rh[0][1] < 0x80000000 else rh[0][1] - (1 << 32)} (7 expected: {want_hit}); cells 31 {cell_of(rh, 31)}, 7 {cell_of(rh, 7, (10 + far, 10))}')
            if hit:
                check(f'level {k + 1}: the action\'s target is the friend', u16(rh[1][0], TARGET_WORD) == 7, f'{u16(rh[1][0], TARGET_WORD)}')
    c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 12)))
    ro, rh = c.run(syms['test_pick'], (att, 31))
    check('level 1 two cells away: no guard, no swap', rh[0][1] >= 0x80000000 and cell_of(rh, 31) == (10, 10), f'result {rh[0][1]}')
    c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 11)), side_attacker=0)
    ro, rh = c.run(syms['test_pick'], (att, 31))
    check('an attacker of the party side: no guard', rh[0][1] >= 0x80000000 and cell_of(rh, 31) == (10, 10), f'result {rh[0][1]}')
    c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 11)), hp_friend=0)
    c.plant(REC(7) + 0x82, be16(0))
    ro, rh = c.run(syms['test_pick'], (att, 31))
    check('a friend at 0 HP: no guard', rh[0][1] >= 0x80000000 and cell_of(rh, 31) == (10, 10), f'result {rh[0][1]}')
    for off, nm in STATUSES:                                # RF6 (2 Dec 2026): a friend that cannot act does not guard (the draw would pass: 0 < 15)
        c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 11)))
        c.plant(REC(7) + off, bytes([2]))
        ro, rh = c.run(syms['test_pick'], (att, 31))
        check(f'RF6: a friend {nm} (+0x{off:X}) does not guard', rh[0][1] >= 0x80000000 and cell_of(rh, 31) == (10, 10) and cell_of(rh, 7, (10, 11)) == (10, 11), f'result {rh[0][1]}, cells 31 {cell_of(rh, 31)}, 7 {cell_of(rh, 7, (10, 11))}')
    for off, nm in ((0x9B, 'with Resist'), (0x9C, 'with Attack'), (0x9D, 'with Support/Slow'), (0x9F, 'confused'), (0xA0, 'under Illusion'), (0xA1, 'silenced'), (0xA3, 'poisoned'), (0xA6, 'cursed')):
        c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 11)))      # the other statuses still guard (not in the user's list)
        c.plant(REC(7) + off, bytes([2]))
        ro, rh = c.run(syms['test_pick'], (att, 31))
        check(f'RF6: a friend {nm} (+0x{off:X}) still guards', rh[0][1] == 7, f'result {rh[0][1]}')
    c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 11)), extra_friends=[(32, (11, 10), PTS[2])])
    c.plant(REC(32) + 0x9E, bytes([2]))
    ro, rh = c.run(syms['test_pick'], (att, 31))
    check('RF6: the best friend asleep: the lower one guards', rh[0][1] == 7 and cell_of(rh, 31) == (10, 11), f'result {rh[0][1]}, cell of 31 {cell_of(rh, 31)}')
    c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 11)))
    c.plant(REC(7) + 0x98, bytes([2]))
    ro, rh = c.run(syms['test_pick'], (att, 31))
    check('a friend in another battle group: no guard', rh[0][1] >= 0x80000000, f'result {rh[0][1]}')
    c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 11)))
    ro, rh = c.run(syms['test_pick'], (att, 60))
    check('a target above id 59: no guard', rh[0][1] >= 0x80000000, f'result {rh[0][1]}')
    c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 11)), extra_friends=[(32, (11, 10), PTS[2])])
    ro, rh = c.run(syms['test_pick'], (att, 31))
    check('two friends (levels 1 and 3): the higher level guards', rh[0][1] == 32 and cell_of(rh, 31) == (11, 10), f'result {rh[0][1]}, cell of 31 {cell_of(rh, 31)} (32 stood at (11, 10))')
    # the sprites: two units' objects (X007's unit object function), SYNTHETIC coordinates planted in them
    c, att, syms = guard_case(0, PTS[0], dict(t=(10, 10), f=(10, 11)))
    c.R.restore()
    oa, ob = c.R.c.call(0x0605B9F4, 31), c.R.c.call(0x0605B9F4, 7)
    if not oa or not ob:
        print(f'    units 31 / 7 have no map object in the state (objects {oa:#x} {ob:#x}): sprite swap not run'); return
    for o, v in ((oa, 0x00A00000), (ob, 0x00C00000)):
        for j, i in enumerate((12, 16, 20)): c.plant(o + i, be(v + j * 0x1000))
    ro, rh = c.run(syms['test_sprites'], (31, 7))
    w = lambda o, i: word(rh[1][0], o + i)
    check('the objects exchange x, height and z', [w(oa, 12), w(oa, 16), w(oa, 20), w(ob, 12), w(ob, 16), w(ob, 20)] ==
          [0x00C00000, 0x00C01000, 0x00C02000, 0x00A00000, 0x00A01000, 0x00A02000], f'{[hex(w(oa, i) or 0) for i in (12, 16, 20)]} {[hex(w(ob, i) or 0) for i in (12, 16, 20)]}')
    check('no move pending on either object', [w(oa, 60), w(oa, 68), w(ob, 60), w(ob, 68)] == [0x80000000] * 4, f'{[hex(w(o, i) or 0) for o in (oa, ob) for i in (60, 68)]}')


def tab():
    print('[the friendship tab, x017_page_friends part 4 (0x0608BED8)] a FAKE X013 export 6 (0x06080048: level 2 and the types given) and recorded text calls; the member list is unit 31 against 7 (SYNTHETIC)')
    names = {13: 'Guard', 15: 'Regen HP', 16: 'Regen MP', 17: 'Fire Resist', 23: 'F/S/L Resist'}
    vals = {13: 20, 15: 3, 16: 3, 17: 15, 23: 8}
    for pair in ((15, 0), (16, 17), (23, 0), (7, 17), (7, 2), (13, 0), (13, 15), (17, 13), (7, 13)):
        os.environ['FIX_OFF'], os.environ['FIX_ON'] = 'off', 'ovl'
        c = T.Case('X017', 0x06088000)
        c.plant(0x0608D89C, be(2)); c.plant(0x0608F120, be16(31) + be16(7)); c.plant(0x0608F1B0, bytes([0, 0])); c.plant(0x0608F24F, bytes([1]))
        R, log = c.R, []
        def export6(cpu, pair=pair):                           # (a, b, out): level 2, then the pairs
            out = cpu.r[6]
            for k, t in enumerate(pair): cpu.wl(out + 8 * k, t); cpu.wl(out + 8 * k + 4, vals.get(t, 5))
            cpu.r[0] = 2
        def string(cpu):
            p, s = cpu.r[4], b''
            while len(s) < 24 and cpu.rb(p + len(s)): s += bytes([cpu.rb(p + len(s))])
            log.append(('string', s.decode('latin1'), cpu.r[6], cpu.r[7]))
        def number(cpu): log.append(('number', cpu.r[4], cpu.r[7]))
        def text(cpu): log.append(('text', cpu.r[4]))
        for a, f in ((0x06080048, export6), (0x060368C0, string), (0x060368E4, number), (0x060368D8, text), (0x06036848, lambda cpu: None), (0x06036920, lambda cpu: None)):
            R.c.stubs[a] = f
        out = {}
        for which, mod, ovl in (('off', c.off, c.ovl_off), ('on', c.on, c.ovl_on)):
            R.extra = ovl; log.clear()
            r = R.run(mod, 0x0608BED8, (1, 31, 4))
            out[which] = (r[0], list(log))
        strs = [x[1] for x in out['on'][1] if x[0] == 'string']
        nums = [x[1] for x in out['on'][1] if x[0] == 'number']
        texts_on = [x[1] for x in out['on'][1] if x[0] == 'text']
        texts_off = [x[1] for x in out['off'][1] if x[0] == 'text']
        new = [t for t in pair if t >= 13] if any(t >= 15 for t in pair) else []     # a Guard (13) line only beside a restored type (rf6)
        if new:
            check(f'pair {pair}: "+", the value and the name of each restored type', strs == sum(([ '+', names[t]] for t in new), []) and nums == [vals[t] for t in new] and not texts_on,
                  f'on strings {strs}, numbers {nums}, messages {texts_on}; result {out["on"][0]}')
            check(f'pair {pair}: the switch off draws a message (0x18A + type: other text), no name', texts_off and not any(s in names.values() for s in strs[:0] + [x[1] for x in out['off'][1] if x[0] == 'string']),
                  f'off messages {[hex(m) for m in texts_off]}')
        else:
            if 13 in pair: check(f'pair {pair}: Guard, no restored type: the original message 0x18A + the first type (13: 0x197)', texts_on == [0x18A + pair[0]], f'{[hex(m) for m in texts_on]}')
            check(f'pair {pair}: an original pair draws its words as before', texts_on == texts_off and texts_on and not strs, f'on {[hex(m) for m in texts_on]}, off {[hex(m) for m in texts_off]}')


def pd_table():
    """the recipe wrapper (recipes.with_restored_friends) for the Premium Disc Standalone: the merged types start from the PD-made X013's rows (Work/pdstand/base),
    not S3's disc. SYNTHETIC columns (a test characters.csv). No emulator"""
    import types as _t, tempfile
    sys.path.insert(0, ROOT + '/tools/builder')
    os.environ['SF3_WORK'] = WORK
    import recipes, restored_friends as RF
    print('[the PD Standalone\'s own table] recipes.with_restored_friends for definitive-pd: restored_types_gen.h against the PD-made X013 (Work/pdstand/base) and against S3\'s, SYNTHETIC columns 7: 15 | 31: 4, 5')
    pdx = open(WORK + '/pdstand/base/X013.BIN', 'rb').read(); s3x = open(WORK + '/S3/X013.BIN', 'rb').read()
    opd, os3 = RF.original_types(pdx), RF.original_types(s3x)
    diff = [i for i in range(120) if opd[i] != os3[i]]
    print(f'    the PD-made table differs from S3\'s at bytes {diff} (characters {sorted(set(i // 2 for i in diff))})')
    d = tempfile.mkdtemp(prefix='rf2_pd_', dir=OUT)
    os.makedirs(d + '/data', exist_ok=True)
    shutil = __import__('shutil'); shutil.copy(ROOT + '/data/restored_friendships/types.csv', d + '/data/types.csv')
    with open(d + '/data/characters.csv', 'w', newline='') as f: f.write(TEST_CHARS)
    os.environ['RESTORED_FRIENDS_DATA'] = d + '/data'
    seen = {}
    for recipe in ('definitive-pd', 'definitive-s3'):
        job = _t.SimpleNamespace(env={'CPATH': d + '/gen_' + recipe}, say=lambda *a, **k: None)
        os.makedirs(job.env['CPATH'], exist_ok=True)
        ran = []
        go = recipes.with_restored_friends(lambda job, plan, ctx: ran.append(1))
        ctx = dict(discs={'S3': {'track1': WORK + '/S3'}}, output_dir=d, prefix='x')
        try:
            go(job, dict(recipe=recipe, switches=['RESTORED_FRIENDSHIPS']), ctx)
        except Exception as e:
            print(f'    {recipe}: {type(e).__name__} {e}')
        f = job.env['CPATH'] + '/' + RF.GEN_TYPES
        seen[recipe] = open(f).read() if os.path.exists(f) else None
    if seen['definitive-pd']:
        got = [int(x) for x in seen['definitive-pd'].replace(chr(10), ' ').replace(',', ' ').split() if x.isdigit()]
        want = bytearray(opd)
        for c, sl in RF.read_chars(d + '/data').items():
            for k in (0, 1):
                if sl[k]: want[2 * c + k] = sl[k]
        check('the PD recipe: the build\'s types are the PD-made rows with the columns in place', got == list(want), f'{len(got)} bytes; first diff {[i for i in range(min(len(got), 120)) if got[i] != want[i]][:5]}')
        check('the PD recipe is not S3\'s table where they differ', all(got[i] == opd[i] for i in diff if i // 2 not in (7, 31)), f'bytes {diff}')


# ---- the compiled glue (rf5, 2 Dec 2026): the IMAGE's own X007 ----------------------------------------------------------------------
# The guard case above runs rf_guard.h in a wrapper; the compiled glue in x007.c (x007_rf_guard: ACTION[0] == 0, the target ACTION[4], the
# call of the pick, the return value; x007_rf_guard_sprites; their calls in x007_battle) never ran. This runs the relinked X007.BIN of a built
# build (RF_X007: build_modules.py's X007, every function at its original address; RF_IMG: a built image's folder, every X007.BIN.map under its build_work
# with the relinked X007.BIN beside it, if the builder left one) from the same real state, with
# the X013 of the switch-on build in place, at the (new) addresses of 0x060581D0 and 0x060583E0. SYNTHETIC setup as the guard case.
GUARD_ORIG, SPRITES_ORIG, ACTION_AT = 0x060581D0, 0x060583E0, 0x0605DC00        # ACTION[0] kind, ACTION[4] first target (s16)


def image_x007s():
    """[(folder, X007.BIN bytes, {orig: new}, overflow)]: RF_X007's own build (build_modules.py --opt RESTORED_FRIENDSHIPS[,MENU_BATTLE_SKIP]: every function
    at its original address, the overflow code beside it) and every relink map under RF_IMG's build_work that moved both helpers (the image's
    relinked X007; the builder removes its maps after the build, so there may be none)"""
    import re
    out = []
    d = os.environ.get('RF_X007')
    if d:
        out.append((d, open(d + '/X007.BIN', 'rb').read(), {GUARD_ORIG: GUARD_ORIG, SPRITES_ORIG: SPRITES_ORIG}, F.overflow(d + '/X007.BIN')))
    root = os.environ.get('RF_IMG', '') + '/build_work'
    for dp, dn, fn in os.walk(root) if os.path.isdir(root) else ():
        if 'X007.BIN.map' in fn and 'X007.BIN' in fn:
            new = {}
            for ln in open(dp + '/X007.BIN.map', encoding='utf-8'):
                m = re.match(r'([0-9A-F]{8}) -> ([0-9A-F]{8})\s+\d+ bytes', ln)
                if m: new[int(m.group(1), 16)] = int(m.group(2), 16)
            if GUARD_ORIG in new and SPRITES_ORIG in new: out.append((dp, open(dp + '/X007.BIN', 'rb').read(), new, []))
    return out


def glue_one(folder, x007, new, ovl):
    base = 0x06054500
    g, sp = new[GUARD_ORIG], new[SPRITES_ORIG]
    print(f'[glue, {folder}] X007 {len(x007)} bytes at {base:#x}; x007_rf_guard {GUARD_ORIG:#x} -> {g:#x}, x007_rf_guard_sprites {SPRITES_ORIG:#x} -> {sp:#x}')
    lits = [x007.count(v.to_bytes(4, 'big')) for v in (g, sp)]
    check('x007_battle reaches both helpers: their new addresses stand as literals in X007 (the call sites'' pool words)', all(n >= 1 for n in lits), f'{lits[0]} word(s) of {g:#x}, {lits[1]} of {sp:#x}')

    def fresh(draw, level_pts, cells, kind=0, side=1, extra=()):
        os.environ['FIX_OFF'], os.environ['FIX_ON'] = 'rfr_off', 'rfr_on'
        c = case()
        c.R.base, c.R.end = base, base + len(x007)            # the module under test is X007; X013 (switch on) is put in place by loads
        c.R.loads.append((0x06080000, c.on))
        for a, d in c.ovl_on + ovl: c.R.loads.append((a, d))   # (the builds' overflow code, as Case.run puts it in)
        c.R.restore()
        # only the image's CHANGED bytes go over the state's live X007 (its object tables and other data stay the state's): the image's file
        # against the original S3 X007.BIN, byte for byte
        orig = open(WORK + '/S3/X007.BIN', 'rb').read()
        mod = bytearray(c.R.c.rb(base + i) for i in range(len(x007)))
        for i in range(min(len(orig), len(x007))):
            if x007[i] != orig[i]: mod[i] = x007[i]
        c.mod = bytes(mod)
        att = next(i for i in range(0x80, 0xBC) if c.R.c.call(0x0602A084, i) and c.R.c.rw(c.R.c.call(0x0602A084, i) + 0x82) > 0)
        c.plant(c.R.c.call(0x0602A084, att) + 0x97, bytes([side]))
        cs = {31: cells['t'], 7: cells['f']}
        for u, cell, pts in extra: cs[u] = cell
        place(c, cs)
        for u in cs: c.plant(REC(u) + 0x97, bytes([0])); c.plant(REC(u) + 0x82, be16(30 if u == 31 else 20))
        for u in [7] + [e[0] for e in extra]: c.plant(0x06087278 + 2 * u, bytes([13, 0]))
        c.plant(ACTION_AT, be(kind, 2)); c.plant(ACTION_AT + 8, be(31, 2))
        friends(c, dict({(7, 31): level_pts}, **{(u, 31): pts for u, cell, pts in extra}))
        c.stub(0x060137BC, [draw])
        c.log = []                                              # the message calls x007_rf_guard makes (X003 exports 23, 14 and 39), recorded, not run
        def argf(cpu): c.log.append(('arg', cpu.r[4], cpu.r[5]))
        def sayf(cpu): c.log.append(('say', cpu.r[4], cpu.r[5], cpu.r[6], cpu.r[7]))
        def closef(cpu): c.log.append(('close',))
        for a, f in ((0x06036914, argf), (0x060368A8, sayf), (0x060369D4, closef)): c.R.c.stubs[a] = f
        return c, att

    def run(c, fn, args):
        return c.R.run(c.mod, fn, args)

    tgt = lambda rh: u16(rh[1][0], ACTION_AT + 8)
    VAL = (15, 17, 20, 25)
    for k, pts in enumerate(PTS):
        far = 2 if k == 3 else 1
        for draw, want in ((VAL[k] - 1, True), (VAL[k], False)):
            c, att = fresh(draw, pts, dict(t=(10, 10), f=(10 + far, 10)))
            rh = run(c, g, (att,))
            hit = rh[0] == ('ret', 31)
            sw = (cell_of(rh, 31), cell_of(rh, 7, (10 + far, 10))) == (((10 + far), 10), (10, 10))
            check(f'level {k + 1}: draw {draw} of 100 against {VAL[k]} %', hit == want and (sw and tgt(rh) == 7 if hit else rh[0] == ('ret', 0xFFFFFFFF) and cell_of(rh, 31) == (10, 10) and tgt(rh) in (None, 31)),
                  f'r0 {rh[0]} (31 expected: {want}); ACTION[4] now {tgt(rh)} (7 on a hit; a miss leaves 31, not written); cells 31 {cell_of(rh, 31)}, 7 {cell_of(rh, 7, (10 + far, 10))}')
            if k == 0:                                          # RF4 and RF5 once (the lowest level), both ways of the draw
                mark = u16(rh[1][0], ACTION_AT + 16)
                want_log = [('arg', 7, 1), ('arg', 31, 1), ('say', 0x892, 0xA0, 0x98, 1), ('close',)]
                check(f'RF4: {"a guard" if want else "no guard"}: the message calls', c.log == (want_log if want else []), f'{c.log}')
                check(f'RF5: {"a guard" if want else "no guard"}: word 8 of the action (the counter mark)', mark == (0x4752 if want else None), f'{mark if mark is None else hex(mark)}')
    for kind, nm in ((1, 'a spell'), (2, 'an item'), (96, 'an event command')):      # RF7: only kind 0 (the normal attack, with the specials it rolls)
        c, att = fresh(0, PTS[0], dict(t=(10, 10), f=(10, 11)), kind=kind)
        rh = run(c, g, (att,))
        check(f'{nm} (ACTION[0] = {kind}) is not guarded: -1, nothing written, no message', rh[0] == ('ret', 0xFFFFFFFF) and cell_of(rh, 31) == (10, 10) and tgt(rh) in (None, 31)
              and u16(rh[1][0], ACTION_AT + 16) is None and not c.log, f'r0 {rh[0]}, ACTION[4] {tgt(rh)}, cell 31 {cell_of(rh, 31)}, word 8 {u16(rh[1][0], ACTION_AT + 16)}, calls {c.log}')
    c, att = fresh(0, PTS[0], dict(t=(10, 10), f=(10, 13)))
    rh = run(c, g, (att,))
    check('an attack with the friend three cells away (not qualifying): untouched', rh[0] == ('ret', 0xFFFFFFFF) and cell_of(rh, 31) == (10, 10) and tgt(rh) in (None, 31), f'r0 {rh[0]}, ACTION[4] {tgt(rh)}, cell 31 {cell_of(rh, 31)}')
    c, att = fresh(0, PTS[0], dict(t=(10, 10), f=(10, 11)), side=0)
    rh = run(c, g, (att,))
    check('an attack by a party-side unit: untouched', rh[0] == ('ret', 0xFFFFFFFF) and tgt(rh) in (None, 31), f'r0 {rh[0]}, ACTION[4] {tgt(rh)}')
    # the sprites: the image's own x007_rf_guard_sprites over two real unit objects, SYNTHETIC coordinates planted in them
    c, att = fresh(0, PTS[0], dict(t=(10, 10), f=(10, 11)))
    c.R.restore()
    oa, ob = c.R.c.call(0x0605B9F4, 31), c.R.c.call(0x0605B9F4, 7)       # (the state's own X007 object function, before the image's X007 is written)
    if not oa or not ob:
        print(f'    units 31 / 7 have no map object in the state (objects {oa:#x} {ob:#x}): sprite swap not run'); return
    for o, v in ((oa, 0x00A00000), (ob, 0x00C00000)):
        for j, i in enumerate((12, 16, 20)): c.plant(o + i, be(v + j * 0x1000))
    rh = run(c, sp, (31, 7))
    w = lambda o, i: word(rh[1][0], o + i)
    check('the image\'s x007_rf_guard_sprites: the objects exchange x, height and z', [w(oa, 12), w(oa, 16), w(oa, 20), w(ob, 12), w(ob, 16), w(ob, 20)] ==
          [0x00C00000, 0x00C01000, 0x00C02000, 0x00A00000, 0x00A01000, 0x00A02000], f'r0 {rh[0]}; {[hex(w(oa, i) or 0) for i in (12, 16, 20)]} {[hex(w(ob, i) or 0) for i in (12, 16, 20)]}')
    check('no move pending on either object', [w(oa, 60), w(oa, 68), w(ob, 60), w(ob, 68)] == [0x80000000] * 4, f'{[hex(w(o, i) or 0) for o in (oa, ob) for i in (60, 68)]}')


def glue():
    print('[the compiled Guard glue in the image\'s own X007] SYNTHETIC: friendship points set through X002 export 29, the friend\'s type-13 byte planted, side and cells planted, '
          'the random draw stubbed; the state is the user\'s real battle (b10 state 5); X013 is the switch-on build')
    found = image_x007s()
    check('an X007 to run', bool(found), 'RF_X007 / RF_IMG not set or empty')
    print(f'    {len(found)} X007 build(s): ' + ', '.join(f[0] for f in found))
    for folder, x007, new, ovl in found: glue_one(folder, x007, new, ovl)


def counter():
    print('[Guard, the friend only takes the hit (RF5), x013_action 0x06080B5C] SYNTHETIC: a monster attacks a party unit on the next cell (kind 0, one target), every random '
          'draw 0 (no critical, and the counter roll passes in the switch-off build); word 8 of the action buffer carries the mark of the Guard or not; X013 off against on')
    CA, ACT_COUNTER, ACT_EXP = 0x0605DC00, 0x06087EA1, 0x06087E80
    for t in (31, 7):
        out = {}
        for mark in (0, 0x4752):
            os.environ['FIX_OFF'], os.environ['FIX_ON'] = 'rfr_off', 'rfr_on'
            c = case(); R = c.R; R.restore()
            att = next(i for i in range(0x80, 0xBC) if R.c.call(0x0602A084, i) and R.c.rw(R.c.call(0x0602A084, i) + 0x82) > 0)
            ra = R.c.call(0x0602A084, att)
            ax, az, ah = R.c.rb(ra + 0x7C), R.c.rb(ra + 0x7E), R.c.rb(ra + 0x7D)
            c.plant(ra + 0x97, bytes([1]))
            c.plant(REC(t) + 0x7C, bytes([ax + 1])); c.plant(REC(t) + 0x7E, bytes([az])); c.plant(REC(t) + 0x7D, bytes([ah])); c.plant(REC(t) + 0x98, bytes([R.c.rb(ra + 0x98)]))
            c.plant(CA, be16(0) + be16(0) + be16(0) + be16(1) + be16(t) + be16(0xFFFF) + be16(0) + be16(0) + be16(mark))
            c.stub(0x060137BC, [0])
            out[mark] = c.run(0x06080B5C, (att, CA))
        cnt = lambda r: r[1][0].get(ACT_COUNTER)
        exp = lambda r: u16(r[1][0], ACT_EXP)
        (o0, h0), (o1, h1) = out[0], out[0x4752]
        print(f'    target {t}: counter flag off/on, no mark {cnt(o0)}/{cnt(h0)}; with the mark {cnt(o1)}/{cnt(h1)}; ACT_EXP (the EXP of a counter) no mark {exp(h0)}, mark {exp(h1)}; calls {len(h0[2])} / {len(h1[2])}')
        check(f'unit {t} attacked, no mark: the counter happens as before (off = on)', cnt(o0) == 1 and cnt(h0) == 1 and exp(o0) == exp(h0) and len(o0[2]) - len(h0[2]) in range(0, 5), f'counter off {cnt(o0)}, on {cnt(h0)}; EXP off {exp(o0)}, on {exp(h0)}')
        check(f'unit {t} attacked, with the mark: no counter, no EXP (the switch-off build ignores it)', cnt(o1) == 1 and cnt(h1) == 0 and not exp(h1) and (t != 7 or exp(h0)), f'counter off {cnt(o1)}, on {cnt(h1)}; EXP {exp(h1)} (without the mark {exp(h0)})')
        check(f'unit {t}: the mark is spent at the end of the action (word 8 = 0)', u16(h1[1][0], CA + 16) == 0 and u16(h0[1][0], CA + 16) in (0, None), f'{u16(h1[1][0], CA + 16)}')
        check(f'unit {t}: the attack itself still runs (calls after the roll: the hit and its script)', len(h1[2]) > 100 and h1[0] == ('ret', 1), f'{len(h1[2])} calls, result {h1[0]}')


CASES.update(guard=guard, tab=tab, pd=pd_table, counter=counter)


if __name__ == '__main__':
    if sys.argv[1:2] == ['glue']: glue()      # needs RF_IMG (a built image's folder); not one of the default cases
    else:
        for k in (sys.argv[1:] or CASES): CASES[k]()
    print('RESULT ' + ('FAIL ' + ', '.join(FAIL) if FAIL else 'PASS'))
    sys.exit(1 if FAIL else 0)
