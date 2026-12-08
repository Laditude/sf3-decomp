/* blacksmith.h: the Blacksmith mod's Temper mark (options.h OPT_BLACKSMITH; the owner's round 88 BS5 shortcut, 4 Dec 2026).
 * A tempered weapon keeps its kind; its item word (record +0x2C / +0x2E worn, +0x30-+0x36 bag) carries bit 12. No reader of
 * an item word uses bit 12 (every kind lookup masks 0x1FF; bit 13 is a monster's carried item, bit 14 broken), whole-word
 * copies keep it (equip, give, trade, battle prep, saves, carry-over), the depot and the shops store kinds and drop it.
 * X002's recompute adds 1 to the worn weapon's attack rank (item row +8) for it; X027's Temper sets it. Every screen that
 * draws an item's icon from its word lays the sparkle over the icon's top left (BS_SPARKLE, 1ST's s1st_bs_sparkle; the
 * owner's round 93 BS16: the sparkle everywhere, the name in the default colour) */
#ifndef BLACKSMITH_H
#define BLACKSMITH_H

#define BS_TEMPER_MARK      0x1000
#define BS_TEMPERED(w)      (OPT_BLACKSMITH && ((w) & BS_TEMPER_MARK))
#define BS_STORE_MSG        0x821                   /* shared line bs_store (weapon-type name 0x81B + 6): "It will lose some edge in storage, is that okay?" */
#define BS_SPARKLE_SPELL    0x0D                    /* S3's Confuse: its spell icon's top-left 8 x 8 is the sparkle */

/* the sparkle over a 24 x 24 item icon at buf (24 bytes a row) when the word w is tempered, nothing otherwise; cg is where
 * ITEM_CG.DAT is (0x002D0000; the battle preparation's copy 0x002E0000). 1ST's HELPER s1st_bs_sparkle (1st.c; 1ST is
 * resident, so every module reaches it): call it after the icon's own marks */
#define BS_SPARKLE_AT       0x06018DB0
#define BS_ITEM_CG          0x002D0000
#define BS_SPARKLE(buf, w, cg)  CALLF(BS_SPARKLE_AT, void, (u8 *, s32, u32))((u8 *)(buf), (s32)(w), (u32)(cg))

#endif
