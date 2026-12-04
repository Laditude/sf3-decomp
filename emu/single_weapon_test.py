"""(3 Dec 2026, Single Weapon, docs/ENGINE_NOTES.md) OPT_SINGLE_WEAPON's x002_can_equip in sh2emu on a Beetle state's records.

    python -I emu/single_weapon_test.py STATE X002_OFF.BIN X002_ON.BIN SEED

STATE: a Beetle state with X002 resident (a real-play S3 state); the two X002 builds are from tools/decomp/build_modules.py --pack
(without and with --opt SINGLE_WEAPON=SEED). For every character record in use (ids 0-59, class +0x78 not 0) and every item row
(0x0602D54C + 24 x kind) the OFF module's answer is the original's; the ON module's must be: the same for non-weapons and
accessories and for a weapon of no own type (-2), and for a weapon of an own type (any answer but -1/-2) the same only when its
type is the one tools/builder/single_weapon.py draws for that character, else -2 (the Python draw is the proof of the C's hash). Exit 1 on any difference."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools', 'builder'))
from beetle import load
import single_weapon
st, off, on, seed = sys.argv[1], open(sys.argv[2], 'rb').read(), open(sys.argv[3], 'rb').read(), int(sys.argv[4])
B, CAN, REC = 0x0602A000, 0x0602BC84, 0x0602A3F8


def make():
    c = load(st)
    return c[0] if isinstance(c, tuple) else c


def answers(mod, ids, kinds):
    c = make()
    c.write_bytes(B, mod)
    sg = lambda v: v - (1 << 32) if v >> 31 else v
    return {(i, k): sg(c.call(CAN, i, k)) for i in ids for k in kinds}, c


c0 = make()
ids = []
for i in range(60):
    r = c0.call(REC, i)
    if r and c0.read_bytes(r + 0x78, 1)[0]: ids.append(i)
kinds = [k for k in range(1, 0x1B0) if c0.read_bytes(0x0602D54C + 24 * k + 2, 1)[0] >= 10]
a0, _ = answers(off, ids, kinds)
a1, c = answers(on, ids, kinds)
bad = n_w = n_ok = 0
for (i, k), v0 in a0.items():
    t = c.read_bytes(0x0602D54C + 24 * k + 2, 1)[0]
    r = c.call(REC, i)
    own = list(c.read_bytes(r + 0x5A, 4))
    want = v0
    if v0 in (0, -3, -4, -5, -6) and 10 <= t < 100:      # a weapon of one of its own types (the original's -2 is no own type)
        n_w += 1
        if t != single_weapon.draw_type(seed, i, own): want = -2
        else: n_ok += 1
    if a1[(i, k)] != want:
        bad += 1
        if bad < 10: print('DIFF', i, k, t, 'off', v0, 'on', a1[(i, k)], 'want', want)
print(f'{len(ids)} characters x {len(kinds)} equippable kinds: {len(a0)} answers; {n_w} weapons the original allows, {n_ok} of them '
      f'the drawn type; {bad} differences ->', 'FAIL' if bad else 'PASS')
sys.exit(1 if bad else 0)
