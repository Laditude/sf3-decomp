/* blacksmith.h: the Blacksmith mod's Temper mark (options.h OPT_BLACKSMITH; the owner's round 88 BS5 shortcut, 4 Dec 2026).
 * A tempered weapon keeps its kind; its item word (record +0x2C / +0x2E worn, +0x30-+0x36 bag) carries bit 12. No reader of
 * an item word uses bit 12 (every kind lookup masks 0x1FF; bit 13 is a monster's carried item, bit 14 broken), whole-word
 * copies keep it (equip, give, trade, battle prep, saves, carry-over), the depot and the shops store kinds and drop it.
 * X002's recompute adds 1 to the worn weapon's attack rank (item row +8) for it; X027's Temper sets it; X017 shows it (the
 * name in green, a sparkle on the icon). */
#ifndef BLACKSMITH_H
#define BLACKSMITH_H

#define BS_TEMPER_MARK      0x1000
#define BS_TEMPERED(w)      (OPT_BLACKSMITH && ((w) & BS_TEMPER_MARK))
#define BS_TEMPER_TEXT      4                       /* X003's text colour 4: green (32, 184, 24) */
#define BS_STORE_MSG        0x821                   /* shared line bs_store (weapon-type name 0x81B + 6): "It will lose some edge in storage, is that okay?" */
#define BS_SPARKLE_SPELL    0x0D                    /* S3's Confuse: its spell icon's top-left 8 x 8 is the sparkle */

#endif
