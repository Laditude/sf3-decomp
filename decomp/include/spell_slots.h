/* spell_slots.h: a unit's spell slots, read through one accessor (OPT_SPELL_SLOTS, spell slots phase 1, 5 Dec 2026; the
 * owner's SS1-SS13, docs/DECISIONS.md rounds 85-89). Written by hand; the class table is generated (spell_slots_class.h).
 *
 * The layers of a spell, bottom up (one set of names for the three plans that touch the same readers):
 *   wide_spells.h      where a stored id's bytes are: the record's byte and, on the PC (OPT_WIDE_SPELLS), its high byte in
 *                      a sidecar plane (SPELL_UGET / SPELL_UPUT / SPELL_XGET, spell_t, SPELL_ICON_OFS, x002_spell_row)
 *   spell_slots.h      THIS FILE: which spell slot k of unit u holds, id and level (SS_ID, SS_LV, SS_GET), and the 8-entry
 *                      list (SS_LIST); where the slots beyond the record live (the record's extension, SS_EXT)
 *   registry_spells.h  (EXTENDED_SPELLS phase 2) what an id means: its row, behaviour, animation, name, description
 *                      (SPELL_ROW, SPELL_BEH, SPELL_NAME_MSG ...): the per-id tables only. It takes the id this layer
 *                      returns and never reads a slot itself
 * A reader asks this layer for a slot, then the per-id layer for what the spell does. Nothing above wide_spells.h touches the
 * record's spell bytes directly.
 *
 * The slots (k, the box it fills in the phase-2 menu, SS1 A: every box a castable spell):
 *   0-2  SS_K_PERSONAL   the personal spells, record +0x24 / +0x26 / +0x28 {id, level}: the learn tables' (X031 / X033,
 *                        X002 export 40). Top row
 *   3    SS_K_WEAPON     the weapon spell, record +0x2A / +0x2B, rebuilt by x002_recompute (the worn weapon's modifier 17).
 *                        Bottom row
 *   4    SS_K_CLASS      the class spell: a table by class id (record +0x78; data/spell_slots_class.csv), nothing stored.
 *                        Bottom row
 *   5    SS_K_ACCESSORY  the accessory spell, rebuilt by x002_recompute (the worn accessory's modifier 17) into the
 *                        extension. Bottom row
 *   6    SS_K_MERCHANT   the spell bought from the Spell merchant (SS2: its own slot, hidden; SS10: no level progression),
 *                        kept in the extension. Top row, leftmost, shown only when filled (SS6)
 *   7    SS_K_SKILL      the spell a skill grants, kept in the extension. Bottom row, leftmost, shown only when filled
 * Monsters (unit 0x80 and up) have the record's four only: slots 4-7 are empty for them. Characters 0-59 have all eight.
 *
 * The accessor (switch on): slot k of a unit is 1ST's HELPER s1st_ss_slot(unit, k) (1ST is resident for the whole game: every reader,
 * battle, field, HQ, the battle skip's overlay; X003 held it until 5 Dec 2026), which returns id | level << 16, 0 for an empty slot or a k past 7.
 * The 8-entry list is s1st_ss_list(unit, list): the eight {id, level} by slot (box k = list[k], empty boxes 0; the count of
 * filled ones returned): the phase-2 menus draw their 2 x 4 boxes from it, so a box is a slot and the menu's entry needs no
 * mapping back. With the switch off every macro below is the original's expression (record +0x24 + 2k) and nothing of this
 * file is compiled into a module.
 *
 *   SS_SLOTS                 the slots a unit has: 8 (on) or the record's 4 (off)
 *   SS_SHOWN                 the boxes today's menus, panels and the HQ face draw: 4 until phase 2 (the 2 x 4 grid) raises it
 *   SS_PERSONAL_N            3: the learn tables' slots (and the AI's: X012 reads those three only, by design)
 *   SS_ID(unit, r, k)        slot k's spell id (r = the unit's record, read only with the switch off)
 *   SS_LV(unit, r, k)        slot k's level
 *   SS_GET(unit, k)          (on) id | level << 16 in one call
 *   SS_LIST(unit, list)      (on) the 8-entry list into ss_entry_t list[8]; returns the filled count
 *   SS_EXT_SET(unit, k, id, lv)  (on) store a kept slot (5-7) of a character: the recompute (5), the merchant (6), skills (7)
 *   SS_ACC_SET(unit, r, ws, v)   (on) the recompute's accessory spell (slot 5): 1ST's HELPER s1st_ss_acc (ws 0: clear the slot)
 *
 * Where the slots beyond the record live (the "storage choice", SS10 B: the record grows into the 201-block save's room):
 * the record's extension, 3 pairs {id, level} a character (slots 5, 6, 7), 6 bytes x 60 characters = 360 bytes, in a
 * reservation of 1ST's relinked room (SS_EXT_AT; 1ST is loaded once at boot and never again, so the bytes survive every scene,
 * the ending's film and the COMPLETE save after it; banks_build.py keeps the range out of 1ST's layout and zero-fills it:
 * relink_modules.HOLE['1ST']; docs/RAM_SLACK.md). Phase 3 (the save block) copies slots 6-7 to and from its block (slot 5
 * is rebuilt by the recompute after a load) and clears the extension at a new game; it may move the extension anywhere by
 * changing SS_EXT_AT alone. On the PC the extension is a plane of the SPELLS window (u16 id, u8 level, 4 bytes a pair, unit
 * ids 0-255): the PC's own room, nothing of 1ST's.
 *
 * EXTENDED_SPELLS (ids 74-127, one byte) needs nothing here: ids are a byte in the record and the extension already. The
 * PC's wide ids (OPT_WIDE_SPELLS) ride through: slots 0-3 through SPELL_UGETI (the record byte and its sidecar high byte),
 * the extension and the class table hold spell_t. */
#ifndef SPELL_SLOTS_H
#define SPELL_SLOTS_H

#include "sf3.h"
#include "wide_spells.h"
#include "wide_classes.h"   /* CLS_REC: the class of a record */

#define SS_K_PERSONAL       0       /* 0-2 */
#define SS_K_WEAPON         3
#define SS_K_CLASS          4
#define SS_K_ACCESSORY      5
#define SS_K_MERCHANT       6
#define SS_K_SKILL          7
#define SS_K_EXT            5       /* the first slot kept in the extension */
#define SS_PERSONAL_N       3
#define SS_SHOWN            4
#define SS_ACC_P2_BP        4       /* the accessory spell's breakpoint (1-4) once the wearer is twice promoted (SS14; owner's sheet: A = the fourth) */
#define SS_SLOTS            (OPT_SPELL_SLOTS ? 8 : 4)
#define SS_CHARS            60      /* characters 0-59 have the extension */

/* an entry of the 8-entry list */
typedef struct { spell_t id; u8 lv; } ss_entry_t;

#if !OPT_SPELL_SLOTS

#define SS_ID(unit, r, k)           SPELL_UGETI((r), 0x24 + 2 * (k))
#define SS_LV(unit, r, k)           ((r)[0x25 + 2 * (k)])

#else

/* ---- the record's extension ---------------------------------------------------------------------------------------- */
#ifdef PLATFORM_PC
#define SS_EXT_ADDR         PC_IDX_SUB(SPELLS, SPELL_PL_SLOTS)   /* 4 bytes a pair: u16 id, u8 level, a pad; unit * 3 + k - 5 */
#define SS_EXT_PAIR         4
#define SS_EXT_UNITS        256
#else
#define SS_EXT_AT           0x06020B04     /* 1ST's relinked room: the 360 bytes before its island at 0x06020C6C (no pin or island there in the builds checked, 5 Dec) */
#define SS_EXT_BYTES        360            /* 60 characters x 3 pairs x 2 bytes */
#define SS_EXT_ADDR         SS_EXT_AT
#define SS_EXT_PAIR         2              /* u8 id, u8 level */
#define SS_EXT_UNITS        SS_CHARS
#endif
#define SS_INL static inline __attribute__((always_inline))

/* the pair of kept slot k (5-7) of a character, or 0 */
SS_INL u8 *ss_ext(s32 unit, s32 k)
{
    if ((u32)unit >= SS_EXT_UNITS || (u32)(k - SS_K_EXT) > SS_K_SKILL - SS_K_EXT) return 0;
    return (u8 *)SS_EXT_ADDR + (unit * 3 + (k - SS_K_EXT)) * SS_EXT_PAIR;
}

SS_INL u32 ss_ext_get(const u8 *p)
{
#ifdef PLATFORM_PC
    return *(const u16 *)p | (u32)p[2] << 16;
#else
    return p[0] | (u32)p[1] << 16;
#endif
}

SS_INL void ss_ext_set(s32 unit, s32 k, u32 id, u32 lv)
{
    u8 *p = ss_ext(unit, k);
    if (!p) return;
#ifdef PLATFORM_PC
    *(u16 *)p = (u16)id;
    p[2] = (u8)lv;
#else
    p[0] = (u8)id;
    p[1] = (u8)lv;
#endif
}

/* ---- the class table (generated from data/spell_slots_class.csv): ss_class_spell(class) = id | level << 16, or 0 ------- */
#include "spell_slots_class.h"

/* ---- the accessor ---------------------------------------------------------------------------------------------------- */
/* slot k of a unit: id | level << 16 (0 empty). The record's four for every unit; the class table's and the extension's for
 * characters (unit 0-59) */
SS_INL u32 ss_slot(s32 unit, const u8 *r, s32 k)
{
    const u8 *p;
    if ((u32)k < 4) return (u32)SPELL_UGETI(r, 0x24 + 2 * k) | (u32)r[0x25 + 2 * k] << 16;
    if ((u32)unit >= SS_CHARS || (u32)k > SS_K_SKILL) return 0;
    if (k == SS_K_CLASS) return ss_class_spell(CLS_REC(r));
    p = ss_ext(unit, k);
    return p ? ss_ext_get(p) : 0;
}

/* the 8-entry list: list[k] = slot k (empty: 0, 0); the number of filled slots */
SS_INL s32 ss_list(s32 unit, const u8 *r, ss_entry_t *list)
{
    s32 k, n = 0;
    u32 v;
    for (k = 0; k < 8; k++) {
        v = ss_slot(unit, r, k);
        list[k].id = (spell_t)v;
        list[k].lv = (u8)(v >> 16);
        if ((spell_t)v) n++;
    }
    return n;
}

/* 1ST's HELPERs (1st.c s1st_ss_slot / s1st_ss_list: in the dead tail of the sound library's sl_cmd09, whose C no switch changes) */
#define SS_SLOT_AT          0x06018090
#define SS_LIST_AT          0x06018108
#define SS_GET(unit, k)             CALLF(SS_SLOT_AT, u32, (s32, s32))((s32)(unit), (s32)(k))
#define SS_LIST(unit, list)         CALLF(SS_LIST_AT, s32, (s32, ss_entry_t *))((s32)(unit), (list))
#define SS_ID(unit, r, k)           ((spell_t)SS_GET(unit, k))
#define SS_LV(unit, r, k)           ((u8)(SS_GET(unit, k) >> 16))
#define SS_EXT_SET(unit, k, id, lv) ss_ext_set((s32)(unit), (s32)(k), (u32)(id), (u32)(lv))

/* the accessory spell (slot 5) of a character's record r (x002_recompute: its code moved out of X002, which the cartridge switches
 * had left 124 bytes short with this switch, 8 Dec 2026, ssr1): ws = the weapon-spell row of the accessory's modifier 17 (its four
 * breakpoint spells ws[1..4], the levels for weapon skill 0-3; an accessory has no weapon skill) and v the modifier's value, or
 * ws 0: the slot cleared (the recompute's first step). The breakpoint by the wearer's level (record +0x13) and tier: 1 below level 10
 * unpromoted, 2 from level 10 unpromoted, 3 from level 10 promoted once (P1), 4 from level 20 P1 and always in the second promotion
 * (SS_ACC_P2_BP). A 0 at the breakpoint: the highest non-zero below it; none: the slot stays as it was */
SS_INL void ss_acc_set(s32 unit, const u8 *r, const u8 *ws, s32 v)
{
    s32 i, lv;
    if (!ws) {
        ss_ext_set(unit, SS_K_ACCESSORY, 0, 0);
        return;
    }
    lv = CLS_REC(r);
    i = CLS_GT71(lv) ? SS_ACC_P2_BP : CLS_GT31(lv) ? (r[0x13] >= 20 ? 4 : r[0x13] >= 10 ? 3 : 2) : (r[0x13] >= 10 ? 2 : 1);
    for (; i > 1 && !ws[i]; i--) ;
    if (ws[i]) ss_ext_set(unit, SS_K_ACCESSORY, SPELL_XGET(SPELL_PL_WSPELL, v, &ws[0]), ws[i]);
}
/* on the Saturn 1ST's HELPER s1st_ss_acc (the one copy of this code: X002 calls it); the PC has the code inline */
#ifdef PLATFORM_PC
#define SS_ACC_SET(unit, r, ws, v)  ss_acc_set((s32)(unit), (r), (ws), (s32)(v))
#else
#define SS_ACC_AT           0x0601832C
#define SS_ACC_SET(unit, r, ws, v)  CALLF(SS_ACC_AT, void, (s32, const u8 *, const u8 *, s32))((s32)(unit), (r), (ws), (s32)(v))
#endif

#endif  /* OPT_SPELL_SLOTS */

#endif
