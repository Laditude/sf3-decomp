"""Text as CSV (docs/DATA_FORMATS.md §9 item 8, docs/DATA_TABLES.md §9e): every X5 text bank of the original Japanese
discs (S1JP, S2JP, S3JP, PDJP in tools/text/x5lib.DISCS) as one CSV per bank, one row per string, and the writer
that turns a CSV back into the bank's bytes. The English translation is a user-supplied mod: it is never read here.

    python -I tools/data/textbanks.py [S1 S2 S3 PD] [--out DIR]     every bank to CSV + the round trip (report)
    python -I tools/data/textbanks.py build DISC BANK.csv -o OUT.BIN  a bank from its CSV (the disc's file as the base)

A row: `bank` (the file, X5*.BIN), `index` (the string's place), `id` (the message id the engine opens: block << 8 |
place in the block, the same number), `text` (to_text: x5lib.codes_to_text's form, codes 0x20-0x7E as those characters,
the base font's kana as kana (KANA), every other code and the control codes' parameters as {XXXX}, a line break after
{0003}; kanji codes 0x100 + n are the bank's own glyph n: the Japanese banks carry only the kanji they use). Raw codes,
nothing translated or changed: one code, one character or {XXXX}.

The writer keeps the bank's own Huffman trees (the bytes up to the first string: header, fonts, trees, context table)
and codes each string with them, then the block table; that gives the disc's bytes for the disc's text (the round
trip). A string with a code its context's tree lacks needs new trees: the layout-S2 banks (S2, S3, PD) are then
rebuilt with x5lib.encode (valid, not the disc's bytes); S1's own layout is refused (the project builds S1's text in
layout S2, TEXT_BANKS.md). The machine facts per bank (layout, sizes) are in <out>/<disc>/text_jp/manifests/."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'text'))
from common import WORK_DATA, TAGS, write_csv, read_csv, to_csv, from_csv, number, Col, info   # noqa: E402
import manifest                                                                       # noqa: E402
import x5lib                                                                          # noqa: E402

JP = dict(S1='S1JP', S2='S2JP', S3='S3JP', PD='PDJP')
HEAD = ['bank', 'index', 'id', 'text']
COLUMNS = [Col('bank', 'text', 0, desc='the text bank (X5*.BIN of the original Japanese disc)'),
           Col('index', 'u', 2, desc='the string\'s place in the bank (0 first)'),
           info('id', 'the message id the engine opens (block = id >> 8, place = id & 0xFF): the same number, in hex'),
           Col('text', 'text', 0, desc='the codes: 0x20-0x7E as characters, the base font\'s kana as kana, the others '
               '{XXXX} (kanji 0x100 + n: the bank\'s own glyph n); a line break after {0003} is ignored on reading',
               where='the bank\'s Huffman-coded strings (TEXT_BANKS.md)')]


def folder(out, tag): return os.path.join(out, tag, 'text_jp')


# The Japanese base font's kana (the same codes on all four discs): 0xA1-0xDF the JIS X 0201 half-width katakana
# (U+FF61-U+FF9F, the voicing marks 0xDE / 0xDF separate codes), hiragana at 0x86-0x8F, 0x91-0x9F and 0xE0-0xFD (the
# MSX order). Checked against readings ("ﾊﾞｯｸｱｯﾌﾟRAM", "データを..んでください" in X5SAMPLE). One code, one character:
# the CSV keeps every code.
KANA = {0xA1 + k: chr(0xFF61 + k) for k in range(0x3F)}
KANA.update(zip(range(0x86, 0x90), 'をぁぃぅぇぉゃゅょっ'))
KANA.update(zip(range(0x91, 0xA0), 'あいうえおかきくけこさしすせそ'))
KANA.update(zip(range(0xE0, 0xFE), 'たちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわん'))
KANA_CODE = {v: k for k, v in KANA.items()}
assert len(KANA_CODE) == len(KANA)


def to_text(codes):
    """x5lib.codes_to_text with the kana as characters (control codes' parameters stay {XXXX})"""
    out, params = [], 0
    for c in codes:
        if c == 0: break
        if params:
            out.append('{%04X}' % c); params -= 1
        elif 0x20 <= c <= 0x7E and c not in (0x7B, 0x7D):
            out.append(chr(c))
        elif c in KANA:
            out.append(KANA[c])
        else:
            out.append('{%04X}' % c)
            params = x5lib.CTRL_PARAMS.get(c, 0)
            if c == 3: out.append('\n')
    return ''.join(out)


def to_codes(text):
    """to_text's inverse (line breaks ignored; {XXXX} any code); the 0x0000 end added"""
    codes, i = [], 0
    while i < len(text):
        ch = text[i]
        if ch == '{':
            j = text.index('}', i)
            codes.append(int(text[i + 1:j], 16)); i = j + 1; continue
        i += 1
        if ch in '\r\n': continue
        if ch in KANA_CODE: codes.append(KANA_CODE[ch])
        elif 0x20 <= ord(ch) <= 0x7E: codes.append(ord(ch))
        else: raise ValueError(f'character {ch!r} has no code; use {{XXXX}}')
    return codes + [0]


def codebooks(x5):
    """per context: {symbol byte: bit tuple} from the bank's own trees (None: no tree)"""
    out = []
    for c in range(256):
        t = x5.tree(c)
        if t is None: out.append(None); continue
        leaves, bits = t
        book, it, li = {}, iter(bits), [0]

        def walk(path):
            if next(it):
                book[leaves[li[0]]] = path; li[0] += 1
            else:
                walk(path + (0,)); walk(path + (1,))
        walk(())
        out.append(book)
    return out


class Missing(Exception):
    pass


def encode_like(x5, strings):
    """the bank with these strings coded by its own trees (raises Missing when a code is not in them)"""
    books = codebooks(x5)
    out = bytearray(x5.d[:x5.blocks[0]])
    blocks = []
    for i, s in enumerate(strings):
        s = list(s)
        s = s[:s.index(0) + 1] if 0 in s else s + [0]
        if i % 256 == 0: blocks.append(len(out))
        w, prev = x5lib.BitWriter(), 0
        for c in s:
            hi, lo = c >> 8, c & 0xFF
            for ctx, sym in ((prev, hi), (hi, lo)):
                b = books[ctx]
                if b is None or sym not in b: raise Missing(f'string {i}: code {c:04X} (byte {sym:02X} after {ctx:02X})')
                for bit in b[sym]: w.put(bit)
            prev = lo
        body = w.bytes()
        if len(body) > x5lib.MAX_STRING_BYTES and (i != len(strings) - 1 and (i & 0xFF) != 0xFF):
            raise ValueError(f'string {i}: codes to {len(body)} bytes (> 255)')
        out.append(min(len(body), 0xFF)); out += body
    while len(out) % 16 != (4 if x5.layout == 'S1' else 0): out.append(0)    # S1's tool: 16-byte steps from +4
    boff = len(out)
    for b in blocks: out += struct.pack('>I', b + x5lib.RAM)
    struct.pack_into('>I', out, 36 if x5.layout == 'S2' else 24, boff + x5lib.RAM)
    return bytes(out)


def rows_of(name, x5):
    return [dict(bank=name, index=i, id=f'0x{i:03X}', text=to_text(s)) for i, s in enumerate(x5.strings)]


def build(x5, rows):
    """-> (bytes, how): the bank from its rows ('own trees' or 'new trees')"""
    rs = sorted(rows, key=lambda r: number(r['index']))
    for i, r in enumerate(rs):
        if number(r['index']) != i: raise ValueError(f'{x5.name}: index {r["index"]} out of order (expected {i})')
    strings = [to_codes(r["text"]) for r in rs]
    try:
        return encode_like(x5, strings), 'own trees'
    except Missing:
        if x5.layout != 'S2': raise ValueError(f'{x5.name}: a code its trees lack; S1\'s layout is not rebuilt here')
        return x5lib.encode(strings, x5.font_base, x5.font_kanji), 'new trees'


def extract(tags, out):
    report = ['Text banks of the original Japanese discs as CSV (tools/data/textbanks.py): banks, strings, the round trip']
    for tag in tags:
        src = JP[tag]
        ok = bad = n = 0
        fails = []
        for name, idx, data in x5lib.iter_x5(src):
            x5 = x5lib.X5(data, name)
            rows = rows_of(name, x5)
            n += len(rows)
            write_csv(os.path.join(folder(out, tag), name[:-4] + '.csv'), HEAD, rows)
            manifest.write(manifest.path(os.path.join(folder(out, tag), 'manifests'), name),
                           dict(disc=src, file=name, dirindex=idx, layout=x5.layout, size=len(data), strings=len(rows),
                                strings_at=x5.blocks[0], blocks_at=x5.blocks_off, blocks=len(x5.blocks)))
            _, back = from_csv(to_csv(HEAD, rows))
            try: got, how = build(x5, back)
            except Exception as e: got, how = None, f'write failed: {e}'
            if got == data: ok += 1
            else:
                bad += 1
                k = next((i for i in range(min(len(got), len(data))) if got[i] != data[i]), None) if got else None
                fails.append(f'  {name}: {how}; ' + (f'{len(got)} bytes, disc {len(data)}, first difference at {k:#x}' if got else ''))
        report.append(f'{tag} ({src}): {ok + bad} banks, {n} strings; byte-identical {ok}, differ {bad}')
        report += fails
        print(report[-1 - len(fails)], flush=True)
    return report


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('args', nargs='*', help='discs (S1 S2 S3 PD), or: build DISC BANK.csv')
    ap.add_argument('--out', default=WORK_DATA)
    ap.add_argument('-o', '--output')
    a = ap.parse_args()
    if a.args[:1] == ['build']:
        _, tag, csvp = a.args
        _, rows = read_csv(csvp)
        name = rows[0]['bank'].strip()
        data = next(d for n, _, d in x5lib.iter_x5(JP[tag]) if n == name)
        got, how = build(x5lib.X5(data, name), rows)
        with open(a.output or name, 'wb') as f: f.write(got)
        same = 'the disc\'s bytes' if got == data else 'differs from the disc'
        print(f'{name}: {len(got)} bytes ({how}); {same}')
        return 0
    tags = a.args or list(TAGS)
    report = extract(tags, a.out)
    with open(os.path.join(a.out, 'text_jp_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(report) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
