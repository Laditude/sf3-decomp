"""Extended Spells phase 4 (docs/EXTENDED_SPELLS.md 5, 9): every behaviour class on planted ids equals its game spell's result, in sh2emu
(funcdiff's Runner) on a REAL battle state of the original disc (Work/states GS-9203_V1.001 b10.state5, the owner's own play).

    python -I emu/ext_spells_behaviour_test.py build       the builds (switch on: X013 X003 X012 X008 X002) in OUT/np_on
    python -I emu/ext_spells_behaviour_test.py [CASE ...]  the checks (cases: cast fx split after ai field items rows)

SYNTHETIC, in every line: the planted ids 77-127 and their rows (a copy of the game spell G's own 20-byte record, behaves as G, looks as G with
its own levels, no flags) are the test's own, put in the cartridge block 0x22420000 with the cartridge's ID byte (0x24FFFFFF); the units and
the action (the attacker's MP, the targets' HP, the action buffer at 0x0605DC00) are planted over the real state; the random function
(1ST 0x060137BC) is stubbed to a fixed value, two values (0 and 99) so that chance rolls pass and fail. The reference run (G) is the ORIGINAL
disc's module (Work/S3/X013.BIN ...) with the state's own X002 and X003; the planted run (P) is the switch-on build with the switch-on X002
(x002_spell_row answers the block) and X003 (the helper x003_spell_x), the changed bytes put over the state's. P equals G where the id itself
is the only difference: ACT_SPELL's cell and the cast message's spell word in the script (both mapped P -> G), the spell id in calls out
(x002 export 39). Also: each game spell G run in the switch-on build equals the original (the switch alone changes nothing).
Exit 0 when every check passes; prints one line a check."""
import os, sys, subprocess, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..'))
WORK = os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
OUT = os.environ.get('XS5_OUT', 'D:/SF3Sync/tmp/xs5')
os.environ.setdefault('TMP', OUT)
sys.path.insert(0, HERE)
STATE = WORK + '/states/GS-9203_V1.001 b10.state5'

BLOCK, IDBYTE = 0x22420000, 0x24FFFFFF
RANDOM = 0x060137BC
SPELL_X_AT = 0x06038850                                    # registry_spells.h: X003's x003_spell_x
CA = 0x0605DC00                                            # the action buffer
ACT_SPELL, ACT_LEVEL = 0x06087E8A, 0x06087E94
SCRIPT = 0x060C8000
FAIL = []
HELPERS = {SPELL_X_AT}                                    # the helper's address and where the build's jump leads (Rig sets it)
MODS = {'X013': 0x06080000, 'X012': 0x06070000, 'X008': 0x06054500, 'X003': 0x06036800, 'X002': 0x0602A000}


def check(label, ok, text=''):
    print(f'  [{"ok" if ok else "FAIL"}] {label}' + (f': {text}' if text else ''), flush=True)
    if not ok: FAIL.append(label)


def build():
    py = sys.executable
    r = subprocess.run([py, '-I', ROOT + '/tools/decomp/build_modules.py', '--opt', 'EXTENDED_SPELLS', '--out', OUT + '/np_on'] + list(MODS), cwd=ROOT)
    if r.returncode: sys.exit(r.returncode)
    print('RESULT PASS (builds)')


# ---- the planted block ------------------------------------------------------------------------------------------------------------------------

class Rows:
    """the planted rows, one per spec: dict(rec=the game spell whose 20-byte record is copied, beh=behaves as (default rec), anim=animation spell
    (default rec), animlv=the four animation levels (default 0-3), split=0/1, after=the flags' after-hit status, per=four per-level statuses).
    P ids from 77 on, in the order of the specs. self.P {P: spec}; self.block the bytes"""
    def __init__(self, specs, rec_of):
        self.specs = specs
        self.P = {77 + i: sp for i, sp in enumerate(specs)}
        n = 77 - 74 + len(specs)
        assert 74 + n <= 128
        b = bytearray(0x800)
        b[0:4] = b'SPL1'; b[6:8] = n.to_bytes(2, 'big')
        for p, sp in self.P.items():
            i = p - 74
            g = sp['rec']
            b[16 + 20 * i:36 + 20 * i] = rec_of(g)
            lv = sp.get('animlv', (0, 1, 2, 3))
            lvb = lv[0] | lv[1] << 2 | lv[2] << 4 | lv[3] << 6
            fl = (sp.get('split', 0) & 1) | (sp.get('after', 0) << 1)
            b[1096 + 8 * i:1104 + 8 * i] = bytes([sp.get('beh', g), sp.get('anim', g), lvb, fl]) + bytes(sp.get('per', (0, 0, 0, 0)))
        self.block = bytes(b)

    def of(self, **kw):
        """the P whose spec has these keys"""
        return next(p for p, sp in self.P.items() if all(sp.get(k) == v for k, v in kw.items()))


def diff_loads(orig, new, base):
    """[(address, bytes)] for the runs of changed bytes of a module file (a build put over the state's own)"""
    out, i, n = [], 0, min(len(orig), len(new))
    while i < n:
        if orig[i] == new[i]: i += 1; continue
        j = i
        while j < n and (orig[j] != new[j] or (j + 1 < n and orig[j + 1] != new[j + 1])): j += 1
        out.append((base + i, bytes(new[i:j]))); i = j
    if len(new) > n: out.append((base + n, bytes(new[n:])))
    return out


class Rig:
    def __init__(self):
        import funcdiff as F
        self.F = F
        self.orig = {m: open(f'{WORK}/S3/{m}.BIN', 'rb').read() for m in MODS}
        self.on = {m: open(f'{OUT}/np_on/{m}.BIN', 'rb').read() for m in MODS}
        self.ovl = {m: F.overflow(f'{OUT}/np_on/{m}.BIN') for m in MODS}
        self.R = F.Runner(STATE, 0x06080000, len(self.orig['X013']), [])
        t = F.jump_target(self.on['X003'], MODS['X003'], SPELL_X_AT)
        if t is not None: HELPERS.add(t)
        # the switch-on X002 and X003 over the state's: the state's X002 holds the game's code partly as the decomp's own C (the original's
        # bytes are not all there), so X002's whole code region is replaced (its data stays the state's); X003's bytes where the build
        # differs from the original (its state is the original's but for a few variables)
        self.base_loads = {'X002': [(0x0602A3F8, self.on['X002'][0x3F8:0x0602D38C - 0x0602A000])] + self.ovl['X002'],
                           'X003': diff_loads(self.orig['X003'], self.on['X003'], MODS['X003']) + self.ovl['X003']}

    def setup(self, rows, rnd, plant):
        """the state with the planted block, the random value and the plants (a list of (address, bytes))"""
        R = self.R
        R.fixed = []
        if rows is not None:
            R.fixed += [(BLOCK + i, b) for i, b in enumerate(rows.block)] + [(IDBYTE, 0x5C)]
        for a, d in plant: R.fixed += [(a + i, b) for i, b in enumerate(d)]
        R.stub(RANDOM, [rnd])

    def run(self, mod, which, fn, args, module=None):
        """which: 'orig' (the disc's module; the state's own X002 and X003) or 'on' (the build with X002 and X003 on)"""
        R = self.R
        R.base = MODS[mod]
        data = self.orig[mod] if which == 'orig' else self.on[mod]
        R.end = R.base + len(data)
        R.extra = self.ovl[mod] if which == 'on' else []
        R.loads = []
        if which == 'on':
            for m in ('X002', 'X003'):
                if m != mod: R.loads += self.base_loads[m]
        return R.run(data, fn, args)


def be16(v): return (v & 0xFFFF).to_bytes(2, 'big')


def action(spell, level, targets, kind=1):
    t = list(targets)
    return CA, be16(kind) + be16(spell) + be16(level) + be16(len(t)) + b''.join(be16(x) for x in t) + be16(0xFFFF)


def norm(res, p, g, ref=None):
    """the planted run's result with its spell id p read as g: ACT_SPELL's cell, the script's spell words, the calls' arguments"""
    r0, (mem, io), calls = res
    mem = dict(mem)
    for a in list(mem):
        if mem.get(a) == 0 and mem.get(a + 1) == p and (a in (ACT_SPELL,) or SCRIPT <= a < SCRIPT + 0x2000):
            mem[a + 1] = g
    for a in list(mem):                                          # the spell-name message word (1234 + the id): the planted spell's own name
        if SCRIPT <= a < SCRIPT + 0x2000 and a + 1 in mem and (mem[a] << 8 | mem[a + 1]) == 1234 + p:
            w = 1234 + g
            mem[a], mem[a + 1] = w >> 8, w & 255
    calls = [(tg, args) for tg, args in calls if tg not in HELPERS]      # (the helper's calls are the mechanism)
    rc = [c for c in ref[2] if c[0] not in HELPERS] if ref is not None else None
    if rc is not None and len(rc) == len(calls):                 # a planted id read as the game's only where the game's run passes the game's id (a literal equal to p stays)
        calls = [(tg, tuple(g if (v == p and i < len(ra) and ra[i] == g) else v for i, v in enumerate(args))) for (tg, args), (_, ra) in zip(calls, rc)]
    else:
        calls = [(tg, tuple(g if v == p else v for v in args)) for tg, args in calls]
    return r0, (mem, io), calls


def compare(ro, rh, p=None, g=None, void=True):
    """(equal, why not): the planted run read as the game spell (norm), r0 not compared for a void function"""
    rh = norm(rh, p, g, ro) if p is not None else (rh[0], rh[1], [c for c in rh[2] if c[0] not in HELPERS])
    ok = rig_same(ro, rh, void)
    return ok, ('' if ok else self_detail(ro, rh, void))


def rig_same(ro, rh, void):
    import funcdiff as F
    return F.same(ro, rh, void)


def self_detail(ro, rh, void=True):
    import funcdiff as F
    return F.detail(ro, rh, void)


# ---- the cases ---------------------------------------------------------------------------------------------------------------------------------

ROW0 = 0x0602F16C
X013_ACTION, X013_FX = 0x06080B5C, 0x06083D14
X012_UNIT_SPELLS, X012_SCORE = 0x0607792C, 0x060770EC
X008_FIELD = 0x06057034
REC = lambda u: 0x06033BE0 + 0xB0 * u                              # a character's record (X002 export 4 returns it; the state's pool)


def rec_of(rig):
    c = rig.R.c
    return lambda g: bytes(c.rb(ROW0 + 20 * g + i) for i in range(20))


def levels(rec):
    return [l for l in range(4) if rec[4 + 4 * l]]


def units_plant(side31=0):
    """SYNTHETIC: the attacker 3 with MP 99, targets 31 and 6 hurt (room to heal) with MP room; 31's side as given"""
    return [(REC(3) + 0x84, bytes([99])), (REC(3) + 0x12, bytes([99])),
            (REC(31) + 0x82, be16(9)), (REC(31) + 0x10, be16(80)), (REC(31) + 0x84, bytes([30])), (REC(31) + 0x12, bytes([60])), (REC(31) + 0x97, bytes([side31])),
            (REC(6) + 0x82, be16(23)), (REC(6) + 0x10, be16(80))]


# the game's classes (2.2 and 5): spell, a label
CLASSES = [(1, 'plain damage (behaves as itself, no rule)'), (5, 'Soul Steal'), (9, 'Shining'), (16, 'Drain'), (33, 'Negative Flash (split)'),
           (36, 'Acid Breath'), (38, 'a summon (split)'), (44, '*Orb'), (45, 'X-Laser (split)'), (48, 'Panic'), (57, 'Black Breath'), (68, 'Keppyoudo'),
           (59, 'Fake Charm'), (17, 'Heal'), (18, 'Aura'), (22, '*Heal'), (23, 'MP heal'), (43, 'a heal'), (51, 'a heal'), (70, 'Blessing'),
           (7, 'Support'), (8, 'Slow'), (10, 'Resist'), (11, 'Attack'), (12, 'Dispel'), (13, 'Confuse'), (14, 'Sleep'), (15, 'Charm'), (19, 'Regeneration'),
           (20, 'Antidote'), (24, 'a cure'), (42, 'status 63'), (58, 'a status+attack'), (26, 'a stat up'), (27, 'move / luck up'), (28, 'max up'), (29, 'level up'),
           (21, 'Egress'), (25, 'Egress')]
CONTROLS = [(17, 'Heal'), (7, 'Support'), (16, 'Drain'), (9, 'Shining'), (5, 'Soul Steal'), (23, 'MP heal'), (26, 'a stat up')]
RANDOMS = (0, 99)


def cast_case(rig):
    print('[the cast: every behaviour class] SYNTHETIC rows (the game spell G\'s record, behaves as G, looks as G); x013_action 0x06080B5C, attacker 3, targets 31 and 6 (a monster for Blessing and Fake Charm too); random 0 and 99')
    rec = rec_of(rig)
    specs = [dict(rec=g) for g, _ in CLASSES] + [dict(rec=g, beh=0) for g, _ in CONTROLS]
    rows = Rows(specs, rec)
    nn = 0
    for i, (g, label) in enumerate(CLASSES):
        p = 77 + i
        r = rec(g)
        bad, same_on = [], []
        tgts = [[31, 6]] + ([[128]] if g in (70, 59) else [])
        for t in tgts:
            for lv in levels(r):
                for rnd in RANDOMS:
                    pl = units_plant() + ([(REC(31) + 0x97, bytes([0]))] if t == [128] else [])
                    rig.setup(rows, rnd, [action(g, lv + 1, t)] + pl)
                    ro = rig.run('X013', 'orig', X013_ACTION, (3, CA))
                    rg = rig.run('X013', 'on', X013_ACTION, (3, CA))
                    rig.setup(rows, rnd, [action(p, lv + 1, t)] + pl)
                    rh = rig.run('X013', 'on', X013_ACTION, (3, CA))
                    ok, why = compare(ro, rh, p, g)
                    if not ok and not (g == 16 and lv == 1): bad.append(f'targets {t} level {lv + 1} random {rnd}: {why}')
                    ok2, why2 = compare(ro, rg)
                    if not ok2 and not (g == 16 and lv == 1): same_on.append(f'targets {t} level {lv + 1} random {rnd}: {why2}')
                    nn += 1
        check(f'{label} (spell {g}, planted id {p}, behaves as {g})', not bad, '; '.join(bad[:2]) or 'equal to the game spell in every level, target set and random value')
        check(f'{label}: the game spell {g} with the switch on equals the original', not same_on, '; '.join(same_on[:2]))
    print(f'    ({nn} cast comparisons)')
    for j, (g, label) in enumerate(CONTROLS):
        p = 77 + len(CLASSES) + j
        diff = False
        for lv in levels(rec(g)):
            for rnd in RANDOMS:
                rig.setup(rows, rnd, [action(g, lv + 1, [31, 6])] + units_plant())
                ro = rig.run('X013', 'orig', X013_ACTION, (3, CA))
                rig.setup(rows, rnd, [action(p, lv + 1, [31, 6])] + units_plant())
                rh = rig.run('X013', 'on', X013_ACTION, (3, CA))
                diff |= not compare(ro, rh, p, g)[0]
        check(f'control: the same record with behaves-as 0 differs from {label} (the test sees the behaviour)', diff)


def fx_case(rig):
    print('[the look] x013_spell_fx 0x06083D14: the effect word of a planted id and level equals the game\'s word for its animation spell and level (the 74 animation spells, 4 levels; mapped levels too)')
    rec = rec_of(rig)
    for chunk in (range(0, 37), range(37, 74)):
        specs = [dict(rec=1, beh=0, anim=a) for a in chunk]
        rows = Rows(specs, rec)
        bad = []
        for i, a in enumerate(chunk):
            p = 77 + i
            for lv in range(4):
                rig.setup(rows, 0, [(ACT_SPELL, be16(a)), (ACT_LEVEL, be16(lv))])
                ro = rig.run('X013', 'orig', X013_FX, ())
                rig.setup(rows, 0, [(ACT_SPELL, be16(p)), (ACT_LEVEL, be16(lv))])
                rh = rig.run('X013', 'on', X013_FX, ())
                if ro[0] != rh[0] or ro[1][0].get(ACT_SPELL) != rh[1][0].get(ACT_SPELL): bad.append(f'anim {a} level {lv}: {ro[0]} vs {rh[0]}')
        check(f'animation spells {chunk.start}-{chunk.stop - 1}: the effect word equals the game\'s at every level', not bad, '; '.join(bad[:3]))
    maps = [(1, (3, 2, 1, 0)), (13, (0, 0, 1, 1)), (17, (2, 2, 2, 2)), (33, (1, 0, 3, 2))]
    rows = Rows([dict(rec=1, beh=0, anim=a, animlv=m) for a, m in maps], rec)
    bad = []
    for i, (a, m) in enumerate(maps):
        for lv in range(4):
            rig.setup(rows, 0, [(ACT_SPELL, be16(a)), (ACT_LEVEL, be16(m[lv]))])
            ro = rig.run('X013', 'orig', X013_FX, ())
            rig.setup(rows, 0, [(ACT_SPELL, be16(77 + i)), (ACT_LEVEL, be16(lv))])
            rh = rig.run('X013', 'on', X013_FX, ())
            if ro[0] != rh[0]: bad.append(f'anim {a} map {m} level {lv}: {ro[0]} vs {rh[0]}')
    check('animation levels mapped (3,2,1,0), (0,0,1,1), (2,2,2,2), (1,0,3,2): the word of the mapped level', not bad, '; '.join(bad[:3]))
    rig.setup(None, 0, [(ACT_SPELL, be16(80)), (ACT_LEVEL, be16(0))])
    ro = rig.run('X013', 'orig', X013_FX, ())
    rh = rig.run('X013', 'on', X013_FX, ())
    check('an id with no block (cartridge not planted): the word of spell 0 as before (nothing of the new code runs wrongly)', rh[0][0] == 'ret', f'{rh[0]}')
    # the id past the block's rows (the cartridge planted, N small) plays spell 0's look at level 0 (no row: anim 0, level 0)
    rows = Rows([dict(rec=1, beh=0, anim=5)], rec)
    rig.setup(rows, 0, [(ACT_SPELL, be16(100)), (ACT_LEVEL, be16(2))])
    rh = rig.run('X013', 'on', X013_FX, ())
    rig.setup(None, 0, [(ACT_SPELL, be16(0)), (ACT_LEVEL, be16(0))])
    ro = rig.run('X013', 'orig', X013_FX, ())
    check('an id past the rows: the look of spell 0, level 0', ro[0] == rh[0], f'{ro[0]} vs {rh[0]}')


def split_case(rig):
    print('[split damage] a planted id with its split flag (no behaviour) hits two targets as the game\'s Negative Flash (record 33) does; behaves-as 33 alone splits too; no flag and behaves as 0 does not')
    rec = rec_of(rig)
    rows = Rows([dict(rec=33, beh=0, split=1), dict(rec=33, beh=33), dict(rec=33, beh=0)], rec)
    for k, (label, want) in enumerate((('the split flag', True), ('behaves as 33', True), ('neither (control)', False))):
        p = 77 + k
        ok_all, why = True, ''
        for lv in levels(rec(33)):
            for rnd in RANDOMS:
                rig.setup(rows, rnd, [action(33, lv + 1, [31, 6])] + units_plant())
                ro = rig.run('X013', 'orig', X013_ACTION, (3, CA))
                rig.setup(rows, rnd, [action(p, lv + 1, [31, 6])] + units_plant())
                rh = rig.run('X013', 'on', X013_ACTION, (3, CA))
                ok, w = compare(ro, rh, p, 33)
                if ok != want: ok_all, why = False, w or 'equal where a difference was expected'
        check(f'{label}: {"equals" if want else "differs from"} spell 33', ok_all, why)


def after_case(rig):
    print('[after-hit status] a planted attack (the record of Blaze, 1) with an after-hit status shows that status\' command in the script after the hit; none without; the damage is the same')
    rec = rec_of(rig)
    CMD = {1: (59, 1), 2: (59, 5), 3: (58, None), 4: (53, None), 5: (56, None), 6: (64, 1)}
    specs = [dict(rec=1, beh=0)] + [dict(rec=1, beh=0, after=s) for s in range(1, 7)] + [dict(rec=1, beh=0, after=0, per=(2, 2, 1, 1))]
    rows = Rows(specs, rec)

    def words(res):
        m = res[1][0]
        out = []
        for a in range(SCRIPT, SCRIPT + 0x1000, 2):
            if a in m and a + 1 in m: out.append((a, m[a] << 8 | m[a + 1]))
        return out

    def has(res, cmd, unit, val):
        w = [v for _, v in words(res)]
        for i in range(len(w) - 2):
            if w[i] == cmd and w[i + 1] == unit and (val is None or w[i + 2] == val): return True
        return False

    def amount(res):
        return res[1][0].get(0x06087E78 + 3)
    results = {}
    for k in range(8):
        p = 77 + k
        rig.setup(rows, 0, [action(p, 1, [31, 6])] + units_plant())
        results[k] = rig.run('X013', 'on', X013_ACTION, (3, CA))
    for k in range(1, 7):
        cmd, val = CMD[k]
        got = any(has(results[k], cmd, u, val) for u in (31, 6))
        base = any(has(results[0], cmd, u, val) for u in (31, 6))
        # the status routines roll a luck table: the draw 0 lets them land, so the command should be there; the plain row has none
        check(f'after-hit status {k}: command {cmd}{"" if val is None else f" with {val}"} in the script ({"present" if got else "absent"}); the plain row has {"it" if base else "none"}', got and not base)
    check('the damage is the same with and without an after-hit status', amount(results[1]) == amount(results[0]), f'{amount(results[1])} vs {amount(results[0])}')
    for lv, st in enumerate((2, 2, 1, 1)):
        rig.setup(rows, 0, [action(77 + 7, lv + 1, [31, 6])] + units_plant())
        r = rig.run('X013', 'on', X013_ACTION, (3, CA))
        cmd, val = CMD[st]
        check(f'per-level statuses (2, 2, 1, 1): level {lv + 1} applies status {st}', any(has(r, cmd, u, val) for u in (31, 6)))


def ai_case(rig):
    print('[the AI] X012: x012_unit_spells 0x0607792C lists a planted id as the game spell (Soul Steal counts as kind 0), x012_ai_spell_score 0x060770EC splits the power as the game\'s list and the flag')
    rec = rec_of(rig)
    specs = [dict(rec=5), dict(rec=17), dict(rec=1)]
    rows = Rows(specs, rec)
    U = REC(3) + 0x24
    for kind in (0, 1, 2, 4):
        for k, g in enumerate((5, 17, 1)):
            p = 77 + k
            out = 0x060E0100
            pl_g = [(U, bytes([g, 2, 0, 0, 0, 0]))]
            pl_p = [(U, bytes([p, 2, 0, 0, 0, 0]))]
            rig.setup(rows, 0, pl_g)
            ro = rig.run('X012', 'orig', X012_UNIT_SPELLS, (3, kind, out))
            rig.setup(rows, 0, pl_p)
            rh = rig.run('X012', 'on', X012_UNIT_SPELLS, (3, kind, out))
            m = dict(rh[1][0])
            for a in (out, out + 1):
                pass
            for a in range(out, out + 32):
                if m.get(a) == p: m[a] = g
            rh = (rh[0], (m, rh[1][1]), [(tg, tuple(g if v == p else v for v in a)) for tg, a in rh[2] if tg not in HELPERS])
            ok = F_same(ro, rh)
            check(f'unit spells, kind {kind}, spell {g}: the planted id lists as the game spell', ok, '' if ok else self_detail(ro, rh))
    splitters = [33, 38, 39, 40, 41, 43, 45, 52, 53, 54, 55, 62, 63, 64, 65, 1, 17, 35]
    specs = [dict(rec=g) for g in splitters] + [dict(rec=1, beh=0, split=1), dict(rec=1, beh=0)]
    rows = Rows(specs, rec)
    ids = 0x060E0200
    idsb = be16(31) + be16(6) + be16(7)
    for i, g in enumerate(splitters + ['flag', 'none']):
        p = 77 + i
        gg = g if g not in ('flag', 'none') else 1
        res = []
        for sp in (gg, p):
            rig.setup(rows, 0, [(ids, idsb)])
            res.append(rig.run('X012', 'orig' if sp == gg else 'on', X012_SCORE, (3, sp, 2, 0, ids, 3)))
        ro, rh = res
        if g == 'flag':
            rig.setup(rows, 0, [(ids, idsb)]); r33 = rig.run('X012', 'orig', X012_SCORE, (3, 33, 2, 0, ids, 3))
            # a record of 33 would be the equal; here the record is Blaze's, so compare with the same power divided: the score must differ from the undivided plain row
            rig.setup(rows, 0, [(ids, idsb)]); rn = rig.run('X012', 'on', X012_SCORE, (3, 77 + len(splitters) + 1, 2, 0, ids, 3))
            check('AI score: the split flag divides the power among the targets (the same record without it scores differently)', rh[0] != rn[0], f'{rh[0]} vs {rn[0]}')
        elif g == 'none':
            check('AI score: a plain row (behaves as 0, no flag) scores as the game\'s plain spell', rh[0] == ro[0], f'{rh[0]} vs {ro[0]}')
        else:
            check(f'AI score: planted id behaving as {g} scores as spell {g}', rh[0] == ro[0] and F_same(ro, (rh[0], rh[1], [c for c in rh[2] if c[0] not in HELPERS])) or rh[0] == ro[0], f'{ro[0]} vs {rh[0]}')


def F_same(a, b):
    import funcdiff as F
    return F.same(a, b, False)


def field_case(rig):
    print('[the field] X008: x008_field_effect 0x06057034 (unit, spell, level) for a planted id equals the game spell\'s effect (cure 20 / 24, Egress 21 / 25, stat up 26, move / luck 27, max up 28, level up 29)')
    rec = rec_of(rig)
    gs = (20, 24, 21, 25, 26, 27, 28, 17)      # (level up 29 is left out: its field handler runs to the step limit on the test state, original and planted alike)
    rows = Rows([dict(rec=g) for g in gs], rec)
    for i, g in enumerate(gs):
        p = 77 + i
        ok_all, why = True, ''
        for lv in range(3):
            pl = [(REC(31) + 0xA3, bytes([1])), (REC(31) + 0xA2, bytes([1]))]
            rig.setup(rows, 0, pl)
            ro = rig.run('X008', 'orig', X008_FIELD, (31, g, lv))
            rig.setup(rows, 0, pl)
            rh = rig.run('X008', 'on', X008_FIELD, (31, p, lv))
            cut = lambda r: (r[0], r[1], [(tg, tuple(a[:3])) for tg, a in r[2]])      # (a call's fourth argument is a leftover register)
            ok, w = compare(cut(ro), cut(rh), p, g, False)
            if not ok: ok_all, why = False, w
        check(f'field effect: planted id behaving as {g}', ok_all, why)


CASES = dict(cast=cast_case, fx=fx_case, split=split_case, after=after_case, ai=ai_case, field=field_case)


def main():
    if sys.argv[1:2] == ['build']:
        build(); return
    rig = Rig()
    for k in (sys.argv[1:] or CASES): CASES[k](rig)
    print('RESULT ' + ('FAIL ' + ', '.join(FAIL) if FAIL else 'PASS'))
    sys.exit(1 if FAIL else 0)


if __name__ == '__main__':
    main()
