"""Item text (24 Nov 2026; decomp/include/options.h OPT_WEAPON_TEXT, the user's round 29): the item descriptions of a
text bank shortened at build time, and the element icon set every text bank carries for X003's icon codes.

Nothing of the discs' text or art is in the repository: the rules below are the project's, the words they act on and the
icons come from the player's discs when an image is built.

    python -I tools/text/item_text.py check [--mode 1|2] [--disc S3]    every bank of the disc transformed in memory: the
                                                                         sizes, the descriptions still wider than 300 px
    python -I tools/text/item_text.py bank IN OUT --mode 1|2 [--s1 S1_X017] [--s3 DIR]

**The descriptions** (round 32 rewording: PRE, RESIST below; messages 0x3A6 + item, items 0-299; the user, 24 Nov 2026): Critical -> Crit, Counter -> Cntr,
Attack -> Atk (not the spell Attack: "Attack L1", "(Attack,"), Defense / Defence -> Def, Agility -> Agi; no space before
a value's sign in every description (round 35: "Atk +5" -> "Atk+5", NOSPACE); in a
description that names a resistance ("res"), each element name (Fire, Ice, Spark / Spk, Wind, Light / Lght, Dark /
Drk, not a spell's "Spark L2" nor "Wind's") becomes its icon code; "Cursed" goes, and the curse shows as (mode 1) the
curse icon after the description's first "- " or (mode 2) the item's name in colour 18 (purple, X003's extra colours:
messages 0x51C + item wrapped in {0008}{0013} ... {0008}{FFFF}: the end returns to the colour before the name, x003_expand / x003_print_codes).

**The icon set** (ICON_CODE0 + k: 0 fire, 1 ice, 2 spark, 3 wind, 4 light, 5 dark, 6 curse, 7 earth (a stand-in made from S3's Mithril item icon,
or the owner's Negate tile when given: tools/text/earth_icon.py, whose added colours the block lists and X003 writes to colour RAM): the
first six are Scenario 1's status-window element icons (S1's X017.BIN, the word-LZSS stream at 0x66E8: six 16 x 16
icons, a byte a pixel, colours of CRAM bank 0, the same 25 colours in S3's X003 palette), the seventh S3's Curse status
icon (the menus module's status icons, X021 data word 2, X017's offsets 0x0608D868 [8]). In each bank as its kanji
table (the translated banks have none): ICON_MAGIC, the count, the LUT rows, each icon's row, the rows (16 entries,
0x2000 | CRAM index: sprite type 4, priority 1, as the text's own LUTs), then each icon as a 16 x 16 4-bit texture of
LUT entries. X003 (x003_char, OPT_ELEMENT_ICONS) draws code ICON_CODE0 + k from it when *0x0020000C starts with
ICON_MAGIC (decomp/include/text_icons.h); a bank without the block (the Japanese text, a build without the switch)
never shows those codes.

**The alternates** (12 Dec 2026, the PC: the owner's JF3b A, "Item descriptions" a row of its own that applies at once). A PC install's
banks are made once, with the edition's choice; the row's other choices come from a table of the same texts in every form. With
SF3_ITEM_TEXT_ALT=1 in the environment (SF3PC's installer sets it) each run of banks_files writes <its out folder>_alt.txt beside that
folder (alt_lines: what the banks' own descriptions and names become in each mode, with and without the icons), and every bank that has
the room gets the icon block, WEAPON_TEXT and RESISTANCE_ICONS on or off, so a choice made later has its icons. Nothing without it.
"""
import os, re, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'disc'), os.path.join(HERE, '..', 'data')]
import x5lib                                    # noqa: E402
import shared_lines                             # noqa: E402

ICON_MAGIC = b'ELIC'
ICON_CODE0 = 0x100
ICONS = ('fire', 'ice', 'spark', 'wind', 'light', 'dark', 'curse', 'earth', 'poison')     # poison: OPT_POISON_ELEMENT's ninth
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


def icon_block(icons, extra=()):
    """the bank's icon block (a multiple of 24 bytes: the kanji table's glyph size) from 8-bit icons. EXTRA: [(CRAM index,
    15-bit colour word)] the draw writes to colour RAM first (the Earth icon's added colours): the count at +6, the pairs
    (u16 index, u16 word) after the last icon. (6 Dec 2026, the Poison element, OPT_POISON_ELEMENT) a ninth icon (the Poison
    icon) keeps its row at +7 (0 in a block of eight, as before); an icon given as None is one the block leaves out (row 0xFF,
    128 zero bytes: X003 draws nothing for it, X017 prints its word): the Earth icon without the owner's tile when the Poison
    icon follows it"""
    if len(icons) > 9: raise ValueError(f'{len(icons)} icons: the block holds nine at most')
    cols = [sorted(set(i) - {0}) if i is not None else None for i in icons]
    if any(c is not None and len(c) > 14 for c in cols): raise ValueError('an icon of more than 14 colours')
    rows, row_of = [], []
    for c in cols:                              # greedy: the first row whose colours with this icon's stay within 14
        if c is None: row_of.append(0xFF); continue
        for r, s in enumerate(rows):            # (entry 15 is VDP1's end code: X003's sprites keep end codes on)
            if len(s | set(c)) <= 14:
                s |= set(c); row_of.append(r); break
        else:
            rows.append(set(c)); row_of.append(len(rows) - 1)
    if len(rows) > LUT_ROWS: raise ValueError(f'the icons need {len(rows)} LUT rows, {LUT_ROWS} are free')
    luts = [[0] + sorted(s) for s in rows]
    out = bytearray(ICON_MAGIC + bytes([len(icons), len(rows), len(extra), row_of[8] if len(icons) > 8 else 0]))
    out += bytes(row_of[:8] + [0xFF] * (8 - len(row_of[:8])))
    for l in luts:
        out += struct.pack('>16H', *([0x2000 | i for i in l] + [0] * (16 - len(l))))
    for k, i in enumerate(icons):
        if i is None:
            out += bytes(128); continue
        idx = {c: n for n, c in enumerate(luts[row_of[k]])}
        px = [idx[v] for v in i]
        out += bytes((px[p] << 4) | px[p + 1] for p in range(0, 256, 2))
    for i, w in extra: out += struct.pack('>HH', i, w)
    while len(out) % x5lib.KANJI_GLYPH_SIZE: out.append(0)
    return bytes(out)


# ---- the descriptions ----------------------------------------------------------------------------------------------
# the user's round 32 rewording (24 Nov 2026), before the abbreviations
PRE = [(re.compile(r'\(Attack,Support,-HP\) if used'), 'Use: Training L3'),   # the Whip: no spell has this effect
       (re.compile(r'\b(?:Special|Sp) (?:Attack|Atk)\b'), 'S.Atk'),
       (re.compile(r'(\d) (HP|MP)\b'), r'\1\2'),
       (re.compile(r'\bregen (\d+(?:HP|MP))'), r'\1/turn'),
       (re.compile(r'\brandom Summon if used'), 'Use: ???'),                  # the Beak (item 253), the user's answer 24 Nov
       (re.compile(r'(- |,\s*|^(?!.*- ))([^,]*?) if used'), r'\1Use: \2')]
RESIST = re.compile(r'\s*\bres(?:ist)?\b(?!\s*L\d)(?:\s+(?=[+-]))?')     # the icons say it (not the spell "Resist L2")
ICON_CODE = re.compile(r'\{01[0-6][0-9A-F]\}')
ABBREV = [(re.compile(r'\bCritical\b'), 'Crit'), (re.compile(r'\b(?:Counter|Ctr)\b'), 'Cntr'),
          (re.compile(r'(?<!\()\bAttack\b(?!\s*L\d)'), 'Atk'), (re.compile(r'\bDefen[cs]e\b'), 'Def'),
          (re.compile(r'\bAgility\b'), 'Agi')]
ELEMENT = re.compile(r"\b(Fire|Ice|Spark|Spk|Wind|Light|Lght|Dark|Drk)\b(?!\s*L\d|')")
ELEMENT_ICON = dict(Fire='fire', Ice='ice', Spark='spark', Spk='spark', Wind='wind', Light='light', Lght='light',
                    Dark='dark', Drk='dark')
# Crit and Cntr together (after ABBREV; the user's answer, 24 Nov): the same value "Crit/Cntr+5", else "Crit+4, Cntr+5"
CRIT_CNTR = re.compile(r'\bCrit\s*\+(\d+)\s*,\s*Cntr\s*\+(\d+)')
CURSED = re.compile(r',\s*Cursed\b|\bCursed\s*,\s*|\s*\bCursed\b')
# no space before a value's sign (the user, round 35, 25 Nov 2026: "No space everywhere."): "Atk +5" -> "Atk+5",
# "{0104} +10" -> "{0104}+10"; not after a dash ("Ring - -30" would keep its separator)
NOSPACE = re.compile(r'(?<=[^\s-])\s+(?=[+-]\d)')


def describe(text, mode, icons=True):
    """one description in x5lib's text form -> (the new text, cursed)"""
    t = text
    for rx, s in PRE: t = rx.sub(s, t)
    for rx, s in ABBREV: t = rx.sub(s, t)
    t = CRIT_CNTR.sub(lambda m: 'Crit/Cntr+' + m.group(1) if m.group(1) == m.group(2)
                      else 'Crit+%s, Cntr+%s' % m.groups(), t)
    if icons and 'res' in t:
        t = ELEMENT.sub(lambda m: '{%04X}' % ICON[ELEMENT_ICON[m.group(1)]], t)
        if ICON_CODE.search(t): t = RESIST.sub('', t)
    cursed = bool(re.search(r'\bCursed\b', t)) and (mode == 2 or icons)   # (mode 1 without the icons keeps the word)
    if cursed:
        t = CURSED.sub('', t, count=1)
        if mode == 1 and icons:
            i = t.find('- ')
            t = t[:i + 2] + '{%04X}' % ICON['curse'] + t[i + 2:] if i >= 0 else '{%04X}' % ICON['curse'] + t
    t = NOSPACE.sub('', t)
    return t, cursed


def purple(name):
    """a cursed item's name (codes) in colour 18 (mode 2)"""
    return x5lib.text_to_codes('{0008}{%04X}%s{0008}{FFFF}' % (COLOUR_PURPLE + 1, x5lib.codes_to_text(name)))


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
            out[NAME + item] = purple(out[NAME + item])
    return out, changed


# ---- the alternates (the PC's Item descriptions row; the head of this file) -----------------------------------------
ALT_ENV = 'SF3_ITEM_TEXT_ALT'

def alt_on():
    """(13 Dec 2026, review) the alternates asked for: SF3_ITEM_TEXT_ALT set to anything but empty, 0, no or off"""
    return os.environ.get(ALT_ENV, '').strip().lower() not in ('', '0', 'no', 'off', 'false')

ALT_HEAD = 'sf3-itemtext 1'
ALT = None                                      # the pairs of the run (banks_files): {(item, description codes, name codes)}


def _cut(s):
    return tuple(s[:s.index(0)] if 0 in s else s)


def alt_note(strings):
    """a bank's descriptions and names, as they are before the step, into ALT"""
    if ALT is None: return
    for item in range(ITEMS):
        if NAME + item >= len(strings): break
        ALT.add((item, _cut(strings[DESC + item]), _cut(strings[NAME + item])))


def alt_lines(pairs):
    """'D|N ITEM AS_IS CURSE_ICON PURPLE CURSE_ICON_NO_ICONS PURPLE_NO_ICONS': a description's (D) or a name's (N) codes in hex, 4 digits
    each, in each mode with and without the bank's icon block ('=': as AS_IS; '-': no codes). Only the texts some mode changes"""
    hexa = lambda c: ''.join('%04X' % (x & 0xFFFF) for x in c) or '-'
    out = set()
    for item, desc, name in pairs:
        n = NAME + item
        strings = {DESC + item: list(desc), n: list(name)}
        got = []
        for mode, icons in ((1, True), (2, True), (1, False), (2, False)):
            new, cursed = describe(x5lib.codes_to_text(strings[DESC + item]), mode, icons)
            d = desc if new == x5lib.codes_to_text(strings[DESC + item]) else _cut(x5lib.text_to_codes(new))
            got.append((d, _cut(purple(strings[n])) if cursed and mode == 2 else name))
        for kind, was, vs in (('D', desc, [g[0] for g in got]), ('N', name, [g[1] for g in got])):
            if any(v != was for v in vs): out.add(' '.join([kind, str(item), hexa(was)] + ['=' if v == was else hexa(v) for v in vs]))
    return sorted(out, key=lambda l: (l[0], int(l.split()[1]), l))


def alt_path(out):
    """the table of a run of banks_files into OUT"""
    return os.path.normpath(out) + '_alt.txt'


def put_lines(strings, keys):
    """shared_lines.put plus the token 'spells' (Extended Spells, docs/EXTENDED_SPELLS.md 4: tools/text/spell_text.py, the labels emptied and
    the spells 74-127's names and descriptions in): -> (strings, [keys put], [keys left])"""
    keys = list(keys)
    out, done, left = shared_lines.put(strings, [k for k in keys if k != 'spells'])
    if 'spells' in keys:
        import spell_text
        out, ok = spell_text.put(out)
        (done if ok else left).append('spells')
    return out, done, left


def bank(data, mode, block, name='', lines=()):
    """a bank's bytes -> (the new bank's bytes, {item: (old, new)}); a bank with kanji of its own (the original Japanese
    text) or not in layout S2 comes back as it is. LINES: keys of tools/text/shared_lines.py's rows put at their ids; with MODE 0 and
    no block the descriptions stay as they are (the lines alone)"""
    x = x5lib.X5(data, name)
    if x.layout != 'S2' or x.kanji_count: return bytes(data), {}
    alt_note(x.strings)
    if mode or block is not None: strings, changed = transform(x.strings, mode, icons=block is not None)
    else: strings, changed = [list(s) for s in x.strings], {}
    if lines:
        strings, done, _ = put_lines(strings, lines)
        if not mode and block is None and not done: return bytes(data), {}      # (the lines alone, none of them in this bank)
    out = x5lib.encode(strings, x.font_base, block or b'')
    out, _ = x5lib.compact(out, name)          # the context table to its last used context (the room the block takes)
    y = x5lib.X5(out, name)
    strip = lambda s: list(s[:s.index(0)] if 0 in s else s)
    if [strip(s) for s in y.strings] != [strip(s) for s in strings]:
        raise ValueError(f'{name}: the shortened bank does not decode as written')
    return out, changed


# ---- the image steps ------------------------------------------------------------------------------------------------
def disc_files(tag_or_path):
    """x5lib.disc_files of a tag, a track or a .cue (its first track)"""
    return x5lib.disc_files(x5lib.track1(x5lib.DISCS.get(tag_or_path, tag_or_path)))


def disc_file(tag_or_path, name):
    """a file of a disc image (x5lib's tag or a .cue / track path), or None"""
    try:
        iso, ents = disc_files(tag_or_path)
    except Exception:
        return None
    e = next((e for e in ents if e['name'].split(';')[0].upper() == name), None)
    return iso.read(e['lba'], e['size']) if e else None


def block_for(s3, s1=None, earth=None, poison=False):
    """the icon block from the S3 disc S3 (its X021, X017: the Curse icon; its X003: the colour table) and the S1 disc S1
    (default the player's S1, x5lib.DISCS['S1'], when given: its X017's element icons) and the Earth icon (13 Dec 2026: S3's
    Mithril item icon in earth browns, read from the S3 disc's ITEM_CG.DAT + X011.BIN; with no such files the word "Erth";
    only when EARTH, a Negate tile path, or SF3_EARTH_TILE is given: the old tile route); POISON (OPT_POISON_ELEMENT): the Poison icon ninth (poison_icon.py:
    S3's Poison status skull recoloured), with an empty eighth when there is no Earth icon -> (block or None, report line)"""
    x017 = disc_file(s1 or 'S1', 'X017.BIN') if (s1 or 'S1' in x5lib.DISCS) else None
    els = s1_element_icons(x017) if x017 else None
    if not els: return None, 'element icons: none (no Scenario 1 disc with its status window icons)'
    x021, x017s3 = disc_file(s3, 'X021.BIN'), disc_file(s3, 'X017.BIN')
    curse = s3_curse_icon(x021, x017s3)
    import earth_icon
    x003 = disc_file(s3, 'X003.BIN')
    tile = earth_icon.tile_path(earth)
    e, extra = earth_icon.make(els[1], x003, earth, disc_file(s3, 'ITEM_CG.DAT'), disc_file(s3, 'X011.BIN'))
    if e is None: icons, extra, why = els + [curse], (), f'Earth keeps the word "Erth" (no Scenario 3 disc art): {extra}'
    elif tile: icons, why = els + [curse, e], 'Earth from the S1 Ice crystal and the Negate tile (%s)' % tile
    else: icons, why = els + [curse, e], "Earth: a stand-in for now, S3's Mithril item icon in earth browns (earth_icon.py)"
    if poison:
        import poison_icon
        p, pwhy = poison_icon.make(x003, x021, x017s3)     # the S3 Poison status skull recoloured (round 95, 1A)
        if p is None: why += f'; Poison keeps the word "Psn": {pwhy}'
        else: icons, why = icons + ([None] if e is None else []) + [p], why + f'; Poison: {pwhy}'
    b = icon_block(icons, extra)
    return b, f'element icons: the S1 six (its X017.BIN at 0x{S1_STREAM:X}) and the S3 Curse icon; {why}; {len(b)} bytes a bank'


def switch_spec(switches):
    """the spec for a build's switches (NAME or NAME=VALUE): WEAPON_TEXT's mode, else 'icons' with RESISTANCE_ICONS,
    else '' (no step), then '+<key>' for each of shared_lines.py's rows whose switch is on (2 Dec 2026: Restored Friendships' Guard
    line). (tools/builder/recipes.py item_text_spec is the same rule)"""
    base = ''
    for o in switches or ():
        n, _, v = str(o).partition('=')
        if n == 'WEAPON_TEXT' and v != '0': base = v or '1'; break
    if not base and (any(str(o).partition('=')[0] == 'RESISTANCE_ICONS' for o in switches or ()) or alt_on()): base = 'icons'
    # (6 Dec 2026) the Poison element's icon in the block (OPT_POISON_ELEMENT), when the step makes a block
    poison = ['poison'] if base and any(str(o).partition('=')[0] == 'POISON_ELEMENT' and str(o).partition('=')[2] != '0'
                                        for o in switches or ()) else []
    extra = poison + shared_lines.keys_for(switches) + (['spells'] if any(str(o).partition('=')[0] == 'EXTENDED_SPELLS' for o in switches or ()) else [])
    return '+'.join([base] + extra) if extra else base


def split_spec(spec):
    """'<'' | 'icons' | n>[+<key>...]' -> (the text part, [shared_lines keys])"""
    toks = str(spec or '').strip().lower().split('+')
    if toks[0] in ('', '0', 'none', 'icons') or toks[0].isdigit(): return toks[0], toks[1:]
    return '', toks


def parse_spec(spec):
    """'icons' (the block alone: RESISTANCE_ICONS), '1' / '2' (WEAPON_TEXT's mode, the block too), each with '+<key>' tokens that
    parse_spec ignores (spec_lines has them) -> (mode, icons)"""
    spec = split_spec(spec)[0]
    if spec in ('', '0', 'none'): return 0, False
    if spec == 'icons': return 0, True
    return int(spec), True


def spec_lines(spec):
    """the shared_lines keys of a spec"""
    return [k for k in split_spec(spec)[1] if k != 'poison']


def spec_poison(spec):
    """the spec's '+poison' (OPT_POISON_ELEMENT): the block holds the Poison icon"""
    return 'poison' in split_spec(spec)[1]


def add_block(data, block, name='', lines=()):
    """the bank with the icon block (and the shared lines of LINES) and nothing else changed (its strings encoded again, the table laid
    out tight)"""
    x = x5lib.X5(data, name)
    if x.layout != 'S2' or x.kanji_count: return bytes(data)
    alt_note(x.strings)
    strings = put_lines(x.strings, lines)[0] if lines else x.strings
    out, _ = x5lib.compact(x5lib.encode(strings, x.font_base, block), name)
    return out


def is_bank(d):
    """an X5 bank of the S2 layout: the header's first word RAM + 0x30 and its blocks table (word 9) inside the file (25 Nov 2026,
    O73: the all-in-one's Campaign select file begins with the same word and has no table: x5lib.X5 stopped the image build)"""
    if len(d) < 48 or struct.unpack_from('>I', d, 0)[0] != x5lib.RAM + 0x30: return False
    return x5lib.RAM + 0x30 <= struct.unpack_from('>I', d, 36)[0] < x5lib.RAM + len(d)


def place_limit(files, raml=0xB400, high=0xB800):
    """the most a port's bank may take so that the step keeps the scenario's place for GFS's table (banks_build.py
    text_room / text_tight): work RAM-L's when every bank, laid out tight, ends by 0x0020B400, else the high place's"""
    big = 0
    for name, path in files.items():
        d = open(path, 'rb').read()
        if is_bank(d): big = max(big, len(x5lib.compact(d, name)[0]))
    return raml if big <= raml else high


def banks_files(files, spec, s3, out, s1=None, room=None, limit=None):
    """FILES {name: path} (an image's files); every X5-headed file among them (a bank: X5*.BIN, the ports' _?T*.BIN)
    transformed (SPEC: parse_spec) into OUT -> ({name: new path}, [report lines]). ROOM {name: bytes} the most each may
    take (the S3 image: its sectors), else unchecked. LIMIT (bytes): a bank that would end past it takes the step without
    the icon block (the element names stay words, mode 1 keeps "Cursed"), or none if still too long"""
    mode, icons = parse_spec(spec)
    lines = spec_lines(spec)
    if not mode and not icons and not lines: return {}, []
    global ALT
    ALT = set() if alt_on() else None
    block, line = block_for(s3, s1, poison=spec_poison(spec)) if icons else (None, '')
    rep = [line] if line else []
    os.makedirs(out, exist_ok=True)
    res, n, grow, plain, no_lines, lines_only = {}, 0, 0, [], [], []
    for name, path in sorted(files.items()):
        d = open(path, 'rb').read()
        if not is_bank(d): continue
        for b in (block, None) if block else (None,):
            if mode or (lines and not b): new, ch = bank(d, mode, b, name, lines)
            elif b: new = add_block(d, b, name, lines)
            else: new = d
            if not limit or len(new) <= limit: break
        if limit and len(new) > limit and lines:          # the full step does not fit: the shared lines alone (short), if that fits
            alone, _ = bank(d, 0, None, name, lines)
            if len(alone) <= limit: new = alone; lines_only.append(name)
            else: new = d; no_lines.append(f'{name} ({len(alone)} bytes with the lines, {len(alone) - limit} past 0x{limit:X})')
        elif limit and len(new) > limit: new = d; no_lines.append(name)
        if b is None and block and new != d and name not in lines_only: plain.append(name)
        if new == d: continue
        if room and len(new) > room.get(name, len(new)):
            sys.exit(f'item text: {name} grows to {len(new)} bytes, past its {room[name]}')
        if len(new) > x5lib.X5_RAM_LIMIT:
            sys.exit(f'item text: {name} is {len(new)} bytes, past the text bank\'s {x5lib.X5_RAM_LIMIT}')
        p = os.path.join(out, name)
        open(p, 'wb').write(new)
        res[name] = p
        n += 1
        grow = max(grow, len(new) - len(d))
    rep.append(f'item text ({"descriptions shortened, mode %d" % mode if mode else "the icon block only" if icons else "the shared lines only"}): {n} banks, '
               f'each laid out tight; the most one grew {grow} bytes' + (f'; within 0x{limit:X} bytes' if limit else '')
               + (f'; without the icons (too long with them): {" ".join(plain)}' if plain else '')
               + (f'; only the shared lines (the item text too long): {" ".join(lines_only)}' if lines_only else '')
               + (f'; the bank stays as it was (too long): {" ".join(no_lines)}' if no_lines else ''))
    if lines: rep.append('shared lines (data/text/shared_lines.csv): ' + ', '.join(lines))
    if ALT is not None:
        alt = alt_lines(ALT)
        with open(alt_path(out), 'w', encoding='ascii', newline='\n') as f: f.write('\n'.join([ALT_HEAD] + alt) + '\n')
        rep.append(f'item text: every form of {len(alt)} descriptions and names for the PC ({os.path.basename(alt_path(out))})')
        ALT = None
    return res, rep


def image_banks(cue, spec, out, s1=None):
    """decomp_image.py's step: every X5 bank of the base image CUE transformed (SPEC) into OUT -> ({name: path}, [report
    lines]). A bank that outgrows its file's sectors (mode 2: two of S3's 75, by up to 48 bytes) is moved to the image's
    end by tools/disc/build_disc.py; the bank area (0x00200000-0x0020FFFF in S3's images) holds every one"""
    iso, ents = disc_files(cue)
    tmp = os.path.join(out, 'in')
    os.makedirs(tmp, exist_ok=True)
    files = {}
    for e in ents:
        n = e['name'].split(';')[0].upper()
        if not n.startswith('X5'): continue
        p = os.path.join(tmp, n)
        open(p, 'wb').write(iso.read(e['lba'], e['size']))
        files[n] = p
    return banks_files(files, spec, cue, out, s1)


# ---- widths (the check) ---------------------------------------------------------------------------------------------
def widths(font):
    return {c: struct.unpack_from('>H', font, (c - 32) * 26)[0] for c in range(32, 256)}


def text_width(codes, w):
    """the width x003_measure gives (one line; an icon code 16 wide, other codes above 255 14)"""
    n, i = 0, 0
    while i < len(codes):
        c = codes[i]
        if c == 0: break
        if c in (8, 9, 10, 11, 12, 15, 17): i += 2; continue
        if c in (14, 28): i += 3; continue
        if c > 31: n += 16 if ICON_CODE0 <= c < ICON_CODE0 + 8 else 14 if c > 255 else w.get(c, 0)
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
    block = None
    if els:
        import earth_icon
        e, extra = earth_icon.make(els[1], rd('X003.BIN'), None, rd('ITEM_CG.DAT') if 'ITEM_CG.DAT' in byname else None,
                                   rd('X011.BIN') if 'X011.BIN' in byname else None)
        block = icon_block(els + [s3_curse_icon(rd('X021.BIN'), rd('X017.BIN'))] + ([e] if e else []), extra if e else ())
        if not e: print('Earth icon: none,', extra)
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
            over, others = [], []
            for item in range(ITEMS):
                if not (10 <= rows[item][2] <= 99):     # the other items: no ranks
                    c0, c1 = x.strings[DESC + item], y.strings[DESC + item]
                    others.append((item, text_width(c0, w), text_width(c1, w), x5lib.codes_to_text(c1)))
                    continue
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
    p0 = [r for r in others if r[1] > 300]
    p1 = [r for r in others if r[2] > 300]
    print(f'other items: {len(others)}; wider than 300 px: before {len(p0)}, after {len(p1)}; '
          f'widest after {max(r[2] for r in others)} px')
    for r in sorted(p1, key=lambda r: -r[2]): print('   %3d %3d -> %3d  %s' % r)


if __name__ == '__main__':
    main()
