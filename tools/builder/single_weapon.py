"""Single Weapon (3 Dec 2026, catalog single-weapon; decomp/include/single_weapon.h sw_single_type, called by X002 x002_can_equip through X039 x039_single_refuses, OPT_SINGLE_WEAPON): the weapon type the build's
seed gives a character, the same draw the engine makes.

    draw_type(seed, id, own)   own: the character's own weapon types (record +0x5A-0x5D: the class row's +115..+118), 0 ended
                               / padded; returns the one type, or 0 when it has none.

The hash is the C's: no division (the SH-2 has none), the 16 bits of the mixed value scaled by the count of own types."""

M32 = 0xFFFFFFFF


def mix(seed, cid):
    h = (seed ^ ((cid * 0x9E3779B1) & M32)) & M32
    h ^= h >> 15
    h = (h * 0x85EBCA6B) & M32
    h ^= h >> 13
    return h


def draw_type(seed, cid, own):
    own = [t for t in own[:4] if t]
    if not own: return 0
    return own[(((mix(seed, cid) >> 8) & 0xFFFF) * len(own)) >> 16]


# ---- the start kit (the user, 12 Nov 2026: "the cheapest weapon (by price) of the drawn type replaces a starting weapon of another
# type"): the new game's start rows (X033, 32 bytes: +3 sex, +4 the weapon word) with the item rows (X002, 24 bytes: +0 price, +2
# type, +3 flags, +4 equip rules) and the class rows (X033, 123 bytes {character, class}: +115..+118 the four own weapon types).
# Pure functions on the bytes (no disc files in the repo); tools/builder/test_single_weapon.py runs them on the local disc files.
import struct


def class_types(x033, class_base, character, cls):
    """the four own weapon types of (character, class) in X033's class rows at file offset class_base (-1 ends the list)"""
    p = class_base
    while x033[p] != 0xFF:
        if x033[p] == character and x033[p + 1] == cls: return list(x033[p + 115:p + 119])
        p += 123
    return []


def cheapest(items, kind_count, t, sex):
    """the item kind of type t with the lowest price a character of this sex may put on, or 0: no cursed one, no price 0, none that
    needs a promotion or the hero list (rules 1, 2, 4 of item row +4)"""
    best = 0
    for k in range(1, kind_count):
        r = items[24 * k:24 * k + 24]
        if r[2] != t or r[3] & 1 or r[4] & 7: continue
        if (r[4] & 8 and sex != 1) or (r[4] & 16 and sex != 2): continue
        p = struct.unpack('>H', r[0:2])[0]
        if p and (not best or p < struct.unpack('>H', items[24 * best:24 * best + 2])[0]): best = k
    return best


def start_kit(seed, rows, items, kind_count, x033, class_base):
    """[(row index, field offset, character, old word, new word)] for every item word of a start row (+4, +6, +8, +10) that is a weapon
    (type 10-99) not of the character's drawn type; the new word is the cheapest item of the drawn type (cheapest) with the old
    word's upper bits (the cracked bit). A character with no own type, or a drawn type with no item they may use, keeps the word
    (not listed). rows: the 32-byte start rows, bytes; the list's end is a row starting 0xFF"""
    out = []
    for n in range(0, len(rows), 32):
        r = rows[n:n + 32]
        if r[0] == 0xFF: break                       # the list's end
        d = draw_type(seed, r[0], class_types(x033, class_base, r[0], r[1]))
        if not d: continue
        for f in (4, 6, 8, 10):
            w = struct.unpack('>H', r[f:f + 2])[0]
            t = items[24 * (w & 0x1FF) + 2] if w & 0x1FF else 0
            if not 10 <= t < 100 or t == d: continue
            k = cheapest(items, kind_count, d, r[3])
            if k: out.append((n // 32, f, r[0], w, (w & ~0x1FF & 0xFFFF) | k))
    return out


def skill_follow(row, t, d):
    """(3 Dec 2026, r85 SW3, the owner: "the single weapon should always get the same number of points as the weapon type with the most
    points") a start row's four weapon skill entries ({type, -, u16 points} at +16 + 4k, in a bytearray slice or the rows' buffer at the
    row's offset ROW=(buf, off)): the entry of the new weapon's type D takes the highest points among the row's four entries (the
    other entries stay as they are, no swap); with no entry of D the entry of the replaced type T becomes D's (retyped) and takes the
    highest points; with neither entry nothing changes. -> True if the row changed"""
    buf, off = row
    e = [off + 16 + 4 * k for k in range(4)]
    kd = next((a for a in e if buf[a] == d), None)
    if kd is None:
        kd = next((a for a in e if buf[a] == t), None)
        if kd is None: return False
        buf[kd] = d; ch = True
    else: ch = False
    top = max(struct.unpack_from('>H', buf, a + 2)[0] for a in e)
    if struct.unpack_from('>H', buf, kd + 2)[0] != top: struct.pack_into('>H', buf, kd + 2, top); ch = True
    return ch


def write_kit(buf, base, ch, items):
    """the kit's changes CH (start_kit's tuples) into BUF, the rows starting at BASE: the item word, then its skill entry (skill_follow)"""
    done = set()                                    # (row, old type): two weapons of one type move the entry once, not back
    for row, f, cid, old, new in ch:
        o = base + 32 * row
        struct.pack_into('>H', buf, o + f, new)
        t = items[24 * (old & 0x1FF) + 2]
        if (row, t) not in done:
            done.add((row, t)); skill_follow((buf, o), t, items[24 * (new & 0x1FF) + 2])


def apply_start_kit(data, seed, start, class_base, items, kind_count):
    """start_kit on a module's bytes (a bytearray, changed in place): the start rows at file offset START, the class rows at
    CLASS_BASE of the same bytes, ITEMS the item rows (24 bytes each). -> the changes (start_kit's tuples)"""
    n = 0
    while data[start + 32 * n] != 0xFF: n += 1
    ch = start_kit(seed, bytes(data[start:start + 32 * n]), items, kind_count, bytes(data), class_base)
    write_kit(data, start, ch, items)
    return ch


# the S3 layout (S3 itself and the PD-made S3-layout bases): the start rows and class rows of X033 and X031 (the copy), the item rows
# in X002 (tools/data/characters.py PLACES, items.py): MODULES {file: (start, class rows)}, ITEMS_AT (X002 file offset, count)
MODULES = {'X033.BIN': (0x54E6, 0x1030), 'X031.BIN': (0x54AA, 0xFF4)}
ITEMS_AT = (0x0602D54C - 0x0602A000, 300)


def apply_to_module(name, data, seed, x002):
    """the kit on S3-layout module NAME's bytes (data, a bytearray) with X002's bytes; [] for another module"""
    if name.upper() not in MODULES: return []
    start, cls = MODULES[name.upper()]
    at, n = ITEMS_AT
    return apply_start_kit(data, seed, start, cls, x002[at:at + 24 * n], n)


def apply_to_bank_module(name, data, seed, bank_x002, tag='PD'):
    """(3 Dec 2026) the kit on a bank's own X033/X031 build (pd_base.bank_tables: S3's file with the PD's tables): the rows and class
    rows are the bank's, the item rows those of the bank's disc (tag, its X002: the registry's address); [] for another module"""
    if name.upper() not in MODULES: return []
    start, cls = MODULES[name.upper()]
    items, n = native_items(tag, bank_x002)
    return apply_start_kit(data, seed, start, cls, items, n)


def skipped(seed, rows, items, kind_count, x033, class_base):
    """the start rows' weapon words the kit leaves: ([no class row: (row, character, class)], [no usable item of the drawn type:
    (row, character, field)]) for the weapons of a type other than the draw (type 10-99). A row with no class row is skipped
    whole: its weapon may still be of a type the engine's own draw blocks (it reads the record)"""
    noclass, noitem = [], []
    for n in range(0, len(rows), 32):
        r = rows[n:n + 32]
        if r[0] == 0xFF: break
        own = class_types(x033, class_base, r[0], r[1])
        if not own: noclass.append((n // 32, r[0], r[1])); continue
        d = draw_type(seed, r[0], own)
        for f in (4, 6, 8, 10):
            w = struct.unpack('>H', r[f:f + 2])[0]
            t = items[24 * (w & 0x1FF) + 2] if w & 0x1FF else 0
            if 10 <= t < 100 and t != d and not cheapest(items, kind_count, d, r[3]): noitem.append((n // 32, r[0], f))
    return noclass, noitem


# each disc's own item rows in its X002 (the registry's rows, data/registry sources: file offset, count): the scenarios' start words are
# in their own numbering until a bank build maps them (banks_build.item_word)
NATIVE_ITEMS = {'S1': (0x0602B328 - 0x06028800, 256), 'S2': (0x0602CE9C - 0x0602A000, 256), 'S3': (0x0602D54C - 0x0602A000, 300),
                'PD': (0x0602D5FC - 0x0602A000, 300)}


def native_items(tag, x002):
    """(the item rows, the kind count) of disc TAG's X002 bytes"""
    at, n = NATIVE_ITEMS[tag]
    return x002[at:at + 24 * n], n


def apply_to_rows(rows, seed, tag, x002, x033, class_base, extra_items=b'', extra_first=300):
    """the kit on start ROWS (a bytearray of 32-byte rows, native words, no end mark) of scenario TAG, X033 giving the class rows at
    CLASS_BASE; -> the changes (start_kit's tuples), the rows changed in place"""
    items, n = native_items(tag, x002)
    # (10 Dec 2026, swg2) a bank build's start rows already hold the registry's ids of the scenario's own added items (S1's 0x12C-0x137,
    # S2's 0x138-0x13D: banks_build.item_word), which are past the native table (256 rows): their rows are EXTRA_ITEMS (24 bytes each,
    # from id EXTRA_FIRST on, banks_build.item_rows). Only the native kinds are candidates for a replacement (kind_count stays N)
    if extra_items: items = items + bytes(24 * (extra_first - n)) + extra_items
    ch = start_kit(seed, bytes(rows), items, n, x033, class_base)
    write_kit(rows, 0, ch, items)
    return ch
