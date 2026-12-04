"""(3 Dec 2026, Single Weapon phase 2) the blacksmith's weapon choice, X027 x027_choose (0x0607BC98), in sh2emu on a Beetle state.

    python -I emu/single_weapon_forge_test.py STATE X002_ON.BIN X027_OFF.BIN X027_ON.BIN SEED

Both X027 builds run with the ON X002 (so the equip test blocks other types in both). For every character in use and every
material in the forge table (0x0607D830: 40-byte rows, +0 the material) the OFF module's weapon is any the member may equip; the ON module's
must be 0, an accessory (type 100 up) or a weapon of the type tools/builder/single_weapon.py draws for that member. Also counted: members for whom OFF found a weapon
of the drawn type but ON found none (must be 0: the drawn type is never lost), and how many OFF answers ("CAN NOT 2" because the first
matching row was another type) ON turns into a weapon. Several calls per pair (the weapon is random). Exit 1 on a violation."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools', 'builder'))
from beetle import load
import single_weapon
st, x2, off, on, seed = sys.argv[1], open(sys.argv[2], 'rb').read(), open(sys.argv[3], 'rb').read(), open(sys.argv[4], 'rb').read(), int(sys.argv[5])
X002, X027, CHOOSE, REC, ITEMS, MAT, PRICE = 0x0602A000, 0x06078000, 0x0607BC98, 0x0602A3F8, 0x0602D54C, 0x0607D830, 0x0603F000
REPEAT = 6


def run(x027):
    c = load(st); c = c[0] if isinstance(c, tuple) else c
    c.write_bytes(X002, x2); c.write_bytes(X027, x027)
    for a in (0x060111C0, 0x060142E8, 0x06014354, 0x060146C4): c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)   # frame wait, debug text
    return c


c0 = run(off)
ids = []
for i in range(60):
    r = c0.call(REC, i)
    if r and c0.read_bytes(r + 0x78, 1)[0]: ids.append(i)
mats, p = [], MAT
while True:
    m = int.from_bytes(c0.read_bytes(p, 2), 'big')
    if m == 0xFFFF: break
    if m not in mats: mats.append(m)
    p += 40


def results(x027):
    c, out = run(x027), {}
    for who in ids:
        for m in mats:
            out[(who, m)] = [c.call(CHOOSE, m, who, PRICE) for _ in range(REPEAT)]
    return out, c


a0, _ = results(off)
a1, c = results(on)
bad = lost = gained = n_off = n_on = 0
for (who, m), v1 in a1.items():
    r = c.call(REC, who)
    d = single_weapon.draw_type(seed, who, list(c.read_bytes(r + 0x5A, 4)))
    t = lambda w: c.read_bytes(ITEMS + 24 * w + 2, 1)[0]
    for w in v1:
        if w and 10 <= t(w) < 100 and t(w) != d:
            bad += 1
            if bad < 10: print('WRONG TYPE', who, m, w, t(w), 'drawn', d)
    w0 = [w for w in a0[(who, m)] if w and 10 <= t(w) < 100]
    n_off += any(a0[(who, m)]); n_on += any(v1)
    if any(t(w) == d for w in a0[(who, m)] if w) and not any(v1): lost += 1
    if not any(a0[(who, m)]) and any(v1): gained += 1
print(f'{len(ids)} members x {len(mats)} materials x {REPEAT} calls; with a weapon: off {n_off}, on {n_on} (pairs); wrong type {bad}; '
      f'drawn type lost {lost}; none -> weapon {gained} ->', 'FAIL' if bad or lost else 'PASS')
sys.exit(1 if bad or lost else 0)
