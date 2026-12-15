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
#define BS_GAMBLE_MSG       0x822                   /* shared lines bs_gamble_offer 0x822 (the owner's quote) and bs_gamble_ask 0x823 (the question) */
#define BS_GAMBLE_PRICE     9500                    /* the owner's 9.5k */
#define BS_VISIT_FLAG       0x2D8                   /* story flag, cleared by a scene change: the Gamble was offered this visit */
#define BS_WON(battle)      (0x380 + (battle) - 220)    /* X007's battle-won flag is 0x380 + the battle id (x007.c: + (id & 127)); S3's id is the battle's number - 220 (0x51 = battle 301) */
#define BS_CH5_FLAG         BS_WON(317)             /* 0x3E1: S3's battle 317 won (chapter 4's end): chapter 5 on (docs/BESTIARY.md's chapter ends) */
#define BS_CH6_FLAG         BS_WON(322)             /* 0x3E6: S3's battle 322 won (chapter 5's end): chapter 6 on */
#define BS_ORICHALCUM       286                     /* the material item of the Orichalcum rows of MATERIALS (103 Dark Matter, 101 / 102 the mithrils) */
#define BS_ARG_BACK         0x10000                 /* x027_blacksmith's msg: the smith was spoken to from behind the counter */
#define BS_ARG_SCEN_SHIFT   18                      /* ... and bits 18-19 the scenario (0 S3, 1 S1, 2 S2) */
/* from behind the counter (the owner's Gamble): the smith's placed angle (the scene's actor table) and the leader's facing agree within 0x17FF
 * (X008's test of a talk key's facing, as hq_bestiary.h's HQB_NEAR): the leader looks the way the smith does, so stands at his back. A talk entry
 * of type 3 fires from any side, so the scene's handler decides; it asks BEFORE anything turns the actors. The leader's object is X008's unit object
 * of the force's leader (GS +0x100), +8 its angle */
#define BS_LEADER_ANGLE     MEMS16((*(u8 **)(0x0605C5B0 + 4 * ((u8 *)MEM32(0x0602A054))[0x100])) + 8)
#define BS_NEAR(c, a)       ((u32)((s16)((c) - (a)) + 0x17FF) <= 0x2FFE)
#define BS_BACK_OF(angle)   ((OPT_BLACKSMITH && BS_NEAR((angle), BS_LEADER_ANGLE)) ? BS_ARG_BACK : 0)
#define BS_SPARKLE_SPELL    0x0D                    /* S3's Confuse: its spell icon's top-left 8 x 8 is the sparkle */
/* the sparkle in gold (the owner's XI5, round 85: "coloured gold instead of silvery blue"). The item icons' palette (X003 0x0603AF80, the
 * same 512 bytes in S1's, S2's and S3's X003) is ramps of colours: the Confuse sparkle's pixels are the silvery-blue entries 0x50 (the centre and
 * the loose dots), 0x51 (the arms) and 0x52 (the tips); each is drawn as the entry 10 on, 0x5A, 0x5B, 0x5C: the gold ramp the game's own
 * gold sparkles use (ITEM_CG.DAT pictures 89 Light of Hope, 91 Fairy Powder, 134 Gungnir: centre 0x5A or white, arms 0x5B, tips 0x5C).
 * Any other index is drawn as it is */
#define BS_SPARKLE_BLUE     0x50
#define BS_SPARKLE_GOLD     0x5A
#define BS_SPARKLE_SHADES   3
#define BS_SPARKLE_GILD(v)  ((u8)((v) - BS_SPARKLE_BLUE) < BS_SPARKLE_SHADES ? (v) + (BS_SPARKLE_GOLD - BS_SPARKLE_BLUE) : (v))

/* the sparkle over a 24 x 24 item icon at buf (24 bytes a row) when the word w is tempered, nothing otherwise; cg is where
 * ITEM_CG.DAT is (0x002D0000; the battle preparation's copy 0x002E0000). 1ST's HELPER s1st_bs_sparkle (1st.c; 1ST is
 * resident, so every module reaches it): call it after the icon's own marks */
#define BS_SPARKLE_AT       0x06018DB0
#define BS_ITEM_CG          0x002D0000
#define BS_SPARKLE(buf, w, cg)  CALLF(BS_SPARKLE_AT, void, (u8 *, s32, u32))((u8 *)(buf), (s32)(w), (u32)(cg))

#endif
