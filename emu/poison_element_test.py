"""POISON_ELEMENT (6 Dec 2026, branch poison-element): SYNTHETIC runs of X013's spell damage through sh2emu (funcdiff's Runner, as
emu/changing_weather_test.py) on the real battle state Work/states 'GS-9203_V1.001 b10.state5'. Needs one packed build with the switch:
    python -I tools/decomp/build_modules.py --pack --pack-keep --opt POISON_ELEMENT --out D:/SF3Sync/tmp/psn1/pe X002 X013
    python -I emu/poison_element_test.py [--build D:/SF3Sync/tmp/psn1/pe] [--out REPORT.txt]
X013 is the build's (the switch changes no X013 code: its damage path reads element 7 as it is); X002's spell rows are the state's (the
disc's), with the switch's element bytes planted from the build's X002.BIN (offset = address - 0x0602A000) for the "on" runs.
SYNTHETIC: a monster (unit 0x80) given Poison resistance (record +0x94) 50 against 0, its Dark resistance (+0x93) 0, barrier 0, HP 999,
hit by Demon King (0x3F) and Acid Breath (0x24) level 1 from unit 0: x013_spell_damage (0x0608418C) with 1ST's random (0x060137BC) stubbed
to 0 (both rolls: the seed frozen, the damage equals the power). Expected: with the switch, the damage at 50 is half the damage at 0
((100 - 50) x power / 100); without it (the state's element bytes) +0x94 changes nothing. Exit 1 if any case is WRONG."""
import sys, os, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
os.environ['SF3SYNC_ROOT'] = os.path.dirname(HERE)          # fixbatch_test's funcdiff and chdir: this checkout
sys.path.insert(0, HERE)
ap = argparse.ArgumentParser()
ap.add_argument('--build', default='D:/SF3Sync/tmp/psn1/pe')
ap.add_argument('--out', default='D:/SF3Sync/runs/psn1/pe_test.txt')
A = ap.parse_args()
os.environ['TMP'] = os.path.dirname(os.path.abspath(A.build))
os.environ['FIX_OFF'] = os.environ['FIX_ON'] = os.path.basename(os.path.abspath(A.build))
sys.argv = sys.argv[:1]
from fixbatch_test import Case, rec, be, SCR               # noqa: E402

X002_BASE, SPELLS, ROW = 0x0602A000, 0x0602F16C, 20
NAMES = {0x0F: 'Charm', 0x14: 'Antidote', 0x24: 'Acid Breath', 0x3F: 'Demon King'}
ELEMENTS = ('Earth', 'Fire', 'Ice', 'Spark', 'Wind', 'Light', 'Dark', 'Poison')
LINES = []


def say(t):
    LINES.append(t); print(t, flush=True)


def damage(elem_byte, spell, res):
    """x013_spell_damage for SPELL level 1 (index 0), unit 0 at unit 0x80 with +0x94 = RES; ELEM_BYTE planted at the row's +2 (None: the
    state's). Returns (damage, power from x013_power_attack, element in RAM)"""
    c = Case('X013', 0x06080000)
    t = rec(c, 0x80)
    c.plant(t + 0x93, bytes([0])); c.plant(t + 0x94, bytes([res & 255]))
    c.plant(t + 0x9A, bytes([0])); c.plant(t + 0x82, be(999, 2))
    if elem_byte is not None: c.plant(SPELLS + ROW * spell + 2, bytes([elem_byte]))
    c.plant(0x06087E8A, be(spell, 2)); c.plant(0x06087E94, be(0, 2))
    c.plant(0x06087E84, be(0)); c.plant(0x06087E98, be(0x80))
    c.plant(0x06087EA0, bytes([0])); c.plant(0x06087F3E, be(0, 2))
    c.plant(SCR, bytes(6) + be(1, 2)); c.plant(0x06087F4C, be(SCR))           # the action record: one target (split spells)
    c.stub(0x060137BC, [0])                                   # 1ST's random: both rolls 0 (seed frozen)
    c.R.extra = c.ovl_on
    r = c.R.run(c.on, 0x0608418C, ())
    m = r[1][0]
    amt = int.from_bytes(bytes(m.get(0x06087E78 + k, 0) for k in range(4)), 'big', signed=True)
    p = c.R.run(c.on, 0x06081AD8, (spell, 0, 0, 0x80))[0][1]          # x013_power_attack: the power alone (each run restores the plants)
    c.R.restore()
    e = c.R.c.rb(SPELLS + ROW * spell + 2)
    return amt, (p & 0xFFFF) - (0x10000 if p & 0x8000 else 0), e


def main():
    x002 = open(os.path.join(A.build, 'X002.BIN'), 'rb').read()
    c = Case('X013', 0x06080000)
    c.R.restore()
    say('SYNTHETIC (sh2emu on the real battle state GS-9203 b10.state5; X013 and X002 from ' + A.build + ', built with POISON_ELEMENT)')
    on = {}
    bad = 0
    for sid, nm in NAMES.items():
        a = SPELLS + ROW * sid
        ram = bytes(c.R.c.rb(a + k) for k in range(ROW))
        built = x002[a - X002_BASE:a - X002_BASE + ROW]
        other = [k for k in range(ROW) if ram[k] != built[k]]
        on[sid] = built[2]
        ok = built[2] == 7 and other in ([], [2])
        bad += not ok
        say(f'[element byte] {nm} {sid:#04x} @{a + 2:08X}: the state (disc) {ram[2]} {ELEMENTS[ram[2]] if ram[2] < 8 else "?"}, the build {built[2]} '
            f'{ELEMENTS[built[2]] if built[2] < 8 else "?"}; row bytes that differ: {other}: {"ok" if ok else "WRONG"}')
    for sid in (0x3F, 0x24):
        nm = NAMES[sid]
        d_off = {r: damage(None, sid, r) for r in (0, 50)}
        d_on = {r: damage(on[sid], sid, r) for r in (0, 50)}
        a0, p0, e0 = d_on[0]; a5, p5, e5 = d_on[50]
        ok_on = e0 == 7 and a0 > 0 and a5 == (100 - 50) * a0 // 100 and a5 == p5
        ok_off = d_off[0][0] == d_off[50][0] and d_off[0][2] != 7
        bad += not (ok_on and ok_off)
        say(f'[{nm} level 1, unit 0 at monster 0x80, rolls 0] switch on (element {e0} {ELEMENTS[e0]}): Poison resistance 0 -> damage {a0} '
            f'(power {p0}); 50 -> damage {a5} (power {p5}); want {(100 - 50) * a0 // 100} (half): {"ok" if ok_on else "WRONG"}')
        say(f'    switch off (element {d_off[0][2]} {ELEMENTS[d_off[0][2]] if d_off[0][2] < 8 else "?"}): +0x94 0 -> {d_off[0][0]}, 50 -> '
            f'{d_off[50][0]} (the Poison resistance not read): {"ok" if ok_off else "WRONG"}')
    say(f'{"ALL OK" if not bad else f"{bad} WRONG"}')
    os.makedirs(os.path.dirname(A.out), exist_ok=True)
    open(A.out, 'w', encoding='utf-8', newline='\n').write('\n'.join(LINES) + '\n')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
