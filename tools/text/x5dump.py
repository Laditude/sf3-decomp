"""Extract and decode every X5 text bank of a disc.

    python -I x5dump.py TAG [TAG ...] [--out DIR] [--check]

TAG is a key of x5lib.DISCS (S1 S2 S3 PD = translated discs; S1US S1JP S2JP S3JP PDJP = originals)
or a path to a Track-1 image. Writes, under DIR/TAG/ (default Work/text/TAG/):
    raw/NAME.BIN      the X5 file as on disc
    json/NAME.json    strings as editable text (x5lib.codes_to_text), loadable by x5encode.py
    txt/NAME.txt      one line per message: id, coded bytes, text
    summary.csv       per file: layout, size, strings, blocks, kanji glyphs, contexts, length errors
--check also re-decodes every string with the bit-by-bit reference decoder.
"""
import argparse, csv, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import x5lib


def dump(tag, out, check=False):
    root = os.path.join(out, os.path.basename(tag).replace('.bin', ''))
    for sub in ('raw', 'json', 'txt'):
        os.makedirs(os.path.join(root, sub), exist_ok=True)
    rows = []
    for name, idx, data in x5lib.iter_x5(tag):
        x = x5lib.X5(data, name)
        base = name[:-4]
        with open(os.path.join(root, 'raw', name), 'wb') as f:
            f.write(data)
        x5lib.dump_json(x, os.path.join(root, 'json', base + '.json'))
        with open(os.path.join(root, 'txt', base + '.txt'), 'w', encoding='utf-8') as f:
            for i, s in enumerate(x.strings):
                f.write('%03X %3d %s\n' % (i, x.str_used[i], x5lib.codes_to_text(s).replace('\n', '')))
        if check:
            for i, off in enumerate(x.str_offsets):
                if x.string_at_slow(off)[0] != x.strings[i]:
                    raise SystemExit('%s %s: fast/slow decoder mismatch at %X' % (tag, name, i))
        s = x.summary()
        rows.append([name, idx, s['layout'], s['size'], s['strings'], s['blocks'], s['kanji'], s['contexts'],
                     '%X' % s['ctx_off'], '%X' % s['blocks_off'], s['length_errors'], max(x.str_used)])
    with open(os.path.join(root, 'summary.csv'), 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f)
        w.writerow(['file', 'dirindex', 'layout', 'size', 'strings', 'blocks', 'kanji_glyphs', 'contexts',
                    'ctx_table', 'block_table', 'length_errors', 'max_coded_len'])
        w.writerows(rows)
    errs = sum(r[10] for r in rows)
    print('%s: %d X5 files, %d strings, %d length errors, sizes %d..%d -> %s' % (
        tag, len(rows), sum(r[4] for r in rows), errs, min(r[3] for r in rows), max(r[3] for r in rows), root))
    return rows


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('tags', nargs='+')
    ap.add_argument('--out', default=x5lib.WORK)
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    for t in a.tags:
        dump(t, a.out, a.check)
