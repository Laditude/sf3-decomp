/* Bookcase ordered (options.h OPT_BOOKCASE_ORDERED; catalog tp-bookcase-ordered): the HQ bookcase's sort, a HELPER in X039
 * (decomp/s3/x039.c; X039 is resident from x002_main's first load to the ending's movie, so wherever X025 runs), which X025's
 * x025_bookcase calls by address once it has copied the shown entries: X025's own room (3,096 bytes, 336 free in parts of
 * 100 bytes and less) can't hold it. The address is a pin in tools/decomp/x039_map.json (the relink keeps it there; the
 * packed layout has it in the dead tail of 0x060C6814's slot, 636 bytes, its C 316: 312 bytes from 0x060C6958, the C 292). */
#ifndef BOOKCASE_SORT_H
#define BOOKCASE_SORT_H

#define BC_AT_SORT          0x060C6958

/* (entries, count, keys): X025's shown entries (16 bytes each, each one's section in its condition word, +2), their count,
 * and an area of 16 x count bytes for the sort keys (X025's 8 KB portrait buffer) */
#define x039_bookcase_sort  CALLF(BC_AT_SORT, void, (s16 *, s32, u8 *))

/* Bookcase pool fix (options.h OPT_FIX_BOOKCASE_POOL): X025's frame parts moved out of X003's pool while the bookcase is
 * open, their elements lent where a letter would be lost (decomp/s3/x039.c x039_bcp_*; x025.c "Bookcase pool fix"). HELPERs in
 * X039, pins in tools/decomp/x039_map.json. Each takes X025's window words (0x0607AA74) and its area over the source table
 * (0x06078C24: the records, then the map) */
#define BC_AT_POOL_CLEAR    0x060C3C04
#define BC_AT_POOL_LEND     0x060C4810
#define BC_AT_POOL_RESTORE  0x060C1E5C
#define x039_bcp_clear      CALLF(BC_AT_POOL_CLEAR, void, (u32, u32 *, u32 *))    /* (window, wins, area): X003 export 8 over
                                                                      the window, then the lent elements off the free list */
#define x039_bcp_lend       CALLF(BC_AT_POOL_LEND, void, (u32 *, u32 *))          /* (wins, area) */
#define x039_bcp_restore    CALLF(BC_AT_POOL_RESTORE, void, (u32 *, u32 *))       /* (wins, area) */

#endif
