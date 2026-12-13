/* text_icons.h: X003's extra text colours and its icon codes (24 Nov 2026, the user's round 29; docs/ENGINE_NOTES.md
 * "X003's text colours and the icon codes").
 *
 * Text colours: a character element's VDP1 colour is a look-up table (LUT mode, 16 entries) at MEM16(0x0603C640) +
 * colour * 4 (x003_char), from X003's table of 24 rows of 32 bytes at 0x0603C300 (x003_cells_init: rows 0-16 and 23,
 * each 0, 0x2000 | c, 0x2400 | c, 0x2008, 0x2408: the fill, its outline at colour-calculation ratio 1, the shadow's two;
 * sprite type 4, priority register 1, CRAM index c). Colour c is CRAM index c, from X003's 224 colours at 0x0603AF80
 * (x003_graphics_load). The original sets no row 17-22 (X009 lies over them while a film plays) and its CRAM 17-22 are
 * black, unused: TI_COLOURS adds two text colours there, 17 teal and 18 purple. Colour 23 is the Soulmate colour: the
 * shade task writes CRAM 23 every frame from its 32-colour cycle at 0x0603B484 (0x06039F7C's tail; the level name
 * 0x189 carries {0008}{0018}).
 *
 * Icon codes (TI_ICONS): codes ICON_CODE0 .. + ICON_N - 1 draw a 16 x 16 icon of 4-bit LUT entries, 16 wide, from the
 * text bank's icon block when the bank has one: its kanji table (*0x0020000C; the translated banks have no kanji)
 * starting with ICON_MAGIC, written by the build's text step (tools/text/item_text.py icon_block: Scenario 1's six
 * status-window element icons from the player's S1 disc, S3's Curse status icon). The block: +0 ICON_MAGIC, +4 the
 * icon count, +5 the LUT rows (at most ICON_ROWS), +6 the added colours (ICON_EXTRA: pairs written to colour RAM when an icon is drawn),
 * +7 the ninth icon's row (OPT_POISON_ELEMENT's Poison icon; 0 in a block of eight), +8 each icon's row (8 bytes), +16 the rows (16 entries of 0x2000 |
 * CRAM index each), then each icon (128 bytes). The rows go to X003's table rows ICON_ROW0.. and to VDP1 with each icon
 * drawn. A bank without the block (the Japanese text, a build without the step) never holds the codes; X017's
 * resistance row (OPT_RESISTANCE_ICONS) keeps the original's words then. The set is meant to be shared: the item
 * descriptions (OPT_WEAPON_TEXT) and the status page's resistances (OPT_RESISTANCE_ICONS) use it; a later display only
 * prints the codes. */
#ifndef TEXT_ICONS_H
#define TEXT_ICONS_H

/* TI_NAME_END: a cursed name's end {8, 0xFFFE} (tools/text/item_text.py mode 2) returns to the colour before it */
#ifdef PLATFORM_PC                                  /* (12 Dec 2026) an install's banks hold the codes whatever the switches say: always understood.
                                                       The originals' text has none of them (no colour 17 / 18, no 0xFFFE, no icon block) */
#define TI_COLOURS          1
#define TI_ICONS            1
#define TI_NAME_END         1
#else
#define TI_COLOURS          (OPT_FRIENDSHIP_COUNTER || OPT_WEAPON_TEXT)
#define TI_ICONS            (OPT_WEAPON_TEXT || OPT_RESISTANCE_ICONS)
#define TI_NAME_END         OPT_WEAPON_TEXT
#endif

#define TI_TEAL             17                      /* the extra colours (CRAM and LUT row = the colour) */
#define TI_PURPLE           18
#define TI_TEAL_RGB         0x5B20                  /* (0, 200, 176) */
#define TI_PURPLE_RGB       0x7D96                  /* (176, 96, 248) */
#define TI_SOULMATE         23
#define TI_LOCK             0x40000000              /* the colour's bit 30 (x003_colour(c | TI_LOCK)): x003_print_codes
                                                       leaves it over the text's own colour codes (8) until the style is
                                                       reset; x003_char's colour * 4 drops the bit */

#define TI_LUT_TABLE        0x0603C300              /* X003's 24 LUT rows (RAM), laid out at MEM16(0x0603C640) * 8 */
#define TI_LUT_VRAM(row)    (0x25C00000 + (MEM16(0x0603C640) + (row) * 4) * 8)
#define TI_COLOUR_TABLE     0x0603AF80              /* X003's 224 colours, copied to CRAM 0 by x003_graphics_load */

#define ICON_CODE0          0x100
#if OPT_POISON_ELEMENT
#define ICON_N              9                       /* the ninth: the Poison element's icon (ICON_POISON) */
#else
#define ICON_N              8
#endif
#define ICON_MAGIC          0x454C4943              /* 'ELIC' */
#define ICON_ROW0           19                      /* the icons' LUT rows: 19-22 */
#define ICON_ROWS           4
#define ICON_W              16                      /* the advance (x003_char, x003_measure) */
#define ICON_BLOCK          ((u8 *)MEM32(0x0020000C))
#define ICON_BANK_HAS()     (MEM32(MEM32(0x0020000C)) == ICON_MAGIC)
#define ICON_EXTRA(b)       ((b) + 16 + (b)[5] * 32 + (b)[4] * 128)    /* the added colours: +6 of them, (u16 CRAM index, u16 word) */
#define ICON_IS(c)          ((u32)((c) - ICON_CODE0) < ICON_N)
/* (OPT_POISON_ELEMENT, 6 Dec 2026) icon k's LUT row: +8 + k for the first eight, the header's +7 (0 in a block of eight or fewer)
 * for the ninth; a row of 0xFF is an icon the block leaves out (the Earth icon without the owner's tile, when the Poison icon
 * follows it); ICON_HAS(c): the bank's block holds icon code c */
#define ICON_ROW_OF(b, k)   ((k) < 8 ? (b)[8 + (k)] : (b)[7])
#define ICON_HAS(c)         ((u32)((c) - ICON_CODE0) < ICON_BLOCK[4] && ICON_ROW_OF(ICON_BLOCK, (u32)((c) - ICON_CODE0)) < ICON_BLOCK[5])

/* the icons (the order of tools/text/item_text.py ICONS) */
#define ICON_FIRE           (ICON_CODE0 + 0)
#define ICON_ICE            (ICON_CODE0 + 1)
#define ICON_SPARK          (ICON_CODE0 + 2)
#define ICON_WIND           (ICON_CODE0 + 3)
#define ICON_LIGHT          (ICON_CODE0 + 4)
#define ICON_DARK           (ICON_CODE0 + 5)
#define ICON_CURSE          (ICON_CODE0 + 6)
#define ICON_EARTH          (ICON_CODE0 + 7)        /* the Earth icon, made at build time, a stand-in from S3's Mithril item icon (13 Dec 2026)
                                                       (tools/text/earth_icon.py); without the S3 art the count stops at 7 */
#define ICON_POISON         (ICON_CODE0 + 8)        /* OPT_POISON_ELEMENT: the Poison element's icon (tools/text/poison_icon.py: S3's
                                                       Poison status skull recoloured, made at build time); its row at the
                                                       block's +7 */

#endif
