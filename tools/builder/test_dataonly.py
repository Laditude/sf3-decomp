"""The data-only build's small parts (27 Nov 2026, tools/decomp/dataonly.py): a layout record is captured from a build folder and
unpacked into another, its switch list is checked, hybrid's stand-in copies the original and writes the report build_modules
reads, and a hidden toolchain stops any real compile. The whole run is checked by dataonly_compare.py on two images.
    python -I tools/builder/test_dataonly.py"""
import os, sys, tempfile, subprocess, re
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp'))
import dataonly

fails = []
def check(ok, what):
    print(('ok   ' if ok else 'FAIL ') + what)
    if not ok: fails.append(what)

tmp = tempfile.mkdtemp(prefix='dotest_', dir=os.environ.get('TMP'))
b = os.path.join(tmp, 'banks')
for rel, text in {'new_opt/relinked/X002.BIN.map': 'X002: 1 functions ... (the region 0602A3F8-0602D38C; the code ends at 0602D17C)\n',
                  'new_opt/relinked/manifest.json': '[]', 'layer/ALL/banks_map.h': '#define BANKSYM_x 1\n',
                  'new_opt/S1/relink/X1AAA.BIN.map': 'a scene map: not kept\n', 'new/modules/X002.BIN': 'not text, not kept',
                  'bestiary_s3/bestiary.map': '06078000 T _bst_entry\n', 'bestiary_s3/X004.BIN': 'not text, not kept',
                  'new_opt/modules_cart/1ST.BIN.map': '1ST: 1 functions\n'}.items():
    p = os.path.join(b, *rel.split('/')); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w', newline='').write(text)
rec = dataonly.capture(b, os.path.join(tmp, 'lay.json.gz'), ['B', 'A=1'], 'abc')
check(sorted(rec['files']) == ['bestiary_s3/bestiary.map', 'layer/ALL/banks_map.h', 'new_opt/modules_cart/1ST.BIN.map',
                               'new_opt/relinked/X002.BIN.map', 'new_opt/relinked/manifest.json'],
      'the record keeps the maps (S3\'s Bestiary and the cart 1ST\'s too), the manifest and the layer header, not the scene maps or the files')
rec2 = dataonly.load(os.path.join(tmp, 'lay.json.gz'))
out = os.path.join(tmp, 'again'); dataonly.unpack(out, rec2)
check(open(os.path.join(out, 'layer', 'ALL', 'banks_map.h')).read() == '#define BANKSYM_x 1\n', 'unpack writes the files back')
check(dataonly.check(rec2, ['A=1', 'B']) is None, 'the same switches in another order hold')
check('only here' in (dataonly.check(rec2, ['A=1', 'C']) or ''), 'other switches are refused')
check('another decomp' in (dataonly.check(rec2, ['A=1', 'B'], 'zzz') or ''), 'another decomp/ is refused')
m = dataonly.overlay_file('06078000 T _cs_entry\n06078010 R _cs_block\n06078020 T _cs_file_end\n', 0x06078000, b'BLK', '_cs_block', '_cs_file_end')
check(len(m) == 0x20 and m[0x10:0x13] == b'BLK' and not any(m[:0x10]) and not any(m[0x13:]), 'an overlay stand-in: zeros with the block at its symbol')
# hybrid.py's stand-in, in a process with the toolchain hidden
orig = os.path.join(tmp, 'X.BIN'); open(orig, 'wb').write(b'\x01\x02\x03')
o2 = os.path.join(tmp, 'out.BIN')
env = dict(os.environ, SF3_DATA_ONLY='1', SF3_SH2_TOOLCHAIN=os.path.join(tmp, 'no_toolchain'))
r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'hybrid.py'), orig, '06000000', os.path.join(tmp, 'none.c'), o2,
                    '--report', o2 + '.txt'], env=env, capture_output=True, text=True)
check(r.returncode == 0 and open(o2, 'rb').read() == b'\x01\x02\x03', 'hybrid.py with SF3_DATA_ONLY writes the original (no toolchain, no C file)')
check(re.search(r'(\d+) bytes of the slots free \(the largest part (\d+)\)', open(o2 + '.txt').readline()) is not None, 'its report has the line build_modules reads')
env.pop('SF3_DATA_ONLY')
r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'hybrid.py'), orig, '06000000', os.path.join(ROOT, 'decomp', 's3', 'x002.c'), o2],
                   env=env, capture_output=True, text=True)
check(r.returncode != 0, 'without it, the hidden toolchain stops the same call')
sys.exit(1 if fails else 0)
