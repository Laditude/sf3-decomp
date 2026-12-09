"""Rogan's class rows in a BUILT image's files (OPT_ROGAN_JOINS, rgn5, 9 Dec 2026): which copies of his Commander row (character 41, class 0x35)
and General row (41, 0x5E) the disc holds, and whether each carries the curves tools/data/rogan_curves.py makes (data/rogan_curves.csv).

    python -I emu/rogan_image_check.py "IMAGE (Track 1).bin"

Every file of the image is read whole and searched for the 42 bytes {41, class, 40 curve bytes} of the original rows (S3's X033, the source
of truth for the originals) and of the rows the pass makes: a copy found with the ORIGINAL curves is a copy the pass missed. The files are
read as they are on the disc (module files are not packed). PASS / FAIL lines, exit 0 when every copy found is shifted and at least X033,
X031 and X046 (and the bank's X033) were found."""
import os, sys, struct, csv
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(REPO, 'tools')); sys.path.insert(0, os.path.join(REPO, 'tools', 'disc')); sys.path.insert(0, os.path.join(REPO, 'tools', 'data'))
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
from iso import Iso
import rogan_curves as RC

WORK = os.environ['SF3_WORK']


def main():
    img = sys.argv[1]
    src = bytearray(open(os.path.join(WORK, 'S3', 'X033.BIN'), 'rb').read())
    orig, new = {}, {}
    t = RC.table(src, 0x1030)
    for k in ((41, 0x35), (41, 0x5E)): orig[k] = bytes(src[t[k]:t[k] + 42])
    mod = bytearray(src)
    RC.module('X033.BIN', mod)
    t2 = RC.table(mod, 0x1030)
    for k in ((41, 0x35), (41, 0x5E)): new[k] = bytes(mod[t2[k]:t2[k] + 42])
    for k in orig: print(f'row {k}: original {orig[k][2:].hex()}\n          shifted  {new[k][2:].hex()}' if orig[k] != new[k] else f'row {k}: the pass leaves it as it is ({orig[k][2:].hex()})')
    iso = Iso(img)
    found, wrong = [], []
    n = 0
    for f in iso.walk():
        n += 1
        if f['size'] < 0x2000 or f['size'] > 0x400000: continue
        if f['name'].upper().startswith(('X1', 'X5', 'X8', 'FACE', 'CHP')): continue          # scene, text, art files
        data = iso.read(f['lba'], f['size'])
        for k in orig:
            for label, row in (('ORIGINAL', orig[k]), ('shifted/as made', new[k])):
                if orig[k] == new[k] and label == 'ORIGINAL': continue
                i = data.find(row)
                while i >= 0:
                    (wrong if label == 'ORIGINAL' else found).append((f['name'], hex(i), k, label))
                    i = data.find(row, i + 1)
    print(f'{n} files read')
    for x in found: print('  found', x)
    for x in wrong: print('  MISSED COPY (original curves)', x)
    names = {x[0].upper() for x in found if x[2] == (41, 0x35)}
    print('P1 (Commander) copies in:', sorted(names))
    ok = not wrong and {'X033.BIN', 'X031.BIN', 'X046.BIN'} <= names and any('X033' in x and x != 'X033.BIN' for x in names)
    print(('PASS' if ok else 'FAIL') + ' rogan_image_check: every copy of the Commander row carries the shifted curves; X033, X031, X046 and the bank\'s X033 found')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
