/* wide_units.h: what the wide ids' unit planes need where a unit record is CLEARED or IMPORTED whole (docs/WIDE_IDS.md section 9;
 * the review of 2 Dec 2026, findings 1, 2, 4). The unit planes (SPELL_PL_UNIT: 4 hi bytes a record, CLASS_PL_UNIT: 1) hold state
 * outside the 0xB0 record, so every code that zeroes records, copies them in from a save or starts a monster must do the same to
 * the planes. On the Saturn (no PLATFORM_PC) every macro below is nothing, so the object code is the original's.
 *
 * The planes are keyed by the record's address: unit index (address - 0x0602BAA0) / 0xB0. Monsters 0x80-0xBB are indices 128-187
 * (0x060312A0 on), characters 0-59 are 188-247 (0x06033BE0 on); the scratch record (0x06030EF0, exports 34/35) is index 127.
 *
 *   WIDE_UNITS_CLEAR(first, n)        the planes of units first .. first + n - 1 zeroed (a clear of records)
 *   WIDE_CHARS_IN(buf, first, n)      characters first .. first + n - 1 take their elements from the save's container (the platform's
 *                                     pc_save_in(buf)), the other characters keep theirs: an import (X002's export 32) copies only a
 *                                     range of the 60 records, pc_save_in alone restores all 60
 *   WIDE_CHAR_IN(buf, c)              one character: a unified file's records carried over by su_carry
 *   WIDE_KEEP_DECL(k)                 a byte array k for WIDE_KEEP_NOTE / WIDE_KEEP_BACK (nothing on the Saturn: no variable)
 *   WIDE_KEEP_NOTE(k, c)              character c's elements noted, WIDE_KEEP_BACK(k, c) put back: a character whose live record
 *                                     is kept across a load (su_import's new-game records), which pc_save_in would overwrite
 */
#ifndef WIDE_UNITS_H
#define WIDE_UNITS_H

#include "wide_spells.h"
#include "wide_classes.h"

#ifdef PLATFORM_PC

#define PC_WU_MON0      128u        /* the first monster's index */
#define PC_WU_CHAR0     188u        /* the first character's index (0x06033BE0) */
#define PC_WU_CHARS     60u

/* the planes' elements of units first .. first + n - 1 zeroed (the switches' own planes: a plane of a switch that is off is not touched) */
static inline void pc_wide_units_clear(u32 first, u32 n)
{
    u32 i, end = first + n;
    if (end > PC_CLS_UNIT_N) end = PC_CLS_UNIT_N;
    for (i = first; i < end; i++) {
        if (OPT(WIDE_SPELLS)) {
            *pc_spell_hi(SPELL_PL_UNIT, i * 4) = 0;
            *pc_spell_hi(SPELL_PL_UNIT, i * 4 + 1) = 0;
            *pc_spell_hi(SPELL_PL_UNIT, i * 4 + 2) = 0;
            *pc_spell_hi(SPELL_PL_UNIT, i * 4 + 3) = 0;
        }
        if (OPT(WIDE_CLASSES)) *pc_cls_hi(CLASS_PL_UNIT, i) = 0;
    }
}

/* the characters' elements from the save's container for characters first .. first + n - 1 only: pc_save_in restores all 60, so the
 * elements of the others are noted before and put back */
static inline void pc_wide_chars_in(const u8 *buf, u32 first, u32 n)
{
    u8 sp[PC_WU_CHARS * 4], cl[PC_WU_CHARS];
    u32 c, k;
    if (!OPT(WIDE_SPELLS) && !OPT(WIDE_CLASSES)) {
        /* (17 Dec 2026) the Bestiary Trackers' counters still follow the carried or imported file, as su_bt does on the Saturn after
         * its bt_clear (x002_new_game ran it before su_carry) */
        if (OPT(BESTIARY_TRACKERS)) pc_save_in_kind(buf, "bt_records");
        /* (17 Dec 2026, PC Native's finding) x002_carry_over copies DEPOT and DEALS whole, so a count above 9 (P1b A's planes) follows
         * too, as on the Saturn (a rare item's own byte) and as pc_save_in does with WIDE_* on; without it 10-99 arrived as 9. The
         * stores' planes are not taken: campaign_clear empties the stores at the new game and store 0 takes the depot at store_out */
        pc_save_in_kind(buf, "depot_counts");
        pc_save_in_kind(buf, "deals_counts");
        return;
    }
    for (c = 0; c < PC_WU_CHARS; c++) {
        for (k = 0; k < 4; k++) sp[c * 4 + k] = *pc_spell_hi(SPELL_PL_UNIT, (PC_WU_CHAR0 + c) * 4 + k);
        cl[c] = *pc_cls_hi(CLASS_PL_UNIT, PC_WU_CHAR0 + c);
    }
    pc_save_in(buf);
    for (c = 0; c < PC_WU_CHARS; c++) {
        if (c >= first && c - first < n) continue;
        for (k = 0; k < 4; k++) *pc_spell_hi(SPELL_PL_UNIT, (PC_WU_CHAR0 + c) * 4 + k) = sp[c * 4 + k];
        *pc_cls_hi(CLASS_PL_UNIT, PC_WU_CHAR0 + c) = cl[c];
    }
}

/* a character's five elements (4 spell hi bytes, the class's) noted into k[c * 5 ..] and put back */
static inline void pc_wide_keep_note(u8 *k, u32 c)
{
    u32 i;
    for (i = 0; i < 4; i++) k[c * 5 + i] = *pc_spell_hi(SPELL_PL_UNIT, (PC_WU_CHAR0 + c) * 4 + i);
    k[c * 5 + 4] = *pc_cls_hi(CLASS_PL_UNIT, PC_WU_CHAR0 + c);
}
static inline void pc_wide_keep_back(const u8 *k, u32 c)
{
    u32 i;
    for (i = 0; i < 4; i++) *pc_spell_hi(SPELL_PL_UNIT, (PC_WU_CHAR0 + c) * 4 + i) = k[c * 5 + i];
    *pc_cls_hi(CLASS_PL_UNIT, PC_WU_CHAR0 + c) = k[c * 5 + 4];
}

#define WIDE_KEEP_DECL(k)               u8 k[PC_WU_CHARS * 5]
#define WIDE_KEEP_NOTE(k, c)            pc_wide_keep_note((k), (c))
#define WIDE_KEEP_BACK(k, c)            pc_wide_keep_back((k), (c))
#define WIDE_UNITS_CLEAR(first, n)      pc_wide_units_clear((first), (n))
#define WIDE_CHARS_IN(buf, first, n)    pc_wide_chars_in((const u8 *)(buf), (first), (n))
#define WIDE_CHAR_IN(buf, c)            pc_wide_chars_in((const u8 *)(buf), (c), 1)

#else   /* the Saturn: nothing */

#define WIDE_UNITS_CLEAR(first, n)      ((void)0)
#define WIDE_CHARS_IN(buf, first, n)    ((void)0)
#define WIDE_CHAR_IN(buf, c)            ((void)0)
#define WIDE_KEEP_DECL(k)
#define WIDE_KEEP_NOTE(k, c)            ((void)0)
#define WIDE_KEEP_BACK(k, c)            ((void)0)

#endif

#endif
