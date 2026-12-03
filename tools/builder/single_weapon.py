"""Single Weapon (3 Dec 2026, catalog single-weapon; decomp/s3/x002.c x002_single_type, OPT_SINGLE_WEAPON): the weapon type the build's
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
    """[(row index, character, old weapon word, new weapon word)] for every start row whose weapon (an item of type 10-99) is not of
    the character's drawn type; the new word keeps the old one's cracked bit. A weapon with no cheaper-than-nothing answer (no
    item of the drawn type) is listed with the new word 0 for the plan to flag. rows: the 32-byte start rows, bytes"""
    out = []
    for n in range(0, len(rows), 32):
        r = rows[n:n + 32]
        if r[0] == 0xFF: break                       # the list's end
        w = struct.unpack('>H', r[4:6])[0]
        t = items[24 * (w & 0x1FF) + 2] if w else 0
        if not 10 <= t < 100: continue
        d = draw_type(seed, r[0], class_types(x033, class_base, r[0], r[1]))
        if not d or d == t: continue
        out.append((n // 32, r[0], w, cheapest(items, kind_count, d, r[3])))
    return out
