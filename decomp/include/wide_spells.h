/* wide_spells.h: OPT_WIDE_SPELLS, the PC's 16-bit spell ids (docs/WIDE_IDS.md section 7; plan phase 7, 30 Nov 2026). Included by the
 * modules that hold a spell id in a byte. On the Saturn (no PLATFORM_PC) every macro below is the original expression and
 * `spell_t` is u8, so the object code is the original's; the PC-only code is never compiled there.
 *
 * Where a spell id lives in the game:
 *   - unit record +0x24, +0x26, +0x28 (3 slots {id, level}) and +0x2A (the weapon spell {id, level}): a byte, the level the byte after
 *   - class rows (X031/X033): 12 learned spells {level, id, ...} at +0x2B + 3 k; the id is one byte of the row
 *   - item rows (X002) +0x16: the spell the item casts (+0x17 its level); weapon-spell rows (X002, 5 B) +0: the spell cast on a hit
 *   - monster rows (X019 and the battle bank's): the same four slots at +0x14, +0x16, +0x18, +0x1A
 *   - the combat action state (X013 ACT_SPELL, the action list at ACT_F4C): already s16, nothing to widen
 *   - locals and AI scratch lists of {id, level} pairs, a u8 array each: `spell_t` makes them u16 on the PC.
 * A record's byte can't grow (the 0xB0 record, the class rows and the Saturn save keep their shape), so on the PC the high byte of
 * the id lives in a sidecar plane in the SPELLS window (wide_ids.h PC_IDX_SPELLS), and the byte keeps the low byte. The id is
 * `byte | hi << 8`; a Saturn save loads with every hi byte 0, which is the plain load. A store writes both. 0 is "no spell" and
 * 0xFFFF the reserved end mark (-1 as an s16, as the AI's "no spell" -1).
 *
 *   spell_t                         the type of a local copy of an id (u8 / u16 on the PC)
 *   SPELL_UGET(p), SPELL_UPUT(p, v) a unit record's spell slot byte p (the address of record + 0x24/0x26/0x28/0x2A): the id, a store
 *   SPELL_XGET(pl, i, p), SPELL_XPUT(pl, i, p, v)   a byte p of another table whose hi byte is element i of sidecar plane pl
 *   SPELL_ROW(sp)                   the spell's 20-byte row (X002 export 39), see x002_spell_row
 *   SPELL_PL_*                      the planes (sub-blocks of PC_IDX_SPELLS, one u8 each)
 */
#ifndef WIDE_SPELLS_H
#define WIDE_SPELLS_H

#include "wide_ids.h"
#include "banks.h"      /* BANK_PD_COMBAT */

#ifdef PLATFORM_PC

typedef u16 spell_t;

/* the planes of the SPELLS window (wide_ids.h: eight 128 KB sub-blocks; each plane a u8 per element, 131,072 elements) */
#define SPELL_PL_UNIT       0   /* unit record slots: unit id * 4 + slot (slot 0-2 the spells, 3 the weapon spell); unit ids 0-255 */
#define SPELL_PL_CLASS      1   /* class row learned spells: class row * 16 + k (k 0-11); 8,192 rows */
#define SPELL_PL_ITEM       2   /* item row +0x16 (use spell): item kind (the 9-bit word; wide items later) */
#define SPELL_PL_MON        3   /* monster row spell slots: monster type id * 4 + slot (slot 3 the weapon spell); 32,768 types */
#define SPELL_PL_WSPELL     4   /* weapon-spell rows (X002 0x0602F734, 5 B): the row number v */
#define SPELL_PL_SLOTS      5   /* not u8 hi bytes: the spell slots' record extension (spell_slots.h SS_EXT_ADDR, OPT_SPELL_SLOTS): 4 bytes a pair */
#define SPELL_PL_STATE      7   /* not a plane: the state words below, in the first bytes of the sub-block */
/* 6: free */

/* The effect word (X013's x013_fx_code builds it, X014/X044's x014_effect_slot reads it) is spell | level << 8, with 0x8000 for a
 * special: 16 bits, so a wide id's high bits can't ride in it. X013 notes the full id here each time it builds a spell's word, and the
 * slot lookup takes it when its low byte is the word's (a word that came from elsewhere keeps the byte). */
#define PC_SPELL_FXID       (*(volatile u16 *)PC_IDX_SUB(SPELLS, SPELL_PL_STATE))

/* the three PC-size tables of the spell ids (docs/PC_SIZES.md P16 and P9; pc_sizes.h defines the same values, phase 4) */
#ifndef PC_SZ_SPELL_ROWS
#define PC_SZ_SPELL_ROWS    0x242E9000u   /* 65,536 x 20 B: the rows of the ids from PC_SPELL_ORIG_N up */
#define PC_SZ_SPELL_ROWS_N  65536u
#endif
#ifndef PC_SZ_SPELL_ICONS
#define PC_SZ_SPELL_ICONS   0x24429000u   /* 65,536 x 4 B: the menu icon offsets of every spell (X011, X021, X026, X032) */
#endif
#ifndef PC_SZ_FX_SPELL
#define PC_SZ_FX_SPELL      0x24048000u   /* 65,536 x s16: the effect block of every spell (X014, X044) */
#endif

/* the ids below this read the game's own tables (X002's 74 rows, the PD's 77 with BANK_PD_COMBAT); from it up, the PC tables above */
#define PC_SPELL_ORIG_N     (BANK_PD_COMBAT ? 77 : 74)

/* the spell an effect word (spell | level << 8, no 0x8000) names: the id X013 noted last when its low byte is the word's, else the byte */
static inline u32 pc_spell_fx_id(s32 k)
{
    u32 id = PC_SPELL_FXID;
    return (u8)id == (u8)k ? id : (u8)k;
}

/* the unit records are X002's: unit u at 0x0602BAA0 + u * 0xB0 (monsters 128-187 first, then characters 0-59 and the copy 127) */
#define PC_SPELL_REC0       0x0602BAA0u
#define PC_SPELL_RECSZ      0xB0u
#define PC_SPELL_PLANE_N    0x20000u

static inline u8 *pc_spell_hi(u32 plane, u32 i)
{
    static u8 dump;                                   /* an element outside the plane: written and never read back as an id */
    if (i >= PC_SPELL_PLANE_N) { dump = 0; return &dump; }
    return (u8 *)PC_IDX_SUB(SPELLS, plane) + i;
}

/* The scratch record (X002's unit 127, 0x06030EF0: exports 34/35 copy a record into it and back) lies off the 0xB0 grid of the records
 * (it starts 0x70 bytes into grid cell 122), so it has an element of its own: unit 127's (no real record has that index: the monsters start
 * at 128). Its spell slot bytes are SCRATCH + 0x24, 0x26, 0x28, 0x2A (wfix, 2 Dec 2026, review finding 3: S2 battle 221 copies a character
 * through it, and pc_spell_unit_copy skipped it). */
#define PC_SPELL_SCRATCH    0x06030EF0u
#define PC_SPELL_SCRATCH_I  127u

/* the element of SPELL_PL_UNIT for a spell slot byte (record + 0x24, 0x26, 0x28 or 0x2A) */
static inline u32 pc_spell_unit_i(const u8 *p)
{
    u32 a = (u32)p - PC_SPELL_REC0, o;
    o = (u32)p - PC_SPELL_SCRATCH;
    if (o < PC_SPELL_RECSZ) return o < 0x24 || o > 0x2A || (o & 1) ? PC_SPELL_PLANE_N : PC_SPELL_SCRATCH_I * 4 + (o - 0x24) / 2;
    if (a >= 256u * PC_SPELL_RECSZ) return PC_SPELL_PLANE_N;
    o = a % PC_SPELL_RECSZ;
    if (o < 0x24 || o > 0x2A || (o & 1)) return PC_SPELL_PLANE_N;
    return a / PC_SPELL_RECSZ * 4 + (o - 0x24) / 2;
}

static inline s32 pc_spell_get(u32 plane, u32 i, const u8 *p) { return *p | (s32)*pc_spell_hi(plane, i) << 8; }
static inline s32 pc_spell_put(u32 plane, u32 i, u8 *p, s32 v) { *p = (u8)v; *pc_spell_hi(plane, i) = (u8)(v >> 8); return v; }
static inline s32 pc_spell_unit_get(const u8 *p) { return pc_spell_get(SPELL_PL_UNIT, pc_spell_unit_i(p), p); }
static inline s32 pc_spell_unit_put(u8 *p, s32 v) { return pc_spell_put(SPELL_PL_UNIT, pc_spell_unit_i(p), p, v); }

/* a whole unit record copied or cleared: its four hi bytes follow (x002_record_save/load, the monster's init) */
static inline void pc_spell_unit_copy(const u8 *src, u8 *dst)
{
    u32 s = pc_spell_unit_i(src + 0x24), d = pc_spell_unit_i(dst + 0x24), k;
    if (s >= PC_SPELL_PLANE_N || d >= PC_SPELL_PLANE_N) return;
    for (k = 0; k < 4; k++) *pc_spell_hi(SPELL_PL_UNIT, d + k) = *pc_spell_hi(SPELL_PL_UNIT, s + k);
}

/* a monster unit's four slots' hi bytes from its type's (the battle bank's rows have no room: SPELL_PL_MON, type * 4 + slot) */
static inline void pc_spell_unit_from_mon(const u8 *rec, u32 type)
{
    u32 d = pc_spell_unit_i(rec + 0x24), k;
    if (d >= PC_SPELL_PLANE_N) return;
    for (k = 0; k < 4; k++) *pc_spell_hi(SPELL_PL_UNIT, d + k) = *pc_spell_hi(SPELL_PL_MON, type * 4 + k);
}

#else   /* the Saturn: u8 and the original expression */

typedef u8 spell_t;

#endif

/* the spell of an item row e (the row of item word `kind`, masked 0x1FF): row +0x16 and the PC's high byte */
#define SPELL_ITEM(e, kind)         SPELL_XGET(SPELL_PL_ITEM, (kind) & ITEM_ID_MASK, &(e)[22])

/* a spell's menu icon offset (X011, X021, X026, X032): the module's table of 75, the PC's table (PC_SZ_SPELL_ICONS) from id 75 */
#define SPELL_ICON_OFS(table, id)   WIDE_SEL(SPELLS, (table)[id], ((u32)(id) >= 75u ? ((const u32 *)PC_SZ_SPELL_ICONS)[(u32)(id)] : (table)[id]))

/* does a unit record's spell slot byte p hold a wide id (hi byte set)? For code whose lists are byte pairs that original SH-2 callers read (the PD's
 * battle scenes' own copies of X012's spell lists): the slot is left out of the list, not offered as its low byte's other spell */
#define SPELL_IS_WIDE(p)            WIDE_SEL(SPELLS, 0, pc_spell_unit_get((const u8 *)(p)) > 255)

#define SPELL_UGET(p)               WIDE_SEL(SPELLS, *(p), pc_spell_unit_get(p))
#define SPELL_UGETI(b, i)           WIDE_SEL(SPELLS, (b)[i], pc_spell_unit_get(&(b)[i]))      /* the same for b[i]: the original's indexing kept */
#define SPELL_UPUT(p, v)            WIDE_SEL(SPELLS, (*(p) = (v)), pc_spell_unit_put((p), (v)))
#define SPELL_XGET(pl, i, p)        WIDE_SEL(SPELLS, *(p), pc_spell_get((pl), (i), (p)))
#define SPELL_XPUT(pl, i, p, v)     WIDE_SEL(SPELLS, (*(p) = (v)), pc_spell_put((pl), (i), (p), (v)))

#endif
