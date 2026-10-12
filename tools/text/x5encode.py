"""Build X5 text banks (layout S2: S2/S3/PD and translated S1) and verify by round trip.

    python -I x5encode.py build STRINGS.json --font-from SOURCE_X5.BIN -o OUT.BIN
        STRINGS.json: as written by x5dump.py ({"strings": [{"id": "000", "text": "..."}, ...]})
        or a plain JSON list of texts. Fonts (base + kanji glyphs) are copied from SOURCE_X5.BIN.
    python -I x5encode.py verify TAG [TAG ...] [--csv OUT.csv]
        For every X5 on the disc: decode -> encode -> decode, compare all strings, and report the
        rebuilt size against the original and the 64 KB X5 area (0x00200000-0x0020FFFF).

Text syntax (x5lib.codes_to_text): printable ASCII as is, any other 16-bit code as {XXXX}
(e.g. {0003} new line, {0002}/{0005}/{001E} end-of-message waits, {0012} item/monster name, ...).
"""
import argparse, csv, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import x5lib


def build(strings, font_src):
    src = x5lib.X5(open(font_src, 'rb').read(), os.path.basename(font_src))
    if src.layout != 'S2':
        raise SystemExit('font source must be a layout-S2 X5 (S2/S3/PD or translated S1)')
    return x5lib.encode(strings, src.font_base, src.font_kanji)


def load_strings(path):
    with open(path, encoding='utf-8') as f:
        j = json.load(f)
    if isinstance(j, dict):
        j = [r['text'] for r in j['strings']]
    return [x5lib.text_to_codes(t) for t in j]


def verify(tag, rows):
    worst = 0; fails = 0
    for name, idx, data in x5lib.iter_x5(tag):
        x = x5lib.X5(data, name)
        if x.layout != 'S2':
            continue                      # original-S1 layout: decoded, never re-encoded
        new = x5lib.encode(x.strings, x.font_base, x.font_kanji, check=False)
        y = x5lib.X5(new, name + '(rebuilt)')
        ok = (y.strings == x.strings and y.font_base == x.font_base and y.font_kanji == x.font_kanji
              and not y.length_errors())
        # text through the editable representation as well
        ok2 = all(x5lib.text_to_codes(x5lib.codes_to_text(s)) == s for s in x.strings)
        fails += (not ok) + (not ok2)
        worst = max(worst, len(new))
        rows.append([tag, name, len(x.strings), len(data), len(new), len(new) - len(data),
                     x5lib.X5_RAM_LIMIT - len(new), new == data, 'ok' if ok and ok2 else 'FAIL'])
    sizes = [r for r in rows if r[0] == tag]
    if not sizes:
        print('%s: no layout-S2 X5 files' % tag)
        return fails
    print('%s: %d files, round trip %s, %d byte-identical to the disc; original %d..%d bytes, rebuilt %d..%d '
          '(mean diff %+.0f), largest leaves %d bytes of the 64 KB area' % (
              tag, len(sizes), 'OK' if not fails else '%d FAILURES' % fails, sum(1 for r in sizes if r[7]),
              min(r[3] for r in sizes), max(r[3] for r in sizes), min(r[4] for r in sizes), worst,
              sum(r[5] for r in sizes) / len(sizes), x5lib.X5_RAM_LIMIT - worst))
    return fails


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    b = sub.add_parser('build'); b.add_argument('strings'); b.add_argument('--font-from', required=True)
    b.add_argument('-o', '--out', required=True)
    v = sub.add_parser('verify'); v.add_argument('tags', nargs='+'); v.add_argument('--csv')
    a = ap.parse_args()
    if a.cmd == 'build':
        data = build(load_strings(a.strings), a.font_from)
        with open(a.out, 'wb') as f:
            f.write(data)
        x = x5lib.X5(data)
        print('%s: %d strings, %d bytes (%d free in the 64 KB X5 area)' % (a.out, len(x.strings), len(data),
                                                                          x5lib.X5_RAM_LIMIT - len(data)))
    else:
        rows = []; fails = 0
        for t in a.tags:
            fails += verify(t, rows)
        if a.csv:
            with open(a.csv, 'w', newline='', encoding='utf-8') as f:
                w = csv.writer(f)
                w.writerow(['disc', 'file', 'strings', 'orig_size', 'rebuilt_size', 'diff', 'free_of_64K', 'byte_identical', 'result'])
                w.writerows(rows)
        sys.exit(1 if fails else 0)
