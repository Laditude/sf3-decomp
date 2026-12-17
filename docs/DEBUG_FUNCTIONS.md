# The original game's debug functions

Written 11 Nov 2026 for the builder (the user's wish: the button-triggered debug functions that change play become
separate "Tweaks", and the debug menu a separate mod). Source: the decomp's C (`decomp/s3/*.c`, the scene C of the
four discs), `ENGINE_NOTES.md`, and the translation patcher's "Enable Debug Mode" files. Read from the C and the
disassembly only; nothing was run for this list. The C is Scenario 3's. S1, S2 and the PD carry the same modules
and the same debug byte, but the per-disc copies were not re-read except where a scene is named.

**Left out of every changed build (23 Nov 2026).** The user, round 22: "strip debug by default, but it would be a
Tweak the user can enable if desired". The engine switch `STRIP_DEBUG` (decomp/include/options.h) reads every test
of the debug byte as 0 (sf3.h `DEBUG_ONLY`), so what this list describes is not compiled: #3-#11 and #14 (the tests
in X007, X008, X014, X022), #15 and #38 (1ST), #13 and #42 (X1DREAM), #12 (S2 X1BTL215), #25-#26 (X013: the action
editor's load and its override words 0x06087F40-0x06087F48, written only by X048), #31's S2 case, #32-#36 and #39's
byte tests; X003's debug menu (#16-#24, export 40) is an empty function, and so are X018's tools #16-#19 (Scn, Flg, Prm,
Itm: exports 5, 1, 3, 4; since 25 Nov 2026, room for the options pages; the sound test #22 stays, the options open it); and #2, the pad 2 code that sets the byte in
Gabriel's room (lib_xdisc.c `sc_dream_0605E3D8`), is gone: its task is not registered (the own C of S3, S1, S2 and the PD X1DREAM, PD X1BTLPRE and X1F3BKUP, where each copy of lib_xdisc.c `sc_dream_0605E3D8` is added as a task), so nothing in play turns debug mode
on. X014 `x014_hit_step`'s R button (#11) is stripped too since 23 Nov 2026 (its C fits its slot; the packed builds
kept the original's code there before). Not covered: X014's debug viewer behind flag 0x120 (#27), X027's flag-0x128 prints (#31), the
developers' boot path (#44-#50: unreachable, X001's range is SGL's draw queue after boot), and the unconditional calls
of 1ST's debug prints (they test the byte themselves). The builder sets the switch in every template that takes mods
unless the Tweak **Retail debug mode** (`tools/builder/catalog/tweaks/retail-debug-mode.json`, its `off_switches`) is
on; the planned Debug items below need that Tweak. Base keeps all of it.

**Shorthand.** "Debug mode" is the byte at 0x06023A1E. 1ST clears it at boot (`s1st_main` 0x0601019C); with the Tweak
Retail debug mode it sets it to 1 there instead (`OPT_DEBUG_PAD1`, 15 Dec 2026), so debug mode is on from power-on and
after every reset, no code entered (ENGINE_NOTES, "What sets the debug byte"). With the Tweak the load and timing numbers (#38)
show on the "Now Loading" screen at the start and after every reset, as a sign that debug mode is on, and are hidden from X001's
boot on (16 Dec 2026, the owner, chat in the evening; R7 had them on screen from the start, sheet DBG1, with X001's boot making
the pad code's SGL call 0x06009D0C(3, 6): now it makes the original's (3, 0) with the Tweak too; ENGINE_NOTES, "The load and
timing numbers on screen from the start"). "Held" is the
pad word 0x060214AC, "pad 2" the second controller (0x060214BA, 0x060214BE). Buttons: A 0x400, B 0x100, C 0x200,
X 0x40, Y 0x20, Z 0x10, L 0x08, R 0x80, Start 0x800. "Flag" means a story flag in the save.

**Summary.** 50 entries: 2 ways to switch debug mode on, 13 button or trigger functions (7 clearly change play:
#3-#7, #9, #12), the debug menu's 9 tools, 7 tools that need a story flag, 12 that only print, beep or pause (one,
#42, changes play), 7 in the developers' boot path that cannot be reached. Section 7 proposes how to split them in the builder.

## 1. What turns debug mode on

| # | What | Where | Note |
|---|---|---|---|
| 1 | **The patcher's "Enable Debug Mode"** | 1ST.BIN, two instruction bytes (offsets 0xC1B0 and 0xC1BC on S3 and the PD; S1 0xC770 and 0xC77C; S2 0xC580 and 0xC58C or 0xC818 and 0xC824 by version): `mov #0` becomes `mov #1`. Checked on S3: the original 1ST has E300 and E200 there, the b10 image E301 and E201 | In `s1st_main` the second byte is the value written to the debug byte, the frame-step pause byte (0x06023B15) and the load-display byte (0x06023AC2), so all three start at 1. The first byte is in the delay slot of the loop that clears the work RAM 0x06022570-0x06029E2F, so by the disassembly that RAM is filled with 1 instead of 0 (it runs, as the test images show; this reading is not tested). The metadata calls it "used only for hacking". The S2 patch has a second file, X1DREAM.BIN (a "temp debug fix" at 0x19A4: a byte read becomes `mov #0`), which by the C removes the 10-frame wait per item of the S1-to-S2 item conversion that debug mode adds (#43). The builder replaced that item with the planned mod "Debug menu" (`tools/builder/catalog/developer/debug-menu.json`), and the button functions are planned Tweaks (`tools/builder/catalog/tweaks/`) |
| 2 | **A pad 2 code in the title's file menu** | X1DREAM 0x0605E3D8 (Gabriel's room; S3 `lib_xdisc.c`, copies in S1, S2 and the PD): while debug mode is off, pad 2 held exactly 0x150 (B + X + Z) sets the debug byte and the load display, calls SGL 0x06009D0C(3,6) and plays sound 0x246 | The task is registered only while 0x06023A10 is set (X032's file list finds the "Secret File"; ENGINE_NOTES). With the Tweak Retail debug mode the code is also read on **pad 1** (`OPT_DEBUG_PAD1`, 23 Nov 2026: the scene C's own function at each copy's address tests the held word 0x060214AC for 0x150 as well; S3, S1, S2, PD X1DREAM and PD X1BTLPRE / X1F3BKUP). Works on the unpatched retail game. Debug mode then lasts until the scene X1ILLUST (PD) turns it off and back, or a reset |

## 2. Button and trigger functions in debug mode

Held buttons act every frame (or every action) while debug mode is on. "Changes play" is the Tweak candidate.

| # | Trigger | What it does | Module, function | Changes play |
|---|---|---|---|---|
| 3 | **Z held**, battle | After every action, every monster (units 0x80-0xBB) with HP is set to 0 HP: instant victory | X007 `x007_debug_kills` 0x06059C14, called after each action in the unit's turn | Yes |
| 4 | **Y held**, battle | Every party character (0-59) with HP is set to 0: instant defeat | same | Yes |
| 5 | **X held**, battle | The first target of an attack action (kind 0) is set to 0 HP | same | Yes |
| 6 | **Start held**, battle | The unit named by the game state's current-unit slot (GS +42 indexes the list at GS +44) is set to 0 HP | same | Yes |
| 7 | **Z held**, on the field | The leader walks through walls and objects (the collision test is skipped) | X008 `x008_walk` 0x06054914 | Yes |
| 8 | **Z held**, battle | A walking battle unit's steering skips the "off the range map" test. Probably only the sprite's path, since the move itself is chosen elsewhere (not verified) | X007 `x007_unit_steer` 0x06054650 | Probably not |
| 9 | **Start on pad 2**, during a combat scene | Toggles story flag 0x12E and shows "Sousa On" / "Sousa Off" (Japanese for operation). With the flag on, the player controls every unit, monsters included, and monsters can use the free-look cursor | X014 `x014_scene_task` 0x0608AC48 sets the flag; X007's turn (ctl, 0x12E tests at 3256, 3343, 3373, 3647 of x007.c) reads it | Yes; the flag stays set, and is saved, until toggled off |
| 10 | **R / L held**, cutscenes | R makes the cutscene library skip its waits and messages, L turns that off | X022 `x022_task` 0x06070504 | Skips story text only; the events still run |
| 11 | **R held**, in a combat scene | The scene's step test returns "finished": the attack animation is cut short | X014 `x014_hit_step` 0x06090F5C | No (animation only) |
| 12 | **Pad 2 X, Y, Z**, S2 battle 215 | Plays that battle's cutscenes 1, 2, 3 on demand and sets flags 0x892, 0x893, 0x894 | S2 scene X1BTL215 0x0605E830 | Yes (story events) |
| 13 | **Any pad 2 button held**, on Continue | After a save is loaded in the file menu, the name entry opens for characters 0, 20 and 7 (the three heroes) | S3 X1DREAM `f_0605E714` (also PD, S2, S1 copies) | Renames the heroes |
| 14 | **The options button** (game state +0x110: Start in the default layout), field and battle free-look map | Opens the debug menu (section 3) instead of the options window | X008 `x008_field` 0x06055380; X007 `x007_map_look` 0x06058EB8 (it loads X018 and runs X003 export 40) | Opens the tools below |
| 15 | **X + Y + Z held** (pause), then Start, L, R | 1ST's frame wait pauses the game. While paused any button steps one frame, Start resumes, L turns the load display on, R off (with the Tweak Retail debug mode the display is on from the start but its layer is hidden from X001's boot on, during "Now Loading", so L is the one that shows the numbers again). Not reached with the patch before a first button press, by the C: the patch starts with the pause byte at 1 | 1ST `s1st_frame_wait` 0x060111C0 | Pauses only |

## 3. The debug menu (X003 export 40, `x003_debug_menu` 0x0603ACC8)

Nine rows run on up/down and A or C; B leaves. Nothing in the retail game calls it; #14 does in debug mode. The tools
live in X018 (file 0x1D4, `decomp/s3/x018.c`), X032 and X033. All change play except Snd.

Where its code is in a build with the Tweak Retail debug mode: the window and cursor are X018's `x018_dbg_pick` (dbr, 4 Dec
2026). With the cartridge code block the dispatch is the cartridge's `cart_debug_menu` (x03r); without it (dbg8, 15 Dec 2026)
X018's export 3 runs the menu and X018's own tools and 1ST's `s1st_debug_menu` (0x06018330) runs Sav and Lod, whose X032 is
loaded over X018 (ENGINE_NOTES.md "The debug menu without the cartridge").

| # | Row | What it does | Function |
|---|---|---|---|
| 16 | **Scn** | Warps to any scene (0-0xA8) and entry; names from the text | X018 export 5 `x018_scenes` 0x06088FE0 |
| 17 | **Flg** | Shows 64 story flags at a time and clears (A) or sets (C) the one under the cursor; X, Y, Z jump to 0x400, 0x800, 0xC00; R and L page | X018 export 1 `x018_flags` 0x06088054 |
| 18 | **Prm** | Characters 20-59: change the force (0-3), promote the class (or the next second promotion; characters 31, 47, 46 get items 0x12A, 0x104, 0x102), give 100 EXP (10 times with Start held), fill the weapon skill to its next level; then full HP and MP | X018 export 3 `x018_promote` 0x060883DC (loads X033 first) |
| 19 | **Itm** | Gives the shown item (1-0x12B) to the force, sets gold to 999,999, or puts every item in the depot | X018 export 4 `x018_items` 0x06088D90 |
| 20 | **Sav** | The save menu (flag 0x109 set around it) | X032 export 9 |
| 21 | **Lod** | The load menu | X032 export 8 |
| 22 | **Snd** | Sound test: music, jingles, effects, voices (the retail options also open it after the game is cleared, flag byte 0x060214D1) | X018 export 2 `x018_sound_test` 0x06088A88 |
| 23 | **12P** | Trims the party to 12 | X002 export 26 |
| 24 | **Cfg** | The ordinary options window | X018 export 0 `x018_options` 0x060895C8 |

## 4. Tools that need a story flag

The flags are set only with Flg (#17), so they belong to the debug menu. No retail scene sets them.

| # | Flag | What it does | Where | Changes play |
|---|---|---|---|---|
| 25 | **0x128: the action editor** | Before every battle action X013 loads X048 (file 0x1E5 at 0x06048D00) and shows an editor on the debug text layer: the action's kind, spell or item number, level, a forced roll result (0-4), the critical's and the counter's special, four targets. A, C or Start apply it, B keeps the action. The unit's model file is loaded afterwards | X013 `x013_action` 0x06080B5C; X048 `x048_edit` 0x06048F94 | Yes |
| 26 | **the editor's overrides** (word 0x06087F40 on after an apply) | A forced miss (roll 2 or 4: `x013_hit_roll` 0x06082F64); a forced counter (roll 3 or 4: `x013_counter_roll` 0x06082DDC); the chosen critical and counter specials shown and used (`x013_special_side` 0x06083AAC, `x013_pick_special` 0x06082710); spells cost no MP and cannot be refused for MP (`x013_cast` 0x06083D7C); an item used is the one typed in (`x013_use_item` 0x06083F64); an attack counts as from beyond reach 1 (+0xA8). Cleared at the next action's snapshot | X013 | Yes |
| 27 | **0x120** | After a combat scene's script, the debug viewer opens: B model test, C action test, A effect test (X046's windows), a camera flown on pad 2, effects fired by pad 2 (X: effects at the models; Y: shards; A toggles flag 0x10A; B toggles a camera mode); A + B + C (0x808) leaves | X014 `x014_debug_viewer` 0x06088E88, `x014_debug_task` 0x06088D70; X046 exports 1-6 | No (viewer) |
| 28 | **0x10E** | Pad 2 X raises, Z lowers, Y resets the field camera's pitch | X005 `x005_camera_update` 0x06040BFC | No |
| 29 | **0x130** | Draws the walls the leader tests on the field | X008 (x008.c 489) | No |
| 30 | **0x11E** | Prints debug lines in the extra deployment (X019), the battle's monster table set-up (X012 `x012_deploy_monsters` 0x06074EC0, a 10-frame wait per table), battle 98's spots and S3 battles 27-29 | X019, X012, X1BTL327-329 | No (a short wait only) |
| 31 | **0x128** again, and 0x151 / 0x154 | 0x128 also prints the blacksmith's weapon search (X027 `x027_choose` 0x0607BC98) and makes each test wait 30 frames. In S2's X1SARA21 (0x06062AB8) debug mode with flag 0x151 or 0x154 skips setting up that scene's sprites | X027; S2 `lib_scnpipe_s2.c` | No |

## 5. Prints, beeps and pauses (no change to play)

| # | What | Where |
|---|---|---|
| 32 | Battle load: sound 0x200 for every sprite sheet registered ("menu sounds" in S1 battle 1 with the patch) | X007 `x007_sheet_register_dbg` 0x060549F4 |
| 33 | Cutscene library: sound 0x201 per sprite sheet registered | X022 `x022_sheet_register` 0x06071D14 |
| 34 | A missing unit in X013's action list: a line and sound 0x202 | X013 `x013_snap_find` 0x060813DC |
| 35 | A sprite object that fails to make: prints, sound 0x202, and in debug mode (unless 0x06021521) waits for a button press, a real pause | X005 `x005_obj_create` 0x0603D964 |
| 36 | A script address past *0x060214A8 reported | X005 `x005_obj_set_script` 0x0603DBD4 |
| 37 | The combat scene's debug display: flags, values, free slots, frame history, video memory used | X014 `x014_debug_display` 0x0608895C, `x014_debug_level` 0x06088C88 |
| 38 | 1ST: the load display (SCSP, CPU times, CD state), the "Re-Entry SyncJob" stop, CD error lines, debug prints. They print to VDP2 VRAM 0x58000, which NBG2 shows only when its priority (PRINB bits 0-2, SGL's byte 0x060FFDBB) is not 0: the pad code's 6, the pause's L 5; 1ST's `s1st_display_init` 5 (so with the Tweak Retail debug mode they show on "Now Loading" at the start), X001's boot 0 (with the Tweak too since 16 Dec 2026 evening; R7: 6) | 1ST (`DEBUG_ON` tests in `decomp/s3/1st.c`) |
| 39 | Field: the leader's position, angle and cell; the portraits' colour banks on the debug screen; pools full lines | X008, X022 `x022_portraits_debug` 0x06074F70, X005, X006 |
| 40 | Shop, blacksmith, item list, equip screen debug labels ("shopno", "kajiya_bkup", "Add AME") | X023, X027, X035, X017 |
| 41 | The retail game's one non-debug hidden pad code: with debug mode off, L + R held (0x88) calls SGL 0x06009D0C(3, 0) each frame | 1ST `s1st_frame_wait` |
| 42 | The new game's earlier-adventure questions (0x96E and after): shown only in debug mode; the answers set the S1/S2 outcome flags and join characters by hand, otherwise the new game takes the defaults (X033 export 6) or imports a save. This changes play | S3 X1DREAM 0x0605F37C |
| 43 | The S1-to-S2 item conversion waits 10 frames per item in debug mode (the S2 patch file removes it) | S2 X1DREAM (the conversion loop, `x1dream.c` line 88; the patch's 0x19A4) |

(#42 changes play but is a menu question, not a button, so it sits with the menu mod.)

## 6. The developers' boot path (X001; not reachable)

X001 (file 0x1C4, `decomp/s3/x001.c`, `x001_boot` 0x060F605C) is run by 1ST at boot, but it only gets past its first
call (X002's main loop) if that loop returns (scene 9999), which play never does (`ENGINE_NOTES.md`, "The boot
module"). The patcher does not touch it. After the return it sets the debug byte and reads the one button held:

| # | Held | What |
|---|---|---|
| 44 | R | loads X039 (voices); nothing runs it |
| 45 | Z | loads the battle modules and the text graphics |
| 46 | C | the sprite viewer (first 32 sprite codes in a grid; Y and Z change their animation) |
| 47 | X | "X : Face" (X022's test) or "Y : Switch" (X026's party screen) |
| 48 | A | a debug new game: the earlier scenarios' members, characters 32, 40, 31 with friendships, stored monsters and dragons, scene 0xA6, then sets 0x060214D0 (the "debug continue": with Start on a title it skips the opening movies and loads a save through X032 slots 27, 17, 25, `x002_main` 0x0602C7E4) |
| 49 | Start | the same with three numbers and " BLOCKS" printed first |
| 50 | B, or the Saturn's region word | X046's combat-scene test (with X044's model viewer on Start in debug mode) |

## 7. Proposed builder split

**Tweaks (separate, each off by default; button-triggered, change play):**
A. Instant win (Z): #3. B. Instant defeat (Y): #4. C. Kill the attack's target (X): #5. D. Kill the active unit
(Start): #6. E. Walk through walls (Z): #7. F. Control enemy units (pad 2 Start in combat scenes): #9.
Optional: cutscene skip R/L (#10), battle 215's cutscene buttons (#12), the hero rename on Continue (#13).
All of them test the debug byte, so a Tweak without the debug menu mod needs its test changed to run without the
byte (or the byte forced on, which brings the beeps along). #3-#6 are four independent ifs in
`x007_debug_kills`, so each can be a separate patch; #7 is one test in `x008_walk`; #9 is the Start test in
`x014_scene_task`, and its flag 0x12E is saved with the game, so the Tweak should clear it on load or show the
toggle text.

**The debug menu mod** (separate): #14 (the button opens it) with #16-#24, and the flag tools #25-#31 which depend on
Flg. It needs debug mode: the patcher's byte (#1) or the pad 2 code (#2, already in the retail game). Add #15 (pause
and frame step) and #42 (the earlier-adventure questions) here.

**Not offered:** the prints and beeps (#32-#41, #43: they do nothing for play and only appear in debug mode) and the
unreachable boot path (#44-#50). #11 (cut a combat animation short) is a convenience that can join the debug menu mod.

**Caveats.** All of this comes from the C and the disassembly, not from play. Which button each function reads was
taken from the pad bits in the C (Z 0x10, Y 0x20, X 0x40, Start 0x800); #6's target and #8's effect should be tried
once before the builder describes them to a player. The debug byte also enables the beeps (#32, #33) and the
battle-load wait lines, so a Tweak that only wants one of the held buttons still needs the byte on, which brings these
along unless the tests that print are patched out.

## 8. The Debug Hotkeys page (built 9 Dec 2026, fu3, catalog debug-menu, switch DEBUG_HOTKEYS)

The owner's round 37 / 39 / 40 spec (docs/DECISIONS.md): a window in the options for every hotkey, each On / Off, default On, per save;
a master row on page 2; H1 a (the three-button press is its own, Z / Y / X alone act only when exactly one of the three is held, with a
forgiving window); H2 a (no master code: debug is built in or not, the override is in the config). With the item (and Retail debug mode,
which keeps the debug code) the options have a fourth page, L from page 1 or R from page 3, "Debug Hotkeys:", ten rows (the last two added in round 99, DH1 B): Instant Win
(#3), Instant Defeat (#4), Kill Target (#5), Kill Active Unit (#6), Walk Through Walls (#7 and #8), Control Enemies (#9), Debug Menu Button
(#14), Pause / Frame Step (#15), Animation Cut (#11: R held in a combat scene, X014 x014_hit_step) and Cutscene Skip (#10: R on, L off, X022 x022_task). A "Debug Hotkeys" row turns all ten off at once: page 2's row before the difficulty until 16 Dec 2026, page 4's first row since (the owner's DH2 "A)": with Debug menu, Sky Tint and Tint Strength page 2 had 12 rows and the window holds 11; now page 2 has 11 at most and page 4 has 11). Storage (since the R7 merge, 16 Dec 2026): flag bytes 0x3B (master bits 0-1, rows 9-10 bits 2-5),
0x3C (rows 1-4) and 0x2F (rows 5-8), two bits a row as the other flag rows (0 the default On, 1 Off, 2 On); 0x2E's high nibble is the window's count
(not a setting). Each reader tests where it acts (config_page.h DK_ON, DK_KEY): X007 x007_debug_kills (the held word masked by the rows and
the window), x007 x007_unit_steer (#8) and x007_map_look (#14), X008 x008_walk (#7) and x008_field (#14), X014 x014_scene_task (#9), 1ST
s1st_frame_wait (#15, and the count: the frames one of X, Y, Z has been held alone, DK_WINDOW 8 = 133 ms). A hotkey turned Off while
its flag is set leaves the flag: Control Enemies' story flag 0x12E stays as it was. Not covered by design: the B + X + Z activation (the
Retail debug mode item's), #12 and #13 (battle 215's buttons and the hero rename, which have no row in the owner's list), and the first-person camera (no hotkey exists yet; its row comes with its item). Without the switch each
reader is the original's test, so the build is the same bytes (fitcheck --ident, and the Retail debug mode build against main).

