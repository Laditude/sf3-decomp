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

#endif
