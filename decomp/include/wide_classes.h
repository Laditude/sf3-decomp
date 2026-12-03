/* wide_classes.h: OPT_WIDE_CLASSES, the PC's 16-bit class ids and the table-driven tiers (docs/WIDE_IDS.md section 8; plan phase 9,
 * 30 Nov 2026). Included by the modules that read or write a class. On the Saturn (no PLATFORM_PC) every macro below is the original
 * expression, so the object code is the original's; the PC-only code is never compiled there.
 *
 * Where a class id lives in the game:
 *   - unit record +0x78 (a byte): a character's class; a monster's legacy monster id (registry_monsters.h: the wide monster id is the
 *     halfword at +0x72 and MON_ID(r) reads it). The record (0xB0), the class rows and the Saturn save keep their shape, so a
 *     character's wide class is `byte | hi << 8` with the high byte in a sidecar plane (CLASS_PL_UNIT). A monster's hi byte stays 0:
 *     the monster's class-like byte is its legacy id, which every class rule and special-case compare reads, so nothing changes there.
 *   - class rows (X031/X033, 123 B): +1 the class; the second promotion rows (X024, 4 B: {character, class, next, 0}); the new game's start
 *     rows (X031/X033, 32 B): +1 the start class. Each byte keeps the low byte, the high byte is a plane element.
 *   - the TIER of a class: 0 (up to 31), 1 (32-71), 2 (above 71): from the id's range on the Saturn. On the PC a table decides
 *     (CLASS_PL_TIER: tier + 1 per class, 0 = the range rule), and the first promotion's target (the original: class + 32) comes from
 *     CLASS_PL_PROMO (target + 1, 0 = class + 32). So a class above 255 can be any tier and promote to any class.
 *   - healer classes (X013): the original's list for ids below 256; from 256 up CLASS_PL_TIER bit 4.
 * 0 is a class like any (Soldier-like rows start at 0), 0xFFFF reserved.
 *
 *   CLS_REC(r)              the class of unit record r (u8 *): `r[0x78]`; the PC adds the hi plane
 *   CLS_PUT(r, v)           a class stored into the record (low byte and hi)
 *   CLS_NAME(r)             MON_ID(r), but the PC's wide class first: the id the class name message (0x19F + id) is keyed by
 *   CLS_GT31/GT71/LE31/LE71(c)   the tier tests of a class value c
 *   CLS_PROMO1(c)           the class a first promotion gives: c + 32
 *   CLS_P78(p)              the same for a pointer p to the record's class byte (+0x78; Ghidra-style scene code holds it)
 *   CLS_ROW_OK(p, hiplane, base, cls)  a class row p's class equals cls
 *   CLS_TRY(r) / CLS_UNDO(r)  X007/X008's "would it equip once promoted" test: r[0x78] += 32 and back
 */
#ifndef WIDE_CLASSES_H
#define WIDE_CLASSES_H

#include "wide_ids.h"

#ifdef PLATFORM_PC

typedef u16 class_t;

/* the planes of the CLASSES window (wide_ids.h: eight 128 KB sub-blocks) */
#define CLASS_PL_UNIT   0   /* u8: the hi byte of a unit record's class: unit index (record address - 0x0602BAA0) / 0xB0, 0-255. GAME STATE: saved */
#define CLASS_PL_TIER   1   /* u8 per class: bits 0-1 tier + 1 (0 = the range rule), bit 4 healer class (ids from 256). DATA */
#define CLASS_PL_PROMO  2   /* u16 per class: the first promotion's target + 1 (0 = class + 32). DATA */
#define CLASS_PL_ROW    3   /* u8: the hi byte of a class row's class: row number (address - the module's CLASS_ROWS) / 123, 8,192 rows. DATA */
#define CLASS_PL_P2     4   /* u8: the hi bytes of the second promotion rows (X024): row * 2 + 0 the class, + 1 the next class. DATA */
#define CLASS_PL_START  5   /* u8: the hi byte of a start row's class (X031/X033): row number (address - START_FORCE) / 32. DATA */

#define PC_CLS_REC0     0x0602BAA0u     /* the unit records: unit u at + u * 0xB0 (monsters 128-187, characters 0-59, the copy 127) */
#define PC_CLS_RECSZ    0xB0u
#define PC_CLS_UNIT_N   256u
#define PC_CLS_PLANE_N  0x20000u        /* a sub-block's bytes */
#define PC_CLS_ID_N     65535u          /* ids 0-65534 */

static inline u8 *pc_cls_hi(u32 plane, u32 i)
{
    static u8 dump;                                   /* an element outside the plane: written and read back as 0 */
    if (i >= PC_CLS_PLANE_N) { dump = 0; return &dump; }
    return (u8 *)PC_IDX_SUB(CLASSES, plane) + i;
}

/* the scratch record (X002's unit 127, 0x06030EF0, exports 34/35) is off the 0xB0 grid: it takes element 127 (the plane's one free
 * unit index below the monsters), not the cell it falls in (122) by accident (wfix, review finding 3) */
#define PC_CLS_SCRATCH      0x06030EF0u
#define PC_CLS_SCRATCH_I    127u

static inline u32 pc_cls_unit_i(const u8 *r)
{
    u32 a = (u32)r - PC_CLS_REC0;
    if ((u32)r - PC_CLS_SCRATCH < PC_CLS_RECSZ) return PC_CLS_SCRATCH_I;
    return a < PC_CLS_UNIT_N * PC_CLS_RECSZ ? a / PC_CLS_RECSZ : PC_CLS_PLANE_N;
}

static inline s32 pc_cls_get(const u8 *r) { return r[0x78] | (s32)*pc_cls_hi(CLASS_PL_UNIT, pc_cls_unit_i(r)) << 8; }
static inline s32 pc_cls_put(u8 *r, s32 v) { r[0x78] = (u8)v; *pc_cls_hi(CLASS_PL_UNIT, pc_cls_unit_i(r)) = (u8)(v >> 8); return v; }

/* the class name's key: a character's wide class (hi byte set), else MON_ID (a monster's wide base type, a character's byte) */
static inline s32 pc_cls_name(const u8 *r)
{
    u32 hi = *pc_cls_hi(CLASS_PL_UNIT, pc_cls_unit_i(r));
    return hi ? (s32)(r[0x78] | hi << 8) : (s32)MON_ID(r);
}

/* a whole record copied: its hi byte follows (x002_record_save/load, the new game's copies) */
static inline void pc_cls_unit_copy(const u8 *src, u8 *dst)
{
    u32 s = pc_cls_unit_i(src), d = pc_cls_unit_i(dst);
    if (s >= PC_CLS_UNIT_N || d >= PC_CLS_UNIT_N) return;
    *pc_cls_hi(CLASS_PL_UNIT, d) = *pc_cls_hi(CLASS_PL_UNIT, s);
}

/* a unit record cleared or started again (x012_monster_init): its hi byte goes with it */
static inline void pc_cls_unit_clear(const u8 *r)
{
    u32 i = pc_cls_unit_i(r);
    if (i < PC_CLS_UNIT_N) *pc_cls_hi(CLASS_PL_UNIT, i) = 0;
}

/* the tier of a class: the table's, else the original's ranges */
static inline s32 pc_cls_tier(s32 c)
{
    u32 id = (u32)c, f;
    if (id < PC_CLS_ID_N && (f = ((const volatile u8 *)PC_IDX_SUB(CLASSES, CLASS_PL_TIER))[id] & 3)) return (s32)f - 1;
    return c > 71 ? 2 : c > 31;
}

/* the class a first promotion gives */
static inline s32 pc_cls_promo(s32 c)
{
    u32 id = (u32)c, v;
    if (id < PC_CLS_ID_N && (v = PC_IDX_U16(CLASSES, CLASS_PL_PROMO, id))) return (s32)v - 1;
    return c + 32;
}

/* the healer flag of a class from 256 up */
static inline s32 pc_cls_healer(s32 c)
{
    u32 id = (u32)c;
    return id < PC_CLS_ID_N && (((const volatile u8 *)PC_IDX_SUB(CLASSES, CLASS_PL_TIER))[id] & 0x10) != 0;
}

/* a table row's class byte p (a pointer into the row) with its hi byte: element i of plane `plane` */
static inline s32 pc_cls_row_get(const u8 *p, u32 plane, u32 i) { return *p | (s32)*pc_cls_hi(plane, i) << 8; }

static u32 pc_cls_try_saved;
static inline void pc_cls_try(u8 *r) { pc_cls_try_saved = (u32)pc_cls_get(r); pc_cls_put(r, pc_cls_promo((s32)pc_cls_try_saved)); }
static inline void pc_cls_undo(u8 *r) { pc_cls_put(r, (s32)pc_cls_try_saved); }

#define CLS_REC(r)              WIDE_SEL(CLASSES, ((r)[0x78]), pc_cls_get((const u8 *)(r)))
#define CLS_PUT(r, v)           WIDE_SEL(CLASSES, ((r)[0x78] = (v)), pc_cls_put((u8 *)(r), (v)))
#define CLS_P78(p)              CLS_REC((const u8 *)(p) - 0x78)
#define CLS_NAME(r)             WIDE_SEL(CLASSES, MON_ID(r), pc_cls_name((const u8 *)(r)))
#define CLS_GT31(c)             WIDE_SEL(CLASSES, ((c) > 31), pc_cls_tier(c) >= 1)
#define CLS_GT71(c)             WIDE_SEL(CLASSES, ((c) > 71), pc_cls_tier(c) >= 2)
#define CLS_LE31(c)             WIDE_SEL(CLASSES, ((c) <= 31), pc_cls_tier(c) == 0)
#define CLS_LE71(c)             WIDE_SEL(CLASSES, ((c) <= 71), pc_cls_tier(c) < 2)
#define CLS_PROMO1(c)           WIDE_SEL(CLASSES, ((c) + 32), pc_cls_promo(c))
#define CLS_ROW_HI(p, base)     ((u32)((u32)(p) - (u32)(base)) / 123u)
#define CLS_ROW_IS(p, base, cls) WIDE_SEL(CLASSES, ((p)[1] == (cls)), pc_cls_row_get((p) + 1, CLASS_PL_ROW, CLS_ROW_HI(p, base)) == (cls))
#define CLS_ROW_CLS(p, base)    WIDE_SEL(CLASSES, ((p)[1]), pc_cls_row_get((p) + 1, CLASS_PL_ROW, CLS_ROW_HI(p, base)))
#define CLS_START(e, base)      WIDE_SEL(CLASSES, ((e)[1]), pc_cls_row_get((e) + 1, CLASS_PL_START, ((u32)(e) - (u32)(base)) / 32u))
#define CLS_TRY(r)              WIDE_SEL(CLASSES, ((r)[0x78] += 32), pc_cls_try((u8 *)(r)))
#define CLS_UNDO(r)             WIDE_SEL(CLASSES, ((r)[0x78] -= 32), pc_cls_undo((u8 *)(r)))

#else   /* the Saturn: the original expression */

typedef u8 class_t;

#define CLS_REC(r)              ((r)[0x78])
#define CLS_PUT(r, v)           ((r)[0x78] = (v))
#define CLS_P78(p)              (*(p))
#define CLS_NAME(r)             MON_ID(r)
#define CLS_GT31(c)             ((c) > 31)
#define CLS_GT71(c)             ((c) > 71)
#define CLS_LE31(c)             ((c) <= 31)
#define CLS_LE71(c)             ((c) <= 71)
#define CLS_PROMO1(c)           ((c) + 32)
#define CLS_ROW_IS(p, base, cls) ((p)[1] == (cls))
#define CLS_ROW_CLS(p, base)    ((p)[1])
#define CLS_START(e, base)      ((e)[1])
#define CLS_TRY(r)              ((r)[0x78] += 32)
#define CLS_UNDO(r)             ((r)[0x78] -= 32)

#endif

#endif
