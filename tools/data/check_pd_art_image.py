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
    sprite_files = {'CBF01.CHP', 'CBF41.CHP', 'CBP41.CHP'}       # (the all-in-one's space passes keep shared sheets once and move the
    for name, path in sorted({**plan['files'], **plan['bigger']}.items()):    # tables: these are read through the tables below)
        f = root.get(name)
        if f is None: print(f'MISSING {name}'); bad += 1; continue
        d = iso.read(f['lba'], f['size']); want = open(path, 'rb').read()
        ok = d == want
        if name in sprite_files and not ok: print(f'note    {name}: {f["size"]} bytes in the image, {len(want)} made (read through the tables below)'); continue
        print(('ok      ' if ok else 'DIFFERS ') + f'{name}: {f["size"]} bytes in the image, {len(want)} made')
        bad += not ok
    if a.sprites:
        by_id = {f['dirindex']: n for n, f in root.items() if '/' not in n}       # (the root's own: the scenarios' folders number from 2 again)
        x7, x22 = (iso.read(root[n]['lba'], root[n]['size']) for n in ('X007.BIN', 'X022.BIN'))

        def sheet(table, base, c, k):
            r = struct.unpack_from('>14H', table, base + 28 * c)
            if r[0] != c: raise SystemExit(f'row {c} names character {r[0]}')
            f = root[by_id[r[1]]]
            return iso.read(f['lba'], f['size'])[r[2 + 2 * k] * 2048:r[2 + 2 * k] * 2048 + r[3 + 2 * k] * 16], by_id[r[1]], r[2 + 2 * k]
        for kind, table, base in (('CBP', x7, pd_art.X007_PARTY['S3']), ('CBF', x22, pd_art.X022_FIELD)):
            for k in range(6):
                d, fname, sec = sheet(table, base, 41, k)
                ids = set(); o = 0
                while struct.unpack_from('>H', d, o)[0] != 0xFFFF: ids.add(struct.unpack_from('>H', d, o)[0]); o += 0x18
                ok = ids == {41}
                print(('ok      ' if ok else 'DIFFERS ') + f'Rogan {kind} row 41, sheet {k}: {fname} sector {sec}, sprite id(s) {sorted(ids)}')
                bad += not ok
        d, fname, sec = sheet(x22, pd_art.X022_FIELD, 1, 4)
        made = open(plan['files']['CBF01.CHP'], 'rb').read()
        s4 = pd_art.sheets(pd_art.Disc('S3'), 'S3', 1, 'CBF')[0][4][0]
        ok = d == made[s4:s4 + len(d)] and len(d) == 1032 * 16
        print(('ok      ' if ok else 'DIFFERS ') + f'Dantares field row, tier 2 small sheet: {fname} sector {sec}, {len(d)} bytes = the PD sheet 4 with the tier byte of S3')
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
