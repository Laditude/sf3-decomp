# Project structure: the SF3 decomp and everything built on it

Set 26 Oct 2026 (the owner); the build structure in §4 confirmed the same day. This is the top-level
plan; `ROADMAP.md` (content phases 1-5) and `UNIFIED_PLAN.md` (the patch pipeline) describe the work
done so far and continue under it.

## 1. Goal

A **functional decompilation** of Shining Force III: C source that looks and behaves like the
original game, not byte-for-byte (others are working on a matching decomp). It is the firm base for
everything else: expanding tables, remapping character ids, new models, events, scenes, items and
classes, the Gaidens and the merged campaigns. SF3X/SF3Sync so far is a series of patches that needed
pieces of decomp; from now on the decomp is the base, and the patches become C source as it grows.

## 2. Inputs: what a player supplies

- **Original discs:** S1 (MK-81383, USA), S2 (GS-9188, JP), S3 (GS-9203, JP), Premium Disc (6106979, JP).
- **Translation patch data** (for English and the patcher's other items; required for the Gaidens):
  the SF3 Translation Project's `Patches` folders. The patcher program itself is not needed. Every
  patch item the player selects and has the data for is applied with the same result the patcher
  gives (the owner, 26 Oct 2026): English Translation Sc1 / Sc2-PD, English Artwork Sc1-Sc3 / PD, and
  the optional items (bug fixes, Difficulty Options and Sound Test, Bookcase Ordered, haggle, Reserves
  in shops/town, sprite fixes, ...). The folders hold per-disc replacement files (.BIN text banks and
  data, .SPR/.ILD art, .CHP, .DAT) and DFR byte diffs (DFR = Synival's patch format, `DFRLib` in
  sf3tools). How each kind is applied:
  - **Data** (text banks, art, tables): taken from the player's folder and written as the patcher
    writes it, into the build's data.
  - **Code** (DFRs on modules): a DFR only fits the original module's bytes, so on the decompiled
    engine each item's code change is a named build option written in C with the same behaviour
    (the translation's text and window handling alone is 114 DFRs on S3). Reference builds of the
    original code can take the DFRs as they are. Each patcher item gets a row in a map (item ->
    data files / C option / status), extending the wizard rows of `BUGS_AND_FIXES.md`.
- Nothing from Sega or from the translation ships with the project: the repo holds code, tools and
  the project's own data only.

## 3. The engine: one codebase

- **One engine, decompiled from S3 (the original Japanese disc GS-9203 V1.001, x5lib 'S3JP'; until 12 Nov 2026 the
  C of X003/X011/X017/X032 followed the fan translation's patched image, `TRANSLATION_CHANGES.md`)** (confirmed). The PD's engine changes become build
  switches (`ENGINE_S3_VS_PD.md`). S1 and S2 content runs on it, as the ports do now (`PORT_S1.md`,
  `PORT_S2.md`). Decompiling the S1 and S2 engines separately would roughly triple the work for discs
  that already exist.
- **Incremental, always playable.** A build links decompiled C for the functions done so far with the
  original machine code (read from the player's disc at build time) for the rest, module by module.
  The game boots at every stage.
- **Library code is decompiled last** (changed 5 Nov 2026, the user: "for the sake of the integrity of the
  project, so that we have the full thing and can handle any potential issues"; low priority, after the
  scenes). Until a library's C is verified, the builds use the binary from the player's disc through C
  headers, as before. The libraries: Sega's SGL in 1ST (graphics, 3D math, the slave-CPU routines, its
  hand-written assembly included), the gouraud library, GFS (file system), CDC (CD block) and ZSYS, the
  sound library on the SH-2 side (1ST 0x06017338-0x060192CB), the sound driver (a 68000 program: a 68000
  toolchain and decomp of its own; the SCSP tones and SEQ/TON files are data), the PCM voice library
  (X039, "PCM Version 1.27"), and the Cinepak movie players (X009 opening, X049 ending, "CPK Version 1.25",
  with their game code). Not on the disc, so not decompiled: the console's BIOS (backup RAM, system calls):
  the game's calls to it are documented, and a native PC build implements them. Game code in 1ST is
  decompiled (complete, 2 Nov 2026).
  **Status of the libraries (checked against the code and git, 8 Dec 2026):** all of them have C: 1ST's
  CD/system code (9 Nov), file system and SGL (10 Nov), the Gouraud library (22 Nov), the sound
  library (9 Nov), X009/X039/X049 (10 Nov, 187/180/188 functions) and every routine of the 68000
  driver (10 Nov). The Saturn builds do not yet ship all of it: they keep 1ST's hand-written
  assembly (the slave CPU's handlers, runtime shifts and divides, interrupt stubs; their C in
  `1st_sgl7.c` and `1st_rt.c` is PLATFORM_PC only) and the SGL ranges 0x060153D8-0x0601566A and
  0x060170F0-0x0601724C as original bytes, and the disc's SOUND.ENV unless a `FIX_SND_*` switch is on.
  The byte-level list is `Work/runs/agents/2026-12-08_dcp8_orig_bytes.csv`.
- **Verification.** Each decompiled function runs against the original in sh2emu from the same save
  states with the same inputs, and the results and RAM writes are compared. The tracing core (Beetle
  Saturn v1.32.1 with a call log) shows which functions real play reaches. The Reference build (all
  Definitive changes off) must play like the original disc, **equivalently rather than frame for frame**
  (the user's decision, 10 Nov 2026). It must have the same game logic, the same sequence of events, and the same
  results for the same random draws. Its timing may differ by a few frames, because compiled C is never
  cycle-identical: a load can finish a frame earlier, so a random draw lands on another frame and the stats rolled
  differ, all within the game's own ranges. Speed differences are chased only when they point to another
  problem. Stalls, values the original never produces, and delays that remain under realistic input (the
  lockstep tools hold the confirm button while a text window is open) are bugs, and they come first.
- **Data out of code.** Tables become source files in the repo (JSON/CSV) compiled by the build;
  sizes and id ranges are named constants, so expanding a table or remapping ids is a data and header
  change. The full list is §3a.
- **Target:** Saturn + 4 MB RAM cartridge, emulator first (RetroArch Beetle Saturn; Mednafen, Yaba
  Sanshiro and SSF desirable; real hardware desired, not required). Compiler: our sh-gcc 14.2
  (the original was built with GCC: `ENGINE_NOTES.md` "Tools", switch idiom). Under review since 3 Nov 2026:
  the Saturn without a cartridge and a native PC version are the targets that matter most (§4a).

## 3a. What moves out of code into data

Every id the game uses gets one registry (a data file that generates the C enum and the editors' lists),
and nothing in code or scene scripts uses a raw number for it. That is what makes full id remapping
possible.

| Area | Today (in code / binary tables) | Becomes |
|---|---|---|
| **Id registries** | characters (0-59, SF3X 60-126), classes, items, spells, specials, monsters, music, sound effects, portraits/faces, scene numbers, event flags, message ids, disc files | one registry each; flags and messages named |
| Characters | X002 records, X033/X031 base stats and growth, join levels, portraits, sprites, models | character files (stats, growth curves, classes, art references) |
| Classes and promotion | class tables, promotion paths, EXP rules (X013) | class files, promotion graph |
| Items and weapons | item table, weapon types, hit sparks (X014), shop lists, drop items | item files, weapon-type table, shop inventories |
| Spells, specials, effects | spell levels, area shapes, effect slots (X014, EFFECT.BIN), specials' parameters | spell/special files (the specials/magic editor) |
| Battles | battle tables (units, AI orders, triggers, regions, points, paths), deployment, victory and defeat rules, rewards | battle files (the battle editor) |
| Monsters | stats, AI strategy slots, monster banks, models and sprites | monster files, per-battle banks |
| AI | strategy tables, targeting masks (sides that attack / support) | AI tables beside the battle files |
| Scenes and events | scene scripts (X1 files), the scene table, warps, NPC lists, joins | scene sources for the scene compiler |
| Text | message banks (X5), names, menus, window layouts | text sources per language |
| Maps and terrain | MPD maps, terrain types, movement costs per movement type | map files (the map/scene editor) |
| Towns and HQ | shops, churches, blacksmith, advisor, bookcase, HQ actors | town data files |
| Friendship and supports | pair rates, support bonuses (X013) | friendship tables |
| Difficulty | the four options' multipliers | difficulty table |
| Graphics assets | sprites, portraits, X8 combat models, textures, UI art | asset manifests (sources = player's discs + project art) |
| Music and sound | track assignments per map, battle and event | music map |
| Campaigns | campaign order, perspective switches, hand-overs, Gaiden carry-over and flags | campaign files (Complete, Synchronous, Gaidens) |
| Saves | the save layout (X032) | a versioned save format, readers for original saves |
| Memory layout | fixed overlay addresses (`MODULES.md`) | linker scripts per module; the build checks overlaps, and keeps the slack the engine's unbounded buffers grow into (SGL's draw-job queue from 0x060EE228 needs at least 36 KB: S3's X1DESU02, `BUGS_AND_FIXES.md` §7; it overflowed in Definitive S2's battle 77, 16 Nov 2026, still open; mods' resident data go above X005's object pool, `RAM_SLACK.md`) |
| Options | Definitive's QoL and fixes, the patcher items, widescreen | named build switches (a preset file) |

## 4. Builds

Confirmed by the owner, 26 Oct 2026.

| The owner's list | Decided |
|---|---|
| Original 1/2/3/PD | **Reference S3** only: the decomp with every change off, an internal test target (it must match the original disc). For S1, S2 and the PD the original discs are the originals. |
| Definitive 1/2/3/PD (S3 engine, bug fixes, QoL, higher resolution) | **Definitive S1, S2, S3, PD**: one disc per scenario on the decompiled engine. "Higher resolution" = **widescreen and upscaling options**: anamorphic widescreen is a build option in our code (wider camera field of view, HUD and menu layout for 16:9, culling); upscaling is the emulator's (renderers that upscale 3D); a native high-resolution mode is a later experiment (costly on real hardware). |
| Gaiden 1/2/3/PD (Definitive + Gaiden flags, recruits, events) | **Folded into Definitive.** Gaiden support stays dormant until Gaiden save data is loaded. The bug risk is covered by a regression check: Definitive without Gaiden data must replay the same routes with the same RAM at checkpoints. |
| SF3-in-1, SF3 Synchronous | **One "Complete" disc** with New Game choices: any single scenario, back to back (SF3-in-1) or Synchronous (perspective switching, `CAMPAIGN.md`). Same build; only the campaign data differs. It must fit one 80-minute disc: game data of all four scenarios is at most 540 MiB with duplicates removed, and unified29 was 445 MiB with video placeholders (`DISC_BUDGET.md`); video is what decides the margin. |
| Gaidens | **Prelude** (Julian's journey from Enrich to Aspia), **Aspia** (three chapters of 5-6 battles, Republic figures), **Destonia** (three chapters, Imperial figures), **Bulzome** (three chapters, Bulzome priests). Independent: any order, none requires another. The builder needs the S1, S2 and S3 discs (nothing from the PD); English only. |
| Options: Translation, Mods | On any build: the patcher's items (§2; English needs the translation data) and mods (made with the project's tools). Gaidens English only. |

## 4a. Platforms, capacity and build axes (under review, 3-4 Nov 2026)

The user's draft plan (3 Nov) and the discussion after it; §4's names are kept until a glossary replaces them.

- **Platforms:** Saturn without a cartridge, Saturn + 4 MB RAM cart, emulators (Beetle/Mednafen for the automated
  tests; SSF, Kronos, Yaba Sanshiro smoke-tested per release), PC with an emulator wrapper (the user supplies the
  BIOS; packaging only), PC native. **Most valuable: the Saturn without a cartridge, and PC.**
- **Native PC is the ultimate goal** (a recomp on our C). The decomp keeps that path open from now on: named data
  instead of raw addresses, hardware access behind a few macros, data files loaded byte-order-safe. It becomes the
  next focus once the decomp is complete.
- **Proposed axes** instead of one list of builds: *content* (Reference S3, S1-on-S3, S2-on-S3, 3-in-1, Chrono Cut,
  Gaiden disc, Gaiden-ready main game), *options* (translation, bug fixes, QoL, randomizer, widescreen; the builder's
  patcher), *capacity tier* (no-cart, 4 MB, PC: character slots, save layout, compression) and *platform* (disc
  image, PC executable). A release is one choice on each. The player sees the slot capacity of the options chosen.
- **Single-scenario discs** (S1 or S2 on the S3 engine) are a content choice of the builder and the first no-cart
  target (one scenario's data in RAM).
- **Saves:** readable by the original discs where possible, within limits that don't risk scope or stability;
  compressed only when needed, and the builder tells the player what compression means. Facts and breakpoints:
  `SAVES_AND_CAPACITY.md` (today's layout: 81 characters per internal-memory save; compact records: about 136).
- **Friendship:** every recruitable character should have it (the PD and Gaiden battles let most pairs fight
  together); the model is settled once the roster sizes are; faction friendship later.
- **The Premium Disc's content:** a scene after the final battle puts the player back in Remotest outside the final
  dungeon (to the PD battles), with NPCs as shortcuts to the PD's features.
- **Gaidens:** complete Gaiden saves start Jumesyn games with Gaiden options; each Gaiden can load another's complete
  save to keep its flags.
- **No-cart RAM:** about 20 KB of work RAM is free in every scene of the original (`SAVES_AND_CAPACITY.md` §6); the
  rest must come from what the decomp frees.

## 5. Tools

Battle/scene editor (beta, `SCENE_EDITOR.md`), model/sprite editor, items editor, character editor,
specials/magic editor, and others as needed.

**Future tool (the user, 12 Nov 2026; not started): a battle map editor and painter.** It imports or paints maps with
the existing textures. Feasibility, from the decoded map format (DATA_FORMATS.md §6e):
- **Derivable from a painted grid:** the ground surface mesh from per-cell heights and corner heights, the walls
  between height steps, vertex normals (mpd_edit.py recomputes them already), the camera and battle bounds from the
  painted extent, and a terrain type per cell from a texture-to-terrain table learned from the existing maps (movement
  costs then follow from the terrain types).
- **Placed by hand from a library:** 3D props (houses, trees, bridges: model instances), chests and barrels, and the
  event grid (exits, examine spots).
- **Settings with sensible defaults:** light direction, view distance, sky and ground planes.
The scene editor's map pages and chest/barrel painting are the starting point. All of them edit the same source data files the build
compiles (section 3), described by the decomp's headers. Synival's SF3Tools (develop branch) and
sf3sprites are the format references and the one outside source the project may use (§7).

## 6. Order of work

| Stage | Contents | Status |
|---|---|---|
| F0 Foundation | Load maps of every module in every scenario (`MODULES.md`); tracing emulator core; machine-readable symbols and structs (`docs/symbols/`); survey of Synival's develop branch | Load maps done (26 Oct); tracing core done (its traces feed the 8 Dec original-bytes audit) |
| F1 Framework | Build system linking C with original code per module; differential test harness; one small module end to end as the proof | Working (26 Oct): `decomp/` (C with ORIG addresses), `tools/decomp/hybrid.py`, `emu/capture.py` + `emu/funcdiff.py` (function tests on real arguments), `emu/lockstep.py` (logic lockstep in the emulator); proof module X015 **complete (27 Oct): all 25 functions in C**, each identical to the original on captured battle calls, argument grids and runs with random state (mutations caught), the whole module in C playing 5 battle states in lockstep with identical game logic (`decomp/README.md`) |
| F2 Core modules | The modules that own the tables and ids: X002 (game state, records, items, flags), X012 (battle set-up, AI), X007 (battle units, turns), X013 (combat results), the menus (X011, X017, X021, X026), then X014 (combat scenes) | Complete (29 Oct): X002, X012, X013 (27 Oct), X007, X011, X017, X021, X026 (28 Oct), X014 (29 Oct), 1,154 functions in C, each tested function by function and in lockstep (X026: no state reaches it; pad paths) (`decomp/README.md`); then X003 (text and windows, 29 Oct, 83), X008 (the field, 29 Oct, 101), X005 (objects, sprites and the camera, 29 Oct, 130), X006 (the map, 29 Oct, 86), X022 (the cutscene library, 29 Oct, 125), X031/X033 (the character rules, twins, 30 Oct, 14 each), X032 (the saves, 30 Oct, 118), X023 (the shops, 30 Oct, 63), X024 (the churches, 30 Oct, 37), X025 (the HQ bookcase, 30 Oct, 9), X027 (the blacksmith, 30 Oct, 55), X018 (the options and debug tools, 30 Oct, 12), X019 (the extra deployment, 31 Oct, 9), X035 (the equip screen, 31 Oct, 11), X001 (the boot module, 31 Oct, 2), X016 (the battle map's overview, 31 Oct, 11) X048 (the debug action editor, 31 Oct, 5) and X045 (the combat voices, 31 Oct, 8), X044 (the combat-scene model viewer, 1 Nov, 148), X046 (the combat-scene test, 1 Nov, 45); 1ST's game code (2 Nov, 152); 1ST's libraries (9-10 Nov file system, CD, SGL; 22 Nov Gouraud; 27 Nov slave and runtime for the PC build), the sound library (9 Nov), X009, X039, X049 (10 Nov) and the 68000 driver (10 Nov) are also in C (see section 3 for what the Saturn builds still ship as original bytes); X004 is dead (an older model system linked against an older 1ST) and stays as it is |
| F3 Definitive | SF3X/SF3Sync's fixes, QoL and capacity work rewritten as C; translation code (§2); table expansion and id remap in data | Pilot done (30 Oct): named build switches in the decomp (`decomp/include/options.h`, presets `base` and `definitive`, `hybrid.py --preset`); the first, `FIX_EXP_TIERS` (X013's damage EXP by S3's tiers), checked against SF3X's patch (`decomp/README.md`, Build options) |
| F2b Off the original code | The ORIG() slots are scaffolding for testing: each C function sits at its original's address so it can be checked against the original, one at a time, with the rest of the game unchanged. A file whose code is all C is then compiled and linked normally (no slots, no original bytes, its data from the file's data or as C tables), and the original's code for it is no longer used; its tests then run against the original as a whole (lockstep). Until then the packed builds (`hybrid.py --pack`, scenes since 8 Nov 2026) keep every file in its own range with no cartridge RAM | Packed builds done 9 Nov 2026: every scene file on the four discs and all 32 S3 modules run with no cartridge RAM (whole-system lockstep with all of them: 169 files, 0 with different logic). 136 scene files are already entirely C (S3 20, S1 41, S2 71, PD 4): **normal linking works** (9 Nov, `tools/decomp/relink.py`): the 41 fully-C files whose C names nothing inside the file by number (S3 9, S1 7, S2 22, PD 3) linked with their functions one after another, no slots and no original code, play in lockstep with no logic difference (41 of 41), freeing 23,928 bytes (7.2% of their code) as one block per file. Then (9 Nov): numbers naming the file's own functions became `FN()` symbols (2,638 in 410 files; packed builds byte-identical on all four discs), and functions the packed build keeps original are linked as C (no slots, only the region's total counts): **168 of the 176 fully-C files relink** (S3 25, S1 59, S2 79, PD 5), 100,000 bytes freed (6.0%), and play with no logic difference where the test installs the whole file (S3, S1, PD; S2's load states are saved with the scene's code running, so its results wait for a test that starts before the file loads); 7 don't fit their region and S3 X1DLMAN2 has a coordinate that reads as an address. `tools/decomp/decomp_image.py` builds a playable S3 image: the packed modules and, per scene file, the relinked one where its test passed, else the packed hybrid. **Corrected the same afternoon:** those relinked passes didn't hold (relink.py linked library names of renamed functions at their old addresses, and lockstep's speed rule passed runs that had stopped: both fixed), so the image was rebuilt with packed scene files only. The gate for a relinked file is now the pre-load test (`scene_lockstep.py --preload`: each row asked for from a field state, the game reading the file from a test image), which covers S2 too. TAIL() (SHC's block-move copy, entered only from C) raised the fully-C files to S3 119, S1 67, S2 81, PD 8 (relinked: 117, 61, 80, 8). **Shipped state (audit 8 Dec 2026):** relinked everywhere except 17 packed scene files (S3 9, S1 1, S2 4, PD 3), the base's EFFECT.BIN and SOUND.ENV stay the disc's bytes unless a switch is on |
| F4 Content | Complete disc, Gaidens, editors, mods (ROADMAP phases 2-5) | |

The current patch pipeline (`BUILDING.md`, `tools/build_unified.py`) keeps working until the decomp
replaces each piece.

## 7. Sources and rules

- Facts come from our own discs, save states and tools. The only outside source we take code or data
  from is Synival's published work: https://github.com/Synival/sf3tools (branch develop; local clone
  `P:\Projects\Modding - SF3 Project\Synival\sf3tools`) and https://github.com/Synival/sf3sprites
  (`...\Synival\sf3sprites`). Other projects (e.g. the sfiii-native recomp) only teach methods.
- No Sega data or translation data in the repo; players supply both.

## 7a. Platform, equivalence and what ships

- **The build is a Saturn disc image.** The decompiled C is compiled for the Saturn's SH-2 and played the
  way any Saturn game is: on an emulator (RetroArch Beetle Saturn first) or a real Saturn. No wrapper
  beyond that.
- **Not an approximation.** A function is replaced by C only once the C behaves like the original
  (same inputs, same results and memory writes, checked side by side in sh2emu and the tracing core).
  Code not decompiled yet, and Sega's libraries, run as the original machine code, read from the
  player's disc at build time.
- **A native PC version is a separate, later goal.** The game logic (the decomp's C) would compile for
  PC as it is; the hardware layer it calls (SGL graphics, the sound driver, CD and file system, BIOS,
  the work done on the slave CPU) would need PC implementations written for it (a renderer, a sound
  player for SEQ/TON, file reading), as decomp-based PC ports do. sfiii-native takes the other route:
  recompiled machine code on a runtime that emulates the Saturn's hardware.
- **Assets are data, not decompiled.** Graphics, models, maps, music, text and movies stay Sega's (and
  the translation's text and art stay the translation project's); converting them into editable files
  doesn't change that. The tools read them from the player's own discs and files at build time.
- **What ships:** the project's C source, tools and its own data (new scenes, tables, art made for the
  project). Never shipped: Sega's code bytes, assets, or built images; each player builds their own.
  Decompiled source is still derived from Sega's program; decomp projects publish on this basis, but
  the risk isn't zero (not legal advice).

## 8. Where the mappings are documented

| Subject | Document |
|---|---|
| Module load addresses (every scenario), roles, loaders, exports | `MODULES.md` |
| Memory map, unit records, game state, cartridge layout | `ENGINE_NOTES.md` "Memory map and modules", "Work-RAM layout" |
| Battle tables, AI orders, triggers, regions, deployment, targeting, victory | `BATTLE_TABLES.md`, `S2_BATTLE_RULES.md`, `AREA_SHAPES.md` |
| Scene library slots (X002/X005/X022 exports), scene table, scene layout | `SCENE_API.md`, `SCENE_COMPILER.md`, `SCENE_GAPS.md`, `BANKS.md` |
| S1/S2 engine to S3 address maps | `PORT_S1.md`, `PORT_S2.md`, `PORTING_S1_S2.md`, `S1_S2_GAPS.md` |
| S3 vs PD engine differences | `ENGINE_S3_VS_PD.md`, `pd_changes/` |
| Text banks and encoding | `TEXT_BANKS.md` |
| Classes, EXP and promotion | `CLASSES.md`, `CLASSES_AUDIT.md`, `EXP_PROMOTION.md` |
| Items and weapon types | `WEAPON_TYPES_AUDIT.md`, `ENGINE_NOTES.md` "Items" |
| Specials and spell effects | `SPECIALS.md` |
| Monsters and their graphics | `MONSTER_BANKS.md`, `MONSTER_GRAPHICS_S2.md` |
| Music | `MUSIC_AUDIT.md` |
| Force context, new game, campaign order | `FORCE_CONTEXT.md`, `NEW_GAME.md`, `CAMPAIGN.md` |
| Known bugs and fixes | `BUGS_AND_FIXES.md` |
| Disc space | `DISC_BUDGET.md` |
| Save layout, record census, enemy counts, save and RAM capacity | `SAVES_AND_CAPACITY.md` |
| Item and character registries (ids, sources, the merged item table), the C that depends on the counts | `REGISTRY.md`, `REGISTRY_SITES.md` |
| Definitive's compact save (100 characters), reading original saves | `SAVE_FORMAT.md` |
| Scenario banks for Definitive: the four scene sets on one engine, the switch, per-force stores, RAM cost, the scene C's cartridge calls | `SCENARIO_BANKS.md` (SF3X's banks, research only: `BANKS.md`) |
| Definitive Standalone: Premium Disc without the S3 disc: the plan, the PD-made S3-layout originals (`tools/decomp/pd_base.py`), the PD's boot flow | `PD_STANDALONE.md` |
| Function names (so far) | `docs/symbols/s3.csv` |
| Every file format on the four discs, its status, editable form and the order of work; the portraits' CSV + PNG | `DATA_FORMATS.md` |

## 9. Decisions log

- 26 Oct 2026 (the owner): Reference S3 + original discs as the originals; Gaiden support in Definitive;
  one Complete disc (if it fits one disc); Gaidens need S1-S3 assets, not the PD, and are independent
  (any order); "higher resolution" = widescreen and upscaling options; the patcher's items are applied
  with the patcher's result when selected and their data is present. The four Gaidens replace the
  earlier plan of one Gaiden per scenario in banks 4 and 5 (`MONSTER_BANKS.md`, `NEW_GAME.md`).
- 11 Nov 2026 (the user): the first milestone is **Definitive**: one disc with the S1, S2 and S3 campaigns, the PD's
  content and the chronological cut, made with the builder (a mod-manager style app, shared as one executable). This
  replaces both "Definitive S1/S2/S3/PD" (one disc per scenario) and "Complete" in §4. Item list extended to hold
  every S1/S2/S3/PD item; 100 characters, all with friendship, through a tighter save format (fields that change only
  on promotion, e.g. elemental bonuses and equippable weapons, and the names of non-hero characters come from the
  data files instead of the save). **SF3X (the patch builds on the original engine, `patches/sf3x`, `BUILDING.md`) is
  deprecated**: research only. The milestone's features are written in the decomp's C.
- 11 Nov 2026, later (the user; refines the entry above): **three editions.**
  - **Definitive Standalone** (15 Nov 2026: formerly "Complete"): one scenario per disc (S1 or S2) on the S3 engine; fixes and QoL on by default, customisable; only
    mods compatible with that scenario. Must run on a Saturn without the 4 MB cartridge.
  - **Definitive:** S1-S3 and the PD on one disc, for hardware too. Extra characters, battles and content are
    options; the builder warns when the choices need the 4 MB cartridge or exceed it.
  - **Enhanced:** restored on 10 Dec 2026 (the owner: "The enhanced edition card has disappeared, I don't recall asking for this"; the
    drop on OS2 came from reading "A)" of a row whose options were out of letter order). A mods preset only (the 20 Nov rule): the
    Definitive plus a saved set of Mods and Config choices (`preset_of: definitive`), a card in both the Saturn and the PC section.
  - **Base:** added on 10 Dec 2026 (the owner), for purists: the four scenarios on one disc with only what the disc needs, the
    stability bug fixes and the expanded Config menu; it skips the Mods step (BE1). A template of its own (`base-edition`), on Saturn and PC (ED1). The list is a proposal.
  - Definitive gets a new opening menu, designed later.
  - Chronological cut (`Work/incoming/chrono_2026-11-11/chrono cut.xlsx`): the three campaigns interleaved, with
    some events seen from both sides. One scene is removed: Medion's view of the talk with Synbios before the
    train. Additions: a new intro with Gabriel, and Remotest changed so the PD battles open from the Ruins of the
    Wise after Bulzome falls. The sync battles (S1 B8, S1 B15, the final battle) need a structure designed.
- 11 Nov 2026, answers (the user):
  - **Sync battles** are optional in the chronological cut. Option A: each battle on its own map, switching by
    suspending one battle (the mid-battle save path) and resuming the other, at trigger points and every N rounds
    set per sync battle.
  - **Gold and storage are separate per force.** Merging when forces join is a scene event that scenes can
    trigger, end or split.
  - **Base Definitive:** 60 characters, no cartridge; extras are options with warnings. Definitive Standalone keeps 60.
  - **Intro:** S1's Gabriel intro stays until the user's new script.
  - **Inputs:** the original Japanese discs should also work, with the English font and text from the
    translation's data (no re-translating of cutscenes).
  - **The executable** bundles Python and the compilers.
  - **The translation is a mod.** The builder ships English text only for the project's own mods (new scenes, the
    Gaidens and so on). The English translation is a mod in the builder that needs the player's own download of the
    translation's patch folders; the builder never supplies its text or art. With the original Japanese discs and
    that mod, the builder produces an English build.
  - **Testing:** a real Saturn at milestones, the emulator with the cartridge off day to day.
- 11 Nov 2026, data and fixes (the user):
  - **Game data tables:** characters, classes, items, specials, spells, enemies and so on, as CSV, the editable
    source. The builder ships only the project's overrides. On the player's machine it generates the full tables
    from their discs, then applies the project's data on top. Builder tabs will edit them, with icons.
  - **The schema** is complete and sized for the expanded lists. Enemies have one row per type, with columns for its
    S1/S2/S3/PD ids, and variations inherit from a base type. The user's roster sheet (29 Oct format, ids in "Ref")
    is the character plan.
  - **No content from the translation patcher.** Every bug fix and QoL change is the project's own, documented with
    the values it changes and how it works. This supersedes §2's "applied with the patcher's result". The patcher's
    item list is a reference for what to look at; only the English translation itself stays a player-supplied mod.
- 11 Nov 2026, late (the user): **every data format is decompiled too**, not only the code and the game tables:
  models, sprites, portraits, icons, maps, textures, effects, battle tables, text, sound and the rest. Each format
  gets an extractor to editable form, underpinned by CSV (plus images or geometry where that makes it editable), and
  a writer that rebuilds the binary byte for byte. The editable data is the raw disc data, generated on the player's
  machine. Plan and status: `DATA_FORMATS.md`.
- 12 Nov 2026 (the user): **PC route.** First a faithful native PC version: the decomp's C compiled for PC with
  the Saturn's memory modelled as arrays behind the existing access macros, our own thin platform layer (SDL: window,
  input, audio) and an OpenGL renderer that draws what the game sends VDP1/VDP2. It is tested against the emulator
  with the same lockstep comparison. Later, the PC version uses Godot as the presentation layer, with the C as a native
  module and the decoded glTF models and assets. The game logic is never rewritten.
- 12 Nov 2026 (the user): **the base is the raw original discs** (S1 US, S2/S3/PD Japanese images; x5lib.DISCS 'S1US',
  'S2JP', 'S3JP', 'PDJP'), for the decomp's C and for the data tables. The translation's images differ from them in
  X003/X011/X017/X032 code (PD also X044, X1SEWIN), the X5 text and 110 of S3's CHR sheets; those were the source of
  some C and tables until 12 Nov and are being redone (`Work/runs/originals_notes.md`, `TRANSLATION_CHANGES.md`).
  The translation is signposted, not required. Its engine changes come from the player's own translation patch at
  build time (the changes are designed around that one translation; an own translation may come later). Bug fixes,
  QoL, mod packages and character patches are tagged on; the single-scenario Definitive and the Definitive are presets the player
  alters, seeing the RAM/memory impact and whether the build suits hardware. Nothing from SF3X (the earlier patch
  builds) ships either: no code, fixes, patches or data; its images are test references only.
- 23 Nov 2026 (built): **the all-in-one Definitive's first image**, S1, S2 and S3 on one disc on S3's decompiled
  engine, no cartridge: the builder's template `definitive` (recipe `definitive`). S3's title opens the Campaign
  select; Scenario 1, 2 and 3 start their banks' new games; the Synchronology, Challenge Battles and the Gaidens are
  grey, the PD's content waits. Each scenario's files are a directory of their own (S3's the root), so GFS's table
  never holds more than one scenario's: `SCENARIO_BANKS.md` section 17 (layout, measurements, the layer's directory
  change, the choice through X002's new game).
- 3-4 Nov 2026 (the user, under review): native PC is the ultimate goal and the decomp keeps that path open; the
  Saturn without a cartridge and PC are the most valuable platforms; saves stay readable by the original discs where
  possible and are compressed only when needed; friendship for every recruitable character; the PD's content behind
  a post-ending scene in Remotest; build names to be fixed in a glossary (§4a).
