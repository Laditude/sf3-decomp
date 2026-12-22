/* Extended items, the item block (OPT_EXTENDED_ITEMS, the 512 step; xit2, 22 Dec 2026: step 2 of the build plan in
 * Work/runs/agents/2026-12-21_xit1_handover.md 4.6). The rows of the item ids past the resident ones live in the 4 MB cartridge's
 * free tail (cart_map.h CART_ITEMS), read there whole from one disc file at each start of X002's main loop (x002_main), as the
 * specials block is: the cartridge code block's cart_item_block (item_block_load below; X002's hook is the call, ITEM_BLOCK_LOAD_CALL)
 * reads it and checks its header. X002's row look-up (x002_item_row, export 41) answers those ids from it. The PC has no cartridge:
 * its build keeps the switch off (ITEM_BLOCK_ON 0 there), as Extended characters' (char_ext.h CHX_ON).
 *
 * The file (tools/data/items_block.py, the builder's _XITEMS.BIN; whole sectors, read through the cache-through mirror: a load by the
 * CD never updates the SH-2's cache):
 *   +0     32 bytes   the header (ITEM_BLOCK_H_*): magic 'XIT1', u16 version, u16 step (OPT_EXTENDED_ITEMS), u16 the rows' first id,
 *                     u16 their count, u32 the rows' offset; the rest 0 (the later steps' parts: the counts, the text, the icons)
 *   +32    24 x rows  the rows of ids BANK_ITEM_BLOCK_FIRST to 511 (banks.h): with the scenario layer 318-511, whose X002 keeps
 *                     300-317 (banks.h BANK_ITEM_ROWS); without it 300-511, rows 300-317 empty (the S1 and S2 items have no row
 *                     there: they are the layer's). A row is S3's layout (registry_items.h ITEM_ROW_*); an id no content gives
 *                     has an empty row (all 0: type 0, not equipment, no flag)
 * Step 2 places only the rows. The block's room (cart_map.h CART_ITEMS_BYTES, 55,296 bytes) is laid out for the later steps too:
 * the counts' bytes past 256, the item text, the icon table and pictures, the list buffers (the handover's 4.6).
 *
 * No cartridge: the build does not start (1st.c CART_ONLY_USERS), so the readers need no test. NOT VERIFIED ON REAL HARDWARE (the
 * rows are read on the A-bus; Beetle has no wait states). */
#ifndef ITEM_BLOCK_H
#define ITEM_BLOCK_H

#include "cart_map.h"
#include "registry_items.h"

#if OPT_EXTENDED_ITEMS && !defined(PLATFORM_PC)
#define ITEM_BLOCK_ON           1
#else
#define ITEM_BLOCK_ON           0
#endif

#define ITEM_BLOCK_ADDR         CART_ITEMS_ADDR         /* 0x227F2000, cache-through */
#define ITEM_BLOCK_MAGIC        0x58495431u             /* 'XIT1' */
#define ITEM_BLOCK_VERSION      1
#define ITEM_BLOCK_HEAD         32
#define ITEM_BLOCK_ROWS_OFF     ITEM_BLOCK_HEAD         /* the rows follow the header */
#define ITEM_BLOCK_ROWS         (ITEM_BLOCK_ADDR + ITEM_BLOCK_ROWS_OFF)
/* the header's words (big-endian, as the SH-2 stores them) */
#define ITEM_BLOCK_H_MAGIC      0                       /* +0 */
#define ITEM_BLOCK_H_VERSION    1                       /* +4: u16 version, u16 step */
#define ITEM_BLOCK_H_ROWS       2                       /* +8: u16 the first id, u16 the rows */
#define ITEM_BLOCK_H_ROWS_OFF   3                       /* +12 */
#define ITEM_BLOCK_ROWS_MAX     (ITEM_ID_LIMIT - ITEM_COUNT_REFERENCE)     /* 212: ids 300-511, the layout without the layer */

/* the file's id on the image (the builder names it: -DITEM_BLOCK_FILE=N, in every directory of an image at the same id, as the
 * cartridge code block's); this default only lets the switch's code be compiled and measured without a build */
#ifndef ITEM_BLOCK_FILE
#define ITEM_BLOCK_FILE         1211
#endif

/* the bytes the file can hold (the header and 212 rows, whole sectors): what the read writes, what a bad header clears */
#define ITEM_BLOCK_FILE_MAX     ((ITEM_BLOCK_HEAD + ITEM_BLOCK_ROWS_MAX * ITEM_ROW_SIZE + 0x7FF) & ~0x7FF)   /* 6,144: 3 sectors (5,120 bytes used) */

_Static_assert(ITEM_BLOCK_FILE_MAX <= CART_ITEMS_BYTES, "item_block: the rows past the cartridge map's CART_ITEMS range");
_Static_assert((ITEM_BLOCK_ADDR & 0x7FF) == 0, "item_block: a file is read to a sector's boundary");

/* the read (the code block's cart_item_block; x002_main's call at each start, after the code block is in place): 1ST's whole-file load
 * (0x060124F4: id, address; waited for) into ITEM_BLOCK_ADDR, then the header checked: a header not this build's (no file read, another
 * version or step, a different layout) clears the file's bytes (1ST's word clear 0x0601706C), so every row past the resident ones reads
 * as an empty row. The first id is not checked here (the code block is built without the scenario layer's flag): the builder writes
 * the file for the build's layout (tools/data/items_block.py --first) */
static inline __attribute__((always_inline)) void item_block_load(void)
{
    const volatile u32 *h = (const volatile u32 *)ITEM_BLOCK_ADDR;
    ((s32 (*)(s32, u32))FN1ST(0x060124F4))(ITEM_BLOCK_FILE, ITEM_BLOCK_ADDR);
    if (h[ITEM_BLOCK_H_MAGIC] != ITEM_BLOCK_MAGIC || h[ITEM_BLOCK_H_VERSION] != ((ITEM_BLOCK_VERSION << 16) | OPT_EXTENDED_ITEMS)
        || h[ITEM_BLOCK_H_ROWS_OFF] != ITEM_BLOCK_ROWS_OFF)
        ((void (*)(u32, s32))FN1ST(0x0601706C))(ITEM_BLOCK_ADDR, ITEM_BLOCK_FILE_MAX / 4);
}

/* X002's hook (x002_main): through the code block's table; a build with the switch has the block in place from 1ST's boot
 * (cart_map.h CART_CODE_AT_BOOT: the switch brings OPT_CART_CODE), so the call needs no test */
#if ITEM_BLOCK_ON
#define ITEM_BLOCK_LOAD_CALL()  CART_CALL(cart_item_block, void, (void))()
#endif

#endif /* ITEM_BLOCK_H */
