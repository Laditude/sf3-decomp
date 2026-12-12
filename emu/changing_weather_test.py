"""CHANGING_WEATHER (4 Dec 2026, branch changing-weather; weather.h, catalog tweaks/graphics/changing-weather.json): sh2emu, funcdiff's
Runner on the real battle state (Work/states 'GS-9203_V1.001 b10.state5'), the switch-off build against the switch-on build. The weather
byte (event flag byte 0x3E = 0x06030FA0 + 0x3E) is POKED to each value: SYNTHETIC (the game's own roll is case 4).
Two packed builds under TMP (X002 X006 X013 X014 X039):
    python -I tools/decomp/build_modules.py --pack --pack-keep --out $TMP/cw/off X002 X006 X013 X014 X039
    python -I tools/decomp/build_modules.py --pack --pack-keep --opt CHANGING_WEATHER --out $TMP/cw/on X002 X006 X013 X014 X039
    FIX_OFF=cw/off FIX_ON=cw/on python -I emu/changing_weather_test.py
Cases:
 1. X014 x014_scenery_init (0x060901BC) on a map with a sky and no snowfall: weather 0 and the indoor values 4-7: the on build writes
    what the off build writes; rain / storm / snow: every colour of ramps 1 and 15 is the off colour times the weather's factors
    (1.15, red / green / blue, each channel held to 31) and nothing else differs but the snowfall byte 0x0609D11A (1 in snow only)
 2. X013 x013_power_2 (0x06081CB4, the spell power: resistance only): a target with chosen resistances; the on build's power is
    (100 - clamp(resistance + the weather's change)) x base / 100, the off build's the unchanged one
 3. X013 x013_special_damage (0x060829F0) for the fixed-damage specials of elements 1, 2, 3: the same, relative to the off build
 4. X039 x039_weather (0x060C6204; X002's until 12 Dec 2026): a battle ended, with the random number 0-9 stubbed: 0-6 clear, 7 rain, 8 storm, 9 snow in the low two bits,
    bit 2 kept; mode 1 with indoor and outdoor battle ids (game state +0x18; the project's list data/first_person_indoor.csv): bit 2 set / cleared, the
    weather bits kept"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
from fixbatch_test import Case, F, rec, be, SCR              # noqa: E402
import battle_tints_test as T                                # noqa: E402

WXB = 0x06030FA0 + 0x3E
FACT = {1: (0x6000, 0x6A00, 0x7800), 2: (0x4000, 0x4800, 0x5800), 3: (0x8800, 0x8C00, 0x9400)}


def dres(w, e):
    return {1: {1: 15, 2: -10, 3: -10}, 2: {1: -15, 2: -15}}.get(w & 7 if w < 4 else 0, {}).get(e, 0)


def tint(w, x):
    f = FACT[w]
    ch = lambda v, k: min(31, v * k >> 15)
    return (x & 0x8000) | ch((x >> 10) & 31, f[2]) << 10 | ch((x >> 5) & 31, f[1]) << 5 | ch(x & 31, f[0])


def run_on(c, fn, args):
    """the switch-on build only (the off build has no function at that address)"""
    c.R.extra = c.ovl_on
    return c.R.run(c.on, fn, args)


def case1():
    bad = 0
    for w in (0, 4, 5, 6, 7, 1, 2, 3):
        c = Case('X014', 0x06088000)
        gs = c.R.c.rl(0x0602A054)
        c.plant(gs + 0x1A, (0x19D).to_bytes(2, 'big'))          # a map with a sky (no snowfall of its own)
        c.plant(gs + 0x18, (5).to_bytes(2, 'big'))
        c.plant(WXB, bytes([w]))
        c.R.steps = 20_000_000
        ro, rh = c.run(0x060901BC, (0x19D,))
        wo, wn = T.words(ro, c), T.words(rh, c)
        mo, mh = ro[1][0], rh[1][0]
        diff = {a for a in set(mo) | set(mh) if mo.get(a) != mh.get(a)}
        snow = (mo.get(0x0609D11A), mh.get(0x0609D11A))
        if w < 4 and w:
            want = {k: [tint(w, x) for x in wo[k]] for k in wo}
            ok = wn == want and wn != wo and snow == (0, 1 if w == 3 else 0)
            other = diff - {0x0609D11A}
            if w != 3:      # (in snow x014_particles_init also starts the 64 flakes: the particle array is written)
                ok = ok and all(any(abs(a - (c.R.c.rl(0x0609A91C + 4 * k))) < 64 for k in (1, 15)) for a in other)
            print(f'[X014 weather {w}] ramp 1 off {[hex(x) for x in wo[1][:4]]} -> on {[hex(x) for x in wn[1][:4]]}; ramp 15 off '
                  f'{[hex(x) for x in wo[15][:4]]} -> on {[hex(x) for x in wn[15][:4]]}; snowfall byte off/on {snow}: {"ok" if ok else "WRONG"}')
        else:
            ok = F.same(ro, rh, True)
            print(f'[X014 weather {w}{" (no weather here)" if w >= 4 else " (clear)"}] on build writes what the off build writes: {"SAME" if ok else "DIFFERENT " + F.detail(ro, rh, True)}')
        bad += not ok
    return bad


def spells(c):
    """{element: (spell id, level, base power)} of the first spell rows of elements 1-4 with a power at level 0"""
    out = {}
    for sid in range(0, 140):
        p = c.R.c.call(0x0602A1D4, sid) & 0xFFFFFFFF
        e, v = c.R.c.rb(p + 2), c.R.c.rb(p + 7)
        if e in (1, 2, 3, 4) and v and e not in out:
            out[e] = (sid, 0, v)
    return out


def case2():
    bad = 0
    res = {1: 20, 2: -30, 3: 90, 4: 0}                      # the target's own resistance to fire, ice, spark, wind
    for w in (0, 4, 1, 2, 3):
        for e in (1, 2, 3, 4):
            c = Case('X013', 0x06080000)
            r = rec(c, 0)
            sp = spells(c)
            c.plant(r + 0x8D + e, bytes([res[e] & 255]))
            sid, lv, v = sp[e]
            c.plant(WXB, bytes([w]))
            ro, rh = c.run(0x06081CB4, (sid, lv, 0, 0))
            po, pn = ro[0][1], rh[0][1]
            r0 = res[e]
            want_o = (100 - max(-100, min(100, r0))) * v // 100
            want_n = (100 - max(-100, min(100, r0 + dres(w, e)))) * v // 100
            ok = (po & 0xFFFF) == want_o and (pn & 0xFFFF) == want_n
            bad += not ok
            print(f'[x013_power_2 weather {w}, element {e}, spell {sid} base {v}, resist {r0}] off {po} (want {want_o}), on {pn} (want {want_n}): {"ok" if ok else "WRONG"}')
    return bad


def case3():
    bad = 0
    c0 = Case('X013', 0x06080000)
    r = rec(c0, 0)
    rows = []
    for sid in range(0, 255):
        t = [c0.R.c.rb(0x06086D18 + sid * 4 + k) for k in range(4)]
        if t[1] == 100 and t[2] in (1, 2, 3) and t[3] and not any(s[2] == t[2] for s in rows):
            rows.append((sid, t[3], t[2]))
    for w in (0, 4, 1, 2, 3):
        for sid, hi, e in [(a, b, c_) for a, b, c_ in rows]:
            c = Case('X013', 0x06080000)
            r = rec(c, 0)
            c.plant(r + 0x8D + e, bytes([(-5) & 255]))
            c.plant(WXB, bytes([w]))
            c.plant(0x06087E98, be(0)); c.plant(0x06087EB4, be(sid, 2))
            ro, rh = c.run(0x060829F0, (0,))
            sup = c.R.c.call(0x060863E4, 0, 11) if False else 0
            po, pn = ro[0][1] & 0xFFFF, rh[0][1] & 0xFFFF
            so, sn = (po - 0x10000 if po > 0x7FFF else po), (pn - 0x10000 if pn > 0x7FFF else pn)
            r_off = -5                                           # the target's resistance, plus its support type 11 (0 for unit 0 here, checked below)
            want = (100 - max(-100, min(100, r_off + dres(w, e)))) * hi // 100 - (100 - max(-100, min(100, r_off))) * hi // 100
            ok = (sn - so) == want
            bad += not ok
            print(f'[x013_special_damage weather {w}, special {sid} element {e} base {hi}] off {so} on {sn} (on - off {sn - so}, want {want}): {"ok" if ok else "WRONG"}')
    return bad


def case4():
    bad = 0
    for n in range(10):
        c = Case('X039', 0x060C0100)
        c.plant(WXB, bytes([4]))
        c.stub(0x060137BC, [n])
        gs = c.R.c.rl(0x0602A054)
        c.plant(0x060B0004, be(1, 2))           # the scene that ended: a battle; the next one's row: none
        c.plant(c.R.c.rl(0x06030260) + int.from_bytes(bytes(c.R.c.rb(gs + 16 + k) for k in (0, 1)), 'big', signed=True) * 16 + 4, be(0, 2))
        rh = run_on(c, 0x060C6204, (0x060B0000,))
        got = rh[1][0].get(WXB)
        want = 4 | (0 if n < 7 else n - 6)
        ok = got == want
        bad += not ok
        if n in (0, 6, 7, 8, 9): print(f'[x039_weather, a battle ended, random {n}, byte before 0x04] byte after {got:#04x} (want {want:#04x}): {"ok" if ok else "WRONG"}')
    for battle, lab in ((0x6E, 'S3 battle 0x6E, the Ruins of the Wise (indoor)'), (0x65, 'S3 battle 0x65 (outdoor)'), (0x1E, 'S1 battle 0x1E, an Ancient Shrine (indoor)'),
                        (0x30, 'S2 battle 0x30, the Waterfall Cave (indoor)'), (0x10, 'S1 battle 0x10 (outdoor)')):
        for before in (0, 3, 7):
            c = Case('X039', 0x060C0100)
            gs = c.R.c.rl(0x0602A054)
            c.plant(WXB, bytes([before]))
            c.plant(gs + 0x18, be(battle, 2))
            rh = run_on(c, 0x060C6204, (1,))
            got = rh[1][0].get(WXB)
            want = (before & 3) | (4 if battle in (0x6E, 0x1E, 0x30) else 0)
            ok = got == want
            bad += not ok
            if before == 3: print(f'[x039_weather 1, {lab}, byte before {before:#04x}] after {got:#04x} (want {want:#04x}): {"ok" if ok else "WRONG"}')
    return bad


def case5():
    """snow turns Snow Freeze's check on (X013 x013_spell_hit 0x0608443C, Freeze = spell 2, on PARIN 0x1A3 texture 4 = snow, bare ground
    texture 5): the freezing call 0x06085D00 (stubbed, counted) in the on build (CHANGING_WEATHER only, no SNOW_FREEZE), the weather poked
    to each value; the off build never calls it"""
    bad = 0
    for w, tex, want in ((0, 4, 0), (1, 4, 0), (2, 4, 0), (3, 4, 1), (3, 5, 0), (7, 4, 0)):
        c = Case('X013', 0x06080000)
        r = rec(c, 0)
        buf, snap, grid = SCR + 0x1000, SCR + 0x1400, SCR + 0x6000
        gs = c.R.c.rl(0x0602A054)
        c.plant(gs + 0x1A, be(0x1A3, 2)); c.plant(0x060489AC, be(grid))
        c.plant(grid + 2 * (1 * 4 + 1), be(tex, 2))
        c.plant(r + 0x7C, bytes([1])); c.plant(r + 0x7E, bytes([1])); c.plant(r + 0x51, bytes([1]))
        c.plant(r + 0xA9, bytes([0])); c.plant(r + 0x9A, bytes([0]))
        c.plant(snap, be(0, 2) + be(50, 2) + bytes(20)); c.plant(0x06086A0C, be(snap))
        c.plant(0x06087E98, be(0)); c.plant(0x06087E74, be(buf))
        c.plant(0x06087E78, be(10)); c.plant(0x06087E94, be(0, 2)); c.plant(0x06087EB0, be(10, 2))
        c.plant(0x06087E8A, be(2, 2)); c.plant(0x06087EB4, be(2, 2))
        c.plant(WXB, bytes([w]))
        c.stub(0x06085D00, [0]); c.stub(0x060142E8, [0])
        ro, rh = c.run(0x0608443C, ())
        n = lambda x: sum(1 for k in x[2] if k[0] == 0x06085D00)
        ok = n(ro) == 0 and n(rh) == want
        bad += not ok
        print(f'[x013_spell_hit, Freeze, weather {w}, texture {tex}] freeze calls off {n(ro)} on {n(rh)} (want {want}): {"ok" if ok else "WRONG"}')
    return bad


def case6():
    """x002_main (0x0602C7E4) end to end on the real battle state (scene 5 is a battle row), the on build: SCENE_RUN (X007's entry
    0x06054500) stubbed to end the battle (exit 7), then the loop's next round to end the game (9999), x002_warp (0x0602C6F8) stubbed to
    set the next scene, the random number stubbed, X003's and X032's exports and 1ST's fades, loads and waits stubbed. The weather byte
    seen when each scene starts (what the battle's readers would see) and at the end: after a battle into a scene with no battle row
    (row 43) the byte is rolled (random 8 -> storm), into another battle row (5) it is not, random 0 gives clear; the bit 2 is the
    battle's own mark (battle 82 = 0x52 is outdoor: clear)"""
    bad = 0
    for nxt, rnd, w0, want in ((43, 8, 1, 2), (5, 8, 1, 1), (43, 0, 3, 0), (43, 9, 0, 3), (43, 7, 0, 1)):
        c = Case('X002', 0x0602A000)
        cpu = c.R.c
        gs = cpu.rl(0x0602A054)
        c.plant(0x060C0100, open(os.path.join(os.environ['TMP'], os.environ.get('FIX_ON', 'fixon'), 'X039.BIN'), 'rb').read())     # x039_weather
        c.plant(WXB, bytes([w0]))
        seen, n = [], [0]
        def scene(cpu, seen=seen, n=n):
            seen.append((cpu.rw(gs + 16), cpu.rb(WXB)))
            n[0] += 1
            cpu.r[0] = 7 if n[0] == 1 else 9999
        def warp(cpu, nxt=nxt):
            cpu.ww(gs + 16, nxt); cpu.ww(gs + 18, 0); cpu.r[0] = nxt
        cpu.stubs[0x06054500] = scene
        cpu.stubs[0x0602C6F8] = warp
        for k in (0, 1, 14, 39, 41): c.stub(0x06036800 + 12 * k, [0])
        for k in (9, 11, 14, 17, 25, 27): c.stub(0x06088000 + 12 * k, [0])
        for a in (0x06011F7C, 0x0601293C, 0x06014260, 0x06014284, 0x06014090, 0x060150CC, 0x060150F0, 0x06011718, 0x06012510): c.stub(a, [0])
        c.stub(0x060137BC, [rnd])
        c.R.steps = 3_000_000
        rh = run_on(c, 0x0602C7E4, (0,))
        end = rh[1][0].get(WXB)
        ok = rh[0] == ('ret', 0) and seen[0] == (5, w0) and end == want and seen[-1][1] == want
        bad += not ok
        print(f'[x002_main, battle row 5 -> row {nxt}, random {rnd}, weather before {w0}] byte at the battle {seen[0][1]:#04x}, at the next scene {seen[-1][1]:#04x}, end {end:#04x} (want {want:#04x}): {"ok" if ok else "WRONG"}')
    return bad


def case7():
    """X006 x006_wx (0x06047B60), the battle map's light-ramp offsets (red, green, blue) x006_map_init adds to the header's tint: in a battle
    (GS +0x18 = 5) rain -3 -2 -1, storm -6 -5 -3, snow +2 +2 +3, clear and indoor (4-7) 0; in a room (GS +0x18 = 0) always 0"""
    bad = 0
    want = {1: (-3, -2, -1), 2: (-6, -5, -3), 3: (2, 2, 3), 0: (0, 0, 0), 5: (0, 0, 0)}
    for battle in (5, 0):
        for w, exp in want.items():
            got = []
            for ch in range(3):
                c = Case('X006', 0x06043D00)
                gs = c.R.c.rl(0x0602A054)
                c.plant(gs + 0x18, be(battle, 2)); c.plant(WXB, bytes([w]))
                rh = run_on(c, 0x06047B60, (ch,))
                v = rh[0][1] & 0xFFFFFFFF
                got.append(v - (1 << 32) if v >> 31 else v)
            e = exp if battle else (0, 0, 0)
            ok = tuple(got) == e
            bad += not ok
            print(f'[x006_wx battle id {battle}, weather {w}] {tuple(got)} (want {e}): {"ok" if ok else "WRONG"}')
    return bad


def main():
    bad = case1() + case2() + case3() + case4() + case5() + case6() + case7()
    print('PASS' if not bad else f'FAIL ({bad})')
    return bad


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
