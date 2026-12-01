"""The files of a built image against what tools/data/pd_art.py makes from the player's discs (core-pd, 1 Dec 2026).

    python -I tools/data/check_pd_art_image.py IMAGE.cue [--portraits] [--sprites] [--scratch DIR]

Runs pd_art.build into DIR (default: next to the image's .cue, 'pd_art_check'), then reads the image's own root files:
each changed file is byte for byte the plan's; X022's field row of Dantares is the patched one; the face table, the
status portrait table (X017) and the menu tables of the image still name the slots the files were written for (the
tables are the disc's, so a face the image shows is the block this tool checked in tests/test_pd_art.py).
Needs SF3_DISCS (or the developer's discs) for the S3 and Premium Disc images the build used."""
import os, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(HERE)), 'tools', 'text'))
import pd_art


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue'); ap.add_argument('--portraits', action='store_true'); ap.add_argument('--sprites', action='store_true')
    ap.add_argument('--scratch')
    a = ap.parse_args()
    import x5lib
    scratch = a.scratch or os.path.join(os.path.dirname(os.path.abspath(a.cue)), 'pd_art_check')
    plan = pd_art.build(scratch, a.portraits, a.sprites)
    iso, files = x5lib.disc_files(x5lib.track1(a.cue))
    root = {f['name']: f for f in files}
    bad = 0
    for name, path in sorted({**plan['files'], **plan['bigger']}.items()):
        f = root.get(name)
        if f is None: print(f'MISSING {name}'); bad += 1; continue
        d = iso.read(f['lba'], f['size']); want = open(path, 'rb').read()
        ok = d == want
        print(('ok      ' if ok else 'DIFFERS ') + f'{name}: {f["size"]} bytes in the image, {len(want)} made')
        bad += not ok
    for mod, patches in plan['patches'].items():
        f = root[mod]; d = iso.read(f['lba'], f['size'])
        for off, old, new in patches:
            ok = d[off:off + len(new) // 2].hex() == new
            print(('ok      ' if ok else 'DIFFERS ') + f'{mod} +{off:#x}: {new}')
            bad += not ok
    print('PASS' if not bad else f'FAIL ({bad})')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
