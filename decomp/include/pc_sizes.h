/* pc_sizes.h: the PC build's table sizes and places (wide ids plan phase 4, 46b; docs/PC_SIZES.md sections 2 and 3).
 *
 * PC_SZ_* are the places of tables the PC moves to its part of the extension region, 0x24000000-0x24EFFFFF (SF3PC maps and zeroes it).
 * Under PLATFORM_PC only. On the Saturn this file defines the limits as the original's own constants (the loop bound 79, the 64
 * block places), so each module compiles to the same bytes it did before: the Saturn compiles none of the PC part.
 *
 * Variables the platform sets before the game starts (0 or an undefined-looking default = the Saturn's value; each is clamped):
 *   pc_objects      the objects X005's pool holds (default 80, at most 256: PC_SZ_OBJECTS_N)
 *   pc_view_blocks  the blocks across X006's view window (default 8, 1 to 16; the window is that many blocks square, and each block is
 *                   4 x 4 cells). The Saturn's 8 x 8 = 64 block places become W x W; the cell texture atlas in VDP1 (x006_cell_textures,
 *                   the layout in x006_map_load) grows with W squared, so a window above 8 needs the platform's atlas room
 *   pc_fx_slots_own the effect slot tables (PC_SZ_FX_SPELL, PC_SZ_FX_SPECIAL): 0 = the game fills them at X014's / X044's start with the
 *                   Saturn's mapping (every id keeps its block); 1 = the platform fills them (its data) and the game leaves them
 *   sf3_pc_depot_most  (P1b A, 15 Dec 2026) the most of one item the depot and the deals keep (PC_DEPOT_MOST; 9 to 99, below 9 = 9, the
 *                   Saturn's): an item with row flag 0x80 keeps 99 whatever it is. The program's play default is 99, the Base editions'
 *                   9 (SF3PC p0/src/game_abi.cpp, main.cpp). Named sf3_pc_* as the platform's other run-time variables (SF3PC m3's
 *                   host-variable names)
 *   sf3_pc_wide_pad (W0 A, 16 Dec 2026: the PC's widescreen, decomp/include/widescreen.h) the dots the wide picture adds on each side
 *                   of the 4:3 screen: 0 = 4:3 (and the exact mode), 53 = 16:9, 120 = 21:9 (W = 320 x aspect / (4/3), pad = (W - 320)
 *                   / 2); 0 to 120, above 120 = 120. Read at each use (pc_wide_pad_now): SGL's window takes it at the next window
 *                   set-up (a scene's start), the effects at their start, the corner boxes as they open */
#ifndef PC_SIZES_H
#define PC_SIZES_H

#ifdef PLATFORM_PC

/* the address map (docs/PC_SIZES.md section 3): 4 KB aligned, in order; phase 5's tables are here so the check below covers the whole map */
#define PC_SZ_OBJECTS       0x24000000u   /* 256 x 116 B (0x7400; 0x8000 reserved) */
#define PC_SZ_OBJECTS_N     256u
#define PC_SZ_OBJECT_SIZE   116u
#define PC_SZ_X006_PLACES   0x24008000u   /* 256 block places x 10 B */
#define PC_SZ_X006_MODELS   0x24009000u   /* 256 x 20 B */
#define PC_SZ_X006_POINTS   0x2400B000u   /* 256 x 300 B */
#define PC_SZ_X006_POLYS    0x2401E000u   /* 256 x 320 B */
#define PC_SZ_X006_ATTRS    0x24032000u   /* 256 x 192 B */
#define PC_SZ_X006_COLOURS  0x2403E000u   /* 256 x 128 B */
#define PC_SZ_X006_BLOCKS_N 256u
#define PC_SZ_MATRIX        0x24046000u
#ifndef PC_SZ_FX_SPELL
#define PC_SZ_FX_SPELL      0x24048000u   /* 65,536 x s16: the EFFECT.BIN block of every spell */
#endif
#define PC_SZ_FX_SPELL_N    65536u
#define PC_SZ_FX_SPECIAL    0x24068000u   /* 1,024 x s16: the block of every special */
#define PC_SZ_FX_SPECIAL_N  1024u
#define PC_SZ_FACES         0x24069000u
#define PC_SZ_ITEM_ROWS     0x24129000u
#define PC_SZ_ITEM_ICONS    0x242A9000u
#ifndef PC_SZ_SPELL_ROWS
#define PC_SZ_SPELL_ROWS    0x242E9000u
#endif
#ifndef PC_SZ_SPELL_ICONS
#define PC_SZ_SPELL_ICONS   0x24429000u
#endif
#define PC_SZ_DEPOT         0x24469000u   /* (P14's nibble planes for ids 300 and up: retired 15 Dec 2026, never used; the counts are */
#define PC_SZ_DEALS         0x24471000u   /*  PC_SZ_DEPOT_COUNTS' planes below. Kept so no table after them moves) */
#define PC_SZ_RARE_INDEX    0x24479000u
#define PC_SZ_DEAL_LIST     0x24489000u
#define PC_SZ_DEPOT_KINDS   0x244C9000u
#define PC_SZ_CLASS_ROWS    0x24509000u
#define PC_SZ_CLASS_TIER    0x24584000u
#define PC_SZ_PROMO         0x24594000u
#define PC_SZ_START_ROWS    0x24598000u
#define PC_SZ_CHAR_RECS     0x245A0000u
#define PC_SZ_FORCE_NIB     0x245CC000u
#define PC_SZ_HERO_LIST     0x245CD000u
#define PC_SZ_SHOP_LISTS    0x245CE000u
#define PC_SZ_SHOP_DEALS    0x2460E000u
#define PC_SZ_SHOP_HAGGLE   0x2464E000u
#define PC_SZ_DERIVED       0x2468E000u
#ifndef PC_SZ_GOU_RECS
#define PC_SZ_GOU_RECS      0x2478E000u
#endif
#ifndef PC_SZ_GOU_SHADE
#define PC_SZ_GOU_SHADE     0x24791000u
#endif
/* (14 Dec 2026, the owner's R5 playtest P19/P20: the Bestiary returned at once on the PC) the Bestiary's run-time table,
 * BST_ENTRIES_MAX x 84 B (21,504 B; 0x6000 reserved). On the Saturn it lies after the overlay's .bss, below BST_SHEET; the
 * PC's generic program keeps the overlay's .bss in its own data region (0x1802xxxx), where it neither passed the room test
 * nor fitted (bestiary.c data_load) */
#define PC_SZ_BST_TABLE     0x24794000u
#define PC_SZ_BST_TABLE_BYTES 0x6000u
/* (15 Dec 2026, P1b A: 99 of one item in the depot and the deals; docs/PC_SIZES.md section 7) the counts above the Saturn's tables: a byte
 * per item id, 0 where the 256-byte table's own count (a nibble up to 9, a rare item's byte up to 99) is the count, else the count (10 to
 * 99). The live depot's (DEPOT 0x060311A0), the live deals' (DEALS 0x06030DF0), then the Synchronology's four stores' (banks.c
 * bank_campaign.store[s], BANK_STORES), one plane each. 64 KB a plane, room for the wide item ids; X002 takes ids kind & 0x1FF today
 * (PC_SZ_COUNTS_USED: the bytes cleared and copied) */
#define PC_SZ_DEPOT_COUNTS  0x2479A000u
#define PC_SZ_DEALS_COUNTS  0x247AA000u
#define PC_SZ_STORE_COUNTS  0x247BA000u   /* store s at + s x PC_SZ_COUNTS_BYTES */
#define PC_SZ_STORES_N      4u
#define PC_SZ_COUNTS_BYTES  0x10000u
#define PC_SZ_COUNTS_USED   512u
#define PC_SZ_END           0x24EFFFFFu

/* each table ends below the next one's start, and the last below PC_SZ_END */
_Static_assert(PC_SZ_OBJECTS + PC_SZ_OBJECTS_N * PC_SZ_OBJECT_SIZE <= PC_SZ_X006_PLACES, "PC_SZ_OBJECTS overlaps");
_Static_assert(PC_SZ_X006_PLACES + PC_SZ_X006_BLOCKS_N * 10 <= PC_SZ_X006_MODELS, "PC_SZ_X006_PLACES overlaps");
_Static_assert(PC_SZ_X006_MODELS + PC_SZ_X006_BLOCKS_N * 20 <= PC_SZ_X006_POINTS, "PC_SZ_X006_MODELS overlaps");
_Static_assert(PC_SZ_X006_POINTS + PC_SZ_X006_BLOCKS_N * 300 <= PC_SZ_X006_POLYS, "PC_SZ_X006_POINTS overlaps");
_Static_assert(PC_SZ_X006_POLYS + PC_SZ_X006_BLOCKS_N * 320 <= PC_SZ_X006_ATTRS, "PC_SZ_X006_POLYS overlaps");
_Static_assert(PC_SZ_X006_ATTRS + PC_SZ_X006_BLOCKS_N * 192 <= PC_SZ_X006_COLOURS, "PC_SZ_X006_ATTRS overlaps");
_Static_assert(PC_SZ_X006_COLOURS + PC_SZ_X006_BLOCKS_N * 128 <= PC_SZ_MATRIX, "PC_SZ_X006_COLOURS overlaps");
_Static_assert(PC_SZ_MATRIX + 128 * 48 <= PC_SZ_FX_SPELL, "PC_SZ_MATRIX overlaps");
_Static_assert(PC_SZ_FX_SPELL + PC_SZ_FX_SPELL_N * 2 <= PC_SZ_FX_SPECIAL, "PC_SZ_FX_SPELL overlaps");
_Static_assert(PC_SZ_FX_SPECIAL + PC_SZ_FX_SPECIAL_N * 2 <= PC_SZ_FACES, "PC_SZ_FX_SPECIAL overlaps");
_Static_assert(PC_SZ_GOU_SHADE + 8192 <= PC_SZ_BST_TABLE, "PC_SZ_GOU_SHADE overlaps");
_Static_assert(PC_SZ_BST_TABLE + PC_SZ_BST_TABLE_BYTES <= PC_SZ_DEPOT_COUNTS, "PC_SZ_BST_TABLE overlaps");
_Static_assert(PC_SZ_DEPOT_COUNTS + PC_SZ_COUNTS_BYTES <= PC_SZ_DEALS_COUNTS, "PC_SZ_DEPOT_COUNTS overlaps");
_Static_assert(PC_SZ_DEALS_COUNTS + PC_SZ_COUNTS_BYTES <= PC_SZ_STORE_COUNTS, "PC_SZ_DEALS_COUNTS overlaps");
_Static_assert(PC_SZ_COUNTS_USED <= PC_SZ_COUNTS_BYTES, "PC_SZ_COUNTS_USED passes a plane");
_Static_assert(PC_SZ_STORE_COUNTS + PC_SZ_STORES_N * PC_SZ_COUNTS_BYTES - 1 <= PC_SZ_END, "the last table passes PC_SZ_END");

extern u32 pc_objects;
extern u32 pc_view_blocks;
extern u32 pc_fx_slots_own;
extern u32 sf3_pc_depot_most;
extern u32 sf3_pc_wide_pad;

/* (W0 A) the widescreen's dots on each side of the 4:3 screen: 0 (4:3) to PC_WIDE_PAD_MAX (21:9) */
#define PC_WIDE_PAD_MAX     120
static inline s32 pc_wide_pad_now(void)
{
    u32 n = sf3_pc_wide_pad;
    return n > PC_WIDE_PAD_MAX ? PC_WIDE_PAD_MAX : (s32)n;
}

/* (P1b A) the most of one item without row flag 0x80 in the depot and the deals: 9 (the Saturn's) to 99 */
static inline s32 pc_depot_most_now(void)
{
    u32 n = sf3_pc_depot_most;
    return n < 9 ? 9 : (n > 99 ? 99 : (s32)n);
}
#define PC_DEPOT_MOST       pc_depot_most_now()
/* a count plane of the bank layer's store s (PC_SZ_STORE_COUNTS) */
#define PC_STORE_COUNTS(s)  ((u8 *)(PC_SZ_STORE_COUNTS + (u32)(s) * PC_SZ_COUNTS_BYTES))

static inline s32 pc_objects_now(void)
{
    u32 n = pc_objects;
    return n == 0 ? 80 : (n > PC_SZ_OBJECTS_N ? (s32)PC_SZ_OBJECTS_N : (s32)n);
}
static inline s32 pc_view_w(void)
{
    u32 n = pc_view_blocks;
    return n == 0 ? 8 : (n > 16 ? 16 : (s32)n);
}

/* X005's pool: the base, the loop's last index, the words X005 clears at its start (29 words an object) */
#define X005_POOL_BASE      PC_SZ_OBJECTS
#define X005_OBJ_LAST       (pc_objects_now() - 1)
#define X005_POOL_WORDS     (pc_objects_now() * 29)
/* X006's window: W blocks across, N = W x W block places */
#define X006_W              pc_view_w()
#define X006_N              (pc_view_w() * pc_view_w())
#define X006_NLAST          (X006_N - 1)
#define X006_HALF           (pc_view_w() / 2)           /* the window put about the point: W / 2 blocks before it */
#define X006_CROW           (16 * pc_view_w())          /* streamed cells in a row of blocks (4 cell rows of 4 W cells) */
#define X006_CCELLROW       (4 * pc_view_w())           /* streamed cells in a cell row */
#define X006_ATLAS_PAD      (4 * pc_view_w() - 4)       /* x006_cell_textures: a block's texture row to the next */
#define X006_ATLAS_BLOCKROW (12 * pc_view_w())          /* and the step to the next row of blocks */
#define X006_COLOUR_BYTES   (128 * X006_N)              /* the Gouraud cell colours of all the blocks (DMA length) */
#define X006_ATLAS_W        (4 * pc_view_w())           /* the atlas's layout: width in 8-pixel units */
#define X006_ATLAS_H        (32 * pc_view_w())          /* and its height in pixels */
/* where a scene function that draws the window itself finds its block places (10 B) and models (20 B): X006's pointers */
#define X006_WIN_PLACES     (*(u32 *)0x06048960)
#define X006_WIN_MODELS     (*(u32 *)0x060489B8)

#else  /* the Saturn: the original's constants, so nothing changes */

#define X005_POOL_BASE      0x060FA000
#define X005_OBJ_LAST       79
#define X005_POOL_WORDS     0x910
#define X006_W              8
#define X006_N              64
#define X006_NLAST          63
#define X006_HALF           4
#define X006_CROW           128
#define X006_CCELLROW       32
#define X006_ATLAS_PAD      28
#define X006_ATLAS_BLOCKROW 96
#define X006_COLOUR_BYTES   0x2000
#define X006_ATLAS_W        32
#define X006_ATLAS_H        0x100
#define X006_WIN_PLACES     0x0604AD00
#define X006_WIN_MODELS     0x0604AF80

#endif

#endif
