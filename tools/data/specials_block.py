"""The specials block (docs/EXTENDED_SPECIALS.md 3.4, 3.5; decomp/include/registry_specials.h, OPT_EXTENDED_SPECIALS): the
static data of the specials past 255 that x002_main loads at boot to SPEC_BLOCK_ADDR (0x060FC740 since 17 Nov 2026,
docs/RAM_SLACK.md), the disc builder's _SPBK.BIN.

    python -I tools/data/specials_block.py OUT.BIN [--merged DIR] [--names discs|none|FILE.csv] [--disc TAG=IMAGE ...]
                                                                       the block from the merged tables (Work/data/merged)
    python -I tools/data/specials_block.py --show FILE                 what a block holds

--names: the names of the specials past 255 (phase 5): 'discs' (the default) reads each from the player's disc its row
comes from (specials.csv's S1_id / S2_id / S3_id / PD_id, the first given: that disc's shared bank, message specials +
its id there; the fan translation's image when it is there, else the original: common.Disc's rule; with --disc, only
the discs given: the builder passes the player's linked discs, 16 Nov 2026, and a name on a disc not given is a problem), a CSV
(sf3sync_id, name: text with {XXXX} escapes, x5lib's form) gives them from the translation input, 'none' leaves the
names part out (an id past 255 then shows the empty text). The text is never kept in the repo.

Layout (version 1, SPEC_BLOCK_BYTES = 0xE00 bytes, the whole file, so 1ST's part load of that many bytes reads it all):
  +0      u32 'SPBK', u16 version 1, u16 W (the specials 0x100 .. 0x100 + W - 1 have a row)
  +8      u16 the names' offset (0: none), then offsets / counts of the parts phases 3-4 and XS1 add (+10 / +12 attack
          animations, below; +14 / +16 the weapon specials, below)
  +24     8 zero bytes: the row of an id past 255 without one, and the empty text
  +32     the rows, 8 bytes each: u8 kinds (table A's byte 0, the trigger: 1 critical, 2 counter), s8 power1-3 (table A's
          bytes 1-3), u16 status flags (bit i: the status list LISTS[i] of specials.py holds it), u16 effect descriptor
          (table E's; 0xFFFF none). The flags and the descriptor are written now and read from phase 4
  names   (+8's offset, right after the rows) W names of 34 bytes, special 0x100 + w's at w: u16 text codes, 0-ended,
          at most 16 characters (the longest special name of the four discs, translated or not); X003 reads them for
          the marks 0x6800 + id (registry_specials.h SPEC_NAME_MSG). With names the block holds 75 rows
  weapons (+14's offset, after the names, or the rows; +16 the count) the weapon specials past 255 (phase 3): u16 special
          ids, a row each. An item whose modifier gives a special past 255 (kind 18, the weapon's special: S1's Dark
          Rapier, Demon Call 0x101) takes item modifier kind 22 with the ROW as its value (item_modifier), which
          x002_recompute reads with the switch on (registry_specials.h spec_weapon_row; 3.3)
  anims   (+10's offset, after the weapon specials; +12 the count) the attack animations of specials past 255 (XS1, 2 Dec 2026): 6-byte rows
          {s16 unit (-1 any), u16 special, u8 animation, u8 0}; X003's x003_spec_anim answers the first row for the unit and special
          (DISC_ANIMS: Demon Call's {any, 0x90}); a special with no row plays the default animation
  +0xC80  the class specials' high bits, 3 bytes a character id 0-0x7F: class special k (k = 3 x (weapon slot - 1) +
          (special - 1), the record's +0x38 + k) has bits 8-9 in byte k / 4, bits 2 x (k % 4) and up
Problems (the builder refuses the block): a class special past 255 whose low byte is 0 (it would read as "not learnt"), a
character whose class rows disagree on a special (SAVE_FORMAT.md 9), an id from 0x3DD to 0x3E5 (X045's voice codes), an
id past 1023, a special past 255 a class uses without a row, more rows than the block holds, a name longer than 16
characters (refused, never cut) or for an id with no row, a weapon special below 256 (kind 18 holds it), past 1023 or
without a row, more than 256 weapon specials (the modifier's value is a byte), parts that run into the characters' bits.
"""
import os, sys, csv, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'text')]
from common import WORK_DATA, TEXT
from specials import LISTS

MAGIC, VERSION, BYTES = b'SPBK', 1, 0x0E00            # registry_specials.h SPEC_BLOCK_MAGIC, _VERSION, _BYTES
# the cartridge steps (OPT_SPECIALS_CART 1-3, EXTENDED_SPECIALS.md 3.8): the file's size by step (0 the RAM block above); the
# readers' SPEC_BLOCK_BYTES. 3, 7 and 11 sectors
STEP_BYTES = {0: BYTES, 1: 0x1800, 2: 0x3800, 3: 0x5800}
# the small RAM steps (OPT_SPECIALS_RAM 1-2, EXTENDED_SPECIALS.md 3.9; with the cartridge step 0): the block of 16 named specials, 1,088 B with
# no reserve for the weapon table, 1,600 B with its 256 rows reserved (0 the 3,584 B block above: the 63 / 75 steps)
RAM_BYTES = {0: BYTES, 1: 0x0440, 2: 0x0640}
NO_ROW, ROWS, ROW_BYTES = 24, 32, 8                     # SPB_NO_ROW, SPB_ROWS, SPEC_ROW_BYTES
CHARS = 0x80                                            # SPEC_CHAR_UNITS
CHAR_HI = BYTES - 3 * CHARS                             # SPB_CHAR_HI = 0xC80
ROWS_MAX = (CHAR_HI - ROWS) // ROW_BYTES                # SPEC_ROWS_MAX = 396


def geometry(step=0, ram=0):
    """(file bytes, the characters' part's offset, most rows without names, most rows with names) of a step (STEP the cartridge
    step 0-3; RAM the small RAM step 0-2, with STEP 0)"""
    b = STEP_BYTES[step] if step else RAM_BYTES[ram]
    ch = b - 3 * CHARS
    return b, ch, (ch - ROWS) // ROW_BYTES, (ch - ROWS) // (ROW_BYTES + 2 * 17)
FIRST_WIDE, LAST = 0x100, 0x3FF                         # SPEC_FIRST_WIDE, SPEC_COUNT_WIDE - 1
VOICE_CODES = range(0x3DD, 0x3E6)                       # SPEC_VOICE_CODE_FIRST .. _LAST: never a special
SLOT_COLS = [f'slot{j}_special{i}' for j in range(1, 5) for i in range(1, 4)]   # k = 0-11
NAMES_AT = 8                                            # SPB_NAMES: the names' offset
NAME_CODES = 17                                         # SPEC_NAME_CODES: 16 characters and the 0
NAME_BYTES = 2 * NAME_CODES                             # SPEC_NAME_BYTES
ROWS_MAX_NAMED = (CHAR_HI - ROWS) // (ROW_BYTES + NAME_BYTES)   # SPEC_ROWS_MAX_NAMED = 75
WEAPONS_AT, WEAPONS_N_AT = 14, 16                       # SPB_WEAPONS, SPB_WEAPONS_N: the weapon specials' offset, count
ANIMS_AT, ANIMS_N_AT = 10, 12                           # SPB_ANIMS, SPB_ANIMS_N: the attack animations' offset, count
ANIM_BYTES = 6                                          # SPB_ANIM_ROW: {s16 unit, u16 special, u8 animation, u8 0}
WEAPONS_MAX = 256                                       # an item modifier's value is a byte
ROWS_FIT = {s: (geometry(s)[1] - ROWS - 2 * WEAPONS_MAX) // (ROW_BYTES + NAME_BYTES) for s in STEP_BYTES}   # SPEC_ROWS_FIT: 63, 124, 319, 514
ROWS_FIT[0] = ROWS_MAX_NAMED                            # the RAM block's cap is the rows' room alone (SPEC_ROWS_MAX_NAMED)


def _steps():
    """the Extension's steps (the owner's, 24 Nov 2026, round 34: 16; 63 / 75; 124 / 136; 319 / 331; 514 / 526), smallest first, each with
    and without the full weapon table: [{id, named (the most named specials past 255 it holds with no weapon row and no animation
    row besides: the label's cap), bytes (the block's size), table (the 256 weapon rows reserved), cart (OPT_SPECIALS_CART 0-3),
    ram (OPT_SPECIALS_RAM 0-2)}]. The caps are computed from the layout (a 32 B header, 384 B of the characters' bits, 8 + 34 B a named
    special, 512 B for the weapon table), not typed"""
    out = []
    for cart, ram in ((0, 1), (0, 2), (0, 0), (1, 0), (2, 0), (3, 0)):
        b, ch = geometry(cart, ram)[:2]
        room = ch - ROWS
        small = cart == 0 and ram != 0
        for table in ((ram == 2,) if small else (True, False)):
            named = (room - (2 * WEAPONS_MAX if table else 0)) // (ROW_BYTES + NAME_BYTES)
            out.append({'id': f'{named}{"t" if table else ""}', 'named': named, 'bytes': b, 'table': table, 'cart': cart, 'ram': ram})
    return out


STEPS = _steps()           # 16 (1,088 B), 16t (1,600 B), 63t and 75 (3,584 B), 124t / 136 (6,144 B), 319t / 331 (14,336 B), 514t / 526 (22,528 B)


def step_by_id(sid):
    return next(t for t in STEPS if t['id'] == sid)


def content_bytes(w, weapons, anims, table=False, names=True):
    """the bytes of the block's parts but the characters' bits: the header (32), W rows (8 B) with their names (34 B), the weapon
    rows (2 B: all 256 when TABLE reserves the table), the attack animation rows (6 B, after the weapon part)"""
    return ROWS + w * (ROW_BYTES + (NAME_BYTES if names else 0)) + (2 * WEAPONS_MAX if table else 2 * weapons) + ANIM_BYTES * anims


def step_fits(t, w, weapons, anims):
    """whether step T holds W named specials past 255 with WEAPONS weapon-special rows and ANIMS attack-animation rows (exact bytes)"""
    return content_bytes(w, weapons, anims, t['table']) <= geometry(t['cart'], t['ram'])[1]


def smallest_step(w, weapons=0, anims=0, tables=False):
    """the smallest step (STEPS' order) that holds the content, by its exact bytes; the full-table steps only when TABLES (the build
    knows its weapon rows, so a lean step holds what a full-table step of the same size holds); None when none does"""
    return next((t for t in STEPS if (tables or not t['table']) and step_fits(t, w, weapons, anims)), None)
KIND_WEAPON, KIND_WIDE = 18, 22                         # item modifier kinds: the weapon's special, past 255 (SPEC_ITEM_KIND_WIDE)
SOURCES = ('S1', 'S2', 'S3', 'PD')                      # specials.csv's <tag>_id columns: the disc a row comes from


def num(v, default=0):
    v = (v or '').strip()
    return int(v, 0) if v else default


def name_codes(name):
    """a name's codes (to the 0, not kept): text with {XXXX} escapes, or a list of codes"""
    if isinstance(name, str):
        import x5lib
        name = x5lib.text_to_codes(name)
    codes = [c & 0xFFFF for c in name]
    return codes[:codes.index(0)] if 0 in codes else codes


def block_bytes(rows, char_specials, names=None, weapons=None, step=0, anims=None, ram=0, table=False):
    """rows {id: (kinds, power1, power2, power3, flags, descriptor)} for ids 0x100 and up; char_specials {character id:
    [12 ids]}; names {id: text or codes} of ids 0x100 and up (None or empty: no names part); weapons [special ids past
    255], row k = item modifier kind 22's value k (weapon_specials; None or empty: no part); STEP 0-3 the block's step
    (OPT_SPECIALS_CART: 0 the RAM block, 1-3 the cartridge's three sizes); anims [(unit or -1 for any, special id past 255,
    animation 0-255)] the attack animations (XS1; None or empty: no part, every such special plays the default); RAM the small RAM
    step 0-2 (OPT_SPECIALS_RAM, with STEP 0); TABLE the step reserves the weapon table in full (256 rows, 512 B: the weapon part
    always takes that room and the attack animations start after it; the rows' room is checked with it) -> (the block, [problems])"""
    BYTES, CHAR_HI, ROWS_MAX, ROWS_MAX_NAMED = geometry(step, ram)
    out, bad = bytearray(BYTES), []
    wide = sorted(i for i in rows if i >= FIRST_WIDE)
    w = wide[-1] - FIRST_WIDE + 1 if wide else 0
    names = {i: name_codes(t) for i, t in (names or {}).items()}
    if names and w > ROWS_MAX_NAMED: bad.append(f'{w} rows: the block holds {ROWS_MAX_NAMED} with their names')
    elif w > ROWS_MAX: bad.append(f'{w} rows: the block holds {ROWS_MAX}')
    for i in wide:
        if i > LAST: bad.append(f'special {i:#x}: past {LAST:#x}')
        if i in VOICE_CODES: bad.append(f'special {i:#x}: ids {VOICE_CODES[0]:#x}-{VOICE_CODES[-1]:#x} are X045\'s voice codes')
    for i in range(FIRST_WIDE, FIRST_WIDE + w):
        if i not in rows: bad.append(f'special {i:#x}: no row (the ids past 255 are dense from 0x100)'); continue
        if i > LAST or ROWS + (i - FIRST_WIDE + 1) * ROW_BYTES > CHAR_HI: continue
        k, p1, p2, p3, flags, desc = rows[i]
        struct.pack_into('>BbbbHH', out, ROWS + (i - FIRST_WIDE) * ROW_BYTES, k, p1, p2, p3, flags, desc)
    for c, ids in sorted(char_specials.items()):
        if not 0 <= c < CHARS: bad.append(f'character {c}: past the {CHARS} the block holds'); continue
        for k, i in enumerate(ids):
            if i >= FIRST_WIDE:
                if not i & 0xFF: bad.append(f'character {c} special {k + 1}: {i:#x} has a low byte of 0 (reads as not learnt)')
                if i not in rows: bad.append(f'character {c} special {k + 1}: {i:#x} has no row')
                if i > LAST or i in VOICE_CODES: bad.append(f'character {c} special {k + 1}: {i:#x} is not a special id')
            out[CHAR_HI + 3 * c + k // 4] |= ((i >> 8) & 3) << (2 * (k % 4))
    if names and w:
        at = ROWS + w * ROW_BYTES
        struct.pack_into('>H', out, NAMES_AT, at)
        for i, codes in sorted(names.items()):
            if not FIRST_WIDE <= i < FIRST_WIDE + w: bad.append(f'special {i:#x}: a name but no row'); continue
            if len(codes) > NAME_CODES - 1:
                bad.append(f'special {i:#x}: its name has {len(codes)} characters, the block holds {NAME_CODES - 1}'); continue
            if at + (i - FIRST_WIDE + 1) * NAME_BYTES > CHAR_HI: continue
            struct.pack_into('>%dH' % len(codes), out, at + (i - FIRST_WIDE) * NAME_BYTES, *codes)
    if table and ROWS + w * (ROW_BYTES + (NAME_BYTES if names else 0)) + 2 * WEAPONS_MAX > CHAR_HI:
        bad.append(f'{w} rows with their names and the full weapon table (512 B): the block holds fewer ({(CHAR_HI - ROWS - 2 * WEAPONS_MAX) // (ROW_BYTES + NAME_BYTES)})')
    if weapons:                                         # phase 3: the weapon specials (kind 22's rows), after the names
        at = ROWS + w * ROW_BYTES + (w * NAME_BYTES if names and w else 0)
        if len(weapons) > WEAPONS_MAX: bad.append(f'{len(weapons)} weapon specials: a modifier\'s value holds {WEAPONS_MAX}')
        if at + 2 * len(weapons) > CHAR_HI:
            bad.append(f'{len(weapons)} weapon specials: no room before the characters\' bits ({CHAR_HI - at} bytes left)')
        else:
            struct.pack_into('>HH', out, WEAPONS_AT, at, len(weapons))
            for k, i in enumerate(weapons):
                if i < FIRST_WIDE: bad.append(f'weapon special row {k}: {i:#x} is below 256 (item modifier kind 18 holds it)')
                elif i > LAST or i in VOICE_CODES: bad.append(f'weapon special row {k}: {i:#x} is not a special id')
                elif i not in rows: bad.append(f'weapon special row {k}: {i:#x} has no row')
                struct.pack_into('>H', out, at + 2 * k, i & 0xFFFF)
    if anims:                                           # XS1: the attack animations, after the weapon specials (or the names / rows)
        at = ROWS + w * ROW_BYTES + (w * NAME_BYTES if names and w else 0) + (2 * WEAPONS_MAX if table else 2 * len(weapons or ()))
        if at & 1: at += 1
        if at + ANIM_BYTES * len(anims) > CHAR_HI:
            bad.append(f"{len(anims)} attack animations: no room before the characters bits ({CHAR_HI - at} bytes left)")
        else:
            struct.pack_into('>HH', out, ANIMS_AT, at, len(anims))
            for k, (unit, sp, an) in enumerate(anims):
                if not FIRST_WIDE <= sp <= LAST: bad.append(f"attack animation {k}: special {sp:#x} is not past 255 (X014 table holds those)")
                elif sp not in rows: bad.append(f'attack animation {k}: special {sp:#x} has no row')
                if not 0 <= an <= 255 or not -1 <= unit <= 0x7FFF: bad.append(f'attack animation {k}: unit {unit}, animation {an}')
                else: struct.pack_into('>hHBB', out, at + ANIM_BYTES * k, unit, sp, an, 0)
    out[0:4] = MAGIC
    struct.pack_into('>HH', out, 4, VERSION, w)
    return bytes(out), bad


_BANKS = {}
GIVEN = {}          # {tag: image} of --disc (the builder's: the player's linked discs); empty: the project's (x5lib.DISCS)


def disc_bank(tag):
    """the messages (codes, 0-ended) of a player's disc's shared bank (X5SAMPLE.BIN): the disc --disc gives for TAG (the
    builder passes the player's discs, 16 Nov 2026); without --disc the fan translation's image when it is there, else
    the original (common.Disc's rule)"""
    if tag not in _BANKS:
        import x5lib
        if GIVEN: path = x5lib.english(x5lib.track1(GIVEN[tag]))      # (9 Dec 2026: an original disc and the Patches folder: its English files)
        else: path = x5lib.DISCS[tag] if os.path.exists(x5lib.DISCS[tag]) else x5lib.DISCS[x5lib.original(tag)]
        iso, files = x5lib.disc_files(path)
        e = next(f for f in files if f['name'] == 'X5SAMPLE.BIN')
        _BANKS[tag] = x5lib.X5(iso.read(e['lba'], e['size']), 'X5SAMPLE.BIN').strings
    return _BANKS[tag]


def disc_names(merged=None):
    """{id: codes} of the specials past 255: each from the disc its row comes from (the first of specials.csv's S1_id,
    S2_id, S3_id, PD_id), that disc's message specials + id -> (names, [problems])"""
    merged = merged or os.path.join(WORK_DATA, 'merged')
    out, bad = {}, []
    for r in csv.DictReader(open(os.path.join(merged, 'specials.csv'), encoding='utf-8-sig', newline='')):
        i = num(r['sf3sync_id'])
        if i < FIRST_WIDE: continue
        src = next(((t, num(r[f'{t}_id'])) for t in SOURCES if (r.get(f'{t}_id') or '').strip()), None)
        if not src: bad.append(f'special {i:#x}: no disc gives it (no S1_id / S2_id / S3_id / PD_id): no name'); continue
        if GIVEN and src[0] not in GIVEN:
            bad.append(f'special {i:#x}: its name is on the {src[0]} disc, which --disc doesn\'t give'); continue
        first, n = TEXT[src[0]]['specials']
        if not src[1] < n: bad.append(f'special {i:#x}: {src[0]} id {src[1]:#x} past its {n} names'); continue
        out[i] = name_codes(disc_bank(src[0])[first + src[1]])
    return out, bad


def csv_names(path):
    """{id: codes} from a CSV of the translation input: sf3sync_id, name (text with {XXXX} escapes)"""
    return {num(r['sf3sync_id']): name_codes(r['name'])
            for r in csv.DictReader(open(path, encoding='utf-8-sig', newline='')) if num(r['sf3sync_id']) >= FIRST_WIDE}


def from_merged(merged=None):
    """the rows and the characters' class specials of the merged tables (specials.csv, special_effects.csv,
    character_classes.csv) -> (rows, char_specials, [problems])"""
    merged = merged or os.path.join(WORK_DATA, 'merged')
    rd = lambda n: list(csv.DictReader(open(os.path.join(merged, n), encoding='utf-8-sig', newline='')))
    desc = {num(r['key']): num(r['descriptor'], 0xFFFF) for r in rd('special_effects.csv')}
    rows = {}
    for r in rd('specials.csv'):
        i = num(r['sf3sync_id'])
        if i < FIRST_WIDE: continue
        flags = sum(1 << b for b, (name, _) in enumerate(LISTS) if num(r.get(name)))
        rows[i] = (num(r['trigger']), num(r['power1']), num(r['power2']), num(r['power3']), flags, desc.get(i, 0xFFFF))
    chars, bad = {}, []
    for r in rd('character_classes.csv'):
        c, ids = num(r['character']), [num(r[k]) for k in SLOT_COLS]
        if c in chars and chars[c] != ids:
            bad.append(f'character {c}: class {r["class"]} carries other specials than its other classes')
        chars.setdefault(c, ids)
    return rows, chars, bad


def weapon_specials(merged=None):
    """the weapon specials past 255 of the merged items (items.csv: a modifier of kind 18 whose value, or a scenario's
    value in its @TAG column, is past 255), sorted: the block's weapon table (row k = kind 22's value k)"""
    merged = merged or os.path.join(WORK_DATA, 'merged')
    out = set()
    for r in csv.DictReader(open(os.path.join(merged, 'items.csv'), encoding='utf-8-sig', newline='')):
        for k in range(1, 5):
            kc, vc = f'mod{k}_kind', f'mod{k}_value'
            for tag in [''] + ['@' + t for t in SOURCES]:
                kind, val = (r.get(kc + tag) or '').strip(), (r.get(vc + tag) or '').strip()
                if tag and kind in ('', 'same'): kind = (r.get(kc) or '').strip()
                if tag and val in ('', 'same'): val = (r.get(vc) or '').strip()
                if kind in ('', 'none') or val in ('', 'none'): continue
                if num(kind) == KIND_WEAPON and num(val) >= FIRST_WIDE: out.add(num(val))
    return sorted(out)


# XS1 (2 Dec 2026): the attack animation of a special past 255, X014's table 0x0609ACC4 rows {unit, special, animation} of the
# special's own disc (ids and animation codes only; nothing else of the disc). Demon Call (0x101) is S1's special 0x26, whose
# row in S1's X014 table (0x06097C98, 68 rows) is {any, 0x26, 0x90}: the same unit key and animation code S3's table uses for
# its other weapon specials (S3's own row for 0x26 is {any, 0x26, 0x90} too). Flame Prison (0x100) is S2's 0xC4: S2's table
# (0x0609A704, 72 rows, the last special 0xC1) has no row for it, so S2 plays the default (0x60, else 0x30), which is what
# the engine plays for a special without a row: no row here. tools/data/special_anims_check.py reads both tables from a disc.
DISC_ANIMS = {0x101: [(-1, 0x90)]}


def attack_anims(rows):
    """the block's attack animation rows [(unit, special, animation)] for the specials past 255 that have a block row"""
    return [(u, sp, an) for sp, lst in sorted(DISC_ANIMS.items()) if sp in rows for u, an in lst]


def disc_special_map(tag, merged=None):
    """{the disc TAG's special id: the unified id} from the merged specials.csv (its <tag>_id column; a row with no id on that
    disc is not in it). Only the numbers the unified table renumbered differ: S1's 0x26 is 0x101 (Demon Call; unified 0x26 is
    Das Ende), S2's 0xC4 is 0x100 and its 0xC5 is 0xE5"""
    merged = merged or os.path.join(WORK_DATA, 'merged')
    out = {}
    for r in csv.DictReader(open(os.path.join(merged, 'specials.csv'), encoding='utf-8-sig', newline='')):
        d = (r.get(tag + '_id') or '').strip()
        if d: out.setdefault(num(d), num(r['sf3sync_id']))
    return out


def item_modifier(kind, value, weapons):
    """an item modifier as the item row holds it: kind 18 with a special past 255 becomes kind 22 with its row of the
    block's weapon table WEAPONS (weapon_specials); any other is itself"""
    if kind == KIND_WEAPON and value >= FIRST_WIDE:
        if value not in weapons: raise ValueError(f'weapon special {value:#x} is not in the block\'s weapon table')
        return KIND_WIDE, weapons.index(value)
    return kind, value


def dummy_content(w):
    """W dummy specials 0x100 .. (the test blocks of emu / tools/decomp/ext_specials_cart_test.py; SYNTHETIC): ids skip X045's voice codes
    never (W stays below 0x2DD), a name 'Dummy <hex id>', kinds 1 (critical) on even ids, 2 (counter) on the others, power from
    the id, a status flag on every third, an effect descriptor 0x0100 + w on every fifth. Characters: none"""
    rows, names = {}, {}
    for k in range(w):
        i = FIRST_WIDE + k
        rows[i] = (1 if k % 2 == 0 else 2, k % 100, (k * 3) % 100, (k * 7) % 100, 1 << (k % 16) if k % 3 == 0 else 0,
                   (0x0100 + k) if k % 5 == 0 else 0xFFFF)
        names[i] = 'Dummy %X' % i
    return rows, {}, names


def show(data):
    global BYTES, CHAR_HI
    for b in list(STEP_BYTES.values()) + list(RAM_BYTES.values()):    # a block of any step: the size says
        if len(data) == b: BYTES = b; CHAR_HI = b - 3 * CHARS
    if data[:4] != MAGIC: return f'not a specials block (magic {data[:4]!r})'
    ver, w = struct.unpack_from('>HH', data, 4)
    lines = [f'version {ver}, {w} rows (0x100-{0x100 + w - 1:#x})' if w else f'version {ver}, no rows']
    for k in range(w):
        kinds, p1, p2, p3, flags, desc = struct.unpack_from('>BbbbHH', data, ROWS + k * ROW_BYTES)
        st = ', '.join(n for b, (n, _) in enumerate(LISTS) if flags >> b & 1) or '-'
        nm, at = '', struct.unpack_from('>H', data, NAMES_AT)[0]
        if at:
            import x5lib
            nm = ', name "' + x5lib.codes_to_text(list(struct.unpack_from('>%dH' % NAME_CODES, data, at + k * NAME_BYTES))) + '"'
        lines.append(f'  {0x100 + k:#05x}: kinds {kinds:#04x}, power {p1} {p2} {p3}, status {st}, descriptor {desc:#06x}{nm}')
    at, n = struct.unpack_from('>HH', data, ANIMS_AT)
    if at:
        lines.append('  attack animations: ' + ', '.join(
            'unit %d special %#05x animation %#04x' % struct.unpack_from('>hHB', data, at + ANIM_BYTES * k) for k in range(n)))
    at, n = struct.unpack_from('>HH', data, WEAPONS_AT)
    if at:
        lines.append('  weapon specials (item modifier kind 22): ' + ', '.join(
            f'row {k} {struct.unpack_from(">H", data, at + 2 * k)[0]:#05x}' for k in range(n)))
    for c in range(CHARS):
        hi = [(data[CHAR_HI + 3 * c + k // 4] >> (2 * (k % 4))) & 3 for k in range(12)]
        if any(hi): lines.append(f'  character {c}: class specials\' high bits {hi}')
    return '\n'.join(lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('out', nargs='?')
    ap.add_argument('--merged')
    ap.add_argument('--names', default='discs', help="discs (the default), none, or a CSV (sf3sync_id, name)")
    ap.add_argument('--disc', action='append', default=[], metavar='TAG=IMAGE',
                    help='--names discs: the disc of scenario TAG (S1, S2, S3, PD) to read, its .cue or first track; '
                    'given once or more, only these are read (the builder passes the player\'s linked discs)')
    ap.add_argument('--show')
    ap.add_argument('--step', type=int, default=0, choices=sorted(STEP_BYTES),
                    help='the cartridge step (OPT_SPECIALS_CART): 0 the RAM block (75 named), 1 / 2 / 3 the cartridge steps (124 / 319 / 514)')
    ap.add_argument('--ram', type=int, default=0, choices=sorted(RAM_BYTES),
                    help='the small RAM step (OPT_SPECIALS_RAM, with --step 0): 0 the 3,584 B block (63 / 75 named), 1 the 1,088 B block (16 named), 2 the 1,600 B block (16 named, the full weapon table reserved)')
    ap.add_argument('--table', action='store_true',
                    help='the step reserves the weapon table in full (256 rows): the weapon part takes 512 B whatever the rows, and the room is checked with it (the steps 16t, 63t, 124t, 319t, 514t)')
    ap.add_argument('--dummy', type=int, default=0, metavar='W',
                    help='a test block: W dummy specials (names "Dummy 100" ..., power from the id) in place of the merged tables')
    a = ap.parse_args()
    for d in a.disc:
        tag, _, path = d.partition('=')
        if tag not in SOURCES or not path: ap.error(f'--disc {d}: TAG=IMAGE, TAG one of {", ".join(SOURCES)}')
        GIVEN[tag] = path
    if a.show:
        print(show(open(a.show, 'rb').read()))
        return
    if not a.out: ap.error('OUT.BIN or --show FILE')
    rows, chars, bad = from_merged(a.merged)
    names = {}
    if a.dummy:
        rows, chars, names = dummy_content(a.dummy)
        data, bad2 = block_bytes(rows, chars, names, None, a.step, None, a.ram, a.table)
        for b in bad2: print('problem:', b)
        if bad2: sys.exit(1)
        open(a.out, 'wb').write(data)
        print(f'{a.out}: {len(data)} bytes, {a.dummy} dummy specials')
        return
    if a.names == 'discs':
        names, b = disc_names(a.merged)
        bad += b
    elif a.names != 'none':
        names = csv_names(a.names)
    data, bad2 = block_bytes(rows, chars, names, weapon_specials(a.merged), a.step, attack_anims(rows), a.ram, a.table)
    for b in bad + bad2: print('problem:', b)
    if bad + bad2: sys.exit(1)
    open(a.out, 'wb').write(data)
    print(f'{a.out}: {len(data)} bytes')
    print(show(data))


if __name__ == '__main__':
    main()
