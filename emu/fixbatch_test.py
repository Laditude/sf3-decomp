"""Targeted off-against-on runs of the 14 Nov 2026 engine fixes (sh2emu, funcdiff's Runner). Needs the two builds:
    python -I tools/decomp/build_modules.py --out $TMP/fixoff X003 X005 X006 X008 X014 X022 X023 X024 X027 X032 X045
    python -I tools/decomp/build_modules.py --preset decomp/presets/definitive.txt --out $TMP/fixon X003 ... (the same)
(batch B, 15 Nov: the same with X002 X007 X013 and --opt FIX_BATTLE_START_QUEUE,FIX_TURN_LIST_SIZE,FIX_HUD_FACE_CURSOR,FIX_DEAD_GUESTS_LIST,
FIX_PARTY_STATUS_NIBBLES,FIX_POISON_FLOOR for the second; cases poison snapshot guests queue hud)
then (TMP the folder holding them; PyPy is faster):
    pypy3 -I emu/fixbatch_test.py [CASE ...]
Each case plants the memory a function needs, runs the switch-off build (with its own overflow code) and the switch-on
build the same way, and prints what differs."""
import sys, os
ROOT = 'P:/Projects/Modding - SF3 Project/SF3Sync/sf3sync'
sys.path.insert(0, ROOT + '/emu'); sys.path.insert(0, ROOT + '/tools/sh2')
import funcdiff as F
os.chdir(ROOT)
for _k, _v in F.decomp_nargs(True).items(): F.arg_note(_k, _v)
W = 'P:/Projects/Modding - SF3 Project/Work'
TMP = os.environ['TMP']
STATE = W + '/states/GS-9203_V1.001 b10.state5'
SCR = 0x060E0000                                   # scratch RAM


def be(v, n=4):
    return (v & ((1 << (8 * n)) - 1)).to_bytes(n, 'big')


def word(mem, a):
    b = [mem.get(a + i) for i in range(4)]
    return None if None in b else int.from_bytes(bytes(b), 'big')


class Case:
    def __init__(self, mod, base):
        self.mod, self.base = mod, base
        p = lambda d: f'{TMP}/{d}/{mod}.BIN'
        self.off, self.on = open(p('fixoff'), 'rb').read(), open(p('fixon'), 'rb').read()
        self.ovl_off, self.ovl_on = F.overflow(p('fixoff')), F.overflow(p('fixon'))
        self.R = F.Runner(STATE, base, len(self.off), [])

    def plant(self, addr, data):
        self.R.fixed += [(addr + i, b) for i, b in enumerate(data)]

    def stub(self, addr, vals):
        self.R.stub(addr, vals)

    def run(self, fn, args):
        R = self.R
        R.extra = self.ovl_off; ro = R.run(self.off, fn, args)
        R.extra = self.ovl_on; rh = R.run(self.on, fn, args)
        return ro, rh

    def report(self, name, fn, args, look=()):
        ro, rh = self.run(fn, args)
        ok = F.same(ro, rh)
        print(f'[{name}] {"SAME" if ok else "DIFFERENT"}' + ('' if ok else ': ' + F.detail(ro, rh)))
        print(f'    results: off {ro[0]}, on {rh[0]}; calls off {len(ro[2])}, on {len(rh[2])}')
        for lab, a in look:
            print(f'    {lab} @{a:08X}: off {word(ro[1][0], a) if word(ro[1][0], a) is None else hex(word(ro[1][0], a))}'
                  f'  on {word(rh[1][0], a) if word(rh[1][0], a) is None else hex(word(rh[1][0], a))}')
        return ro, rh


def cursor(mod, base, fn, rec, inp):
    c = Case(mod, base)
    for j in range(4):
        tgt = SCR + 0x100 * j
        c.plant(rec + 28 * j, be(tgt))
        c.plant(tgt + 12, be(0x12000))
    c.stub(inp, [1, -1])
    return c.report(f'four-icon cursor {mod}', fn, (0,), [(f'icon {j} z', SCR + 0x100 * j + 12) for j in range(4)])


def outline():
    c = Case('X003', 0x06036800)
    buf = SCR + 0x100
    c.plant(0x0603C650, bytes([1])); c.plant(0x0603C604, bytes([7]))
    c.plant(buf - 17, bytes(17)); c.plant(buf - 15, bytes([1]))    # p[-17] for the pixel at buf+2 is the fill colour
    c.plant(buf, bytes(0xE0)); c.plant(buf + 2, bytes([1]))        # a fill pixel in the top row, its neighbours empty
    ro, rh = c.report('glyph outline', 0x06038E80, (buf,), [('p[-16]', buf - 16), ('p[-1]', buf - 1)])
    bm = lambda r: sorted(a for a, v in r[1][0].items() if v == 7 and buf - 20 <= a < buf)
    print('    outline pixels written before the buffer: off', [hex(a - buf) for a in bm(ro)], 'on', [hex(a - buf) for a in bm(rh)])


def sprite_unload():
    c = Case('X005', 0x0603C900)
    sheet = SCR + 0x200
    # entries {id, ..., +16 frame list}: ids 3 then 5; the directory: id -> slot, slot -> entry
    for i, (sid, ) in enumerate([(3,), (5,)]):
        c.plant(sheet + 24 * i, be(sid, 2))
        c.plant(sheet + 24 * i + 16, be(SCR + 0x300 + 8 * i))
        c.plant(SCR + 0x300 + 8 * i, be(0))
    c.plant(sheet + 48, be(0xFFFF, 2))
    c.plant(0x06042AF0 + 3 * 2, be(10, 2)); c.plant(0x06042AF0 + 5 * 2, be(11, 2))
    c.plant(0x060429E0 + 10 * 4, be(0x1234)); c.plant(0x060429E0 + 11 * 4, be(0x5678))
    c.report('sprite unload', 0x0603D4A4, (sheet,), [('slot 10', 0x060429E0 + 40), ('slot 11', 0x060429E0 + 44),
                                                      ('id 3', 0x06042AF0 + 6), ('id 5', 0x06042AF0 + 10)])


def sprite_one():
    c = Case('X005', 0x0603C900)
    sheet = SCR + 0x200
    c.plant(sheet, be(3, 2)); c.plant(sheet + 16, be(SCR + 0x300)); c.plant(SCR + 0x300, be(0)); c.plant(sheet + 24, be(0xFFFF, 2))
    c.plant(0x06042AF0 + 6, be(10, 2)); c.plant(0x060429E0 + 40, be(0x1234))
    c.report('sprite unload, one entry', 0x0603D4A4, (sheet,), [('slot 10', 0x060429E0 + 40)])


def tint():
    c = Case('X022', 0x06070000)
    for i in range(32):
        c.plant(0x06077540 + 2 * i, be(5 + i, 2))          # all taken (not -1)
    c.report('actor tint, 33rd', 0x06071B80, (9, 0, 0, 0, 0, 0), [('table[32]', 0x06077540 + 64)])
    c2 = Case('X022', 0x06070000)
    for i in range(32):
        c2.plant(0x06077540 + 2 * i, be(0xFFFF, 2))        # all free
    c2.report('actor tint, free table', 0x06071B80, (9, 0, 0, 0, 0, 0), [('table[0]', 0x06077540)])


def voice():
    for model, pose in ((0x208D, 3), (0x208F, 3), (0x208E, 3), (0x208D, 7), (0x208D, 0)):
        c = Case('X045', 0x060A0000)
        c.stub(0x0608836C, [model])
        c.R.c  # noqa
        ro, rh = c.run(0x060A01B0, (0, SCR, SCR + 4, pose))
        g = lambda r: (word(r[1][0], SCR), word(r[1][0], SCR + 4))
        print(f'[voice {model:#x} pose {pose}] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT ' + F.detail(ro, rh)), 'off a,b raw', g(ro), 'on', g(rh))


def teleports():
    c = Case('X022', 0x06070000)
    obj = SCR + 0x400
    # actor_set_pos needs x008_actor(a) (stubbed to return obj); the others take the object
    for lab, fn, args in (('obj_place', 0x06072764, (obj, 1, 2, 3)), ('obj_place_xz', 0x06072B94, (obj, 1, 3))):
        ro, rh = c.run(fn, args)
        print(f'[teleport {lab}] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT'),
              'obj+60/64/68 off', [hex(word(ro[1][0], obj + o) or 0) for o in (60, 64, 68)],
              'on', [hex(word(rh[1][0], obj + o) or 0) for o in (60, 64, 68)])


def save_list():
    c = Case('X032', 0x06088000)
    lst, rec = SCR, SCR + 0x40
    c.plant(0x0609F9F0 + 4, bytes([0]))                      # FILES[4] = 0
    c.plant(lst, be(rec))
    m = [0x0105, 0x0006, 0x0007, 0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F, 0x0010, 0x2811, 0x2812]
    # members 5 and 9 (m[4], m[8]) unpromoted class 0; the 13th and 14th promoted classes (0x28 = 40)
    for i, v in enumerate(m):
        c.plant(rec + 40 + 2 * i, be(v, 2))
    c.plant(rec + 68, bytes([14, 3]))
    c.plant(0x06097840, be(3))                               # FM_FORCE already 3: no face-set load
    c.stub(0x0608DAC4, [0])
    ro, rh = c.run(0x0608ACDC, (lst, 0, 2))
    calls = lambda r: [x for x in r[2] if x[0] == 0x0608AF00 or True]
    cmp_ = F.same(ro, rh)
    print('[save list faces] ' + ('SAME' if cmp_ else 'DIFFERENT: ' + F.detail(ro, rh)), ro[0], rh[0], len(ro[2]), len(rh[2]))
    tier = lambda r: [(hex(x[0]), 'ch', x[1][2], 'x', x[1][3], 'tier', x[1][8:]) for x in r[2]][-3:]
    print('    last calls off', tier(ro)); print('    last calls on ', tier(rh))


def texture():
    for total in (0x20000, 0x10000):
        c = Case('X014', 0x06088000)
        c.plant(0x0609A524, be(4, 2)); c.plant(0x0609CF9C, be(SCR)); c.plant(SCR + 28, be(0x06200000))
        c.plant(0x0609A52C, be(SCR + 0x400)); c.plant(SCR + 0x400 + 8, be(total)); c.plant(0x0609D0C8, be(0x06300000))
        for a in (0x060121B8, 0x06012FF8, 0x06016E04, 0x0600C90C): c.stub(a, [0])
        ro, rh = c.run(0x06094A10, ())
        cp = lambda r: [(hex(x[0]), [hex(v) for v in x[1]]) for x in r[2] if x[0] == 0x06016E04]
        print(f'[texture copy, total {total:#x}] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT') + '\n    dma copies off', cp(ro), '\n    dma copies on ', cp(rh))


def horizon():
    out = {}
    for lab in ('off', 'on'):
        for fill in (0x1111, 0x5A5A):
            c = Case('X014', 0x06088000)
            c.R.stack_fill = fill
            c.plant(0x0609A244, be(SCR)); c.plant(0x0609D103, bytes([1]))
            c.stub(0x0600C9F4, [0])                        # the point is behind the near plane: scr is not written
            R = c.R
            if lab == 'off': R.extra = c.ovl_off; r = R.run(c.off, 0x06090630, ())
            else: R.extra = c.ovl_on; r = R.run(c.on, 0x06090630, ())
            out[lab, fill] = [word(r[1][0], SCR + 12 * i + 4) for i in (0, 1, 100, 239)]
    for k, v in out.items(): print(f'[horizon {k[0]}, stack filled {k[1]:#x}] line-scroll y of lines 0, 1, 100, 239:', [hex(x) if x is not None else None for x in v])


def equip():
    c = Case('X008', 0x06054500)
    R = c.R
    R.restore(); gs = R.c.rl(0x0602A054)
    c.plant(gs + 0xFC, bytes([1]))                          # the player's saved message speed: 1
    seen = []
    for a, v in ((0x06057930, [0]), (0x06059404, [0]), (0x06057AFC, [0]), (0x0605A5D8, [0]), (0x06088000, [1]), (0x06056C24, [1]),
                 (0x060579E8, [0]), (0x060594D4, [0, -1])):
        c.stub(a, v)
    n = [0]
    def use_item(cpu):
        seen.append(cpu.rb(gs + 0xFC)); cpu.r[0] = 0
    R.c.stubs[0x06056C5C] = use_item
    ro, rh = c.run(0x060586B0, ())
    print('    GS[0xFC] when use_item ran (off, on):', seen)
    print('[equip use] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT: ' + F.detail(ro, rh)))
    ev = lambda r: [(hex(x[0]), [hex(v & 0xFFFFFFFF) for v in x[1]]) for x in r[2] if x[0] in (0x06056C24, 0x06056C5C)]
    print('    item_event / use_item calls off', ev(ro)); print('    item_event / use_item calls on ', ev(rh))


def task():
    for scen in ('streams', 'code14'):
        c = Case('X003', 0x06036800)
        w0, w1 = SCR + 0x600, SCR + 0x700
        c.R.restore(); c.plant(c.R.c.rl(0x0602A054) + 0xFC, bytes([3]))      # message speed 3: no skipped half frames
        c.plant(w0, bytes(0x100)); c.plant(w1, bytes(0x100))                              # two clean windows
        c.plant(0x0603C160, be(w0)); c.plant(0x0603C160 + 32, be(w1))
        c.plant(w0 + 52, be(1 if scen == 'streams' else 0, 2))
        tb = 0x0603C660
        idx = 10
        for i, v in enumerate((14, 7, 9, 4)):
            c.plant(tb + (idx + i) * 2, be(v, 2))
        c.plant(0x0603C160 + (3 if scen == 'code14' else 11) * 4, be(idx))            # stream 0 or 1's code index
        c.plant(0x0603C160 + ((1 if scen == 'code14' else 9) * 4), be(100)); c.plant(0x0603C160 + ((2 if scen == 'code14' else 10) * 4), be(200))
        ro, rh = c.run(0x060379D8, ())
        base = 0x0603C160 + (0 if scen == 'code14' else 32)
        g = lambda r: [word(r[1][0], base + 4 * k) for k in (1, 2, 3)]
        print('   ', F.detail(ro, rh), '| steps/calls', len(ro[2]), len(rh[2]), '| stream words written, on:', sorted(a for a in rh[1][0] if 0x0603C160 <= a < 0x0603C1C0)[:12])
        print(f'[text task, {scen}] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT') + f' ({ro[0]}, {rh[0]}); the typed stream x, y, index: off {[hex(x) if x is not None else None for x in g(ro)]} on {[hex(x) if x is not None else None for x in g(rh)]} (planted 100, 200, 10)')


def quads():
    c = Case('X006', 0x06043D00)
    for a, off in ((0x06048980, 0x1000), (0x06048968, 0x2000), (0x060489AC, 0x3000), (0x06048700, 0x4000), (0x06048998, 0x5000), (0x060489F4, 0x6000),
                   (0x06048990, 0x7000)):
        c.plant(a, be(SCR + off))
    c.plant(SCR + 0x1000, bytes(0x600)); c.plant(SCR + 0x2000, bytes(0x800)); c.plant(SCR + 0x3000, bytes(0x2000)); c.plant(SCR + 0x5000, bytes(0x400))
    c.plant(SCR + 0x3000 + 2, be(0x9005, 2))              # tile word 1 of the grid: raised (bit 15) with flip bit 12
    c.stub(0x06016ED4, [0])
    ro, rh = c.run(0x06047EF8, ())
    at = SCR + 0x2000
    g = lambda r, a: word(r[1][0], a)
    print('[raised tile] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT: ' + F.detail(ro, rh)))
    print('    quad 0 attribute +8..11 (the flip flags at +10): off', g(ro, at + 8), 'on', g(rh, at + 8), '; stray write at cell 1 x 48 + 10 (+58..): off', g(ro, at + 56), 'on', g(rh, at + 56))
    print('    attribute words written by off:', sorted(hex(a - at) for a in ro[1][0] if at <= a < at + 0x700)[:4], 'on:', sorted(hex(a - at) for a in rh[1][0] if at <= a < at + 0x700)[:4])


def rec(c, i):
    """a unit's 0xB0-byte record in the state (X002's get_char_record through its export, 0x0602A084)"""
    c.R.restore()
    return c.R.c.call(0x0602A084, i) & 0xFFFFFFFF


def poison():
    for hp in (5, 40):
        c = Case('X013', 0x06080000)
        r = rec(c, 0)
        c.plant(r + 0xA3, bytes([1])); c.plant(r + 0x10, be(100, 2)); c.plant(r + 0x82, be(hp, 2))
        for a in (0x06036914, 0x060368A8): c.stub(a, [0])           # message parameters and the message
        ro, rh = c.run(0x060810B8, (0,))
        hpw = lambda x: (lambda v: v - 0x10000 if v & 0x8000 else v)(((x[1][0].get(r + 0x82, 0) << 8) | x[1][0].get(r + 0x83, 0)) if r + 0x82 in x[1][0] else hp)
        print(f'[poison, HP {hp} of 100] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT: ' + F.detail(ro, rh)),
              f'| HP after: off {hpw(ro)}, on {hpw(rh)}; calls off {len(ro[2])}, on {len(rh[2])}')


def snapshot():
    c = Case('X013', 0x06080000)
    ids = (0, 5, 0x80, 0x85)
    r = {i: rec(c, i) for i in ids}
    for i in (0, 5): c.plant(r[i] + 0x9A, bytes([0x73 if i == 0 else 0x07]))     # a party unit's modifier / barrier byte
    c.plant(r[0x80] + 0x78, bytes([145])); c.plant(r[0x80] + 0x9A, bytes([0x01]))  # a monster of a boss class (145)
    c.plant(r[0x85] + 0x78, bytes([40])); c.plant(r[0x85] + 0x9A, bytes([0x52]))   # a plain monster
    c.plant(0x06087E98, be(0xFFFFFFFF))                                            # no target (ACT_TARGET -1)
    ro, rh = c.run(0x0608030C, ())
    print('[snapshot] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT: ' + F.detail(ro, rh)), ro[0], rh[0])
    b = lambda x, a: x[1][0].get(a)
    base = r[0] + 0x9A
    party = {base + 0xB0 * k for k in range(60)}
    dif = sorted(a for a in set(ro[1][0]) | set(rh[1][0]) if ro[1][0].get(a) != rh[1][0].get(a))
    print('    bytes that differ between off and on: %d, all among the 60 party records (+0x9A): %s; on writes: %s' % (
        len(dif), all(a in party for a in dif), sorted({rh[1][0].get(a) for a in dif})))
    for i, was in ((0, 0x73), (5, 0x07), (0x80, 0x01), (0x85, 0x52)):
        a = r[i] + 0x9A
        print(f'    unit {i:#x} +0x9A planted {was:#x}: off {b(ro, a) if a in ro[1][0] else "kept"}, on {b(rh, a) if a in rh[1][0] else "kept"}')


def dead_guests():
    c = Case('X002', 0x0602A000)
    buf = SCR + 0x800
    rs = {i: rec(c, i) for i in range(0x80, 0xBC)}
    for i, rc in rs.items():
        c.plant(rc + 0x97, bytes([1]))                      # an enemy
    for i, hp, side in ((0x80, 10, 0), (0x81, 0, 0), (0x82, 5, 1), (0x83, 0xFFF6, 0), (0x84, 1, 0)):   # guests alive, dead, negative HP
        c.plant(rs[i] + 0x97, bytes([side])); c.plant(rs[i] + 0x82, be(hp, 2))
    c.plant(buf, bytes(0x100))
    ro, rh = c.run(0x0602A958, (buf,))
    lst = lambda x: [hex(((x[1][0].get(buf + 2 * k, 0) << 8) | x[1][0].get(buf + 2 * k + 1, 0))) for k in range(5)]
    print('[side-0 monsters list] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT'), f'count off {ro[0]} on {rh[0]}', 'list off', lst(ro), 'on', lst(rh))


def battle_x007():
    """X007's x007_battle (0x0605A1D0) from a resumed battle (flag 0x109 set) with the player's turn cancelled twice into
    map-cursor mode (the look answers 5, then 999 = leave), every other function it calls stubbed: the calls are compared"""
    c = Case('X007', 0x06054500)
    R = c.R
    gs = (R.restore(), R.c.rl(0x0602A054))[1]
    obj = SCR + 0x1000
    c.plant(obj, bytes(0x200))
    c.plant(0x06030FA0 + (0x109 >> 3), bytes([R.c.rb(0x06030FA0 + (0x109 >> 3)) | (1 << (0x109 & 7))]))
    c.plant(gs + 0x100, bytes([0, 1, 1])); c.plant(gs + 42, be(0, 2)); c.plant(gs + 44, be(0, 2))   # leader 0, front 1, the unit whose turn: 0
    for i, side, hp in ((0, 0, 10), (31, 0, 10), (0x80, 1, 10)):
        r = rec(c, i)
        c.plant(r + 0x82, be(hp, 2)); c.plant(r + 0x97, bytes([side, 1, 1])); c.plant(r + 0xA5, bytes([0]))
        c.plant(r + 0x9E, bytes([0])); c.plant(r + 0x96, bytes([0])); c.plant(r + 0x9F, bytes([0])); c.plant(r + 0xA4, bytes([0])); c.plant(r + 0xA8, bytes([0]))
    for i in range(0x81, 0xBC):
        c.plant(rec(c, i) + 0x82, be(0, 2))
    for k in range(100): c.stub(0x06088000 + 12 * k, [0])
    for a in (0x06054A30, 0x0605510C, 0x060568B0, 0x06059A48, 0x06054D80, 0x06055E20, 0x06055D98, 0x06054E14, 0x06054CE0,
              0x0602A00C, 0x06074BF8, 0x060680E4, 0x060680F0, 0x0603C948, 0x06070198, 0x0602A30C, 0x0602A03C, 0x06070120):
        c.stub(a, [0])
    c.stub(0x06057418, [-1, -1]); c.stub(0x06058EB8, [5, 999]); c.stub(0x0605B9F4, [obj, 0])
    ro, rh = c.run(0x0605A1D0, ())
    return c, ro, rh


def battle_start_queue():
    c, ro, rh = battle_x007()
    names = {0x060120D8: 'load_wait', 0x060882E8: 'ovl62', 0x060882F4: 'ovl63', 0x0602A00C: 'scene_files'}
    seq = lambda r: [names.get(x[0], hex(x[0])) + ('(%s)' % ','.join(hex(v) if not isinstance(v, str) else v for v in x[1]) if x[0] == 0x0602A00C else '') for x in r[2]][:14]
    print('[battle start] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT: ' + F.detail(ro, rh)), ro[0], rh[0])
    print('    first calls off', seq(ro)); print('    first calls on ', seq(rh))


def hud_face():
    c, ro, rh = battle_x007()
    names = {0x06054E14: 'sprite_refresh', 0x0603C948: 'set_anim', 0x06054CE0: 'sheet_load', 0x06058EB8: 'map_look', 0x06057418: 'player_turn',
             0x06055D98: 'partners_unmark', 0x060680F0: 'x011_20'}
    seq = lambda r: [names[x[0]] for x in r[2] if x[0] in names]
    print('[hud face] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT: ' + F.detail(ro, rh)), ro[0], rh[0], f'(results are {ro[0]})')
    print('    off:', seq(ro)); print('    on: ', seq(rh))


CASES = {
    'texture': texture, 'horizon': horizon, 'equip': equip, 'task': task, 'quads': quads,
    'cursor8': lambda: cursor('X008', 0x06054500, 0x0605A1F0, 0x0605CBE0, 0x0605A2FC),
    'cursor23': lambda: cursor('X023', 0x06078000, 0x06078AB0, 0x0607E340, 0x06078BBC),
    'cursor24': lambda: cursor('X024', 0x0028C000, 0x0028C32C, 0x0028E3B0, 0x0028C438),
    'cursor27': lambda: cursor('X027', 0x06078000, 0x06078A98, 0x0607E200, 0x06078BA4),
    'poison': poison, 'snapshot': snapshot, 'guests': dead_guests,
    'queue': battle_start_queue, 'hud': hud_face,
    'outline': outline, 'sprite': sprite_unload, 'sprite1': sprite_one, 'tint': tint, 'voice': voice, 'teleport': teleports, 'save': save_list,
}
if __name__ == '__main__':
    for k in (sys.argv[1:] or CASES):
        CASES[k]()
