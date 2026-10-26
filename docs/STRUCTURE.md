# Project structure: the SF3 decomp and everything built on it

Set 26 Oct 2026 (the owner). This is the top-level plan; `ROADMAP.md` (content phases 1-5) and
`UNIFIED_PLAN.md` (the patch pipeline) describe the work done so far and continue under it.
Items marked **proposed** are recommendations waiting for the owner's answer (last section).

## 1. Goal

A **functional decompilation** of Shining Force III: C source that looks and behaves like the
original game, not byte-for-byte (others are working on a matching decomp). It is the firm base for
everything else: expanding tables, remapping character ids, new models, events, scenes, items and
classes, the Gaidens and the merged campaigns. SF3X/SF3Sync so far is a series of patches that needed
pieces of decomp; from now on the decomp is the base, and the patches become C source as it grows.

## 2. Inputs: what a player supplies

- **Original discs:** S1 (MK-81383, USA), S2 (GS-9188, JP), S3 (GS-9203, JP), Premium Disc (6106979, JP).
- **Translation files** (for English; required for the Gaidens): the SF3 Translation Project's patch
  folders, text and English artwork only: `English Translation Sc1`, `English Translation Sc2-PD`,
  `English Artwork Sc1-Sc3`, `English Artwork PD`. The patcher program is not needed. These folders
  hold per-disc replacement files (.BIN text banks and data, .SPR/.ILD art) and DFR byte diffs (DFR =
  Synival's patch format, `DFRLib` in sf3tools). The builder reads their text and art as data; the
  translation's code changes (text and window handling: S3 alone has 114 DFRs) are rewritten in our
  own C behind a language switch, so one source builds Japanese or English.
- Nothing from Sega or from the translation ships with the project: the repo holds code, tools and
  the project's own data only.

## 3. The engine: one codebase

- **One engine, decompiled from S3 (GS-9203 V1.001)** (proposed). The PD's engine changes become build
  switches (`ENGINE_S3_VS_PD.md`). S1 and S2 content runs on it, as the ports do now (`PORT_S1.md`,
  `PORT_S2.md`). Decompiling the S1 and S2 engines separately would roughly triple the work for discs
  that already exist.
- **Incremental, always playable.** A build links decompiled C for the functions done so far with the
  original machine code (read from the player's disc at build time) for the rest, module by module.
  The game boots at every stage.
- **Library code stays binary.** 1ST's Sega libraries (SGL graphics, GFS file system, CD and sound
  drivers) are used through C headers, not decompiled; game code in 1ST is.
- **Verification.** Each decompiled function runs against the original in sh2emu from the same save
  states with the same inputs, and the results and RAM writes are compared. The tracing core (Beetle
  Saturn v1.32.1 with a call log) shows which functions real play reaches. The Reference build (all
  Definitive changes off) must play like the original disc.
- **Data out of code.** Tables (characters, classes, items, spells, specials, battles, monster banks,
  scenes, text) become source files in the repo (JSON/CSV) compiled by the build; sizes and id ranges
  are named constants, so expanding a table or remapping ids is a data and header change.
- **Target:** Saturn + 4 MB RAM cartridge, emulator first (RetroArch Beetle Saturn; Mednafen, Yaba
  Sanshiro and SSF desirable; real hardware desired, not required). Compiler: our sh-gcc 14.2
  (the original was built with GCC: `ENGINE_NOTES.md` "Tools", switch idiom).

## 4. Builds

| The owner's list | Proposed |
|---|---|
| Original 1/2/3/PD | **Reference S3** only: the decomp with every change off, an internal test target (it must match the original disc). For S1, S2 and the PD the original discs are the originals. |
| Definitive 1/2/3/PD (S3 engine, bug fixes, QoL, higher resolution) | **Definitive S1, S2, S3, PD**: one disc per scenario on the decompiled engine. |
| Gaiden 1/2/3/PD (Definitive + Gaiden flags, recruits, events) | **Folded into Definitive.** Gaiden support stays dormant until Gaiden save data is loaded. The bug risk is covered by a regression check: Definitive without Gaiden data must replay the same routes with the same RAM at checkpoints. |
| SF3-in-1, SF3 Synchronous | **One "Complete" disc** with New Game choices: any single scenario, back to back (SF3-in-1) or Synchronous (perspective switching, `CAMPAIGN.md`). Same build; only the campaign data differs. |
| Gaidens | **Prelude** (Julian's journey from Enrich to Aspia), **Aspia** (three chapters of 5-6 battles, Republic figures), **Destonia** (three chapters, Imperial figures), **Bulzome** (three chapters, Bulzome priests). The builder needs all three scenario discs; English only. |
| Options: Translation, Mods | On any build: language (Japanese, or English with the translation files; Gaidens English only) and mods (made with the project's tools). |

## 5. Tools

Battle/scene editor (beta, `SCENE_EDITOR.md`), model/sprite editor, items editor, character editor,
specials/magic editor, and others as needed. All of them edit the same source data files the build
compiles (section 3), described by the decomp's headers. Synival's SF3Tools (develop branch) and
sf3sprites are the format references and the one outside source the project may use (§7).

## 6. Order of work

| Stage | Contents | Status |
|---|---|---|
| F0 Foundation | Load maps of every module in every scenario (`MODULES.md`); tracing emulator core; machine-readable symbols and structs (`docs/symbols/`); survey of Synival's develop branch | Load maps done (26 Oct); tracing core in progress |
| F1 Framework | Build system linking C with original code per module; differential test harness; one small module end to end as the proof | |
| F2 Core modules | The modules that own the tables and ids: X002 (game state, records, items, flags), X012 (battle set-up, AI), X007 (battle units, turns), X013 (combat results), the menus (X011, X017, X021, X026), then X014 (combat scenes) | |
| F3 Definitive | SF3X/SF3Sync's fixes, QoL and capacity work rewritten as C; translation code (§2); table expansion and id remap in data | |
| F4 Content | Complete disc, Gaidens, editors, mods (ROADMAP phases 2-5) | |

The current patch pipeline (`BUILDING.md`, `tools/build_unified.py`) keeps working until the decomp
replaces each piece.

## 7. Sources and rules

- Facts come from our own discs, save states and tools. The only outside source we take code or data
  from is Synival's published work: https://github.com/Synival/sf3tools (branch develop; local clone
  `P:\Projects\Modding - SF3 Project\Synival\sf3tools`) and https://github.com/Synival/sf3sprites
  (`...\Synival\sf3sprites`). Other projects (e.g. the sfiii-native recomp) only teach methods.
- No Sega data or translation data in the repo; players supply both.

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
| Function names (so far) | `docs/symbols/s3.csv` |

## 9. Open questions (26 Oct 2026)

1. Original builds: Reference S3 only, with the original discs as the S1/S2/PD originals?
2. Gaiden support folded into Definitive, and SF3-in-1 + Synchronous as one Complete disc?
3. Gaidens "require all 3 discs": needed by the builder (assets), played from one disc? Is the PD needed?
4. "Higher resolution": Saturn high-resolution mode (704 wide), widescreen, or emulator upscaling?
5. Four Gaidens now (Prelude + three of three chapters each); this replaces the earlier plan of one
   Gaiden per scenario in banks 4 and 5 (`MONSTER_BANKS.md`, `NEW_GAME.md`). Does Prelude come
   first and unlock the other three?
