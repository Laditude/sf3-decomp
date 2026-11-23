/* The Campaign select (switch OPT_CAMPAIGN_SELECT; docs/BUILDER_GUIDE.md "Campaign select", docs/SCENARIO_BANKS.md 13.13):
 * the list the Definitive's title opens when the player presses Start, before Gabriel's room. An overlay of its own
 * (decomp/s3/campsel.c, built by tools/decomp/campsel_build.py), linked at 0x06078000 (the overlay slot the Bestiary
 * uses: nothing of the title holds it, X033 loads there later), opened by the title scene (X1OPMOV, x1opmov.c) with
 * CAMPSEL_OPEN from the disc file CAMPSEL_FILE (an added file: the builder gives the id, as the specials block's).
 *
 * The file: the overlay's code and its data block, padded to CAMPSEL_CODE bytes (the part a scene loads), then the
 * entries' banners (160 x 52 RGB pictures, the user's 15 Nov 2026 mockups; tools/decomp/campsel_art.py composes them from
 * the player's discs at build time), which the overlay reads into VDP1 memory itself. The entries and their texts come
 * from the data block (campsel_build.py writes it from tools/builder/text/wording.xlsx, keys game.campaign.*): which
 * entries are open on this disc, what each starts, which banner each shows. */
#ifndef CAMPSEL_H
#define CAMPSEL_H

#ifndef CAMPSEL_FILE
#define CAMPSEL_FILE        0           /* the disc file of the overlay (0: the title doesn't open the select) */
#endif
#define CAMPSEL_BASE        0x06078000
#define CAMPSEL_CODE        0x8000      /* the file's first part: code and block, to X013's start (0x06080000) */

/* the list opened from a scene: the code part loaded to CAMPSEL_BASE (1ST's load of part of a file, waited for), then
 * called with the file's id (it reads its banners from the same file). 1: an open entry was chosen (CAMPSEL_CHOICE set
 * for the new game), 0: the player backed out. Any scene can open it this way (the title's Start today; where it opens
 * is the user's call, playtest P2): it needs the overlay slot 0x06078000-0x0607FFFF and the top of 1ST's texture map
 * (CAMPSEL_ART_BYTES, campsel.c) free, X003 resident */
#define CAMPSEL_OPEN()      (CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))(CAMPSEL_FILE, CAMPSEL_BASE, 0, CAMPSEL_CODE), \
                             CALLF(CAMPSEL_BASE, s32, (s32))(CAMPSEL_FILE))

/* the choice made, handed on to the new game: one byte in the free run of work RAM-H at 0x060FC440 (docs/RAM_SLACK.md):
 * 0 none, else CAMPSEL_ACT_BANK + the bank (0 S3, 1 S1, 2 S2, 3 the PD) of the scenario whose new game follows */
#define CAMPSEL_CHOICE      0x060FC440
#define CAMPSEL_ACT_BANK    0x10        /* an entry's action: start that bank's new game (bank in the low bits) */
#define CAMPSEL_ACT_OPTIONS 0x20        /* the engine's configuration menu, then back to the list */
#define CAMPSEL_ACT_NONE    0x00        /* not built: the entry is shown and refuses */

#define CAMPSEL_MAGIC       0x43534C32  /* 'CSL2' (23 Nov 2026: banners; 'CSL1' had none) */
#define CAMPSEL_ENTRIES     8
#define CAMPSEL_BANNER_W    160
#define CAMPSEL_BANNER_H    52
#define CAMPSEL_BANNER_BYTES (CAMPSEL_BANNER_W * CAMPSEL_BANNER_H * 2)
#define CAMPSEL_NO_BANNER   0xFF
/* the data block: u32 magic, u32 count, u32 art_off (the banners' byte offset in the file, CAMPSEL_CODE), u32 art_bytes
 * (whole sectors; 0: no banners); then count x 12 bytes: u8 open (0 or 1), u8 action, u8 banner (its number in the art,
 * CAMPSEL_NO_BANNER: the entry's name instead), u8 0, u16 name, u16 info, u16 off, u16 0 (offsets of NUL-ended ASCII
 * strings from the block's start: the name, the entry's description, the line shown while the entry is not open). Banner
 * k is CAMPSEL_BANNER_BYTES from art_off + k * CAMPSEL_BANNER_BYTES: big-endian RGB words, bit 15 set, row by row */

#endif
