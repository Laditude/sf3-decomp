/* wide_ids.h: the PC's wider ids (docs/WIDE_IDS.md; the switches OPT_WIDE_ITEMS, _SPELLS, _CLASSES, _CHARS, _BATTLES, _FACES
 * and _SHOPS in options.h). Written by hand, not generated. Phase 0 (30 Nov 2026): the pattern, the caps, the end marks and
 * the sidecar addresses; no site is converted yet.
 *
 * The rule: a converted site is written WIDE_SEL(KIND, original, wide). On the Saturn (no PLATFORM_PC) the macro IS the
 * original expression and the wide one is never compiled, so the object code is the original's. On the PC it is
 * `OPT(WIDE_KIND) ? wide : original`, a runtime flag. Structural code (the sidecar tables, their accessors) exists under
 * PLATFORM_PC only. Compare registry_monsters.h / registry_specials.h, whose accessors expand to `r[0x78]` etc. with the switch
 * off; those two kinds keep their own headers.
 *
 *   WIDE_SEL(KIND, orig, wide)     the site's expression; KIND is ITEMS, SPELLS, CLASSES, CHARS, BATTLES, FACES or SHOPS
 *   WIDE_CAP(KIND)                 how many ids the kind has (original count or PC cap)
 *   WIDE_END(KIND)                 the end mark of a list (the original's 0xFF or 999, or 0xFFFF on the PC)
 *   PC_IDX_BASE(KIND)              the kind's 1 MB window in the extension region (PC only)
 *   PC_IDX_SUB(KIND, n)            the n-th (0-7) 128 KB sub-block of the window: one u16 plane of 65,535 entries (PC only)
 *   PC_IDX_U16(KIND, n, i)         element i of that plane, an lvalue (PC only)
 */
#ifndef WIDE_IDS_H
#define WIDE_IDS_H

#include "sf3.h"
#include "options.h"

/* options.h refuses OPT_WIDE_* = 1 without PLATFORM_PC (the #error there): every file that includes sf3.h meets it */

/* the original's counts (ids that exist) and the original end marks */
#define WIDE_CAP_ORIG_ITEMS     512     /* the 9-bit item word */
#define WIDE_CAP_ORIG_SPELLS    256     /* a byte (text code 0x15 masks 0x7F: 128) */
#define WIDE_CAP_ORIG_CLASSES   256     /* a byte, shared with the monster id */
#define WIDE_CAP_ORIG_CHARS     60      /* S3's record array (engine maximum 126) */
#define WIDE_CAP_ORIG_BATTLES   128     /* `id & 0x7F` */
#define WIDE_CAP_ORIG_FACES     300     /* X022's face table rows */
#define WIDE_CAP_ORIG_SHOPS     41      /* X023's lists */
#define WIDE_END_ORIG_LIST      0xFF    /* hero list, X024 promotions (byte lists) */
#define WIDE_END_ORIG_GROUP     999     /* portrait groups in X017 and X008 */

/* the PC's caps: 16 bits with 0xFFFF as the end mark (so the highest id is 0xFFFE = 65,534); characters 1,024 (the user) */
#define WIDE_CAP_PC_ITEMS       65534
#define WIDE_CAP_PC_SPELLS      65534
#define WIDE_CAP_PC_CLASSES     65534
#define WIDE_CAP_PC_CHARS       1024
#define WIDE_CAP_PC_BATTLES     65534
#define WIDE_CAP_PC_FACES       65534
#define WIDE_CAP_PC_SHOPS       65534
#define WIDE_END_PC             0xFFFF  /* the end mark of every wide list; id 0xFFFF is reserved */

#ifdef PLATFORM_PC

#define WIDE_SEL(KIND, orig, wide)  (OPT(WIDE_##KIND) ? (wide) : (orig))
#define WIDE_CAP(KIND)              (OPT(WIDE_##KIND) ? WIDE_CAP_PC_##KIND : WIDE_CAP_ORIG_##KIND)
#define WIDE_END(KIND)              (OPT(WIDE_##KIND) ? WIDE_END_PC : WIDE_END_ORIG_LIST)

/* The sidecar region: 0x23000000-0x24EFFFFF is the Saturn session's part of the extension region (the plan, 30 Nov 2026).
 * Wide ids take 0x23000000-0x23FFFFFF: sixteen 1 MB windows, seven used (one per kind), nine free. 0x24000000-0x24EFFFFF is
 * kept for the PC-size tables (EXTENSION_LIMITS.md rows, request 46). A window is eight 128 KB sub-blocks: 128 KB holds a
 * u16 plane of 65,535 entries (131,070 B), so one plane per sub-block, the end mark 0xFFFF being entry 65,535's value. */
#define PC_IDX_WINDOW           0x00100000u
#define PC_IDX_SUB_SIZE         0x00020000u
#define PC_IDX_ITEMS            0x23000000u
#define PC_IDX_SPELLS           0x23100000u
#define PC_IDX_CLASSES          0x23200000u
#define PC_IDX_CHARS            0x23300000u
#define PC_IDX_BATTLES          0x23400000u
#define PC_IDX_FACES            0x23500000u
#define PC_IDX_SHOPS            0x23600000u
#define PC_IDX_FREE_FIRST       0x23700000u     /* 0x23700000-0x23FFFFFF: nine windows, free for later kinds (derived keys: phase 10) */
#define PC_IDX_SIZES_FIRST      0x24000000u     /* 0x24000000-0x24EFFFFF: the PC-size tables (request 46) */
#define PC_IDX_END              0x24F00000u     /* first address past the region */

/* characters: the window holds the u16 planes at sub-blocks 0-3 (1,024 entries are 2 KB; the rest of a sub-block is slack)
 * and, from +0x80000, the friendship triangle: 1,024 x 1,023 / 2 = 523,776 B (the window ends at +0xFFFFF) */
#define PC_IDX_CHARS_FRIEND     (PC_IDX_CHARS + 0x00080000u)
#define PC_IDX_CHARS_FRIEND_SIZE 523776u

#define PC_IDX_BASE(KIND)       (PC_IDX_##KIND)
#define PC_IDX_SUB(KIND, n)     (PC_IDX_##KIND + (u32)(n) * PC_IDX_SUB_SIZE)
#define PC_IDX_U16(KIND, n, i)  (((volatile u16 *)PC_IDX_SUB(KIND, n))[(i)])

/* A save's PC-only unit state (30 Nov 2026, SF3PC's question on phase 7's container): the unit planes of the wide ids (spells
 * plane 0 SPELL_PL_UNIT, the classes' unit plane, later the items') hold state, the other planes are data the install fills at
 * boot. A save carries 60 character records (units 0-59) through the scratch record (unit 127), so the planes' scratch element
 * is no place to restore them. X002's export 30 (x002_save) calls pc_save_out(buf) once the file's data is in buf; export 31
 * (x002_load, every load: Continue, the one room's Load, the Synchronology's) calls pc_save_in(buf) after the records are
 * unpacked. The platform keeps the unit planes' elements of characters 0-59 in the save's container, keyed by the buffer it
 * writes from / reads into, and fills them back at pc_save_in; a Saturn save (no container) leaves them 0. The planes are keyed
 * by record address, (addr - 0x0602BAA0) / 0xB0: characters 0-59 (0x06033BE0 + 0xB0 c) are indices 188-247, monsters 0x80-0xBB
 * indices 128-187; the scratch record (unit 127, 0x06030EF0) is off that grid: it has its own element, 127 (pc_spell_unit_i,
 * pc_cls_unit_i; wfix 2 Dec 2026), so the copies through it (x002_record_save / load) carry the hi bytes. Where records are cleared or
 * imported whole the planes follow: decomp/include/wide_units.h.
 * (15 Dec 2026, P1b A) The same two calls carry the depot's and the deals' count planes (pc_sizes.h PC_SZ_DEPOT_COUNTS, _DEALS_COUNTS,
 * and the bank layer's stores' PC_SZ_STORE_COUNTS; x002.c PC_COUNTS): PC_SZ_COUNTS_USED bytes each, kept as they are at pc_save_out
 * and written back at pc_save_in, 0 for a save without them. A plane is 0 unless a count is above 9, so a game that never keeps more
 * than 9 of an item writes the container it wrote before. pc_save_in runs before x002_load hands the campaign block to the bank layer
 * (bank_after_load): a block it does not read is cleared with its stores' planes (banks.c campaign_clear) */
void pc_save_out(const u8 *buf);
void pc_save_in(const u8 *buf);
/* (17 Dec 2026, BT1 on the PC) one kind of the container only, e.g. "bt_records" (the Bestiary Trackers' state at CART_BT_ADDR):
 * written back from BUF's container, or zeros when the file has none (the wide key's rule). For the carry-over and the import
 * (wide_units.h pc_wide_chars_in) when no WIDE_* option is on and so pc_save_in is not called there (SF3PC p0/src/savewide.cpp) */
void pc_save_in_kind(const u8 *buf, const char *kind);

#else   /* the Saturn: the original expression, the wide one is never compiled */

#define WIDE_SEL(KIND, orig, wide)  (orig)
#define WIDE_CAP(KIND)              WIDE_CAP_ORIG_##KIND
#define WIDE_END(KIND)              WIDE_END_ORIG_LIST

#endif

#endif
