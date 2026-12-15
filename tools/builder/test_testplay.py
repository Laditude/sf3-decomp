"""Tests for testplay.py: python -I tools/builder/test_testplay.py  (prints OK; the test-copy part runs when a builder
image exists in the output folder and the project is there)."""
import os, sys, json, hashlib, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths, testplay

CUE = 'C:\\x\\a b.cue'
assert testplay.command('retroarch', 'C:\\RA\\retroarch.exe', 'C:\\RA\\cores\\m.dll', CUE) == ['C:\\RA\\retroarch.exe', '-L', 'C:\\RA\\cores\\m.dll', CUE]
assert testplay.command('mednafen', 'm.exe', '', CUE) == ['m.exe', CUE]
assert testplay.command('kronos', 'k.exe', '', CUE) == ['k.exe', '-i', CUE, '-a']
assert testplay.command('ssf', 's.exe', '', CUE) == ['s.exe', CUE]
for bad in (lambda: testplay.command('retroarch', 'r.exe', '', CUE), lambda: testplay.command('nope', 'r.exe', '', CUE),
            lambda: testplay.command('ssf', '', '', CUE)):
    try: bad(); raise SystemExit('should have raised')
    except ValueError: pass
assert testplay.KINDS['kronos']['status'] == testplay.KINDS['ssf']['status'] == 'untested'

d = tempfile.mkdtemp()
exe, core, cue = (os.path.join(d, n) for n in ('retroarch.exe', 'core.dll', 'g.cue'))
for p in (exe, core, cue): open(p, 'w').close()
assert testplay.emulator_problems({'kind': 'retroarch', 'path': exe, 'core': core}) == []
assert len(testplay.emulator_problems({'kind': 'retroarch', 'path': exe, 'core': ''})) == 1
assert testplay.emulator_problems({}) and testplay.emulator_problems({'kind': 'mednafen', 'path': 'nope.exe'})
got = []
r = testplay.play({'kind': 'retroarch', 'path': exe, 'core': core}, cue, launcher=lambda c, w: got.append((c, w)))
assert r['ok'] and got == [([exe, '-L', core, cue], d)], got
assert not testplay.play({'kind': 'retroarch', 'path': exe, 'core': core}, os.path.join(d, 'no.cue'), launcher=lambda c, w: 1 / 0)['ok']

# detection: fixed folders only
os.makedirs(os.path.join(d, 'RA', 'cores'))
open(os.path.join(d, 'RA', 'retroarch.exe'), 'w').close()
open(os.path.join(d, 'RA', 'cores', 'mednafen_saturn_libretro.dll'), 'w').close()
f = testplay.detect_retroarch([os.path.join(d, 'none'), os.path.join(d, 'RA')])
assert f['found'] and f['core'].endswith('mednafen_saturn_libretro.dll'), f
assert not testplay.detect_retroarch([os.path.join(d, 'none')])['found']

# 1ST patches
decomp = bytearray(0xC400); decomp[0xC1AA:0xC1B4] = bytes.fromhex('e100925b42102310 8ffc')
p, how = testplay.patch_1st(bytes(decomp))
assert p[0xC1AB] == 1 and p[0xC1AA] == 0xE1 and len(p) == len(decomp)
orig = bytearray(0xC400); orig[0xC1B0:0xC1B2] = b'\xe3\x00'; orig[0xC1BC:0xC1BE] = b'\xe2\x00'
p, how = testplay.patch_1st(bytes(orig)); assert p[0xC1B1] == 1 and p[0xC1BD] == 1
try: testplay.patch_1st(bytes(0xC400)); raise SystemExit('should have raised')
except ValueError: pass

# (23 Nov 2026) a build without the debug code (STRIP_DEBUG, the Tweak "Retail debug mode" off) gets no test copy
sc = os.path.join(d, 'stripped.cue'); open(sc, 'w').close()
assert not testplay.stripped_debug(sc)
json.dump({'switches': ['FIX_EXP_TIERS', 'STRIP_DEBUG']}, open(os.path.join(d, 'stripped.sf3sync.json'), 'w'))
assert testplay.stripped_debug(sc)
r = testplay.make_test_copy(sc)
assert not r['ok'] and 'Retail debug mode' in r['message'], r
json.dump({'switches': ['FIX_EXP_TIERS']}, open(os.path.join(d, 'stripped.sf3sync.json'), 'w'))
assert not testplay.stripped_debug(sc) and not testplay.debug_at_start(sc)
# (15 Dec 2026, dbg7) the Tweak's DEBUG_PAD1: the image's 1ST has debug mode on at start-up, the test copy's 1ST is not patched
json.dump({'switches': ['DEBUG_PAD1', 'DEBUG_ROOM', 'FIX_EXP_TIERS']}, open(os.path.join(d, 'stripped.sf3sync.json'), 'w'))
assert testplay.debug_at_start(sc) and not testplay.stripped_debug(sc)

# the scene list
if app_paths.WORK:
    s = testplay.scene_list(['S1'])
    b = [x for x in s if x['place'] == 'Barrand North Highlands'][0]
    assert b['label'] == 'S1 battle 14, Barrand North Highlands' and b['scene'] == 19, b
    assert len(testplay.scene_list(['S1', 'S3'])) > len(s)

# a test copy of a real builder image: Debug menu on in its record, the original untouched
out = os.path.join(app_paths.WORK or '', 'builder', 'output', 'SF3Sync Base (Scenario 3).cue')
if not os.path.isfile(out):      # an image built before the Reference template became Base
    out = os.path.join(app_paths.WORK or '', 'builder', 'output', 'SF3Sync Reference (Scenario 3).cue')
if app_paths.REPO and os.path.isfile(out):
    os.environ['SF3SYNC_TEST_DIR'] = os.path.join(d, 'testcopy')
    t1 = out.replace('.cue', ' (Track 1).bin')
    st = (os.path.getmtime(t1), os.path.getsize(t1))
    r = testplay.make_test_copy(out)
    assert r['ok'], r
    rec = json.load(open(r['record']))
    assert 'debug-menu' in rec['mods'] and rec['test_copy'], rec
    assert (os.path.getmtime(t1), os.path.getsize(t1)) == st
    assert os.path.dirname(r['image']) == os.environ['SF3SYNC_TEST_DIR']
    assert testplay.clear_test_dir() and not os.path.isdir(os.environ['SF3SYNC_TEST_DIR'])
    print('test copy: ok')
print('OK')
