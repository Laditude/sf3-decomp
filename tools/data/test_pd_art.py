"""Checks of tools/data/pd_art.py on the player's discs (the developer's, unless SF3_DISCS names others): what the build writes is
what the tables read, the unchanged parts are the disc's own, and the changed ones are the PD's.

    python -I tools/data/test_pd_art.py [OUT_DIR]
"""
import os, sys, struct, json, shutil, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import pd_art, lzss, portraits

out = sys.argv[1] if len(sys.argv) > 1 else tempfile.mkdtemp(prefix='pd_art_')
plan = pd_art.build(out, True, True)
s3, pd = pd_art.Disc('S3'), pd_art.Disc('PD')
new = {n: open(p, 'rb').read() for n, p in {**plan['files'], **plan['bigger']}.items()}
fs, fp = s3.faces(), pd.faces()
n_ok = 0


def check(cond, what):
    global n_ok
    if not cond: sys.exit(f'FAIL: {what}')
    n_ok += 1


# dialogue faces: every face 0-179 is S3's block unless the PD's differs, then the PD's, at S3's own offset
for k in range(180):
    n3, o3, z3 = fs[k]
    if not n3 or not n3.startswith('KAO'): continue
    d = new.get(n3) or s3.read(n3)
    mine, _ = pd_art.stream_of(d, o3, z3)
    old, _ = pd_art.stream_of(s3.read(n3), o3, z3)
    theirs, _ = pd_art.stream_of(pd.read(fp[k][0]), fp[k][1], fp[k][2]) if fp[k][0] else (b'', None)
    check(mine == old or mine == theirs, f'face {k}: neither the disc\'s nor the PD\'s block')
    if mine != old: check(mine == theirs and len(mine) <= z3, f'face {k}')
expect = {0, 1, 6, 7, 20, 21, 42, 59}
got = {k % 60 for k in range(180) if fs[k][0] and fs[k][0].startswith('KAO') and
       pd_art.stream_of(new.get(fs[k][0]) or s3.read(fs[k][0]), fs[k][1], fs[k][2])[0] !=
       pd_art.stream_of(s3.read(fs[k][0]), fs[k][1], fs[k][2])[0]}
check(got == expect, f'faces changed for characters {sorted(got)}, expected {sorted(expect)}')
for n, d in new.items():
    if n.startswith('KAO'): check(len(d) == s3.size(n), f'{n} size')

# status portraits: only the slots of the changed faces differ
tab = pd_art.x017_slots(s3)
for n in ('FACE64A.DAT', 'FACE64B.DAT', 'FACE64C.DAT', 'FACE64D.DAT'):
    a, b = s3.read(n), new.get(n, s3.read(n))
    check(len(a) == len(b), n)
    diff = {o // 0x2000 for o in range(0, len(a), 0x2000) if a[o:o + 0x2000] != b[o:o + 0x2000]}
    f = 'ABCD'.index(n[6])
    want = set()
    for c in expect:
        row = (c // 20) * 64 + c if f < 3 else 192 + c
        if f < 3 and row // 64 != f: continue
        v = tab[row][2]
        if v != 0xFFFFFFFF: want.add(v // 0x2000)
    check(diff <= want, f'{n}: slots {sorted(diff)} changed, only {sorted(want)} may')

# menu faces: every picture decodes to 1024 pixels, the unchanged ones are the disc's
for n in ('FACE32A.DAT', 'FACE32B.DAT', 'FACE32C.DAT', 'FACE32D.DAT'):
    a, b = s3.read(n), new.get(n, s3.read(n))
    ta, tb = struct.unpack_from('>256i', a, 0), struct.unpack_from('>256i', b, 0)
    check(a[1024:1536] == b[1024:1536], f'{n}: palette')
    for e in range(256):
        if tb[e] == -1: check(ta[e] == -1, f'{n} {e}'); continue
        wb, _ = lzss.decode(b, tb[e], 0x4000)
        check(len(wb) == 512, f'{n} entry {e}: {len(wb) * 2} bytes')
        if ta[e] != -1 and e % 4 != 2:
            wa, _ = lzss.decode(a, ta[e], 0x4000)
            check(wa == wb, f'{n} entry {e} changed')
    check(len(b) <= (s3.size(n) + 2047) // 2048 * 2048, f'{n} past its sectors')

# Rogan
for n in pd_art.ROGAN_FILES:
    d = new[n]
    sh, _ = pd_art.sheets(s3, 'S3', 41, 'CBP' if n.startswith('CBP') else 'CBF')
    for off, ln in sh:
        o = off
        while struct.unpack_from('>H', d, o)[0] != 0xFFFF:
            check(struct.unpack_from('>H', d, o)[0] == 41, f'{n} +{o:#x}')
            o += 0x18
    a = s3.read(n)
    check(len(a) == len(d), n)

# Dantares: sheet 4 is the PD's (S3's tier byte), everything else of CBF01.CHP the disc's, X022's row size 1032
d, a, p = new['CBF01.CHP'], s3.read('CBF01.CHP'), pd.read('CBF01.CHP')
sh3, _ = pd_art.sheets(s3, 'S3', 1, 'CBF'); shp, _ = pd_art.sheets(pd, 'PD', 1, 'CBF')
(s4, z4), (s5, z5) = sh3[4], sh3[5]
check(len(d) == len(a) and 'CBF01.CHP' in plan['files'], 'CBF01.CHP keeps its size')
check(d[:s4] == a[:s4] and d[s5:] == a[s5:], 'CBF01 outside sheet 4 is the disc own')
want = pd_art.keep_registration(p[shp[4][0]:shp[4][0] + shp[4][1]], a[s4:s4 + z4])
check(d[s4:s4 + len(want)] == want and not any(d[s4 + len(want):s5]), 'CBF01 sheet 4 is the PD own')
check(d[s4 + 10] == a[s4 + 10] == 2, 'the tier byte is S3 own')
check(sum(1 for x, y in zip(d[s4:s4 + len(want)], p[shp[4][0]:shp[4][0] + len(want)]) if x != y) == 1, 'sheet 4 differs from the PD in the tier byte only')
tmp = os.path.join(out, 'X022.test')
x22 = s3.read('X022.BIN')
open(os.path.join(out, 'X022.src'), 'wb').write(x22)
pd_art.patch_module(plan, 'X022.BIN', os.path.join(out, 'X022.src'), tmp)
y = open(tmp, 'rb').read()
check(struct.unpack_from('>HH', y, pd_art.X022_FIELD + 28 + 20) == (s4 // 2048, shp[4][1] // 16), 'X022 row')
check(sum(1 for i in range(len(y)) if y[i] != x22[i]) <= 2, 'X022: only the size changes')
try:
    pd_art.patch_module(plan, 'X022.BIN', tmp, os.path.join(out, 'X022.again'))
    check(False, 'a second patch must be refused (old bytes differ)')
except SystemExit:
    check(True, 'refusal')
print(f'{n_ok} checks passed ({out if len(sys.argv) > 1 else "a temporary folder, removed"})')
if len(sys.argv) <= 1: shutil.rmtree(out, ignore_errors=True)    # the disc's files are not left behind in TEMP
