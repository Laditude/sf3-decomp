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
#define CFG_CURSOR          (CFG_B_A << 8 | 0)    /* Faster automatic cursor: 0 normal (the default), 1 fast (FAST_AUTO_CURSOR's speeds) */
#define CFG_TINTS           (CFG_B_A << 8 | 4)    /* the battle tint list's added rows (the PD's): 0 off, 1 on */
/* (CFG_B_B's low nibble, 0: Faster enemy movement, removed 30 Nov 2026 at the user's request; reserved so that saves and SF3GLOBAL keep their layout) */
#define CFG_PALETTE         (CFG_B_B << 8 | 4)    /* Colour-blind colours: 0 blue / orange, 1 white / red, 2 white / dark, 3 off */
#define CFG_WALCURAY        (CFG_B_C << 8 | 8)    /* Quiet Walcuray: player 2's driver level for his hum (0 mute, 127 full) */
#define CFG_FRIEND          (CFG_B_E << 8 | 0)    /* the Friendship Counter's place: 0 beside every name, 1 the selected pair's beside
                                                     the level name, 2 none (stored + 1: qol_runtime.h's QR_FC_NAMES, _LEVEL,
                                                     _NONE; X017 reads bits 0-1, the page keeps bits 2-3 0) */
#define CFG_SORT            (CFG_B_E << 8 | 4)    /* Sort HQ by Level: 0 highest first, 1 lowest first, 2 the order they joined (stored + 1; X026: X steps it). Took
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
/* (ag2a, 16 Dec 2026: the debug hotkeys merged into R7) the debug hotkeys' bytes. Main took 0x3D and 0x3F (hq_sell.h, the HQ
 * sale's waiting total) and 0x3E (weather.h) after the branch was built on 0x3B-0x3F, so they moved to the flag bytes of the
 * shared engine range 0x100-0x1FF that nothing else names (the census in Work/runs/agents/2026-12-16_ag2a_handover.md: every
 * flag call with a constant in all C, every flag-array index and address, the tools, the scene lists and the Synchronology's
 * shared list; zero in every censused state and save). Like 0x38-0x3A they are never swapped by the scenario layer (it swaps
 * 0x380 / 0x400 up), so one value serves every bank of a save, a new game clears them and S2 -> S3's carry-over copies them.
 *   0x3B (flags 0x1D8-0x1DF): the master row bits 0-1, Animation Cut bits 2-3, Cutscene Skip bits 4-5 (bits 6-7 free)
 *   0x3C (flags 0x1E0-0x1E7): rows 1-4 (Instant Win, Instant Defeat, Kill Target, Kill Active Unit)
 *   0x2F (flags 0x178-0x17F): rows 5-8 (Walk Through Walls, Control Enemies, the debug menu's button, Pause / Frame Step)
 *   0x2E bits 4-7 (flags 0x174-0x177): the forgiving window's count (DK_COUNT, not a setting; bit 0 is flag 0x170, X025's,
 *   bits 1-3 free); every write keeps the low nibble */
#define CFG_FB_DK1          0x3B                        /* flags 0x1D8-0x1DF: the master row, rows 9-10 */
#define CFG_FB_DK2          0x3C                        /* flags 0x1E0-0x1E7: rows 1-4 (two bits each) */
#define CFG_FB_DK3          0x2F                        /* flags 0x178-0x17F: rows 5-8 */
#define CFG_FB_DKC          0x2E                        /* flags 0x170-0x177: bits 4-7 the window's count */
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
#define CFG_F_DK_MASTER     (CFG_FB_DK1 << 8 | 2 << 4 | 0)  /* Debug Hotkeys (page 4's first row; page 2's until DH2 A): every hotkey below on or off */
#define CFG_F_DK_WIN        (CFG_FB_DK2 << 8 | 2 << 4 | 0)  /* Instant Win (Z) */
#define CFG_F_DK_DEFEAT     (CFG_FB_DK2 << 8 | 2 << 4 | 2)  /* Instant Defeat (Y) */
#define CFG_F_DK_TARGET     (CFG_FB_DK2 << 8 | 2 << 4 | 4)  /* Kill Target (X) */
#define CFG_F_DK_ACTIVE     (CFG_FB_DK2 << 8 | 2 << 4 | 6)  /* Kill Active Unit (Start) */
#define CFG_F_DK_WALK       (CFG_FB_DK3 << 8 | 2 << 4 | 0)  /* Walk Through Walls (Z) */
#define CFG_F_DK_CONTROL    (CFG_FB_DK3 << 8 | 2 << 4 | 2)  /* Control Enemies (pad 2 Start in a combat scene) */
#define CFG_F_DK_MENU       (CFG_FB_DK3 << 8 | 2 << 4 | 4)  /* the debug menu's button */
#define CFG_F_DK_PAUSE      (CFG_FB_DK3 << 8 | 2 << 4 | 6)  /* Pause / Frame Step (X + Y + Z) */
#define CFG_F_DK_CUT        (CFG_FB_DK1 << 8 | 2 << 4 | 2)  /* Animation Cut (R held in a combat scene; r99 DH1 B) */
#define CFG_F_DK_SKIP       (CFG_FB_DK1 << 8 | 2 << 4 | 4)  /* Cutscene Skip (R on, L off, in a cutscene; r99 DH1 B) */
#define CFG_DEF_DK          1
/* (difficulty-config, 3 Dec 2026; its bytes moved 16 Dec 2026, dfc1, the owner's DFC1 "A)") the Difficulty page's values: the last five
 * event flag bytes, 0x1FB-0x1FF (flags 0xFD8-0xFFF), story bytes no scenario uses (the proof: Work/runs/agents/2026-12-16_dfc1_handover.md:
 * no flag call, flag-array index, script op or table word of any disc's scenes, the modules, 1ST or the project's scenes names them;
 * zero in every censused state and save). The engine range every bank shares (0x20-0x3F) has no room left, so with the item the
 * scenario layer stops its per-bank swap five bytes short of the flags' end (banks.c BANK_KEEP_TAIL): in the Synchronology one value
 * serves every scenario, as in a Standalone (DC1 "A) per save"). A new game clears them (x002_new_game), every save layout keeps
 * them (the flags whole); the carry-overs from an older scenario's save copy flags below 0xC00 only, so a carried new game starts
 * with the defaults. X018's rows reach them as flag bytes 0x7B-0x7F + CFG_FAR (OP_FLAG of 0x40-0x7F: bytes no options row names).
 * A percent or points field is its slider position XOR its default position (5: 0), so a field of 0 (a new game, a save from
 * before) is "no change"; a regen field is its points (0-5), Custom a bit. Bits 4-7 of 0x1FF and bit 7 of 0x1FE are never set (All
 * Stats reads bits 4-5 of 0x1FF as its knob and never writes them): flag 0xFFF (bit 7 of 0x1FF) is every disc's warp tables' and
 * battle handler tables' "no guard" flag (a guard of 0xFFF is tested and must read clear; x002_warp, x007_table_lookup), and S2's
 * X12BALJI tests it. Read by X012 x012_dcfg (x012_deploy_monsters), written by X018's Difficulty page */
#define CFG_FB_DC1          0x1FB                       /* flags 0xFD8-0xFFF: HP (bits 0-3), MP (4-7) */
#define CFG_FB_DC2          0x1FC                       /* Attack, Defence */
#define CFG_FB_DC3          0x1FD                       /* Agility, Luck */
#define CFG_FB_DC4          0x1FE                       /* Move (bits 0-3), HP Regen (4-6) */
#define CFG_FB_DC5          0x1FF                       /* MP Regen (bits 0-2), Custom (bit 3), All Stats' knob (4-5, always 0); 6-7 never set */
#define CFG_FAR             0x180                       /* an options row's flag byte 0x40-0x7F names flag byte + 0x180 (x018.c op_byte) */
#define CFG_F_DC_HP         (CFG_FB_DC1 << 8 | 4 << 4 | 0)
#define CFG_F_DC_MP         (CFG_FB_DC1 << 8 | 4 << 4 | 4)
#define CFG_F_DC_ATK        (CFG_FB_DC2 << 8 | 4 << 4 | 0)
#define CFG_F_DC_DEF        (CFG_FB_DC2 << 8 | 4 << 4 | 4)
#define CFG_F_DC_AGI        (CFG_FB_DC3 << 8 | 4 << 4 | 0)
#define CFG_F_DC_LUCK       (CFG_FB_DC3 << 8 | 4 << 4 | 4)
#define CFG_F_DC_MOVE       (CFG_FB_DC4 << 8 | 4 << 4 | 0)
#define CFG_F_DC_HPREG      (CFG_FB_DC4 << 8 | 3 << 4 | 4)
#define CFG_F_DC_MPREG      (CFG_FB_DC5 << 8 | 3 << 4 | 0)
#define CFG_DC_CUSTOM       8                           /* the Custom bit of CFG_FB_DC5 */
#define CFG_DC_LAST_PCT     15              /* the five percent rows' last slider position (+100 %) */
#define CFG_DC_DEF_PCT      5               /* ... and the position of 0 % (each step 10 %) */
#define CFG_DC_LAST_PT      10              /* Luck and Move: -5 to +5 */
#define CFG_DC_DEF_PT       5
#define CFG_DC_LAST_REGEN   5
#define CFG_F_FIELD(k)      (CFG_FLAGS[(k) >> 8] >> ((k) & 15) & ((1 << ((k) >> 4 & 15)) - 1))
/* a Difficulty page field's value (its slider position) */
#define CFG_DC_GET(k, def)  ((u32)CFG_F_FIELD(k) ^ (def))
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
/* (12 Dec 2026) on the PC the Saturn's pages are never built (CONFIG_PAGE stays 0), so until then none of these rows did anything there. Now
 * the rows its own Config page and Escape menu show act by their item alone and their value is the Config page's, read as it is used
 * (CFG_V_*: OPT_CFG_START_*, changeable while playing); the sound rows and Mute are the Saturn's only (the PC's volumes take their place,
 * the owner, CS3) */
#ifdef PLATFORM_PC
#define CFG_PC_TEXT_PAUSE   1
#define CFG_PC_INSTANT_TEXT 1
#define CFG_PC_AUTO_ZOOM    1
#define CFG_PC_AUTO_ORIENTATE 1
#define CFG_PC_SMART_TARGET 1
#define CFG_PC_SKY_TINT     1
#define CFG_PC_TINT_STRENGTH 1
#define CFG_PC_SOUND_MUTE   0
#define CFG_PC_BATTLE_SOUNDS 0
#define CFG_PC_MENU_SOUNDS  0
#define CFG_PC_MAP_SOUNDS   0
#define CFG_ON(X)           (CFG_PC_##X && OPT(MENU_##X))
/* (13 Dec 2026, review) a value past the row's last is its default, as the Saturn's CFG_GET / CFG_F_GET give (the sky tint indexes a
 * 10-row table) */
#define CFG_V_TEXT_PAUSE  ((u32)OPT(CFG_START_TEXT_PAUSE) <= CFG_LAST_TEXT_PAUSE ? (s32)OPT(CFG_START_TEXT_PAUSE) : CFG_DEF_TEXT_PAUSE)
#define CFG_V_AUTO_ZOOM   ((u32)OPT(CFG_START_AUTO_ZOOM) <= CFG_LAST_AUTO_ZOOM ? (s32)OPT(CFG_START_AUTO_ZOOM) : CFG_DEF_AUTO_ZOOM)
#define CFG_V_ORIENTATE   ((u32)OPT(CFG_START_AUTO_ORIENT) <= CFG_LAST_ORIENTATE ? (s32)OPT(CFG_START_AUTO_ORIENT) : CFG_DEF_ORIENTATE)
#define CFG_V_SMART       ((u32)OPT(CFG_START_SMART_TARGET) <= CFG_LAST_ONOFF ? (s32)OPT(CFG_START_SMART_TARGET) : CFG_DEF_SMART_TARGET)
#define CFG_V_SKY_TINT    ((u32)OPT(CFG_START_SKY_TINT) <= CFG_LAST_SKY_TINT ? (s32)OPT(CFG_START_SKY_TINT) : CFG_DEF_SKY_TINT)
#define CFG_V_STRENGTH    ((u32)OPT(CFG_START_TINT_STR) <= CFG_LAST_STRENGTH ? (s32)OPT(CFG_START_TINT_STR) : CFG_DEF_STRENGTH)
#else
#define CFG_ON(X)           (OPT(CONFIG_PAGE) && OPT(MENU_##X))
#define CFG_V_TEXT_PAUSE    CFG_GET(CFG_TEXT_PAUSE, CFG_DEF_TEXT_PAUSE, CFG_LAST_TEXT_PAUSE)
#define CFG_V_AUTO_ZOOM     CFG_F_GET(CFG_F_AUTO_ZOOM, CFG_DEF_AUTO_ZOOM, CFG_LAST_AUTO_ZOOM)
#define CFG_V_ORIENTATE     CFG_F_GET(CFG_F_ORIENTATE, CFG_DEF_ORIENTATE, CFG_LAST_ORIENTATE)
#define CFG_V_SMART         CFG_F_GET(CFG_F_SMART_TARGET, CFG_DEF_SMART_TARGET, CFG_LAST_ONOFF)
#define CFG_V_SKY_TINT      CFG_F_GET(CFG_F_SKY_TINT, CFG_DEF_SKY_TINT, CFG_LAST_SKY_TINT)
#define CFG_V_STRENGTH      CFG_F_GET(CFG_F_STRENGTH, CFG_DEF_STRENGTH, CFG_LAST_STRENGTH)
#endif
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
#define CFG_HAS_DIFFICULTY  (OPT_CONFIG_PAGE && OPT_MENU_DIFFICULTY && !OPT_DIFFICULTY_CONFIG)   /* (the Difficulty page's AI row takes its place) */
/* the debug hotkeys: the item built with the retail debug code (Retail debug mode: STRIP_DEBUG off) and the pages. Page 4: the master row
 * first, then the ten rows (16 Dec 2026, the owner's DH2 "A)": the master row moved from page 2, before the difficulty, in every build, so
 * page 2 has 11 rows at most, the window's room, and page 4 has 11) */
#define CFG_HAS_DK          (OPT_CONFIG_PAGE && OPT_DEBUG_HOTKEYS && !OPT_STRIP_DEBUG)
#define CFG_ROWS_4          (11 * CFG_HAS_DK)
/* (difficulty-config) the Difficulty page, the last page (page 5 after the hotkeys' page, else page 4; the 8 Dec plan): AI, All Stats,
 * HP, MP, Attack, Defence, Agility, Luck, Move, HP Regen, MP Regen */
#define CFG_HAS_DCFG        (OPT_CONFIG_PAGE && OPT_DIFFICULTY_CONFIG)
#define CFG_DC_ROWS         11
#define CFG_ROWS_DC         (CFG_DC_ROWS * CFG_HAS_DCFG)
#define CFG_PAGE_N          (3 + CFG_HAS_DK + CFG_HAS_DCFG)  /* the pages built (page 4 only with the hotkeys, the Difficulty page with its item) */
#if CFG_HAS_DK
#define CFG_ROWS_4_INIT     , CFG_ROWS_4
#else
#define CFG_ROWS_4_INIT
#endif
#if CFG_HAS_DCFG
#define CFG_ROWS_DC_INIT    , CFG_ROWS_DC
#else
#define CFG_ROWS_DC_INIT
#endif
#define CFG_ROWS_1          (CFG_HAS_SPEED + CFG_HAS_TEXT_PAUSE + CFG_HAS_SHADOW + CFG_HAS_COLOUR + CFG_HAS_BRIGHT + CFG_HAS_TRANS + CFG_HAS_GUIDE +    \
                             CFG_HAS_MESSAGE + CFG_HAS_SKIP + CFG_HAS_SMART)
#define CFG_ROWS_2          (CFG_HAS_SKY + CFG_HAS_STRENGTH + CFG_HAS_SOUND + CFG_HAS_BSOUNDS + CFG_HAS_MSOUNDS +              \
                             CFG_HAS_MAPSOUNDS + CFG_HAS_VOICES + CFG_HAS_ZOOM + CFG_HAS_CAMERA + CFG_HAS_ORIENTATE +         \
                             CFG_HAS_DIFFICULTY)

/* page 3 (today's second page): the page built and the item built */
#define CFG_HAS_CURSOR      (OPT_CONFIG_PAGE && OPT_FAST_AUTO_CURSOR)
#define CFG_HAS_PALETTE     (OPT_CONFIG_PAGE && OPT_COLOUR_BLIND_PALETTE)
#define CFG_HAS_WALCURAY    (OPT_CONFIG_PAGE && OPT_QUIET_WALCURAY)
#define CFG_HAS_TINTS       (OPT_CONFIG_PAGE && OPT_BATTLE_TINTS && OPT_PD_BATTLE_TINTS)
#define CFG_HAS_FRIEND      (OPT_CONFIG_PAGE && OPT_FRIENDSHIP_COUNTER)
#define CFG_HAS_TOWN_HQ     (OPT_CONFIG_PAGE && OPT_UNBROKEN_MUSIC_HQ)
#define CFG_HAS_TOWN_SMITH  (OPT_CONFIG_PAGE && OPT_UNBROKEN_MUSIC_BLACKSMITH)
#define CFG_HAS_TOWN_PUB    (OPT_CONFIG_PAGE && OPT_UNBROKEN_MUSIC_PUB)
#define CFG_HAS_TOWN_CHURCH (OPT_CONFIG_PAGE && OPT_UNBROKEN_MUSIC_CHURCH)
#define CFG_TOWN_ROWS       (CFG_HAS_TOWN_HQ + CFG_HAS_TOWN_SMITH + CFG_HAS_TOWN_PUB + CFG_HAS_TOWN_CHURCH)
#define CFG_ITEMS           (CFG_HAS_CURSOR + CFG_HAS_PALETTE + CFG_HAS_WALCURAY + CFG_HAS_TINTS + CFG_HAS_FRIEND) + CFG_TOWN_ROWS
#define CFG_ROWS_3          CFG_ITEMS
#define CFG_ROWS            (CFG_ROWS_1 + CFG_ROWS_2 + CFG_ROWS_3 + CFG_ROWS_4 + CFG_ROWS_DC)

/* each item's last value and its default, the builder's setting (the valued switch: 1 + the setting's index) */
#define CFG_LAST_CURSOR     1
#define CFG_DEF_CURSOR      0               /* normal (10 Dec 2026, the owner, D7: the default is Normal, not Fast) */
#define CFG_LAST_PALETTE    3               /* 3 Off (round 32, 24 Nov 2026: "need to be able to turn on/off"): the original colours */
#define CFG_DEF_PALETTE     (OPT_COLOUR_BLIND_PALETTE ? OPT_COLOUR_BLIND_PALETTE - 1 : 0)
#define CFG_LAST_WALCURAY   4               /* the page's values: 0 %, 25 %, 50 %, 75 %, 100 % (round 39; the level of each:
                                               CFG_LEVELS) */
#define CFG_DEF_WALCURAY    (OPT_QUIET_WALCURAY ? OPT_QUIET_WALCURAY - 1 : 4)
#define CFG_LAST_TINTS      1
#define CFG_DEF_TINTS       1               /* the item on: its rows apply */
/* (12 Dec 2026, the owner, CS9: "X steps through Join order, Highest level, Lowest level. The row leaves Config.") no options row: a button on the party screen */
#define CFG_LAST_SORT       2               /* 0 highest first, 1 lowest first, 2 the order they joined */
#define CFG_DEF_SORT        2
#define CFG_LAST_FRIEND     2
#define CFG_DEF_FRIEND      (OPT_FRIENDSHIP_COUNTER ? OPT_FRIENDSHIP_COUNTER - 1 : 0)   /* the item's place: 1 names, 2 level */

/* Walcuray's volumes as the driver levels his hum plays at (options.h QUIET_WALCURAY: 127 less 20 log10(100 / volume)
 * / 0.375 steps; 0 % mute: 0): 0 %, 25 %, 50 %, 75 % and 100 % (round 39; 1ST's WQ_STEPS the same), 0, 95, 111, 120, 127 */
#define CFG_WQ_LEVEL(v)     ((v) == 0 ? 0 : 127 - ((v) == 1 ? 32 : (v) == 2 ? 16 : (v) == 3 ? 7 : 0))
#define CFG_LEVELS          { CFG_WQ_LEVEL(0), CFG_WQ_LEVEL(1), CFG_WQ_LEVEL(2), CFG_WQ_LEVEL(3), CFG_WQ_LEVEL(4) }

/* The debug hotkeys (CFG_HAS_DK; the retail debug code's button functions each tested the debug byte 0x06023A1E, now also this): DK_ON(F)
 * a hotkey's row F (CFG_F_DK_*) and the master row (page 2) both On. DK_KEY(F, held, m) the single-button hotkeys of X, Y and Z (round 40 H1 a:
 * the three-button press belongs to that press alone): M of the held word, and exactly one of X / Y / Z held (0x70), for the forgiving window of
 * DK_WINDOW frames (1ST's s1st_frame_wait counts them in flag byte 0x2E's high nibble while debug mode is on, up to DK_WINDOW: the one button
 * alone, else 0), so a three-button press never fires one of them on the way. Without CFG_HAS_DK each is the original's test, the same code */
#define DK_WINDOW           8
#define DK_COUNT            (CFG_FLAGS[CFG_FB_DKC] >> 4)
#define DK_OFF(F)           (((CFG_FLAGS[(F) >> 8] >> ((F) & 15)) & 3) == 1)      /* the row's field is 1 (Off); 0 and 2 read On (CFG_DEF_DK) */
#define DK_ON(F)            (!CFG_HAS_DK || !(DK_OFF(CFG_F_DK_MASTER) || DK_OFF(F)))
#define DK_KEY(F, held, m)  (!CFG_HAS_DK ? ((held) & (m)) : (DK_ON(F) && ((held) & 0x70) == (m) && DK_COUNT >= DK_WINDOW))

#define CFG_STATE           ((u8 *)MEM32(0x0602A054))   /* the game state (X002's data word 7) */
/* the stored field of K (CFG_<item>): its nibble or byte */
#define CFG_RAW(k)          ((k) & 8 ? CFG_STATE[(k) >> 8] : ((k) & 4 ? CFG_STATE[(k) >> 8] >> 4 : CFG_STATE[(k) >> 8] & 15))
/* the value of K: its field less 1 when that is at most LAST, else DEF (a field of 0, the build's default) */
#define CFG_GET(k, def, last)   ({ u32 _b = (u32)CFG_RAW(k) - 1; _b <= (u32)(last) ? _b : (u32)(def); })
/* the cursor fast: only "fast" (2) in its nibble; 0 (never set) and 1 are normal, as its default is normal (CFG_DEF_CURSOR; 10 Dec 2026, D7) */
#define CFG_FAST_CURSOR()   ((CFG_STATE[CFG_B_A] & 15) == 2)
/* (27 Nov 2026, sync4b) X039's x039_fac_pick (decomp/s3/x039.c; tools/decomp/x039_map.json pin), which X007's
 * x007_target_pick calls by address: the marker's speed and the pause by the game state's cursor (x007_fac_pick in
 * X007 until then, moved for X007's room with the Synchronology's split battles) */
#define CFG_AT_FAC_PICK     0x060C6B18

#endif
