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
ROOT = os.environ.get('SF3SYNC_ROOT', 'P:/Projects/Modding - SF3 Project/SF3Sync/sf3sync')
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
        d_off, d_on = os.environ.get('FIX_OFF', 'fixoff'), os.environ.get('FIX_ON', 'fixon')     # the build folders under TMP
        self.off, self.on = open(p(d_off), 'rb').read(), open(p(d_on), 'rb').read()
        self.ovl_off, self.ovl_on = F.overflow(p(d_off)), F.overflow(p(d_on))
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


def save_dir(pd=False):
    """FIX_SAVE_DIR_ROOM (x032_list): 25 matching files on each device. The backup library's directory read (stubbed
    here as the BIOS's BUP_Dir: at most N entries written, minus the count returned when there are more) and the file
    reads (stubbed unreadable: the record takes the directory entry's name) of the switch-off build against the
    switch-on build: how many entries the library was asked for, how many records the list made, and whether anything
    past DIR's 720 bytes (NEW_NAME, FM_RECS, the chapter sector) was written. FIX_OFF / FIX_ON name the builds under TMP;
    pd: the PD's own X032 (decomp/pd/x032.c, its addresses)"""
    if pd:
        c = Case('X032', 0x06088000)
        fn, bdir, read, dir_, recs, mode = 0x060885A0, 0x0608E16C, 0x06088EF0, 0x06096C6C, 0x06099D90, 0x0608E39C
        c.plant(mode, bytes([0]))                                # SAVE_MODE 0: S3's files
    else:
        c = Case('X032', 0x06088000)
        fn, bdir, read, dir_, recs = 0x06088544, 0x0608E0C0, 0x06088E6C, 0x06096BBC, 0x06099CE0
    files, asked = 25, []
    def bup_dir(cpu):
        n, buf = cpu.r[6] & 0xFFFF, cpu.r[7]
        asked.append(n)
        for j in range(min(n, files)):
            for i, b in enumerate(b'SFORCE33_%02d' % (j + 1) + bytes(25)):
                cpu.wb(buf + j * 36 + i, b)
        cpu.r[0] = (-files if files > n else files) & 0xFFFFFFFF
    c.R.c.stubs[bdir] = bup_dir
    c.R.resets.append(lambda: asked.clear())
    c.stub(read, [1])                                            # every file unreadable: listed from its entry
    out = {}
    for lab, mod, ovl in (('off', c.off, c.ovl_off), ('on', c.on, c.ovl_on)):
        c.R.extra = ovl
        r = c.R.run(mod, fn, (3,))
        mem = r[1][0]
        n = sum(1 for k in range(80) if mem.get(recs + 76 * k, 0))
        past = sorted(a for a in mem if dir_ + 720 <= a < dir_ + 99 * 36)
        out[lab] = (list(asked), n, past)
        print(f'    {lab}: asked for {asked} entries; {n} records; {len(past)} bytes written past DIR + 720'
              + (f' ({past[0]:08X}-{past[-1]:08X})' if past else ''))
    ok = out['on'][0] == [20, 20] and out['on'][1] == 40 and not out['on'][2] and out['off'][0] == [99, 99] and out['off'][2]
    print(f'[save dir room{" PD" if pd else ""}] {"PASS" if ok else "FAIL"}')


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


def healer():
    """X013 x013_is_healer_class (0x060825CC): Irene's final class 0x4E and Jane's 0x6B (batch C, 15 Nov; FIX_HEALER_CLASSES)"""
    c = Case('X013', 0x06080000)
    res = {}
    for cls in (0x4E, 0x6B, 0x4B, 0x50, 6, 0x10, 0x4F, 0x6A, 0x6C):
        ro, rh = c.run(0x060825CC, (cls,))
        res[cls] = (ro[0], rh[0])
    print('[healer list] class: off, on  ' + '  '.join(f'{k:#x}: {a}, {b}' for k, (a, b) in res.items()))


def music():
    """X007 x007_unit_sound (0x06056698): the sound for a character by force nibble and class tier (FIX_UNPROMOTED_MUSIC)"""
    out = []
    for nib in range(4):
        for tier in range(3):
            c = Case('X007', 0x06054500)
            c.stub(0x0602A0FC, [nib]); c.stub(0x0602A1BC, [tier])         # X002 nibble and class tier
            c.stub(0x060128E8, [0])
            ro, rh = c.run(0x06056698, (5,))
            snd = lambda r: [x[1][0] for x in r[2] if x[0] == 0x060128E8]
            out.append((nib, tier, snd(ro), snd(rh)))
    print('[unit sound by force nibble, class tier] (off sound -> on sound)')
    for nib in range(4):
        print(f'    force {nib}: ' + ', '.join(f'tier {t}: {hex(a[0])} -> {hex(b[0])}' for n, t, a, b in out if n == nib))


def difficulty():
    """X018 x018_options (0x060895C8) with the pad scripted (down to the difficulty row, right n times, B) and every window
    call stubbed: the two difficulty flags (0x11C, 0x11D) left set (FIX_DIFFICULTY_ORDER)"""
    PADP, FLAGS_ = 0x060214AE, 0x06030FA0
    bit = lambda f: (FLAGS_ + (f >> 3), 1 << (f & 7))

    def one(start, rights):
        c = Case('X018', 0x06088000)
        R = c.R
        for a in (0x0600E59C, 0x06010C64, 0x06010D14, 0x060111C0, 0x060120D8, 0x060124DC, 0x060128E8, 0x06012FF8, 0x060139F8, 0x06013A80,
                  0x0601706C, 0x06036830, 0x06036848, 0x06036860, 0x06036884, 0x060368C0, 0x060368D8, 0x060368E4, 0x060368FC, 0x06036920,
                  0x0603692C, 0x0603698C, 0x060369EC):
            c.stub(a, [0])
        for a, v in ((0x06036818, SCR + 0x2000), (0x06036980, SCR + 0x2100), (0x06013C38, SCR + 0x2200), (0x06036878, SCR + 0x2300)):
            c.stub(a, [v])
        c.plant(SCR + 0x2000, bytes(0x400)); c.plant(0x060214D1, bytes([1])); c.plant(0x060214AC, be(0, 2))
        fa, fb = bit(0x11C), bit(0x11D)
        R.restore(); cur = {fa[0]: R.c.rb(fa[0]), fb[0]: R.c.rb(fb[0])}
        c.plant(fa[0], bytes([cur[fa[0]] & ~fa[1]])); c.plant(fb[0], bytes([(cur[fb[0]] & ~fb[1]) | (fb[1] if start else 0)]))
        script = [0] + [0x2000] * 10 + [0x8000] * rights + [0x0100]
        n = [0]

        def tick(cpu):
            v = script[min(n[0], len(script) - 1)]; n[0] += 1
            cpu.ww(PADP, v)
        res = []
        for lab, mod, ovl in (('off', c.off, c.ovl_off), ('on', c.on, c.ovl_on)):
            n[0] = 0
            R.extra = ovl
            R.c.stubs[0x06011560] = tick
            r = R.run(mod, 0x060895C8, ())
            m = r[1][0]
            res.append((lab, r[0], bool(m.get(fa[0], 0) & fa[1]), bool(m.get(fb[0], 0) & fb[1])))
        return res
    for start, rights, what in ((0, 0, 'saved Standard, no change'), (0, 1, 'Standard, right x1 (Hard)'), (0, 2, 'right x2 (Harder)'),
                                (0, 3, 'right x3 (Insane)'), (1, 0, 'saved with flag 0x11D only (Hard), no change'),
                                (1, 1, 'saved with flag 0x11D only (Hard), right x1 (Harder)')):
        r = one(start, rights)
        print(f'[difficulty menu: {what}] ' + '; '.join(
            f'{l}: flag 0x11C {int(a)}, 0x11D {int(b)} (X012 reads difficulty {int(b) + 2 * int(a)})' for l, _, a, b in r))


def counter_ko():
    """X013 x013_ko (0x0608009C) for a monster (0x80) that fell on its own turn to character 0's counter (FIX_COUNTER_ITEMS): the
    drop list written, and for a character's own turn (the original's path) the same off and on"""
    for lab, att, tgt, cnt, ai in (('counter by character 0', 0x80, 0, 1, 0), ('counter by an AI-controlled character 0', 0x80, 0, 1, 1),
                                   ('no counter (a monster killed on its own turn)', 0x80, 0, 0, 0), ('a character kills it (the original path)', 0, 0x80, 0, 0)):
        c = Case('X013', 0x06080000)
        c.R.restore()
        snap, lst, scr = SCR + 0x1000, SCR + 0x1200, SCR + 0x1400
        c.plant(snap, be(0x80, 2) + be(0, 2) + bytes(20))                    # snapshot entry 0: unit 0x80, HP 0
        c.plant(0x06086A0C, be(snap))
        r80, r0 = rec(c, 0x80), rec(c, 0)
        c.plant(r80 + 0x4A, be(0x58, 2)); c.plant(r80 + 0x4C, be(5, 2)); c.plant(r80 + 0x46, bytes([0])); c.plant(r80 + 0x96, bytes([0]))
        c.plant(r0 + 0x96, bytes([ai]))
        c.plant(0x06087E84, be(att)); c.plant(0x06087E98, be(tgt)); c.plant(0x06087EA1, bytes([cnt]))
        c.plant(0x06087E70, be(lst)); c.plant(0x06086A10, be(0, 2)); c.plant(0x06087E74, be(scr))
        c.plant(lst, bytes(16))
        for a in (0x0602A228, 0x060863E4): c.stub(a, [0])                      # item remove, support bonus
        c.stub(0x060137BC, [0])                                                # the drop roll succeeds
        ro, rh = c.run(0x0608009C, (0x80,))
        li = lambda x: [hex(((x[1][0].get(lst + 2 * k, 0) << 8) | x[1][0].get(lst + 2 * k + 1, 0))) for k in range(3)]
        print(f'[x013_ko, {lab}] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT') + f' (results {ro[0]}, {rh[0]}); drop list off {li(ro)}, on {li(rh)}')


def counter_receive():
    """X007 x007_items_receive (0x0605BF1C) for a drop list [tag character 0, item 0x58] given by the monster 0x80's turn: the
    receiver of the item (X002 give_item 0x0602A204 / deals 0x0602A258) with character 0's bag free, full, and the leader's full too"""
    for lab, full0, fullL, tag in (('character 0 free', 0, 0, 1), ('character 0 full, leader free', 1, 0, 1),
                                   ('both full', 1, 1, 1), ("no tag (unit 0x80's own turn, as the original)", 0, 0, 0)):
        c = Case('X007', 0x06054500)
        R = c.R
        gs = (R.restore(), R.c.rl(0x0602A054))[1]
        lead = 7
        c.plant(gs + 0x100, bytes([lead]))
        lst = SCR + 0x1300
        ent = ([0x7F00 + 0] if tag else []) + [0x58, 0]
        for k, v in enumerate(ent): c.plant(lst + 2 * k, be(v, 2))
        c.plant(0x0602A360, be(lst))
        for u, full in ((0, full0), (lead, fullL), (0x80, 0)):
            c.plant(rec(c, u) + 54, be(0x1111 if full else 0, 2))
        for a in (0x060368A8, 0x06036914, 0x0602A204, 0x0602A258, 0x060369D4): c.stub(a, [0])
        ro, rh = c.run(0x0605BF1C, (0x80,))
        calls = lambda r: [('give_item' if x[0] == 0x0602A204 else 'deals', [hex(v) for v in x[1]]) for x in r[2] if x[0] in (0x0602A204, 0x0602A258)]
        msgs = lambda r: [hex(x[1][0]) for x in r[2] if x[0] == 0x060368A8]
        print(f'[items_receive, {lab}] off {calls(ro)} msgs {msgs(ro)}; on {calls(rh)} msgs {msgs(rh)}')


def counter_gift():
    """X022 x022_give_item_to (0x06070B14), the Ruins of the Wise gift: the receiver the boss's gift goes to (X002 give_member
    0x0602A204 results scripted), with a tag entry for character 0 in the drop list or none, and with full bags"""
    cases = (('boss 0x80, countered by 0 (tag)', 0x80, 1, [0]), ('boss 0x80, no tag (poison)', 0x80, 0, [0]),
             ('boss 0x80, tag, character 0 full', 0x80, 1, [-1, 0]), ('boss 0x80, tag, 0 and leader full', 0x80, 1, [-1, -1]),
             ('a beast 0x90, no tag', 0x90, 0, [0]), ('character 3 (the original path), free', 3, 0, [0]),
             ('character 3, full, leader free', 3, 0, [-1, 0]), ('character 3, full, leader full', 3, 0, [-1, -1]))
    for lab, chr_, tag, rets in cases:
        c = Case('X022', 0x06070000)
        R = c.R
        gs = (R.restore(), R.c.rl(0x0602A054))[1]
        c.plant(gs + 0x100, bytes([7]))
        lst = SCR + 0x1300
        ent = ([0x7F00 + 0] if tag else []) + [0]
        for k, v in enumerate(ent): c.plant(lst + 2 * k, be(v, 2))
        if not tag: c.plant(lst, be(0xFFFF, 2))
        c.plant(0x0602A360, be(lst))
        for a in (0x060368A8, 0x06036914, 0x060369D4, 0x0601276C, 0x060128E8): c.stub(a, [0])
        c.stub(0x0602A204, rets)
        ro, rh = c.run(0x06070B14, (0x58, -1, chr_))
        gv = lambda r: [hex(x[1][0] & 0xFFFFFFFF) for x in r[2] if x[0] == 0x0602A204]
        print(f'[gift, {lab}] off: tried {gv(ro)} -> {ro[0]}; on: tried {gv(rh)} -> {rh[0]}')


def fire_thaw():
    """X013 x013_spell_hit (0x0608443C) and x013_special_status (0x06083590) with the target's frozen feet (+0xA9) set (OPT_FIRE_THAW,
    15 Nov 2026): fire spells and fire specials thaw (byte cleared, message 0x904 queued once), a non-fire spell or special does not.
    Three off/on pairs of X013 builds under TMP: ftoff/fton (FIRE_THAW alone), snowoff/snowfire (both with SNOW_FREEZE), blazeoff/blazefire
    (both with FIX_BLAZE_THAW): FIX_OFF / FIX_ON name the folders"""
    spells = ((1, 'Blaze'), (6, 'Inferno'), (38, 'Phoenix'), (30, 'Fire Breath'), (36, 'Acid Breath'), (55, 'Hell Dragon'), (65, 'Penn'),
              (2, 'Freeze (ice)'), (4, 'Wind Storm (wind)'), (3, 'Heal-like (spell 3)'))
    specials = ((29, 'Heat Wave'), (39, 'After Burner'), (118, 'Dragon Snipe'), (88, 'Heavenly Fire'), (28, 'special 28 (element 3)'),
                (31, 'special 31 (element 5)'), (40, 'special 40 (element 2)'))
    for off, on, lab in (('ftoff', 'fton', 'Snow Freeze off'), ('snowoff', 'snowfire', 'Snow Freeze on'), ('blazeoff', 'blazefire', 'Blaze fix on')):
        os.environ['FIX_OFF'], os.environ['FIX_ON'] = off, on
        print(f'-- Fire Thaw off ({off}) against on ({on}); {lab}')
        for kind, rows in (('spell hit', spells), ('special', specials)):
            for sid, name in rows:
                c = Case('X013', 0x06080000)
                r = rec(c, 0)
                buf, snap = SCR + 0x1000, SCR + 0x1400
                c.plant(r + 0xA9, bytes([3])); c.plant(r + 0x9A, bytes([0]))
                c.plant(snap, be(0, 2) + be(50, 2) + bytes(20)); c.plant(0x06086A0C, be(snap))     # snapshot entry 0: unit 0, 50 HP
                c.plant(0x06087E98, be(0)); c.plant(0x06087E74, be(buf))                           # target 0, the command script's buffer
                c.plant(0x06087E78, be(10)); c.plant(0x06087E94, be(0, 2)); c.plant(0x06087EB0, be(10, 2))   # damage 10, level 0
                c.plant(0x06087E8A, be(sid, 2)); c.plant(0x06087EB4, be(sid, 2))
                c.plant(r + 0x7C, bytes([1])); c.plant(r + 0x7D, bytes([1])); c.plant(r + 0x51, bytes([1])); c.plant(r + 0x78, bytes([40]))
                for a in (0x06085D00,): c.stub(a, [0])
                ro, rh = c.run(0x0608443C if kind == 'spell hit' else 0x06083590, ())
                got = lambda x: (x[1][0].get(r + 0xA9, 3), [hex((x[1][0].get(buf + 2 * k, 0) << 8) | x[1][0].get(buf + 2 * k + 1, 0)) for k in range(40)
                                                              if (buf + 2 * k) in x[1][0]].count('0x904'))
                (fo, mo), (fn, mn) = got(ro), got(rh)
                print(f'[{kind} {sid} {name}] feet off {fo} -> on {fn}; thaw message x{mo} -> x{mn}' + ('' if F.same(ro, rh) else '  (other differences too)'))


def snow_freeze():
    """X013 x013_spell_hit (0x0608443C) and x013_special_status (0x06083590) with OPT_SNOW_FREEZE (15 Nov 2026, the HELPER build): the
    freezing call 0x06085D00 (stubbed, counted) off against on, for a target on a cell of the battle map's snow texture. Folders under
    TMP: FIX_OFF / FIX_ON (default snowpre / snowon: the packed preset, and the packed preset + SNOW_FREEZE). Map 0x1A3 (PARIN), texture 4
    shows snow, 5 does not; the grid 0x060489AC is planted; the unit stands on cell (1, 1); spell and special ids by their rows"""
    os.environ.setdefault('FIX_OFF', 'snowpre'); os.environ.setdefault('FIX_ON', 'snowon')
    # (kind, id, label, movement type, texture, map, target HP)
    rows = ((0, 2, 'Freeze (ice) on snow', 1, 4, 0x1A3, 50), (0, 2, 'Freeze, flier (type 5)', 5, 4, 0x1A3, 50),
            (0, 2, 'Freeze, flier (type 6)', 6, 4, 0x1A3, 50), (0, 2, 'Freeze, bare ground (texture 5)', 1, 5, 0x1A3, 50),
            (0, 2, 'Freeze, no snow map (0x18B has none at 40)', 1, 40, 0x18B, 50), (0, 2, 'Freeze, target down (HP 0)', 1, 4, 0x1A3, 0),
            (0, 1, 'Blaze (fire) on snow', 1, 4, 0x1A3, 50), (0, 68, 'Keppyoudo on snow', 1, 4, 0x1A3, 50),
            (0, 2, 'Freeze on LEMON texture 11', 1, 11, 0x18F, 50), (0, 2, 'Freeze on SNRK00 texture 101', 1, 101, 0x1B2, 50),
            (1, 114, 'special 114 (element 2, not in the freezing list) on snow', 1, 4, 0x1A3, 50), (1, 114, 'special 114, bare ground', 1, 5, 0x1A3, 50),
            (1, 114, 'special 114, flier', 5, 4, 0x1A3, 50), (1, 40, 'special 40 (already freezes) on snow', 1, 4, 0x1A3, 50), (1, 29, 'Heat Wave (fire) on snow', 1, 4, 0x1A3, 50),
            (1, 28, 'special 28 (element 3) on snow', 1, 4, 0x1A3, 50),
            # 15 Nov 2026 review fixes: a spell hit that did no damage (amount 0: a barrier 7 hit reaches x013_spell_hit) freezes nothing;
            # a target with no snapshot entry (x013_snap_find gives 120) is refused before the table is read
            (0, 2, 'Freeze, amount 0 (barrier 7) on snow', 1, 4, 0x1A3, 50, 0), (0, 2, 'Freeze, target not in the snapshot', 1, 4, 0x1A3, 50, 10, 7))
    for kind, sid, lab, mt, tex, mp, hp, *more in rows:
        amount, snap_unit = (more[0] if more else 10), (more[1] if len(more) > 1 else 0)
        c = Case('X013', 0x06080000)
        r = rec(c, 0)
        buf, snap, grid = SCR + 0x1000, SCR + 0x1400, SCR + 0x6000
        gs = c.R.c.rl(0x0602A054)
        c.plant(gs + 0x1A, be(mp, 2)); c.plant(0x060489AC, be(grid))
        c.plant(grid + 2 * (((0 >> 2) * 16 + 0) * 16 + 1 * 4 + 1), be(tex, 2))                # cell (1, 1): block 0, tile 5
        c.plant(r + 0x7C, bytes([1])); c.plant(r + 0x7E, bytes([1])); c.plant(r + 0x51, bytes([mt]))
        c.plant(r + 0xA9, bytes([0])); c.plant(r + 0x9A, bytes([0]))
        c.plant(snap, be(snap_unit, 2) + be(hp, 2) + bytes(20)); c.plant(0x06086A0C, be(snap))
        c.plant(0x06087E98, be(0)); c.plant(0x06087E74, be(buf))
        c.plant(0x06087E78, be(amount)); c.plant(0x06087E94, be(0, 2)); c.plant(0x06087EB0, be(10, 2))
        c.plant(0x06087E8A, be(sid, 2)); c.plant(0x06087EB4, be(sid, 2))
        c.stub(0x06085D00, [0]); c.stub(0x060142E8, [0])
        ro, rh = c.run(0x0608443C if kind == 0 else 0x06083590, ())
        n = lambda x: sum(1 for k in x[2] if k[0] == 0x06085D00)
        print(f'[{"spell hit" if kind == 0 else "special"} {sid} {lab}] freeze calls off {n(ro)} -> on {n(rh)}')


def _x007_unit(c, uid, side, cell=(5, 5), obj=None):
    """a unit's record (side +0x97, cell +0x7C/+0x7E) and object (at the cell's centre) planted for X007: the record getter stubbed to
    return the record, the object table 0x0605DCD0 pointing at the object; returns (record, object)"""
    r = SCR + 0x2000 + 0x100 * (uid & 0xF)
    o = obj or SCR + 0x3000 + 0x100 * (uid & 0xF)
    c.plant(r + 0x97, bytes([side])); c.plant(r + 0x7C, bytes([cell[0]])); c.plant(r + 0x7E, bytes([cell[1]]))
    c.plant(0x0605DCD0 + 4 * uid, be(o))
    c.plant(o + 12, be(cell[0] * 0x200000 + 0x100000)); c.plant(o + 20, be(cell[1] * 0x200000 + 0x100000)); c.plant(o + 93, bytes([1]))
    return r, o


def enemy_speed():
    """OPT_ENEMY_MOVE_SPEED (15 Nov 2026), X007: x007_ai_turn's speed and acceleration stores for the unit's side, then x007_unit_walk_path.
    Builds under TMP: off, ems2 ... ems5 (build_modules.py --opt ENEMY_MOVE_SPEED=N X007; N 2 = 1.5x .. 5 = Instant). Build-time only since 30 Nov 2026 (round 62 follow-up). Each value against off, for a unit of side 1 (an enemy), 5
    (an enemy), 3 (a guest) and 0 (the player's own); the walk: calls to the object move and wait, and the object after an Instant walk"""
    sides = ((1, 'enemy side 1'), (5, 'enemy side 5'), (3, 'guest, side 3'), (0, 'player'))
    for n in (2, 3, 4, 5):
        os.environ['FIX_OFF'], os.environ['FIX_ON'] = 'off', f'ems{n}'
        for side, lab in sides:
            c = Case('X007', 0x06054500)
            r, o = _x007_unit(c, 0x80, side)
            c.stub(0x0602A084, [r])
            for a in (0x06070048, 0x06043D48, 0x0602A09C, 0x0602A0A8, 0x06070108, 0x0603C948, 0x0607000C, 0x06057284, 0x060597F8, 0x060572EC):
                c.stub(a, [0])
            seen = []
            def walk(cpu, seen=seen, o=o): seen.append((cpu.rl(o + 52), cpu.rl(o + 56)))
            c.R.c.stubs[0x06059820] = walk
            c.run(0x06058528, (0x80, SCR + 0x4000))
            hx = lambda v: f'{v[0]:#x}/{v[1]:#x}'
            print(f'[ai_turn ENEMY_MOVE_SPEED={n}, {lab}] speed/accel at the walk: off {hx(seen[0])}, on {hx(seen[1])}')
        # the walk itself: a path of three cells (5,5) -> (6,5) -> (6,6) -> (6,7), then end
        for side, lab in ((1, 'enemy'), (3, 'guest'), (0, 'player')):
            c = Case('X007', 0x06054500)
            r, o = _x007_unit(c, 0x80, side)
            c.stub(0x0602A084, [r])
            for a in (0x060567EC, 0x06056898, 0x0603C930, 0x0603C9F0):
                c.stub(a, [0])
            path = SCR + 0x4000
            for i, v in enumerate((6, 5, 6, 6, 6, 7, -1)): c.plant(path + 2 * i, be(v, 2))
            ro, rh = c.run(0x06059820, (0x80, path))
            ncalls = lambda x, a: sum(1 for k in x[2] if k[0] == a)
            fin = lambda x: ('cell', (x[1][0].get(r + 0x7C), x[1][0].get(r + 0x7E)),
                             'obj x,z', tuple(hex(word(x[1][0], o + k) or 0) for k in (12, 20)), 'face', hex(word(x[1][0], o + 8) >> 16 if word(x[1][0], o + 8) is not None else 0),
                             'vel', tuple(hex(word(x[1][0], o + k) or 0) for k in (40, 48)), 'target', tuple(hex(word(x[1][0], o + k) or 0) for k in (60, 68)))
            same = ro[1] == rh[1] and [k[0] for k in ro[2]] == [k[0] for k in rh[2]]      # the memory written and the calls' targets (the
            print(f'[walk ENEMY_MOVE_SPEED={n}, {lab}] ' + ('SAME as off' if same else 'differs') +      # stubs' leftover registers aside)
                  f'; move_to calls off {ncalls(ro, 0x0603C930)} on {ncalls(rh, 0x0603C930)}, wait_move off {ncalls(ro, 0x0603C9F0)} on {ncalls(rh, 0x0603C9F0)}')
            if n == 5: print('    on after the walk:', fin(rh))


def fast_cursor():
    """OPT_FAST_AUTO_CURSOR (15 Nov 2026), X007 x007_target_pick (0x06058804) in the AI's mode (1): the marker's speed and acceleration, and the
    frame waits (the pause per candidate 10 -> 5). Builds under TMP: off, fac (--opt FAST_AUTO_CURSOR). Three candidates, the chosen the third.
    The player's own cursor (mode without bit 0) is outside the switch's test"""
    os.environ['FIX_OFF'], os.environ['FIX_ON'] = 'off', 'fac'
    for mode, lab in ((1, 'AI mode'),):
        c = Case('X007', 0x06054500)
        r, o = _x007_unit(c, 0x80, 1)
        _x007_unit(c, 1, 0); _x007_unit(c, 2, 0); _x007_unit(c, 3, 0)
        g = SCR + 0x3800
        c.plant(g + 12, be(0)); c.plant(g + 16, be(0)); c.plant(g + 20, be(0))
        act = SCR + 0x4000
        c.plant(act, be(0, 2)); c.plant(act + 8, be(3, 2))                 # a weapon attack; the AI chose unit 3 (act[4])
        def ids(cpu):
            for i, v in enumerate((1, 2, 3)): cpu.ww(cpu.r[6] + 2 * i, v)
            cpu.r[0] = 3
        c.R.c.stubs[0x06059614] = ids
        c.stub(0x0602A084, [r]); c.stub(0x06055558, [g])
        for a in (0x0603C930, 0x0603C9F0, 0x060680F0, 0x06055D44, 0x06058764, 0x06059998, 0x06059704, 0x0608003C, 0x06055C74, 0x060680E4,
                  0x0603C93C, 0x0600A6F0, 0x06011560, 0x06013F10):
            c.stub(a, [0])
        ro, rh = c.run(0x06058804, (0x80, act, mode, 0))
        waits = lambda x: [k[1][0] for k in x[2] if k[0] == 0x060111C0]
        print(f'[target pick, {lab}] marker speed/accel off {word(ro[1][0], g + 52):#x}/{word(ro[1][0], g + 56):#x} on {word(rh[1][0], g + 52):#x}/{word(rh[1][0], g + 56):#x}; '
              f'result off {ro[0]} on {rh[0]}\n    frame waits off {waits(ro)}\n    frame waits on  {waits(rh)}')


def acid_breath():
    """OPT_FIX_ACID_BREATH_ELEMENT (15 Nov 2026): X002's spell table byte (spell 0x24 row +2) off against on (builds under TMP: off, acid), then
    X013's x013_spell_hit with that table in place: frozen feet (+0xA9) thawed by spell 36 with FIRE_THAW (builds fton from the fixbatch
    set: FIRE_THAW alone) on both sides of the table. The X013 module is the same; only the table differs"""
    off = open(f'{TMP}/off/X002.BIN', 'rb').read(); on = open(f'{TMP}/acid/X002.BIN', 'rb').read()
    at = 0x0602F16C - 0x0602A000 + 20 * 36 + 2
    print(f'[acid breath] spell 36 row +2 (element): off {off[at]} on {on[at]}; bytes differing in X002: {sum(1 for a, b in zip(off, on) if a != b)}; '
          f'row off {off[at - 2:at - 2 + 20].hex()}, on {on[at - 2:at - 2 + 20].hex()}')
    os.environ['FIX_OFF'], os.environ['FIX_ON'] = 'fton', 'fton'
    for lab, x2 in (('original table', off), ('Acid Breath Dark', on)):
        c = Case('X013', 0x06080000)
        c.R.loads.append((0x0602A000, x2))
        rr = rec(c, 0)
        buf, snap = SCR + 0x1000, SCR + 0x1400
        c.plant(rr + 0xA9, bytes([3])); c.plant(rr + 0x9A, bytes([0]))
        c.plant(snap, be(0, 2) + be(50, 2) + bytes(20)); c.plant(0x06086A0C, be(snap))
        c.plant(0x06087E98, be(0)); c.plant(0x06087E74, be(buf))
        c.plant(0x06087E78, be(10)); c.plant(0x06087E94, be(0, 2)); c.plant(0x06087EB0, be(10, 2))
        c.plant(0x06087E8A, be(36, 2)); c.plant(0x06087EB4, be(36, 2))
        c.plant(rr + 0x7C, bytes([1])); c.plant(rr + 0x7D, bytes([1])); c.plant(rr + 0x51, bytes([1])); c.plant(rr + 0x78, bytes([40]))
        c.stub(0x06085D00, [0])
        ro, rh = c.run(0x0608443C, ())
        got = lambda x: (x[1][0].get(rr + 0xA9, 3), [hex((x[1][0].get(buf + 2 * k, 0) << 8) | x[1][0].get(buf + 2 * k + 1, 0)) for k in range(40)
                                                      if (buf + 2 * k) in x[1][0]].count('0x904'))
        print(f'[Fire Thaw on spell 36 Acid Breath, {lab}] frozen feet after: {got(rh)[0]} (3 = still frozen), thaw message x{got(rh)[1]}')


def parts_pool():
    """OPT_FIX_PARTS_POOL (15 Nov 2026): x014_item_add (0x06098A24) and X044's copy (0x0607CA74) with the 146-record pool full (every
    record's number not 0xFF), then free. Off: stores through the null record (a write at address 8) and clears the part's list head
    (+12); on: returns 0, nothing written, head kept. A free pool: the same both ways (builds under TMP: off, on; FIX_OFF/FIX_ON)"""
    for mod, base, ia, pool, dbg in (('X014', 0x06088000, 0x06098A24, 0x0609A558, 0x060142E8), ('X044', 0x06078000, 0x0607CA74, 0x0607DE5C, 0x060142E8)):
        for lab, full in (('pool full', True), ('pool free', False)):
            c = Case(mod, base)
            c.plant(pool, be(SCR + 0x2000))
            for i in range(146): c.plant(SCR + 0x2000 + i * 56, bytes([0x10 if full else 0xFF]))
            part = SCR + 0x1000
            c.plant(part + 12, be(0x0600AAAA))
            c.stub(dbg, [0])
            ro, rh = c.run(ia, (part, SCR + 0x1800, 5))
            head = lambda r: word(r[1][0], part + 12)           # None: not written, the planted value stays
            wr = lambda r: sorted(hex(a) for a in r[1][0] if a < 0x100) + [hex(x[0]) for x in r[1][1] if x[0] < 0x100]
            print(f'[{mod} item_add, {lab}] ' + ('SAME' if F.same(ro, rh) else 'DIFFERENT') +
                  f' | result off {ro[0]} on {rh[0]}; part +12 after (planted 0x600aaaa): '
                  f'off {head(ro) if head(ro) is None else hex(head(ro))} on {head(rh) if head(rh) is None else hex(head(rh))} | writes to low addresses: off {wr(ro)} on {wr(rh)}')

    # x014_parts_parse / x044_parts_parse (0x060946D4 / 0x06078AB0) under a null parent (its part could not be made): a 0xFD node
    # read parent+4 and wrote the new part through it (address 4); the stream FD FE FE, part_new stubbed
    for mod, base, fn, pnew, rd in (('X014', 0x06088000, 0x060946D4, 0x060986E8, 0x0609CF88), ('X044', 0x06078000, 0x06078AB0, 0x0607C738, 0x0607ED20)):
        c = Case(mod, base)
        c.plant(SCR + 0x3000, bytes([0xFD, 0xFE, 0xFE])); c.plant(rd, be(SCR + 0x3000))
        c.stub(pnew, [SCR + 0x2800])
        ro, rh = c.run(fn, (0,))
        wr = lambda r: sorted(hex(a) for a in r[1][0] if a < 0x100)
        print(f'[{mod} parts_parse, null parent, node 0xFD] writes to low addresses: off {wr(ro)} on {wr(rh)}; stream read pointer after: '
              f'off {word(ro[1][0], rd):#x} on {word(rh[1][0], rd):#x}')


def pcm_return():
    """OPT_FIX_PCM_RETURN (15 Nov 2026): X039's pcm_service (0x060C35CC) with the work area start (0x060C7EA4) then size (0x060C7EA8) zero:
    the error exits 0x702 / 0x703 (pcm_error stubbed). Off returns an unset stack slot, on the code. Builds under TMP: off, on"""
    for lab, a, b, want in (('no area start', 0, 0x1000, 0x702), ('no area size', 0x06200000, 0, 0x703)):
        c = Case('X039', 0x060C0100)
        c.plant(0x060C7EA4, be(a)); c.plant(0x060C7EA8, be(b))
        c.stub(0x060C25B4, [0])
        ro, rh = c.run(0x060C35CC, (SCR,))
        print(f'[pcm_service, {lab}] result off {ro[0]} on {rh[0]} (want {hex(want)}); '
              f'calls off {[hex(x[0]) for x in ro[2]]} on {[hex(x[0]) for x in rh[2]]}')



# ---- the core-fixes branch (1 Dec 2026): FIX_PD_YASHA_RULE, DIFFICULTY_ALWAYS, FIX_GAROSH_GROWTH, RESERVES_IN_SHOPS, PD_FRIENDSHIP_RATES ----
# builds under TMP: b/off (X013 X018 X031 X033), b/on (X018 X031 X033 with DIFFICULTY_ALWAYS,FIX_GAROSH_GROWTH), b/bank_off and b/bank_on (X013 with
# SCENARIO_BANKS, the second with FIX_PD_YASHA_RULE; HYBRID_EXTRA_CFLAGS=-I Work/banks/layer), b/fr_on (X013 with PD_FRIENDSHIP_RATES, decomp/include/
# friendship_gen.h in place), scn_off / scn_on (scenes.py --disc S1 build X1RINOIN.BIN, SCENES_PACK=1, the second with -DOPT_RESERVES_IN_SHOPS=1)
# (Work/tmp/corefix/run/mkbuilds.py makes the b/ ones); then Work/tmp/corefix/run/cases.py runs the five cases below.
BANKB = 0x06025F04 + 1                                     # bank_campaign.bank (Work/banks/layer/banks_map.h)


def _dirs(off, on):
    os.environ['FIX_OFF'], os.environ['FIX_ON'] = off, on


def yasha():
    """FIX_PD_YASHA_RULE: x013_snapshot (export 0, 0x06080000) with a monster record of class 185 (+0x78; the PD's Yasha 0xB9, S3's Fortress Gate), plus one
    of class 145 (a boss the rule is kept for), in S3's bank (0) and the PD's (3): the barrier byte (+0x9A) after. Off: b/off (X013 of the plain build:
    no bank test); on: b/img_on, the X013.BIN of a Definitive image built with the switch (the bank test needs SCENARIO_BANKS, which only the relinked
    modules of the scenario builds fit), BANKB (env CFX_BANKB, default bank_campaign.bank of Work/banks/layer's banks_map.h)"""
    _dirs('b/off', 'b/img_on')
    bankb = int(os.environ.get('CFX_BANKB', hex(BANKB)), 0)
    for bank in (0, 3):
        c = Case('X013', 0x06080000)
        r = {i: rec(c, i) for i in (0x80, 0x85)}
        c.plant(r[0x80] + 0x78, bytes([185])); c.plant(r[0x80] + 0x9A, bytes([0x01]))
        c.plant(r[0x85] + 0x78, bytes([145])); c.plant(r[0x85] + 0x9A, bytes([0x01]))
        c.plant(0x06087E98, be(0xFFFFFFFF)); c.plant(bankb, bytes([bank]))
        ro, rh = c.run(0x06080000, ())
        g = lambda x, i: x[1][0].get(r[i] + 0x9A, 'kept')
        h = lambda v: v if isinstance(v, str) else hex(v)
        print(f'[yasha rule, bank {bank} ({"S3" if bank == 0 else "PD"})] class 185 (0x80): barrier off {h(g(ro, 0x80))}, on {h(g(rh, 0x80))}; '
              f'class 145 (0x85): off {h(g(ro, 0x85))}, on {h(g(rh, 0x85))}')


def difficulty_always():
    """DIFFICULTY_ALWAYS: x018_options (0x060895C8), the pad scripted (down x12, right x2, B), game byte 0x060214D1 clear (no COMPLETE save) and set:
    the two difficulty flags after (0x11C, 0x11D) and the function's result (the sound test asked for)"""
    _dirs('b/off', 'b/on')
    PADP, FLAGS_ = 0x060214AE, 0x06030FA0
    bit = lambda f: (FLAGS_ + (f >> 3), 1 << (f & 7))
    for plus in (0, 1):
        c = Case('X018', 0x06088000)
        R = c.R
        for a in (0x0600E59C, 0x06010C64, 0x06010D14, 0x060111C0, 0x060120D8, 0x060124DC, 0x060128E8, 0x06012FF8, 0x060139F8, 0x06013A80,
                  0x0601706C, 0x06036830, 0x06036848, 0x06036860, 0x06036884, 0x060368C0, 0x060368D8, 0x060368E4, 0x060368FC, 0x06036920,
                  0x0603692C, 0x0603698C, 0x060369EC):
            c.stub(a, [0])
        for a, v in ((0x06036818, SCR + 0x2000), (0x06036980, SCR + 0x2100), (0x06013C38, SCR + 0x2200), (0x06036878, SCR + 0x2300)):
            c.stub(a, [v])
        c.plant(SCR + 0x2000, bytes(0x400)); c.plant(0x060214D1, bytes([plus])); c.plant(0x060214AC, be(0, 2))
        fa, fb = bit(0x11C), bit(0x11D)
        R.restore(); cur = {fa[0]: R.c.rb(fa[0]), fb[0]: R.c.rb(fb[0])}
        c.plant(fa[0], bytes([cur[fa[0]] & ~fa[1]])); c.plant(fb[0], bytes([cur[fb[0]] & ~fb[1]]))
        script = [0] + [0x2000] * 12 + [0x8000] * 2 + [0x0100]
        n = [0]

        def tick(cpu):
            v = script[min(n[0], len(script) - 1)]; n[0] += 1
            cpu.ww(PADP, v)
        res = []
        for lab, mod, ovl in (('off', c.off, c.ovl_off), ('on', c.on, c.ovl_on)):
            n[0] = 0
            R.extra = ovl
            R.c.stubs[0x06011560] = tick
            r = R.run(mod, 0x060895C8, ())
            m = r[1][0]
            res.append(f'{lab}: flags 0x11C {int(bool(m.get(fa[0], 0) & fa[1]))} 0x11D {int(bool(m.get(fb[0], 0) & fb[1]))}, result {r[0]}')
        print(f'[difficulty always, 0x060214D1 = {plus} (a COMPLETE save {"in storage" if plus else "not in storage"})] ' + '; '.join(res))


def garosh():
    """FIX_GAROSH_GROWTH: the bytes that differ between the builds (X033, X031), and x033_growth_promoted (0x0607871C) / x031_growth_promoted
    (0x0604CEE0) for Garosh's class row (0x24 / 0x4C) at level 25 (his HP between its level-20 and level-30 values), the random draws stubbed to 0"""
    _dirs('b/off', 'b/on')
    for mod, base, fn, row in (('X033', 0x06078000, 0x0607871C, 0x0607C95D), ('X031', 0x0604C800, 0x0604CEE0, 0x06051121)):
        c = Case(mod, base)
        dif = [(base + i, a, b) for i, (a, b) in enumerate(zip(c.off, c.on)) if a != b]
        print(f'[garosh {mod}] bytes differing off/on: {[(hex(a), hex(x), hex(y)) for a, x, y in dif]}; row at {row:08X}: '
              f'{c.off[row - base]:#x} {c.off[row - base + 1]:#x} (character, class), HP curve off {list(c.off[row - base + 2:row - base + 10])}, on {list(c.on[row - base + 2:row - base + 10])}')
        c.stub(0x060137BC, [0])
        for lv in (19, 25, 30):
            ro, rh = c.run(fn, (lv, 100, row + 2, 999))
            print(f'    level {lv}: gain off {ro[0]}, on {rh[0]}')


def reserves():
    """RESERVES_IN_SHOPS: S1's shop and blacksmith window start (X1RINOIN 0x06060DAC, the library function in X1MY_BAR / X1MY_RM / X1MY_RM2 / X1RINOIN /
    X1SHOP_T), game flag 0x22E clear: the mode the force list is asked for; then X002's list (export 20, 0x0602A9AC) in a state with one active and one
    benched character of the group, for that mode"""
    _dirs('scn_off', 'scn_on')
    c = Case('X1RINOIN', 0x0605E000)
    c.stub(0x0602A090, [0]); c.stub(0x06088048, [0]); c.stub(0x02431270, [2]); c.stub(0x060700F0, [0])
    ro, rh = c.run(0x06060DAC, (1,))
    force = lambda x: [cl for cl in x[2] if cl[0] == 0x02431270]
    mo, mh = force(ro)[0][1][0], force(rh)[0][1][0]
    print(f'[reserves in shops, S1 shop window start, flag 0x22E clear] force list called with mode off {mo}, on {mh}')
    R = c.R                                                   # the state's X002 (resident) lists the force
    for mode in (mo, mh):
        R.restore()
        gs = R.c.rl(0x0602A054)
        R.c.wb(gs + 0x101, 1); R.c.wb(gs + 0x102, 1)
        for i in range(0, 60): R.c.wb(0x06030FA0 + (i >> 1), 0)
        R.c.wb(0x06030FA0 + 0, 0x91)                         # character 0: group 1, active (low nibble 1); character 1: group 1, reserve (high nibble 9)
        n = R.c.call(0x0602A9AC, mode, SCR + 0x3000) & 0xFFFFFFFF
        ids = [R.c.rw(SCR + 0x3000 + 2 * k) for k in range(n)]
        print(f'    X002 export 20 mode {mode}: {n} characters {ids} (character 1 is in the reserve)')


def friendship():
    """PD_FRIENDSHIP_RATES: x013_pair_rate (0x06085FDC) for a pair the PD raises, one it lowers and one it leaves (the merged table, Work/data/merged/
    friendship_pairs.csv: rate S3's, rate@PD the PD's); the table byte count and bytes that differ between the builds"""
    import csv
    _dirs('b/off', 'b/fr_on')
    rows = list(csv.DictReader(open(W + '/data/merged/friendship_pairs.csv')))
    pick = {}
    for r in rows:
        s3 = int(r['rate']); pd = s3 if r['rate@PD'] == 'same' else int(r['rate@PD'])
        k = 'rises' if pd > s3 else 'falls' if pd < s3 else 'same'
        pick.setdefault(k, (int(r['a'], 16), int(r['b'], 16), s3, pd))
    c = Case('X013', 0x06080000)
    dif = sum(1 for a, b in zip(c.off, c.on) if a != b)
    print(f'[friendship rates] bytes differing in X013 off/on: {dif} (the table is 1,770 bytes; 196 pairs rise)')
    for k in ('rises', 'falls', 'same'):
        a, b, s3, pd = pick[k]
        ro, rh = c.run(0x06085FDC, (a, b))
        print(f'    pair {a:#x},{b:#x} (S3 {s3}, PD {pd}, {k}): x013_pair_rate off {ro[0]}, on {rh[0]}')

def pd_specials():
    """PD_SPECIALS (2 Dec 2026; SYNTHETIC records, X013 only): off against on (builds b/off and b/on of `build_modules.py --opt PD_SPECIALS X013`).
    x013_in_list (0x06082608) for 0xFE on the antimagic list 0x060871AC and 0xFF on the slow list 0x06087160 (and each on the other list, and
    an old member as controls); x013_specials (0x060839D4, the candidate list of the attack, mask 1, and the counter, mask 2) for a monster
    record (unit 0x80) with four 0xFE, one with four 0xFF, one with Critical Hit (1) as a control; the bytes that differ between the modules"""
    _dirs('b/off', 'b/on')
    c = Case('X013', 0x06080000)
    dif = [(0x06080000 + i, a, b) for i, (a, b) in enumerate(zip(c.off, c.on)) if a != b]
    print('[pd_specials] bytes differing in X013 off/on: %d %s' % (len(dif), [(hex(a), x, y) for a, x, y in dif]))
    for lab, sid, lst in (('0xFE on antimagic', 0xFE, 0x060871AC), ('0xFF on slow', 0xFF, 0x06087160), ('0xFE on slow', 0xFE, 0x06087160),
                          ('0xFF on antimagic', 0xFF, 0x060871AC), ('0x8B on antimagic (control)', 0x8B, 0x060871AC), ('0xF3 on slow (control)', 0xF3, 0x06087160)):
        ro, rh = c.run(0x06082608, (sid, lst))
        print(f'    x013_in_list({lab}): off {ro[0]}, on {rh[0]}')
    for lab, sp in (('4 x 0xFE (Cursed Siren)', 0xFE), ('4 x 0xFF (Dazzle Curse)', 0xFF), ('4 x 1 (control)', 1)):
        for mask, mn in ((1, 'attack'), (2, 'counter')):
            c = Case('X013', 0x06080000)
            r = rec(c, 0x80)
            c.plant(r + 0x38, bytes([sp] * 4)); c.plant(r + 0xAE, bytes([0]))
            out = SCR + 0x400
            ro, rh = c.run(0x060839D4, (0x80, mask, out))
            ids = lambda x, n: [hex(word(x[1][0], out + 4 * k)) if word(x[1][0], out + 4 * k) is not None else '-' for k in range(n)]
            print(f'    x013_specials(unit 0x80, {lab}, {mn} mask {mask}): off returns {ro[0][1]} {ids(ro, ro[0][1])}, on returns {rh[0][1]} {ids(rh, rh[0][1])}')

CASES = {
    'parts_pool': parts_pool, 'pcm_return': pcm_return,
    'enemy_speed': enemy_speed, 'fast_cursor': fast_cursor, 'acid_breath': acid_breath,
    'fire_thaw': fire_thaw, 'snow_freeze': snow_freeze,
    'healer': healer, 'music': music, 'difficulty': difficulty, 'counter_ko': counter_ko, 'counter_receive': counter_receive,
    'counter_gift': counter_gift,
    'texture': texture, 'horizon': horizon, 'equip': equip, 'task': task, 'quads': quads,
    'cursor8': lambda: cursor('X008', 0x06054500, 0x0605A1F0, 0x0605CBE0, 0x0605A2FC),
    'cursor23': lambda: cursor('X023', 0x06078000, 0x06078AB0, 0x0607E340, 0x06078BBC),
    'cursor24': lambda: cursor('X024', 0x0028C000, 0x0028C32C, 0x0028E3B0, 0x0028C438),
    'cursor27': lambda: cursor('X027', 0x06078000, 0x06078A98, 0x0607E200, 0x06078BA4),
    'poison': poison, 'snapshot': snapshot, 'guests': dead_guests,
    'queue': battle_start_queue, 'hud': hud_face,
    'outline': outline, 'sprite': sprite_unload, 'sprite1': sprite_one, 'tint': tint, 'voice': voice, 'teleport': teleports, 'save': save_list,
    'save_dir': save_dir, 'save_dir_pd': lambda: save_dir(True),
    'yasha': yasha, 'difficulty_always': difficulty_always, 'garosh': garosh, 'reserves': reserves, 'friendship': friendship, 'pd_specials': pd_specials,
}
if __name__ == '__main__':
    for k in (sys.argv[1:] or CASES):
        CASES[k]()
