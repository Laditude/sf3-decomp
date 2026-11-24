/* The options menu's second page (OPT_CONFIG_PAGE; the user, 24 Nov 2026, round 29: "If so, they would go on a
 * secondary config window accessible by pressing L or R on the standard config window. This would also be the case for
 * any other QoL items that can be adjusted in game and whose settings don't need to be determined at a build level, such
 * as the cursor speed and enemy movement speed"). X018's options menu (x018_options, 0x060895C8): L or R opens the page,
 * L or R goes back. It lists the settings of the items built into this disc that can safely change during play
 * (Work/analysis/runtime_settings_2026-11-24.md); an item not built is not on it.
 *
 * The values live in five spare bytes of the game state (the census: zero in all 6,319 saved states of S3's engine and
 * 596 real saves, Work/tmp/config2/gs_census.py; no code reads or writes them but X002's carry-over, which copies +0xF7,
 * +0x118 and +0x11A from an older scenario's save, as it does the options), so every save keeps its own (the original
 * layout and the unified one both save the game state verbatim), a new game clears them (x002_new_game clears the game
 * state), and SF3GLOBAL's options block carries them as the main menu's defaults (save_global.h SG_O_CFG; sg_apply at a
 * new game). A value is a nibble or a byte (Walcuray's): 0 for "the build's default" (the item's setting in the builder,
 * its valued switch), else the value + 1 (Walcuray's: the driver level + 1, CFG_LEVELS), so a save or SF3GLOBAL from
 * before the page, a new game with no SF3GLOBAL, or a value past the item's last all read as the build's default.
 *
 * Who reads them, each when it acts (nothing caches them): X017 x017_page_friends (the Friendship Counter's place, at each
 * draw: qol_runtime.h QR_FC_MODE), X007 x007_battle (the turn-start flight) and x007_target_pick
 * (the AI's target cursor), x007_ai_turn and x007_unit_walk_path (an enemy's walk), x007_map_look (the colour-blind
 * palette, made at each pick), 1ST s1st_sound_pump (Walcuray's level, set before each start of his hum), X014 x014_tint
 * (at each combat scene's start) */
#ifndef CONFIG_PAGE_H
#define CONFIG_PAGE_H

/* the bytes (game-state offsets) and each value's place: CFG_<item> = offset << 8 | shift (0 the low nibble, 4 the high
 * one, 8 the whole byte) */
#define CFG_B_A             0x112           /* the cursor (low), the tint rows (high) */
#define CFG_B_B             0x113           /* the enemies' speed (low), the palette (high) */
#define CFG_B_C             0x11A           /* Walcuray's level + 1 */
#define CFG_B_D             0x118           /* (reserved) Unbroken Music: continues in towns (a place a 2-bit value) */
#define CFG_B_E             0xF7            /* the Friendship Counter's mode (low: qol_runtime.h's bits 0-1, qol-3), (reserved)
                                             * Unbroken Music's volume (high) */
#define CFG_CURSOR          (CFG_B_A << 8 | 0)    /* Faster automatic cursor: 0 normal, 1 fast (FAST_AUTO_CURSOR's speeds) */
#define CFG_TINTS           (CFG_B_A << 8 | 4)    /* the battle tint list's added rows (the PD's): 0 off, 1 on */
#define CFG_ENEMY           (CFG_B_B << 8 | 0)    /* Faster enemy movement: 0 1x, 1 1.5x, 2 2x, 3 3x, 4 Instant */
#define CFG_PALETTE         (CFG_B_B << 8 | 4)    /* Colour-blind colours: 0 blue / orange, 1 white / red, 2 white / dark, 3 off */
#define CFG_WALCURAY        (CFG_B_C << 8 | 8)    /* Quiet Walcuray: player 2's driver level for his hum (0 mute, 127 full) */
#define CFG_FRIEND          (CFG_B_E << 8 | 0)    /* the Friendship Counter's place: 0 beside every name, 1 the selected pair's beside
                                                     the level name, 2 none (stored + 1: qol_runtime.h's QR_FC_NAMES, _LEVEL,
                                                     _NONE; X017 reads bits 0-1, the page keeps bits 2-3 0) */
#define CFG_MUSIC_VOLUME    (CFG_B_E << 8 | 4)    /* (reserved) Unbroken Music: the volume adjustment */
#define CFG_MUSIC_TOWNS     (CFG_B_D << 8 | 8)    /* (reserved) Unbroken Music: continues in towns */
/* the five bytes from +0xF5 (SF3GLOBAL's copy: the bytes of a word and one more, no data block) */
#define CFG_BYTES           5
#define CFG_OFFS_F5         (u32)((CFG_B_A - 0xF5) << 24 | (CFG_B_B - 0xF5) << 16 | (CFG_B_C - 0xF5) << 8 | (CFG_B_D - 0xF5))
#define CFG_OFF5_F5         (CFG_B_E - 0xF5)

/* on the page: the page built and the item built */
#define CFG_HAS_CURSOR      (OPT_CONFIG_PAGE && OPT_FAST_AUTO_CURSOR)
#define CFG_HAS_ENEMY       (OPT_CONFIG_PAGE && OPT_ENEMY_MOVE_SPEED)
#define CFG_HAS_PALETTE     (OPT_CONFIG_PAGE && OPT_COLOUR_BLIND_PALETTE)
#define CFG_HAS_WALCURAY    (OPT_CONFIG_PAGE && OPT_QUIET_WALCURAY)
#define CFG_HAS_TINTS       (OPT_CONFIG_PAGE && OPT_BATTLE_TINTS && OPT_PD_BATTLE_TINTS)
#define CFG_HAS_FRIEND      (OPT_CONFIG_PAGE && OPT_FRIENDSHIP_COUNTER)
#define CFG_ITEMS           (CFG_HAS_CURSOR + CFG_HAS_ENEMY + CFG_HAS_PALETTE + CFG_HAS_WALCURAY + CFG_HAS_TINTS + CFG_HAS_FRIEND)

/* each item's last value and its default, the builder's setting (the valued switch: 1 + the setting's index) */
#define CFG_LAST_CURSOR     1
#define CFG_DEF_CURSOR      1               /* the item on: fast */
#define CFG_LAST_ENEMY      4
#define CFG_DEF_ENEMY       (OPT_ENEMY_MOVE_SPEED ? OPT_ENEMY_MOVE_SPEED - 1 : 0)
#define CFG_LAST_PALETTE    3               /* 3 Off (round 32, 24 Nov 2026: "need to be able to turn on/off"): the original colours */
#define CFG_DEF_PALETTE     (OPT_COLOUR_BLIND_PALETTE ? OPT_COLOUR_BLIND_PALETTE - 1 : 0)
#define CFG_LAST_WALCURAY   10              /* the page's values: mute, 10 % .. 100 % (the level of each: CFG_LEVELS) */
#define CFG_DEF_WALCURAY    (OPT_QUIET_WALCURAY ? OPT_QUIET_WALCURAY - 1 : 10)
#define CFG_LAST_TINTS      1
#define CFG_DEF_TINTS       1               /* the item on: its rows apply */
#define CFG_LAST_FRIEND     2
#define CFG_DEF_FRIEND      (OPT_FRIENDSHIP_COUNTER ? OPT_FRIENDSHIP_COUNTER - 1 : 0)   /* the item's place: 1 names, 2 level */

/* Walcuray's volumes as the driver levels his hum plays at (options.h QUIET_WALCURAY: 127 less 20 log10(100 / volume)
 * / 0.375 steps; mute 0), mute and 10 % .. 100 % */
#define CFG_WQ_LEVEL(v)     ((v) == 0 ? 0 : 127 - ((v) == 1 ? 53 : (v) == 2 ? 37 : (v) == 3 ? 28 : (v) == 4 ? 21 :         \
                             (v) == 5 ? 16 : (v) == 6 ? 12 : (v) == 7 ? 8 : (v) == 8 ? 5 : (v) == 9 ? 2 : 0))
#define CFG_LEVELS          { CFG_WQ_LEVEL(0), CFG_WQ_LEVEL(1), CFG_WQ_LEVEL(2), CFG_WQ_LEVEL(3), CFG_WQ_LEVEL(4),            \
                              CFG_WQ_LEVEL(5), CFG_WQ_LEVEL(6), CFG_WQ_LEVEL(7), CFG_WQ_LEVEL(8), CFG_WQ_LEVEL(9),            \
                              CFG_WQ_LEVEL(10) }

#define CFG_STATE           ((u8 *)MEM32(0x0602A054))   /* the game state (X002's data word 7) */
/* the stored field of K (CFG_<item>): its nibble or byte */
#define CFG_RAW(k)          ((k) & 8 ? CFG_STATE[(k) >> 8] : ((k) & 4 ? CFG_STATE[(k) >> 8] >> 4 : CFG_STATE[(k) >> 8] & 15))
/* the value of K: its field less 1 when that is at most LAST, else DEF (a field of 0, the build's default) */
#define CFG_GET(k, def, last)   ({ u32 _b = (u32)CFG_RAW(k) - 1; _b <= (u32)(last) ? _b : (u32)(def); })
/* the cursor fast: anything but "normal" (1) in its nibble, as its default is fast (CFG_DEF_CURSOR) */
#define CFG_FAST_CURSOR()   ((CFG_STATE[CFG_B_A] & 15) != 1)

#endif
