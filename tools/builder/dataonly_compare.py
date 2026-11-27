"""Compares a data-only image with a normal build of the same inputs (27 Nov 2026, SF3PC request 37): every file that the
data-only manifest does not list under code_files must be byte for byte the normal image's, with the same name, directory and
file id (the place in its directory); the code files only have to exist in both.

    python -I tools/builder/dataonly_compare.py NORMAL.cue DATAONLY.cue [--show N]

Exit 0 when every data file is equal. Reads the manifest NAME.dataonly.json beside DATAONLY.cue."""
import os, sys, json, hashlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
import iso


def listing(prefix):
    img = iso.Iso(prefix + ' (Track 1).bin')
    out = {}
    for k, e in enumerate(img.walk()):
        out[e['name']] = (e, k)
    return img, out


def main(a):
    show = 20
    if '--show' in a:
        i = a.index('--show'); show = int(a[i + 1]); del a[i:i + 2]
    if len(a) != 2: print(__doc__); return 2
    pa, pb = (x[:-4] if x.lower().endswith('.cue') else x for x in a)
    man = json.load(open(pb + '.dataonly.json', encoding='utf-8'))
    code = set(man['code_files'])
    known = man.get('known_differences') or {}
    ia, la = listing(pa)
    ib, lb = listing(pb)
    problems = []
    only_a, only_b = sorted(set(la) - set(lb)), sorted(set(lb) - set(la))
    if only_a: problems.append(f'only in the normal image: {len(only_a)} {only_a[:5]}')
    if only_b: problems.append(f'only in the data-only image: {len(only_b)} {only_b[:5]}')
    same = diff = skipped = moved = 0
    bad, expected = [], []
    for n in sorted(set(la) & set(lb)):
        (ea, ka), (eb, kb) = la[n], lb[n]
        if ka != kb: moved += 1                       # (the place in the listing is the file id)
        if n in code: skipped += 1; continue
        if ea['size'] != eb['size'] or hashlib.sha1(ia.read(ea['lba'], ea['size'])).digest() != hashlib.sha1(ib.read(eb['lba'], eb['size'])).digest():
            if n in known: expected.append((n, known[n])); continue
            bad.append((n, f'size {ea["size"]} vs {eb["size"]}' if ea['size'] != eb['size'] else 'bytes differ')); continue
        same += 1
    print(f'{same} data files equal, {len(expected)} known differences, {len(bad)} differ, {skipped} code files not compared (stand-ins), {len(la)} files in the normal image')
    for n, why in expected: print(f'  known difference {n}: {why[:110]}...')
    for n, why in bad[:show]: print(f'  DIFF {n}: {why}')
    if moved: problems.append(f'{moved} files at another place in the listing (another file id)')
    for p in problems: print('  ' + p)
    return 1 if bad or problems else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
