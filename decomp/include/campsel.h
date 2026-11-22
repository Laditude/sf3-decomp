/* The Campaign select (switch OPT_CAMPAIGN_SELECT; docs/BUILDER_GUIDE.md "Campaign select", docs/SCENARIO_BANKS.md 13.14):
 * the list the Definitive's title opens when the player presses Start, before Gabriel's room. An overlay of its own
 * (decomp/s3/campsel.c, built by tools/decomp/campsel_build.py), linked at 0x06078000 (the overlay slot the Bestiary
 * uses: nothing of the title holds it, X033 loads there later), loaded by the title scene (X1OPMOV, x1opmov.c) from the
 * disc file CAMPSEL_FILE (an added file: the builder gives the id, as the specials block's) and called at its start.
 *
 * The entries and their texts come from the data block the build appends (campsel_build.py writes it from
 * tools/builder/text/wording.xlsx, keys game.campaign.*): which entries are open on this disc, what each starts. */
#ifndef CAMPSEL_H
#define CAMPSEL_H

#ifndef CAMPSEL_FILE
#define CAMPSEL_FILE        0           /* the disc file of the overlay (0: the title doesn't open the select) */
#endif
#define CAMPSEL_BASE        0x06078000

/* the choice made, handed on to the new game: one byte in the free run of work RAM-H at 0x060FC440 (docs/RAM_SLACK.md):
 * 0 none, else CAMPSEL_ACT_BANK + the bank (0 S3, 1 S1, 2 S2, 3 the PD) of the scenario whose new game follows */
#define CAMPSEL_CHOICE      0x060FC440
#define CAMPSEL_ACT_BANK    0x10        /* an entry's action: start that bank's new game (bank in the low bits) */
#define CAMPSEL_ACT_OPTIONS 0x20        /* the engine's configuration menu, then back to the list */
#define CAMPSEL_ACT_NONE    0x00        /* not built: the entry is shown and refuses */

#define CAMPSEL_MAGIC       0x43534C31  /* 'CSL1' */
#define CAMPSEL_ENTRIES     8
/* the data block: u32 magic, u32 count; then count x 8 bytes: u8 open (0 or 1), u8 action, u16 name, u16 info, u16 off
 * (offsets of NUL-ended ASCII strings from the block's start: the name, the entry's description, the line shown while
 * the entry is not open) */

#endif
