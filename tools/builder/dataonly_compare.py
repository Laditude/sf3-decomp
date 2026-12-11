"""Compares a data-only image with a normal build of the same inputs (27 Nov 2026, SF3PC request 37): every file that the
data-only manifest does not list under code_files must be byte for byte the normal image's, with the same name, directory and
file id (the place in its directory); the code files only have to exist in both.

    python -I tools/builder/dataonly_compare.py NORMAL.cue DATAONLY.cue [--show N]

Exit 0 when every data file is equal. Reads the manifest NAME.dataonly.json beside DATAONLY.cue."""
import os, sys, json, hashlib, re, struct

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


# The bank files (_BANKn.BIN) and their pad copies (_PADnn.BIN) hold directory tables with the position (the absolute sector, lba + 150)
# and the size of the image's files. A data-only image holds the ORIGINAL scene/module files where a normal build holds the compiled
# ones, which are another size (10 Dec 2026, swg3: X1BTL91.BIN 26,380 vs 25,316 bytes, S1's _SS017F... scene files, and S1's VOICE.DAT
# untrimmed), so every file after them moves and those words differ. That is a property of the stand-ins, not of the data: such a file
# is equal when every differing 32-bit word is one file's position or size (in sectors or bytes) in the normal image and the SAME file's
# in the data-only one. Anything else differing is still a difference.
TABLE_FILE = re.compile(r'(?:^|/)_(?:BANK\d|PAD\d\d)\.BIN$')


def moves(la, lb):
    """{(normal value, data-only value)} of every file's lba/size/sectors/end/absolute sector in the two images"""
    out = set()
    for n, (ea, _) in la.items():
        if n not in lb: continue
        eb = lb[n][0]
        for f in (lambda e: e['lba'], lambda e: e['size'], lambda e: (e['size'] + 2047) // 2048,
                  lambda e: e['lba'] + (e['size'] + 2047) // 2048, lambda e: e['lba'] + 150, lambda e: e['lba'] + (e['size'] + 2047) // 2048 + 150):
            out.add((f(ea), f(eb)))
    return out


def table_words_explained(A, B, mv):
    """(None, count) when A and B are the same size and every differing 32-bit word is a file move in MV; else (a reason, 0)"""
    if len(A) != len(B): return 'size differs', 0
    n = 0
    for w in range(0, len(A) - 3, 4):
        if A[w:w + 4] != B[w:w + 4]:
            if (struct.unpack('>I', A[w:w + 4])[0], struct.unpack('>I', B[w:w + 4])[0]) not in mv:
                return f'word at {w:#x} is {A[w:w + 4].hex()} vs {B[w:w + 4].hex()}, not a file position or size', 0
            n += 1
    for w in range(len(A) - len(A) % 4, len(A)):
        if A[w] != B[w]: return f'byte at {w:#x} differs', 0
    return None, n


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
    same = diff = skipped = moved = tables = 0
    bad, expected = [], []
    mv = None
    for n in sorted(set(la) & set(lb)):
        (ea, ka), (eb, kb) = la[n], lb[n]
        if ka != kb: moved += 1                       # (the place in the listing is the file id)
        if n in code: skipped += 1; continue
        if TABLE_FILE.search(n):
            A, B = ia.read(ea['lba'], ea['size']), ib.read(eb['lba'], eb['size'])
            if A == B: same += 1; continue
            if mv is None: mv = moves(la, lb)
            why, k = table_words_explained(A, B, mv)
            if why is None: tables += 1; continue
            bad.append((n, why)); continue
        if ea['size'] != eb['size'] or hashlib.sha1(ia.read(ea['lba'], ea['size'])).digest() != hashlib.sha1(ib.read(eb['lba'], eb['size'])).digest():
            if n in known: expected.append((n, known[n])); continue
            bad.append((n, f'size {ea["size"]} vs {eb["size"]}' if ea['size'] != eb['size'] else 'bytes differ')); continue
        same += 1
    print(f'{same} data files equal, {len(expected)} known differences, {tables} bank tables (only file positions/sizes differ), {len(bad)} differ, {skipped} code files not compared (stand-ins), {len(la)} files in the normal image')
    for n, why in expected: print(f'  known difference {n}: {why[:110]}...')
    for n, why in bad[:show]: print(f'  DIFF {n}: {why}')
    if moved: problems.append(f'{moved} files at another place in the listing (another file id)')
    for p in problems: print('  ' + p)
    return 1 if bad or problems else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
