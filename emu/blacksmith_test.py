"""(4 Dec 2026, Blacksmith mod) the mod's pure functions in sh2emu on a Beetle state: X027 built with OPT_BLACKSMITH (build_modules.py --pack --opt BLACKSMITH X027)
written over the module's place, called through their addresses.

    python -I emu/blacksmith_test.py STATE X027_ON.BIN

Checks (every item id 0-0x1FF):
  x027_bs_crafted (0x0607891C): the material of the first MATERIALS row that lists the item (a Python walk of the same table in the module's data);
      0 for the others; 113 items answer a material (each in exactly one row)
  x027_usable (0x0607AD3C) mode 4 with BS_REFORGE 1 (Reforge's slot picker): 2 for a crafted item (not cursed or locked in the hands: slot 2 here), else 0;
      with BS_REFORGE 0 the old answer (the material table's: 2 for a material)
Exit 1 on a difference."""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools', 'builder'))
from beetle import load
st, x027 = sys.argv[1], open(sys.argv[2], 'rb').read()
X027, CRAFTED, USABLE, ITEMS, MAT, BS_REFORGE = 0x06078000, 0x0607891C, 0x0607AD3C, 0x0602D54C, 0x0607D830, 0x0607E4D0
c = load(st); c = c[0] if isinstance(c, tuple) else c
c.write_bytes(X027, x027)
for a in (0x060111C0, 0x060142E8, 0x06014354, 0x060146C4): c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
rows, p = [], MAT
while True:
    b = bytes(c.read_bytes(p, 40))
    if struct.unpack_from('>h', b, 0)[0] == -1: break
    rows.append((struct.unpack_from('>H', b, 0)[0], [struct.unpack_from('>H', b, 4 + 4 * k)[0] for k in range(8)]))
    p += 40
want = {}
for m, ws in rows:
    for w in ws:
        if w: want.setdefault(w, m)
bad = n = 0
for item in range(0x200):
    r = c.call(CRAFTED, item)
    if r != want.get(item, 0):
        bad += 1; print('crafted', hex(item), 'got', r, 'want', want.get(item, 0))
    n += r != 0
print(f'{len(rows)} rows, {len(want)} listed items; x027_bs_crafted answers a material for {n} items, {bad} wrong')
mats = {m for m, _ in rows}
for flag in (1, 0):
    c.write_bytes(BS_REFORGE, struct.pack('>I', flag))
    diff = 0
    for item in range(1, 0x200):
        row3 = c.read_bytes(ITEMS + 24 * item + 3, 1)[0]
        r = c.call(USABLE, item, 2, 4)
        if flag: exp = 2 if item in want else 0
        else: exp = 2 if item in mats else 0
        if r != exp:
            diff += 1
            if diff < 6: print('usable', 'reforge' if flag else 'craft', hex(item), 'got', r, 'want', exp)
    print(f'x027_usable mode 4, BS_REFORGE {flag}: {diff} differences')
    bad += diff
sys.exit(1 if bad else 0)
