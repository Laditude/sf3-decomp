"""(6 Dec 2026) The Poison resistance of OPT_POISON_ELEMENT (decomp/include/options.h): the owner's SPL9, "Value formula - Average
Dark + Wind + Ice, apply to player characters and enemy units alike". Every class row and monster record whose Poison resistance is 0
(every one on the four discs) gets the average of its own Dark, Wind and Ice resistances. Computed at build time from the player's
disc (the modules and bank data the build reads); nothing from the discs is kept in the repository.

Encoding: a resistance is a signed byte, a percent (X013's RESISTED, decomp/s3/x013.c: (s8) unit +0x8D + element; the damage is
(100 - resistance) x damage / 100, the resistance clamped to -100..100). Elements: 0 earth, 1 fire, 2 ice, 3 spark, 4 wind, 5 light,
6 dark, 7 poison.
Rounding: the sum of the three over 3 is a whole percent or a third off one; it goes to the nearest whole percent (a third toward
zero, two thirds away from zero, negative values alike), so there is never a tie: 10 + 0 + 0 -> 3, 10 + 10 + 0 -> 7, -5 + 0 + 0 -> -2.
A value the data already gives (not 0: an owner's exception, later) stays as it is.

Places (S3's layout: the modules every build runs, the PD-made bases, tools/data/characters.py PLACES and monsters.py RECORDS):
    class rows (123 bytes, 0xFF ends): X033 0x1030, X031 0xFF4, X046 0x34D0; the PD's own X044 (pd_base own) 0x2AC8; the
        resistances at row +0x5F (poison +0x66)
    monster records (76 bytes): X019 0xEB0 (212 records; S1's and S2's records, 142 and 191, come from their bank data:
        banks_build.battle_builds); the resistances at record +0x0C (poison +0x13)
Used by banks_build.py (the relinked modules, the scenarios' X019 records, the monster bank's rows) and hybrid.py (a module build
with the switch)."""
import struct

ICE, WIND, DARK, POISON = 2, 4, 6, 7
CLASS_ROW, CLASS_RES = 123, 0x5F
MONSTER_ROW, MONSTER_RES = 76, 0x0C
CLASS_PLACES = {'X033.BIN': 0x1030, 'X031.BIN': 0xFF4, 'X046.BIN': 0x34D0, 'X044.BIN': 0x2AC8}
MONSTER_PLACE = {'X019.BIN': (0xEB0, 212, 0x060A0EB0)}      # file offset, records, the address X019 +0 names
FLAG = '-DOPT_POISON_ELEMENT=1'


def value(dark, wind, ice):
    """the owner's formula: the average of three signed percents, rounded to the nearest whole percent (no ties: see above)"""
    s = dark + wind + ice
    q = (abs(s) + 1) // 3
    return q if s >= 0 else -q


def _s8(b):
    return b - 256 if b > 127 else b


def fill(buf, at):
    """the 8 resistances at buf[at:at + 8] (a bytearray): Poison set by the formula when it is 0 -> True when a byte changed"""
    if buf[at + POISON]: return False
    v = value(_s8(buf[at + DARK]), _s8(buf[at + WIND]), _s8(buf[at + ICE]))
    if not v: return False
    buf[at + POISON] = v & 0xFF
    return True


def monster_record(rec):
    """one 76-byte monster record with the formula's Poison resistance"""
    out = bytearray(rec)
    fill(out, MONSTER_RES)
    return bytes(out)


def monster_table(recs):
    """a table of 76-byte records (record 0 first) -> (the table with the formula applied, how many records changed)"""
    out = bytearray(recs)
    n = sum(fill(out, o + MONSTER_RES) for o in range(0, len(out) - MONSTER_ROW + 1, MONSTER_ROW))
    return bytes(out), n


def class_rows(data, at):
    """the file offsets of the class rows at AT (0xFF ends; row 0 starts 0, 0; growth_randomizer.row_offsets' test), [] when the place
    holds no class table"""
    out, p = [], at
    while p + CLASS_ROW <= len(data) and data[p] != 0xFF:
        out.append(p)
        p += CLASS_ROW
    if not out or data[at] != 0 or data[at + 1] != 0 or p >= len(data) or data[p] != 0xFF: return []
    return out


def module(name, data):
    """the formula on module NAME's bytes (a bytearray, S3's layout) in place -> a report line, None for a module with no such table.
    A class table or monster table that is not at its place (the file is not S3's layout) is said, and nothing is written"""
    name = name.upper()
    if name in CLASS_PLACES:
        at = CLASS_PLACES[name]
        rows = class_rows(data, at)
        if not rows: return f'{name}: Poison resistance: no class rows at file {at:#x}, left as built'
        n = sum(fill(data, p + CLASS_RES) for p in rows)
        return f'{name}: Poison resistance: {n} of {len(rows)} class rows (file {at:#x}) set to the average of Dark, Wind and Ice'
    if name in MONSTER_PLACE:
        at, count, addr = MONSTER_PLACE[name]
        if len(data) < at + MONSTER_ROW * count or struct.unpack_from('>I', data, 0)[0] != addr:
            return f'{name}: Poison resistance: no monster table at file {at:#x}, left as built'
        recs, n = monster_table(data[at:at + MONSTER_ROW * count])
        data[at:at + MONSTER_ROW * count] = recs
        return f'{name}: Poison resistance: {n} of {count} monster records (file {at:#x}) set to the average of Dark, Wind and Ice'
    return None


def on(flags):
    """the switch is on in FLAGS (a list of -D flags or one string of them)"""
    return FLAG in (flags.split() if isinstance(flags, str) else flags)
