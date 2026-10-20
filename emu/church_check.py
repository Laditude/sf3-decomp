"""church_check.py [STATE]: the church's promotion decision for every character, in sh2emu, against the
roster check's model (patches/sf3x/tools_roster.py promotion_path).

From any Beetle state of an SF3X build (default Work/runs/aistate/s4600.state): the built X024 goes in
at 0x0028C000, flag 0x15F is set, and each character's record gets level 20 and each class of its path
in turn. The call is SF3X hook 9 (cart x024_promote): X024's own 0x0028D628 for ids 0..59, cart/church.c
for the extension characters. Classes come from the S3 X033 (starting kit) and characters_ext.json.
Prints every character whose path differs, then the totals; exit status 1 if any differ."""
import os, sys, json, struct
HERE = os.path.dirname(os.path.abspath(__file__)); R = os.path.dirname(HERE)
W = os.path.normpath(os.path.join(R, '..', '..', 'Work'))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(R, 'patches', 'sf3x'))
from beetle import load
from tools_roster import promotion_table, promotion_path
from build_sf3x import NAMES

STATE = sys.argv[1] if len(sys.argv) > 1 else os.path.join(W, 'runs', 'aistate', 's4600.state')
OUT, FLAGS = 0x002EC000, 0x06030FA0
c, _ = load(STATE)
sym = {l.split()[2].lstrip('_'): int(l.split()[0], 16)
       for l in open(os.path.join(R, 'patches', 'sf3x', 'bin', 'cart_symbols.txt')) if len(l.split()) == 3}
fn = sym['x024_promote']
cart = open(os.path.join(R, 'patches', 'sf3x', 'bin', 'cart.bin'), 'rb').read()
if cart.find(bytes(c.rb(fn + k) for k in range(64))) < 0:
    raise SystemExit(f'{STATE}: its cartridge is not this build\'s (x024_promote differs); use a state of the current build')
x024 = open(os.path.join(W, 'build', 'sf3x', 'X024.BIN'), 'rb').read()
for k, b in enumerate(x024): c.wb(0x0028C000 + k, b)
c.wb(FLAGS + (0x15F >> 3), c.rb(FLAGS + (0x15F >> 3)) | 1 << (0x15F & 7))
x033 = open(os.path.join(W, 'S3', 'X033.BIN'), 'rb').read()
start = {}
for t in range(0x54E6, len(x033) - 32, 32):
    if x033[t] == 0xFF: break
    start[x033[t]] = x033[t + 1]
table = promotion_table(x024)
ext = json.load(open(os.path.join(R, 'patches', 'sf3x', 'characters_ext.json'), encoding='utf-8'))['characters']
chars = [(i, NAMES[i], start[i], i, False) for i in sorted(start)]
chars += [(e['id'], e['name'], int(e['class'], 0), NAMES.index(e['base']), True) for e in ext]

calls = bad = 0
for i, name, c0, ch, is_ext in chars:
    r = c.call(0x0602A084, i) & 0xFFFFFFFF
    if not r: print(f'{i:3d} {name}: no record'); bad += 1; continue
    want, got = promotion_path(c0, ch, is_ext, table), [c0]
    while len(got) < 4:
        c.wb(r + 0x78, got[-1]); c.wb(r + 0x13, 20)
        ret = c.call(fn, i, OUT) & 0xFFFFFFFF; calls += 1
        if ret: break
        got.append(struct.unpack('>I', bytes(c.rb(OUT + k) for k in range(4)))[0])
    if got != want:
        bad += 1; print(f'{i:3d} {name}: church {[hex(x) for x in got]}, model {[hex(x) for x in want]}')
print(f'{len(chars)} characters, {calls} calls, {bad} differ')
sys.exit(1 if bad else 0)
