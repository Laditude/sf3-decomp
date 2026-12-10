/* Extended characters, phase 1 (OPT_EXTENDED_CHARS; docs/EXTENDED_CHARACTERS.md 2.2 and 4.1; cex2, 9 Dec 2026): where the records of
 * the characters past S3's 60 live. The ids 61 to CHAR_COUNT (registry_chars.h: 80, 100, 120 or 126 by the step) are 176-byte
 * records (0xB0, the layout of S3's own: registry_chars.h REC_*) in the 4 MB cartridge's CART_CHARS range (cart_map.h), read and
 * written through the cache-through mirror (0x22xxxxxx: the SH-2's cache is not coherent with a load by the CD or DMA, and the
 * state is plain data written by the CPU). Id 60 is the leader alias and has no record (CHAR_SLOT(60) = 59).
 *
 *   +0      64 bytes   header (CHX_HEAD_*): magic 'CHR1', version, the count and the step, the offsets below, written at each boot
 *                      (x002_main, cart_chx_init) and again by a new game (cart_chx_clear)
 *   +64     11,616     the records of ids 61-126, id - 61 apart (laid out for the largest step: the other steps use a prefix)
 *   +11680  36         the force nibbles of ids 61-126 (a nibble each, id 61 the high nibble of byte 0; 33 bytes, padded to a word)
 *   +11716  6,108      the friendship points of the pairs with an id of 61 up, FRIEND_PAIRS(126) - FRIEND_PAIRS(60) = 6,105 bytes (the
 *                      points of the first 60 slots stay where S3 has them: x002_friend_*, a later phase)
 *   +17824  to 80 KB   the data part (the build's _CHARS.BIN, phase 9): class rows, start rows, growth rates, names, the art rows
 * Phase 1 writes only the header and uses the records; the nibbles and points are cleared with them and read by phases 2 and 6.
 * The state (records, nibbles, points) is what a save holds (phase 7); the header and the data part are the build's.
 *
 * No cartridge (CART_PRESENT() false): nothing is read or written (a build with the switch refuses to start without one: 1st.c
 * CART_ONLY_USERS). The PC has no cartridge: its build keeps OPT_EXTENDED_CHARS off in this phase (CHX_ON 0 there).
 * NOT VERIFIED ON REAL HARDWARE (the cartridge's record reads are on the A-bus: docs/EXTENDED_CHARACTERS.md 2.3, measured in cex2). */
#ifndef CHAR_EXT_H
#define CHAR_EXT_H

#include "cart_map.h"
#include "registry_chars.h"

#if OPT_EXTENDED_CHARS && !defined(PLATFORM_PC)
#define CHX_ON              1
#else
#define CHX_ON              0
#endif

#define CHX_ADDR            CART_CHARS_ADDR                     /* cache-through */
#define CHX_ID_FIRST        61                                  /* the first extended id (60 is the leader alias) */
#define CHX_IDS_MAX         (CHAR_COUNT_MAX - CHAR_COUNT_REFERENCE)       /* 66: the layout's size */

#define CHX_HEAD_BYTES      64
#define CHX_MAGIC           0x43485231u                         /* 'CHR1' */
#define CHX_VERSION         1
#define CHX_REC_OFF         CHX_HEAD_BYTES
#define CHX_NIB_OFF         (CHX_REC_OFF + CHX_IDS_MAX * CHAR_REC_SIZE)
#define CHX_NIB_BYTES       (((CHX_IDS_MAX + 1) / 2 + 3) & ~3)
#define CHX_PTS_OFF         (CHX_NIB_OFF + CHX_NIB_BYTES)
#define CHX_PTS_BYTES       ((FRIEND_PAIRS(CHAR_COUNT_MAX) - FRIEND_PAIRS(CHAR_COUNT_REFERENCE) + 3) & ~3)
#define CHX_DATA_OFF        (CHX_PTS_OFF + CHX_PTS_BYTES)       /* the state ends here: 17,824 */
#define CHX_STATE_BYTES     CHX_DATA_OFF

_Static_assert(CHX_REC_OFF % 4 == 0 && CHAR_REC_SIZE % 4 == 0, "char_ext: the records must be word aligned (the record copies are word loops)");
_Static_assert(CHX_DATA_OFF == 17824 && CHX_DATA_OFF <= 18 * 1024, "char_ext: the state (records, nibbles, points) is within 18 KB at 126 characters");
_Static_assert(CHX_DATA_OFF < CART_CHARS_BYTES, "char_ext: the state past the cartridge map's CART_CHARS range");

/* the header's words (u32 each, big-endian as the SH-2 stores them) */
#define CHX_H(i)            MEM32(CHX_ADDR + 4 * (i))
#define CHX_H_MAGIC         0
#define CHX_H_VERSION_COUNT 1                                   /* u16 version, u16 CHAR_COUNT */
#define CHX_H_STEP          2                                   /* OPT_EXTENDED_CHARS: 1-4 */
#define CHX_H_REC_OFF       3
#define CHX_H_NIB_OFF       4
#define CHX_H_PTS_OFF       5
#define CHX_H_DATA_OFF      6

/* the record of the extended character `id` (CHX_ID_FIRST to CHAR_COUNT), in the cache-through mirror */
#define CHAR_EXT_REC(id)    ((u8 *)(CHX_ADDR + CHX_REC_OFF + ((u32)(id) - CHX_ID_FIRST) * CHAR_REC_SIZE))
/* is `id` one (the range test x002_record makes: one compare, ids 61 to CHAR_COUNT) */
#define CHAR_EXT_ID(id)    ((u32)(id) - CHX_ID_FIRST < CHAR_EXT_COUNT)
#define CHAR_EXT_NIBBLES    ((u8 *)(CHX_ADDR + CHX_NIB_OFF))
#define CHAR_EXT_POINTS     ((u8 *)(CHX_ADDR + CHX_PTS_OFF))

/* the three helpers of the cartridge code block (cart_map.h CART_FUNCS entries 7 and 8; X002 has no room for the loops) */
static inline __attribute__((always_inline)) void chx_head(void)
{
    CHX_H(CHX_H_MAGIC) = CHX_MAGIC;
    CHX_H(CHX_H_VERSION_COUNT) = (CHX_VERSION << 16) | CHAR_COUNT;
    CHX_H(CHX_H_STEP) = OPT_EXTENDED_CHARS;
    CHX_H(CHX_H_REC_OFF) = CHX_REC_OFF;
    CHX_H(CHX_H_NIB_OFF) = CHX_NIB_OFF;
    CHX_H(CHX_H_PTS_OFF) = CHX_PTS_OFF;
    CHX_H(CHX_H_DATA_OFF) = CHX_DATA_OFF;
}

/* the state cleared (records, nibbles, points) and the header written: a new game, a bank switch (cart_chx_clear) */
static inline __attribute__((always_inline)) void chx_clear(void)
{
    u32 i;
    for (i = CHX_HEAD_BYTES; i < CHX_STATE_BYTES; i += 4) MEM32(CHX_ADDR + i) = 0;
    chx_head();
}

/* the boot's call (x002_main, cart_chx_init): the header written, and the state cleared when the cartridge did not hold this
 * build's (a power-on cartridge, another program's bytes, another step: the records of a different layout must not be read) */
static inline __attribute__((always_inline)) void chx_init(void)
{
    if (CHX_H(CHX_H_MAGIC) != CHX_MAGIC || CHX_H(CHX_H_VERSION_COUNT) != ((CHX_VERSION << 16) | CHAR_COUNT)) chx_clear();
    else chx_head();
}

/* the calls from the modules: through the code block's table, once it is loaded (x002_main loads it before any of them) */
#if CHX_ON
#define CHX_INIT_CALL()     do { if (CART_CODE_READY()) CART_CALL(cart_chx_init, void, (void))(); } while (0)
#define CHX_CLEAR_CALL()    do { if (CART_CODE_READY()) CART_CALL(cart_chx_clear, void, (void))(); } while (0)
#endif

#endif /* CHAR_EXT_H */
