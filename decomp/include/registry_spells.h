/* registry_spells.h: what a spell id means past the game's own 74 (the Extension "Extended spells", OPT_EXTENDED_SPELLS;
 * docs/EXTENDED_SPELLS.md; phase 2, 6 Dec 2026). Written by hand, not generated. The layer above spell_slots.h: it takes the
 * id a slot returned and never reads a slot itself.
 *
 * Ids: 0-73 the game's, 74-76 the PD's (Demon Breath, Iom Beam, Poison Blow: the same numbers in every scenario, XS2),
 * 77-127 new (51); a spell id is one byte everywhere below 128 (EXTENDED_SPELLS.md 1). The game's own per-id tables stay where
 * they are; the 54 ids from SPELL_EXT_FIRST (74) up have their rows in ONE block on the 4 MB RAM cartridge, the cartridge map's
 * SPELL_ROWS range (cart_map.h CART_SPELL_ROWS_ADDR, 4,096 bytes), a builder block that rides in _CART.BIN (phase 3: spells_block.py; x002_main copies it, SPELL_ROWS_INSTALL). Round 93 of the
 * owner's decisions: the Extended Spells need the cartridge (no work RAM room for the rows: EXTENDED_SPELLS.md 3.2, 11.3). The
 * block is read through the cache-through address (a CD load or DMA never updates the SH-2's cache):
 *   +0     u32 'SPL1' (the layout's version is in the magic)
 *   +4     u16 0
 *   +6     u16 N: the ids SPELL_EXT_FIRST .. SPELL_EXT_FIRST + N - 1 have a row (N <= 54)
 *   +8     8 bytes reserved (0)
 *   +16    the records: 54 x 20 bytes in X002's layout ({target, kind (+ 0x80 field use), element, formula}, then 4 levels x
 *          {range max / min nibbles, area, MP, power}), spell 74 + i's at +16 + 20 i
 *   +1096  the extra rows: 54 x 8 bytes, spell 74 + i's at +1096 + 8 i:
 *            +0 behaves as: the game's id whose id-keyed rules the spell follows (0: none, plain damage by its record)
 *            +1 animation spell: the game's spell (0-73, or the PD's 74-76) whose look it plays
 *            +2 animation level: 2 bits a level, level k (0-3) at bits 2k: which level (0-3, i.e. 1-4) of the animation spell
 *            +3 flags: bit 0 split damage among the targets; bits 1-3 the after-hit status (0 none, 1-7: X013's own status
 *               routines, numbered by phase 4)
 *            +4 the after-hit status of level 1-4 (4 bytes) when it differs by level (0: the flags' status; phase 3, spells_block.py)
 *   +1528  free
 *   +1536  (phase 5, 7 Dec 2026) the menu icon table, 128 x u32, when the u16 at +4 is 1: the spell id's ITEM_CG.DAT offset, relative to
 *          0x002E2A48 (the base the game's own table uses: a picture at address A is entry A - 0x002E2A48, mod 2^32, so a picture on the
 *          cartridge is as reachable as one in ITEM_CG.DAT); ids 0-73 hold the game's own offsets, 74-76 the PD's pictures, 77-127 a
 *          game picture or a recipe's picture appended to _CART.BIN (tools/data/spell_icons.py)
 *   +2048  the range's rest: free (the file's part ends here)
 * An id with no row (switch on, but no block: no cartridge, a block without this magic, or an id at or past N)
 * answers with the game's spell 0's row and "behaves as 0 / looks as 0 / no flags": the spell does nothing.
 *
 * With the switch off every accessor expands to the original's expression (the id itself, the game's message numbers), so a
 * file that uses them compiles to the same bytes. The block's readers (spell_cart_block and below) are static inline and
 * compile to nothing where they are not called.
 *
 *   SPELL_IS_EXT(id)               the id has its row in the block (74-127)
 *   SPELL_ROW(id)                  the 20-byte row of any id 0-127: X002's table below 74, the block's from 74 (what
 *                                  x002_spell_row answers for those ids); a row 0 stand-in without a block
 *   SPELL_EXTRA(id)                the 8-byte extra row of id 74-127, or 0 (a null pointer) for a game spell / no block / no row
 *   SPELL_BEH(id)                  the id the spell's id-keyed rules follow: the id itself below 74, the extra row's byte from 74
 *   SPELL_ANIM(id)                 the spell whose look it plays: the id itself below 74
 *   SPELL_ANIM_LV(id, lv)          the level (0-3) of that look for the spell's own level lv (0-3): lv itself below 74
 *   SPELL_SPLIT(id)                1 when a spell past 73 splits its damage among its targets (the game's list stays for 0-73)
 *   SPELL_AFTER(id)                a spell past 73's after-hit status (0 none)
 *   SPELL_NAME_MSG(id)             the text bank message of a name: 0x4D2 + id below 74 (bank_spell_msg for the PD's), else
 *                                  0x2D1 + id - 74 (EXTENDED_SPELLS.md 4.1: the debug scene labels' ids)
 *   SPELL_DESC_MSG(id)             the message of a description: 0x35C + id below 74, else 0x307 + id - 74
 */
#ifndef REGISTRY_SPELLS_H
#define REGISTRY_SPELLS_H

#include "sf3.h"
#include "options.h"
#include "banks.h"      /* bank_spell_msg */
#include "cart_map.h"

#define SPELL_COUNT_GAME        74                      /* the ids the game's X002 table holds (the PD's 74-76 are past it) */
#define SPELL_EXT_FIRST         74                      /* the first id answered from the block */
#define SPELL_EXT_N             54                      /* 74-127 */
#define SPELL_ID_MAX            127                     /* X003's text code 21 masks the id with 0x7F (EXTENDED_SPELLS.md 1) */
#define SPELL_NEW_FIRST         77                      /* the first id that is neither the game's nor the PD's */
#define SPELL_GAME_ROWS_ADDR    0x0602F16C              /* X002's records: 20 bytes an id, 74 rows */
#define SPELL_REC_BYTES         20

/* the block */
#define SPL_BLOCK_ADDR          CART_SPELL_ROWS_ADDR
#define SPL_MAGIC               0x53504C31u             /* 'SPL1': the version is in the magic (a new layout, a new magic) */
#define SPL_OFS_COUNT           6
#define SPL_OFS_ICON_FLAG       4                       /* u16: 1 when the block carries the icon table (phase 5) */
#define SPL_OFS_ICONS           1536                    /* the icon table: 128 x u32 to the end of the file's sector */
#define SPL_ICON_N              128
#define SPL_ICON_BASE           0x002E2A48u             /* the table's entries are offsets from here (X011's 0x2D0000 + 0x12A48) */
#define SPL_OFS_RECS            16
#define SPL_OFS_EXTRA           (SPL_OFS_RECS + SPELL_EXT_N * SPELL_REC_BYTES)      /* 1096 */
#define SPL_EXTRA_BYTES         8
#define SPL_BLOCK_USED          (SPL_OFS_EXTRA + SPELL_EXT_N * SPL_EXTRA_BYTES)     /* 1528: EXTENDED_SPELLS.md 3.1's total */
#define SPL_X_BEH               0
#define SPL_X_ANIM              1
#define SPL_X_ANIM_LV           2
#define SPL_X_FLAGS             3
#define SPL_F_SPLIT             0x01
#define SPL_F_AFTER_SHIFT       1
#define SPL_F_AFTER_MASK        7

_Static_assert(SPL_BLOCK_ADDR == 0x22420000, "registry_spells.h: the spell rows left the cartridge map's range");
_Static_assert(SPL_BLOCK_USED == 1528, "registry_spells.h: the block's layout is no longer EXTENDED_SPELLS.md 3.1's 1,528 bytes");
_Static_assert(SPL_BLOCK_USED <= CART_SPELL_ROWS_BYTES, "registry_spells.h: the block is larger than its range in cart_map.h");
_Static_assert(SPELL_EXT_FIRST + SPELL_EXT_N - 1 == SPELL_ID_MAX, "registry_spells.h: ids 74-127");
_Static_assert(SPL_BLOCK_USED <= SPL_OFS_ICONS && SPL_OFS_ICONS + 4 * SPL_ICON_N == 2048, "registry_spells.h: the icon table fills the file's sector after the rows");

#define SPELL_INL static inline __attribute__((always_inline))

#define SPELL_IS_EXT(id)        ((u32)((s32)(id) - SPELL_EXT_FIRST) < (u32)SPELL_EXT_N)

/* the block, when it is there: the 4 MB cartridge (ID byte; nothing else is read without it), the block's magic and version.
 * Returns the block's cache-through address, or 0 */
SPELL_INL const u8 *spell_cart_block(void)
{
    const u8 *b = (const u8 *)SPL_BLOCK_ADDR;
    if (!CART_PRESENT()) return 0;
    if (*(const volatile u32 *)b != SPL_MAGIC) return 0;
    return b;
}

/* id 74-127's index in the block when it has a row there (the block present and the id below N), else -1 */
SPELL_INL s32 spell_cart_index(const u8 *b, s32 id)
{
    u32 i = (u32)(id - SPELL_EXT_FIRST);
    if (!b || i >= (u32)SPELL_EXT_N || i >= *(const volatile u16 *)(b + SPL_OFS_COUNT)) return -1;
    return (s32)i;
}

/* the 20-byte row of an id 74-127: the block's, or the game's spell 0 stand-in (an id with no row: the neutral row) */
SPELL_INL u8 *spell_row_ext(s32 id)
{
    const u8 *b = spell_cart_block();
    s32 i = spell_cart_index(b, id);
    if (i < 0) return (u8 *)SPELL_GAME_ROWS_ADDR;
    return (u8 *)b + SPL_OFS_RECS + i * SPELL_REC_BYTES;
}

/* the extra row of an id 74-127, or 0 */
SPELL_INL const u8 *spell_extra_ext(s32 id)
{
    const u8 *b = spell_cart_block();
    s32 i = spell_cart_index(b, id);
    return i < 0 ? 0 : b + SPL_OFS_EXTRA + i * SPL_EXTRA_BYTES;
}

/* byte f of an id's extra row, 0 when there is none (id below 74 too: the callers test the id first) */
SPELL_INL s32 spell_extra_byte(s32 id, s32 f)
{
    const u8 *x = SPELL_IS_EXT(id) ? spell_extra_ext(id) : 0;
    return x ? x[f] : 0;
}

/* a spell's accessors, switch on. An id below 74 is the game's: itself everywhere */
SPELL_INL s32 spell_beh(s32 id)       { return (u32)id < (u32)SPELL_EXT_FIRST ? id : spell_extra_byte(id, SPL_X_BEH); }
SPELL_INL s32 spell_anim(s32 id)      { return (u32)id < (u32)SPELL_EXT_FIRST ? id : spell_extra_byte(id, SPL_X_ANIM); }
SPELL_INL s32 spell_anim_lv(s32 id, s32 lv)
{
    u32 w;
    if ((u32)id < (u32)SPELL_EXT_FIRST) return lv;
    w = (u32)spell_extra_byte(id, SPL_X_ANIM_LV);        /* constant shifts only: a variable one is a libgcc call */
    lv &= 3;
    if (lv == 0) return w & 3;
    if (lv == 1) return (w >> 2) & 3;
    if (lv == 2) return (w >> 4) & 3;
    return w >> 6;
}
SPELL_INL s32 spell_split(s32 id)     { return spell_extra_byte(id, SPL_X_FLAGS) & SPL_F_SPLIT; }
SPELL_INL s32 spell_after(s32 id)     { return (spell_extra_byte(id, SPL_X_FLAGS) >> SPL_F_AFTER_SHIFT) & SPL_F_AFTER_MASK; }

#define SPL_X_AFTER_LV          4                       /* the extra row's per-level after-hit bytes (0: the flags' status) */
#define SPL_FILE_BYTES          2048                    /* the block's part of _CART.BIN: one sector */
_Static_assert(SPL_BLOCK_USED <= SPL_FILE_BYTES, "registry_spells.h: the block is more than the one sector _CART.BIN carries");

#ifdef PLATFORM_PC
#define SPELL_ROWS_INSTALL()    ((void)0)
#else
/* the rows put in place (x002_main, after CART_CODE_LOAD: the cartridge code block's file carries the block after its code, the header's
 * word +12 says where; copied, cache-through, into the SPELL_ROWS range). Nothing happens without the cartridge, the code block or an
 * offset: the accessors then answer "no row" */
SPELL_INL void spell_rows_install(void)
{
    const volatile u32 *h = (const volatile u32 *)CART_CODE_ADDR;
    volatile u32 *d = (volatile u32 *)SPL_BLOCK_ADDR;
    const volatile u32 *s;
    u32 off, i;
    if (!CART_CODE_READY()) return;
    off = h[3];
    if (!off || off > CART_CODE_BYTES - SPL_FILE_BYTES) return;
    s = (const volatile u32 *)(CART_CODE_ADDR + off);
    for (i = 0; i < SPL_FILE_BYTES / 4; i++) d[i] = s[i];
}
#define SPELL_ROWS_INSTALL()    spell_rows_install()
#endif

/* The two as functions of the cartridge code block (cart_map.h CART_FUNCS cart_spell_row_ext, cart_spell_rows_install; cart_code.c compiles the
 * bodies above into the block): X002 had no room for their inline bodies with the cartridge switches and Spell Slots together, and 1ST none
 * for helpers (8 Dec 2026, ssr1, ssr2). The Extended Spells bring CART_CODE (options.h) and the rows only exist on the cartridge, so the code
 * sits where it is reachable: the block is loaded by x002_main just before the rows are installed. Without the block (CART_CODE_READY false:
 * no cartridge, or the block not loaded) the rows are never installed, so "no row" is the answer, as spell_cart_block gives. The PC has the
 * bodies inline (CART_CALL is the plain call, CART_CODE_READY 1) */
#ifdef PLATFORM_PC
#define SPELL_ROW_EXT_CALL(id)      spell_row_ext(id)
#define SPELL_ROWS_INSTALL_CALL()   SPELL_ROWS_INSTALL()
#else
/* (xsfit, 18 Dec 2026) CART_HOOK_READY: no test where 1ST's boot loads the block (cart_map.h CART_CODE_AT_BOOT) */
#define SPELL_ROW_EXT_CALL(id)      (CART_HOOK_READY() ? CART_CALL(cart_spell_row_ext, u8 *, (s32))((s32)(id)) : (u8 *)SPELL_GAME_ROWS_ADDR)
#define SPELL_ROWS_INSTALL_CALL()   do { if (CART_HOOK_READY()) CART_CALL(cart_spell_rows_install, void, (void))(); } while (0)
#endif

/* phase 4 (7 Dec 2026, xs5): the extra row read by field. spell_x(id, f): f 0-7 the extra row's byte f (0: behaves as, 1: animation spell, 2: the
 * animation levels, 3: flags, 4-7: the per-level after-hit bytes); 8 + lv the animation level of the spell's own level lv (0-3: 0-3); 12 + lv the
 * after-hit status of level lv (the level's byte, else the flags'). A game spell (id outside 74-127) is its own behaviour and look (f 0, 1:
 * the id), plays its own level (f 8-11: lv) and has no flags or status (0); an id of 74-127 without a row (no block) answers 0 for every f.
 * Constant shifts only (a variable one is libgcc's) */
SPELL_INL s32 spell_x(s32 id, s32 f)
{
    const u8 *x;
    u32 v;                                  /* (unsigned: a signed shift by 6 is libgcc's call) */
    if (!SPELL_IS_EXT(id)) return f <= SPL_X_ANIM ? id : (u32)(f - 8) < 4u ? f - 8 : 0;
    x = spell_extra_ext(id);
    if (!x) return 0;
    if (f < 8) return x[f];
    if (f < 12) {
        v = x[SPL_X_ANIM_LV];
        f -= 8;
        if (f > 0) v >>= 2;                 /* (a chain of compares lets GCC build a jump table; shifts by a variable are libgcc's) */
        if (f > 1) v >>= 2;
        if (f > 2) v >>= 2;
        return v & 3;
    }
    v = x[SPL_X_AFTER_LV + (f - 12)];
    return v ? v : (x[SPL_X_FLAGS] >> SPL_F_AFTER_SHIFT) & SPL_F_AFTER_MASK;
}

/* The engine's sites (docs/EXTENDED_SPELLS.md 2.2, phase 4) read the extra row through SPX_*: on the Saturn one call of X003's helper
 * x003_spell_x (SPELL_X_AT: a HELPER in the dead tail of x003_task's slot; X003 is resident wherever X013, X012 and X008 run, and no
 * module has room for the body at every site), on the PC the inline body. With the switch off each is the original's expression (the id
 * itself; no split; no status), so a file that uses them compiles to the same bytes. */
#define SPELL_X_AT              0x06038850
#ifdef PLATFORM_PC
#define SPELL_X(id, f)          spell_x((s32)(id), (f))
#else
#define SPELL_X(id, f)          CALLF(SPELL_X_AT, s32, (s32, s32))((s32)(id), (f))
#endif
#define SPX_BEH(id)             (OPT(EXTENDED_SPELLS) ? SPELL_X(id, SPL_X_BEH) : (s32)(id))
#define SPX_ANIM(id)            (OPT(EXTENDED_SPELLS) ? SPELL_X(id, SPL_X_ANIM) : (s32)(id))
#define SPX_ANIM_LV(id, lv)     (OPT(EXTENDED_SPELLS) ? SPELL_X(id, 8 + ((lv) & 3)) : (s32)(lv))
/* The animation byte (extra row +1) names a spell 0-76, or from 0x80 a special's effect type (0x80 | type, 0-36: FX4 A, round 100): the spell then
 * plays that special's EFFECT.BIN block (x013_fx_code builds the word 0x8000 | type | (animation level + 1) << 8, which x014_effect_slot reads as a
 * special's; the variant is 1 + the level, never 0 which is a special's own cast, so a block can tell a spell played it: E36). X014's and X045's id
 * checks (the cast voice, the cast pose) take a game spell id, so such a spell shows them 0, the plain cast (SPX_LOOK_SPELL). */
#define SPX_ANIM_SPECIAL        0x80
SPELL_INL s32 spx_look_spell(s32 id)
{
    s32 a = SPELL_X(id, SPL_X_ANIM);
    return a >= SPX_ANIM_SPECIAL ? 0 : a;
}
#define SPX_LOOK_SPELL(id)      (OPT(EXTENDED_SPELLS) ? spx_look_spell(id) : (s32)(id))
#define SPX_SPLIT(id)           (OPT(EXTENDED_SPELLS) ? SPELL_X(id, SPL_X_FLAGS) & SPL_F_SPLIT : 0)
#define SPX_AFTER(id, lv)       (OPT(EXTENDED_SPELLS) ? SPELL_X(id, 12 + ((lv) & 3)) : 0)

/* phase 5 (7 Dec 2026, xs6): the menu icon table. The game's tables (X011's and X021's through the data word 0x06068030, X026's, X032's and
 * the PD's) hold 74 entries (the PD's 77); the block's holds 128, so with the switch on every reader takes its table from here: SPELL_ICON_TAB(game)
 * is the block's table (SPL_OFS_ICONS) when the cartridge, the block's magic and its icon flag are there, else the module's own (a build that
 * runs without the cartridge keeps the game's icons for ids 0-73). On the Saturn one call of X003's helper x003_spell_icons (the readers are
 * in a dozen modules and scenes, none with room for the test), on the PC the inline body. With the switch off it is the module's table. An
 * entry is an offset from SPL_ICON_BASE: the readers add 0x2D0000 + 0x12A48 and decompress from there, and a picture on the cartridge is
 * entry = address - SPL_ICON_BASE (mod 2^32) */
SPELL_INL const u32 *spell_icon_table(const u32 *game)
{
    const u8 *b = spell_cart_block();
    if (!b || *(const volatile u16 *)(b + SPL_OFS_ICON_FLAG) != 1) return game;
    return (const u32 *)(b + SPL_OFS_ICONS);
}
#define SPELL_ICONS_AT          0x06038898                  /* x003_spell_icons: a HELPER in the dead tail of x003_task's slot, after x003_spell_x (0x06038850) */
#ifdef PLATFORM_PC
#define SPELL_ICON_TAB(game)    (OPT(EXTENDED_SPELLS) ? spell_icon_table((const u32 *)(game)) : (const u32 *)(game))
#else
#define SPELL_ICON_TAB(game)    (OPT(EXTENDED_SPELLS) ? CALLF(SPELL_ICONS_AT, const u32 *, (const u32 *))((const u32 *)(game)) : (const u32 *)(game))
#endif
/* the same as an address word, for the scenes that add the index to the module's data word */
#define SPELL_ICON_TAB_ADDR(game)   ((u32)(__UINTPTR_TYPE__)SPELL_ICON_TAB(game))

/* the whole row of any id 0-127 (below 74: X002's table; past 127: spell 0's row, as the original reads ids past 255) */
SPELL_INL u8 *spell_row(s32 id)
{
    if ((u32)id < (u32)SPELL_EXT_FIRST) return (u8 *)SPELL_GAME_ROWS_ADDR + id * SPELL_REC_BYTES;
    return spell_row_ext(id);
}

/* messages (EXTENDED_SPELLS.md 4.1): names 0x2D1-0x306 (74-127), descriptions 0x307-0x33C, the debug scene labels' ids */
#define SPELL_MSG_NAME_EXT      0x2D1
#define SPELL_MSG_DESC_EXT      0x307
#define SPELL_MSG_NAME_GAME     0x4D2
#define SPELL_MSG_DESC_GAME     0x35C

#define SPELL_ROW(id)           (OPT(EXTENDED_SPELLS) ? spell_row(id) : (u8 *)(SPELL_GAME_ROWS_ADDR + (id) * SPELL_REC_BYTES))
#define SPELL_EXTRA(id)         (OPT(EXTENDED_SPELLS) && SPELL_IS_EXT(id) ? spell_extra_ext(id) : (const u8 *)0)
#define SPELL_BEH(id)           (OPT(EXTENDED_SPELLS) ? spell_beh(id) : (id))
#define SPELL_ANIM(id)          (OPT(EXTENDED_SPELLS) ? spell_anim(id) : (id))
#define SPELL_ANIM_LV(id, lv)   (OPT(EXTENDED_SPELLS) ? spell_anim_lv(id, lv) : (lv))
#define SPELL_SPLIT(id)         (OPT(EXTENDED_SPELLS) ? spell_split(id) : 0)
#define SPELL_AFTER(id)         (OPT(EXTENDED_SPELLS) ? spell_after(id) : 0)
#define SPELL_NAME_MSG(id)      (OPT(EXTENDED_SPELLS) ? ((s32)(id) < SPELL_EXT_FIRST ? SPELL_MSG_NAME_GAME + (s32)(id) \
                                                          : SPELL_MSG_NAME_EXT + (s32)(id) - SPELL_EXT_FIRST) : bank_spell_msg(id))
/* the menus' own readers (phase 5): the original wrote 0x4D2 + spell there (not bank_spell_msg), so the switch-off form is that, byte for byte */
#define SPELL_MENU_NAME_MSG(id) (OPT(EXTENDED_SPELLS) ? SPELL_NAME_MSG(id) : (s32)(id) + SPELL_MSG_NAME_GAME)
#define SPELL_DESC_MSG(id)      (OPT(EXTENDED_SPELLS) ? ((s32)(id) < SPELL_EXT_FIRST ? SPELL_MSG_DESC_GAME + (s32)(id) \
                                                          : SPELL_MSG_DESC_EXT + (s32)(id) - SPELL_EXT_FIRST) : SPELL_MSG_DESC_GAME + (id))

#endif
