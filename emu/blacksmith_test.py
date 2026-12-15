"""(4 Dec 2026, Blacksmith mod) the mod's pure functions in sh2emu on a Beetle state: X027 built with OPT_BLACKSMITH (build_modules.py --pack --opt BLACKSMITH X027)
written over the module's place, called through their addresses.

    python -I emu/blacksmith_test.py STATE X027_ON.BIN

Checks (every item id 0-0x1FF):
  x027_bs_crafted (0x0607891C): the material of the first MATERIALS row that lists the item (a Python walk of the same table in the module's data);
      0 for the others; 113 items answer a material (each in exactly one row)
  x027_usable (0x0607AD3C) mode 4 with BS_REFORGE 1 (Reforge's slot picker): 2 for a crafted item (not cursed or locked in the hands: slot 2 here), else 0;
      with BS_REFORGE 0 the old answer (the material table's: 2 for a material)
  (15 Dec 2026) x027_usable with BS_REFORGE 1 on whole item words: 0 for a broken word (bit 14) in any slot and for a cursed or locked kind in the
      hands, the Temper mark ignored (the owner's BS2)
Exit 1 on a difference."""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools', 'builder'))
from beetle import load
st, x027 = sys.argv[1], open(sys.argv[2], 'rb').read()
X027, CRAFTED, USABLE, ITEMS, MAT, BS_REFORGE = 0x06078000, 0x0607891C, 0x0607AD3C, 0x0602D54C, 0x0607D830, 0x0607E4D0
MATERIAL, BS_REFUSED = 0x0607C3FC, 4                   # x027_material; BS_REFORGE's value for a slot the picker refused (x027_slot_pick)
# (15 Dec 2026) a function the packed build moved out of its slot: its new address from build_modules' listing beside the module (X027.BIN.txt,
# "<orig>  slot ...  -> moved <new>"), when there is one
_txt = sys.argv[2] + '.txt'
if os.path.isfile(_txt):
    import re
    _moved = {int(m.group(1), 16): int(m.group(2), 16) for m in re.finditer(r'^([0-9A-F]{8})\s+slot.*-> moved ([0-9A-F]{8})', open(_txt).read(), re.M)}
    CRAFTED, USABLE, MATERIAL = _moved.get(CRAFTED, CRAFTED), _moved.get(USABLE, USABLE), _moved.get(MATERIAL, MATERIAL)
    print(f'{_txt}: x027_bs_crafted at {CRAFTED:#010x}, x027_usable at {USABLE:#010x}, x027_material at {MATERIAL:#010x}')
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
# (15 Dec 2026, R6; the owner's BS2: "broken no (must be repaired), and equipped+cursed no (must be priest cured)") Reforge's answer for the whole
# item word, which x027_new_order now asks too: the broken bit (14) refuses in every slot; in the hands (slots 0, 1) a cursed or locked kind (row +3
# bits 0, 3) refuses, in the bag it does not; the Temper mark (bit 12) changes nothing
c.write_bytes(BS_REFORGE, struct.pack('>I', 1))
diff, cursed = 0, []
for item in range(1, 0x200):
    row3 = c.read_bytes(ITEMS + 24 * item + 3, 1)[0]
    if item in want and row3 & 9: cursed.append(f'{item:#x} (row +3 {row3:#x})')
    for word, slot in ((item | 0x4000, 2), (item | 0x4000, 0), (item, 0), (item, 1), (item | 0x1000, 2), (item | 0x5000, 3)):
        r = c.call(USABLE, word, slot, 4)
        exp = 0 if (word & 0x4000 or (slot <= 1 and row3 & 9) or item not in want) else 2
        if r != exp:
            diff += 1
            if diff < 6: print('usable reforge word', hex(word), 'slot', slot, 'got', r, 'want', exp)
print(f'x027_usable mode 4, BS_REFORGE 1, whole words (broken, hands, Temper mark): {diff} differences; crafted items cursed or locked: {cursed or "none"}')
bad += diff
# the refusal's second half: with BS_REFORGE BS_REFUSED (set by the slot picker on a greyed slot) x027_material answers 0 for every kind, crafted ones
# included, and sets BS_REFORGE 1 again; with BS_REFORGE 1 a crafted kind still answers 2
diff = 0
for item in sorted(want)[:40] + [101, 0x7F, 0x123]:
    c.write_bytes(BS_REFORGE, struct.pack('>I', BS_REFUSED))
    r, after = c.call(MATERIAL, item), struct.unpack('>I', bytes(c.read_bytes(BS_REFORGE, 4)))[0]
    r1 = c.call(MATERIAL, item)
    exp1 = 2 if item in want else 0
    if r != 0 or after != 1 or r1 != exp1:
        diff += 1
        if diff < 6: print('material', hex(item), 'refused ->', r, 'BS_REFORGE then', after, '; picking ->', r1, 'want 0, 1,', exp1)
print(f'x027_material with BS_REFORGE {BS_REFUSED} (refused) then 1: {diff} differences')
bad += diff
sys.exit(1 if bad else 0)
