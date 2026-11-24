"""Item text (24 Nov 2026; decomp/include/options.h OPT_WEAPON_TEXT, the user's round 29): the item descriptions of a
text bank shortened at build time, and the element icon set every text bank carries for X003's icon codes.

Nothing of the discs' text or art is in the repository: the rules below are the project's, the words they act on and the
icons come from the player's discs when an image is built.

    python -I tools/text/item_text.py check [--mode 1|2] [--disc S3]    every bank of the disc transformed in memory: the
                                                                         sizes, the descriptions still wider than 300 px
    python -I tools/text/item_text.py bank IN OUT --mode 1|2 [--s1 S1_X017] [--s3 DIR]

**The descriptions** (messages 0x3A6 + item, items 0-299; the user, 24 Nov 2026): Critical -> Crit, Counter -> Cntr,
Attack -> Atk (not the spell Attack: "Attack L1", "(Attack,"), Defense / Defence -> Def, Agility -> Agi; in a
description that names a resistance ("res"), each element name (Fire, Ice, Spark / Spk, Wind, Light / Lght, Dark /
Drk, not a spell's "Spark L2" nor "Wind's") becomes its icon code; "Cursed" goes, and the curse shows as (mode 1) the
curse icon after the description's first "- " or (mode 2) the item's name in colour 18 (purple, X003's extra colours:
messages 0x51C + item wrapped in {0008}{0013} ... {0008}{0008}).

**The icon set** (ICON_CODE0 + k: 0 fire, 1 ice, 2 spark, 3 wind, 4 light, 5 dark, 6 curse; 7 earth has none yet): the
first six are Scenario 1's status-window element icons (S1's X017.BIN, the word-LZSS stream at 0x66E8: six 16 x 16
icons, a byte a pixel, colours of CRAM bank 0, the same 25 colours in S3's X003 palette), the seventh S3's Curse status
icon (the menus module's status icons, X021 data word 2, X017's offsets 0x0608D868 [8]). In each bank as its kanji
table (the translated banks have none): ICON_MAGIC, the count, the LUT rows, each icon's row, the rows (16 entries,
0x2000 | CRAM index: sprite type 4, priority 1, as the text's own LUTs), then each icon as a 16 x 16 4-bit texture of
LUT entries. X003 (x003_char, OPT_ELEMENT_ICONS) draws code ICON_CODE0 + k from it when *0x0020000C starts with
ICON_MAGIC (decomp/include/text_icons.h); a bank without the block (the Japanese text, a build without the switch)
never shows those codes.
"""
import os, re, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'disc'), os.path.join(HERE, '..', 'data')]
import x5lib                                    # noqa: E402

ICON_MAGIC = b'ELIC'
ICON_CODE0 = 0x100
ICONS = ('fire', 'ice', 'spark', 'wind', 'light', 'dark', 'curse')
ICON = {n: ICON_CODE0 + k for k, n in enumerate(ICONS)}
S1_STREAM = 0x66E8                              # S1's X017.BIN: the element icons (S1 US and its translation)
ST_ICONS_WORD = 0x18                            # X021's data word 2 (base 0x06068000): the status icons image
ST_OFFS = 0x0608D868 - 0x06088000               # X017's status icon offsets (11 words)
CURSE = 8
DESC, NAME, ITEMS = 0x3A6, 0x51C, 300
COLOUR_PURPLE = 18                              # X003's extra colour 18 (text_icons.h)
LUT_ROW0 = 19                                   # the icon LUT rows in X003's table (text_icons.h ICON_ROW0)
LUT_ROWS = 4                                    # rows 19-22


def lzss_words(data, off):
    import lzss
    w, end = lzss.decode(data, off)
    return b''.join(struct.pack('>H', x) for x in w)


def s1_element_icons(x017):
    """S1's six element icons (256 bytes each) from its X017.BIN, or None when the stream is not there"""
    try:
        b = lzss_words(x017, S1_STREAM)
    except Exception:
        return None
    if len(b) != 6 * 256: return None
    return [b[k * 256:(k + 1) * 256] for k in range(6)]


def s3_curse_icon(x021, x017):
    """S3's Curse status icon (256 bytes) from the S3 disc's X021.BIN and X017.BIN"""
    img = struct.unpack_from('>I', x021, ST_ICONS_WORD)[0] - 0x06068000
    off = struct.unpack_from('>I', x017, ST_OFFS + 4 * CURSE)[0]
    b = lzss_words(x021, img + off)
    if len(b) != 256: raise ValueError('the Curse status icon is not 16 x 16')
    return b


def icon_block(icons):
    """the bank's icon block (a multiple of 24 bytes: the kanji table's glyph size) from 8-bit icons"""
    cols = [sorted(set(i) - {0}) for i in icons]
    if any(len(c) > 14 for c in cols): raise ValueError('an icon of more than 14 colours')
    rows, row_of = [], []
    for c in cols:                              # greedy: the first row whose colours with this icon's stay within 14
        for r, s in enumerate(rows):            # (entry 15 is VDP1's end code: X003's sprites keep end codes on)
            if len(s | set(c)) <= 14:
                s |= set(c); row_of.append(r); break
        else:
            rows.append(set(c)); row_of.append(len(rows) - 1)
    if len(rows) > LUT_ROWS: raise ValueError(f'the icons need {len(rows)} LUT rows, {LUT_ROWS} are free')
    luts = [[0] + sorted(s) for s in rows]
    out = bytearray(ICON_MAGIC + bytes([len(icons), len(rows), 0, 0]))
    out += bytes(row_of + [0xFF] * (8 - len(row_of)))
    for l in luts:
        out += struct.pack('>16H', *([0x2000 | i for i in l] + [0] * (16 - len(l))))
    for k, i in enumerate(icons):
        idx = {c: n for n, c in enumerate(luts[row_of[k]])}
        px = [idx[v] for v in i]
        out += bytes((px[p] << 4) | px[p + 1] for p in range(0, 256, 2))
    while len(out) % x5lib.KANJI_GLYPH_SIZE: out.append(0)
    return bytes(out)


# ---- the descriptions ----------------------------------------------------------------------------------------------
ABBREV = [(re.compile(r'\bCritical\b'), 'Crit'), (re.compile(r'\bCounter\b'), 'Cntr'),
          (re.compile(r'(?<!\()\bAttack\b(?!\s*L\d)'), 'Atk'), (re.compile(r'\bDefen[cs]e\b'), 'Def'),
          (re.compile(r'\bAgility\b'), 'Agi')]
ELEMENT = re.compile(r"\b(Fire|Ice|Spark|Spk|Wind|Light|Lght|Dark|Drk)\b(?!\s*L\d|')")
ELEMENT_ICON = dict(Fire='fire', Ice='ice', Spark='spark', Spk='spark', Wind='wind', Light='light', Lght='light',
                    Dark='dark', Drk='dark')
CURSED = re.compile(r',\s*Cursed\b|\bCursed\s*,\s*|\s*\bCursed\b')


def describe(text, mode, icons=True):
    """one description in x5lib's text form -> (the new text, cursed)"""
    t = text
    for rx, s in ABBREV: t = rx.sub(s, t)
    if icons and 'res' in t:
        t = ELEMENT.sub(lambda m: '{%04X}' % ICON[ELEMENT_ICON[m.group(1)]], t)
    cursed = bool(re.search(r'\bCursed\b', t))
    if cursed:
        t = CURSED.sub('', t, count=1)
        if mode == 1 and icons:
            i = t.find('- ')
            t = t[:i + 2] + '{%04X}' % ICON['curse'] + t[i + 2:] if i >= 0 else '{%04X}' % ICON['curse'] + t
    return t, cursed


def transform(strings, mode, icons=True):
    """a bank's strings (lists of codes) -> (the new strings, {item: (old, new)})"""
    out = [list(s) for s in strings]
    changed = {}
    for item in range(ITEMS):
        k = DESC + item
        if k >= len(out): break
        old = x5lib.codes_to_text(out[k])
        new, cursed = describe(old, mode, icons)
        if new != old:
            out[k] = x5lib.text_to_codes(new)
            changed[item] = (old, new)
        if cursed and mode == 2 and NAME + item < len(out):
            name = x5lib.codes_to_text(out[NAME + item])
            out[NAME + item] = x5lib.text_to_codes('{0008}{%04X}%s{0008}{0008}' % (COLOUR_PURPLE + 1, name))
    return out, changed


def bank(data, mode, block, name=''):
    """a bank's bytes -> (the new bank's bytes, {item: (old, new)}); a bank with kanji of its own (the original Japanese
    text) or not in layout S2 comes back as it is"""
    x = x5lib.X5(data, name)
    if x.layout != 'S2' or x.kanji_count: return bytes(data), {}
    strings, changed = transform(x.strings, mode, icons=block is not None)
    out = x5lib.encode(strings, x.font_base, block or b'')
    out, _ = x5lib.compact(out, name)          # the context table to its last used context (the room the block takes)
    y = x5lib.X5(out, name)
    strip = lambda s: list(s[:s.index(0)] if 0 in s else s)
    if [strip(s) for s in y.strings] != [strip(s) for s in strings]:
        raise ValueError(f'{name}: the shortened bank does not decode as written')
    return out, changed


# ---- widths (the check) ---------------------------------------------------------------------------------------------
def widths(font):
    return {c: struct.unpack_from('>H', font, (c - 32) * 26)[0] for c in range(32, 256)}


def text_width(codes, w):
    """the width x003_measure gives (one line; codes above 255 14 wide)"""
    n, i = 0, 0
    while i < len(codes):
        c = codes[i]
        if c == 0: break
        if c in (8, 9, 10, 11, 12, 15, 17): i += 2; continue
        if c in (14, 28): i += 3; continue
        if c > 31: n += 14 if c > 255 else w.get(c, 0)
        i += 1
    return n


def rank_text(row):
    L = lambda r: '-' if r == 0 else 'S' if r > 3 else chr(ord('D') - r)
    return ' (%s/%s)' % (L(row[8]), L(row[9]))


def with_ranks(codes, row):
    """the description as x003_expand shows it with WEAPON_RANK: the ranks before the first space or at the end"""
    s = list(codes[:codes.index(0)] if 0 in codes else codes)
    r = [ord(c) for c in rank_text(row)]
    i = s.index(32) if 32 in s else len(s)
    return s[:i] + r + s[i:]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('what', choices=('check', 'bank'))
    ap.add_argument('args', nargs='*')
    ap.add_argument('--mode', type=int, default=1)
    ap.add_argument('--disc', default='S3')
    ap.add_argument('--s1', help='S1\'s X017.BIN (the element icons)')
    ap.add_argument('--items', help='S3\'s X002.BIN (the item rows for the ranks; default from the disc)')
    a = ap.parse_args()
    iso, ents = x5lib.disc_files(x5lib.DISCS[a.disc])
    byname = {e['name'].split(';')[0]: e for e in ents}
    rd = lambda n: iso.read(byname[n]['lba'], byname[n]['size'])
    s1 = open(a.s1, 'rb').read() if a.s1 else None
    if s1 is None:
        try:
            i1, e1 = x5lib.disc_files(x5lib.DISCS['S1'])
            s1 = next(i1.read(e['lba'], e['size']) for e in e1 if e['name'].startswith('X017.BIN'))
        except Exception:
            s1 = None
    els = s1_element_icons(s1) if s1 else None
    block = icon_block(els + [s3_curse_icon(rd('X021.BIN'), rd('X017.BIN'))]) if els else None
    print('icon block:', len(block) if block else 'none (no S1 icons)')
    x002 = rd('X002.BIN')
    rows = [x002[0x0602D54C - 0x0602A000 + 24 * i:0x0602D54C - 0x0602A000 + 24 * (i + 1)] for i in range(ITEMS)]
    if a.what == 'bank':
        src, dst = a.args
        out, ch = bank(open(src, 'rb').read(), a.mode, block, os.path.basename(src))
        open(dst, 'wb').write(out)
        print(f'{src}: {len(ch)} descriptions changed, {os.path.getsize(src)} -> {len(out)} bytes')
        return
    over, total, big = None, 0, []
    for e in ents:
        n = e['name'].split(';')[0]
        if not n.startswith('X5'): continue
        d = iso.read(e['lba'], e['size'])
        x = x5lib.X5(d, n)
        out, ch = bank(d, a.mode, block, n)
        plain = x5lib.encode(x.strings, x.font_base, b'')
        total += 1
        big.append((n, len(d), len(plain), len(out), len(out) - len(d), -(-len(d) // 2048) * 2048 - len(out)))
        if over is None:
            w = widths(x.font_base)
            y = x5lib.X5(out, n)
            over = []
            for item in range(ITEMS):
                if not (10 <= rows[item][2] <= 99): continue
                c0 = with_ranks(x.strings[DESC + item], rows[item])
                c1 = with_ranks(y.strings[DESC + item], rows[item])
                w0, w1 = text_width(c0, w), text_width(c1, w)
                over.append((item, w0, w1, x5lib.codes_to_text(c1)))
    print(f'{total} banks: name, disc size, re-encoded as is, transformed, growth, room left in its last sector')
    for r in sorted(big, key=lambda r: -r[3])[:12]: print('  ', r)
    print('largest transformed bank:', max(big, key=lambda r: r[3])[:4], ' growth max', max(r[4] for r in big),
          ' banks past their sectors:', sum(1 for r in big if r[5] < 0))
    o0 = [r for r in over if r[1] > 300]
    o1 = [r for r in over if r[2] > 300]
    print(f'weapons: {len(over)}; wider than 300 px with the ranks: before {len(o0)}, after {len(o1)}')
    for r in sorted(o1, key=lambda r: -r[2]): print('   %3d %3d -> %3d  %s' % r)


if __name__ == '__main__':
    main()
