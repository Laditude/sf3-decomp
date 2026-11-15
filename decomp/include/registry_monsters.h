/* registry_monsters.h: the monster id's width (docs/WIDE_MONSTER_IDS.md; the Extension "Extended monster list", the
 * switch OPT_WIDE_MONSTER_IDS in options.h). Written by hand, not generated.
 *
 * A unit record is 0xB0 bytes and +0x78 is one byte with two meanings: a character's class, a monster's monster id (the
 * original's 0-0xD3). The wide id does not widen that byte: the record's free halfword +0x72 (no code, C or binary, reads
 * or writes it: WIDE_MONSTER_IDS.md 3.1) holds the monster's BASE type id (the type whose name, look, sounds, portrait and
 * categories it has; section 9 there), and +0x78 stays the LEGACY id, the byte every class rule, special case and scene
 * compare reads, so that code keeps its meaning (3.3).
 *
 * With the switch off (always, for now) every accessor below expands to the original's expression, `r[0x78]`, so a file
 * that includes this header compiles to the same bytes: docs/WIDE_MONSTER_IDS.md section 5, phase 1.
 *
 *   MON_ID(r)      the id the look tables are keyed by: the base type's. r is a unit record (u8 *).
 *   MON_LEGACY(r)  the legacy byte (+0x78): what class tiers, the special-case compares and the scenes read.
 *   MON_WIDE(r)    the raw halfword at +0x72 (0 = not set; the unit is its legacy id).
 */
#ifndef REGISTRY_MONSTERS_H
#define REGISTRY_MONSTERS_H

#include "sf3.h"

/* the record's fields (the unit record's other offsets are in registry_chars.h) */
#define REC_MON_WIDE            0x72   /* u16: the base type id; 0 = not set (free in every original build) */
#define REC_MON_LEGACY          0x78   /* u8: a character's class; a monster's legacy id (the original's monster id) */

/* how many ids a placement can name: the original's S3 and PD monster ids 0-0xD3 (212 rows in X019's table), or the
 * Extension's limit (the user's choice of 14 Nov 2026: 1024; the id is a u16, so any count to 0xFFFF works) */
#define MON_COUNT_REFERENCE     212
#define MON_COUNT_WIDE          1024
#define MON_COUNT               (OPT_WIDE_MONSTER_IDS ? MON_COUNT_WIDE : MON_COUNT_REFERENCE)

/* the placement slot's first halfword (BATTLE_TABLES.md: an s16) and X019's placement rows: values that are not monster
 * ids; a type id never takes one of these (the master table's lint) */
#define MON_SLOT_FORCE_MEMBER   (-1)   /* the force member's position */
#define MON_SLOT_PLACEHOLDER    (-2)   /* never compared */
#define MON_SLOT_OVERRIDE       (-3)   /* an override slot: a character id at +12, or the n-th monster */
#define MON_TOKEN_GUEST         91     /* 0x5B: a guest character (char id at +12) */
#define MON_TOKEN_SIDE9         95     /* 0x5F: forced to side 9; also the dead-monster marker the scenes compare */
#define MON_TOKEN_ALLY_DRAGON   0xB7   /* X019's extra deployment ("Ally Dragon") */
#define MON_TOKEN_MONSTER       0xBC   /* X019's extra deployment ("Monster") */

#define MON_LEGACY(r)           ((r)[REC_MON_LEGACY])

#if OPT_WIDE_MONSTER_IDS
/* The legacy byte of a type id, until the master table's legacy_id column reaches the build (phase 4's bank): an id
 * below 256 is its own legacy id; a wider one gets the neutral reserved id (above 0xD3, below 0xFF, named by no special
 * case: plan section 3.3). */
#define MON_LEGACY_NEUTRAL      0xFE
#define MON_WIDE(r)             (*(u16 *)((r) + REC_MON_WIDE))
/* a function, not a macro: r (often a getter call) is evaluated once */
static inline u16 mon_id_of(const u8 *r)
{
    u16 w = *(const u16 *)(r + REC_MON_WIDE);
    return w ? w : r[REC_MON_LEGACY];
}
#define MON_ID(r)               mon_id_of((const u8 *)(r))
/* the writer: a unit record gets its base type id (+0x72) and its legacy byte (+0x78) */
static inline u8 mon_legacy_of(u16 id)
{
    return id < 256 ? (u8)id : MON_LEGACY_NEUTRAL;
}
#define MON_SET_ID(r, id)       do { u8 *mr_ = (u8 *)(r); u16 mi_ = (id); *(u16 *)(mr_ + REC_MON_WIDE) = mi_;                                      mr_[REC_MON_LEGACY] = mon_legacy_of(mi_); } while (0)
/* the writer with a bank row's own base type id and legacy byte (phase 4) */
#define MON_SET_BASE(r, base, legacy) do { u8 *mr_ = (u8 *)(r); *(u16 *)(mr_ + REC_MON_WIDE) = (base); mr_[REC_MON_LEGACY] = (legacy); } while (0)

/* The per-battle stats bank (phase 4; the format is tools/data/monsters.py's, section 6 of the plan): the resolved 76-byte
 * rows of the types one battle uses, in the place where X019's rows are today (*0x060A0000 = 0x060A0EB0; X019's code and
 * its first word stay), loaded after X019 when a battle starts (x012_battle_deploy) from the battle's slot of the bank file.
 *
 *   +0  u32 magic 'MBNK'      +4  u16 version (1)      +6  u16 count
 *   +8  u16 row size (84)     +10 u16 index offset     +12 u16 rows offset      +14 u16 0
 *   index  count x {u16 type_id, u16 row}, sorted by type_id (a binary search)
 *   rows   count x 84 bytes: +0 u16 type_id, +2 u8 legacy_id, +3 0, +4 u16 flags, +6 u16 base_id, +8 the 76-byte stats row
 *
 * A battle's slot is MON_BANK_SLOT bytes at battle * MON_BANK_SLOT in the file MON_BANK_FILE; 60 units at most make
 * 60 rows, 5.3 KB, and X019's rows area is 16,112 bytes, so a slot never runs past it. */
#define MON_BANK_MAGIC          0x4D424E4Bu             /* 'MBNK' */
#define MON_BANK_SLOT           0x2000                  /* bytes a battle's slot takes (4 sectors) */
#define MON_BANK_BATTLES        128                     /* the slots: the battle flags 0x380-0x3FF */
#define MON_ROW_STATS           8
#ifndef MON_BANK_FILE
#define MON_BANK_FILE           1186                    /* the disc builder's appended file _MBANK.BIN (S3's 1,184 files + 2) */
#endif
#define MON_BANK_BASE()         (*(u8 **)0x060A0000)    /* X019's first word: where its rows are, and so the bank */
#define MON_ROW_LEGACY(row)     ((row)[2])
#define MON_ROW_BASE(row)       (*(const u16 *)((row) + 6))

/* the row of type id in a bank, or 0 */
static inline const u8 *mon_bank_row(const u8 *bank, u16 id)
{
    u32 lo = 0, hi, m;
    const u8 *ix;
    u16 k;
    if (*(const u32 *)bank != MON_BANK_MAGIC) return 0;
    hi = *(const u16 *)(bank + 6);
    ix = bank + *(const u16 *)(bank + 10);
    while (lo < hi) {
        m = (lo + hi) >> 1;
        k = *(const u16 *)(ix + m * 4);
        if (k == id) return bank + *(const u16 *)(bank + 12) + *(const u16 *)(ix + m * 4 + 2) * *(const u16 *)(bank + 8);
        if (k < id) lo = m + 1;
        else hi = m;
    }
    return 0;
}

/* the battle's bank read into the rows' place (1ST's load of part of a file, 0x06012510: id, address, byte offset, bytes);
 * a battle without a slot empties it. Fresh battles only (X007 loads X019 then too) */
static inline void mon_bank_load(s32 battle)
{
    u8 *dst = MON_BANK_BASE();
    if ((u32)battle >= MON_BANK_BATTLES) { *(u32 *)dst = 0; return; }
    ((s32 (*)(s32, u32, s32, s32))FN1ST(0x06012510))(MON_BANK_FILE, (u32)dst, battle * MON_BANK_SLOT, MON_BANK_SLOT);
}
#else
#define MON_WIDE(r)             0
#define MON_ID(r)               ((r)[REC_MON_LEGACY])
#define MON_SET_ID(r, id)       ((r)[REC_MON_LEGACY] = (id))
#endif

#endif
