"""The proof for Single Weapon's start kit and the Growth Randomizer in an image's relinked modules (9 Dec 2026, swg1):

    python -I tools/builder/relink_passes_check.py IMAGE.cue SW_SEED GROWTH_SEED --mode normal|dataonly [--originals DIR] [--method N] ...
        [--files NAME ...]                   the image's files to read (default X033.BIN X031.BIN X046.BIN at the root)

The expectation is what single_weapon.apply_to_module and growth_randomizer.apply_to_module (the functions hybrid.start_kit and
growth_pass call) make of the ORIGINAL module with the same seeds. Per module, the bytes the kit changes and the bytes growth
changes (each alone, over the original) are compared with the image's:
    normal    : every kit byte and every growth byte of the image is the expected one
    dataonly  : every kit byte is the expected one, no growth byte is (the image's bytes there are the original's)
Bytes the image changes elsewhere (other switches' data) are only counted. Prints one PASS or FAIL line per module and a last
RESULT line; exit 0 when all pass."""
import os, sys, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
sys.path.insert(0, HERE)
import iso, single_weapon, growth_randomizer
from paths import WORK


def image_file(img, name):
    for e in img.walk():
        if e['name'].upper() in (name.upper(), '/' + name.upper()):
            return img.read(e['lba'], e['size'])
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('sw_seed', type=int); ap.add_argument('growth_seed', type=int)
    ap.add_argument('--mode', choices=('normal', 'dataonly'), required=True)
    ap.add_argument('--originals', default=os.path.join(WORK, 'S3'))
    ap.add_argument('--method', type=int, default=1); ap.add_argument('--level-cap', type=int, default=7)
    ap.add_argument('--promo-cap', type=int, default=15); ap.add_argument('--scope', type=int, default=1)
    ap.add_argument('--files', nargs='*', default=['X033.BIN', 'X031.BIN', 'X046.BIN'])
    a = ap.parse_args()
    if os.path.isdir(a.image):                       # (a build's output folder: its one image)
        cues = sorted(f for f in os.listdir(a.image) if f.lower().endswith('.cue'))
        if len(cues) != 1: sys.exit(f'{a.image}: {len(cues)} .cue files')
        a.image = os.path.join(a.image, cues[0])
    prefix = a.image[:-4] if a.image.lower().endswith('.cue') else a.image
    prefix = prefix[:-len(' (Track 1)')] if prefix.endswith(' (Track 1)') else prefix
    img = iso.Iso(prefix + ' (Track 1).bin')
    x002 = open(os.path.join(a.originals, 'X002.BIN'), 'rb').read()
    ok = True
    for n in a.files:
        orig = open(os.path.join(a.originals, n), 'rb').read()
        got = image_file(img, n)
        if got is None: print(f'FAIL {n}: not in the image'); ok = False; continue
        if len(got) != len(orig): print(f'FAIL {n}: {len(got)} bytes in the image, {len(orig)} in the original'); ok = False; continue
        kit = bytearray(orig)
        if n in ('X033.BIN', 'X031.BIN'): single_weapon.apply_to_module(n, kit, a.sw_seed, x002)
        gr = bytearray(orig)
        rep = growth_randomizer.apply_to_module(n, gr, a.growth_seed, a.method, a.level_cap, a.promo_cap, scope=a.scope)
        kit_at = [i for i in range(len(orig)) if kit[i] != orig[i]]
        gr_at = [i for i in range(len(orig)) if gr[i] != orig[i]]
        kit_ok = sum(got[i] == kit[i] for i in kit_at)
        gr_ok = sum(got[i] == gr[i] for i in gr_at)
        gr_orig = sum(got[i] == orig[i] for i in gr_at)
        mine = set(kit_at) | set(gr_at)
        other = sum(1 for i in range(len(orig)) if got[i] != orig[i] and i not in mine)
        good = kit_ok == len(kit_at) and (gr_ok == len(gr_at) if a.mode == 'normal' else gr_orig == len(gr_at))
        # (a byte both passes would touch can't be told apart; the start rows and the class rows are different bytes)
        ok &= good
        print(f"{'PASS' if good else 'FAIL'} {n} ({a.mode}): start kit {kit_ok}/{len(kit_at)} bytes as expected; growth {gr_ok}/{len(gr_at)} as expected, "
              f"{gr_orig}/{len(gr_at)} still the original's; {other} other bytes differ from the original (other switches); growth report {rep and (rep['curves'], rep['promos'])}")
    print('RESULT:', 'PASS' if ok else 'FAIL')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
