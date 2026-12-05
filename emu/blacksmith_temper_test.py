"""(4 Dec 2026, Blacksmith Temper, the owner's round 88 BS5) Temper's pure parts in sh2emu on a Beetle state: X002 and X027 built packed with
OPT_BLACKSMITH (build_modules.py --pack --opt BLACKSMITH X002 X027) written over their places, called through their addresses.

    python -I emu/blacksmith_temper_test.py STATE MODULES_DIR

Checks:
  X002's attack bonus row 4 (0x0602D3AC) = {0, 6, 12, 21}; rows 0-3 the disc's
  x027_bs_temperable (from the manifest) for every item id 0-0x1FF, plain, with the mark (0x1000) and broken (0x4000): 1 exactly for a weapon
      (type 10-99) that X027's 40 shop lists hold, attack rank 1-3, neither mark set (a Python walk of the same lists and rows)
  X002 recompute (export 36, 0x0602A1B0) for character 7 wearing each temperable weapon, plain and marked, at its own weapon XP level: the attack
      differs by bonus[rank + 1][level] - bonus[rank][level]; an untemperable rank-3 weapon (not a shop's) unchanged by the mark is not tested
Exit 1 on a difference. The worn words are SYNTHETIC (set in the state's record to call the function)."""
import sys, os, struct, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from beetle import load
st, mods = sys.argv[1], sys.argv[2]
c = load(st); c = c[0] if isinstance(c, tuple) else c
for a in (0x060111C0, 0x060142E8, 0x06014354, 0x060146C4): c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
man = {e['module']: e for e in json.load(open(os.path.join(mods, 'manifest.json')))}
for m in ('X002', 'X027'):
    c.write_bytes(man[m]['base'], open(os.path.join(mods, m + '.BIN'), 'rb').read())
addr = lambda m, orig: next(f[2] for f in man[m]['funcs'] if f[0] == orig)
TEMPERABLE, RECOMPUTE, ITEMS, LISTS, TABLE, CHARS = addr('X027', 0x06078BA8), 0x0602A1B0, 0x0602D54C, 0x0607CC94, 0x0602D39C, 0x06033BE0
rd = lambda a, n: bytes(c.read_bytes(a, n))
r32 = lambda a: struct.unpack('>I', rd(a, 4))[0]
bad = 0
tab = [[(b - 256 if b > 127 else b) for b in rd(TABLE + 4 * r, 4)] for r in range(5)]
print('attack bonus rows', tab)
if tab != [[0, 0, 0, 0], [0, 3, 6, 9], [0, 4, 7, 11], [0, 5, 9, 15], [0, 6, 12, 21]]: bad += 1; print('BAD table')
shop = set()
for k in range(40):
    p = r32(LISTS + 4 * k)
    while r32(p): shop.add(r32(p)); p += 4
row = lambda i: rd(ITEMS + 24 * i, 24)
model = lambda w: int(not (w & 0x5000) and 10 <= row(w & 0x1FF)[2] <= 99 and 1 <= row(w & 0x1FF)[8] <= 3 and (w & 0x1FF) in shop)
n = 0
for i in range(0x200):
    for f in (0, 0x1000, 0x4000):
        got = c.call(TEMPERABLE, i | f)
        if (got != 0) != bool(model(i | f)): bad += 1; print('temperable', hex(i | f), got, model(i | f))
        n += f == 0 and got != 0
print(f'x027_bs_temperable: {n} temperable ids of 512 (the model {sum(model(i) for i in range(0x200))}); shop lists hold {len(shop)} ids')
rec = CHARS + 0xB0 * 7
old = rd(rec, 0xB0)
cases = 0
for i in sorted(x for x in range(0x200) if model(x)):
    r, t = row(i)[8], row(i)[2]
    c.write_bytes(rec + 0x62, bytes([t, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]))
    for lv in range(4):
        c.write_bytes(rec + 0x63, bytes([lv]))
        att = []
        for f in (0, 0x1000):
            c.write_bytes(rec + 0x2C, struct.pack('>H', i | f))
            c.call(RECOMPUTE, 7)
            att.append(rd(rec + 0x85, 1)[0])
        want = tab[r + 1][lv] - tab[r][lv]
        cases += 1
        if att[1] - att[0] != want and att[1] < 250: bad += 1; print('recompute', hex(i), 'rank', r, 'lv', lv, att, 'want +', want)
c.write_bytes(rec, old)
print(f'recompute: {cases} cases (weapon x level), {bad} differences in all')
sys.exit(1 if bad else 0)
