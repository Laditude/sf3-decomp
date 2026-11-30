/* The Campaign select (switch OPT_CAMPAIGN_SELECT; docs/BUILDER_GUIDE.md "Campaign select", docs/SCENARIO_BANKS.md 13.13):
 * the list of campaigns of the Definitive. The user's flow (23 Nov 2026, playtest P2, DECISIONS "the Definitive's start
 * and each campaign's flow"): the title, Start, a generic Gabriel's room (S3's X1DREAM, scene 1 entry 1), where the list
 * opens; Scenario 1, 2 or 3 chosen, that scenario's own Gabriel scene (its X1DREAM in its bank: S1 and S2 scene 4 entry
 * 1, through the portals CAMPSEL_ROOM_SCENE + bank; Scenario 3: S3's room goes on), the Synchronology its own room (S3's
 * as the placeholder). An overlay of its own (decomp/s3/campsel.c, built by tools/decomp/campsel_build.py), linked at
 * 0x06078000 (the overlay slot: X1DREAM loads X033 there, and loads it again after the list), opened by S3's X1DREAM
 * (x1dream.c) with CAMPSEL_OPEN from the disc file CAMPSEL_FILE (an added file: the builder gives the id, as the
 * specials block's).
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
 * called with the file's id (it reads its banners from the same file) and flags (CAMPSEL_RESET_X003: X003's state
 * reset first, where it is not usable, as at S3's title). It needs the overlay slot 0x06078000-0x0607FFFF and the top of
 * 1ST's texture map free (campsel.c), X003 resident. (28 Nov 2026, DECISIONS round 52: the one Gabriel's room.) S3's X1DREAM
 * opens it from the room's Begin: it returns CAMPSEL_STAY with the choice byte (CAMPSEL_CHOICE) set to the entry's action and
 * the game state's scene untouched (the room goes on with that campaign's own opening, no scene change), or CAMPSEL_BACK
 * when cancelled (the room returns to its Begin / Load / Erase / Copy menu). The confirm buttons are ignored for CAMPSEL_LOCK
 * frames after the list opens, so a button held through the menu does not choose the first entry */
#define CAMPSEL_OPEN(flags) (CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))(CAMPSEL_FILE, CAMPSEL_BASE, 0, CAMPSEL_CODE), \
                             CALLF(CAMPSEL_BASE, s32, (s32, s32))(CAMPSEL_FILE, flags))
#define CAMPSEL_RESET_X003  1
#define CAMPSEL_STAY        0
#define CAMPSEL_LEAVE       1           /* (before round 52: the list wrote the next scene; no route does now) */
#define CAMPSEL_BACK        2
#define CAMPSEL_LOCK        40          /* loop waits: 40 (round 57 IN12; round 52 IN1 asked for the length of X003's pause code 4, 60
                                         * frames, the "text skip pause"); fixed, not the Text Pause option's setting; a button still
                                         * held after it chooses (the pad word repeats) */
#define CAMPSEL_ROOM_SCENE  0x1E0

/* the choice made, handed on to the new game: one byte in the free run of work RAM-H at 0x060FC440 (docs/RAM_SLACK.md):
 * 0 none, else CAMPSEL_ACT_BANK + the bank (0 S3, 1 S1, 2 S2, 3 the PD) of the scenario whose new game follows */
#define CAMPSEL_CHOICE      0x060FC440
/* (round 52) 1 once the room carried a finished Scenario 1 record into Scenario 2's new game (X1DREAM): bank_new_game then
 * keeps the carried records and force nibbles (0x060FC441-0x060FC443 were free, docs/RAM_SLACK.md) */
#define CAMPSEL_IMPORT      0x060FC441
#define CAMPSEL_ACT_BANK    0x10        /* an entry's action: start that bank's new game (bank in the low bits) */
#define CAMPSEL_ACT_OPTIONS 0x20        /* the engine's configuration menu, then back to the list */
#define CAMPSEL_ACT_SYNC    0x30        /* the Synchronology: its Gabriel's room (S3's as the placeholder), then S3's flow */
#define CAMPSEL_ACT_NONE    0x00        /* not built: the entry is shown and refuses */
/* (the Synchronology's phase 1, banks.h BANK_SYNC) S3's room's new game with CAMPSEL_ACT_SYNC chosen goes to
 * BANK_CHOICE_SCENE + 4 (0x1F4, x002.c), whose portal in S3's bank file starts the cut (banks_build.py all_s3_bank) */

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
