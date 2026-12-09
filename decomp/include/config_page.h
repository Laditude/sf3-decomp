/* The options pages (OPT_CONFIG_PAGE). 24 Nov 2026, round 29: a second page on L or R for the QoL settings that can
 * safely change during play ("If so, they would go on a secondary config window accessible by pressing L or R on the
 * standard config window ..."). 26 Nov 2026 (options1, phase 1 of the user's 24 Nov layout, DECISIONS "the options
 * pages"): with the switch X018's options menu (x018_options, 0x060895C8) is three pages instead of the original one:
 * page 1 and page 2 the user's rows (Message Speed .. Smart Target, Sky Tint .. Difficulty), page 3 the other in-game
 * settings (today's second page: Auto Cursor .. Friend Points). R the next page, L the one before (round 32: "L/R ok"),
 * each page's cursor kept. A row is on its page only when its catalog item (Core > Menu) is built: its switch below
 * (CFG_HAS_*); the original's rows keep their game-state bytes and effects, the user's labels and help lines (round 33,
 * "2 yes"). Without CONFIG_PAGE the original's menu, byte for byte.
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
 * (at each combat scene's start), X003 x003_expand (Text Pause, +0x118's low nibble, as a message is expanded) */
#ifndef CONFIG_PAGE_H
#define CONFIG_PAGE_H

/* the bytes (game-state offsets) and each value's place: CFG_<item> = offset << 8 | shift (0 the low nibble, 4 the high
 * one, 8 the whole byte) */
#define CFG_B_A             0x112           /* the cursor (low), the tint rows (high) */
#define CFG_B_B             0x113           /* the enemies' speed (low; reserved since 30 Nov 2026: the item was removed, the nibble stays 0), the palette (high) */
#define CFG_B_C             0x11A           /* Walcuray's level + 1 */
#define CFG_B_D             0x118           /* Text Pause (low; options2a, 27 Nov 2026), (reserved, high) Unbroken Music: continues
                                               in towns (a 2-bit value) */
#define CFG_B_E             0xF7            /* the Friendship Counter's mode (low: qol_runtime.h's bits 0-1, qol-3), (high) Sort HQ by Level's order */
#define CFG_CURSOR          (CFG_B_A << 8 | 0)    /* Faster automatic cursor: 0 normal, 1 fast (FAST_AUTO_CURSOR's speeds) */
#define CFG_TINTS           (CFG_B_A << 8 | 4)    /* the battle tint list's added rows (the PD's): 0 off, 1 on */
/* (CFG_B_B's low nibble, 0: Faster enemy movement, removed 30 Nov 2026 at the user's request; reserved so that saves and SF3GLOBAL keep their layout) */
#define CFG_PALETTE         (CFG_B_B << 8 | 4)    /* Colour-blind colours: 0 blue / orange, 1 white / red, 2 white / dark, 3 off */
#define CFG_WALCURAY        (CFG_B_C << 8 | 8)    /* Quiet Walcuray: player 2's driver level for his hum (0 mute, 127 full) */
#define CFG_FRIEND          (CFG_B_E << 8 | 0)    /* the Friendship Counter's place: 0 beside every name, 1 the selected pair's beside
                                                     the level name, 2 none (stored + 1: qol_runtime.h's QR_FC_NAMES, _LEVEL,
                                                     _NONE; X017 reads bits 0-1, the page keeps bits 2-3 0) */
#define CFG_SORT            (CFG_B_E << 8 | 4)    /* Sort HQ by Level: 0 highest first, 1 lowest first (stored + 1; X026 x026_lists). Took
                                                     the nibble that was reserved for Unbroken Music's volume adjustment (removed in round 39) */
#define CFG_TEXT_PAUSE      (CFG_B_D << 8 | 0)    /* Text Pause (page 1; round 40 I1): 0 Off, 1 Story (cutscenes only: story flag
                                                     0x116), 2 On (the writers' pauses, codes 4-6, as the original); stored + 1 */
#define CFG_MUSIC_TOWNS     (CFG_B_D << 8 | 4)    /* Unbroken Music: continues in towns (the high nibble: one bit a place, CFG_TOWNS_DEF; built 3 Dec 2026) */
/* Unbroken Music, Continues in towns (options.h OPT_UNBROKEN_MUSIC_HQ ...): the high nibble of +0x118, one bit a place (bit 4
 * HQ, 5 Blacksmith, 6 Pub, 7 Church); a set bit = the place differs from the build's default (CFG_TOWNS_DEF), so a nibble of
 * 0 is the build's default for all four */
#define CFG_TOWNS_PRESENT   ((OPT_UNBROKEN_MUSIC_HQ > 0) | (OPT_UNBROKEN_MUSIC_BLACKSMITH > 0) << 1 | (OPT_UNBROKEN_MUSIC_PUB > 0) << 2 | (OPT_UNBROKEN_MUSIC_CHURCH > 0) << 3)
#define CFG_TOWNS_DEF       ((OPT_UNBROKEN_MUSIC_HQ == 2) | (OPT_UNBROKEN_MUSIC_BLACKSMITH == 2) << 1 | (OPT_UNBROKEN_MUSIC_PUB == 2) << 2 | (OPT_UNBROKEN_MUSIC_CHURCH == 2) << 3)
#define CFG_HAS_TOWNS       (CFG_TOWNS_PRESENT != 0)
/* (r85 TM5, the owner: "only for buildings within towns") the scenes the place rule leaves alone, by the scene row's file id (+2):
 * S3's X1FNKA01 0x24A and X1FNKA6 0x24B (the Opening's and the Guarder's event scenes on the one village map FNKA01.MPD, their
 * scripts set the HQ / Church song by entry) and X1KANSHO 0x260 (the gallery's viewer on BLACK3.MPD). No other disc has a file id
 * above 0x242, so no S1 / S2 / PD scene meets it */
#define CFG_TOWN_EXEMPT(x1) ((u32)((x1) - 0x24A) <= 1 || (x1) == 0x260)
#define CFG_TOWN_EXEMPT_SCRIPT(x1) ((u32)((x1) - 0x24A) <= 1)   /* the scenes whose scripts start a place's song (X1KANSHO's only row does) */
/* the five bytes from +0xF5 (SF3GLOBAL's copy: the bytes of a word and one more, no data block) */
#define CFG_BYTES           5
#define CFG_OFFS_F5         (u32)((CFG_B_A - 0xF5) << 24 | (CFG_B_B - 0xF5) << 16 | (CFG_B_C - 0xF5) << 8 | (CFG_B_D - 0xF5))
#define CFG_OFF5_F5         (CFG_B_E - 0xF5)

/* (options1, 26 Nov 2026) the new rows' values: the game state has no spare byte left (OPEN_ISSUES O68), so they live in
 * event flag bytes 0x38-0x3A (flags 0x1C0-0x1D7, of the range every bank shares, cart/banks.c): zero in all 6,319 saved
 * states and 596 real saves (Work/tmp/config2/fl_census.py), named by no C of the modules, 1ST or any disc's scenes and by
 * no project scene (tools/scenes/flagindex.py). Every save layout keeps the flags whole, a new game clears them
 * (x002_new_game), S2 -> S3's carry-over copies flags 0x100-0xBFF with them (the settings go on, as +0xF4-0xFC do), and
 * SF3GLOBAL's options block carries them in its spare bytes +17-+19 (save_global.h SG_O_NEW). A field holds the value + 1,
 * 0 the default (CFG_DEF_*: the original's behaviour), as the bytes above. CFG_F_<row> = flag byte << 8 | width << 4 | shift.
 * The fields are stored and shown by the pages; what each does in play is phases 2-3 (Work/runs/agents/2026-11-26_options1.md;
 * phase 2a, options2a 27 Nov 2026: Sky Tint, Tint Strength, Auto Zoom, Auto Orientate and the three sound rows, each read where
 * it acts: X014 x014_tint, X007 x007_battle / x007_map_return, X008 x008_map_enter, X022 x022_begin / x022_end, 1ST
 * s1st_sound) */
#define CFG_FLAGS           ((u8 *)0x06030FA0)          /* the event flags (X002's flag array) */
#define CFG_FB_A            0x38                        /* flags 0x1C0-0x1C7 */
#define CFG_FB_B            0x39                        /* flags 0x1C8-0x1CF */
#define CFG_FB_C            0x3A                        /* flags 0x1D0-0x1D7 */
#define CFG_FB_D            0x3B                        /* flags 0x1D8-0x1DF: the debug hotkeys' master row (bits 0-1) */
#define CFG_FB_E            0x3C                        /* flags 0x1E0-0x1E7: the debug hotkeys' rows 1-4 (two bits each) */
#define CFG_FB_F            0x3D                        /* flags 0x1E8-0x1EF: the debug hotkeys' rows 5-8 */
#define CFG_FB_G            0x3E                        /* flags 0x1F0-0x1F7: the hotkeys' window counter (debug_hotkeys.h; not a setting) */
#define CFG_FB_H            0x3F                        /* flags 0x1F8-0x1FF: the debug hotkeys' rows 9-10 (r99 DH1 B) */
#define CFG_F_SKY_TINT      (CFG_FB_A << 8 | 4 << 4 | 0)  /* Sky Tint: 0 each battle's own, 1-10 one of the PD's ten on every battle */
#define CFG_F_AUTO_ZOOM     (CFG_FB_A << 8 | 2 << 4 | 4)  /* Auto Zoom: 0 Close, 1 Normal, 2 Far */
#define CFG_F_ORIENTATE     (CFG_FB_A << 8 | 2 << 4 | 6)  /* Auto Orientate Angle: 0 Off (camera memory), 1 On */
#define CFG_F_STRENGTH      (CFG_FB_B << 8 | 5 << 4 | 0)  /* Tint Strength: 0 none, 1-15 = 10 %-150 %, 10 the disc's */
#define CFG_F_BATTLE_SKIP   (CFG_FB_B << 8 | 2 << 4 | 5)  /* Battle Skip: 0 Off, 1 On (bit 7 of the byte spare) */
#define CFG_F_SMART_TARGET  (CFG_FB_C << 8 | 2 << 4 | 0)  /* Smart Target: 0 Off, 1 On */
#define CFG_F_BATTLE_SOUNDS (CFG_FB_C << 8 | 2 << 4 | 2)  /* Battle Sounds: 0 Off, 1 On */
#define CFG_F_MENU_SOUNDS   (CFG_FB_C << 8 | 2 << 4 | 4)  /* Menu Sounds: 0 Off, 1 On */
#define CFG_F_MAP_SOUNDS    (CFG_FB_C << 8 | 2 << 4 | 6)  /* Battle Map Sounds: 0 Off, 1 On */
/* the debug hotkeys (debug_hotkeys.h, tweaks/debug/debug-menu.json; 9 Dec 2026, round 37 / round 40 H1 H2): 0 the build's default (On), 1 Off, 2 On,
 * as the other rows (CFG_DEF_DK 1 = On); per save (round 39) */
#define CFG_F_DK_MASTER     (CFG_FB_D << 8 | 2 << 4 | 0)  /* Debug Hotkeys (page 2): every hotkey below on or off */
#define CFG_F_DK_WIN        (CFG_FB_E << 8 | 2 << 4 | 0)  /* Instant Win (Z) */
#define CFG_F_DK_DEFEAT     (CFG_FB_E << 8 | 2 << 4 | 2)  /* Instant Defeat (Y) */
#define CFG_F_DK_TARGET     (CFG_FB_E << 8 | 2 << 4 | 4)  /* Kill Target (X) */
#define CFG_F_DK_ACTIVE     (CFG_FB_E << 8 | 2 << 4 | 6)  /* Kill Active Unit (Start) */
#define CFG_F_DK_WALK       (CFG_FB_F << 8 | 2 << 4 | 0)  /* Walk Through Walls (Z) */
#define CFG_F_DK_CONTROL    (CFG_FB_F << 8 | 2 << 4 | 2)  /* Control Enemies (pad 2 Start in a combat scene) */
#define CFG_F_DK_MENU       (CFG_FB_F << 8 | 2 << 4 | 4)  /* the debug menu's button */
#define CFG_F_DK_PAUSE      (CFG_FB_F << 8 | 2 << 4 | 6)  /* Pause / Frame Step (X + Y + Z) */
#define CFG_F_DK_CUT        (CFG_FB_H << 8 | 2 << 4 | 0)  /* Animation Cut (R held in a combat scene; r99 DH1 B) */
#define CFG_F_DK_SKIP       (CFG_FB_H << 8 | 2 << 4 | 2)  /* Cutscene Skip (R on, L off, in a cutscene; r99 DH1 B) */
#define CFG_DEF_DK          1
#define CFG_F_FIELD(k)      (CFG_FLAGS[(k) >> 8] >> ((k) & 15) & ((1 << ((k) >> 4 & 15)) - 1))
/* the value of field K: its field less 1 when that is at most LAST, else DEF */
#define CFG_F_GET(k, def, last) ({ u32 _b = (u32)CFG_F_FIELD(k) - 1; _b <= (u32)(last) ? _b : (u32)(def); })
#define CFG_LAST_SKY_TINT   10
#define CFG_DEF_SKY_TINT    0               /* each battle's own tint (the original) */
#define CFG_LAST_STRENGTH   15
#define CFG_DEF_STRENGTH    10              /* the disc's tint (round 38: "10 the disc's") */
#define CFG_LAST_AUTO_ZOOM  2
#define CFG_DEF_AUTO_ZOOM   1               /* Normal (round 39: "autozoom normal"; the original's start, camera mode 0) */
#define CFG_LAST_ORIENTATE  1
#define CFG_DEF_ORIENTATE   0               /* Off (round 37, Q13 a: "default Off") */
#define CFG_LAST_ONOFF      1               /* Battle Skip, Smart Target, the three sound rows: 0 Off, 1 On */
#define CFG_DEF_BATTLE_SKIP 0               /* Off: the combat scenes play (the original) */
#define CFG_DEF_SMART_TARGET 1              /* On = S3 targeting, the original S2 / S3 / PD rule (round 81 ST2 B: "switched on by default"); Off = S1's */
#define CFG_DEF_SOUNDS      1               /* On: the sounds play (the original) */
#define CFG_LAST_TEXT_PAUSE 2               /* Text Pause: 0 Off, 1 Story, 2 On */
#define CFG_DEF_TEXT_PAUSE  2               /* On (round 40 I1: "'On' being default"): the original */

/* (options2a, 27 Nov 2026) a row's effect built in: the pages and the row's item (Core > Menu), as a run-time test for the
 * readers (if (CFG_ON(X)): the Saturn's constant, SF3PC's flags; options.h OPT()) */
#define CFG_ON(X)           (OPT(CONFIG_PAGE) && OPT(MENU_##X))
/* the camera mode (GS +0x11E, X005 x005_camera_mode) of an Auto Zoom value: Close 1 (-384.0), Normal 0 (-512.0, the
 * original's start), Far 2 (-768.0) */
#define CFG_ZOOM_MODE(v)    ((v) == 1 ? 0 : (v) == 0 ? 1 : 2)

/* the rows on pages 1 and 2 (options1): the page built and the row's item built (Core > Menu; options.h OPT_MENU_*). The
 * original's rows keep their bytes: Message Speed +0xFC (Slow .. Fastest; Instant with MENU_INSTANT_TEXT), Message Shadow
 * +0xF8, Window Colour +0xF5, Brightness +0xF6, Transparency +0xF9, Battle Guide +0x11D, Battle Message +0xFB, Sound
 * Channel +0xFD (Mono, Stereo; Mute with MENU_SOUND_MUTE), Battle Voices +0xFA, Auto Camera Angle +0x11B (off sets flag
 * 0x125), Difficulty flags 0x11C / 0x11D (shown while 0x060214D1 is set, as the original's) */
#define CFG_PAGES           OPT_CONFIG_PAGE
#define CFG_HAS_SPEED       (OPT_CONFIG_PAGE && OPT_MENU_MESSAGE_SPEED)
#define CFG_HAS_INSTANT     (CFG_HAS_SPEED && OPT_MENU_INSTANT_TEXT)
#define CFG_HAS_TEXT_PAUSE  (OPT_CONFIG_PAGE && OPT_MENU_TEXT_PAUSE)
#define CFG_HAS_SHADOW      (OPT_CONFIG_PAGE && OPT_MENU_MESSAGE_SHADOW)
#define CFG_HAS_COLOUR      (OPT_CONFIG_PAGE && OPT_MENU_WINDOW_COLOUR)
#define CFG_HAS_BRIGHT      (OPT_CONFIG_PAGE && OPT_MENU_WINDOW_BRIGHTNESS)
#define CFG_HAS_TRANS       (OPT_CONFIG_PAGE && OPT_MENU_WINDOW_TRANSPARENCY)
#define CFG_HAS_GUIDE       (OPT_CONFIG_PAGE && OPT_MENU_BATTLE_GUIDE)
#define CFG_HAS_MESSAGE     (OPT_CONFIG_PAGE && OPT_MENU_BATTLE_MESSAGE)
#define CFG_HAS_SKIP        (OPT_CONFIG_PAGE && OPT_MENU_BATTLE_SKIP)
#define CFG_HAS_SMART       (OPT_CONFIG_PAGE && OPT_MENU_SMART_TARGET)
#define CFG_HAS_SKY         (OPT_CONFIG_PAGE && OPT_MENU_SKY_TINT && OPT_BATTLE_TINTS)     /* (X014's tint list: x014_tint) */
#define CFG_HAS_STRENGTH    (OPT_CONFIG_PAGE && OPT_MENU_TINT_STRENGTH && OPT_BATTLE_TINTS)
#define CFG_HAS_SOUND       (OPT_CONFIG_PAGE && OPT_MENU_SOUND_CHANNEL)
#define CFG_HAS_MUTE        (CFG_HAS_SOUND && OPT_MENU_SOUND_MUTE)
#define CFG_HAS_BSOUNDS     (OPT_CONFIG_PAGE && OPT_MENU_BATTLE_SOUNDS)
#define CFG_HAS_MSOUNDS     (OPT_CONFIG_PAGE && OPT_MENU_MENU_SOUNDS)
#define CFG_HAS_MAPSOUNDS   (OPT_CONFIG_PAGE && OPT_MENU_MAP_SOUNDS)
#define CFG_HAS_VOICES      (OPT_CONFIG_PAGE && OPT_MENU_BATTLE_VOICES)
#define CFG_HAS_ZOOM        (OPT_CONFIG_PAGE && OPT_MENU_AUTO_ZOOM)
#define CFG_HAS_CAMERA      (OPT_CONFIG_PAGE && OPT_MENU_AUTO_CAMERA)
#define CFG_HAS_ORIENTATE   (OPT_CONFIG_PAGE && OPT_MENU_AUTO_ORIENTATE)
#define CFG_HAS_DIFFICULTY  (OPT_CONFIG_PAGE && OPT_MENU_DIFFICULTY)
/* the debug hotkeys: the item built with the retail debug code (Retail debug mode: STRIP_DEBUG off) and the pages. Page 2's master row
 * (before the difficulty, which stays the last row), page 4 the ten rows */
#define CFG_HAS_DK          (OPT_CONFIG_PAGE && OPT_DEBUG_HOTKEYS && !OPT_STRIP_DEBUG)
#define CFG_ROWS_4          (10 * CFG_HAS_DK)
#define CFG_PAGE_N          (3 + CFG_HAS_DK)            /* the pages built (page 4 only with the hotkeys) */
#if CFG_HAS_DK
#define CFG_ROWS_4_INIT     , CFG_ROWS_4
#else
#define CFG_ROWS_4_INIT
#endif
#define CFG_ROWS_1          (CFG_HAS_SPEED + CFG_HAS_TEXT_PAUSE + CFG_HAS_SHADOW + CFG_HAS_COLOUR + CFG_HAS_BRIGHT + CFG_HAS_TRANS + CFG_HAS_GUIDE +    \
                             CFG_HAS_MESSAGE + CFG_HAS_SKIP + CFG_HAS_SMART)
#define CFG_ROWS_2          (CFG_HAS_SKY + CFG_HAS_STRENGTH + CFG_HAS_SOUND + CFG_HAS_BSOUNDS + CFG_HAS_MSOUNDS +              \
                             CFG_HAS_MAPSOUNDS + CFG_HAS_VOICES + CFG_HAS_ZOOM + CFG_HAS_CAMERA + CFG_HAS_ORIENTATE +         \
                             CFG_HAS_DIFFICULTY + CFG_HAS_DK)

/* page 3 (today's second page): the page built and the item built */
#define CFG_HAS_CURSOR      (OPT_CONFIG_PAGE && OPT_FAST_AUTO_CURSOR)
#define CFG_HAS_PALETTE     (OPT_CONFIG_PAGE && OPT_COLOUR_BLIND_PALETTE)
#define CFG_HAS_WALCURAY    (OPT_CONFIG_PAGE && OPT_QUIET_WALCURAY)
#define CFG_HAS_TINTS       (OPT_CONFIG_PAGE && OPT_BATTLE_TINTS && OPT_PD_BATTLE_TINTS)
#define CFG_HAS_FRIEND      (OPT_CONFIG_PAGE && OPT_FRIENDSHIP_COUNTER)
#define CFG_HAS_SORT        (OPT_CONFIG_PAGE && OPT_SORT_HQ_BY_LEVEL)
#define CFG_HAS_TOWN_HQ     (OPT_CONFIG_PAGE && OPT_UNBROKEN_MUSIC_HQ)
#define CFG_HAS_TOWN_SMITH  (OPT_CONFIG_PAGE && OPT_UNBROKEN_MUSIC_BLACKSMITH)
#define CFG_HAS_TOWN_PUB    (OPT_CONFIG_PAGE && OPT_UNBROKEN_MUSIC_PUB)
#define CFG_HAS_TOWN_CHURCH (OPT_CONFIG_PAGE && OPT_UNBROKEN_MUSIC_CHURCH)
#define CFG_TOWN_ROWS       (CFG_HAS_TOWN_HQ + CFG_HAS_TOWN_SMITH + CFG_HAS_TOWN_PUB + CFG_HAS_TOWN_CHURCH)
#define CFG_ITEMS           (CFG_HAS_CURSOR + CFG_HAS_PALETTE + CFG_HAS_WALCURAY + CFG_HAS_TINTS + CFG_HAS_FRIEND +                              CFG_HAS_SORT) + CFG_TOWN_ROWS
#define CFG_ROWS_3          CFG_ITEMS
#define CFG_ROWS            (CFG_ROWS_1 + CFG_ROWS_2 + CFG_ROWS_3 + CFG_ROWS_4)

/* each item's last value and its default, the builder's setting (the valued switch: 1 + the setting's index) */
#define CFG_LAST_CURSOR     1
#define CFG_DEF_CURSOR      1               /* the item on: fast */
#define CFG_LAST_PALETTE    3               /* 3 Off (round 32, 24 Nov 2026: "need to be able to turn on/off"): the original colours */
#define CFG_DEF_PALETTE     (OPT_COLOUR_BLIND_PALETTE ? OPT_COLOUR_BLIND_PALETTE - 1 : 0)
#define CFG_LAST_WALCURAY   4               /* the page's values: 0 %, 25 %, 50 %, 75 %, 100 % (round 39; the level of each:
                                               CFG_LEVELS) */
#define CFG_DEF_WALCURAY    (OPT_QUIET_WALCURAY ? OPT_QUIET_WALCURAY - 1 : 4)
#define CFG_LAST_TINTS      1
#define CFG_DEF_TINTS       1               /* the item on: its rows apply */
#define CFG_LAST_SORT       1               /* 0 highest first, 1 lowest first */
#define CFG_DEF_SORT        (OPT_SORT_HQ_BY_LEVEL ? OPT_SORT_HQ_BY_LEVEL - 1 : 0)   /* the item's order: 1 highest first, 2 lowest first */
#define CFG_LAST_FRIEND     2
#define CFG_DEF_FRIEND      (OPT_FRIENDSHIP_COUNTER ? OPT_FRIENDSHIP_COUNTER - 1 : 0)   /* the item's place: 1 names, 2 level */

/* Walcuray's volumes as the driver levels his hum plays at (options.h QUIET_WALCURAY: 127 less 20 log10(100 / volume)
 * / 0.375 steps; 0 % mute: 0): 0 %, 25 %, 50 %, 75 % and 100 % (round 39; 1ST's WQ_STEPS the same), 0, 95, 111, 120, 127 */
#define CFG_WQ_LEVEL(v)     ((v) == 0 ? 0 : 127 - ((v) == 1 ? 32 : (v) == 2 ? 16 : (v) == 3 ? 7 : 0))
#define CFG_LEVELS          { CFG_WQ_LEVEL(0), CFG_WQ_LEVEL(1), CFG_WQ_LEVEL(2), CFG_WQ_LEVEL(3), CFG_WQ_LEVEL(4) }

/* The debug hotkeys (CFG_HAS_DK; the retail debug code's button functions each tested the debug byte 0x06023A1E, now also this): DK_ON(F)
 * a hotkey's row F (CFG_F_DK_*) and the master row (page 2) both On. DK_KEY(F, held, m) the single-button hotkeys of X, Y and Z (round 40 H1 a:
 * the three-button press belongs to that press alone): M of the held word, and exactly one of X / Y / Z held (0x70), for the forgiving window of
 * DK_WINDOW frames (1ST's s1st_frame_wait counts them in flag byte 0x3E while debug mode is on: the one button alone, else 0), so a three-button
 * press never fires one of them on the way. Without CFG_HAS_DK each is the original's test, the same code */
#define DK_WINDOW           8
#define DK_COUNT            CFG_FLAGS[CFG_FB_G]
#define DK_OFF(F)           (((CFG_FLAGS[(F) >> 8] >> ((F) & 15)) & 3) == 1)      /* the row's field is 1 (Off); 0 and 2 read On (CFG_DEF_DK) */
#define DK_ON(F)            (!CFG_HAS_DK || !(DK_OFF(CFG_F_DK_MASTER) || DK_OFF(F)))
#define DK_KEY(F, held, m)  (!CFG_HAS_DK ? ((held) & (m)) : (DK_ON(F) && ((held) & 0x70) == (m) && DK_COUNT >= DK_WINDOW))

#define CFG_STATE           ((u8 *)MEM32(0x0602A054))   /* the game state (X002's data word 7) */
/* the stored field of K (CFG_<item>): its nibble or byte */
#define CFG_RAW(k)          ((k) & 8 ? CFG_STATE[(k) >> 8] : ((k) & 4 ? CFG_STATE[(k) >> 8] >> 4 : CFG_STATE[(k) >> 8] & 15))
/* the value of K: its field less 1 when that is at most LAST, else DEF (a field of 0, the build's default) */
#define CFG_GET(k, def, last)   ({ u32 _b = (u32)CFG_RAW(k) - 1; _b <= (u32)(last) ? _b : (u32)(def); })
/* the cursor fast: anything but "normal" (1) in its nibble, as its default is fast (CFG_DEF_CURSOR) */
#define CFG_FAST_CURSOR()   ((CFG_STATE[CFG_B_A] & 15) != 1)
/* (27 Nov 2026, sync4b) X039's x039_fac_pick (decomp/s3/x039.c; tools/decomp/x039_map.json pin), which X007's
 * x007_target_pick calls by address: the marker's speed and the pause by the game state's cursor (x007_fac_pick in
 * X007 until then, moved for X007's room with the Synchronology's split battles) */
#define CFG_AT_FAC_PICK     0x060C6B18

#endif
