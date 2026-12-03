"""Tests for Rename characters (tools/text/rename_names.py, tools/builder/renames.py): python -I tools/builder/test_rename_names.py
(prints OK). The bank is SYNTHETIC (a font of 8-pixel letters, 60 names, filler strings), so no disc is needed; with the player's
Scenario 3 image linked (x5lib.DISCS) the real bank is checked too."""
import os, sys, json, struct, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'text'), os.path.join(HERE, '..', 'disc')]
import x5lib, rename_names as R, renames, catalog


def font():
    f = bytearray()
    for k in range(x5lib.BASE_GLYPHS):
        c = 0x20 + k
        f += struct.pack('>H', 4 if c == ord('i') else 8 if 0x21 <= c < 0xE0 else 0) + (bytes([0, 0x7E] * 12) if 0x21 <= c < 0xE0 else bytes(24))
    return bytes(f)


def codes(s): return [ord(c) for c in s] + [0]


def bank(names):
    strings = [codes('filler %d' % k) for k in range(R.NAME_BASE)]
    strings += [codes(n) for n in names] + [codes('after %d' % k) for k in range(40)]
    return x5lib.encode(strings, font())


NAMES = ['Hero%d' % c for c in range(60)]
NAMES[18] = 'Murasame'                                      # the widest: 8 letters of 8 px = 64
data = bank(NAMES)
info = R.Info(data)
assert info.max_px == 64 and info.px[18] == 64 and info.max_chars == 8, (info.max_px, info.max_chars)

# the limits
assert info.to_codes('Nick') == codes('Nick')[:-1]
assert info.to_codes('iiiiiiiiiiiiii') and len(info.to_codes('iiiiiiiiiiiiii')) == 14     # 14 narrow letters: 56 px, 14 characters
for text, key in (('', 'msg.rename.empty'), ('Abcdefghi', 'msg.rename.too_wide'), ('iiiiiiiiiiiiiii', 'msg.rename.too_long'),
                  ('Ab€', 'msg.rename.cannot_type'), ('Ab{FF}', 'msg.rename.no_glyph')):
    try: info.to_codes(text)
    except R.Bad as e: assert e.key == key, (text, e.key)
    else: raise AssertionError(text)
assert R.show([0x41, 0xA6, 0xDE, 0xE2]) == 'Aｦﾞ{E2}' and R.parse('Aｦﾞ{E2}') == [0x41, 0xA6, 0xDE, 0xE2]

# apply: names written, the rest of the bank as it was; unchanged names change nothing
new, rep = R.apply(data, {0: 'Nick', 7: 'Jules'})
y = x5lib.X5(new)
assert R.Info(new).names[0] == codes('Nick')[:-1] and R.Info(new).names[7] == codes('Jules')[:-1] and R.Info(new).names[1] == codes('Hero1')[:-1]
assert [s for k, s in enumerate(y.strings) if not R.NAME_BASE <= k <= R.NAME_BASE + 7] == [s for k, s in enumerate(x5lib.X5(data).strings) if not R.NAME_BASE <= k <= R.NAME_BASE + 7]
same, rep2 = R.apply(data, {0: 'Hero0', '1': 'Hero1'})
assert same == data and rep2 == []
nothing, rep3 = R.apply(data, {})
assert nothing == data and rep3 == []
try: R.apply(data, {0: 'Abcdefghi'})
except SystemExit: pass
else: raise AssertionError('a name too wide was written')

# the setting: a dict or the command line's JSON string; bad ids and empty names dropped
assert renames.clean('{"0": "Nick", "x": "y", "5": " "}') == {'0': 'Nick'} and renames.clean(None) == {} and renames.clean({1: ' Bo '}) == {'1': 'Bo'}
cat = catalog.load()
m = cat.items['rename-characters']
assert m['status'] == 'available' and m['settings'][0]['type'] == 'names'
assert catalog.setting_values(m, {'names': '{"3": "Gracie"}'}) == {'names': {'3': 'Gracie'}}
assert catalog.setting_values(m, {}) == {'names': {}}
with tempfile.TemporaryDirectory() as d:
    plan = {'on': ['rename-characters'], 'settings': {'rename-characters': {'names': {'0': 'Nick'}}}}
    p = renames.write_file(plan, d)
    assert json.load(open(p, encoding='utf-8')) == {'names': {'0': 'Nick'}}
    assert renames.write_file({'on': [], 'settings': plan['settings']}, d) is None            # the item off: no file
    assert renames.write_file({'on': ['rename-characters'], 'settings': {}}, d) is None       # no names: no file
    os.environ[R.ENV] = p
    assert R.env_names() == {0: 'Nick'}
    del os.environ[R.ENV]
    assert R.env_names() == {}

# the real bank, when the player's image is there
try:
    real = R._x5dream(x5lib.DISCS['S3'])
except Exception:
    real = None
if real:
    ri = R.Info(real)
    assert len(ri.names) == 60 and ri.max_px >= 56
    out, _ = R.apply(real, {0: 'Nick', 31: 'Gracie'})
    assert R.Info(out).names[0] == codes('Nick')[:-1]
print('OK')
