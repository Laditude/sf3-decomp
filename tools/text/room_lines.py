"""The one Gabriel's room's lines of S1 and S2 in S3's room text (28 Nov 2026, DECISIONS round 52; docs/ENGINE_NOTES.md "The one
Gabriel's room"): the all-in-one Definitive plays every campaign's opening in S3's room (decomp/s3/scenes/x1dream.c), so
S3's room text bank (X5DREAM) needs the lines S1's and S2's own rooms say. They are the player's disc text, so nothing of
it is in the repository: data/text/room_lines.csv names, for each new id of S3's bank, the disc (S1 or S2), the line's id on
that disc and an edit (a run of codes replaced by another, any length: S1's Load closing lines take the leader's name code,
0x10, in place of Synbios's {0011}{0001}; S2's third name prompt has {0011}{0020} changed to {0011}{0008}; the Synchronology's
opening line 6 (owner line 9) gets the owner's comma after "Well"); this step reads the lines from the player's discs at build time.
Source NEW (13 Dec 2026): the owner's own words for the Synchronology's opening (ids 0x9FF-0xA05), kept in the csv's `text` column
(x5lib.text_to_codes: ASCII, {0001} a new page, {0002} the end, {0003} a new line, {0005} a pause; "..." then {0005} for the
owner's ellipsis, as the game's lines); status `owner`. They are checked on their own: only 0x20-0x7E (not ` { }) and the codes
1, 2, 3 and 5, a glyph the room bank's font draws, each line at most 303 px wide (x5lib glyph widths; the 304 px window limit
of tools/text/jpfont_overflow.py less one), the text ends with {0002}.

    python -I tools/text/room_lines.py list                       the ids and sources
    python -I tools/text/room_lines.py build S3_X5DREAM.BIN OUT   the bank with the lines (from the discs x5lib.DISCS names)

build(): the source banks are S1's X5DREAM and S2's X5JINMEI (S2's room text). Each line's codes are checked against S3's bank
before it is added: every code of 0x20-0xFF (not a control code's parameter) must be a glyph of S3's base font that is drawn
(a non-zero width and, but for the space, any pixel), and the shape is compared with the source bank's own glyph where the source has the same
glyph layout (a different shape is reported, not an error: the codes mean the same letter); a code of 0x100 and up
(a kanji) must be the same 12 x 12 bitmap in both banks. Any other code stops the build. The lines are appended at their ids
(the bank's next ids, in order: checked), the bank is encoded again with its own fonts (x5lib.encode) and laid out tight when
the place asks for it (x5lib.compact); every string of the result decodes as it was written. Returns (bytes, report lines).
"""
import os, sys, csv, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x5lib

ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
LINES = os.path.join(ROOT, 'data', 'text', 'room_lines.csv')
SOURCES = {'S1': 'X5DREAM.BIN', 'S2': 'X5JINMEI.BIN'}      # the disc file each source's lines are in
TARGET = 'X5DREAM.BIN'


def rows(path=LINES):
    with open(path, encoding='utf-8', newline='') as f:
        out = list(csv.DictReader(f))
    for r in out:
        r['id'] = int(r['id'], 0)
        r['disc_id'] = int(r['disc_id'], 0) if r['disc_id'].strip() else None
        r['text'] = r.get('text') or ''
        e = r['edit'].strip()
        r['edit'] = ([int(x, 16) for x in e.split('>')[0].split()], [int(x, 16) for x in e.split('>')[1].split()]) if e else None
    return out


def source_banks():
    """{'S1': X5, 'S2': X5} from the player's discs (x5lib.DISCS; SF3_DISCS names them in a build)"""
    got = {}
    for tag, name in SOURCES.items():
        iso, files = x5lib.disc_files(tag)
        f = [e for e in files if e['name'] == name]
        if len(f) != 1:
            sys.exit(f'room_lines: {name} is not on the {tag} disc')
        got[tag] = x5lib.X5(iso.read(f[0]['lba'], f[0]['size']), f'{tag} {name}')
    return got


def glyph(x, code):
    """a base font glyph's bytes (26: u16 width, 12 rows) of a layout S2 bank, or None"""
    if x.layout != 'S2':
        return None
    o = (code - 0x20) * x5lib.BASE_GLYPH_SIZE
    return x.font_base[o:o + x5lib.BASE_GLYPH_SIZE]


def is_block(g):
    """a base glyph whose 12 rows are all the same and not empty: the solid block S3's font has at 15 codes (tools/builder/fontlib.py)"""
    rows_ = [bytes(g[2 + 2 * i:4 + 2 * i]) for i in range(12)]
    return len(g) >= x5lib.BASE_GLYPH_SIZE and any(rows_[0]) and all(r == rows_[0] for r in rows_)


def giggle(codes):
    """(13 Dec 2026) the original US S1 disc writes "*giggle*" with 0x2A, a solid block in S3's font; the translation's own
    convention is "-giggle-" (0x2D, as S3's 0x96A): 0x2A becomes 0x2D outside control codes' parameters"""
    out, params = [], 0
    for c in codes:
        if params:
            params -= 1
        elif c < 0x20:
            params = x5lib.CTRL_PARAMS.get(c, 0)
        elif c == 0x2A:
            c = 0x2D
        out.append(c)
    return out


NEW_CTRL = (1, 2, 3, 5)                    # the codes owner text may use: page, end, line, pause
MAX_LINE_PX = 303                          # a window is its widest line + 1 and the screen clamp is 304 (jpfont_overflow.py LIMIT)


def check_new(codes, dst, key):
    """owner text (source NEW): printable ASCII but ` { }, the codes of NEW_CTRL, each line within MAX_LINE_PX, ends with 2"""
    codes = list(codes[:-1]) if codes and codes[-1] == 0 else list(codes)
    if not codes or codes[-1] != 2:
        sys.exit(f'room_lines: {key}: owner text must end with {{0002}}')
    cur = 0
    for c in codes:
        if c in (1, 2, 3):
            cur = 0
            continue
        if c == 5:
            continue
        if not 0x20 <= c <= 0x7E or c in (0x60, 0x7B, 0x7D):
            sys.exit(f'room_lines: {key}: code 0x{c:02X} is not allowed in owner text (0x20-0x7E but ` {{ }}, and the codes {NEW_CTRL})')
        g = glyph(dst, c)
        if g is None or g[0] << 8 | g[1] == 0 or (c != 0x20 and not any(g[2:])):
            sys.exit(f'room_lines: {key}: code 0x{c:02X} ({chr(c)}) is not drawn in the room bank\'s font')
        if is_block(g):
            sys.exit(f'room_lines: {key}: code 0x{c:02X} ({chr(c)}) is a solid block in the room bank\'s font')
        cur += g[0] << 8 | g[1]
        if cur > MAX_LINE_PX:
            sys.exit(f'room_lines: {key}: a line is {cur} px wide (most {MAX_LINE_PX}) at "{chr(c)}"')


def check_codes(codes, src, dst, key, rep):
    """every code of a line usable in dst's fonts; control codes' parameters skipped. SRC None: owner text (check_new)"""
    if src is None:
        check_new(codes, dst, key)
        return
    params = 0
    for c in codes:
        if c == 0:
            break
        if params:
            params -= 1
            continue
        if c < 0x20:
            params = x5lib.CTRL_PARAMS.get(c, 0)
            continue
        if c < 0x100:
            g = glyph(dst, c)
            if g is None or len(g) < x5lib.BASE_GLYPH_SIZE or g[0] << 8 | g[1] == 0 or (c != 0x20 and not any(g[2:])):
                sys.exit(f'room_lines: {key}: code 0x{c:02X} ({chr(c) if 0x20 <= c < 0x7F else "?"}) is not drawn in the room bank\'s font')
            if is_block(g):
                sys.exit(f'room_lines: {key}: code 0x{c:02X} is a solid block in the room bank\'s font (the US disc\'s "*" in "*giggle*" is one)')
            sg = glyph(src, c)
            if sg is not None and sg != g:
                rep['shape'].add(c)
            continue
        n = c - 0x100
        a, b = src.font_kanji[n * 24:n * 24 + 24], dst.font_kanji[n * 24:n * 24 + 24]
        if len(a) < 24 or a != b:
            sys.exit(f'room_lines: {key}: kanji 0x{c:X} is not the same bitmap in the room bank')


def build(target, limit=None, table=None, banks=None):
    """the room bank TARGET (bytes) with the lines appended -> (new bytes, [report lines]). LIMIT: the bank's largest size
    (bytes; None: no limit beyond the 64 KB X5 area), laid out tight when it is longer"""
    table = rows() if table is None else table
    banks = source_banks() if banks is None else banks
    dst = x5lib.X5(target, 'S3 ' + TARGET)
    if dst.layout != 'S2':
        sys.exit('room_lines: the room bank is not layout S2')
    strings = [list(s) for s in dst.strings]
    rep = {'shape': set()}
    for r in sorted(table, key=lambda r: r['id']):
        if r['id'] != len(strings):
            sys.exit(f'room_lines: id 0x{r["id"]:X}, but the room bank\'s next id is 0x{len(strings):X} '
                     f'(S3\'s X5DREAM has another number of strings than the build expects)')
        if r['source'] == 'NEW':
            if r['disc_id'] is not None or r['edit'] or not r['text']:
                sys.exit(f'room_lines: id 0x{r["id"]:X}: a NEW line has text and no disc id or edit')
            codes = x5lib.text_to_codes(r['text'])[:-1]
            check_codes(codes + [0], None, dst, f'0x{r["id"]:X} (NEW)', rep)
            strings.append(codes + [0])
            continue
        if r['text']:
            sys.exit(f'room_lines: id 0x{r["id"]:X}: only a NEW line has text')
        src = banks[r['source']]
        if r['disc_id'] >= len(src.strings):
            sys.exit(f'room_lines: {r["source"]} has no line 0x{r["disc_id"]:X}')
        codes = list(src.strings[r['disc_id']])
        codes = codes[:codes.index(0)] if 0 in codes else codes
        if r['edit']:
            a, b = r['edit']
            at = [i for i in range(len(codes) - len(a) + 1) if codes[i:i + len(a)] == a]
            if len(at) != 1:
                sys.exit(f'room_lines: id 0x{r["id"]:X}: the edit {a} is in {r["source"]} line 0x{r["disc_id"]:X} {len(at)} times (want 1)')
            codes = codes[:at[0]] + b + codes[at[0] + len(a):]
        codes = giggle(codes)
        check_codes(codes, banks[r['source']], dst, f'0x{r["id"]:X} ({r["source"]} 0x{r["disc_id"]:X})', rep)
        strings.append(codes + [0])
    out = x5lib.encode(strings, dst.font_base, dst.font_kanji)
    y = x5lib.X5(out, 'S3 room bank with the lines')
    strip = lambda s: list(s[:s.index(0)] if 0 in s else s)
    if [strip(s) for s in y.strings] != [strip(s) for s in strings]:
        sys.exit('room_lines: the room bank with the lines does not decode as written')
    lines = [f'room lines: {len(table)} lines of S1 and S2 and the owner\'s (data/text/room_lines.csv) appended to S3\'s {TARGET} at ids '
             f'0x{table[0]["id"]:X}-0x{table[-1]["id"]:X}: {len(target)} -> {len(out)} bytes']
    if limit is not None and x5lib.RAM + len(out) > limit:
        out, kept = x5lib.compact(out, TARGET)
        lines.append(f'  laid out tight (x5lib.compact: {kept} of 256 context entries) -> {len(out)} bytes')
    if x5lib.RAM + len(out) > x5lib.RAM + x5lib.X5_RAM_LIMIT:
        sys.exit(f'room_lines: the room bank is {len(out)} bytes, past the X5 area ({x5lib.X5_RAM_LIMIT})')
    if limit is not None and x5lib.RAM + len(out) > limit:          # (13 Dec 2026, review) as rename_names.apply: still past the directory table
        sys.exit(f'room_lines: the room bank is {len(out)} bytes with the lines, past the directory table\'s place (0x{limit:X})')
    if rep['shape']:
        lines.append('  note: the glyph shape differs from the source bank\'s for codes '
                     + ' '.join(chr(c) if 0x20 <= c < 0x7F else hex(c) for c in sorted(rep['shape'])) + ' (same letters, S3\'s font draws them)')
    return out, lines


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('what', choices=('list', 'build'))
    ap.add_argument('target', nargs='?')
    ap.add_argument('out', nargs='?')
    a = ap.parse_args()
    if a.what == 'list':
        for r in rows():
            print(f'0x{r["id"]:X}: {r["source"]} ' + (f'0x{r["disc_id"]:X}' if r['disc_id'] is not None else r['status']) + f' {r["edit"] or ""} {r["note"]}')
        return
    new, rep = build(open(a.target, 'rb').read())
    open(a.out, 'wb').write(new)
    print('\n'.join(rep))


if __name__ == '__main__':
    main()
