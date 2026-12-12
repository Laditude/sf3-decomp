"""The Japanese discs' English (Latin) font as a text font choice (jf1, 10 Dec 2026; the owner's JF1 A and JF2 A).

The Japanese discs' text banks carry a Latin font of their own: upright letters (capitals 11 rows against the translation's
10), made on the same 12-row cell as the translation's italic one. This module makes a font block from it for the player's
build, on the player's machine, from the player's own linked Japanese disc. NOTHING of the disc is kept in the repository:
no glyph, no font byte, no picture (the functions take the bytes in as parameters, and a test builds synthetic ones).

The block is the bank's base font, hdr[0] of an X5 text bank (tools/text/x5lib.py): 224 glyphs, codes 0x20..0xFF, 26 bytes
each (a big-endian u16 advance width, then 12 rows of u16, the top bit the left pixel). The game reads both the shapes
and the widths from it, from the bank in memory at *0x00200000 (X003 x003_char 0x06038970, x003_measure 0x06039608, the
menus' own width sums), so replacing the block in every text bank changes the font and the line breaks with no code
change and no room.

The recipe (the owner's JF1 A "the missing marks taken from the English font", JF3 1A "the English letter widths EXACTLY" and 2A
(';' and '<' from the English font too), 11 Dec 2026; this is variant (e) of jf1's pictures):
  shapes   the JP glyphs. The JP set has no `$ * = > @ [ \\ ] ^ ` { | }` and no star or arrows (0x80-0x84): those records
           are solid blocks (every row 0xFF00). Each block is replaced WHOLE (shape and width) by the same code's record
           of the English font (the bank's own: the translation's italic), so the translation's `$`, the closing quote `@`,
           the note mark `>` and the Premium Disc's star and arrows still draw.
  widths   the English font's advance for each code, EXACTLY (so every line breaks where the translation put it and no line
           grows). The earlier variant (c) widened the advance where the JP glyph's ink would touch the next glyph (advance = max(English
           advance, ink width + 1)); the build no longer offers it: make_block(widen=True) stays for tools/text/jpfont_overflow.py
           (--widen), the developer's comparison.
  also     ';' (0x3B) and '<' (0x3C): the English font's records, whole, as for the missing marks (their JP glyphs overlap the
           next letter by 6-11 px).
The result is 5,824 bytes and the 224 widths.

API (what SF3PC's installer calls too):
    jp_block_from_x5(bank_bytes)                  the JP Latin block (224 x 26 bytes, normalised) from a JP text bank's bytes;
                                                  Scenario 2 / 3 / Premium Disc banks (26-byte records) and Scenario 1's
                                                  (28-byte records, the same shapes one row lower)
    jp_block_from_disc(image)                     the same from a Japanese disc image (a .cue, a track .bin or SF3PC's folder)
    find_japanese_disc(discs)                     the first linked Japanese ORIGINAL disc of {slot: discs.identify()} -> (slot, track 1)
    make_block(jp_block, english_font)            -> (block, widths): the 5,824-byte block for a bank whose own base font is
                                                  english_font, and its 224 advance widths (codes 0x20..0xFF)
    apply_to_bank(bank_bytes, jp_block)           the bank with its base font replaced by make_block's (the same size: only the
                                                  5,824 bytes at hdr[0] change); a bank that isn't layout "S2" is refused
    bank_font(bank_bytes)                         the bank's base font (224 x 26 bytes)
    save_block(path, block) / load_block(path)    the JP block kept as a file of the build (SF3_JP_FONT names it)
    stats(jp_block, english_font)                 {gaps, widened, ...} for the build log and the tests
    is_text_bank(bytes) / is_english_font(font)   the layout "S2" text bank test, and "this font draws $ and @" (not the JP set's)
    apply_to_files(files, out_dir, jp_block, base_image=None)
                                                  the build's step: files {name: path} -> the text banks among them (and, with
                                                  base_image, the text banks of its root the files don't replace) written swapped
                                                  into out_dir and put in files; -> (swapped count, report lines)
"""
import os, struct, sys

GLYPHS, REC = 224, 26
BASE = 224 * 26
RAM = 0x00200000
CODE0 = 0x20
BLOCK_ROW = 0xFF00                      # a gap in the JP set: the solid block, every row
ENV = 'SF3_JP_FONT'                     # the file of the build's JP block (jp_block_from_disc, save_block)
ENGLISH_MARKS = (0x3B, 0x3C)            # the owner's JF3 2A (11 Dec 2026): ';' and '<' take the English font's records, like the missing marks
LATIN = range(0x20, 0x7F)


class FontError(ValueError):
    pass


def _rec(font, code):
    o = (code - CODE0) * REC
    return font[o:o + REC]


def _is_block(rec):
    return all(v == BLOCK_ROW for v in struct.unpack('>12H', rec[2:26]))


def _ink(rec):
    """the glyph's ink width in pixels: the rightmost set pixel of any row (the top bit is column 0)"""
    rows = struct.unpack('>12H', rec[2:26])
    return max((16 - ((v & -v).bit_length() - 1) for v in rows if v), default=0)


# ---- reading a JP text bank ---------------------------------------------------------------------------------------------
def _header(bank):
    if len(bank) < 0x30:
        raise FontError('not an X5 text bank (too short)')
    w = struct.unpack('>12I', bank[:48])
    if w[0] == RAM + 0x30:
        return 'S2', w[0] - RAM, None
    if w[0] == RAM + 0x24:                                       # the original Scenario 1 layout: 9-word header, 28-byte records
        ctx = w[3] - RAM
        ptrs = [struct.unpack_from('>II', bank, ctx + 8 * c) for c in range(256)] if len(bank) >= ctx + 2048 else []
        used = [min(a, b) - RAM for a, b in ptrs if b]
        if not used:
            raise FontError('Scenario 1 text bank: no context table')
        return 'S1', w[0] - RAM, min(used)
    raise FontError('not an X5 text bank (hdr[0] = 0x%08X)' % w[0])


def bank_font(bank):
    """the bank's base font: 224 x 26 bytes (layout "S2" banks)"""
    lay, off, _ = _header(bank)
    if lay != 'S2':
        raise FontError('a Scenario 1 layout bank has no 26-byte font')
    if len(bank) < off + BASE:
        raise FontError('text bank too short for its font')
    return bytes(bank[off:off + BASE])


def jp_block_from_x5(bank):
    """the JP Latin block: 224 x 26 bytes, from a JP text bank (any scenario's). Scenario 1's 28-byte records hold the same
    shapes one row lower (a blank first row): the Latin letters are brought to the 12-row cell, every other code is left as a gap
    (the English font's record is used for it)"""
    lay, off, end = _header(bank)
    if lay == 'S2':
        return bank_font(bank)
    rec = 28
    if end - off < GLYPHS * rec:
        raise FontError('Scenario 1 text bank: font table shorter than 224 glyphs')
    out = bytearray()
    for c in range(GLYPHS):
        o = off + c * rec
        w, rows = struct.unpack_from('>H', bank, o)[0], struct.unpack_from('>13H', bank, o + 2)
        if c + CODE0 not in LATIN:                      # (only the Latin letters are known to sit one row lower: the rest comes from the English font)
            out += struct.pack('>H12H', 9, *([BLOCK_ROW] * 12))
        elif rows[0]:
            raise FontError('Scenario 1 glyph 0x%02X has ink in its first row: not the Japanese Latin font' % (c + CODE0))
        else:
            out += struct.pack('>H12H', w, *rows[1:])
    return bytes(out)


def jp_block_from_disc(image):
    """the JP Latin block from a Japanese disc image (the first text bank of its root: they all carry the same font)"""
    here = os.path.dirname(os.path.abspath(__file__))
    sys.path.insert(0, os.path.join(os.path.dirname(here), 'disc'))
    import iso as iso_
    img = iso_.Iso(image)
    last = None
    for e in img.walk():
        n = e['name'].rpartition('/')[2].split(';')[0].upper()
        if not (n.startswith('X5') and n.endswith('.BIN')) or e['size'] < 0x1000:
            continue
        data = img.read(e['lba'], e['size'])
        try:
            blk = jp_block_from_x5(data)
        except FontError as ex:
            last = ex
            continue
        if not any(_is_block(_rec(blk, c)) for c in (0x24, 0x40)):      # (the JP set's gaps: `$` and `@` are solid blocks)
            raise FontError('%s: this is not the Japanese Latin font ($ and @ are drawn): a translated disc?' % os.path.basename(str(image)))
        return blk
    raise FontError('no text bank found on the disc' + (': %s' % last if last else ''))


def find_japanese_disc(discs):
    """the first linked ORIGINAL Japanese disc (not a translated image) of {slot: discs.identify() result}: (slot, track 1) or None.
    Scenario 3's first (its banks are the largest set), then Scenario 2 and the Premium Disc"""
    for s in ('S3', 'S2', 'PD'):
        d = (discs or {}).get(s) or {}
        if d.get('state') in ('ok', 'other-version') and d.get('slot') == s and not d.get('translated') and d.get('region') == 'Japan' and d.get('track1'):
            return s, d['track1']
    return None


# ---- making the block ---------------------------------------------------------------------------------------------------
def make_block(jp_block, english_font, widen=False):
    """-> (block, widths): the build's font for a bank whose own base font is ENGLISH_FONT (see the module's text).
    WIDEN False (the build's only behaviour, the owner's JF3 1A) = the English advances exactly; True = variant (c), the advance widened
    where the Japanese ink would touch the next glyph (kept for jpfont_overflow.py's comparison only). ';' and '<' are the English
    font's records (JF3 2A)"""
    if len(jp_block) != BASE or len(english_font) < BASE:
        raise FontError('both fonts are 224 x 26 bytes')
    out = bytearray(BASE)
    widths = []
    for c in range(CODE0, CODE0 + GLYPHS):
        o = (c - CODE0) * REC
        jp, en = bytes(jp_block[o:o + REC]), bytes(english_font[o:o + REC])
        if _is_block(jp) or c in ENGLISH_MARKS:                 # a gap of the JP set (and ';' '<', JF3 2A): the English record, whole
            out[o:o + REC] = en
        else:
            ew = struct.unpack('>H', en[:2])[0]
            w = max(ew, _ink(jp) + 1) if widen and c in LATIN else ew
            out[o:o + REC] = struct.pack('>H', w) + jp[2:]
        widths.append(struct.unpack('>H', out[o:o + 2])[0])
    return bytes(out), widths


def apply_to_bank(bank, jp_block, widen=False):
    """the bank with its base font made by make_block (from the bank's own font): the same length, the 5,824 bytes at hdr[0] changed"""
    lay, off, _ = _header(bank)
    if lay != 'S2':
        raise FontError('only layout "S2" banks take the font (the ported and the translated banks); this one is Scenario 1\'s original layout')
    block, _ = make_block(jp_block, bank_font(bank), widen)
    out = bytearray(bank)
    out[off:off + BASE] = block
    return bytes(out)


def stats(jp_block, english_font, widen=False):
    block, widths = make_block(jp_block, english_font, widen)
    gaps = [c for c in range(CODE0, CODE0 + GLYPHS) if _is_block(_rec(jp_block, c)) and not _is_block(_rec(english_font, c))]
    widened = [c for c in range(CODE0, CODE0 + GLYPHS) if widths[c - CODE0] > struct.unpack('>H', _rec(english_font, c)[:2])[0]]
    return {'gaps_filled': gaps, 'widened': widened, 'widths': widths}


def widths_of(font):
    return [struct.unpack('>H', _rec(font, c)[:2])[0] for c in range(CODE0, CODE0 + GLYPHS)]


# ---- the build's file -----------------------------------------------------------------------------------------------
def save_block(path, block):
    if len(block) != BASE:
        raise FontError('a block is 224 x 26 bytes')
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    with open(path, 'wb') as f:
        f.write(block)
    return path


def load_block(path=None):
    """the build's JP block (the file SF3_JP_FONT names); None when the build has none"""
    path = path or os.environ.get(ENV)
    if not path:
        return None
    b = open(path, 'rb').read()
    if len(b) != BASE:
        raise FontError('%s: not a 5,824-byte font block' % path)
    return b


# ---- the build's step -----------------------------------------------------------------------------------------------
def is_text_bank(d):
    """a layout "S2" X5 text bank: hdr[0] = RAM + 0x30 and its block table (word 9) inside the file"""
    return (len(d) >= 0x30 + BASE and struct.unpack_from('>I', d, 0)[0] == RAM + 0x30
            and RAM + 0x30 <= struct.unpack_from('>I', d, 36)[0] < RAM + len(d))


def is_english_font(font):
    """the font draws `$` and the closing quote `@` (the Japanese set has them as solid blocks): a bank of the translation, not an original Japanese one"""
    return not any(_is_block(_rec(font, c)) for c in (0x24, 0x40))


def apply_to_files(files, out_dir, jp_block, base_image=None, widen=False):
    """Puts the font in every English text bank a build writes. FILES: {disc file name: path} (changed in place: the swapped copies replace
    the paths). BASE_IMAGE: the build's base disc (a track-1 image or folder): its root's text banks that FILES doesn't replace are made too, so
    a base that already holds the English banks (a translated image) is covered like one the Patches folder fills. Original Japanese banks are
    left as they are (their font is the Japanese one already). -> (count, [report lines])"""
    os.makedirs(out_dir, exist_ok=True)
    n, skipped = 0, 0

    def one(name, data):
        nonlocal n, skipped
        if not is_text_bank(data):
            return None
        if not is_english_font(bank_font(data)):
            skipped += 1
            return None
        new = apply_to_bank(data, jp_block, widen)
        n += 1
        path = os.path.join(out_dir, name.replace('/', '_'))
        with open(path, 'wb') as f:
            f.write(new)
        return path
    for name, path in list(files.items()):
        if not name.upper().endswith('.BIN') or os.path.getsize(path) < 0x30 + BASE: continue
        p = one(name, open(path, 'rb').read())
        if p: files[name] = p
    if base_image:
        here = os.path.dirname(os.path.abspath(__file__))
        sys.path.insert(0, os.path.join(os.path.dirname(here), 'disc'))
        import iso as iso_
        img = iso_.Iso(base_image)
        for e in img.walk():
            if '/' in e['name'] or not e['name'].upper().split(';')[0].endswith('.BIN') or e['name'].split(';')[0] in files or e['size'] < 0x30 + BASE:
                continue
            nm = e['name'].split(';')[0]
            if not nm.upper().startswith('X5'): continue
            p = one(nm, img.read(e['lba'], e['size']))
            if p: files[nm] = p
    return n, ['text font: the Japanese English font put in %d text banks%s' % (n, ' (%d original Japanese text banks left as they are)' % skipped if skipped else '')]
