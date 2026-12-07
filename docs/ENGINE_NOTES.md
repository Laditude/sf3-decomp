# Engine notes (findings log)

A running log of how Shining Force III's engine works (Sega Saturn; Scenario 1, 2, 3 and the Premium Disc), for
anyone hacking or translating the games. It was written over a month as things were found, so entries are grouped by
topic but dated, and a later entry can correct an earlier one: corrections are marked "(corrected <date>: ...)".
Topic documents (named in backticks, in `docs/`) hold the detail; this log collects the facts and points to them.
Added 12 Oct 2026 unless dated otherwise. The log holds engine facts only: how each module of the decomp was
tested is in `decomp/README.md`, the project's options built on these findings are in `BUGS_AND_FIXES.md`, and its
tools are in `tools/README.md`.

**Discs and addresses.** Addresses are **Scenario 3, GS-9203 V1.001** (the base of the fan translation) unless a
disc is named: S1 (Scenario 1, US V1.001, MK-81383), S2 (Scenario 2, GS-9188), the PD (Premium Disc). Numbers are hex
with `0x`, decimal without. Addresses are the SH-2's: 0x06000000-0x060FFFFF work RAM-H (1ST, the modules, the scene
file, the stacks), 0x00200000-0x002FFFFF work RAM-L (text banks, sprite sheets, map files, icons), 0x25A00000 sound
RAM, 0x25C00000 VDP1 VRAM, 0x25E00000 VDP2 VRAM, 0x25F00000 VDP2 colour RAM (CRAM). "File 0x1CA" is a file id in the
disc's directory (S3's numbering unless named); "file +0x1234" or "file offset 0x1234" an offset inside a file.

**Terms.**
- **1ST**: the main program (file 2, at 0x06004000): Sega's libraries (SGL graphics, CD and file system (GFS), sound,
  system) and the game's resident code (frame jobs, the CD load queue, fades, textures, sound requests).
- **Module** (X0nn.BIN, e.g. X002): a code file loaded at a fixed address (`MODULES.md`). It starts with a table of
  12-byte entries, its **export slots**: "export k" or "slot k" is the entry at the module's base + 12 k, a jump to a
  function or a data word (calls and arguments: `SCENE_API.md`). "X002 0x0602A0F0" is an address inside X002.
- **Overlay**: a module that shares its load address with others and is loaded only while needed: 0x06070000 holds
  X012 (the battle library) or X022 (the cutscene library); 0x06078000 one of X023, X025, X026, X027, X033, X044;
  0x06088000 one of X014, X016, X017, X018, X032, X035; EFFECT.BIN's blocks load at 0x06048D00.
- **Scene file** (X1*.BIN): the code and data of one scene (a town, room, battle or cutscene), loaded at 0x0605E000
  (S1 0x0605F000). It starts with **header slots** of 12 bytes ("slot k", "hook k" or "stub k": 9 in a field scene,
  45 in an S3 battle), which the engine calls or reads. The **scene table** (X002) gives each scene number its files
  (scene file, text bank, map, sprite sheet), battle id and music in a 16-byte **row**.
- **Text bank** (X5*.BIN): the messages of a scene, loaded at 0x00200000; "message 0x91C" is a string id in it.
- **Record +0xNN**: byte 0xNN of a unit's 0xB0-byte record, a character (ids 0-59) or a battle monster (0x80-0xBB);
  the layout is under "Memory map and modules". **Game state +0xNN** (GS): the saved game's state at 0x06030C50.
  **Flag 0xNNN**: an event (story) flag, a bit of the 512-byte array at 0x06030FA0.
- **How sure**: **verified** (seen working in the emulator), **code** (read from the disassembly or the decomp's C),
  **data** (read from the disc files), **inferred**; "(unproven)" marks what nobody has checked. **Beetle** is the
  Beetle Saturn emulator (libretro) the tests ran on; **sh2emu** a small SH-2 interpreter fed from save states;
  **the decomp** this project's C version of the engine (`decomp/s3/*.c`, checked against the original by running
  both); **SYNTHETIC** marks a test state the game could not reach in play.
- **This project's words**: "option FOO", "switch" and `OPT_FOO` are build options of this project's builder (not
  part of the original game); "Definitive S1 / S2", "the scenario layer" and "banks" are its builds that run S1 and
  S2 on S3's engine. "The translated discs" are the fan translation's images; where their engine changes matter,
  they are named as such. "The test saves" are the save states the tests started from.

## Contents

**Topic notes, the October log (12-26 Oct 2026)**

- [Memory map and modules](#memory-map-and-modules)
- [Scenario number, active force and leader](#scenario-number-active-force-and-leader-game-state-0x1000x103)
- [Battles](#battles)
  - [Placement tables](#placement-tables-code-detail-in-battle_tablesmd)
  - [Sides and control](#sides-and-control-code)
  - [Results and loss conditions](#results-and-loss-conditions-code)
  - [Turn loop and scene stubs](#turn-loop-and-scene-stubs)
  - [Monster recruits](#monster-recruits-code-pappets-beasts-cyclops-dragons)
- [EXP, levels and promotion](#exp-levels-and-promotion-code-detail-in-exp_promotionmd)
- [Sprites and rendering](#sprites-and-rendering)
- [Work RAM and other October findings](#work-ram-and-other-october-findings-s3-observed-in-beetle-states)
- [Characters and portraits](#characters-and-portraits)
- [Scene table and scripts](#scene-table-and-scripts)
- [Scenario 1's engine](#scenario-1s-engine-us-v1001-port_s1md)
- [Party, boss rules and hit sparks](#party-boss-rules-and-hit-sparks)
- [Items, sound banks, EFFECT.BIN and other data](#items-sound-banks-effectbin-and-other-data-s3-data-the-item-layout-in-weapon_types_auditmd-21)
- [Compiler patterns and other tools' tables](#compiler-patterns-and-other-tools-tables)
- [Scene loop rows, battle headers, sprite sets](#scene-loop-rows-battle-headers-sprite-sets-17-oct-2026)
- [Chests, barrels and map painting](#chests-barrels-and-map-painting-17-18-oct-2026)

**The modules, from the decomp (27 Oct - 9 Nov 2026)**

- [The data library, X002](#the-data-library-x002-code-from-the-decomp-27-oct-2026-decomps3x002c)
- [Battle results, X013](#battle-results-x013-code-from-the-decomp-27-oct-2026-decomps3x013c)
- [The battle library, X012](#the-battle-library-x012-code-from-the-decomp-27-oct-2026-decomps3x012c)
- [The battle module, X007](#the-battle-module-x007-code-from-the-decomp-28-oct-2026-decomps3x007c)
- [The battle menus, X011](#the-battle-menus-x011-code-from-the-decomp-28-oct-2026-decomps3x011c)
- [The member list and status pages, X017](#the-member-list-and-status-pages-x017-code-from-the-decomp-28-oct-2026-decomps3x017c)
- [The field menus, X021](#the-field-menus-x021-code-from-the-decomp-28-oct-2026-decomps3x021c)
- [The HQ: its menu, the party screen and the depot, X026](#the-hq-its-menu-the-party-screen-and-the-depot-x026-code-from-the-decomp-28-oct-2026-decomps3x026c)
- [Text and windows, X003](#text-and-windows-x003-code-from-the-decomp-29-oct-2026-decomps3x003c)
- [The field, X008](#the-field-x008-code-from-the-decomp-29-oct-2026-decomps3x008c)
- [Objects, sprites and the camera, X005](#objects-sprites-and-the-camera-x005-code-from-the-decomp-29-oct-2026-decomps3x005c)
- [The map, X006](#the-map-x006-code-from-the-decomp-29-oct-2026-decomps3x006c)
- [The cutscene library, X022](#the-cutscene-library-x022-code-from-the-decomp-29-oct-2026-decomps3x022c)
- [The character rules, X031 and X033](#the-character-rules-x031-and-x033-code-from-the-decomp-30-oct-2026-decomps3x031c-x033c)
- [The saves, X032](#the-saves-x032-code-from-the-decomp-30-oct-2026-decomps3x032c)
- [The shops, X023](#the-shops-x023-code-from-the-decomp-30-oct-2026-decomps3x023c)
- [The churches' library, X024](#the-churches-library-x024-code-from-the-decomp-30-oct-2026-decomps3x024c)
- [The HQ bookcase, X025](#the-hq-bookcase-x025-code-from-the-decomp-30-oct-2026-decomps3x025c)
- [The blacksmith, X027](#the-blacksmith-x027-code-from-the-decomp-30-oct-2026-decomps3x027c)
- [The extra deployment, X019](#the-extra-deployment-x019-code-from-the-decomp-31-oct-2026-decomps3x019c)
- [The equip screen, X035](#the-equip-screen-x035-code-from-the-decomp-31-oct-2026-decomps3x035c)
- [The boot module, X001](#the-boot-module-x001-code-from-the-decomp-31-oct-2026-decomps3x001c)
- [The battle map's overview, X016](#the-battle-maps-overview-x016-code-from-the-decomp-31-oct-2026-decomps3x016c)
- [The debug action editor, X048](#the-debug-action-editor-x048-code-from-the-decomp-31-oct-2026-decomps3x048c)
- [The combat voices, X045](#the-combat-voices-x045-code-from-the-decomp-31-oct-2026-decomps3x045c)
- [The combat-scene model viewer, X044](#the-combat-scene-model-viewer-x044-code-from-the-decomp-1-nov-2026-decomps3x044c)
- [The combat-scene test, X046](#the-combat-scene-test-x046-code-from-the-decomp-1-nov-2026-decomps3x046c)
- [The program, 1ST: its game code](#the-program-1st-its-game-code-code-from-the-decomp-2-nov-2026-decomps31stc)
- [The program, 1ST: the sound library](#the-program-1st-the-sound-library-code-from-the-decomp-9-nov-2026-decomps31st_soundc)

**Later findings (10-18 Nov 2026; X004, X014 and X018 also sit here)**

- [X003's message expander writes long names past its buffer](#x003s-message-expander-writes-long-names-past-its-buffer-code--whole-system-lockstep-10-nov-2026)
- [The 68000 sound driver: survey](#the-68000-sound-driver-survey-ghidra-68000--our-table-decoder-10-nov-2026)
- [The 68000 sound driver as a whole, in C](#the-68000-sound-driver-as-a-whole-in-c-code--tick-bench--beetle-10-nov-2026-decompdrv68kreadmemd)
- [X1DREAM's DMA test patches 1ST's code](#x1dreams-dma-test-patches-1sts-code-code--beetle-10-nov-2026)
- [What the code/data check saw the original do](#what-the-codedata-check-saw-the-original-do-read-tracing-core-10-11-nov-2026-docscode_data_registermd)
- [The scene loop's order, GFS's directory table, S1's engine extras](#the-scene-loops-order-gfss-directory-table-s1s-engine-extras-code--beetle-12-nov-2026-scenario_banksmd-13)
- [S1's battle engine against S3's](#s1s-battle-engine-against-s3s-code-12-nov-2026-scenario_banksmd-138)
- [S2's battles on S3's engine](#s2s-battles-on-s3s-engine-code--beetle-12-nov-2026-scenario_banksmd-139)
- [Items on the four discs and the record's fields](#items-on-the-four-discs-and-the-records-fields-code--data--saves-11-nov-2026-registrymd-save_formatmd)
- [The game-data tables on the four discs](#the-game-data-tables-on-the-four-discs-code--data-11-nov-2026-data_tablesmd-toolsdata)
- [Scene files: the code Sega linked into every scene](#scene-files-the-code-sega-linked-into-every-scene-code-from-the-decomp-2-nov-2026-decomps3scenes)
- [X004, a dead model system](#x004-a-dead-model-system-code-31-oct-2026)
- [Combat scenes, X014](#combat-scenes-x014-code--beetle-traces-27-oct-2026)
- [The options menu](#the-options-menu-x018-and-the-config-bytes-code-27-oct-2026)
  - [X018 from the decomp](#x018-from-the-decomp-30-oct-2026-decomps3x018c)
- [Engine checks for the bug-fix catalog](#engine-checks-for-the-bug-fix-catalog-code--data-11-15-nov-2026)
- [The battle camera, the map window, the back screen](#the-battle-camera-the-map-window-the-back-screen-code--beetle-15-nov-2026)
- [The Premium Disc's 1ST, modules and boot against S3's](#the-premium-discs-1st-modules-and-boot-against-s3s-code--beetle-15-nov-2026-pd_standalonemd-5)
- [Each disc's file directory in RAM](#each-discs-file-directory-in-ram-states-15-nov-2026-the-battle-map-painters-added-maps)
- [Window shading, the turn unit's tile and its sheet](#window-shading-the-turn-units-tile-and-its-sheet-code--beetle-15-nov-2026)
- [Ranges on the battle map: the overlay, diamonds, tile shading](#ranges-on-the-battle-map-the-overlay-diamonds-tile-shading-code--beetle-15-nov-2026)
- [Special ids: where they are stored and carried](#special-ids-where-they-are-stored-and-carried-code--binary-scan-16-nov-2026-extended_specialsmd)
- [The support markers](#the-support-markers-code--beetle-16-nov-2026)
- [The HQ's bookcase, X003's windows outside battle, partial reads](#the-hqs-bookcase-x003s-windows-outside-battle-partial-reads-code--beetle-16-nov-2026)
  - [The other scenarios' HQs](#the-other-scenarios-hqs-16-nov-2026)
- [S1's and S2's boot, new game, title return and title routine](#s1s-and-s2s-boot-new-game-title-return-and-title-routine-code-18-nov-2026-the-discs-x002)
- [Lockstep and the original's timing spread](#lockstep-and-the-originals-timing-spread-code--beetle-23-nov-2026-emulocksteppy---spread)
- [Walcuray's hum, the effect players' level, the field's member list, the battle camera after combat](#walcurays-hum-the-effect-players-level-the-fields-member-list-the-battle-camera-after-combat-code--beetle-24-nov-2026)
- [The bookcase's copy and its buffers, X003's open flag, the friendship page's list](#the-bookcases-copy-and-its-buffers-x003s-open-flag-the-friendship-pages-list-code--beetle-24-nov-2026)
- [X003's text colours, the Soulmate colour, the icon codes; S1's element icons (code + Beetle, 24 Nov 2026)](#x003s-text-colours-the-soulmate-colour-the-icon-codes-s1s-element-icons-code--beetle-24-nov-2026)

## Memory map and modules

- (verified, 26 Oct 2026) **Load addresses of every module in S1, S2, S3 and the PD**, measured two ways
  (export targets on prologues; the whole file found in 1,630 save states): `MODULES.md` "Load addresses in
  every scenario". S1 scenes load at 0x0605F000 (S2/S3/PD 0x0605E000), S1's X024 at 0x0607B000 (others
  0x0028C000), X5 banks at 0x00200000 everywhere; S1/S2's X031 is X033's code relinked. Tools: `emu/residency.py`,
  `tools/sh2/loadmap.py`.
- Module load addresses and roles: `MODULES.md`. Scene files (X1*.BIN) load at 0x0605E000 (S1 0x0605F000); X012
  and X022 share 0x06070000 (battle library vs. cutscene library: only one is loaded at a time);
  X033 (0x06078000) overlaps X012, so scenes can use it in battle only inside a cutscene.
- **Unit records** (code, verified): X002 export 11 (stub 0x0602A084 -> `x002_record` 0x0602A3F8) returns the
  0xB0-byte record of a unit id: characters
  0–59 at 0x06033BE0 + 0xB0 × id, monsters 0x80–0xBB at 0x0602BAA0 + 0xB0 × id (id 0x80 →
  0x060312A0), 0x7F at 0x06030EF0. Record fields:

  | Offset | Field |
  |---|---|
  | +0x00 | name |
  | +0x10 (u16) / +0x12 | max HP (cap 999) / max MP (cap 250) |
  | +0x13 | level |
  | +0x14 / +0x15 / +0x16 / +0x17 / +0x18 | attack / defence / agility (cap 250) / move / luck |
  | +0x24..+0x29 | 3 spells {id, level} |
  | +0x72..+0x76 | unused by the game (`CLASSES.md`) |
  | +0x78 | class (the game's; every rule reads it); monsters: monster id |
  | +0x7C / +0x7E | map position |
  | +0x82 (u16) / +0x84 (u8) | current HP / MP |
  | +0x85 / +0x86 / +0x87 / +0x88 / +0x89 | current attack / defence / agility / move / luck (with equipment and statuses; Beetle 19 Oct 2026: a monster's +0x85 = base 27 + 11; move 7 + 3 and luck 40 written to base and current stayed through its turns) |
  | +0x95 | EXP 0..99 (100+ = level-up pending) |
  | +0x96 | AI-controlled flag (set for side-0 monsters) |
  | +0x97 | side (0 = player side) |
  | +0x98 | battle group = placement table it belongs to (\|0x80 = reserve, hidden) |
  | +0x99 | on the battlefield |

- **Game state** (pointer at 0x0602A054, X002's data slot 7: S3 0x06030C50; S2 0x06030320): +0x10/+0x12 scene and
  entry, +0x18 battle id, +0x100 force leader, +0x101/+0x102 scenario / active force (below),
  +0x103 multi-front mode (copied from the scene-table row's column 6 by the scene loader, X002
  0x0602CB5E), +0x11F the round counter (raised each round while +0x101 = +0x102),
  +0x120 + (battle id & 0x7F) the rounds a won battle took (X007 0x0605AF48 copies +0x11F there,
  then sets flag 0x380 + (id & 0x7F); X002 0x0602B488 copies the 128 bytes with the state). Only
  128 battle ids, which every scenario shares in the original (the battle-won flags are shared flags, campaign.json;
  this project's builds can give each bank its own, `OPT_BANK_BATTLES`, below): S1
  0x01-0x21 and 0x79-0x7B, PD
  0x23-0x28 (its battles 1-3 moved from 0x79-0x7B at port time) and 0x7C-0x7F, S2 0x29-0x4F, S3
  0x51-0x77. Free: 0x22, 0x50, 0x78 (BANKS.md, battle ids).
  (19 Nov 2026, a search of every module's C, 1ST, the effect blocks and the four discs' scene C) Nothing reads the
  rounds table but X002's carry-over (export 32, 0x0602B3D4: it copies the 128 bytes from an older scenario's save);
  the won flags are read by 323 scene-C flag tests (S3 33, S1 210, S2 80, the PD none; no scene writes them), the HQ
  Bestiary's "met", and two S3 rules by won flag: X023 0x3EB (battle 0x6B) and X027 0x3DF (battle 0x5F). Rules by the
  battle id itself (+0x18): X012 90, 99, 100, 101 and above 109; X019 98 and 108. Per-bank numbering:
  SCENARIO_BANKS.md section 15 (`OPT_BANK_BATTLES`).
- Turn order (S1 and S2 alike, live Beetle 22 Oct 2026): the game state's +0x2C is the round's
  list of unit ids (characters < 0x80, monsters 0x80+, 0xFFFF ends it) and +0x2A the index of the
  unit whose turn it is. Its current entry is right from the first frame of a turn; 0x0605EA98
  (S1) is stale at round start. Free-cursor mode on the field, S2 (T24 image): byte 0x06022493 is
  0 in free-cursor mode and 1 while a character's move range is up (it flickers 0/2 during enemy
  turns and camera moves). Cancel toggles between the two, and confirm in free-cursor mode opens
  the general menu (Status/Map/Advice/Save), not the battle commands.
- Battle command menu (S1 US and S2 T24, Beetle 22 Oct 2026): a cross, Up ATTACK, Left MAGIC, Right ITEMS,
  Down HOLD. It opens on ATTACK when an enemy is in reach (otherwise on HOLD), so confirm, confirm attacks:
  hold a turn with confirm, Down, confirm. Event flags and dormant units: BATTLE_TABLES.md, AI orders.
- Event flags: 512 bytes at 0x06030FA0, flag n = byte n >> 3, bit n & 7 (X002 0x0602A090 tests,
  0x0602A09C sets, 0x0602A0A8 clears). Battle-won flags 0x380 + battle id. Census: `BANKS.md`.
- Force membership (code, verified with saves): a nibble per character **inside the event-flag
  array**: flags 4·id .. 4·id+3 (byte id >> 1 of 0x06030FA0), so flags 0x000–0x0EF are the nibbles of
  characters 0–59 (X002 0x0602A0FC reads, taking 4·id). 1–3 = Synbios's, Medion's, Julian's force
  (4 = a fourth group), 0 = none. Late S3 saves hold all three forces at once (force 1: ids 0–3, 5,
  8–10, 18, 19; force 2: 20–23, 27, 29, 37; force 3: 7, 31, 32, 40, 42); a battle deploys into table
  f the characters whose nibble is f.
  X002 0x0602A0F0(mode, out) lists the force (mode 1: active), 0x0602A114 joins, 0x0602A12C benches.

## Scenario number, active force and leader (game state +0x100..+0x103)

- (verified) **+0x101/+0x102 = the scenario the engine runs as**: 1 Synbios's story, 2 Medion's,
  3 Julian's. S3 saves have 3/3, S2's 2/2. S3's engine still carries S1/S2 code paths keyed on it
  (read in 1ST, X002, X006–X009, X011–X014, X018, X021, X022, X026, X031, X033, X039, X044, X046,
  X049). A battle deploys every placement table but only units of group +0x101 get map objects and
  turns: with the wrong number a battle runs its turns with nothing on screen.
- (code) +0x102 is the controlled force where it differs: battles with id > 109 use only the table
  of +0x102; S3's scenes change +0x102 mid-game (X1DREAM: 1, 2, 3 across the dreams; X1LECHA: the
  force the player picks, then re-lists the force, probably the leader-switch scene).
- (code) **+0x100 = the force leader's character id** (S3 7 Julian, S2 0x14 Medion, PD battles 0
  Synbios: its pre-battle scene X1BTLPRE sets 0, 1, 1; X1F3BKUP sets 3/3 and joins 7, 31, 32, 40, 42).
- (verified, the test saves; `tools/sf3save.py` decodes them, game state = save +0x0C)
  | Save | +0x100 | +0x101/+0x102 | +0x103 | battle |
  |---|---|---|---|---|
  | Remotest, Synbios chosen | 0 | 1 / 1 | 0 | – |
  | Remotest, Julian | 7 | 3 / 3 | 0 | – |
  | Julian vs Medion (Remotest Gate) | 7 | 3 / 3 | 4 | 0x6B (107) |
  | Penultimate battle, Synbios's turn | 0 | 1 / 1 | 3 | 0x6C (108) |
  | Penultimate battle, Medion's turn | 0x14 | 2 / 2 | 3 | 0x6C |
  | Penultimate battle, Julian's turn | 7 | 3 / 3 | 3 | 0x6C |

  So S3's leader switch makes the engine run as Scenario 1 with Synbios as leader, and the
  three-force battle (+0x103 = 3) rotates all three bytes with the active force.

## Battles

### Placement tables (code; detail in `BATTLE_TABLES.md`)
- Battle scene header slot 3 (+0x24) points at a structure P: P+0 → 5 table pointers (index 1–5),
  P+8 → per-table spawn-point flags, **P+0x0C → u16[16] "do not attack" mask per side, P+0x10 →
  u16[16] "support" mask per side**.
- Tables 1–3: the layout for Synbios's, Medion's and Julian's force. S2 battles fill table 2, S3's
  table 3, the PD's table 1; 12 S3 battles fill 1+2+3. **Table 4 = a second front** (11 S2 and 8 S3
  battles). Index 5 is only used by S3 battle 11 (flag 0x244 swaps in an alternate layout).
  S1's battle header has no table pointer at +0x24 (different layout).
- Each table is a fixed 0x1022-byte block: s16 counts (slots, regions, target points, paths, spawn
  points), 52 slots of 0x34 bytes from +0x0A, regions at +0xA9A, AI target points +0xBBA, paths
  +0xC3A, spawn points +0xEFA.
- Slot fields: +0 id (−1 force member position, −3 override slot, −2 placeholder, 0x5B guest
  character, 0x5F forced to side 9, else a monster id), +2/+4 x/y, +6 held/drop item, +12 character
  id for 0x5B/−3, +13 group (≥ 2 = reserve: hidden until a script brings it in), +15 starting AI
  mode, +16 facing (bits 5–7) and "boss" bit 4, **+17 side**, +19..+34 four AI triggers, +35..+46
  AI orders, +48 flags (0x40 inert / not needed for victory, 0x1000 no full heal; the AI bits: BATTLE_TABLES.md
  "Slot flags", Beetle 19 Oct 2026: 0x02 kept a monster on its cell five rounds, 0x08 until its flag; 0x10 / 0x04 pick
  among the units it can attack this turn), +50 target unit or flag. An AI turn runs in sh2emu: X012 export 6 into
  0x060B9000 / 0x060BA000 / 0x060B6000, then export 22 (frame wait 0x060111C0 stubbed); it matched the game.
- Deployment X012 export 8 (0x06074BF8): characters whose force nibble = table index fill that
  table's −1 slots; monster units are numbered 0x80, 0x81… in placement order across tables 1–4
  (0x5B guests take no number; X019's tokens 0xB7 and 0xBC are monsters there and do: X012 0x06074EC0, S2
  X1BTL222's unit 0x8D holds 0xB7). **Scene scripts refer to monster units by these numbers**, so
  adding or removing slots shifts them.

### Sides and control (code)
- Player-controlled: side 0 or 7, not AI-flagged, no status effect (X007 0x0605A792). Side-0
  monsters are AI allies. Side 3 is never a target (staged actors).
- (code, 26 Nov 2026, qol-shop) **The guests the original moves itself**, by the battle data (Work/data/*/battle_units.csv):
  S2's battles 22-26 (X1BTL222-226) field side-6 AI allies - Domaric (S2 monster 0x59 in 223/224, 0x73 in 225/226),
  Rogan (0xB2, 0xB9) and five Royal Guards (0x0B, 0x83; 222 only on its second front, table 4, slot flag 0x02: never leave
  their cells) - with the AI flag +0x96 clear (only side-0 slots set it, X012 x012_deploy_monsters); S3's battles 9-13
  (X1BTL309-313) field Melinda (S3 monster 0x76) as a side-0 ally with the AI flag. Each of those battles' scenes ends
  battle on a guest's fall: 223 returns 2 when unit 0x93 (its Domaric) falls, 309 returns 62 (withdraw) when Melinda
  falls, and 310-313 have withdraw (62) endings of their own (not traced). The monster unit numbers differ per battle (Domaric 0x93 in 223, 0x95 in 224, 0x9B in 225, 0x99 in 226), so
  a rule keyed by unit number would not carry; side + monster id does. A monster unit never earns EXP or weapon EXP
  (X013 x013_is_character: ids 0-59), x007_player_turn refuses Give and Equip to ids above 59 (sound 0x202) unless the
  debug flag 0x12E is set, and X012 x012_list_adjacent (Give's receivers) lists ids up to 127 only, so a monster under
  the player's control (the debug flag, or the control Tweaks OPT_CONTROL_*) can't trade with the force. A character
  deployed from a side-0 guest slot (code 0x5B) gets the AI flag too: S2's battle 223 clears it for its guest Zero
  (character 0x1B) in the battle-start hook and puts him in force 2 for the battle (nibble 0x6C), the engine's own
  temporary full member; OPT_GUEST_CHAR_* does that for a character a mod adds for a guest. The user's real S2 saves
  hold battles saved mid-way in 223-226 (Work/saves ExternalBackupRAM-Sc2-Ch5/Ch6.bin, flag 0x109; save +0x1C scene,
  +0x24 battle id, +0xC98 the 34 monster records).
- (code and data, 3 Dec 2026, control-tweaks) **Guests that are characters: Donhort (S2) and Kahn (S1)**, by Work/data/S1 and
  S2 battle_units.csv: Donhort (character 32 = 0x20) is a side-0 guest slot (code 0x5B) in X1BTL214-220 (S2 battle ids 54-60,
  "battles 14-20"; in 218 also a -3 override slot of table 4), Kahn (10) one in S1's X1BTL111 (battle 11, slot 28; Julian 7 is
  the other guest there, slot 29), none in any other S1 file. X012 x012_deploy_monsters sets the AI flag +0x96 for them
  (side 0). S2's scene C clears it, in X1BTL214-220, for Zero (X1BTL215, record 0x1B), Hera (X1BTL216, 0x21) and the units
  0x92-0x96 of 216 (the five side-7 units) and for no one else (read in decomp/s2/scenes, not run): Donhort's
  scene hooks only steer him on AI turns (record +0x47, the unit he follows, X1BTL215/217/218/219's per-unit hook, f_0605E4A0's
  message by his HP); S1's X1BTL111 sets Kahn's flag (f_0605E4B0) and clears it (f_0605E620, after the cutscene of flag
  0x49b). Readers of +0x96 in the modules: X007's control test (0x0605A792) and X013 x013_ko (a monster put down by a unit with
  the flag drops nothing: `KILLER[0x96] == 1`). X013 x013_is_character takes ids 0-59 whatever the flag, so a controlled
  character earns EXP and uses items as any (a monster guest can't). OPT_CONTROL_DONHORT / OPT_CONTROL_KAHN give the unit to the
  player in x007_guest_control (u < 0x80, side 0; Donhort in a BANK_BATTLE_S2 battle, Kahn in a BANK_BATTLE_S1 battle with
  game state +0x18 == 11: the battle ids are the same in every build, SCENARIO_BANKS 15.3). (r85 CT1, the owner: "the drop is received by the Guest") A
  guest x007_guest_control gives to the player now drops what it defeats as a force member does: x013_ko (0x0608009C) takes the killer as a
  character when `x007_guest_control(KILLER, record)` (decomp/include/guest_control.h, moved out of x007.c, shared) and no longer stops at
  `KILLER[0x96] == 1`; the item goes into the drop list (0x0602A360) and X007's `x007_items_receive` (0x0605BF1C, after the unit's action,
  called with the acting unit = the guest) puts it in the guest's first free item slot (x002_item_add: record +48, the same slots in a monster
  record) with message 0x973; with the fourth slot taken (+54) the force member's full-bag route: message 0x972, the guest picks one to
  drop (0x974, x011_item_pick), the dropped one goes to the deals (x002_deal_add) with 0x975, a cancel offers to leave the new item (0x97B),
  then it goes to the deals (0x976). Not run: whether x011_item_pick works for a monster record. Round 84 DK1: a mod that adds one of
  the five characters for its guest keeps round 37's rule (the build sets OPT_GUEST_CHAR_<GUEST> = id + 1, now also DONHORT and
  KAHN: that character is a full member for its stint) and DK1 adds the conflict: that guest's Tweak can't be on with the mod
  (catalog.py guest_blocks, a plan conflict).
- Who attacks whom comes from the per-side masks (X012 0x06074920): two AI armies fighting each
  other needs data only. Examples: S2 battle 218 (Basanda's side 1 vs the Rainblood pieces, side 4);
  S2 222–226 (Domaric's White Knights, side 6, allied with the player).
- Multi-front battles: once a scene sets flag 0x22D, X007 0x06056D68 switches +0x101 between 4 and
  the scenario's force each round (with a fade), or with +0x103 = 3 rotates forces 1–3 (S3
  battles 28/29). Scripts move units between fronts or bring in reserves with X012 export 25
  (0x06075D0C). +0x103 comes from the scene table (column 6); S2 also used 2 (battle 68) and 7
  (battle 69), which S3's engine doesn't handle (`S2_BATTLE_RULES.md`).
- Force value bit 3 (0x8) = benched; the force list (X002 0x0602A0F0) modes: 0 whole force of
  +0x102, 1 its active members, 2 its benched members, 3 deployed in group +0x101, 4 on the
  battlefield, 5 any force; mode > 5 = active members of force (mode & 7).

### Results and loss conditions (code)
- Results: 1 victory, 2 defeat, 62 retreat (like Egress). Scene header stubs 5 (battle start), 6
  (before each turn), 7 (after a combat scene) and 8 (after each action) can return a result directly (also 61, a
  battle to resume, and 0x309: "The battle module, X007"); stub 31
  (0x0605E174) runs every frame of a unit's turn.
- Victory (X007 0x0605A470): every monster dead except sides 0, 3, 6, 7, 8, 9, flag-0x40 units and
  reserves. (verified 14 Oct 2026: zeroing +0x82 of every on-field enemy gives the victory at the
  next turn's end, with the battle's own victory scene; S1 X1BTL105 then shows about 2,000 black
  frames before the next scene, 102.)
- Hard-coded defeats in X007: the leader (+0x100) at 0 HP (0x0605A40A); unit 31 Gracia at 0 HP
  (0x0605A42A, S3 only); **after every action, units 0, 20, 31 or 7 (Synbios, Medion, Gracia,
  Julian) at 0 HP, deployed or not** (0x0605ACA8, with a per-character defeat cut-in). After a
  defeat those four go back to 1 HP (0x0605AEB4).
- Everything else is scripted per battle: S3 battle 9's Melinda is a side-0 AI ally; its
  after-action stub returns 62 when she falls (X1BTL309 0x0605EB80). S2 223–226 return 2 when
  Domaric (unit 0x93) falls. X013's Melinda checks (0x060834A4, 0x060845AC) only pick a message.
  There is no per-battle list of required units.

### Turn loop and scene stubs
- X007 0x0605A3C4: per unit, X012 0x06076968 (round_begin: region triggers, scene stub 31, per-unit stub
  22 and reinforcements; not the unit's turn, corrected 16 Oct 2026), then the loss checks, then the
  victory scan of monsters 0x80–0xBB.
- (Beetle, 26 Nov 2026, row130; OPEN_ISSUES O113) S3's developer test battles (scene rows 71 X1BTL19, 83 X1BTL24, 130
  X1BTL87 with X5SAMPLE, and the sweep's other non-story rows 132, 135, 136, 139-141, 146, 148) never tick the battle's game frame (0x06029A18 static for 6,000 frames) or the turn
  index. The turn list at game state +0x2C (index +0x2A) stays whatever the previous battle left. Row 130 puts units 7,
  31, 32, 40 and 42 on the field and idles in 1ST `sgl_frame_synch` (0x0600E722) waiting for a button.
- Battle scene files start with 12-byte slots (`mov.l @(1),r0; jmp @r0; nop; .long target` or
  data). S2 battle files have 41 (slots 0-40), S3's 45 (0-44) and S1's 31 ("Battle header sizes" below; corrected
  19 Nov 2026: an early count said 36 and 40): S3's engine calls the extra four, slots 41-44, at 0x0605E1EC,
  0x1F8, 0x204, 0x210 (X012 0x06074910, 0x06075D00, 0x060758CC; X007 0x06054AD4, 0x06054C68).
  Known slots: 4 init, 5 battle start, 6 before a turn, 7 after a combat scene, 8 after an action, 9 victory,
  10 defeat, 11 egress, 17 units joining (non-zero: they walk in), 18 before the battle (not when resumed), 26 before deployment (0 = skip the default), 27 after deployment, 31 per frame of a
  turn, 32 data (map objects per active force).
- (verified) **Battle header sizes**: S3 45 entries (data at 1, 2 warps, 3 placement root, 21, 32),
  S2 41, S1 31 (data at 1, 2, 20). S1 slot k = S3 slot k for k < 2, k + 1 from 2 on (matched through
  the engine functions that read each slot), as in field headers. Slots 33-44 in S2/S3 battles:
  33, 34, 36 `return 0`; 35 `return`; 41, 43 `return -1`; 42 `*(s16 *)r4 = -1; return 0`; 44
  `return (s8)r4`; **37-40 the battle's terrain rules**: the same code in every S3 battle (and 37/38
  in S2's) reading tables in the battle file: 37 (unit, buf) fills 16 movement costs per terrain type
  from 16 bytes per movement type (unit +0x51; it also blocks terrain 12 for side-0 units and 13 for the
  other sides, unit +0x97 = side; corrected 18 Oct 2026, the old note said "flying units"), 38 (unit,
  terrain) land effect 0/15/30 %, 39 and 40 per-unit-pair checks (S3: list membership / a value per
  character id of the other unit). S3's X012 calls them at 0x06073628 (37), 0x060784D4/0x06079B68
  (39), 0x06077258/0x060772AE/0x06077354 (40); X011/X013 call 38.
- (verified) **S1 keeps these rules in X012** with global tables: 0x06070F4C (= slot 37), 0x06070FF4
  (= 38), 0x06071048 (= 39, keyed by the other unit's class, attribute -8), 0x060710A8 (= 40,
  key/value lists by class); tables 0x0607B65C-0x0607B91C (13 movement types x 16 bytes, byte
  lists, key/value lists, two pointer arrays); the unit attribute getter 0x0607A3D8 (S3 0x0607AE64;
  code 0x80 | offset reads a byte of the record: -47 = +0x51, 23 = +0x97). S3's callers pass the
  same arguments as S1's.
- (verified) **Placement tables in S1** have S3's root (P) and slot format but 72 slots: regions
  +0xEAA, AI target points +0xFCA, paths +0x104A, spawn points +0x130A (72 x 4 bytes), 0x142A bytes (S1 X012
  constants; S3 +0xA9A, +0xBBA, +0xC3A, +0xEFA, 0x1022). S1's 35 battles use at most 47 slots.
- (code, verified) **Frame callbacks** (1ST): 20 entries of 8 bytes at 0x06024340 {u32 function, s16
  -1 = active, u16 mode}; 0x06010C64(fn, mode) adds, 0x06010D14(fn) removes, 0x06010E00(mode) calls
  the active entries whose mode & 0xFF00 matches. Mode 0 runs from 1ST 0x06010FF0 (the V-blank
  handler, with the pad read), mode 0x100 from the frame wait (0x0601129C; re-entry is caught by the
  flag 0x06021521 and an endless loop at 0x06010E46). A callback must be removed before its module
  is replaced: X012 and X022 swap at 0x06070000 at each cutscene begin/end (X002 slots 68/69).
- (code, verified) **X022 sprite colour effects** (S3 slots 46-48): 46 allocates a 16 x 16 buffer
  (0x06077580), fills 128 colours with 0x4210 and adds the mode-0 callback 0x06071A8C (copies the
  colours through 1ST 0x06016E04 while GBR+19 is clear); 47 (unit, on, colour...) sets an entry of
  32 (0x06077540, through 0x06071CA8); 48 clears the entries and removes the callback. A battle
  cutscene that calls 46 and then returns to the battle without 48 leaves the callback in the list,
  and the next V-blank runs X012's bytes at 0x06071A8C: S1 battle 108 ported with S1 X022 48 read
  as X012 48 → 46 did exactly that (the 1ST loop then faulted on a clobbered r8).
- (verified) **S1 battle cutscenes** use S1 X002 slots 68/69 (0x06028B30/0x06028B3C; the same slot
  numbers as S3, S1's X002 base) to begin and end; S1 X022 slot 11 (0x0607082C; r4 character, r5:
  bit 7 picks jingle 0x103 or 0x107, low 4 bits + 0x38 the message) announces a character joining
  (S3 has no counterpart); S1 X022 slot 36 (0x0607140C) flashes a unit's sprite on/off (obj+92 == 1:
  sprite +4 = 0x42C and +28 = 0x1798, or 0x428 and -1); S3's nearest (unexported 0x06071CA8) takes a
  third argument, a colour. S1 X012 slot 47 (0x0607997C) is a battle AI search (r4-r7 and 6 stack
  arguments, a 0x23C-byte frame) with no S3 counterpart.
- (code, verified) **Combat scenery** (X014): the stage (3D ground) and background of a combat
  scene come from a table keyed by the battle map's file id (game state +0x1A, s16), S3 0x06099EDC:
  16-byte records {u32 map file id, u32 stage, u16 background, u16 mode (1-3), u16 flag, u16 -1},
  ended by -1; key 0x20 in front mode 2 reads as 0x7CF. Stage = an X2ST file's directory index, or
  (above 0x05FFFFFF) a pointer to 8 per-terrain X2ST indexes (X2ST900-907 for open maps); the
  default list (no record) is at 0x06099E9C. 0x06090468(key) finds the record **or returns the first
  record** (S3: MUHASI.MPD, stage X2ST001, background 1), so every battle on a map the table does
  not list gets that scenery; 0x060904AC(key, terrain) the stage, 0x0609050C the background, and
  0x06090524(n) loads BTLENKEI.DAT (file 0x22) entry n (64 KB at n << 16). S2's X014 has the same
  layout at 0x060999A0 (46 records, S2 file ids, S2's X2ST files and BTLENKEI entries). S1's X014 is
  organised differently (per-battle X4EN bitmaps, 256 x 256 x 15-bit + 0x200); not traced yet.
  Seen in Beetle: S1 battle 103's combats (Railhead road) play on record 0's ship deck.
  The PD's X014 (table 0x0609A110, 11 records, BTLENKEI.DAT is file 9 there with entries 41-50)
  keys its PD battles by 0x0608FFC0(map, battle id) = 4401-4410, stages X2ST401-410.
- (verified) **X2ST stage files** (combat floors): a 0x800-byte directory of {offset, size, size
  rounded to sectors, 0} and three chunks. Chunk 0: the backdrop picture (corrected 12 Nov 2026, not a floor
  page), 256 colours (colour 0 = 0, bit 15 on the others) and 256 x 128 8-bit pixels (0x8200 bytes). Chunk 1:
  the stage's 3D geometry, placed SGL parts (corrected 12 Nov 2026, not picture placements): {8, size} then
  32-byte records of 16.16 values (position, rotation, scale 1.0); DATA_FORMATS.md §6f decodes it. Chunk 2: the texture directory,
  {0x14, count, total bytes, 0, 0}, 8-byte entries {w, h, offset / 8, (w / 8) << 8 | h} for 16-bit
  textures, then their word-LZSS data. **S2's** chunk 2 has two more words: one in front (0x14 + 8 x
  count, where the data starts) and the data's byte length before the data. Chunks 0 and 1 are S3's.
  Without the length word dropped, the texture data is misread and X014 faults (0x060971A2, the old
  experiment); with both dropped (port_scenes.py s2_stage) the 22 S2 stages whose floor equals S3's
  same-numbered stage become S3's files byte for byte (padding aside). S3's own X2ST037 and X2ST910
  still have S2's layout (unused). **S1's** chunk 0 is a 4-byte header ("0  \n" / "1  \n"), 128 or
  256 colours (bit 15 clear) and a 512 x 128 page; S2's copy of S1's wooden floor (X2ST002) is that
  page at half the width over the same floor, so the engine stretches the 256-wide page; chunk 2 as
  S2's. Converted (s1_stage): page halved (pixel pairs averaged to the nearest page colour), palette
  as S3's, chunk 2 as S2's. S1's scenery n picks its stage from X014 tables: n < 0x100 -> 0x06097BB0[n]
  (X2STnnn), 0x1nn -> 0x06097C64[nn] (X2ST1nn), 0x200 | terrain -> 0x06097C28[terrain] (X2ST900-914).
- (verified) **Battle-HUD figures** (ENEMY.CHP) are the monster's map sprite set (ENEMYS.CHP) with
  more frames and a third animation: S3's Goblin HUD set has 32 frames, its map set 12, which are HUD
  frames 20-31; animation table +0x14 of the entry: HUD {idle, walk, action on frames 0-19}, map
  {idle, walk}; scripts are {u16 frame, u16 time} pairs up to a command >= 0xF0. S1 has no HUD
  figures; its map sets sit in each battle's sheet (X*.CHR) under id 0xC8 + alias. A map set with a
  third animation (the walk again) works as a HUD set (tools/port/chpset.py).
- (verified 14 Oct 2026) **Combat backdrop layer**: the backdrop is VDP2 NBG0, a 512 x 256 256-colour
  bitmap at VRAM 0x60000 with palette 5 (CHCTLA 0x1012, MPOFN 3, BMPNA 5; SGL's register shadow at
  GBR 0x060FFC00 + 0xC0). X007 loads it once at battle start (0x0605A20A-0x0605A228: X014 exports
  background number 0x060882E8, entry 0x060882F4, load 0x06088300 -> 0x06090550: BTLENKEI entry,
  palette, word-LZSS, DMA to 0x25E60000) but never sets the layer up; X014's register set-up
  (0x06090788) has one caller, X046. The layer comes from the map: X006's display set-up (0x06045504,
  from map init 0x06044126) puts NBG0 in that bitmap mode when the header's first byte has bit 0x08
  (S3 0x06045720; in a field it then loads the map's own background chunk, chunk directory +0x8C,
  0x06045A64; in a battle it leaves the layer to X007) and the frame function scrolls it with the
  camera (0x06045BDE, per-line table at VRAM 0x59000). Every S2 and S3 battle map sets the bit; S1's
  never do (S1's own combat code drew its backdrop), and 27 of S1's 33 battle maps are shared with
  field scenes. From S1's fields NBG0 stays in tile mode (CHCTLA 0x1010, MPOFN 4, palette 0), so the
  loaded backdrop showed as the sky colour with black blocks and stray tiles (a test save, S1 battle 1);
  after an S3 scene it looked right by luck. A combat's casting pose ripples the backdrop with the same per-line table.
- (verified 14 Oct 2026) **Map header flags across discs** (Synival's converted MPDs, SF3Sync/Converted
  MPDs, compared with the originals): his S1 conversions clear byte 0 bit 0x20 and set 0x08 on the 51
  maps that had 0x20 (S1's "outdoor/backdrop" maps), clear 0x08 on the four S1 maps that had it
  (NASU00, TNKA00, TORI00, SHIP2: an S1 meaning), turn HNSN00/Z_AS's 0xA7 83 into 0xCF 01, and clear
  byte 1 bit 0x02 on every S1 and S2 map; he also moves streaming maps' models (chunk 1) to chunk 20.
  Checked against native S1 (the test saves): S1 keeps NBG0 in bitmap mode but **off** in every field
  and battle-map view (only combat shows a backdrop), so setting 0x08 on S1 field maps is not needed. Byte 1 bit 0x02 is tested by S3's X006 only
  (light cache 0x0604739E/0x0604746C/0x060474FE/0x06047612, 0x06046930, 0x06047C26) and never by S1's
  or S2's; toggling it on S1 maps changed neither the light cache nor a rendered S1 field (identical
  frame).
- (verified) **S1's combat scenery**: X014 0x0609216C(map, terrain): map 0xA7 (GDI.MPD) by terrain
  from 0x06097B70; Z_AS.MPD on terrain 1/12 -> 0x10C; else the pairs {u32 map file, u32 scenery} at
  0x06097A8C (28, -1 end); not listed -> 0x200 | terrain. Scenery n: 0x2nn -> X2ST(900 + nn) (table
  0x06097C28), 0x1nn -> the 100 series (0x06097C64), else X2STnnn (0x06097BB0); its background is
  X4ENnnn.BIN: a 256-colour palette (0x200 bytes, bit 15 clear, colour 0 a real colour) and 256 x 512
  8-bit pixels, uncompressed, the same picture format as S3's BTLENKEI.DAT entries (palette with colour
  0 = 0 and bit 15 set on the others, pixels word-LZSS compressed, `tools/port/wlzss.py`). Of S1's 36
  battle maps 15 are not listed (open-field battles on generic stages).
- (verified) **Combat models** (X014 0x06099DE0): a monster's model is a byte-pair lookup (monster,
  model; 0xFF end; literal 0x06099E00, S3's 14 pairs at 0x0609CED0, e.g. the five Thief variants
  0x7B-0x7F -> 0x47), else the monster id itself; then 0x2000 | model -> X8PC(700 + model).
- (code, verified) **Combat model -> file** (S3 X014 0x06098CC4, exported as an X014 slot): a model
  value <= 0x1FFF is a character's (value / 16 indexes 0x06098C24); above, the file id is value -
  0x1CAD (literal 0xFFFFE353 at 0x06098D24, used at 0x06098CF0: `mov.l @(lit),r1; mov r0,r8; add
  r1,r8`), i.e. 0x353 + m. The monster path caps m below 0x06098D3C()'s count, 0x425 - 0x353 = 0xD2
  (end literal 0x06098D4C), else model 0. Other uses of the model value (0x06098DD4 kind list at
  0x0609AEAC, 0x06098EEC scale list at 0x0609AF64) are lists keyed by the full value: models past
  0xD2 just get the defaults. 0x2070, 0x2080, 0x209C, 0x20A7 become character models (0x2F4, 0x2A4,
  0x384, 0x324).
- (code, verified) **S1's monster -> model** (S1 X014 0x06091ED4) is a chain of compares, not a table
  (0x06091F4A..0x06092022: `cmp/eq #imm,r0` or a `mov.w` literal, then `mov #model,r8`; 27 pairs, e.g.
  Commander 0x5D -> 1, Thief Commander 0x5E -> 0x31, Battalion Leader 0x60 -> 0x42, Karna 0x86 ->
  0x3D, Eric 0x87 -> 5, Tyrin 0x88 -> 0x4E, Randolf 0x89 -> 0x14), then Titan (0x6A) -> 0x4004 / 0x4003
  by its record's +0x46 bits, then 0x2000 | m as S3. **S1's X8PC files** have S3's format with four
  chunks and no -1 after the directory; S3 adds -1 (and often chunks 4-6). S1's X8PC795 plus -1 at
  +0x40 is byte-identical to S3's. 59 of S1's 7xx/8xx model files are dummies ("dummy
": monsters S1
  never fields, e.g. Gladiator, Horseman, Chariot, Catapult); of the rest, 67 monsters use a model whose
  first four chunks equal an S3 file, 31 one S3 has a newer version of, 8 (Sniper Elf, the five
  Refugees, Elbesem Statue, Garosh) have no S3 counterpart.
- (code, verified) **S2's monster -> model** (S2 X014 0x06097E7C): halfword pairs {monster, model}
  at 0x0609A528 (-1 end, first match), else the monster's own number; then 0x2000 | m as S3. S2's
  X8PC files have S3's layout (extra on-demand chunks, -1 after the directory). With S2's mapping 133
  S2 monsters use a model file identical to one of S3's, 17 S3's newer version of the same monster,
  6 an S2-only file (Garosh, Kraken Arm, Kraken Leg, Garvin, "Monster", "Water"). S3's pairs give S2
  monsters numbered past S3's (0x76-0xBD) unrelated models.
- (verified) **The PD's monster -> model**: S3's code (lookup 0x06099FF0) with its own byte pairs at
  0x0609CF78 (13 pairs: 0x4C/0x4D -> 0x4B, 0x7D -> 0x7C, 0x87-0x8B dragons ...; S3's Thief pairs
  0x7B-0x7F -> 0x47 are not there). Its bonus-battle bosses have PD-only model files at S3's numbers:
  Kraken Leg/Arm (773/774), Dark Dragon (775), Iom (823, 824), Zeon (826), Darksol (827), Thanatos 2
  (902); with S3's pairs they showed S3's villagers and thieves.
- (code, verified) **Combat model chunks** (S3 X014): the load state machine reads directory entries
  0-3 to *0x0609A52C, *0x0609A530, *0x0609A534 (= *0x0609CF94) and *0x0609A538 (= *0x0609CF98,
  0x2E8000 or 0x2B8000) (0x06094AD8). Chunk 3 holds the animation list: seven words, then from +28
  records {u16 frames | 0x1000, u16, u16 id (0, 0x10, 0x20 ...), u16, u32 offset in the chunk}, -1
  end (0x06094DDC: offsets made absolute). Records with 0x1000 are **on-demand** animations: their
  ids go to the combat object's list at +0x11C (12-byte entries, -1 end) and each one's {offset,
  space} come from directory entries 4, 5, ... in order (0x06094AC0); playing one loads that part of
  the file to 0x060A0000 (0x060953AC, 0x0609547C, loader 0x060124DC) and decompresses it
  (0x06099D24) when the read is done (0x06095528). S3's files have exactly one extra chunk per
  flagged record (Dwarf X8PC720: ids 0x30, 0x50 flagged, chunks 4-5). S1's files have the same
  flagged records but no extra chunks (S1's Dwarf chunks 0-3 equal S3's): without entries X014 loads
  stale offsets and faults in the decompressor (1ST error loop 0x06010592; S1 battles 102 Garosh,
  119 Sniper Elf, model 0x20D9 on the stack). Converted S1 models (port_scenes.py s1_model) turn
  flagged records into copies of the first ordinary animation.
- (code, verified) **X012 slot 0** (0x06070AD8; unit, ..., 5th argument a grid buffer): the movement
  and path search. It first fills the buffer with 0x1000 halfwords of 0xFFFF (8 KB, 0x0607080C), so a
  caller that passes a wrong buffer wipes 8 KB of whatever is there: S1 battle 114 called S3 X012 slot
  47 with S1's arguments (its literal had been taken for data), which passed 0x0605DC00 down to
  slot 0, and the fill erased the battle scene (0x0605E000..) at the first enemy turn.
- (verified) S1's monster records (X019) have S3's format: 142 x 0x4C from +0x0C. S1's monster
  sprite alias is in X007 (0x0605E068, byte pairs, as S2's); S1 has no ENEMY*.CHP (map sprites come
  from each battle's sheet under 0xC8 + alias) and no per-monster music table.

### Monster recruits (code; Pappets' beasts, Cyclops' dragons)
- (code) **The battle files carry it**, not the engine: the same library in S3's 34 battles
  X1BTL306-399 (not 301-305, 329) and the PD's 10, none in S1's or S2's. Addresses below for X1BTL306
  (scene base 0x0605E000; the code moves per battle). The after-action stub (header slot 8,
  0x0605E428) calls the recruit routine (0x06062014) with the acting unit.
- (code) Tamer (0x06061D20): {-1, -1, 39, 45}[game state +0x102 & 3]: scenario 2 (Medion's group)
  Pappets (39), 3 (Julian's) Cyclops (45); Synbios's (1) has none.
- (code) Table (S3: 30 entries x 8 bytes {s16 tamer, s16 monster, s16 stored id, s16 index}, -1 end;
  the PD's has 31): Cyclops takes monsters 0x29, 0x82, 0x71, 0x83, 0x86, 0x87-0x8B and stores dragon
  ids 0x87-0x8B; Pappets takes 20 beast ids (0x0F, 0x5C, 0x2D, 0x72, 0x67, 0x1D, 0x1E, 0x26, 0x12,
  0x11, 0x2E, 0x36, 0x6D, 0x5D, 0x2A, 0x08, 0x1B, 0x2B, 0x3B, 0x03) and stores them as they are.
  The index picks the growl: 0x983 "Gyaaaaaoooon!!", or 0x984 "Grrururururu!!" for index <= 4 while
  flag 0x103 is set (0x06061FC8).
- (code) Storage: 8 slots of flag-byte variables (X002 16/17) through X002 79/80 (get i / set i, v;
  0x0602BACC / 0x0602BAF0), base {0, 0, 0x180, 0xE80}[+0x102 & 3] + 8 i. Scenario 0/1's base 0 would
  be flags 0-63: Synbios's force has no storage either. X001's debug new game fills dragons 0x87-0x8B
  (and 0x180-0x198 with beasts).
- (code) Recruit (0x06062014): first every recruited ally (monster unit with +0x0F bit 7) that fell is
  taken out of storage ("will leave our army and will not return"). Then, if the acting unit is the
  tamer, X007's action record (*0x060545E4) is an attack (+0 = 0) that did damage (+6 > 0) on a
  monster (+8 > 127) now at 0 HP, its id (+0x78) is in the table, and fewer than 8 are stored: it is
  stored at once, and a cutscene shows the growl, 0x980 "Will you add {name} to the force?", yes/no;
  yes: it walks to the tamer, hides, 0x981 "{tamer} recruits {name} into the force!", jingle 0x107;
  no: 0x982 "{name} is released", taken back out, sound 0x103. The unit leaves the field (+0x99,
  +0x98 = 0).
- (code) Deployment is X019's (0x060A0034, 0x060A06E8: base 0xE80; 0x060A0A30: base 0x180, all fixed,
  not by scenario): a placement-table entry for monster 0xBC ("Monster") or 0xB7 ("Ally Dragon")
  becomes the next stored ally (special case: battle 108) while room = 12 - force size: Medion's
  (X019 0x060A0E68: ids 20-39 in force 2, benched too) or Julian's
  active members (force 3). With a full force none join (no 13th place). S3 tables: Julian's table 3
  has 7 "Ally Dragon" spots in almost every battle; Medion's table 2 has 4-5 "Monster" spots only in
  328 and 330-339 (PD: 5). S1/S2 battle tables have no such entries.
  The decomp's account: "The extra deployment, X019" (31 Oct 2026).
  X007 0x06054B7C loads the stored allies' sprites at battle start; the HQ room (X1ASPI_H, NPC 45)
  counts and shows them (0x9A9-0x9AE).

## EXP, levels and promotion (code; detail in `EXP_PROMOTION.md`)

- **Who earns EXP in battle:** S3: any character id 0–59 (X013 0x06081474), whatever its side or
  control; monsters never. S1/S2: a character on the player side (+0x97 = 0), which is how S1's
  characters earn EXP as AI allies in S2's final battle.
- Flow: X013 adds EXP (0x06087E80, support bonus 0x060807C6) and queues combat-script command 9;
  X014 0x0608D2A0 shows "Gains N experience points", adds to +0x95 and calls 0x0608D4F4, which levels
  up through X031 (0x0604D4F0) and then shows the level-up screen only if the character has a force
  nibble. A character in no force levels up silently. After a level-up EXP = (EXP − 100) × 7/10.
- No "add EXP" function exists; callers write +0x95. Silent tools (X033, file 0x1DF, loaded to
  0x06078000 by scenes): export 1 set class (0x060785CC), export 2 level to N (0x06078D90), export 3
  apply pending EXP (0x06078D2C). X008 export 19 applies EXP with the field level-up screen.
- **Silent promotion exists:** S3's X1BTLAHL raises Julian and Gracia to level 10/20 and promotes them
  with set class. Set class writes +0x78, resets level and EXP, copies the class row (specials,
  weapon types), runs the 0 → 1 level-up (promotion bonuses, spells), refills HP/MP. The church (X024 0x0028D628) only decides, keying the second promotion by (character,
  class) only; the second-promotion table is X024
  0x0028E1F4.
- (code) **Stats rows.** S3's X033 has rows for characters 0-58 only (142 rows); Jane (59) has none, and
  no starting kit row. The PD's X033 has 143 (file 0x1204): the extra one is (59, class 0x6B). S3's
  promotion table still has a row 59: 0x42 → 0x6B. With no row, X033's search (0x06078594) finds
  nothing.
  S3 keeps room for exactly one more row in each table: 0x7B zero bytes after the stats rows' 0xFF
  (X033 file 0x546A, X031 0x542E, X046's copy) and 32 after the starting rows' (X033 0x5C46, then the
  file ends); the PD fills them with Jane's and keeps the same room after. (22 Nov 2026: the PD Standalone's base files had left her rows out, so her new-game record stayed blank; `pd_base.py` CHOICES now copy the PD's rows into this room in X033, X031 and X046, PD_STANDALONE 9.8.) The PD's item table differs from S3's in one row, 0x12B (S3: empty,
  "???"; the PD: the Thunder Wand, Jane's starting weapon).
- (verified in Beetle, 20 Oct 2026) **Text parameters** (X003): 0x060397F8(value, kind), reached through
  the export stub 0x06036914 (literal 0x0603691C), puts the pair in the first free of 8 slots (values
  0x0603C620, kinds 0x0603C658, 0 = free); 0x06039824(kind) returns the first value of that kind and
  frees its slot. Text codes read them: kind 1 a character or unit (code at 0x06039A26: a name, or for an
  id above 126 the monster name 0x648 + its +0x78), kind 3 a class (code 0x13 at 0x06039A88: message
  0x19F + class). Order varies: X022's join message queues the class, then the character;
  the church scenes the character, then the old class (+0x78) and the new one (the decision's).
- (verified in Beetle, 20 Oct 2026) **The church's promotion flow** (S3 X1ASPI_C, the other X1*_C files
  alike): X024 export 7 (0x0028C054 -> 0x0028D628) decides; export 5 (0x0028C03C) draws the
  preview window 0x0028D748, which asks the decision again and X033 export 5 (0x0607803C) for the gains;
  the Promote list's class panel is 0x0028CB88 (also asking the decision). On Yes: whether the class is above
  0x48 (`cmp/gt 72`) picks the message, then X033 export 1 set class with the decision's class. The list
  holds the whole force, reserves too.
- (code) **"Next class" lines** in the member windows of the shop (X023 0x0607B7C0), the HQ depot (X026
  0x0607B7F4) and blacksmith (X027 0x06079E8C): the class name, then an arrow and the name of class +
  0x20. Shop and blacksmith test class <= 0x1F and level > 9, else "Can't Promote" (0x6A); the depot
  tests only level > 9, else message 0xA7F. **Never drawn:** each is panel mode 6 of its window's
  dispatcher (X023 0x0607B344, X026 0x0607B380, X027 0x06079A10), and the member lists that call the
  dispatchers (X023 0x0607B048, X026 0x0607B0A8, X027 0x06079714) pass their own mode, which every
  caller sets to 0-4 (shop 0-3, the depot 0-1: withdraw and deposit, blacksmith 0 and 4; corrected 28 Oct 2026 from
  "Reserves": the party screen has no such panel).
- Refugee/villager EXP rewards are S1/S2 scene code: S2 X1BTL56 (after Elbesem Plains) and X1BTL219,
  S1 X1TWN108 (after S1's switching-point battle).

## Sprites and rendering

- (verified 15 Nov 2026, mockups round 5) Sprite frames carry VDP1 end codes (the word 0x7FFF) just left and right of
  each line's pixels, and two at each end of an empty line, so they sit in the frame box's outer columns. VDP1 ends the
  line there and never draws them. tools/data/sprites.py stores them as alpha 128: anything that composites sprite
  frames must treat that as transparent (they otherwise show as a pale outline and make the frame box look like the
  sprite's own box).
- (verified) Battle sprite sheet (scene row CHR) loads at 0x00210000 and is registered by X005's
  export 0x0603C96C (→ 0x0603D258): offsets become absolute pointers in place; sprite slots:
  0x06042AF0[sprite id] = slot (0x3F free), 0x060429E0[slot] = directory entry (0x18 bytes: id, w,
  h, flags, +16 frame table, +20 second table). Frame tables sit in the sheet's first 8 KB.
- (verified) The party's sprite sets are allocated **downward from 0x00290000** (pointer
  0x0605DBB4): 10 S2 characters reached 0x00266E90. S3's largest battle sheet ends at 0x0025BE44,
  so the two never meet in S3; five S2 sheets (and three S1 sheets) are bigger, and their last
  sets were overwritten.
- (code and Beetle, 10 Nov 2026; the original-disc battle editor's "What fits",
  BATTLE_EDITOR_ORIGINAL.md) **Monster sets beside the sheet.** X007 0x06054A30 also loads monster
  sets from ENEMYS.CHP (its table 0x0605CFE0: sector, size / 16 by sprite index) below the party's:
  the eight ally counters of the group's flag block (X002 export 79, flag bytes 0xE80 + 8k for
  group 3; X001's debug sets them) and, when the row's mode (column +12, GS +0x103) is 4, the ids the
  battle file's header slot 42 lists with bit 12 set (X1BTL324's 0x10BD; entries without it are
  characters for the party pass). A set already registered (X005 export 39's sprite + 200) is
  skipped; at most 16 are kept (0x0605D930). Mode 4 does nothing else (the front change ignores it).
  A row put in mode 4 with a slot 42 listing a monster its sheet lacks fields it with its sprite
  (S3 and the PD, whose X007 is S3's with its tables 0x40 lower; X005's sprite slots 0x06042AF0 on
  both). S2's battle files have header slots 0-40 only; S1 has no ENEMYS.CHP.
- (code, 10 Nov 2026; `decomp/s3/x007.c`, `x012.c`) **A battle's first calls into its file.** X002
  sets GS +0x18 from the row's battle id and runs X007 with `SCENE_RUN(0)` (the entry, GS +0x12,
  stays as the warp set it). X007 calls header slot 18 first in a fresh battle, then 42 (mode 4, the
  sprite sets), 4, and 26 at the start of the deployment (X012 export 8; 0 skips it), 27 after it;
  a battle resumed from a save (flag 0x109) calls 0 first (`x007_map_return`). X002 reads the scene
  file only when the scene before had another (0x0602CE78, LOADED_X1).
- (data, 27 Oct 2026; enemy randomizer, RANDOMIZER.md "Enemies") **What the sheets hold.** S3's battle
  sheets hold only their entries' sets: rebuilt from their entries they come out 0.2-0.3 % smaller
  (padding). Room and cutscene sheets hold more: XNEOPRO.CHR rebuilt from its entries lost 90 KB of
  367 KB. **A room sheet may not grow:** XHARBOR.CHR with sets appended (274,512 -> 338,112 bytes, or
  467,616 with its own sets re-appended) faults X1HARBOR on entry (Beetle; the game's exception loop
  at 0x0601058E), the original runs, although larger room sheets exist (516 KB): what follows a room's
  sheet in RAM is room-specific. The randomizer writes a new set into the bytes only the old set used
  (the pieces of a room sheet's sets are interleaved). Units are drawn from
  the sheet except two sets battles preload from ENEMYS.CHP (X007 0x06054A30, game variables): 324's
  High Shinobi (0xBD) and 327's Blue Priests (0x41) are on no sheet. Bosses keep their battle sprite
  id (0xC8 + index) in room and cutscene sheets too (Defenda 0x13B in XBARRIE, Kudan 0x137 in XBORO,
  Fiale 0x134 in XJASN00 and XNEOPRO); X1BTL313's code passes 0x137 to a call (a cutscene actor drawn
  as Kudan). X002's NPC face table (0x0602D3B0, 66 entries) is keyed by sprite id, room codes and
  battle ids alike: a second sprite with the same face is the same character (Goriate 0x160 and room
  sprite 0x75, Dessheren 0x161 and 0x73, Masked Monk 0x118 and 0x9D).
- (code + data, 27 Oct 2026) **Scripted portraits and cutscene-only sprites.** Most cutscene lines pass
  their portrait: X022 slot 24 say_face(who, pflags, face) (0x06070120 -> 0x06071040), 204 sites in 30
  S3 scenes; X1BARRIE loads Defenda's face 182 once (pool 0x0605F29C into r12) and passes it for each of
  his lines. The speaker is often an actor placed by the same function's cutscene_start table
  (0x06070060; NPC records become actors 61, 62... in order), and that actor's code is the character's
  pose for the scene: X1BARRIE's actor 61 is 0x200, Defenda lying (48 x 32, one pose, 4 frames), which
  has no face entry. Sprite ids from 0x189 up are each sheet's own: 0x200 is Defenda lying on XBARRIE
  and another actor on XHARBOR. Room versions of a monster's set are bigger than its ENEMYS.CHP one
  (XHARBOR's masked monks: 6 animations, 52 frames, 13 poses x 4 directions; battle sets 2-3
  animations, 12 frames).
- (verified) The master CPU builds per-frame **draw jobs for the slave CPU** in a double-buffered
  queue: write pointer 0x060FFC48 (gbr 0x060FFC00 + 0x48), reset each frame to *(0x0602149C); the
  frame-end job is posted by 0x0600E722. A frame that posts no jobs draws nothing.
- 0x060111C0(n): wait n frames; 0x0600E722: SGL's frame synch (`sgl_frame_synch`: posts the frame-end job and
  polls gbr + 19, set by the V-blank interrupt). 0x06016ED4(src, dst, bytes): copy through SH-2 DMAC channel 0. X006 waits on byte
  0x06048892 in its map streaming (0x06045148).
- Monster map sprite id = 0xC8 + X005 alias(monster id) (X007 0x06054E44; alias table pointer
  X005 0x0604141C). MPD header: S3 24 words, S2 22 (`PORT_S2.md` §6–7).

## Work RAM and other October findings (S3, observed in Beetle states)

- (verified) **Items:** getItem (X002 0x0602BC48) reads X002's own 300 rows of 24 bytes (the game-state reset
  already looks items up, before X001's entry). Item 0 is the empty slot (inventory words 0). The extended-item
  index builder (0x0602C0B4) scans rows 0..299 only. The depot and "deals" counters (X002 0x0602C140 get /
  0x0602C1A0 set: 4-bit packed per id, byte counters for flagged items from index 0x96, 256-byte arrays) reject ids
  above 0x12B; X002's six wrappers (deals add/get/remove 0x0602C220/0x0602C270/0x0602C2C4, storage add/get/remove
  0x0602C2F8/0x0602C32C/0x0602C38C) are their only callers.
- (verified, research) **Titan** (S1 battle 28): S1's barrier is record +0x9A = 3 (invulnerable), raised
  after the left arm breaks (S1 X013 0x0608256C after each hit: right arm when HP passes 5000, left at
  4000; X014 0x0608B894 sets +0x9A); the US Orb code skips Titan. S3's X013 has no Titan code: it calls an empty function (0x06082584) from
  the same three places (literals 0x06083448, 0x060847EC, 0x06085450); its generic barrier is +0x9A's
  low nibble (7 = no damage) and its Orb (spell 0x2C, 0x0608423C) clears it on any target. The thresholds in detail: "S1's battle engine against S3's".
- (verified) **Shops** (X023): the shop table is 41 pointers to 0-ended u32 item lists (index = shop
  id % 100, + 20 above 99), read through one literal (S3 0x0607AF70 -> 0x0607D718; S1 0x0607AC5C ->
  0x0607DA2C; S2 0x0607ADC0 -> 0x0607D4C4). Ported scenes call X023 with their scenario's shop ids,
  whose S3 lists differ (24 of S1's 25 used ids, all of S2's). (Beetle, 19 Oct 2026) A compiled scene runs a shop
  as S3's rooms do (SCENE_API.md, X023): after X023 loads, pointing 0x0607AF70 at a copy of the 41
  pointers with one entry replaced gave an item shop of the scene's own four items; the 45 lines from the
  greeting and the 9 labels can be copies in the scene's own bank (Beerin's, X5BEERIN), with its own greeting.
- (verified) **Item ids across scenarios:** S1's and S2's item tables (S1 X002 0x0602B328, S2
  0x0602CE9C; 256 rows of 24 bytes; names 0x34A / 0x4FB + id, descriptions 0x216 / 0x3BE + id) match
  S3's by name and data at the same id except S1's Gladius, Dark Rapier, Pulsar Shot, Negate Cane,
  Spark Blade, the bound Elbesem Orb (S3's 0xEF Orb plus flag 0x08) and both scenarios' six ruin maps
  (rows equal, names and ruins differ). S1's engine read 8-bit item ids; its scene code loads them as
  16-bit pool words, so ids above 0xFF work there.
- (verified, 14 Oct 2026) **Map ruins are fights inside the story battles.** Each chapter's Ruin
  Map opens a ruins front in one story battle: S1 105/107/114/117/122/127, S2 203/209/214/217/224/227,
  S3 303/306/312/316/319/323 (maps 0xE9-0xEE in that order). The ruins are placement table 4 (thieves,
  guards, barrels; BATTLE_TABLES.md 3), deployed when the force carries the map (S3 306's start stub:
  flag 0x305). A unit ending its action on an entrance region tile (S3/S2: attribute 0x060B8000[z*64+x]
  type 6) is moved to the other front by X012 0x0607012C, and the stub sets 0x22D, so rounds alternate
  (S3 306's advisor: "thieves are after the treasure"). S2 203: on the main front, flag 0x301 (the
  map search) makes its stub open tile (31,41) as region 0x6A and set 0x22D/0x27E; 0x814 closes it;
  inside the ruins (19,15)/(20,15) are 0x6A exits. S1 105: flag 0x40D opens tile (24,33) as region
  0x1A (type 1 in S1's check; 0x40C closes it: 0x3B) and its after-action only moves a unit in once
  0x22D is set (the search cutscene sets it). Flags 0x300-0x37F are location flags, cleared when a
  battle loads. Headless (unified45): S3 306 behaves as on the b10 image (the thief waits two ruins
  rounds, then heads off; gone by round 9); S2 203 and S1 105 open their ruins fronts and the thieves
  act (S2's moves once and stays; S1's barely moves), not compared with the original discs yet.
  Chests in battles are an examine cell of the map (event grid type 3, id n) plus a talk-table entry
  0x0013000n, drawn as a model on that cell (corrected 18 Oct 2026: "Chests, barrels and map painting").
  Chests (talk-table treasure) and barrel/thief held items of all 18 match the source discs by name
  after the port. Unit positions are tile << 8 (+0x7C x, +0x7E z).
- (verified, 13 Oct 2026) **Ruins, per scenario.** Each scenario has six Ruin Maps (items 0xE9-0xEE,
  one per chapter; S1's and S2's are renumbered by the port). A map opens its ruins on a story
  battle's field while the force carries it (S1 105, 107, 114, 117, 122, 127; S2 202/203, 209, 214, 217,
  224, 227: a local "does the force carry item r4" over X002 20/11, then a reveal that sets a flag).
  The field scenes named after the ruins have no battle id and no warps (their scripts leave): S1 rows 161-166 (X1SHIEF1-5, X1ZOKU00: Dwarf Hill, Blue, Highlands, Lookover x2, Catacomb),
  S3 rows 157-162 (X1JASN00 for Destonia and Foothill, whose own X1ZEEE / X1ZOKU are not in the table;
  X1DEKA Dormant, X1TM_OC Baersol, X1YAMIDA Darkness, X1TROCCO Mine). The ruins **battles** are
  multi-floor dungeons: S3's Ruins of the Wise L1-L10 (X1BTL330-339, ids 0x6E-0x77, rows 33-42; each
  floor's warp exit 1 leads to the next floor, exit 2 back out to scene 119), S2's Ruins 1st-7th
  floor, Bottom floor and two unnamed (X1BTL230 ids 0x46-0x4C as battles 70-76 with S2's monster swaps,
  X1BTL237 ids 0x4D-0x4F; bank rows 36-45; X1LVD_A/B are their fields), and S1's Ancient Shrine 1-4
  (X1BTL130-133, ids 0x1E-0x21, rows 152-155; X1SHIEF1-4 rows 156-159 are their fields). Only S3's
  floors give per-stage rewards to a receiver (0x0605E404/5A0/73C); S2's Bottom
  floor deposits item 0xF5 in storage when nobody carries it; S1's shrine gives none.
- (verified 16 Nov 2026, both engines in Beetle) **S2's Ruins floors 70-76 (X1BTL230):** S2's X012 0x06075354 (a
  monster record's init, unit > 127) takes, while the battle id is 71-76 (`id - 71 <= 5`, unsigned), monster 23 from
  the byte table 0x0607BA11 + id and 19 from 0x0607BA19 + id (the JP and translated discs' X012 are the same file):
  71 48 / 22, 72 17 / 151, 73 45 / 17, 74 104 / 29, 75 44 / 114, 76 18 / 30 (Succubus / Skeleton, Hell Hound / Scissor
  Crab, Harpy / Hell Hound, Queen Worm / Hydra, Wyvern / Blood Born, Cerberus / Minotaur; 70 keeps Zombie / Scaven).
  X1BTL230's table 2 has one 23 (unit 0x80) and twelve 19 (0x81-0x8C); the file makes no other monster by id and has
  no extra sets. Its own code (library 0x060608E8, in all seven files) then puts units 0x81-0x84 on table 2's field and
  raises the level of units 0x80-0x8C by the battle id - 66 (+4 on floor 70 ... +10 on 76) with a recompute (X002
  unit_recalc; max HP stays the row's). S3's engine has no such swap (S2_BATTLE_RULES.md case A): Definitive S2 gets
  it from the port's per-floor copies of the file (section 5 there).
- (code and data, 16 Nov 2026, the HQ Bestiary's S1 lists) **S1 makes its monsters from the placement tables only.**
  S1's X012 monster init (0x060750B8, 128 bytes, S3's 0x0607534C) zero-fills the record and copies the stats row of the
  id it is given: no swap by battle id (S2's 0x06075354 has one). No S1 scene writes a unit's monster id (+0x78): the
  scene C's writes there are a character's class +/- 0x20 in the shop and promotion previews (lib_scnpipe_s1, x1my_rm,
  x1my_rm2, x1rinoin), its `x012_monster(...)` calls are export 43 (a geometry test), `x007_unit_obj_replace` takes
  units off the field, and its five `MON_LEGACY` sites only compare. S1 has no extra monster sets (no ENEMYS.CHP, no
  header slot 42). Against the tables of its 35 battle files with a battle id in the scene table (36 ids; tables 1 and
  4, every slot, reinforcements included), 35
  of S1's 142 monster rows are placed by none: 0x00 and 0x8D (empty rows), the 28 level-0 rows of HP 20 (placeholder
  stats under class names: Gladiator, Pegasus Knight ... Blue), Saraband Guard 0x01, Masked Monk 0x51, Masked Monk
  0x52 (only in X1BTL99, a copy of X1BTL103 no scene row loads), 0x5B (the guest marker's id) and Aspia Soldier 0x73.
  Level 0 and placed: Bat 0x25, Saraband Knight 0x44 (battle 103's six knights with Commander 0x5D: table 1 group 1,
  arrival kind 4; the file's code handles units 0x87-0x8D), Masked Monk 0x50 and 0x57, and the barrels 0x5F.
- (verified 16 Nov 2026, S2 disc in Beetle; S2_BATTLE_RULES.md sections 7-8) **S2's battles 68, 69 and 77 on S2's own
  engine.** *68 (X1BTL228, front mode 2, tables 2 and 4):* table 2 holds 12 character cells and four spawn-point monsters
  0x80-0x83 (slot +13 = 0x84: kind 4, bit 7); table 4 eight placed character cells, four unplaced, 21 monsters. X012's
  deploy gives table 4 the benched members of the first table's force (the scene benches 29: nibble 0xA), the scene's
  hook 27 (0x06061BE8) puts the force-list-mode-2 members (benched of +0x102) on table 4's cells, 29 first, and sets
  0x80-0x83's record +6 to 0xFF. Its hook 22 (0x06061B10) answers 1 for a fallen 0x80-0x83 in rounds 1-14; hook 31
  (0x06061CD0, at each reinforcement call's start, while +0x101 = 2) writes the round into +6 of a fallen one whose +6 is
  0xFF; X012 then brings it back the round after (+6 not this round; +6 := 0xFF), with no countdown, near (37, 24) or,
  after round 9, (37, 4 x round - 16): seen on the disc as rounds 2-10 around (36-38, 23-25), 11 (36-37, 27-28), 12
  (36-37, 31-32), 13 (37, 35). The round counter (+0x11F) counts on the force's own front only, as in S3. *77 (X1BTL237):*
  0x81-0x84 are kind 1 (slot +18 = 1); hook 27 (0x06060F44) sets their +6 to 0xFF and raises 0x80-0x84 by 10 levels, hook
  31 (0x06060FB4) clears 0x81-0x83's return count (+0x47) and marks the fallen as in 68; they come back every round
  after they fall, not once. *Losing:* S2's X007 loses a battle when the leader (+0x100) falls (0x0605A650 before each
  turn, 0x0605AE52 after each action); S3's also when character 31 falls (before each turn) or 0, 20, 31 or 7 (after
  each action). *69 (X1BTL229, front mode 7, table 2 only):* S1's characters fight Medion's force as enemies. The scene
  (0x06061850) lists force 1's benched characters 0-19 (nibble 9) into flag bytes 0x51+ (count 0x50): 19 first, then 9
  (flag 0x972), then the others but 1, eight at most; 19 takes table 2's guest entry (code 91, (37, 51), side 1); hook 27
  (0x06061668) puts each later one on stand-in 0x84 + k's cell with its AI word, side, front and on-field byte (AI-led,
  +0x96 = 1), takes the stand-in off and links it (stand-in +8 = the character); stand-ins left unlinked fight as the
  monsters they are. X012 looks a character up as its stand-in (0x060760E0) for its slot and table, X013's snapshot
  lists the guests after the force (slots 14+), X007 loads force 1's benched sets (mode 7). The user's S2 states (from
  battle 41 on) have S1's 0, 1, 2, 3, 5, 8, 9, 10 and 18 in force 1 active and 19 benched, so battle 69 fields 19 and
  seven stand-in monsters. S2's X007 sprite table (0x0605C6AC, 28-byte rows) has rows for 1-6 and 8-39 only: with S1's
  character 0 among the benched (a synthetic state) S2's own engine stops with an address error in X005 (0x0603CA22)
  during the battle's set-up; S3's table has all 60.
- (code + Beetle, 16 Nov 2026; S2_BATTLE_RULES.md section 8) **Battle 69's guest list through the battle (X1BTL229).**
  The scene's hooks (slot k at 0x0605E000 + 12k): 18 (0x0605E6A4 -> 0x0605E714) makes the list (0x06061850) and swaps
  the guests' weapons (each guest's +0x2C saved in record 0x99 + its place, the scene's weapon for its best weapon skill
  put in: 0x0605E6B8 over +0x62/+0x64, table 0x0606224C); 27 (0x06061628) places it; 19 (0x0606139C) sets the stand-ins'
  AI by round; 8 (0x0605E300) is Eldar's event next to 0x80; the end slots 9, 10 and 11 (win, loss, Egress: 0x0605E4E0,
  0x0605E4FC, 0x0605E528 -> 0x0605E7CC) make the list again and put each saved weapon back by place. S3's `x007_battle`
  runs hook 18 before `x007_sheets_load`, so the list is there when the sheets load. Table 2's guest entry (code 91,
  character 19, slot +48 without 0x100) fields 19 whatever his nibble or HP, and hook 27 starts at the list's second
  entry: S2's list takes 19 first, and when 19 is not in force 1's reserve its first entry is listed (weapon swapped)
  but never placed (seen on the S2 disc, 19 put in force 1's active part: list 2, 3; 2 off the field). 19's sprite is
  there without his set in X007's list (Definitive S2's own data, force 1 empty: registered from a sheet at 0x002E8000).
  The list's bytes (flag bytes 0x50-0x58: flags 0x280-0x2C7) last a battle: X002 clears flags 0x200-0x2FF when a scene
  starts unless flag 0x109 (a resumed battle). On S3's engine S1's characters earn EXP as enemies (`x013_is_character`:
  any id 0-59; seen in Definitive S2's battle 69, S1's 3 ending it with 18 EXP), on S2's not (the player's side only;
  the S2 disc's eight guests end its battle 69 with 0), so a guest's level can change during the battle.
- (verified) **GFS root re-read race:** GFS_LOAD_ROOT (1ST 0x0601A8C8 -> 0x0601AF20) can return -1 without a GFS error
  when called right after another file's read, on some timings: every file past 1300 then waits forever. Retrying
  after a short pause works. **(verified 14 Oct 2026) It can also hang inside GFS for good:** 1ST's CD queue processor
  (0x06011CA0) runs from the VBlank handler and sends CD commands of its own on every pass (buffer
  status through 0x0601A51C / 0x0601B2D0, Get Buffer Size 0x50), unless the queue's lock word
  0x06021548 is set (it returns at once; 1ST's enqueue 0x06012238 sets it over its own GFS open and
  close). One of those commands landing inside the main thread's directory read breaks its command
  handshake: the read stops part way (one PVD sector, or 14-36 of the root's 62 sectors, left in a
  partition) and GFS polls the status (0x0601B9E8) forever. Timing decides (headless, 4 of 240 reset timings);
  closing the queue's open files before the read made it worse (6 of 22: they aren't the cause), holding the lock
  over the read cured it (0 of the same 240). Rule: **main-thread GFS calls outside 1ST's own loader must hold
  0x06021548** ("The file system entered from the frame interrupt" below).

- (verified) Stacks: master main stack just below 0x06100000 (frame waits at about 0x060FFAE0);
  slave stack top about 0x06002000 (idle at 0x06001DE8). SGL work area at 0x060FFC00 (GBR): matrix
  stack pointer +0x1C, depth +0x20, draw-job queue write pointer +0x48 (each frame from
  *(0x0602149C) = 0x060EE228). Matrix stack base 0x060F9DA8 (1ST variable 0x060214A8; S3 allows 40
  levels, S1 20). X005 object pool from 0x060FA000. The space just below the matrix stack is not free: the
  draw-job queue grows into it (corrected 17 Nov 2026, "The draw-job queue overflows in a battle cutscene").
  The stack also runs past its top into X005's pool in the original game: only 12 matrices fit below
  0x060FA000, and depth 13-14 is reached during X014's model drawing and in an X003 menu, writing
  0x060FA004-0x060FA044 (X005 object 0). Measured by PC Native, 2 Dec 2026 (SF3PC `docs/PC_NATIVE.md` 24.6).
- (verified) SGL's buffer table in 1ST (0x06021480): 0x060FFC00 work area (GBR), 0x06001E00 slave
  stack, 0x060CC000, 0x060D0698 z-sort bucket heads (0x800 bytes; current pointer GBR+0x38),
  0x060D0E98 polygon records (36 bytes each, linked to the previous record of the same bucket; the
  slave's write pointer is kept in GBR+0x34 between jobs and in r11 during one), 0x060EB628
  transformed vertices (+0x10 used), 0x060ED628, 0x060EE228 draw-job queue, 0x25A78000 (VDP1
  VRAM), 0x060FA000 object pool, 0x060F9DA8 matrix stack. The polygon records ARE bounded (corrected 30 Nov 2026,
  request 47; the earlier note "Nothing bounds the polygon records" was wrong): the size word at 0x06010158 sets the room.
  `sgl_screen_init` (`decomp/s3/1st_sgl5.c:821-823`) reads it and sets GBR+48, the record write limit, to the record base
  (0x06021490) - 36 + size/2; the frame flip (`1st_sgl4.c:381-386`) xors GBR+64 with size/2 and sets GBR+48 = base + (GBR+64 +
  size/2) - 36, so the two halves of the record area are size/2 apart. The count caps are 16-bit values in the same screen set-up
  (`1st_sgl5.c:832-834`): 0x06010150 (points) goes to the low half and 0x06010152 (polygons) to the high half of GBR+136
  (big-endian, so `SGL_G16(136)` is the polygon cap). `SGL_RESERVE` (`1st_sgl2.c:594`, 806) compares the running polygon count
  (high half of GBR+116) against the high half and `sgl_cmd_queue_obj` (`1st_sgl5.c:1059-1065`) tests an object's point count
  (obj[1], 512 on the Saturn) against the low half and its polygon count (obj[3]) added to the running count against the high
  half: an object past either cap is dropped, not drawn, so a bad count in a job is refused rather than run past 0x060EB628.
  Both caps pack into one word, so a PC maximum is 65,535 each. The slave's own GBR+136 is a different counter
  (`1st_sgl7.c:38, 611`: polygons dropped as facing away) *(unproven: that the slave's work area is a separate block)*.
- (verified) Draw-job queue records: {0x30, function, argument} = call (e.g. X006 0x06044E38);
  {0x14, 5 words copied from the model's PDATA, 12-word matrix} = polygon model, done on the slave
  by 1ST 0x06015EEC (per polygon: 3 normal rows by mac.l, a 9-way jump table at 0x06016270 by the
  attribute's sort mode, `dt` on the count at sp+16 of the slave stack). Beetle save states hold
  both CPUs' registers (sections SH2-M / SH2-S, variables R and PC) and VDP1's state, which is how
  the S1 runaway was traced.
- (verified) Interrupt vectors at 0x06000000 (VBR); the V-blank handler entries point at SGL stubs
  around 0x06000840.
- (code) **Portrait files.** Dialogue: X022's face table (file 0x65B0, 300 x {file id, offset,
  size}; face c + 60 x tier for characters). 64x64 status / HQ / encyclopedia portraits: FACE64A/B/C
  (characters 0-19 / 20-39 / 40-59, 0x2000-byte slots; FACE64D = A, B and C back to back; FACE64M = NPC
  portraits, parameter 0x80|n), file by `c / 20` (X017 0x0608D60C), slot from a table [file][character]
  [tier] of offsets (X017 0x0608D8C8; copies in X008 and X025). S3's Jane (59) final promotion points at
  FACE64C slot 2 (another character's); the PD adds slots 62 / 182 for it. FACE32A-D (menu faces) and
  KAO files: FACE32 files carry their own offset table at the top. The PD's portrait files drop into S3
  (`tools/fixes`).
- (code) **Story outcomes across scenarios**: S1, S2, S3 and the PD use one id space for the
  outcomes they pass on (S2 reads S1's flags 0x405-0x52D under the same ids, S3 S1's and S2's, the PD
  S3's 0xCF0/0xCF1). S3's new game (X1DREAM, rows 1, 2, 163) imports them from a save or asks yes/no
  questions (X5DREAM 0x970-0x98F) that set them and join characters (X002 0x0602A114). List and owners:
  `CAMPAIGN.md`, Shared story outcomes. **The questions are debug-mode only** (verified 14 Oct 2026,
  X1DREAM 0x0605F37C): after the name entry X1DREAM asks 0x96E ("remind me what happened in your
  previous adventures?") only while byte 0x06023A1E (debug mode) is set; otherwise it goes straight
  to the farewell. X1DREAM 0x0605E3D8 turns debug mode on in Gabriel's room from a button code (pad
  word 0x060214BA = 0x150; sets 0x06023AC2 too and plays effect 0x246). (code, 11 Nov 2026) X1DREAM only starts
  that check (task 0x0605E3D8, x1dream.c) while 0x06023A10 is set, which X032's file list sets when it finds the
  "Secret File" (SFORCE39_01, version 0xF390, "OVER MILLION" at +0x1AC); X032 export 12 writes that file, called
  from X003's debug menu (entry 3). The same flag makes the
  battle load play effect 0x200 once per unit placed and the CD queue print its state (1ST
  0x06011D24), so a disc with debug mode forced on beeps while battles load. Just before the
  question X1DREAM calls **X033 slot 6** (0x06078048 -> 0x06078354): unless flag 0x160 is set, it
  joins the S1 starters (and, unless 0x161, the S2 ones) and sets the no-import defaults: S1's
  outcomes (set 0x412, 0x420, 0x423-0x427, 0x42A, 0x45E, 0x463, 0x46F, 0x489, 0x52D; clear 0x405,
  0x421, 0x422, 0x46D, 0x518) and S2's (0x81B clear, 0x831 and 0x88A-0x88E set, ...); it always
  returns 0x102 in r0. S2's X033 slot 6 sets the same S1 defaults (not 0x45E, 0x52D); the PD's is
  S3's. The questionnaire's effects (0x0605F3AE-0x0605F9C8; S1 part up to 0x0605F741, then
  +0x102 = 2 for the S2 part): `NEW_GAME.md`, `campaign.json` Medion's quiz.
- (verified 14 Oct 2026) **Voice clips:** X039 slot 0 (0x060C0100: r4 file id, r5 sector offset into
  it) streams a PCM clip; slot 2 (0x060C0350) waits for its end, frame by frame while byte 0x06024600
  (the CD is streaming; 1ST's CD queue stands aside meanwhile) is set. S1 scenes X1MARO_H, X1OBHONJ,
  X1RINJIN, X1STRI_H and X1S_RM02 (the egg in a Saraband house: one of 9 clips at random, sectors
  0x57B-0x5FD) play S1's VOICE.DAT (S1 file 0x145, 4.8 MB, same header layout as S3's). S3 X1DORA
  plays S3's VOICE.DAT (0x1BF); S2 none. A ported S1 scene passing S1's id streams S3's file 0x145
  (KAO088.DAT, 6 KB) and waits for good: a port must map the id.
- (code) S3 battle 12 (X1BTL312) keeps its own flags: 0xC47/0xC48 Edmund (unit 0x8E) fled / fell, 0xC49
  the escape (after-action: a unit at the exit with item 0xEB, the Mountain Map, in the active force),
  0xC4A the escape shown; before-turn (0x0605E294) plays "The army escapes the ruins" (0x9BB).
- (code) 0x060214D1: set by X032 when it finds a cleared save; X018 (options) offers the difficulty
  options and the sound test only while it is set. 0x060214D0: X001's debug boot sets it.
- (code) **X032's save slots.** The list (0x06088544) reads every save through the BUP read
  wrapper (0x06088E6C -> 0x0608E00C, buffer *0x06097C54) and keeps up to 80 records of 76 bytes from
  0x06099CE0: +0 the file name (11 bytes, copied from the BUP directory entry, 0x06096BBC + n),
  +28..+32 the date, +34 COMPLETE, +35 broken, +70 class, +71 level, +72 scene (u16), +74 save type.
  0x0608B948 (called from 0x0608A9AA, pool 0x0608AB28) draws the slot the menu points at (r4 the
  record table, r5 the window, slot index byte 0x0609F9F4) by type: 0xF310 / 0xF321 (S1/S2 import
  files) class, "Lv", level, "Scenario" (message 0x2D) and the strings "1" / "2" (0x0608B930,
  0x0608B934), no place; 0xF331 the same plus message 0x20A + scene right-aligned at x 0xC4 (width
  0x0603695C) and "3" (0x0608B938); 0xF390 "Secret File". Draw calls: 0x060368D8 message (r4 id, r5
  window, r6 x, r7 y), 0x060368C0 ASCII string, 0x060368E4 number. The place base and the "3" are
  literals (0x0608BB88, 0x0608BB90) read at the call. Each disc keeps its place names in the shared
  part of every text bank at its own base: S1 0x593, S2 0x1E5, S3 0x20A, PD 0x20B (+ scene). The
  engine writes every save with S3's type, so saves of S1 or S2 played on S3's engine show S3 places and
  "Scenario 3" unless the two literals are pointed at the scenario's place names and "1" / "2" / "PD".
- (code + data, 15 Oct 2026, agent read) **Doors, exits and arrival points.** A map's event
  grid is MPD chunk 5 (word-LZSS), unpacked by X006 0x060442E0 to 0x060B2000; its 64 x 64 byte grid at
  0x060B8000 (cell = position / 32, index z * 64 + x, byte = type << 4 | id, ids 1-15). X008
  0x060552F0 reads the player's cell: type 1 -> field state +4 (an exit), 2 -> +0 (a step-on event),
  5 -> X002 slot 70 prefetch_exit(id); types 3 and 8-11 are examined with A (X008 0x06055940). Region
  -> exit: X008 0x06056E58 takes the first talk entry whose key has type 1 (low nibble of the high
  half) and low byte = the id, if its condition holds (0xFFFF always, n while flag n is clear, n |
  0x1000 while set); key high half 0x0101 also plays door sound 0x20C, bit 0x800 adds a facing check;
  with no entry the id is the exit. Exit -> destination: the warp table at X1 header slot 2 (+0x18),
  resolved by X002 0x0602C6F8: words entry << 27 | guard flag << 15 (bits 15-26; 0x7FF none, corrected 19 Nov 2026
  from `x002_warp`) | exit << 9 | scene;
  a word with only the scene bits starts that scene's section, 0x1FF ends; exit 63 matches any; an
  unknown exit takes the section's first destination with entry 0; **no section for the current scene
  -> 999 and the player stays**. Arrival points: X1 header slot 4 (+0x30), 16-byte records {id, flag
  (-1 none, else must be set), x, y, z, angle, cam, cam2}, -1 ends; an unknown id takes the first;
  X008 0x06055A74 writes game state +0x1C/+0x20/+0x24 = position << 16, +0x28 angle, +0x116 angle +
  cam, +0x114 cam2. **The HQs:** all 13 town HQs (scenes 53, 59, 64, 69, 81, 88, 92, 98, 106, 107,
  116-118) are one scene on S3HONJ.MPD with two rooms: the main room's door (cell (25,32), region 2,
  exit 2) goes to entry 10 (the monster room, (336,144)), the monster room's door ((11,4), exit 10) to
  entry 2 ((848,1040)); X1ASPI_H's start event places the stored dragons there for entry 10 (table
  0x06062144). The flagships are two scenes: 44 exit 14 <-> 46 exit 10, 110 exit 14 <-> 111 exit 10.
  S2's Saraband Prison (battle 21's map S_ROYA.MPD, field scene 157 X1S_ROYA) has two exit cells,
  door 1 (28,31) and door 2 (36,43), with arrival points 1 (880,1008) and 2 (1200,1392) beside them.
  SF3Sync's prison room: `scenes/hq_prison`.
- (code + Beetle, 17 Oct 2026) **Characters standing in a field room** (actor code 0-59) need their
  field sprite set loaded first. X022 slot 4 `load_char_sprites(list, dest)` (0x06071D78): list = {s16
  character, s16 variant} pairs ending -1; each character's row of X022's table 0x06075EE0 (60 x 28
  bytes: u16 character, u16 file id = CBFnn.CHP, then 6 x {u16 sector, u16 size / 16}: tier 0-2 x
  variant 0 / 1, the tier from X002 slot 37) is read (1ST 0x06012238, callback 0x06071D14) to dest
  onwards; dest 0x2D0000 must end by 0x2FFFFF, any other by 0x28FFFF (else a debug message and
  nothing). Variant 1 is the full set (Synbios 0xDC20-0x14330 bytes by tier), 0 a small one
  (0x39A0-0x4150). The room's own sheet (row CHR) loads at 0x210000 (X1A_RM01's ends 0x2432A0,
  X1BEERIN's 0x28E0C8). S3's X1DST_C loads four characters at 0x25D000 (its sheet's end), waits
  (1ST 0x060120D8) and adds them with X022 slot 9 actors_add. A character in a scene's header actor
  table without its set loaded **stalls the scene load** (black screen, CPU idling in the frame loop;
  checked with Synbios in X1A_RM01). Rooms whose header tables list characters (X1BEERIN 58, X1RYUTA
  40/56, X1DLMANT 57/52, X1LEMIN1 39) carry their sprites in the room's own sheet.
- (data, 17 Oct 2026) **Status portraits** (FACE64A/B/C, 0x2000-byte slots of 64 x 64 RGB555): three
  "not yet" placeholder slots, then three tiers a character for the file's 20 characters (X017's table
  0x0608D8C8 lists file A's offsets: 4 x u32 a character, the fourth -1); FACE64C has one slot fewer
  (Jane's last tier). Names in S3's dialogue banks are at string 0x13A + character (0x137-0x139 are
  control strings), not 0x137 as in S1's banks.
- (data, 17 Oct 2026) **KAO dialogue portraits**: X022's face table (0x060765B0, 300 x {u32 file, u32
  offset, u32 size}; S3 characters c: KAO0cc at offset 0x1800 x tier, NPC faces 180+ one block each,
  no file for 263-279 and 293-296). A block (0x1800 bytes for animated faces, 0x1000 for still ones
  such as Piper's masked monk, face 221) is one word-LZSS stream from its first byte (tools/port/wlzss.py;
  animated blocks happen to start with a 0 control word, so their header reads as raw words): decoded,
  17 header words (width 0x40, height 0x40; animated faces: offsets of the eye frames, markers 0xFFFB /
  0xFFFC / 0xFFF9, the mouth frames and the end, counted from the image's start, then the eye and mouth
  rects (KAO060 32 x 8 and 32 x 18, KAO007 32 x 12 and 24 x 10) and two packed byte pairs (the frames'
  positions); still faces: zeros), 256 RGB555 colours, the 64 x 64 8-bit image, then the frames and one
  more mouth-sized block. Every face with a file decodes this way (279 of 300; the scene editor's
  `/face/<n>.png`). X002's NPC face table (0x0602D3B0, {s16 key, u16 face, u16 face}) is keyed by the
  room sprite's code (X1A_RM01's 0xC3 -> face 282): 43 of the 176 sprite codes S3's rooms place have
  a face.
- (Beetle, 19 Oct 2026) **Sprite modes (X022 41).** Modes 1 and 2 drew the veteran visibly lighter and mode 0 put
  him back. The call rewrites the sprite's draw word +4 to 0x428 / 0x42C / 0x42A,
  which as VDP1 colour-calculation bits reads replace / gouraud / half-luminance (+28: -1 / 0x1798, likely the
  gouraud table). S3 sets mode 1 on actors around white flashes (X1BORO) and 0 after.
  (Beetle, 19 Oct 2026) Writing 0x42B (VDP1 half-transparency) to the same word in a room drew the actor as
  before: the room's floor is a VDP2 picture, and VDP1 half-transparency blends only with what
  VDP1 drew there, so a see-through sprite would need VDP2's sprite colour calculation instead.
- (Beetle, 19 Oct 2026) **Faces by number need loading.** X022 101 (portrait_open_face) opened face 0x118 (Beerin's
  smith) without X022 100 (face_load) first, then X027 started and RAM from the game state up was overwritten (gold,
  scene number, records: one 8-byte pattern); with face_load first the forge ran. Force members' faces open without it.
- (Beetle, 19 Oct 2026) **The camera rig; camera timing.** X022 61/62/63 (camrig_start / bind / stop) with two
  X005 markers (obj_create(0x10C7, ...): sprite 0xC7 makes kind 4, no sprite; +0x5D = 0 so moves count height):
  camrig_bind(eye, target, 1) started them at the camera's eye and target; the view then aimed from the eye at the
  target (the eye's y read 20 units above what was set: the rig adds 0x140000), binding an actor's object as the
  target followed it. After camrig_stop the view block (pitch, yaw, distance) kept the rig's last values until put
  back. obj_move_frames, camera_rotate and camera_yaw_to count object / task ticks, 30 a second: "over 60" took 120
  frames. camrig_start **clears** the two object pointers (0x060776B0 eye, 0x06077694 target) before
  starting its task, so bind must come after start (X1BTL301's order); bind then start leaves the rig idle until
  the next bind. With start then bind the rig worked in a battle event too (test_aibattle: markers from
  obj_create, 12-16 of the 80 objects in use in battle); X1BTL301's own intro, run first, flies its camera before.
- (Beetle, 19 Oct 2026) **Idle scripts for room people.** Every room person's script in S3 sets field 30 = 1 first
  (X1A_RM01 0x0606192C: SET 30 1, END is the plain idle; its wanderer: SET 15 1.0, SET 16 0.5, ANIM 2, WANDER
  16.0 16.0 96.0, WAIT_MOVE, LOOP forever). Without field 30 a script placed in the actor table ran about a
  hundred times slower (a look-around turned 0x400 in 200 frames). WANDER's operands are fixed point (base step,
  random step, radius in map units). With field 30 = 1, scene actors with a still / wander / look / pace script
  moved as S3's do, during a cutscene and after. A script run on an actor replaces its own (X005 slot 5 sets one).
- (Beetle, 19 Oct 2026) **Arcs and exact landings.** Adding to y while x and z change (op 22 on fields 5, 6, 7 in
  one step) doesn't hold: the veteran sank 53 units under the floor. Straight MOVETOs through points of a
  parabola with field 26 = 0 (height counted) and field 29 = 1 (+0x60: no easing) make a leap, but the last
  unsmoothed move and a fast vertical move overshoot by about one step (8 units); a SETPOS (op 2) to the exact
  point after the last WAIT_MOVE fixes it: two leaps of 2 cells rose about 1.4 cells and landed at y 0.
- (Beetle, 19 Oct 2026) **Enemy patrols.** Orders [path, 1A, 1] / [reverse path, 0A, 1] (two table paths): 0x82 walked
  a path point a turn (30,32 -> 33,30 -> 35,28), switched to orders 1 at the end and started back; unit +0x75 (the AI
  word's third byte) is the path step. A region trigger to a mode without an order set it to 15 (attack) when a hero
  entered the box (unit +0x76 low nibble = the region hits).
- (Beetle, 19 Oct 2026) **Statuses from battle events.** Writing record +0x9E = 3 (sleep) and +0xA3 = 1 (poison) at
  battle start: the monster (0x85, agility 99) didn't move or lose HP through frame 8000, where without sleep it
  moved to attack by frame ~5900; the sleep count stayed 3 (poison and the countdowns tick after a unit's own turn,
  which sleep skips). Cure clears +0x9B..+0xA4 and +0xA6..+0xA9 as X012 export 71.
- (Beetle, 19 Oct 2026) **A monster on the force's side.** Slot +17 side 0 on a monster:
  it deployed with +0x96 = 1 (AI-controlled) and +0x97 = 0, stepped beside an enemy and brought it from 2 HP to
  -19 (test_aibattle 0x83 against 0x84).
- (Beetle, 19 Oct 2026) **Rounds and HP from battle events.** Game state +0x11F reads 0 while the force deploys,
  1 in the first round, then 2, 3 (test_aibattle: rounds began at frames 2580, 6305, 10545). Writing a unit's
  record +0x82 from `on battle start` (38 -> 7) and from `after each action` (5 -> 38, max HP at record +0x10)
  held: the AI and the next hits used the new values.
- (Beetle, 19 Oct 2026) **Reinforcements in compiled battles.** A reserve slot (group 2) deploys with +0x98 = 0x83
  (table 3 | 0x80) and +0x99 = 1. An event that set +0x98 to 3 (and +0xA5 = 1) after
  0x85 fell brought it in: the unit then took turns from its slot cell (25,34), moved and fought until it fell (scenes/test_aibattle,
  AI vs AI). X012 export 25 (S3's way, X1BTL303) needs the table's spawn points (+0x08 count, +0xEFA), and 301 has
  none. Whether X007 export 16's grow-in shows on a unit that had no map object yet wasn't checked frame by frame.
- (code + Beetle, 19 Oct 2026) **Enemy AI orders.** Decoded from X012 (Ghidra export of all 710 functions to
  Work/decomp_ai; scratch aic.py names the indirect calls): mode, orders [target, p1, p2], triggers, see
  docs/BATTLE_TABLES.md "AI orders". In Beetle (scenes/test_aibattle on 301, both sides on AI, 3 runs): units
  holding their place (F0) stayed; F0 1 stepped two cells out to hit a hero; a march (FA) to a point 7 cells
  off and an F0 order to a point in the water didn't move their units; 301's header slot 19 hook drove 0x80,
  0x83 (mode 1 once 0x81 or 0x82 fell) and 0x84 (waits while flag 0x11F is clear), which is why all three
  runs looked alike for those. The AI word is unit +0x74 (u32): bits 0-3 mode, 8-11 region hits, 24-31 0xFF
  at deployment; the record field helper X012 0x0607AE34(unit, k) = record + 0x80 + k.
- (Beetle, 19 Oct 2026) **Object scripts for paths, gestures and height.** Object scripts (X005's VM, X022 30
  actor_run_script) tick 30 times a second: a WAIT 1 + LOOP step is two frames. A path script (ANIM 2, MOVETO x,y,z
  + WAIT_MOVE per point at the actor's own height, ANIM 1, END) follows its points with rounded corners and ends
  within about 0.2 cells of the last one (the eased move target, field +0x60 = 0). Height: positive y is down. Field
  26 (+0x5D, 3 for actors) set to 0 makes a move count height (S3's own climbs: SET 26 0, MOVETO, WAIT_MOVE, SET 26
  3); MOVETO(x, y - 64, z) then raised the veteran two cells and he stayed there through a wait, a later
  MOVETO(x, y, z) brought him down. Adding to y with field 26 at 3 drifts: ADD steps moved him, and after a drop
  he sank 240 units under the floor. Turning (ADD field 3, the u16 angle), scale (ADD fields 9-11) and SET 26 work
  as S3's scripts use them. A script run on the leader (looks around) takes the player's control script away, and
  cutscene_end gives it back (the player walked afterwards). The field's actor table: 0x0605C5B0 + 4 x id (X008
  slot 5).
- (Beetle, 19 Oct 2026) **Screen colour, sprite tints, items to a person, camera speed.** Fades go through 1ST
  0x060140D0 (fade_start: target r, g, b; 999 in a channel = the base colour at 0x0602194C). Fade in
  (0x06014260) fades to (999, 999, 999), so a room set to a base colour fades in to it; X022 72 sets the base,
  x022_begin (every cutscene_begin) and a 1ST init (0x06010B4C) put it back to (0, 0, 0). The SDK's
  screen_tint sets the base and fades to it with X022 70 (fade_color_ex(mask, frames, r, g, b)): dusk (64, 32, 0)
  as the first step of a start event faded the room in to dusk; night (-64, -64, 32) came back after fade out
  and fade in, and stayed after the event ended. The fade wait (1ST 0x06014090) gives up after 300 frames.
  X022 47 actor_tint(a, 0) **adds** an actor to the 32-entry gouraud table that X022 46 sets up (actor ids at
  0x06077540) and actor_tint(a, 1, c0, c1, c2, c3) sets its corner colours (RGB555, 16 a channel = as it is):
  0x2108 dark, 0x001E red, 0x7C10 purple showed on the veteran; X022 48 takes every tint off. X022 14
  give_item_to(item, msg, chr) shows a scene's own message with {unit} (0x12) = chr and {item} (0x14) set,
  then the jingle, and closes the window itself when the message ends with code 0x1E. A message ending with
  0x02 waits for a button even in X003 14 msg_window (the game's window-only messages end with 0x1E or 0x06).
  X022 51 camera_set_speed(2.0, 1.0) moved a camera_move glide about 1 map unit a frame, (16.0, 8.0) about 7.
- (Beetle and code, 10 Nov 2026; the battle editor's extras, `scenes/sdk/battle_extras.c`, BATTLE_EDITOR_ORIGINAL.md)
  **A battle's field around its combat scenes, and the screen's colour there.** X007 sets the field up again after
  each combat scene (0x060568B0 `x007_map_return`, 0x060569F8 `x007_map_reset`): X006 export 0, then the battle
  file's header slot 0 again, then X006 export 6 (2) and a fade in (115, 20) to the fade base. So slot 0 runs at the
  battle's start and after every combat scene, each time after X006 has set the map's light table and angles from the
  map again. 1ST's frame jobs (0x06024340, 20 x {fn, state, level}; a job added again with the same function is only
  restarted, 0x06010C64) are all cleared before a combat scene and after it (0x06010BA8, from X007's action code) and at
  every scene change. The fade base (0x0602194C, X022 72) is what a fade to 999 goes to; only X022 export 1 (every
  cutscene_begin) and 1ST's init set it back to (0, 0, 0), so a base left set leaks into the next scene. Seen in the
  fade target over a S2 battle (Beetle): before a combat scene the screen goes to (-64, -64, -64) outright, then fades
  to black (30 frames), and the field fades in again over 20; S2's engine also sets (0, 0, 0) outright twice at each
  unit's turn start. 1ST's fade variables lie the same way on all four discs (target = base - 0x1A, start - 0x20,
  frames - 0x0C, script - 0x08): base S3 0x0602194C, PD 0x0602191C, S2 0x060217C0, S1 0x0601FF74; fade start S3
  0x060140D0, PD 0x060140A4, S2 0x06014128, S1 0x0601471C; jobs S3 0x06024340, PD 0x06024310, S2 0x060241C0, S1
  0x06022980 (adding: S3/PD 0x06010C64, S2 0x06010C68, S1 0x06011268); SGL's sprite put 0x06005544 (S1 0x0600403C)
  and the near depth X003's windows add 0x20000 to: S3 0x06023A18, PD 0x060239E8, S2 0x06023898, S1 0x06022058.
  X006's light table (32 RGB555) and its angles: S3 and PD 0x060488D6 / 0x060488D0, S2 0x06048DF6 / 0x06048DF0, S1
  0x0604A1F0 / 0x0604A0B0; the table tinted and uploaded by export 25 (S2 22, S1 21), the Gouraud colours built
  again by export 11 on all four. A monster's record is cleared by X012 0x0607534C (+0 = 6, +1..+8 0), so its +0x0E
  (padding after a name) is 0 until something writes it; the whole record goes into a battle save. S1's battle
  headers: S1's X007 calls scene stubs 3-10 and X012 25 and 26 where S3's call 4-11, 26 and 27 (PORT_S1.md 6).
  The PD's 1ST has the functions S3's SDK calls directly 0x2C lower past 0x06013000 (fade wait 0x06014064, fade out
  0x06014210, fade in 0x06014234) and its variables at 0x06023xxx 0x30 lower; its X003, X005, X007 and X022 are S3's
  slot for slot. S2's X022 has 92 export slots: S3's 0-25, then 28-37 at 26-35, 39-45 at 36-42, 49-60 at 43-54 and
  70-106 at 55-91 (the port's address table read the other way); S3's 26, 27, 38, 46-48 and 61-69 have none.
- (Beetle, 19 Oct 2026) **Captions, message values, portraits.** X003 14 msg_window(msg, x, y, flags) with
  flag bit 7 clear puts the window's centre at (x, y): (160, 36) top, (160, 188) bottom, (160, 112) centre; bit 0
  waits until the text is typed; the window stays until X003 39 (windows_close_all). X003 22 / 23
  (msg_args_clear / msg_arg_set(value, type)) give a following X022 say its values: a line with codes
  0x10 (leader), 0x11 P (character P - 1), 0x14 (item: type 2) and 0x16 (number: type 5) showed "Julian, take
  this Medical Herb. It cost 50 gold." X022 101 portrait_open_face(char_face(c), 278, 52, 1, 0x80) shows a
  character's portrait at the top right without a message; 102 closes it.
- (Beetle, 19 Oct 2026) **Battle events from compiled scenes.** Header slot 6 (before a unit's turn, r4 = the
  unit) may run a whole cutscene (cutscene begin, camera, messages, end): S3's X1BTL303 does its intro there,
  guarded by flag 0x303. Slot 8 (after every action) runs after each action, including the AI's; a
  nonzero return from 6 or 8 ends the battle with that result (1 won, 2 lost). Slot 9 runs at victory, 10 at
  defeat. X022 is loaded in a battle only between cutscene begin and end (X002 slots 68/69), so an
  after-action event must open its cutscene before any X022 call, waits included. Monster units are numbered
  0x80 up in the order of the deployed tables' monster slots (a removed slot keeps its number; checked against
  the units of test_mixbattle2: slots 1:12-1:25 = units 0x80-0x8D). Flags 0x360-0x37E are unused by every game
  battle (static census of 168 battle outlines); 0x300-0x37F are cleared when a battle loads. X022 slot 96
  (unit_sync_grid) puts a unit's battle cell where its actor stands after a cutscene walk.
- (Beetle, 19 Oct 2026) **Step and examine events.** A talk entry {0x00020000 | id, flag, 0, handler} runs the
  handler (a void function) when the player steps on a cell of event type 2 with that id; {0x00030000 | id, ...}
  when they examine a type-3 cell (the field menu's INSPECT, facing it). The flag works as for doors and talks
  (0xFFFF always, n while clear, n | 0x1000 while set). Id 0 is no event: of the game's handlers (S3, S1, S2)
  type 2 uses ids 1-29 (and 100, 101, 254, 255 from scripts), type 3 ids 1-15, never 0; a compiled scene's
  step event on id 0 never ran (unified editor image), on id 1 it does. Higher key bits are other kinds of the
  same types (0x0302: 211 step entries with a facing in bits 30-31; 0x0013 chests; 0x0033, 0x0053, 0x00D3
  item spots...). Doorways are full of type-5 cells (exit prefetch); a step cell may replace one.
- (Beetle, 18 Oct 2026) **Emote balloons** (X022 95, sprite 0x187, animation = icon & 15): 0 "!" (surprise), 1 a sword, 2 a shield, 3 a flag, 4 a heart, 5 "..." (silence), 6 a light bulb (an idea), 7 "?", 8 a sweat drop, 9 an anger mark, 10 an angry face, 11 a blushing face; 12-15 repeat 0.
- (Beetle, 18 Oct 2026) **The field camera.** Its eye and target are at 0x06023AE0 / 0x06023AD0 (16.16 x, y, z;
  y grows downwards). On the pier of scene 50 (b10 field state): eye 512 units from the target, raised 28.125°
  (the view block's pitch 0xEC00) and looking along (sin yaw, cos yaw) in map x, z: yaw 0 looks north (+z,
  up the editor's map), 90° east, the same angles as actors' facing. A room's start yaw is the arrival point's
  angle + its camera value (record +0x0C) + 0x800: scene 78 entry 1 (angle 0x4000, cam 0) starts at 0x4800,
  entry 2 (0xC000) at 0xC800, as the editor predicts. Field of view: the target (20 units above the leader's
  feet) is the screen's centre and the feet's shadow 16.75 px below it on a 330 x 224 frame, so the focal length
  is about 495 px: about 37° across and 25.5° high (some 11 cells wide at the target). X022 58 (yaw to), 56
  (pitch), 55 + 69 (a timed move of the camera object after 53 stops the follow script), the view block's
  distance (+4) eased each frame, and X005 36 (shake) all work from compiled scenes.
- (data, 18 Oct 2026) **Status portraits and dialogue faces are the same pictures.** A 64 x 64 status
  portrait matches its character's dialogue face exactly (S3's characters 0-59: 20 of 20; FACE64M
  entry n = dialogue face 180 + n, e.g. Garvin M40 = face 220, Kudan M39 = 219). The NPC face table's
  keys of 200 and up are battle sprites: key 200 + a monster's battle sprite index (Kudan 0x6F -> key
  311 -> face 219, Fiale 0x6C -> 308 -> 199), so a boss who speaks in battle has its face through its
  sprite. S1's and S2's tables work the same way; the ported banks keep theirs in their bank data
  (header +0x2C, in the bank's face numbering; their face table at +0x28). The Premium Disc's bank has
  neither and uses S3's.
- (code + Beetle, 17 Oct 2026, agent read) **A scene number without a warp section keeps the player in
  the room.** X002's exit resolver (0x0602C6F8) looks up the current scene's section of the scene file's
  warp table (header slot 2); with none, r0 stays 0x3E7 and game state +0x10/+0x12 are unchanged, so a
  door reloads the same scene. A scene at a new number needs a section of its own.
- (data, 17 Oct 2026) **Facing angles.** Actor and arrival angles (u16, 0x10000 = 360 degrees): 0 faces +z,
  0x4000 +x, 0x8000 -z, 0xC000 -x. Checked on S3's field rooms: of 125 arrival points (X1 header slot 4)
  next to an exit cell of the map's event grid, 95 face straight away from it (0x8000 with the door at
  +z 28, 0xC000 door +x 25, 0 door -z 21, 0x4000 door -x 21; the other 30 are 0x8000 beside a door at
  +-x).
- (code) **Item stat pairs and placement.** X002's stat recompute (0x0602AB00) walks an item's
  four (stat type, value) pairs through a jump table for types 0-21 (0x0602AC1E; 1-3 add to attack,
  defence, agility; 0x11 weapon spell, 0x12 weapon special) and skips higher types. No S3 item raises
  HP. Max HP (+0x10) is a u16: 999 is only the characters' growth cap (X002 export 53); bosses such as
  Taros hold thousands. X012's placement (0x06075040-0x06075146) applies the difficulty's attack/defence boosts,
  then gives a unit its held item (placement record +16) with X002 0x0602A204 (0x060750F6) and sets
  unit +0x4A to it (+18 -> +0x4C); a unit already holding one gets it again (0x0607511C); both calls
  read pool word 0x06075130.
- (code, 14 Oct 2026, agent read) **End of game and completed records.** Each disc's
  X1DREAM has an "entry > 2" path after the ending: Gabriel's lines, +0xFF = 1, scene = the COMPLETE
  scene entry 10, X032 slot 9 (the save menu, 0x0608806C), +0xFF = 0, more lines, then the title.
  S1: X1ENDING ends at 0x06060448 (exit 1, flags 0x113/0x10F cleared, 0x11A set) -> X1AS_OKU 125.1
  (sets 0x46B) -> X1Z_AS 122.1 (start event 0x0605F1BC plays the epilogue 0x06060F38, exit 6 at
  0x060615E6) -> X1DREAM 4.3: path 0x060603CC, messages 0x84C-0x856, scene 160.10, then ENDLOGO.SPR
  (0x707 frames or a button) and scene 2.1 with exit 999; scene 160 shows 0x857 ("finished ... can't
  start with this one") and returns to the file menu (0x0605FD80). S2: X1ENDING -> X1HNEND 194.1 ->
  X1DREAM 4.9 (0x0605F4D0, 0x46E-0x479, scene 5.10; scene 5 shows 0x47A). S3: X1ENDING (0x0605F52A)
  -> X1DREAM 1.9 (0x0605FD24, 0x9B8-0x9C9, scene 2.10), then JIJIJANE.DAT and the title, or X1EPILOG
  164.1 after 0x707 frames; Continue on it shows 0x9CA. The PD makes no completed record. X032: the
  file name is "SFORCE3" + (gs+0 & 0xF0) >> 4 + "_NN" (0x06088FC0); write sizes by type 0x3268 S1,
  0x3F78 S2, 0x5F18 S3, 0x1BC 0xF39x (0x06088B30); the save's checksum at +4 is the byte sum of
  +0 bytes from +8 (0x06088AC4), checked after every read (0x06088E6C: else "Can't use this record").
  Imports: S2 Begin -> X032 slot 10(2, 0) counts completed SFORCE31 records -> 0x457 -> slot 6(0, 9) ->
  X002 0x0602B28C (0xF310 only: gold, settings, rounds +0x120-0x19F, deals/depot, force nibbles of
  0-19, flags 0x380-0x7FF, records 0-19, Julian 7 -> 31, sets 0x160), then S2's X1DREAM 0x0605F84C
  (carry-table items into flags, the rest sold, old gold parked in flag bytes 0x6C0-0x6DF, gold 500,
  flags 0x600-0x67E cleared). S3: X032 slot 26 counts completed SFORCE31/32/33 -> 0x96D -> slot 6(0,
  9) -> 0x0608BDD8 (completed, unbroken) -> X002 slot 32 (0x0602B3D4): S1 as S2's import plus flags
  0x000-0x04F (0x160); S2 flags 0x000-0x09F and 0x100-0xBFF, records 20-39 and 0-19 if the S2 save has
  0x160 (0x161); S3 everything, battle-won flags 0x3D1-0x3F7 cleared (0x162, New Game+); then
  0x06060584 (items by +0x102, gold parked, 500), +0x102 = 3, X033 slot 6, 0x9AA-0x9B2, the opening.
  SF3Sync: `NEW_GAME.md` Finished scenarios.
- (code, 23 Nov 2026) **S2 X1DREAM's COMPLETE branch in C.** The Japanese S2 disc's X1DREAM (the translated S2 disc's file is
  byte-identical) at entry 9: `+0xFF` = 1, `+0x10` (halfword) = 5, `+0x12` = 10, `jsr 0x0608806C` (X032 slot 9, no argument,
  the result unused), `+0xFF` = 0, then the closing lines (0x46E on, 0x989 on in the port's ids), unconditionally. An
  earlier S2 C (032c69c) called SF3X's scene API 0x0243132C there with a `+0x12` that was a pointer, because its Ghidra
  draft (Work/decomp/full/S2SC2, 5 Nov) was made from an image with SF3X's patch; S1's C (12 Nov) had it right. Now the same
  as S1's, no 0x024xxxxx call. A Ghidra draft of a scene file made before 12 Nov may carry SF3X's patches: check
  such a function against Work/decomp_build/<disc>/originals before trusting it (this was the only one found: a grep of
  the S1, S2 and S3 scene C for 0x0243xxxx calls).
- (code) CBPnn.CHP (battle-map sprite sets of character nn): each 0x800-aligned set starts with the
  character id (CBP41's sets carry 0x36 in S3).
- (verified) **SGL polygon limit**: the word at GBR+136 (0x060FFC88, high half of the long
  there) against the frame's count at GBR+116 (0x060FFC74; 1ST 0x06009964 for sprites, 0x06016F76 for
  models). The count goes up by a whole model's polygons after the check, so a frame can pass the
  limit (1368 at 1000 in S1 battle row 6) and only models that start past it are dropped. Combat
  scenes set GBR+136 again from 1ST's constant (word 0x06010152; S3 1500), so a test has to
  patch the constant, not only GBR+136. The polygon records (0x060D0E98) are two halves of 1506 x 36
  bytes: sized for 1500. The draw-job queue from 0x060EE228 grows with the number of jobs, not with
  the limit: busiest battles measured (portals 0x1C2 rows 7, 21; 0x1C8 rows 6, 13; 6000 frames AI vs
  AI) peak at 0x060F2174 (16 KB below X001 at 0x060F6000) at either limit. Same frames at 1000 and 1500: pixel-identical.
- (verified, 26 Oct 2026) **The draw-job queue reaches 0x060F6E40 in S3's own X1DESU02** (scene 127,
  Destonia's tower top, entry 4; 35,864 bytes, peak at one camera view about 75 frames in), past X001
  (boot only) at 0x060F6000. In the original game the space from X001 to SGL's matrix stack (0x060F6000-0x060F9DA8:
  X001 is boot-only, 0x060F7000+ holds only 1ST's stack-depth markers 0x19670704 every 0x100) is room the queue can
  grow into: about 48 KB from 0x060EE228. (Corrected 17 Nov 2026: the queue does reach the top of this space, so none
  of 0x060F6000-0x060F9DA7 is free for other data: "The draw-job queue overflows in a battle cutscene" below,
  `RAM_SLACK.md`.) Code or data kept there is overwritten every frame of such a scene: an item lookup through a stub
  placed at 0x060F6700 ran into data (undefined instruction at 0x060F6700, 1ST's handler loop 0x06010632).
  **Every battle (unified128, 26 Oct 2026):** 151 battle rows (S1 48, S2 53, PD 11, S3 39), each 15,000
  frames AI against AI from the b10 state (combat_test.py's method; scratch qsurvey.py, results
  `Work/runs/qsurvey2/battles128.jsonl`): highest S3 battle 3 (row 7) 29,648 bytes (0x060F55F8, late in
  the run), S2 X1BTL226 28,000, S2 X1BTL237 23,376, PD 22-23 KB, S1 X1BTL128/130/131 about 22 KB. None
  reaches 0x060F6700; the cutscene X1DESU02 (35,864) is
  the highest seen. AI play doesn't reach every scripted moment (boss cutscenes inside battles), and
  field scenes were only measured where the test saves were. PD rows 6 (P03), 9 (P06) and 23 faulted
  (PC 0xE0000224 / 0xFA / 0xF3): the known PD battle faults (`PORT_S2.md` §10), not the queue.
- (Beetle, 16-17 Nov 2026) **The draw-job queue overflows in a battle cutscene** (Definitive S2, battle 77, X1BTL237,
  round 7; X022 in X012's place; the force AI-led and boosted x10, synthetic, which only gets the battle that far). The
  cutscene's frames draw 297 jobs each (the pointer, SGL's GBR + 0x48 = 0x060FFC48, back to 0x060EE228 at every
  `sgl_frame_synch`, peak 0x060F3608); then one game frame runs over several V-blanks without reaching `sgl_frame_synch`
  and keeps drawing: 137 + 223 + 239 + 275 jobs (almost all X006's scenery models: 1ST's job writer
  0x06015770-0x060157AA, PR 0x06044952; 0x14 records, 5 words of PDATA and a 12-word matrix each), the queue from
  0x060EE228 over X001, the whole slack, SGL's matrix stack (0x060F9DA8) and X005's object pool (0x060FA000-0x060FC43F)
  to 0x060FD894, and the game ends in the general exception handler (1ST 0x06010610's code, at 0x0601B3B6 in that
  image). The same image built without the Magic Range Display overflows the same way (to 0x060FD894, the same handler),
  at round 12, where that run reaches the cutscene (the AI-led battle runs differently with other code). The build with
  the Magic Range Display's old block (0x060F8400) faulted one V-blank earlier, at 0x060F899C: the overflow wrote that
  block's masks and X006 called X012's helper into X022 (`RAM_SLACK.md`). Traced with the tracing core's write log from
  the run's states (`Work/tmp/magicfault/watch_from.py`, `frame_detail.py`, `qtrace.py`). The map's task (x006_frame,
  which draws the scenery) ran at two V-blanks with no `sgl_frame_synch` between (the read-tracing core's call edges).
  **Cause (17 Nov 2026): a port error in the battle file, which re-enters the frame's task pass.** The cutscene is battle
  77's victory scene (header hook 9, X007 after a win; once, flag 0x3CD; Medion takes the Earth Wand, the translation's Thunder Wand, at the shrine), so it
  plays in normal play every time the battle is won: Definitive S2 crashed there with every switch off too. Its frame task
  (S2 0x0605EA2C, priority 0x100, added by 0x0605E9D0 and removed by 0x0605E35C, both inside the cutscene with X022 loaded)
  draws six lights at Medion's height, which it reads through **S2's X022 slot 26, the actor getter (S3's slot 28)**. The
  port (`tools/port/retarget.py`) left the call at slot 26: a task has no call sites, so its function had no overlay state
  and its 0x0607xxxx references kept X012's reading ("overlay assumed X012"). **S3's X022 slot 26 is `say_at`**: it opens
  Medion's portrait, whose load is synchronous (X022 -> 1ST `s1st_load_at` -> `s1st_load_wait` -> `s1st_frame_wait(1)`).
  That frame wait runs inside `s1st_frame_wait`'s own task pass (`s1st_jobs_run(0x100)`), so it runs the pass again: X006's
  map task draws the whole scenery once more, X005's and the other tasks run, and the same task calls `say_at` again before
  any `sgl_frame_synch`. Each V-blank opens one more level (the master stack at f26044-26048: 1, 2, 3, 4 frame waits inside
  each other, 3 `say_at` calls from the task's call site; `Work/tmp/drawq/nest.py`), the queue grows by a whole frame's
  jobs each time and runs over the matrix stack and X005's pool. 1ST's debug mode stops on exactly this re-entry ("Caution!!
  Re-Entry SyncJob!!", `s1st_jobs_run`); without it nothing does. Not X006, not X022 and not the engine's handling: the
  same task on the S2 disc calls its X022's actor getter and the cutscene fills 22,624 bytes of queue at most (to 0x060F3A88, 1,627
  frames; `Work/tmp/drawq/s2run.py` and `vic.py`, the S2 disc from the user's state 125, SYNTHETIC: the battle's row
  asked for, the monsters put to 0 HP at the deployment). With the fix Definitive S2 plays it as the disc (the same
  camera, lights, flashes and messages side by side, 1,708 frames with the English text's typing; the queue at most
  0x060F3A88 to the byte, then scene 182, flag 0x3CD set); the image before faulted 657 frames into it.
  **Fixed** in the port (`retarget.py`: a function whose address is taken, a task or a callback, takes the overlay state
  where its address is taken) and in the six scene functions the rule changes (`decomp/s2/scenes`: X1BTL237 0x0605EA2C,
  X1BTL222 0x06060730 and X1BTL215 0x0605F808 called `say_at` too, from a task, so the same re-entry (their cutscenes,
  on a second front and in a battle event, run below); X1BTL204 0x0605EEC4, X1BTL220 0x0605EE6C and X1BTL226
  0x0605F410 called S3's slot 56, `camera_rotate`, where S2's slot 56 is its colour fade, S3's 71 `fade_color`: battle
  44's victory cutscene, X1BTL204, flashes white three times on the S2 disc and not at all on the image before the fix). S1's and the PD's ports have no such function (the rule changes none of their 196
  files). The space from X001 to the matrix stack stays the queue's: nothing a mod keeps may live there (`RAM_SLACK.md`).
  **The other cutscenes the rule changed** (battles 55, 60, 62, 66 and 77; 17 Nov 2026) ran on Definitive S2 as on the
  S2 disc: the same scenes side by side, no nested frame wait (at most one open, on both), no fault, the queue at the
  disc's depth (the runs: `S2_BATTLE_RULES.md`, "Check runs").
- (Beetle, 17 Nov 2026) **Definitive S2's battle 62 is won at its first action: S3's "Ally Dragon" rule takes S2's
  Dessheren off the field.** S2's monster 0xB7 is Dessheren, the second front's boss (X1BTL222 table 4 slot 25, unit
  0x8D, group 0, placed at once); on S3's engine 0xB7 is a token, the "Ally Dragon" spot: X019 export 1 (`x019_allies`,
  which `x012_battle_deploy` runs for every table after its monsters) gives each 0xB7 spot the next stored ally (flag
  bytes 0xE80 +), and with none keeps the unit a plain 0xB7 off the field (+0x98 0, +0x99 0, HP 0). The write log at the
  deployment: X012 places him (table 4, 130 HP), X019's code then zeroes table, field byte and HP. X1BTL222's hook 8
  (0x06060350, after every action) returns 1 when unit 0x8D has no HP, so the first action ends the battle as won and
  the game goes on to scene 159. The S2 disc, from the same progress (the user's T24 state 348, the field before the
  battle, the row asked for: SYNTHETIC), places him and the battle plays; Definitive S2 from this tree and the image of
  13:12 both lose him. No other S1 or S2 battle places 0xB7 (the PD's X1BTLP05 places it as S3's token; S2's X1BTL228
  places 0xBC, which S2's disc names "Monster" too and X019 export 2 handles as Medion's force's spots: not checked here).
  **Fixed** (17 Nov 2026, late): no X019 pass in an S1 or S2 battle, the next entry.
- (code + Beetle, 17 Nov 2026, late) **S3's monster-id rules in S1's, S2's and the PD's battles** (the audit after
  battle 62). Every rule of X007, X012, X013 and X019 keyed by a monster id (record +0x78, a placement row's +10), every
  S1, S2 and PD battle file's placements holding such an id (`Work/data/<disc>/battle_units.csv`), and whether that
  disc's own engine has the rule (the S3 function's counterpart there by `moddiff.compare`, and its constants; scripts in
  `Work/tmp/s2b62`: xref.py, rules_xdisc.py, pair_dis.py):
  - **X019's two passes** (export 1, 0xB7 "Ally Dragon"; export 2, 0xBC "Monster"): S1's and S2's X019 are the monster
    rows alone (the file's first word is the rows' address, 0x060A000C; no code, no exports), and their X012 names no
    export of it (no 0x060A000C / 0x060A0018 word, only 0x060A0000, the rows). S2 places 0xB7 once (Dessheren, above) and
    0xBC seven times (X1BTL228, battle 68, table 4 slots 26-32 on the second front's force cells 1-7, side 1); S1
    neither, and S1/S2 have no battle 98 or 108 (export 1's other rules). **Fixed:** `x012_battle_deploy` runs no X019
    pass in an S1 or S2 battle (`BANK_BATTLE_S1S2`, banks.h: the S1 or S2 rules flag of the bank's battle block).
  - **S2's own "Monster" rule**, in S2's X012 (`deploy_monsters` 0x06074E24, inline; S3 moved its form into X019
    export 2): a slot of monster 0xBC takes the stored monster in flag byte 0x180 + 8 n (n counting the table's 0xBC
    slots; 0: a plain 0xBC) before the unit is made (0x06074EE0-0x06074F10); a stored one gets attack (+20) + 15 and
    defence (+21) x 7 / 10 after the carried items are marked (0x0607504E-0x06075090); at the slot's end a plain one is
    taken off the field (+0x98, +0x99, HP 0), a stored one joins the force: side +0x97 0, +0x96 0 (the player's to
    command), +15 the order from 0x80 (0x060752A6-0x060752EE). No room limit, no cell check, no kind-4 rule (export 2:
    room = 12 - the characters 20-39 in force 2, 0 with a full S2 force, so no stored monster would ever deploy; a taken
    cell and battle 108's kind-4 spots plain). S2's scene library keeps the eight bytes (X1BTL230, X1BTL237, X1STJI:
    add at the first free byte, 0x06062490 in X1BTL237; take out and close the gap, 0x060624FC / 0x0606241C; a unit's
    +0x78 added, 0x06062574), and X1BTL228's hook sets flag 0x27F, with which S2's X007 preloads their sprite sets. None
    of the user's 536 S2 states (T24 401, JP 135) holds one (flag bytes 0x30-0x37 all zero, flag 0x27F clear).
    **Fixed:** S2's rule in `x012_deploy_monsters` behind `BANK_BATTLE_S2`.
  - **X007**: `x007_pick_class119` (a monster 119 attacking: its own terrain on both sides of the combat scene, S3's
    Bulzome Golem) and `x007_action_subject` (spell 66 shown on an adjacent 0xB5; a 0xA3's action on the first record
    0x80-0xBB holding 0x9E, a 0xBB's on the first holding 87, neither with an on-field test). S1's and S2's X007 have
    none of these (no 119, 163, 181 or 87 compare; no call of X014's export 38 at all). Their 119 is the Masked Mage
    (S1 X1BTL123, 124, 127; S2 X1BTL225, 226, 227), S2's 0xA3 Hedva (X1BTL212) and 0x9E the Destonia Soldier (X1BTL207:
    `x012_deploy_monsters` clears +0x98, +0x99, HP and +0xAF of the records it doesn't fill, not +0x78, so a record left
    from battle 47 could be found), 87 the Masked Monk (S1 X1BTL101, S2 X1BTL201; no S1/S2 battle places 0xBB or 0xB5).
    **Fixed:** in an S1 or S2 battle the pick gives the target's terrain and the action shows on the acting unit.
  - **X013**, checked, nothing to change: 118 (`x013_target_down`, `x013_unit_down`: no KO message 0x8C5 for it) acts on
    a record with +0x46 = 1 only, and S1's and S2's rows for 0x76 (their Masked Monk: S1 X1BTL120-124, S2 X1BTL218, 222,
    225) hold 0 there; 86, 106, 164 (`x013_special_side` and the snapshot's scene flag): S1's X013 compares 86 and 106,
    S2's 86, 106 and 164 at the same place (moddiff 0.98 / 0.99), so their 0x56 Elbesem Statue / Temple Core (S1
    X1BTL114, S2 X1BTL217) gets the rule on their own engines too; the boss barrier (145, 162, 164, 166, 185, 187): off
    in S2's battles already (`BANK_BT_S2_RULES`), and S1 places none of them; `x013_ko`'s 108 (Fiale, the same monster
    on every disc, and S1's and S2's `x013_ko` compare 108 too) and 181 (battle 103 only); 70 (Kyon-shi, the same
    monster; S1 X1BTL111).
  - **X012**: the placement tokens 91 (guest) and 95 (barrel) mean the same on every disc (S2's deploy compares both).
  - **The PD**: its X007 rules (`x007_action_subject`, `x007_pick_class119`: moddiff 1.00), X013's id compares and X019
    (the same size and exports, called by its X012) are S3's, and its 0xB7 / 0xBC (X1BTLP05) are S3's tokens: no
    clash. Its own boss-barrier list differs from S3's (`Work/analysis/x013_s3_vs_pd.md`; X1BTLP02's Yasha 0xB9, bugs.csv
    `pd-yasha-boss-rule`).
  - **X045** (the combat voices, the same kind outside those modules): `x045_voice_id` gives monsters 0x70, 0x80, 0x9C
    and 0xA7 the voice models of S3's White Dragon, Edmund, Marky and Produn. S1 and S2 have no voice module; with Voice
    on, S1/S2's Baby Dragon 0x70 (S1 X1BTL118, S2 X1BTL226), S1's Spiriel 0x80 (X1BTL127), S2's Crewart Leader 0x9C
    (X1BTL202) and S2's Produn 0xA7 (X1BTL206, the same character) speak so. **Open:** a choice (`BUGS_AND_FIXES.md`
    section 2).
  - **Checks** (Beetle, SYNTHETIC states): the S2 disc and Definitive S2 both deploy Dessheren as unit 0x8D (id 0xB7,
    table 4, 130 HP, on the field) and play battle 62's rounds 1 and 2, not won; in battle 68 both deploy two stored
    monsters alike (units 0x92 and 0x93: side 0, table 4, the same stats) and leave the other five spots plain 0xBC off
    the field; the switch-off builds are byte-identical (the runs: `S2_BATTLE_RULES.md`, "Check runs").
- (code, 17 Nov 2026) **A frame task must never wait frames.** A task of level 0x100 (and 0x10x) runs from
  `s1st_frame_wait`'s `s1st_jobs_run(0x100)`, before the frame's `sgl_frame_synch`. Anything in it that waits frames
  (`s1st_frame_wait`, `s1st_load_wait`, `s1st_load_file` / `s1st_load_at`, X022's waits, message and portrait calls)
  re-enters the pass: every task runs again, the map is drawn again into the same frame's draw-job queue, and the task
  itself again, with no synch until the wait ends; when the task starts the same wait again, it never ends (the battle-77
  overflow above). A task may only start asynchronous work (`s1st_queue_load` and test the record later) and set state for
  the scene's main code.

## Characters and portraits

- (verified, 27 Oct 2026) **A character moves to another slot with data edits only** (the
  randomizer's swap, `RANDOMIZER.md`): X033's stats rows (file 0x1030, 123 bytes) and starting rows
  (0x54E6, 32 bytes) and X024's second-promotion rows (0x21F4) by their character byte; X022's
  dialogue faces; X014/X044 model rows; X007 (0x8150) and X022 (0x5EE0) sprite rows, keeping their
  character word; FACE64 slots; FACE32 entries. Checked on a new game: joins, a dialogue line, battle
  1 and the church's promotion code all follow the moved character.
- (code, 27 Oct 2026) **Menu faces by force:** X026 0x06078262 loads FACE32A/B/C by game state
  +0x102 (1, 2, 3; file ids 0xC9-0xCB) to 0x06090000, copies the 64 x 4 entry offsets to 0x0607EDC0
  and the palette (file +0x400) to CRAM 0x25F00200. Each file has its own 256-colour palette (all
  colours opaque; index 0 = 0x801F, unused) and word-LZSS pictures (32 x 32, 8 bit). C holds
  Julian's force: 40-59 plus 7, 31, 32. FACE32D (everyone) is used by X007, X009, X012, X014, X044
  and others.
- (data, 27 Oct 2026) Sprite sets that don't register under their own character: all six sets of
  CBP41/CBF41 (Rogan) under 0x36; one set each in CBF53 (284), CBF55 (56), CBF56 (two, 55).
- (verified, 27 Oct 2026) **Items in battle:** a monster unit's record +0x30 (first inventory slot)
  holds its X019 drop item (+58) for the battle; X019 is not resident at 0x060A0000 then.
- (code + data, 27 Oct 2026; randomizer v1, RANDOMIZER.md "v1") **Where a playable character lives, beyond
  the slot tables:**
  - X008's scene-start rows (0x6BF4, three rows then 0xFFFF: Synbios, Medion, Julian) point at CBW00/20/07,
    the same layout as X022's field rows; the CBW sets are the CBF sets with full sets of 66 frames (six
    directions) where CBF's have 44 (tiers 0 and 1). A non-leader's 44-frame set leads in the field fine.
  - The stats rows have copies in X031 (the in-combat level-up) and X046; the starting rows in X031; the
    promotion rows in X018, X023 and X027 (the PD also keeps stats in X044). X033's new-game routine runs every
    starting row by its character byte (a row for an unused id writes past the records).
  - (Beetle, 29 Oct 2026; one record) A new game's record from a starting row: class and level from the row,
    move, luck and the spells learned up to that level from the stats row of that class; max HP the curve's
    point at the level, MP, attack, defence and agility within 1 of theirs (a randomizer newcomer in Penn's
    slot at level 10: HP 24 = 24, MP 9 / 10, attack 16 / 17, defence 15 / 14, agility 8 / 9).
  - Room, cutscene and battle sheets carry characters' sets under their own id (a room where they stand) and
    under other ids (guest and enemy units, cutscene poses).
  - Enemy versions: the White Dragon 0x70 (character 47), Edmund 0x80 (42), Marky 0x9C (56), Produn 0xA7 (50)
    get the character's combat model through X014's cmp/eq literal pairs at 0x06098B6A; their portrait is
    FACE64M slot k (= portrait k, the same picture as the character's tier 0/1 status portrait), their dialogue
    face 180 + k, HUD figure in ENEMY.CHP (27-42 KB, where a character's CBP figure is 62 KB) and name string
    0x648 + m are the monster's own copies.
  - Story promotions with literal arguments: on S3 only X1BTLAHL's set_class(31, 0x58), (7, 0x20), (7, 0x48)
    (X033 export 1 through 0x0607800C; other modules loaded there take other calls at that address).
  - CBP sets: variant 0 is the map set (12 frames, 2 animations), variant 1 the HUD figure (48 frames, 3).
- (code + data, 27 Oct 2026; RANDOMIZER.md "S1, S2 and the PD") **The character tables on S1, S2 and the PD:**
  - X033's stats-row search is the same code on every disc. Its literal at +0x34 gives the table: S1 0x06078DA4,
    S2 0x06078F08, PD 0x06079204.
  - S1 and S2 have two tiers and no second-promotion table.
  - **Sprite rows:**
    - S1's are 52 bytes {u32 file, 6 x {u32 byte offset, u32 size}} by position: X007 0x7778, X022 0x5170 (and
      X008 0x6250), walking X008 0x6660 for everyone (0 and 7 point at CBW00/07; the third tier's sets are
      0x1C-byte empties).
    - S2's are S3's 28-byte rows found by character: X007 0x7EAC (1-6, 8-39), X022 0x54E4 (20-39), X008 0x6B84
      (Medion).
  - **Combat models:**
    - S2 builds c x 8 + tier x 4 + slot (X014 0x06097E94; Julian 7 is 31 there) and finds the file through
      X014 0x0609A5C4, 8-byte rows {first X8PCnnA-H file, a nibble per sub-model, 15 = none}.
    - S1 keeps 8 u32 file ids a character at X014 0x060975A8 (read at 0x06092144; -1 none).
  - **Portraits:**
    - X017's portrait offset table (0x0608D8C8) is [character % 20][tier] on every disc. S1 and S2 send tier 2 to
      the "not yet" slot (0x4000), so FACE64A/B/C slot = 3 + 2 (c % 20) + t, and FACE64D 3 + 2c + t.
    - S1 has one FACE32.DAT: 64 entries, entry c, one face a character.
    - The PD's FACE32D and FACE32P hold their pictures raw (1024 bytes each, no compression), and its FACE32C
      (66,288 bytes) is larger than S3's 0x10000.
  - **Names:** strings 0x137 + c on S1, 0x13A + c on the others.
  - **Character records:** S1 0x06032030; the others 0x06033BE0.
- (code, 27 Oct 2026) X033 0x06078594 (stats row for character r4, class r5) scans the 0xFF-ended
  table for the first row matching both bytes, so the table's order does not matter.
- (code, 27 Oct 2026) **Where the records' names come from:** X033 0x0607807C (new game) fetches
  string 0x13A + c (literal 0x06078328) of the loaded text bank through X003 slot 31 (0x06036974,
  reader B) for c = 0..59 and stores up to 14 bytes at the record's +0x00 (+0x0E = 0); then the
  starting rows (0x0607D4E6). Dialogue code 0x11 and the menus print the record's name, so renaming
  a character means changing those strings in the bank loaded at that moment (X5DREAM, Gabriel's
  room), or the record itself.
- (Beetle, 17 Nov 2026) **Japanese names in Definitive S1 / S2's English text come from the S3 disc the image is built
  on, not from the scenario's text.** Medion read メディオン in battle 77's victory cutscene ("メディオン receives the
  Thunder Wand", "メディオン's hands are full, so he gives シンテシス the Thunder Wand", the speaker's name box) on the
  battle-77 images (`banks_build.py image`'s default base, the original S3 disc). Every one of those names is a record's
  name: the ported banks print names only through codes (S2's 84 banks: 2,136 codes 0x11 for 36 characters, 2,921 0x10,
  6,164 0x12; S1's 80 banks the same way) and hold no kana code in any string (the scan of every string's codes, no name
  table is read). The record's bytes on that image, D2 C3 DE A8 B5 DD (half-width katakana), equal the original S3 disc's
  X5DREAM string 0x13A + 0x14 byte for byte (the translated disc's is "Medion"): S3's new game in Gabriel's room names the
  records from the base disc's bank, and the layer's `bank_new_game` keeps them (the names the player gave; characters 0,
  20 and 7 are offered in the name entry). The same image's own play after battle 201 holds them already, before any
  synthetic write; the battle-77 runs also wrote S2 state 125's records (the Japanese disc's) over them. An image built on
  the translated S3 image takes that disc's names ("Medion", "Campbell", "Syntesis"), as a builder build from the
  player's translated images does. Expected and documented for the original base (`SCENARIO_BANKS.md` 13.11): S3's own
  scenes on the way in are Japanese there too. Nothing in the port, x5port or the name codes to fix; a build on the
  original S3 disc with English scenario text would need S3's own banks from the translation as well (the builder's
  text choice).
- (data, 27 Oct 2026) **FACE32A-D** start with 256 u32 offsets, entry 4 c + t (character c, tier t;
  -1 none, the 4th of each group always -1), then a 0x200-byte palette before the first image. A
  holds characters 0-19, B 20-39, C 40-59 plus 7, 31 and 32, D all 60. **FACE64D** slot of
  character c, tier t is 3 + 3 c + t (A/B/C: 3 + 3 (c % 20) + t). X017's slot tables: 20 rows from
  0x0608D8C8 (file 0x58C8) and 0x0608DE08, file C's at 0x0608E348 (Jane's tier 2 at slot 2), and 60
  rows for D from 0x0608E4C8.
- (data, 27 Oct 2026) **Character sprite sets.** X007's party rows (0x0605C650) give per tier
  {map sprite set, HUD figure set} as {sector, size / 16} in CBPnn.CHP; X022's field rows
  (0x06075EE0) give per tier {variant 0, variant 1} in CBFnn.CHP. Each set starts with entries whose
  first u16 is the sprite id it registers under (the character; CBP41's sets carry 0x36). CBW00/07/20.CHP (Synbios, Julian, Medion) begin with the same sets as their
  CBF files. X008 0x0605B0F4 (file 0x6BF4): its first row is a sprite row for character 0 with
  file 0xA4 (CBW00), but the rows at 28 c for 7, 30 and 33 are not sprite rows: the leaders'
  table needs mapping before leaders can be swapped.
- (data, 27 Oct 2026) **Combat animations in S3's character models** (the 384 sub-models of
  X8PC00X-58X; codes as SF3Lib's PCAnimationType): Idle 0x00, Hurt 0x10, Block 0x20 and Special1-2
  0x80/0x90 in all, Special3 0xA0 in 383; Item 0x50 376 (not characters 47 and 49, corrected 27 Oct);
  AttackClose 0x30 312, Counter 0x70 334, Magic 0x40 308, AttackFar 0x60 127; Extra1 0xF0 19
  (characters 17, 18, 28, 39, 42, 46, 47, 54, 58), Extra2 0xF1 3 (39, 54); Death 0xE0 none. The
  animation chunk (chunk 3) is uncompressed: definitions of 12 bytes {u16 start frame, u16 frames,
  u16 code, u16 distance, u32 commands} from +0x1C, ended by 0xFFFF.
- (data, 27 Oct 2026; `tools/randomizer/x8view.py`, checked on all 384 S3 party sub-models) **X8PC
  mesh chunk** (chunk 2, raw): {u32 ?, u32 hierarchy stream, u32 part table, u32 weapon part (-1
  none)}. The part table holds 24-byte records {points, count, polygons, count, attributes, vertex
  normals} (offsets into the chunk) ended by -1: points 16.16 x, y, z (y down, feet at 0, facing -z),
  polygons 20 bytes {16.16 normal, 4 u16 corners}, attributes 12 bytes as SGL's ATTR (dir & 0xF: 4
  flat colour colno, 2 texture texno; 0x10 / 0x20 flip). Most parts are stored where they sit at
  rest. The hierarchy stream: 0xFD push, 0xFE pop, 0x00 the next part, **0x80 the next part as an
  alternate** (another hat, hair or face, hidden at rest; 143 in all), 0x01-0x7F a marker whose
  words start at the next 4-byte boundary: 0x30 the weapon mount (10 words: position, rotation,
  scale, 1.0), 0x10 grip, 0x11 tip, 0x09 chest, 0x20-0x24 and 0x01 points (3 words, a 16.16
  position first). Markers may follow the last part. The weapon part is drawn at the 0x30 mount;
  Kate's model (no weapon part) has its arrow as part 0 at the origin. Limits seen: no sub-model
  over 512 body polygons or 8 attack chunks.
  - (Beetle, 2 Nov 2026; makepack/headgear) **No part may have zero polygons.** None of the 8,852 part
    records on S3's party models has a polygon count of 0. A model with one such part (Jubei's bun,
    emptied) hung combat on a black screen in battle 301. With the bun's polygons kept and its points
    folded to one, both combat scenes ran. Added flat polygons on the head part (a kabuto of 59
    quads) draw and animate with it.
  - (Beetle, 2 Nov 2026) **Too many polygons hang a combat.** The test is battle 301, with the model in
    Julian's slot. Scene 1 (the unit attacking) always ran. In scene 2 the Masked Pegasus attacks the unit.
    - Scene 2 ran with 395 to 483 polygons: Kojirou, Rush, Ian, Apis and Campbell's own 483.
    - It went black after a few frames and never ended with 510 (Sylvia, three builds), 521 and 581.
    - File, mesh and texture size didn't decide it. A model of 480 polygons in a 0x7604-byte mesh ran; one
      of 521 in 0x6F00 hung. Sylvia hung at exactly Campbell's file size (0x48FC4).
    - The count is every part's polygons (the weapon's included).
    - Unoma's own model has 512, so the room presumably depends on the other combatant.
    - makepack warns above the base's own count or 483, whichever is more.
    - Sylvia slimmed to 492 (Campbell's slot-1 base count) and Sonette at 499 (Kate's own) then ran both scenes.
  - (data and Beetle, 2 Nov 2026; headmodel) **Attribute bytes of the heads.** The second byte reads as SGL's
    sort and option bits: 0xC3 / 0xC1 / 0xC2 (gouraud, near clip, sort by the centre / nearest / farthest
    corner) on flat polygons, 0xC7 / 0xC5 / 0xC6 (the same with texture) on textured ones. Flat polygons are
    mode 0x4C4, textured 0x4AC with colno 0. A head's face is 20 to 26 textured polygons, each with its own
    texture (8 to 64 texels wide); mirrored halves share one with dir 0x22. Heads built that way from nothing
    (Mars on Synbios, 97 polygons; Pyra and Karry on Masqurin, 124 and 125, her ponytail part folded) drew and
    animated in both combat scenes of battle 301, their fringe triangles (0xC1) over the forehead.
  - (data, 12 Nov 2026; `tools/data/x8model.py`, every X8PC model of the four discs read and rewritten byte for byte;
    `DATA_FORMATS.md` §6d) **Corrections and additions.**
    - The mesh chunk's header is {u32 list table, u32 hierarchy}; the list table (always at 8) holds the part lists'
      offsets, -1 ended: x8view's "part table, weapon part" is the two-list case. Three or four lists on the
      fighters' models: Irene, Kahn and Frank (all discs), Hera and Robby (S2 on), Cyclops (S3, PD) (sf3tools: a
      monk's unarmed arm).
    - The 0x30 weapon mount's 10 words are position, quaternion x y z w and scale (sf3tools' reading; not
      "rotation, scale, 1.0"): 1,066 of the discs' 1,093 are (0, 0, 0, 1) and 1.0, the others hold unit quaternions
      that turn the weapon or a scale (0.5; 0.71, 0.8, 1.0).
    - Bone k (0xFD in stream order) is the keyframe table's record k, and the k-th body part (0x00 / 0x80) list 0's
      record k, on all 1,623 models. The stream ends with the 0xFE that closes the root, then zeros to 4 bytes.
    - The keys rotate the bones' parts as glTF does (a bone's TRS in its parent's frame, rotation the quaternion as
      stored): rendered from the glTF, Synbios's Attack close keeps its sword and shield in hand; with the conjugate
      quaternions it flies apart.
    - Face normals are the original tool's: a recomputation from the corners (rounded or truncated) matches 44%, so
      they are data, not derivable.
    - The resident animations are windows of one timeline that share their end frames (Synbios: Idle 1-35, Counter
      35-85, Block 85-105, Hurt 105-133); no key on the discs lies outside every window. S1's X8PC700 stores 16.16
      rotations (4 bytes a component), every other model s16 with 1.0 = 16384. About 0.4% of the rotation keys are
      not unit quaternions (some idle keys hold (0, 0, 0, 0.5): S1's X8PC04A, S3's X8PC00X:11); whether X014 normalizes them is not
      known (a glTF viewer does).
    - The on-demand animations' packing (X014 0x06099D24's decoder, read the other way) is deterministic: literals from
      +8, the bit stream on the next 4-byte boundary, zero bits after the last code; an encoder doing that writes all
      6,521 on-demand chunks of the four discs byte for byte.
- (data and code, 23 Nov 2026; `Work/tmp/unitymodels/spiriel_*.py`, keys decoded with `tools/data/x8model.py`) **S1's
  Spiriel is in S3's halberd sub-models.** A party sub-model's slot is the weapon type's place in the character's list
  (X014 `x014_model_of_unit` 0x06098AC8: character x 16 + tier x 4 + X002 export 64; Spiriel's types 0x0C Rapier, 0x16
  Halberd, 0x20 Mace, so slot 1 is the halberd: X8PC53X.BIN entries 1 (tier 1) and 4 (tier 2)). Against S1's X8PC784
  (monster 0x54 and, by S1's compare chain, 0x80; its on-demand keys read from S3's own X8PC784, whose first four chunks
  are S1's byte for byte and which adds the two on-demand chunks S1's file lacks), bones mapped S1 k -> S3 k (k < 2) and
  k + 2 (S3 inserts two hip bones), sampled per frame:
  - S1's **Counter** 0x70 (frames 295-335, hit 308, dust 310, distance 0) is S3's halberd **Special 1** 0x80 (the same
    window and commands, distance 62): every one of the 22 bones' rotations and positions the same (0.0 degrees, 0.00
    units; only the scale channel has one key less).
  - S1's **Special 1** 0x80 (frames 140-295, distance 87, 14 hits from 215 to 240, the special her critical shows) is S3's
    halberd **Special 3** 0xA0 (the same window and commands, distance 0) re-keyed: other frame lists, rotations apart by
    up to 41-53 degrees on most bones (160 on bone 15).
  - Attack close (50-140, distance 68), Idle, Hurt, Block: the same windows and commands; Attack close's keys equal but for
    bones 17-18 (15 and 32 degrees). The rapier and mace sub-models (entries 0, 2, 3, 5) match none of S1's clips.
  So S3 keeps a halberd counter for her, under another id: S3's file has no 0x70, and `x014_anim_pick` (0x06089908)
  falls a missing 0x70 back to 0x30, so S3's party Spiriel counters with her attack. X013 `x013_special_side` (0x06083AAC)
  gives a monster's scene the id by where its special sits: S1's Spiriel (records 0x54 Tornado, 0x80 Death Drive in
  slots 0-2, Counter 0x02 in slot 3) plays 0x80 on a critical and, with no special shown, 0x70 on a counter. On S3's file
  unchanged those would be the counter clip and the attack. (S1's Garosh, X8PC790: the windows of S3's X8PC36X entry 0,
  tier 1 with the bow, which adds Counter and Specials 1-3; on Definitive S1 his three on-demand clips had played his
  first animation, the port's `s1_model` having no chunks for them.)
- (data and code, 23 Nov 2026; run in Beetle: SCENARIO_BANKS.md 16.4) **A party sub-model can serve as a monster's model file.** One container of an X8PCnnX pack
  (X014's pack row c at 0x0609AA00 {file, entry size, entries' mask}; the entry = the mask's bits below tier x 4 + slot, at
  entry x size) is a monster X8PCnnn file as it stands: X014 loads a monster model's whole file (`x014_preload`
  0x06094854, `s1st_queue_load_r`) and an on-demand clip at its offset in the file (`x014_anim_load` 0x06095424: a pack's
  entry x size + the offset, a file of its own the offset alone), so the chunks' offsets hold. The weapon part list (list 1) is drawn with
  pose 1 (`x014_weapon_pose`: 1 for every model from 0x2000). The battle tests passed (SCENARIO_BANKS.md 16.4).
- (data, 27 Oct 2026; all of S3's party sets, revised the same day) **Map sprite frame order.** A
  set's frames run pose after pose, each pose a frame per direction (SSE, ESE, ENE, NNE, then S and
  N in 6-direction sets; the entry's byte +6 is the count); the scripts' frame numbers are pose x
  directions. **Layouts vary by character**: field sets (X022 variant 1) of 32, 36, 40, 44, 48, 64
  or 66 frames, battle figures (X007 variant 1) of 30, 42, 47, 48, 54 or 72, all battle figures in
  6 directions, field sets in 4 except tier-2 leaders' and CBW's (66). The commonest field layout
  (32 sets, e.g. CBF07) has 11 poses: script 2 the walk 0, 2, 3, 4, 2, 1 at 5 ticks (pose 2
  standing), script 1 the idle 2, 5, 6, 5 (6/4/4/4), 3 nodding 2, 7, 8, 7, 4 shaking 2, 9, 2, 10
  twice; the commonest battle layout (52 sets) the same walk and the idle 5, 6, 7, 6. Others put
  the standing pose at 4 or 5 and the walk elsewhere (16 field sets play 2, 4, 5, 6, 4, 3), and
  flyers' sets (30 / 36 frames) play 0-4 back and forth. Synival's definitions name the
  commonest pose 2 Walking 2 (Walking 1-5, Idle (Field) 1-2: Arthur's, 43 sets) or Idle (Field) 1
  (Walking 1-4, Idle (Field) 1-3: Julian's, 27 sets); flyers' moving poses are Flying. (data, 28 Oct
  2026) A definition's named animations (frames, durations) match a set's scripts one to one, which
  gives each frame-table pose its name: Synbios's tier 0 battle set is Walking 1, Walking 4, Idle
  (Field) 1, Walking 2, Walking 3, Idle (Battle) 1-3; his tier 2 battle set Walking 1, Walking 5,
  Walking 2-4, Idle (Battle) 1-3; his tier 0 field set Walking 1, 4, Idle (Field) 1, Walking 2, 3,
  Idle (Field) 2, 3, Nodding 2, 1, ShakingHead 1, 2 (`tools/randomizer/setjson.py`). Variant 0
  sets hold 12 frames (18 in 6 directions); in 310 of S3's 363 party tiers every one of them is a
  copy of a variant 1 frame, in 47 the small set is its own art and in 6 another size. Frames are
  2-byte aligned (half start at 2 mod 4, each padded to an even length); a party set's entry, scripts and frame
  table come before its frames, except in 10 of S3's 726 party sets, whose frame table follows the
  frames (`tools/randomizer/chpenc.py` re-encodes all 726 to the same frames, none larger). Frames
  use 0x7FFF (the decoder's fixed index 0x7F), VDP1's end code in 16-bit sprites: in Julian's first
  battle frame 2 lines start with two of them, 38 have one followed by drawn pixels (our reading:
  one is not drawn, two end the line; not checked in game). A PNG frame can't carry it, so the
  randomizer's frames have transparent 0x0000 there.
- (Beetle, 27 Oct 2026; `tools/randomizer/packart.py`) **A party row takes a monster's sprite
  layout.** Gracia's X007 row with the Imperial Knight's HUD figure (ENEMY.CHP, 28 frames in 4
  directions, 3 scripts) as tier 1's full set and its map set (ENEMYS.CHP, 12 frames, 2 scripts) as
  the small one, frames replaced: the unit draws on S3's first battle map like the 6-direction
  party sets (seen from the back; S and N facings not checked). Monster sets are cut out of their
  regions as one-entry sets (`chpenc.extract`); a party newcomer's X8PC sub-models at another
  stride (0x2D000 in Julian's file, 0x49000 for a centaur in Gracia's) play in combat.
- (code + Beetle, 28 Oct 2026; `tools/randomizer/packart.py` tier_filters) **A set entry's byte +0x0A is a
  class-tier filter.** X005 0x0603D194, called for each entry of a sheet X005 export 9 registers, skips a
  character's entry (id 0-59) whose byte is neither 0 nor the character's class tier (X002 export 37: 2
  above class 71, 1 above 31): no slot, no relocation of its tables, so the unit draws nothing. A match
  takes the id's slot (0x06042AF0[id], reused when set), so a later entry overwrites an earlier one. S3's
  party rows: tier 0 sets 0 (two are 1), tier 1 sets 0 or 1, tier 2 sets 2 or 0. Sheets hold one character
  at several tiers in 9 cases (XFEDEND.CHR character 29: 0, 1, 2). A set moved to another tier keeps the
  byte of the set it replaces: Max's P1 set built on Synbios's tier-2 set (2) in Julian's tier-1 row left
  Julian invisible on battle 301's map (the set loaded at 0x0028D310 with its file offsets unrelocated,
  no VDP1 command for the unit).

- (verified) **Dialogue faces beyond 300**: X022 reads its face table
  (0x060765B0, 300 x 12 bytes) through four literals (0x06073D60, 0x06074C30, 0x06074CB4,
  0x06074D3C) and refuses faces above 299 in four functions (limit words 0x0607391A, 0x06074C2A,
  0x06074CB0, 0x06074D36: the dialogue face routine 0x0607388C, the loads 0x06074BB4 / 0x06074CC0 and
  slot 98 0x06074C44, which returns -3 out of range, -1 no file), so more faces need the four literals pointed at a
  bigger table and the four limits raised after every X022 load.
- (verified) Character records: "Unit records" under "Memory map and modules" (+0x98: 0 = not in this battle, the
  table, | 0x80 placed but hidden until a script brings the unit in). Names: X5JINMEI string 0x13A + id.
- (verified) **S2 has two Julians**: id 7 (S3's, unused by S2's scenes) and id 0x1F (the one S2's
  scenes and battles use); S2's Gracia is 0x28. S3: Julian 7, Gracia 0x1F. Ported S2 scenes are
  remapped (`tools/port/charmap.py`, `PORT_S2.md` §12).
- (verified) **Names in dialogue**: message code 0x11 P prints character P - 1's name from its record
  (so a scenario port must keep the records' names or rewrite the codes). Ids 0-59 have the same
  names on S2 and S3 except 0x1F, 0x28 and 13 S2 story names at 0x2B-0x3A (`PORT_S2.md` §12).
- (verified, 14 Oct 2026) **X022 12 `join_force2(c1, c2)`** shows message 0x3A, which on S1/S2 names both
  characters ("... and ... join the force!") and on S3 (where nothing calls it) only one; S1's opening
  joins Masqurin and Grace with it. **X014's combat scenery** table (literal 0x060904A0) and model
  tables can only be redirected while X014 is in memory: at a battle's start it often is not (cold
  boot), so a change must be made through X014's scenery lookup (0x06090468) instead.
- (verified) **Actor → portrait** (X002 slot 67, S3 0x0602B918): 0x800 | n → face n; actor 60 (the
  group's adviser, corrected 16 Nov 2026: "The data library, X002") → by +0x102: 1 → 0xF6, 2 → 0xF0, 3 → 0xB4 while
  game state +0x18 (the battle id) is above 93, else 0xD9; character c ≤ 59 →
  **c + 60 × tier**, tier from X002 slot 37 (class byte +0x78: > 71 → 2, > 31 → 1, else 0); actor 61+
  → the NPC table 0x0602D3B0 (**6-byte entries {s16 key, u16 face, u16 face}**, key = the actor's
  sprite data +0x22, ended by -1; slot 67 steps 6 at 0x0602B9CA and reads the u16 at +2 + 2 x r11,
  corrected 14 Oct 2026). S2 (0x0602B614): the same with one promotion tier (c or c + 60) and its own
  NPC table 0x0602CD14 in **4-byte entries {s16 key, u8 face, u8 face}** (steps 4 at 0x0602B686), as S1's
  (0x0602B20C); a ported bank's table must be widened.
- (code + Beetle, 15 Oct 2026) **NPC portraits in battle cutscenes.** X002 slot 67 looks an
  actor 61+ up itself (0x0602B998 -> the X007/X008 export 0x0605450C) and keys the face on the object's
  sprite data (+0x58 -> +0x22) when its +0x5C low nibble is 1; generic soldiers (no face key) speak without one.
- (verified) **Face → file**: X022 table 0x060765B0 (S2 0x06075754), 12 bytes per face {u32 file id,
  0, size}; face ids above 299 are refused (X022 slot 98). S3: faces 0-179 are three tiers over
  KAO000-KAO059 (the file holds every tier), NPC faces from 180 (KAO060 on); 21 slots have no file
  (263-279, 293-296; entries all 0xFF). S2 (256 entries): characters 0-40 (+60 promoted) over
  KAO000-KAO040, NPC faces at 120-167, 180-198, 220-225, 250 and 255 (KAO041-KAO112); 16 of those
  files have no identical S3 file. The S2 and S3 NPC tables share no key → face pair: with S3's
  tables a ported S2 scene shows promoted characters or nothing for its NPCs (`PORT_S2.md` §13).
- (verified) X022 is loaded with the field scene's modules (X002 0x0602CC98, just before
  `scene_load(1)`) and, in battle, by X002 slot 68 (cutscene begin; ported battle scenes that load it
  themselves call slot 68 right after). Its face table is the file's last 3,600 bytes.
- (verified) Scene code keeps function addresses in r8-r14 across calls (`jsr @r8` many times after
  one load); static tools that resolve call targets must track them per function.

## Scene table and scripts

- Scene table rows (16 bytes, 8 halfwords: location, X1, battle id, X5, music, MPD, front mode (copied to game
  state +0x103), CHR), pointer at 0x06030260 ("Scene loop rows" below), X002 scene loader 0x0602CE78; warps
  `PORT_S2.md`.
- (verified, 9 Nov 2026, decomp lockstep) **Scene 168 (X1RYUTA) calls X006 at a stale address.** Its start
  (`sc_scene_start`, 0x0605ECEC, called from 0x0605ED68) ends with its light fetch (0x060602B8), which calls
  0x06044550: inside `x006_gouraud_set` (0x0604452C), past its set-up, where it copies 8 bytes from the stack to r4's
  address (whatever r4 holds), adds 8 to r15, pops pr and returns. Entered there it eats the light fetch's and the
  start's saved return addresses and returns into the function above 0x0605ED68, leaving that function's saved r8
  and r9 on the stack. So 0x0605ED68's two task adds (0x0605F7C4, 0x06060304, priority 0x100) never happen, and the
  light pointer isn't stored. Every other scene's light fetch calls `x006_light_get` (0x06045E2C), so this scene was
  probably built against an older X006. Code that changes the stack depth here (a tail call) changes where it
  returns: the decomp keeps the call (`NO_SIBCALL`). In `BUGS_AND_FIXES.md` §1.
- (verified, 13 Oct 2026) **Scene changes.** A scene asks for one by writing to the field state's +4
  (0x060304B0, pointer at 0x0602A06C); X008's field loop takes it only while it runs (not while the
  scene's event script, a message window or the field menu holds the game) and clears it. (verified
  14 Oct 2026, `emu/story_run.py`: with the player in control and the menu closed, an exit id written
  there is taken on the next frame, like walking onto the exit.) Field state **+0x0B** (0x060304BB)
  is 1 while the field menu is open, which only happens with the player in control: in S1's
  X1OP103 it first appears 554 frames after the opening's last message, never during the 18,800
  frames of cutscene before it (confirm tapped every 40 frames throughout). X002 0x0602C6F8 (slot 2)
  resolves it: 999 keeps game state +0x10/+0x12 as the scene set them (scripted changes write scene
  and entry, then 999); 0x309 = scene 1 entry 2 (title); otherwise the current scene's section of the
  warp table (header +0x18) is searched for the exit id (or 63 = any), skipping entries whose guard
  flag (bits 26..15, 0x7FF = none) is **set**; no match = the section's first entry, entry 0. The
  loader (slot 1) is then called from X002 0x0602C904 / 0x0602CB30 (phase 0) and 0x0602CC9E (phase 1).
  X002 70 (prefetch_exit, 0x0602D15C) resolves an exit, calls the loader with phase 0 for the
  destination and restores +0x10/+0x12, so anything keyed on "the scene being loaded" must skip that
  caller.
- (verified, 13 Oct 2026) **Movies** (Sega FILM 1.09, Cinepak, raw PCM audio; `DISC_BUDGET.md` for
  the placeholders). S3 X002 0x0602D1D0 (boot and attract loop) loads X009 (0x1CC) at 0x06037000 and
  calls it with (file, skippable): SEGALOGO (0x1AD, 0) from the second pass on, F33OP (0xC8, −1) every
  pass; byte 0x060214D0 nonzero skips both. X009 (Sega's "CPK Version 1.25") loops until the movie
  ends, an error, or Start (only when skippable): **no timeout**, so an empty movie hangs; it honours
  a sample's duration. X1ENDING loads X049 (0x1E6) at 0x06048D00 and calls X049.0(file, sector offset,
  …) per clip; X049 returns when a clip ends (at most 5,400 frame-waits) and picks its display path by
  width × height (> 0x5000). S3's ending (F33ED, 0xC7, 8 clips joined on sector boundaries) plays
  offsets 0, 0x2343, 0x5AA6, 0x7E00, 0xAFD8, 0xD16E, then 0x10962 or 0x12912 by flag 0xCF1; its length
  comes from the credits task (0x0605EF18, list 0x0606083C; the `*` line sets 0x0606307C). S1's
  X1ENDING plays a table of (file id, parameter) pairs (END01–33, END23 unused), S2's a table of (sector
  offset, parameter) into EDCPK.DAT. X039 is a PCM voice-stream player (X1EPILOG, VOICEEG.DAT), not a
  movie player.
- (code + Beetle, 23 Nov 2026; `decomp/s3/x049_own.c`, `decomp/s1/scenes/x1ending.c`) **The two players' calls differ.** S3's X049
  export 0 (0x06048D00 -> mvp_play 0x06048EFC) takes (file, start sector, texture owner, x, y, end mark); S1's own X049 (S1 file
  0x166, 27,748 bytes, loaded at 0x060A0000, play routine 0x060A028C) takes (file, texture owner, x, y, end mark), no sector, and
  S1's X1ENDING calls it 32 times from its table at 0x060610BC (S1 disc; 0x060610E4 in the port's file). S3's player decodes a
  small picture (<= 0x5000 pixels) into a buffer whose address is a data word of the module itself, 0x0604F384 (0x060AA000), with
  its stream buffers at 0x0604F388 (0x060B8000, 0x21CC bytes) and 0x0604F38C (0x06078000, 0x32000 bytes): S3's X1ENDING has
  nothing else there, S1's has its credits font (0x060B0000-0x060B5F00), so the first 44 glyphs (0x20-0x4B) were overwritten.
  The player's file handle (0x0604F3A4 -> a GFS handle) holds the opened file's id in its fourth word, its start (sector + 150) and its size in the fifth and sixth.
  END01-END33 are 160 x 112 films (S1 file ids 0x78-0x98, END23 not in the table); SCENARIO_BANKS 13.3.
- (Beetle, 26 Nov 2026; `tools/video/cinepak.py`, `emu/film_play_test.py`) **What the film player takes (compact films).** The discs' own encoder
  used only V4 blocks (a 0x30 / 0x31 chunk whose mask bits are all 1, 4 index bytes a block), an empty V1 book (a 4-byte 0x22 chunk), 256-entry
  V4 books (0x20, 6 bytes an entry: 4 luma, signed u, v), key frames with 2 strips of 112 lines (the second strip's books empty chunks:
  it inherits the first's) and a key frame about every 5th. X009 / X049's block decoders (`mv_blocks32` 0x0603CF44, decomp/s3/x009_p4.c)
  take V1 blocks, skipped blocks (0x31), partial books and a second strip with its own full books as well: a 150-frame stretch of F33OP
  re-encoded that way played in Beetle frame for frame (every sampled screen equal to the decoded frame, error 0). **One rule it
  needs:** every chunk starts on a 4-byte boundary. The player steps `p += chunk length` and reads the next header as a halfword, so
  a block chunk with an odd number of V1 index bytes (V1 blocks are 1 byte) sent the SH-2 into an address error: the picture stopped at
  frame 0 and the audio ring replayed one buffer. The encoder pads each vector chunk to 4 bytes. F33OP's film: 320x224, 15 frames/s
  (STAB base 600, 40 ticks), audio 8-bit stereo 22,050 Hz raw (FDSC bytes 21-25: 2 channels, 8 bits, rate 0x5622), audio chunks of
  22,048 then 11,024 bytes interleaved; F33ED's 8 clips: 240x112, 29.97 frames/s (base 2,997, durations 99), no audio (the music is
  CD-DA); about 7.7 KB a frame, nearly every frame a full one.
- (Beetle, 26 Nov 2026; `emu/s3_ending_films.py`, films_end_compact5) **S3's X049 with a wrong sector offset, and its picture.** On an
  image whose F33ED.CPK was the compact copy (49,006,592 bytes, 23,929 sectors; the handle's sixth word said so) but whose X1ENDING
  still had the disc's offsets: the calls at 0x2343 and 0x5AA6 (inside the copy's clips 1 and 7, 0-based, not a FILM header) returned after one
  frame with the handle's first two words 0 and 2 (1 and 1 on a clip that plays); the calls at 0x7E00, 0xAFD8, 0xD16E and 0x10962,
  past the file's end, each played the file's first clip from its start (4,775 frames between the player's mode 1 and its end, as the
  call at offset 0). Nothing hangs: a wrong offset shows the wrong clip or none, so a test must look at the picture. The picture:
  240x112 drawn 1:1 at x 45..284, y 12..123 of Beetle's 330x224 frame (the credits below it); its colours are about 0.89 x the
  Cinepak decoder's RGB (Y + 2V, Y - U/2 - V, Y + 2U) - 2 per channel, white at 224 (RGB555 on the screen; tools/video/cinepak.py's
  frames matched every shot of the first clip to mean squared error about 5 after that fit).
- (verified) **New game:** each disc's X002 game reset (slot 10) clears the state and starts at a
  fixed scene: S3 0x2B entry 4 and S2 0x2E (X1OP201) entry 1, both after calling the character set-up
  overlay at 0x06078000; S1 0x26 (X1OP101) entry 1, then S1 X002 0x06028E70(0) and leader byte 0.
- Dialogue banks (X5) and message ids: `TEXT_BANKS.md`. In dialogue strings {0003} breaks a line,
  {0001} starts a new page, {0005} pauses, {0002} ends the message.
- (verified, 12 Oct 2026) **Field scene header** (9 slots of 12 bytes from 0x0605E000): 0 init,
  1 talk table, 2 warps, 3 actor placement, 4 entry points ({s16 id, s16 flag, s16 x, y, z, angle,
  …} 16 bytes), 5 scene-start event (runs before the engine fades the scene in), 6/7 scene-object
  lookup, 8 place-name list. **Talk table**: 12-byte entries {u32 key, u16 condition flag (0xFFFF
  always), u16 0, u32 action}, ended by key 0xFFFF0000; key < 0x10000 = actor id, action = message id
  or handler address (a void function); other keys: map-cell interactions, treasure (action
  0x01000000 | item), HQ members (0x0101xxxx). (14 Oct 2026, all four discs' field scenes) message
  actions occur only under actor keys and are 0x100-0xFFFF; 0x0101xxxx keys carry small indices, and
  S1's HQ-type scenes (X1FURAIN, X1HNSN00) put 0x34-0x43 under actor keys. A port that shifts a
  bank's dialogue ids has to shift these too. X008 copies the pointer to 0x06023AA0 + 16 at scene
  start. **Actor placement**: 24-byte records {s16 code (≤ 59 = that character, else a sprite id),
  u16 flag, u32 object script, fixed x, y, z, u16 angle, u16 0}, ended by −1; others get actor ids 61,
  62… in order (S3, S2 and the PD: every NPC record takes an id, placed or not; S1: only the actors
  placed, below). When a room's on-enter event calls cutscene_start, its cast replaces the room's
  people for the visit: the room's other events see the cast's ids (27 Oct 2026, from the speaker
  tags: in S1 X1MARO2 actor 61 says "Tristus:" and 62 "Margaret:", on enter's table 0x88, 0x89;
  the room table's 61 and 62 are both 0x87; S2 X1GURABI likewise).
  Scenes use memory past their file (zero-initialised data) and must end below
  0x06068000 (X011/X021). Engine calls scenes make: `SCENE_API.md`; the event compiler: `SCENE_COMPILER.md`.

- (code, 27 Oct 2026; the scene editor's Town tab) **Talk tables**: X008 0x060563E4 tests a talk or map table
  row's condition: -1 always, 0x1000 | f while flag f is set, f while it is clear; the first row that holds is
  used. The current table is switched by story stage through X022 slot 10 ("Talk tables switched by story
  stage", below).

## Scenario 1's engine (US V1.001; `PORT_S1.md`)

- (verified) Module addresses: X002 0x06028800 (S3 0x0602A000), X003 0x06034B00 (0x06036800), X005
  0x0603DC00 (0x0603C900), X007/X008 0x06056000 (0x06054500), X022/X012 0x06070000 (same). S1's
  X022 numbers 66 of its 90 slots differently from S3's. Current-message global 0x06022144.
- (code, 15 Oct 2026) **Actor numbering differs from S3's.** S1's placement (X008
  0x0605767C, X007 0x0605C29E; S3 X008 slot 2 0x06055FE8, X007 0x0605B67C) tests a record's condition
  first (-1 always, 0x1000 | f flag f set, f flag f clear) and only then gives an NPC record (code >
  59) the next id; S3's, S2's and the PD's take the id first and then skip the record, so an actor
  left out still uses up its number. S1's scenes name actors by S1's numbers. X1BALSA (Balsamo) shows
  it: on the first visit (flag 0x400 clear, 0x408 clear) its cutscene moves actor 73, S1's 13th actor
  placed (the 18th record, code 0x52); S3 counted the 13th record, which needs 0x408, so X022
  actor_get (slot 28) gave its dummy object 0x060773C0 and the cutscene faulted reading through it
  (X1BALSA 0x0605EC5C, the S1 story run on unified70). The faults blamed on "blank story flags" in
  the smoke tests (`PORT_S1.md`) were this. S3's look-ups by actor id over the remembered lists
  (0x06023AA0[0..3]; X008 0x0605637C) count records the same sparse way.
- (verified) Scene files load at **0x0605F000**. Field header: 7 slots (0 init, 1 talk, 2 actors,
  3 entry points, 4 start event, 5/6 object lookup): S3's 9 without warps (slot 2) and place names
  (slot 8). Battle header: 31 slots, battle tables through +0x18, up to 72 units per table.
- (verified) **Warps** are one table in X002 (0x0602DBB8: 785 words, 154 sections headed by the
  scene number), read by 0x0602A630, which is S3's resolver with the table taken from X002.
- (verified) Scene table at X002 offset 0x47A4, 173 rows, S3's 16-byte layout.
- (verified) X005 slot 5 (0x0603ED48): set an object's script (obj+0 = script; clears +4, +95, +99,
  +100 and the sprite's +67). S3's X005 has the same export at the same slot (0x0603DBD4, `obj_set_script`;
  corrected 19 Nov 2026 from the decomp and `SCENE_API.md`: an early note said S3 had none).
- (verified) X008 slot 10 points at each character's field sprite parts: 60 x 52 bytes {u32 file id,
  then per promotion tier {offset, size} pairs} (0x0605C250). S1's HQ-type scenes load every force
  member's field sprite with it, downward from 0x00290000 (as S3 allocates party sprite sets).
- (verified) X008 slot 21 (0x060574D4) loads character c's field sprite (r5 = 0: at once through
  1ST 0x060129FC; 1: into 0x002E8000 through 1ST 0x06012758 with a callback) from a 60 x 52-byte
  table at 0x0605C660 indexed by c. **S3 keeps the function unexported** at X008 0x060559E4 (same
  arguments; its scene start, X008 slot 0, loads the leader with it): a table at 0x0605B0F4 of 60
  28-byte entries {u16 character id, u16 file id, per promotion tier {u32, u16 sector offset (x
  0x800), u16 size (x 16)}}, tier from X002 0x0602A1BC, loads through 1ST 0x060124DC / 0x06012238.
- (verified) X003 slot 10 (0x060357CC) returns a cleared 48-byte display record or 0, from a ring of
  256 at 0x0603A360 (cursor 0x060395F8; free when +4 is 0). **S3's X003 slot 10** (0x0603757C) keeps
  the contract with a free list (head 0x0603C1C0, tail 0x0603C1C4) over a pool from *(0x0603AF7C) to
  *(0x0603C2F8), returning records whose +4 is 0 to the list first. Slot 11 (link the record into a
  list: +4 = r6, clear bit 15 of +46) is byte-identical on both.
- (verified) Sprite sheets (CHR) have S3's format. Portraits: X022 face table 0x060755BC (256
  entries; characters below 120, NPC faces from 120), NPC table X002 0x0602B20C; S1 KAO024.DAT is
  Benetram's portrait where S3's KAO024.DAT is Waltz's.
- (verified) Character names sit at string 0x137 of every dialogue bank (S1 has no X5JINMEI);
  monster names from 0x44A.
- (verified) **Map files (MPD)**: chunk directory at file offset 0x2000, {u32 address (the file at
  0x00290000), u32 size} per chunk; header flag byte (header word 0, top byte) bit 0x02 = streaming
  map. S3's X006 (0x060442A0) takes a streaming map's models from chunk 1 (0x0029210C) only when bit
  0x80 is set, else from chunk 20 copied to 0x060A0000 (+0xA0/+0xA4 of the map state). S3's
  streaming maps: chunk 1 empty, surface block (0xCF00 bytes) in chunk 2, models in chunk 20 (45
  maps), or 0x80 with models in chunk 1 (14). The two layouts differ in where the table is meant to
  be: with 0x80 (and on still maps) chunk 1 is read in place and its PDATA pointers are 0x0029xxxx;
  chunk 20 is copied to 0x060A0000 and its pointers are 0x060Axxxx. X006 0x06044280 copies chunk 20
  whenever its size is non-zero; the surface block's address comes from chunk 2's directory entry
  (X006 0x06044308, base 0x060A0000 when chunk 2 is empty), and the chunk directory pointer is
  0x060486F0. Model entries are 60 bytes: 8 PDATA pointers chosen by distance, then position (+0x20),
  angles, scale, +0x38, flags +0x3A (X006 0x06044C78 loop).
- (data + SF3Lib, 17 Oct 2026, agent; `tools/mpd/mpd_render.py`) **MPD layout for a top-down render**,
  checked on all 341 maps of the four discs (S3 98, S2 119, S1 109, PD 15): world x, z in map units (32
  a cell, 0..2048), height up-positive (heightmap byte / 16 = cells). Model records hold the **negated**
  world position (-x, -height, -z) (SF3Lib Tile.cs). The event grid is SF3Lib's "EventIDRows" at chunk 5
  +0x6000 (this file's 0x060B8000); bytes also have types 0 (with an id), 4 and 6, not described above.
  Collision walls (points and lines) are in the model chunk's header. Surface tiles: unrotated, a
  texture's top edge is on the high-z side; rotation 1 = 90 degrees anticlockwise, 2 = 180, 3 = 90
  clockwise, then the flips (S3/PD only; rotated tiles occur only on maps with header byte 1 bit 0x02).
  Still maps (rooms, towns) have no surface tiles: their floor is the scroll plane (flag 0x0400 repeated
  / 0x1000 tiled). Disagreements with SF3Lib to check: it calls byte 1 bit 0x02 "has surface texture
  rotation" (setter inverted; this file: S3 per-vertex light) and applies rotation by scenario; it reads
  S1's word bit 0x2000 as a skybox (S1's X006 never tests byte 0 bit 0x20); it reads word 7 (+0x1C) as a
  gradient table (S2+) and puts the 8-bit palette-3 texture list at word 18 (+0x48), where this file
  says word 7's list.
- (verified) **Map light ramp**: header word 1 points at 32 colours (the Gouraud ramp, e.g. 0x1D07 …
  0x5AF6 grey); X006 copies it to 0x060488D6 (S1 0x0604A1F0) scaled by slot 13's factor and writes
  it to VDP1 (0x25C7FF00); map polygons are RGB textures with Gouraud shading from it. **S3 adds a
  tint at map load**: the three s16 at header word 3 are added to every ramp entry (X006 0x060440F6
  -> 0x06046760, clamped; slot 25 = the same at run time). S2 and S3 maps hold small tints or zeros;
  S1's X006 never reads word 3 that way and 47 of S1's 109 maps hold other values there (HEYA1
  (486, -1, 485): pink rooms; HOME (-1, -1, 43): purple). The port points word 3 of S1 maps at a
  zero triple (`mpd.zero_tint`). Palette 3 (word 17 -> CRAM +0x600 when word 7's list is empty) is
  separate; S1 never writes +0x600.
- (verified 14 Oct 2026) **Map light direction and the per-vertex light cache**: header word 2 points
  at two s16 angles; X006 copies them to 0x060488D0/D2 (S1 0x0604A0B0/B2) at map init, and slot 11
  (0x0604716C; S1 0x06048F14, the same code) rotates (0, 0, 1) by Y = D2 then X = D0 into 0x060489C0
  (S1 0x0604A340) and fills a per-vertex light cache (0x060489A0, 0x1081 bytes) through 0x06046660
  (S1 0x0604850C). S3's battle scenes may set their own ramp and angles (X1BTL302: X006 0x06043E20 per
  ramp entry, angles 9125 1788 to struct +32/+34, then 0x0605E648(-4, -6, -16)), so a later battle's
  state can hold an earlier one's values. **S2/S3 add a back-light step**: with bit 0x20 of the
  header's first byte set (S3 X006 0x060466AC), vertices facing away from the light get lower
  indices. S1's light function has no such step and S1's X006 never tests the bit (it tests byte 0
  bits 0x01/0x02/0x08/0x10/0x14 and byte 1 bits 0x04/0x80), but 51 of S1's 109 maps set it: on S3's
  engine S1 battle 1 (BTL01, header 0x27) came out dark (like S3B1's dusk), every cache entry 0.
  Cleared, S3's cache equals S1's own (both builders run in sh2emu on their own states; S1 natively:
  shading mean 16.2-16.6 out of 32 in battle 1, ours 13.9 before). The port clears it for S1 maps
  (`mpd.clear_backlight`). Byte 1 bit 0x02 (S3: per-vertex light per polygon, 0x0604739E) is set on
  108 of S1's and all of S2's maps and matches what their engines always do; left alone.
- (verified) Text variables in dialogue (X003): S1 prints string base + value with var 1 character
  (record) or monster (0x44A + n), var 2 item 0x34A, var 3 class 0x19C, var 4 spell 0x316, var 6
  place 0x593, var 7 ability 0x4D7, var 8 0x182 (S3: class 0x19F, spell 0x4D2, place 0x20A, ability
  0x71B, items 0x51C). Ported banks carry S3's shared range (`x5port.py`), so S1 values print S3's
  names: classes, spells, abilities and items share ids except S1's Gladius (66), Dark Rapier (124)
  and Pulsar Shot (195). The "Railhead Indoors 1"-style banner on entering a scene is the
  location banner (place string 0x593 + scene number).
- (code + verified, 15 Oct 2026) **The location banner** (S3 X008 0x060554C8): on entering a scene
  with event flag 0x12F set, X008 clears the flag (0x0602A0A8), sets message variable
  6 to the scene number (0x06036914(scene, 6)) and opens message 0x139 ("[place]") at (0xA0, 88).
  Flag 0x12F is set by X002 0x0602D088 (S1 0x0602AF00, the same rule) at every scene change whose
  scene-table row has another location (row +0) than the last one: entering a town from the
  overworld, a battle's aftermath in the town (S1's Saraband after battle 1). The same change clears
  flags 0x300-0x37F (location-local: S1's room flags 0x300-0x303); every scene change clears
  0x200-0x2FF. X003 prints
  variable 6 as message base + value, the base a literal at X003 0x06039BE4 (0x20A, S3's places).
  So an S1 scene on S3's engine shows S3's place for the same scene number ("Destonia Factory" in
  Saraband) unless the literal is pointed at S1's place names.
- (data, verified 15 Oct 2026) **Stats rows** (X033 0x06079030 and the X031 copy, 123 bytes per
  character x class; SF3Tools `Stats.cs` names):
  * +0x02, +0x0A, +0x12, +0x1A, +0x22 per stat (HP, MP, AT, DF, AG): a promotion bonus, then 7 curve
    values, the stat at levels 1, 5, 10, 12/15, 14/20, 17/30, 30/99 (unpromoted/promoted rows). The
    level-1 value is the base stat.
  * +0x2A: 12 spells {learned at, spell id, level}. +0x4E: 4 weapon slots x 3 specials.
    **Learning** (X033 0x060789BC, code read 16 Oct 2026): every level-up, including the 0 -> 1
    of creation and promotion, walks all 12 entries and applies each one whose learned-at level is
    at or below the new level (record +0x13), so missed entries catch up. An entry never lowers a
    known spell's level. The record holds **3 spells** ({id, level} at +0x24, +0x26, +0x28); a
    fourth distinct spell is ignored. Entries of a tier left before their level are lost, which
    is why the game repeats late unpromoted entries early in the promoted row (Masqurin: Blaze 3
    at U15 and P4). Promotion needs level 10 (first) or 20 (second).
  * +0x5A: luck, move, turns, HP regen, MP regen.
  * +0x5F..+0x66: resistances Earth, Fire, Ice, Spark, Wind, Light, Dark, (unused), signed percent
    (S3 uses -20..30).
  * +0x67 **Slow %** and +0x68 **Boost %** (SF3Tools 'slow' / 'support'; S3 10..40, 10..50): set
    class copies them to record +0x4E/+0x4F, and X002 0x0602ADE0 lowers **defence and agility**
    (record +0x15, +0x16) by +0x4E % while record +0x9D < 0 and raises them by +0x4F % while it is
    > 0 (corrected 16 Oct 2026; an earlier note said attack/defence). The values follow the class
    type: mages 15/40, healers 20/30, ninjas 20/25, archers, monks and birdmen 25/25, cavaliers
    25/20, heroes and commanders 30/20, gladiators and machines 35/15 or 35/10, Thousand 40/10.
    They correlate with promoted defence growth (+0.82 / -0.83) and agility growth (-0.72 / +0.68).
  * **+0x69: an index into X013's per-element spell-bonus table 0x06086A40**, 8 bytes per row
    (Earth, Fire, Ice, Spark, Wind, Light, Dark, 0); S3 uses indices 0..48 (Masqurin 3/4/43, Noon
    13/48). Matched against the project's roster sheet's element bonuses. (data, 27 Oct 2026) The table has
    75 rows (0..74): the 60 characters' rows use 64 of indices 0..67, rows 68..74 are uniform (3, 6, 9,
    12, 20, 30, 15 for every element); from row 75 on is other data. Several rows repeat values.
  * +0x6A: movement type. +0x73..+0x76: weapon types, +0x77..+0x7A: accessory types.
  * (data, 16 Oct 2026) In every S3 and PD row, luck, move, turns (1), HP/MP regen (0), Slow/Boost,
    movement type, weapon types and accessory types are the same in all of a character's tiers;
    only the curves, bonuses, spells, specials, resistances and +0x69 change. No character has
    more than one row per tier.
- (data, 16 Oct 2026) **Spell records** (X002 slot 39 `spell_data`, 0x0602F16C + 20 x spell, 74
  spells): 4 header bytes {type (1 attack, 2 heal), ?, element (0 Earth .. 6 Dark, as in the
  resistances: Blaze 1, Freeze 2, Wind Storm 4, Heal 5, Demon King 6), ?}, then 4 levels x
  {range (high nibble max, low min, as items +5), area, MP, power}. Range byte 0 does not by itself
  mean the level is missing: Aura's level 4 is range 0, area 4 (everyone, around the caster). Blaze: MP 2/5/8/8, power 8/10/15/40; Heal: MP 3/5/10/20, power 15/15/30/255.
  Levels defined: Dispel 1, Keppyoudo 1, Bombardment 1, Blizzard (0x45) 1, Slow/Confuse 2, Demon
  King 2, Penko 2, Penn 2, Wind Storm 2, Wendigo 2.
  (data, 27 Oct 2026) A level is defined when its range, MP or power is non-zero; an unused level
  reads {0, 1, 0, 0} (Sleep's 2-4, Egress's 2-4). That rule gives every one of the 74 spells its
  level count in Work/roster/spells_s3.csv (tools/randomizer/roster.py Game.spell_levels).
- (code, read 16 Oct 2026) **Spell levels 3-4 for spells that only had 2** (the project's level-4 plan):
  * Header byte 3 (Rika's 'IconHidden') selects the damage formula in X013 0x06081AD8: 0 magic
    (0x06081B50: power = record[7 + 4 x level], element byte 2, magic bonus, resistance), 1 breath
    (0x06081C20), 2 fixed (0x06081CB4). Byte 1 picks damage (0) or heal (2) in 0x06081DA8. So damage,
    heals, summons, Soul Steal and Chant take any level's power from the record.
  * The cast level (0-based) is at 0x06087E94; only X013 reads it (33 sites). Status spells go through
    0x06085A18 by spell id: Support 0x06084D1C, Resist 0x06084ED8, Attack 0x06084F74 (+4 at level 1,
    +3 from level 2, added to the target's counter and clamped to +-5); Slow 0x06084E00, Dispel
    0x0608576C, Sleep 0x060855D0, Charm 0x060856A0 (no level test); Antidote, *Cure, Berserk
    0x060851B8 (level 1 vs higher); Confuse 0x06085458 (tests level == 1 on S3, > 0 on the PD: "X013 status 0x40" below). So levels 3-4 of these act
    as level 2 except for range, area and MP.
  * **Drain (0x10)**: level 1 drains HP (message 0x8D8), level 2 MP (0x8DA); levels 3-4 skip the
    drain (0x0608443C, 0x06084650). Needs code before Drain gets more levels.
  * Item spells use the same ids: the stat items' 'levels' pick the stat (*Raise 1: AT/DF/AG, message
    0x8DB + level; *Raise 2/3: 0x8DE + level). Spell animations (EFFECT.BIN) still need a test at levels 3-4.
- (code, read 16 Oct 2026) **Buff strength** (X002 stat recompute around 0x0602ADC4): the spells only set
  counters; the stat code tests them. Record +0x9C (Attack) non-zero: attack + **15** (immediate at
  0x0602ADCC); +0x9B (Resist) non-zero: every element resistance + **30** (0x0602AE9E); +0x9D
  (Support/Slow) > 0 / < 0: defence and agility up or down by the unit's own Boost % / Slow % (stats row
  +0x68 / +0x67); +0xA8 (berserk) non-zero: attack + record +0x14 again (doubled). So the spell records'
  power for Attack (15) and Resist (30) is not what the game uses, and the cast level only changes the
  counter (+4 at level 1, +3 above, capped at 5; X013 handlers in 'Spell levels 3-4').
  Making buffs scale needs the cast to remember a strength (per level from the record's power column, or
  per character) and the two immediates replaced by a read of it.
- (code, read 16 Oct 2026) **Blessing**: two spells share the name. 0x46 (target byte 3, heal type,
  Light, power 20/40) is the one the upgraded Staff of Besem casts on hit; 0x49 has the same numbers
  but targets enemies, and nothing in S3 or the PD uses it (items, weapon-spell rows, X019 monster
  spell slots, X033 schedules). Neither Gracia nor Jane learns Blessing in the game.
- (code, read 16 Oct 2026) **Spell range and area** (X012): 0x060733FC takes the level's range byte,
  max = high nibble, min = low nibble (bows use 0x32, Tremor 0x99). **Max range is limited to 3**: the
  range collector (0x06071AEC) and the AI's square search (0x0607277C) index the 4-entry diamond table
  0x0607B97C by it (radius 0-3: 1/5/13/29 squares); entry 4 is empty (no squares) and 5+ is other data.
  Tremor's 0x99 / Rockfall's 0x88 are markers for scene hooks (below). Min range works. The area byte
  (0x06072450..) indexes a shape table at 0x0607B9D8 (8-byte entries {pointer, count}; squares are
  3 bytes {dx, dy, w}, w 0 / 18 / 38-47 by ring, meaning unverified): 1 = one square, 2 = plus (5),
  3 = diamond radius 2 (13), 4 = everyone (count 0, handled in code); above 4 gets no targets. New
  shapes need a new table and a hook there; the AI's area search uses a second table, 0x0607B97C
  (1/5/13/29 squares). How to add shapes: `AREA_SHAPES.md`.
- (data, 16 Oct 2026) The export of Rika's spell editor used here is **Scenario 1's** table (X002 file
  0x4328, 52 spells, all equal); S2's differs in 1 record and S3's in 12 (Inferno, Shining, Resist,
  Charm, Drain, Chant, Negative Flash, Demon Breath, Chaos, *Meat, Tremor, Rockfall). Shining (S1
  an ally buff, S3 an attack), Drain (S1 status, S3 attack) and *Meat (S1 an enemy attack, S3 an item
  heal) changed meaning: S1/S2 content run on S3's table needs checking for them.
- (code, 16 Oct 2026) **Spell ids past 0x49**: an id is one byte everywhere (record
  +0x24..+0x29, X033 learn entries, item +0x16, monster slots); text code 0x15 masks it with 0x7F, so
  0x4A..0x7F are usable. Per-spell tables that stop at 0x49:
  * records: only `spell_data` (X002 0x0602C3C0, pool word 0x0602C3DC) reads 0x0602F16C; it accepts
    ids up to 0xFF. The weapon-spell table follows the records (0x0602F734), so they can't grow in place.
  * menu icons: 75 u32 offsets (74 + an end word nothing reads) in X011 0x0606B980, X021 0x06069FF8, X026
    0x0607D62C, X032 0x06090488, identical; pointer words X011 0x06068030 (export) / 0x06069108, X021
    0x06068030 / 0x060690A8, X026 0x060789CC / 0x06078C34, X032 0x0608D458. An icon is
    `0x002D0000 + 0x12A48 + table[id]`, decompressed by 0x06012FF8 to its own end (no size from the table).
  * combat effect: X014 0x06098F28 returns `table[(id & 0xFF) % 74]` (0x0609B0D0, s16 EFFECT.BIN slots)
    for a spell, `table[(d & 0xFF) % 37]` (0x0609B164) for a special (bit 0x8000); called through X014's
    export 0x060883B0 and pool words 0x060896E0, 0x06098FB0. 0x06098F94 returns 74. Spells share
    slots: Tornado/Wind Storm 33, Heal/Aura 32, Tiamat/Hell Dragon 21.
  * names 0x4D2 + id: X003 0x06039BDC (text code 0x15, id & 0x7F), X008 0x06059250, X011 0x06068F24
    (magic menu name and MP), X013 0x06083D00, X017 0x06089A90, X021 0x06068EC4, X032 0x0608D29C. Each
    adds the base to an id in a register for a text call. **Not** X012 0x06079504 / 0x06079954: those
    mov.w 0x04D2 words are stack-frame offsets in the AI's spell code (sp+0x4D2: 0x0607946C the chosen
    square, 0x0607986C the min range); patched as name bases, they make every AI spell decision write 16
    bits about 5 KB above its frame.
  * descriptions 0x35C + id (the magic menus' upper line; item descriptions follow at 0x3A6, so a new id
    showed an item's): X011 0x060694B4, X017 0x0608C998, X021 0x06069454, X032 0x0608D7E8.
  * the usable-spell lister (X012 0x0607792C) and the AI read record fields through spell_data, and X012
    keys on two id sets (agent read, 16 Oct): Soul Steal (5) joins the attack lists (0x060779B6,
    0x06077BD6; 50% pick 0x06079244), and ids 33, 38-41, 43, 45, 52-55, 62-65 have their power divided by
    the units hit when scored (0x06077142-82). The
    battle code also decides by id, below.
  Sweep of every code module (1ST, X001-X049, 44 scene modules; 16 Oct 2026): nothing else points at the
  records, X014's effect table, the four icon tables, or the 0x4D2 /
  0x35C bases (1ST's 0x35C hits are a structure offset). X044 0x0607CF78 is a second copy of X014's
  effect lookup (`id % 74`, its own table 0x0607E9D4) with no callers: dead library code in the
  equip-screen model module. The other `mov #74` immediates are coordinates, a 74% roll and X014's
  0x06098F94 count.
  Magic menu names: the font is proportional and about 10 characters fit before the 'MP' label
  ('Underworld' fits, 'Thunder God' and 'Dark Serpent' run into it).
- (code, 16 Oct 2026) **Spell effects keyed by id** (X013). Casts (0x06083D7C) and item / weapon
  spells (0x06083F64) pick a handler by record byte 1 & 0xF: 0 attack 0x06084650, 1 status 0x06085A18,
  2 heal 0x06084A38, else 0x0608687C (pool words 0x06083F2C/30/58/5C, 0x0608410C/10/14/18). Inside them
  the current spell 0x06087E8A is compared with fixed ids:
  * heals: 0x06084804 (amount) uses power 0xFF as 'full' and caps the heal at the missing HP for ids
    0x11, 0x12, 0x16, 0x2B, 0x33, 0x46 and the missing MP for 0x17; **any other id gets a cap of 0**.
    0x0608495C (apply: message 0x8C7 HP / 0x8C8 MP, the HP change commands 40/41) has the same list
    without 0x2B (*Meat). A new heal-type spell under its own id plays its animation and heals nothing.
  * the status dispatcher 0x06085A18 (ids 5, 7, 8, 10-15, 19, 20, 24, 42, 58; 'Spell levels 3-4');
    0x060821E8 Soul Steal (5); 0x0608428A Shining (9): damage + the caster's current MP; 0x06084454 /
    0x060845F2 *Orb (44); 0x0608447E / 0x060846B4 Drain (16); 0x060844FE Keppyoudo (68), Acid Breath (36);
    0x060868B6 *Raise 1/2 (26/27).
  * **Blaze thaws frozen feet in S1 and S2, not in S3** (12 Nov 2026, read from the original discs' X013). The
    spell's per-target hit (S3 x013_spell_hit 0x0608443C; S1 0x06084644, S2 0x06084808; same shape: command 33, the
    damage command 23, then a switch on the spell id 0x06087E8A) has, after the damage, two frozen-feet cases that S3
    lacks: **Blaze (1)**: if the target's record +0xA9 is non-zero, store 0 there (at once, no command 64) and show
    message 0x7D7 (S1) / 0x86B (S2) through the message command (S1 0x06081498, S2 0x06081634; no command 36 first)
    = "'s frozen feet thaw!". No level test, no roll, no test of the damage or of the target going down (the hit runs
    before the down check), no element test: only the id. **Freeze (2)**: on a target whose terrain (X022
    0x0607009C, from the target's map x/z) is 10, +0xA9 = 1 (stored directly), command 36, message 0x7C6 (S1) /
    0x85A (S2) = "'s feet are frozen in place!". S3 has neither: Freeze (2) is plain damage and Keppyoudo (68) sets
    the status (command 64) instead; the monster special 0x06085D00 reads terrain 11 (S1's copy 0x06085B04 has the
    same shape). No other S1/S2 spell or fire attack clears +0xA9: the other X013 words 0x00A9 are the snapshot copy
    (S1 0x06080684, S2 0x060806A6, S3 0x06080650) and the turn-end tick (S1 0x06080FDA, S2/S3 0x0608108C). S3's text
    banks still carry the message at the same relative id, 0x904 (S1 0x7D7 + 0x12D; 0x8F3 "frozen in place" - 0x7C6
    = 0x12D), unused by S3's code; 0x915 is the turn-end version with a pause.
    S1's and S2's Freeze case finds the target's cell as (map 0x060B6000, record +124, **+125**) through X012
    0x06070084 (checked instruction by instruction: S1 0x060846D4-0x06084722, S2 0x0608489A-0x060848EC). **+125
    is the unit's height byte, not its row**: every other terrain read in the three engines (the attack's land
    effect, S1's 0x06085B04 and S3's 0x06085D00 status function) takes the column from +124 and the row from +126,
    and the distance test at S3 0x06085DC8 (|dx|, |height difference|, |dz|) reads +124, +125 and +126 as column,
    height, row. So S1's and S2's Freeze looks the terrain up at (column, height): a cell of the map's first rows,
    nowhere near the unit. S3's message 0x8F3 is the same 19 characters as S1's 0x7C6 ("'s feet are frozen in
    place!"; Keppyoudo shows it). Terrain 10 is the "can't stay" ground: on the original discs S1's Railway
    Switching Point has 378 such cells, S2's Elbesem Temple 2, S3's Great Cavern (X1BTL305) 30, the PD none
    (`Work/tmp/main/fz/terrain_counts.json`), so S3 and the PD never meet it in play. The options built on these
    cases: `BUGS_AND_FIXES.md`.
  * before the handler, in the cast set-up 0x06083D7C: Fake Charm (59) picks another spell, Blessing (70)
    on a target of a side other than 0 and 8 becomes 73 (corrected 27 Oct from the decomp), Shining (9) costs all the caster's MP (0x06087E88 = unit +0x84).
  * the combat snapshot copies 0x06087E8A for X014 after the handler returns (0x06080C3C / 0x06080C5C);
    nothing outside X013 reads it.
- (data, 16 Oct 2026) **Weapon spells** (item stat type 0x11, X002 0x0602AB00): the value is a row of
  X002 0x0602F734, 5 bytes {spell, the spell level at each of the wielder's 4 levels in that weapon
  type}; row 0 is empty. Checked against the item descriptions: Bronze Rod row 4 = Dispel 1/1/1/1
  ("Dispel L1"), Talisman Rod row 5 = Freeze 1/1/2/3 ("Freeze L3"). The two Staffs of Besem (items 256, 298) use rows 0x18 =
  Shining and 0x1E = Blessing ("Shining L2" / "Blessing L2"): Gracia's Shining comes from the staff, and her upgraded staff casts
  Blessing; her own schedule teaches Aura, Inferno and Shining 2 (Innovator L1).
- (code, 16 Oct 2026) **Spell damage per target** (X013 0x0608418C): power from the formula (0x06081DA8);
  x1.25 when 0x06087EA0 is set; +/-15% random; **divided by the number of targets** (signed divide
  0x06020E14) when 0x06083D44 finds the id in the zero-ended list 0x060871EC: the 12 summons (38-41,
  52-55, 62-65), Negative Flash (33) and X-Laser (45). Fake Charm (0x06083D64) casts a random one of the
  first 12. Then *Orb (44) on monster class 0x46 = the target's HP; Shining + the caster's MP; the
  target's barrier nibble (+0x9A & 0xF, 0x06082588): 2 half damage, 6 damage 1, 3 can't die (HP-1),
  7 none. No record byte flags summons: their headers equal Blaze's. 0x06083D44 has one caller (pool word
  0x06084334).
- (code, agent read 16 Oct 2026) **Statuses** (unit record; X013 handlers queue commands with
  0x06081538(cmd, unit, value) in the script at *0x06087E74, which X014 replays, interpreter
  0x0609143E, table 0x0609A254, cmd <= 64; cmds 51-64 write +0x9B..+0xA9, each followed by the stat
  recompute). Handlers decide from the combat snapshot *0x06086A0C (120 x 24 bytes, 0x0608030C).
  Unused cmds (bare rts): 5-8, 13-21, 29, 44-47, 61.
  * +0x9B Resist (+30 all resistances), +0x9C Attack (+15 AT), +0x9D Support/Slow, +0x9E Sleep (turn
    skipped X007 0x0605A74E, always hit 0x06082FC0, no counter 0x0608315C, no wake on hit), +0x9F
    Confuse (AI control 0x0605A7B0, attacks miss 75% 0x06082FF2), +0xA0 Illusion (miss 75%), +0xA1
    Silence (blocked 0x06083E5E after MP is charged 0x06083E4E), +0xA2 Paralysis (50% 'is paralyzed'
    0x06080E08, never wears off), +0xA3 Poison (1 or 5: 15% / 30% of max HP, min 1; never wears off,
    survives battle end), +0xA4 Charm (AI control), +0xA5 skip-turn counter (X007 0x0605A52A), +0xA6
    Curse (from cursed equipment, 25% can't move 0x06080E34), +0xA7 Chant turns (+0xAC amount), +0xA8
    Berserk (AT + base AT, AI control, set to 3), +0xA9 frozen feet (move budget 0, X012 0x060735AE,
    any movement type; Keppyoudo).
  * Ticks: X013 0x06080F20 (export 4), called by X007 0x0605AC7A after the acting unit's own turn: HP
    regen 0x06081208, MP regen 0x06081278, poison 0x060810B8, then 0x06081360 counts down 9B-A1, A4, A8,
    A9 and recomputes. Wear-off chance table 0x06086A30: Resist/Attack/Support last exactly n turns;
    Slow, Sleep, Confuse, Illusion, Silence, Charm, Berserk, frozen 100/30/20/10/5/3% by |n|-1. Spells
    clamp counters to +-5. Battle end (X002 0x0602B7FC) clears 9B-A2, A4, A5, A7-AB, AD; keeps poison.
  * Success: index = target Luck (+0x89) + friendship type 12, max 9 (0x06085BA0); {chance %, turns}
    tables Dispel 0x06087214, Sleep/Charm/Confuse L2 0x0608722C, Confuse L1 0x060871FC, Soul Steal
    0x06087244. Units with +0x45 bit 1 are immune. Chant: +0xA7 = min(old+4, 5), +0xAC = 5 (record
    power unused). Antidote/*Cure L1 poison + paralysis, L2+ 9E-A4 and A8. Acid Breath: Slow after
    damage; Panic: Confuse L2; Black Breath: Illusion; Captured by Whip: damage, then Attack + Support.
  * Icons: X011 0x0606AD28 (1 sleep .. 10 frozen; buffs none), X017 0x06089C00. Free byte: +0xAD
    (cleared at battle end, no reader found).
  * Stats: recompute X002 0x0602AB00 (slot 36, thunk 0x0602A1B0): bases +0x14 AT .. +0x17 Move, +0x18
    Luck, +0x19 turns, +0x1A/1B regen; current +0x85..+0x8C (Move +0x88, 0-15). Called at turn end,
    after every status cmd, on equip, at battle end; hook by its 4 callers' literals 0x0602A1B8,
    0x0602B914, 0x0602BF14, 0x0602BF80. Movement type +0x51 (5/6 fly, read live at X012 0x06073630;
    not recomputed, persists across battles).
  * Death: HP 0 (cmd 23), then X007 0x060561D4 (+0x99 = 0, object freed); the unit stays in the turn
    list, skipped while HP <= 0. No in-battle revive exists.
- (code, agent read 16 Oct 2026) **Battle AI and spells** (X012): turn handler chain 0x06077DA8 by
  +0x52; action slots +0x54..+0x59 (from X019 +0x44..+0x49; weights +0x53, table 0x0607BAC4; kinds by the
  jump table 0x06077F78, corrected 16 Oct): 0 attack (0x06078D48), 1 magic (0x06078F10 mode 0: type 0 +
  formula 0, plus Soul Steal), 2 breath (mode 1: type 0 + formula 1, no MP check), 3 scene stub 20
  (0x0605E0F0; boss specials), 4 item (0x06079520), 5 scene stub 34 (0x0605E198; status spells). Heal
  0x0607AEC8: type 2 + formula 0; wounded = below 2/3 (level <= 10), 1/4 (<= 50), 1/5 max HP. Score
  0x060770EC over the units hit, fn by +0x44 (table 0x0607BA04): kill 16, else 1, using remaining HP =
  HP - level power (no element, resistance, defence or X013 formula). It never casts status (type 1),
  'other', cure or stat spells: battles that do (PD P01-P10, X1BTL329, S2 X1BTL215) build those casts
  in scene hooks. Area > 4 gives no targets; target byte 3 counts hits on its own side as gains.
  Beetle (unified96, scene 6, every unit given Soul Steal L2, Sleep L1, Spark L1, 40000 frames): Soul Steal
  cast 4 times (a monster on Synbios; Synbios under AI 3 times, one an instant kill on a 999-HP monster),
  Spark 3, Sleep never. S1's Battle 33 Skull Mage (11,17; AI order 0x32 = hold at target point 0) was
  never reached in 40000 frames AI vs AI. Whether S1's own AI cast status spells: not checked.
- (code, agent read + Beetle 16 Oct 2026) **Status AI** (monsters casting Slow / Dispel / Confuse / Sleep /
  Charm). S1's X012 has the rule (0x0607B098, action kind 5; buffs Attack/Support 0x0607B3F0 in its priority
  lists), but no S1 monster has a kind-5 slot. S2 moved kind 5 to scene stub 34 and the buff step to stub 33
  (0x0605E18C); S2, S3 and their battles never supply either, so S3's kind-5 monsters (0x6D Chimera Sleep,
  0x79 Zai Ninja, 0xAC Rainblood Bishop, 0xBD High Shinobi Confuse; battles 313-333) never cast. The PD's
  P02 and P03 supply stub 34 with a copy of S1's rule (P02 0x06060C64): the caster's type-1 spells at the
  highest affordable level (X012 0x0607349C), Slow/Dispel/Confuse/Sleep/Charm in spell order, hostile units
  (export 0x0607033C mode 2) in list order, the first a cast square reaches (best_area_cell export
  0x060700F0 (u, x, y, max, [min, &cx, &cy, mm, attr])) and not already affected (Slow +0x9D < 0, Dispel
  +0xA1 or MP 0, Confuse +0x9F, Sleep +0x9E, Charm +0xA4); act = {1, spell, level, count from
  list_spell_targets export 0x060700D8 (centre, spell, level, out, [attr])}, path export 0x06070150 (u, cx,
  cy, ctx, [mm, attr]). PD P10's Darksol casts Confuse L3 from its own stub 19.
- (code + data, 5 Dec 2026, branch status-casters) **Status casters: who has what, and `OPT_FIX_STATUS_CASTERS`** (the owner's
  round 90 XS6). *Who:* monsters with a kind-5 slot: 0x6D Chimera (Sleep; S3 X1BTL316, 319, 320, 333), 0x79 Zai Ninja
  (Confuse; 313), 0xAC Rainblood Bishop (Confuse; 317; the PD's P03), 0xBD High Shinobi (Confuse; 324; the PD's P02); no S1 or
  S2 monster has one. Monsters that know a status spell but have only kinds 0-2 (so never cast it, with or without the switch):
  0x9F / 0xA1 Masked Mage (Confuse; S3 302-304, 311; S2 212, 213, 216-218), 0x38 Master Mage and 0x39 Skull Mage (Sleep; S1
  113-115, 133, 198; S2 219, 220, 222), 0xA7 Produn (Slow; S3 311), S1's 0x79 Aspinia Mage (Confuse; S1 125); the PD's Darksol
  (Confuse, its own stub 19). *Stub 34:* the 40 S3 battle files X1BTL301-340 and S2's 31 have the default (`d001 402b 0009
  0009` jumping to `000B E000`, rts; mov #0,r0); the PD's P02 and P03 supply the rule; the S1 battles the port converts get the
  default (tools/port/s1layout.py DEFAULTS). *What the owner saw* (a Masked Mage casting Confuse in S3's third battle,
  X1BTL303, "around Unified 60 or 130"): not this engine. The Masked Mage's slots are [1, 1, 1, 1, 1, 0], kind 1 is
  `x012_ai_magic` mode 0, which takes only damage spells (x012_castable kind 0), so neither the original nor any decomp
  build casts its Confuse. The SF3X unified test images (from build 76, unified97-131, 16-20 Oct 2026) carried SF3X's
  cartridge status AI (`patches/sf3x/src/cart/ai_status.c`, on by default; research only, nothing taken): it gave every
  monster that knows Slow / Dispel / Confuse / Sleep / Charm a kind-5 last slot and supplied the rule, so the Masked Mage cast
  there. *The switch* (5 Dec 2026): `x012_ai_action_slots` (0x06077EB4), for a kind-5 pick, tests stub 34 (`x012_hook34_empty`:
  its code, or its jump target's, is `000B E000`); when it is the default it calls `x012_ai_status` (S1's rule as the PD's
  P02 copy, 0x06060C64, has it: `x012_castable(unit, 1, sp, 1)`, `x012_unit_move_range`, `x012_list_candidates` mode 2,
  per spell `x012_spell_reach`, per candidate `x012_best_attack_cell` and the status bytes, then `x012_list_spell_targets` round
  the target and `x012_path_to`) through CALL5_PUSHED at the original's depth (0x34 below the frame top, ctx pushed), else
  the scene's stub as before. HELPER 0x06075218 (x012_deploy_monsters' dead tail); the C is 460 bytes against that 308-byte
  slot, so --pack moves it (Definitive S3 bank: to 0x06074084); `x012_ai_action_slots` 388 -> 496 bytes of its 516 (its frame
  now exactly 0x30, STACK_AT pads nothing). Off, X012 is byte-identical. *The buff step (stub 33, 0x0605E18C,
  `x012_ai_scene_strategy` 0x060780B8 in all four class lists):* S1's lists have the inline buff rule there (0x0607B3F0:
  Attack 0x0B and Support 0x07 only); no S1, S2, S3 or PD monster knows either spell, so no monster loses a cast; only force
  members under the AI (guests, an AI-led member) never buff in S2 / S3 / the PD. Not built (the owner decides).
- (code + data, 5 Dec 2026, branch status-casters) **`OPT_FIX_STATUS_CASTERS_ALL`: the monsters that know a status spell but have no status action** (the owner,
  round 92 XS6b: "yes, all enemies that have status magic have it for a reason and should be able to cast it. This will affect
  balancing but that's acceptable"). *Who, by rule* (X019 records: spells +0x14, 3 pairs; action slots +0x44..+0x49, unit +0x54..):
  a monster with one of Slow 8, Dispel 0xC, Confuse 0xD, Sleep 0xE, Charm 0xF among its spells and no slot of kind 5. A scan of
  the four discs' X019 tables finds: Master Mage 0x38 and Skull Mage 0x39 (Sleep; S1, S2, S3, PD), S1's Aspinia Mage 0x79
  (Confuse), Masked Mage 0x9F (S2, S3, PD) and 0xA1 (S3, PD; Confuse), Produn 0xA7 (Slow; S3, PD), the PD's Darksol 0x7F
  (Confuse 3; his battle P10 also casts it from its own stub 19). All have the slots [1, 1, 1, 1, 1, 0] but Produn
  [0, 0, 0, 0, 1, 0] and Darksol [2, 2, 1, 1, 1, 0]. A rule, not a list of ids, because the data decides and a list would go
  stale with the data editor; the cost is one small helper function, no table. *How:* `x012_ai_action_slots` (0x06077EB4), for a pick of kind 1 when the scene's stub 34 is the default and `st` bit 1
  (free until now) is clear, asks `x012_status_slot(unit, slot)` (HELPER 0x06075218, x012_deploy_monsters' dead tail; 1 when the
  slot is the unit's LAST kind-1 slot, none of its six slots is kind 5, and one of its three spells is Slow, Dispel, Confuse, Sleep or
  Charm); if so it sets the bit and treats the pick as kind 5, so it goes through the existing kind-5 call (`x012_ai_status`, CALL5_PUSHED
  at the original's depth). When that finds nothing, bit 1 tells it was the status slot (a real kind 5 never sets it): the pick goes on as
  kind 1, damage magic, as before (once per turn, the kind bit 2), so no monster loses a damage cast. A scene with its own stub 34 (the PD's
  P02, P03) is left alone. Cost: `x012_status_slot` 120 bytes (--pack moves it from its 96-byte slot), `x012_ai_action_slots` 496 -> 620
  (over its 516-byte slot: --pack moves it to 0x0607B2D0 in the Definitive S3 bank), frame still exactly 0x30 (a second call site for the
  rule made it 0x34, so the existing one is shared); X012's free space 6,892 -> 6,624 bytes (largest part 948). With the switch on
  `x012_ai_status` is at 0x06075278 (the helper takes the first 0x60 bytes of the tail; --pack moves the rule either way). *Why the last kind-1 slot:* the owner said "in place of one of its damage-magic actions"; the last slot
  keeps the earlier ones' weights and is where SF3X put the status action. Produn (one kind-1 slot) tries Slow first
  and keeps its damage spell when no unit is in reach. *Does a status land?* See the next entry.
- (code + emulator, 5 Dec 2026, branch status-casters) **Does a monster's status cast land? Yes: the game's own roll decides, and the first proof read the wrong byte.**
  msc2 saw three casts leave the targets' status bytes at 0. Evidence (`emu/status_casters_play.py --trace`, `emu/status_casters_roll.py`:
  the planned cast saved, then replayed under different values of 1ST's random seed 0x060FFF3C, on the Definitive image from the owner's
  chapter-4 save, battle scene row 16 = X1BTL313, a SYNTHETIC entry): (1) the casts execute: MP drops after ~130-250 frames (Chimera Sleep
  12 -> 6, Zai Ninja Confuse 36 -> 30); the Chimera "second cast, MP 12 -> 12" of msc2 never existed: the action record at a turn's first
  frame is still the last unit's, so a stale record had been taken for a cast (the harness now accepts a record only after the turn's own
  reset to 99). (2) X013 resolves them: X013's resisted flag 0x06087EA2 and hit count 0x06087EB8 show the roll's outcome, 1 / 0 (resisted)
  in some replays and 0 / 1 (hit) in others. (3) The Zai Ninja's Confuse is **level 1, and Confuse at level 1 is Illusion** (record
  +0xA0, "x013_confuse" status command 56, x013 `CONFUSE_L2` is ACT_LEVEL == 1, the 0-based level 1 = spell level 2): the harness had
  read +0x9F (full Confuse, only a level-2 cast) and +0x9D, 0x9E, 0xA1, 0xA4. With +0xA0 read, the Zai Ninja's Illusion landed on
  character 49 (stack 3) in 6 of 8 replays; the game's chance for luck 5 at level 1 is 79 % (*0x0608725C row, `x013_confuse`:
  a roll of 1-100 above the chance resists), 6 of 8 fits it. The rule, like S1's, doesn't look at the target's resistance
  or at which status its level gives: `x012_ai_status` skips a target with Confuse (+0x9F) already, not Illusion (+0xA0), so a
  level-1 caster may Illusion the same unit again; and against a luck-9 target the tables give Sleep, Charm and level-2 Confuse chance 0
  (*0x06087264 row 9: 0, 0), a cast that can't land. Both are S1's rule as it was; neither is changed here (the owner's call).
- (code, agent read 16 Oct 2026) **Turn order** (X007): builder 0x06056B18 at round rollover
  (0x0605A334): units with HP > 0, key = AG (+0x87) +100 / +200 for +0x19 bits 0x10 / 0x20, +0x8A
  entries each (key halved per extra; +0x8A from +0x19 & 0xF + items, 0..3), random bonus, sorted; GS
  +0x2A index, GS +0x2C s16 ids ending -1 (60 = round marker), at most 100. Loop 0x0605A2EA skips HP <= 0,
  another front (+0x98 != GS+0x101), +0xA5 (decremented), export 34 & 0x40. Monsters 0x3F, 0x91, 0x9C
  have 2 turns. An entry inserted at index+1 acts next.
- (code, agent read 16 Oct 2026) **Targets**: base filter X012 0x060747EC (HP > 0, front, +0x99, side);
  sides 0x06074920 (target byte 1 enemies, 0/2 own + supported, 3 every side but 3); spells
  list_spell_targets 0x06072438 from the centre unit (occ_build 0x06072FF8 mode 1, mode 3 for byte 3).
  EXP/gold check only that the caster is a party id. Hitting units 0, 20, 31 or 7 to 0 HP loses the
  battle (0x0605ACA8; "Results and loss conditions"). **Tremor / Rockfall** hit everyone only through scene hooks keyed on unit ids:
  X1BTL331 stub 19 0x06060ACC (spell 49, targets 0x06060E60 within 1-3 of the caster, every side) and
  stub 29 0x06060CBC (max range 9); X1BTL309 stubs 29/30 for units 0x84-0x86. S1's Lookover Wall
  scene supplies the same hooks (below); its port broke one call.
- (code, 16 Oct 2026) **Spell presentation, after-hit statuses, Drain levels 3-4**:
  * Cast and item set-up (0x06083D7C / 0x06083F64) compute an **effect code** with 0x06083D14 ->
    0x06086978({spell, level}): the 45-row table X013 0x06087A58 {spell, level, u16 code}, else level << 8
    | spell; 0x06083E7A stores a non-zero code in X014's variable *0x06088588. X014 picks the animation's
    variant by it: Hell Dragon L1/L2 0x437/0x537 (Tiamat's slot 21 with variants 4/5), Wind Storm 0x304
    (Tornado's variant 3), Penn 0x040 / Penko 0x140, Drain 0x810/0x910, Support/Slow/Resist/Dispel/Confuse
    rows to L2 only, Fire Breath and Blizzard Breath to L4, Electric Discharge L1-4, *Level 0 (none).
    The combat snapshot copy (X013 0x06080C3C, *0x060885C4 = X014 0x0609D160) feeds X014's other id checks:
    0x060892F8 (40/55: camera distance 0x600000 instead of 0x300000 for the two dragons), 0x0608BA24
    (Fire Breath timing), 0x0608BA8E (50 Rockfall, 66 Bombardment ...), 0x0608BB3E (72), 0x0608B99C (33+).
  * EFFECT.BIN (directory 0xBF) is loaded per slot at offset slot x 0x8000 (32 KB) to 0x06048D00 by
    1ST 0x060124DC (X014 0x060896C6); the blocks are SH-2 code linked against X014 (~150 address words
    each). S3 has 69 blocks (slots to 67 used), the PD 72 (68-70 its own; every block differs from S3's,
    mostly X014 addresses; 33 and 65 also in code). A PD block needs its X014 addresses translated.
    **Inside a block** (code, from the decomp, 12 Nov 2026; `decomp/s3/effect/`, `tools/decomp/effects.py`): three
    stubs (0x06048D00 start with the effect code in r4, 0x06048D0C returns 0, 0x06048D18 the end), "EFC-ERR" (not
    in block 2), then a library of 68 functions at the same addresses in 68 blocks (block 2's 0x4C8 on; 21 and 57
    lack a few), the effect's own code, SHC's logical-shift helper and the variables after the code. The library:
    the magic circle (MGCIRCLE.BIN 0x19C queued to 0x00290000 after X039's PCM wait and sound 0x213; its palette to
    X014's palette 98, its picture unpacked to 0x060A0000 and into VDP2 VRAM 0x25E00000 as a rotation plane, a draw
    task turning and pulsing it at the near side's position, lights tinted from its palette entry), the stage's
    colour fade (ramps 15 -> 48, X014 export 40), a wave task writing 240 line rows at 0x060B5000, the summon's
    model keep/give-back (X014 exports 0, 36, 37, 34), points on the two models (parts 32/17/48/0x81/9; far 9/1),
    the camera's fit and ease (X014 0x0609D4D0/0x0609D4E0, exports 54, 88, 89), the view matrix towards the
    target, the zoom eased to a view angle, sound once / every n, DSP jobs and texture handles 50-99 (EFC-ERR 1/2
    past them), and the clean-up (tasks removed, floors reloaded, lights back). X014's variables are reached through
    its export table's data words (exports 92-132). Its handle allocator returns the count before the increment
    (handles 50-99 are the effect's own) and calls 1ST's only past 99. The effects draw random numbers every frame
    (1ST's sgl_rand16 0x0600E820 and s1st_random 0x060137BC): a lockstep with 1ST's seed frozen per frame
    (`lockstep.py --freeze-rng`) gives a draw the number of its place among its frame's draws, so C running at
    another speed, which moves a draw across a V-blank, changes the numbers drawn after it in that frame (12 Nov
    2026: the user's states 4 and 15, blocks 32 and 37: the same draws by the same callers in the same order).
    1ST's sgl_atan2 (0x0600A6F0) of (0, 0) divides by zero in the SH-2's divide unit and returns whatever that leaves
    (12 Nov 2026, block 44's blades whose two points lie within 32 of each other: the same arguments gave 0x2776 in one
    run and 0 in another with other code before it), so an effect drawing such a degenerate line gets an arbitrary
    roll; a lockstep shows it as matrix calls apart with every engine call's arguments the same.
  * **Block 2's SGL Gouraud extension and block 27's soft float** (code + funcdiff, 22 Nov 2026; `decomp/s3/effect/e02.c`,
    `emu/gouraud_test.py`, `emu/softfloat_test.py`). Block 2's 0x06048D24-0x06049043 is now C: the init (0x06048D24, never called),
    the brightness pass (0x06048D68: each normal's dot product with the light as 16.16 x 16.16 by MAC.L, `xtrct` keeps bits 47-16,
    negated; past +-1.0 clamped to 31 / 0, else `(v >> 12) + 16` & 31; then the four colours of each Gouraud polygon (attribute
    byte +1 bit 7, record number at +8) through the 32-word ramp), the lit draw 0x06048E28, the VDP1 copy 0x06048E6E (records
    lo..hi to 0x25C00000 + base * 8, the 256-byte table to 0x25C7FF00), the ramp setters and the 32 x 32 table builder (0x06048F68:
    three planes of 0x400 bytes at *(GBR+100), `b - complement + a` kept to the floor and 31). Its variables lie inside the code
    area from 0x0604904C (flag word) with the ramp at 0x06049088 and the VDP1 table at 0x060490C8. SR's S bit is 0 in the
    game's states, so MAC.L never saturates. **1ST's gouraud library (0x06013224-0x060137BB) is a different, older version**
    (MAC.W with a 32-entry table through `and #62`), not this code with other literals; it is C too since 22 Nov 2026 (`decomp/s3/1st_sgl6.c`, 11 routines from 0x06013224 to 0x060135A2, variables as KEEP data at 0x06013630-0x060137AB; `emu/gouraud1st_test.py`). The row builder has a second entry: 0x060135A2 sets the table's flag and r5 = the table (0x060136AC) and falls into 0x060135AC, which builds the 32-entry row from the colour in r4 into the table in r5; the battle scenes' libraries call 0x060135AC directly with tables of their own (S3 `lib_battle2.c`, `lib_scn03.c`, `lib_scn04.c`, S2 `lib_scnpipe_s2.c`: `s1st_gouraud_fill`). Since 24 Nov 2026 it is C of its own (`sgl_gour_fill`); before, a build whose 1ST put other code there stalled those battles. **SR's S bit:** the game never sets it (no `sets` in the code of 1ST or any X0xx module of S3 and the PD found by the disassembler's walk; SR is only written back from itself or with constants; every state S = 0), so the C makes the S = 0 sums (MAC.W low 32 bits wrapped, MAC.L 64 bits, result bits 16-47). With S = 1 the original saturates (MAC.W to 32 bits, MAC.L to 48): the test's `--sbit` run sets it and finds the C differing in exactly the runs where the saturated sum gives another result (0x06013224 99 of 400, 0x0601324C 94, 0x060132A8 7, no other difference); sh2emu's MAC.W saturates with S = 1 since the same day (it did not before). MAC.W's sum is also where a wrapped 32-bit total decides the clamp (+-0x200000) and the ramp step ((sum >> 17) + 16 & 31), so the threshold is `>= 0x200000` and the rest follows the same formula in the middle. Block 27's 47 routines after the effect's
    code are GCC's dp-bit / fp-bit and the 64-bit helpers, dead since the Geyser's throw speed (-950257, the one use) became a
    constant: the build zeroes them (effects.py DEAD). The toolchain's libgcc (14.2, SH-2) is **not** bit-identical to them: the
    disc's -0 + +0 is -0 and 0 / -x is +0, products and conversions to float truncate denormals, its NaNs carry other payload
    bits, __fixdfsi / __fixsfsi of +-inf give 0x80000000 / 0x7FFFFFFF the other way round; the comparisons, int to float,
    negation, __lshrdi3, __muldi3 and __mulsi3 are identical.
  * Status functions the monster specials use (0x06083760..): poison 0x06085C74(r4: 0 weak 1 / 1 strong
    5; Luck roll table *0x06087264, skips a unit already as poisoned), paralysis 0x06085BEC (roll,
    +table turns, max 5, message 0x8EC), frozen feet 0x06085D00(r4: 0 only on terrain 11, 1 any; skips
    movement type 6; message 0x8F3). The PD's Poison Blow (76) calls its copy of the poison one with
    strength 5 after each hit (PD X013 0x06084560).
  * **How Ice Prison (Keppyoudo, spell 68) freezes feet in S3** (12 Nov 2026, read from the original S3 X013 and X014,
    research only): the freeze is forced, the terrain-11 test never runs. Two things in X013 queue command 64
    (X014 0x0608CCE8: `record[+0xA9] = value`, no tests; the only emitters, X013 0x06084520 and 0x06085D46):
    (1) **the spell's own hit**, inline in x013_spell_hit 0x0608443C after the damage command: command 36 (the
    target), message 0x8F3, command 64 (target, 1), with **no test at all**: no terrain, no movement type (fliers
    freeze too), no existing +0xA9, no roll, and no level (the spell has the one level: range 1-3, area 3, MP 12,
    power 20). It is reached for every target in the area that the damage loop 0x06084650 gives a hit: not one that
    can't be hit (record +0x45 bit 1), not one the damage left with "no effect" (damage 0 and not barrier 7: message
    0x8D1); a target going down is frozen too (the command runs before the down check and a dead unit's +0xA9 is
    moot). Only monsters cast it (Yasha, monster 0x9D, in S3's table; the PD has Yasha too); the PD's option PD_SPELL68_CHECK
    sends it through 0x06085D00 instead, which adds the movement-type exclusion. (2) **0x06085D00 called with r4 = 1**
    from x013_special_status 0x06083590, the only call of 0x06085D00 in S3 (X013's only word 0x06085D00 is its
    literal at 0x0608377C; no other module has one): a weapon special in the list at 0x06087150 = {12 Cold, 40 Ice
    Breaker, 55 Flash Gazer, 100 Midas Strike, 107 Stone Circle} (the `freeze` column of specials.csv) that has fired,
    on a target whose snapshot HP is not 0, with barrier other than 7 and snapshot byte 10 (its +0xA9 copy) 0, and
    movement type other than 6; command 64 (target, 1), 36, message 0x8F3. The terrain-11 path (r4 = 0) has no
    caller: S1's one call (X013 0x06083990) also passes 1, and S2 has no such function. Terrain 11 occurs on no map of
    any disc, so it would not fire anyway. S1 and S2 have no Keppyoudo (their spell tables stop short of spell 68;
    Freeze (2) is their freezing spell, on terrain 10 only, above). Both ways in pass the status unconditionally.
  * 0x0608443C (per target, after the damage roll): *Orb class 0x46; Drain L1 (level 0) caps the damage
    at the target's HP, cmd 23 + message 0x8D8, cmd 40 heals the caster; L2 caps at its MP, cmd 28 +
    0x8DA, cmd 41 gives the caster MP; other levels plain damage (cmd 23, 0x8BE); then Keppyoudo,
    Acid Breath, Panic (sets the level to 1) and Black Breath (level 0).
  * The player's magic menu lists a breath-formula (1) spell as id 0 ('???', no icon) and can't cast it;
    MP 0 is fine (Beetle, unified92: the PD's Poison Blow with formula 0 casts and poisons).
  * **S3 bug: *Meat (0x2B) heals nothing.** Delicious Meat ('Restores 5 HP, Ogres love it!') casts it;
    0x06084804 computes the amount but 0x0608495C's apply list has no 0x2B, so only EXP is given
    (Beetle, unified92: HP unchanged; Heal +13).
  * **S1's Lookover Wall Golem** (S1 battle X1BTL123, scene 28 of the S1 bank; monster 0x1F at 19,55,
    unit 0x80) is driven by its scene (agent read 17 Oct 2026; addresses in the ported layout, S1's own
    run + 0xF1C): stub 19 (0x0605F4F4) calls golem_act 0x06060CB4 for unit 0x80, stubs 29 / 30
    (0x0605F564 / 0x0605F670) give the range and area lists from a mode in flags 0x24A-0x24D (cleared by
    stub 27). golem_act keeps a counter at record(0x80) + 2 (zeroed by monster_init; no engine reader):
    0 Tremor L1, 1 Tremor L2 (power 12), 2 Rockfall L1 (power 20), then 0 again: **Rockfall every third
    Golem turn**. The Golem doesn't move (ctx -1, -1). Tremor: every unit in the 5 x 9 box x-2..x+2,
    y-4..y+4 around it, any side but 3 (its own allies too), not itself. Rockfall: three 3 x 25 strips
    north of it (x-2..x, x-1..x+1, x..x+2 over y-26..y-2); among strips holding a unit, those with a
    force member are preferred, one at random; no unit in any strip -> wait (act 99). The act list is
    the hit list (X013 doesn't recompute it; act layout {kind, spell, level, count, ids, -1} is the same
    in S1 and S3, and S3's records' range 0x99 / 0x88 and area 1 aren't used for it).
    **The port's bug:** the collector (0x06061A14; unreferenced twin 0x06061B70) calls S1 X012 slot 57,
    occ_build(unit, 3) (S3 slot 55, 0x06070294), which the automatic pairing left unpaired; retarget
    only assumed X012 in that function, and translate() took X022's reading of slot 57 (-> 74), which in
    battle is X012 74 block_hostiles. The occupancy map stayed empty, every list came out empty and
    Tremor hit nobody (X013's count-0 exit 0x06083E94; the 0-1 units seen in unified94 aren't explained
    by the scripted path). The same broke S1 X1BTL128 (Titan's X-Laser / *Hammer / *Boomerang lists),
    S1 106 / 111 / 112 (slot 41 approach-attack read as S3 49, slot 52 as S3 60) and S2 X1BTL217 (S2 slot
    55 occ_build read as X022 55 -> X012 70 monster_init: each scripted Electric Discharge reloaded its
    caster as monster 3). Fixed 17 Oct 2026 by hand pairings (`tools/port/xlate.py MANUAL_SRC`: S1 41 ->
    39, 52 -> 50, 57 -> 55; S2 50, 55); the regenerated ports differ from the old in exactly those 11
    words. Leaving such slots unmapped instead (no X022 fallback) broke S1 X1BTL102, whose slot-24 call is
    X022's: the fallback stays, unpaired X012 slots used in battle code get hand pairings. S1's X013
    doesn't split X-Laser's damage (S3's 0x06084228 list 0x060871EC does).
- (code, agent read 16 Oct 2026) **Summon creatures are X8 combat models.** A summon's EFFECT.BIN block swaps
  the caster's combatant (side 0) for the creature through X014's own loader: library save 0x06048FC8,
  X014 export 0 (0x06094854) preload, export 37 (0x06089758) free, export 36 (0x060896F4 -> 0x060948CC)
  recreate with the creature's model value v (file 0x353 + (v & 0x1FFF), X014 0x06098CC4), stub 2 -> library
  0x06049068 restore. Phoenix 0x20BE X8PC890, Wendigo 0x20BF X8PC891, Tiamat 0x20C0 X8PC892, Thanatos 0x20C1
  X8PC893, Thor 0x20C2 X8PC894, Zephyrus 0x20C3 X8PC895, Golem 0x20C4 X8PC896, Hell Dragon 0x20C6 X8PC898 (in
  Tiamat's block, variant 5 only), Demon King 0x20C7 X8PC899, Proserpina 0x20C8 X8PC900; Penn/Penko use party
  models 0xE4 / 0x264 sub-model 4. Same format as the party X8 files (chunks: texture directory, LZSS
  textures, SGL PDATA mesh, animation table) and the same side-0 buffers (mesh 0x06070000 max 0x8000,
  animations 0x002E8000 max 0x18000, textures to VDP1 0x1C000 + 0x10000 overflow). The body motion is the
  model's X8 animation (blocks 21/22 play 0x40, 23/24 0x30 or 0x40 by variant, 30 0x80 and 0xA0, 59 0x90 and
  0xA0; 19, 20, 57, 58 none, so presumably 00); placement, camera (1ST 0x06023AD0/AE0), lights (X014 exports
  87-89), particles, sound (0x060128E8) and timing are block code. Blocks 19/21/22 rewrite the creature's
  polygon ATTRs to flat colours (0x14A0 / 0x4100); others fade colours. Stub 0 (0x06048D00) starts the effect
  (X014 0x0608B108), stub 2 (0x06048D18) cleans up; variant = ((effect code >> 8) & 15) + 1 (library
  0x06049BEC). Every block loads MGCIRCLE.BIN (0x19C) to 0x00290000. Unused: EFFECT.BIN slots 16, 40, 52 (52 is
  an unfinished 'Shining Force 3' title effect: text from the font at *0x00200000 (32-byte glyphs; the real bank has 26) rendered
  into 0x060B0000, which is X014's model-item pool in this build, so it cannot run in a battle; its frame task waits for a
  word, 0x0604C5A0, nothing sets);
  model values 0x20C5 / 0x20CA (dummy files). Levels 3-4 reach variants vanilla never used (Tiamat 3/4,
  brightness curves in Thanatos/Thor/Zephyrus/Golem, Proserpina 4, Penn/Penko 5 colours). To check in game: Tiamat's block shows Hell
  Dragon's model only for variant 5 (Hell Dragon L1); L2 (0x537, variant 6) may show Tiamat's model.
  Per-block model pool words: 19 0x0604C4DE / 0x0604CBCE; 21 0x0604D3FC / 0x0604D3FE; 22 0x0604CAD8 /
  0x0604CC92; 23 0x0604D9CE; 24 0x0604CA52; 30 0x0604C59C; 57 0x0604CD9E / 0x0604CF5C; 58 0x0604C8AE.
- (data, 16 Oct 2026) **Spell tables by scenario, and who casts the differences**: X002 file offsets S1
  0x4328, S2 0x469C, S3 0x516C, PD 0x521C. **The PD has 77 spells**: 74-76 are boss attacks (enemy,
  attack type, breath formula; 74 Dark element, range 3, area 3, power 30/40/30 at L1-3; 75 Dark, area 2,
  power 50; 76 element 4, area 2, power 30), cast by Dark Dragon (PD 0x4C, 74 L3), Iom (0x7B: 74 L2 + 75;
  0x7C/0x7D: 74), Zeon (0x7E: 76, Chaos L2). The PD also adds Confuse L3 (range 3, area 3, MP 12; Darksol
  0x7F) and Chaos L2 (power 40; Zeon, Darksol). PD X014's spell effect table (0x0609B1B0, 77 entries) gives
  74-76 slots 70, 65, 33 and Thanatos slot 69; S3's highest slot is 67, so slots 68-70 are PD-only
  EFFECT.BIN overlays. On the S3 engine these PD casts read past S3's table. Monster spells (X019 record +0x14, 3 pairs): no S1/S2 monster
  casts Shining, Drain or *Meat. Records that differ from S3's and are cast by S1/S2 monsters: Chant (19;
  S1/S2 range 1/2, power 15/30; S3 range 2/3, power 30/30: Blue, Blue Priest) and Tremor / Rockfall
  (49/50; S1/S2 range byte 0x00, S3 0x99 / 0x88: Golem).
  S1 Soul Steal (data, 16 Oct): only the Skull Mage (S1 monster 0x39, Battle 33 = X1BTL133) has it, and the
  Alchemy Rod (item 0xAC, weapon-spell row 8) casts it. S1's Fiale (0x6C Battle 20, 0x6D Battle 22) has
  Wendigo L2 and Spark L2 and holds the Torture Rod (0xAA: row 6 = Confuse on hit, special 0x62 Ninth
  Gate); neither battle's scene code builds a cast (only X1BTL123's Golem does). S1 item table: X002
  file 0x2B28 (24 bytes per item, as S3's 0x354C), weapon-spell rows 0x4738.
- (data, 16 Oct 2026) **Monster spells** (X019): monster records are 0x4C bytes apart; a {spell,
  level} pair sits at file offset 0xEC4 + 0x4C x monster id (record start not pinned down).
  Goriate (0x92, 0x98) has Wind Storm 2 / 1, Yasha 0x9D Keppyoudo 1, Yasha 0xB8 Spark 3. So
  the user's "Divine Wind" is Wind Storm (0x43) and "Ice Prison" is Keppyoudo (0x44); monster
  names are S3 bank 0x648 + id.
- (code + data, 15 Oct 2026, agent read) **Support (friendship) bonuses**:
  * A giving character's types: X013 0x06087278, 2 signed bytes per id 0..59, at most 2 types each.
  * Values per type: 0x06087330 + 4 x type, by level 0..4. Attack, EXP, Gold, Defense 5/7/10/15;
    Critical, Crit Evade, Counter, Magic Def, Guard 15/17/20/25; Magic 3/4/6/8; Item 1-4;
    Luck 1/1/2/2; Support 3/5/7/10.
  * Dodge doesn't use its table: the hit roll 0x06082F64 gives an extra miss chance of 1/16..1/4 by
    level. Counter adds a flat 20 % at any level (0x06082EDA).
  * EXP, Gold, Item and Support work, but no S3 character gives them. Guard and Ally have no code.
  * Points: triangle at 0x060304E0; levels at 10/20/30/45 points; a KO drops each of the downed
    unit's friendships one level. Partners must be adjacent (Soulmate: 2 squares); only the best
    partner's level counts.
  * Bonus query 0x060863E4 (10 pool words in X013); scratch report `Work/runs/friend_research/`.
- (code, read 16 Oct 2026) **The counter roll** (X013 0x06082DDC, sets 0x06087EA1): skipped when the
  defender's record +0x46 is 1, its +0x2C is 0, it can't reach the attacker (0x060700FC = -1) or the
  attacker's +0x4C is 14, or both are on the party side. n = the defender's specials that can fire on a counter (0x060839D4 mode 2),
  at most 4. **A party-side unit (0x06081438 side 0) rolls even with n = 0; any other side needs
  n >= 1.** Chance = X013 0x060871E4[n] (3, 20, 30, 40, 50) + record +0xAB, +20 if the defender's
  weapon is effective against the attacker, -20 the other way round, **+20 if 0x060863E4(unit, 10)
  is non-zero (a Counter friendship at any level: Partner to Soulmate all give +20)**, capped at
  100, against 0x060137BC. Word 0x06087F46 non-zero forces a counter (debug). So in S3 a party
  member with no counter specials counters 3 % of the time. Not tested in the emulator.
- (code, read 22 Oct 2026) **S1 and S2 critical and counter rolls** have the same shape as S3's. S2: crit
  X013 0x06082FA4 and counter 0x060830E0, tables 0x06087304 / 0x0608730C = 3, 20, 30, 40, 50 (as S3).
  S1: crit 0x06082DC8 and counter 0x06082F04, tables 0x060873F8 / 0x06087400 = **0**, 20, 30, 40, 50, plus
  record +0xAA (crit) / +0xAB (counter): an S1 character with no specials gets only what +0xAA/+0xAB
  hold (the weapons' "Counter +3"). S1 adds the attacker's Critical support value (type 2) and subtracts
  the defender's Crit Evade value (type 8); a Counter support (type 10) adds a flat 20.
- (code, read 22 Oct 2026) **S1 support bonuses don't stack**: 0x06086168(unit, type) takes the highest
  friendship level among characters 0..59 who give that type (0x060860E0; types per character at
  0x06087484, 2 bytes each) and stand within 1 cell (2 for level 4), and 0x060861E4 turns that one level into
  the value (tables at 0x060874F4, the same values as S3's). As in S3, only the best partner counts.
- (code + sh2emu, 22 Oct 2026) **S1 enemy AI entry**: the enemy turn (0x060598F8) calls X012 export 8
  (0x06070060: move grids into 0x060B9000/0x060BA000/0x060B6000) and then export 24 (0x06070120 ->
  0x06070300, the decision; r7 = the action record, stack arg = a 0xD4-byte frame that receives the path
  as (x, y) words ending in -1). Action record word 3 = 1 for an attack, word 4 = the target; word 0 =
  99 with no action. Export 9 (0x0607006C) is not the decision. Focus, zone and limit rules: docs/BATTLE_TABLES.md
  "AI orders". The save states only ever show points 0 and 1 on the force leader because the player
  phase (export 26, 0x06076440) sets both there.
- (code + verified, 15 Oct 2026) **Talk tables switched by story stage**: X022 slot 10 (0x06070078,
  the same on all four discs) sets the current talk table (0x06023AB0) to r4. HQs, inns and bars
  keep one table per stage in the scene file and pick one at scene start; the header's slot 1 table
  is only the default (S1's Saraband HQ X1JIN01: empty, then 0x0605F6FC / F738 / F780 by stage, keys
  1-4 = Dantares, Masqurin, Grace, Hayward). 16 S1 and 22 S2 field scenes do this, PD none. A port has to renumber every
  stage's table, not only slot 1's (`port_scenes.talk_tables`).
- (code + verified, 15 Oct 2026) **Multi-room maps draw one room** (S1 S_RM01 and others): X006
  slot 22 (S3 0x0604538C = S1 slot 18 0x06047584, byte-identical; r4 on, r5 x1, r6 z1, r7 x2, stack
  z2, world units) sets a window, and X006's model loop (0x06044BE0) skips models whose position
  (+0x20 x, +0x24 z, stored negated) lies outside it (0x06048896 on, 0x060487B0 / 0x06048820 x,
  0x06048894 / 0x06048822 z). S1's room scenes compute it from flags 0x300-0x303, set by the door
  handler that leads in (X1SARA2's shop door: flag 0x303 -> z 0-0x1FF, the shop; none -> z
  0x600-0x7FF, room 1) and clear the flag. Taking the exit without the handler (a forced warp, the
  story runner) leaves the room black but its sprites drawn. Other culls in the loop: the first
  PDATA pointer's sign bit (hidden model), and for flag 0x10 at +0x3A the camera's 45-degree sector
  (+0x3A & 7) must be in the header's angle range (+50 / +52): walls that would hide the player.
- (code, verified) **Map hooks** (X006 slot 3, S3 0x060444AC = S1 0x060466F8, byte-identical): a list
  of {u32 index, u32 function} pairs ending with -1 is written into X006's hook table (S3 0x060486D0,
  S1 0x0604A060; 4 bytes per index). Hook 0 runs per frame when the map state's flag 1 is set; hooks
  1 and 2 replace the default map-surface routines. S3 tests and calls each of 1 and 2 on its own
  (0x06044F36 / 0x06044F4C, defaults 0x06047C5C ...); S1 calls hook 1 and then hook 2 without a test
  in place of both defaults (0x06047138). Hook 6 (0x060486E8) runs in X006's frame function.
  S1 scenes on animated maps (X1GDI4-6, X1HNSN00, X1HRRAIL, battles 109, 110, 198) install all three:
  their hook 1 draws up to 64 map objects from X006's work tables.
- (verified) **X006 work buffers** (past the module's file; S1 0x06049104 and S3 0x06047448 set their
  pointers in the same order): S1 0x0604A800 / S3 0x06048D00 (0x2000), map objects 64 x 10 bytes
  {s16 flag (< 0 = none), s16 x, y, z, ...} S1 0x0604C800 / S3 0x0604AD00, 64 x 20 bytes (model:
  PDATA pointer and attributes, drawn through 1ST 0x06015740) S1 0x0604CA80 / S3 0x0604AF80, then
  0x4B00 bytes S1 0x0604CF80 / S3 0x0604B480. Ported S1 hooks that kept S1's addresses read
  unrelated memory as 64 models and queued garbage polygon jobs: the slave's polygon loop ran away
  (battles 109, 110, 198; `xlate.RAM_MANUAL`).
- (verified) **S1's X006** (0x06046000; 0x06046474-0x06046580) chooses the table as S3 does (streaming
  without 0x80: 0x060A000C, else in place; the count is always read from 0x00292108 first) but fills
  0x060A0000 differently: without 0x80 it copies chunk 1 there and then chunk 19 (if any) over
  0x00292100; with 0x80 it copies chunk 19. Every S1 scene links a helper that animates model
  attributes (PDATA +12/+16) through the *other* table: 0x80 set → 0x060A000C, else 0x0029210C.
  S1 maps: 49 streaming without 0x80 keep the table in chunk 1 laid out for 0x060A0000 (S2's unused
  MUHASI.MPD too); 8 streaming with 0x80 have it in place, as S3's, and Z_AS.MPD also a 3-model chunk
  19 for 0x060A0000 (X1Z_AS's helper reads it); chunk 19 of the no-0x80 maps NASU00, TNKA00, TORI00,
  TURI00, FED06 is a 0x22E-byte block that is not a model table (S1 X009/X049 read 0x00292102).
- (verified) On S3's engine the 49 either fault on an empty table (no 0x80: chunk 20 is empty, X006
  0x06044368) or, with 0x80 set, read the table in place while its pointers aim at whatever the
  previous map left at 0x060A0000: garbage models, and in 16 scenes a polygon job whose data makes the
  slave's polygon loop run for ever, writing polygon records upward from the buffer over all of work
  RAM-H in about 10 frames (the vectors, the stacks), then a runaway. The port points
  chunk 20's directory entry at the chunk S1 copies (`mpd.model_chunk`: chunk 1 without 0x80, which
  keeps its address with size 0 as S3's own maps; chunk 19 with 0x80); no data moves.

## Party, boss rules and hit sparks

- (verified) X002 join (slot 23, 0x0602A6D0) puts a new member in reserve when 12 are active, else in
  the active party; unbench (slot 24, 0x0602A730) first benches the weakest when 12 are active (slot 26
  with 11). Only resize (slot 26, 0x0602A840) refilled, from the party screen's start (X026 export 0 at 0x0607A588, before the screen opens; the HQ scene
  calls it too) and an
  X003 menu case (0x0603AEF4).
- (verified) X026 refuses A on the cells in 0x0607ECD0 (col,row of the hero 0/0x14/7 and of Gracia,
  set by its grid builder 0x06078554 from the hard-coded ids) with sound 0x202.
- (verified) The boss rule in the combat snapshot (X013 0x06080432) and in 0x06083AAC (0x06083B9A)
  compares record +0x78 of the current unit (*0x06087E98) with 0x56, 0x6A and 0xA4, then flag 0x135:
  the snapshot then forces X014's flag byte (pointer 0x06088510) to 1, 0x06083AAC stores 0x60 instead
  of 0x30. A non-match runs the normal test (the snapshot: *r11, or X012 0x060700FC > 1). The PD
  routes party units past the snapshot's whole block.
- (verified) Hit sparks (X014 0x060907B0): class 2 (blunt) for no weapon and types 0x20, 0x21, 0x32-0x34,
  0x3C-0x3F, 0x46, 0x47, 0x50, 0x5A; 3 for 0x48 (shell); 1 for
  everything else.

## Items, sound banks, EFFECT.BIN and other data (S3 data; the item layout in `WEAPON_TYPES_AUDIT.md` 2.1)

- (data, 27 Oct 2026) **Where items are placed** (S3; `tools/randomizer/s3_items.py`, census on the
  translated disc): scene event tables (X1 header +0x0C, 12-byte rows {u32 key, u16 flag, u16 0, u16
  action, u16 item}, 0xFFFF ends): action 0x100 chests (161), 0x101 locked chests (7; first read
  as search spots: only enemies open them, "Chests, barrels and map painting"); no gold rows in S3. Rows sharing a flag are one pickup: battles 301 and 302 share flag 0xB02; X1ASCASL lists
  one search spot four times (flag 0x7FF). Barrels: placement slots of monster 0x5F, +6 item (7 of
  27 hold one); other slots' +6 are all 0. Monster drops: X019 records +58 (149 of 212). X023
  (S3): shop lists at 0x0607D718 (40 pointers, u32 items, 0 ends; towns have their own copies of
  equal lists), deal lists at 0x0607D7BC (u32 game flag 0x674.., then items), haggle lists at
  0x0607D7F8 ({u32 item, u32 flag 0x620..} pairs; pointer 0 is shop list 0's address).
- (data + code, 27 Oct 2026) **Item placements on all four discs** (`tools/randomizer/scenario.py`,
  `item_catalog.py`): S1 X1 files load at 0x0605F000 and keep battle P in header slot 2 (+0x18; S2,
  S3, PD slot 3, +0x24), 72-slot tables. Item rows: S1 X002 0x2B28, S2 0x2E9C (256 each), PD 0x35FC
  (300); names S1 0x34A, S2 0x4FB, PD 0x40D + id; type names S1 0x6ED, S2 0x782, PD 0x70C + type;
  place names (X002 scene row's location - 1) S1 0x593, S2 0x1E5, S3 0x20A, PD 0x20B. X023's
  pointer literals: shops S1 0x2C5C / S2 0x2DC0 / S3 0x2F70 / PD 0x2F78, deals 0x0F68 / 0x0F80 /
  0x10C8 / 0x10D0 (S1 and S2 deal lists have no flag word), haggles 0x1024 / 0x103C / 0x1184 /
  0x118C. Counts: chests S1 135, S2 165, PD 1; locked S1 27 (ruins and X1ASCASL, X1SHIEF5), S2 13;
  gold rows (action 0x200) only S1 X1BTL125 / 129 (300 each); barrels S1 19, S2 9; one non-barrel
  held item (S2 X1BTL221: a Saraband Guard holds the Saraband Key). The talk key's high half is the
  event-grid object (low nibble 3; 0x13 the chest model, 0x33, 0x53, 0xD3 ... room objects).
- (code, 27 Oct 2026) **Which scene opens which shop:** scenes that load X023 (r4 = its file id) call
  its slot 1 (0x0607800C, weapons) or slot 2 (0x06078018, items) with (keeper actor, shop id, first
  line, labels); list = id % 100, + 20 for ids above 99. Churches load at the same 0x06078000 and call
  their slot 1 with r5 = 3 and no line arguments. Deal and haggle list k belong to town k (S1 deal
  list 3 = X1HEYA1's weapon shop 3).

- (verified, 13 Oct 2026) X5SAMPLE (and the banks that share its layout): item names at 0x51C + id,
  descriptions ("Type - effects") at 0x3A6 + id, weapon/item type names at 0x81B + type (type 1 reads
  "Regular Weapon"). Item +0x03 flags (SF3Tools' names): 0x01 cursed, 0x02 can crack, 0x04 healing
  item, 0x08 cannot unequip, 0x10 rare (sold to the deals list), 0x20 rare message only, 0x40
  higher-tier healing; 0x80 is set on some consumables (Medical Herb), meaning unknown. Icons:
  ITEM_CG.DAT at X011's 300 offsets, palette X003 +0x4780. `tools/items/export_items.py` writes the
  merged table with icons as a workbook (Work folder).
- (verified, 13 Oct 2026) **TON layers** (SF3 and StHA, Sega's tone format): 0x20 bytes: start note,
  end note, SCSP slot registers 0-10 (+0x02 reg 0: bits 6-5 loop mode, 4 8-bit PCM, 3-0 sample
  address 19-16; +0x04 address 15-0, relative to the TON; +0x06 loop start, +0x08 loop end, in
  samples), +0x18 direct send level/pan (reg 11's high byte), **+0x19 base note**, +0x1A fine tune
  (signed; StHA detunes a second layer with it for chorus). Voice: 4 bytes, byte 2 = layers - 1.
  SF3's bank-2 TONs hold one mixer, velocity, PEG and PLFO table each, then the voice, then samples.
  A layer's sample address only reaches its own bank's area: an offset into the 512 KB mirror plays
  silence and one wrapping past 1 MB plays noise (Beetle, 13 Oct 2026), so banks can't share samples.
- (verified, 14 Oct 2026) **New game** (`NEW_GAME.md`): X033 slot 0 (0x0607807C) is S3's whole new-game
  set-up: names, the initial-info rows (0x0607D4E6, 32 bytes each, ended by 0xFF), then gold 500,
  scenario 3, config bytes, the stereo setting, joins 7/31/32/40/42 and leader 7. S1's X033 joins
  nobody (its reset joins Synbios), S2's joins Medion (leader 0x14), the PD's 12 members. 1ST resets
  the state at boot (0x06010260). **Corrected 14 Oct 2026 (cold boot):**
  the boot shows scene 0.0 then 0x2B.4 (X1HNSNOP as the attract), both loaded outside X002's scene
  loader; Start loads 0.1, **X1OPMOV, which is the title** (its start event loops the title picture
  and the attract until Start, then exit 2 -> scene 1); Start again loads 1.1, **X1DREAM, Gabriel's
  room**, which calls the reset itself (0x0605EFB8, pool 0x0605F0C8) and then X032's file menu
  (Begin / Continue / Copy / Delete). After Begin, X1DREAM plays Gabriel's new-game lines and the
  name entry (Start moves to Done) and then loads 0x2B.4, set by the reset, through X002's loader:
  S3's opening. **1ST's file loader (0x060124F4) always returns 16**, not the size:
  sizes are in GFS's directory (0x06024610 {type, entries, array}; 12-byte records, +4 size).
  Force values: "Force membership" under "Memory map and modules"; 0x06030DF0 is the rare-items (deals) list.
- (verified, 13 Oct 2026) **EFFECT.BIN overlays are linked per disc.** S3's and the PD's slot 22
  (Thanatos) are the same 18,098 bytes except 143 aligned words: 61 distinct work-RAM addresses
  (1ST functions and data, which moved between the discs) and MGCIRCLE.BIN's file id (S3 0x19C, PD
  0x160) at +0x77C/+0x79C. The PD's slot 69 (its Thanatos) uses only addresses its slot 22 uses, so
  that map relinks it for S3. X014's spell table (S3 0x0609B0D0, 74 x s16): spell 0x29 ->
  slot 22; no other spell or effect type (0x0609B164) uses slot 22.
- (code, 26 Nov 2026, O106) **EFFECT.BIN's register arguments into X014.** Block 66 (spell 0x32, Rockfall)
  calls export 49, `x014_hit_flash(side, a, b, c)` (0x0608A540), with (0, 48, 0xC3FF, 11) once the near side's cast
  has begun: r7 = 11 is set in the delay slot of the bf/s at 0x0604B280 (`mov #11,r7` at 0x0604B282, so on both paths)
  and nothing writes r7 before the jsr at 0x0604B28E; block 59 passes (0, 48, 0xF28C, 10). c is the light table:
  `x014_streaks_start` -> `x014_model_light(m, c)` -> `x014_light_cb` writes item byte +1 = c | the kept flag bits,
  and `x014_part_draw` picks X014's colour ramp by it (49 entries at 0x0609A91C): a c past 48 reads past the table
  (SF3PC's junk 0x3235 gave ramp 53, then 49 with the flags kept, at an odd address). Blocks 30 (spell 0x36, Golem)
  and 66 call export 19, `x014_anim_seek(m, id, frame)` (0x06097490), right after export 17 (`x014_anim_start`) with
  r4 and r5 only (0x0604C2E4, 0x0604B392): the frame is what `x014_anim_start` left in r6 (its last call,
  `x014_anim_events` 0x060978A8, loads r6 = the animation's event list (`e+8`; 0 if it has none) and walks it with r6, so the value is
  a RAM pointer into that list, or 0, never a fixed number: it depends on the model's animation 25 and where its data was loaded;
  early exits of `x014_anim_start` leave other values, e.g. 6 or `x014_anim_find`'s). Measured 26 Nov: the original disc's X046 fires
  (50:0, 54:0, 54:1) never reach these two calls in 1,500 frames (no `x014_anim_seek` capture with pr 0x0604B396 / 0x0604C2E8; the 770
  seeks seen come from X014's own caller, pr 0x060969E2, r6 = 9 or 0x2D), so there is no value to quote. The original's own oddity;
  effect.h keeps export 19's two parameters (O114).
  SHC's code keeps r4-r7 across 1ST's divides (0x06020E14, 0x06021024 change r0-r3 only: block 66's ef_view calls
  `s1st_div` twice through r7 with r5 set once) and its shift helpers (the fixed shifts change r4 only, the variable
  ones r0 and r5), and merges tails (ef_end_fade: one `jsr @r1` for `x014_fade(1)` or `sgl_word416_f2(3)`).
- (code, 13 Oct 2026) **X013 status 0x40** (0x06085D00, r4 != 0 skips a terrain test through X022
  0x06070084): skipped for movement type (record +0x51) 6 on S3, 5 and 6 on the PD; sets the status
  (0x06081538(64, unit, 1)), 0x0608151C(36, unit), message 0x8F3. Spell 68's handler (0x06084508)
  set the status itself on S3. Record +0x9A (status nibbles) of party units is never reset on S3; the
  PD zeroes it in every combat snapshot (0x0608030C). Spell 0x0D's handler (0x06085458) takes its
  level index from 0x06087E94 (Panic sets 1, Ink 0) and tests == 1 on S3, > 0 on the PD.
- (verified, 13 Oct 2026) **Sound pump details:** the id map's song number is used as a byte; a group
  loaded from CD plays from SEQ bank 3, group 0 from bank 2. The four music tables are reached only
  through 1ST's five pool words (no other module points into 0x06021558-0x0602190B). X018's sound
  test keeps its row limits at 0x06089FFC (u32 each: music 0x47, jingles 9, effects 0x95, 0x222).
- (verified) **Shining the Holy Ark** text: X2SAMPLE.MES and chunk 0 of every map file (M*.MDX, a
  table of {offset, size} chunks) are SF3's X5 Huffman format with a 3-word header {font, context
  table, block table}, loaded at 0x00218000; blocks hold up to 256 strings and the last runs to the
  context table. Item n (210): name 0x48D + n, type/effect line 0x3BB + n; its icon is entry n of X07's
  table A (palette X09 +0x64).

## Compiler patterns and other tools' tables

- (verified) GCC's switch in SF3 code: `mov #n,rA` ... `cmp/hi rA,rB` (bound, with a `bra` to the
  default), `mova @(T),r0; mov.w @(r0,rB),rB; add rB,r0; jmp @r0`, then n + 1 s16 offsets from T.
  `tools/sh2/disasm.py` follows these (12 Oct 2026); before, case bodies reached only through a table
  were missed and their literals were never translated by the ports (S1 battle 114's AI call).
- SF3Tools by Rika (C# source, table layouts per scenario) agrees with most table layouts above.

## Scene loop rows, battle headers, sprite sets (17 Oct 2026)

- **X002's scene loop reads the row first** (0x0602CB2C-0x0602CB4A): r10 = *(0x06030260) + 16 x scene,
  then slot 1 (0x0602CE78, phase 0) in the delay slot, then from r10: +12 -> game state +0x103, +4 (battle
  id) -> +0x18, +10 (map) -> +0x1A, and battle id != 0 picks the battle branch (0x0602CCBC: X007 0x1CA,
  0x1CD, 0x1CE, X013 0x1CF, X014 0x1D0, 0x1D1 to 0x0609D800) over the room branch (0x1CB X008, 0x1D3,
  0x1D6, 0x1D7). Anything that changes the scene number inside slot 1 has to leave a
  matching row at the old number.
- **Battle scene headers** use the field header's first slots the same way: words at +0x0C (talk), +0x18 (warp
  table), +0x24 (P, placement tables: P+0 points at five table pointers), +0x30 (init data), then stubs 5-8 (battle
  start, before a turn, ...). (Corrected 19 Nov 2026: this note said battle headers were short, with code from
  0x0605E06C, and room headers ran to slot 31+; it is the other way round: field headers have 9 slots ("Field scene
  header"), S3 battle headers 45 ("Battle header sizes"), and X1BTL301's first function is at 0x0605E2BC.)
- **Sprite sets are relocatable.** A set's entry {u16 id, w, h, u8 directions, 7 bytes (+0x0C: a 16.16
  scale, e.g. 0x00010CCC), u32 frame table, u32 animation table}; animation scripts are u16 (frame,
  time) pairs ending at a command (0xF2 loop, 0xFE hold, 0xFF end) and hold no offsets, so a set can be
  cut out of one sheet and composed into another under any sprite id (`tools/monsters/sets.py`; every S3
  battle sheet recomposes to identical sets). Battle units are looked up by sprite id 0xC8 + index; HUD
  figures are not (S3's Villager figure carries 0x113, index 0x4B).
- **The PD's X007 tables** sit 0x40 below S3's: HUD figures 0x0605CCA0, sprite sets 0x0605CFA0 (literals
  0x06054D70 / 0x06054C74 as S3's); its ENEMY.CHP / ENEMYS.CHP differ from S3's.

## Chests, barrels and map painting (17-18 Oct 2026)

Research reports (code read, data checked on all four discs) were checked in Beetle where marked.
- **A chest** (code; Beetle unified117) is three things, the same in battles and rooms: an event-grid cell
  of type 3 with id n (byte 0x30 | n at 0x060B8000 + z * 64 + x), a talk entry in header slot 1's
  table {key facing << 30 | 0x00130000 | n, u16 flag, u16 0, action 0x01000000 | item (0x02000000 |
  gold; | 0x00010000 locked: only monsters, unit > 59, open it)} and the map's chest model (header mesh
  1, mesh 2 if locked; 97 of 98 S3 maps have them, many S1 maps lack mesh 3). At map load a spawner
  (battles X007 0x06055178, rooms X008 0x0605AAB4; both after header slot 0) makes the object on each
  matching cell, blocks it (terrain byte 0), and opens the lid if the flag is set; its object pointer
  goes to 0x0605DBC0[n] (battles) / 0x0605CCA0[n] (rooms). Opening: battles X007 0x06059D64 (the
  command menu's INSPECT on the faced cell: "finds", "receives"); rooms X008 0x06055940 (the field
  menu's INSPECT: the cell 32 units ahead by the player object's angle; lookup 0x060564A8 in the
  *current* talk table 0x06023AB0, matching type, the id's low byte and the flag). The flag is set
  when the item is taken; a battle and a room on the same map share entries and flags. S3 uses
  0xF00-0xF87 for chests; 0xD00-0xEFF are unused by S3 (static census): compiled scenes take
  0xE00-0xEFF. Header slot 32 (battles) is a separate list of scripted map objects, not chests.
- **Barrels** (code; Beetle unified118) are monster 0x5F (S1's and S3's id alike): X012 forces side 9,
  X005 draws map object 0xC8 + 0x5F as the map's mesh 3; S3's slots: +6 item, +8 s16 1 (it drops),
  +12..+17 = 00 00 00 FF 00 side, +18.. all 0xFF, +50 the "broken" flag. X012 0x060752BE deploys a
  0x5F slot whose flag is set dead (off the field, HP 0). **The flag is set by each barrel battle's own
  header slot 8** (after every action): X1BTL302 0x0605E2F0 scans units 0x80-0xBB and sets X012
  export 44 (0x06075EEC: the unit's slot +50) for each dead 0x5F; 308, 312, 318 the same. The engine
  alone never sets it. Under AI control no force member receives a barrel's item (S3's own barrel in
  302 too).
- **Map files** (data, round-tripped): chunk 5 is word-LZSS and decodes to exactly 0x7000 bytes
  (X006 0x060442E0, every map): +0x0000 walk heights (4 corner bytes per cell, BR BL TL TR), +0x4000
  the cell words (height << 8 | 0x40 slope | 0x80 blocked, set at run time only | terrain 0x0F),
  +0x6000 the event grid. SF3's own encoder is reproduced (greedy, nearest match, distance <= 2015,
  source inside the input): S3 98/98, PD 15/15, S1 109/109, S2 117/119 chunk-5 streams identical.
  Chunks after 5 can move (chunks 1-3 come first; nothing points past chunk 5; the directory at
  0x2000 is read). The surface block (streaming maps, flag 0x0200: chunk 2, or chunk 20 with flag
  0x8000; 0xCF00 bytes, uncompressed) holds the tile words (texture id | 0x1000 H flip | 0x2000 V flip
  | 0x0100/0x0200 rotation, only with header flag 0x0002 | 0x8000 flat, at most 150), normals and
  vertex heights. Heights: cell height = floor(mean of its 4 corners) on all 341 maps; normals =
  the top-right triangle of each neighbouring cell's walk quad at half height, averaged, no clamp
  (within 2/32768 of the stored ones). Map edges are forced to no-entry at load (X006 0x06044430).
  Terrain: each battle file's slot-37 table gives 14 movement types x 16 terrain bytes (low nibble x
  32 = cost, high nibble land effect 1 = 15 %, 2 = 30 %, 0xFF impassable). Rooms have no surface
  tiles but do load chunk 5 (event grid, walk heights). `tools/mpd/mpd_edit.py` does the edits.
  Tile (x, z)'s word is at surface + 2 x ((z >> 2) x 256 + (x >> 2) x 16 + (z & 3) x 4 + (x & 3)) (16 x 16
  blocks of 4 x 4 tiles; the research note's "(z >> 2) x 64" was wrong and put edits on other cells).
  Checked in Beetle (unified119-124): painted terrain read back (a forest cell under a unit: HUD "LE 30%"),
  a raised corner in the walk heights, cell heights and all four mesh copies, retextured tiles in X006's
  tile-id map (0x002CE200, built at load) and on screen (PD Yasha map); an edited map whose chunk 5 grew
  (chunks after it moved) loads and plays. On ship maps (HNSNOP) the deck is a model: the surface tiles
  under it don't show.
- **Per-front maps** (code; Beetle unified125): X002 0x0602CDC0 gives a battle row (one
  with a battle id) its map, music and sprite sheet by the active force (game state +0x101, 1-4) from a
  table of 40-byte entries {u32 scene, u8 music[4], u32 map[4], u32 sheet[4]} (0 = keep; force f's value,
  else force 1's): S3's at 0x06030264, 9 entries (literal 0x0602CE74, loop bound 0x0602CDF6 `mov #8,r5`):
  rows 6-26 force 3 their own map, force 4 the ruins map; row 31 forces 1-3 BTLA8/KUNIEI with
  XBTL3281-3283.CHR. S1's (X002 base 0x06028800, 0x0602DA78, 8: rows 10, 11, 12, 19, 22, 27, 32, 33, force 1
  / 4: SHIEF1-5, HRNAKA, ZOKU00, DAM) and S2's (0x0602F8BC, 11: rows 9-34, force 2 / 4: ZOKU01, TMAP01,
  BTL51B, AMIDA, ...) have the same layout; the PD has none. S3's table alone, on S3's engine, would give S1's and S2's row 31 battles
  BTLA8 with S3's sheet and music, S1 114/117 and S2 203/209/214's ruins fronts S3's ruins maps, and leave the
  other ruins fronts on their main map.
- (code + data, 27 Nov 2026, soundtrack study; `Work/runs/agents/2026-11-27_soundtrack.md`, `data/music/battle_music.csv`)
  **A battle's map music comes from three places.** (1) The scene row's music (+8), started by X002's main loop unless
  flag 0x11A. (2) For a row with a front-table entry, `x002_front_row` (export 5) first overwrites row +8 in RAM with
  music[scenario's force], so the row's own value never plays in those battles (S1 row 22 0x1F -> 0x20, S2 row 17 0x17 ->
  0x19, S2 row 24 0x2F -> 0x30, S3 row 31 0x00 -> 0x44); and `x007_front_change` (0x06056D68, at each round's end once
  the scene set flag 0x22D, the fronts alternating while both have fighters) runs export 5 again and plays the new
  front's song through export 3. S1's X007 (export 3/5 literals at 0x060567D4 / 0x06056708) and S2's (0x06056BF0 /
  0x06056B0C) do the same, so the originals play the front songs too. Every battle with an entry opens front 4 (S3 row
  31 rotates fronts 1-3): most front-4 maps are the hidden thieves' areas (S1 SHIEF1-5; S2 ZOKU01, TMAP01, AMIDA, ZOKU04,
  T_MIZU; S3 ZEEE, ZOKU, TM_OC, YAMIDA, TROCCO, DEKA: all 0x18, S2 T_KABE 0x33), others real second areas (S1 B6 HRNAKA inside the crates, S2 B18 ELINB the second floor 0x2F, S2 B28 SENNAI inside the
  tank, S3 B10 TODI00, S3 B17 AHIRU2 0x2A). (3) The battle file's own requests (`s1st_sound_cmd`): mostly cutscene songs
  followed by F0 + export 3 or F9 (the area song back), endings in slot 9, and five re-requests of an area song by its
  literal id: S1 X1BTL128 0x0605E8B0 (0x22), S2 X1BTL226 0x0605F79C (0x11), S2 X1BTL228 slot 16 0x0605E684 (0x22 / 0x09)
  and 0x0605EB5C (0x09, Mad Garvin's arrival: the tank's interior keeps 0x09 from then on), S3 X1BTL328 slot 16
  0x0605EB14 (0x42 / 0x43 / 0x44) and its events (0x44), S3 X1BTL329 0x0605EC5C (0x45). Slot 16 (the map shown
  again) runs after every combat and front change, so a song it requests survives combats.
- (code + Beetle, 28 Nov 2026, Revised Soundtrack, `Work/runs/agents/2026-11-28_rsound.md`) **The scene row's +8 is always the current
  front's song** in a battle with a front entry: `x002_front_row` (export 5) writes music[front - 1] (else music[0], else the
  row's own) into the row in RAM at the battle's start and at every front change (`x007_front_change` runs it before export 3),
  so scene code that wants "this area's song" can ask export 3 (`x002_play_scene_music`: `s1st_sound(row +8)` then 1ST's pump) in
  place of a literal id. The Revised Soundtrack item does so at the scene files' own requests (`RS_PLAY`, decomp/include/
  revised_soundtrack.h: S1 X1BTL128 0x0605E8B0, S2 X1BTL226 0x0605F79C, X1BTL228 0x0605E684, S3 X1BTL328 0x0605EB14 and its cannon cuts,
  X1BTL329 0x0605EC5C) and puts the CSV's songs in the tables the engine reads: the bank's rows (+8) and fronts (S1/S2/PD,
  `bank['rows']`, `bank['fronts']`), S3's X002.BIN at 0x0602F7D0 (16-byte rows, music halfword at +8) and 0x06030264 (40-byte entries,
  music bytes at +4). A front byte of 0 takes front 1's (S2's fronts 1 and 3 hold 0 where only 2 and 4 are used), so the item writes every
  front of a battle together. The literal-id form is why a literal could not simply be replaced by a constant: the song of a
  front is data (the user's CSV), so the sites ask the engine for it. Size: a request through inline row arithmetic
  (`s1st_sound_cmd(*(s16 *)(row + 8))`) outgrew the packed slots of S3 X1BTL328's 0x0605EB14 and 0x06060158 (the packed build
  refuses a function with switch code that finds no place: "carries build option code"); `RS_PLAY` (export 3 in place of
  `s1st_sound_cmd(id)`) is about the same size and packs everywhere but S2 X1BTL226 0x0605F79C (C 1620 bytes against a slot of 1612
  with the item on), which the image takes relinked, as it takes S1 X1BTL115 with the Synchronology's cut.

- (Beetle, 26 Oct 2026) **The file-load wait.** 1ST 0x060120D8
  (SCENE_API "wait" after 0x060124BC loads) counts the 16 32-byte load-queue slots at 0x06024400 ({file id, dest,
  offset, size, callback, arg, +24 pending, ...}) whose +24 word is set and, while any is, waits a frame (1ST
  0x060111C0, skipped while byte 0x06021971 is 0xFF) and counts again; it never gives up (after 0x257 frames by the
  vblank counter 0x060214CC it only re-arms its reference). The 1ST decompressor 0x06012FF8 (source r4,
  destination r5) reads no other argument.
- (Beetle, 26 Oct 2026) **Scene force lists and stack buffers.** S3's scenes call X002 export 20 (force list,
  0x0602A0F0) 140 times, ported scenes and modules 31 more (scratch enumscan.py: the `jsr` through a literal
  0x0602A0F0, r5 = r15 + k, the frame from `add #-N,r15` or `sub Rm,r15`). A full list (60 ids + the -1 end mark)
  needs 122 bytes; every scene buffer is 124-176 bytes except X1BTL310 0x0605F0E4 and X1LECHA2 0x060607CC (120). A
  corrupted return address whose high half is 0xFFFF is the sign of an end mark on a saved PR: find the buffer by
  dumping the stack below the slot (one of the test saves, unified129 state 14, held the list 0x07, 0x1F ... 0x6C, then FFFF over
  0x0605E482). The overflow can happen frames before the crash: the function that owns the frame may wait
  (X1BTL310's runs through Jane's scene), so replay from an earlier state when the slot is already bad.

## The data library, X002 (code, from the decomp, 27 Oct 2026; `decomp/s3/x002.c`)

All 88 functions of S3's X002 (0x0602A000; the 82 the disassembler finds and 6 reached only by calls) are in
`decomp/s3/x002.c`; exports by slot are in `SCENE_API.md`. What the C showed beyond the notes above:

- **Record getter** (export 11): any id that isn't 0-59, 0x80-0xBB or 0x7F debug prints the id and "CNO ERR"
  (0x0602A3F0) and returns 0x06030400, the first byte after the module, never 0: a bad id writes there.
- **Items.** Row (24 bytes, 0x0602D54C + 24 x (kind & 0x1FF)): +2 type (0-9 not equipment; weapons 10-99; type / 10
  above 9 an accessory; 0x81 any class), +3 flags (bit 0 sets record +0xA6 bit 0 while worn; 0x10 counted when sold;
  0x20 / 0x30 listed by the count exports' mode 1; 0x80 counted to 99, below), +4 equip rules (1 promoted: class
  +0x78 above 31; 2 twice promoted: above 71; 4 only the characters listed at 0x0602D544, 0xFF-ended; 8 male, 16
  female: record +0x0F 1 / 2), +6 / +7 attack / defence (signed), +8 weapon class (the skill table below), +14..+21
  four modifiers {kind, signed value}, +22 the spell it casts. A unit carries 4 items at +0x30 (s16: kind, | 0x4000
  cracked, exports 47 / 48) and wears a weapon at +0x2C and an accessory at +0x2E. Can-equip (export 42): 0 yes, -1
  not equipment, -2 not one of the 8 weapon types at record +0x5A, -3 not listed, -4 wrong sex, -5 / -6 not
  (twice) promoted. Equip (45) swaps with what was worn; dropping (46) moves the later items up. Give (44): the
  leader (0x06030D50), then the active party, then the reserve.
- **Weapon skill**: 4 entries at record +0x62, {type, level 0-3, u16 points to 9,999} (export 54 adds points),
  taken for the worn weapon's type when missing (export 53, and the end of the recompute) while one is free. The
  recompute adds `0x0602D39C[4 x weapon class + skill level]` (signed) to attack; a modifier of kind 17 gives the
  weapon's spell, `0x0602F734 + 5 x value`: {spell, its level by skill level 0-3} to +0x2A / +0x2B (0: none).
- **Current stats** (export 36, 0x0602AB00): +0x85..+0x94 (attack, defence, agility, +0x17..+0x1B, 8 resistances)
  start from +0x14..+0x23; the weapon and accessory add their attack / defence and modifiers (kinds 1-16 those 16
  values; 17 the spell, characters only; 18 +0xAE = value, characters only; 19 +0xAA += value (critical, X013); 21
  +0xA6 bit 7); a character's skill bonus; statuses: +0x9C attack +15, +0xA8 attack + base attack, +0xA7 adds
  +0xAC to +0x1A, +0x9D > 0 (boost) defence and agility + base x +0x4F %, < 0 (slow) - base x +0x4E %, +0x9B
  resistances +30. Clamps: attack, defence, agility, +0x18 0-250; move 0-15; +0x19 0-3; +0x1A 0-10,000 but stored
  as a byte; +0x1B 0-200; resistances -100..100.
- **Stat changes** (exports 55-63) clamp: HP to max HP, MP to max MP, max HP 999, max MP / attack / defence /
  agility 250, +0x17 / +0x18 9; each returns the new value. Learn (40): a known spell a level up (to 3, 0-based),
  else the first free of the 3 slots at level 0, else -1.
- **Deals and depot** (0x06030DF0 rare items sold to shops, exports 50-52; 0x060311A0 the depot, 73-75): a nibble
  per item 0-299 (0-9; item k in byte k / 2, the even one high), or for items with row flag 0x80 a byte (0-99) from
  index 150 on, by the table 0x06036520 that new game builds (0x0602C0B4: more than 106 flagged items debug print
  "ERROR EXTENDED ITEMS TOO MANY."). A count set past its range is clamped and returns -1.
- **Force restored** (export 65, the church's and a lost battle's heal): HP and MP to max for members alive (0 HP
  stays 0), statuses +0x9B..+0xA2, +0xA4, +0xA5, +0xA7..+0xAB, +0xAD cleared, +0xAF = 0xFF; poison (+0xA3) and
  +0xA6 kept.
- **An earlier scenario's save carried over** (export 32, 0x0602B3D4, from X032): play time, game state +0xF4..+0xFC,
  +0xFE, +0x118..+0x11B, +0x11D, +0x11E, +0x102 and the 128 battle rounds, depot, deals, friendship; then by version
  (save +8 & 0xFFF0) F310 (scenario 1): flag bytes 0-9 and 0x70-0xFF, characters 0-19 and character 20's name,
  flag 0x160; F320 (scenario 2): flag bytes 0-0x13 and 0x20-0x17F, characters 0-19 (only character 0's name unless
  flag 0x160 shows scenario 1 was carried over too) and 20-39, the save's character 31 becomes character 7 with
  31's friendships (31 keeps its S3 record), flag 0x161; F330: the same flags, all 60 characters, S3's battle-won
  flags (0x3D1-0x3F7) cleared, flag 0x162; another version returns -1. Always after: characters 7, 31 and 32 in
  force 3 (32's AI flag cleared), 42 leaves with flag 0x81B, characters 0-39 at full HP on side 0 with flag 0xE00
  + id set for each that was down.
- **The main loop** (export 0, 0x0602C7E4; X001 calls it at boot): set-up (the scene file caches forgotten, X032
  and file 0x1E1 queued, the chapter file to 0x002E0000; a debug continue with 0x060214D0 and pad bit 0x800), then
  per scene: a fade (white with flag 0x100), sound 0xFB unless flag 0x101, sound 0xFE; **flag 0x119 = a lost
  battle**: every member at 1 HP without poison, then export 65 (so all are healed, the fallen too), sound 12, file
  0x19D (X003 slot 14) and its slot 12, the save menu (X032 slot 9) when that returns 0, flags 0x10F / 0x113
  cleared. Then export 1 modes 0 and 3, row +12 to +0x103, the area (below), export 5, the music unless flag 0x11A,
  battle id and map to +0x18 / +0x1A; the room modules (X008 0x1CB, 0x1CF, X017 0x1D3, 0x1D6, X022 0x1D7) or the
  battle modules (X007 0x1CA, 0x1CD, X012 0x1CE, X013 0x1CF, X014 0x1D0, X015 0x1D1) loaded when the other set is
  in, flag 0x103 in battle; the scene runs (0x06054500; a room gets the entry) and returns the exit: 9999 ends the
  loop (returning file 0x19D's last result), anything else warps (export 2). Caches: 0x0603664C the scene file
  (export 82 forgets it), 0x06036650 the sheet, 0x06036658 the text bank, 0x0603665C the scene prefetched;
  0x06036654 = 1 once a warp happened (the opening, export 71, plays movie 0x1AD only then).
- **Area flags** (0x0602D088, each scene): flags 0x200-0x2FF are cleared unless flag 0x109 is set; entering
  another area (scene row +0, last at 0x060303DC) also clears 0x300-0x37F, sets flag 0x12F and +0x119 = 0xFF;
  flag 0x144 is cleared.
- Portrait id (export 67): 0x800 | n is n; character id + 60 x class tier; id 60 by the active group
  (1 0xF6, 2 0xF0, 3 0xB4 while game state +0x18, the battle id, is above 93, else 0xD9); an actor 61+ through its
  map object's sprite key (object +0x58 -> +0x22, when +0x5C's low nibble is 1) in the table 0x0602D3B0 ({key,
  portrait, portrait}, -1 ended; "Actor → portrait" above); -1 otherwise. (text, 16 Nov 2026) Id 60 is the group's **adviser**, not its leader: the lines the
  scenes say with actor 60 address the leader ("What should we do, Prince {Medion}?" S2, "{Julian}, thieves are
  after the treasure..." S3) and S1's are Benetram's (S1 battle 15's ambush: "What...?", answered "Enough with your
  speeches, Benetram"; S2's copy of the scene gives it to Benetram). Set scenario (83): 0 cycles +0x101 1-3; 1 / 2 / 3 also set leader 0 / 20 / 7 and
  group (+0x102).

## Battle results, X013 (code, from the decomp, 27 Oct 2026; `decomp/s3/x013.c`)

  (26 Nov 2026) With OPT_SPRITE_PORTRAITS an actor whose sprite key has no row gets 0x4000 + its sprite id when it is a battle
  unit (ids 128-191: monsters, bosses, side-0 guests) or drawn with a battle unit's sprite (0xC8-0x187, 200 + X007's
  sheet row); the townspeople's sprites (60-0xC7) and a sheet's own poses (0x189 up) keep -1. X022 makes the face.
- **Functions the disassembler misses.** There are 20, reached through registers and without a prologue:
  - the combat-script writers 0x06081508/151C/1538/1560 (1-4 words) and 0x06081590/15C4 (command 30/31 with a value, or command 33 alone for -1);
  - 0x06082358, 0x0608243C, 0x060825CC (the healer classes 3, 6, 35, 38, 52, 54, 62, 75, 80, 88, 95, 103), 0x06082608 (is an id in a zero-ended byte list);
  - 0x06083570, 0x06083D44 (the split-damage list), 0x06084940, 0x06085E68, 0x06085FDC (pair rate), 0x06086470, 0x06086978 (spell effect code), 0x060869CC (special effect code);
  - two empty functions: 0x06082584, the after-hit call where S1 has Titan's barrier, and 0x060865D0, an effect handler that does nothing.

  0x06085E68 (a unit's partners in reach) is referenced nowhere: dead code. Data sits among the code at 0x06080090 (12 bytes X048 reads) and 0x060813CC (a debug string). The tables start at 0x06086A0C.

  **X013's room with Retail debug mode** (x13r, 4 Dec 2026). The relinked X013 (Definitive S1 / S2 / all-in-one) ends its code at 0x0608628C: S1's AI search (1,920 bytes, banks_build S1_X013_ROOM) fills the rest of the region to the tables at 0x06086A0C, so the code has 25,072 bytes. The debug tests (`DEBUG_ONLY`, kept with the Tweak) cost 464 bytes of C unrelaxed in nine functions (x013_action +104, x013_special_side 0x06083AAC +108, 0x06082DDC +76, 0x06082710 +72, 0x060813DC +28, 0x06082F64 +32, 0x06083F64 +20, the snapshot and the cast +12 each). With Enemy Levelling and Changing Weather beside them the functions needed 25,032 (S1, S2) / 25,044 (all-in-one) relaxed bytes plus 16 of islands: 24 / 12 bytes of slack, and no layout found room (its code doesn't fit unrelaxed, 25,556 bytes, so relink_modules lays out the sizes of a scratch link first: about 510 bytes smaller than unrelaxed, where a settled layout gets about 710; those sizes found no place in the original's order or the other orders, so the relaxation never settled). **Two dead functions**: 0x06085E68 (`x013_partners`, 88 bytes) and 0x060823C4 (`x013_heal_points`, 116 bytes: a healer's healing as points, amount x 400 / max HP; a hidden function, no literal names it) have no caller in X013's C (all 146 functions are in C), no C of any module names their addresses, and the relink's reference scan (every word of every module, 1ST and the scene files: `scan.txt`) has no word naming either. With OPT_DEBUG_ROOM (the Tweak's room switch, STRIP_DEBUG off) both are emptied to an `rts` (`X013_DEAD_EMPTY`): 196 bytes. Off: the original's code. Measured (fitcheck S1 S2 ALL, Retail debug mode + Enemy Levelling, Changing Weather, Blacksmith, Weapon colours): X013 laid out in the original's order, 25,360 -> 24,648 bytes relaxed (712 smaller), 408 bytes free before the AI search in the all-in-one, 432 in S1 and S2.
- **During a combat scene** X013's first 4 KB (0x06080000-0x06080FFF) and 0x06083F00-0x06083F3F hold
  combat data (a linked structure from 0x06080000: 0x06080008, 0x0608028C, ...; plain S3 test saves
  mid-combat, 27 Oct 2026). The game reloads X013 afterwards: its functions there run again later in
  the battle.
- **The action variables**:

  | Address | Meaning |
  |---|---|
  | 0x06087E78 | damage or healing |
  | 0x06087E80 (s16) | EXP |
  | 0x06087E84 | attacker |
  | 0x06087E8A (s16) | spell |
  | 0x06087E94 (s16) | level, 0-based |
  | 0x06087E98 | target |
  | 0x06087EA0 | critical; x1.25 for spells |
  | 0x06087EA1 | counter |
  | 0x06087EA2 | "no effect / stop" |
  | 0x06087E90 | a hit count, 1-3 |
  | 0x06087F3E (s16) | the item whose spell is used (0 for a cast): spell power then without element, weapon or support bonuses |
  | 0x06087F4C | pointer to the action (0x0605DC00): +0 kind (0 attack, 1 cast, 2-3 item, 4 use messages 0x930 + 2 id), +2 spell, item slot or id, +4 level from 1, +6 number of targets, +8 targets (s16 each) |

- **The combat snapshot.** *0x06086A0C = 0x060B2000, 120 entries of 24 bytes.
  - +0: unit (s16); +2: HP after the action (s16, kept within 0..max HP).
  - +11 / +12 / +18 / +19: the stacks of status commands 51 / 52 / 58 / 59.
  - +14, +21: other flags.
  - 0x060813DC finds a unit's entry; 120 means none (a debug print, and in debug mode sound 0x202).
- **Spell power** (export 2, 0x06081DA8) uses the spell row (X002 export 39, 20 bytes at 0x0602F16C + 20 id).
  - Row byte 1 picks the kind: 0 attack, 2 healing, others 0.
  - Attack spells use byte 3 to pick the formula, 0, 1 or 2. Each starts from the level's base byte at row +4 + 4 level + 3.
  - Formula 0 adds the caster's element modifier (0x06081AA8: table 0x06086A40, 8 per element row, record +0x50 the row, byte 2 the column), its weapon value (export 9: table 0x06086D04) and its support type 3.
  - Then (100 - resistance) / 100. The resistance is record +0x8D + element (s8), plus the target's support type 11 in formulas 0 and 1, kept within -100..100. Formula 2 has no support.
  - Healing adds the three bonuses, each unless the no-bonus switch is set.
- **EXP.**
  - Healing (0x06081F0C): amount x 20 for healer classes, 5 otherwise, divided by the target's max HP. A single target gets at least 1.
  - Spells (0x060821C8): number of targets + 2 (10 above 7), doubled unless spell row byte 0 is 2. Spell 5 takes the EXP for damage (0x06081FA8, as attacks do).
  - A jitter of +1 or -1, at 1 in 16 each, when the target's HP changed (0x0608212C); the total is kept within 1..49.
  - Level-up (0x06086818) is queued as command 3, except for an id above 60, level 20 in a base class (0-31), or level 99.
- **Luck and statuses.**
  - Luck level (0x06085BA0): the target's current luck +0x89, plus support type 12 for a character, at most 9. It indexes two 2-byte-per-level tables.
  - Byte 0 of *0x06087268 (= 0x06087244: 100, 75, 65, 55, 45, 35, 25, 15, 0, 0) is the "death roll" (0x060828E8: true when random(100) is below it).
  - Byte 1 of *0x06087264 gates and sizes status commands 58 and 59.
  - Status turns (0x06080EAC) count toward 0. A recovery roll from table 0x06086A30 ends them at once (row 1: 100, 30, 20, 10, 5, 3 % by turns left, from 0x06081360).
  - Status 64 lands only on terrain 11 (X012 export 11: map word [z x 64 + x] & 15) unless forced, and never on movement type 6.
  - Statuses 51 and 52 add 3 (4 at spell level 0) to the snapshot stack, within 0..5.
  - A critical spell (0x0608434C) is party side only, at 1 in 12 - 3 x the attacker's weapon-skill byte (X002 export 53: the record's 4-byte skill entry at +0x62 for its weapon's type, added if missing).
- **Regeneration.**
  - HP: rate +0x8B, plus +0xAC while the timer +0xA7 counts down (cleared at 0), at most what is missing; message 0x916.
  - MP: rate +0x8C at most what is missing; message 0x917.
- **Reach** (0x06085DC8): same battle group (+0x98), |dx| + |dz| (+0x7C, +0x7E) within n, height (+0x7D) at most 64 apart.
- **Height class** (0x060819D4): b's height above a's as 3 (above 50), 2 (31-50), 1 (11-30, and below -30) or 0.
- **Friendship.**
  - Level (export 11): X002 export 28's points against 0x06087270 (0, 10, 20, 30, 45).
  - Pair rate: signed byte triangle at 0x0608736C.
  - A KO drops each pair with a level to the middle of the level below, through X002 export 29 (0x06085F28). In a combat scene that queues command 32 and messages 0x8F4, 0x92E; elsewhere message 0x92F.
  - The Soulmate roll (0x06086020) needs 45 points and a roll under the pair rate. A miss costs 10 points; a hit counts only when neither has a soulmate already.
- **Turn end and turn start.**
  - Poison (0x060810B8, record +0xA3 above 0): 15 % of max HP, 30 % above 4 (0x0608168C, at least 1); message 0x919. At 0 HP: message 0x918 and a KO's friendship loss.
  - A lost turn (0x06080E08): status +0xA2 at 1 in 2 (message 0x8D4), +0xA6 at 1 in 4 (0x8D5). Then EXP 1 and the action cleared (*0x06087F4C = -1, one target).
- **Stat effects** (characters only):
  - 0x060865D4 raises base attack, defence or agility at spell level 0, 1 or 2 (X002 exports 59-61, at most 250), then recomputes the stats (export 36).
  - 0x06086768 raises max HP at level 0 (command 42) or max MP at level 1 (export 58, 0..250).
  - The amount is the level row's byte 3, +1 or -1 at random (0x06086580).
- **Land effect.** Export 1 (0x06081E0C) calls the battle scene file's export slot 38 (0x0605E1C8) with (unit, terrain). Battle 1's (0x06062314) returns 0, 15 or 30 % from a 16-byte-per-movement-type table (high nibble of the terrain's byte, by record +0x51).
- **Height hit modifier** (0x06081928): from half b's height above a's, -20 above 45 down to +10 below -30.
- **The hit list**: count at 0x06087EB8 (s16), ids from 0x06087EBA, filled by each hit (0x06083934).
- **Status commands.**
  - Command 51 + k writes record +0x9B + k. Cure clears poison +0xA3 (59) and +0xA2 (58), which confirms the mapping.
  - Each status keeps a stack in the snapshot entry: bytes 11-14 and 17-20 for commands 51-54 and 57-60, byte 13 for 53.
  - 54 and 60 use the target's luck row of *0x06087264 (chance, amount). 57 uses a second table, *0x06087260; a unit with max MP 0 is immune, so it's probably Silence (not verified).
  - A forced cast (x != 0) skips the resist roll and clears 0x06087EA2. Otherwise a roll of 1-100 above the chance resists.
  - 53: a positive stack is cleared (message 0x8F7); otherwise it drops by 4, within -5..5 (0x8E7).
- **Instant death** (0x06082920): ids in list 0x06087128 get one death roll, those in 0x06087140 two; a success takes the target's whole HP. Id 13 takes all HP and 17 all but 1 when the snapshot HP is above a limit.
- **Weapon-skill EXP** (0x06080A8C) goes to the attacker, or after a counter to a character target. The amount is 0x06087E90 (export 54 adds it to the skill entry's u16, at most 9999). A base class (0-31) is capped so its points don't pass 150; nothing is added at 999 or more.
- **A unit down** (0x060834A4, any unit): message 0x8C5 for record +0x46 == 1 (not class 118; the "Melinda checks" of "Results and loss conditions"); else 0x8BD, or 0x8C4 with 0x06087EA6 (attacker) / 0x06087EA5 set. Then 0x0608009C (items given up, below).
- **Export 10** (0x060839D4, the specials candidate list) writes into a buffer in its caller's frame with no bound of its own. With random special data it overruns upward (funcdiff, 27 Oct).
- **Points 0x06087E90.**
  - Damage (0x06082268): a value by the attacker's level minus the target's + 2 (each promotion counts as 10 levels), within 0..7, from 650, 550, 500, 440, 390, 330, 280, 160. The points are damage x value / the target's max HP, + the value again on a kill.
  - A healer class's healing (0x060823C4): amount x 400 / max HP.
  - Converted to 1-3 (0x0608243C) or 1-5 (0x06082358) by /100 rounded away from 0.
  - Weapon-skill EXP takes the points from there (0x06080A8C).
- **The "other" spells** (0x0608687C): for each target, skipping record +0x45 bit 1. Spell 26 raises a stat (attack, defence or agility by level), 27 move or luck (level 0 / 1, total at most 9: X002 exports 62, 63), 28 max HP or MP, 29 a level. Spells 21 and 25 go to an empty handler. Then message 0x8D1 when nothing happened, else the target goes on the hit list.
- **Status 53 both ways**: 0x06084D1C raises it (+3, +4 at level 0; a negative value is cleared, message 0x8F8), 0x06084E00 lowers it.
- **0x060823C4 is a hidden function** with a prologue but no literal reference, in the same uncovered range as 0x06082358 and 0x0608243C.
- **(27 Oct 2026, the rest of the module in C)** An action, export 0 (0x06080B5C; X007's turn, the action at
  0x0605DC00: +0 kind, +2 spell or item slot, +4 level from 1, +6 targets, +8 the targets):
  1. The snapshot (0x0608030C) clears every action variable, the debug words 0x06087F40-0x06087F48 included (so
     those only act when the debug module, file 0x1E5 run at 0x06048D00 under flag 0x128, sets them after it),
     starts the drop list at X002's *0x0602A360 and the command script at 0x060C8000, and writes the 120 entries.
     Units of classes 145, 162, 166, 185, 187 (and 164 while flag 0 is clear) get barrier high nibble 15 there.
  2. Command 1, the lost-turn roll, then by kind: 0 an attack (0x06083780), 1 a cast (0x06083D7C), 2 or 3 an item
     (0x06083F64), 4 the use messages.
  3. Command 4 (9), weapon-skill EXP, friendship (0x060808A4), the results (0x0608067C), the drop list ended,
     command 32 (-1); the shown specials, target count and spell / level / item are copied into X014
     (0x060884B0-0x060885DC).
- **An attack** (0x06083780): critical roll, counter roll, the hit, EXP for the damage (0x06081FA8, also spell 5's)
  and its jitter, points; a counter (the target still standing) runs the hit the other way round; then the script
  (0x06083204: command 27, the damage messages, a miss message 0x8CF + X014 export 80's kind), the special's status
  effect (0x06083590, by the special's list), both sides' KO, and at 1 in 4 a quarter of the damage back (0x8C1).
- **Critical roll for attacks** (0x06082CE4): always when berserk (+0xA8); never on a target with +0x46 == 1 or by an
  enemy with no critical special. Chance: by the number of ready critical specials (0x060871DC: 3, 20, 30, 40, 50 %) +
  record +0xAA, +20 when the attacker's equipment has a bonus against the target, -20 the other way round, + the
  attacker's support type 2 - the target's type 8, at most 100.
- **Hit roll** (0x06082F64; the counter's with the roles swapped), a miss sets 0x06087EA2:

  | Case | Miss chance |
  |---|---|
  | target +0x46 == 1, defender asleep (+0x9E) or paralysed (+0xA2), after a critical or counter | none |
  | attacker with +0xA0 or +0x9F | 75 % (nothing else) |
  | defender of movement type 6, attacker not a flier (5, 6) | 25 % (nothing else) |
  | otherwise | 1 in 32, plus 1 in 16 / 8 / 6 / 4 by a character defender's dodge support (type 9) level 1-4, plus 1 in 16 / 8 / 6 when the defender stands 1-3 height classes above |

- **Equipment bonus** (0x06081754, a against b): the two equipped items' bytes 10-13 are two {kind, value} pairs. Kind
  1, 2, 3 counts against a unit whose items have a pair of kind 3, 1, 2; kind 4 against movement types 5-6; kinds 5-8
  against a monster whose class is in the lists 0x06086C98 / CB8 / CDC / CF8. The best value counts; export 1 adds it
  to the damage and keeps it in 0x06087EAB.
- **Damage** (export 1, 0x06081E0C): (attack + support 1 - defence - the target's supports 7 and 14, at least 0) x
  (10 - land effect / 15) / 10, at least 1, + the equipment bonus. The height modifier is worked out and not used. A
  hit (0x06082B2C): at least a tenth of max HP (at most 10) when a special other than 2 shows, +- up to 15 % (two
  rolls), + the special's damage; barrier 2 halves, 3 leaves 1 HP, 7 makes 0, 6 makes 1; a special's instant death
  takes the HP.
- **The special shown** on a critical / counter (0x06082710, into 0x06087EB4 / EB6): one of the unit's ready
  specials of that kind, the later ones likelier (of 2: 40 / 60 %; of 3: 30 / 30 / 40; of 4: 20 / 20 / 25 / 35);
  none: 1 for a critical (15 berserk), 2 for a counter. 0x06082624 takes out the specials of list 0x060871C8 when the
  target's barrier high nibble is 15. A special's damage (0x060829F0): byte 1 of its row (0x06086D18) 100 means byte
  3 scaled by the target's resistance to element byte 2; else a value peaked at byte 2 between bytes 1 and 3; + 30 %
  of defence for the list 0x060871C0.
- **Items given up** (0x0608009C, after any hit or KO; only for a character attacker, or class 181 in battle 103): a
  container (+0x4C == 14) gives its first item when hit and all of them when down (messages 0x8C3, or 0x91E for class
  108); any other unit, down, its +0x4A item at 1 in 0x06086A12[+0x4C - the attacker's support type 6], once per
  action and never to an AI-controlled attacker (+0x96 == 1). X002 export 46 takes the item out.
- **A cast** (0x06083D7C): Fake Charm becomes a random summon; Blessing (70) becomes 73 on a **target** of a side other
  than 0 and 8; the MP cost is the level row's byte 2 (Shining: all MP). Too little MP: message 0x8D2. **S3 slip**: the
  silence check reads +0xA1 of the unit whose id is the caster's snapshot index, not the caster's.
- **An item used** (0x06083F64): 0x06087F3E holds the item (so item spells get no bonuses); the spell and level are
  item bytes 22-23; byte 3 bit 4 uses it up when it hit anyone, bit 2 breaks it at 20 % (X002 export 47 for a carried
  item, bit 0x4000 on equipment; message 0x8A9).
- **Spell effects**: Cure above level 1 (0x06084B74) clears every status the target has (commands 54-60, 63). Spell 19
  (0x06085010) sets regeneration: +0xA7 turns, +0xAC = 5 HP a turn (its power is worked out and not used), half at
  once. Spell 5 (0x06085280) is a death roll by luck, else attack damage. Spell 58 (0x06085850) damages another unit,
  then raises statuses 52 and 53. Confuse (0x06085458) at level 1 falls back to level 0's effect when its roll misses
  but level 0's would hit.
- **Results** (0x0608067C): a monster down gives its gold (+0x48) x (100 + support 5) % into 0x06087E8C (at most
  0x7FF4); EXP x (100 + support 4) %; record +0x79 counts times down, +0x7A kills; commands 33 and 9 (EXP, gold).
- **Friendship** (0x060860EC, 0x060808A4): healing gives the caster +1 with each healed unit; otherwise each enemy hit
  gives +1 (+2 on a kill) with the living unit that hit it last (record +0xAF), while below level 4, each with the
  Soulmate roll; the risen levels show as messages 0x92C / 0x92D.
- **The turn end** (export 4, 0x06080F20; X007 calls it after the unit's action, so "turn start" in earlier notes was wrong): HP and MP regeneration, poison, every status counted down with its
  message (0x906-0x915; still asleep 0x91A), the stats recomputed.
- Calls out found on the way: X002 exports 12 (event flag set), 46 (an item taken out), 47 (a carried item marked
  broken), 64 (which of the unit's weapon types its weapon is); X012 export 21 (reach between two units, -1 none);
  X014 exports 73 / 74 (a unit's model, its file), 80 (a miss message kind), 85 (an effect's animation slot is 38);
  1ST 0x060146C4 (a debug window), 0x0601431C / 0x06014354 (debug value prints), 0x06011F7C (the load-queue flush).

## The battle library, X012 (code, from the decomp, 27 Oct 2026; `decomp/s3/x012.c`)

All 206 of S3's X012 functions (0x06070000; 181 the disassembler finds, 25 reached only by calls) are in
`decomp/s3/x012.c`: the hybrid runs no original X012 code. Exports by slot: `SCENE_API.md`. What the C showed:

- **Movement costs** (export 0): a Dijkstra over a bucket queue (2,048 buckets by cost at `*0x0607B8E8`, links
  0x0607BB00 / 0x0607DB00). A straight step onto a cell costs its terrain's cost (0x0607FF10: 64 for every terrain,
  0xFFFF for terrain 0; the scene's hook 37 can change it per unit) x the height factor for the height difference,
  >> 13, at least 1. A diagonal costs x 362 / 256, never onto terrain 0, and is tried only next to an open straight
  neighbour. The factors (0x0607FB00, rebuilt each fill): flat 0x1CCC, so a flat step costs 57 against movement x 64;
  down d: 8 d^2 + 114 d + 0x1CCC; up d: 16 d^2 + 327 d + 0x1CCC; mode 1 (movement types 5 and 6, record +0x51)
  2 d^2 + 41 d and 2 d^2 + 352 d. A climb of more than 9 (mode 1: 65) or a drop of more than 17 (mode 1: never)
  needs attribute flag 0x40 in both the cell and the mover's cell. Blocked cells (0x80) are never entered.
- **Move range** (exports 52, 65, 6): no movement when the slot has flag 2, or flag 8 while the slot param's event
  flag is clear (export 65's flags 1), when +0xA9 is set, or for unit 31 in battle 100. The mover's own large-unit
  cells are unblocked; the cells of every unit its side is hostile to are blocked meanwhile (export 74); the scene's
  hook 35 runs before and after. 0x0607BAE0 records the last kind made: 2 a unit's range, 0 from a given cell, 1
  path costs (256 cells of movement, side 9 always blocked, hostiles only with +0x45 bit 0).
- **Paths** (export 23): walked back from the target to the start through the neighbour whose cost plus the step
  is the cell's (the lowest; +x, -x, -y, +y, then diagonals). Export 29 cuts a path after 1-3 cells (random(140)
  below 50 / 90) and then past any cells of terrain 10.
- **Sides.** The scene's P+0x0C mask for a side lists the sides it is not hostile to; P+0x10 its allies. Hostile
  (export 69 mode 2, occupancy mode 2): every side but its own, side 3 and the P+0x0C ones. Allied (mode 1): its own
  and the P+0x10 ones. Export 74 blocks every side but its own and the P+0x0C ones; side 9 always (bit 9 of the mask
  is cleared), side 3 too. Charm (+0xA4) swaps the modes; Confuse (+0x9F) or berserk (+0xA8) takes every side but 3.
  Battle 101: unit 0x80's allies leave out side 9.
- **Reach.** Diamonds by radius 0-3 at 0x0607B97C: 1/5/13/29 squares {dx, dy, the largest height difference}. The
  range collector (0x06071AEC; exports 13-15) takes the far diamond less the near - 1 one: cells on the map, terrain
  not 0, within each square's height difference; their occupants by side type (weapons 1, the unit's enemies;
  spells row byte 0); duplicates removed, the unit itself listed last. Flag 0x135 is set when far is above 1 and a
  target is a large unit. A heal spell (row byte 1 = 2) lists the wounded first, lowest HP first. The scene's hook
  29 can answer instead. Export 21 tests one target the same way (a large target is always in reach, at far).
  **Export 16 is the force members next to the unit** (radius 1, ids up to 0x7F), not weapon targets.
- **Attack positions** (export 20): the cheapest reachable free cell (export 58) in the target's diamond ring;
  export 64 the same over a plain |dx| + |dy| ring without the height test. Terrain 10 is never chosen.
- **Spell areas** (export 18): the level's area byte, row +5 + 4 (level - 1). Areas 1-3 by the shape table
  0x0607B9D8 (one cell, plus, radius-2 diamond) within each square's height difference of the aimed-at unit's cell;
  area 4 every unit of that unit's own and allied sides (type 3: every side but 3). The aimed-at unit is listed
  first. The scene's hook 30 can answer instead.
- **Large units** (record +0x45): bit 2 a 3 x 3 square, bit 4 5 x 5 (blocking only: the occupancy map, and so
  targeting, sees one cell), bit 5 the radius-2 diamond.
- **Castable spells**: the three spell slots at record +0x24; a silenced unit (+0xA1) of side 0 or of class 2-3
  (+0x44) has none; a level's MP cost is row +6 + 4 (level - 1).
- **AI.** Bits 4 and 5 of the AI word (+0x74) can't be set: both setters OR the value in and then clear the bit. The
  AI counter (bits 12-14) restarts at 0 past 5 for kinds 3 and 5, else at 7. A weighted pick (0x060787B8) draws
  random(240) against row k of the byte table 0x0607BAC4. Badly hurt (0x06074B20): HP below two thirds of max up
  to level 10, a quarter up to 50, a fifth above. A kill can switch the AI mode (0x06075FD4: the mode's target
  byte a monster with no HP, its byte 36 bits 2-3 = 1: mode = byte 36 >> 4).
- **Attack scores** (0x06077048): the score function by difficulty (flag 0x11D +1, 0x11C +2) and class (+0x44; a
  force member counts as class 2) from the table 0x0607BA04: difficulty 0 by distance, focus, HP share, max HP for
  classes 0-3; 1 focus, focus, HP share, max HP; 2 and 3 HP share for all. Each scores 16 for a kill, else 1, plus:
  by distance (576 - 2 dist) / 32 and +1 for the force's leader; focus +2 when the attacker's AI byte 3 names the
  victim; HP share +1 when the damage leaves at most two thirds of its HP, +1 at a fifth of its max HP or less, +2
  for the AI byte 3 victim; max HP +1 at a fifth of max HP; then the scene's hook 40. A spell's score (0x060770EC)
  sums its targets', with the level's power split among them for spells 33, 38-41, 43, 45, 52-55 and 62-65.
  Levels compared (0x06077CF4) count a promoted force member +10 (tier 1) or +30 (tier 2).
- **Routes**: a mode's target byte 192-224 is a route of the table's points (count +0xC3E, a stop flag +0xC3A,
  points +0xC40 + 22 (byte - 192); AI bits 16-17 the next point); 0x0607AB88 steps it, back to the first point at
  the end unless the stop flag is set, else on to the mode in the order's byte 36.
- **Regions** (exports 33, 43, 26, 68): kind byte 3 is a triangle, anything else a quad tested as the triangles
  1-2-4 and 3-2-4; a unit on an edge is inside. Region flags 0x200 + k (group 2: 0x210, 3: 0x250, 4: 0x260).
  Guests (code-91 slots) aren't counted while flag 0x139 is set. Battle 90 skips the region round once game state
  +0x11F bit 0 is set. A trigger's condition is a region (low 7 bits): bit 7 clear fires once,
  bit 7 set holds only while a unit is inside (0x06076740 clears it on leaving); export 40 asks for a bit-7 one.
- **The AI turn** (export 22, X007 per unit): flag 0x13B cleared. A unit with +0x97 set, triggers and no slot
  flag 4 first runs its region triggers: any that fired switch its mode (0x060768D0); with none fired yet and
  trigger 0 set it takes trigger 0's mode (action 1) or, holding a region trigger, the slot's mode byte 15, and
  approaches that target (export 39); failing, the turn ends (cmd 99, returns 10). A monster counts its turns
  (record +1): with +0x98 4 and +0x45 bit 0 its first turn is skipped. Then the mode after a kill, the AI points
  (point 0 the leader's cell, point 1 the slot's chosen target or a cell to wander to) and the strategies of its
  class (+0x52; force members class 0; slot flags exactly 0x200 class 3) in turn until one acts. A confused unit
  (+0x9F) with no plan does command 4 with random(5) (+10 with +0x97 set, +5 for +0x0F 2). Confused or charmed
  units pick their strategy at random instead (up to 3 tries, 7 in 10 the action slots, else healing, refused when
  the plan targets the leader, the first boss or itself).
- **Strategies by class** (0x0607BAA4; each 6, a frame's wait before each): 0 the scene's override (hook 19),
  following its mode's target, the action slots, healing, the scene's hook 33, its order (export 51); 1 the same
  with healing before the slots; 2 hook 33 before healing and the slots; 3 the slots and healing before hook 33 and
  following its target.
- **Action slots** (0x06077EB4): a monster draws up to 6 times from its six slots (+0x54..+0x59) with weights row
  +0x53 (0x0607BAC4: row 0 even, 40 each; row 1 60/53/45/35/27/20; row 2 84/69/55/25/5/2, of 240; rows 3 and 5 step
  the AI counter through the slots in order). Slot kinds: 0 the weapon (export 61), 1 magic (export 49 mode 0), 2
  breath (mode 1), 3 the scene's hook 20, 4 an item (export 35), 5 hook 34; a kind other than the weapon that found
  nothing isn't tried again that turn. A berserk unit uses only the weapon; a force member under AI plans both the
  weapon and magic (0x060788A4): of two plans the one that kills (score above 14), both: the weapon; neither: the
  weapon 5 times in 8.
- **The target** (0x06079988): the scene's hook 36 may change the scores first. The slot's own choice wins when it
  is a candidate (flag 4: record +0xAF unless AI bit 5; flag 0x400: +0xAF or the slot param; flag 0x10: the slot
  param). Otherwise the top score; of ties (with a score up to 14) those the scene's hook 39 ranks lowest, then the
  nearest by the cost map, then one at random. The strategies record the score: weapon 0x0607BAF8, magic +2, item
  +4.
- **Magic** (export 49): mode 0 the highest castable level of each attack spell; of the spells with the best score
  a kill takes the one cheapest at its level, else the strongest (power +7) and then spell 5 by chance (1 in 2 per
  entry). The level is then lowered to the lowest that still finishes the target. **Healing** (export 50): the heal
  spells' highest castable levels on the side's badly hurt units; per unit and spell the lowest level that brings it
  to 7 x (max HP / 8), else the highest; the plan whose area covers the most badly hurt units, of several units the
  most voted (the lowest HP, then the lowest HP share). **Items** (export 35): worn items carrying a spell, scored as
  spells; act cmd 3 with the worn index.
- **Moving** (export 45): along the path's direction codes (0 +x, 1 -y, 2 -x, 3 +y, 4-7 the diagonals) as far as
  the move range reaches, passing over terrain-10 and taken cells; from each step and the two cells beside it an
  attack is tried (export 60, the target's level within 10 of its own): the first found ends the move there. Else
  the best cell near the last one reached, the order's test (export 63), then an event cell next to it (+0x45
  bit 0: act cmd 98 with that cell) or an attack from there with any target; none: cmd 99 (wait). Slot flag 0x4000
  cuts a move to 1-3 steps at random (not under flag 0x13B), 0x2000 to 1 step while the slot param's flag is clear.
  With no path at all a unit with +0x45 bit 6 does nothing and one with bit 0 moves its order on.
- **Wandering** (0x060782DC, no order): the candidates weighted by closeness ((576 - 4 cost) / 32, or 256 - cost /
  64 when none is close) + 59 - the scene's hook 39 rank (+32 for side 7 in mode 0); mode 0 the best one's cell,
  else a cell 1 to 3 from one, the partial path there and the move range's best cell at its end, which must pass the
  mode's test unless the slot has flag 0x800.
- **Deployment** (export 8 per table): monsters take the next id (0x0607FF30, at most 0xBB) and their record from
  the monster rows; attack and defence (+0x14, +0x15) lose their worn items' row +6 and +7 (at least 0), then rise
  with the difficulty flags (0x11D: 1, 0x11C: 2): 1 attack +1/4, 2 attack +1/2 and defence +1/4, 3 both +1/2.
  Carried items get 0x2000; the slot's item (+6) is given (X002 export 43) and kept at +0x4A with +8 at +0x4C.
  A guest (code 91) is character byte 12; code 95 sets +0x97 to 9 and leaves again when the slot param's flag is
  set. +0x98 is the table, + 0x80 for arrival kinds above 1 (not on the field yet). Debug flag 0x11E shows each
  table's number for 10 frames.
- **Reinforcements** (export 24, each round; flag 0x247 meanwhile; the scene's hook 31 can take the round over):
  by the slot's arrival kind (byte 13 & 0x7F) a monster comes 1 back after a fallen one's countdown (record +0, 6
  at placement) runs out, while it has come back fewer times (+0x47 bits 0-1) than slot byte 18 allows (past
  battle 109 not with record +5 set); 2 once its region triggers fire or have fired (not on the field yet); 3 like
  1 on the field, like 2 off it; 4 and 5 when the scene's hook 22 gives a size. Only the first arriving one's group
  (slot +10) arrives that round. Export 10 places each: near its mode's target (slot byte 13 bit 7: within the
  size at random under flag 0x13A, else the best cell up to 25 away that the scene's hook 25 allows), else its
  slot's cell when free. Battle 101 clears flag 0x2F0 each round.
- **The original's quirks** (kept in the C): wandering leaves the weights of unreachable candidates unset and its
  any-weight test and sort read the stack's stale words there: in the user's battles the leftovers of 1ST's CD pass
  (the V-blank handler) from the frame wait before the call, sometimes 0 (then the any-weight test falls to the
  reachable ones). Since 23 Nov 2026 the C keeps the original's frame and its callers' depth below that frame wait,
  so it reads the same words ("Lockstep and the original's timing spread" below; it used 0x0607 before, the word the
  captured calls' frame-start states held there). A force member's plan (0x060788A4) is copied whole (0x88 bytes)
  from a stack record, so a weapon plan carries stale bytes in act[1], act[2] and past its targets (unused for
  cmd 0). Magic compares an empty list's unset first score with the best and, after lowering a level, records the
  score of the list with that level's number (the variable is reused; it can be an empty list or one past its
  spells), which a force member's turn then weighs (0x0607BAFA above 14): since 23 Nov 2026 the C keeps the original's
  frame and its callers' depth there too and reads the same words (the stand-in 0x0607 before; "Lockstep and the
  original's timing spread" below). The lowering keeps the highest level when even level 1
  finishes the target. The lowest-HP-share vote keeps 12 shares (a longer list
  would overrun its frame); the reinforcements run an empty loop as long as game state +42 says.
- **Placement** (export 25): a monster's AI word is reset to its slot's mode. Spawn flag bytes (P+8's tables): low
  nibble a spawn group for the caller's selector, bit 5 any group, bit 6 side 0, bit 7 other sides. More than 60
  live monsters refuses.
- In S3's battles the battle file's hooks read at most these registers: 31, 35 and 41 r4-r6; 37, 39, 40 and 43
  r4-r5; 44 r4.

## The battle module, X007 (code, from the decomp, 28 Oct 2026; `decomp/s3/x007.c`)

All 107 of S3's X007 functions (0x06054500, file 0x1CA; loaded for the whole battle in X008's place) are in
`decomp/s3/x007.c`: the hybrid runs no original X007 code. Exports by slot: `SCENE_API.md` 4.2. What the C showed:

- **The battle** (export 0, 0x0605A1D0, called by X002's main loop) returns how it ended: 1 won, 2 lost, 62 left
  (Egress or the Angel Wing, or a slot's answer), 61 (a slot's answer: flag 0x109 is set, so the next call resumes the
  battle: no slots 18, 4 and 5, no deployment, the turn order kept), 0x309 (the map menu's last entry, file 0x1DE,
  answered yes: 999), or any other value a battle file's slot 5, 6, 7 or 8 returns.
- **Start.** Unless flag 0x109: slot 18 (0). The sprite sheets (0x06054A30), the combat stage (X014 exports 62 and 63
  by the map key GS +26), X002 export 1 (1), GS +0x116 (the camera angle) and +0x114 cleared, X014 export 64, X002
  export 1 (2). A fresh battle then clears the joining list (0x060C8000, 60 bytes), runs slot 4 (0), clears the frame
  callbacks, sets the round count (GS +0x11F) 0, the turn index (GS +42) 0 and the order (GS +44) empty, takes the
  group's front (GS +0x101 = +0x102), loads X019 (file 0x1D5) to 0x060A0000, deploys (X012 export 8) and clears flags
  0x114 and 0x22A. The map comes up around the unit whose turn it is (the leader on a fresh start); slot 5 (0) can end
  a fresh battle at once.
- **Each pass of the loop** (one per entry of the order):
  - The order used up: the front changed over (0x06056D68), the round count up by 1 (at most 100) while the active
    front is the group's own, a new order (0x06056B18), flag 0x114 set (it is cleared after each turn taken).
  - While the leader has HP and not every boss is down (export 23, which says -1 for a battle without bosses), X012
    export 24 lists the units joining now; they are made out of sight (0x060562C0) and then walk to their cells
    (0x06056320) when slot 17 (their count) says so, else appear (export 22). This runs on every pass, not once a
    round.
  - Lost (2): the leader (GS +0x100) or character 31 at 0 HP or less. Won (1): no monster 0x80-0xBB with HP whose
    side is not 0, 3, 6, 7, 8 or 9, whose slot flags lack 0x40 and whose front is 1-127. X002's found-items list
    (the word at 0x0602A360, 0x06030BD0) is emptied.
  - The unit: GS +44 + 2 x GS +42; 60 is the round's end marker. Passed over: 0 HP or less, not on the active front,
    a sit-out count +0xA5 (counted down by 1), slot flag 0x40. Slot 6 (unit) runs first on a fresh start or under flag
    0x147 (then cleared) and can end the battle; flag 0x109 is cleared. Its sheet is read, X014 reads its model ahead
    (0x06059A48), the map object follows it, and a ground marker glides from the last turn's unit (0x0605DC88) to it
    at sqrt(dx^2 + dz^2) << 13 (map units), between 0x100000 and 0x400000, the camera at a half and an eighth of that.
  - Asleep (+0x9E): no action. The player moves units of side 0 or 7 without the AI flag (+0x96), confusion
    (+0x9F), charm (+0xA4) or berserk (+0xA8); flag 0x12E gives every unit to the player. Cancelling the player's
    turn opens the free-look map (0x06058EB8), whose 999 ends the battle (0x309); else the turn starts again. The AI
    turn: 0x06058528.
  - Kinds above 89 need no combat scene: talk (96) runs the scene's handler for (unit, target) (0x0605C484), search
    (98) the cell (0x06059D64); others (Egress 97, wait 99) nothing here.
  - **A battle action:** the unit it is shown on (export 25) and its targets (the unit itself moved last); the stages
    for the terrain under it and under the first target (X014 export 77 by GS +26, 0 and 1); the stage used is the
    attacker's for a class-119 monster, else the target's (0x06059A64); the target's model read ahead (0x06059AA0); a
    fade (white under flag 0x100) of 30; GS +0x116 = the camera angle - 0x800; sound 0xF2; the heap laid over
    0x06070000-0x06087FFF (1ST 0x06011878); X013 export 0 (the action's results); X014 export 33 (the unit, the
    target or -1 for itself, the attacker's stage, the stage used, 0) plays the combat scene; a fade of 20 and sounds
    0xF2, 0xFB, 0xFC, 0xFD; slot 7 (unit) can end the battle; the heap taken back, and when X011-X013 were overwritten
    (1ST 0x06011878 non-zero) they are read again (files 0x1CD-0x1CF; a debug print); sound 0xF9, flag 0x137, the map
    back around the unit (0x060568B0), sound 0xFE.
  - **After it:** the debug kills (debug mode: held buttons put units to 0 HP); X013 export 4 (the turn's end:
    regeneration, poison, statuses counting down) for a unit still standing, unless every boss is down or the action
    was Egress; with every boss down the other monsters of sides 1, 2, 4, 5 on the active front or front 4 fall
    (0x0605C560); found items given (0x0605BF1C); slot 8 (unit) can end the battle. Then the key characters: 0
    (Synbios), 20 (Medion), 31 (Gracia), 7 (Julian) at 0 HP or less, deployed or not, lose the battle with a voice
    clip of file 0x1BF (X039 at 0x060C0100, under GS +0xFA, the voice option) at sector offset 107, 0xC39, 0x1BC1 or
    0x48A, for Julian 0x1C98 when unit 40 stands on front 3 and random(100) is below 20, 0x2FD6 under flag 0xFC0
    without 0xCF1 (with several down, the later in that order picks the clip). The units down on the front warp out
    (0x060561D4). Egress (97) spins the group's members and the side-0 monsters (X002 exports 20 mode 0, 81) out and
    returns 62.
- **The end.** Lost: slot 10 (0), sound 21, message 0x954 with the leader's name while X005's camera (0x0603CA80
  +2) turns by -64 a frame until a button (0x060214B0); characters 0, 20, 7 and 31 at 0 HP get 1 HP back, flag 0x10B
  is cleared and the gold (GS +12) halved. Won: slot 9 (0), the round count kept per battle (GS +0x120 + (battle &
  127); the battle id is GS +24), flag 0x380 + (battle & 127). 62: slot 11 (0). 61: flag 0x109. Unless flag 0x10B,
  X002 export 65 (-1) restores every force member (HP and MP full, statuses cleared); flag 0x10B is cleared, the
  active front set back to the group's, X002 export 5 (the battle row).
- **The turn order** (0x06056B18): each character on the field (+0x99) with HP and each monster with HP gets as many
  entries as its turns (+0x8A), keyed by agility (+0x87) + 100 with +0x19 bit 4, + 200 with bit 5, halved for each
  further entry; each key then gets (random % key + random % key) / 20 added; 60 is added with key 0 and the list
  sorted highest first.
- **Fronts** (0x06056D68): nothing without flag 0x22D (the first call only sets 0x22A). When the active front has no
  fighter left: modes (GS +0x103) 1 and 2 swap between front 4 and the group's front (once), 3 goes on to the next
  scenario (X002 export 83, twice at most); the first front with a character with HP or a counting monster is taken,
  with the stage, the map prefetched, a fade (white under flag 0x100), the music, the sprite sheets again in mode 3
  (another scenario's force) and the map brought back around its first unit; with none, the front is put back.
- **The player's turn** (0x06057418): the reach (X012 export 6) shown and the unit steered freely with the pad or the
  stick (0x06054650), its cell kept in its record each frame; cancel walks it back home (X012 export 31) and returns
  -1; confirm stops it unless the cell has another unit with HP, is terrain 10 or slot 15 refuses it. The command
  menu (X011 export 18): the special icon is search (98: an event cell faced; monsters under flag 0x12E; spell 66
  under flag 0x144 instead), talk (96: a neighbour the scene has a handler for) or 95 (an event of kind 6 underneath),
  else wait (99). Attack needs a weapon except for classes 6 and 38 (message 0x955); magic shows each spell's reach
  as the cursor moves and checks MP (0x952); items: use, give (to a force member next to it), equip (the equip
  screen), drop. Egress (spell 21) and the Angel Wing (item 92) are refused on front 4 under flag 0x27E and become
  kind 97. A battle kind then picks its target (0x06058804) and lists its targets into the action.
- **The AI turn** (0x06058528): the reach marked, X012 export 22 (under flag 0x248) fills the action and a path, the
  unit walks it (0x06059820), turns to face an event cell next to it, and a battle kind picks its target the AI's
  way (the act's +8, stepping through the candidates).
- **Searching** (0x06059D64): no event: message 0x979. An event's +8 is a function (called with the unit), a message,
  gold (0x02xxxxxx, kept within 999,999; message 0x97A) or an item (0x971; a full bag offers a drop as 0x0605BF1C
  does, or leaves it in the chest, 0x976); kind 1 can't be opened by a character (0x978, the object shakes); the
  condition's flag is set once taken.
- **Items** (0x0605BA10 give, 0x0605BBC0 discard, 0x0605BF1C receive, 0x0605C194 equip): an item with row flag 0x20 and
  no price can't be dropped (0x960); gear goes on when the new owner can wear it; a cursed one (row flag 1) sets
  +0xA6 with sound 0x104 and message 0x96D; worn cursed or fixed (flag 8) gear can't be changed (sound 0x202).
- **Support markers** (0x06055E20, 0x06055EB8): the acting unit's support partners (X013 export 3) get a marker
  animated by their band (4 at friendship level 4); within 1 cell (2 at level 4) they turn to face the unit.
- **The original's quirks** (kept in the C; where it reads a register or stack slot it never set, the C uses 0):
  the player's out-of-reach test (0x06054650) indexes the range map with x / 0x20000, a sixteenth of the cell size
  the blocking tests use, so it reads a wrong cell (past the row for x beyond 4 cells); statics placed from a list
  whose first entry has a code above 0x2705 take their caller's r14 as the id (0x0605B67C); a front-change mode
  other than 1-3 leaves its try count unset (0x06056D68); the support flags are a 60-word frame array indexed by
  id (a monster's would overrun it); a character beyond the 60 sheet rows reads past them (0x06054CE0); exports 6-8
  return 4 k (the r0 they leave). X012's AI copies stale stack words into the action's unset fields (X012 0x060788A4),
  so with C frames of other sizes those bytes differ (act +2..+4, +0x12..+0x1A, +0x65..+0x86 in an attack); the
  battle's own choice never reads them.
- The battle file's slots 4-11, 14, 17 and 18 read r4 only.
- **Timing (9 Nov 2026).** The map objects (0x06055178, run by the map's return after a combat scene) in C are faster
  than the original, so the map's return ends a frame sooner (battle 301 from frame 339). Everything after shifts a
  frame, which matters only for input: the combat scene's level-up text reads the pad less often than every 3 frames,
  so a press of 3 frames is seen or missed by the frame's phase (lockstep's `--auto` taps were 3 frames: 117 frames
  lost through the text; with 4 or 6-frame presses the C and the original stay within a frame). A player's press is
  longer; the original misses 3-frame taps too at other phases.

## The battle menus, X011 (code, from the decomp, 28 Oct 2026; `decomp/s3/x011.c`)

All 54 of S3's X011 functions (0x06068000, file 0x1CD, 27,736 bytes; loaded for the whole battle, X021 has the
address in the field and X007 reads X011 again after a combat scene's heap) are in `decomp/s3/x011.c`. Exports by
slot: `SCENE_API.md` 4.3. What the C showed:

- **Who calls it.** X007 (exports 8, 9, 11, 12, 18, 19, 20, 21: the player's turn, the map), X002 (12, the question
  before the battle is left), battle files (13, the yes/no question, in 33 of them; 19 and 20, a status window, in 6). No caller in S3
  uses exports 10, 14-17, 22, 23, 25 or 26 directly (X011 reaches them itself). In the field X021 has the same
  yes/no question at slots 13 and 14 (`SCENE_API.md`); shops, churches, X026 and X027 also call its 15-17 (not
  compared with X011's).
- **Data words.** Slots 0-7 and 24 hold addresses, not code: 0 the icon frame image (0x0606D9CA), 1 the level marks
  (0x0606E2A0), 2 the status icons (0x0606E6D0), 3 the broken mark (0x0606EC18), 4 and 5 the spell and item icon
  offset tables (0x0606B980, 0x0606BAAC: an icon is `0x002D0000 (+ 0x12A48 for spells) + table[id]`), 6 the status
  icons' offsets (0x0606B954), 7 the icon buffer (0x0606F1B0), 24 the name plate image (0x0606EBD0). X015 reads 2, 6
  and 24. The original's code reads the two icon tables through its own literal words (+0x1108, +0x111C); the C reads words 4 and 5, so a build that moves a
  table changes the data word only (the literal's address is inside the C's code).
- **The icon menu** (export 16 on a menu record that export 17 makes): two windows (a label above, the icons'), four
  icons (up, left, right, down) sliding out from the middle (up and down 6 pixels a frame, left and right 16), the
  chosen one pulsing (scale 0x10000-0x15000, 0x1000 a frame) and changing colour every 9 frames. The pad: a direction
  (the repeating word 0x060214B4) picks that icon unless it is empty (a command whose message is 0x22, an empty spell
  or item entry); confirm (GS +0x104) or cancel (+0x106, -1) slides them back; the description key (+0x10E) shows or
  hides the description window (spells and items only; GS +0xFE keeps the choice for the next menu, 0 shown). Each
  change shows the label (the command's message, the spell's name, level marks and MP, the item's name), the
  description (spells 0x35C + spell, items 0x3A6 + item; the window as wide as the widest of the four) and calls the
  caller's function with the icon. Sounds: 0x200 a move, 0x201 confirm, cancel or the description key.
- **The command menu** (export 18): attack, magic, item and special (messages 0x4E-0x51; images 0x0606C1D8),
  starting on the icon the caller gives; special 1-4 replaces the fourth icon (images 0x0606CA22, 0x300 bytes a row)
  and its message (0x52-0x55). The first argument (the unit) is unused. The map menu (export 21; messages 0x46-0x49),
  the item menu (export 11: use, give, equip, drop, 0x56-0x59) and export 10 (0x3E-0x41, images unpacked from
  0x0606F430, which lies in X011's own variables; no caller) are the same menu with other icons.
- **The spell menu** (export 8): the unit's four spell slots (record +0x24: spell, level) packed to the front, leaving
  out spells whose row byte 3 is set; after a spell, its level: the icon held large, arrows on the label window, left
  and right from the highest learnt level down to 1, the marks blinking, each change showing the level's MP (row byte
  6 + 4 (level - 1)) and calling the function with (level << 8) + entry. Cancelling the level goes back to the spells.
  It returns the entry (not the record's slot) and the level. The marks' blink tests the same colour for both of its
  next periods, so after the first blink it changes every 2 frames (kept).
- **The item menu** (export 9): the four item words (record +48..+54; bit 14, broken, puts an 8 x 8 mark on the
  icon's lower right), starting on the first, or on the fourth when the first is empty; with neither, message 0x953 and
  -1. The description window opens at the caller's y (0: 0xA0). Returns the slot.
- **The question** (exports 12-14): a yes and a no icon (x 107 and 0xD6, 32 x 24) and a label (x 0xA0, 48 x 16:
  message 0x77 yes, 0x78 no) at y 212 - 168 pos (export 14 mode 0; 13 is mode 0 with pos, 12 pos 0) or y pos (mode
  1). Left and right choose; the chosen icon blinks (7 frames) and pulses. Confirm returns the choice (0 yes, 1 no),
  cancel 1, and -1 when X003 has no sprite command free. Its confirm and cancel read the pad word 0x060214B0, the icon
  menus 0x060214AE.
- **The status windows** (export 19 opens one, 20 closes it): side 0 at the top right (x 0x126 - w / 2, y 39) with the
  land effect window to its left, side 1 at the bottom left (x w / 2 + 10, y 0xC9); 34 high, as wide as the larger of
  the text (name, and for characters of side 0 the class, "L" and the level) and the gauges (the larger maximum of HP
  and MP, 0-99, + 87, at least 90), plus 6 + 9 for each status icon. The name plate takes the side's colour (sides 0,
  7, 8: 0; 9: 2; 6: 3; others 1). A gauge is drawn pixel by pixel: as long as the maximum (99 at most), filled up to
  the value below 100, the hundreds (0-5) as its colour band with the band below for the empty part; MP (a byte) has
  the same gauge. The readout gives the real values, and "???" for HP or max HP above 599.
- **The status icons** (export 22, three at most): Sleep (+0x9E) 1, else the first of Paralysis (+0xA2) 5, Charm
  (+0xA4) 7, Confuse (+0x9F) 2, Berserk (+0xA8) 9, frozen (+0xA9) 10; then Curse (+0xA6 bit 0) 8, Poison (+0xA3) 6,
  Silence (+0xA1) 4, Illusion (+0xA0) 3. Resist, Attack and Support/Slow have none.
- **The land effect window** (exports 25, 26; side 0's status window opens and closes it): 26 x 34, with a task
  (priority 0x100) that shows "LE" and the battle file's slot 38 (unit, the terrain under it) as a percentage whenever
  the unit's cell (record +0x7C, +0x7E) changes.
- **Not used in S3:** export 23 (a test of the status windows on characters 0 and 1, which never returns; a debug
  print), export 10 (above), 0x06068E78 (a pad word's edges: X021 has a function at the same address, which is what
  the captures caught there) and 0x0606B78C (an image laid out again).
- **1ST's game-frame counter** 0x06029A18: +1 each game frame (every 2 V-blanks in battle, more when a frame runs
  long); the V-blank count is 0x060214CC (the play time a save stores, GS +4). The pad words 0x060214B0 and
  0x060214B4 were seen changing only where a game frame starts (scratch lsmon2.py, state 4).

## The member list and status pages, X017 (code, from the decomp, 28 Oct 2026; `decomp/s3/x017.c`)

All 48 of S3's X017 functions (0x06088000, file 0x1D3, 27,032 bytes; the 0x06088000 overlay, which X014, X018, X032
and X035 also use) are in `decomp/s3/x017.c`: 41 the disassembler finds and 7 it doesn't (0x0608A260, 0x0608A4C4,
0x0608A918, 0x0608CFAC, 0x0608D050, 0x0608D078, 0x0608D60C). Exports by slot: `SCENE_API.md` 4.4. What the C showed:

- **Who calls it.** The field module (X008; captured return addresses 0x060556C0 and 0x060556CC: the field menu's
  member list, then each member picked) and X007 in battle (the map menu's Member, 0x060594CC: export 0, then export
  1 for the member picked, until the list is cancelled; the free-look cursor, 0x06058EB8: export 3 on the unit under
  it). X008 also calls export 5 (0x06059202). X002 loads X017 with the room modules for a town; X1DREAM loads it too.
- **Export 0, the member list** (on unit u): six windows (gold: messages 0x35, 0x36 and GS +12; worn items, spells,
  items, the 64 x 64 portrait, the list). The force comes from X002 export 20: mode 0 with flag 0x22E, 3 with 0x103,
  else 1. The list shows four rows (14 pixels apart) from CUR_SCROLL with a cursor and up / down arrows; up and down
  move the cursor or scroll by a row (the window's rows are moved, X003 export 9, and only the new row is drawn);
  left and right turn the list's page: 0 name, class (0x19F + class), level, status icons; 1 level, HP / max HP, MP /
  max MP, status icons; 2 +0x85, +0x86, +0x87, +0x89, +0x88 and +0x95. A name is in colour 3 at HP 0 and in 5 with a
  status. Each move redraws the chosen member's portrait, worn items, spells (with their level marks) and items.
  Confirm returns the member, cancel -1; a unit not in the list -1 at once; a window X003 can't make 0 (the windows
  made stay open). IDX keeps the member's place for the status pages.
- **Export 2, a unit's summary** (any unit, a monster too): the same views without the list, and a stats window: the
  name (for a monster or a unit with record +0x97 set, "BOSS" after it when export 57 of the module at 0x06070000 says so (X012 in battle); for a character
  the class and "L" with the level), HP and MP (current / max, "???" above 599), messages 0xA0, 0xA1 (+0x88, +0x95)
  and 0x81, 0x82, 0x9F, 0xA2 (+0x85, +0x86, +0x87, +0x89). Confirm returns 1, cancel -1. A unit with no portrait
  (`npc_face` -1) gets no portrait window. Export 3 shows the summary and, for a character of the force, the status
  pages after it, again until the summary is cancelled. Export 4 shows character 0's summary forever (a test, no
  caller).
- **Export 1, the status pages** (four tabs, message 0x99 + tab; left / right turn them, PAGE_MODE): 0 statuses (with
  names, 0xC2 + icon) and stats, 1 spells with each level's MP and power (power plus X013 exports 8 and 9 for rows with
  byte 7 set and byte 1 0 or 2; "-----" at 0 or less, "MAX" above 254) and the resistances (record +0x8E..+0x93,
  signed), 2 the class: specials (X013 export 10, 0x71B + special), weapon skill (X002 export 53), worn items and
  items, 3 friendship: the other members (ten from FR_TOP, the unit left out), with the one paired (FRIEND) its
  portrait, the supports it gives (X013 export 6: "+" and the value at the type's row: 1 at y 85, 7 at 98, 12 at
  124), the level (0x185 + level) and its words (0x18A + the first type; pairs 11/12, 10/11, 9/12, 2/10, 3/10 give
  14-18). Up / down move a cursor over the part's entries (PART_SEL, by tab) with a description in the bottom window
  (statuses 0xD8 + icon, spells 0x35C + spell, items 0x3A6 + item); on the friendship tab they pick the member paired,
  scrolling the list. Buttons 8 and 0x80 (PAD_PRESSED) show the member before / after (`page_turn`: portrait, counts
  and statuses again). Confirm returns 1, cancel -1. The status tab's icon panel (`page_icons`) has 12 layouts by the
  chosen status (item 91 and spell 20, items 90 and 91, messages 0xD1-0xD7, 0x576, 0x577, 0x4E6).
- **Portraits** (exports 6, 7): 64 x 64 from FACE64A-D (file 0xCD + character / 20, at most 3) at the offset table
  0x0608D8C8 [file][character][tier] (tier from X002 export 37), or FACE64M (0xD2) slot n for 0x80 | n. A unit above 59
  gets FACE64M's group of its class (record +0x78) in the list 0x0608E8C8 (groups ended by 999, -1 last), or none.
  Export 7 mode 0 makes the sprite (the buffer 0x060BA000, cleared to 0x9000 by export 6, copied in at once) and
  queues the slot's 8 KB (1ST 0x06012238) with a callback that copies the buffer to the sprite when loaded; mode 1
  flushes the queue first and reuses the sprite.
- (code + Beetle, 26 Nov 2026) **The class page's LV row and X003's numbers** (OPT_WEAPON_XP): X003 export 19 prints
  `x003_number_str(v, d)`: d + 1 characters, leading zeros as spaces, or with d = 0 the number unpadded. After
  `x003_style_reset` (advance 0, the font's own widths) a digit is 8 wide and a space 5, so a padded number is not on an
  8-pixel grid: the original level ("  1" from x 58) puts its digit at pen x 68. A character element's x (+8) is its pen x
  + 6 (the glyph's columns 1-7 of the 16 x 16 texture: 1 the stroke, 2-4 its shading); its code isn't kept, only the texture
  (+24, VDP1 slot). The range (`x017_page_range`, fixed advance 8) puts a single number's digit at element 30, a pair's at
  30, the "-" (0xBD) at 38 and the second at 46. With the switch the page prints the skill's points (+2) and level unpadded
  at their own places, as the 12 Nov mock-up has them: the level at pen 71 (element 77, 3 px right of the original's 74),
  the "/" (`S_SLASH2`) at 63, the points' last digit at 55. Measured on the user's state 22 (Julian 267/3, 124/1, 138/1 ...).
  A two-number range's second digit (element 46) and points of 100 or more (first digit at 45) overlap (O92).
- (code + Beetle, 26 Nov 2026) **Sprite portraits in X017** (OPT_SPRITE_PORTRAITS, `decomp/include/sprite_portrait.h`):
  `x017_npc_face` gives a unit with no portrait (no FACE64M group, or a look row's -1) the face 0x4000 + its map sprite's id
  (its object through X007 / X008 export 1, a sprite object, instance +88, id +34; only when X005's directory has the id),
  and `x017_face_draw` makes that picture in the portrait buffer instead of reading a file: the load queue flushed, the
  frame decoded into X005's upload buffer 0x060B0000 (1ST 0x060130F0), its drawn pixels enlarged and centred as 15-bit
  colours, the rest 0 (the kind-2 window's own background shows through mode 0xA8's transparency), the 8 KB copied to the
  record's texture at once. The user's state 20 (battle 305, the Brute, boss, no portrait): VIEW_FACE 0x412A, the VDP1
  command (mode 0xA8, size 0x0840) on the record's texture, whose 4,096 pixels equal the picture worked out in Python from
  the sprite in RAM (1,923 drawn).
- **Icons** (`x017_icon`): 24 x 24 items (0x002D0000 + the field / battle menus' data word 5 table, with an 8 x 8
  mark top left for extra 1 and the broken mark bottom right for item bit 14) and spells (word 4, + 0x12A48), 16 x 16
  statuses (word 2 + X017's table 0x0608D868); an empty one shows the blank (0x0608EA18). Export 5 shows four 16 x 8
  marks 17 pixels apart, the first n filled (the spells' levels).
- **Not used in S3:** export 4, 0x0608A260 (a number shifted right by one digit), 0x0608A4C4 (two 8 x 8 marks),
  0x0608A918 (three status icons), 0x0608CFAC and 0x0608D050 (every sprite record cleared), 0x0608D078
  ("TrustArw_Num_Check": the friendship list's arrows with debug prints; the list never shows them).
- **Debug prints** name the sprite arrays ("nsTeamItem[ct1].TexNo", nsTeamMagic, nsTeamEqItem, nsTeamMLevel,
  nsTeamStatus): printed when freeing a handle fails, in debug mode only.
- 1ST's DMA copy, X003 exports 25 and 28 and X013 export 6 read fewer registers than they are given; a town's menus
  don't advance 1ST's game-frame counter.

## The field menus, X021 (code, from the decomp, 28 Oct 2026; `decomp/s3/x021.c`)

All 34 of S3's X021 functions (0x06068000, file 0x1D6, 22,668 bytes; X011's address, loaded outside battles with the
room modules) are in `decomp/s3/x021.c`. X021 is X011 without the battle's parts: each of its functions has the same
instructions as an X011 function apart from addresses (scratch twins.py and twindiff.py match the two modules by their
instruction streams with the addresses taken out), so the C was made from `x011.c` (scratch make_x021.py: the twins,
X011's variables, tables and images moved to X021's, the X011-only functions left out) and checked function by
function against its twin's text. What differs:

- **Left out:** the battle command menu, the status windows, their test, the land effect window, the gauges and name
  plates (X011 exports 18-20, 22-26). X021's exports are slots 8-18 (`SCENE_API.md` 4.5); its slot 18 is X011's
  export 21, the command menu (messages 0x42-0x45 instead of 0x46-0x49), and its export 10 (X011's unused menu,
  messages 0x3E-0x41) is the field's main menu.
- **The spell pick** (export 8) returns -1 at once when the unit's first spell slot (+0x24) is empty, and puts the
  description window at y 0x9D. **The item pick** (export 9) returns -1 with no first and no fourth item without
  X011's message 0x953, and its description window defaults to y 0x9D (X011: 0xA0).
- **Data words** (slots 0-7) as X011's: 0 the icon frame 0x0606C648, 1 the level marks 0x0606CF1C, 2 the status icons
  0x0606D34C, 3 the broken mark 0x0606D84C, 4 and 5 the spell and item icon tables 0x06069FF8 and 0x0606A124, 6 the
  status icons' offsets 0x06069FCC, 7 the icon buffer 0x0606D920. X017, X023, X024, X027 and X1SHOP_T read them.
- **A dead copy** of export 12 (the question at its usual place) sits after export 9 (0x0606996C); X011 has the same
  copy at the end of export 11's slot (0x0606B120), which the first X011 C had overwritten (harmless: nothing refers
  to either; now in `x011.c` too, 54 functions).

## The HQ: its menu, the party screen and the depot, X026 (code, from the decomp, 28 Oct 2026; `decomp/s3/x026.c`)

All 65 of S3's X026 functions (0x06078000, file 0x1DB, 25,816 bytes; the address X023, X025, X027, X033 and X044
share) are in `decomp/s3/x026.c`: the 54 the disassembler finds and 11 it doesn't (0x06078038, 0x0607808C, 0x060780C8,
0x060780DC, 0x060780F0, 0x0607A3F8, 0x0607A6C4, 0x0607BC38, 0x0607BDC0, 0x0607C8D0, 0x0607C8F8). The HQ scenes
(X1ASPI_H 0x0605E5D0 and the others) load it and loop on export 1:

- **Export 1, the HQ's menu** (0x0607A5A8): X021's command menu (export 18) with X026's images (0x0607DC84) and the
  HQ bank's messages 0x42-0x45, through X021's exports 17 and 16. The scene acts on the icon: 0 and -1 leave, 1 the
  deposit (export 3 with the scene's line + 1 and labels from 0x976), 2 the withdraw (export 2, line + 7, 0x976), 3 the
  party screen (export 0) after X002 export 26 (12), unless the reserve is empty (line + 18). The scenes pass 0, which
  nothing reads (`SCENE_API.md` had export 1 as the party screen and export 0 as its exit).
- **Export 0, the party screen** (0x0607A580): X003 export 0 (0), X002 export 26 (12: S3's also fills the party up to
  12 from the reserve, so state 15's party of 7 and reserve of 7 open as 12 and 2), then the screen (0x06078104):
  the party in 3 rows of 4 and the reserve in 3 rows of 3 beside it (`GRID` 0x0607F1D0, [3][7] halfwords), each
  member's FACE32 picture (A, B, C by game state +0x102, file 0xC9 + force - 1 at 0x06090000; its palette to CRAM
  0x25F00200), the member's window (name, class, level, HP, MP, the stats, the two items' and four spells' icons). The
  pad (0x060214AE) moves the cursor; confirm (0x060214B0 and GS +0x104) on a member other than the hero (0, 0x14 or 7)
  or Gracia (0x1F) picks it and puts a second cursor on the other list's first cell; confirm again benches the party's
  one (X002 export 25) and brings the reserve's in (export 24), swapping their cells; cancel (+0x106) puts the second
  cursor away, or closes the screen (the faces' handles freed, X022 exports 104 and 97).
- **Export 2, the withdraw** (0x0607A70C): the depot's kinds (X002 export 74 for items 1-0x12B; equipment first,
  merge-sorted by the item row's kind byte, 0x0607CC54) in pages of 7 icons, the item's window (name, the count held,
  an equipment's range), then the member list (X002 export 20 mode 1, mode 0 with flag 0x22E) with a portrait (X017
  exports 6 and 7) and a panel by mode: the equipment comparison (the stats with the item worn for a moment, X008
  export 9), the items panel, or the class (the "Next class" lines under "EXP, levels and promotion"). The item goes into the member's bag
  (X002 export 43; a full bag: line + 3, or + 9 for Gracia, 0x35 and force 2's leader); usable items at once,
  equipment the member can't wear after a question (+4/+10), equipment it can with the offer to put it on (+6; a
  cursed one's line 0x8BD) and then to send the old one to the depot (+8, at most 9 there; not the key items 0x100
  and 0x12A).
- **Export 3, the deposit** (0x0607ABC4): a member with something, then one of its six slots (hands and bag, two
  windows); refused: the key items (+5), cursed (row +3 bit 0) or locked (bit 3) equipment in the hands (+3), a broken
  item (+4) and an item the depot holds its most of (+2: 9, or 99 for row +3 bit 7). Equipment comes off (X002 export
  36 recomputes the stats).
- **Unused**: 0x06078038 (prints "CNO ERR" in debug mode), 0x0607808C-0x060780F0 (a member record's field by size),
  0x0607A6C4 (the gold changed, the coin sound 0x21C, the gold window), 0x0607BDC0 (a count window) and 0x0607C8F8
  with 0x0607C8D0: X023's promotion panel, copied in; it calls X033 export 5 at 0x0607803C, which in X026 is the middle
  of 0x06078038 (the hybrid's bytes there differ, so the panel is tested with that call stubbed). The class panel
  (0x0607B7F4) is the dispatcher's mode 6, which no caller passes.
- The vanilla reserve screen stops at its "ID is over" loop for character ids above 63.
- (26 Nov 2026, reserves-1) **Deployment limits per battle** (Work/data/<S>/battle_units.csv: a table's "force member" slots,
  id -1, whose x is not -1; tools/decomp/gen_reserve_limits.py): only each scenario's opening run takes fewer than 12 on the
  force's own table: S1 battles 0x01-0x0B 4, 4, 5, 6, 6, 6, 8, 8, 9, 10, 10; S2 0x29-0x35 4, 4, 6, 7, 7, 7, 7, 8, 9, 9, 10, 9,
  10; S3 0x51-0x58 5, 5, 6, 6, 7, 8, 11, 10; the PD's all 12. Second fronts (table 4): S1 0x1C 7 (from the controlled force's
  benched members), S2 0x33 7, 0x44 8. The user's real saves' won flags are a prefix of each run (story order = id order
  there). S1's battle 25 scene (X1BTL125 0x0605E540, 0x0605F0A8) trims the force to 11 (X002 export 26) before that battle;
  S2's X1BTL221 asks for 13. Some of the user's S1 saves made during a battle hold more active members than its slots
  (SFORCE31_06: 5 in battle 2, 4 slots; SFORCE31_19: 7 in battle 6, 6 slots); S3's engine benches a surplus by id at
  deployment and keeps it benched until the HQ refills.
- (26 Nov 2026, reserves-1) **The screen's width** (the user's b10 state 7 screenshot: 330 x 224, the 320 picture from x 5): the
  party window's frame spans screen x 13-173 (161 px: 10 + 32 + 3 x 36 + 10, the 149 X003 gets plus its 6-pixel frames), the
  reserve's 175-299 (125 px), the member's 13-298; y 8-120 and 122-214. A reserve 4 wide at the 36-pixel pitch makes two
  161-pixel windows: 321 px with the 1-pixel gap, more than the 320 picture; at a 34-pixel pitch (faces 2 px apart) 309 px,
  margins 5 and 6 (the original keeps 13 and 20); on a 352-wide picture at 36, margins 15 and 16.
  Work/runs/agents/2026-11-26_reserves1_mockup.png.
- (code, 27 Nov 2026, reserves-3) **X026's windows and cells, by number** (x026_windows_open, x026_sprites_make,
  x026_cursor_init): X003 export 2 takes a window's middle (x, y) and its inside (w, h), the frame 6 pixels round it (the
  party's (0x5D, 0x48, 0x95, 0x65): inside x 18.5-167.5, frame 13-173). A face's sprite sits at (col x pitch + 20, row x 34
  + 18) in its window; the cursor's places (CELL_XY) are relative to the party window's inside, the reserve's from 0xA4
  (the two insides 162 apart, + 2). The arrows of the reserve (X003 export 33 on its window) are relative to its middle
  (60: by its right edge). The variables from FACES (0x0607E640, 76 bytes a cell's record) to CELL_XY's end (0x0607ED98)
  are packed: 21 records end exactly at WIN_RESERVE (0x0607EC7C); RESERVE_CMDS' 9 pointers leave 12 bytes before FACES
  (0x0607E634-0x0607E63F, no code reads them). The depot's variables (MEMBER_IDS 0x0607F580, ICON7, DEPOT_KINDS
  0x0607F750: up to 300 words, 318 with the banks' items) are written afresh each time the depot opens and unused while the
  party screen is open (the HQ menu runs one export at a time).
- (code, 27 Nov 2026, reserves-3) **The PD's Battle Mode and its leader** (decomp/pd/x026.c, decomp/pd/scenes/x1btlpre.c):
  the picker's own rule is the hero (0) chosen in cell (0, 0) and refused there (HERO_CELL), at most 12, never fewer than
  him; the roster's pages list ids 1-59 only. Game state +0x100 is set once, to 0 (Synbios), by the hub's new game
  (X1BTLPRE 0x0605E8AC, with +0x101 = +0x102 = 1); X007 loses a battle when +0x100 is at 0 HP (0x0605A40A) and, after
  every action, when 0, 20, 31 or 7 is (deployed or not; S3's rule, the PD's X007 the same). Every PD battle scene's
  intro picks "the hero" by +0x102 (1 -> 0, 2 -> 0x14, 3 -> 7: X1BTLP01-P10 read +0x102 three times each; the C drafts
  of P01, P02, P05, P10 show it: X022's actor calls, export 28 a missing actor's dummy object, export 49 the camera
  following it), and a line by +0x102 and the random draw (message 0xA93 + 3 (force - 1) + n, P03 0x0605E7DA). The hub's
  set-up (0x0605E45C) takes +0x100's map object away (X022 export 28, X005's free, X007 export 5's slot cleared).
  (verified, 27 Nov 2026, reserves-3, Beetle on the 22 Nov PD Standalone, SYNTHETIC: +0x100 = 19 Fynnding through a lost
  battle) the hub entered again with +0x100 not the hero stops on 1ST's "CD READ ERROR! PLEASE CHECK CD AND PICKUP LENS."
  (the field places the leader's map object before the scene's own set-up; its sprite is not on the PD's disc); with
  +0x100 put back to 0 as the battle asks for the hub, the hub comes up. So the PD's leader can be another character only
  during a battle.
- (code, 27 Nov 2026, reserves-3) **Three-force battles' deployment** (x012_battle_deploy, x012_deploy_members): each
  table g (1-3; x012_table: a battle above 109 has only game state +0x102's) takes the characters of force g that are not
  in the reserve, in id order, members at 0 HP skipped (not using a slot), the leftovers to the reserve (X002 export 25).
  X002's fit (export 26 -> 0x0602A840) works on +0x102's force only and keeps +0x100 and 31.

## Text and windows, X003 (code, from the decomp, 29 Oct 2026; `decomp/s3/x003.c`)

All 83 of S3's X003 functions (0x06036800, file 0x1C6, 20,012 bytes; resident in the field and in battle) are in
`decomp/s3/x003.c`: the 67 the disassembler finds and 16 it doesn't. The 43 exports are in `SCENE_API.md` "X003".

- **Windows**: 12 x 56 bytes at 0x0603BEC0. +0 the first element, +4 the last one's link field; +8 the size, +12 the
  position (+24 and +36 the two frames before it, the one drawn), +16 the scale, +20 the turn, +22 the layer;
  +48..+52 the opening or closing animation (+52 its count, stepped by the shade task; +50 = 99 once closed: the
  typing task frees it); +54 the kind (bit 0: no frame); +55 auto-close (export 39 closes those: the message windows).
  A window opens with the scale and turn a message's codes 11 and 12 left at 0x0603C618 / 0x0603C600.
- **Elements**: 48 bytes each from a pool (*0x0603AF7C: 255, or 127 after export 0 with small set), linked from the
  window; the free list's head 0x0603C1C0 and its last link 0x0603C1C4 (the head's address when empty). With none free,
  export 10 frees the first element of type 0 that was taken and never attached. Each element has its own VDP1
  texture slot: type 0 and 1 text, 2 an image, 16-19 the frame's edges, 20-23 its corners (part tables 0x0603C1D0 and
  0x0603C250, from the graphics file). +10 a tag (export 7), +34 an animation (1-6: turn, scale, a drop; +46 frames).
- **Messages**: Huffman-coded with the character before as the context. A message's block is
  *(*0x00200024 + msg / 256 * 4), the message msg % 256 in it (each a length byte, then its bits); the tree for the
  character before is *(*0x00200018 + prev * 8) (its leaves, then its shape in pre-order, a 1 bit a leaf; a 1 in the
  stream skips the left subtree, its leaves counted). Two decoders with their own state: 0x0603B6D8-0x0603B6E4 for
  printing, 0x0603B6E5-0x0603B6EC for export 31. The expander (0x060398B4) fills TEXT_BUF (0x0603C660, 16-bit codes;
  its index 0x0603C64C): 16 the leader's name, 17 a unit's name by the next code, 18-25 the message arguments by type
  (a unit's name, a monster's from message 0x648 + its kind; a class 0x19F + n, an item 0x51C + n, a spell 0x4D2 + n,
  a number, a place 0x20A + n, 0x71B + n, 0x185 + n), 26 three names, 28 a name cut to a length; 0, 1, 2 and 30 end
  it. Codes 8-12 and 15 keep their next code, less 1.
- **Characters**: codes 32-255 from the font at *0x00200000 (26 bytes each, with its width), above from the 24-byte
  glyphs at *0x0020000C (14 wide); a dakuten (0xDE, 0xDF) is drawn over the character before. A glyph's 13 rows go
  to a byte-a-pixel buffer (bold: twice, a pixel apart), outlined (an empty pixel beside a fill pixel with fill
  diagonally above or below takes the outline colour), with the shadow option (game state +0xF8) a row down and a
  pixel right, then packed into a 16 x 16 texture of 4-bit pixels. The outline's top row reads the bytes above the
  buffer, which are the stack below it: the C does the same.
- **The typing task** (0x060379D8, priority 0x100, every frame): three text streams (3 x 32 bytes at 0x0603C160:
  window, x, y, the code index, a counter, colour, +24, size) typed by their codes: 0 the end (the window closed), 1
  and 2 wait for a button (1 with the arrow), 3 a new line, 4 sixty frames, 5 and 6 up to 15 or 60 frames or a
  button, 7 the style reset, 8-10 colour, +24 and size, 11 and 12 the window's turn and scale, 14 x (written twice,
  the second wins), 15 the window's animation, 29 a random mouth, 30 the end with the window left for the next
  close-all; characters a few a frame by the text speed (game state +0xFC), each one moving the speaker's mouth
  (0x06023ADC). A stream whose window is opening or closing, or every other frame at speed 0 with no button held,
  waits, and the streams after it wait too (the loop's counter moves on, the stream doesn't); the loop ends after a
  stream is cleared. Then the closed windows are freed and the rest sorted by layer, top and left and drawn: each
  element's sprite command by its type (characters shaken by style 4 and spun by 8), unchanged ones only queued again.
  Story flag 0x10A hides every window.
- **The shade task** (0x06039F7C, priority 0): the darkened area behind the windows as one span a screen line
  (240 x {start, end} in half pixels at 0x0603B6F0), copied to VDP2 0x25E57C00 the frame after it's rebuilt; rebuilt
  when a window moves (0x0603C860), a turned window by its four projected corners and the edges between them. It also
  steps each window's open and close count and cycles the cursor's colour (0x0603B484, 32 words).
- **Cursors**: 4 x 32 bytes at 0x0603C870 (exports 32-34): kind 0 a box, kind 1 the 3D hand (the polygon list
  0x0603B5C4, tilted by the frame clock 0x060214CC); a move eased in eighths over 3 frames, a pulse sizing it.
- **Dimming**: export 37 keeps the window palette (0x0603BAB4) and writes it halved (0x0603BCB4) to colour RAM, once;
  38 restores it. The palette (export 41) is turned by the hue option (game state +0xF5, 24 steps) and lightened by
  +0xF6.
- **Debug menu** (export 40, no caller in the game): nine tests "Scn", "Flg", "Prm", "Itm", "Sav", "Lod", "Snd",
  "12P", "Cfg", run through X003's own export slots. Scn, Flg, Itm, Snd and Cfg call the module at 0x06088000 (X018,
  file 0x1D4) exports 5, 1, 4, 2 and 0; Prm loads X033 (0x1DF) at 0x06078000, then X018 export 3; Sav and Lod load X032
  (0x1DE) and call its exports 9 (flag 0x109 set around it) and 8, then reload X018 and file 0xE5 (to 0x002D0000);
  12P trims the party to 12 (X002 export 26).

## The field, X008 (code, from the decomp, 29 Oct 2026; `decomp/s3/x008.c`)

All 101 of S3's X008 functions (0x06054500, file 0x1CB, 32,580 bytes; loaded outside battles, X007 takes its place in
battle) are in `decomp/s3/x008.c`: the 86 the disassembler finds and 15 it doesn't (0x060551FC, 0x06055218,
0x060552F0, 0x060561B8, 0x0605637C, 0x060563E4, 0x06056684, 0x06056DA8, 0x06057034, 0x06057B74, 0x0605A1F0,
0x0605ADA0, 0x0605AE80, 0x0605AEC4, 0x0605AEF8). 23 are X007's twins (the same instructions, addresses apart): the
actor table and the scene's lists placed, the item window, the icons, the map objects and their animations. Exports
in SCENE_API "4. X008".

- **The field loop** (export 0, 0x06055380; X002's main loop runs it and takes its result as the scene's exit): the
  scene's files, X005, the leader's field sprite (export 20), the text system, X006, the regions cleared, the statics
  list *0x0605E00C as the fifth list (0x06023AB0: the scene's event table), the entry (0x06055A74: the scene's entry
  list *0x0605E030, 16-byte rows {entry, flag, x, y, z, angle, camera angle, +0x114} matched against GS +18), the
  actors (export 3 with *0x0605E024), the scene's slots 0 and 5, the map objects. Entered on an exit region: that exit
  at once. Then, while no region word is set, flag 0x104 is clear and the leader walks (its script 0x0605B0DC; debug
  mode shows the position, angle and cell); a set word is handled and cleared:
  - The **regions**: X002's 36 bytes at *0x0602A06C. The walk (0x060552F0) notes the event map's cell under the
    leader (0x060B8000, 64 x 64 cells of 32 units, type << 4 | id): type 2 in word 0, type 1 (exits) in word 1, type
    5 in word 7. X005 export 26 sets word 2 (the menu button, GS +0x108), 3 (A, +0x104) and 4 (options, +0x110).
  - Word 0: a step-on event (kind 2; 0x060567CC): it runs always, after more than 6 frames of walking into something
    (0x0605B0D8 counts them), when facing within 0x1FFF of the key's direction, or both, by the key's bits 8-11.
  - Word 1: an exit (kind 1, 0x06056E58): its +8 is the field's result (sound 0x20C for key 0x101); none for that id:
    the id itself.
  - Word 3 (A): the one faced (0x06056F20: of objects 0-91 within 3 units of height, the nearest under 48 across,
    half the distance for +97 bit 2, beyond 23 only within 0x2FFF of the facing) when it has a talk event, else the cell
    ahead (0x060558E4: 2 cells ahead, types 3 and 8-11 with an event), else the menu.
  - Word 2: X021's field menu (search, magic, items, the member list X017); flag 0x22F after it ends the field (62).
  - Word 4: the options (X018 from file 0x1D4; the debug menu in debug mode), X017 loaded back.
- **The scene's events** (the fifth list, 12 bytes): {s16 key (low nibble the kind: 0 talk, 1 exit, 2 step-on, 3 and
  8-11 examined cells, 4 an item used, 5 a spell used, 7 search; high byte an item for kind 4), s16 who (low byte the
  actor or cell id; bit 11: only facing within 0x17FF of bits 12-15; bit 10: no "you found" first), s16 condition (-1
  always, 0x1000 | f while flag f is set, f while it is clear; 0x060563E4), +8 a message (up to 0xFFFF), a function
  (0x06xxxxxx), a message to show (0x03xxxxxx), gold (0x02xxxxxx) or an item}. Talk (0x060566AC): a message through
  X022's say in cutscene mode (X002 exports 68, 69), the actor turned to the leader unless its static entry's +22 is
  above 1 (1: turned back after). Examining (0x060568D4): a chest opens (map object of key 19, export 8: sound
  0x20D, its lid from 0x400 to 0x2800), gold (sound 0x108, kept 0..999999) or an item (X002 export 44 gives it to
  whoever has room; none: 0x917 and the chest shuts again, export 7: the lid down to 0 with a bounce, sound 0x20E);
  the event's flag is set once taken. X007's exports 7 and 8 are the same pair (named the other way round before,
  29 Oct 2026).
- **The walk** (0x06054914, the leader's per-frame step): the heading from the analog pad (beyond 16 of centre; the
  speed scaled by its reach) or the D-pad's 16 directions, turned by the camera. A point half a cell ahead; the walls
  of the leader's 128-unit cell (X006 export 7: points, walls {end a, end b, angle, flag byte +7: off while flag
  0x200 + it is set}, 16 x 16 cell lists) that it reaches give slide headings along them (128 further in), and the
  heading +-60 degrees is tried too; the first within 60 degrees that no wall blocks is taken. Objects met at the point
  block (+97); one with +97 bit 2 is pushed 2 units unless a wall stops it (export 14). Debug mode's pad bit 4 walks
  through walls; flag 0x130 draws them. Blocked: the leader turns toward the heading by 0x1000 a frame at most.
- **The guide** (export 21, task 0x06055BB4): the scene's places (*0x0605E060, 12 bytes {message, flag (done once
  set), event map id or -1 then x, z}); the button GS +0x10E shows the next not done (its name in a window 90 frames,
  GS +0x119 its number), and every other frame an arrow model (0x0605B244) spins beside the leader pointing at it
  while it is more than 31 units away. Off while flag 0x104 is set.
- **Field effects** of items and spells (0x06057034, effect 20-29 with the unit and level): 20/24 statuses +0xA3 and
  +0xA2 cured; 21/25 back to the last church (flag 0x22F; none kept, GS +20/+22 -1: 0x8D1); 26 attack, defence or
  agility up; 27 move or luck up to 9; 28 max HP (HP set to it) or max MP up; 29 a level (EXP 100, export 19). The
  amounts: the spell row's level value +-1.
- **The field level-up** (export 19, with X033 at 0x06078000): its gains (level, a spell learned or raised, HP, MP,
  attack, defence, agility) as lines of a window that scrolls once three are written, each paused by the message
  speed, then a button.
- **The menus**: six windows (0x0605B2B8-0x0605B2CC) round a member list (0x06058BB0: four pages: class and level, HP
  and MP, attack/defence/agility/move, +0x88 and EXP; the picker 0x060594D4 scrolls it and turns its pages with
  left/right), a portrait (FACE64A-D by id / 20 and class tier at 0x0605B374's offsets, FACE64M by monster group;
  8 KB through a buffer), a 2 x 2 icon panel of the items or spells (X021's frame and ITEM_CG's images), a title, a
  prompt and an info window (worn and carried items, or spells with X017's level marks). Magic: a caster with spells,
  a spell the field can use (row +1 bit 7), a target for one on a member, then its field effect; Egress ends the menu.
  Items: use (an item's use event, kind 4, or its spell row +22 as a field effect; row +3 bit 2 used up), give (to
  oneself to the end of the bag, to one with room, or swapped with one of a full bag; each offered to equip,
  0x06059DE4), equip (X035, file 0x1E0, over X017), drop (to the deals, X002 export 50; row +3 bit 5 with row +0 zero
  can't). Export 15 is the member picker with each member's item window (the shops' "who for this").
- *Oddities in the original* (kept in the C): the equip screen's "use a worn item" looks up its use event with the
  last carried slot picked (the worn slot's index is what it then uses), and before that use writes the message speed
  byte back as it stands instead of restoring the saved one; a cancelled target pick leaves the magic menu's target
  -1 for the next spell; item use starts over from the leader after a field effect (only a use event returning 0 ends
  it); the list page ignores its first argument; the debug wall line leaves the VDP1 line command's points C and D as
  the stack holds them.

## Objects, sprites and the camera, X005 (code, from the decomp, 29 Oct 2026; `decomp/s3/x005.c`)

All 130 of S3's X005 functions (0x0603C900, file 0x1C8, 20,292 bytes; resident in the field and in battle) are in
`decomp/s3/x005.c`: the 79 the disassembler finds, the 39 field accessors of the script ops 21-23 (table
0x06041780) and 12 others it doesn't (0x0603D174, 0x0603D238, 0x0603D2F0, 0x0603D4A4, 0x0603E228, 0x0603E280,
0x0603F0B8, 0x0603F720, 0x0603F93C, 0x0603F97C, 0x0603FAE4, 0x06040B90). Exports and ops in SCENE_API "1. X005"
and "2.".

- **Sprites**: instances of 0x44 bytes (0x0603CB08 makes one, 0x0603CC10 frees it; 0x0603CCCC runs its animation
  script (frames, waits, sounds, jumps) and draws it: the facing mode picks the frame from the angle to the camera
  (2, 8 or 64 ways, mirrored on the left), a changed frame is uploaded, decompressed, at most 10 a frame); a shadow
  texture laid out at init (handle 0x27E, from 0x060414DC). The directory: 64 slots (0x060429E0) and 1,024 ids mapped
  to them (0x06042AF0, 63 none). A sheet's entries (24 bytes) register their id in a free slot (export 8; a
  character's entry, id up to 59, only for its class tier now, X002 export 37) with their two pointer lists moved by
  the sheet's address once. A sheet copied into VRAM (0x0603D2F0, "TEXTURE SLOT OVER" / "TEXTURE AREA OVER" on the
  debug screen when full) and unloaded (0x0603D4A4: a BUGS_AND_FIXES candidate, only the first entry's slot freed).
- **Objects** (80 x 0x74 at 0x060FA000): free when +0 (the script) is 0; export 12 zeroes all 116 bytes (also at
  address 0 for a null object). The kind (+0x5C low nibble) picks the drawing (the task 0x0603DEFC, priority 0x100;
  flag 0x10F off): 1 a sprite with its shadow unless bit 6 (a square of its radius at its ground height +0x50, turned
  with the camera's yaw), 2 a model (+0x58), 4 and 7 X006 export 31, 5 its own function, 8 X006 export 32; bit 7 a
  ground quad first (0x0603D664, the height map's four corners); flag 0x13C draws under the object's own matrix
  (+0x54). The colours at 0x25C0BCC0 cycle each frame (0x0603E13C).
- **The script VM** (task 0x0603E2C8, priority 0x10A): each object in use runs its callback (+0x70), then its
  script's ops until one yields (unless +0x63), then its movement: toward the target (+0x3C-0x44, 0x80000000 none) at
  speed +0x34 with acceleration +0x38, in three dimensions or on the ground (+0x5D); on the ground it follows the
  height map (0x060B2000), falls and bounces, bobs, and the tile attribute map (0x060B6000) hides its shadow; it
  arrives when it passes the target on the axis +0x5E (16 x, 17 y, 18 z), and turns to face its way unless +0x62 bit
  0. On the ground the speed's cap is tested against the acceleration (+0x38) but set to the top speed (+0x34), so
  past the acceleration the speed jumps to the top (in three dimensions both are the top speed). Jump labels (ops
  12-15) are found in the first 1,024 words and the operand overwritten with the index (scripts must be in RAM). Op 8
  (wander) stops in battle (flag 0x103) and turns back past its radius from home (+0x68, +0x6A); ops 8, 9 and 24 test
  the walls through X007/X008 export 14.
- **The camera** (0x06040BFC, after the objects each frame): debug keys move the pitch (flag 0x10E); unless flag
  0x10C a button (GS +0x10A, every 10 frames at most) steps the camera mode GS +0x11E through 0-2 (0x06040B90: each
  mode's angle and distance), another (GS +0x10C) sets the yaw to GS +0x114, the shoulder buttons (or analog
  triggers) turn it; the yaw and distance ease toward the camera block's (*0x0603CA80). With an object to follow
  (export 13): flag 0x134 turns the yaw toward it, 0x133 banks the roll; the point looked at is the object's, 20 up;
  the pitch is the block's (flag 0x108) or the mode's, raised over the ground (unless flag 0x125: 26 samples of the
  height map along the line of sight, 8 above it), eased; the camera is put behind the point at the distance unless
  flag 0x10D. A shake (export 36) jitters both points at random, fading out over its frames.

## The map, X006 (code, from the decomp, 29 Oct 2026; `decomp/s3/x006.c`)

All 86 of S3's X006 functions (0x06043D00, file 0x1C9, 18,856 bytes; resident in the field and in battle) are in
`decomp/s3/x006.c`: the 74 the disassembler finds and 12 it doesn't (0x06043E98, 0x06043EA4, 0x06043FF0,
0x06044688, 0x06044E34, 0x06044E38, 0x06045AEC, 0x06045B24, 0x06046090, 0x06046418, 0x06046908, 0x06046E14).
Exports in SCENE_API "3. X006".

- **The header** (MPD, *0x06048700, from *(*0x00290000); the map file's chunk table at 0x00292000): byte 0 bit 0
  scenery, bit 1 the polygon map, bits 2 and 4 the backdrop sequence, bit 3 the scrolling backdrop, bit 5 the second
  shading rule, bit 7 scenery from the file instead of 0x060A0000; byte 1 bit 1 tiles turned (a polygon set for each
  block; cleared at init when chunk 0xA4 is past 0xAFFF), bit 2 shade parity, bit 3 untextured tiles drawn, bit 4 the
  second backdrop, bit 6 the first, bit 7 its palette's bit 15. Words: +4 the 32 light colours, +8 the light's
  angles, +12 their tint (R, G, B), +16 the scenery's radius, +20 the flag groups, +24 the texture animations, +28
  the gradient, +32 the backdrop sequence, +36/+40/+44 the map objects' models, +48 the scenery's turn, +50/+52 its
  view range, +60/+64/+68 palettes, +76-+82 the light's vector and angle, +86/+88 the backdrop's scroll, +92 X005's
  bounds.
- **The polygon map**: a grid of 16 x 16 blocks of 4 x 4 tiles of 32 units (*0x060489AC; tile words: the texture in
  the low byte, 0xFF none; bits 8-9 the turn, 12 and 13 flips, bit 15 raised). Each frame the view window (8 x 8
  blocks) is put 704 units ahead of the camera along its direction; when it moves (or a refresh is asked, export 6)
  its blocks are placed (0x060477D0: 25 points each from the height map, y = -2 x height; the mean height by the SH-2
  divider; a radius from the height range) and their attributes set from the tiles and the tile kinds (0x0604796C);
  each block is one SGL model (25 points, 16 polygons, 16 attributes; 0x06047448) drawn when on the screen
  (0x06047C5C). Raised tiles are one-quad models (150 at 0x002BC000; 0x06047EF8, drawn by 0x060481F0).
- **Light and colour**: the light's direction (from its angles) against each grid point's normal gives an angle (asin
  of the dot product, 0x0604661C), its shade (0x06046660), and through the light table the four Gouraud colours of
  each tile (export 11, 0x0604716C). The streaming copies the window's colours each time it moves (0x06046920), adds
  the tile shading (0x06046F44: the tiles of kinds 1 and 2 around each point, from the map edits' table at
  0x060B9000) and the light pulse (a wave of 20 shade colours), and map models (X005 kind 6) are point lights adding
  their colour by distance (0x060461A4).
- **Scenery** (60-byte records: 8 models by level of detail, place, turn, scale, flags; 0x06044BE0): drawn under the
  header's turn, inside export 22's rectangle while it's on, on the screen, not hidden (model 0's top bit, which the
  flag groups switch: export header +20, {flag, list a, list b, state}), with flag bit 4 only when its octant faces
  the camera, flag bit 3 turned with the camera; the model by the depth.
- **Backdrops and sky**: the screens set up at init (0x06045504, VDP2 through 1ST); a gradient of 240 lines (export
  30); the backdrop sequence (17-byte records, header +32); the scrolling backdrop placed each frame from the
  camera's direction (0x06045B28, which also puts the light unless hook 6). The block drawing runs on the slave SH-2
  (1ST 0x0600E86C queues 0x06044E38, which clears the busy byte 0x06048892 the frame waits on).
- **The backdrop chunks and their limits** (22 Nov 2026, S3 scene row 77, X1AS_OKU on S1's leftover AS_OKU.MPD, hung; checked by
  `tools/data/map_check.py`): MAP_CHUNK(n) is the u32 address of directory entry n / 8 (directory at file 0x2000, 8 bytes {address,
  size}, the file loaded at 0x00290000). Byte 0 bit 4 (x006_backdrop_ab 0x06045970) reads palette +60 and chunks 14, 15, 16, 19 (0x70,
  0x78, 0x80, 0x98); halfword 0 & 0x0440 (backdrop_a 0x06045828) palette +60 and chunks 14, 15; byte 1 bit 4 (backdrop_b 0x060458C8)
  palette +64 and chunks 17, 18, 19; byte 0 bit 3 (backdrop_load 0x06045A64, when chunk 17 has a size) palette +64 and chunks 17, 18.
  Every chunk goes through s1st_decompress (0x06012FF8) into 0x060B0000, which trusts its input: it checks no source address and no
  length, so a chunk address outside the file reads other RAM, and a stream that decodes to more than 64 KB (0x10000, what each DMA
  takes; X039 lies behind) overwrites code, which hangs the game. AS_OKU.MPD on the S3 disc (the leftover; its chunks 16 and 19 decode to
  more than 64 KB under S3's reading of the header) is the one such map on the four discs; S1's own copy, as ported, passes (S1's
  scene 125 loads it), as do the 106 / 115 / 10 maps of the S1, S2 and PD banks and S3's other 97 maps. S1's unused SHIP2.MPD has a
  palette pointer 0x60 at +64 (an S1-layout header that S3's reading would trip on); no scene of any bank uses it.
- Found: raised tiles' flips go to the wrong attribute (BUGS_AND_FIXES candidate). The block placing's height range
  starts its lowest at 0 and tests a point for the highest only when it isn't a new lowest (a wider radius than the
  blocks need for rising slopes; culling only).

## The cutscene library, X022 (code, from the decomp, 29 Oct 2026; `decomp/s3/x022.c`)

All 125 of S3's X022 functions (0x06070000, file 0x1D7, 29,632 bytes; resident in towns and the field, and at X012's
address in battle only for a cutscene, X002 export 68) are in `decomp/s3/x022.c`: the 107 export slots (SCENE_API
"X022"; 8 of them the disassembler misses: 0x06072B1C/34/4C/7C, 0x06074B74, 0x06074BB4, 0x06074C44, 0x06074CC0),
the cutscene task 0x06070504 and 17 internal functions.

- **Portraits** (three at most: count 0x060776C3, the current one 0x060776C0; 164-byte entries at 0x060776D0): +0 the
  face (-1 none), +4 flags (1 the face image, 2 eyes, 4 a mouth, 8 its window open, 0x10 and 0x20 the blink's phase,
  0x40 loaded, 0x80 / 0x100 / 0x200 / 0x400 the eye mode, 0x1000 mouth shut), +6/+8 the face's size, +10/+12 an
  eye frame's, +14/+16 a mouth frame's, +18/+19 and +20/+21 where the eyes and the mouth go, +22.. nine frames (eyes
  1-3, mouth 4-9: above 0 a frame of its own, else -1 - the frame shown instead), +40 the mouth's image, +42 the blink
  counter, +44 the X003 window, +48/+52/+56 its sprite commands (face, eyes, mouth), +60 the colour bank (0-2; +64
  its number for the commands, +68 its CRAM address, 0x25F00200 + 0x200 x bank), +72 the face's sprite handle,
  +76.. the frames', +112.. the images' VRAM addresses (0 the face), +152/+156 an eye / mouth frame's bytes, +160 the
  portrait's.
- **Opening a face** (export 101, which slots 20, 24 and 26 use): a face not yet loaded is unpacked (1ST
  0x06012FF8) from 0x060B9000, where export 100 loads its file part, to 0x060BC800: the header's sizes, frame
  entries and places taken; its bytes counted (past 0x6000 for all portraits, 0x060778BC, frames are dropped by
  0x06074450 with the caller's fourth argument as the mode; failing: -2 and no portrait); a free colour bank and its
  256 colours queued to CRAM; a sprite handle and image for the face and for each frame; then the buffer's first
  0x1000 bytes set to 0xFF. The open never checks that the buffer holds this face (the 19 Oct crash above: an
  unloaded face unpacks whatever is there). Then a 64 x 64 window (X003 export 2; pflags 0x800 makes it kind 2),
  three sprite commands, and the parts set up (0x06072D74). Export 22 sets the eye and mouth modes of a face's open
  portraits as 101 does.
- (code + Beetle, 26 Nov 2026) **Sprite faces** (OPT_SPRITE_PORTRAITS): a face 0x4000 + sprite id (X002 export 67's
  answer for a speaker without a face) has no file: export 98 answers loaded or not as for a face (no table check), 99 and
  100 read nothing (above 299 as before), and export 101 makes the face block where a KAO face is unpacked (0x060BC800):
  64 x 64, the nine frame words, their sizes and places 0 (a still face: no eye or mouth images, the portrait task leaves it
  alone), the sprite's colours as its 256 (index 0 transparent: the window shows through mode 0xA0), the 8-bit picture at
  +0x222; then the colour bank, handles and window as for any face (4,096 bytes counted). A sprite has 15-bit colours, often
  more than 255 (the Destonia Soldier's frame: 293): they are numbered as the frame's box is read and each one past 255
  takes the nearest kept colour (sum of the channels' differences). Battle 307's intro (the scene state sc10_load, the
  debug select's entry): the soldier's lines ("Using a fake ...") show face 0x415C, colour bank 0x100 at 0x25F00200,
  the VDP1 command (mode 0xA0, colour 0x2100, size 0x0840) on the face's texture, whose indices and bank colours equal the
  rule worked out in Python (0 of 1,549 drawn pixels differ; 100 have a nearest colour, at most 7 of 93 off).
- **Dropping frames** (0x06074450, mode 1: one step over every portrait before the next step; 2: every step on the
  face's own portrait first, then as 1; 3: the same from a portrait found by comparing the last found one's face,
  sic; 0: -1): the steps drop eye frame 1, mouth 7, 6, eye frame 2, mouth 5, 4 (in +22.. order); a dropped frame
  shows another kept one (eye 1 as 0 or 2, eye 2 as 1 or 0, each mouth as the first kept in its own order; -999
  none, which reads past the table) and its handle is freed. Any other mode never moves past portrait 0's first step
  and loops for ever if that doesn't make room.
- **Eyes and mouth** (the portrait task 0x0607313C, priority 0x100, every frame while portraits are open): mode 0x80
  blinks (eye image 1 for a random spell of about a second, then 2, 3, 2), 0x100 the same with image 2 open (half
  shut), 0x200 holds image 3 (shut), 0x400 holds image 1 drawn with its transparent pixels (VDP1 mode 0xE0 instead
  of 0xA0); a phase's counter grows by a random step (halves of sums of remainders of six random values by the face
  % 10 + 20 or + 50). The current portrait's mouth moves every other frame: image 3 + X003's lip flap (0x06023ADC;
  0 is image 9, shut), shut again when the same image came twice in a row; pflags 0x1000 keeps it shut (image 9),
  0x2000 clears that. Scenes pass 0x80 (2,326 of 3,297 say sites).
- **The camera** (the X005 object at 0x0607752C, its view block *0x0603CA80): export 56 turns pitch and yaw by degrees
  (16.16) over n frames, speeding up for the first half and slowing down for the second (a task); mode 1 also rolls
  the view by the yaw's speed and marks X006's sky to be redrawn. 58 turns the yaw to an angle the short way.
  The camera info (61-65, the "rig" in SCENE_API): every frame the view's distance and angles are taken from the
  eye object to the target (the pitch from the direction turned back by the yaw) and the point it looks at is put on
  the target; tracking (64) works the other way, the two objects put at the camera's position and the point it
  looks at, 20 units up.
- **Objects**: scene objects (75-82) are the scene's slot 6 for ids below 0x4000, else slot 7 (id - 0x4000); a missing
  one prints "ERROR OBJ NOT EXIST.(MODEL)" and gets a dummy (0x06077434). Export 86 makes a map model's object (X006
  export 5), which the debug text calls a spotlight (dummy 0x060774AC). Balloons (95) follow their actor (above it by
  twice its +24 plus the balloon's own) and pulse (+28 from 0xC800 by 0x800 a frame, +32 from 0x17000 by -0x1000,
  back every eighth frame).
- **Debug**: in debug mode the portraits' colour banks show on the debug screen's line 26 ("1", "2", or "EEE");
  export 106 is a face tester ("LOOP : KS Main"): make up to three faces by number, hide and show them at random
  places, delete them, and step through them with the pad, the VRAM bytes in use shown at the top.
- Found: exports 35, 68, 82 and 92 (teleports) write the move target's x twice and leave its z (+68): X005's mover
  stops on x alone, but its "arrived" test (and 67's) also reads +68, so a wait for an object teleported in the middle
  of a move runs out its 300 / 900 frames. Export 47 with all 32 tint entries taken writes the actor id over the high
  half of the tint table's VRAM address (index 32 is 0x06077580), and the tint task then copies to that wrong address
  every frame. Export 103 moves the portraits after a freed one down and skips the one that took its place.

## The character rules, X031 and X033 (code, from the decomp, 30 Oct 2026; `decomp/s3/x031.c`, `x033.c`)

X031 (0x0604C800, file 0x1DD, 23,596 bytes; loaded by X014 for a combat scene) and X033 (0x06078000, file 0x1DF,
23,656 bytes; one of the 0x06078000 overlays: Gabriel's room, the churches, a few scenes) are one module twice: the
same 14 functions and the same 20 KB of data, X033 with five more export slots (2 against 7), every address inside
moved by 0x0002B83C (their bytes differ only in the literal pools). The table of what calls which: EXP_PROMOTION.md.

- **Class rows** (142 of 123 bytes at 0x0604D7F4 / 0x06079030, {character, class}, -1 ends): five stat curves of 8
  bytes (HP +2, MP +10, attack +18, defence +26, agility +34: the promotion's bonus, the level-1 value, then values
  at the curve's levels), 12 spells {level, spell, spell level} (+42), four weapon types (+115) with three skill
  bytes each (+78), and the bytes set_class copies to the record (+90.. to +23..+35, +103.. to +78..+97).
- **A level** (0x0604D180): refused past 20 for classes up to 31 and past 99 (0); level + 1; at level 1 the curves'
  first values (HP still 0: a new character) or the promotion bonuses (set_class on a character with HP); else each
  stat gains its curve's step per level for the old level, in 1/256, plus two random 0-127, the sum / 256: promoted
  classes over levels 1-4, 5-9, 10-14, 15-19, 20-29 and 30-99, unpromoted over 1-4, 5-9, 10-11, 12-13, 14-16 and 17
  on; caps HP 999, the rest 250. Then the first of the row's spells whose level is reached and that the record lacks
  at that level (raised in its slot, or a free one of three), one a level. The result block (0x0605242C /
  0x0607DC68): the level, the spell slot (-1), the five gains. EXP (+0x95) past 99 gives the level and keeps 7/10 of
  what is past 100 (99 at the cap).
- **Weapon skills** (+98: four {type, level, points}): a level when the points reach 70, 150, 250 (then 9999); the
  class row's skill for that type and level goes to the record's +56 + 3 x the row's type slot + level - 1. After a
  combat, export 1 raises the equipped weapon's type (X014).
- **The new game** (X033 export 0, from X002 export 10): the names from messages 0x13A + id; the starting force
  (32-byte entries at 0x06051CAA / 0x0607D4E6: class, level, +15, two words to +44, four to +48, four weapon types
  and points, each skill raised up to three times); the game state: +0 0xF331, gold 500, the button map (+0x104
  0x600, 0x100, 0x400, 64, 32, 16, 0x800), options (+0xF5 12, +0xF6 8, +0xF8 1, +0xF9 8, +0xFA, +0xFB, +0x11B, +0x11D
  1, +0xFC 2, +0x119 -1), +0x101 and +0x102 3, sound mode +0xFD from the Saturn's setting (sound command 0xF4 stereo,
  0xF5 mono); joins 7, 31, 32, 40 and 42, leader 7. Export 6 adds the earlier scenarios' members and story flags for a
  game without their saves (flag 0x160 clear: 0-3, 5, 8-10, 18, 19 as scenario 1's; 0x161 clear: 20-23, 27, 29, and
  36 or 37 by flag 0x412, as scenario 2's; the game state's +0x102 set to the scenario while they join).
- Found: the unpromoted gain (0x0604D038) clamps a gain past the cap to the excess, cur + gain - cap, instead of
  cap - cur as the promoted one does; harmless in S3, where an unpromoted class stops at level 20 far under the caps,
  but it matters for any change that raises unpromoted levels or curves (BUGS_AND_FIXES, candidate).

## The saves, X032 (code, from the decomp, 30 Oct 2026; `decomp/s3/x032.c`)

X032 (0x06088000, file 0x1DE, 34,652 bytes; the 0x06088000 overlay that X014, X017, X018 and X035 share) runs
Gabriel's file menu at boot, the churches' save and the debug menu's saving and loading. 118 functions and 28 export
slots (slot 7 is a data word). Three parts: SF3's own code (the files, their list, the menus, the name entry); a copy
of X021's icon-menu library (the yes/no question and the level marks are the same code; the menus lose the
description's memory and the pad's last direction, item words go unmasked); and Sega's backup-library wrappers, the
unoptimised SBL code at 0x0608DCA8-0x0608E2EC. More on the files and the list: "X032's save slots" and "End of game
and completed records" above.

- **The backup library.** Every call goes through the BIOS's table at *0x06000354: +4 SelPart, +8 Format, +12 Stat,
  +16 Write, +20 Read, +24 Delete, +28 Dir, +32 Verify, +36 GetDate, +40 SetDate; BUP_Init is *0x06000358. Each call
  runs with the interrupt mask raised to 15 (0x0608DD1C / 0x0608DD70). The outermost call also points the BIOS
  vectors 0x06000340 and 0x06000344 at an empty function (the old ones are kept at 0x0609FCD0 / 0x0609FCCC). GetDate's
  32 December (the BIOS's bug) becomes 1 January of the next year. Export 11 sets the library up (at 0x0609B4F0, work
  area 0x06097C60) with 1ST's tasks held and system call 12 / 11 around it. A device's status: 0 ready, 1 none,
  2 unformatted; +20 in the status block counts the saves of the asked size that would fit.
- **Counts** (0x0609F9F0: Saturn memory, cartridge, total; then the list's top row, the picked file, the cursor
  row). Export 10's first argument: 0 counts every scenario's files (sizes 0x3268, 0x3F78, 0x5F18, the secret file
  0x1BC), 1 this scenario's, 2 the previous scenario's complete ones. Export 26 counts the complete saves of
  scenarios 1-3.
- **The file menu** (export 6). Mode 0 loads, 1 saves. The command k is the icon chosen: 0 Begin (or a new file),
  1 Continue (or Save), 2 Copy, 3 Delete, 9 the previous scenario's files for a carry-over. The set-up is 0x0608AF1C.
  Begin warns of a device problem, starts the new game and, after scenario 1, offers a carry-over when the previous
  scenario has complete saves (label 1, X032 export 5). The list (export 17) fills two windows:
  - the rows: the leader's name and the play time, hours:minutes up to 999:59;
  - the picked file's details by type: S1 or S2 the leader's class, level, COMPLETE and "Scenario 1/2"; S3 the class,
    level and scene name; 0xF390 "Secret File"; a broken file message 11 and its name;
  - its force's faces: three rows of four plus a column of two, 14 at most. Each face is drawn by its class's tier
    (classes 0-31, 32-71, 72 and up), from the face set of the save's active force (+0x10E, 1-3: files 0xC9-0xCB,
    FACE32C, FACE32D, FACE64A, to 0x002D0000; the offsets at 0x06097844, the palette queued to colour RAM +0x400);
  - its device's icon.

  Up and down move and scroll; confirm picks, but a broken file can't be loaded. The pick is acted on at 0x0608B124:
  load; carry over (X002 export 32); save (the old file deleted and written again); copy to the device asked for
  (0x0608B3A0); delete, after a second question.
- **Device problems** (0x0608B498). The answers are message numbers for 0x0608B5C0:
  - 1: no device; 2: the Saturn's memory is unformatted; 12: the cartridge is unformatted;
  - 3: no room (4 for a new file); 9: neither device has room; 11: both are unformatted.

  0x0608B5C0 maps numbers 1-14 to messages 9, 15, 7, 8, 36-39, 12, 40, 41, 16, 43 and 42; number 9's message 12 also
  gives the blocks needed (203, 255 or 381).
- **The save menu** (export 9). With a save slot (system byte +12 not 99) it asks "save here?" (label 2). Yes saves
  into that slot (export 13): message 0x19E, then the jingle 0x105 unless event flag 0x103. No, or no slot, opens the
  file menu in save mode. Export 8 is the load menu. Export 2 is a debug loop: pad A saves, B loads.
- **The name entry** (export 0 for one character; export 1 for characters 0, 20 and 7 at a new game). Three pages
  of 12 x 11 characters (0x0608FDF4, 0x0608FE78, 0x0608FEFC); the marks 0xDE and 0xDF sit over the character before.
  Names hold six characters. The options on the right switch pages, delete and finish; Start jumps to them.
- Found: the faces' fifth column (members 13 and 14) takes its class tiers from members 5 and 9. 0x0608ACDC indexes
  the column with the grid's row-major formula, so a member whose tier differs from that one's shows the wrong face
  stage (BUGS_AND_FIXES, candidate). The device check for a new game (0x0608B498 kind 0) sizes scenario 0's save
  instead of scenario 1's, so scenario 1 gets size 0; harmless in S3.
- **The directory read and its table (23 Nov 2026; `FIX_SAVE_DIR_ROOM`).** BUP_Dir (+28) takes the table's size in
  36-byte entries; with more matching files than that it fills the table and returns minus the count. `x032_list`
  asks for 99 into `DIR` (0x06096BBC), which has 720 bytes (20 entries) before `NEW_NAME`, and negates the count, so its
  loop reads every counted entry, past the table too.
- **Blocks (23 Nov 2026).** The internal memory's count for a file of n bytes is (n + 30) / 58 rounded up (a 30-byte
  entry in the first block, a 2-byte block number per block, 60 bytes a block after its 4-byte head; `tools/bram.py`):
  S1's save 224 blocks, S2's 281, S3's 421. The blocks message (0x0608B5C0 number 9) says 203, 255 and 381: short.
- **What's resident with X032 (23 Nov 2026).** X039 (the PCM library, 0x060C0100) is loaded by `x002_main` in the same
  queue as X032, before X032's export 11 and before any scene, and nothing writes it afterwards through the title, the
  file menu (S3's Gabriel's room, the Standalones' X1DREAM) and a new game (states `sc1_end`, `sc163_end`; a write watch
  on the Standalone S1 from power-on: `SAVE_FORMAT.md` §11.5.1). So code or data in X039's free tail is there whenever
  X032 runs (the unified save's helpers are, `save_unified.h`).
- **Record +0x52 (the AI class) of a character changes nothing (23 Nov 2026).** Its one reader, `x012_ai_choose`
  (0x06077DA8), forces class 0 for unit ids up to 127; set-class writes the row's value and every battle's deployment
  (`x012_deploy_members`, 0x06074CD0) zeroes it, so saves hold either.
- **The game state's word at power-on (23 Nov 2026).** X001 runs a new game (X002 export 10, X033 export 0) before
  `x002_main`, so at the title the game state's +0 is the X033 of the disc's own: S3's 0xF331 even on an image whose
  scenario layer then boots into the S1 or S2 bank (the layer and its X033 swap load inside `x002_main`). X032 takes the
  scenario digit from that word (`x032_load_menu` 0x0608A1F0, `x032_save_menu`, export 24; and `x002_main` passes it to
  export 14, the boot's room check), so a Standalone S1 listed S3's files after a power cycle and began a new game (traced
  on the unified S1 image: digit 3, files 0; with +0 written 0xF310 at the bank's title the record loads). With
  `SAVE_UNIFIED` the layer's `bank_reset` writes the boot bank's own word (`BANK_BOOT_WORD`, `banks_build.py layer`).
- **The game state's word in the Synchronology (25 Nov 2026, playtest P14 / P15).** The cut's first new game (S3's bank
  file's portal 0x1F4 into S2's 46.1, `bank_new_game` with `other` 1) writes S2's word 0xF321; each later first entry
  (`BANK_TR_NEW_GAME`, the keep path) puts the game state's first 0x120 bytes back after X033, so the word stays 0xF321 in
  S1's and S3's banks too, and nothing in a switch writes it. X032 takes its scenario digit (file name, list, sizes) and X002's
  load its bank (`bank_after_load` with no campaign block: 0xF31x S1, 0xF32x S2, else S3) from that word: a save as Synbios
  in S1's Saraband church was SF3DEF2_01 "Scen. 2", and its load ran S1's game state on S2's table at S1's row 44 (S2's row
  44 is X1BTL237, the Trials' end: Medion's sprite, "Synbios" from leader byte 0). Built: the cut's saves carry the active
  scenario's word and the layer's campaign block, SF3SYNC_nn (`SAVE_FORMAT.md` 11.1.4). The live word is still the first
  new game's between saves; only X032 and X002's load read it.
- **The file menu's details row (X032 `x032_fm_detail` 0x0608B948; 25 Nov 2026).** The original draws the leader's class
  (message 0x19F + class) at x 12, "Lv" (the ASCII string at 0x0608B920) at 72, the level (X003's number, two digits) at 88,
  message 0x2D ("Scen." in the translation, 31 pixels) at 0x8A and the digit string ("1" / "2" / "3" at 0x0608B930-38) at
  0xBA, all on row -2; COMPLETE (0x0608B924) at (0x80, 13). The window's text runs to about x 196 (S3's scene name is
  right-aligned at 0xC4). The translated class names are up to 93 pixels wide in every bank's font (14 characters, Sacred
  Dragon), so with "Lv" at 72 any name over 60 pixels (Swordsman, 70) runs under it. The three branches (S1's, S2's, S3's
  word) draw the row alike.
- **The item counts of S1 and S2 (23 Nov 2026).** The depot (+0x3AC of a save) and the deals (+0x4AC) of S1 and S2
  hold a byte per item id 0-255 (counts up to 99; their item rows have no rare flag 0x80); S3's hold a nibble per id
  (items 0-299 in bytes 0-149) and a byte from 150 for its 22 rare items (0x54-0x67, 0xF3, 0x11E: `x002_rare_init`). The
  user's saves show it: S1 bytes 101-103 (Large Mithril, Small Mithril, Dark Matter) 20, 11, 4; S2's 21, 9, 3. S3's
  export 32 copies an S1 or S2 save's tables as they are, and S3's X1DREAM 0x06060584 (and S2's 0x0605F84C, after its
  own whole load of the S1 file) reads them a byte per item and clears them: the carry table's items to flags, the rest
  sold. **Checked, 23 Nov 2026, in the original bytes (S3JP X1DREAM 0x06060584, S2 0x0605F84C): the original does it.**
  Both set r11 / the id to 1 and take the two table pointers straight from X002's words 0x0602A390 and 0x0602A39C (S3:
  depot 0x060311A0 and deals 0x06030DF0; S2: 0x06030870 and 0x060304C0 - the tables' first bytes), read `mov.b @rN` (byte 0 for
  item 1, `x002_item_data(1)` for its price) and advance both pointers by one per item to id 254 (the loop ends at
  id 0xFF): item k's count is byte k - 1, our C (`sc_dream_06060584`, `f_0605F84C`) reads exactly so (funcdiff-verified),
  so it is not a parity bug. Item 0's byte (four late S1 saves hold 10 there) is never read, and byte 254 (item 255) is
  read by no item. Fixed behind the option `FIX_CARRY_ITEM_SHIFT` (23 Nov 2026, the user: a named bug fix; BUGS_AND_FIXES.md section 9): the
  tables start at byte 1. S3's routine is a library function (lib_scnpipe.c, shared with X1LEMON), so X1DREAM's C carries an own
  copy under the option (decomp/s3/scenes/x1dream.c, the PD's the same code; tools/decomp/scenes.py `active_text` makes an own
  ORIG in an option's `#if` displace the library copy only when the option is on); S1 has no import.
- **The save slot after a new game's import (24 Nov 2026).** X002's system bytes (`*0x0602A060` = 0x0602D38C, in X002's
  data: +0 the slot's file name, 11 bytes, +12 its device, 99 none; `x002_main` sets 99 at every boot) are the save menu's
  "save here?" slot. `x032_load` (export 20) sets them to the file it reads, so a new game's import of the scenario
  before's file (`x032_fm_do` load k 0: S2's import of an S1 COMPLETE file, then the names) leaves the COMPLETE file as the
  slot: the original S2's first save would write the S2 game under SFORCE31_xx with the S1 size. S3's carry-over (k 9,
  X002 export 32) clears the slot (99). With `SAVE_UNIFIED` an original file never gives a slot (stage c), and since stage e
  a unified COMPLETE file's slot is kept by both and replaced under the new scenario's name when picked
  (`SAVE_FORMAT.md` 11.7 e).
- **X032 export 2 (0x0608A144) is a debug loop** (a new game as scenario 2, A saves, B loads, never returns), reached only
  from X003's debug menu (entry 6); with `SAVE_UNIFIED` it is SF3GLOBAL's entry (`x032_global`). X032's 28 export slots
  are fixed in every layout (relinked builds rewrite only their targets), so other modules (X039's `su_slot`) call
  exports 21 (`x032_delete`) and 23 (`x032_free_name`) by their slot addresses.
- **The game state's options at a new game (24 Nov 2026).** `x033_new_game` writes Message Speed +0xFC 2, battle guide
  +0x11D 1, battle message +0xFB 1, voice +0xFA 1, auto camera +0x11B 1, window colour +0xF5 12, brightness +0xF6 8, message
  shadow +0xF8 1, transparence +0xF9 8 and the sound +0xFD from the Saturn's setting, then sends the sound output; the
  difficulty flags 0x11C / 0x11D (flag byte 0x23, bits 4-5: flag n is bit n & 7 of byte n >> 3) are cleared by X002's
  export 10 before it. X018's options menu sets flag 0x125 when the auto camera is turned off.
- **Place names per scene row (24 Nov 2026).** The translated discs' text names every scene row, in row order: S1
  0x593 + row (rows 0-37 the system scenes and battles, 0x5B9 row 38's "Opening 1*", 0x5BF row 44's "Saraband Church"),
  S2 0x1E5 + row (0x21B row 54's "Saraband Church"), S3 0x20A + row (0x240 row 54's "Destonia Church"), the PD 0x20B + row.
  The scene rows' +0 ("location", S1's original file menu: 0x593 + location - 1) is coarser: S1 rows 38-57 all have 38.
  The Standalones' text banks hold S3's shared part (S3's names at 0x20A), not S1's or S2's.
- **The class rows and S2's numbering (23 Nov 2026).** S3's X033 has class rows (character, class) for S3's
  numbering; S2 numbers Julian 31 (S3: 7) and S3's rows have none for 31 with his class 0x20 (S3's 31 is another
  character), so a record of S2's Julian can't be rebuilt from row (31, 0x20): row (7, 0x20) gives his bytes exactly
  (+0x19-+0x23, +0x4E-+0x61, all 124 of the user's S2 saves). S1's character 20 (Medion's record on the S1 disc) has
  class-row bytes of S1's own, not those of S3's row (20, 0) (all 108 S1 saves).

## The shops, X023 (code, from the decomp, 30 Oct 2026; `decomp/s3/x023.c`)

All 63 of S3's X023 functions (0x06078000, file 0x1D8, 25,268 bytes; the address X025, X026, X027, X033 and X044
share) are in `decomp/s3/x023.c`. Exports: 0 the shop's icon menu (0x06078D14), 1 a weapon shop (0x06078E40), 2 an
item shop (0x06078E8C); scenes call 1 and 2 with (keeper actor, shop id, first line, first label) (`SCENE_API.md`).
About half the module is other modules' code copied in: X008's four-icon helpers (0x060787E4-0x06078CAC, only the
first two used) and X026's member list, its panels, the item windows, the slot picker, the icon list and the promotion
panel (X026's copy of it is X023's, with other places on screen).

- **The shop** (0x0607919C): the windows' state cleared and the keeper's portrait opened (X022 export 20 at (42, 52)),
  the members (X002 export 20 mode 0: the current group's, the reserve included), the greeting (line +0), the deals
  unlocked; then the menu (export 0 through its own slot: X021's command menu with X023's images 0x06078024 and
  messages 0x4A-0x4D) until it is closed: 0 buy, 1 sell (shop 101 doesn't buy back: +45), 2 repair, 3 the deals, each
  followed by +8. Leaving: the offer below, or +9.
- **Lines** (the scene's first line + n; what each says, by where the code says it): +0 greeting, +1 gold short, +2
  who takes it, +3 the bag is full, +4 can't equip it (buy anyway?), +5 sold, +6 put it on now?, +7 put on, +8
  anything else, +9 goodbye, +11 what to buy, +12 another?, +13 who sells, +14 a cursed piece worn, +15 the offer for
  it (+16 sold, +17 kept), +18 a rare item's offer (+19, +20), +21 another?, +22 no deals, +23 the deals, +25 whose to
  repair, +26 not broken, +27 cursed, +28 the price (+29 no, +30 gold short, +31 the hammer, +32 repaired), +34
  nothing picked, +35-+40 the rare item offered on leaving (+36 the question, +37 refused or no taker, +38 gold short,
  +40 who takes it), +41 sell the old piece? (+16 sold, +42 kept; +42 also an empty shop list), +44 worth nothing, +45
  shop 101 doesn't buy. Labels (+n): +0 and +4 around a price, +1/+2 a count (unused), +3 GOLD, +5 EQUIP, +6 ITEMS, +7
  can't be sold, +8 not broken.
- **Prices** (item row +0, u16): buying the price; selling 3/4 of it (rounded down, unsigned); repair a quarter; the
  old piece taken off for a new one 3/4 (signed); the deals and the rare offer the full price. Gold stays within
  0-999,999 (0x06078DE8, the coin sound 0x276).
  (code, 26 Nov 2026, qol-shop) The selling price is worked out in three places only, all X023: x023_sell (0x060795A4,
  the offer +15 / +18 and the gold), x023_sell_old (0x06079ED4, +41) and x023_item_info (0x0607BC80, the item window's
  price in the sell mode, mode 1). X027 (the blacksmith) has a copy of the item window with the same mode-1 branch, but
  its callers pass modes 0 and 4 only; the depot (X026) neither buys nor sells; S1's and S2's shops run S3's X023 (their
  bank builds); no scene computes a price. The Tweak Items retain value (OPT_SELL_RETURN) replaces the 3/4 at the three.
- **Buying** (0x0607928C, the deals 0x06079B64): rows of 7 icons with price tags (the digits 0x0607CE7C drawn on the
  tag 0x0607CEC0, leading zeros left out); right past the row's end goes to the next row and from the last to the
  first (X026's depot picker stops), left from the first back to the last; then a member (gold checked first). A full
  bag: equipment the member can wear with nothing worn in its place goes on at once through the fourth bag slot, whose
  item goes back in (0x0607A4D0); else +3. Consumables (row +2 = 1) are just handed over. Equipment the member can't
  wear asks +4 (no: taken back). Equipment it can wear asks +6 (0x0607A334; not when the piece worn is cursed, row +3
  bit 0, or can't be taken off, bit 3): put on with the clang 0x219, a cursed one's line 0x8BD with sound 0x104, and
  the old piece offered back at 3/4 (0x06079ED4; not when it was broken, nor items 0x100 and 0x12A, nor one worth
  nothing).
- **Selling** (0x060795A4): a member, then one of the six slots (hands and bag); a cursed piece worn and items worth
  nothing are refused; a rare item (row +3 bits 4/5) gets its own lines. Sold items go into the deals (X002 export 50,
  which counts only rare items). Equipment worn comes off with the stats recomputed (X002 export 36).
- **Repairs** (0x0607990C): the item word's bit 14 (0x4000) marks a broken item (the mark X021's second 8 x 8 draws on
  its icon; X008's comment called it "equipped"). The repair writes back the bare item id, clearing every flag bit,
  with the keeper's portrait closed for the hammer's sounds (0x250, 0x251, 0x219, 0x215 over 195 frames) and reopened
  at x 44.
- **The deals.** Entering any shop of town k (list id % 100) adds, once each, the deal lists 0 to k (0x0607D7BC: a
  story flag, then items; X002 export 13 sets the flag); after flag 0x3EB, items 87 and 89 go back into the deals when
  nobody has one (deals, depot, carried; debug prints "Add AME", "Add HIKARI"). The deals menu lists kinds 0-0x12B
  with a count (X002 export 51): the weapon shop's weapons (X002 export 66 = 0), the item shop's others.
- **The offer on leaving** (0x0607A004): 1ST's random(16) at most 1 (one time in eight), the town's rare-item list
  (0x0607D7F8; town 14 uses list 7, town 15 list 10): the first item whose flag (0x620..) isn't set and that this shop
  sells, its flag set (so each is offered once). Offered at full price; refused, no member taking it or gold short, it
  goes into the deals.
- **The lists.** 41 shop lists through the literal 0x0607AF70 (list id = shop id % 100, + 20 above 99): scenes
  point it at copies (SDK `X023_SHOP_LISTS`), so the C reads the pointer there and the hybrid keeps that word in
  place (`KEEP(0x0607AF70)`, sf3.h and hybrid.py, new). The list function's mode 2 (a table at 0x0607E620) and other
  modes nothing passes (they read address 0).
- **Unused**: X008's icon cursor, its icons' release and the four-icon list (0x0607892C, 0x06078AB0, 0x06078B80),
  0x06079B60 (returns 0), 0x0607B9BC (sets the line and label bases), a count window (0x0607BF10), the next class
  (0x0607CA1C: class + 32 up to 31, else the second promotion table copied at 0x0607D834), the promotion panel
  (0x0607CA7C, calling X033 export 5 at 0x0607803C with (id, class + 32), which in X023 is the middle of the menu's
  image), the class panel (mode 6) and two table lookups only modes 4, 5 and 7 reach (0x0607CDD8: a table at
  0x0607D968; 0x0607CE30: an empty one at 0x0607E2A0).
- In the shop menus 1ST's game-frame counter stands still.

## The churches' library, X024 (code, from the decomp, 30 Oct 2026; `decomp/s3/x024.c`)

All 37 of S3's X024 functions (0x0028C000 in work RAM-L, file 0x1D9, 8,996 bytes) are in `decomp/s3/x024.c`. The 16
church scenes run one template on its 8 exports (`SCENE_API.md` "X024 church"); X033 is loaded with it at 0x06078000.
27 of the 37 are X023's code at X024's addresses (generated from `x023.c` by scratch make_x024.py after scratch
twinmap.py showed the same instructions apart from literals): X008's four-icon helpers, the icon menu (export 0:
messages 0x66-0x69, rows from 40), the member list (export 2) and its items panel, the window set-up and close
(exports 1 and 3), the item and gold windows, the icon list, the question (export 4) and the promotion panel (export
5).

- **What differs from X023.** The panel dispatcher knows modes 1 (items) and 6 (class) only. The class panel asks
  export 7 for the next class (0x6A when there is none). The item window's details function is empty and the icon
  list's usable test returns 0, so the church's item lists grey every item and draw no marks. X024's next-class
  (0x0028D6DC, unreferenced) and export 7 match the second-promotion table (0x0028E1F4, 60 rows {character, class,
  next, 0}) on character and class; X023's copy matches the class alone.
- **Export 7, can a member be promoted** (0x0028D628, through slot 0x0028C054): *new = the class;
  above class 71 -1; up to 31: level 10 (else -2) gives class + 32; 32-71: story flag 0x15F (else -3), the table's row
  for the character and class (none -1), level 20 (else -2) gives the row's next class.
- **Export 5, the promotion screen** (0x0028D748): export 7's new class (its answer not checked) to X033 export 5 for
  the gains, then X023's panel (face, name, class and new class, the five stats now and with the gains, X008 export
  10's arrows).
- **Unused**: 0x0028CA5C and 0x0028D298 (return 0), the next class (0x0028D6DC), the four-icon helpers' cursor,
  release and list (0x0028C1A8, 0x0028C32C, 0x0028C3FC), the count window (0x0028D040).

## The HQ bookcase, X025 (code, from the decomp, 30 Oct 2026; `decomp/s3/x025.c`)

All 9 of S3's X025 functions (0x06078000, file 0x1DA, 10,868 bytes; X023, X026, X027, X033 and X044 share the address)
are in `decomp/s3/x025.c`. The one export (slot 0, 0x06078058) is the HQ's bookcase: the advisor's records of the
force. The code is 0x0607800C-0x06078C24 (the first function sits between the slot and what the disassembler finds;
0x06078054, after its pool, is its exit); after it 198 source entries (0x06078C24) and two tables of portrait offsets.

- **The entries** (8 halfwords): +0 the portrait (a character's id, or 0x1000 | n for FACE_OFFS2's portrait n in file
  0xD1; 0x7FFF starts a section), +2 the condition (kind << 12 | argument), +4 the list's label (0x1000: the
  character's name, message 0x137; else message (0x4E6 + n) & 0xFFF), +6 the details' first value (0x535 + n), +8 the
  second (0x1000 | id: the name in message 0x425; else 0x5F0 + n), +10 the third (0x1000: the character's class; else
  0x64E + n), +12 the fourth (0x6AD + n), +14 the text (0x42B + n). Labels 0x426 (the sections), 0x427-0x42A (the
  details).
- **Which are shown**: with story flag 0x170 every entry; otherwise an entry repeating the last one's portrait is left
  out, and by the condition's kind: 1 the character (its id) joined (X002 export 21's force nibble), 2 a story flag
  set, 3 one clear, 5 joined and promoted twice (X002 export 37 above 1); 0, 4 and others always. Up to 16 sections
  start where the 0x7FFF rows stood (0x0607B6F4).
- **The screen**: the sections' window with a cursor (section x 28), the portrait (64 x 64, X008's loader with file
  0xD1 in place of FACE64M's 0xD2), the list (4 rows, arrows when more), the details and the text (its window's height
  and place fitted to the text, X003 export 30). Up and down move the cursor (the list scrolls), right or R jumps to
  the next section with entries, left or L to the previous one (from the first section, to the top), cancel (pad
  0x0700) closes.
- The HQ scenes load X025 for the bookcase only.

## The blacksmith, X027 (code, from the decomp, 30 Oct 2026; `decomp/s3/x027.c`)

All 55 of S3's X027 functions (0x06078000, file 0x1DC, 24,948 bytes; X023, X025, X026, X033 and X044 share the
address) are in `decomp/s3/x027.c`. The rooms with a blacksmith load it in X023's place and call its one export (slot
0, 0x0607B608) with the first of its messages (X1BEERIN: 0x983). 42 of the 55 are X023's code at X027's addresses
(generated from `x023.c` by scratch make_x027.py, as X024's): X008's four-icon helpers, the item picker with copies of
X023's 41 shop lists (0x0607C454 on) and its deals list, the member list and its panels, the windows, the slot picker,
the icon list, the question, the next class, the promotion panel and the two table lookups, most of them unused here.
The 13 after them (0x0607B548-0x0607C454) are X027's own.

- **Messages** (msg the first): msg + 0-11 are labels (X023's nine, then +9 "can't be forged", +10 "material", +11
  "temper item", unused), msg + 12 + n the lines: +0 greeting, +1 and +2 nothing chosen, +3 not a material, +5 a rare
  material (+25 instead for items 101 and 102 after story flag 0x3DF: "used to strengthen equipment"), +13 whose
  equipment, +6 nobody chosen, +12 nothing to make for that member from it, +7 the price (a question), +8 refused, +9
  gold short, +10 and +11 paid; +14 not ready; +15 or +16 the order ready, +17 every bag full, +18 that member's bag
  full, +19 can't equip it (hand it over anyway?), +20 nobody took it, +21 who else, +22 handed over, +23 put it on
  now?, +24 goodbye. +4, +26 and +27 aren't said: with +25 and the last two labels they are a cut "tempering"
  (combining a material with a piece of equipment; the new order's kind 3 goes to 0x0607C3F8, which returns 0, and the
  material lookup never answers 3).
- **The order** is the weapon's id in story flag bytes 0x600 (high) and 0x610 (low), 0 none. With an order, flag 0x210
  set means not ready (+14), clear the delivery. Ordering sets flags 0x210 and 0x310; X002's scene change (0x0602D088)
  clears 0x200-0x2FF on every scene change and 0x300-0x37F in a new area, so the weapon is ready once the party has
  left the room: +15 ("ready") in the same area, +16 ("holding it for you") after another area.
- **Ordering** (0x0607BA9C): a member with items, one of its six slots (hands and bag); the item looked up in the
  materials table (0x0607D830: 58 rows of 40 bytes: +0 the material, +2 a weapon type (0x81 any), 8 {weapon, weight}
  from +4 (0 ends), +36 the price, u32; -1 ends). Material 101 has 25 types, three weapons each (4,000-15,000 gold;
  type 0x50 one, 252, for 400), 102 one row for any type (the accessories 68-73, 80 and 81, for 1,500), 103 seven
  types with one weapon each, 286 25 types with one each. Then the member to forge for, the weapon chosen (below;
  none, or a weapon for character 31: +12 and another member), the price asked; paid, the material is taken (from
  the hands: the slot emptied and the stats recomputed; from the bag: X002 export 46), the gold, and the order kept.
  Any answer of the new order but 0 sets the two flags, so a forge cancelled after the material was picked sets them
  too, with no order kept (no effect: they are read only with an order, and a scene change clears them).
- **The table as data** (13 Nov 2026): `tools/data/blacksmith.py` writes it as `blacksmith_materials.csv` (DATA_TABLES.md
  §9h). The same bytes sit three times in S3 and the PD (X027 0x0607D830 and TABLE_D968 0x0607CEE4, X023 0x0607D968; the
  forge reads the first) and in the files carrying S1's (31 rows) and S2's (33 rows) forge, which are in their scenes and
  X023; S1's has no Silver Beak row. The second table, TABLE_E2A0, is empty everywhere. The chances are the rows' weights
  over their sum before the equip test; the only code rules besides the table are the type match, the promotion retry
  and character 31.
- **The weapon** (0x0607BC98): the first of the material's rows whose type is 0x81 or the kind (item row +2) of the
  member's weapon or accessory worn; else the first whose type is one of the member's 8 weapon types (record
  +0x5A-0x61; with debug flag 0x128 each test waits 30 frames). Of that row's weapons those the member may equip (X002
  export 42 = 0); when there are none and the class is at most 72, once more with those it could equip after a
  promotion (-5, -6) too. One of them at random by weight (1ST 0x060137BC over the weights' sum); the row's price. No
  row or no weapon: 0 ("CAN NOT 2").
- **The delivery** (0x0607B80C): when some member's last bag slot is free (else +17), the member list (mode 0, the
  order's item): a full bag +18; a member who can't equip it, even with the class + 32 tried, is asked +19 (no: +21
  and the list again); handed over (X002 export 43), the items panel, +22, then put on now? (+23, as X023's: not over
  a cursed piece or one that can't be taken off; a cursed weapon's line 0x8BD with sound 0x104), the order cleared,
  +24.
- **Unused**: the tempering above, 0x0607C1B4 (returns the halfword at 0x0607E16C), the debug lines ("kajiya_bkup",
  "Now EQ Ok", "MAKE" and others, debug mode only), and 19 of the X023 functions, which nothing here calls (the
  four-icon helpers and the icon mark, the item picker with its price tags, lists and deals list, the line setter, the
  item and count windows, the icons' release, the sign, the next class and the promotion panel), besides the class
  panel (mode 6, which no call passes). One of them, X008's four-icon cursor (0x0605A1F0; X023 0x06078AB0, X024
  0x0028C32C, X027 0x06078A98), after a move sets the icon under the cursor back to rest three times instead of the
  other three: its loop indexes the records by the cursor, not the counter (`BUGS_AND_FIXES.md`).

- **The Blacksmith mod, phase 1** (4 Dec 2026, branch blacksmith-mod; switch `BLACKSMITH`, catalog `blacksmith`). X027 `x027_blacksmith` (0x0607B608) with the
  switch: an order waiting is delivered or "not ready" as before; the delivery handed over (or no order) goes on to `x027_bs_talk` (HELPER 0x060791F8):
  the greeting (+0), then X021's icon menu (`x027_bs_menu`, HELPER 0x06078A9C: the record at 0x0607E3C0 as `x023_menu` makes it, X021 exports 17 + 16, the
  shop's four icons) until something is ordered or it is closed (+2). The four icons keep the shop's places: up Give = Craft (`x027_new_order`, the old
  flow; its greeting skipped, a cancelled member list returns -2 = back to the menu: `BS_IN` 0x0607E4D4), left Take = Reforge, down Special Deal = Request,
  right Repair = Temper (not built: its two images in 0x060BE000 blanked after the decompress and its label word 0x22, which `x021_enabled` never lets the
  cursor reach). **The menu images are already in X027**: the 1,960 bytes at X027 + 0xC (0x0607800C) equal X023's at 0x06078024 byte for byte (so the shop's
  `s1st_decompress(image, 0x060BE000)` works unchanged); X021, X024, X026, X011 hold the same first 35 bytes. **Labels**: the project's shared lines
  (`data/text/shared_lines.csv` bs_craft / bs_reforge / bs_temper / bs_request, switch BLACKSMITH) at the weapon-type names 0x81D-0x820 (types 2-5, "?" in every
  bank: no item has them). **Reforge** (`BS_REFORGE` 0x0607E4D0): `x027_bs_crafted` (HELPER 0x0607891C) is the reverse lookup of MATERIALS (each of the 113
  craftable items is in exactly one row: the row's key = the material); the slot picker's mode 4 calls `x027_usable`, which with BS_REFORGE 1 answers 2 for a
  crafted item (0 when cursed or locked in the hands) and `x027_material` the same, so only crafted items are chosen; `x027_forge` takes the material
  `x027_bs_crafted(item)`, sets BS_REFORGE 2 (x027_material is then the plain table lookup again, which `x027_choose` calls first), asks `x027_choose(material)`
  for the weapon and its price (the row's crafting price) and adds PRICE(material) / 4 (item row +0, u16: Large Mithril 2,000 -> 500). **Request**
  (`x027_bs_request`, HELPER 0x0607900C): the member (+13, `x027_member_pick` mode 4), the list = every weapon of every MATERIALS row with `x002_can_equip(who,
  w) == 0` (Single Weapon included), each at PRICE(w) + PRICE(its row's material) / 2 in `BS_LIST` 0x0607E880 / `BS_PRICE` 0x0607E980 (s16 / u16, the
  dead picker's DEALS area), shown by `x027_bs_pick` (HELPER 0x06078D00: a 300 x 80 window at (160, 0xB4) of five rows, name 0x51C + id, the price as
  `x003_number(.., 6, win, 214, y)`, the item's description in a window above, arrows when more rows are above or below; up / down move, confirm picks,
  cancel goes back to the member); the price asked as the forge's (+7), the gold taken (+9 when short), the order kept (`x027_order_save`) and handed over
  at once by `x027_deliver` (flag 0x310 set first: line +15). **Room**: the dead picker's functions (`x027_pick`, `x027_icons4_*`, `x027_icon_mark`,
  `x027_icons_row`, `x027_price_digits`, `x027_deals_list`, `x027_list`) are stubs under the switch (nothing in X027 calls them) and the helpers are cut from
  their slots; the module's unused data zone holds the variables (0x0607E3C0 menu record, 0x0607E4D0 / 4D4 flags, the lists). Not built: Temper, Gamble, S1's
  and S2's blacksmith scenes (their own forge code in the scene files: X1MY_RM, X1MY_RM2, X1RINOIN; X1STIN, X1S_RM51), the Premium Disc. Tests:
  `emu/blacksmith_test.py` (sh2emu: the lookup for all 512 ids, mode 4's answers) and `emu/blacksmith_play.py` (real play).
- **Blacksmith Temper** (4-5 Dec 2026, branch blacksmith-temper; switch `BLACKSMITH`; the owner's round 88 BS5 shortcut). *The rank:* a weapon's
  attack rank is its item row's +8 (per kind); X002 `x002_recompute` adds `0x0602D39C[4 x rank + weapon skill level]` (5 rows by attack rank 0-4, 4
  columns by level 0-3; the same bytes on all four discs: S3 0x0602D39C, PD 0x0602D44C, S2 0x0602CD00, S1 0x0602B1F8, rows {0,0,0,0} {0,3,6,9}
  {0,4,7,11} {0,5,9,15} {0,8,15,30}). No item has rank 4 (the weapon-rank text's "S"): its row becomes {0, 6, 12, 21} (`DATA_AT(0x0602D3AC)`).
  *The mark:* `decomp/include/blacksmith.h` `BS_TEMPER_MARK` = item word bit 12 (0x1000). Item word bits: 0-8 kind, 12 Temper, 13 a monster's
  carried item (X012 deploy and AI), 14 broken. Audit of every item-word reader (engine C, scenes, bprep, bskip): none reads bit 12; every kind
  lookup masks 0x1FF (inline or through `x002_item_row`, `x002_count`, deals / depot, `x002_can_equip`, `x002_equip_slot`, the message argument);
  whole-word copies keep it (equip swap, bag compaction, give / trade X007 / X008, battle prep, crack / repair in X002, saves, carry-over;
  tools/save_unified.py keeps the high bits). Rebuilt from the kind (mark lost): the HQ depot (counts per kind: X026 deposit and old-weapon store,
  bprep, the curse-lift with no room, S1 X1RINJIN; the reason the deposit refuses broken items), the deals (selling), X008's give preview
  (`x008_item_info` gets the kind). Raw-word compares a mark breaks: X014 / X044 `x014_metal` (`== 0xFC` silver, `== 0xFD` gold; 0xFC is sold in
  S3's later shops: they mask 0x1FF with the switch); X023's repair rewrote the word as the bare kind (with the switch only bit 14 is cleared);
  the 0x100 / 0x12A key-weapon guards (X007, X008, X023, X026) and X014's weapon-pose table (only item 0 rows) are not reached by a tempered word.
  `x002_recompute` with the switch: rank = row +8 + (worn word >> 12 & 1). *Temper (X027):* the menu's right icon (Repair's images, label 0x81F);
  `x027_bs_temper` (HELPER 0x060792A8): member (`x027_member_pick` 4), slot picker mode 4 with `BS_REFORGE` 3 (`x027_usable` -> `x027_bs_temperable`,
  HELPER 0x06078BA8: a weapon, type 10-99, that one of X027's copy of X023's 40 shop lists (0x0607CC94; 102 ids: lists 1-7 31 C/B weapons, lists 8-13
  71 A/B ones) holds, attack rank 1-3, not broken, not tempered); `x027_bs_temper_pay` (HELPER 0x06079550, packed elsewhere): PRICE x 3 / 4, the
  word | 0x1000 where it is, recompute; no order, no story flag. Lines: the original's cut tempering lines, in every smith bank at +12+28 ("not
  suitable for tempering"), +30 ("To strengthen the {item} will cost you {n} gold coins"), +32 ("There we go, all done"), one line earlier in the
  Beer smith's banks (X1BEERIN 0x983, X1GLRM01 0x984: `BS_TL`), then +24. "Until refined" = Reforge, which hands over a new word. *X017:*
  `x017_worn_view` / `x017_items_view` draw a tempered name in X003 colour 4 (green, (32,184,24)); `x017_item_marks` decompresses spell 0x0D's
  (Confuse) icon from ITEM_CG.DAT (0x002D0000 + SPELL_ICONS[0x0D] + 0x12A48; the item icons' palette) to 0x060BE6C0 and lays its top-left 8 x 8's
  drawn pixels over the icon's top left (top right where the status page's "E" mark is). (Round 93: the green name is gone and the sparkle is drawn
  by 1ST's shared `s1st_bs_sparkle` on every screen; see "Blacksmith Temper, round 93" at the end.) Tests: `emu/blacksmith_temper_test.py` (sh2emu: the
  row, the 512 ids x 3 marks, 408 recomputes), `emu/blacksmith_play.py --case temper,status,reforge_temper` (real play).

## The extra deployment, X019 (code, from the decomp, 31 Oct 2026; `decomp/s3/x019.c`)

All 9 of S3's X019 functions (0x060A0000, file 0x1D5, 19,872 bytes) are in `decomp/s3/x019.c`; the code is
0x060A0034-0x060A0EB0, and the rest is the monster records (slot 0's word, 0x060A0EB0: 76-byte rows by monster id,
which X012 export 70 copies into a unit's record from +16). X012 loads it at a battle's start and, for each placement
table 1-4, calls export 1 and export 2 after its own deployment (X012 0x06074BF8), with the next monster unit
(0x0607FF30). It is not "special effects" (MODULES.md had it so until 31 Oct 2026).

- **The tables**: the battle file's slot 3 word points at the list of placement tables (0x060A0618; with story flag
  0x244 the first existing table is swapped for table 5). A table is a count, then 52-byte rows: +10 the monster
  (0xB7 "Ally Dragon", 0xBC "Monster", -1 a member's place), +12 x (-1 none), +14 y, +23 bits 0-6 a kind (4: an
  extra spot used only in battle 108), +26 the facing (top 3 bits, to +0x80 as << 13).
- **Export 1, the "Ally Dragon" spots**: room = 12 - Julian's active members (group 3, not in reserve; X002 export 20
  mode 5); each spot takes the next stored ally (flag byte 0xE80 + 8 n) while n < room, the unit being the first of
  0x80-0xBB holding monster 0xB7 on the field (the ones X012 just deployed). A kind-4 spot: in battle 108 with room
  above 1 the next ally, with no room the first (0xE80), else a plain 0xB7. No ally, or its cell taken by another
  unit (X012 export 73): a plain 0xB7, kept off the field (+0x98, +0x99, HP 0); the others join the table (+0x98 k,
  +0x99 1, +15 the order from 0x80). Placed units: the hand items' +6 and +7 taken off +20 and +21 (not below 0),
  the carried items marked (bit 13), current stats from the maximums (HP at least 1), the status bytes cleared (X012
  71), stats recomputed (X002 36), the AI byte 3 = 0xFF (X012 72).
- **Export 2, the "Monster" spots**: the same with Medion's force (characters 20-39 in group 2: room = 12 - their
  number), monster 0xBC, the stored monsters in flag bytes 0x180 + 8 n, and battle 108's kind-4 spots only with room
  above 3. In the battle-81 test save (state 9) group 2 holds 19 of those 20, so room is 0 there and every spot
  would stay a plain, hidden 0xBC.
- **Battle 98** (export 1, first): the members' places (monster -1) after the force's own (X002 export 20 mode 1)
  get the next stored allies (0xE80 + 8 n) as new units from 0x0607FF30 on free cells while 12 - the force size
  lasts, then hidden plain 0xB7 units up to six in all (units at most 0xBB).
- **Debug** (story flag 0x11E): the room, "D01"-"D04" (no ally, no room, its cell taken, no record), "ERR HAICHI"
  (no table) and "ERR CHRNO" (no record), the monster's id and the hidden unit, on 1ST's text layer.

## The equip screen, X035 (code, from the decomp, 31 Oct 2026; `decomp/s3/x035.c`)

All 11 of S3's X035 functions (0x06088000, file 0x1E0, 14,980 bytes; X014, X017, X018 and X032 share the address)
are in `decomp/s3/x035.c`; the code is 0x06088030-0x06088B48, then the icon images. X008's item menu (0x060586B0)
loads it over X017 for "equip" and calls its four exports.

- **Export 0, the equip menu** (window, member): X021's icon menu (exports 17 and 16) with X035's eight icons (ids
  48-55) and labels 0x5A-0x5D; 0 the weapon, 2 the accessory, odd: use the worn one, -1 cancelled. While an icon is
  highlighted the panel shows the member without a change.
- **The panel** (0x06088558, X021 export 9's callback): name, class, level, ATK, DEF, AGL, LCK and MOV (labels
  0x9D-0xA2), the worn slot's item with a weapon's range (0xBC, its row +5 nibbles, 0xBD between when they differ).
  For a carried item: the worn piece can't come off (row +3 bit 3) 0x64, the wrong slot 0x63, X002 export 42's no
  0x5F or "not yet" (-5, -6) 0x65; else the item's name and range and the five stats with it put on (the record
  changed, X002 export 36, X008 export 9's arrows, the record put back).
- **Export 1, the item for a worn slot**: X021's item picker with the panel; a cursed worn piece buzzes (0x202) and
  ends the pick; the "nothing" entry (0xFF) is taken as is; an item for the other slot or one the member can't equip
  buzzes and asks again.
- **Exports 2 and 3, the "nothing" entry**: export 3 puts 0xFF in the last carried slot when it is free and the worn
  piece can come off (X008 calls it "unequip"), so the picker offers taking the piece off; export 2 clears it.
- **Unused**: X008's two icon helpers (0x06088030, 0x06088118) and an older item icon menu (0x06088294: the worn
  items for slots 0 and 2, the carried ones for 1 and 3, debug lines "aaaaa" to "fffff").

## The boot module, X001 (code, from the decomp, 31 Oct 2026; `decomp/s3/x001.c`)

Both of S3's X001 functions (0x060F6000, file 0x1C4, 1,768 bytes) are in `decomp/s3/x001.c`. 1ST runs export 0
(0x060F605C) at boot: after 1ST 0x060146F4 it loops on 1ST 0x06009D0C(3, 0) and X002's main loop (export 0) with 1,
which never comes back in play. The rest is for the developers: when the main loop returns, X001 sets the debug byte
(0x06023A1E) and 0x06023AC2 and goes by the button held (exactly that button):

- **R (0x80)**: X039 (file 0x1E1) loaded to 0x060C0100 with 0x060FFCC1 = 0x90; nothing runs it here.
- **Z (0x10)**: the frame callbacks cleared, the text graphics (file 0x2CB to 0x002E0000, X003 export 1) and the
  battle's modules X002, X003, X007 and X011 loaded, a fade in.
- **C (0x200)**: file 0x2CA's text graphics, X007, then the sprite viewer (0x060F64B4, never returns): the map and
  object systems reset, the sprite sheets of file 0x499 (at 0x00210000) registered, the first 32 codes below 0x400
  that have a sheet made objects (code | 0x1000) in an 8 x 4 grid with animation 1 and a random start frame (a code
  that fails: its number on the debug layer), a camera object following the first; Y gives every one animation 1, Z
  animation 2.
- **X (0x40)**: "X : Face" and "Y : Switch" on the debug layer until X (X022 loaded, its entry 0x060704F8 run) or Y
  (X026 and file 0xE5 at 0x002D0000 loaded, the party screen run).
- **A (0x400), a debug new game**: X033 export 6 (the earlier scenarios' members), characters 32, 40 and 31 join with
  friendships (31 with 32, 40 and 31 by 20, 32 with 40 and 31 by 20, 40 with 31 by 30), flag bytes 0x180, 0x188,
  0x190, 0x198 = monsters 54, 109, 45, 59 (X019's stored "Monster" allies), stored ally slots 0-7 (X002 export 80) =
  0x87-0x8B, 0x87-0x89, scene 0xA6 entry 1, 0x060214D0 = 1 (the sound test and options' debug lines), then X002's
  main loop with 0. **Start (0x800)** prints 0xCB, 0xFF, 0x17D and " BLOCKS" on the debug layer first, then the same.
- Then, **B (0x100)** held or *(*0x06004F10 + 16) & 15 == 1: X046's combat-scene test (export 0) with the text bank
  0x2E3 (at 0x00200000), the text graphics, X039, X011, X014, X046 (0x06040000) and X015 loaded.

## The battle map's overview, X016 (code, from the decomp, 31 Oct 2026; `decomp/s3/x016.c`)

All 11 of S3's X016 functions (0x06088000, file 0x1D2, 3,500 bytes; X014, X017, X018, X032 and X035 share the
address) are in `decomp/s3/x016.c`. X007's map menu (0x060594CC) loads it for its third choice and calls export 0
(0x0608800C): the battlefield from above, four pixels a tile, until A, B or C is held (0; -1 when it can't open: no
attribute map, window, sprite command or room in VDP1 memory). It was "not yet identified" until 31 Oct 2026; no
save state holds it.

- **The bounds**: the map header's word +92 (X006 export 10) points at the camera's bounds (+8 x min, +10 z min, +12
  x max, +14 z max); the overview takes them / 8 (a tile of 32 units is 4 pixels), rounded out to multiples of 8, z
  flipped (0x800 - z): the map's corner and size (0x06088DAC). The window (X003 export 2 at (0xA0, 120)) is the map's
  width by at most 192 rows. Battle 81's ship: 128 x 216 from (48, 32), so it scrolls 24 rows.
- **The image** (0x060890E4, a byte a pixel): built from the tile-attribute map (X006 export 8, 0x002CE200: 64 x 64
  tile textures, 0xFF none, rows bottom up) four map rows a frame while the window zooms and turns in over 16 frames
  (window +16 the scale, 1/16 a frame; +20 the angle, -0x6800 to 0). Each tile's 4 x 4 pixels average four texels
  of their quarter of the texture (1ST 0x06013BEC; its size from X006 export 9), each component cut to its top 3
  bits (blue 2), as a palette index bbgggrrr; a dark colour that comes out 0 becomes 64. The palette (0x060990E4,
  256 RGB555) goes to colour RAM + 0x200.
- **VDP1 memory**: the image is laid out with a sprite handle (1ST 0x06013A80, 8-bit) and scrolls by moving the
  sprite command's texture address. If the free VDP1 memory (0x25C7D000 less 1ST 0x06013C0C, less 4 KB) is smaller
  than the image, only the rows that fit (at most the window's) are laid out, again from RAM every frame.
- **Scrolling**: the view starts centred on the point the camera looks at (0x06023AD0), clamped to the map; Up and
  Down move it 4 rows a frame within the map.
- **The markers**: X007 export 15's units (with HP, on the active front) each get a sprite command: an 8 x 4 sprite
  (a 4 x 4 dot) from a strip of 4 frames x 16 colours (0x060992E4, made from the pattern and colours at
  0x06088D78-0x06088DAB: colour by the unit's side, record +0x97, masked by the frame's shade FF, B6, 6D or 24, the
  edge darker), at the unit's tile (record +0x7C x, +0x7E y), blinking on the frame counter; one off the window is
  moved to y 9999. The set-up's first placement (0x06088B00) uses another y; 0x06088C38 replaces it before the first
  frame is shown.
- **The arrow**: a 32 x 32 window with X003's arrow (export 32) turned to the camera's heading (slAtan of where it
  looks from where it is) and placed where it looks. 0x06088604 is an empty function.

## The debug action editor, X048 (code, from the decomp, 31 Oct 2026; `decomp/s3/x048.c`)

All 5 of S3's X048 functions (0x06048D00, file 0x1E5, 1,772 bytes) are in `decomp/s3/x048.c`. With story flag 0x128
(debug) X013's action start (0x06080B5C) loads it before every action and calls export 0 (0x06048F94) with the action
(0x0605DC00) and the acting unit, on 1ST's debug text layer: "OFFENSE = " and the unit, then one row of fields under
" ACT  NO LV HIT KAI HAN  D1  D2  D3  D4" with a ^ under the chosen one.

- **The fields**: ACT the kind (0-4: "FIT", "MAG", "ITM", "EQI", "FAR"), NO the spell or item (0-101), LV (1-4), HIT
  a forced roll result (0-4: "NRML", "CRTC" a critical, "SUKA" a miss, "N--H" a counter, "S--H" a miss and a
  counter), KAI and HAN the special shown for the critical and for the counter (-1-0xBB, -1-0x82; both start
  at 0), D1-D4 the first four targets (-1-0x96; -1 past the count).
- **The pad**: Left and Right pick the field (wrapping over the ten), Up and Down change it by 1 (newly pressed), by 10
  with X held, wrapping at the ends. A, C or Start writes it all back: the targets up to the first -1 and their count,
  X013's debug overrides on (0x06087F40 = 1) with the roll result at 0x06087F41 and the specials at 0x06087F44 and
  0x06087F46 (X013 0x06083AAC, 0x06082DDC read them); kind 3 becomes an attack with 0x06087F48 set (as if from beyond
  1, the far-attack scene). B leaves the action as it was. X048 reaches those words through X013's literal at
  0x06080090 (0x06087EA0) plus 0xA0-0xA8.
- The number formatter (0x06048D0C) handles 1-12 digits; with 0 digits it would return from one place past the first
  non-space (no caller asks for that).

## The combat voices, X045 (code, from the decomp, 31 Oct 2026; `decomp/s3/x045.c`)

All 8 of S3's X045 functions (0x060A0000, file 0x1E3, 5,848 bytes) are in `decomp/s3/x045.c`. X014 loads it when
Voice is on (game state +0xFA) and, before a combat scene plays, asks export 0 (an action) or export 1 (a special)
for the acting unit's clip: two numbers (-1 and 0: none) it keeps at 0x0609D11C and 0x0609D120 for its voice player.
MODULES.md had it as a "model helper" until 31 Oct 2026.

- **Who**: a unit is looked up by its id when its combat model (X014 export 73) is below 0x2000, else by the model;
  monsters 0x70, 0x80, 0xA7 and 0x9C (record +0x78) by 0x2000 + that id. Characters 14 and 38 always take a random
  clip of their own (each number drawn on its own), 58 for attacks; models 0x203F (HP above half or not), 0x2090
  (monster 0x90 or not) and 0x208D-0x208F (X014's side pose: 7, 0 or 20, other) have small tables of their own.
- **Export 0, actions** (unit, action: 0 an attack, else the spell or item; the animation): 321 rows {id, action,
  clip} (0x060A0660). Actions 0x3DD-0x3E5 in a row are kinds: 0x3E5 any action, 0x3DE-0x3E4 by the animation (0x80,
  0x90, 0xA0, 0xF0 and pairs of them), 0x3DD actions 225-249; a row with bit 14 counts only when X013 has flagged a
  far or boss scene (X014's flag byte, *0x06088510).
- **Export 1, specials** (unit, special, a value X014 keeps at 0x0609D0B6): 206 rows {id, kind, value + 1 or 99,
  clip} (0x060A1068); kind 99 any special, 0xC1 specials 38-41, 52-55 and 62-65, 0xBE, 0xBF, 0xC0 a spell whose
  row +1 is 0, 1 or 2 (0xC0 also special 20), else that special.
- Models 0x208D and 0x208F outside poses 7, 0 and 20 get the second number from the next clip's row (BUGS_AND_FIXES).

## The combat-scene model viewer, X044 (code, from the decomp, 1 Nov 2026; `decomp/s3/x044.c`)

All 148 of S3's X044 functions (0x06078000, file 0x1E2, 27,928 bytes; X023, X025, X026, X027 and X033 share the
address) are in `decomp/s3/x044.c`. It is a developers' tool: in S3 only X046's combat-scene test (X001's B start)
loads it, calling export 0 (a unit's model preloaded) and export 1, the viewer ("kanshou start" / "kanshou end" on
the debug layer). MODULES.md had it as the equip screen's 3D model until 1 Nov 2026; the PD puts its Character Viewer
at the same address.

- **Mostly X014's model code**: 126 functions are copies of X014's at other addresses, with X044's own variables
  (model slots, parts, items, colour ramps, packs, animation events, effects, auras); one, the gouraud numbering
  (0x0607A0F0), stops at 0x1FF tables instead of 0x200. 8 are near-copies: the model step (scale 4 / 3.6 / 4 instead of
  1 / 0.9 / 1, no half sizes, of X014's per-model details only unit 38's metal, no shadow, the model file in one DMA),
  the model load (no second side), the animation start and seek (no speed set from +0x60), the part seek (spans not
  kept at 1 or more), the metal (gold for item 0xFC and silver for 0xFD, X014 the other way round; no debug number),
  the animation load (the pack by the unit, +0x44, not by the model / 16) and the model animation (the hold counted
  down by the clock's step, no sound at the end). 30 of the copies are called by nothing in X044 and named in no table
  (X014's exports came along), nor are the helpers only they call.
- **Its own 14**: the two exports; the viewer and its frame task (the view's turns stepped by their speeds, the
  camera aimed at the model's point 9 from 400 behind, the model lit by a light that turns with the frame count, then
  drawn, animated, stepped); a render without X014's aura, shadow, dust and ribbons; the picker; grey colour ramps;
  an animation fallback chooser nothing calls (64 -> 80, 0x90 -> 0x80, 0xA0 -> 0x90, 0xF1-0xF9 -> 0xF0, ...); the metal
  callback without debug numbers; a list counter that does nothing with its count; and X014's beam start as a stub
  that returns 0.
- **The viewer's pad**: B leaves; C resets the view; Up and Down move the camera in and out by 10; Left and Right
  spin faster either way (at most 0x1000), A stops the spin; X and Z step to the previous and next animation that has
  an id (Y plays the same again); holding X, Y or Z on animation 64 or 80 sets the model's +0x100. With the debug byte
  (0x06023A1E), Start opens the picker and the second pad's Start toggles 1ST 0x06009D0C(3, 5 / 0).
- **The picker**: 11 pages (0x0607ECAC; lengths 0x0607ECD8: 35, 30, 32, 34, 26, 3, 64, 11, 1, 12, 3, 251 entries)
  of unit ids, a monster model as 0x2000 + its id; names are message 0x13A + id for a character, id - 0x19B8 for a
  monster model. Up and Down step through all the entries, Left / L and Right / R move a page; A or C held shows the
  entry: a monster model as unit 0x80 (the shown unit's record +0x78 gets the entry's number), a character with its
  model and weapon pose. B or Start closes it.

## The combat-scene test, X046 (code, from the decomp, 1 Nov 2026; `decomp/s3/x046.c`)

All 45 of S3's X046 functions (0x06040000, file 0x1E4, 36,012 bytes) are in `decomp/s3/x046.c`; the code ends at
0x060432A8, the rest is the test's data (names, the character records it reads weapons from, 123 bytes each at
0x060434D0, and a copy of X002's scene table, 16-byte rows at 0x060479A0). The developers' combat test: X001 runs
export 0 with B held at boot, and X014's debug viewer calls the others.

- **Export 0** (never returns): characters 20, 21, 30 and 34 are put in the force on the near side with their first
  weapon kind's item, monsters 0x80 and 0x81 on the far side as monsters 87 and 28; story flag 0x120 set. Then for
  ever: while B is held, X044 shows unit 20's model (X044 and the text file 0x301 loaded on the first pass); else
  the scene is set up (the debug byte on, X014's backdrop for the map at GS +0x1A, 15 at first, the units' HP, Voice
  off when Up is held) and X014's combat scene runs between the two units at 0x060432A8 (Medion and the Assassin at
  first). In debug mode the scene stops in X014's debug viewer.
- **X014's debug viewer** opens X046's windows on a button held alone: B the model test (export 1), C the action test
  (export 2), A the effect test (export 3). Its frame task draws export 6's marker at the camera's target, and when
  0x0609D15E is set (and pad 2's Start isn't held) runs export 5 (X014's view turned, zoomed and its mode set on pad
  2, shown on the debug layer) or export 4 (the camera flown on pad 2 at a speed growing with its distance).
- **Export 1, the model test**: window A (a character's model by number, unit x 16 + variant, skipping those with no
  entry in their pack; a monster model, skipping those with no file, Start for 0x91; an animation; a speed) and
  window B (an attribute set, a light, a fade, +0x116), Y between them; X switches the side, Z frees the side's model,
  A or C loads the model or monster (A with the weapon pose and no weapon, C with pose 1 and the weapon kind number % 4)
  or plays the animation (A held sets the model's +0x101, C +0x100).
- **Export 2, the action test**: each side's action (attack 0x30, attack 2 0x60, counter 0x70, magic 0x40, item
  0x50, the criticals 0x80 / 0x90 / 0xA0, the weapon breaking 0xF0; each kept to one the model has), the damage taken and dealt, and the special; X or C
  fills a row from the others (the special for an action from the unit's character record, the action for a
  special). A (or C) runs the scene: X014's animations, flags and special set, the near unit's voice clip from X045,
  the special's effect loaded and a command list put on X014's stream at 0x060C8000 (halfwords: {1}, {27, taken,
  dealt, special}, for the far unit {36, unit} {34, damage} {30, message 0x8BE} or a miss {30, 0x8D0 or 0x8CF by X014's
  miss kind}, {38, 69} {30, 0x8A9} for damage 3, both units marked and {9, 100, 10} for damage 2, {53 / 55, unit, 10}
  with Z held, the near unit's damage likewise, {32}, {-1}). B leaves with {1} {32} {-1} only.
- **Export 3, the effect test**: effect number (of X014's 74) and level, the place (animation 48, 64 or 96), the
  terrain (X014's debug level), the stage (map, backdrop, scenery and floors loaded) and floors A and B; A or C on the
  first two rows fires the effect (X014's effect id number | level << 8, the voice clip, the command list {1, 22,
  -1}) and leaves; a running effect is ended (flag 0x123 cleared) when the window opens again.

## The program, 1ST: its game code (code, from the decomp, 2 Nov 2026; `decomp/s3/1st.c`)

1ST (0x06004000, file 2, 124,272 bytes) is SGL (0x06004000-0x0601015F, its assembly at 0x060153D8-0x06016F6B and
0x060170F0-0x06017277, the real-time gouraud library at 0x06013224-0x060137BB), the game's code, a sound-driver
library (0x06017338-0x060192CB: self-contained, compiled like CDC and GFS, touching only SGL, its own variables at
0x060239BC-0x060239E0 and 0x06029D84), CDC ("CDC Version 1.22") and GFS ("GFS_SGL Version 2.14"), the compiler's
helpers and ZSYS. The 152 game functions are in `decomp/s3/1st.c`. (Corrected 19 Nov 2026: this said the
libraries stay binary; they followed on 9-11 Nov 2026: the sound library `1st_sound.c` (next section), SGL
`1st_sgl1.c`-`1st_sgl5.c`, CD and file system `1st_cd.c`, `1st_fs1.c`-`1st_fs5.c`, the system library `1st_sys.c`;
a few hand-written pieces stay the original's bytes, each named at its `KEEP`.)

- **Boot** (0x0601019C): the BSS cleared (0x06022570-0x06029E30), the hardware set up (interrupts 67, 77, 69, the
  exception screens: address error, DMA, general and slot illegal instruction, matrix), the CD loader (GFS, 9 open
  files, retried until it works; error -23 back to the BIOS), the resident modules queued, the sound started, X002
  reset and X001 run.
- **Jobs**: 20 records at 0x06024340 {function, state (-1 running, 0 paused), level/priority}, sorted by level, run
  by the frame interrupt (level 0x100: in sync with the frame wait); "Intjob over" when full.
- **The frame interrupt and wait** (0x06010EDC, 0x060111C0): the pad (SGL's peripheral record; soft reset on
  A+B+C+Start), the jobs, the transfer queue (20 transfers, 0x060238CC-0x060239BB) flushed; the wait's debug frame
  step (X+Y+Z), the load display and pad edges.
- **The CD loader** (0x06011B54-0x06012730): 16 read records at 0x06024400 (32 bytes: file id, to, byte offset,
  bytes, callback, its argument, state 2 to open / 1 reading), 8 load slots at 0x060237E4 (file id, sectors left,
  GFS handle). The queue (0x06012238) reuses a file's slot or takes the next free one (its old file closed, the file
  opened, the CD error screen after 1,000 tries); more than 0xFFFFF bytes reads the whole file. The frame job
  (0x06011CA0) serves GFS, finishes a read (callback, sectors off, the next record) and starts the next (999 tries,
  "Cannot OPEN"); the CD error screen after 300 frames. The waits poll frames unless the screen is faded out
  (0x06021971 = 0xFF).
- **Sound requests** (0x060128E8, 0x0601293C): music ids to an 8-entry queue (dropped when playing), jingles and
  effects to another; the pump (MUSIC_AUDIT.md; the song data's gates, loops and tempo map measured on the driver:
  AUDIO_EDITOR.md) handles one entry per frame, the effects first; a group's TON and
  SEQ load with callbacks that start the song. 0xF4 / 0xF5 rewrite the SMPC setting's bit 0x200 (SETSMEM).
- **Decompression**: 0x06012FF8 a word LZ (16 flags a word; a command word: offset << 5 | count - 2; a flag word of
  0 = 16 literal words), 0x060130F0 a byte LZ with a 125-word ring dictionary and a gamma-coded run length; both
  hand-written assembly in the original (the C makes the same stores, by longs where the original does).
- **Textures** (0x06013814-0x06013C38): 640 handles over SGL's texture table (*0x06021924), a VDP1 VRAM map of
  0x70D blocks of 256 bytes from 0x25C0C300 (0x06028320, the owning handle), kinds per handle (kind 17 allocates
  from the top). **Gouraud tables** (0x06013C94-0x06013E7C): 279 tables of four colours at 0x06029140 (handles
  0xFF00 up), sent to 0x25C7F800 when changed.
- **Fades** (0x06013EB0-0x060142A8): the colour offset moved from the last target to a new one over n frames
  (999: keep a channel); scripts of {frames, r, g, b} rows with a repeat count; black and white mark 0x06021971.
- **Debug output** (0x060142E8-0x06014720): text, hex and decimal prints in debug mode, a stop point, vectors, the
  stack check (0x060F7000-0x060FF5FF marked with 0x19670704).
- **The DSP jobs** (0x060147BC-0x060152E8, the interrupt 0x060103EC): 32 jobs at 0x06029A00 (28 bytes) for three
  SCU DSP programs, WaveMania (17), TexMan (34) and TransMix (51), each with checked parameters ("Illegal ... Param")
  written to DSP data RAM and a loader program (4 words at program address 0xFC) that fetches the program; chains,
  periodic jobs (a frame task), a watchdog ("Lost DSP Int.") and the end interrupt, which needs every register kept
  (its C saves them around the body; `KEEPR0` keeps r0 through the overflow jump).
- **Glue**: "Unsupported Feature / Please report to Kodera" (SGL's hook), ZSYS's interrupt set.

## The program, 1ST: the sound library (code, from the decomp, 9 Nov 2026; `decomp/s3/1st_sound.c`)

The SH-2 side of the sound system, 0x06017338-0x060192CB: 46 functions compiled without optimisation (a frame pointer,
every value through the stack), the library linked whole: 26 are called on S3 (1ST's start-up and request pump, the
PCM voice library X039, the movie players X009/X049), 20 by no S3 file. It touches only SGL (two calls), the
compiler's memset/memcpy (0x06020EB4, 0x06020F08), its variables at 0x060239BC-0x060239E0 and 0x06029D84, and
sound RAM (0x25A00000), which it shares with the 68000 driver (SOUND.ENV, `MUSIC_AUDIT.md`).

- **The driver's header** (sound RAM): +0x400 the area table, +0x404 the command queue, +0x408 the area map (each an
  offset into sound RAM), +0x412/+0x414 a flag area's address in two halfwords (kept at 0x06029D84; 1ST's stereo
  setting writes its byte +3), +0x418 a result word (command 0x89), +0x4E0/+0x4E1 a byte pair (below). On S3 the
  queue is at 0x25A00700, the map at 0x25A00500.
- **Variables**: 0x060239BC busy (commands refused while set), 0x060239C0 the area table, 0x060239C4 the queue,
  0x060239C8 the map, 0x060239CC the queue + 0x80 (a state word per slot), 0x060239D0 + 0x90 (two words),
  0x060239D4 + 0x94 (six words), 0x060239D8 + 0xA0 and 0x060239DC + 0xB0 (word tables), 0x060239E0 the queue slot in
  use.
- **A command**: 7 slots of 16 bytes; the parameters from +2, then the command word at +0 (the command in its high
  byte), which the driver clears when it takes the command. Each command function: busy -> 1; busy set, a free slot
  found (0x060191F8: from the slot in use onward when that one is still taken, else from the first slot; none -> busy
  cleared, 1), the parameters and the word written, busy cleared, 0. Nothing waits for the driver except command 0x08
  (sent twice, each waited for: 0x06017338 spins until the slot's word is 0, or, when the driver's byte +0x4E1 has
  bit 7, writes 0x80 to +0x4E0) and 0x89 (+0x418 cleared, then read until the driver sets it).
- **Commands** (function, parameters as written at +2...): 0x01 song start 0x06017BA8 (slot, SEQ bank, song,
  priority); 0x02 stop 0x06017CA8 (slot); 0x03 hold 0x06017D34; 0x04 let go 0x06017DC0; 0x05 volume 0x06017E4C
  (slot, volume, fade); 0x07 0x06017F28 (slot, -, a 16-bit value high byte first); 0x08 0x060175F8 (a: the start-up,
  0); 0x09 0x06018000 (b << 3 | c, a << 5 | d, e, f); 0x0A, 0x0B, 0x13 (none); 0x0E 0x06018158 (a, b | c); 0x10
  (5 bytes: 0x06017A48 sends 0,0,0,1,0 and 0x06017AF8 1,0,0,0,0, the reset request 0xFF; 0x06018D78 sends five
  arguments into the slot in use with no busy check or slot search, then clears busy); 0x11 (a, b, c); 0x12, 0x14
  (a, b); 0x15 0x06018F94 (slot, -, v >> 8, v: as 0x07, but v is a byte, so +4 is always 0); 0x80 0x06018824
  (a << 5, b << 5: the start-up 7, 7); 0x81 0x060188F8 (two pan codes: 0, 0); 0x82 (a: 15); 0x83 (a: 0); 0x85
  0x06018270 (12 bytes, the last 0, from two parameter blocks: X039's voice clips, the movie players through 0x06018230, which
  clears the second block's byte 10 first); 0x86 0x06018424 (a); 0x87 0x060177E0 tone bank (bank, b: banks 0 and 1
  at the start-up, 2 when a group's TON is in); 0x88 (a, b << 5 | pan code); 0x89 (a; the result word); 0x8A
  0x060184E8 (7 bytes from a block, X039; 0x060184B0 clears its byte 10 first); 0x8B, 0x8C (a byte through a
  pointer). Unused on S3: 0x07, 0x09-0x0B, 0x0E, 0x11-0x15, 0x88, 0x89, 0x8B, 0x8C and 0x06018D78's 0x10.
- **Pan code** (0x06019190): -15..15 as 0..15 and 0x11..0x1F (bit 4 the left side).
- **Areas** (0x06019098, 0x0601755C): the map's 8-byte entries {kind << 28 | id << 24 | offset (20 bits), size word},
  ended by an entry whose top byte is 0xFF; 0x0601755C copies n bytes into the area (kind, id) and sets bit 31 of its
  size word (an area not in the map: the copy goes through an address never set). 1ST loads eight 4-byte settings
  from 0x060A8000 into areas (0,0-2), (1,0-3), (2,0).
- **Reads**: 0x060189C0 a slot's state word (its high byte as a word, its low byte; 1ST's jingle watch reads slot 1),
  0x06018A28 / 0x06018A64 the words at + 0xB0 / + 0xA0, 0x06018AC8 / 0x06018AF8 the words at + 0x90 / + 0x94.
- **The start-up** (0x06017380, from 1ST 0x0601252C with {driver 0x060A0000, 0x7E00 bytes, map 0x060A7E00, 0x200
  halfwords}): SGL system command 4 and a frame synch, the sound chip's common register 0x25B00400 = 0x200, 0xB000
  bytes of sound RAM cleared, the driver program copied to its start, the header's addresses taken, the map copied
  into the area the area table's third word names (n * 2 + 4 - (n * 2) % 4 bytes), SGL command 3 and a synch, 1,000
  reads of work RAM-L as a delay, busy cleared.

## X003's message expander writes long names past its buffer (code + whole-system lockstep, 10 Nov 2026)

X003 0x060398B4 (`x003_expand`) decodes a name (unit, class, item, spell, place...) into a 24-code stack buffer
before copying it to the text buffer. Five of S3's place names are longer: 0x217 "Northern Great Lighthouse" (25),
0x21C "River of a Thousand Miles" (25), 0x21E "Holy River Mountain Pass" (24), 0x279 "North Flagship Dragon Room"
(26) and 0x299 "Ark Hill Mountain Road 2" (24). With the end code they run 2-6 bytes past the buffer. In the
original that lands in the next local, a 16-byte name buffer that is rewritten before it's read, so it's harmless.
A C version with two separate arrays put the overflow elsewhere: entering scenes 143 (X1AHIRU2, Ark Hill Mountain
Road 2) and 111 (X1FNK6_J, the North Flagship Dragon Room) left flag 0x104 set and X003's window elements
misallocated, and the field never gave the player control back. The C now keeps the two buffers together. Anyone
changing name tables or the text system should keep this in mind: a place name of 32 codes or more would also run
past the name buffer, in the original too.

## The 68000 sound driver: survey (Ghidra 68000 + our table decoder, 10 Nov 2026)

- **Versions.** SOUND.ENV's first 0x7E00 bytes are byte-identical on S2, S3 and the PD, US and Japanese
  (`Ver-2.2.0 … Tue Jul 8 1997`); S1 (US and JP) has `Ver- 2.08`. Shining the Holy Ark ships its own file,
  SHASOUND.DRV (33,024 bytes, `Ver-2.10`). All are Sega's standard driver, so StHA's songs and tone banks play
  on SF3's driver.
- **StHA's music on SF3's driver, measured (stha1, 29 Nov 2026; `Work/runs/agents/2026-11-29_stha1.md`, renders
  Work/tmp/stha1).** A volume step is 0.375 dB. StHA plays its title at volume 120 (its disc in Beetle: -17.77 LUFS; our
  render with its driver and bank at 120: -17.78); `tools/music/stha.py` sets 100, so the as-built songs sit 7.7-8.4 LUFS
  below StHA, 7.4-7.5 dB of it the level. The rest is the sample conversion (8-bit at half or quarter rate): 0.3-1.0 LUFS
  but about 5 dB less in 3-6 kHz and a spectral centroid 7-43 % lower (the dullness). StHA's effect bank 0 and SF3's
  delay program differ only in 9 bytes of the file name (renders with either are bit-identical). Its driver 2.10 and
  SF3's 2.2.0 render the same four songs within 0.03 dB (0.2 dB in any band); 5,703 of about 6,546 instructions match
  (76 differing blocks, mostly 2.2.0 additions, not traced). SF3's sound RAM is fully allocated: bank 0 SOUND.TON 204
  KB (jingles, resident songs), bank 1 the effect voices 78 KB (battle effects use only it), bank 2 the loaded song 46
  KB. StHA's songs need a median 111 KB of full-quality samples (the title 242 KB): 6 of 36 fit bank 2 at 16-bit, 14 at
  8-bit full rate; 32 of 36 fit bank 0's area; StHA's whole 254 KB bank does not fit beside SF3's banks.
- **StHA's music levels and effect banks (stha2, 30 Nov 2026).** StHA's code is 1ST.BIN at 0x06004000; its sound library is the same Sega library as SF3's (0x06017A28 start song, 0x06017BC0 volume (slot, level, fade) = host command 0x05, 0x06018124 effect select = 0x81). The music pump (0x06015AE0) takes the level from a byte table, 0x0601F66C[id] (file 0x1B66C), into 0x06020660 and sends it with 0x06017BC0; the id map (0x0601F5A8, file 0x1B5A8) is groups (group n = MUSICnn.MDT) of (id, song) pairs, ended by -1, the whole map by -1 -1. The table holds 120 for all 53 ids (0-0x34), then three zeros and the effect slot bytes; a queued jingle (slot 1) is started at a fixed 120 (0x06015B94). So every StHA song plays at 120, as measured at the title in stha1. `tools/music/stha.py` reads the table and the map (a song it cannot find takes 120). The library's effect-select (0x06018124) has one call site, the start-up (0x060158CC: bank 0, 0); no song, scene or overlay (X*.BIN, M*.MDX searched for the literal) calls it again, so the second DSP program in each MDT header (0x540) is never used by StHA and need not be loaded.
- **Layout** (sound RAM 0 = the image's 0). 0x000-0x3FF: the 68000's vector table, with the initial stack 0xA000,
  reset 0x1000, bus and address errors 0x1A02 and 0x1A0C, every unused vector 0x1A26, and interrupt handlers at
  0x16DC, 0x16E0 and 0x1A1E (corrected the same day, next section: 0x100-0x3FF are vectors 64-255, not the host
  interface). 0x400-0xFFF: the host interface and work area; the SH-2 writes command blocks there
  (1ST's sound library: 0x25A00400-0x25A00418; the manual puts command block 1 at 0x700). 0x1000-0x6255: code,
  with its tables inline. 0x61C8 onwards: data, up to 0x7E00, where the sound-area map starts.
- **Code.** 4,278 instructions (about 14.2 KB), 56 kinds, all plain 68000: move 1,409, moveq, add, andi, rts, lea,
  bra, bsr, plus a few mulu, divu and muls. 188 entry points, 40 of them one-instruction `jmp` thunks in the command
  tables. About 1 KB is not reached by any of these yet: 0x26B8 (778 bytes) and 0x4732 (288 bytes), which come
  after an `rts` or `bra` and have no word or long pointing at them.
- **Dispatch.** Hand-written, through tables the analysis doesn't follow (`tools/drv68k/jumptables.py` decodes
  them for the next Ghidra pass; two passes reach the fixed point of 138 references):
  - the host commands: `jsr (0x1B06,PC,D7.w*4)`, 32 four-byte `jmp`/`bra` entries for commands 0x00-0x1F
    (0x00 an `rts`), and `jsr (0x1AC6,PC,…)`, 16 entries for 0x80-0x90 (the manual's list: 01H sequence start,
    02H stop, 03H pause, 04H pause off, 80H CD-DA level, …);
  - sequence events: `movea.w (0x2AC8,PC,D2.w*2),A0; jmp (A0)`, 128 absolute addresses for the status byte & 0x7F,
    and 8 more at 0x2A2A;
  - a relative table at 0x539C, 128 signed word offsets from the table for 0x80 + n;
  - small inline tables of `bra.b` or `bra.w` (stride 2 or 4) at 0x1596, 0x15FE, 0x2FC8 and 0x34F4.
- **Conventions.** Arguments and results travel in whatever registers each routine chose: D0, D7, A0, A1, A4 and
  A6 as the work-area base. Ghidra's drafts read `in_D0` and `in_A0`, so every routine needs its register interface
  written down before it can become C. Nothing outside the driver calls into it (the SH-2 only writes command
  blocks), so the driver can be rewritten as one closed program with ordinary C conventions and tested as a black
  box: the same commands and sound data, then the sound chip's register writes and the work area compared tick by
  tick.
- **Data tables** in the code range: 0x3C68 (a ramp), 0x42AA (squares n²), 0x44C2 (multiples of 0x20), and
  0x5A6A, 0x58F8 and 0x5EFE-0x61C8 (byte tables read through `move.b (table,PC,A0.w)`).

## The 68000 sound driver as a whole, in C (code + tick bench + Beetle, 10 Nov 2026; decomp/drv68k/README.md)

- **Sound RAM's first 0x400 bytes are all vectors**: 0x100-0x3FF are the 68000's vectors 64-255 (all 0x1A26, the
  fault handler), so the host interface proper starts at 0x400; no game state has anything else there. The header's
  area table (0x440) lists (0x1000, 0x6000) the code, (0xA000, 0x1000) the area lists, (0x7000, 0x3000) the work
  area. 1ST copies SOUND.ENV's first 0x7E00 bytes to sound RAM 0 and the area map (0x404 bytes from +0x7E00) to
  0xA000. The SH-2 (1ST's sound library, the movie and PCM pollers) reads only the host interface and the areas from
  0xB000: nothing in the driver's code range, so the C driver's code can sit anywhere in 0x1000-0x6FFF.
- **Timer A's rate depends on the main loop.** The main loop polls timer A once a pass and reloads it when it starts
  the work, so the period is 178 samples plus the wait for the poll; and the timer B interrupt resets both timers'
  pending bits (writes 0xC0 to 0x422), so a timer A tick that comes just before it is lost. In Beetle the original
  gets 66-71% of the nominal 248 Hz (90-96% when the interrupt resets only its own bit). Timer A runs the players'
  fades and the slots' pitch modulation and envelopes, so any change in the driver's speed changes those. The race's
  losses depend on how timer A's phase moves against timer B's (178 samples is close to two timer B periods of 88),
  not simply on the speed. The C driver, faster than the original (decomp/drv68k/README.md "Speed"), lost fewer
  ticks (111% of the original's over 20 s of 4 music states, 96-98% with the race taken out), and every other reload
  tried (176-216 samples, 176 included) gave it more ticks still, by up to 28%. It now paces
  its main loop instead (20 host reads a pass, drv.h DRV_IDLE_PAD_READS): 99.3% of the original's ticks, -3.8 to
  +2.7% by state.
- **Timer B's rate (the songs' tempo) depends on the interrupt's length.** The interrupt reloads timer B as it starts
  (0x16E0), so one that runs past its 88-sample period delays the next: in Beetle the original's interrupt runs
  0.07-0.26% below the nominal rate over 20 s of music (4 scene states, the busiest ticks are a few players' events at
  once). The C driver ran a further 0.17-0.31% slower until its per-event path was made faster too; now it runs
  0.03-0.06% faster than the original (decomp/drv68k/README.md "Timer B").
- **The song stop (0x1C42)** looks a song up with D2 as the bank, which it never sets: only host bits 0x421.2,
  0x422.0 and 0x423.6 come of it, depending on whatever D2 held.
- Tables that are formulas: 0x42AA is i * i for all 256 words; 0x3BA6 is ((i / 12 + 8) & 15) << 4 | i % 12 for
  0..0xBF (the octave and semitone of key + 0x60; past that the index runs into the pitch step table at 0x3C66, 0x600
  bytes); 0x5EFE, 0x5FA8, 0x6052, 0x60FC are triangles over 128 (127 at 0, 0x20, 0x40, 0x60, 4 a step).
- **SEQ prefix bytes 0x88-0x8F (6 Dec 2026; found by the Shining Wisdom bench, read from the code).** The reader
  (`seq_step`, decomp/drv68k/lv0_b.c, the original's jump table at 0x539C) adds a constant from a word table to one of two
  sums and reads the next byte: SF3's 2.2.0 table is at 0x5542, Shining Wisdom's 1.28 at 0x502E (indexed by status - 0x80,
  the same values in both): **0x88-0x8B add 0x200 / 0x800 / 0x1000 / 0x2000 to D6, the next note's gate** (a note's own
  gate byte and the status's bit 6, +0x100, are added to the same sum, which goes out as the gate), **0x8C-0x8F add 0x100 /
  0x200 / 0x800 / 0x1000 to D1, the delay before the event after the one they precede** (any event: a note, a control, a
  0x82 marker; the event's own step byte is added to the same sum). Both sums start at 0 each call, so they apply once.
  The tools had read all eight as gate extensions of 0x200 << 2n (tools/music/soundlib.py GATE_EXT, which also had
  0x8A-0x8F wrong; tools/music/seq.py timing ignored the time prefixes), so songs using 0x8C-0x8F read far too long or
  short (Shining Wisdom's, one at 4,697 s for 469 s). In SF3's own discs only the sound-effect banks use 0x8A-0x8F (S1 SE.SEQ,
  S2 / S3 / PD SOUND.DAT's bank 0 at 0x61E40): no music or jingle song does.
- The main loop counts its passes in +0x185C (+2) and +0x1844 (+1); the original makes about 90 passes a frame with
  music playing (scene state sc4_end).

- **Slot choice cuts release tails (click1, 28 Nov 2026; `Work/runs/agents/2026-11-28_click1.md`).** Note-off (0x37A8) clears a
  slot's +0x3A as it writes key-off, so the slot is free while the SCSP plays its release; note-on (0x3086) takes the
  lowest-numbered free slot, and the chip restarts a re-keyed slot at once (CurrentAddr 0, the envelope at full level with AR
  31). Busy songs therefore cut audible tails (SOUND.TON prog 5 and prog 10, PIANOL's piano; release rates 14-17, 1.4 s and
  0.5 s to silence): the audible "clicking" of 0x26 (about 1,000 cuts a minute louder than -24 dB, 20 big ones) and of 0x31
  (64 big ones). The new note's registers are written into the still-releasing slot before the key-on (1-3 ms bursts). The
  disc's driver and the C driver do it alike; the song and instrument files are the same on every source. A scratch
  prototype (the free slot released longest ago, `Work/tmp/click1/proto`) takes 0x26 to 0 big clicks and 0x31 to 6.
- **Fixed: `FIX_SND_SLOT_LRU`** (click2, 29 Nov 2026; decomp/drv68k/lv3.c; the user's answers CK1-CK3: a driver switch, Core, program 2's
  attack left alone). `midi_note_off` (0x37A8) also writes the note counter (CODE_COUNTER, 0x6250) into the slot's word +0x3E
  when it frees the slot; `midi_note_on` (0x3086), in the "other layers" search, no longer stops at the first slot whose
  +0x3A is 0: it takes the one with the greatest `(u16)(counter - +0x3E)` (the first of equals). The stamp is safe because a
  slot with +0x3A == 0 is always found by the first search; the "oldest by +0x3E" fallback (used only when no slot has +0x3A == 0)
  never reads it, and `slot_voice_start` overwrites it at the next start. Never-used slots keep their old start stamps, so they
  are taken first. The other candidates (releasing slot of the same note, the current player's slots, the oldest) are computed
  and used as before. Layers of the first kind (+0x19 bit 7, needing a free slot, 0x33C4) are not touched.
  Checks: off build byte-identical to main's off build; `rtest --tests lv3` with the switch off, 18 of 18 routines same
  as the original; on, only the eight `midi_message_play_*` tests differ (they reach note-on with free slots); `snd_fix_test.py`
  Dragon Graveyard 6,000 ticks, all six older switches still the original's tick for tick; with the new one the chip writes
  differ in 60 ticks (slot choice) and the slot records' +0x3E (work area) differ from the first note-off. Effects:
  `tools/drv68k/slot_lru_test.py` on battle 301's music with an effect song every 150 ticks on players 2-7 (6,000 ticks, 39
  effect starts): effect key-ons 360 off / 361 on, music 307 / 304, peak sounding slots 30 / 30, mean 23.4 / 23.4; steals of
  sounding notes 65 / 53 (44 / 42 by effects), tails cut within 25 ticks (50 ms) 414 / 282 and the mean ticks since release at
  a key-on 83 / 101. The state is saturated (23 of 32 slots sounding), so the gain is smaller there than in the songs. Beetle,
  the same start states as click1 (drvplay, 60 s): 0x26 39 -> 0 and 0x31 83 -> 8 click events (L + R, |d2| >= 1,500 at 10x the
  local level; the study's 20 / 64 counted L and R as one).

## 1ST's small hand-written pieces and the compiler's runtime (code + sh2emu, 26 Nov 2026; branch pc-ground-1)

From putting 1ST's last ENTRY marks without C into C for the PC (`decomp/s3/1st_sgl2.c`, `1st_sgl3.c`, `1st_sgl5.c`,
`1st_fs2.c`, `1st_sys.c`, `1st_rt.c`; emu/pcground_test.py), each checked against the original in sh2emu:
- **0x06005708 is SGL's distorted sprite** (four screen points, 16.16, a depth and five attribute halfwords; X014 and
  the effects call it). It reserves through 0x06016F6C, writes a 36-byte command at GBR+48, and every point must be on
  the screen (point + GBR+152's halves, unsigned, against GBR+140's) or nothing is queued. Its tail is
  **0x0600F70C**, inside the block the C called "the polygon clipper, never run": that tail runs whenever a quad is
  drawn. Unless bit 2 of the second attribute is set, it rotates the points so that the first one inside the window
  (GBR+144 offsets, GBR+132 limits) leads. Failing that, the one nearest the origin leads, measured as |x| + |y| in ones'
  complement, cut to 16 bits for all but the first point, ties to the earlier point. The command word's flip bits
  are xored to match: 0x10 when the second point leads, 0x30 the third, 0x20 the fourth. Then a type-40 list entry
  and the slave's kick (a halfword write to 0x21000000).
  The rest of that block, 0x0600F5F4-0x0600F70B and the jump-table code after 0x0600F84C, has no caller in any file
  (0x0600F67C, its entry, is named nowhere).
- **The compiler's variable shifts.** 0x06020C6C is x << n and 0x06020D3C is x >> n, arithmetic. Both give 0 for any
  count past 31, compared unsigned, so a negative count gives 0 too. The right shift's out-of-range path computes 0,
  not the sign.
  **The divides:** 0x06020E14 is signed and truncates; it gives 0 for a zero divisor, and 0x80000000 / -1 =
  0x80000000. 0x06021024 is unsigned, 32 DIV1 steps with no zero test, so x / 0 = 0xFFFFFFFF for every x.
  0x06020DF6 / 0x06020DFC / 0x06020E00 are entries into SHC's chain of fixed shifts of r4 (r4 >> 11, 8, 6; the result
  in r4, r0 untouched), the same chain GCC's ___ashiftrt_r4_N resolve to.
- **memset 0x06020EB4 / memcpy 0x06020F08** store by bytes, then a halfword, then longs, by the destination's
  alignment, for more than 7 bytes. memcpy reads a misaligned source by aligned longs and merges each with the bytes
  held from the one before, then sets the source back by the bytes held. 0x060210B0 is memcmp (unsigned bytes),
  0x060210CC a string compare (stops at a shared zero), 0x060210F0 strncpy (it compares addresses unsigned, so a
  dst + n that wraps copies nothing).
- **0x0602137C** (1ST's copy of the BIOS's SCU-mask change) masks every interrupt (SR = 0xF0) and keeps
  (0x06000348 & keep) | set. It writes that there and to the SCU's mask register 0x25FE00A0. When bit 15 of
  keep | set is clear it also writes 1 to 0x25FE00A8. It returns 0x25FE00A0 in r0.
- 1st_sys.c's vector-stub table base 0x0602101C lies inside memcpy's code. The table itself is at 0x0602111C: the
  base is that address less 64 vectors, since only vectors 64 and up are registered. The hybrid's CKEEP at 0x0602101C
  is therefore needless, but harmless while memcpy stays the original's.
- **0x06015676 pushes the matrix stack and loads the identity.** At a depth of 40 or more it executes trapa #32 (1ST's
  matrix exception screen) and returns 0. 0x0601568A is the identity: into the current matrix (3 rows of 4) for 0,
  else into a 4-by-3 matrix at the pointer. 0x060156D8 sets the rotation's diagonal to x, y, z and keeps the
  translation.
- Pieces left without C, all unreachable from C:
  - 0x0600A5D6 / 0x0600A60E / 0x0600A642: pad-slot helpers with a register convention (r10 the cursor). Only
    0x0600A2A0 calls them, and a packed 1ST keeps 0x0600A2A0 original for want of room.
  - 0x0600F114: its callers 0x0600F144-0x0600F49A are C.
  - 0x0601571A: its callers are in 0x060156F0's C.
  - 0x06005828: sine and cosine returned in r4/r5; its callers are C.
  - 0x06016F6C: the reserve that pops its caller's PR; its callers are C (SGL_RESERVE).

## SGL's slave CPU: the command dispatcher and its handlers (code + sh2emu, 27 Nov 2026; branch pc-item6)

From putting 0x060157E4-0x06016DFB and 0x0600E984-0x0600EF3B into C (`decomp/s3/1st_sgl7.c`; SF3PC requests 30, 32
and 35; emu/slave_test.py, emu/slave_grid.py). The C is PLATFORM_PC-only. The Saturn builds keep the original's bytes,
for three reasons: the handlers' register convention, the slave's timing (it decides when each frame's drawing ends),
and SF3PC's 3D path, which watches this dispatcher in the images. The C is proven equal to the original in sh2emu,
compiled for the SH-2 with PLATFORM_PC_TEST. All of it runs on the slave SH-2.
- **The protocol.** The master queues commands at GBR+72 through the cache-through mirror (the queue starts at
  0x0602149C's address, 0x060EE228). A command is a word whose bits 2-6 pick one of 18 handlers in the table at
  0x06015854, an argument word, then the command's own words. The slave's start puts its stack at 0x06001E00 (SR 0xF0:
  the S bit is clear, so `mac.l` doesn't saturate) and runs the mailbox 0x06010010 once, clearing it. SGL's set-up puts
  the dispatcher 0x060157E4 there. The dispatcher sets GBR to 0x060FFC00 and never returns. It runs commands from
  GBR+68 (a 0x2xxxxxxx pointer) until it reaches the write pointer, read each time through 0x260FFC48. A write pointer
  below the read pointer means the master started over (sgl_frame_synch); the read pointer then goes back to the queue's
  start. When the queue is empty, the dispatcher polls the FRT's input-capture flag (0xFFFFFE11 bit 7; the master's
  write to 0x21000000 sets it), counting the polls into 0x0601583C, which 1ST's load screen shows.
  Each handler gets the argument in r0 and the stream pointer past it in r4, and returns the next command's address in
  r4.
- **The commands.** By the command word's value:
  - 0: none. Its argument word is taken back.
  - 4: the frame's end.
  - 8: the screen set-up.
  - 12: the projection numerator GBR+108.
  - 16: a window.
  - 20: an object.
  - 24: a four-point sprite.
  - 28: a scaled sprite.
  - 32: "unsupported" (1ST's screen 0x060172B4).
  - 36: the light vector GBR+88/92/96.
  - 40: records the master built, into the depth lists.
  - 44: the frame's start (no argument).
  - 48: a function called on the slave with the next word (sgl_frame_synch's cache purge).
  - 52: the depth shift GBR+173.
  - 56: window select.
  - 60: GBR+892 (bit 0: fit off-screen points).
  - 64: GBR+900 (the facing threshold).
  - 68: GBR+908 (the screen test's margin).
  Real frames use 4, 16, 20, 36, 40, 48, 52 and 68.
- **The records.** Objects and sprites become 36-byte records in the buffer at 0x06021490's address, from GBR+52.
  Each record is a VDP1 command (32 bytes) whose +30 holds the depth, then a link word. The records go into 256 depth
  lists by the depth's high byte (GBR+56). Window 0's lists are the second 512 bytes of the 2 KB at 0x0602148C's
  address; window 1's are the first 512.
  The frame end walks window 0's 128 lists from the top. It sorts each list by the depth's low byte into the 256 sort
  lists (+0x400) and empties those, highest first, into the SCU's indirect DMA table at 0x06021488's address. That
  table has 12-byte entries; their count (30) and VDP1 slot (0x25C00060 + 32 k) come from the screen command, and the
  frame end writes the record's address as each entry's source.
  It then adds:
  - the frame's first command, when GBR+176 bit 7 is set: 0x06015BAC, the screen's clear sprite;
  - window 1's clip and origin commands (0x060FFF00, 0x060FFF2C) and window 1's lists, when window 1 was drawn into;
  - the end: 0x0600EA92 with bit 31;
  - GBR+164 (the slots used less 3), GBR+166, and GBR+168 = 1, after which the master's V-blank-out starts the DMA;
  - window 0's clip and origin commands, written straight into VDP1's slots 1 and 2.
  **The DMA reads code bytes:** 30 bytes from 0x06015BAC (20 bytes of the command, then 10 bytes of the dead first
  copy of the fit code) and 30 from 0x0600EA92 (the end word and 0x0600E984's pool). These are the reads the code/data
  check saw. VDP1 ignores both tails (the zoom-point sprite's unused corners, and anything after an end command), but
  the C keeps those bytes in place.
- **An object (command 20).** The points pass through the matrix in the command (3 rows of 4, 16.16). The 64-bit
  `mac.l` sum is taken as bits 16-47. z is clamped to GBR+108 >> (GBR+173 + 2). Each point's screen offsets are
  x' * q >> 32 and y' * q >> 32, with q = (GBR+108 << 16) / z from the division unit.
  The division for each point runs while the point before it is projected. The first step therefore projects the record
  **past the last point** (its stale x', y') with the quotient of that record's own stale z, and writes the result back
  there: a harmless overwrite of the next 16 bytes.
  A record's x' carries the off-screen flag in bit 0: (centre x + offset + GBR+908) and (centre y + offset), each
  compared unsigned against the window size (+2 x margin for x, +margin for y). With GBR+892 bit 0 set, flagged points
  are fitted into +-0x200: halved until inside, then four halving steps back out along the longer axis. **The loop for
  x below -0x200 branches back over its limit's negation** (0x06015BE6, 0x06015CB2), so the limit changes sign on
  every pass and a negative x is halved twice between tests.
  An object with no points made the original pop its caller's stack (no object has none). A polygon count of 0, or
  GBR+173 of 0, makes it loop 2^32 times.
- **An object's polygons.** Each polygon is 20 bytes (the normal, then four point indices) with 12 bytes of attributes:
  mode and flags, texture, CMDPMOD, CMDCOLR, CMDGRDA, CMDCTRL.
  - The normal is rotated (no translation). The facing test is the high word of (the first point's x' with its flag
    bit, y', z) . n', against GBR+900. A polygon facing away is dropped and counted in GBR+136's halfword, unless
    attribute bit 8 is set (double-sided): then all three components of n' are negated (the lighting uses that).
  - The mode is the attribute's low 7 bits. It picks a row of 0x06016270: a depth piece, an order piece, a command
    piece. Most rows share pieces, and the table isn't regular (modes 19 and 51 have a depth piece of their own; 127
    is never drawn).
  - **Depth pieces:** before (the last polygon's depth, -1 at the object's start), nearest, farthest, average (x8 when
    the word 0x0601621C is set; X007, X014 and X044 write it). The range test is (depth - bias) unsigned against
    GBR+160, with bias = GBR+108 (x8) >> 16 >> GBR+173. A near-clipped family uses whole 16.16 depths, drops polygons
    nearer than half the bias, and drops polygons with all four points flagged.
  - **Order pieces:** the first point not flagged off the screen leads; with all four flagged, the one nearest the
    centre leads. The command word's flip bits are xored to match.
    The order piece 0x06016A84 tests bit 18 of r5, and r5 is whatever the depth piece left there: the bias, half the
    bias as 16.16, the attribute word (then bit 18 is CMDPMOD's bit 2, Gouraud), or for the "before" modes the
    slave's stack address, whose bit 18 is clear at 0x06001E00 (a test on the master's stack, 0x060FFxxx, takes the
    other path).
  - **Command pieces**, then the record goes into its list:
    - plain;
    - texture;
    - RGB shaded through the shading tables (GBR+100: three planes of 32 x 32, row = light level, column = component);
    - Gouraud by light: CMDGRDA = the ramp's base + level, CMDPMOD's colour calculation set to 4. The base is the
      halfword 0x06016D08, 0xFFE0 by default (the grey tables at VDP1 0x7FF00, which the screen command writes). Three
      SGL functions in the slave's block move it: 0x06016CE6 (master: queues type 48 with 0x06016CF4 and the new
      base), 0x06016CF4 (slave: writes the base) and 0x06016D00 (master: back to the default at 0x06016D0A). X006,
      X014, X044, X046, the effects and the scenes call them; a battle frame of sgl_sc4 moves the base to 0xFE40,
      0xFE00 and 0xFE20 between objects;
    - textured, Gouraud by light only in colour modes 1 and 5;
    - palette index + level 0..15.
- **The light level** (SF3PC's open ramp question). The dot product is n' . L (L at GBR+88/92/96, 16.16), taken as 64
  bits, hi:lo. The level is:
  - 16 + (lo >> 28) when hi is 0;
  - lo >> 28 when hi is -1, which equals 16 + (dot >> 28) over -2^32..2^32;
  - 31 above that range, 0 below it.
  The palette pieces use the top 3 bits, + 8.
  Polygons outside the simple rule are, from the code:
  - polygons drawn while a module has moved the ramp's base (above: the GRDA is then base + level, e.g. 0xFE40 +);
  - double-sided polygons seen from behind (their normal is negated first);
  - matrices with scale (n' is the scaled rotation of the normal);
  - textured polygons not in colour mode 1 or 5 (no ramp);
  - dots past +-2^32 (clamped).
- **Sprites (commands 24, 28).** Their common start (0x0600EAC4) drops a sprite past GBR+160. Otherwise it links the
  record at once and takes it out again when the sprite turns out to be off the screen.
  - Command 28 sets a centre zoom point when the zoom point's horizontal half is 0.
  - Command 24 builds the four corners from the zoom point: the texture size x scale, x cos and sin. Zoom points on the
    far edges flip the command; zoom points with no edge become the centre (10). It then orders the points as the
    polygons do. **Its nearest-point rule has a slip:** when the second point is the nearest, it takes the third
    point's order (mova 0x0600EF1C at 0x0600EEE4 instead of 0x0600EF0C). The C keeps it.
- **Words in the code area** that other code reads or writes:
  - 0x0601583C, the idle count;
  - 0x0601621C, the x8 flag;
  - 0x06016D08 / 0x06016D0A, the ramp's base and its default;
  - 0x06015BAC-0x06015BBF, the clear sprite. 1ST's 0x06010724 rewrites +4/+8, and the window command rewrites +12.
    The screen command writes +12/+16 of the command that the pool word **0x06015A70** points at. 1ST's
    s1st_hook_set / s1st_hook_reset (0x060106EC / 0x06010708) swap that word for an effect's own full-screen command
    (effects 0, 1, 6, 13, 21, 23, 24) and back.
  emu/lockstep.py --spread patches the table entry 0x06015858 (command 4).

## X1DREAM's DMA test patches 1ST's code (code + Beetle, 10 Nov 2026)

The dream scene's start (S3 X1DREAM 0x06060BD0; the same code in X1ENDING, X1SAMPLE and the S2/PD/S1 copies) calls
`sc_dma_test_start` (0x06060A64) only when flag 0x151 is set (byte 0x06030FCA bit 0x02; no S3 code sets it, S2 tests it
in debug mode). Its `sc_dma_level2` (0x060609F4) patches SGL's interrupt code in place, with offsets for an older SGL:
it copies the halfword at 0x06004062 over 0x06004074 (in S1's 1ST that made the level-2 DMA end interrupt set the
level-1 flag) and turns any of the words 0x06004328-0x06004334 equal to 0x25FE0020 (SCU DMA level 1) into 0x25FE0040.
In S3 the offsets are stale: the copy puts `rts` over the level-2 end handler's `mov #2,r0` (a handler SGL never enters
there) and the four words are code, so nothing changes. The C build of 1ST keeps those words original
(`decomp/s3/1st_sgl1.c` KEEP(0x06004062), KEEP(0x06004074), KEEP(0x06004328)) so the patch lands where it did.

## What the code/data check saw the original do (read-tracing core, 10-11 Nov 2026; docs/CODE_DATA_REGISTER.md)

- DMA reads the same 32 bytes of 1ST's code area, 0x0600EA90-0x0600EAB0, in every S3 run (all 159 scene files' runs,
  all 108 --visit runs, 25 of the 27 real-play and power-on runs): the pool area of the polygon-command handler 0x0600E984 (words 0x06021488, 0x0602148C,
  0x060FFEFC, 0x060FFF00, 0x060FFF28, 0x060FFF2C, 0x8600EA92), and 16 bytes at 0x06015BAC-0x06015BCC in SGL's
  cache-on routine, whose code there also runs. Either a transfer with its source there or an SCU indirect-DMA table
  read (both count as DMA reads); its set-up isn't traced yet.
- SGL's polygon clipper 0x0600F70C (kept original in `decomp/s3/1st_sgl5.c`, whose comment says the traces never run
  it) runs, entered from 0x060057C0.
- X009 (0x06037000-0x0603D3CC) loads over most of X003 (0x06036800-0x0603B62C) but not X003's first 0x800 bytes, so a
  test of "X003 resident" by its first bytes still passes with X009 loaded (emu/classify_trace.py names X009's own
  sites "X003+..." for that reason; tools/decomp/classify_check.py re-attributes them).

## The scene loop's order, GFS's directory table, S1's engine extras (code + Beetle, 12 Nov 2026; `SCENARIO_BANKS.md` §13)

- X002's scene loop (0x0602C7E4) reads the next row (`SCENE_ROW`) and prefetches its files *before* it turns the
  scene before off: `s1st_task_off()` and `s1st_callbacks_reset()` come after. Code hooked at the row read runs while
  the previous scene's tasks and callbacks still run every frame from its file at 0x0605E000, so that area isn't free
  there (the scenario layer's first image wrote scratch data into it and the frame interrupt ran it: 1ST's exception
  screen, the handler 0x06010610).
- GFS reads a file's place from its 12-byte entry in the directory table (by file id: {FAD, bytes, flags}) when the
  file is opened. Copying another file's entry over an id makes every loader read that file by the old id (the layer's
  swaps); 1ST's load slots (0x060237E4, 8 x {id, sectors left, handle}) keep files open by id, so a slot with a
  swapped id is closed first (GFS 0x0601A344 then 0x06019C98, as 1ST does).
- A part read past a file's end (1ST 0x06012510 with more bytes than the file has) never completes.
- **Two reads of one file in a row: the second can never complete** (code + Beetle, 16 Nov 2026; `WIDE_MONSTER_IDS.md` §5).
  1ST's load job counts a read done once GFS's bytes done reach the bytes asked (`s1st_load_job`: the handle's access
  state 0 *or* bytes >= asked), which can be before GFS's server has finished the handle (handle +4 the access state still
  1, +8 the pending flag 1, +0x5C the server state 1; idle only once the server state is 4 and the transfer has nothing
  left, `fs_serve_one` / `fs_busy_test`). `s1st_load_at` (0x06012510) returns then. A read of the same file queued at once
  reuses the file's load slot (its sectors left 0, so a seek and a new read-ahead): GFS's read-ahead start (0x0601A294)
  refuses a handle that is not idle with -16, which `s1st_load_cb` doesn't check, and the job's read start (0x0601A188)
  starts the transfer but no CD read on a busy handle, so the record stays at state 1 for good (by the code, 1ST's CD error
  screen after 300 frames of it). Seen in Beetle with the wide ids' bank loader (the slot's first sector, then the whole
  slot, of VOICEEG.DAT 0x1C0 on a test disc): the handle at state 1 / server 1 when the second read was queued, then
  server 4 and nothing more. Waiting until the file's handle is idle before the next read of it fixes it
  (`registry_monsters.h` `mon_file_idle`: the handle of 1ST's load slot for the file, 0x060237E4, frames waited as
  `s1st_load_wait` waits them; one frame was enough there). The original waits too where it reads a file again at once:
  `lib_town3`'s two reads of 0x1B7 have a frame between them, and X017's portrait reload flushes the loader and waits a
  frame first (the HQ Bestiary's partial reads, below, found a sector-late read without that).
- (code + states, 12 Nov 2026; `SCENARIO_BANKS.md` §13.11) **Only text banks load into 0x00200000-0x0020FFFF**: X002's
  scene loader (the row's +6), 1ST's start (`s1st_main` loads X5SAMPLE, file 0x314, before X002 runs: right after
  GFS starts), X001 (0x2E3 X5BTL99), X025-X027, X1ASPI_H and X1BEERJI (0x300 X5JINMEI), X046 (0x301 X5KANSHO); 1ST's
  start clears 0x00200000-0x002FFFFF. The original Japanese banks are 0xC508-0xFFD0 bytes (each its own kanji, codes
  0x100 + n: 15,552-22,128 bytes), the translation's 0x88F8-0xB35C. Over 1,458 states (364 of the original S3 disc)
  no 1 KB of work RAM-L, sound RAM or VDP2 VRAM and no 4 KB of work RAM-H is zero in all: the game fills the machine.
  (17 Nov 2026, `RAM_SLACK.md` "Work RAM-L") Finer, over 1,708 states of S3's engine with the Definitive S1 / S2 ones: no
  256-byte run of work RAM-L is zero in all and none holds one content in all; the map file's header area
  (0x00290000-0x00291FFF) is written by every map load, zeros included.
- (Beetle + code, 17 Nov 2026; `SCENARIO_BANKS.md` 14, "Definitive S2 without the cartridge: done") **A file's load
  writes only its own bytes**, not its last sector whole: on a Definitive S2 image with the directory table on the
  cartridge, 0xA5 written over 0x0020B000-0x0020C7FF and row 33 requested, `_2T02D2` (48,140 bytes) loaded to
  0x00200000 and the 1,012 bytes from its end (0x0020BC0C) to its last sector's end stayed 0xA5. **X003 reads a text
  bank's context entry only for a byte a string decodes** (`x003_huff`, `x003_huff2`: the entry of the byte before,
  `*0x00200018 + prev * 8`; every decoded byte but the end's 0 is followed by another), so the 256-entry context table can
  end at the bank's last used context (`tools/text/x5lib.py compact`): S2's banks use contexts 0-0x7A, 1,064 bytes saved.
- S1's X008 0x0605B700 (4 textures freed, the handles at S1 0x0605E400) is S3's X008 export 12 (handles 0x0605CC90).
  S1's X022 0x0607082C is a join with its message (S3 has the pieces as X002 export 23 and X003 exports 14/23/39), and
  S1's X022 0x0607140C sets a sprite unit's frames (+4 0x42C/0x428, +28 0x1798/-1).
- 1ST's game-frame counter (0x06029A18) stands still for long stretches outside the field (Gabriel's room's talk):
  a "stopped" test needs another sign (the picture).
- S2's own new game (its X033 export 0, the same code as S1's 0x24 bytes later): the version word 0xF321 (mov.l
  @(0x06078348) at 0x060781F2; S1's 0xF310 at 0x06078308, S3's 0xF331 at 0x06078340), gold 500 (mov.w @(0x060782EC)
  at 0x060781FE; S1's 0x060782B0), scenario +0x101 and force +0x102 both 2 (`mov #2,r3` at 0x060781F6; S1's 1); 39
  start rows. S2's scene row 1 is its debug shop X1SHOP_T, as in S1, and its new game's first scene is 46 entry 1
  (X1OP201), Medion (20) the only member.

## S1's battle engine against S3's (code, 12 Nov 2026; `SCENARIO_BANKS.md` §13.8)

- **S1's Titan** (S1 X013 0x0608256C, after every hit, where S3 has the empty 0x06082584): for target unit > 59 with
  monster id 0x6A, if its record's HP *before* the hit is above 5,000 and the snapshot's HP after it at most 4,999:
  flag 0x2F0, cut-in commands (26, 1) and (36, target), message 0x820; else if the HP before is above 4,000 and after
  at most 3,999: flag 0x2F1, the same cut-in, message 0x821. So one hit from above 5,000 to below 4,000 breaks only
  the right arm, and the left one never breaks after it.
- **The title warp** (X002 export 2, warp 0x309): S1's X002 (0x0602A65A) goes to scene 4 entry 2 (S1's X1DREAM),
  S3's to scene 1 entry 2 (S3's X1DREAM).
- **S1's battle sheets** reach further than S3's: XBTL102's and XBTL198's last frames start at 0x5194C and 0x511AA
  from the sheet's start at 0x00210000 (S3's largest, XBTL92, at 0x4B8AC). The combat scenes don't reach them
  (12 Nov 2026: XBTL102's whole battle 102 on the decomp engine, the sheet as its file throughout; X014's loads in
  work RAM-L start at 0x290000). What does is X007's battle start: it loads each active member's map sprites
  (files 0x68-0x73 in the test) downwards from 0x290000, and with 12 active members the lowest (0x3C60 bytes) starts
  at 0x002604B0, over XBTL198's last 4,780 bytes (XBTL102's with a twelfth member too). S3's largest sheet leaves
  about 12 KB clear of 12 members.
- S1's terrain tables (S1 X012 0x0607B65C-0x0607B91C) are byte rows and lists with two pointer arrays (0x0607B7AC,
  0x0607B8DC); some byte rows read as RAM addresses (0x06050703) and aren't.

## S2's battles on S3's engine (code + Beetle, 12 Nov 2026; `SCENARIO_BANKS.md` §13.9)

- **S3's boss barrier by class id** (X013 0x0608030C, the action's snapshot): every unit whose record +0x78 is 145,
  162, 166, 185 or 187 (164 while flag 0 is clear) gets barrier high nibble 15 at each action's start. S2's X013 has
  no such rule, and in S2's numbering these are S2's own monsters (0x91, 0xA2 Edmund Commander, 0xA4 Dark Kraken, 0xA6
  Kraken Leg, 0xB9 Rogan's Fortress Gate, 0xBB); S1's monsters end at 0x8D. The layer's S2 battles skip it
  (`BANK_BT_S2_RULES`).
- **What S3's monster records do to an S2 battle** (Beetle, image s2a without S2's battle builds): S2's battle 201
  places monster 0x57 (S2's Masked Monk, 15 HP, no spells) on side 3; S3's record 0x57 is Walcuray (2,500 HP, move 0,
  two spells). About 13,300 frames into the AI's play, in one frame, a halfword fill (0x0039 x 1,090, then 0x008A x 216)
  ran up the master stack from 0x060FF16C to 0x060FFBA0, and the next frame past its top into SGL's work area at
  0x060FFC00 (GBR); the VBlank handler (0x0600407E) calls the word at GBR+0x14 (0x0600414C), now 0x008A008A: an
  undefined instruction, and 1ST's report "GENERAL UNDEFINED INSTRUCTION" (the vector's stub 0x06010610 jumps to it;
  in the option-on 1ST it loops at 0x0601B3B2, outside `banks_s1test.CRASH`'s ranges, so the harness saw a still
  picture). The cause below.
- **Battle-file slots** (12-byte jumps from 0x0605E000; `SCENE_HOOK(k)` = 0x0605E000 + 12k): S3's engine calls slots
  up to 44 (X012: 41 a side's unit list, 43 a monster's placement entry, 44 the unit id remap; X007: 42 the extra
  sheet members in front mode 4; X013/X011: 38 the land effect). S2's engine calls none past 40, and S2's battle
  files (all 37) end their slots there: the file's code starts at 0x0605E1EC. On S3's engine, slot 44 (X012
  0x06075818, every AI turn) runs from the middle of X1BTL201's talk handler for its unit 0x86 (message 0x994: an
  endless talk, the round never ends), and slot 41 a function whose delay slot stores to GBR+0x168 and whose result
  is taken as a list's count (X012 0x060747EC). The defaults S3's files give: 41 -1, 42 an empty list and 0, 43 -1,
  44 the unit (S1's port files carry those). Slot 42 is called only in front mode 4 (no S2 battle: S2's modes are 0, 1,
  2, 7).
- **X002's module sets** (x002_main 0x0602C7E4): the room set (X008, X013 0x1CF, X017 0x1D3, 0x1D6, X022) or the
  battle set is loaded only when the scene kind changes (a local, -1 at the loop's start); a save read from the file
  menu goes on to the saved scene without a reload, so whatever a scenario layer swaps in those files must make the
  loop load them again (SCENARIO_BANKS §13.9.1). S2's churches save from inside the priest's menu, and a Continue
  resumes there ("Do you wish for something else?"), S1's church gives the player control. Traced by a `bra .` written over the handler's first word: PR
  0x06074BB8, X012's relinked `x012_slot`.

## Items on the four discs and the record's fields (code + data + saves, 11 Nov 2026; `REGISTRY.md`, `SAVE_FORMAT.md`)

- **The item rows of the four discs** (`tools/registry/items.py`): the translated images and the original discs have
  the same rows (CRC-32 S3 2999AAF1, S1 4E50131D, S2 B431386F, PD 18B63C04); only the text differs.
  - **The PD** equals S3 except 0x12B, a bound Thunder Wand (S3's slot is empty).
  - **S2** has S3's items at S3's ids, except its six ruin maps (0xE9-0xEE). 23 items differ:
    - 21 lack flag 0x80 (S3's depot byte counter, `x002_rare_init`);
    - Force Blade (0x82) and Kusanagi (0xC8) are weaker and need less. S3's Kusanagi also has the cursed flag.
  - **S1** adds 12 items of its own and leaves 16 records absent. 190 of its 228 shared items differ:
    - 167 weapons carry stat effect 20 +3 (the counter bonus);
    - 20 lack flag 0x80;
    - Force Blade and Kusanagi as in S2, and the Penguin Beak (no male requirement, can't be unequipped).

  S3's recompute (`x002_recompute`, X002 0x0602AB00) handles effects 1-19 and 21 but not 20, and sets +0xAB to 0, so
  S3 has no counter bonus. S1 characters imported into S3 keep S1's +0xAB (3 + the effect-20 sum) until their first
  recompute.
- **X002's item table** (300 x 24 bytes at 0x0602D54C) ends where the spell table starts (0x0602F16C).
- **The record's last unknown bytes,** from every writer in the decomp's C and 114 of the user's S3 saves:

  | Bytes | What |
  |---|---|
  | +0x38-+0x43 | weapon specials (4 slots x 3), written only by the weapon-skill level-up (X033 0x06078E0C: class row +0x4E + 3 slot + level - 1), never by set-class, so a promotion keeps them |
  | +0x44, +0x46, +0x48-+0x4D | monster fields |
  | +0x45 | AI and movement flags |
  | +0x47 | monster reinforcement bits; S2's guest 32: the unit it escorts |
  | +0x52 | AI class: zeroed for characters at every deployment, and its reader forces class 0 below 128 |
  | +0x74 | AI word, set at deployment |
  | +0x79 | times defeated |
  | +0x7A | kills (u16) |
  | +0x80 | facing (u16) |
  | +0xAA, +0xAB, +0xAE | critical and counter bonus, weapon-granted special (recompute) |

  Only set-class writes the class-row bytes (+0x19-+0x23, +0x4E-+0x61) of a character. Loading a save calls neither
  set-class nor the recompute. The name entry offers characters 0, 20 and 7 (X032 0x0608974C).
- **Small faults found on the way:**
  - X002's new game clears 0x6EA *words* from the friendship table (four times its size; harmless, the regions after
    it are cleared anyway).
  - `x002_force_restore` (0x0602B7FC) and five X008 member menus give the member list 60 halfwords, which with 60
    members overrun by the end mark.
  - X026's party screen hangs (a debug print, then a loop) on a member id above 63.
- (code + data + Beetle, 12 Nov 2026; `SCENARIO_BANKS.md` §13.8.10) **Room for items past 299:**
  - Every item name and description goes through X003's two message openings (`x003_open`, `x003_open2`) with
    0x51C + id or 0x3A6 + id (29 sites in X003, X008, X011, X017, X021, X023, X026, X027, X032, X035, and X018's
    debug item menu); the readers'
    stream address is in work RAM-L (the bank at 0x00200000) for every message.
  - The text banks are full for a merged table: S3's largest (X5FUTTO) is 45,916 bytes and S1's ported largest
    45,932, 148 bytes short of 0x0020B400, where the scenario layer puts GFS's directory table (the free space of
    the 64 KB area without the layer).
  - ITEM_CG.DAT (96,380 bytes at 0x002D0000) ends at 0x002E787C; the leader's field sprite sheet loads at 0x002E8000
    (X008 export 20), so 1,924 bytes lie between (nothing in the code names them; Beetle states show stale bytes).
    Of S1's and S2's 18 own items, 15 icons are byte for byte S3 icons (Pulsar Shot = 0x41, the bound Elbesem Orb =
    0xEF, Negate Cane = 0xE6, all twelve ruin maps = 0xE9); Gladius, Dark Rapier and Spark Blade (734 bytes) are not.
  - The icon offset tables: X011's and X021's (read through their data words 4 and 5 by X008, X017, X023, X024, X026,
    X027) and X026's own are 300 entries each, the spells' table (75) right before, the module's variables right
    after. X032's copy of the icon-menu library has no item table: the words at 0x060905B4 are X032's own (106 to
    the file's end, not icon offsets), its item menu unused.
  - The depot and deals tables use byte counters 150-171 only (S3's 22 items with row flag 0x80); bytes 172-255
    are never written.

## The game-data tables on the four discs (code + data, 11 Nov 2026; `DATA_TABLES.md`, `tools/data`)

Every table below round-trips (CSV -> binary = the disc's bytes) on S1, S2, S3 and the PD. Addresses: S3 / PD / S2 / S1
(RAM; S1's X002 loads at 0x06028800). Found by following S3's code that loads each table into the other discs'
modules (the same instructions with another literal), else by content and then checked against the code.

- **X013:** specials' power rows 0x06086D18 / 0x06086BF4 / 0x06086FDC / 0x06087104 (256 / 256 / 201 / 188 rows, a
  0xFF byte after); status lists 0x0608711C (PD -0x124; S1 and S2 keep them elsewhere, not located); trigger % tables
  0x060871DC+0x060871E4 / 0x060870B8+C0 / 0x06087304+0C / 0x060873F8+0x06087400; effect descriptors 0x06087B0C /
  0x060879F8 / 0x06087BCC / 0x06087C54, each running to the end of the file (216 / 216 / 167 / 155 entries; not sorted:
  key 0xAE follows 0xBB); element-bonus rows 0x06086A40 / 0x06086914 / 0x06086EC8 / 0x06086E70 (75 / 76 / 32 / 20 rows;
  **S1's rows are 32 bytes, a u32 per element**); magic bonus 0x06086D04 / 0x06086BE0 / 0x06086FC8 / 0x060870F0:
  **4 rows of 5 bytes, by weapon-skill level then the weapon's spell rank** (`x013_weapon_table`), not 5 x 4;
  friendship thresholds 0x06087270 / 0x0608714C / 0x06087388 / 0x0608747C; support types 0x06087278 / 0x06087154 /
  0x06087390 / 0x06087484 (60 ids; S1 24); support values: 8 rows of {5 signed levels, 3 zero bytes} and the 15-type
  pointer table 0x06087330 / 0x0608720C / 0x06087448 / 0x060874F4; pair rates (60 ids, 1,770 bytes, two zero bytes
  after) 0x0608736C / 0x06087248 / 0x06087484 / 0x06087530; creature lists 0x06086C98-0x06086D04 / 0x06086B74-
  0x06086BE0 (S1, S2 not located).
- **X013 0x06087A58** (PD 0x06087934, S2 0x06087B70, S1 0x06087C1C): 4-byte rows (07 00 01 0B, 07 01 01 0B, 08 00 02
  0B, ... 24 00 02 1E, 24 01 02 1E) between the pair rates and the effect list, read at 0x06086980: the spell
  effect-code table, {spell, level 0-3, u16 effect code}, read by 0x06086978 (corrected 19 Nov 2026: this said
  "meaning unknown"; "Spell presentation, after-hit statuses" above).
- **X002:** attack bonus by weapon rank 0x0602D39C / 0x0602D44C / 0x0602CD00 / 0x0602B1F8 (5 x 4 signed); spells
  0x0602F16C / 0x0602F21C / 0x0602E69C / 0x0602CB28 (74 / 77 / 61 / 52 records); weapon spells right after them (31 /
  31 / 24 / 21 rows of 5 bytes); hero list 0x0602D544 / 0x0602D5F4 / 0x0602CE94 / 0x0602B320. S3's and the PD's list
  character ids (0, 20, 7, 31, 45); S1's and S2's hold 3, 0x23, 7, 0x27, 0x2B, 0x2A, which look like class ids: what
  their equip check passes is not checked.
- **X014:** spell -> EFFECT.BIN slot 0x0609B0D0 / 0x0609B1B0, effect type -> slot 0x0609B164 / 0x0609B24C (S1, S2 hold
  other tables there: not located). Monster -> model pairs 0x0609CED0 / 0x0609CF78; X005 monster -> sprite pairs
  0x06041824 / 0x06041834 (not sorted).
- **Monster records** (X019, +0x10 = unit field): +0x28..+0x33 are the unit's twelve special bytes (monsters use 1-4;
  5-12 are 0 on every disc), +0x34 caster kind (0-3), +0x35 AI and movement flags, +0x36 1 on map objects, +0x37
  reinforcement bits (0 on every disc), +0x4A the first weapon type (0 on every disc), +0x4B not copied.
- **Class rows** +0x5A is luck (record +0x18), +0x5B move (+0x17): x033_set_class copies them only when the record's
  are 0. A few rows hold AI class 1 or an AI slot (S3: 3 rows).
- **Start rows:** +17 + 4k (the byte after each weapon skill's type) is never read.
- **Characters on S1 and S2:** the name list has 60 entries, but past each disc's own force the ids name speakers and
  words ("Imperial", "PC52"), not S3's characters; S2's Julian is 0x1F and its Gracia 0x28 (S3: 7 and 0x1F); S2's 7 is
  a second Julian with class rows nothing uses.
- **Spells by id:** S1/S2 0x09 Pacify, 0x10 Tsunami, 0x21 Wind Wing, 0x2B Holy Cane are other spells than S3's Shining,
  Drain, Negative Flash and *Meat at those ids; S2's 0x3C Discharge differs in values from S3's Electric Discharge.
  Specials: S2 0xC4 Flame Prison and S1 0x26 Demon Call have no S3 counterpart.

## Scene files: the code Sega linked into every scene (code, from the decomp, 2 Nov 2026; `decomp/s3/scenes`)

S3's 169 scene files (X1*.BIN at 0x0605E000) hold about 12,700 functions but only about 2,300 distinct ones: Sega
linked the same object files into most scenes, each copy at another address with its variables past the file's end
(265 functions are in three files or more). `tools/decomp/scenes.py` finds the copies by signature; the C of the
shared ones is written once (`lib*.c`, `decomp/README.md` "Scene files").

- **Scene objects** (`lib_objects.c`): a scene lists its objects in entries of 20 bytes {places, objects, x, y, z},
  ended by places 0. Places are 8 bytes {s16 id (-1 ends), s8 parent, u8 kind}, objects 56 bytes (+52 the object).
  Kind 1 is a model object from a pool of 96 at 0x06053500 (36 bytes, +28 = 0x7FFFFFFF when free; "error 11" when
  the pool is full), the others X005 objects. The lists start from the scene (spawn each), then a frame task moves
  and draws them. Header slot 6 answers X022's scene-object lookups for ids below 0x4000 (the object, 0 for a model
  object or none), slot 7 those from 0x4000 (the first object of list id - 0x4000; 0 past list 96).
- **Scenery tables**: the start picks the map's scenery records (60 bytes) as X006 does: in place at 0x0029210C
  (count at 0x00292108) when the header streams without bit 7, else the copy at 0x060A000C (count 0x060A0008).
- Not every scene that carries this code runs it: X1RYUTA's scene (row 168) never starts the lists (no call in 900
  frames from its load).
- (code, 23 Nov 2026) **SHC's long jump to a far block**: a function too long for a `bra` reaches part of its own code
  with `mov.l r13,@-r15; mov.l @(d,pc),r13; jmp @r13; mov.l @r15+,r13`, the block running in the function's frame. X1DREAM's
  0x0605E714 does so on S3 and the PD alike: 0x060603D4 (dream kind 2) and 0x06060412 (kind 4, S3's row 163), literals at
  0x0605E8A0 / 0x0605E8B4 (PD), both jumping back to the menu at 0x0605EEF0 or to the shared epilogue 0x06060464. Nothing
  else names them, so they are no functions (decomp: TAIL); a disassembler that starts a function at every literal code
  address takes them for one, and its C reads the frame's locals unset.
- **The whole library** (2 Nov 2026: `lib_objects.c`, `lib_field1/2.c`, `lib_battle1/2.c`, `lib_town1/2/3.c`, 259
  functions, about 10,500 copies): besides the objects, the field's water and sky (wave tables scrolled into the
  line-scroll table, RBG0 palette and colour-offset edits), battle props lit by the map light (X006 export 29
  returns the light record, +32/+34 its turn), the HQ's class figures, the fairy, script CALL helpers (turn toward
  +104, wait for a move target), palette fades and the debug editors. Sega's twins: functions of one code that
  differ only in an address they use (sc_unit_figure_add and _remove call two scene functions; X1BARRIE
  0x06060CA4 and its twin, left original).
- **Pad**: the SF3 pad words (0x060214AC held, 0x060214AE pressed, 0x060214B0 the edge the menus confirm with) use
  0x1000 up, 0x2000 down, 0x4000 left, 0x8000 right, 0x0800 Start, 0x0400 A, 0x0100 B, 0x0200 C, 0x0040 X, 0x0020 Y,
  0x0010 Z, 0x0008 L, 0x0080 R; pad 2's held word is 0x060214BA. With debug mode on, R skips all conversation
  text and L turns that off again; in battles it was seen to crash while animations are processed (3 Nov 2026;
  not yet traced in the code).
- Open: the fairy's visit (sc_fairy_visit) keeps r12 from its caller for scenarios other than 1-3 (not reached in
  any state yet); X1KANSHO's light fetch calls 0x0604415C without setting r4 (whatever the caller left there).
- (verified, 9 Nov 2026, a scan of every literal call target in S3's scene files and modules) **Stale calls into the
  middle of engine functions**, entries of older modules: X1RYUTA (scene 168) 0x06044550 (its start, above) and
  0x06044538 (a debug display), both inside X006's `x006_gouraud_set`; X1KANSHO (scene 165, the gallery) 0x06044144
  and 0x0604415C (its light fetches, inside X006's map set-up 0x06044040) and 0x0605480C / 0x06054818 (inside X007's
  0x06054650 or X008's 0x0605477C, whichever is at 0x06054500). The same two call into the middle of some 40 of
  1ST's game functions (the sound pump + 0x30, the debug prints, the waits). No other scene or module calls into no
  entry of the decompiled modules or 1ST's C (X004, dead, aside); the ported scenes in the bank files don't either.
  Both scenes are developer tools left on the disc: their text is a viewer's (camera position and target, angles,
  distance, polygon counts, colour rates for the background layers and sprites, pad help: C display, Z control, R
  speed, L translation, X/A zoom; X1RYUTA's S exit and a yes/no question), they sit after the epilogue with X1SAMPLE
  (166) and X1SHOP_T (167), no story scene or scene change asks for rows 165 or 168, and from a row request both stay
  faded out (X1RYUTA, lit by hand, shows only a flat textured floor). Reached through the debug menu's Scn only. The
  decomp keeps the stale entries' bytes (KEEP() in x006.c, x007.c, x008.c, 9 Nov 2026), so in decomp images these
  two play as on the disc. Four rows no story reaches: the free rows of S3 for new battles on the original disc
  (`BATTLE_EDITOR_ORIGINAL.md`).

## X004, a dead model system (code, 31 Oct 2026)

X004 (0x06048000, file 0x1C7, 12,464 bytes, 36 export slots, 74 functions: the 63 the disassembler finds and 11
after literal pools or passed as callbacks) is the same file on S1, S2, S3 and the PD and is never loaded: no module
names file 0x1C7 and no save state holds it. It can't run either: it was linked against an older 1ST. All 34 of its
calls into 1ST (0x06004028, 0x060040FC, 0x0600CC34, 0x06008778, 0x060185F8, ...) land mid-function in every disc's
1ST; its twin of X014's point-to-world (0x0609878C) calls 0x0600A59C, 0x060251E0, 0x0600CF3C, 0x0600CB18 where X014
calls 0x0600A274, 0x0600CC60, 0x0600C7F0, 0x06009BCC.

What it was: a 3D model system with 8 model slots of 0x54 bytes (0x0604DAF0; "Empty POLYCHAR Work"), user objects
of 0x7C (0x0604FEA0, "Empty USR_OBJ Work"), parts of 0x2C (0x0604DDA0, "Empty PART Work"), 120 trail records of 0x54
("Empty KISEKI Work"), four colour pulses (0x0604DA90; X014's 0x06092E44-0x06092FF8 are the same code), keyframe
animation of position, rotation and scale per part, texture and palette slots, and a model loader that relocates a
model file's pointers. Ten functions are near-copies of X014's or X044's. Not decompiled: the build carries the file
as it is.

## Combat scenes, X014 (code + Beetle traces, 27 Oct 2026)

- **The action flow.** X007 calls X013 export 0 (0x06080B5C, from 0x0605A988) to work the action out. X013 writes it
  as a command script: 16-bit words from 0x060C8000, write pointer 0x06087E74, writers 0x06081508-0x060815C4. Then
  X007 0x0605A9AC calls X014 export 33 (0x06089A4C; literal 0x0605AA4C) with (attacker, target or -1 for the
  attacker itself, two words, a fifth 0 on the stack): the combat scene. It loads the models and scenery (about
  100 frames), runs the whole script through 0x0609142C, plays its outro and returns to 0x0605A9B0. Before X013,
  X007 already preloads with X014 exports 77, 60 and 38 (0x0605A8D6-0x06059B12).
- **The script runner** 0x0609142C: read pointer 0x0609D370 (reset to 0x060C8000), handler table 0x0609A254
  (commands 0-64, others skipped, -1 ends), then X002's stat recompute (0x0602A1B0) for both sides' units. The two
  sides are model structs at *0x06099E3C (left, side 0: the acting unit) and *0x06099E40 (right, side 1: the
  target; commands 10 and 11 move it to an area spell's next target), unit id at +0x44. Animations, sounds and messages are all commands; the game's state changes only
  in the handlers below. Measured on a plain battle-1 test save (a spell, an attack, an enemy's attack, two EXP
  gains): HP, MP and EXP and nothing else changed during the scenes.
- **The commands** (words after the id; "game" marks a change to the game's state):

  | Cmd | Words | What |
  |---|---|---|
  | 0 | 1 | wait n frames |
  | 1 | 0 | start: text parameters cleared, HUD, X014 flags (0x0609D166 = 0) |
  | 2 | 1 | sound |
  | 3 | 1 | game: level-up of a unit (loads X031, record +0x95 = 100, then 0x0608D4F4) |
  | 4 | 1 | nothing (the word is skipped) |
  | 9 | 2 | game: EXP, gold (below) |
  | 10 | 1 | an area spell's next target (its model loaded unless it's the acting unit; kept in 0x0609D16C) |
  | 11 | 0 | the target side (side 1, X014 export 36) becomes that unit, unless it's the acting unit |
  | 12 | 0 | effect clean-up |
  | 22, 24 | 0 | cast and attack animations |
  | 23 | 2 | game: a spell's hit: message, damage (right side's HP - damage, X002 0x0602A294; message with the unit and the number unless its model is 0x20BB) |
  | 25, 26 | 1 | death and motion waits (side 0 / 1) |
  | 27 | 3 | game: an attack: damage to the right side, damage to the left side (a counter's), a word not read. HP set at the hit; a non-zero second word sets 0x0609D166. When *0x0609D142 is 0xD7 or 0xE0 only the first applies (a banner, message 0x89D) |
  | 28 | 2 | game: MP drained from the right side: message, amount (X002 0x0602A2A0) |
  | 30, 31 | 1 | a message (0x0608BFF4 with 1: routine, left out with Battle Message off; with 0: always) |
  | 32 | 0 | message window closed |
  | 33 | 0 | message parameters cleared |
  | 34-38, 48, 49 | 1 | a message parameter (X003 export 23) of kind 5, 3, 1, 4, 2, 7, 8 |
  | 39 | 1 | a banner message (0x0608A7C4, 30 frames) |
  | 40-43 | 2 | game: unit, amount: HP, MP, max HP, max MP + amount (X002 0x0602A294 / 2A0 / 2AC / 2B8, each kept within 0..max / limit) |
  | 51-60, 62-64 | 2 | game: unit, value: statuses, record +0x9B..+0xA4, +0xA7..+0xA9; all but 62 and 64 recompute the unit's stats when it is on screen |
  | 5-8, 13-21, 29, 44-47, 50, 61 | 0 | nothing (bare rts) |

- **EXP and gold** (cmd 9, 0x0608D2A0): nothing when the left side is a character that a
  counter hit (0x0609D166) and whose HP is 0. Else X031 is loaded (file 0x1DD to 0x0604C800), gold > 0 is
  added to game state +0x0C (at most 999,999; message 0x91D), EXP > 0 to record +0x95 (message 0x91C) of the left
  side, or of the right side when the left is a monster and a counter hit. That unit then levels up if it can
  (0x0608D4F4), and the left side's weapon skill is checked (X031 export 1; +4 a special learnt, message 0x922).
- **Level-up** (0x0608D4F4): X031 export 0 (unit) does it when EXP has reached 100 and returns the gains {level,
  spell slot or -1, HP, MP, AT, DF, AGI}, or 0. Only a force member (X002 0x0602A0FC, the force nibble) gets the
  window: message 0x91F (unit, level); a spell slot's +0x24/+0x25 (spell, level): 0x920 a new spell, 0x921 a
  spell's level 2+; the stat gains 0x924-0x928.
- **X031 is X033's level-up code linked again**: its exports 0 and 1 are X033 0x06078D2C and 0x06078DD8, byte for
  byte apart from the relocated literals, and what they call stays in X033's first 0x1030 bytes. On the battle
  map X031's load address holds map data (0x06048D00-0x06054500 all in use, a table of words like 0x800B0907 from
  no disc file); the scene loads X031 and effect sections over it.
- **X007's change-over around the scene** (traced on battle 1): before X013 it preloads the scene's models
  (0x06059790, 0x06059950, 0x06059A64, 0x06059AA0: X014 exports 77, 60, 38), fades to black (1ST 0x0601423C, or
  white 0x06014284 by flag 0x100), sends sound commands, lays the heap over 0x06070000-0x06087FFF (1ST 0x06011878
  (0xC000, 0x06070000, 0x18000, 0): X012 and X013 are lost), waits for the fade, takes a task off (0x060150CC)
  and resets GFS's file handles (0x06010BA8). After the scene: fade, the battle file's after-action slot
  (0x0605E054 (attacker), its result in r11: non-zero takes another path), the same three calls with the heap
  back (r7 = 1), X011, X012 and X013 reloaded from the disc (0x0605AAE0-0x0605AB0C), then 0x060568B0 (unit)
  brings the map back and fades in (0x0605AB28). About 36 frames before and 90 after, around a 500-frame scene.
- **Reads and the change-over.** X007 0x06059AA0 (its one call at 0x0605A916, before X013) reads the scene's
  models and stage ahead (X014 exports 73, 74, 38: 1ST's queue, 0x060124BC). X007 then resets the queue (1ST
  0x06010BA8) before the scene; the scene reads the same files again and they finish. A read left half done that
  way holds up every later queued read: GFS's open-file entry (0x060237E4, 8 x {file, sectors pending, handle})
  keeps its pending sectors and status 2, and the next whole-file load waits for ever (Beetle, a plain
  battle-1 test save, state 9, with the scene skipped: X007's map file 0xE4 after the change-over, black screen).
- **1ST's load queue** (code + Beetle, 27 Oct 2026): 16 entries of 32 bytes at 0x06024400 {file, address, byte
  offset (corrected 19 Nov 2026 from 1ST's C, not a sector offset), bytes, callback, its argument, status (2 queued,
  1 reading, 0 done), ?}, worked in order from index
  *0x06028310 by 0x06011CA0 (from VBlank; lock word 0x06021548). Open files: 0x060237E4, 8 x {file, sectors still
  to read, GFS handle}. When the CD buffer has no free sectors left the processor sets 0x0602154C and then does
  nothing at all until something clears it: 0x06011F7C (the **flush**: every entry's status 0, every half-read file
  closed (0x06019C98), 0x0602154C cleared) or 0x06012020 (file): the same for one file. X014 export 33 ends with
  the flush (0x0608A2D4) and then X002 0x0602A030 (= 0x0602D02C: queue the scene's map file, scene table +10, and
  file 0xE5). Reads in flight when X007 changes over (the turn's own, e.g. files 0x33F and 0x3FB in battle 1) are
  left half done; the scene's flush is what drops them. Without it their sectors fill the CD buffer and the map's
  file never arrives (state 9 with the scene skipped, 4th action: black screen).
- **Combat load time** (25 Nov 2026, Beetle with a CD-log core, Work/runs/agents/2026-11-25_loadtime.md): a combat's black
  entry is three reads in series, each started a frame after the previous closes (`s1st_load_job`): the stage (X2ST/_2F,
  ~23 sectors), the model (X8PC, 18-59) and X045.BIN (3 sectors), ~87 of ~90 frames on S3 battle 301. X007 then plays the
  attacker's unit music (`x007_unit_sound` 0x06056698 -> 1ST 0x060128E8); a song outside the resident bank and the
  loaded group (e.g. 0x01/0x03, STAFF.SEQ) adds its SEQ (+ its TON when the tone bank differs) to the entry and the
  map's group back after the combat (all-in-one S2B1 with FIX_UNPROMOTED_MUSIC: +92 frames a combat). The exit reads
  ITEM_CG.DAT (48 sectors) every time.
- **Combat load anatomy, measured on the original disc and the all-in-one** (30 Nov 2026, combat1; `emu/combat_probe.py` + `emu/combat_windows.py` on the CD-log core,
  Work/runs/agents/2026-11-30_combat1.md). A player's or enemy's combat is two black windows: **entry** (command -> first lit combat frame) and **exit** (fade-out -> first lit
  map frame). Means over 6-10 combats per image: original S1 disc 1.63 s / 2.48 s, S1 Standalone 1.58 / 2.20, switch-off all-in-one 1.59 / 2.62, test build (the user's
  states 8 and 9) 1.8 / 1.9-2.6 s: the all-in-one costs at most 0.15 s a combat over the original; the combat's 4 s of black is the original's own.
  - Entry (`x007_battle`: `x007_scene_preload(sub, t0)` queues the reads at the command, the 30-frame fade-out runs beside them, `x013_combat` starts when they close):
    3-5 serial reads: the stage file(s) `_SF....BIN` (21-26 sectors; two when attacker and target stand on different ground; `X2ST001` on the original), the pack `X8PC...`
    (18-65 sectors), `X045.BIN` (3 sectors, FAD 77,860: 208-314 ms seek on the all-in-one), `EFFECT.BIN` for a spell or special. Seeks 0.33 s (original) / 0.55-0.70 s
    (all-in-one), transfer 0.6-0.7 s, the rest fades and frame waits.
  - Exit: X014 export 33 (`OVL88(33)`, after `x013_combat`) flushes the queue and calls `x002_prefetch_map` (X002 export 4): the battle map `_SM....MPD` (159-192 sectors,
    1.3 s transfer + 0.3-0.45 s seek on the all-in-one) and ITEM_CG.DAT (48 sectors) are read into the CD buffer, then `x007_battle` copies them (`x002_scene_files(2)`, `(99)`)
    after the fade-out. When the combat's last animation gave the MPD time to arrive, the exit has no map read in the dark (1.37-1.5 s); when it did not, the read is in the
    dark (2.3-2.7 s). The map is re-read every combat because the combat's own data overwrites its memory (0x00290000 on).
  - **ITEM_CG.DAT is not on the exit's critical path.** Poke test (`LT_POKE=0x0602CE98=000b`, the test build's `x002_prefetch_map` tail call `jmp @r1` -> `rts`, so file 0xE5 is no
    longer prefetched and `x002_scene_files(99)` reads it from disc after the fade-in has started): exit windows 138 / 145 / 82 / 144 frames before, 137 / 144 / 82 / 143 after;
    the read now runs under the lit map, the fade-in starts on the same frame as before. The black after the map read (about 43 frames) is not CD time. So a cache or a
    deferred read of ITEM_CG saves nothing visible in a combat exit (it saves its 0.4-0.7 s at scene changes, where the reads are serial).
  - **No room for a RAM cache**: eight work-RAM snapshots (map phase, mid-combat, before the exit, after it, two combats; 1 MB LWRAM + 1 MB HWRAM) hold no 4 KB page zero in
    all of them; ITEM_CG's 0x002D0000-0x002E787C region is intact in the map phase and overwritten 15 KB to 62 KB by a combat (X014's scratch).
- **The RAM cartridge read cache** ("4MB only", `OPT_RAMCART_CACHE`, 30 Nov 2026, branch ramcart-cache; `decomp/s3/1st.c` RC_* macros; not measured on hardware).
  - *Set-up* (`s1st_cd_init`, before GFS, so the directory-on-cartridge builds are covered too): read the ID byte 0x24FFFFFF; only 0x5C (the 4 MB cartridge) goes on
    (0x5A, the 1 MB one, is too small; open bus or any other value: nothing else runs). Then, as Sega's Saturn Technical Bulletin 47 ("Extended RAM cartridge", Sega
    Technical Bulletins STN-47) gives the sequence: write 1 as a word to 0x257EFFFE; SCU A-bus set register 0x25FE00B0 = 0x23301FF0 (only CS0 and CS1 set); A-bus
    refresh 0x25FE00B8 = 0x13. (The values agree with the earlier SF3X cartridge code, which had them from libyaul's dram-cart init; STN-46 is the data ROM cartridge:
    0x13301FF0 for 150 ns ROM, a different case.) Then a write and read-back at both ends of the room (0x22440080, 0x227EFFFC) and the cache emptied. Beetle gives the
    cartridge RAM at once with no register, so this sequence has run only as writes Beetle ignores: **unverified on real hardware**, as is the copy speed.
  - *Where in the queue*: `s1st_load_cb` (a read queued): the key is the file's GFS directory entry (words 0-1 of 12 bytes at `*0x06024618 + id * 12`: the disc address
    and the size, so a scenario bank's directory, which gives an id another extent, never matches a stale entry: no flush on a bank switch), the byte offset and the bytes
    asked (0xFFFFF+ normalised to "whole file"). A read into work RAM (0x002xxxxx or 0x060xxxxx, 4-byte aligned) that is in the cache gets no load slot and no GFS call
    (no seek, no read-ahead): its record carries the entry (+28) and the length (+12). A read-ahead (no address) of a cached file is skipped the same way. `s1st_load_job`:
    a record carrying an entry is "read" by a copy of 64 KB a frame from the cartridge to the address (cache-through), the record then closes as a read does (callback,
    next record), and the slot's sector count is not touched. A first read keeps its file: when a read that GFS served finishes, before its callback, its bytes are
    copied to the cartridge (synchronously, in the job). A read that continues a read-ahead (slot with sectors left: the map's prefetch at a combat's exit followed by
    `x002_scene_files(2)`) is kept only when the prefetch's own key (per slot, 12 bytes at 0x22440060 + the slot's offset) is the same.
  - *Combat entry (virtual read-aheads, 1 Dec 2026)*: the entry's stage files (`x014_stage_load`: `s1st_queue_load(file, 0)`, whole file) and model packs (`x014_preload`: `s1st_load_part(file, 0, entry * size, size)`)
    are read-aheads (no address): the file system is seeked and told how many sectors to read, and the reads that follow (`x014_stage_step`: 0x800 directory, then its parts; `x014_model_load`: 0x800
    header, then four parts) take the stream **in order, their offsets ignored** while the slot has sectors left (`s1st_load_cb` seeks only when `!rec+4 || !slot+4`). Keying them by the offset
    given fails (a pack entry's reads give offsets inside the model, entries differ by the read-ahead's offset). So a slot's read-ahead has a stream position (3rd word at 0x22440060 + the slot's
    offset: the read-ahead's offset, plus the sectors each read took; unknown after a read whose length is not a whole sector) and each read is kept under file + position (rec +8 set to it).
    A later read-ahead whose first part is in the cache gets no file system call (no seek, no read, the slot's sectors zeroed): it leaves a **virtual read-ahead** (16 at 0x22441200: id + 1, position,
    sectors left or -1 to the end, the file's disc address) and each read after it is served at the position (the position and sectors move by the entry's sectors; done when none left). A read that
    is not in the cache starts the real read-ahead at that position for the sectors left (`gfs_19E84` for -1), and goes on as the stream's read; `s1st_load_flush` / `s1st_load_drop` clear them.
  - *Budget and eviction*: 0x22440000-0x227EFFFF (the cartridge's first 256 KB stay with `BANK_DIR_CART` and the Extended specials' cartridge steps): header 0x22440000
    (magic 'RCC1', write point, entry ring position, the copy under way, counters: hits +32, fills +36, bytes served +40 and filled +44), 128 entries of 32 bytes at
    +0x100, data at 0x22442000 (3.5 MB) written round a ring (first in, first out); a file goes at the write point (to the start when it does not fit), the entries
    it overwrites are dropped, none over 512 KB, none that a queued record holds (it is skipped then). A hit does not refresh it.
  - *Flush and drop*: `s1st_load_flush` and `s1st_load_drop` end a cached copy under way with its record.
  - *Expected effect* (study numbers, `Work/runs/agents/2026-11-30_combat1.md`): the exit's map (159-192 sectors, 1.6-1.8 s with seek on the all-in-one) and the entry's stage,
    pack and X045.BIN (about 1.2 s) from the second combat of a battle; copying 390 KB at 2-8 MB/s is 0.05-0.2 s. The first fill of the map is a synchronous copy of the
    same size in the load job (0.05-0.2 s without frames).
- **The cartridge map** (cart1, 6 Dec 2026, branch cart-map; `decomp/include/cart_map.h`, the one place every cartridge address comes from; nothing of it measured on
  real hardware). The 4 MB RAM cartridge: A-bus CS0, cache-through 0x22400000-0x227FFFFF, the cached mirror 0x02400000-0x027FFFFF; present when the ID byte 0x24FFFFFF
  reads 0x5C (`CART_PRESENT()`).

  | Range (cache-through) | Size | Name (`CART_*_ADDR`) | User |
  |---|---|---|---|
  | 0x22400000-0x2240FFFF | 64 KB | `GFS_DIR` | `BANK_DIR_ON_CART` (banks.h `BANK_DIR_CART`: GFS's directory table, when the builder finds the text banks too long for work RAM) |
  | 0x22410000-0x2241FFFF | 64 KB | `SPECIALS` | `OPT_SPECIALS_CART` (registry_specials.h `SPEC_CART_ADDR`: the Extended specials' cartridge steps 120 / 300 / 512) |
  | 0x22420000-0x22420FFF | 4 KB | `SPELL_ROWS` | the Extended Spells' rows: `OPT_EXTENDED_SPELLS` (registry_spells.h `SPL_BLOCK_ADDR`; the block's layout in the "Extended spells: the rows" note below; the file that fills it is phase 3) |
  | 0x22421000-0x224217FF | 2 KB | `SKILL_STATE` | the skill tree's state (planned) |
  | 0x22421800-0x224227FF | 4 KB | `SKILL_TABLE` | the skill tree's table (planned) |
  | 0x22422800-0x22423FFF | 6 KB | `BATTLE` | per-battle state: 64 units x 64 bytes, then the dead units' cells (planned) |
  | 0x22424000-0x2243FFFF | 112 KB | `CODE` | the code block (`OPT_CART_CODE`) |
  | 0x22440000-0x227EFFFF | 3.75 MB | `RC` | the read cache (`OPT_RAMCART_CACHE`: 1st.c `RC_HDR` / `RC_END`) |
  | 0x227F0000-0x227FFFFF | 64 KB | (free) | |

  Static asserts keep the ranges back to back, on 2,048-byte sectors and at the plan's sizes; the older users' own constants (`SPEC_CART_ADDR`, `BANK_DIR_CART`,
  `RC_HDR` / `RC_END`) are asserted equal to the map's where they are defined (no byte changes).
  - *Extended spells: the rows* (xs3, 6 Dec 2026, EXTENDED_SPELLS.md phase 2; `decomp/include/registry_spells.h`; round 93: cartridge-only). One block of 1,528 bytes in `SPELL_ROWS`, read through the
    cache-through address: +0 u32 magic 'SPL1' (the layout's version is in the magic; a new layout takes a new magic), +6 u16 N (the ids 74 .. 74 + N - 1 have a row, N <= 54), +16 the
    records (54 x 20 bytes in X002's layout, id 74 + i at +16 + 20 i), +1096 the extra rows (54 x 8: behaves as, animation spell, animation level 4 x 2 bits, flags: bit 0 split damage,
    bits 1-3 the after-hit status, 4 spare bytes; id 74 + i at +1096 + 8 i), the rest of the 4 KB free. `x002_spell_row` (X002 export 39, 0x0602C3C0) answers ids 74-127 from it
    (`spell_row_ext`): the cartridge's ID byte first (no cartridge: nothing of 0x22420000 is read), then the magic, then i < N, else spell 0's row (the id does nothing; the
    accessors say "behaves as 0, looks as 0, no flags"); ids 0-73 and 128 and up as before (the PD Standalone's 74-76 keep their rows at 0x0602FF00 until the data phase moves them into the block).
    The switch-on `x002_spell_row` is 100 bytes against the original's 32 slot (+68; the slot's other code moves: X002 packed 1,092 -> 1,004 bytes free). No loader yet: the file that
    fills the block (`spells_block.py`, one builder file read by `x002_main` as the specials block's is) is phase 3, so a phase-2 image has no block and every id past 73 does nothing.
    A variable shift in a header's inline function is a libgcc call (`__ashiftrt_*`): `spell_anim_lv` uses constant shifts, as the other registry headers do.
  - *0x22420000-0x2243FFFF was unused* before cart1: no C or tool names it (every spelling of the cached and cache-through addresses in the modules' C, LIB / LIBSYM, the
    per-scene C of S1 / S2 / S3 / PD, EFFECT.BIN's and 1ST's C, tools/: only comments, docs and the SF3X research copies); in a Definitive image's 313 code files the
    4-aligned words in the range are instruction pairs (0x22427204 = `mov.l r4,@r2; add #4,r2`), data, a jump thunk's literal half or 16.16 coordinates (X1LEMON's
    0x02430000 = 579.0 for `x022_obj_move_frames`), none an address. In Beetle (`emu/cart_watch.py`: the cart-watch core's read bitmaps for the master, the slave and
    DMA, a write bitmap and the execution coverage over the whole cartridge) a read-cache image read 299,180 and wrote 1,458,608 bytes of `RC` while booting and
    loading the owner's save, and nothing touched 0x22420000-0x2243FFFF; the full real-play runs are cart1's handover jobs.
  - *The watch's rule follows the map's owners* (ca3, 7 Dec 2026): `cart_map.h` has `CART_OWNERS_<range>` lines (GFS_DIR: BANK_DIR_ON_CART, SPECIALS: SPECIALS_CART, SPELL_ROWS: EXTENDED_SPELLS,
    SKILL_STATE and SKILL_TABLE: SKILL_TREE, BATTLE: none yet, CODE: CART_CODE, RC: RAMCART_CACHE, the free tail: the users of the shared `cart_setup()`, whose write and read-back it takes). `emu/cart_watch.py` reads them
    as text and the image's builder sidecar (`X.sf3sync.json` "switches", found from `--image` or the script's own arguments): a range is used freely when a switch that is on owns it, every other range must show
    no read, write or run (exit 3 otherwise). `--range` or no sidecar: the old fixed range. A new range's user adds its line there, not an exception to the test. The cartridge code test (`emu/cart_code_test.py`)
    uses the same rule.
  - *The code test's battle* (ca3): the owner's SFORCE33_03 file is the end of battle 82: two combats (the second leaves the Masked Mage at 1 of 46 HP), then by frame 3000 the game is in a field scene (where 49, 5: the unit stands in a town, "Julian searches directly ahead" on a B tap; START opens the options), no player's turn is waiting and 0 turn ends ran (no instruction executed in the module's export 4, nothing written to the block's log).
    X007 calls X013's turn end (export 4, `x013_export4` after the action, `x007.c` "after:") only when the acting unit is alive (+0x82 > 0), `x007_bosses_down() != 1` and ACTION[0] != 97, so that battle
    never reaches `x013_turn_end` (image X013 export 4 = 0x06080C90 in the packed layout, 0x06080F20 is the ORIG address; the built X013 holds the hook's literals: ID byte 0x24FFFFFF, 'CRTC', 0x22424000, the table entry 0x02424040).
    `emu/cart_play.py --hp-scale K` (SYNTHETIC aid, monsters' HP x K, as autobattle) lengthens it; `cart_code_test.py` passes 8: 9,000 frames, 1 turn end tested, the three sums equal (24,160), 856 cycles a call from the cached mirror, the cache-through mirror and work RAM-H alike in Beetle's model.
  - *A cartridge-only disc started without the cartridge goes back to the system menu* (ca4, 7 Dec 2026, owner's CRT1 B; branch cart-nocart). `s1st_cd_init`'s `CART_BOOT_CALL` (decomp/s3/1st.c) now ends `else if (CART_ONLY_USERS) BIOS_RESET()`: when `cart_setup()` returns 0 (ID byte not 0x5C, nothing written to the A-bus) and any cartridge-only item is on, the BIOS's reset vector at 0x0600026C (the one GFS's -23 and BANK_DIR_ON_CART already used) is called before GFS, the disc loader or the title run, instead of the readers meeting the empty A-bus later (the address error of the next bullet). `CART_ONLY_USERS = OPT_SPECIALS_CART || BANK_DIR_ON_CART || OPT_CART_CODE`: the builder's `CART_USER_SWITCHES` (catalog.py: CART_CODE, CART_CODE_TEST, SPECIALS_CART, BANK_DIR_ON_CART); options.h makes CART_CODE_TEST, EXTENDED_SPELLS and SKILL_TREE bring OPT_CART_CODE in, so they are covered. RAMCART_CACHE alone is NOT one (it checks the ID byte itself; the catalog's `cart_safe_without`): it still boots without the cartridge. With the cartridge in `cart_setup()` returns 1 and the new branch is never taken; with none of the switches the macro is 0 and nothing is emitted (a compile-time constant, byte-identical, `--ident`). 1ST's room with every cart switch on: 614 bytes free in all before, 622 after (the ca2 measure script, 1ST relinked alone; the layout shifts by a few bytes either way). Proof of the return: `boot_check.py --cart none --menu` (what the system menu looks like in the state: the next bullet).
  - *The Saturn's system menu in the state* (ca5, 7 Dec 2026; Beetle, the cartnc image without the cartridge; `emu`-side probe saved a state every 20 frames, high RAM dumped at the end). The game's 1ST runs to frame ~500, then the SEGA licence screen (frame 620, master PC 0x060023F6), the BIOS ROM (0x1D40..0x1FA2) and from frame ~860 the BIOS's CD-player menu ("Start Application", "Manage Memory"). The menu runs from CODE THE BIOS COPIED TO WORK RAM-H: the master PC is 0x06029E86 / 0x06033D44 / 0x06036050 / 0x060474DE / 0x0604DFE2 (varies with the frame's phase; a probe taken every 300 frames saw 0x06032CCE every time, which is only the vsync alignment) and never in the ROM again, so a "PC in the BIOS ROM" test cannot see it. Slave SH-2: still at the game's idle loop 0x06015832 (it is not reset). The game-state pointer MEM32(0x0602A054) holds 0x620380E4 (no address; before 1ST sets it it is 0x00000000 / 0xFE8BFE8B; the running title has 0x06030C50), MEM32(0x0600026C) stays 0x0000186C. The menu's own text table is in RAM at 0x060550BC: `Start Application ` x4 then `Set CD+G Channel Manage Memory Hide Controls Skip Backwards ...`, plus "Cartridge" strings (0x06055305, 0x060558B9); none of these is in the state of the same image with the cartridge (title, scene 1.1 at frame ~1580) nor in the old cart-all image without it (title reached at ~1100). `boot_check.py --menu` therefore passes only when, at three checks 120 frames apart, BOTH hold: the BIOS menu text ("Start Application " and "Set CD+G Channel Manage Memory ") is in 0x06000000-0x060FFFFF AND the game-state pointer is not an address in that range, and the title was never reached. A crash cannot pass: a game that crashed or hung before or after the state pointer is set has no menu text in RAM (the address-error handler's `bra self`, or the title's loop, leave the pointer valid or the text absent). Measured: cartnc without the cartridge PASS (from frame 840); cartnc with the 4 MB cartridge FAIL (title reached); cart-all image without the cartridge with a SYNTHETIC crash (frame 380, in 1ST's code, `mov #1,r0; mov.w @r0,r1` poked over the next two instructions: a word read at address 1) FAIL: the master PC sits in the address-error handler (vector 9 = 0x0600094E, PC 0x06000956) at all three checks, no menu text. (The owner's real skn1 crash needs the SFORCE33_03 play; the synthetic one is labelled so.)
  - *A cartridge image run without the cartridge stops in an address error when a special's name mark is shown* (skn1, 7 Dec 2026; Beetle, the ca2 Definitive image, no cartridge, the owner's SFORCE33_03 played with the AI flag: frame ~295 of the battle, in the first combat, the master SH-2 sits in the CPU address-error handler for good and the battle scene never ends; with the EXP aid or without). Evidence: the end state's PC is the handler's `bra self` at 0x06014224 (vector 9 = 0x06014200, the string "ADDRESS ERROR"); the stacked PC 0x060399C2 is in X003's text engine right after its word reader 0x06039124, which reads a u16 at the message stream pointer MEM32(0x0603B6E8); that pointer is 0x22424B91, odd (the state 5 frames earlier: 0x00206F94); 0x00000339 is on the stack. X003's message-address setter 0x06039160 turns the message 0x6B39 (a special name mark, SPEC_NAME_MARK 0x6800 + id 0x339) into `spec_name_open`'s answer from the cartridge's specials block: with no cartridge the block reads as the empty A-bus (0xFFFF a word, 0xFF a byte), so the names' offset and the row count are 0xFFFF and the address is 0x22410000 + 0xFFFF + 34 x 0x239 = 0x22424B91 exactly (0x339 is `spec_char_hi`'s two high bits read as 3 from 0xFF, with the class special's low byte 0x39). Whether a run meets one depends on the battle's course: ca3_nocart (the same file, no cartridge, a different frame history) never showed such a name and finished. A cartridge image is not a product without the cartridge (round 93: the builder refuses the Extended specials' cartridge steps, the Skill Tree and the code block on the no-cartridge target; `spec_block_load` only skips the load, the nine readers in registry_specials.h are unguarded), so skill_play's `--cart none` is refused (`--unsupported` runs it); the Skill Tree's own guard is proven in emu/skill_state_sh2test.py. `emu/skill_play.py` now also checks that the master PC is not in the handler and that the battle scene was left. Finding it: `emu/skn1_probe.py` saves states every few frames until the PC is in the handler; the stack, the literal at 0x06039124's pointer and the setter's code give the rest.
  - *The code block* (`CART_CODE`): `_CART.BIN` (`tools/decomp/cart_build.py`; file 1208 = `CART_ID`, after Battle Skip's, the PD Standalone's the next free id),
    linked to run at 0x02424000 (the cached mirror), loaded by `x002_main` right after the specials block (`CART_CODE_LOAD()`: 1ST's `s1st_load_file` 0x060124F4
    (id, 0x22424000), only when `CART_PRESENT()`). Layout: +0 magic 'CRTC' 0x43525443, +4 version 1 (u16) and the table's count (u16), +8 the bytes used, +16-+63 a
    run-time log (`CART_LOG(0..11)`), +64 the jump table (one cached-mirror address per `CART_FUNCS` entry, in that order), then the code and its read-only data; no
    .data / .bss (cart_build refuses them, and undefined symbols). A call: `CART_CALL(name, ret, (args))(...)`, an indirect `jsr` through table entry
    `CART_ID_name`, after `CART_CODE_READY()` (the ID byte and the magic). On the PC (`PLATFORM_PC`) the same source is the function itself (`CART_FN` = static
    inline from its header), `CART_CODE_READY()` 1 and the load a no-op: SF3PC never runs SH-2 code from a cartridge.
  - *Cost*: sh2emu (`emu/cart_code_sh2test.py`: the block loaded once, byte-identical, a 64-byte sum 8,224 from all three places) counts the same 650 instructions a
    call from the cached mirror, the cache-through mirror and a copy in work RAM; it has no bus timing. Beetle's cycles (`CART_CODE_TEST`, `emu/cart_code_test.py`:
    the free-running timer around 16 calls per place at each turn end, interrupts masked, and the core's cycle profile) are in cart1's handover. Real hardware:
    unproven (the A-bus wait states on an instruction fetch, the cached mirror's 16-byte line fills).
  - *Without the cartridge* (cart2, 6 Dec 2026, round 93): ONE shared set-up. `cart_setup()` (`cart_map.h`; called by `s1st_cd_init` before GFS whenever any of `RAMCART_CACHE`,
    `SPECIALS_CART`, `BANK_DIR_ON_CART`, `CART_CODE` is on; with all of them off nothing is emitted: byte-identical) reads the ID byte, and only on 0x5C does the Technical Bulletin 47
    sequence (the 1 written to 0x257EFFFE, A-bus set 0x25FE00B0 = 0x23301FF0, refresh 0x25FE00B8 = 0x13) and a write / read-back at both ends of the map's free top (0x227F0000, 0x227FFFFC);
    it returns 1 when the cartridge is ready, 0 for no cartridge (nothing written to the empty A-bus). `RAMCART_CACHE` then empties its cache (`rc_init`). Each user checks before its own use:
    `CART_CODE_LOAD` and `spec_block_load` (`SPECIALS_CART`) test `CART_PRESENT()` and do nothing without it; `BANK_DIR_ON_CART` (GFS's directory table is there) goes back to the system
    menu when the set-up fails, as GFS's own failure does (since ca4, 7 Dec 2026, every cartridge-only user does: next bullet). The builder REFUSES (a 'bad' plan issue, with the cartridge-target fix) every item that breaks without the cartridge on the
    no-cartridge target: a catalog mod with `cart_only` (unless `cart_safe_without`: the read cache, which only does nothing, keeps its warning), any item whose switches include one
    of `CART_USERS` (catalog.py `CART_USER_SWITCHES`), and an Extension step with `cartridge` (the specials list's 120 / 300 / 512). `emu/cart_setup_sh2test.py` runs the set-up and
    the specials block's check in the SH-2 interpreter with and without the ID byte. Still unproven on real hardware (the A-bus registers, the address check).
- **The Skill Tree's state, points and save block** (Skill Tree phase 2, st2, 6 Dec 2026, branch skill-tree-2; switch `OPT_SKILL_TREE`, cartridge-only by the owner's round 93; `decomp/include/skill_state.h`; nothing of it measured on real hardware). **What lives where:** the working state is the cartridge map's `SKILL_STATE` (0x22421000, cache-through, 544 of its 2,048 bytes; the rest is for the HQ abilities' once-per-battle flags, phase 6): +0 the head word 0x534B013C ('S' 'K', version 1, 60 characters), then 60 x 9 bytes, character c at +4 + 9 c: +0..+6 the first 14 steps' nibbles (a levelled step's level 0-4; a choice step's picked options, a bit each), +7 high nibble slot 14 and low nibble bit 0 `SK_STARTED` (the character's points are set), +8 the points left (0-255, one pool: SK1, SK2). The slots are `data/skills/steps.csv`'s (0-2 Friendship, 3-5 Magic, 6-8 Physical, 9-11 Personal / Class, 12-14 tree 5 = the sheet's I, J, K). A cartridge never written (power-on bytes) or written by another program has the wrong head: `sk_valid` clears it before any use. **Points** (`sk_gained`, always-inline, in `x031_exp_check` 0x0604D4F0 and `x033_exp_check` 0x06078D2C after `x03n_level_up` returns a result, so only EXP levels count; the level-ups X033's `set_level` runs for a joining character and a promotion's level-1 step give none): a started character +1 (cap 255); a character not started gets `sk_start_points` = level - 1 (record +19, the new level counts) + 9 once promoted + 19 after the second promotion (the owner's SK3 figures; the tier is X002 export 37 `x002_class_tier` 0x0602A1BC: class > 71 two, > 31 one), and is marked started. The same rule runs for the whole force at every load (`su_skill` op 2), so a loaded old game starts with its points and the next level gives exactly 1. `x002_new_game` (0x0602BBB4, X002; not X033's, which the Synchronology's bank entries run again) clears the state, a carried-in game's block is read after. **Save:** block id 4, version 1, u16 540 + the 540 bytes after the head (544 with the block head), the last block (after the storage block, the continuation record and the campaign block: `su_skill` op 1 in `su_save_body`; zeros without a cartridge, so a file's size never changes), mark content byte +16 (`SU_CONTENT_AT`) bit 0; `su_prepare_body` calls op 0 first (the block into the state by id and size, else the state cleared: an older game, an original file, a block of another size), `su_load_body`, `su_import_body` and `su_carry_body` call op 2 after X002's load / carry, so a carry-over from S1 to S2 to S3 keeps each character's steps and points (the COMPLETE file holds the block; an original file clears it). `su_skill` is an X039 helper (`HELPER(0x060C5A68)`, relinked layouts; `x039_map.json`). `tools/save_unified.py` BLOCKS['skill_tree'] = 544, `catalog.py` SKILL_BLOCK adds it to the save bar. **Not done on purpose:** a build WITHOUT the Skill Tree does not refuse a file with the content bit (it would change every build's X039; the documented "content bit the build lacks: refused" is not implemented for any bit), it reads the file as a plain game and its next save drops the block. `SKILL_JOIN_RANDOM` (the join setting, default Random, round 91) is read by nothing yet: the random spending needs the steps' table and the tab (phases 3-4); until then the points wait unspent either way. `tools/builder/skill_tree.py` writes `decomp/include/skill_tree.h` (the steps' kinds and tiers from `steps.csv`, the cost rows 1/1/2/2, 1/2/2/3, 2/2/3/4 and the choice option's 1, asserted to the 6 / 8 / 11 totals), and `recipes.with_skill_tree` writes the same text as `skill_tree_gen.h` into a build's own header folder. Tests: `emu/skill_state_sh2test.py` (the engine's own C in sh2emu with a mapped cartridge: points, save, load, carry, the force's points, no cartridge: 19 checks) and `emu/skill_play.py` (the owner's S3 chapter-1 battle file on a built image). `emu/cart_watch.py`'s old fixed range (0x22420000-0x2243FFFF, "proven unused") contained this state, so a Skill Tree image failed it by design; since ca3 the rule follows the map's owners (below).
- **The SKILL tab** (Skill Tree phase 3, st3, 7 Dec 2026, branch skill-tree-3; `decomp/include/skill_tab.h`; view only, nothing bought yet). **Where the code lives:** not an overlay `_SKILL.BIN` but function 1 of the cartridge code block (`_CART.BIN`, `CART_FUNCS` `skill_tab`, 1,096 bytes): the 4 MB cartridge is resident, so X017 needs no work-RAM load range while the status pages run (the spec's "measured first" range question disappears; the block calls only X003's export table, X002's two exports and four 1ST functions 0x06012FF8, 0x060139F8, 0x06013A80, 0x06013C38, which `cart_build.py` checks are pinned in the image's 1ST; no libgcc, so no variable shifts in it). A build with the block but without the Skill Tree gets a stub in that entry. `skill_tab(win, unit, mode, arg)`: mode 0 draws, 1 frees, 2 draws the tab name "SKILL" on the tab bar. **The X017 hook** (`#if OPT_SKILL_TREE`, ~54 lines of C): `ES_LAST` (the last tab) is 4 when `CART_CODE_READY()` and flag 0x103 (battle) is not 1 and the page is not an enemy's (`ES_LAST_BASE` is the old 3 / ES_FLAG 2), so the page-turn wrap in `x017_page_input` and the tab loop in `x017_page_part` part 4 (k = 4 calls mode 2) follow; `x017_status_page` has a `case 4` (close the friendship windows and the side windows as case 2 / 3 do, drop the cursor, `x017_page_clear` + `x017_page_head` for the name / class / LV, then mode 0); the sprites it makes are freed by mode 1 when the page leaves tab 4 (before the next tab's draw) and when the window closes; its own flag (u32 at SKILL_STATE + 0x280, 1 while shown, three sprite handles after it) is reset when the status page opens. **What it draws** (st5, 7 Dec 2026, to the agreed mockups M1-5 / M5-3 / N3, every number in screen pixels of the 320 x 224 picture, measured on the VDP1 command list: screen x = vdp x + 160, y = vdp y + 112): the head on ONE line (X017's `x017_page_head` draws only the name, at text y 18 when PAGE_MODE is 4; the block draws the class at x 140, "LV" at 214, the level's number field at 228 and, yellow, "PTS" at 260 and the points' field at 274; glyph top y 35), per tree a row at y 48 + 26 t with the tree's name at x 90 (yellow, text y = row + 6) and per step a 24 x 24 icon frame (the game's own, decompressed from X021's data word 0x06068000 to 0x060BE180, 1:1) at x 136 + 66 s with its gem stack 27 px right of it (the level marks, word 0x0606800C to 0x060BE000, COMPACTED IN PLACE by `skt_gem_texture`: rows 0 2 3 4 5 7 and columns 0 2-12 14 of the 16 x 8 texture, so the black inner ring is gone and the gem is 13 x 6 in a 16 x 6 texture, column 15 the mark's empty padding; four touching = 24, lowest level at the bottom), one X003 sprite command each (x017_image_out's fields) sharing three handles. **Sprite commands are placed by their CENTRE**: the command's x, y = the top left + half the texture size - (85, 14) in these screen pixels (text: glyph top = window y + 17, glyph left = window x + 86). The tab bar (mode 4) is drawn by the block: the translation's STATUS / MAGIC / ITEM (messages 0x99-0x9B, `x003_text_at`, widths by `x003_msg_width`) and the build's own FRIEND and SKILL (`x003_string`, widths 43 and 33), gaps of 9, the first at the translation's advance and offsets (packed in the argument): x 88-131, 141-177, 187-212, 223-265, 275-306 on every page, identical to M1-5. An X003 number field is as wide as its digits and a value is right aligned in it (the glyphs start at x + 8 for the first slot). The status page's `case 4` and the head are in X017; the real build relinks X017 (layout_fit: 4 bytes free at the end of the code) and fits, `hybrid.py --pack` alone does not (the slots are over by 28 bytes in page_head and status_page), as before this change. **The look is a placeholder** (phase 5 is the art). The roster Ref is taken as the engine's unit number (characters.csv refs 0-59 = Synbios, Dantares, Masqurin, Grace ...). **Real play (st4, 7 Dec 2026, the owner's SFORCE33_03 continued in the Scenario 3 town, 4 MB cartridge; `emu/skill_tab_play.py`):** (1) (replaced by st5: the squeezed tab bar and the cramped layout of st4 were never agreed; see above). (2) Sprite and text origins differ (see above). (3) Handles: the tab takes 3 (57, 58, 59 every visit), X003's command pool (256 nodes, 0x060C9000, free list head 0x0603C1C0) has 129 free on the SKILL tab (79 on STATUS, 74 ITEM, 78 FRIENDSHIP, 88 MAGIC), back to 256 after the window closes; eight tab visits and three window closes left no change. (4) Ref = unit number holds: records 0-30 carry the roster names, 31 and 40-59 the same people in the order of the roster in half-width katakana. (5) The unbought mark (0x060BE080) is dark red, a bought one (0x060BE000) bright red with white bars: distinguishable but close at 8 x 4. Host.read/write reach work RAM only: the cartridge is read from a saved state (beetle.load) and a SYNTHETIC write is made by patching the state's CART_EXTRAM LO (byte o at o ^ 1).
- **Re-reads at scene starts and combat exits (O85, 26 Nov 2026 p13d, CD-log read logs)**: ITEM_CG.DAT (to 0x002D0000) is
  read again at every combat exit on retail S3 too (battle 301: 14 reads, one a combat exit, `l_s3ret`): the original's
  own. The leader's sheet after the map at each scene start is the original's pattern too (retail S3: CBW07.CHP after
  HNSNOP.MPD; S1 on the all-in-one: CBW00.CHP from sector 8, 43 sectors, after its map), and a scene's .CHR is read at
  every entry of the scene. X017 is read once a scene start on retail; on the all-in-one a bank (re)load
  (`bank_load_block`: `bank_swaps(0)` and `bank_directory` close every idle load slot, `slots_forget`) comes between the
  old scene's last X017 read and the new scene's module set (X008 X013 X017 X021 X022), so X017 is read twice: needed
  when the banks differ (X017 / _S1X017 / _S2X017 are other files), the same file twice when the bank is re-entered
  (the all-in-one's story run, _S1X017 at frames 5,640 and 6,030, with the root and S1 directories and _BANK1 between).
- **Scene re-reads skipped** (`OPT_SCENE_REREAD_SKIP`, 1-2 Dec 2026, branch scene-reread; `decomp/s3/1st.c` RR_* macros and helpers; catalog Core > Quality of life "Faster scene changes", in the Definitive presets, off in the Base build; load study `Work/runs/agents/2026-12-01_loadbase.md` 4 and 6 fix 3; handover `Work/runs/agents/2026-12-01_reread_handover.md`).
  - *What is re-read* (`emu/reread_probe.py`: the tracing core's function-entry watch on 1ST's loader entries 0x06012238, 0x0601249C, 0x060124BC, 0x060124DC; the destination of every read into work RAM copied when the read is queued and compared when its load record is idle again; the Definitive all-in-one built from main d7ae4209, the nightly's `story_run` settings, `Work/tmp/reread/probe/q_*.jsonl`; the field scene windows are the load study's `Work/tmp/loadbase/win/m_*.win.json`, a read counts when queued from 150 frames before a window to its end; table `Work/tmp/reread/retable.md`): S1 42 scene windows, 18,568 sectors read into work RAM, **1,312 of them (7 %) onto a destination that already held the file's bytes**: the leader's sheet `CBW00.CHP` (to 0x002E8000, 43 sectors) 16 of 42 reads and the item pictures `ITEM_CG.DAT` (to 0x002D0000, 48 sectors) 13 of 39. S3: `CBW07.CHP` 5 of 5, `ITEM_CG.DAT` 2 of 2 (5 windows); S2 2 of 7 and 0 of 5 (7 windows, 5 of them combat exits). Nothing else was intact in any run: the maps (0x00290000: 3 to 13 reads of each, none intact, the scene before had loaded another), the town sets (`.CHR`, 0x00210000), the text banks (X5, 0x00200000) and the scene modules (X1, 0x0605E000) differ from the last scene's, except what the scene loader already skips (`x002_scene_files` modes 0 and 3 compare the file with `LOADED_X1` / `LOADED_X5` / `LOADED_CHR`: `XTOWNTST.CHR`, 181 sectors, is read once for a run of scenes that share it). The sheet and the item pictures are not intact more often because what happens in between loads other things there: a combat's unit packs (`X8PC..`, `CBP..CHP`) go to 0x002E8000, face sets and NPC sheets to 0x002D0000 (which is why `ITEM_CG.DAT` is read again after a conversation: X003's `s1st_load_file(0xE5, 0x002D0000)`). The load study's estimate (0.7 s up to 2 s a scene change) counted every earlier read; only these two files, and only one scene change in three, are the destination's.
  - *Only the leader's sheet is kept*. `ITEM_CG.DAT` is read after `x008_field` has queued it and the fade-in has begun (`s1st_queue_load(0xE5, 0x002D0000)` before `s1st_fade_in`, nobody waits): skipping it saves no black screen, and its passes lengthened the dark windows (an early version keeping both files: S1 213.0 -> 220.8 V-blanks), so it is not kept. The sheet's read is before the picture lights (`x008_char_sprite(c, 1)` after `s1st_load_wait`).
  - *The sheet's callback*. The read's callback is `x008_sheet_register` 0x060559D0 -> `x005_dir_register_sheet` 0x0603D258: it relocates each directory entry's two lists by the sheet's address in place, **once** (`x005_dir_register` returns after entering the id's slot when entry +16 is already above 0x1FFFFF). So the bytes that stay in memory are the callback's result, not the file's: a checksum taken before the callback never matches the memory later (found: the first version's skips never happened for the sheet), and a skip has to run the callback again, which then only enters the slots again (needed: a scene start has cleared them, `x005_export0`). Only a read with this callback is kept; any other read into the place (a combat's packs, a sheet loaded another way) ends the entry. The tracing core's write log over the S1 (90,000 run calls), S2 and S3 (50,000 each) story runs (`emu/range_watch.py 0x002E8000 0x002FD000`, `Work/tmp/reread/probe/watch4_*.txt` and `.pcf.json`): the writers of the sheet's place are 1ST 0x0601E874 (the loader's copy loop; 558,483 writes in S2), X005 0x0603D152-0x0603D18E (the relocation) and, in combat windows only, `s1st_decompress` 0x0601300A-0x060130BA and X014 0x06094DAE-0x06094DFE; in no field scene window anything else.
  - *The state and the check* (`s1st_load_cb` 0x06012238, `s1st_load_job` 0x06011CA0). `RR_TAB` 0x060FC480, one entry of 20 bytes (`docs/RAM_SLACK.md`): +0 the **key** of the last sheet read into 0x002E8000 (`rr_key`: the directory entry's two words at `*0x06024618 + id * 12`, the disc address and the size, so another bank's file never matches, the byte offset and the length, folded with `x * 0x01000193 ^ next`; a whole-file read's length is the directory's size), +4 and +8 a Fletcher pair over **every longword** (`a += w; b += a`, `a` started at the length: a change of one word, or a swap of two, shows), +12 the state (0, the address of the load record whose read will be summed, or 2 valid), +16 a **sample** of the same kind folded to one word (the first 512 bytes, the sheet's directory where X005 writes, and every 16th longword after). All passes read through the cache-through mirror (0x20000000 +): no cache purge, no stale line.
  - *Registering* (`rr_decide`, from `s1st_load_cb` once the record's fields are set): a read into the destination with the sheet callback writes its key into the entry and its own record's address into the state; any other read into the place ends the entry (`rr_touch`: `to < 0x00300000 && to + length > 0x002E8000`, whatever the destination; `RR_MAXLEN` 0x18000 keeps longer files out). `s1st_load_job`, when the record's bytes are all in (`bytes >= rec +12`), runs the callback and then `rr_done`: if the entry is pending on this very record (an earlier read of the destination finishing later leaves it alone) it takes the whole pass, the sample and the state 2.
  - *Skipping* (`rr_decide`): the entry's key equals the new read's, its state is 2, the sample and then the whole pass agree, **no queued or running load record is of the same file or overlaps** `[to, to + length)`, and a stream under way in the file's load slot is this read's own read-ahead (its sectors left equal the read's sectors). Then the record is made as for any read (queue order and callback order kept) but marked `rec +28 = RR_MARK (3)` with its length set, and no file system call is made. `s1st_load_job` takes such a record at state 2 as started without GFS (`RR_IF_NOT_SKIP`), reads it as done at once (`RR_GFS_STATE`: stat 0, bytes = `rec +12`), does not stop for an idle GFS (`RR_ACT` in the `LOAD_STOP` test), skips the slot's sector subtraction (`RR_UNLESS_SKIP`) and runs the callback. When the file's slot holds the read-ahead that `x008_char_sprite(c, 0)` left (`s1st_load_part(id, 0, off, bytes)` before the map is waited for) the slot's file is stopped and closed (`gfs_1A344`, `gfs_close`, as `s1st_load_drop` does). Any doubt (a sum that differs, a record in the way, another file's stream) reads the file as before.
  - *Read-aheads* (`rr_ahead`, first thing in `s1st_load_cb` after its waits): a read-ahead (no address) whose key matches the entry (state 2, same sample) is not started (returns 99, the no-address value), so the drive makes no seek for it; with RAMCART_CACHE on its virtual read-ahead is dropped (`RC_VDROP`). It is decided by the sample alone. **Do not decide it by anything weaker or staler**: the first versions read the pass through the cache after a purge (CCR = 0x11, as `sgl_cache_purge_all` does) and Beetle gave stale lines, so read-aheads were skipped for sheets that had changed; the read that followed then started without its read-ahead (+17 frames in 26 of 41 S1 windows, the work of `x003_export0` / `x006_export0` that the read-ahead overlapped) and the dark windows grew by 16 V-blanks. With uncached reads the read-ahead skipped is always the right one.
  - *With RAMCART_CACHE*: `RR_CB_CHECK` runs before `RC_CB_LOOKUP`; a skipped read makes no cache lookup, no slot and no cache entry; a read that is not skipped goes the cache's way (a hit is a copy from the cartridge; the job sums its completion like any read's).
  - *Cost* (the engine counts every pass in FRT ticks, 128 cycles each: `RR_CNT` +8..+23; `emu/rr_counters.py`, `Work/tmp/reread/cnt2_*.txt`): a pass over the 21,600 longwords of the 86 KB sheet takes **14.75 ms** (422,000 cycles: 20 cycles a uncached longword; 8 passes in the 50,000 run calls of S3), the sample of 1,500 longwords **1.47 ms** (14 passes); a scene change that skips the sheet pays two samples (read-ahead, read) and one whole pass, about 18 ms, one that does not pays the registration's whole pass and sample, about 16 ms (S1's dark windows that read the sheet were 0.7 V-blanks, 12 ms, longer than the control's). A read of the sheet is 42-45 sectors (0.3-0.45 s with its seek).
  - *Room*: with the switch on, 1ST's `s1st_load_job` 696 -> 1,244 bytes and `s1st_load_cb` 632 -> 1,752; the packed build keeps neither as the original's code, so, as with RAMCART_CACHE, the relink builds 1ST (`banks_build.py`: "not packable with the switches (relink builds them)"). `fitcheck S1 S2 ALL --off --ident` and `fitcheck ALL --enable retail-debug-mode --sync` pass (35 switches-off packed modules equal the nightly baseline; `Work/tmp/reread/fit1`, `fit2`). State: 56 bytes at 0x060FC480-0x060FC4B7 (`RAM_SLACK.md`: no read and no write there in 90,000 / 50,000 / 50,000 run calls of S1 / S2 / S3 on the Definitive all-in-one after the boot's logo copy).
  - *Result* (`Work/tmp/reread/lb`; control `k` = the same source with the item off, built beside it, equal to img_main to 0.1 V-blank; probes and records by `emu/rr_wrap.py`): field scene windows, dark V-blanks, control -> with the switch, matched windows: S1 213.0 -> 208.9 (41 windows; the 15 that skip the sheet are 12.3 V-blanks, 0.21 s, shorter, the other 26 +0.7), S2 249.1 -> 244.0 (7; 2 skip: 20 V-blanks, 0.33 s), S3 264.8 -> 261.2 (5, all skip: 3.6, 0.06 s: its black screens wait for other files). Same scenes in the same order (45 of 45, 10 of 10, 7 of 7 scene / battle windows), no fault; the one-room cases (s1, s2, s3, sync, load2, load3) pass; the Synchronology run reaches 2 switches as on main. Skipped reads verified: 17 (S1), 4 (S2), 6 (S3), 2 (the sync run) and, with RAMCART_CACHE on and the 4 MB cartridge, 17 (S1) and 7 (S3): each region compared with what the last read of its key left (callback applied) or the disc's file (`ok`), 0 wrong. A skip saves less than the read's 43 sectors because the read overlapped the map's (the read-ahead) and `x006_export0`.
  - *Not done*: the maps, the town sets and the scene modules are not kept (one place in work RAM-L holds one file; a second copy would need room that is not there: `2026-11-30_combat1.md` LD4). The item pictures are not kept (no black screen to save). A skip changes the timing of the queue's other files by milliseconds, and so the random numbers a scene draws: allowed (the user, 29 Nov 2026); songs start at the same points (no music request is touched).
- **Unpromoted themes resident** (P12, code + states + Beetle, 25 Nov 2026; `decomp/s3/1st.c` UNPROM_*). Why only the
  all-in-one paid: the S1 / S2 Standalones don't have Unpromoted Audio (catalog `tp-sc3-unpromoted-music-fix` applies to S3:
  "not available for this template"), so their unpromoted characters play the table's promoted track (0x02 / 0x04), resident
  in SEQ bank 2; the original S2 had 0x01 / 0x03 resident too (S2's SOUND.DAT bank 2 = 8 songs, #0 / #1 these two). S3's
  SOUND.DAT replaced them with its own 0x0A (the tier-2 track) and moved them to STAFF.SEQ #0 / #1, group 28 (file 0x1B6,
  TON index 3 = F_HONE.TON 0xDD), so on S3's layout (every build's) they load from the CD into SEQ bank 3, evicting the map's
  group. Songs #0 / #1 use tone bank 0 only (SOUND.TON programs 2, 6, 9-14), so F_HONE.TON is not needed for them.
  - **Sound RAM room** (64-byte blocks over 1,321 saved states of S3's engine: Work/runs/scenes, Work/states/s3jp,
    Work/banks/test, Work/tmp/s2rules, the user's GS-9203 states; `Work/tmp/p12/sscan.py`): zero in all only 0x00580-0x006FF,
    0x06A80-0x06FFF, 0x08E00-0x097FF, 0x09D80-0x09E7F and **0x0A080-0x0AFFF** (3,968 bytes; the 12 Nov line above, "no 1 KB of
    sound RAM zero in all", came from another state set). Every SEQ / tone area's tail is under 1 KB (SEQ banks 0-2: 2, 27,
    32 bytes; tone bank 0: 380; bank 3 after C32.SEQ: 366; tone bank 2 after CELLO2.TON: 912). 0x7E000-0x7FFFF, past X039's
    voice ring (0x7C000-0x7DFFF), is not free: PCM-like sample data in 1,221-1,233 states (the movie players open their stream
    with 0x25A70000).
  - **0xA000-0xAFFF is the driver's area-list room** (its header's area table: (0xA000, 0x1000)). The start-up copies the
    map there (0x404 bytes: 10 entries and the end entry, then zeros); command 08 (sent only by `s1st_sound_init`, with list 0) copies list 0's
    256 bytes, 0xA000-0xA0FF, to the active map 0x500 (`area_activate`, decomp/drv68k/lv1_a.c, the same in the original);
    nothing else in the driver (original or C build: code and BSS in 0x1000-0x6FFF, work area 0x7000-0x9FFF, the stack below
    0xA000) or in the SH-2 code addresses 0xA100-0xAFFF. Command 06's quirk would clear to 0xABFF, but no code sends 06.
  - **The fix** (with OPT_FIX_UNPROMOTED_MUSIC): `s1st_sound_init` adds an area-map entry {kind 1, id 4, 0xA500, 2,744} before
    the end entry (in SOUND.ENV's buffer, 0x060A7E00, before the start-up copies it), and after SOUND.DAT reads STAFF.SEQ's
    first 2,744 bytes (its header and songs #0-#1; song #2 starts there, which it checks) to 0x060A0000, sets the count to 2
    and copies them with `sl_area_load` (kind 1, id 4: sound RAM 0xA500-0xAFB7, the entry's ready bit set). The pump
    (`s1st_sound_pump`) takes a request found in group 28 with song 0 or 1 as resident when bank 4's count word reads 2:
    group 0's path, SEQ bank 4, started at once; the loaded group and TON stay. A state from an older image (bank 4 not
    made) falls back to the CD path. Switch off: unchanged.
  - **Measured** (the all-in-one with the Synchronology rebuilt, the sync run's S2B1 on the CD-log core, as the loadtime
    report): a player's combat 90 f entry + 106 f exit = 196 f (n=4; before 127 + 164 = 290 f), the enemy's 207 f (n=1),
    S2 Standalone 199 f, original S2 193 f; the reads at a player's entry are the stage, the model and X045 only, at the
    exit ITEM_CG.DAT only. At each request of 0x03 the pump made it current the next frame, the loaded group (20,
    S2COMN1.SEQ) and TON stayed, and the driver's song player 0 (0x9900, header long +0x10) ran 0xAA10 = bank 4 + 0x510,
    song #1; the active map's entry 10 read {0x1400A500, 0x80000AB8}. The boot reads STAFF.SEQ's 2 sectors after
    SOUND.DAT: +16 frames once at power-on.
- **Unbroken Music** (code + host model + Beetle, 26 Nov 2026; options.h UNBROKEN_MUSIC / UNBROKEN_MUSIC_BATTLE, `decomp/s3/1st.c`
  um_*, X007 x007_battle). **What a combat does to the music in the original:** x007_battle saves the map's id
  (s1st_128C8: 0x0602190C = SND_CUR(0)), sends 0xF2 (player 0 faded to 3/4) before the fade to black, and after x013_combat
  queues the attacker's song (`x007_unit_sound`), which the pump starts on song player 0 in the map's place (a group that
  isn't loaded is read into SEQ bank 3 first). X014's level-up sends 0x00 (players 0 and 1 stopped) and jingle 0x106. After
  the scene: 0xF2, 0xFB-0xFD (players 2-7 stopped), the post-combat hook (SCENE_HOOK(7)), then 0xF9 starts the saved id
  from its first event (its group read back when the combat song took bank 3); when the hook ends the battle (res != 0)
  no 0xF9: the combat song plays on into the next scene. The pump runs on odd frames and takes the effect queue first.
  - **The driver keeps a paused song's place.** Command 03 (`cmd_song_pause`, player_command 0x10: a running player only)
    sets the player's held bit (+0 bit 6), releases its notes and leaves its record (0x9900 + 96 n) and its 16 channel
    records (WORK + 0x200 n) alone; the player tick skips a held player. Command 04 clears the bit and the sequence goes on
    from the same read pointer (its stream record: the original driver's 0x5260 + 0x20 n, the C driver's
    drv_seq_streams, +0 the read pointer). A start (01) on a paused player is a normal restart (case 3: notes freed, then
    started). So a song can wait on player 0 while player 1 plays another.
  - **The switch:** X007 queues UM_BEGIN (0xEE) before s1st_128C8, UM_END (0xEF) before 0xF9, UM_OVER (0xED) when the hook
    ends the battle (ids no table lists; the custom-song range now ends at 0xEC). 1ST's pump keeps a state in sound RAM
    0xA4F0 (and SND_GROUP at UM_BEGIN in 0xA4F2): sound RAM's area-list room past the 0x404 bytes the start-up copies,
    below P12's bank 4 (zero in all 1,321 states of P12's scan, read by nothing; the start-up's clear of 0xB000 bytes
    resets it). Armed, the scene's first music id (or 0x00) holds player 0 and starts the song on player 1 (priority 3,
    its table volume); held, 0x00 stops player 1 only, 0xF0 / 0xF2 / 0xF3 act on player 1, a jingle's end leaves player 0
    held, 0xF9 counts as UM_END. UM_END: player 1 stopped, then player 0 let go at level 1 and faded to its volume
    (command 05 rate 1, as 0xF1's fade-in). A combat song from a group that isn't loaded is read into bank 3 (and its
    TON) as the original does, the callback (s1st_song_start, its argument's top byte the id) starting it on player 1;
    at UM_END the group loaded at UM_BEGIN, when it lists the map's id, and that group's TON are read back to the same
    addresses and the callback (top byte 0xFF) lets player 0 go: its pointers point at the same bytes again. UM_OVER:
    player 0 stopped, the combat song lingers on player 1 until the next music request or jingle. The component
    (UM_THROUGH): music ids and 0xF2 / 0xF3 dropped, 0x00 stops player 1 only, jingles hold and let go player 0 as anywhere.
  - **Measured** (the all-in-one with the Synchronology and P12's options, built twice: Unbroken Music, and with the component
    too; the sync run to S2B1's end on Beetle, 23,000 frames, with `Work/tmp/unbroken/um_wrap.py` (the music queue every frame,
    sound RAM every 4 frames around each scene) and `um_check.py`): S2B1's 5 combat scenes, its map song 0x32 (S2COMN1, SEQ
    bank 3, group 20). **Unbroken Music:** each scene's song played on player 1, 0x03 four times from bank 4 (header 0xAA10:
    P12's resident theme, so Unpromoted Audio's songs still play) and 0x05 once from bank 2; player 0 held (flags 0xC0, status
    3) for 300-750 frames with its stream read pointer fixed (0x6AE97, 0x6B268, 0x6B482, 0x6B6D3, 0x6B6C4); after UM_END
    it ran on from the same pointer in all 5, its level 75 (0xF2's 3/4) set to 1 and faded up (5, 10, 17 ... 71 over 47
    frames, to 100). The original's 0xF9 starts the song again from its first event. **The CD path** (SYNTHETIC: bank 4's
    count word set to 0 at frame 2000, as a build without Unpromoted Audio's bank 4, the S1 / S2 Standalones): 0x03 read
    STAFF.SEQ into bank 3 (the loaded group 20 -> 28 -> 20) and played on player 1; at UM_END S2COMN1 was read back and
    player 0 let go 92 frames later from its held pointer (0x6AE97; 0x6B263 -> 0x6B268, one event on; 0x6B40D: the note
    there, then the 0x81 reference after it), faded 7 -> 78 over 48 frames. **Continues through battle:** no song on
    player 1 in any scene (0x03 / 0x05 queued and dropped), player 0 never held, its pointer moving through each scene
    (22-63 values a scene) and its level 100 throughout. No level-up came in the run; the host model
    (`Work/tmp/unbroken/harness`: the pump, `s1st_song_start`, `s1st_sound` and the um_ helpers cut from 1st.c and compiled
    for the PC against a model of the 8 players and 1ST's load queue, with S3's tables) covers it: X014's 0x00 then 0x106
    leave player 0 held to UM_END (the component: held for the jingle only, as on the field), UM_OVER lets the combat song
    play on until the next request, and a combat song equal to the map's id leaves the map's song playing until a stop
    holds it.
- **Unbroken Music, Continues in towns** (code + sh2emu on the function, 3 Dec 2026; options.h UNBROKEN_MUSIC_HQ / _BLACKSMITH / _PUB / _CHURCH,
  X002 `x002_town_song` (round 84: places by song), X018's four rows). **What a scene change does to the music in the original:** x002_main's scene loop sends
  no music command at a scene's end (only 0xFB / 0xFE: players 2 and 1 stopped; slot 0, the map's song, is not touched); the
  arrival sends the new row's music id (row +8; `s1st_sound(row + 8)` then the pump, unless flag 0x11A) and 1ST's s1st_sound
  drops a music id equal to the song playing (SND_CUR(0) = 0x06023850). So a town scene and its HQ / church / smithy / pub
  scenes, which carry their own ids (HQ rows on S3HONJ.MPD 0x1C, churches on S3CHUR.MPD / DECHA.MPD 0x13, ...), switch songs at
  the door and the town's song starts from its beginning on the way back. With a place on, the arrival at that place skips its
  own request while another song plays; on the way out the town row's id equals the song still playing and is dropped. A scene
  script's own start of a place's song follows the same rule since um3 (3 Dec 2026, TM1 "anywhere that plays them": the request
  itself is gated, below). The place of
  a scene (round 84, TM1-TM3): the song its row starts (+8): 0x1D Blacksmith, 0x1E Pub (the owner: "wherever music 0x1D plays"), 0x1C HQ,
  0x13 Church, so the same on all four discs and in every scenario bank (rows read through 0x06030260). Measured from the discs' scene
  tables (Work/data/<disc>/scenes.csv): S1 HQ 9, Blacksmith 1 (X1SHOP_T, the test scene), Pub 2, Church 9; S2 13, 1, 2, 12; S3 17, 4,
  1, 10; PD 0, 1, 0, 0. Songs started by a scene's script (S1 X1MY_RM / X1RINOIN 0x1D, X1RINO / X1YAKA3 / X1BTL117 0x1E, X1EKI 0x1C,
  X1BTL115 / X1BTL26 0x13, S2 X1B_ROYA 0x1D, X1EV210 0x13, S3 X1FNKA01 / X1FNKA6 0x13: literal `s1st_sound_cmd(0x1C/0x1D/0x1E/0x13)`
  in the per-scene C of the four discs, searched with git grep over decomp/s1 s2 s3 pd scenes; S3 and PD have no other literal, and the
  variable calls pass jingles 0x103/0x107, battle songs or the PD sound-test table) are not arrivals: **1ST's s1st_sound (0x060128E8)
  drops a request for 0x1C / 0x1D / 0x1E / 0x13 (`s1st_town_keep`, in the same section after s1st_sound_off, 144 bytes) when that
  place's bit is on, a song plays on slot 0 (SND_CUR(0) != -1) and no battle runs (flag 0x103: a battle cutscene's 0x13 / 0x1E keeps
  its own request). So rows (x002_main) and scripts (any caller, also data-driven ones) share one rule, at the song start. A game loaded in a church (nothing playing, SND_CUR -1) plays the
  church's own song, or with the Church on the song of the town it leaves to: the first warp of exit 1 (or 63) in the scene file's
  warp table (header +0x18, pointer 0x0605E018, read at arrival after the scene file's load wait; measured in the real-play state b10: the
  section of scene 44 decodes equal to warps.csv) whose guard flag is clear, whose scene has no battle id and does not start a place's song (Foothill's church leads first to X1MAYA2, the
  Smithy's 0x1D: skipped, the next exit-1 warp is taken).
  (r85 TM5, the owner: "assuming this only covers buildings within towns") **S3's event scenes are no town buildings.** Measured from
  Work/data/S3 scenes.csv, entries.csv and the per-scene C: X1FNKA01 (file id 0x24A; rows 44 and 45, place "Opening") and X1FNKA6 (0x24B; row
  110, place "Guarder") both run on the one map FNKA01.MPD (map id 0xDA, 15 entries on it, not a building map: the real HQ room of the same
  places is the separate scene X1FNK1_J / X1FNK6_J on S3HONJ.MPD, rows 46 / 111); their scripts start 0x1C at entries 12 and 14 and 0x13 at entry 2
  (`s1st_sound_cmd`, x1fnka01.c:58, :80, :152; x1fnka6.c:72, :120) as the cutscene's mood, and row 45 starts 0x1C for the same map. X1KANSHO (0x260,
  row 165, place "Dormant Village") is the character viewer / gallery on BLACK3.MPD (a black screen, no town; ENGINE_NOTES "kanshou start").
  So the rule skips them: `CFG_TOWN_EXEMPT(x1)` (config_page.h, the scene row's file id at +2: 0x24A, 0x24B, 0x260) in x002_town_song
  (the row start of 45 and 165 keeps its own song) and `CFG_TOWN_EXEMPT_SCRIPT` (0x24A, 0x24B) in s1st_town_keep (the current scene's row,
  0x06030260 + 16 x the scene id at game state +16), so these scenes' script starts play. No other disc has a file id above 0x242, so no S1 /
  S2 / PD scene meets the test. Not exempted: the real HQ rooms X1FNK1_J / X1FNK6_J (S3HONJ.MPD buildings), X1HNKO00.
  X002 has no data room: the helper is compares only (a jump table or switch conversion put a .rodata in the module: the helper
  carries `optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests")`), placed in the dead tail of x002_recompute's slot
  (0x0602AB00 + 1348; its C 984 bytes, 968 with EXTENDED_SPECIALS). The player's four choices are bits 4-7 of game state +0x118
  (Text Pause's byte, the nibble CFG_MUSIC_TOWNS was reserved on), each XOR the build's default so 0 is the default; X018's rows
  use the original-byte kind (no +1) with the default in the row's [2] and two XORs in the page's read and store.
- **The queue's stall inside a combat scene** (12 Nov 2026, Definitive S1 battles 107-109 on the decomp engine; the
  same on unified131): X014 queues its model and stage files with no address before reading their parts
  (`x014_preload`, export 0, and `x014_stage_queue`: 1ST seeks the file and sets its whole length reading, so its
  sectors stream into the CD block's 200-sector buffer as read-ahead). When that read-ahead passes 200 sectors
  (a combat of X1BTL109 at about frame 14,400 of the test run: X8PC739 52, X8PC01X 142, S1's stage 33) and another file's read comes first in the queue
  (the combat's sound bank F_HONE.TON to sound RAM, callback 0x060128B4), that read gets no sectors: GFS has
  nothing it can serve, the processor sets 0x0602154C on the read and X014's steps only poll its state (1ST
  0x060121B8): black picture for good. Nothing in S3's engine lifts it; closing the files only read ahead after 30 paused frames does (`OPT_FIX_CD_STALL`, `BUGS_AND_FIXES.md` §1).
  (Beetle, 17 Nov 2026, the all-switches sweep: synthetic, both sides AI-led) **S3's own battles meet it too**: X1BTL327
  (row 30) with the original 1ST, a combat at frame ~3,850: open files 0x333 (119 sectors read ahead: the model X014
  waits for), 0x2AB (21), 0x32E (68), 0x1B6 (11), 219 in all; the read first in the queue is 0x1B6's (21,526 bytes,
  callback 0x06012814), X014's header read of 0x333 (model step 2) behind it; the same from the same state with the
  switch-free X014 and image. FIX_CD_STALL's rule would drop 0x2AB and 0x32E (read-ahead only).
- **The file system entered from the frame interrupt** (13 Nov 2026, Definitive S1 battle 0x20, traced with the
  write-watch core, `tools/README.md`): 1ST's load job (0x06011CA0) runs from the frame interrupt (SGL's user
  function 0x0600433C) and calls GFS (the server, the read state, the next read). 1ST's own load calls hold
  0x06021548 (busy) over their GFS calls, so the job skips the frame; X014's file-size check (0x06094660: open, size,
  close) and X044's twin don't. GFS's CD command queue has one slot per kind (+0x338 the drop-sectors slot: state,
  partition, position, count) and a submit writes the state before the values (0x0601E848, the original's order): the
  interrupt came in between, its wait drove the slot's old request (drop 23 sectors of partition 2, which held 11; CD
  command 0x62 refused with WAIT on every pass) until the pump's time-out (0x30000 passes, 174 a frame here: about
  1,130 frames of a frozen game), and the time-out's reset (0x0601F998) clears all 24 partition-in-use flags while the
  open files keep their numbers. The next opens took partitions 0 and 1 again: 0x577 (_SF0235) and 0x317 (X8PC00X)
  shared partition 1, X014's drop of 0x317 after its model reset that partition (0x48) with 0x577's 21 read-ahead
  sectors in it, and 0x577's read waited for sectors the drive (paused on 0x317's range) never sent: 1ST's "CD READ
  ERROR!" every 300 frames. GFS handle (0xA8 bytes from 0x060231EC): +0 in use, +0xC the file id, +0x2C the
  partition, +0x34 the filter; the CD server's block (*0x06029DA4 = 0x06022658): bytes 0-23 the partitions in use,
  24-47 the filters, +0x3C the time-out count. Option `FIX_CD_STALL` (BUGS_AND_FIXES §1) has the two checks hold busy.
- X003's message window waits for ever while the screen is faded out for a combat scene (X007's change-over), so a
  message from that stretch can only show once the map is back (X007's call of 0x060568B0 at 0x0605AB28).

- **From the decomp** (`decomp/s3/x014.c`, all 406 functions, 28 Oct 2026; its slots in SCENE_API 4.6):
  - *Record pools*, each a fixed array with a free mark and a debug-screen line when full: sprite effects (170 x
    0x54 at *0x0609A36C, "Empty SPREFF Work"; bursts, smoke, glints, embers, rising sparks, dots, drops, beams,
    ribbons, streaks, shards, each a per-frame function and an end frame), per-model effects (32 x 40 at
    *0x0609A550, "Empty PC_FUNC Work": {model, step, state, delay, frames}; the hit flash, knockback, fall and
    vanishing, the camera's swinging point, smoke and embers on some monsters), part records (110 x 0xA4 at
    *0x0609A554, "Empty USR_OBJ Work": child, sibling, item list, position, scale, the turn as a quaternion, three
    tweens) and items (146 x 56 at *0x0609A558, "Empty PART Work": number, polygon list, next, placement).
  - *Model files*: a 0x800-byte header (four parts' {offset, -, size}: texture table, packed textures, model data,
    animations; then the loadable animations {id, offset, size} to -1) read by an 8-state step (0x06094A10, state
    *0x0609A524). Textures go to the model's VRAM (+0x1C) through slots +0x50 + 1 on (past 199 from 0x12B);
    model data holds the variants (a weapon's, the aura's: variant 1) and the part stream: 0xFE ends a level,
    0xFD opens a child, any other byte is an item of that number (0 and 0x80 a polygon list, 48 and 0x81 a placed
    item with 10 words, others a point with 3). Points 9, 1, 32, 16, 17 and 48 are kept in the model as drawn
    (+0x90..+0xD4: the camera's and effects' anchors); 16 and 17 are the hands, whose positions frame to frame make
    the weapon trail (a beam every other frame).
  - *Animations*: per part a 64-byte track (key counts and frame tables for position, turn and scale; turn keys
    16-bit quaternions x 4), tweened between keys (the turn spherically, 0x060963F4); events per animation {frame,
    kind} set the model's flags (0 and 1 the next swing, 4 and 5 hits, 6 a hit, 7 dust, 8 an end, 22-29 the glow
    switches, others with a high byte a sound). Loadable animations are packed: two interleaved 16-bit channels of
    zigzag deltas against a linear prediction, values from a bit stream with a unary-prefixed length (0x06099D24).
  - *Camera fit* (exports 87-90): up to 8 points with radii, two view angles; the screen edges' angles at the
    focal length *0x060FFC68 (half-widths 140 and 64), the points' extents against each edge, a position where all
    show (0x0609D4E0) and a target a quarter focal length on (0x0609D4D0).
  - *Ghostly models* (+0x10A: 0x203F kind 1; 0x208D-0x208F kind 2): an aura mesh of 8 rings (12 or 32 points)
    rebuilt every frame from the frame counter, its normals made once. Gold and silver weapons: items 0xFD and 0xFC
    recolour the weapon's part 0x80 (the debug labels "kinkin" and "gin"). A stage-less side stands on a 15 x 14
    floor of quads with an animated texture by terrain (0x060932F0).
  - *Oddities in the original* (kept in the C): the horizon's screen point (0x06090630) is read uninitialised when
    the point lies behind the near plane (the first frame of a scene): from the frame task it holds the r12 and r11
    the task's caller left, pushed there by 1ST 0x06014354 (the debug number, called just before), so the line
    scroll is set from a register (the C's frame differs: other leftovers); a model's textures
    past 0x1C000 bytes go to the second VRAM area from the start of the unpacked data again, not from 0x1C000
    (state 4); new keys' turn flag is set to 0xFE whichever way the quaternions' dot product points, so the "take
    the short way" branch never acts (0x0609664C, 0x06097030); export 23 moves a model's lists by the byte
    difference x 24; a new first child takes the old first child as its own child (0x0609870C; only ever used on a
    part without children).

## The options menu (X018) and the config bytes (code, 27 Oct 2026)

- X018 export 0 (0x060895C8) is the options menu. Its items (labels 0xFB + item, help 0x106 + item) and game-state
  bytes: Message Speed +0xFC (values 0x113-0x116; X014 reads & 3), Message Shadow +0xF8, Window Colour +0xF5,
  Brightness +0xF6, Transparence +0xF9, Sound +0xFD (0x117 + value: 0 Mono, 1 Stereo), Voice +0xFA, Auto
  Camera +0x11B, Battle Guide +0x11D, Battle Message +0xFB (X014 leaves routine messages out when 0), and
  Battle Difficulty (flags 0x11C and 0x11D: 2 x 0x11D + 0x11C; offered while 0x060214D1 is set).
- The sound output follows +0xFD in four places: X018 0x06089CC8 (the item changed), X032 0x0608A288 (a save
  loaded), X033 0x0607828A (new game) and X002 0x0602C8E2: sound command 0xF4 (stereo) when 1, 0xF5 (mono) when
  0. A new game sets +0xFD from the Saturn's own setting (bit 0x200 of *(*0x06004F10 + 0x10): mono -> 0).

### X018 from the decomp (30 Oct 2026; `decomp/s3/x018.c`)

All 12 of S3's X018 functions (0x06088000, file 0x1D4, 9,576 bytes; X014, X017, X032 and X035 share the address)
are in `decomp/s3/x018.c`; the code is 0x06088054-0x06089F00. The field's options button (game state +0x110, Start in
the default config; X008's region word 4) loads X018 over X017 and runs export 0, or in debug mode (0x06023A1E) X003's
debug menu, whose Cfg, Flg, Snd, Prm (with X033 loaded), Itm and Scn run exports 0-5. The pad bits are the raw ones
(0x060214AE pressed, 0x060214AC held): B (0x0100) leaves every screen, A or C (0x0600) acts in the tools.

- **The options** (export 0): the windows' palette part of the chapter file loaded (0x800 bytes to 0x0608A6C0), a
  window with the labels and one slider per option (two sprites from X018's own images, the knob 0-63 eased over
  (63 / last) >> 3 frames by a frame task at priority 0x105), the difficulty's slider off the window unless 0x060214D1
  is set. The cursor waits for the pad to be released first. Each change is written to the game state at once (the
  limits at 0x0608A55C: speed 3, colour 23, brightness 15, transparence 15, the others 1, difficulty 3); auto camera
  off sets flag 0x125. Down on the last item, 0x060214D1 set, opens the sound test (sound 0x201) and then the options
  again from the start with the cursor kept. Returns 0.
- **The debug tools**: Flg shows 8 x 8 story flags (A clears, C sets; R and L page by 64, X, Y and Z jump to 0x400,
  0x800 and 0xC00; Start leaves too); left at its top-left corner scrolls on by 8 instead of back (the code adds 8).
  Snd plays music (the CD's load waited for), jingles (0x100 +), effects (0x200 +; A plays 0xFB-0xFD instead) and
  voices (X039 export 0 with VOICE.DAT's clip table at 0x0608A00C), limits at 0x06089FFC. Prm lists ten characters
  from 20 (R and L by ten, 0 to 68; name, force nibble, class, level, the worn weapon's skill) and changes them
  through X033: the force, a promotion (the second ones from a table at 0x06089F00 matching character and class),
  100 EXP (ten times with Start held), the skill to its next step (70, 150, 250); characters 31, 47 and 46 get items
  0x12A, 0x104, 0x102 in hand when promoted. Itm gives an item (1-0x12B) to the force, the gold 999,999 or every item to the depot. Scn picks a
  scene and entry (game state +16, +18) and leaves the field (exit word 999); B puts the old scene back.

### The options menu's second page (code + census, 24 Nov 2026; `OPT_CONFIG_PAGE`, `decomp/include/config_page.h`)

- **Where the options menu runs.** Only from the field (X008's options button, GS +0x110) and from the battle map's free
  cursor (`x007_map_look` 0x06058EB8, GS +0x110 held: X018 loaded over X014 at 0x06088000, then the combat files queued
  back), and from the Campaign select's Options. So it never runs during a walk, an AI turn, a combat scene or a
  cutscene: a value read where it acts can change between two of its uses.
- **Spare game-state bytes** (`Work/tmp/config2/gs_census.py`: 6,319 saved states of S3's engine, the S3 scene states,
  S3 JP, the Definitive S1 / S2 test states, captures, the user's Beetle states; 595 real saves of S1, S2, S3): zero in
  all are +0x00-01, +0x08 (the version and counters' high bytes), the turn list's high bytes +0x9C, +0xC0, +0xC6, +0xE9
  (zero by value), +0x107, +0x109 (masks' low bytes), +0x198, +0x19B, +0x19E (rounds of ids 0x78, 0x7B, 0x7E) and
  **+0xF7, +0x112, +0x113, +0x118, +0x11A** (and, apart from one SF3X save with its own data there, +0xF0-F4 (the turn
  list's tail; +0xF4 is the chapter, X002 export 6 `x002_chapter_file` 0x0602D068), +0x105, +0x10A, +0x10C, +0x10E, +0x111 (masks' bytes,
  zero by value), +0x115 (the camera yaw's low byte) and +0x11C). Of the five: nothing in any module's C, 1ST or any disc's scene C names +0x112 /
  +0x113; +0xF7, +0x118 and +0x11A appear only in X002's carry-over (`x002_carry_over` 0x0602B3D4 copies +0xF4-0xFC, +0xFE,
  +0x118-0x11B, +0x11D, +0x11E from an older scenario's save: options bytes S3 doesn't use). +0x11C is not free: S1's and
  S2's blacksmiths keep the item being forged there (X1MY_RM, X1MY_RM2, X1RINOIN, X1S_RM51, X1SHOP_T, X1STIN).
  Event flags 0x1C0-0x1FF (bytes 0x38-0x3F, in the range all banks share) are zero in the same states and saves too
  (`fl_census.py`); flags are also named by scene data tables, so they are not used.
- **The page's storage**: +0x112 low nibble the automatic cursor, high nibble the tint list's added rows; +0x113 low the
  enemies' speed, high the colour-blind palette; +0x11A Walcuray's driver level + 1; +0xF7 low nibble the Friendship
  Counter's place (qol-3's `qol_runtime.h`, bits 0-1, read by `x017_page_friends`), its high nibble and +0x118 reserved
  (Unbroken Music). A field is 0 for "the build's default" (the item's builder setting, its
  valued switch), else the value + 1: x002_new_game clears the game state, every save layout saves it whole, and an
  old save or a new game without SF3GLOBAL reads the defaults.
- **X018** (`x018_options`, pinned at 0x060895C8): L or R (pad 0x0088) on either page breaks the loop as the sound test's
  entry does (`test = 2`), the window closes with its sound and the other page opens in a new window, each page's cursor
  kept. The second page's rows (byte, last value, default, place), Walcuray's levels (11 until round 39, 5 since) and its words are one block
  `x018_cfg` (HELPER 0x06089D50 in the options' slot); `x018_cfg_open` (0x06088934, `x018_promote`'s dead tail) draws the
  title (`x003_string`, ASCII in the engine's font), labels, values and sliders (X018's own track and knob), and
  `x018_cfg_store` (0x06088340, `x018_flags`' tail) writes a changed value into its nibble or byte. The help line at the
  top and the value names (x 0xF0) as the first page draws its messages; nothing is written until a value changes. With
  the page the sound test (0x06088A88, 764 bytes of C for its 760) stays the original's code in packed builds.
- **Readers**: X007 `x007_battle`'s turn-start flight (fast: the marker's +52 doubled, +56 = +52 / 4; normal: +56 =
  +52 / 8, MAP_OBJ's likewise) and `x007_target_pick` through `x039_fac_pick` (X039 pin 0x060C6B18 since 27 Nov 2026, sync4b, for X007's room;
  before, `x007_fac_pick`, HELPER 0x06058400 in `x007_player_turn`'s dead tail: the AI marker's +52 0x200000 or 0x100000,
  the rest at each candidate 5 or 10 frames); `x007_ai_turn` and
  `x007_unit_walk_path` (enemy speed and Instant); `x007_map_look` through `x007_cb_make` (HELPER 0x06058440: the
  palette's 33 colours into CB_RGB at each pick); 1ST `s1st_sound_pump` through `s1st_wq_level` (HELPER 0x06017EB8 in
  `sl_seq_volume`'s dead tail; the pump's slot had 48 bytes, the read in place cost 80 more); X014 `x014_tint` (the rows
  after S3's own skipped while the tints are off; it runs at each combat scene's start).

### The options pages, phase 1 (code, 26 Nov 2026, options1; `OPT_CONFIG_PAGE` + `OPT_MENU_*`)

- **The layout** (the user's 24 Nov pages, DECISIONS "the options pages"): with CONFIG_PAGE `x018_options` (still pinned at
  0x060895C8) is three pages: page 1 Message Speed, Message Shadow, Window Colour, Brightness, Transparency, Battle Guide,
  Battle Message, Battle Skip, Smart Target; page 2 Sky Tint, Tint Strength, Sound Channel, Battle Sounds, Menu Sounds,
  Battle Map Sounds, Battle Voices, Auto Zoom, Auto Camera Angle, Auto Orientate Angle, Difficulty; page 3 the second page
  of 24 Nov (Auto Cursor, Enemy Movement, Colour-blind, Walcuray Volume, Battle Tints, Friend Points). R (pad 0x0080) closes
  the window and opens the next page, L (0x0008) the one before, wrapping; each page keeps its cursor; a page with no row
  is passed over. A row is compiled in only with its item's switch (`config_page.h` CFG_HAS_*: MENU_* for pages 1-2, the
  items' own for page 3). The difficulty (page 2's last row) shows only while 0x060214D1 is set, and Down past it then
  opens the sound test, as the original's last row.
- **One table** `x018_cfg` (HELPER 0x06089D50): rows per page, Walcuray's levels (11 until round 39, 5 since), 4 bytes a row ([0] the place: below
  0x80 game state +0xF0 + it, else event flag byte it & 0x7F; [1] last; [2] default; [3] shift, width - 1, OP_PLUS (the
  value + 1 stored, 0 the default; a whole byte = Walcuray's level + 1), OP_NUM (drawn as a number)), then the text (three
  titles, each row's label, help line and value names; `config_page_text.h` from wording.xlsx `game.options.*`).
  `x018_cfg_open` (HELPER 0x06088934) reads each row's value and makes its slider, `x018_labels` (0x060894F8, the
  original's slot) draws title and labels, `x018_cfg_store` (HELPER 0x06088340) writes a field and returns [0], from
  which `x018_options` runs the original's effects: Message Shadow redraws the labels, Window Colour / Brightness reload
  the palette, Transparency 1ST 0x0600E59C, Sound Channel command 0xF4 / 0xF5, Auto Camera Angle flag 0x125 (set when
  off), Difficulty the flags' bits 4-5 of byte 0x23 (FIX_DIFFICULTY_ORDER's bit order with that switch).
- **No variable shifts**: the SH-2 has no shift by a register (GCC calls libgcc's `__ashlsi3`, which no module links): the
  field's mask and its lowest bit are made by loops (`op_field`), the field read by a loop of single shifts and written
  with a multiply.
- **The new rows' values** (no game-state byte was left, O68): event flag bytes 0x38-0x3A (flags 0x1C0-0x1D7; the range
  every bank shares; zero in the 6,319-state and 596-save census, named by no module, 1ST or scene C and no project scene):
  0x38 Sky Tint (bits 0-3), Auto Zoom (4-5), Auto Orientate (6-7); 0x39 Tint Strength (0-4), Battle Skip (5-6); 0x3A Smart
  Target (0-1), Battle Sounds (2-3), Menu Sounds (4-5), Battle Map Sounds (6-7); each the value + 1, 0 the default
  (`config_page.h` CFG_F_*, CFG_F_GET for the readers). x002_new_game clears them, every save layout keeps the flags whole,
  S2 -> S3's carry-over copies them with flags 0x100-0xBFF. Message Speed's Instant (+0xFC = 4) and Sound Channel's Mute
  (+0xFD = 2) are values of the original's bytes, offered only with MENU_INSTANT_TEXT / MENU_SOUND_MUTE: X003, X008 and X014
  read +0xFC & 3 (4 would be Slow in a combat scene) and the sound readers send stereo for 2 until phase 2.
- **SF3GLOBAL**: the three flag bytes in the options block's spare +17-+19 (SG_O_NEW; format 2 unchanged, 0 in files
  written before = the defaults): `sg_apply` puts them into the flags (a new game, SG_READ, SG_SHOW); the Campaign
  select's Options (campsel.c `options_run`) copies them from the flags into the resident copy before SG_WRITE, as
  `sg_prep` (pinned in X039, 252 of 252 bytes) has no room.
- **Room** (X018 relinked alone, relaxed, Work/tmp/options1/measure.py): the all-in-one with the Definitive preset code 4,354
  bytes, 3,410 free in the region plus the unused extension's 4,416 (8,029 before: -203); with every row 2,915 + 4,416; with
  every row and the retail debug mode 3,747 in all (4,437 before); S1 3,498 + 4,416. `x018_options` 1,248 bytes (the
  original's and the second page's 1,836), `x018_cfg` 960 (Definitive) / 1,455 (every row), `x018_cfg_open` 440,
  `x018_cfg_store` 168, `x018_labels` 88.

### The options pages, phase 2a: what the new rows do (code + sh2emu + Beetle, 27 Nov 2026, options2a; `OPT_MENU_*`)

- **Text** (X003 `x003_task` 0x060379D8, the three streams at 0x0603C160 typing TEXT_BUF 0x0603C660's codes). After each
  character the stream stops for the frame by Message Speed (+0xFC): Fastest (3) stops only at a space (code 32) and a new line
  (code 3), Fast (2) every second character, Normal / Slow (1 / 0) every character (Slow also skips every other frame), and
  with a button held every fourth (all but Fastest). Measured on the user's state3 (a 60-character, 3-line stream, 2 spaces a
  line, SYNTHETIC codes): Normal 62 frames, Fastest 9, Instant 1. **Instant** (+0xFC 4, MENU_INSTANT_TEXT; without it 4 types
  as Fastest with the held-button slow-down): where a stream would stop after a character, a space or a new line it goes on
  (`x003_instant_on`, called once where the inner loop breaks), so the window's text is drawn in the frame it starts, up to a
  wait for a button (codes 1, 2), the end (0, 30) or a window animation (15); X008 `x008_lv_message` and X014 `x014_message`
  read their after-message wait from 4-entry tables by +0xFC & 3 (0x0605B2B4..B7 reversed: 10, 20, 30, 45; 0x06099E74: 45, 30,
  20, 10), where 4 & 3 is Slow's 45: Instant takes Fastest's 10.
- **Instant went on past a page's end** (textbug, 28 Nov 2026, the user's Synchronology state: Gabriel's room, S3 X5DREAM message 0x968,
  Fey and the wizard, Message Speed Instant, A pressed at the page's end). In `x003_task` a code 1 or 2 whose wait is answered sets `act` 1 (the window
  closes after the loop) and `go` 0; the loop's end then asked `x003_instant_on(code)`, which was true for 1 and 2 (it excluded only 0, 30, 15), so the stream kept
  typing the codes after the page's end. TEXT_BUF (0x0603C660, 256 codes) holds a message's expanded pages and, past them, whatever stood there (the first run
  after boot: SH-2 code words, 0x1F33 ...; later: old messages), and the loop only stops at a 0, 30 or 15, so it typed words above 255 as 14-wide
  kanji until the 255-element pool (`x003_elem_alloc`) was spent, wrapped round the ring (the index is a u8) and typed the message again, the
  user's lines below the window: the stream index read 66 (the first copy's 0x02), the window 255 elements. Beetle, the same Definitive image, state
  from a run to Gabriel's room with GS +0xFC set to 4 before the line: the stream index 133 (page 2's 0x02) -> 17 -> 66 -> 133 across the confirm
  taps, the picture the user's. Message Speed Normal (2) closes the window at the 02 (stream cleared at 0x85). Fix: `x003_instant_on` is false for
  codes 0, 1 and 2 (`(u32)code > 2`); only the Instant builds' x003_instant_on changes, no switch-off build. Not from Leaders Speak (the line is
  S3's own: the translated S3 disc's X5DREAM 0x968 is the same text), nor the item text room, FIX_TEXT_CODE_14, PD_TEXT_LAYER_ROWS or FIX_TEXT_STREAMS_WAIT.
  The Campaign select (X033 at 0x06078000, up in Gabriel's room scene 1.1 until the choice at ~frame 2074 of a run) hands over inside the same scene: the
  room's dialogue (0x968 "You again, Fey...", 0x969 ...) then runs with S3's X5DREAM text and the chosen bank set; no text bank / scene mismatch.
  Also seen: x003_say's `x003_msg_window` does not reset the ring's index, so a message sized first (`x003_msg_size`, index reset) is typed from its
  second copy (page at 67 for 0x968), the first copy only measured.
- **The pause codes** hold a stream (measured frames at the code): 4 sixty frames whatever is pressed (rec[4] 0..59), 5 fifteen
  and 6 sixty or until any button is held (0x060214AC). **Text Pause** (game state +0x118's low nibble, value + 1; 0 the
  build's default On): `x003_expand` (0x060398B4, which puts a message's codes into TEXT_BUF; codes 3-7, 13, 14, 27, 29 and the
  characters pass through its generic path, code 14's two numbers as codes of their own) leaves 4, 5 and 6 out with Off, and with Story
  unless story flag 0x116 is set (`x022_begin` sets it, `x022_end` clears it: a cutscene of X022's; a town's talk to someone
  is not one); code 14's two numbers are passed whatever they are. **X003's cliff** (OPEN_ISSUES O104): the relink lays X003
  out in the original's order around the pins at 0x06038600-0x06038788; in the all-in-one Definitive `x003_char` ends 48
  bytes before them, and 60 bytes more in `x003_task` failed the image build (`x003_graphics_load` found no part); the 2a code
  is in `x003_expand` and in `x003_instant_on` (x003_cursors' section), both laid after the pins: x003_task's size is unchanged
  (2,836 bytes), X003 740 bytes free (868 before).
- **Sound effects by context** (1ST `s1st_sound` 0x060128E8: up to 0xFF the music queue, 0x100-0x1FF jingles and 0x200 up
  effects the effect queue, write index 0x0602387C). **0x0601621C** is nonzero while a combat scene runs: X014's `x014_scene`
  (0x06089A4C, the depth sort's factor) sets it, 1ST's display set-up (`s1st_display_init` 0x06010844) and `x007_battle` after
  the scene (after its scene hook 7, so a hook-7 cutscene still counts as the combat scene) clear it; X044's model viewer sets
  and clears it too. Story flag 0x103 is set through a battle. The interface
  effects are 0x200 (cursor), 0x201 (choose, a message advanced), 0x202 (refused), 0x203 (a window opened or closed, X003
  exports 2 and 4; in a combat scene X014 also plays it for a miss). Rows (flag byte 0x3A): Battle Sounds Off drops any effect
  while 0x0601621C is set; Menu Sounds Off the four outside a combat scene; Battle Map Sounds Off every jingle and, with flag
  0x103 and no combat scene, every other effect. A dropped jingle never holds the music (the pump's jingle timer stays 0, and
  `s1st_sound_wait` returns at once).
- **The master volume** is the 68000 driver's command 0x82 (1ST `sl_cmd82` 0x060176C8; the driver's 0x20C2 writes the sound
  chip's 0x401, MVOL, and its copy 0x7F6, which `area_activate` ramps back up to after a bank change, so a 0 stays 0). S3 sends
  it once, 15, at the start-up. The six places that apply Sound Channel send the music-queue id 0xF4 (stereo) for any nonzero
  +0xFD, 0xF5 for 0; the pump takes them. **Mute** (+0xFD 2): the pump's 0xF4 also sends 0x82 with 0, else 15 (0xF5: 15); a
  refused command (the driver's queue of 7 full, or the library busy) leaves the entry for the next pump. The films' sound is a
  PCM stream (command 0x85) that only the movie players start through 0x06018230 (`sl_cmd85_new`; X039's voices call 0x85
  directly) and stop with 0x86 (0x06018424, X039 too): with Mute the start sends 15 first and the stop 0 after, so a film is
  heard (round 40 Mu1). X018 runs the sound test with +0xFD 1 (0xF4 sent before and after) and flag byte 0x3A's sound fields 0.
- **Combat lighting tints** (X014 `x014_tint`, the list's row for the battle or map, factors in 1.15 on the ramps 1 and 15 of
  `x014_scenery_init`): Sky Tint 1-10 takes the PD's ten rows (`x014_sky_rows`, the same factors as the PD's list rows, kept
  after `x014_tint_rows` in its section) for any battle, the Ruins of the Wise's (0x1AC) too; Tint Strength t scales the factor
  that applies, f' = 0x8000 + (f - 0x8000) x t / 10 (1ST's signed division, truncated), each channel v x f' >> 15 held to 31.
  Measured on state5 (sh2emu): every case equal to that formula on the untinted ramps (the Ruins' greys read from its green
  channel, which its row leaves whole).
- **The battle camera** (X005): camera mode GS +0x11E 0 is the distance -512.0 (the original's start, "Normal"), 1 -384.0 and
  the angle offset -0xC00 ("Close"), 2 -768.0 and -0x800 ("Far"); X steps 0 -> 1 -> 2 -> 0. x007_battle: `x007_map_return` (export
  31 without flag 0x137: mode 0), the opening scene (slot 5, its end export 31 again), then the battle's loop: **Auto Zoom**
  sets the mode there, once (a resumed battle too). **Auto Orientate**: the Y button sets the camera block's yaw to GS +0x114
  (0 in a battle, the scene entry's +14 in a town, `x008_scene_enter`); a town's map load (`x008_map_enter`) puts the yaw at the
  entry's +0x116 + 0x800, `x007_map_return` at +0x116 + 0x400 (x007_battle kept the yaw less 0x800 there before the combat
  scene; CAMERA_MEMORY + 0x800). On: those two at +0x114, and `x022_end` turns the block's yaw (the view eases to it) to +0x114;
  Off: `x007_map_return` + 0x800 (camera memory), `x022_begin` keeps the yaw less 0x800 in +0x116 and `x022_end` turns the
  block back to it; a town's load as the original.

### X018's room: the debug tools out with STRIP_DEBUG, an extension past its BSS (code + Beetle, 25 Nov 2026; O83)

- **The layout.** Code region 0x06088054-0x06089F00 (7,852 bytes; islands 88: the Prm labels 0x060883B4-0x060883DC, the
  sound test's 0x06088A68-0x06088A88, "All Item Honjin" 0x06088D80-0x06088D90; `x018_options` pinned at 0x060895C8, which
  campsel.c calls by address). Data 0x06089F00-0x0608A568 (1,640: the second promotions 244, the skill steps 8, the sound
  test's limits 16, the voices' clip table 1,096, the two slider images 264, the options' limits 11 and a pad byte). BSS 0x0608A568-
  0x0608AEC0: the sliders' handles and VRAM words, BARS (16 x 20 bytes) to 0x0608A6C0, the palette buffer (0x800).
- **Code per function** (relinked, relaxed, Definitive switches): `x018_options` 1,824, `x018_labels` 128, the sliders 670
  (task 124, init 180, free 56, new 280, move 30), the second page (`x018_cfg` 273 bytes with five rows in S1 / S2, 361 with
  Walcuray's row in S3 and the all-in-one; `x018_cfg_open` 284, `x018_cfg_store` 92), the sound test 764; the debug tools
  `x018_flags` 744, `x018_promote` 1,368, `x018_items` 544, `x018_scenes` 472 (928 in the all-in-one with the retail debug
  mode: the scenario row and the bank switch) = 3,128 (3,584).
- **Before (O83):** the tools were compiled in every build, STRIP_DEBUG or not: 601 bytes free in S1 / S2, 513 in S3 and the
  all-in-one; the all-in-one with the retail debug mode did not lay out (`x018_bars_free`'s 56 bytes found no part: 143 left
  in 6).
- **Now, two changes.** (1) With STRIP_DEBUG `x018_flags`, `x018_promote`, `x018_items` and `x018_scenes` (exports 1, 3, 4,
  5) are empty functions, their stubs kept, as `x003_debug_menu` (their only caller) is; the sound test stays (the options'
  way to it with 0x060214D1). (2) **EXT** (tools/decomp/relink_modules.py): a module whose code fits no layout of its region
  gets an extension past its file and BSS: X018's is **0x0608AEC0-0x0608C000** (4,416 bytes). The data and BSS between stay
  as an island (zeros past the file's end), the file runs to the last code placed there (at most 16 KB, 8 sectors; GFS loads
  it whole by its directory size; build_disc moves a file that outgrew its sectors). Used only when needed, so every build
  that laid out before is byte for byte the same. Room (free bytes, measured by Work/tmp/x018room/measure.py and the fit
  checks): Definitive (STRIP_DEBUG) S1 / S2 3,701, S3 / all-in-one 3,613, the file the original's 9,576 bytes, and the
  unused extension's 4,416 besides; with the retail debug mode S1 / S2 601 + 4,416, S3 513 + 4,416, the all-in-one 4,437 in
  all, its extension holding `x018_scenes`, the sliders, `x018_labels` and `x018_cfg` (a 14,060-byte file).
- **Why the extension is free while X018 is loaded.** X018 is loaded only over X017 (the field: `x008_field` loads X017
  again right after, X003's debug menu too), X014 (the battle map's free cursor: `x007_map_look` loads X017 over it in the
  same loop for a unit's page and queues X014 and X015 back when it leaves) and X032 (the Campaign select's Options:
  campsel.c loads X032 again and runs its export 11 right after); each covers 0x06088000-0x0608E998 at least. Beetle's
  write-watch core on the S3 disc's own engine (`emu/x018_ext_watch.py`, the user's real-play states 12 and 22 (the field's
  options), 4, 6 and 15 (the battle map's), 2, 12 and 4 with their own debug byte (the debug menu, Flg and Snd opened)): from
  the frame X018 is at 0x06088000 to the frame its first sector is overwritten, nothing in 0x0608AEC0-0x0608E998 is run or
  read by either SH-2, read by DMA or the block copier, or written, but for the overlay's own load back at the end (GFS's CPU
  copy `fs_cpu_copy` 0x0601D7D0 writing X017's or X014's bytes).
- **Saved states and a grown X018:** a state keeps GFS's directory in RAM, so a state made on another image loads only the
  size it knew; point it at the image first (`state_patch.gfs_dir_writes`). The user's GS-9203 states were saved with an
  older image: without that patch the field's load of X017 read X018's sectors.
- (data, 11 Nov 2026) **SF3's word-LZSS encoder and the portrait files** (`DATA_FORMATS.md` §5, §6): the map tool's
  rule (greedy, nearest of equal length, distance <= 2015, no source in the input's last 32 words) gives 1,203 of the
  1,547 portrait streams of the four discs exactly; the others differ only in the last 66 words (SF3's tool took a
  nearer source there; a binary-tree finder, zero / 0xFFFF / stale-ring data past the end and other windows were
  tried and don't fit). `tools/data/lzss.py` keeps those end choices as a short tail note, and every portrait file
  (532) rebuilds byte-identical from CSV + PNG. KAO blocks are one stream each padded with 0xFF to 0x800 bytes; the
  pieces between the header's frame offsets are always one eye or one mouth frame (803 blocks). FACE32 tables have
  256 entries (S1's FACE32.DAT 64). Every portrait colour has bit 15 set. No X8PC file holds SH-2 code (no function
  end in any of 1,176).
- (data, 11 Nov 2026, later) **The LZSS tool's end rule, found** (`DATA_FORMATS.md` §5): among the input's last 32
  words a source may start only where an earlier item began (the tool indexes a position once its 33 words are read
  and, at the end, only the positions it stops at). With it every word-LZSS stream of the four discs re-encodes byte
  for byte (portraits, icons, BTLENKEI, map chunk 5, stage and model textures: 4,556 streams); no tail notes left.
- (data + code, 11 Nov 2026) **Icons** (`DATA_FORMATS.md` §6a): ITEM_CG.DAT is the item icons then the spell icons,
  streams back to back; the spell icons' offsets (X011 before the item offsets; X021, X026, X032) count from the
  first spell icon, whose offset is a literal in nine modules. The PD's **BOTAN_CG.DAT** (file 8) is the sound test's
  art: X1SEWIN loads it to 0x002D0000 (ITEM_CG's place, reloaded after) with its palette 0x06061778 at colour RAM
  +0x600.
- (data, 11 Nov 2026) **Sprite sheets** (`DATA_FORMATS.md` §6b): scripts end at F2 / FE / FF only (F1 sets the
  directions and goes on; a few S1 / S2 scripts have no end); animation tables are zero-filled to 64 bytes, frame
  tables end with two 0 words; frames on even offsets with 0xFF, the rest on multiples of 4; after a sheet the tool's
  0x800-byte sector buffer leaves the previous sector's bytes. chpenc's frame encoder writes every frame of the discs
  byte for byte (162,102 frames), and all 749 CHR / CHP files rebuild from their images and manifests.
- (data, 12 Nov 2026) **Combat model files** (`DATA_FORMATS.md` §6c): S3 / PD character files hold their sub-models
  at a fixed stride, which is the model pack's entry size (X014 0x0609AA00 +4); a file with one container (the PD's
  X8PC59X) gives its length there. The texture directory's offsets run on and its last word is VDP1's CMDSIZE of the
  size; chunk 1 is one LZSS stream for all textures. S1's X8PC700 stops inside its last chunk's room.

## Engine checks for the bug-fix catalog (code + data, 11-15 Nov 2026)

The research reports named below (`*.md`) are in `Work/analysis/`.

- **Counter kills drop nothing.** `x013_ko` (0x0608009C) rolls a drop only when the acting unit (ACT_ATTACKER) is a
  character not under AI (+0x96 != 1; or class 181 in battle 103), and X007 hands the drop list to the acting unit
  (0x0605BF1C). A monster killed by a counter on its own turn is the acting unit, so its item is never rolled; the same
  for kills on AI allies' turns. The Ruins of the Wise gift (X1BTL330-339 slot 8 `sc_boss_gift` -> `sc_gift1-3`)
  goes to the acting unit too (a full bag sends it to the depot; its flag is set first). `counter_item_loss.md`.
- **X013 data, S3 vs PD:** the healer list is the same (PD 0x060825EC); the PD changes 817 friendship rates (pairs
  across scenarios, S3 mostly 10 -> PD mostly 3), Jane's support type (0x06087278 + 2 x 59: 0 -> 3), element row 75,
  specials 254/255 (trigger 1, antimagic / slow lists), and the effect-code table (45 -> 49 entries, with a debug
  print in the PD's `fx_code` 0x06086838). The PD's Chant (spell 19) only plays sound 0x202. `x013_s3_vs_pd.md`.
- **Cursed Siren and Dazzle Curse on S3's data (2 Dec 2026, `PD_SPECIALS`):** S3's special table rows 254 and 255 (0x06086D18 + 4 x id: trigger mask, three power bytes) are all zero, so `x013_specials` (0x060839D4) never lists them (its mask test `row[0] & mask`), and neither is on a status list (0x06082608 `x013_in_list` over a zero-ended byte list). The PD's X013 (table 0x06086BF4, lists -0x124) differs from S3's in exactly those 10 bytes: rows 254/255 = 01 00 00 00 (attack, power 0/0/0: nothing added to the damage), 0xFE appended to the antimagic list (S3 0x060871AC, after 07 24 70 77 8B; the byte at 0x060871B1 was pad) and 0xFF to the slow list (0x06087160, after 03 2A 4A 52 97 B3 C7 F3; 0x06087168). A byte compare finds 0xFF fine (the loop compares the byte with the id). Nobody on S3 or in S1/S2 carries them: the PD's Iom of Special Battle 8 (X1BTLP08, PD monster ids 0x7C and 0x7D, four specials each; S3's 0x7C/0x7D are Thieves) do. The Extended specials' block takes ids from 256 only, so the two do not overlap.
- **Healer list gaps:** Irene's 0x4E and the PD's Jane 0x6B (Aura 1-4) heal but aren't on it. `healing_classes.md`.
- **Growth rows:** every character's class rows are byte-identical on S1, S2, S3 and the PD except S1's Hagane MP
  (0x2C, level-30 value 26) and Garosh's P2 HP (0x4C, 12) on S3/PD. `growth_variations.md`.
- **PD portraits:** the PD changes only dialogue faces, final tier: new stills for Dantares, Irene, Julian, Edmund;
  Synbios's and Medion's P2 overlay moved 1 pixel; Jane's KAO059 filled with her cutscene face (KAO131). No FACE32 /
  FACE64 picture of the seven changes; Jane's P2 menu slots (FACE64C 62, D 182, FACE32C/D 238) are new.
  `pd_portraits_tiers.md`.
- **Jane's PD combat model** (X8PC59X: one sub-model, P2 Wand) has no Counter or Special 1-3 animations; X014's
  `x014_anim_pick` falls back to Attack close. Her CBP59 HUD sets are 4-direction field-style sets (all other 59
  characters: 6 directions). `jane_p2_check.md`.
- **Battle id scan** (`battle_id_clashes.py`, four discs): the only shared barrel flag is S2 27's (0x92D / 0x92E);
  no barrel flag equals a chest or wake flag. S2 X1BTL228 table 4 has seven side-1 0xBC entries, which X019 on the
  S3 engine treats as stored-ally spots. -3 slots for monsters carry character byte 0 (Synbios's id).
- **S1 battle 14: Julian's items are depot-copied, not moved** (13 Nov 2026, read from X1BTL114 0x0605F554 on S1's port). When Julian leaves (after the force is resized to 12 and his AI placed) two loops call `x002_depot_add` with the low byte of each s16 slot of his record: the 4 bag slots at +0x30, then the worn weapon and accessory at +0x2C and +0x2E. Nothing clears the slots, so the items are in the depot and still on him.
- **S1's Orb hand-over** (X1RINJIN 0x0605E274 and its helpers 0x0605EC74/0x0605EBE8, 13 Nov 2026). The Duke returns the Elbesem Orb: `0x0605EC74(item 0xEF, message, 0x0A, list {5, 8, 9}, 3)` gives the item to character 10 (Kahn), else the first listed character who is in the force and has a free slot (`x002_item_add`; message "X handed the Elbesem Orb to Y", the jingle, and "Y was carrying too many items, so the Orb was left with Z" when it went to another), and answers -1 when every bag is full. S1's own item 0xEF is the plain Elbesem Orb; the "bound" one is S1 record 0xE5 (`ITEM_S1_ELBESEM_ORB_BOUND`, S3's Orb row with flag 0x08, "cannot unequip"; battles 111, 112 and 122 look for it in a unit's worn slots). On -1 the original says the Duke's two lines ("You have too much to carry... I'll keep this with all your other deposits") and `x002_depot_add`s the **bound** Orb, not the one it tried to hand over.
- **The Storich HQ's entry order** (X1STRI_H 0x0605E224, 13 Nov 2026). The HQ's header cast (Work/data/S1/actors.csv): actor 61 sprite 0x4C (Benetram) at (1264, 752), 62 sprite 0x59 (the Chicken) at (880, 1040), 63 sprite 0xC8 off the map. Flag 0x390 (X002's warp table uses it as the guard of an exit to battle 16) makes the entry call `x022_cutscene_start(0x0605F9F4)`, whose cast (0x0605F9F4: 61 is sprite 0x7F, 62 and 63 as the header's) replaces the room's people: X022 0x06070814 frees every sprite object, loads, and runs `x008_actors_init(table)`. The entry tests flag 0x45E (the Chicken follows: set by the chicken-feed item 0xDF at X1GDI4 and the questionnaire) and sends actor 62 off the map while it is clear, **before** the cast, so a 0x390 visit puts the Chicken back. X1JIN01 and X1OBAJIN call the cast first. X1ASPI_H has the Chicken test but no cast. Benetram (actor 61) is sprite 0x7F in the cast of all three HQs while 0x390 is set; the order does not touch him.
- **S1's advisor seat, HQ by HQ** (13 Nov 2026; Work/analysis/s1_advisor_seat.md). Actor 61 is the seat (0x4C early, 0x7F Palsis later); Dantares never sits there: where he is the advisor the scene parks 61 and runs the menu with actor 1 (X1ASPI_H, X1STRI_H entry 5 = Storich, X1RINJIN, X1OBHONJ while flag 0x396 is clear, whose entry parks 61 until then). Palsis-joined = 0x396 (B22 won); Benetram-left = 0x468 (X1ASCASL). Only miss against the story windows: X1ASPI_H after B22 (revisit after the catacombs) still has Dantares. The 0x390 casts of X1JIN01 / X1OBAJIN are not reachable in S1's route.
- **S2 battle 69's guests' stats** (X1BTL229, 13 Nov 2026). Stub 18 (0x0605E6A4, called by X007 at battle start while flag 0x109 is clear) runs 0x0605E714: the S1 guests' weapons swapped for the fixed ones, each unit recomputed (X002 export 36 writes the current stats +0x85..+0x94 from base + equipment). Stub 27, after deployment (0x06061628 -> 0x06061668), then copies each guest's field state from its stand-in monster (0x84 on) and calls 0x060617A8, which sets +0x82 (HP) and +0x84..+0x94 from the base fields +0x10..+0x23 with no equipment: the recompute is undone for entries 1 and up of the list (flag bytes 0x280 count, 0x288 + 8 i ids; entry 0 isn't in that loop), until the unit's turn recomputes them.
- **S2's Saraband arrest and Syntesis** (X1SAR_E5, 13 Nov 2026). The cutscene 0x0605F028 first makes sure Medion or Syntesis carries item 0xF2 (the Secret Key, "Key that Crewart Dropped"; the real Saraband Key is 0xE5: 0x0605F9BC moves it from the other group members' bags, 0x0605FA54, or the depot, 0x0605FB38, into Syntesis's), and ends with 0x0605FBCC: the members of the current group (X002 export 20 mode 0: active and reserve) other than 0x14, 0x16 and 0x23 whose force nibble is 2 (active) or 10 (reserve) are set to 3 (parked). Syntesis is left as he is, so a reserve one (10) isn't in the party afterwards.
- **S2 battle 27's barrels** (X1BTL227, 13 Nov 2026). Table 2 (0x06061F48) and table 4 (the ruins front, 0x06062F6A) each hold two barrels (slots 33 and 34, monster 0x5F, cells (48,20) and (52,20) for table 4) and the discs give both pairs the broken flags 0x92D and 0x92E (the s16 at slot +50: table 2 0x06062638 and 0x0606266C, table 4 0x0606365A and 0x0606368E). X012 0x06074EC0 deploys a 0x5F slot whose flag is set off the field with HP 0; the battle's hook sets the flag of every dead barrel; so a barrel broken in one table is gone in the other after a load (measured with `emu/battle27_barrels_deploy.py`). The barrel flags of S2 are 0x848/0x849 (battle 11), 0x910-0x931 with 0x918 and 0x927 unused; 0x924-0x926 and 0x928 (battle 21) are also the visibility conditions of the four barrel actors of X1S_ROYA (the battle's map as a field scene), and 0x925 is tested by two scene handlers (X1S_ROYA 0x0605E06C, X1SO_B1A 0x0605E470).

- **A battle map's tile texture by cell** (14 Nov 2026): the tile word of cell (x, z) is `*(u16 *)(*0x060489AC + 2 *
  (((z >> 2) * 16 + (x >> 2)) * 16 + (z & 3) * 4 + (x & 3)))`, its low byte the texture (the block grid X006 keeps for
  the whole battle map); game state +0x1A holds the map's file id (the scene row's map, set at scene load, as X007 and
  X014 read it). Movement types 5 and 6 both fly (the damage table is keyed by them); the original freezing code
  (0x06085D00) skips only type 6. The diagonal step test is `!(u8)a` (X012 0x06070A44), and X1BTL326 overwrites a
  cell's low byte.
- **Fire attacks** (15 Nov 2026): fire is element byte 1. Spell rows (X002 0x0602F16C + 20 x id, byte 2): Blaze 1,
  Inferno 6, Fire Breath 30, Acid Breath 36 (fire in the data), Phoenix 38, Hell Dragon 55, Penn 65; fixed-damage
  special rows (0x06086D18 + 4 x id, byte 1 == 100, byte 2 == 1): 29 Heat Wave, 39 After Burner, 50 Dragon Breath,
  60 Lord Rush, 67 Giga Wheel, 71 Vortex, 87 Sky Dance, 88 Heavenly Fire, 118 Dragon Snipe.
- **An enemy's walk** (15 Nov 2026): the unit object's speed +52 / acceleration +56 (x007_ai_turn stores 0x80000 /
  0x40000; the path walk settles at 0x100000 / 0x80000): 16 units a tick. Faster values (0xC0000: 12 a tick, 0x180000:
  24) still arrive on the cell centre (the target is dropped when passed on its axis and the last cell is put on,
  +96). A unit made side 3 in the record (+0x97) walks at 8. The marker of the turn-start flight (x007_battle) and of
  the AI's target cursor is the ground object (o[93] = 0, the 3-D branch of x005_vm_task). Acid Breath is spell 0x24
  on all four discs, its row's element byte (+2) 1 (fire).
- **Elbesem's Light** (15 Nov 2026). The Elbesem Orb casts spell 44 (*Orb), whose X014 effect slot (0x0609B0D0 + 2 x 44) is 34, used by no other spell. Block 34's frame task (e34_main_task 0x0604C1A0) ends with `s1st_fade(95, 1, rgb)`: rgb is 0 except on frames the beam is drawn, then 0x80 in the variant's channels (1 red + blue, 2 green, 3 red, 4 blue + green).
- **Range glow colours** (15 Nov 2026). `x006_map_colours` (0x06046920) writes the 20 `SHADE_RGB` colours (0x060486A8) each frame from the pulse level: move glow 0-9 = grey 16 + lv on all three channels (lv from the table 0x06048674, peak 12; with story flag 0x158 green and blue are halved, a red glow), attack glow 10-19 = red lv - 8, green and blue from the second table (0x0604868C, cap 16 at shade 14, so +13 / +15 after the 31 clamp). The Gouraud add (texel + (value - 16)) applies the colour to the tile.

- **Frame times and slowdown (Beetle profile core, 15 Nov 2026; `Work/analysis/slowdown_measure_2026-11-15.md`, `emu/slowdown_probe.py`).** In the slow places that could be reached (S2 waterfall B8, S1 train B9/B10, S2 dock and ship maps, S3 battle 1 ship; scene-row states autoplayed, unified image for S1/S2) every frame over 2 V-blanks is master SH-2 bound: 40-80 ms of master work against a 33.4 ms budget, the slave at most 16 ms, the VDP1 draw at most 25 ms (22 ms typical peak), no draw cut by a frame change. The bursts: `x006_shade_tiles` 0x06046F44 (the map block rebuild when the camera crosses a block, +12 ms, 43 % of slow frames; camera spin raises the slow-frame rate 2-4x at the waterfall), `x002_members` / `x002_record` scans from X012 (+9 ms, 20 %), `x012_cost_fill` 0x06070AD8 (the move-range fill, +21 ms, 9 %), then texture allocation, decompression and X003 text decode. The master waits in 1ST `sgl_frame_synch` at 0x0600E74E (the slave at 0x06015828). S1 battle 28 with the Titan risen was not reached.

- **x012_cost_fill runs on past its fill** (15 Nov 2026): it (0x06070AD8) loops `for c < mp` over the bucket heads
  (cost x 2 & 0xFFF, 2,048 buckets), and the AI's wide calls pass mp 0x4000, so the loop goes on for up to 16,384
  empty buckets after the fill has ended (about a third of such a call).
- **S1's waterfall battle with Garzel** (15 Nov 2026): S1 battle 15 (X1BTL115, scene row 20, on a waterfall map with a
  rope bridge over the falls) is the slowest place measured: with the camera on its far mode (Y twice: GS +0x11E 2,
  distance -768 against -512 and -384; the pad's Y is mask 0x40 = GS +0x10A) and spun, 15 to 30 % of frames run over 2
  V-blanks, all master-bound (master 45 to 55 ms, the VDP1 draw 12 to 17 ms, 300 to 400 sprites, no polygons):
  x006_shade_tiles, x002_members, then s1st_tex_alloc, s1st_decompress2, x012_cost_fill, x003_huff2.

## The battle camera, the map window, the back screen (code + Beetle, 15 Nov 2026)

- **Pad and button configuration.** The pad's raw bits (1ST, 0x060214AC held; also "Pad" under "Scene files"): R 0x80, X 0x40, Y 0x20, Z 0x10, L 0x08, B 0x100, C 0x200, A 0x400, Start 0x800. The game state holds the button configuration as masks: +0x104 confirm 0x600, +0x106 cancel 0x100, +0x108 menu 0x400, +0x10A zoom 0x40 (X: steps the camera mode GS +0x11E through 0-2, once the camera's count 0x06041820 is above 10), +0x10C view reset 0x20 (Y: the yaw back to 0), +0x10E description key 0x10, +0x110 options 0x800. In Beetle the RetroPad's Y is the Saturn's X, X is Y, L is Z, R2 is the R trigger.
- **X + Y + Z is 1ST's developer pause in debug mode** (debug byte 0x06023A1E; paused 0x06023B15, Start goes on): with debug mode on, the three together freeze the picture whatever the modules do.
- **The camera** (X005): x005_camera_update 0x06040BFC is called from the script VM task x005_vm_task 0x0603E2C8; it writes the eye CAMERA_POS 0x06023AE0 and the point looked at CAMERA_AT 0x06023AD0 (16.16 x, y, z; y negative up) from the followed object *0x06041880 (its position at +12) and the angles 0x060418C0 (yaw +2). X006 builds the view from those (1ST 0x06009BF8). Flags: 0x103 in battle, 0x116 a story cutscene, 0x10C / 0x10D a scripted camera.
- **The drawn window** (X006): 8 x 8 blocks centred 704 units along the camera's unit direction LOOK_DIR 0x06048740 from the eye (x006_view_window 0x0604775C); at eye height that leaves the ground at the unit's feet undrawn. The block places BLOCK_PLACES (*0x06048960, 10 bytes: block, x mid, y mean, z mid, range) and models BLOCK_MODELS (*0x060489B8, 20-byte SGL PDATA); their polygon attributes are already two-sided (flag 1), so a block flattened upside down shows from below. SGL's object queue takes 1,500 polygons a frame (GBR+136 = 0x060FFC88; the running count at 0x060FFC74): a model past it is dropped, not slowed.
- **Header byte 0** (the MPD header *0x06048700): bit 1 the polygon map (x006_frame 0x06044E44 draws its blocks, or the map's own hook 1: S3's Flagship Deck has one); bit 3 a rotation-screen ground (RBG0 at 0x25E60000, set up far below: the sea, S1 Garzel's mist in unified131), not a sky; flags & 0x1400 a ground plane (S1's outdoor maps have 0x0400). S1's indoor maps carry 0x2303, S2/S3's 0x0B03, but the header does not tell indoor from outdoor (S2's Railway Switching Point and Stump Skywalk, S1's Dwarf Valley).
- **The back screen**: 1ST sets one black colour at 0x25E59E00 (0x0600DED0); SGL's copy of VDP2 register 0xAC (back-screen table address and its per-line bit) is at 0x060FFD6C (GBR+364): 0x12F2CF00 as left, 0x92F2CF00 with one colour a line (240 words from 0x25E59E00; the slot holds 256). Writing the copy and the register together switches it in the same frame. Colour offset is enabled for the back screen too (CLOFEN 0x73 in battle), with offsets 0 outside the map's flashes.
- **The battle's info windows** (X011, X003's window system): the unit status windows of sides 0 (top right) and 1 (bottom left) keep their X003 window at 0x0606F9D0 + side x 0x108 (width at +0xE4, 34 high), the land effect window at *0x0606F18C (26 x 34); the pointers stay after a close, and the slot may then hold another window. X003's 12 windows (0x0603BEC0, 56 bytes: +4 in use, +8 / +10 size, +12 / +14 centre, +16 scale, +20 turn, +48..+52 opening and closing counts) are drawn by x003_task from +12 each frame, and their shading (x003_task2, spans a line, clamped to 0-640 half pixels) follows; story flag 0x10A hides them all, menus included. A new window opens from zero size, so moving it off screen within its first frame or two shows nothing. The action menu is another window and stays.
- **Night in the battle maps** is in their textures and the story, not the header or VDP2's colour offset (0 outside flashes): a survey of the maps' top-down renders (Work/runs/fp/night: the editor cache's composite.png, lit pixels' mean) has S3's Flagship Deck darkest (17 of 255); in-game shots: Maya After Dark (S3 0x62) blue-dark, Ark Hill's second trial (0x64) over a black void, Dusty Mountain Trail (S2 0x2C) misty, Anafect Docks, Seagate and North of the Great Wall day. Bulzome Temple (S3 0x6D) is a dark hall. S2's Ruins have ten battles on two maps (0x46-0x4C LVD_A, 0x4D-0x4F LVD_B).

## The Premium Disc's 1ST, modules and boot against S3's (code + Beetle, 15 Nov 2026; `PD_STANDALONE.md` §5)

- (code, verified by a build) **The PD's 1ST is S3's in a shifted layout:** the same to 0x06012DB6, the music-interrupt
  function 0x0601293C 44 bytes shorter, then everything (game code, gouraud library, SGL's assembly, the sound library,
  CDC, GFS, the helpers, ZSYS) at -44 up to S3's 0x060217E6, then -48 to the end and in the work area after the file
  (the PD's GFS work area, load slots and sound variables sit 48 bytes lower). The 4-byte step is the sound id map
  (`1st.c` SND_IDMAP 0x06021680, per group {id, song} pairs ended by -1): S3's group 0x18 has a fourth pair (0x38, 3),
  the PD's doesn't. Code differences besides 0x0601293C: two bytes (0x06013E63, 0x060146E4; one probably the VDP2
  plane clear, pd_changes #11). Moved back to S3's places with 1,804 address words re-pointed and 52 file ids renumbered by name
  (`tools/decomp/pd_base.py`), the packed 1ST built over it equals the S3-based build but those 4 bytes.
- (code, verified by a build) **The modules:** made in S3's layout from the PD's files the same way, 17 of the 31 that
  relink come out byte-identical to the S3-based relink; the rest differ only in data the PD changed (X002's scene
  table, X007/X013/X014 battle tables, X019 monster records, X022 faces, X033 start rows, the menu redraw flag 0xC000
  in X008/X017/X025's window records). The PD's X032 has two exports more than S3's (28, 29: 0x06088150,
  0x0608815C, where S3 has its "SFORCE3X" strings) and also carries "SF3_PREM".
- (verified, the original PD disc in the headless host) **The PD boots straight into its Mode Select:** scene 0.0 ->
  14.4 (X1HNSNOP) -> 27.1 (X1OPPREM) by frame 1,000; no title and no file menu. Its Special Battle hub X1BTLPRE (row
  23) runs X033's new game, counts the saves through X032's exports (0x060880C0) and without one says message 0x9B3
  and returns to Mode Select (27.7); a battle returns to row 23 (game state +0x14 = 0x17).
- (code) **Shared text:** the PD's family banks hold S3's shared messages in order with S3's place names and debug
  scene labels left out: of S3's 2,406 field ids 1,669 have the same string on the PD, 450 the PD's own string at that
  place, 287 none (0x218-0x234, 0x23C-0x2AC, 0x2C1-0x2DD, 0x2E4-0x356, 0x35B); shifts 0, then 271, 274, 277.
  (16 Nov 2026) Most of the 450 differ only in kanji codes (each file's own table: the same text, other codes); on the
  translated discs 69 field / 79 battle differ, all the PD's own names and wording. Every original PD bank's kanji
  table already holds the glyphs of the shared part it carries.
- (code + Beetle, 16 Nov 2026; `PD_STANDALONE.md` 1f) **How the PD reaches its Mode Select: X002's two start scenes.**
  The boot is the same as S3's (X001 export 0: 1ST 0x06009D0C(3, 0), then X002's main loop with 1), and before the main
  loop runs, the game state goes through 0.0 and the new game's scene (X002 export 10). The PD's X002 differs in the two
  constants: the main loop's boot path (`x002_main(1)`, PD 0x0602C79C) sets scene **27** entry 1 (pool word 0x0602C964
  = 0x1B; S3 0x0602C9A0 = 0: the title) and export 10 (PD 0x0602BBB4) sets scene **14** entry 4 (pool 0x0602BBFC = 0x0E,
  X1HNSNOP; S3 0x2B, the opening). These are X002's "2 values" of `ENGINE_S3_VS_PD.md`. S3's X002 C on the PD's scene
  rows stops in 0.1 (the PD's X1OPMOV entry 1); with the PD's values (banks.h `BANK_TITLE_SCENE`, `BANK_NEW_GAME_SCENE`)
  it boots to 27.1. 1ST loads X5SAMPLE (0x314) before X002 runs and X001's combat test X5BTL99 (0x2E3): on an image in
  S3's file order those must be in S3's text numbering. The PD has no X5JINMEI (S3's 0x300, which X025-X027 load).
- (code + Beetle, 17 Nov 2026; `decomp/pd/x032.c`, `PD_STANDALONE.md` 9) **The PD's saves.** The PD's X032 has two
  export slots more than S3's: 28 (0x06088150) and 29 (0x0608815C) set a mode byte (0x0608E39C; 0 again whenever the
  module is loaded): 0 S3's files (template "SFORCE3X" at 0x06088168), 1 the PD's own "SF3_PREM_nn" (0x06088174). The
  count (export 16), the list (17, no version check in mode 1) and the new name (23) follow it; the PD's X002 (at
  boot) and X007 (the battle's save, after loading X032) call export 29. The Special Battle hub (X1BTLPRE, scene 23)
  counts the PD's files, else S3's; its "new" answer (export 3) runs X002's new game (X033's: version 0xF332), clears
  flags 0-0xEF, calls 28, 24 and the file menu with command 8: **every SFORCE3 file of both devices, any scenario,
  version or progress** (not only cleared saves, as `pd_changes/misc.md` had it; export 26 counts complete 0xF33x saves
  but the hub doesn't call it); the picked file is read (export 20) and carried over whole by X002 export 32. Its own
  files: load, copy, delete (29, file menu commands 1-3). Files of version 0xF332 show "PREMIUM" and their scene's
  name. The faces come from FACE32D for every force (S3: FACE32A/B/C by scenario). The PD's own retargeted scene
  (`Work/port`) named export 28 as 0x06088148 (the retarget mapped the 8 bytes S3 lacks to S3's slot 27).
- (Beetle, 17 Nov 2026) **The "Scenario III backup data" (X1F3BKUP, Mode Select's fourth panel)** asks which of S1's and
  S2's events happened (rescued Hayward, Garosh ...; each force's names entered) and writes an S3 save at S3's opening:
  SFORCE33_01, version 0xF331, scene 0x2B entry 4, 500 gold, Julian leading force 3, not COMPLETE, S3's 0x5F18 layout.
  It is a carry-over for players without S1/S2 saves; the hub's command 8 would list it (any SFORCE3 file).
- (Beetle, 17 Nov 2026) With S3's COMPLETE save in internal memory and the 4 MB RAM cartridge in, the original PD
  can't add a save ("容量不足のため新規保存はできません": two 0x5F18 files need 842 of internal memory's 510 blocks); its
  own saves then need a backup cartridge.
- (code + Beetle, 20 Nov 2026; `PD_STANDALONE.md` 9.5-9.6) **The PD's smaller differences, read for the user's
  answers.** Its 1ST's 44 bytes less are sound commands 0xF6 / 0xF7: the PD holds and releases the music's slot 0
  (`sl_seq_hold` / `sl_seq_release`, S3's 0x06017D34 / 0x06017DC0: a pause, the music decaying to silence within
  about 120 frames, back at once) where S3 ducks it to volume 1 with songs on slot 1 over it; the PD's scenes send
  them only from the sound test (X1SEWIN). Its X002 carry-over (export 32) copies a 0xF33x save's flag bytes 0-0x1FF and
  characters 0-58 and sets nothing up (S3: flag bytes 0-0x13 and 0x20-0x17F, 60 characters, its battle-won flags
  cleared, 7, 31, 32 to force 3, 42 away under flag 0x81B). Its X007 keeps the monster pairs of S3's turn music
  (0x0605D694: 9 pairs) though the function reading them (S3's 0x06056698) is gone. Its text inserts class 0x6B's name
  ("Innovandal", Jane's) at 0x20A, so its place names start at 0x20B (X003's text code 23 reads 0x20B at 0x06039BE6,
  its X032 too; its 30 scenes 0x20B-0x228). Its X008/X017/X025 words 0x0007C000 (S3 0x00004000) after 0x00078000 and
  0x0007A000 look like a third VDP1 buffer, not a redraw flag *(unproven)*.
- (code + data, 22 Nov 2026; `PD_STANDALONE.md` 9.7) **The PD's spells 74-76 and their names.** On both discs a spell's
  name is a message at a base + spell, with the items' names right behind the last spell (S3 0x4D2 + 74 = 0x51C, the
  PD 0x3C0 + 77 = 0x40D): a spell id past the table names an item. The PD's three (Demon Breath, Iom Beam, Poison Blow;
  its messages 0x40A-0x40C) have spell row byte 3 = 1, so their cast is a banner with the name alone: X013's
  `x013_cast_message` (0x06083CAC) puts command 39 with the name's message in the script for X014 (0x060C8000, write
  pointer 0x06087E74), and X014's `x014_banner` (0x0608A7C4, flag 0x06099E60 while it shows) prints it through X003's
  `x003_print_msg`, which leaves the expanded codes in 0x0603C660. A byte-3 spell is never listed by X017
  (`x017_spells_view`, `x017_page_magic` keep byte 3 = 0); X017's description line (`x017_page_desc`, part 1) takes the
  k-th of all four spells instead (a mismatch when a byte-3 spell comes first), but its status pages are opened only
  from X008's menu (members); the magic menus (X011, X021), X008's panel and X032 list members' spells. Who has them
  (the PD's X019 rows +0x14: spell, level): 0x4C (74 L3; Special Battle 7, X1BTLP07 with 0x4B, 0x4D), 0x7B (74 L2,
  75 L1), 0x7C and 0x7D (74 L1; Special Battle 8, X1BTLP08), 0x7E (37 L2, 76 L1; Special Battle 9, X1BTLP09, alone);
  no class row (X033's 143, +42: 12 x {level, spell, level}) and no item row (+0x16, the weapon spells) names 74-76.
  The Special Battles' placement tables: `*(*(0x0605E024))` (BATTLE_TABLES.md's P, its +0 a pointer to Q). The hub
  (X1BTLPRE) starts scene 4 (Special Battle 1: game state +0x10 = 4, +0x14 = 0x17, the field's exit word 2) on both
  of its paths; how the later battles are reached was not traced. Its 4 replaced by 11 in RAM (a test step) loads
  Special Battle 8 whole: game state +0x18 = 0x23 (its row's battle), monsters 0x7B-0x7D, its stage. Iom (slot 12 of
  X1BTLP08, at 9,15) and Zeon (slot 12 of X1BTLP09, 9,15) have slot flag 0x0002 (BATTLE_TABLES.md: they never leave
  their cell and act from it), 0x7C walks in and breathes. (Beetle, 23 Nov 2026) The three banners as drawn, read from
  X003's code buffer: "Demon Breath", "Iom Beam", "Poison Blow" (messages 0x2D1-0x2D3 in the Standalone's text).

## Each disc's file directory in RAM (states, 15 Nov 2026; the battle map painter's added maps)

GFS's directory is read from the disc at boot into a fixed table (12 bytes a file id: FAD, size, unit/gap/fn/atr);
the word 12 below the table is its capacity, and GFS's current directory is {capacity, table, count}. Read in each
disc's Run in game state: S3 table 0x06024620 (capacity 1300; count 0x06022630 and the loaded count 0x060243F0 = table
- 0x230), the PD 0x060245F0 (1300; 0x06022600 and 0x060243C0), S2 0x060244A0 (1300; 0x060224A0 and 0x06024270), S1
0x06022C50 (1350; 0x06020C6C only: S1's 1ST keeps no second count). The discs hold 1186 (S3), 820 (PD), 1280 (S2) and
1194 (S1) entries counting the root's two, so an image can add 114, 480, 20 and 156 files before the game's table is
full. Added files take the ids after the last (names sorting after every other: `_Z...`); a state made on the original
image needs the new entries and the bigger count written (`emu/state_patch.py` `gfs_dir_writes`, `_other_dir_counts`).

- **Two directory records may share one extent** (Beetle, 22 Nov 2026; feasibility test for keeping identical files once,
  `Work/analysis/model_dupes_2026-11-22.md`). Test image: a copy of the b10 S3 image with the records of X8PC904.BIN (the real
  byte-identical twin of X8PC798.BIN, 108,544 bytes) and of X8PC859.BIN (a different file, given X8PC798's extent and size) set to
  X8PC798's extent (`Work/tmp/research/share.py`; sectors rebuilt with EDC/ECC, nothing else touched). (1) *Cold boot:* GFS read the
  directory at boot (1,186 entries, as before) and the table holds the same FAD (0x32E4D) and size for ids 0x3B5, 0x41F and 0x3F2;
  the title (scene 0.1) comes up with a picture hash identical to the unmodified image's at frame 1,700. (2) *Real battle (Battle 2
  state, the table re-pointed with `gfs_dir_writes`, confirm tapped 900 frames):* the battle loads ids 0x3B5 (X8PC798) at frame 329
  and 0x3F2 (X8PC859) at frame 449 exactly as on the unmodified image, no stall, and the combat (Brute against the Masked Mage)
  draws. The bytes: 13 of 26 64-byte samples of X8PC798 are in work RAM before and after; of X8PC859's 32 samples 16 are there on
  the unmodified image and 2 after (its id now reads X8PC798's sectors). The scenario layer's own swaps (above) already rely on two ids
  with one {FAD, size} in GFS's table. Nothing in GFS or 1ST's loader assumes unique or ordered extents: a file is opened by id from
  {FAD, size}. The builder side: `build_disc.build` already adds files sharing sectors by content hash and `compact` moves records
  that share an extent together; `quick_patch` and `build_disc --replace` write in place, so replacing one of two records that share
  an extent changes the other too (a unified build that keeps identical files once must replace the shared extent for both, or
  give the replaced file a new extent). *Untested:* a record pair where one file is shorter than the other (a prefix share),
  and real hardware (only Beetle was run).

## Window shading, the turn unit's tile and its sheet (code + Beetle, 15 Nov 2026)

- (Beetle, VDP2 registers in a battle state) **What a window's shading is, and why an RGB sprite in a window comes out
  dark.** X003's shade spans (0x0603B6F0, copied to 0x25E57C00) are line window 0 (LWTA0 = 0x25E57C00); NBG1 (256-colour
  cells in the window palette, CRAM 0x700-) shows only inside it (WCTLA high byte 0x03), at priority 4 (PRINA), colour
  calculated with ratio 8 (CCRNA): 23/32 of the layer, 9/32 of what is below. RGB sprite pixels take sprite priority
  register 0 (PRISA S0 = 2), so the map's polygons and any RGB sprite inside a window are darkened; X003's glyphs are
  palette words 0x2000 | v (sprite type 4: PR 1, PRISA S1 = 4) and X016's map image is 8-bit palette (COLR 0x2100), so
  they sit above it.
- (Beetle, VDP1 commands) **The corner arrows on the turn unit's tile** are the 32 x 32 RGB texture at VDP1 0x0C700
  (corners only, the middle 0x0000), drawn as a distorted sprite with mode 0x1428 (high-speed shrink, user clipping,
  RGB).
- (code + data) **The turn sheet at 0x002E8000** (x007_unit_sheet_load, registered by x007_unit_sprite_reload at every
  unit's turn start): a character's CBP sheet for its class tier (its row of 0x0605C650: file 104 + id = CBP00-59), a
  monster's ENEMY.CHP figure (file 0xC3). So the turn unit's map sprite frames point there for its turn; for a monster
  that is its HUD figure's art.

## Ranges on the battle map: the overlay, diamonds, tile shading (code + Beetle, 15 Nov 2026)

- (code) **x012_attack_overlay (X012 export 7) has one caller**, x007_map_look's C display (`chosen:`, after
  x012_move_range); the player's own movement phase draws the move range only, the commands their reach through
  x012_collect (which clears the map it is given).
- (Beetle, battle 84) **The C display's range stays after B**: x007_map_look leaves the range map as it is when the
  display closes, and the glow is still drawn 80 frames later (the same pixels as while open); it goes with the next range
  drawn (x012_move_range or x012_range_clear, then X006 export 6). Every way out of x007_map_look draws a range anew (the
  map menu clears it first; leaving returns to x007_player_turn, which draws the move range).
- (code + Beetle) **A spell's diamond reaches where a weapon's doesn't**: the diamonds (0x0607B97C) carry a height limit
  per square and radius, so Julian's radius-2 Spark reaches the raised blocks beside battle 84's corridor (a ring on the
  block tops) where his radius-1 weapon reach marks nothing.
- (code) **The tile shading's exact rules** (x006_shade_tiles, the original's and FIX_SLOWDOWN's alike): step 2 counts at
  grid point (x + 1, z + 1) the tiles (x, z), (x + 1, z), (x, z + 1), (x + 1, z + 1) of kinds 1-2, reading the 64 x 64
  kinds flat (x + 1 = 64 is the next row's first) and one row past the map (the cost map's first bytes at 0x060BA000);
  tiles of row 0, and of column 0 in the x place, add nothing; 10 more with a 2 among them. Step 1: a tile of kind 0xFF
  gets 5 + the count where the count is above 0 (the fade, in the palette the flag picks), kind 2 the count (10 + n),
  any other kind the count less 10 above 10. The level tables (by shade mod 10): 0x06048674 move peaks -1, 6, 8, 10, 12,
  0, 1, 3, 5, -1; 0x06048680 minimums -1, 0 ...; 0x0604868C attack peaks -1, 12, 14, 16, 16, 0, 5, 7, 9, -1 (-1: no
  colour, the corner keeps the light's Gouraud). A shade colour replaces the corner's light Gouraud (it is not added to
  it), so a glow's brightness on screen is 16 + level against the light's value there.
- (code) **SHADE_RGB (0x060486A8, 20 entries) is read only by x006_map_colours** and ends at export 3's hooks
  (0x060486D0), so a 30-entry table can't grow in place.
- (Beetle) **Range tiles over untextured cells** are drawn in colour 0xBDEF with the glow's Gouraud (x006_view_attrs:
  kind 2, and the ring's kind 3, with draw mode 4 and attribute | 0xC0; kind 1 with mode 5 and | 0x1C0): the attack reach
  shows pale blue there, the ring pale orange (the Colossus's map, story state sc39_end).
- (code + Beetle, 17 Nov 2026) **What sits at X012's addresses in a battle**: a battle cutscene loads X022 at 0x06070000
  (X002 export 68), inside it one of X023-X044 at 0x06078000 over X012's end, and a combat scene fills X012's space with
  its own data (pointers from 0x06070000; X012 is loaded again after it), so code outside X012 that calls into it must
  first check that X012 is there.

## Special ids: where they are stored and carried (code + binary scan, 16 Nov 2026; `EXTENDED_SPECIALS.md`)

- (code) **A special id is a byte only where it is stored**: record +0x38-+0x43 and +0xAE, the class rows (+78-+89),
  the monster stats rows (+0x28-+0x2B), item modifier kind 18, X013's table A (`id * 4`) and its zero-ended lists, X014's
  attack animations (0x0609ACC4, `e[2] == k`). Everywhere it travels it is 16 or 32 bits: X013 0x06087EB4 / 0x06087EB6,
  X014 0x0609D142 / 0x0609D0BA (through X014's pointer words 0x060885AC / 0x060885B8), the model's +0x196, the combat
  script, X003's message arguments (type 7 = a special's name, message 0x71B + id).
- (code) **Two functions read a record's specials**: `x013_specials` (0x060839D4, export 10, also X017's class page)
  and `x013_special_side` (0x06083AAC). Writers: `x033_weapon_skill` / X031's twin (the class row's special at a skill
  level), `x002_recompute` (+0xAE from kind 18, ids 0-59 only), `x012_monster_init` (the row copy).
- (code) **X045's two exports**: export 0 (`x045_action`, 0x060A02A0) is asked with the special an attack shows and
  matches `row[1] & 0xFFF` of the action table 0x060A0660 (codes 0x3DD-0x3E5 beside the ids; code 0x3DD = specials
  225-249); **export 1 (`x045_special`) is asked with the spell being cast** (X014 0x0609D160 = X013's `ACT_SPELL`), so
  its table 0x060A1068 (DATA_TABLES `voice_specials`) holds spell voices.
- (code) `x013_defence_pierce` (0x0608288C) takes the special id (the C called it `unit`). Table E (0x06087B0C) is read
  only by `x013_special_fx`, so its key 0x103 is reached only by a special 0x103.
- (binary) **Record +0x7F is never read or written as a byte**; the 21 accesses that cover it are 32-bit reads of +0x7C
  masked with 0xFF00FF00 (X007 `x007_player_turn`, S3 X1BTL306/308/316/317/319/320, S2 X1BTL222/224 and its library).
- (code + planted test, 16 Nov 2026) **S2's Saraband Prison (X1BTL221) keeps its backup in monster-pool records 149-161.**
  Slot 4 (0x0605E8D4) copies the 13 force characters' records (20-26, 28-30, 33-35) to records 149-161 (X002 exports 34 and
  35 through unit 127) and clears the copies' +0x38-+0x43, which the item merge (0x0605E50C) and the victory slot (0x0605EA7C)
  then use as six overflow item words (weapon, accessory, 4 pack words). The characters' own +0x38-+0x43 (learnt
  specials) are never written: no clash on S3's engine. The 10 prisoners (21, 23-26, 28-30, 33, 34) lose weapon,
  accessory and pack at init; Egress and defeat (slots 11, 10) copy the backup's items back whole (stats, level, EXP kept: the
  prison glitch); the victory slot merges them. See Work/analysis/s2_prison_stash_2026-11-16.md.
  - (planted test, 16 Nov 2026) The victory slot's depot loop sends only the stash of prisoners whose flag 0x2A0+index is
    set. 0x0605F1CC runs the merge for the others too but sets no flag, so a prisoner given his things back only at victory
    loses what didn't fit. When the bag can't hold everything, the merge keeps the Saraband Key (0xE5) in the bag and
    stashes one of the backup's own items in its place. The stash is non-empty only when his bag was full,
    and an item HQ refuses (its count at 9, or 99 for a rare item) is left out at victory.
  - (code + planted test + Beetle, 17 Nov 2026) **A message from the battle's end slots.** X003 export 14
    (`x003_msg_window`, 0x060368A8) works in the defeat slot (10), as X007's own defeat message after it: called with
    (id, 0xA0, 0x58, flags 1) it opens a window sized to the text, types it, and returns when a button has closed it
    (the text's end code 2). With the key in a bag the prisoner's own four fill, X002 export 43
    (`x002_item_add`) refuses it (-1).
- (code, 16 Nov 2026, the Extension's phases 2 and 6) **`x013_specials` takes units above 59 for monsters** (`unit > 59`:
  base 0, the first four slots), not units from 0x80: a character past 59 (the Extra characters' ids) would list its
  slots 0-3 as a monster's four, whatever its weapon and skill levels. Its candidates are the current weapon type's
  learnt specials (as many as that skill's level), then +0xAE, each kept when table A's kinds byte has a bit of the mask
  (1 critical, 2 counter, 3 the class page). `x013_special_side` searches all twelve slots and +0xAE of the attacker for the special a side shows,
  whatever the weapon.
- (code) **The weapon-skill level-up's result reaches the player in battle only**: X014's EXP step calls X031 export 1
  (`x031_skill`, the worn weapon's skill) and, when its result's third word (the special learnt) is not 0, shows message
  0x922 with it as argument type 7 (a special's name, X003 code 24: 0x71B + id). X033's twin runs in the field from X018's
  debug editor (case 3), which shows nothing.
- (planted test + states, 16 Nov 2026; corrected 17 Nov 2026: **not slack**, it is the draw-job queue's room, above, and
  the specials block has moved to 0x060FC740, `RAM_SLACK.md`) **0x060F7600-0x060F83FF in the user's states:** zero but for 1ST's stack
  marks in every clean S3 V25.1 state (battles 81 and 85, towns and HQ scenes 44, 56, 125-129, 164); no write there in 40,000 frames of
  random input in five town and HQ states (write-logging core). The stack mark at 0x060F8300 (and every 0x100 from
  0x060F7000) is written once by X001's boot (`s1st_stack_mark`) before X002's main loop starts.
- (text + code, 16 Nov 2026, the Extension's phase 5) **The specials' names by disc:** the shared bank's message specials
  + id is at 0x4D7 (S1, 188 ids), 0x6B9 (S2, 201), 0x71B (S3, 256), 0x60C (PD, 256): Demon Call is S1's 0x4D7 + 0x26,
  Flame Prison S2's 0x6B9 + 0xC4. The longest is 16 characters ("Penetrate Armour", 0x0E, on the four translated discs);
  the originals' longest are 12 (Japanese) and 14 (S1 English). A Japanese name's kanji codes (0x100 + n) index that disc's
  bank font, which differs between discs (Tail Bomb starts with 0x2D0 on S3, 0x286 on the PD).
- (text + code + Beetle, 16 Nov 2026) **The battle's special banner is message 0x89D of the battle bank, "{code 24}" alone**
  (every S3 X5BTL bank; the town banks' 0x89D is "{code 18} uses the {code 20}"): `x014_cmd_attack` passes the special a
  side shows (0x0609D142, the model's +0x196) as argument type 7 and calls `x014_banner(0x89D, 25)`, which sizes its window
  from X003 export 30's measure of the message, so the window fits the name. 0x8A4 and 0x922 (the skill-learnt message)
  are the battle banks' other type-7 messages.
- (code + sh2emu, 16 Nov 2026, the Extension's phase 3) **`x002_recompute` (0x0602AB00) and the weapon special:** +0xAE is
  cleared first, then the weapon's and the accessory's four modifiers are read in that order and a kind 18 sets +0xAE to
  its value (read signed, stored as a byte) for units 0-59 only, so the last such modifier wins and a monster's +0xAE stays
  0. Kinds it does not handle (0, 20 on S3's engine, 22 and up) are skipped. Checked by running the disc's X002 against the
  C on 521 units of 8 user states and 2,000 random records (`ext_specials_recompute_test.py`). The bank row's s32 scale
  (+96, `mon_look_put`) is read as a word, so a bank row must stay a multiple of 4 bytes long (an SH-2 address error
  otherwise).
- (code + sh2emu, 16 Nov 2026, the Extension's phase 4) **X013's 16 status lists** (0x0608711C-0x060871DB) start on 4-byte
  boundaries (zero padding after each list's 0), so a list's index cannot be counted by its zeros: the empty list
  (0x060871BC) is all zeros. `list_copy` (0x06087148) starts as `drain` does (special 0x10 is on both). `x013_in_list`
  (0x06082608) is their only reader. **X014's attack animation table** (0x0609ACC4, 122 rows) names any unit (-1, 97 rows)
  or characters 9-58, never a monster: a monster's special plays 0x60 (else 0x30). X044's copy of `x014_attack_anim`
  (0x0607CDA0) has no caller in X044.
- (Beetle, 16 Nov 2026) **The translated discs' engine changes include their own S3 X003** (it differs from
  S3JP's in `x003_expand`, among others; X013 is the same): there too a special past 255 is named by message 0x71B + id.

## The support markers (code + Beetle, 16 Nov 2026)

- **The markers**: at a turn's start X007 `x007_partners_mark` (0x06055E20) puts a balloon (`x007_marker_create`
  0x06055C74: an X005 object of code 0x1187, sprite 0x187, script 0x0605D578, +106 the animation word, +108 the unit's
  object; +104 starts as the unit's id and is then the pulse's frame count) on each force member X013 export 3 lists
  as a support partner: a friendship level of 1 or more and a support type of band 1 (types 1-6: animation 1, the
  sword) or 2 (types 7-13: animation 2, the shield); at level 4 animation 4, the heart. A type above 13 has band 0, so
  such a partner gets no marker. `x007_partners_update` (0x06055EB8) sets the same animations again while the unit
  moves (bit 7: the bigger pulse within 1 cell, 2 at level 4), `x007_partners_unmark` frees them when the action is
  chosen; friendship points change after the action.
- **The balloon sheet** (in every battle sheet; the mockups' battle has it at 0x00210000; directory entry: 16 x 16,
  facing mode 1, y offset 0, 12 frames, 12 animations, 12-15 empty): every animation is one frame held, then stop
  (`frame, 10, 0xF2, 0`): 0 the "!" frame 2, 1 the sword frame 0, 2 the shield frame 1, 3 the flag frame 6, 4 the heart
  frame 5. The balloons share one outline that fills the frame (columns 0-15, the tail in rows 14-15); every texel
  outside it is 0x0000. The heart's red is 0x801F (31 / 0 / 0).
- **One upload a marker**: X005 (`x005_instance_draw`) uploads a compressed frame when the frame shown (+61) changes:
  decompressed into its scratch 0x060B0000, then 1ST's texture set (0x06013A80) at the instance's size (+52, +54) into
  its handle (+32). A marker is made at frame 55 of the mockups' run and uploaded at its first draw (58). The size comes
  from the directory entry when the instance is made (`x005_instance_new`); `x005_instance_reset` and `x005_anim_set`
  take the y offset (+66) from the entry's +7. So an entry set to 24 x 20 (y offset 2 lower) only while the object is
  made gives a 24 x 20 instance, slot and command with the balloon where it was, and nothing else changes; the maker
  must then fill the slot and set +61 to the frame, or X005 would lay the 16 x 16 frame out as 24 x 20.
- **CPU writes to VDP1 memory are slow**: about 5,000 single writes a marker straight into its VDP1 slot (three markers)
  made that frame late; a frame built in work RAM and copied with 1ST's texture set (the SCU's DMA, as X005 uploads a
  frame) is in time.

## The HQ's bookcase, X003's windows outside battle, partial reads (code + Beetle, 16 Nov 2026)

- **Examining a cell looks one cell ahead, not two**: `x008_search` (0x060558E4) moves the point (0, 0, 0x200000) by the
  leader's position and angle: 0x200000 is 32 units (16.16), so the event cell is the next one ahead. The HQ's bookcase
  is cells (28, 29) and (29, 29) of S3HONJ's event grid, type 3 id 15 (0x3F); its front is examined from z 896-927
  facing angle 0 (looking +z: away from the room's camera), its back from z 960-991 facing 0x8000. Angle 0 looks +z.
- **Every HQ talk table starts with the bookcase's front**: `{0x0003, 0x080F, 0xFFFF, handler}` (kind 3, id 15, facing
  check: bit 11, facing 0 in bits 12-15) in all 25 tables of the 13 HQ scene files on S3HONJ.MPD (X1ASPI_H, X1BEERJI,
  X1DLMA2J, X1DLMA_J, X1DST_J, X1FUTT_J, X1GL_J, X1HOW_J, X1LEMO1J, X1LEMO2J, X1LEMO3J, X1MAYA_J, X1OHRA_J; not the
  cutscene rooms X1FNK1_J / X1FNK6_J). The handler asks the records question (0x992 and the like) and runs X025's
  bookcase. The tables are packed back to back: a second entry has no room. A side examined (the leader looking +x or
  -x at the cell) matches no entry, and X008 opens the field menu (region word 2) instead.
- **Buttons in the field**: GS +0x108 (0x0400, Saturn A) opens the field menu before +0x104 is tested (0x0600, A or C),
  so C (0x0200) is the field's examine / talk button and A the menu; B (0x0100) cancels. RetroPad R is Saturn C in
  Beetle, B Saturn A, A Saturn B, Y Saturn X, X Saturn Y, L Saturn Z, L2 / R2 Saturn L / R (the field camera's turn).
- **X017, X021, X013 and ITEM_CG.DAT are in memory at HQ** (the user's JP state 7, scene 53): X003, X005, X006, X008,
  X017 (0x06088000), X021 (0x06068000), X022 and ITEM_CG.DAT (0x002D0000) as on the disc; X013 at 0x06080000 too (loaded
  by the first battle, never overwritten in the field: the 0x06078000 overlays end by 0x0607ED18). The 0x06078000 slot
  held X033 (the boot's), which X008 reloads itself before a level-up.
- **X003's shading is one span a line**: a kind-0 window's body is a VDP2 line window (the table at 0x0603B6F0, copied to
  0x25E57C00) that runs on each line from the leftmost kind-0 window's left edge to the rightmost's right edge, and it
  darkens the RGB sprites under it (palette sprites, X003's text and the item / spell icons, are unchanged). An RGB
  picture between two kind-0 windows on the same lines is darkened even inside a kind-2 window; X017's portrait sits
  left of every other window on its lines, so it isn't.
- **X003's limits**: 12 windows; a closed window keeps its slot until its closing animation ends (a few frames), so a
  screen that closes its windows and opens others must wait for the slots. 256 elements in the field (the full pool,
  not the small one): every character is one, a window's frame takes 8.
  Elements of type 3 are queued as they stand (screen-placed commands, coordinates -160 / -120 from the centre in the
  240-line space: screen y + 8); export 8 (remove inside a rectangle) tests +8 / +10, which they leave 0, as the frame's
  parts do. VDP1 command codes in an element's +16: 2 a distorted sprite (X003's characters and images), 4 a polygon, 5
  its outline, 6 a line.
- **Partial reads of one file in a row need the loader flushed**: 1ST keeps a file it has read open in a load slot with
  read-ahead; a second part of the same file read from another place right after came one sector late. Flushing
  (0x06011F7C) and waiting a frame first, as X017's and X025's portrait reloads do, reads it right. Reads must start on a
  sector (the offset's low 11 bits are dropped).
- **Monster pictures outside battle**: the map sprite and HUD figure sheets are found through X007's two tables (192 x
  {u16 sector, u16 size / 16} at 0x0605CCE0 for ENEMY.CHP, 0x0605CFE0 for ENEMYS.CHP; X007's file sectors 16-17), by
  X005's alias pairs (0x06041824). A sheet's first sector holds its entry, scripts and tables; a frame's read with its
  sector's slack is 3.7 KB at most on S3 (map frames up to 48 x 48, one HUD sheet 64 x 64). `s1st_decompress2`
  (0x060130F0) writes straight into VDP1 memory. The walk is the sheet's second script (S1: frames 0, 4, 8, 4 for most).
  Drawn as RGB with end codes on (+20 = 0x28): the white texels at each line's ends are the end codes, which VDP1 then
  never draws (the "outline" the mockups removed).
- **Spell icons without a picture**: monster spells 0x2D, 0x2E, 0x2F, 0x31, 0x32 and 0x3D show their own number, 0x38,
  0x42, 0x48 are blank and 0x39 a black tile; every one has 2 colours at most, every real icon 4 or more. Fire Breath
  (0x1E), 0x1F and 0x22 use other spells' pictures (0x11, 0x12, 0x14).

### The other scenarios' HQs (16 Nov 2026)

- **S2's HQ is S3's**: S2HONJ.MPD has the same bookcase model (5 polygons on textures 30, 31, 32, 31, 31; the back is
  polygon 1, vertices 4 5 6 7, facing -z) at the same event cells (28, 29) and (29, 29), type 3 id 15, plus (28, 28) and
  (29, 28) type 0 id 15, which no talk entry names. Its 13 HQ scene files (X1S_WJI, X12BALJI, X1DUSJI, X1LINE_H,
  X1ANAJI, X1STAJI, X1ELBEJI, X1S_WJI5, X1S_EJI, X1AIROJI, X1SWA_JI, X1STJI, X1BLANJI) have the bookcase's talk entry
  `{0x0003, 0x080F, ...}` with the same records handler ("Will you consult the biographical encyclopedia?", S2's file
  numbers), but not always first in its table (X1LINE_H entry 10, X1S_WJI5 entries 1, 3, 14, 16, 18), and X1DUSJI's and
  X1ELBEJI's tables give it who 0x000F on the disc: no facing check, so those two ask from any side. X1BLANJI and
  X1S_WJI share the handler as a scene-library function. Talk entries are 12 bytes ({u16 kind, u16 who, u16 condition,
  u16 0, u32 action}).
- **S1's HQ has no bookcase**: HONJIN.MPD (S1's 8 HQ scenes: X1JIN01, X1STRI_H, X1OBAJIN, X1RAIL_H, X1RINJIN, X1ASPI_H,
  X1OBHONJ, X1MARO_H) has no bookcase model and no type 3 cell; its only examine cell is (27, 32), type 4 id 1, which
  X1STRI_H's and X1ASPI_H's tables name (S2HONJ has it too, unnamed). S1 has no records bookcase at all (X025's
  entries exist for S2, S3 and the PD).
- **S1's HQ room is S3's without the bookcase** (16 Nov 2026, the Bestiary for S1): HONJIN.MPD (the port's _SM00AF.MPD)
  has S2HONJ's walls exactly (70 points, 69 lines; S3HONJ's add its west doorway, points 70-73), the same exits and
  floor, and every HQ scene's entry point is (1216, 0, 912) facing 0x8000. On the bookcase's cells (28, 29) and (29, 29)
  S1 has two crates (model instances 38 and 39 at x 944 and 912, z 944; the crate's PDATA 0x00295DF0, attributes equal
  to S3's crate's) inside the same wall outline (x 900-964, z 926-964) that holds S3's bookcase (instance at x 928, z
  944): S2 and S3 replaced those two crates with it. S1's map textures end at id 29 (chunk 6 0-20, chunk 7 21-29,
  chunks 8-10 empty from 30); S2's chunk 7 is S1's with S3's bookcase textures 30-32 (64 x 64, 48 x 32, 32 x 48 RGB)
  appended and its chunks 8-10 start at 33: re-made from S1's and S3's maps they come out byte-identical. S1's 8 HQ
  files hold 21 talk tables (X1JIN01 3, X1STRI_H 8, X1OBAJIN 4, X1RINJIN 2, the others 1; X1JIN01, X1STRI_H and
  X1RINJIN also an empty default in header slot 1), chosen by story stage through X022 slot 10 in X1JIN01, X1STRI_H,
  X1OBAJIN and X1RINJIN, the header's in the rest; back to back, none with a kind 3 entry.
- **Event types 7, 9, 10 and 12-15 occur on no map** of the four discs (573 map files: the editor cache's and the ports';
  0-6, 8 and 11 do). X008's search takes types 3 and 8-11 (x008_search), its regions 1, 2 and 5 (x008_region_note).
- **X006 skips a map model whose first PDATA pointer is negative or below 0x10000** (x006_scenery_draw: the record's
  first halfword `<= 0`): a model is hidden by the top bit of that pointer without moving the instance table (S1's
  second crate under the bookcase).
- **The PD has no HQ**: its scenes are the Mode Select's (the menus, the viewer, the Special Battles on PD_MAP.MPD).

## S1's and S2's boot, new game, title return and title routine (code, 18 Nov 2026; the discs' X002)

Read from the S1 (MK-81383, X002 base 0x06028800) and S2 (GS-9188, base 0x0602A000) discs' X002, against S3's (x002.c):

| | S3 | S1 | S2 |
|---|---|---|---|
| boot (export 0, new != 0) | scene 0 entry 1 (X1OPMOV) | 2.1 (pool 0x0602A848; X1OPMOV) | 2.1 (pool 0x0602C308) |
| new game (export 10) | 0x2B.4 | 0x26.1 (pool 0x06029DA4), then 0x06028E70(0): Synbios joins | 0x2E.1 (pool 0x0602B7D8) |
| warp 0x309 (export 2: the title) | 1.2 | 4.2 (0x0602A65A) | 4.2 (0x0602C0AC) |
| export 71 (the title's films, X1OPMOV) | player 0x1CC; SEGALOGO.CPK 0x1AD (not the first run), F33OP.CPK 0xC8; LOGO.SPR 0x191 | player 0x151 to 0x06035000; SEGALOGO.CPK 0x127, F3.CPK 0x9B; LOGO.SPR 0xFE | player 0x168 to 0x06036000; SEGALOGO.CPK 0x130, F32OP.CPK 0x83; LOGO.SPR 0x113 |

All three then load LOGO.SPR to 0x25C30000 and play sound 39. S1's X1DREAM at entry 2 (the warp's target) shows the
leaving lines 0x97E-0x980 and the end logo, then goes to 2.1 (S2's not read). Each disc's LOGO.SPR is its own (143,360 bytes
each); S2's SEGALOGO.CPK is byte-identical to S3's, S1's is another (1,424,496 bytes). What this means for the
Definitive Standalones' own titles: `SCENARIO_BANKS.md` 13.3.

The films on each disc (read 20 Nov 2026; tools/disc/films.py `list`; file id, bytes): S1 (MK-81383) F3.CPK 0x9B
27,426,580, SEGALOGO.CPK 0x127 1,424,496, END01-END33.CPK 0x78-0x98 (X1ENDING's clips: a table of (file id, parameter)
pairs ended by -1, 32 entries); S2 (GS-9188) F32OP.CPK 0x83 24,029,784, SEGALOGO.CPK 0x130 623,320, EDCPK.DAT 0x78 (S2's ending: X1ENDING's table at 0x06061498, pairs of (start sector, end mark) read by X049, the file id 0x78 written into the call, ended by a start of -1; 4 Dec 2026, s2end: "no ending film" was wrong; the first all-in-one S2 ending ran the player on its file 0x78, a CBP16.CHP battle chip file, and drew garbage beside the credits); S3
(GS-9203) F33OP.CPK 0xC8 27,917,508, F33ED.CPK 0xC7 170,921,984 (the ending), SEGALOGO.CPK 0x1AD 623,320; the PD (6106979)
F31OP.CPK, F32OP.CPK and F33OP.CPK (the three openings' sizes), TITLE.CPK, SF3F_A/B.CPK, TAKAHASI/2/3.CPK, CFA/B/C.CPK,
VALK.CPK, SEGALOGO.CPK 623,320. Export 71 plays its two films by file id only, so another disc's film in S3's place (or a
film at another id, X002's OPT_FILM_PICK) plays on S3's engine as it is.
- (code + Beetle, 22 Nov 2026; PD X1F3BKUP, `decomp/pd/scenes/x1f3bkup.c`) **The PD's Scenario III backup scene is C now** (0x0605F1BC start-up, 0x0605F3E4 the questionnaire and new game). The game record at `*0x0602A054` starts with the save version word (0xF331, a long) and holds the scene/entry pairs at +0x10 (scene, entry) and +0x14, the force's leader/force bytes at +0x100 / +0x101 / +0x102. x002_new_game (0x0602A078) rolls its units' stats over about 13 frames from the call (frame 924 of the scene's load state) with 1ST's random (SGL 0x0600E820, a 32-bit LCG; the sequence of one frame starts from the seed the frame began with), so under lockstep's per-frame frozen seed another phase to the frame boundary gives stats a point apart; the same code with a seed that does not depend on the frame gives the same values. SHC's `>>` helper (ef_lshr, the computed jump into shlr chains in every EFFECT.BIN block) is C: 0 for an unsigned count over 31.

## The boot to its first frame (PC spike, 22 Nov 2026; `PC_NATIVE.md` §8)

Measured on the original S3 disc with the tracing core (every C function of 1ST watched from power-on;
`pc/tools/boot_trace.py`, `beetle_point.py`) and the PC build's same run:

- **Timeline.** 1ST's entry runs in frame 670 from power-on (the JP BIOS); main's two clears (X002's area and low RAM's
  first MB, cache-through) take to frame 679; the hardware set-up starts in frame 680; the boot's first frame synch
  (SGL 0x0600E722) is in frame 686, 88 C calls after main; the display set-up comes in frame 694 and the CD set-up
  in frame 703. The first wait of all is inside SGL's system set-up (0x06020B18), not 1ST's frame wait (0x060111C0).
- **The entry** (0x06004000, hand-written): SR 0xF0, r15 from the word at 0x06021480, the cache control register
  0xFFFFFE92 = 0x11, the byte at 0x0600402C cleared, GBR 0x060FFC00, then a jump (not a call) to main 0x0601019C.
- **The slave CPU's start** (0x0600FFC0, hand-written; SGL points the BIOS's slave vector 0x06000250 at it): SR 0xF0,
  its stack from the word at 0x06021484, IPRA and IPRB 0, the free-running timer's input-capture interrupt enable
  (0xFFFFFE10 = 1), a call of 0x06016F42 (only CCR = 0x11: cache purge and on), then the idle loop: on the
  input-capture flag (0xFFFFFE11 bit 7: the master's write to 0x21000000) it clears the flag and runs the function in
  the mailbox at 0x06010010 once, clearing the mailbox first. SGL's system set-up puts the command dispatcher
  0x060157E4 there; the screen set-up then signals the slave with a command list (command 8). Before the first frame
  synch the slave writes 17,310 bytes of work RAM-H: 0x060CC000-0x060D0E97 and 0x060ED628-0x060EE227 (its tables),
  words at 0x0601583C and 0x06015BB8 in the code area, SGL's area 0x060FFC28-0x060FFCAD, 0x060FFEFC-0x060FFF3B and
  0x060FFF7C-0x060FFF8F, and the mailbox (the tracing core's write log, writer 1).
- **1ST's own copy of the BIOS's SCU-mask routine** at 0x0602137C (hand-written, beside the interrupt stubs): with
  the level at 15, mask = (word 0x06000348 & r4) | r5, stored at 0x06000348 and in the SCU's mask register
  0x25FE00A0; when the halfword r4 | r5 is not negative, the A-bus interrupt acknowledge (0x25FE00A8) = 1.
- **The BIOS routine at 0x06000280**, called once by SGL's system set-up with 0x060224E8: the emulator's BIOS work area
  changes at 0x06000A80-0x06000A9B by the first frame synch (32 words: likely the interrupt priority table).
- **Interrupts at the first unmask.** The boot runs with the level at 15 from the entry to the end of SGL's system set-up
  (16 frames). When it lowers the level (0x0600FF80 with 0), the V-blank-in handler runs at once (pending), but no
  V-blank-out: that comes at the next frame's start. Why V-blank-out isn't pending then is open (`PC_NATIVE.md` §8.10).
- **The V-blank-in handler** (0x0600407E) lowers the level to 0 itself before its work, so lower interrupts nest in it;
  the V-blank-out handler (0x060041D4) waits, on its path that starts a frame's transfer, for the SCU level-1 DMA's
  end flag (SGL area +188 bit 2, set by the level-1 end handler 0x06004042) from the previous frame's transfer.

## Lockstep and the original's timing spread (code + Beetle, 23 Nov 2026; `emu/lockstep.py --spread`)

The user's parity rule (23 Nov 2026, `DECISIONS.md` "Correctness (parity)"): a difference is acceptable when it is
within the original's own timing spread. The tool, its rule and the per-file results:
`Work/analysis/parity_spread_2026-11-23.md`.

- (code, 22 Nov 2026) **How battle outcomes can follow timing.** 1ST's `sgl_frame_synch` (0x0600E722) draws one SGL
  random number (`bsr 0x0600E820` at 0x0600E74A) every game frame, however long the frame took, posts two slave jobs
  ({0x30, fn, 0} and {4, 0x2C}) and waits until GBR+19 goes negative. X012's move picker (0x06078368-0x06078780)
  calls `frame_wait(1)` (0x060111C0) every 4th candidate (0x060785D0).
- (tool, 23 Nov 2026) **The rule** (`lockstep.spread_verdict`, `--spread 8` in the nightly's lockstep step; scene_lockstep,
  system_lockstep and base_lockstep pass it). A state that differs is played again, a pair per perturbation (the
  original, the hybrid), in order: a delay of 500 cycles a frame, 500 a V-blank, a start phase of 1/2 V-blank, 2,000 at
  the slave's frame end, 2,000 a frame, 2,000 a V-blank, a start phase of a whole V-blank, 8,000 at the slave's frame
  end, until one puts it within. Within when (a) the original with the delay plays as the hybrid did (as lockstep
  counts it), (b) the hybrid with the delay plays as the original did (a delay only slows a run, so a faster C is
  matched by delaying it), or (c) a perturbed original departs from its own course in every way the hybrid does, no
  more than 60 frames (LATE_MAX) after the hybrid does (for outcomes that change with every small timing change: PD
  X1DREAM's stat rolls). Outside otherwise, and then checked once more with the master stack below r15 filled in both
  runs (`--poison-stack`). (a) and (b) can't pass a wrong value; (c) can't see a fault whose first effect falls where
  the original itself departs (a planted change of X1BTL311's do-not-attack mask first shows at frame 2,355, the AI turn
  the original's own timing moves, and passes). A state within is not counted; its line says "within the original's
  timing spread" instead of DIFFERS.
- (code, 23 Nov 2026) **The perturbation hooks** (`lockstep.delay_hook`): a dt/bf stub (about 4 cycles an iteration) at
  0x06000040, which is vectors 16-23 (reserved by the SH-2; each holds the default handler 0x0600094A in S3's states).
  (1) A frame callback: 1ST's 20 entries of {function, s16 -1 active, u16 mode} at 0x06024340; the frame wait's pass at
  0x0601129C calls the active entries whose mode & 0xFF00 is 0x100 through 0x06010E00 (X1BTL311 sc14 after 600 frames:
  entries 1-8 of mode 0x1xx, sc_sky_ramp 0x0605FF88 is entry 8; entries 9-11 of mode 0 run from the V-blank handler);
  the game's add (0x06010C64) fills the first entry whose function is 0, so the delay takes the last; K iterations
  every game frame, or K once and then zeroed (the start phase). (2) In front of the V-blank-in interrupt: vector 0x40
  at 0x06000100 holds SGL's stub 0x06000840 (`mov.l r0,@-r15; bra; mov #0x40,r0`; the dispatcher calls 1ST's handler
  0x0600407E); the stub saves r0, r1 and SR, loops, restores them and jumps on through r0 popped in the jump's delay
  slot (Beetle's `jmp` takes the register before the slot). (3) In front of the slave's job 4: the slave runs the
  master's draw jobs from its loop at 0x060157F2 through 32 handlers by job word & 0x7C at 0x06015854 (job 0x30 =
  0x060158A0 calls a function; job 4 = 0x0600E984 sorts the frame's polygon lists into VDP1's commands).
- (code + Beetle, 23 Nov 2026) **X012's move picker reads scores it never wrote.** Its first candidate loop
  (0x060783B0-0x06078454) keeps a s16 score per candidate at sp + 2i and a flag at sp + 2i + 0x128; when the
  candidate's path cost (0x06071908) is 0xFFFF it sets only the flag to 0 and skips the score store (0x060783EE `bra
  0x0607844C` over 0x0607844A `mov.w r1,@r10`). The next loops read every score: 0x06078462 (`mov.w @(r0,r15),r1`, any
  score non-zero? else the second scoring 0x06078484) and 0x060784F4 (score + 59 - x, stored back). An unreachable
  candidate's score is whatever was left on the stack there.
- (Beetle, 23 Nov 2026) **Why X1BTL311 sc14 differs** (sc_sky_ramp 0x0605FF88 the only C function needed). The C
  takes 13,673 cycles a call against the original's 14,202 (296/300 bytes; 12,029/11,805 instructions; profile core,
  238 calls in 900 frames) but the rest of each frame then takes about 1,380 cycles more (frame-synch wait 853 cycles
  shorter on average over frames 420-625), and from frame 627 the hybrid's frames run one V-blank behind the
  original's. At the AI turn (X012 from frame 774) one unreachable candidate's score slot, 0x060FF710 (508 bytes below
  the r15 of the frame wait, 0x060FF90C), holds 0x060FF7A8 in the original and 0 in the hybrid: the last writes there
  are the V-blank handler's CD queue pass (1ST's GFS status calls; frame 772 in the original by 0x0601BE32, 0x0601BE6A
  and 0x0601970A, frame 773 in the hybrid by 0x0601B9FC and 0x0601BA54, another path through the CD block's status).
  Filling that one word in both runs after frame 773 (or the whole stack below r15 after every frame, 0x5A or 0x00)
  makes the two runs agree. No delay of the original (per game frame up to 32,000 cycles, after every V-blank up to
  16,000, at the slave's frame end up to 64,000, start phases of 1/4 to 2 V-blanks, one late frame anywhere in 620-626)
  moves that AI turn. So the difference is timing (one V-blank, then the CD pass's path) reaching the AI through the
  original's uninitialized read, but not timing the perturbations reproduce: `--spread` reports it outside, with the
  poison check's "values left below the stack pointer".
- (Beetle, 23 Nov 2026) **The C's x012_ai_wander (0x060782DC) writes 0x0607 where the original reads the stale word.**
  decomp/s3/x012.c sets the unreachable candidates' weights to 0x0607 (what the captured calls showed); the original
  reads whatever the stack holds there (0x060F and 0 in X1BTL311 sc14's two runs): a 0 lets the "any weight" test
  (0x06078462) fall to the reachable ones alone, so with all of them 0 the original takes the second scoring (256 -
  cost / 64 for all) where the C doesn't, and a small value sorts among the reachable candidates (0x06077858) where
  0x0607 sorts first. The Base build (the nightly's switch-off
  modules) differs from the original on the user's states 17 (from frame 5823) and 21 (from frame 9110) this way:
  no timing change of either run removes it, the stack poison (both runs) does, and with x012_ai_wander alone kept
  original (`LOCKSTEP_KEEP_ORIG=060782DC`, system_lockstep) both are the same values apart from speed. Fixed the same
  day (next items).
- (Beetle, 23 Nov 2026) **What the unset weights hold** (the writes core's log of every master write into the stack,
  replayed to the wander entry; the user's states 17, frames 0-5900, and 21, 0-9200: 23 and 33 entries, 17 and 18 of
  them with unreachable candidates). Wander has two callers: x012_ai_set_points (0x06070688, mode 0; entry r15
  0x060FF920 in the original) calls 1ST's frame wait and then wander, and x012_ai_choose (0x06077DA8) calls the frame
  wait before each strategy, x012_ai_follow_order (0x060781CC, mode 1, entry r15 0x060FF904) among them. On the first
  path every unset weight was written in the entry's own frame by 1ST's CD pass from the V-blank handler (0x0601BE6C,
  0x0601BE90, 0x0601BEB4, 0x0601BECC; or 0x0601FD80-0x0601FDCC), i.e. while the frame wait before the call spun: words
  such as 0xF730 (a stack pointer's low half), 0x0000, 0x060F, 0x0601. On the second, in the frame before: the CD pass
  (0x0601B9F2, 0x0601BA14, 0x0601BE68, 0x0601FBB2-B8, 0x060194EE) or 1ST's decompressor (0x06013150, its dictionary on
  the stack) called from X005's object drawing (return 0x0603CF1A), a frame callback of the same frame wait (chain:
  0x06077E56 in ai_choose, 1ST's frame wait 0x060112A4, its callback dispatcher 0x06010E88, X005 0x0603E012,
  0x0603DE9C, x005_instance_draw): pixel words, 0x8xxx-0xDxxx. So the words come from 1ST code run below the frame
  wait's caller (the V-blank handler, a frame callback), at depths and times set by where the V-blank lands.
- (code + Beetle, 23 Nov 2026) **The fix: the C reads the same words.** (1) x012_ai_wander keeps the original's frame:
  its weights, candidates, flags and cell at the original's offsets 0x1F8 below the caller's r15 (`__builtin_dwarf_cfa()`
  - 0x1F8, inside a 0x1F8-byte local that GCC places right under its 8 saved registers: GCC's frame 0x250, the local
  at r15 + 0x38, the weights at r15 + 0x58, checked in the object code), and no store for an unreachable candidate.
  (2) Its callers call at the original's depth below that frame wait: GCC stores a call's stack arguments in an area of
  its frame all calls share (SH's -maccumulate-outgoing-args), where the original pushes them, so in the C a call runs
  as high as the frame wait did: x012_ai_set_points lowers r15 by 12 (wander's 3 arguments) before calling it (its
  weights 0x204 below the frame wait's r15, as in the original), x012_ai_choose by 4 (ctx) around each strategy, and
  x012_ai_follow_order calls it 0x30 below its own entry r15 (the original's 0x24 frame and 12): 0x22C below
  ai_choose's frame wait (x012.c STACK_DOWN, STACK_DOWN_IN, STACK_AT: dynamic allocations whose size GCC can't fold).
  Measured: with (1) alone the C read the CD pass's words 12 bytes (first path) or 8 bytes (second) away from the
  original's; with both, the same words, apart from stack pointers among them, which differ by the two runs' r15 at
  that depth (0x1C: 0xF730 / 0xF714; the AI turn 0x06070384 and X007 above it have C frames of other sizes). Those lie
  apart from the other values there (0, 0x00F0, 0x060F, return addresses' low halves 0xBA3A, 0xBE68, 0xFC16 ...), so
  the any-weight test and the sort compare them alike. Sizes (packed Base): wander 868 bytes (876 before;
  x012_ts_step, TURN_ORDER_STRIP's helper, sits at 0x06078648 right after 876), set_points 336 -> 352, ai_choose
  280 -> 292, follow_order 232 -> 260; X012 8,876 -> 8,828 bytes free, no other placement changed. The user's states
  17 and 21 (Base build, 12,000 frames): the same values apart from speed; the nightly's 4, 6, 9, 15, 11, 22 too, 13
  identical.
- (Beetle, 23 Nov 2026) **What the C still can't read alike: where the V-blank lands.** The CD pass writes below the
  r15 the V-blank interrupt found, so its words lie as deep as the code it interrupted: in the frame wait's spin, in a
  frame callback the wait runs (X005's drawing), or before the wait. X1BTL311 sc14 under `--counter-rng`, the whole
  system (system_lockstep, the Base modules with the fix): at the follow path's call of frame 1634 (the original) the
  CD pass of frame 1633 had written down to 0x060FF6FC, 0x10 below wander's weights (0x060FF70C, entry r15
  0x060FF904); in the system run's call of frame 1603 (entry r15 0x060FF8DC, the same depth below ai_choose's frame
  wait) the CD pass of 1602 stopped at 0x060FF70C, 0x28 above its weights, which still held the dictionary of a
  decompression in frame 1588. The original's words (0x060F, 0x0601, 0xBE68, 0x060F, 0xF748) put three unreachable
  candidates before the reachable ones, the C's (pixel words) none, so its first reachable candidate sits at index 0,
  where the original's is at 3: one frame wait more (`!(i & 3)`), one SGL random number more under the counter
  generator, and the run departs at frame 2235, 120 frames before the original's own timing moves it (2355). The
  system run with the old 0x0607 (all unreachable first, the first reachable at 5: no wait, as the original) passed
  as within (c). A timing difference (where the interrupt lands), through an uninitialized read; X005's draw chain at
  the original's depth (x005_draw_task, x005_obj_draw, x005_instance_draw lowered to 0x64, 0x68, 0x34 below their
  entry r15, an experiment) changes nothing there. Where the dictionary does lie under the weights in both, X005's C
  frames (0x4C, 0x60, 0x18 against 0x64, 0x68, 0x34) put the C's dictionary 0x50 higher than the original's. The other
  timing-class states (system_lockstep, both RNG modes: X1BTL311 freeze, 325 and 326 in both) are where they were with
  the old X012 (Work/analysis/parity_spread_2026-11-23.md, "The fix").
- (Beetle, 23 Nov 2026) **The original's own reads of unwritten stack in X1BTL311, 325 and 326** (where filling the
  stack changes the original's run; Work/tmp/aistack/opb.py: the original alone, the stack below r15 filled after
  frames 1..B, B and then the words at that boundary bisected, the writes core's logs of the word found). X1BTL325
  sc28_complete_load (`--counter-rng`): boundary 1069, word 0x060FF720 (r15 - 492), read in frame 1073 by wander's
  any-weight test (0x06078462), adjustment (0x060784F4) and sort (x012_sort 0x0607787E, 0x06077884, 0x060778EE); last
  written in 1069 by 1ST's decompressor (0x06013150) from x005_instance_draw (return 0x0603CF1A). X1BTL326 sc29_load
  (counter): boundary 1423, word 0x060FF710 (r15 - 508), read in 1426 the same way, written in 1423 by the same
  decompressor call. X1BTL311 sc14_load (freeze, fill 0): the first change is no leftover but 1ST's stack check
  (0x06014720, a debug display of the depth reached: it scans 0x060FA000 on for the marker 0x19670704 that 1ST writes
  every 256 bytes of 0x060F7000-0x060FF5FF), whose markers the fill overwrites (lockstep's --poison-stack too, in both
  runs alike); its AI read is the word 0x060FF710 the 22-23 Nov bisect found (above), wander again, written by the
  V-blank handler's CD pass. So the first such read in all three is wander's unset weights, which the C now
  reads at the original's slots; the words come from 1ST code (the V-blank handler, the decompressor from a frame
  callback of the frame wait), whose depth follows where the interrupt or the callback ran.
- (code + Beetle, 23 Nov 2026, later) **x012_ai_magic's unset scores: the C reads the original's words.** The
  original (0x06078F10) pushes r8-r14 and pr and takes 0x4E8 more: its frame starts 0x508 below the caller's r15, with
  the candidate lists at +0x000 (4 x 74 s16), the counts +0x250, the score lists +0x258, the spells +0x4A8, those with
  the best score +0x4B0, the keys +0x4B8, the indexes +0x4C0, the spell chosen +0x4C8, its reach and cell +0x4CC, and
  unit, cost, attr, act (+0x4D4-0x4E0, written at entry) and &sel (+0x4E4, with two or more best). An empty list's
  first score is never written (0x060790B2 stores its key only), nor are the lists past its spells; the choice
  (0x060790FE: a list whose first score equals the best) and the score kept after a lowering (0x060794E0:
  scores[ix][0], ix the level's number) read whatever word the stack holds there, and 0x0607BAFA, so read, is what a
  force member's turn (0x060788A4) weighs against 14 to take magic or the weapon. Callers: x012_ai_action_slots
  (0x06077EB4: frame 0x30, ctx and mode pushed, so magic's frame is 0x38 below its entry, 0x3C below the frame wait of
  x012_ai_choose or x012_ai_random_strategy, which push ctx after it), x012_ai_member_turn (0x060788A4: the weapon's
  ctx left pushed, a frame wait, then magic's two pushed: 8 below that wait, and the next wait at the same depth), and
  X1BTL329's AI hook (export 49, the scene's own depth). The C now: MagicFrame at `__builtin_dwarf_cfa()` - 0x508
  inside a 0x508-byte local right under the saved registers (GCC's frame 0x564, the local at r15 + 0x3C, the frame at
  r15 + 0x5C; checked in the object code), no score written for an empty list or a list past the spells, the original's
  entry words and &sel written; action_slots calls it 0x38 below its entry (STACK_AT; its C frame 0x34, so its other
  calls run 0x38 deep where the original pushes one argument, 0x34: 4 deeper, 0x10 before), member_turn and the wait
  after it 8 below member_turn's first wait (STACK_DOWN_IN), random_strategy its strategy 4 below its wait. Sizes
  (packed Base): magic 1,072 -> 1,140 of 1,552, action_slots 444 -> 408, member_turn 400 -> 432, random_strategy 232
  -> 236; X012 8,828 -> 8,760 free. To give magic and wander their slots in every build, TURN_ORDER_STRIP's three
  entry helpers moved to dead tails of X039 (in memory whenever the battle map runs): x039_ts_show 0x060C4C20 (in two:
  x039_ts_marks 0x060C6320, as SAVE_UNIFIED's helpers leave no X039 part of 476 bytes), x039_ts_step 0x060C2A08,
  x039_ts_select 0x060C2230 (X012 0x06079340, 0x06078648, 0x060776E8 before; turn_strip.h),
  and MAGIC_RANGE_DISPLAY's x012_ring_colours 0x06078A38 -> 0x06078A70 (member_turn's slot). funcdiff (60 captured
  calls of magic from the user's states 4, 6, 9, 15, 17 and 21, `--auto`): 0 differ on the states' own stacks, on
  stacks filled 0x0607 and 0x5A5A, and with a halfword its own address or small values (0, 1-3, 0x060F, 0xFFFF)
  under the test frame; main's C differs on two of them on the states' own stacks (state 15 frame 4254, state 21
  frame 5626: a force member's lowered spell, 0x0607BAFA below 0x100 and 0x060F in the original, 0x0607 in the C) and on
  the patterns run there. The callers' captured calls (states 9, 17, 21: 27 and 19) differ only in a force member's plan record (act[1], act[6..7] at
  0x0605DC02-0x0605DC0F: the bytes x012_ai_member_turn's copy carries from its stack record, its C frame other than
  the original's), as with main's C.
  Base lockstep (base_lockstep.py, the nightly's ident modules with this X012, 12,000 frames, `--spread 8`): all 22 of
  the user's states (4, 6, 9, 11, 13, 15, 17, 21, 22 and 1, 2, 3, 5, 7, 8, 12, 14, 18, 19, 20, 23, 24) identical,
  identical apart from timing or the same values apart from speed; none needed the spread. Every X012 switch combination
  packs as main's does (96 of 128; the 32 with MAGIC_RANGE_DISPLAY and SCENARIO_BANKS fail on x012_spell_ring's host
  x012_reinforcements, and WIDE_MONSTER_IDS + EXTENDED_SPECIALS + SCENARIO_BANKS keep x012_ai_choose original, in
  main as here), the Definitive preset 7,496 -> 7,428 free, nothing kept; X039 every combination of SAVE_UNIFIED,
  FIX_PCM_RETURN, TURN_ORDER_STRIP and SCENARIO_BANKS (the four strip helpers 954 bytes: with SAVE_UNIFIED 11,608 ->
  10,652 free). Switch-off X007 and X039 byte-identical; X012 changes.


## The debug code's reach in play; linker relaxation (code + builds, 23 Nov 2026; `DEBUG_FUNCTIONS.md`, `BUILDING.md`)

- **What sets the debug byte 0x06023A1E.** 1ST's `s1st_main` (0x0601019C) clears it at boot, after clearing the work RAM
  0x06022570-0x06029E2F. The one setter a retail player reaches is the pad 2 code in Gabriel's room (lib_xdisc.c
  `sc_dream_0605E3D8`: byte 0 and pad 2 held exactly 0x150 (B + X + Z) give byte 1, the load display 0x06023AC2 = 1, SGL
  0x06009D0C(3, 6) and sound 0x246), whose copies are S3 X1DREAM 0x0605E3D8, S1 X1DREAM 0x0605E3E0, S2 X1DREAM
  0x0605E3D8 and the PD's X1DREAM 0x0605E3D8, X1BTLPRE 0x0605E280 and X1F3BKUP 0x0605E3B0. The others are X001's
  developer boot path (after `x002_main` returns, which play never does), X046's combat-scene test (loaded only from that
  path) and the PD's X1ILLUST (it saves the byte, clears it, and sets it back only when it was set). So without the pad 2
  code the byte is 0 for the whole game, and a build that reads it as 0 everywhere (`OPT_STRIP_DEBUG`, sf3.h `DEBUG_ONLY`)
  plays as the original plays with the byte at 0.
- **The action editor's words are X048's alone.** X013's 0x06087F40-0x06087F48 (overrides on, the forced roll, the
  critical's and the counter's special, the far-attack flag) are cleared by `x013_snapshot` (0x0608030C) at every action
  and written only by X048's apply, through X013's literal 0x06080090 (= 0x06087EA0, the action block, + 0xA0..0xA8;
  the block is X013's action variables, not a unit record). X048 is loaded only by `x013_action` (0x06080B5C) with story
  flag 0x128, which only the debug menu's Flg tool sets. With that load under `DEBUG_ONLY` the words' readers
  (`x013_pick_special` 0x06082710, `x013_counter_roll` 0x06082DDC, `x013_hit_roll` 0x06082F64, `x013_special_side`
  0x06083AAC, `x013_cast` 0x06083D7C, `x013_use_item` 0x06083F64, the snapshot's far-attack test) read 0.
- **A function the packed build keeps original carries no switch code** (`hybrid.py` `kept_with_options`: `OPT_` names
  and header macros such as `DEBUG_ONLY` in its C fail the build): X014 `x014_hit_step` (0x06090F5C, C 1,276 bytes in a
  1,232-byte slot; the R-held animation cut) and the PD's X1DREAM `f_060603D4` (C 3,192, slot 144; the hero rename on
  Continue and the earlier-adventure questions) read the byte as the original does. A local macro hides the read from
  that check (1ST's `DEBUG_ON`: `s1st_dsp_job_new` 0x06015174 stays the original's in the switch-off packed 1ST; X007's,
  X008's and X013's `DEBUG_MODE`): such a function, kept, reads the byte, which stays 0.
- **Linker relaxation and the SH toolchain** (`-mrelax`, `ld --relax`; relink_modules.py `RELAX`, sh_noalign.py,
  BUILDING.md). GCC 14's code is the same with and without `-mrelax` (only the assembler's marks are added); ld then does
  two things on SH-2 objects. Its call relaxation (`jsr` to `bsr`, the `mov.l` and the pool word deleted) is sound. Its
  load alignment (`sh_elf_align_loads`) swaps neighbouring instructions (X005 `x005_field_60`: `tst r0,r0; mov.l @r1,r1`
  became `mov.l @r1,r1; tst r0,r0`), and GCC's switch tables (`mova`, `mov.w @(r0,rN)`, `braf`; X012 0x0607134C,
  X045 `x045_action`) hold case distances the assembler fixed (no R_SH_SWITCH relocations), so a deletion between table
  and case sends the jump 2 bytes off: with both, relaxed X005 and X012 installed into state 4 ran into 1ST's illegal
  instruction screen (`s1st_exc_general` 0x06010610; the exception frame's PC 0x0000002A) within 16-55 frames. With the
  load alignment's marks removed and no relaxation in a function with a `braf`, both run as unrelaxed. On the switch-off
  C the 34 relinked modules then settle in 2 or 3 layouts and come out 11,808 bytes smaller (X014 1,588, X012 1,108, X039
  1,004, X049 1,004, X009 992, X013 668, X008 640, X032 544; the tight ones X002 340, X007 324, X003 256, X001 8, X045 0);
  the strip (`OPT_STRIP_DEBUG`) frees 2,774 more (X014 952, X003 628, X013 464, X007 308, X005 134, X044 128, X008 80,
  X022 80). base_lockstep (the user's states 4, 6, 9, 15, 11, 13, 22, 12,000 frames each, the seed frozen): the relaxed
  relink, the relaxed and stripped relink and the packed modules with the strip each 7 states, 0 with different logic
  (state 13 identical, the others the same values apart from speed).


## X039, the PCM voice library: its memory and its "free tail" (code + Beetle, 23 Nov 2026; `Work/analysis/x039_scrutiny_2026-11-23.md`)

- **What it is.** Sega's PCM streaming library ("PCM Version 1.27 1997-10-18", 0x060C2568) with SF3's voice player on
  top, not a movie player (X009 plays the opening's films, X049 the ending's). Exports: 0 `pcm_open(file, sector)`
  0x060C0140, 1 `pcm_close` 0x060C02D8, 2 `pcm_wait_end` 0x060C0350, 3 `pcm_status` 0x060C03AC. Callers: X014
  `x014_voice` 0x0608B274 (combat voices, VOICE.DAT 0x1BF; the clip from X045), X007 (a key character's defeat), X018
  (the sound test), the effect blocks (export 2), X1DORA (VOICE.DAT), X1EPILOG (VOICEEG.DAT 0x1C0), the PD's X044, the
  scenario layer (S1's voice scenes).
- **A clip.** `pcm_open` opens the file (1ST 0x06011AA8), seeks to the clip's sector, sets 0x06024600 (1ST's load queue
  stands aside), resets the library and builds the creation block at 0x060C7DF4: the stream object 0x060C73DC (0x214
  bytes, cleared at each clip), a 2,048-byte header buffer 0x060C75F4, the PCM ring **in sound RAM, 0x25A7C000-0x25A7DFFF**;
  `pcm_frame` (0x060C0274) becomes the frame callback (0x0600433C). The clip's first sector goes to the header buffer and
  its AIFF/AIFC header is parsed; the following sectors go **from the CD block straight into the sound-RAM ring** (1ST's
  GFS copy 0x0601D7F0, longwords: measured on the user's state 24, X1EPILOG, 36,864 writes to 0x25A7C000-0x25A7DFFC in
  700 frames, no other writer); the 68K driver is told through 1ST's sound-command senders (0x06018424, 0x06018270,
  0x060184E8) and its slot bytes are read back from sound RAM (pointer 0x25A00404, +0xA0: `pcm_snd_poll` 0x060C5F38).
  X039 programs no DMA (no SCU DMA, SH-2 DMAC or SCSP register); its only other hardware is the FRT (`pcm_timer_*`).
- **Never set:** the library's work area (`pcm_set_area` 0x060C2730, words 0x060C7EA4/A8): its one caller `pcm_w_0C08`
  0x060C0C08 has none, so `pcm_service` (0x060C35CC) always takes its "no work area" exit (FIX_PCM_RETURN's case) and
  `pcm_ring_move` (0x060C6598), the only routine that writes through that area, never runs.
- **Its memory:** data words 0x060C7390-0x060C73DB (PCM1_OBJ, PCM1_FILE, PCM1_STOPREQ, three callback sets), BSS
  0x060C73DC-0x060C7EF3, and six **data islands inside the code** that the C reads at the original's addresses (KEEP):
  0x060C2568 the version string, 0x060C3B00 'FORM', 0x060C4AB8 'NONE', 0x060C54F8 the chunk tags, 0x060C5954 the 32
  channel bits and `1 << n` bytes, 0x060C5CEC a 256-byte bit-count table. Nothing addresses the end of the code; no
  buffer lies after it.
- **The relinked "tail" is in pieces.** 0x060C3BBC-0x060C7390 (the Standalones' code end to the region's end, 14,292
  bytes) holds four of those islands (464 bytes) and, with TURN_ORDER_STRIP, the pin `x039_ts_show` 0x060C4C20; the
  relinker lays X039's own code around them, but a placement by address must not. X039's allocation table
  `tools/decomp/x039_map.json` (`x039_map.py check`, in `build_tools_test.py`) lists islands, pins, helpers and the
  continuation record's reservation (0x060C6D4C-0x060C7390, relinked builds; `relink_modules.py` ends X039's code before
  it). Free with the switches off 11,940 bytes in 6 pieces (largest 3,936); with SAVE_UNIFIED, TURN_ORDER_STRIP,
  FIX_PCM_RETURN and SCENARIO_BANKS (code end 0x060C5084, unrelaxed) 6,912 in 4.
- **Measured** (Beetle's writes core, `Work/tmp/x039check/x039watch.py`; 19 runs, 264,000 frames after X039's load): the
  user's S3 states 3, 11, 15, 17, 18, 20, 21, 22, 24 (combat voices in battles 1 and 5, X1DORA's clip, the epilogue's six,
  town walks), the PD's Special Battle state, power-on of the translated S3 and of the Definitive S1 image, and our X039
  builds (relinked, packed with every helper, relinked with every switch) installed into states 15 and 21: no write into
  0x060C0000-0x060C738F after the load but the loader's; the only writers in the window are X039's code and the two 1ST
  routines it calls (memset 0x06020EEA on the object, the GFS copy 0x0601D7F0 for the header sector); no slave or DMA
  access; our builds read only the islands 0x060C4AB8, 0x060C5954-0x060C59D5 and 0x060C5CED in the span (the original
  also reads its own switch tables at 0x060C479E and 0x060C49B6). Town walks, the PD battle and the non-voice states:
  no access at all (sound effects do not use X039).
- **Before X039 exists (power-on).** The BIOS clears 0x060C0000-0x060C7FFF (frame 11, PC 0x000002B0); its boot logo's
  program, running in work RAM before 1ST is loaded, computes into 0x060C0000-0x060C2AFF (frames 104-105, PC 0x060136DA:
  `(a*x + b*y) >> 8` stores) and the SCU DMA copies 0x060C0000-0x060C7FFF to VDP1 VRAM 0x25C60000 (frame 105); the BIOS
  clears the range again (frame 402-556); `x002_main`'s queue loads X039 at frames 868-1028 (all 29,404 bytes, equal to
  the file). No game code (1ST, X001, X002, the opening film's X009) touches the range before that, nothing written
  before the load is read after it, and no code runs in the range before it.

## The all-in-one's directories, the title's X003 and the debug scene select (code + Beetle, 23 Nov 2026; `SCENARIO_BANKS.md` 17)

- **GFS reads a subdirectory by its id and goes back through '..'.** 1ST `fs_dir_change` (0x06019914) opens the file of
  that id in the registered table, checks the handle's directory flag (`fs_dir_table_read` 0x0601C7A8: -6 without 0x80)
  and reads its records into the descriptor's table (`fs_dir_read_short` 0x0601C97C: 12-byte entries, at most the
  descriptor's count, the last one's attribute bit 0 set); the table is registered again with 0x060199BC. The root at
  boot comes from the CD block's own directory read; a subdirectory and the root read again through '..' (id 1 of a
  subdirectory) are GFS's software parse of the ISO records: the same ids (every record counts, '.' and '..' are ids 0
  and 1, CDDA2 too). The path tables are not read. The all-in-one's layer switches the table between the root (S3, 1,204
  entries) and `S1` (1,456) / `S2` (1,512) in the 1,536 entries of BANK_DIR_HIGH (0x0020B800); its load slots are closed
  after each change (a slot keeps a file open by id).
- **At S3's title X003's window table holds the movie player's code.** X002's opening (export 71, `x002_opening`
  0x0602D1D0) loads X009, the movie player, to 0x06037000 (file 0x1CC, 25,548 bytes, to 0x0603D3CC) over X003's upper
  code and its variables; the title (X1OPMOV) reloads X003 (file 0x1C6, 20,012 bytes, to 0x0603B62C) but not the
  variables past the file: the window table (0x0603BEC0, 12 x 56 bytes) and the pool showed X009's code (measured on the
  all-in-one's image: X009's bytes from its offset 0x4EC0 at 0x0603BEC0), and the opening's task reset removed X003's
  two drawing tasks. The title draws no X003 window, so the original never meets it; Gabriel's room resets the text
  system first. A window opened at the title (the Campaign select) found every slot "in use" (x003_window 0), and its
  first X003 call on that window (export 8, `x003_remove_rect`) followed garbage links: 1ST's address error report.
  (The packed 1ST of these builds moves that report, 0x0601056C, to 0x060194A8: a PC there is a fault, not a CD read.)
  The overlay now calls X003 export 0 (`x003_init`, 0x06036A70: the table, pool, cells and tasks reset) first.

## A new game run twice: X033's set-class on a record that has HP (code + Beetle, 23 Nov 2026; playtest P4)

- **X033 export 0 (`x033_new_game` 0x0607807C) expects cleared records.** For each start row it calls `x033_set_class`
  (0x060785CC), which resets the level to 0 and gains level 1 (`x033_level_up` 0x060789BC): a record with max HP 0 takes
  the class row's first values (curve[1]); a record that already has HP is taken as a promotion: level 1 adds the
  class's bonus (curve[0]) to the stats it has. Then `x033_set_level` gains the levels up to the row's, each adding its
  random gain. X002's new game (export 10, `x002_new_game` 0x0602BBB4) clears 0x06033BE0 (60 x 0xB0 bytes) first, so the
  original never meets a record with HP there.
- **The scenario layer ran it twice.** `bank_new_game` (banks.c) ran the bank's X033 build again after X002's new game,
  keeping only the names. In the all-in-one (Scenario 1 or 2 chosen on the Campaign select) X002's new game had run
  S3's X033, so every record held S3's start values (S1's force at level 15, promoted): Medion (20) came out at class 0,
  level 1 with max HP 60, MP 33, attack 38, defence 45, agility 25 (his row's level-1 values are 12 / 8 / 6 / 6 / 5), and
  each start row above level 1 had its gains on top of S3's stats. In the Standalones S1 and S2 (booting into their own
  bank) X002's new game had already run the bank's own X033, so the second run gave every row above level 1 its gains
  twice (S2: 33 of 39 rows outside what one run can give, e.g. Papetts (39, level 14) max HP 70 against 48-52; S1:
  Fynding (19, level 15) 78 against about 50). Level-1 rows came out right in the Standalones (an unpromoted class's
  bonus is 0).
- **Checked against the class rows** (`emu/newgame_check.py STATE X033.BIN`): each start row's
  class, level and five stats against the range one run gives (curve[1] plus, per level, (d + r1 + r2) / 256 with r1, r2
  in 0..127, as `x033_growth` / `x033_growth_promoted` compute d). On the translated S3 disc's own new game (scene state
  sc43) 58 of 59 rows are inside (the 59th, Gracia, has gained a level in play).

## The Campaign select's banners: VDP1 memory, colour, reads and the box cursor at the title (code + Beetle, 23 Nov 2026; `SCENARIO_BANKS.md` 13.13)

- **The title's pictures are drawn from outside 1ST's texture map.** With the title waiting for Start (S3's title on the
  all-in-one image, the Campaign select open; the VDP1 list walked): the 320 x 224 RGB picture is a distorted sprite from
  0x25C30000 (to 0x25C52FFF) and "PRESS START BUTTON" a 192 x 32 RGB one from 0x25C20000 (to 0x25C22FFF), both put there
  by the scene, while the map (0x06028320: a handle per 256 bytes from 0x25C0C300, 0x70D blocks) shows its handles only up
  to 0x25C1E2FF (X003's cells: handles 628 and 629 from `x003_cells_init`, kind 64) and every block after free. The
  allocator's first fit (0x060138C4) would hand out 0x25C1E300 and up, over both pictures; kind 17 starts there too. The
  map's top end (to 0x25C7D000) is unused there: the Campaign select marks its banners' blocks there itself.
- **At the title every RGB sprite shows at 31/32 of its colour.** VDP2 there: CCCTL 0x0442 (sprite colour calculation
  on, extended), CCRSA 0x1800 (sprite ratio 0 for priority register 0, which RGB pixels take: PRISA 0x0402), and the
  sprite pixels mix with black: a 5-bit level v shows as (v << 3) * 31 >> 5 (0, 7, 15, ... 240) in Beetle's frame, the
  title's own picture and the banners alike (every banner pixel checked). A window frame's light line (22, 19, 15) shows
  as (170, 147, 116). The mockups' colours were v << 3 | v >> 2 (up to 255).
- **1ST's loader left a part read of a file it had just read whole hanging** (Beetle): the title loads the overlay's
  first 32 KB (`s1st_load_at`, 0x06012510), and the overlay's next read of the same file at 0x8000 stayed at "reading"
  (record +24 = 1, its load slot holding the 14 sectors it asked for, nothing arriving) with the title frozen; the same with the read aimed at VDP1 memory or at work RAM. With the loader flushed (0x06011F7C) and
  a frame waited first, as the Bestiary's part reads do (above: "a sector late" there), the reads complete.
- **X003's box cursor on the screen** (`x003_box` 0x0603A5AC): a half-transparent light grey polygon (colour 0xF39C,
  mode 0xEB) over (x0, y0)-(x1, y1), then two outlines one pixel wider and one taller in the cursor's colour: a 2-px
  frame covering x0 - 1 .. x1 + 1. With the pulse (0x0603B5D8: 9, 9, 9, 9, 10, 10, 11, 11, 10, 9, 8, one step a game
  frame; d = value - 9) a cursor of a x b at (x, y) covers x - d - 1 .. x + a + d and y - d - 1 .. y + b + d: a + 2d + 2
  wide, a to a + 6 over the cycle (d -1 to 2).
- **In S3's Gabriel's room (X1DREAM 1.1) the sprite layer mixes 1/32 of the layer under it**: the banners' pixels
  there are (v << 3) * 31 >> 5 plus 0 to 6 (the room behind them), where the title's black gave exactly 31/32. The texture
  map's top (0x25C64800 up) is free in the room after its fade-in too (the banners' VDP1 memory compared equal to the
  file, no texture the screen draws overlapping them).
- **X003's reset frees every kind-64 texture** (`x003_init` 0x06036A70 calls 1ST's `s1st_tex_reset(64)`): X1DREAM's
  three 16 x 16 sprites (`s1st_vdp1_slot_alloc(..., 0x40)` at its start) are kind 64, so a reset inside the room would
  free them under the room's tasks; the Campaign select resets X003 only where it is unusable (the title, a flag).
- **X003's 255 elements** (`x003_elems_init`, 48 bytes each): every character of a string is one; a window's frame takes
  8. The first Campaign select wrote its eight names (about 85 characters) again at every move without removing them and
  ran out after two moves: what it drew next (the info lines, the top window's name) was left out without a sign.
## Walcuray's hum, the effect players' level, the field's member list, the battle camera after combat (code + Beetle, 24 Nov 2026)

- **Walcuray's hum is sound effect 0x284** (song 0x84 of the effect bank, SEQ bank 0), which 1ST's effect slot table
  (0x06021674, a byte per effect id from 0x200) puts on song player 2, the looping-sound player (0x21A, 0x21B, 0x220 and
  some 30 more use it; 0xFB stops it). Only S3's X1BTL304 (battle 4, the init at 0x0605EB8C when flag 0x301 is clear, and
  its cutscene), X1BTL328 (battle 28, the cannon's task, flag 0xC35 clear) and the cutscenes X1DESUTO and X1DESU02 start it.
  X1BTL304's 0x06061DA4 next to it is the particle ring at Walcuray's place (64 records of 64 bytes), not a sound.
- **A song player's level** is the 68000 driver's word +0x48 of its record (players at sound RAM 0x9900 + 96 n; player 2's
  level at 0x9A08): added, as a signed offset from 0x80, to each sounding slot's level before it is inverted into the chip's
  total level (register byte 0x0D: one step 0.375 dB), at every note-on and whenever command 0x05 (sl_seq_volume
  0x06017E4C: player, target, rate; rate 0 jumps there, a target of 0 with rate 0 does nothing) changes it. A song start
  (command 0x01) does not reset it. **s1st_sound_init sets players 2-7 to 127** at start-up (`snd_slot_volume(i, 127, 0)`);
  nothing changes them afterwards: only players 0 and 1 (the music, the jingles at 105) take volume commands. In battle 4 the
  hum's four slots sound at total level 12.
- **The hum on a Continue** (Beetle, round39b): X1BTL304's init starts 0x284 only with flag 0x301 clear. 0x0605E774
  (a unit at Walcuray's device, `f_06061CBC`) stops it (0x212, then 0xFB) and sets 0x301; the 0x315 event starts it
  again and clears 0x301. So a battle-4 save made while Walcuray is quiet continues without the hum (Ch1 SFORCE33_13 has
  0x301 set, SFORCE33_11 clear). With QUIET_WALCURAY the Definitive's default (50 %) gave player 2 level 111 on a
  Continue of SFORCE33_11, and after the options' row one step right (+0x11A = 121), a save and a power cycle, 120.
- **X032's record list already holds the picked record** (Beetle, round39b): while Gabriel's "Select record to load" is
  up, the game state shows the file's scene and flags (0x103 for a battle save), before the load is confirmed: a test
  that waits for the save's scene must keep confirming until the scene runs. On the all-in-one with SAVE_UNIFIED an
  original file gives no save slot (x032_load), so the battle map's Save opens the file menu on New; with the user's
  381-block S3 file in the internal memory there is no room for a new unified file, and Save over the file (icon 1,
  LEFT) is the way (x032_fm_do save k 1: the file deleted, the game written again).
- **The field menu's member list** (X021 export 10's icon 3, X017 export 0) lists X002 export 20's mode 1 (the active party)
  out of battle and mode 0 (the party and its reserve) under flag 0x22E (the HQ); export 1 (the status pages: their paging
  and the friendship tab's list) and export 2 choose the same way. With the COMPLETE save's force (1 active, 19 in reserve,
  scene state sc100_complete_end) the town's list has Julian alone.
- **The battle camera after a combat scene:** x007_battle keeps the yaw (CAMERA_ANGLES + 2, 0x060418C2) in game state
  +0x116 less 0x800 before the scene, sets flag 0x137 and calls x007_map_return, which sets the yaw to +0x116 + 0x400 and
  calls X005 export 31: so each combat scene leaves the view 0x400 (5.6 degrees) off the player's angle (the user's states
  4, 6, 9: 0x1C00 -> 0x1800, 0x1000 -> 0x0C00, 0x1800 -> 0x1400, and again at the next combat). Flag 0x137 makes export 31
  keep the camera mode (the zoom, GS +0x11E), so the zoom survives combat; a cutscene's end (x022_end, export 31 without
  0x137) sets it to 0. The yaw eases toward the camera block's (*0x0603CA80 + 2) at up to the block's limit a frame; R / L
  move the block's by 0x400 a frame, Y sets it to GS +0x114 (0 in battle).
- **S1's HQ with S3's bookcase put in** (the map alone, tools/data/bestiary.py mpd --plain): the HQ scene uploads textures
  30-32 to VDP1 memory at its load (0x29A00, 0x2BA00, 0x2C600 on the nightly's Definitive S1) and draws each as one
  distorted sprite from the front; the leader stops at z 917 against it, as against the two crates the map had.

## The bookcase's copy and its buffers, X003's open flag, the friendship page's list (code + Beetle, 24 Nov 2026)

- **X025's bookcase list** is made afresh at each opening (`x025_bookcase`, 0x06078058): the 198 rows at 0x06078C24 are
  copied, 16 bytes each, into ENTRIES (0x0607AA8C) when their condition holds, a row whose portrait repeats the last copied
  one's left out (the versions); a 0x7FFF row records the count so far in SECTIONS (0x0607B6F4, 16 words, -1 ended).
  After the copy nothing reads an entry's condition word (+2): the list draws +4 (E_LIST) and +0 (the portrait), the page
  +0 and +6 to +14. The 8 KB buffer at 0x060BA000 (FILL_BUF, X025's data word 0x06079890) is first written by
  `x025_fill_clear` when the first page is drawn and then holds the portrait's read; before that nothing in the bookcase
  uses it. The translated S3's tabs are 0-9 and 0 (the translation's labels); the rows are in the Japanese kana order of the
  original names (the user's state 22 with its chapter's HQ: 96 of the 187 records shown, 11 tabs).
- **X003's open flag** 0x0603B6D8 (a word): `x003_open` sets it to 1 for every message, `x003_expand` clears it at the
  message's end code 0 (codes 1, 2 and 30 end a part and leave it); `x003_msg_window` reads it as zero or not to know
  whether parts remain. No other module names it (a scan of the S3 modules' aligned literals). With WEAPON_RANK its upper
  bits carry a weapon description's ranks while the message is open.
- **The item descriptions' message ids** are 0x3A6 + id in every S3 bank that has them; X5JINMEI (the HQ's text, loaded
  for X025-X027) holds other text from 0x425 on (the bookcase's labels 0x425-0x42A, its records 0x42B + n) and empty
  strings at 0x3A6 + id, so a description shown while the HQ text is loaded reads as nothing. The description sites
  (banks.h `BANK_ITEM_DESC_MSG`) are X011, X017 (`x017_page_desc`, part 2), X021, X023, X026, X027 and X032; X003's second
  reader (`x003_open2`, `x003_msg_to`) is only opened by `x003_expand` for arguments (names), never for a description.
- **The friendship page's list** (X017 `x017_page_friends`, page window 0xE0 x 0xA8): the other members' names at x 0x87,
  y 33 + 13 k, ten rows from FR_TOP (0x0608F1B1); part 1 (a scroll) clears x 0x82-0xE0, y 33-0xCE and draws them again.
  A pair's points (X002 export 28) are a signed byte of the triangle at 0x060304E0, kept within -100..100 by X002's add and
  set; in play they stay 0-100 (X013 takes points off only down to the middle of the level below, or 10 at a missed
  Soulmate roll at 45 or more). The S3 names are at most 62 px wide (Murasame) in the translation's font.


## The scenarios' story flags and a new game's start, for the Synchronology (code + the chrono screenplay, 23 Nov 2026; `SYNC_BATTLES.md` "Phase 1")

- **Each scenario writes its own range of the story flags.** Over the chronological screenplay's flag rows (every
  `x002_flag_set` / `x002_flag_clear` the scene C shows, the questionnaires X1DREAM left out): S1 writes 0x400-0x6FF
  (152 flags), S2 0x800-0x9FF (136, and two in 0x4xx), S3 0xC00-0xCFF and 0xF00-0xFFF (160, one in 0x7xx and one in
  0x8xx). Ids two scenarios write: 0x406 (S1, S2), 0x46F (S1's X1ASPI_H / X1STRI_H and S2's HQ talk, X1S_WJI, X1DUSJI,
  X1ANAJI), 0x82F (S2, S3). Reads cross over: S2 reads 15 of S1's range, S3 some of S1's and S2's. The workbook misses
  writers the scene C makes through raw memory or battle slots (0x405, 0x45E, 0x81B, 0x831 show readers only), so the
  Synchronology's shared list adds `CAMPAIGN.md`'s (all four discs' flag calls).
- **What S3's carry-over takes** (`x002_carry_over` 0x0602B3D4, export 32): from an S1 save the flag bytes 0-9 and
  0x70-0xFF (flags 0x000-0x04F and 0x380-0x7FF); from an S2 save bytes 0-0x13 and 0x20-0x17F (0x000-0x09F, 0x100-0xBFF).
  So S3 sees all of S1's and S2's story ranges as their games ended; the Synchronology's per-bank slots show it only
  the shared outcomes, as the other scenario's game stands at that point of the order.
- **X033's export 0 does more than the start rows** (`x033_new_game` 0x0607807C): every name from the text, then for
  each start row the class, items, level, weapon skills, the recompute and full HP / MP; then the game state's version
  word 0xF331, gold 500, +4 and +8 zero, the button map +0x104-+0x111, the options (+0xF5, +0xF6, +0xF8, +0xF9, +0xFA,
  +0xFB, +0xFC, +0x119, +0x11B, +0x11D, +0x11E), +0x101 and +0x102 3, the sound mode from the Saturn's setting, 1ST's frame
  count (the play time, 0x060214CC) zero, and characters 7, 31, 32, 40 and 42 joined (force 3, the group +0x102 gives),
  7 the leader. The scenario banks' X033 builds are S3's code with the bank's rows (`banks_build.py`), so they do all of
  this too: a bank's new game in the middle of a campaign must put the rest back (`banks.c` `bank_new_game`, its keep
  path).
- **The start rows overlap.** S1's X033 rows are characters 0-20 (20 is Medion), S2's 39 rows are 0-30, 7 (S2's own 31,
  Julian, renumbered), 32-39: S2 gives S1's characters records of its own. Rows for a character another scenario already
  has in its force would replace its record.
- **S2's battle 10 leaves itself and comes back through X002's scene loop**: row 16 -> scene 102 entry 1 (the soldier's
  report, flag 0x10B) -> row 16 entry 0 (flag 0x109: the resume), several times, then its victory to 103. A transition
  keyed on 16 -> 102 would fire mid-battle; the Synchronology's switch into S2's waterfall is keyed on battle 15's end
  (15 -> 102) instead.
- **A directory change with half-read files open** (the all-in-one's layer, `bank_directory`; 24 Nov 2026, the
  Synchronology's run on its image): at S2's exit 48 -> 49 (switch 3) three of 1ST's load slots (0x060237E4, 12 bytes each:
  +0 the file id, +4 the sectors left, +8 the GFS handle) held files with sectors left (1472, 563, 1373), unchanged for
  1,500 frames: a scene's part reads keep the file open for its next part, and `s1st_load_wait` (0x060120D8, the queue's 16
  records, +24) has nothing to wait for. The layer closed only idle slots, so those stayed open, its change back to the
  root ('..', `fs_dir_change` 0x06019914) failed, the table stayed S2's while `bank_dir_now` said root, and the bank files
  read by their root ids were S2's own (in S2's directory 1188 is _BANK2, 1189 _S2X033): the magic check failed, the block
  was left 0 and X033's code sat in the resident buffer (a wait for the slots, tried first, waited its 600 frames for
  nothing). A directory change now closes those slots too (`slots_forget(0, 0)`: the old scene's files are of no use after
  a switch). Whether the move hit it depended on when it came: 300 frames after the same state every slot was idle.
  A slot closed with sectors left must have its +4 zeroed too: 1ST counts a slot with +4 non-zero as busy whatever its
  file id, so three closed slots that kept theirs left five of the eight, and S1's battle B4 stalled on its combat loads
  (switch 7; `slots_forget` zeroes +4 since 0d88ee1).

## S2's epilogue on the all-in-one: an actor sprite with no instance, X005's address error (Beetle, 24 Nov 2026)

- **S2's scene 194 (the Epilogue, X1HNEND) stops in 1ST's "ADDRESS ERROR" report** (packed 1ST 0x060194A8: it prints
  its caller's PR and loops at 0x060194CE) about 4,300 frames in, on the all-in-one's image with or without the
  Synchronology: in the scripted run (switches 1-42 done) and from a plain Scenario 2 game on main's image of 24 Nov,
  warped there (SYNTHETIC, `Work/tmp/syncp1/lrb/warp_check.py`). PR 0x0603DDAE: the call of `x005_instance_draw`
  (0x0603DDAA) in `x005_obj_draw` (0x0603DD30) from the draw task (0x0603DEFC). The object drawn is the pool's 36
  (0x060FB050): kind 1 (+92 = 0x01) at (0x8C0000, 0x5F20000) with +88, the sprite's instance, 0. (Corrected the same
  day: the object is **actor 7, Julian**, not 0x3D: the actor table 0x0605C5B0 + 4 x 7 holds 0x060FB050, and 0x3D,
  sprite 0x9E, is the pool's object 1 with its instance. Several actors are put at (0x8C0000, 0x5F20000) in turn.)
- **The cause, a port fault** (`OPEN_ISSUES.md` O60). The epilogue's `f_0605E134` loads two characters' field sets with
  X022 4 (`load_char_sprites(0x06061C48, 0x0025887C)`, after the row's sheet XHNEND.CHR, 0x210000-0x258880; the list is
  {s16 character, s16 variant} pairs) and then adds them with X022 9 (`actors_add(0x06061C00)`), and later sets actor
  7's +0x5C to 1 itself (`*(x022_actor_get(7) + 0x5c) = 1`) before X022 33 walks it in. On S2's disc both lists name
  S2's Julian, 0x1F: {0x1F, 1}, {0x20, 1} and codes 0x1F, 0x20, so S2's X022 loads S2's set of 31 (Julian) and the
  actor finds it. The port (`tools/port/charmap.py`) renumbered the actor list's 0x1F to 7 but not the sprite list, so
  S3's X022 loaded its row 31, Gracia's set, registered as sprite id 0x1F (directory slot 8, entry 0x0025887C); id 7
  was never registered, X005's `x005_obj_create` (0x0603D964) got 0 from `x005_instance_new` (0x0603CB08: no
  directory entry for id 7), left +88 and +92 at 0 (its error path prints the id and plays sound 0x202; in debug mode
  it also waits for a button),
  and the scene's own +0x5C = 1 then made the draw task draw a null instance. S2's X1HNSN01 (scene 139, list
  0x060628A4: {..., 31, 32}) has the same gap for the Julian its list places as 7, and battle 213's intro (X1BTL213
  0x0605E304: X022 4 with {0x14, 1}, {0x1F, 1} at 0x06060D78 to 0x002D0000; the C names the call by X012's slot 4,
  range_from_cost, as battle files' 0x06070030 usually is, but the overlay there is X022) loaded Gracia's set where S2
  loads Julian's. The fix: `charmap.remap` renumbers X022 4's lists as it does X022 8/9's (`sprites 1` in the
  three files' port report lines).
- **Each engine's X005, for the port's check** (`tools/data/sprite_check.py`): S1's and S2's `obj_create` (S2 X005
  0x0603D188, S1 0x0603EB9C) make sprite ids 0xC7 and 0x11E markers (kind 4, no sprite) and 0x127 kind 8; S3's
  0xC7, 0x11F, 0x166, 0x17D, 0x181 and 0x127. S1's and S2's `dir_register` (S2 0x0603C9B0) take a sheet entry of a
  character (id <= 59) with a variant byte v when v & (tier ^ 2) (tier from S2 X002 0x0602AF8C: 0 for class <= 31, 1
  for <= 63, 2 above), S3's when the tier equals v: the same for v = 1, the only variant the discs' room sheets use.
  The directory itself (64 slots, ids 0-1023) and the field start (X008 export 0: reset, sheet at 0x210000, the
  leader's set, the header's list) are the same on S2 and S3.

## X003's text colours, the Soulmate colour, the icon codes; S1's element icons (code + Beetle, 24 Nov 2026)

- **Text colours** (X003): a character element's VDP1 colour is a look-up table, `MEM16(0x0603C640) + colour * 4`
  (LUT mode 1, 4-bit pixels; `x003_char` 0x06038970), laid out from X003's table of 24 rows of 32 bytes at 0x0603C300
  (`x003_cells_init` 0x06036EF0, VDP1 handle 0x274): rows 0-16 and 23 are {0, 0x2000 | c, 0x2400 | c, 0x2008, 0x2408}:
  pixel 1 the fill, 2 the outline, 3 and 4 the shadow's (VDP2 sprite type 4, SPCTL 0x2024 mixed: bits 13-14 the priority
  register, 10-12 the colour-calculation ratio, so the outline is the fill's colour at ratio 1; CRAM offset 0). Colour c
  is CRAM index c, from X003's 224 colours at 0x0603AF80 (`x003_graphics_load` 0x06036DB0; the hue option turns only the
  window palette, CRAM 0x700 / 0xE0). The colours: 0 dark blue, 1 blue (Ice), 2 red, 3 hot pink (240, 8, 136: Fire, a
  name at 0 HP), 4 green (Wind), 5 light blue (0, 168, 232: the level names Partner to Trusted, the unshown tabs), 6
  yellow (Spark, headings), 7 white (the default), 8 black, 9 orange, 10 purple (72, 0, 168), 11 dark green, 12 brown,
  13 khaki, 14 light grey (Dark), 15 grey, 16 dark grey. **Rows 17-22 are never set** (X009, the film player, lies over
  0x0603C520-0x0603C5DF while it runs) and CRAM 17-22 and 24-31 are black and unused: free for new colours.
- **The Soulmate colour** is colour 23: the level name 0x189 is `{0008}{0018}Soulmate` (the battle message "Friendship
  with ... becomes Soulmate!", 0x92C / 0x92D, inserts it by code 25), and X003's shade task (0x06039F7C, every frame,
  field and battle) writes CRAM 23 (0x25F0002E) from its 32-colour cycle at 0x0603B484 at the end of each pass, so any
  text in colour 23 cycles.
- **Fixed advance and colour bits**: `x003_char`'s colour * 4 drops bits 30-31, so a colour word with bit 30 set draws as
  its low bits; `x003_print_codes` (export 15) sets the colour from code 8's argument, the expander having stored it less
  one (`{0008}{0006}` -> 5).
- **Fonts and codes in the translation**: the translated banks (S1, S2, S3, PD) use no character code from 0x85 to 0xFF
  (codes 0x80-0x84, star and arrows, only in the PD), but the name entry (X032's three pages 0x0608FDF4) offers the kana
  0x86-0xFD in the translation too; their kanji tables are empty (`*0x0020000C` = the trees' start, 0x002016F0), and
  header words 1, 2, 4, 5, 7, 8, 10, 11 are 0. Codes above 255 are 14 wide in `x003_measure`.
- **Status icons** (the menus module's data word 2, 0x06068018 in X021 / X011; X017's offsets 0x0608D868, 11 words):
  word-LZSS streams of 16 x 16 icons, a byte a pixel (CRAM indices); Curse is icon 8 (a ghost).
- **Scenario 1's element icons** (S1's status window, "MAGIC RESISTANCE"): S1's X017.BIN, a word-LZSS stream at file
  offset 0x66E8 (to 0x6AA0) decoding to 1,536 bytes: six 16 x 16 icons, a byte a pixel, fire, ice, lightning, wind,
  light (sparkles), dark (a figure with red eyes), 25 CRAM indices (0x06-0xBD) whose colours in X003's table are the
  same on S1 and S3 (checked: S1 NA state 10 against S3 state 11). No 16 x 16 icon for Earth exists on S1, S3 or the PD:
  S3 and the PD write the resistances as words (0xA9-0xAE: Fire Ice Spk Wnd Lght Drk; the Japanese discs as the kanji
  0x198-0x19D), S3's Bestiary uses the element spells' 24 x 24 icons (Golem's for Earth).
  The Earth icon (24 Nov, the user's choice E1 RotSprite) is therefore made at build time (tools/text/earth_icon.py: the S1 Ice
  crystal in browns turned 30 degrees, the user-supplied Negate tile in browns at 45 degrees on it, RotSprite x8). It adds four
  colours (CRAM 213-216, black in X003's table, which has them at +0x4780 + 2 * index; free by evidence of reads, 24 Nov: no VDP1 sprite or displayed VDP2 screen reaches them in 3,413 saved states, no picture of the four discs' ITEM_CG.DAT uses a texel 213-216 while 208 (232-238 pictures a disc) and 209-212 are in use, and only X003's table copy writes entries below 256: `Work/runs/agents/2026-11-24_qol6.md`): the icon block lists them
  (+6 their count, (u16 index, u16 word) pairs after the last icon) and `x003_char` writes them to colour RAM each time it draws an
  icon code, like colours 17 and 18.
- **The resistances**: record +0x8D + element (element 0 Earth, then Fire, Ice, Spark, Wind, Light, Dark); the status
  page shows +0x8E-+0x93 (x017_page_magic part 0), not Earth.
- **The friendship level** the page shows (`x013_pair_support`, X013 export 6) follows the pair's points: in Beetle
  (state 11, points set) 12 Partner, 25 Friend, 35 Trusted, 50 Soulmate.
- **Game state +0xF7** is read by nothing in S3's engine or any scene C (x002_carry_over copies it with the settings
  +0xF4-+0xFC); 0 in 59 saved states. +0x11C is not free (S1 and S2 scenes keep the blacksmith's item there).
- **X008's live words past a relinked code end** (scenario images): the nightly's Definitive S1 image's X008 in RAM
  differs from its file in 738 bytes from 0x0605AC59, inside the code region the relink leaves free (its code ends at
  0x0605A59C): something keeps data there at run time (found writing a relinked X008 into a running state; not traced).

- **A cursed name's colour end (O64, 24 Nov 2026).** WEAPON_TEXT mode 2 wraps the name in `{0008}{0013} ... {0008}{FFFF}`
  (tools/text/item_text.py). Code 8's value is stored -1 in the code buffer, so the end is 0xFFFE there (the message encoder
  cuts a string at a raw 0, so the end cannot be raw 0). `x003_expand` (0x060398B4) tracks the last colour its message set
  (code 8 values; code 7 = 7) and, when an item name (code 20) brings the end, writes that colour in its place; with none
  before it the end stays 0xFFFE and is resolved at run time: `x003_print_codes` (0x06038F88) returns to the colour it
  started with (the list path), the typing task (0x060379D8) to 7 (a stream starts at 7).

## A second read of the same offset on an open load slot, 1ST's loader (code + Beetle, 25 Nov 2026)

- **1ST's load records** (0x06024400, 16 of 32 bytes: +0 file id, +4 to, +8 byte offset, +12 bytes, +16 callback, +20 argument, +24
  state 2 queued / 1 reading) and **load slots** (0x060237E4, 8 of 12 bytes: +0 file id, +4 sectors still to read, +8 GFS handle).
  `s1st_load_cb` (0x06012238) seeks and sets the length (`gfs_19CD0` the sector `offset / 0x800`, `gfs_1A294` the sector count) only
  when the slot has no sectors left (`!MEM32(slot + 4)`); `s1st_load_job` (0x06011CA0) starts the GFS read (`gfs_1A188`) and counts
  the frames a read takes (0x06021554); after 300 it calls `s1st_cd_error` (0x06011AF0: 0x06021550 set, "CD READ ERROR!").
- **A read that never finished:** S1 Definitive, X032's save (S1 X1RAIL1): file 0x1DF (X033 through the bank's swap), offset 0x6000,
  0x800 bytes done, then offset 0x6000 again with 0x1000 bytes (slot 6, count 2): no data for 300 frames and on, the error screen
  from then on, the frame loop otherwise running (the master SH-2 in `sgl_frame_synch`'s wait). The directory entry was right (lba
  248,647, 30,720 bytes). Reads that start on a sector not read before (the table's sector once, then others) finish. So: after
  reading a file's sector on a slot, do not request that sector again from the same slot with a different length; read once, or
  keep the bytes (the cause below GFS is not established).


## The Synchronology's opening: the meeting in the Imperial district, X1SAR_W's scenes, the chapter cards (code + the chrono screenplay + Beetle, 25 Nov 2026; `SYNC_BATTLES.md` "The opening replan")

- **S2's X1SAR_W serves scenes 48, 49 and 50** (one map, SARA21.MPD). Scene 48's first visit (flag 0x800 clear) is one
  cutscene, `f_0605E180`: S2's whole version of the meeting with Synbios's party, its messages C 0x9B9-0x9E1 = the text
  bank's 0x91F-0x947 (C = bank + 0x9A), the explosions after Grace's 0x93F (sound 0x223, camera shake), Synbios's party
  leaving, then flag 0x800, mode 999 to scene 49 (0x31) entry 16. Scene 49 at the Imperial HQ's door (cell 12, flag 0x802
  clear, `f_06060708`): Campbell and Grantack (actor 0x4A, which the workbook names "Little Boy"), Campbell's 0x8FD
  "Please enter, Prince Medion", a 60-frame fade, flag 0x802, field +4 = 16. **Exit 16 is in scene 49's warp section
  only** (the file's warp table: 49: ..., 16 -> 50.16; 48's section stops at 15), so the workbook shows it as computed.
  Scene 50 (flag 0x803 clear, `f_0605F4DC`): Syntesis and Uryudo follow Crewart, ending with Uryudo's 0x91E, a fade and
  exit 1 to the Imperial HQ (X1S2SRM1, 56.1), whose first visit (flag 0x801 clear) is the generals' conversation, with
  a fade (`s1st_fade_142A8`, sound 0x279, 180 frames) between Arrawnt's 0x906 and Mageron's 0x907, and whose one exit
  goes to 49.12. Medion's own HQ is scene 51 (X1S_WJI, S2HONJ.MPD; exit 1 to 48.13 / 49.13), not the generals'.
- **S1's version** is X1SARA3's cell 2 (scene 43, flag 0x432 clear, `f_0605F14C`; C = bank + 0x135): 0x836-0x85D, the
  explosions after Grace's 0x856, flag 0x432 at its end (the cutscene's only saved write); exit 1 then goes to battle 6
  (B1) while flag 0x431 is clear.
- **The two versions are parallel line for line** from Dantares's "Hey, I don't like your tone!" (S1 0x83D = S2 0x922) to
  the farewell, each scenario's own hero silent where the other version gives the other hero a line, five places each way: S1's
  Synbios ". . ." 0x84B, 0x84D, 0x852, 0x857, 0x85C against S2's Synbios lines 0x934, 0x936, 0x93B, 0x940, 0x945, and
  S2's Medion ". . ." 0x92C, 0x935, 0x93C, 0x941, 0x944 against S1's Medion lines 0x843, 0x84C, 0x853, 0x858, 0x85B, each
  pair at the same place. Only the approaches differ (S1: the soldiers and Synbios's party, 0x837-0x83C, 0x83F; S2:
  Medion's party hearing it, 0x920, 0x921, 0x923, 0x925-0x928) and the endings (S1: Dantares's 0x85D; S2: Campbell's
  0x946, Grantack's 0x947).
- **Chapter cards are per bank and right in the all-in-one** (`emu/sync_run.py --cards`: the stile in VDP1 memory found
  among each disc's STTL1.SPR stiles): the Synchronology's opening shows S2's stile 1 (bank 2, scene 46, frame 5,554 on
  `test_builds/2026-11-25b/Definitive_sync`), S1's opening S1's stile 1 (bank 1, scene 38). S2's library loads its own
  file id 0x146, which the bank's file map sends to the bank's copy `_2F0146.SPR` (id 0x566); S3's file is 0x1B7. S2's
  chapter-1 card reads 第一章 第３王子の旅立ち, "Chapter 1: The Third Prince's Departure" (the 3 is Medion, the third prince).


## 1ST's read stream and the combat model's read-ahead (code + the CD log, 26 Nov 2026; SCENARIO_BANKS.md 16.6)

- **A load slot is a stream.** `s1st_load_cb` (0x06012238) seeks a file (`gfs_19CD0`, sector `offset / 0x800`) and sets its
  reading length (`gfs_1A294`, slot +4 = the sectors) only when the read has no address or the slot has no sectors left;
  otherwise the read takes the stream's next sectors whatever offset it names, and the load job takes the sectors read
  off slot +4 when a read finishes. A read with no address (to 0) is a read-ahead: it seeks, sets the length and drops its
  record (index 99).
- **The combat model.** `x014_preload` (0x06094854, export 0) is such a read-ahead of a pack sub-model: offset
  `x014_pack_entry(id) * stride`, length the pack's stride (the 12-byte rows at 0x0609AA00). X007 calls it for the acting
  unit at its turn (`x007_ovl_73_0` 0x06059A48, after the unit's sprite sheet) and for the target in `x007_scene_preload`
  (0x06059AA0), so the CD block holds the sub-model's directory, its four parts and every on-demand animation before the
  combat. In the combat (`x014_scene` 0x06089A4C, `side_anim`) the model load's reads (state 1: 0x800 bytes at offset 0;
  state 2: the four parts at their directory offsets) and then `x014_anim_preload` (0x060953AC: every animation entry
  before the action's id read into the model's buffer, one after another, offsets without the pack base) and
  `x014_anim_load` (0x06095424: the id's entry at `entry * stride + offset`) all take the stream in order, so the offsets
  only matter after `s1st_load_drop` (which the scene calls once the side's animation is in). `x014_anim_preload` exists to
  move the stream to the action's chunk; read with no stream it would read the wrong place (harmless only because the
  next read overwrites the buffer). X044 has a copy (`x044_anim_preload` 0x06079554; debug viewer only).
- **Seen on retail S3** (battle 301, the CD-log core, `Work/tmp/loadtime/p_s3ret_b301.jsonl`): at a unit's turn CBP07.CHP
  (31 sectors) then X8PC07X.BIN (91 sectors, the stride); the combat that follows reads only X2ST001.BIN, the target's
  X8PC868.BIN and X045.BIN. Data moved out of a sub-model's stride (an animation pool) costs a seek in the combat's black
  screen.

## Widescreen B: the one camera, the lights, the drawn window (code + Beetle, 26 Nov 2026; `OPT_WIDESCREEN_3D`)

- **Every 3D view's camera is made by `sgl_look_at` (1ST 0x06009BF8)** on an identity (1ST 0x0601568A(0), or the unit
  push 0x06015676): X005 `x005_draw_task` 0x0603DEFC, X006 `x006_frame` 0x06044E44 (twice: the view, then the LAST
  camera for `x006_sky`), X008 (2), X014 `x014_scene_task` 0x0608AC48 (each frame: look-at, `sgl_matrix_get` into 0x06023A60, its inverse 0x0600FAE8
  into 0x06023A30), X022 (a speaker's screen point), X044 (S3 and PD), EFFECT.BIN (lib_effect, lib_fx, 50 blocks), and
  the scene libraries and about 30 scene files of all four discs. So one change there, `diag(3/4, 1, 1)` taken first
  (`sgl_matrix_col_scale(m, 0xC000)` 0x0601571C before its `sgl_rot_z`), scales the x row of every camera: a projected
  x is focal x / z, so the 3D is drawn with 4/3 the horizontal field of view. Files that reset the matrix without a
  look-at draw screen-space things (X003's windows and hand cursor, X007's menu models, lib_scn07's scrolling sky plane,
  x1btl311's bolts; checked: lib_scn03, lib_scn07, x1btl311): they stay as drawn.
- **`sgl_matrix_get` (0x0600A274) stores the matrix transposed**: out[k], out[k+3], out[k+6] are row k's rotation,
  out[k+9] its translation; the camera's x row is out[0], out[3], out[6], out[9] (X006's copy 0x06048918, X014's 0x06023A60).
- **Projection**: the focal length GBR+104 is 512.0 on the field and battle map (horizontal view 34.7 degrees; 45.2 with
  B) and 386 in combat (0x01824977: 45 degrees; 57.4); the screen limits GBR+120..126 are -160..159 by -112..111 (combat
  -76..75). SGL's clip test 0x0600C91C and the point projections 0x0600C9F4 use the same matrix, so the culled set
  follows the wider view.
- **Nothing in the game logic reads a projected position**: X022 puts a speaker's message at the speaker's screen point
  (it follows the 3D), X008 draws a wall line, X014's and X006's horizon scrolls use only the y, X005's unit sprites and
  shadows put their corners +-w/2 in screen space around the projected centre (B leaves them 1.33x wide on the TV).
  X014's `x014_point_world` (0x0609878C) goes back through the true inverse (elimination, not a transpose), so the model
  points it keeps stay right; their rounding moves the combat camera's translation by 1-3 in 16.16 against the switch off.
- **The lights**: SGL lights an object through its matrix's transpose (`sgl_gour_draw` 0x06013374 for the real-time
  gouraud; the slave for the light `sgl_cmd_origin` 0x06009CC8 sends, command 36), and the game makes its lights
  through the camera (X006: the light angles turned on the camera, 0x06044E44; X014 `x014_model_render` 0x06095C40:
  `sgl_matrix_apply` 0x0600E914 with the camera loaded, also `x014_stages_draw` 0x0608FBE4; X044; block 58; lib_battle2's props).
  Both carry the 3/4, so a light's view x would be taken (3/4)^2: on the user's states 7 and 15 (combat) 68 of 87 and
  510 of 528 gouraud entries changed, side-lit faces darker. The two consumers scale the x they are given by 16/9; the
  parts of light table 2 (the light as given, not through the camera: X014's 0x0609CFC0, X044's 0x0607ED58, block 17's
  light) take the 3/4 at their producer first. Then 523 of 528 entries are the switch-off values in state 15 (the 5
  others one step off: the 3/4 and 16/9 round trip) and all in states 7, 11, 14, 17, 19, 21. X046's target marker sends a
  constant (0.577, 0.577, 0.577) (debug; comes out x 4/3).
- **The 2D and VDP2 layers are not touched**: windows, text, portraits (X003), the map's unit sprites, the NBG0 backdrop
  (scrolled by the camera's yaw: X006 `x006_sky` angle << 10, X014 head << 9, no zoom: the original's width, stretched
  1.33x on the TV, and its original scroll rate). The RBG0 ground plane (header bit 3: the sea, mist) is set from the LAST
  camera (`sgl_matrix_flip_z` 0x06009D28, 0x060153F0), so it widens with the 3D.
- **The drawn window against the wider view** (Work/tmp/wide/test: sweep.py, geo.py, window_rules.py): the 39 S3 story
  battles (Work/runs/scenes sc4-sc42_end, the user's saves entered), each driven by the pad as a player would (cancel to
  the cursor, the zoom through modes 0-2, the camera turned, the cursor held to each map edge), 681 battle-map frames per
  run; every 8th screen pixel cast onto the height map and the block it meets told against X006's places (the window
  rule reproduces X006's own VIEW_BX/BZ in all 1,362 frames). Ground on the map that the camera sees outside the 8 x 8
  window ("undrawn", the backdrop shows through, units over it): the original 4:3, 704 ahead, 1,150 samples in 69 frames
  (1,096 in the top 32 lines; worst frame 143 of 1,148, X1BTL315 in zoom mode 2); B with 704: 2,111 in 109; B with the
  window 768 ahead (built: `x006_view_window` 0x0604775C, `VIEW_AHEAD`) 1,239 in 91, 958 in the top 32 lines, worst
  frame 80 of 1,148 (X1BTL328, mode 2): about the original's own amount, 0.16 % of the samples. 736 and 800 do worse
  (800 and the level-direction rules uncover the ground at the bottom); full cover needs a window larger than X006's 64
  places. Polygons (SGL's count GBR+116, the queue's cap 1,500): highest with B 1,388 (X1BTL318; the original 1,113 in
  the same run), a run's maximum up by a median of 92; with the 768 window 1,388 and 1,354 (X1BTL308, 1,323 with 704).

## Widescreen C phase 1: X003's windows narrowed (code + Beetle, 26 Nov 2026; `OPT_WIDESCREEN_2D`)

- **Every window part, character and image is placed by `x003_task` (0x060379D8)**: per window a matrix (0x06015676, a
  push of the identity; translate (-160, -120); the window's translate +12/+14, scale +16, turn +20; translate by minus
  half its size), per element a push, its own translate +8/+10 and scale +12, and the four corners through
  `sgl_transform_point` (0x06009BCC) into the element's VDP1 command (+16, corners at +28..+42 of the element = the
  command's +12..+26). Types: 1 a character (corners -5..10 by -6..7 at its scale), 2 an image (portraits, item and spell
  icons, the field menu's icons; half sizes from the command's size word), 16-19 the edges, 20-23 the corners
  (`x003_sprite_corners` 0x060377EC); 3 is queued as it stands. The corners are VDP1's coordinates (the local origin is
  the screen's centre) and the slave writes them to VDP1 as they are: in 15 real-play states every element's command was
  found in VDP1's table with the same vertices. An element of a window that didn't move keeps flag 0x8000 and is only
  queued again, so a change to the placement shows only on elements made after it (a switch set at build time is
  fine; installed into a running state, the elements must be marked to be made again: +46 &= 0x7FFF).
- **SGL's translate rounds down at each step**: `m[3] += (m[0] * x) >> 16` (1ST 0x060055BC), the translation in whole
  units. X003 works in whole pixels, so with the identity every step is exact; with a 3/4 column (`sgl_matrix_scale`
  before the -160, the study's one call) each translate drops its fraction: in state 11 none of the 80 elements landed
  on round(x * 3/4), up to 3 pixels left, and differently for each part (a character's corners, the window's edges and
  corners went through different steps). So C rounds the finished corners instead: x = (3x + 2) >> 2.
- **The shading behind the windows** (`x003_task2` 0x06039F7C, the VDP2 line window 0x0603B6F0 -> 0x25E57C00, 240 lines x
  {start, end} in half pixels, clamped 0..640): each kind-0 window's corners projected in screen pixels (the identity,
  no -160), turned windows by their four corners. C maps those x as 40 + round(x * 3/4) (= 160 + round((x - 160) * 3/4),
  the same pixel as the frames), then the original's doubling and clamps.
- **The cursors are not elements**: `x003_cursors` (0x0603A9B0, called at the end of `x003_task`) draws the box
  (`x003_box` 0x0603A5AC: raw commands, x = window left + the cursor's offset - 160) and the 3D hand (`x003_hand`
  0x0603A4B4: its own identity, translate ((x - 160) << 16, ...)) from the window's +8..+14 in original pixels. With
  WIDESCREEN_2D alone they stay where the original puts them, beside the narrowed window (state 12, the shop: the box
  around a name sticks out left of its list).
- **Text at 3/4**: a glyph is a 16 x 16 4-bit texture (`x003_glyph` 0x06038CA8 from the 1-bit rows, strokes 1 pixel) drawn
  as a distorted sprite; VDP1 samples with no filtering, so at 3/4 one texel column in four is not drawn. Thin vertical
  strokes vanish at some positions: in state 12 "2080" reads as "2060", "300" as "399", "Potion" as "Pction"; the HUD's
  name and level likewise (Work/reports/widescreen_c_2026-11-26/widescreen_c_text_closeup.png). Icons and portraits
  lose a column in four the same way (coarser, still readable).
- **What goes through X003** (the user's S3 states and a boot of the original disc, every element of every open window,
  987 in 15 frames): the dialogue windows and X017's portraits, the shop's windows (list, price, gold, equipment), YES/NO,
  the field menu (its four icons are type 2 images), the battle map's unit and land-effect windows and item menu, the
  combat HUD windows and the spell-name banner, the start's load-record menu (the wizard's scene). Only types 1, 2 and
  16-23 occurred.

## The screen mode and what SGL sizes from it; VDP1's frame-buffer store (code + Beetle, 26 Nov 2026; the 352 study)

- **The TV mode is set once**: `s1st_hw_init` (1ST 0x06010758) calls `fs_system_reinit` (0x06020B18, SGL's slInitSystem)
  with mode 1 (320 x 240) and frame period -2 (30 a second, +176 bit 7: the frame buffers change only when VDP1 has
  ended). It is the only caller in S3's modules. SGL's modes: 0-3 at 320 (224/240/256 lines), 4-7 at 352, 8-11 at 640,
  12-15 at 704, +16 interlaced; half sizes at 0x0600D550, TVMD's low byte at 0x0600D5D0. Mode bit 2 changes the system
  clock through the BIOS (`*0x06000320`, last state `*0x06000324`): 28.6364 MHz for 352/704, 26.8466 for 320/640.
  Mode bit 3 sets VDP1's TVMR bit 0, the 8-bit 1024 x 256 frame buffer, for 640/704 (`sgl_screen_init` 0x0601001C).
- **Sized from the mode**: `sgl_vdp2_init` 0x0600D2F0: the TVMD image GBR+192 (0x060FFCC0; the whole register image,
  0x90 words, is DMA'd to VDP2 at each due V-blank, `sgl_isr_vblank_in` 0x0600407E) and the screen size GBR+128 (X014's
  combat window and X044's read it). `sgl_screen_init`: VDP1's system clip (VRAM +0x14), FBCR, PTMR 2, EWRR 0x58FF
  (352 x 256 whatever the mode). The slave's screen set-up (1ST 0x06015970): the default window block 0x060FFEFC (a user
  clip command image, and a local coordinate command at 0x060FFF28; `sgl_frame_synch` 0x0600E722 makes GBR+104..+152
  from it each frame) and **the frame's clear sprite**: the template 0x06015BAC (ctl 0x0501, a scaled sprite with the
  zoom point upper left; PMOD 0x0868 and SRCA 0x179E put there by `s1st_10724` 0x06010724), corner -half size, size
  2 x half - 1. The master puts it first in the list's indirect DMA table (0x0600E99C, when 0x260FFCB0 bit 7), so it is
  the list's first drawing command. The slave's window command (`sgl_window_set` 0x0600E5EC -> 0x06015AEC) rewrites its
  corner to -centre but not its size. SGL never asks VDP1 to erase (`sgl_isr_vblank_out` 0x060041D4 writes FBCR 3,
  change only): this sprite is the frame's erase. `sgl_work_reset` 0x0600DF7C puts half the screen size into RBG0's
  Px/Py and Cx/Cy (rotation records 0x060FFE1C / 0x060FFE84, words 13 and 15).
- **Hard-coded 320**: `sgl_window_set(0, 8, 0x13F, 0xE7, .., 0xA0, 120)` with `sgl_window_b(0, 8, 0x13F, 0xE7)` in 1ST
  `s1st_display_init` 0x06010844 and X006 `x006_map_init` 0x06044040, S3's x1daidai and x1hnend2, S2's x1hnend, PD's
  x1illust (which also uses a 640 x 448 window). VDP2's W0 and W1 start as (0, 0)-(638, 446) half pixels (SGL's register
  image 0x0600D650 + 0xC0); `sgl_window_b` 0x0600CCD4 sets W1. WCTLA 0x030C, WCTLC 0x000C: NBG0 and RBG0 are shown only
  inside W1; NBG1 through W0's line table (X003's shading, 0x0603B6F0). BGON 0x111E in towns, 0x011F in combat, 0x111F
  on the battle map.
- **The frame change** (+176 bit 7): at the due V-blank `sgl_isr_vblank_out` tests VDP1's EDSR CEF (0x06004244; not ended:
  another V-blank, 0x060042EE) and the game's frame flag 0x260FFCA8 (0x0600424C), then FBCR 3 (0x06004250). Watching
  0x06004240 / 0x06004248 / 0x06004250 in Beetle tells a VDP1-late frame from a CPU-late one.
- **VDP1's frame-buffer store**: 1ST `s1st_fb_copy` 0x06011740 and `s1st_fb_copy_start` 0x06011878 (job 0x060119B8; the
  page word 0x25CBC408, row 241 x 4, 0xFB00 / 0xFB01) keep data in the frame buffers' off-screen columns x 320-511: the
  start address is offset + 0x25C80280, rows of 0x180 bytes 0x400 apart, up to 0x18000 a page. X007 (x007.c:4167, 4195)
  parks 0x06070000-0x06087FFF there around each combat scene (96 KB: offset 0xC000, page 0xFB00 0xC000-0x17FFF, page
  0xFB01 0-0xBFFF) and reads it back after. In the user's S3 states the columns hold 41,000-45,000 non-zero words a
  page. Anything VDP1 draws at x 320 or more corrupts it: with a 352-wide clip and clear sprite (the 352 debug patch)
  sc5's combat faulted about 300 frames in (master PC 0x06010632); with the store moved to x 352-511 (rows of 0x140
  bytes, 80 KB a page) and the parked data moved, the battle went on (1,600 frames). Work/reports/widescreen_352_2026-11-26.
- **Colour calculation VDP1 is asked for** (one frame each, the user's states): gouraud (PMOD mode 4) on 655 of 773
  drawing commands in combat (15), 367 of 443 on the battle map (22), 189 of 289 (7), 67 of 161 in a town (11); RGB
  texture sprites 576 / 426 / 130 / 72; half-transparency only in menus (the shop list's bar). The 8-bit frame buffer
  of the 640/704 modes holds palette codes and does none of it.

## Scene-C slips from SF3PC's story run; the original's own reads of low addresses (code + Beetle, 26 Nov 2026; SF3PC requests 14-18)

- **X1SINKO's ice particles** (`f_060609F4`, the task Yasha's cutscene `f_0605E9B0` adds before the Art of Trinity,
  scene 147 entry 5 after battle 24): 80 frames in 100 an object 0x1191 (script 0x0606409C) at x = r3 % 128 + 0x43C,
  y = -(r2 % 70), z = r1 % 128 + 0x27C, r1-r3 the three `s1st_rand16()` in call order (0x06060A0E, 0x06060A32,
  0x06060A56). The original divides through SHC's shift helpers 0x06020DFE (7 `shar r4`) and 0x06020E00 (6): they
  shift r4 in place and leave r0 alone, so `r0 - (r4 << 7)` is the remainder (the /70 by `dmuls.l 0xEA0EA0EB`, the
  sign fix `shll; subc`). Ghidra's draft took the helper's r4 as the result and computed `q + r * -0x80`: particles some
  30,000 units off that never reached their end, X005's 80 objects filled, and `f_06060B98` (the original's loop: 31
  objects made, retrying while `x005_obj_create` returns 0) never ended: the hang SF3PC met in 147.5 (a Saturn image
  of the same C runs the same code). GCC -Os compiles the C `%` to the same shift helpers and a `dmuls.l`, no libcall.
- **Calls through the 0x06078000 overlay named after X033.** `tools/ghidra/scenes_import.py` maps X033 at 0x06078000
  for every scene (its FIELD and BATTLE lists), so the drafts named a call into X023, X025, X026, X027 or X044 after
  X033's export there and gave it X033's parameter count. Two of them lost an argument: X027's export 0
  `x027_blacksmith(msg)` drafted `x033_new_game()` in 7 scenes (the original's r4: X1DLROOM 0x9F8, X1FUTTIN 0xA22,
  X1GLRM01 0x984, X1HOWIN 0xA35, X1LEMIN2 0xA0B, X1OH_RM 0xA31, X1SHOP_T 0xA23: the smith's text decoded from whatever
  r4 held) and X026's export 3 `x026_deposit(msg, label)` drafted `x033_apply_pending_exp(msg)` in 15 S3 HQs (r5, the
  label base X026 keeps at 0x0607F708 for the depot windows' 9 labels, the withdraw's value beside it: 0x959-0x9E4).
  S1's and S2's HQs already passed it. `tools/decomp/call_args.py` (8 Nov) didn't see them: it counted an engine
  function's registers by its own address and at the 0x06070000 slots only, so a call through any other export slot
  was never checked. Its `module_slots()` now counts every module's export slots (the base from the .setup), a shared
  non-overlay base (0x06054500 X007/X008, 0x06068000 X011/X021) by the file's own module, an overlay's by the largest.
  Over S3, S1, S2 and the PD that finds the 22 calls and nothing else that changes behaviour: X1DLMANT, X1LEMONC,
  X1FNKA01 and X1FNKA6 set r4 for X008's export 21 (`x008_place_names`, which writes r4 before reading it) and S1's and
  S2's battle files r5 = 0 for X007's export 16 (`x007_unit_vanish`, r5 written first): the original's leftovers.
- **Stack arguments dropped where call_args couldn't pair the calls** (a call inside a function-like macro, or a function
  whose C makes a different number of calls to the target than the original: `--stack` skipped those): X1BTL309's
  `GO_TO_CELL` gave export 28 (`x012_path_to`, six parameters) four, so `x012_cost_at` read the caller's stack words as
  the cost map (SF3PC saw 0x12C4); the original pushes attr then cost at all four calls (0x06060834-0x06060BA8).
  X1BTL309's unit 0x90 gave export 39 (`x012_ai_approach`, six) four; the original pushes mode 2 and ctx (0x0606067E).
  X1BTL328's `RIG_MOVE` gave X022's export 69 (`x022_obj_move_timed(o, x, y, z, frames)`) four; the original pushes the
  frames (40 in the four cannon shots, 60, 30, 30). A scan with the macros expanded and unpaired functions checked by
  their fewest pushes found no other.
- **X1BTL308's gate: the original's own call.** `b308_after_turn` (scene hook 8, 0x0605E230), when unit 0x94 is at 0 HP
  and still on the field, clears its +0x99 and calls 0x060701A4 with r4 = 0x94, r5 = r6 = 0x10000000 (0x0605E27A-
  0x0605E286): X022's export 35 (an actor sent far away, as `x022_actor_set_pos(63, 0x10000000, 0x10000000)` does in
  the scene's cutscene), but in battle X012 sits there and its export 35 is `x012_ai_item(unit, cost, attr, act, ctx)`.
  It runs `x012_unit_move_range(0x94, 0x10000000, 0x10000000)` (hook 35, the hostiles' cells blocked and unblocked in
  the attribute map, the cost map filled, 0x0607BAE0 = 2) and returns 0 at the item count: the gate carries no item
  (record 0x06032060 +0x2C/+0x30 all 0 in battle 8's states), so act (r7, not set by the hook) and ctx are never used.
  On a Saturn 0x10000000 is the cached alias of 0x00000000: the SH-2 drives 27 address lines (Beetle's
  `ExtBusRead_INLINE`: `A &= (1 << 27) - 1`), so the maps lie on the BIOS ROM: writes go nowhere (write-through, no
  allocate on a miss; a line already in the cache takes the written value until it is evicted), reads return BIOS
  bytes. Nothing of it outlasts the call but 0x0607BAE0 = 2, the same on any machine. Our C matches.
- **Reads of low addresses SF3PC logged** (its `--low-log`): `x022_set_color_base` 0x0C, 0x14 (chapter 6, battle 26's
  end) is X1BTL326's `last_words` (0x0605F0CC): for each talker (0x80-0x82) in the battle, on the field and at 0 HP it
  begins a cutscene and moves the camera to its object's x (+12) and z (+20), the object from X007 1 taken without a
  check; the original does the same (`mov.l @(12,r10)`, `@(20,r10)` at 0x0605F11C), so a talker with no object makes
  the original read the BIOS words at 0x0C and 0x14 too (SF3PC reached it after its driver's forced win, every
  enemy's HP set to 0 with no combat). `x014_ramp_of` 0x4C (the final chapter) is EFFECT block 58's `e58_grid_step`
  (Proserpina, 0x0604BF84): it reads the near side's model record +76 (its VDP1 colour bank) twice with no check for no
  near side, as the original does at 0x0604C1FC-0x0604C21C (`EF_SIDE0` = *X014_VAR(95)); with no near side the original
  reads the BIOS halfword at 0x4C and copies its palette to VDP1 colour table 0x25C00000 + 8 x that. Both are the
  original's; the PC matches it by returning the BIOS bytes. `sgl_gour_shade` reading 0x00020021-0x0002005F and
  0x00060000-0x0006003E (battle 9) is not traced (`OPEN_ISSUES.md` O106): those are colour ramps 53 and 49, past X014's
  49-entry table at 0x0609A91C (49: 0x00060000, 53: 0x00020021), chosen by a model item's light byte (+1) 0x35 / 0x31,
  bits 4 and 5 both set. `x014_part_draw` (both calls, 0x06095A36 and 0x06095BB6), `x014_ramp_of`, `x014_light_cb` (keeps
  bits 4-7), EFFECT's `ef_attr_flat` / `ef_attr_smooth` (each clears the other's bit) and `e19_item_flag` (ORs bit 4 in)
  are the original's instructions in C. On a Saturn ramp 0x00020021 would make 1ST's `mov.w @(r0,r10),r0` (0x060132E4)
  misaligned, a CPU address error (Beetle's `MemRead` raises PEX_CPUADDR) and 1ST's ADDRESS ERROR stop, so either the
  item never gets both bits there or the original stops as well.

## Widescreen 352, phase 1: the mode in the C (code + Beetle, 26 Nov 2026; `OPT_WIDESCREEN_352`)

- **One valued switch**: 0 off, 1 (a) the 352 x 240 mode with the 3D at the original scale (its centre at 176), 2 (b) the
  same with the camera's x at 0.825 (B's `sgl_look_at` path with WIDE_X 0xD333, lights 0x1781F = 1 / 0.825^2). Everything
  that still said 320 is made from `WIDE_W` (decomp/include/widescreen.h): `s1st_hw_init` 0x06010758 passes SGL mode
  `WIDE_MODE` (5) to `fs_system_reinit`; the six window sites call `sgl_window_set(0, 8, 0x15F, 0xE7, .., 0xB0, 120)` and
  `sgl_window_b(0, 8, 0x15F, 0xE7)`; `s1st_display_init` writes W0's end 702 into SGL's register image (0x060FFD84: the
  copy SGL makes of its table 0x0600D650 holds 638 whatever the mode, and nothing in the C calls `sgl_window_a`
  0x0600CCB8); `x003_task2` 0x06039F7C adds 16 to the windows' projected screen x (axis-aligned: pt[0], pt[3]; turned:
  each line's xl and xr) and clamps at 704 half pixels (+8 bytes: 0x494 -> 0x49C); `s1st_fb_copy` 0x06011740 /
  `s1st_fb_copy_start` 0x06011878 keep the store at x 352-511 (0x25C802C0 + row * 0x400 + column, rows of 0x140 bytes,
  pages of 0x14000; X007's 0xC000 + 0x18000 then lies in rows 153-255 of page 0xFB00 and 0-204 of 0xFB01, clear of the
  page word at row 241, x 4). The 352 copy is a separate loop in front of the original's (0xA0 bytes against 0x158;
  `off / 0x140` is GCC's multiply and `___ashiftrt_r4_7`, the same libgcc path the original's `off / 6` takes).
- **With 352 on, it decides the other two switches**: `WIDE_3D_ON` = (352 ? 352 == 2 : WIDESCREEN_3D), `WIDE_2D_ON` = 0
  (the 2D is re-centred, not narrowed), and `x003_wide_corners` is not compiled (`#if OPT_WIDESCREEN_2D &&
  !OPT_WIDESCREEN_352`). So the objects with 352 = 1 equal those with 352 = 1 + WIDESCREEN_3D (1st.c, x003.c, x006.c,
  x014.c, x044.c, block 17, the four scenes), and 352 = 2 equals 352 = 2 + 3D + 2D: any mix the widescreen item can
  give is one of B, C, (a), (b).
- **PD's picture viewer** (x1illust `f_0605E9E0`) switches SGL's mode itself (`f_0605E152`: TVMD's low byte and RBG0's
  centre from SGL's tables; it returns 0 and changes nothing when the new mode's bit 2, the clock, differs from the
  current one). In the 352 game 0x18 (640 x 448 interlaced) would be refused, so it asks for 0x1C (704 x 448) and goes
  back to 5. Its own 640 layout (window 0x27F / centre 0x140, NBG0's window 0x40-0x23F and the pan limits) is unchanged:
  the picture sits 32 pixels left of the 704 frame's middle (not run; phase 2's scene sweep).
- **Checked in the user's states** (22, 5, 15, 11, 12; Work/tmp/wide352p1/test/w352p.py: the state switched to 352 as
  the study's harness does, the branch's compiled `s1st_fb_copy`, `s1st_fb_copy_start`, `x003_task`, `x003_task2` (and for
  (b) `sgl_look_at`, `sgl_cmd_origin`, `sgl_gour_draw`, `x014_model_render`, `x006_view_window`) in cartridge RAM, the
  parked battle modules moved to the new layout): after 10 frames VDP1's whole VRAM (commands, gouraud tables, textures),
  both frame buffers, VDP2's VRAM and colour RAM, SGL's register image (but +4, TVSTAT, read-only), window block, screen
  words, X003's span table and the clear sprite are identical to the study's mock-ups (a) and (b) re-centred (`acf`,
  `bcf`) in all 10 runs. Predicted values seen: TVMD 0x8111, GBR+128 352 x 240, W0 / W1 ends 702, user clip 0..351,
  local origin 176, clear sprite -176 .. 351 x 239, RBG0 Px / Cx 176, every shaded line + 32 half pixels; (b)'s camera x
  row 0.825 of the original's (state 22: -5,300 against -6,424).

## Widescreen 352, phase 2: AI and random outcomes under the 28.64 MHz clock (Beetle, 26 Nov 2026; O111)

- **The test** (Work/tmp/wide352p2/test: `p2.py` a run, `lane.py` a queue lane, `cmp2.py` the turn-level comparison and
  verdict, `mech.py` where the random streams part, `diag.py` the draws game frame by game frame, `summary.py` the table).
  Each S3 story battle from its load state (Work/runs/scenes sc<N>_load), AI against AI (record +0x96 set on the frame a
  force member is on the field without it; B held while an X003 text window is open, else tapped for 2 game frames in 20
  by the game-frame counter 0x06029A18), on the original disc as orig (320), Pa and Pb (the state switched to 352 by the
  study's patch, the branch's 352 C installed: wide352p1's w352p.py). The patch sets SMPC CurrentClockDivisor 61; Beetle
  takes VDP2 Clock28M and the SMPC, sound and CD block ratios from it at the next frame start (smpc.cpp SMPC_StartFrame),
  so the CD block and the 68K keep real time and a patched state matches a real 352 boot (story_a's states: divisor 61,
  Clock28M 1, SMPC_ClockRatio 0x23C23C23). Logged by turn: GS +0x11F the round, +0x2A the index, the actor, every unit on
  the field (cell, HP, MP, statuses +0x9B-0xA9), the seed GBR+0x33C, the game frames (sgl_frame_synch 0x0600E722 entries)
  and SGL random draws (0x0600E820 entries) so far; each X013 action (export 0, 0x06080B5C: the action at 0x0605DC00, the
  actor's cell; at the captured return the critical 0x06087EA0, counter 0x06087EA1, miss 0x06087EA2, damage 0x06087E78
  (s32), EXP, the hit list 0x06087EB8); 1ST's 16 read records (0x06024400 + 32 i, +24 the state) with their first and last
  V-blank and game frame. Two runs depart at the first turn whose units, order or action differ. The original's spread:
  the original again with lockstep's first 8 perturbations (`delay_hook`: 500-8,000 cycles a game frame, a V-blank or
  before the slave's frame-end job, start phases of half and a whole V-blank) to 900 V-blanks past the departure, and
  `spread_verdict`'s rule at the turn level.
- **The original holds its course; 352 leaves it.** Battles 4, 5, 6: under all 8 perturbations the original kept the same
  seed at every turn (sc4 with +2,000 a frame: another seed from turn 7, the same outcomes). 320 with the branch's
  switch-off C for the same four functions installed (P0: `s1st_fb_copy`, `s1st_fb_copy_start`, `x003_task`,
  `x003_task2`) kept the original's seeds at every turn of battles 4 and 6 (10,000 V-blanks). Pa and Pb depart within the
  first rounds (battle 4: (a) the seed from turn 10, the outcomes from turn 15; (b) from turn 7; battle 5: (a) the same
  over 20 turns, (b) from turn 8 / 10; battle 6: both seeds from turn 3, outcomes from turns 10 / 11; battle 7: from turn
  28), and Pa / Pb with the perturbations depart the same way: two stable courses, the clock's difference far outside the
  original's spread. Per battle: Work/runs/agents/2026-11-26_wide352p2.md.
- **Mechanism 1: game frames in real-time stages.** Every game frame draws SGL random numbers: one in `sgl_frame_synch`
  (0x0600E74A), and the frame's tasks more: X014 `x014_cam_update`'s camera shake (3 a frame while 0x0609D1BC is 1 or 3;
  returns 0x0608E5FE / E616 / E62C), the spell effects' particles (the effect block in RAM: returns 0x0604B13C, 0x0604BFFC,
  0x0604C00A, 0x0604C05C, 2-32 a frame), the battle scene file's animations (0x0605FF14-0x0605FFEC, 0x0605EB8E-0x0605EBBC).
  At 352 the SH-2s, SCU and VDP1 run 6.7% faster while the CD block, the 68K and the V-blank keep real time, so fewer
  frames run late (3 V-blanks or more) and a stage bounded by real time holds more game frames. Battle 6, turn 2: the read
  of file 229 took 34 V-blanks in both, 16 game frames at 320 and 17 at 352; the turn 472 / 474 game frames and 3,134 /
  3,143 draws; X014's shake ran game frames 275-311 (V-blanks 952-1025) at 320 and 275-312 (939-1014) at 352. Battle 4: an
  effect's particle burst began 29 game frames (59 V-blanks) into its stage at 320 and 30 (61) at 352. One frame more or
  less moves the seed, and the next roll (hit, critical, damage spread, the turn order's bonus) differs.
- **Mechanism 2: X012's unwritten stack.** Battle 7, turn 27 (unit 0x2A's AI move): 49 game frames at 320, 40 at 352
  from the same seed, another destination. With the master stack below r15 filled after every frame in both runs
  (SYNTHETIC, lockstep `poison_stack`), 320 and 352 agree for 35 turns (3,200 V-blanks): the move picker's scores for
  unreachable candidates are read without being written ("Lockstep and the original's timing spread"), and hold what the
  V-blank interrupt's CD pass left below the r15 it interrupted; at 352 the interrupt falls elsewhere in the computation.
- **Holding 352 to the original's pacing would not restore it.** Pa65 / Pb65 (SYNTHETIC: Pa / Pb with the 320 clock and
  display timing kept, VDP1 drawing 352 wide, VDP2 showing 320 of it: the ideal of a pacing fix that makes each 352 frame
  late exactly when the same work would be late at 26.85 MHz) depart too: battle 6, (a) from turn 24 (seed 18), (b) from
  turn 11 (seed 10). The 352 picture is more work per frame than the original's (VDP1 fills 10% more width; (b)'s wider
  view has more polygons; the sweep's CPU-late frames: orig 4,539, Pa 4,134, Pb 4,343), so its frames run late at other
  frames than the original's even at the original's clock, and mechanism 2 depends on where in a frame the interrupt
  lands, which no frame-level pacing keeps. A pacing in SGL (the frame's ready time, set by the slave at 0x0600EA38 in
  job 4, against the free-running timer from the swap in `sgl_isr_vblank_out` 0x060041D4, scaled 61 / 65) is therefore
  not proposed.
- **What would make the outcomes independent of the clock** (a design, not built: it changes the original's random
  sequence at 320 too, so it is a gameplay choice, the user's): (1) two generators: the logic's draws (X012's AI, X013's
  rolls, X007's turn order 0x06056B18, the scenes' rules) keep SGL's seed GBR+0x33C, the presentation's draws (the per-frame
  draw in `sgl_frame_synch`, `x014_cam_update`, the effect library and blocks, the scene files' animations, 1ST's
  draws returning to 0x060137D0) take a second seed, so the logic's stream advances only with logic draws whatever the frame count;
  (2) X012's unreachable-candidate scores read as a fixed value instead of the stack's leftovers (x012_ai_wander,
  x012_ai_magic's unset scores). With both, 320 and 352 (and any C speed) play a battle alike for the same input, with the
  original's rules and odds but not its exact sequence. Every caller of `sgl_rand16` (0x0600E820) and its wrappers has to
  be classified as logic or presentation first.

## The Synchronology's line cuts: X022's skip, the field's first event, a battle's two bosses (code + Beetle, 26 Nov 2026; `SYNC_BATTLES.md` "Phase 2")

- **X022's skip flag** (FADE[2], 0x06023AF8; set to -1 by the debug task 0x06070504 while R is held in debug mode, 0
  by L and by every cutscene's begin, `x022_begin`): while it is not 0, `x022_wait` returns at once and the say functions
  (exports 18, 24, 25, 26, 27) only count the message (FADE[5], 0x06023B04) and set the speaker; portraits are not
  preloaded. Walks, animation waits, script waits, camera waits and 1ST's fades still take their frames. The phase-2 cuts
  use it with a positive value (the message to stop at); in BANK_SYNC builds X005's move-to (export 4) then puts the
  object at the point at once (velocity 0, targets dropped, as its within-1.0 case), its turn-toward and face-each-other
  (exports 18, 17) set the facing at once, and X022's turn-to (export 44) and animation waits (exports 37, 38) return
  at once. Script waits (X005 export 28) and camera rotations still take their frames. 1ST's `s1st_fade_142A8` (the
  generals' blackout) fades to 0x0602196A's colour, a dark tint, not black: the room shows dimly through the ticking.
- **A scene's first event at once:** a type-2 region word set by the scene's slot 5 (its set-up, which `x008_field`
  calls after clearing the regions) makes the field skip the arrival (its `s1st_fade_in(115, 30)` and the place names:
  they run only with every region word 0) and run that cell's event in its first loop (`x008_region2`: kind 2, key bits
  0x000 run always). Region word 1 set by slot 5 ends the field at once with that value (999: the game state's scene and
  entry). X1SAR_W's cell 10 event is {0x0002, 0x000A, cond -1, 0x06060B24}; X1S2SRM1's slot 5 is `f_0605EA00`.
- **S1's meeting** is X1SARA3 `f_0605E17C` (cell 2's event entry {0x0002, 0x0002, -1, 0x0605E17C} at 0x06060BB0; the
  25 Nov note's 0x0605F14C was a slip).
- **S1's battle B3 (battle 3, row 8, X1BTL103) has two leaders**: `f_0605F1D8`, run after every action, drops every
  monster 0x80-0xBB to HP 0 once `x012_find_boss`'s unit and unit 0x87 are both down (0x87 heads the group 0x87-0x8D,
  its list at 0x06061474, which `f_0605F30C` brings in); X007's turn loop then finds no counting monster: won, slot 9,
  flag 0x380 + 3, the battle's end and exit 1 to 73.1 (the post-battle scene). So "the blackout following the death of the
  second boss" is the battle's end: the move 8 -> 73.
  (30 Nov 2026) `f_0605F1D8` is the file's slot 8 (X007 calls slot 8 with the unit after every action, before the
  unit-down warp-out; a non-zero return ends the battle with that result, 61 keeping a continuation record). The Synchronology
  cuts B3 there when exactly one of the two (the boss `x012_find_boss` names, unit 0x87) is at 0 HP: `SYNC_BATTLES.md` "S1's
  battle B3 in two". The S2 side: X1S2SRM1's conversation in `f_0605EAF0` has Crewart (actor 0x44) say 0x92C (C counter 0x9C6)
  and walk off by set-pos at the end of his walk; Fiderit's 0x933 is C 0x9CD (say number 45 after the blackout's 0x9A1).

## Address-like data words the relink lists as "middle"; an original S1 save on a unified-save build (code + Beetle, 26 Nov 2026; SF3PC requests 23, 24)

- **1ST 0x0600AC64 = 0x06020604 is not a pointer.** It is entries 608 and 609 of sgl_atan2's halfword table at 0x0600A7A4
  (4,097 steps up to 0x2000; 0x0602, 0x0604), read only by `*(s16 *)(0x0600A7A4 + q)` (1st_sgl2.c, the table KEEP'd at
  0x0600A784 with the octant jump table). The pair happens to spell an address inside `fs_cmd_filter_sub_set`
  (0x06020590-0x06020647), so relink_modules lists it as a word naming the middle of a C function. Every relinked image
  (S1, S2, PD, all-in-one) has it.
- **X013 0x06086D14 = 0x06080C10 is not a pointer either:** bytes 6, 8, 12, 16 of `x013_weapon_table`'s table at 0x06086D04
  (export 9, 0x06081A54: 4 rows of 5 bytes, by weapon-skill level then the weapon's spell rank, read a byte at a time),
  row 3 columns 1-4. 0x06080C10 is inside `x013_action` (0x06080B5C).
- Both stay as they are (the relink leaves them, which is right); since 26 Nov banks_build's manifests list them under
  `data_words` with the reader (DATA_WORDS) instead of `middle`. The PD build's relinked X026 / X044 have `middle` words
  too, but the PD image takes the PD's own builds of those (pd_own), so they are not on its disc.
- **An original S1 or S2 save on a SAVE_UNIFIED build is widened before X002 reads it** (stage c, 23 Nov): X032's
  `x002_load` is `su_load` (x032.c, the switch's #define), which runs `su_prepare` -> `su_widen` (X039 0x060C5700: the 21
  or 40 records moved from +0x23F8 to +0x35D8, the last byte first; monsters 34-59 cleared; the characters past the
  file's from the game; the item ids to the registry's; the depot and deals into X002's counts on a Continue) and only
  then X002 export 31, whose `x002_save_data` (0x0602B1D4) takes S3's layout for 0xF31x / 0xF32x under the switch.
  `su_refused` lets an original file through when its size is its word's (S1 0x3268, S2 0x3F78, S3 24,344) and refuses
  another size (SF3X's compressed saves). X032's list reads an original S1 / S2 file's leader from +0x23F8 (x032.c,
  `SU_ORIG_CHARS`). Nothing else calls X002 export 31 or 32 (0x0602A174 / 0x0602A180: only S3's and the PD's X032).

## S1's Yes/Nos that S2 reads back: Garzel's demand and the Railway Switching Point (code, 26 Nov 2026; Leaders Speak round 39)

- **X1BTL115** (S1 battle 15, the Suspension Bridge) `f_0605E7D4`: Garzel's "Put down your weapons ... hand over Benetram!" (port 0x9A3, closing code 0x1E) then `x022_ask_yes_no` (X022 export 93, 0x0607045C: X021's question, 0 Yes, 1 No, cancel 1); both answers have Synbios say 0x9A4 (disc 0x86F, ". . .") and then Yes: 0x9A5 "Don't allow them to trick you" and flag 0x42A set; No: 0x9A6 "I see... uncooperative" and 0x42A cleared. S2's **X1EV210** shows X5B210EV 0x8F6 (Medion's "we will agree to hand over King Benetram, but only after...") with the flag, 0x8F8 ("Do you really believe...") without.
- **X1TWN108** (scene 70, after battle 12) `f_0605E390` (on entering, flag 0x454 clear): Varlant's "Are you here to assist me?" (0x983) then `x022_ask_yes_no`: 1 (No) sets flag 0x420; Synbios 0x984 (0x84F). Medion's offer (0x990) then X021 export 14 (0x060680A8, mode 1): 1 sets 0x421; the scene prints flag 0x421 with `s1st_debug_print_dec`; Synbios 0x991 (0x85C). **X1TWN08B** (scene 71, after battle 13 in the chronological screenplay) has the same conversation with `x022_ask_yes_no` for both. S2's **X1FED45** shows X5BTL205 0x8FE / 0x8FF by 0x420 (clear / set) and 0x90D / 0x90E by 0x421.
- `x022_say_keep` (export 18) shows message FADE[5] (0x06023B04) and then adds 1; `x022_say` (19) is it plus the portrait closed. So a scene can show any id of its bank by setting the counter before a say; the next say goes on from that id + 1.
- **X003's code buffer is a ring** (Beetle, round39b): TEXT_BUF (0x0603C660) holds 256 codes; PUT keeps the index 0x0603C64C as a u8. A message's first page starts at index 0 (the text reset), and each later page is expanded right after the page before (after its 0x01), wrapping round at 256 (seen once more: 15 frames after the 0x9A4 line, about 170 codes, its tail stood at index 0, as if the line had been expanded a second time after the first; not traced). While `x022_ask_yes_no`'s question is up the message counter stands at the next line's id and X003 prints the labels YES / NO into TEXT_BUF there. So reading a shown line means following the index from page to page (emu/leaders_speak_play.py `Capture`), not reading from 0x0603C660 alone.

## Pictures, the battle load and free VRAM for a battle preparation screen (code + Beetle, 26 Nov 2026)

From the battle preparation study (`Work/runs/agents/2026-11-26_battleprep_study.md`):

- **S1's telescope views** (TOMEGA.SPR, S1 file 0x13E, 401,408 bytes): four 224 x 224 RGB555 pictures, 0x18800 bytes
  each. The view is a library function in X1TOUE00 (0x0605EFEC; S1 row 135, the Lookover tower's top) and X1SAMPLE
  (0x06060184, `s1_sample_06060184(view, line)` in `lib_scnpipe_s1.c`): a VDP1 slot (`s1st_vdp1_slot_alloc(slot, 0x120,
  0x60, 1, 0, 0x40)`), the view loaded into it as a part of the file (`bank_s1_file_load_part_wait(0x13E, slot,
  view * 0x18800, 0x18800)`), drawn 224 x 224 by the file's sprite list, then up to 1,800 frames or a press.
- **Gabriel's room's picture is not warped** (S3 X1DREAM 1.1; map BLACK3, planes 14 and 15: a 512 x 256 8-bit
  picture). It is the rotation layer RBG0 as a bitmap (CHCTLB 0x1222, BGON 0x1F), with a per-line coefficient table
  (KTCTL 0x6161, DKAst 0x894, values 0.998-1.000): the field's ground-plane mechanism. The screen's rows fit the plane
  1:1 (Beetle, 400 frames from `Work/runs/scenes/sc1_load.state`: scale 1.0, x offset 4, mean colour difference 0-1.1
  on rows 20, 60, 100 and 140). The picture itself is painted 320 wide, an oval with a dark fall-off, so it fills the
  screen.
- **JIJIJANE.DAT** (S3, PD; 123,394 bytes): a 256-colour palette (0x200 bytes) and a 512 x 240 8-bit bitmap (the
  picture is 320 x 224, "The End"), raw, then 2 zero bytes. X1DREAM (`x1dream.c`, the ending path) loads it to
  0x06090000, copies the palette to CRAM 0x25F00800 and the bitmap to VDP2 0x25E00000 (0x1E000 bytes): S3's own
  full-screen 8-bit bitmap picture.
- **Free VDP1 texture space** (1ST's map at 0x06028320: 0x70D blocks of 256 bytes from 0x25C0C300, -1 = free; the
  user's S3 V25.1 states 4-23): field scenes 77-259 KB (scenes 125 and 126: 89 and 77 KB; the town, scene 44:
  200-211 KB), battles 23-189 KB (state 8: 23 KB). In every state the free space is one run at the top.
- **The battle load's order** (`x002_main` 0x0602C7E4): the fade to black; the scene's files (export 1 mode 3: the X1
  file to 0x0605E000, the X5 bank to 0x00200000, the sheet to 0x00210000); the music; GS +0x18 = the battle id; the
  battle module set (X007, X011, X012, X013, X014, X015) queued only when the set before was the field's (`set != 1`);
  then SCENE_RUN(0), which is X007 export 0 (slot 18, the sprite sheets, X014's stage, slot 4, X019 to 0x060A0000,
  X012 export 8 deploys). So when GS +0x18 is written, the battle file's placement tables are in memory and, after a
  field scene, so is the field's module set (X008, X017, X021, X022, X013).
- **Battles entered straight from a battle** (the warp tables, `Work/data/*/warps.csv`; the battle set stays loaded):
  S1 105 from 104, 110 from 109, 114 from 113, 119 from 118, 129 from 128; S2 215 from 214, 220 from 219 and the
  ruins' floors (230, 237); S3 the Ruins of the Wise's floors (331-339); the PD's P01-P10 chain.

## X006's walls word on the PD's Mode Select map: the original reads the BIOS (code + Beetle, 26 Nov 2026; SF3PC request 25)

- **The walls set-up** at the end of `x006_map_init` (0x06044040; the original's instructions 0x06044354-0x06044376, the
  same in S3's and the PD's X006): t = the word 12 bytes before the scenery (`BLOCKS - 12`; BLOCKS = 0x0029210C, the map
  file's +0x210C, when header byte 0 lacks bit 1 or has bit 7, else 0x060A000C, chunk 0xA0's copy). t = 0xDEADADD0: no
  walls (0x06048710 = 0). Any other t is taken as a pointer, with no check: 0x06048710 = *t (the points),
  0x06048714 = *(t + 4) (the walls), 0x06048718 = *(BLOCKS - 8) (the cells' lists). Their only reader is export 7
  (`x006_walls`, 0x06043EB0: 0x06048710 when that word is not 0, else 0), used by X008's `x008_wall_hit` (export 14)
  and `x008_walk` (the leader's step).
- **OPPREM.MPD and MOVSEL.MPD** (the PD's Mode Select X1OPPREM, row 27, and its Movie Select X1MOVSEL) have header byte 0
  = 0x09 and t = **0x00010000** at file +0x2100, followed by zeros (no walls, but not the 0xDEADADD0 mark). So the
  original reads the BIOS ROM's longs at 0x00010000 and 0x00010004 into 0x06048710 / 0x06048714, and 0x06048718 = 0.
  Measured on the original PD disc in Beetle (fresh internal memory; `Work/tmp/pcreq25/pd_walls.py`): map init at frame
  1,196 of power-on, 0x00292100 = 0x00010000, 0x06048710 = 0x3629200B, 0x06048714 = 0x287828D4, 0x06048718 = 0, the
  JP BIOS v1.01's bytes (sega_101.bin +0x10000; a US BIOS, mpr-17933, has 0x2037337E, 0x2047202D there). Our PD
  Standalone (pcreq21's image) gives the same, the same decompress calls in the same order (sources 0x002A12F0 ...
  0x0029F000, the height map to 0x060B2000 last). Nothing walks in those scenes, so the words are never read; on a machine
  that answers 0 there, `x006_walls` returns 0 instead of 0x06048710, which changes nothing while no leader steps.
- Every other map whose walls word lies in the file (S3 52, S2 73, S1 59, the PD 9 more; `Work/tmp/pcreq25/mpd_walls_scan.py`
  on the four original discs) has 0xDEADADD0 or a pointer into the map; the maps that keep it in chunk 0xA0 (S3 46,
  S2 46, S1 50, the PD 4) were not scanned.
- Note for headless PD runs: the host's backup memory under the original PD's image name (`Toolchain/libretro/saves`)
  has too little room left from earlier runs, so the original stops in Mode Select at its message that saving needs 381
  free (no map loaded) until confirm; give such runs a fresh saves folder.

## Sort HQ by Level and Turn strip animations (26 Nov 2026, round 41 R6 and R11; branch qol-sortstrip)

- **Sort HQ by Level** (`SORT_HQ_BY_LEVEL`, valued: 1 highest first, 2 lowest first). X026 `x026_lists` (0x06078348, run by
  `x026_setup` when the party screen opens, after `x002_party_resize(12)`) takes X002 export 20's lists (mode 1 into ACTIVE
  0x0607E5E0, mode 2 into RESERVE 0x0607E580: character id order) and puts each in level order with an insertion sort (stable:
  equal levels keep id order). The level is X002's effective level as `x002_force_fit` counts it (record +0x13, +10 above class
  31, +20 more above 71), so the screen's order and the HQ's own refill agree; it is not the "Lv" the info window prints
  (record +0x13 alone). `x026_grid_build` then lays the sorted lists into the grid unchanged. A swap on the screen puts the
  member in the other one's cell; the lists sort again when the screen is next opened.
- **The choice in play** is page 3's last row of the options menu (X018 `x018_cfg`, `CFG_HAS_SORT`, label "HQ Level Sort",
  Highest / Lowest), stored + 1 in the high nibble of game state +0xF7 (config_page.h `CFG_SORT`; the low nibble is the
  Friendship Counter's). 0 there is the build's setting (`OPT_SORT_HQ_BY_LEVEL`). The row was chosen over a button on the HQ
  screen: the pages exist, a row costs 4 bytes of table and 2 words, it travels with the save and SF3GLOBAL (byte +0xF7 is
  in the block's CFG bytes), and the party screen's pad is all in use (confirm, cancel, the d-pad). The nibble was reserved for
  Unbroken Music's volume (`CFG_MUSIC_VOLUME`, unbuilt); that item needs another place.
- **Turn strip animations** (`TURN_STRIP_ANIM`, needs `TURN_ORDER_STRIP`). Measured on VDP1's command list: the box of the
  HQ party screen's cursor (X003 `x003_cursors`, 0x0603A9B0) cycles its counter 10..0 (11 steps) through
  the table 0x0603B5D8 (9 9 9 9 10 10 11 11 10 9 8 7), the box being `x003_box(x - d, y - d, x + w + d - 1, ...)` with
  d = entry - 9: -1 0 1 2 2 1 1 0 0 0 0 pixels. Measured on VDP1's command list (b10 state 7, 60 frames): the box is 35 37 39
  41 41 39 39 37 37 37 37 wide in steps of 2 frames, so the cycle is **22 frames**, not 11. The arrows on the turn unit's tile (VDP1 texture 0x0C700, CMDSRCA 0x18E0, mode
  0x1428) are drawn 16 frames and left out 4, a 20-frame cycle (battle 117, 90 frames: ########....################....;
  FRAMES 0x060214CC counts one per frame). `x039_ts_marks` (0x060C6320, now also called by X007's `x007_map_look` every
  frame of both its wait loops while the strip is open) keeps two phases in TS (`at`, `pa` 0-21, `pb` 0-19: advanced by the frames since the last
  call, no division) and gives the selection box d each frame and hides the corner arrows for 4 of 20. Without the switch the
  TS layout and every function are unchanged.

## The switching point's two scenes and the Great Wall's opening, for the Synchronology (code, 27 Nov 2026; `SYNC_BATTLES.md` "Phase 2")

- **S2 scene 83 (Railway Switching Point, X1FED45; its text bank X5BTL205):** slot `f_0605E5C4` runs `f_0605E610` on entry
  1 while flag 0x809 is clear (Medion's pre-battle scene) and `f_0605FDE8` on entry 2 (his post-battle scene, no flag
  test: every entry 2 plays it). The C message counter is the bank's id + 0x9F: Syntesis's 0x8F8 "We can barely hear them
  from here..." is C 0x997, the say at x1fed45.c's `x022_say(0x16,0x80)` after Syntesis's nod; 0x911-0x913 are C
  0x9B0-0x9B2. Entry 1's end is the music fade (sound 0xF0) and a 90-frame fade out (FADE[1] = 0x5A) while the party walks
  off, flag 0x809, `x002_cutscene_end`, region word 1 = 1 (exit 1: battle B5, 11.1). Between 0x997 and that end it writes
  no saved state (it tests S1's flags 0x420, the answer to Varlant, and 0x421 for alternative lines).
- **Entry 2** picks its first lines by S1's refugee flags 0x423-0x427 (the count of refugees lost, `a0`: 0, 5 or other ->
  C 0x9BD / 0x9C1 / 0x9BF, and the reply 0x9BE / 0x9C2 / 0x9C0) and 0x422 (0x9C9 / 0x9CA, 0x9CB / 0x9CC), setting the
  counter before each. Campbell's farewell to Dantares 0x93A is C 0x9D9; then the joint group nods, Medion's force walks off
  (move scripts 0x06064330 / 0x060643BC / 0x0606436C, speed 4), music fade, fade to black, the shot re-set with Medion's
  force alone (Synbios's party put off the map), the lever task 0x06060E6C (priority 0x100), music 0x17, fade in, and the
  counter set to 0x9DA (0x93B, "Come to think of it...") explicitly. Its end: flags 0x113 and 0x10F, the chapter-end window
  0x9E0 (0x941), `f_0605E318(1, 1)`, exit 2 (Anafect West Plains, 96.1).
- **A cut-in's skip starts after the cutscene's actor set-up:** X022 export 8 (`x022_cutscene_start`, 0x06070814) ends
  with X002 export 68, which runs X022's begin (`x022_begin`: FADE[2] = 0). A skip set before it (as at entry 2's
  `x002_cutscene_begin`) is cleared there without the display being turned back on: the first sync3a run showed
  0x9C1 on with the display still off. `bank_ff_start` goes after `x022_cutscene_start`.
- **S1 battle 28 (the Great Wall, X1BTL123; B23):** its slot `f_0605E268` runs the pre-battle cutscene `f_0605E680` while
  flag 0x547 is clear (set right after it): counter 0x985 (the bank's 0x850 + 0x135), Masqurin's "So this is the famous
  Great Wall...", then 0x986-0x98B (0x851-0x856), then the battle's files. So any entry to 28.1 before that battle was
  fought opens with Masqurin's line.

## A battle that restarts at its end: X002's warp finds no section (code + Beetle, 27 Nov 2026; S2 battle B5, syncb5)

- **The move after a battle** is X002's scene loop (`x002_main`, 0x0602C7E4): X007's result (1 won, 2 lost, 62 Egress, 61
  suspended) is passed to the warp (`x002_warp`, export 2, 0x0602C6F8) as an exit id, looked up in the battle file's own
  warp table (header +0x18, the pointer at 0x0605E018). S2 X1BTL205 (row 11, battle 0x2D, Varlant at the Railway
  Switching Point): 0x060608C8 = section 11, {id 1 -> 83.2}, {id 2 -> 80.2}, {id 62 -> 80.2}, then 0x1FF. Each warp word's
  guard field (bits 15-26) is 0xFFF there, not 0x7FF, so flag 0xFFF is tested (clear: taken). The won flag (0x380 + 0x2D)
  and the scene table play no part in the move.
- **A table without the scene's section** makes the warp return 999 without writing the game state: the scene and entry
  stay as they were (11.1), and the loop loads the same battle again (X007's set-up: round 0, every unit placed anew).
  A battle that "never ends" with the game state's scene unchanged is that. X1BTL205's section word and its first warp
  had been overwritten with nops (0x00000009 0x00090009) by our build: the scene finder took 0x060608CA (0x000B 0x17FF:
  `rts; mov.l r15,@(60,r7)` after the padding word 0x0000) for a function, scene_pipe's draft f_060608CA passed its
  tests, and as C its slot was freed. Fixed by dropping that C (syncb5); every other scene file's warp table on the four
  discs equals its input (S1 159, S2 190, S3 169, PD 28 files compared).

## Scene data that reads as an address inside the file (code, 27 Nov 2026; fakefn)

A word in a scene file's data with a value in 0x0605E000..end is not always a pointer. The eleven such words syncb5's
audit found pointing into the middle of a replaced function (X1BTL205's shape) are all values, read as numbers:

- **S1's object lists** (5-word records {template, state, x, y, z}, ended by a 0 template) go to the library's list
  loader (the copies of X1ASCASL 0x0605FE84; each record to the copy of 0x0605F528, which for a template whose first
  halfword is 0xFFFE allocates an object (X005) and puts x, y, z, 16.16, at obj+0x0C/0x10/0x14 and obj+0x3C/0x40/0x44,
  scale 1.0 at obj+0x1C..0x24). X1BTL02's list 0x06060C6C, X1BTL103's 0x06062974 and X1OP101's 0x0605FAFC each place an
  object at x = 0x0605F02C / 0x0605F0E4 / 0x0605F020 (1541.94), y = 0xFF450000 (-187.0), z = 0x026E0000 (622.0).
- **Entry points** (header slot 4, 16-byte records {s16 id, flag, x, y, z, angle}): S1 X1MAROIN id 5 (0x06061580) and
  X1MARY id 15 (0x06060C80) have x = 0x0605 (1541), y = 0xF048 / 0xF08C, z = 0x0588 (1416), angle 0x8000; x and y
  together read 0x0605F048 / 0x0605F08C.
- **S3 X1DLMANT** 0x0605E9C0: `actor_walk_to(7, 924.0, 1542.0)`, the z literal 0x06060000 (the C writes it `0x606 << 16`).
- **PD X1ILLUST**: two compressed images, 0x06061124 (to 0x06065CE8) and 0x06065EE8 (to the file's end), which
  0x0605E3DC hands to `s1st_decompress`; their bytes hold 0x06060020 (at 0x06061D04 and 0x060661BC) and 0x060605E2 (at
  0x06065F3C).
- **X1DREAM** (S3 and PD) 0x06060460 = 0x0605EEF0 is a real code address: SHC's long jump (push r13, load, jmp @r13, pop
  r13) from the far blocks TAIL(0x060603D4) back to 0x0605E714's menu label. The C of 0x0605E714 does the blocks' work, so
  the jump never runs in our builds.

None of these is changed by the builds (the words keep their values; nothing reads the bytes they seem to point at), so
no fix. A 4-aligned value equal to a moved function's start would be, by relink.py's rule for words outside the code
("any other word outside the code that names a function's start"): a coordinate or a compressed byte run is safe only
while it doesn't equal one.

## What a battle's load leaves free and rewrites, for the battle preparation screen (code + Beetle, 27 Nov 2026; step 1)

- **Every battle rewrites VDP2 bank B1 and palette 5.** `x007_battle` (0x0605A1D0) calls the combat overlay's exports 62-64
  for every battle, fresh or resumed: X014 `x014_backdrop_queue` reads BTLENKEI.DAT's 64 KB entry, `x014_backdrop_load`
  (0x06090550) reads it to 0x060B0000 (0x060A0000 with the debug flag 0x120), queues its 256 colours to CRAM colour 0x500
  (`s1st_cram_queue`: 0x25F00A00-0x25F00BFF), decompresses the picture to work RAM-L 0x2E0000 (0x270000) and DMAs 0x20000
  bytes to 0x25E60000: the whole of B1. `x014_backdrop_layer` (0x06090788) makes NBG0 that bitmap (CHCTLA's NBG0 bits 0x12
  through `sgl_flags_a` GBR+232, the bitmap at 0x60000 into MPOFN through GBR+253, palette 5 through `sgl_byte_ffcec_set`).
  So anything left in B1 or palette 5 before the battle is overwritten before the map shows. (For the overlapped load the
  study proposed at 0x060A0000: the backdrop's read uses 0x060B0000-0x060BFFFF at every battle's start.)
- **VDP2 at the blackout** (SGL's register copy 0x060FFCC0, two of the user's S3 saves loaded): the HQ (SFORCE33_14) RAMCTL
  0x1383 (A and B in two banks each, CRAM mode 1, RDBSA0 3 and RDBSB1 2: B1 holds RBG0's pattern names), CYCB1L 0x44FF
  (NBG0's character reads in T0 and T1), BGON 0x111E (NBG1-3 and RBG0; NBG0 off), CHCTLA 0x1010, MPOFN 4, PRINA 0x0400
  (NBG0 priority 0), CLOFEN 0x73; a battle's game state before its set-up (SFORCE33_15) RAMCTL 0x130B, BGON 0x001F, PRINA
  0x0402, the colour offset at -255 (the fade). B1 is dead at a field's blackout.
- **1ST's fades start from the last target**: `s1st_fade_start` (0x060140D0) sets the fade's start to the previous fade's
  target, not to the colour now, so a fade begun before the previous one ends jumps to that target first (a fade out begun
  during a fade in flashes full brightness). Wait for `s1st_fade_wait` before starting the next.
- **An S1 save made during a battle resumes it in S3's engine** (the user's SFORCE31_05, battle 2, in the all-in-one): flag
  0x109 is set when the game state shows the save's scene, and no deployment ran in 40,000 frames (the battle preparation
  screen, which needs a fresh battle, doesn't open either).
- **The overlay's 1ST calls** (frame wait 0x060111C0, part read 0x06012510, fade wait 0x06014090, fades 0x0601423C and
  0x06014260) are pinned in the relinked 1ST (the all-in-one's map): another file names each by address.

## X003's text at a battle's load, the button masks, faded faces, the force nibbles (code + saves, 27 Nov 2026; battle preparation step 2)

- **X003's tasks are off at a battle's load.** `x002_main` calls `s1st_callbacks_reset` (1ST 0x06010BA8: all 20 jobs at
  0x06024340 cleared) at every scene's start, so at the battle preparation hook X003's typing task (0x060379D8, level 0x100,
  which draws the windows) and shade task (0x06039F7C, level 0, the line window spans) are not running. X003 export 0
  (`x003_init` 0x06036A70) sets the text system up again: its windows, element pool and text area (texture slots 0x275, 32
  KB, and 0x274, after freeing every kind-64 texture) and the two tasks (`s1st_task_add`). X007's `x007_map_reset` clears the
  jobs and calls export 0 again for the battle, so a screen there only has to take its two tasks out as it leaves (the
  overlay finds them as the jobs export 0 added, so the relinked X003's addresses don't matter). The font is the loaded
  scene bank's (*0x00200000): the battle's X5 bank is in by then (x002_scene_files(3)).
- **The pad masks in the game state** (the user's S1 and S2 saves, both scenarios alike): +0x104 confirm 0x0600 (Saturn A or
  C), +0x106 cancel 0x0100 (B), +0x108 the menu button 0x0400 (A), +0x10A 0x0040, +0x10C 0x0020, +0x10E 0x0010 (the
  description key), +0x110 0x0800 (Start, the options). So "C" in a design is the confirm buttons that are not the menu
  button (+0x104 & ~+0x108), "A" the menu button.
- **Faded faces.** X026's faces are 8-bit sprites (CMDPMOD 0xE0) with the colour word 0x2100: priority bit 13 and palette 1
  (CRAM 0x25F00200, the FACE32 file's colours, +0x400 in the file). VDP1's colour calculation (half-luminance, gouraud)
  does nothing for palette sprites, so a faded face is the same texture with the colour word 0x2200 and palette 2 (CRAM
  0x25F00400) holding the file's colours at half brightness (each channel halved, bit 15 kept), as X003 export 37 dims its
  window palette. The sprite type's colour field holds 10 bits (type 4), so palette 2 is reachable.
- **The force nibbles' halves**: `x002_nibble` (0x0602A630) takes the high half of flag byte 0x06030FA0 + id / 2 for an odd
  id and the low half for an even one. `Work/tmp/battleprep/force.py` (the study's) read them the other way round, so its
  dumps show every character as its neighbour (id 0 as 1 and so on): the study's "Synbios, Masqurin, Grace, Hayward and
  Hagane in the reserve before S1's battle 23" is Dantares, Masqurin, Grace, Obright and Frank (SFORCE31_30 / _31), and no
  scene changed it (the two saves are equal): the player's own HQ choice, not the story's
  (`Work/tmp/bprep2/out/bp2_list.md`).
- **Battle start hooks that change the force after a preparation screen** (code reading, `bp2_list.md`): S1 battle 28 (X1BTL128,
  Fynnding 19 to the second front), S1 battle 25 (X1BTL125: Dantares, Masqurin and Grace made active, the party fitted to
  11), S2 battles 47 / 51 (Zero 27 / David 29 made active), 54-58 (Donhort 32, an AI ally, after the deployment), 61
  (X1BTL221: the ten members the scene before moved to force 3 brought back and five forced), 63 (Medion, Campbell,
  Syntesis, Uryudo and Garosh 36 or Jade 37 by flag 0x412), 68 (X1BTL228: David 29 to the reserve, the second front). No S3
  battle changes the force at its start. The study's search by stub name missed S1 102, 106, 128 and S2 214, 218, 220
  (their C calls a shared library function by address).
- **The second read of a file right after the first stalls** (the trap of "1ST's load job counts a read done" above): X002
  reads `_BPREP.BIN`'s first 12 KB and the overlay then read its picture from the same file at once; in S2 and S3 battles the
  picture's record stayed at state 1 (slot: 38 sectors left) and 1ST showed "CD READ ERROR!" after 300 frames, S1 passed by
  timing (step 1, with the same two reads, passed everywhere by timing). Waiting until the slot's GFS handle is idle (+4 0)
  first, as `mon_file_idle`, fixes it (bprep.c `file_idle`; the S2 and S3 runs then pass).
- **1ST's relinked map keeps 90 pins through a jump at their address** ("jump at ADDR" lines, among them `s1st_sound`
  0x060128E8 and `s1st_task_remove` 0x06010D14), besides the 144 in place: another file calling 1ST by address can rely on
  both.
- **A dead `if (OPT(X))` block can change GCC's code around it.** In `x012_deploy_members` an `if (OPT(BATTLE_PREP) &&
  BPREP_FILE) {...}` block, dropped with the switch off, still turned two compares and their branches the other way in the
  switches-off build (a different X012.BIN, fitcheck --ident); under `#if OPT_BATTLE_PREP` the build is byte-identical.

## ITEM_CG at a battle's load, the game's equip rules, X003's cursors and text read back (code + Beetle, 27 Nov 2026; battle preparation step 3)

- **ITEM_CG.DAT is not in its place at a battle's load.** At the battle preparation hook (after `x002_scene_files(3)`)
  work RAM-L from 0x00210000 holds other data without a gap up to 0x002DE053 (the user's S1 save, battle 0x1E), 0x002DE1BD
  (S2, 0x43), 0x002DFD65 (S3, 0x63): ITEM_CG's 0x002D0000-0x002DFFFF, the items' icons, is overwritten (by nothing the
  disc holds as such: no file's bytes match, so decompressed or built data; not traced further), while its spells' part
  (from 0x002E2A48, the field's copy) is still there. X007 reads the file again (X002 export 1 with 99, file 0xE5) as the
  battle map opens. **0x002E0000-0x002FFFFF is X014's backdrop scratch**: `x014_backdrop_load` (0x06090550) decompresses
  BTLENKEI's picture there, 0x20000 bytes, at every battle's start before copying it to VDP2 (0x00270000 with the debug
  flag 0x120), so nothing the battle keeps lies there and a screen at the battle's load may use it: the battle preparation screen
  reads ITEM_CG.DAT (97,114 bytes in the all-in-one) there; at the deployment the region is equal with and without the
  screen (S1 0x1E, S3 0x6D: `compare`'s RAM-L line). Reading it costs about 33 V-blanks (48 sectors).
- **The game's equip rules** (code reading, X002 / X008 / X035): `x002_equip` (export 45) checks only can-equip (export 42)
  and swaps the bag word with the worn one of its hand (export 66; nothing worn: the item moves and the bag closes up,
  export 46), then recomputes. Its callers add the rest: `x008_equip_ask` (0x06059DE4: after a give, the HQ's withdraw)
  and `x008_item_equip` (0x060586B0, the field's equip menu) refuse when the piece worn in that hand has item row +3 bit 0
  (cursed) or bit 3 (can't come off; X035's picker buzzes 0x202 for those). **Nothing tests the broken bit** (item word bit
  14) for putting on: a broken item can be worn (only the HQ's deposit refuses broken items). A cursed piece put on: sound
  0x104 and message 0x8BD (S3's bank; S1's 0x8BD is another line).
- **X035's stat preview leaves a weapon skill entry** (code reading): `x035_panel` (0x06088558) writes the carried item into
  the worn slot, recomputes (X002 export 36), reads the stats, puts the old word back and recomputes again.
  `x002_recompute` (0x0602AB00) makes a skill entry (record +0x62, 4 x {type, level, u16 points}) for the worn weapon's
  type when there is none and a slot is free (`x002_skill_entry` and the function's end), so showing a weapon of a type
  the member has no entry for in the field's equip menu leaves an entry for it with 0 points (O-row). The battle
  preparation screen copies the whole record back after its preview instead.
- **X003 has four cursors** (4 x 32 bytes at 0x0603C870; export 32 gives 0 when none is free): the battle preparation
  screen's grid box, its two page arrows and the item cursor use all four, so its prompt (a box of its own) opens only
  after the item cursor is freed. **The box's pulse** (+22): `x003_cursor_move` sets 15, `x003_cursors` counts it down and
  restarts at 10 after 0; measured on the item cursor (states every 3 frames): the counter's wraps 21-24 frames apart, a
  22-frame cycle, the first one after a move longer (16 counts).
- **X003's text can be read back from a state**: each character element (type 1; +8 x + 6, +10 y + 8, +22 the LUT row's word,
  +24 its texture / 8) has its own 16 x 16 4-bit glyph DMA'd at print (`x003_char`), so rendering the bank's font as
  `x003_glyph` does (the outline, the shadow option GS +0xF8, four pixels a word) names every character
  (emu/battle_prep_play.py `Text`; 223 codes, the user's kana names and their dakuten too). A row's words after its end code
  0xFFFF are left from the glyph before (`x003_glyph` writes the end code over the first empty word and skips the last).
  `x003_remove_rect` (export 8) goes by +8 / +10, and a window's frame elements sit at (0, 0).
- **X003's free colour rows 19 and 20** take a colour the same way as TI_COLOURS' 17 and 18: the LUT row in RAM (0x0603C300 +
  32 c: 0, 0x2000 | c, 0x2400 | c, 0x2008, 0x2408) and in VDP1 (`(*0x0603C640 + 4 c) * 8`), and CRAM c; the battle
  preparation screen puts all three back as it leaves (X007's `x003_init` for the battle lays the RAM table out again).

## X021's yes / no question, palette 3 at a battle's load, the story's locks (code + Beetle, 27 Nov 2026; battle preparation, round 47)

- **X021's question** (`x021_question` 0x060699A8, exports 12-14; `x021_question_input` 0x06069D54): its pictures are a
  word-LZSS stream in X021's data at 0x0606CFA0 (S3 V1.001's X021.BIN +0x4FA0, 934 bytes), decoding to 0xC00 bytes: four 32 x
  24 8-bit pictures (yes, yes lit, no, no lit; +0x300 each), laid out through four texture handles. Three X003 windows (export
  2, with the window sound): yes at (107, y) and no at (0xD6, y), 32 x 24 and kind 1 (no frame), the label's at (0xA0, y) 48 x
  16 framed, y = 212 - 168 pos in mode 0; their +22 set to 3, 4, 5. The icons are elements at (16, 12) with scale 0x10000,
  mode 0xA0, colour 0x2000, +46 bit 14. The chosen icon swaps its two pictures every 7 frames and its scale goes up and down
  by 0x1000 a frame between 1.0 and about 1.31, the other kept at 1.0; left / right on the repeating pad (0x060214B4) move the
  choice and redraw the label (message 0x77 at x 8, 0x78 at x 6: "YES" / "NO" in S1's, S2's and S3's banks); every key plays
  0x201; confirm (GS +0x104) takes the choice, cancel (+0x106) is No. The stream is the same bytes in the resident X021 at a
  battle preparation hook (checked against the file's copy).
- **Palette 3 (CRAM 0x600-0x7FF) at a battle's load**: 0x300-0x316 hold 23 colours that are the same at the battle
  preparation screen and at the deployment with or without it (S3 battle 0x6D); 0x317-0x37F black; X003's window palette is
  0x380 on. A sprite's 10-bit colour reaches palettes 0-3 only, so a fourth look of the faces (the greyed ones) borrows
  0x320-0x33F (32 greys, saved and put back).
- **The story's locks and the screen** (bp2_list.md's rows, approved in round 47): the start hooks still run after the screen;
  with the screen's choice written they find what they want (S1 X1BTL128's slot 26 finds Fynnding benched and swaps no one;
  X1BTL125's slot 18 finds Dantares, Masqurin and Grace active and the party at 11).

## The lines a TV shows, the bank's ITEM, S2 battles that place members themselves (code + Beetle, 28 Nov 2026; battle preparation, rounds 48-49)

- **The lines shown**: TVMD 0x8110 is 320 x 240; Beetle's picture (and a TV's usual overscan) shows lines 8-231, so an X003
  y of 8 is the picture's top row. An X003 window's frame lies 6 lines outside its inside (centre y +- h / 2): the grid at
  (160, 53) 293 x 67 has its frame on lines 14-92, the member window at (160, 133) 293 x 69 on 93-173.
- **"ITEM"**: every scenario's text bank (S1's, S2's and S3's ports) has "ITEM" at message 0x9B, beside "MAGIC" 0x4F and "EQUIP"
  0x58 (X026's headings) and "ITEMS" at 0x40 / 0x50.
- **Members the battle's own code places** (x012_battle_deploy's hook 27, after x012_deploy_members), measured with the
  screen skipped (Start held) on the user's saves: S2 47 (X1BTL207) puts Zero at (31, 22) beside the table's 7 (an 8th: the
  game's id order gives the table's slots to 20-26 and Zero, the 8th, goes to the reserve first); 55 (X1BTL215) moves Zero to
  (11, 34) and Donhort to (9, 53) off the slots they were given; 57 (X1BTL217) puts Donhort at (34, 19) even without HP
  (no slot); 63 (X1BTL223, `f_06060678` in C) gives every deployed member a cell of its own list at 0x06062194 (Medion,
  Syntesis, Uryudo, Campbell, Garosh or Jade at entries 0-4, the rest in id order from 5), so a pick order can't decide
  the cells there. From S2 63's save with the screen skipped (Garosh not deployed, entry 4 unused), Robby, the eighth
  of the rest, gets entry 12, (255, 2) (read past the list's end, inferred from the table's 12 slots; not checked further).

## X003's small digits, its cursors for a second pick, the depot from a battle's load (code + Beetle, 28 Nov 2026; battle preparation step 4)

- **X003's small digits** (export 20 `x003_number_digits` 0x060391D0, export 17 `x003_digits` 0x06038F48, each character
  `x003_digit` 0x06038B60): 8 x 7 pictures of 0-9, '/' and '?' at 1ST 0x0600D7A8 (64 bytes each, 8-bit, mode 0xA0, colour
  0x2000: their own white with a dark edge, not the text colour), copied to the element's slot; the element is type 1 at
  (x + size / 2 - 2, y + size / 2 - 2) with the scale (size << 11) - 1, so at the normal size 16 a character's 16 x 14 quad
  is drawn at 0.5: each digit covers (x + 3, y + 3) to (x + 11, y + 10), and they go 8 apart. X011's unit panel in battle
  uses them for HP / MP. They are about 58 % of the text's height (7 of 12 lines): the battle preparation screen's storage
  counts (BP14's "around 66 %"). `x003_number_str` (0x0603910C) with digits n returns **n + 1** characters (a space
  first: "the last digits + 1"), with 0 the number alone.
- **X003's text size** (export 27, `x003_size`; 16 the normal) scales a character's quad (+12 = size x 0x1000) but not its
  advance (the font's width, or export 28's fixed advance), so smaller text needs a fixed advance too.
- **A second pick with X003's four cursors**: X026's party transfer marks its first pick by keeping that cursor, 2 pixels
  smaller and 1 in (CUR_SIZE(2) = 34 at +1, +1), and taking a second cursor for the move. A cursor belongs to a window
  (record +0), so one moving to another window is freed and made again there; `x003_cursor_free(0)` and
  `x003_cursor_move(0, ...)` return at once. A window closed frees its cursors (`x003_cursors_free` zeroes their records),
  so a pointer kept to one must be dropped with it (freeing it later would zero whatever cursor took the record).
- **The depot at a battle's load** (the user's S3 save, battle 0x6D): X002's counts (0x060311A0) and exports 73-75 work as
  in the field; the save held 45 kinds (counts up to 53 for 0x11E, a rare item's byte counter). Listed as X026's withdraw
  does (`x026_depot_count` 0x0607CDC4: the equipment held, merge-sorted by the row's kind byte, equal ones in id order,
  then the other items in id order) by the screen's own C.
- **A window opened again loses its old textures unless freed**: the battle preparation screen's step 3 closed the member
  window under the prompt and opened it again with new icon textures, dropping the 10 old handles (and their VDP1 memory)
  each time; step 4 frees them first.
- **The field's give** (`x008_item_give`, code reading): the key item 0x100 can't be given (0x93F, sound 0x202); to a
  member with room it goes into their first free slot; to one with four, one of theirs is picked in exchange (0x93C; 0x100
  refused there too). A worn piece is not offered (the field gives from the bag only).
- **Overlays built beside the modules lack OPT_SCENARIO_BANKS** (tools/decomp/banks_build.py strips it for the bestiary,
  the Campaign select, the effect blocks and the battle preparation screen: banks.h's layer symbols are not linked into
  them), so banks.h's `BANK_ITEM_LAST` there is S3's 299 while the modules' lists go to 317 (S1's 0x12C-0x137, S2's
  0x138-0x13D). The screen's depot list takes the builds' range from `-DBPREP_BANK_ITEMS=1` (the first S1 / S2 runs showed
  the bar without S1's 0x132-0x137 and S2's 0x13B-0x13C, and cells off by those).
- **S1 25 and S2 68 fill the party after the battle preparation screen** (measured 28 Nov, round 50's BPS17: the user's
  saves with the screen's choice one short of the battle's number): their start hooks (X1BTL125 / X1BTL228 slot 18) call
  X002 export 26 (`x002_force_fit`, 11 / 12), which brings back the force's reserve member of highest effective level a
  pass at a time (the last of equals in id order): S2 68 added 22 (Syntesis, 29: David already sent to the second
  front, not a candidate), S1 25 added 15 (the last of the members at effective level 22). X012 then deploys the screen's
  picks first and the added member after them.

## The waterfall's battle files and the split battles (code, 27 Nov 2026, sync4; docs/SYNC_BATTLES.md "Phase 3")

- **S1 X1BTL115** (battle 15, row 20, battle id 0x0F; the port's stubs at 0x0605E000 + 12k): slot 4 `f_0605E2A0` plays the
  intro (`f_0605E454`, Dantares's 0x850 ...) while flag 0x582 is clear, and no S1 scene sets 0x582, so every fresh entry
  replays it; slot 8 `f_0605E2D0` (after each action): a character of side 0 on a bridge cell (`f_0605E3F8` ->
  0x060612C8) sets flag 0x282; with 0x280 and 0x282 and not 0x281 the bridge scene (`f_0605ED78`: Edmund's 0x882 ... Garzel's
  0x88A "One problem down") and 0x281; then `f_0605F6AC`; slot 17 `f_0605E3B4` (the reinforcements' arrival, n = 1): the
  ambush (`f_0605E7D4`, Garzel's 0x85F ... Dantares's 0x873 "flanked", Medion's arrival 0x874-0x881) once, flag 0x280, then
  they walk to their cells; slot 22 `f_0605F2BC` (arrival kinds 4/5): units 0x94-0x99 still off the field (+0x98 >= 0x80)
  arrive when X012 export 1 lists a unit of class 5 in region 1 (cells x 22-39) or any other in region 3 (x 17-41, y
  11-22); the placement: Aspia Soldiers slots 32-36 and Edmund 37 (side 3), arrival kind 4, group 1. In the port's C the
  battle cutscenes' calls of 0x0607xxxx carry X012's names (`x012_e19`, `x012_unit_slot_param` ...) but run X022's slots
  (X022 is loaded over X012 between X002 exports 68 and 69): `x012_e19` is X022's say (slot 19), `FUN_06070480` X022
  export 96 (an actor's position written back to its unit record: the ambush writes units 0x80, 0x99, 0x94-0x98 back).
- **S2 X1BTL210** (battle 10, row 16, id 0x32): slot 6 `f_0605E1F4` (before every unit's turn: X007 runs slot 6 whenever
  flag 0x109 is clear or 0x147 set, and clears 0x109 after the first unit, so in play it runs every turn): part B when flag
  0x213 (table 2's region 3) and not 0x855 (0x854, Edmund's +0x9A = 0xB, 0x10B, scene 102.1, 61); part C when 0x217
  (region 7) and not 0x856 and the round differs from the latch 0x060610EC (set to the round once 0x855 is set: part C
  waits a round), Edmund's +0x9A = 0, the same exit; slot 8 `f_0605E2F4`: Edmund (0x80) at exactly 1 HP and not 0x856:
  part C's exit too; slot 9 (won) sets 0x855 and 0x856, slots 10 and 11 clear them.
- **S2 X1EV210** (scene 102): slot 5 `f_0605E084` dispatches by flags: part A (`f_0605E134`) without 0x854, part B
  (`f_0605EB38`) without 0x855, part C (`f_0605F300`) without 0x856 (each sets its flag after), part D (`f_0605F7C8`, the
  chapter end: flags 0x113 and 0x10F set then cleared, 0x859) without 0x858; region word 1 = 1 (exit 1: battle 16), 2
  after part D (exit 2: Stump 105.1). Parts B and C end by setting 0x109, mode 999 and scene 16 entry 0, but the
  dispatcher's region word 1 = 1 after them takes exit 1. The scene is a cutscene of its own actors
  (`x022_cutscene_start` tables), not the battle's units: the battle's memory is untouched while it runs.
- **X007 with OPT_SPLIT_BATTLE** (the Synchronology): `decomp/s3/splitbtl.c` is compiled into x039.c (27 Nov 2026, sync4b:
  three pins X007 calls, `x039_split_begin` 0x060C59FC, `x039_split_resume` 0x060C5DF0, `x039_split_cut` 0x060C64A8; in
  X007 the code left the all-in-one's X007 1,366 bytes over its room). A record names its
  battle (+4 = game state +0x19). At `x007_battle`'s start a record of this battle (home 0x060C6D4C, then 0x06001000)
  clears flag 0x109 and the battle is set up fresh without slots 18 and 4, the record laid over it and 0x109 set; a scene
  arms the cut with the byte 0x060C738C (`split_arm`), X007 ends the battle after the reinforcements' block (61) or the
  hook returns 61; at `done:` the record is written (the home, or 0x06001000 while the home holds another battle's),
  flag 0x10B set (no X002 export 65: the force keeps its HP and statuses), no flag 0x109.
- **The layer's BANK_TR_HOLD** (0x20 in a RESUME transition's bank byte): the leaving bank resumes at the transition's own
  scene and entry. `bank_scene_request` sees a move only when the scene number changes (a move to the same scene is no
  move), so a held battle's or scene's cut moves to scene 255 (no row) to name its switch; X002 export 5
  (`x002_front_row`) then reads row 255's +4 (inside the layer's 6,144-byte row buffer) and finds no front entry for it.

## The waterfall's chapter ends, S2's scene 103 and a lost battle's hook (code, 27 Nov 2026, sync5; docs/SYNC_BATTLES.md "Phase 3")

- **A chapter end** (S1 X1END3 `f_0605E5B8`'s tail, S2 X1EV210 part D `f_0605F7C8`'s tail): music fade (0xF0), fade to black,
  flags 0x113 (X006 `x006_frame`: the map not drawn) and 0x10F (X005 `x005_draw_task`: no objects drawn) set, sound 0xFB, fade
  in, the summary in system windows (`x003_msg_window(id, 0xA0, 100, 0x101)`: S1 C 0x9E1-0x9E3 = its bank's 0x8AC-0x8AE, S2 C
  0x9D8 = 0x93E), then the file's chapter-card routine (S1 X1END3 0x0605FA08 `(3, 1)`, S2 X1EV210 0x060610CC `(2, 1)`; the
  library's copy is S1 X1ASPI_H 0x0605F044 in lib_scnpipe_s1.c): two VDP1 slots, the card's stile (288 x 96, 0xD800 bytes)
  read from STTL1.SPR at chapter x 0xD800 (1-7) and, with the second argument 1, the "End" mark (its first 0x1200 bytes),
  flags 0x113 / 0x10F set again, fade in, jingle 0x102 (`s1st_jingle_wait`) and **flag 0x119**, fade out, both cleared. The
  cards differ between the discs (STTL1.SPR: S1 file 0x132, S2 0x146, S3 0x1B7; no stile of S1's equals S2's but stile 7).
  Flag 0x119 is "heal and save at the next scene load": `x002_main` (0x0602C7E4), before `bank_scene_request`, puts every
  member of the controlled force (export 20 mode 0: force nibble = game state +0x102) at 1 HP without poison (+0xA3), runs
  export 65 (all restored, the fallen too), plays sound 12, file 0x19D's window and, unless it returns 1, the save menu (X032
  slot 9), then clears 0x10F / 0x113. X007's own loss path doesn't set it (it heals with export 65 and halves the
  gold). S2's part D ends with `*(u16 *)0x060FFDA0 = 0x2024` and flag 0x859 when force nibble 0x2C is set.
- **The message counter's offset** is per scene file: S2 X1EV210 C = the bank's id + 0x9A (part B 0x97D = 0x8E3, part C
  0x9A7 = 0x90D, part D 0x9CD = 0x933), S2 X1FED45 + 0x9F, S1 X1END3 and X1BTL123 + 0x135.
- **S2 scene 103** (X1TURI21, the meeting at the bridge from Medion's side; the workbook shows only its exit, its lines
  0x91E-0x932 are "not reached"): slot 5 (0x0605E06C) calls `f_0605E080`, the meeting, whose saved writes are at its end:
  `x002_force_nibble_set(0x6C, 0)` (Zero out of Medion's force), `x002_force_party_resize(0xC)`, flag 0x10D cleared; region
  word 1 = 1 (exit 1: 102.1, part D). S1's scene 97 (X1END3 `f_0605E0B0`) is the same meeting from Synbios's side
  (0x88B-0x8A0), then `f_0605E5B8` (0x8A0-0x8AB, the summary).
- **A battle file's slot 10 is its defeat hook**: X007's `done:` with result 2 calls `SCENE_HOOK(10)` first (then the
  defeat message, the key characters at 1 HP, flag 0x10B cleared, the gold halved, export 65). S1 X1BTL115's slot 10
  (0x0605E344, stub 0x0605E078) is the original's `rts; mov #0,r0`, like its slots 9 and 11-13 (0x0605E340-0x0605E350); S2
  X1BTL210's (`f_0605E3A8`, stub 0x0605E078) clears 0x855 and 0x856 (part B and C replay after a defeat), as slot 11 (Egress)
  does; slot 9 (won) sets them. B15's defeat exit is 98.6 (Vagabond), B10's 93.1 (Rhineside Church).

## The one Gabriel's room of the all-in-one Definitive (code + text step, 28 Nov 2026, branch one-room-intro; DECISIONS round 52 IN1-IN8)

Flow (S3's X1DREAM, scene 1 entry 1, `decomp/s3/scenes/x1dream.c`, `OPT_CAMPAIGN_SELECT` only: the switch-off builds' bytes are the
original's): Press Start (X1OPMOV clears the choice byte) -> the room, S1's five wake-up lines (disc 0x833-0x837, ids `RL_S1 + 0..4`
= 0x9CE-0x9D2 in S3's X5DREAM) -> X032's Begin / Load / Erase / Copy menu -> **Begin** opens the Campaign select from the `sel == 0`
branch (`CAMPSEL_OPEN(0)`, then X033 loaded again into the overlay's place with `s1st_load_wait`, X003's message ring index
`0x0603C64C` set to 0: `x003_msg_window` leaves it where the last text ended) -> the choice byte (0x060FC440: 0x10 S3, 0x11 S1,
0x12 S2, 0x30 the Synchronology) says which campaign's opening plays in the same room, no scene change -> `x002_new_game` (reads the
same byte for the scene it leaves to: 0x2B, 0x1F1, 0x1F2, 0x1F4) -> the campaign's lines, the three name entries (X032 export 0, units
0, 0x14, 7 for every campaign), the farewell -> `leave:` (fade to black) -> S3's bank file portal -> the campaign's first scene.
- **The list** (`decomp/s3/campsel.c` `cs_main`): returns `CAMPSEL_STAY` with the choice set, or `CAMPSEL_BACK` (cancel: the room goes
  `goto menu`, IN7). It writes no scene any more (`leave()` and the S1 / S2 room portals 0x1E1 / 0x1E2 are unused). The confirm
  buttons (the game state's +0x104 button and Start) are ignored for `CAMPSEL_LOCK` = 40 loop waits after the list opens (IN1; 30 Nov,
  round 57 IN12: 40, was 60 = the pause code 4 of X003's messages, `x003_expand`; a fixed lock, not the Text Pause option's setting;
  each wait is two vsyncs), the cursor moves meanwhile; a button held from the menu's Begin is not a new press, so it never chooses
  during the lock, but one still held after it does (`PAD_PRESSED` repeats a held button).
- **Lines per campaign** (`told_id`, `nm_id`, `same_id`, the farewell in x1dream.c; one told block and one name sequence driven by
  ids): the told block is seven lines in the same say / window pattern in S1 (disc 0x838-0x83E), S2 (0x450-0x456, also the
  Synchronology's) and S3 (0x991-0x997); the names are a description and a "named" prompt each (S1 0x83F-0x844, S2 0x458-0x45D,
  S3 0x998-0x99D); the farewell S1 0x845 / 0x846, S2 0x45E / 0x45F (the Synchronology's too: since 30 Nov, round 58 IN9, S2's own line,
  `{0011}{0015}` = Medion, the first leader the player plays; before, a copy with `{0010}` showed S3's leader, Julian), S3 0x9A8 / 0x9A9.
  Load closes with S1's pair (0x847 / 0x848, ids 0x9E2 / 0x9E3) for every save (IN4), the name edited to `{0010}` (x003_expand code
  16 = the name of the unit `GS[0x100]`, the game state's leader byte, which the save's load has written by then): S1's own lines say
  `{0011}{0001}` = Synbios (code 0x11 takes a unit + 1, `x003_code() - 1`), so each save names its own leader: Synbios, Medion or Julian.
  `GS[0x100]` is the leader the part's new game (X033 / the part's scenes) set; the proof run reads it at the closing line.
- **Code layout** (O176, 28 Nov): S2's earlier-game prompt, its carry walk and its nine welcome-back lines are one helper `dream_s2_import(lines)` at
  0x06060FA4 (HELPER, in the dead tail of 0x06060C28's slot, 532 of 532 bytes), so the room's main function 0x0605E714 is 7,296-7,316 bytes in its
  7,360-byte slot with the debug code kept (the codespace measure sets -DCAMPSEL_FILE: with it 0 the list's code is left out and the size is short).
- **The questionnaire (30 Nov, round 57 IN10)**, after the three names, before the farewell (`named:` in `f_0605E714`; S3's own questions,
  prompt 0x96E, questions 0x96F-0x990 on S3's bank): asked for S2 and S3 only, the retail debug gate (`DEBUG_ONLY(MEM8(0x06023A1E))`) gone
  under `OPT_CAMPAIGN_SELECT`. A complete earlier save imported leaves the room before `named:` (`started`), so the questions come
  only when none was: S3's earlier-game prompt answered No or no complete save in the memory. First the yes / no prompt (0x96E, "remind
  me": Yes = ask), `x033_earlier_force` having set the defaults before it (a No keeps them). S3 asks the whole list (S1's part under
  `GS[0x102] = 1` and 2 for its two S2-hero lines, S2's part under 2, then flag 0x16F, `GS[0x102] = 3`; S3's own next call, `f_0605E5D0`
  ("name everyone?" 0x99E, names 0x9A0-0x9A3), is NOT made under `OPT_CAMPAIGN_SELECT`: round 61 RM1, no longer asked, as if No; the gold stays); S2 asks the S1 part only (ends after the 0x52D question; `GS[0x102]` put back as it was; no flag 0x16F, which
  `sc_dream_06060828` pays 200,000 gold for as both scenarios' marker, and no naming prompt). The Synchronology and S1 ask nothing
  (the cut starts from nothing; the PD has no such room). `DM_E5D0` is called only without `OPT_CAMPAIGN_SELECT`. Measured (codespace's scene build, `-DOPT_CAMPAIGN_SELECT`
  `-DCAMPSEL_FILE=1190`): main 0x0605E714 7,272 bytes with the debug code kept, 7,252 with DEBUG_PAD1, 7,148 stripped, in its 7,360-byte slot
  (the questions are now in every build, so STRIP_DEBUG no longer drops their ~1,700 bytes).
- **Differences from each own room, kept on purpose**: S1 and the Synchronology offer no earlier game; S2 offers the S1 import as
  its own room does (`DM_FILES_COUNT(2, 0)`: X032 counts by the scenario digit, so the room writes the S2 version word 0xF321 right
  after `x002_new_game`, whose X033 wrote S3's, and calls `DM_SCENARIO`), then `dream_carry_s2` (S2's `f_0605F84C`: the same walk as
  S3's kind 1 carry, S3's table 0x06061D94 + 0x26, whose 60 rows equal S2's at 0x06060F34 on both discs, without S3's extra clears
  of flag bytes 0x180-0x1B8) and S2's nine welcome-back lines; S3 offers the S1 / S2 import as before (`DM_COMPLETE_ANY`).
  `x033_earlier_force` runs for S2, S3 and the Synchronology (S2's own room calls it at the same place), not for S1; the
  questionnaire (above) for S2 and S3 only.
- **Carry-over through the portal** (`banks.c` `bank_new_game`, `CAMPSEL_IMPORT` 0x060FC441): the portal's new game for another
  bank clears the 60 records and runs the bank's X033 (`other`). With the S1 record carried in by X002's carry over (records 0-19,
  force nibbles 0-9, flags), the room sets the byte and `bank_new_game` keeps records 0-19 and nibbles 0-9 through the clear and
  X033 (S2's own room has X033 first, the carry after, so the carried heroes are what is left). Cleared at each Begin.
- **Text** (`tools/text/room_lines.py`, `data/text/room_lines.csv`, `banks_build.py room_lines_root`, after the art pass in
  `image_all`): S3's X5DREAM gets 49 lines of S1's X5DREAM and S2's X5JINMEI, read from the player's discs at build time (the csv
  names ids, sources and the two code edits; no disc text is in the repository), at the bank's next ids 0x9CE-0x9FF (S1 disc
  0x833-0x848 = 0x9CE-0x9E3, 0x858 = 0x9E4; S2 0x450-0x468 = 0x9E5-0x9FD, 0x47B = 0x9FE; the Load pair 0x9E2 / 0x9E3 with the one edit `{0011}{0001}` > `{0010}`). Every code is
  checked against S3's font (a drawn base glyph, a kanji the same bitmap; control codes' parameters skipped), the bank is encoded
  again (`x5lib.encode`) and laid out tight if the directory table's place asks (`x5lib.compact`): 39,320 -> 42,104 bytes on the
  translated discs (the table's place 0x0020B400 allows 46,080).
- Not done: a complete S3 save taking the player back to S1 at endgame stats (IN5's new part) is deferred until after the weekly
  reset (the user).

## S1's opening in the all-in-one Definitive starts in Saraband (28 Nov 2026, branch s1-opening-1; DECISIONS round 54)

S1's new game goes to scene 38 entry 1 (X1OP101), the camera's approach to Saraband, then 39 (X1OP102: the masked monk and the flower
girl, then Masqurin and Grace trying to see into the conference, a fade to black), then 40 (X1OP103, where the player has control). In the
all-in-one the campaign chosen in the one Gabriel's room (portal 0x1F1 -> 38.1) now plays 38 without its picture: `f_0605E074`
(`decomp/s1/scenes/x1op101.c`), under `OPT_CAMPAIGN_SELECT` and `!bank_sync_on()`, does the scene's set-up and ends at once.
- **What 38 sets that 39 and 40 depend on** (read from the function): X022's cutscene begin / end (`x002_cutscene_begin`, `_end`), the scene's music
  (`x002_play_scene_music`: scene 38's song 0x26, which keeps playing through 39 until 39's own `s1st_sound_cmd(0x1a)`; 39 never starts music itself),
  `f_0605F810(1, 0)` (the library's scene set-up), the next scene 0x27.1 in the game state's scene change (GS+0x10 / +0x12 of the record at
  0x0602A054's pointer) with the exit mode 999 in region word 1 (0x0602A06C + 4), `x002_scene_load_files(0 and 1)` (the next scene's files), the camera
  object's byte +0x5D = 0, `x022_camera_move(0, 0xFF800000, 0, 0)`, the camera block's fields (0x0603CA80's pointer: +2 0x6002, +0 0xE800, +4 0xFED40000,
  +0x14 0x100, +0x10 0x80, +0x18 0xFE000000, +8 0x20; the copies at 0x0603CA20 / 0x0603CA2C), the fade length 0x06023AF4, the sight setting 1ST
  0x0600CC7C(0xC80000) and the leader's sprite byte +0x5C = 0. What it does only for the picture: the 0x134 flag (set during the approach, cleared
  before the end: a draw flag, X005 clears it at every scene's set-up), the camera moves, the pitch loops, the white fade and flag 0x100 (X002's
  scene change fades white while it is set and clears it).
- **No story flag, party, leader, gold or item is written by 38**: X033 / `bank_new_game` (the portal's new game, before the scene) set them. The only
  field the skipped part leaves behind that 39 reads without writing it is the camera's pitch `CAMH(0)` (39 copies it into the camera table), which the
  two loops leave at 0xE800 - 0x10 * (0x80 + 0x3C) = 0xDC40; the branch writes that value.
- **Why `OPT_CAMPAIGN_SELECT` and not a new switch**: the all-in-one Definitive's S1 is the only build with S1's scene files and the Campaign select
  (S1's Standalone and the disc build without it, so its bytes are the original's); the branch is a plain `#if` around the scene's own code, no engine
  or layer change. The Synchronology (`BANK_SYNC`, bank mode cut) enters 38.1 as S2's docks hand over to S1; `bank_sync_on()` keeps the approach there.
## s1st_tex_set's "zeroes" source (-1) reads a word on its own stack (28 Nov 2026, bprep6)

`s1st_tex_set(i, w, h, shift, src, kind)` with src -1 fills the texture with zeroes by `zero = 0; s1st_dma_fill(vram,
&zero, bytes)`: the SCU DMA with the source address held (`sgl_scu_fill`, 0x06016DFC; `sgl_scu_dma` starts the channel and
returns 3 without waiting for it). The word is a local of `s1st_tex_set`, so a small fill is read after the function has
returned and its stack is in use again (and the frame interrupt's copies can set the add value back, turning the fill into
a copy from the stack). A texture made so is zero only when that stack word happens to still be 0. A caller that needs
colour 0 gives a source that stays: the battle preparation screen's `S.zero` (grid_open). Other callers of source -1 in the
game's own code are not examined.

## The scenario layer's room: no RAM range proved free, the unused scene sets' wrappers dropped (30 Nov 2026, branch layer-room)

The layer (`_BANKL.BIN`, 0x06024620-0x0602830F, 15,600 B) was 15,584 B in the all-in-one with the Synchronology (.text 5,888, .bss
9,128: the resident buffer 6,144, `bank_campaign` 2,636); `bank-load-once` needed 60 B more. **Its state stays where it is.** No range
outside it can be shown never written and never read in all four scenarios and the all-in-one: work RAM-H past the layer is 1ST's
(`LOAD_INDEX` 0x06028310 and the next variables); 0x060FC4FE-0x060FC4FF (2 B) is all that `RAM_SLACK.md` leaves free; 0x060FE208-0x060FEC5F is
the stack's margin; 0x060EE228-0x060FC43F is the draw-job queue's, whose only bound is SGL's matrix stack; work RAM-L has "no 256-byte run zero
in 1,708 states" (`RAM_SLACK.md`, "Work RAM-L") except 0x0020B400-0x0020FFFF, which is GFS's directory table (1,621 entries, S1 / PD
Standalone use 1,619, S2 1,508-1,610: no 512-entry tail, the 6,144 B buffer's size, is unused on every disc). The buffer cannot be
trimmed either: a bank load reads whole sectors (`bank_load_block` reads `BANK_BUFFER_BYTES` from the file's start, S2's resident part is
5,540 B, three sectors). The sound and VDP RAMs were measured busy (`SCENARIO_BANKS.md` 13.11). So the layer's size (`LAYER_BYTES`) stays and
its code shrank instead.

**What changed** (`decomp/s3/banks.c`): the scene-set wrappers `bank_<set>_file_load_cb` ... `_voice_play` (`BANK_PORT_CALLS`, 7 per set,
260 B each set: they map a scene file id through the active bank's map and call 1ST's loader) are compiled only for a set whose bank file is on
the disc (`BANK_FILE_S1` / `_S2` / `_PD` not 0). A set without a bank file has no scene code that calls them (the all-in-one's bank files are S3's, S1's
and S2's; a Definitive S1 has S3's and S1's; the PD Standalone S3's and the PD's); their seven entry points, which stay at their fixed stubs, are
aliases of one `bank_absent()` that returns -1 (4 B). All-in-one with the Synchronology: 15,584 -> 15,324 B (.text 5,628), 276 B free
(without it 15,008, 592 free). The PD joining the all-in-one (a `BANK_FILE_PD` id) brings its 260 B back with no edit; check the room then.
Left for later: the two retired stubs (`bank_cd_stall`, `bank_s1_complete_save`, 12 B each) keep their places because the stubs are one
table in every build's map; dropping them renumbers every `BANKSYM_`.
## Map texture animations in 16-bit words (28 Nov 2026, sync7)

The map files' header word 6 (+0x18) points at the texture animation table (water, fountains, flames): runs of {texture handle, width, height, wait, {frame offset, wait} ..., end 0xFFFE}, list end 0xFFFF. S1's own X006 (0x0604696C) reads it in 16-bit words; S3's X006 (`x006_texanim_init` 0x06044688, `x006_texanim_frame` 0x0604473C) in 32-bit words. The ports of S1 and S2 kept the 16-bit table, which S3's reader sees as no animation (the fountain of Central Saraband in the Synchronology stood still; 0 animations on all 221 ported maps by a model of the init). `tools/port/mpd_anims.py widen_anims` rewrites it as 32-bit words in the header area's free space (below 0x2000) and repoints word 6; 85 of S1's 109 and 50 of S2's 112 maps have one. OPT_FIX_MAP_ANIMS, build step only. The S3 and Premium Disc maps already use 32 bits.
### Bank block read once at a new game (30 Nov 2026, branch bank-load-once)
`bank_load_block` (decomp/s3/banks.c) reads the root directory (28 sectors), the bank file (3) and the bank's directory (33-35), 87 V-blanks. A new game portal
(`bank_scene_request` -> `bank_enter` -> `bank_new_game`) ran it twice: `bank_enter`'s switch loaded bank b (S3 -> S1, S3 -> the Synchronology's first bank), then
`bank_new_game(b, mode, other)` called it again for the same b on its non-keep path (144-148 V-blanks in the logs test_s1 and off_sync). The second load changes
nothing (same buffer, directory and swaps; CAMPSEL_IMPORT and X033's carry of records 0-19 and the force nibbles are not touched by it). New static `bank_fresh` = b + 1,
set by a successful `bank_load_block` (cleared at its start, so any load or failure clears it), cleared by `bank_scene_request` before the portal's `bank_enter` and by
`bank_after_load`; `bank_new_game` skips its load when it equals b + 1 and consumes it. A new game with b equal to the active bank (no switch, so no fresh load) still loads
as before, which keeps `bank_stale` (swaps rewritten, X002 reloads its module set). The keep path (BANK_TR_NEW_GAME, other 2) never loaded.
  or layer change. The Synchronology (`BANK_SYNC`, bank mode cut) enters 38.1 as S2's docks hand over to S1; `bank_sync_on()` kept the approach there (changed 30 Nov 2026: see "What S1's opening shows, and where the Synchronology's starts").


## What S1's opening shows, and where the Synchronology's starts (30 Nov 2026, branch s1-sync-start; DECISIONS rounds 57 / 59, S1O1)

Watched on the Synchronology image (`emu/scene_probe.py` from a state at the switch, a screenshot every 20 to 25 frames; 38.1 entered from S2's docks):
- **Scene 38.1 is two things one after the other.** (1) the chapter 1 card ("Nightmare in the Floating City of Saraband", stile 1 of the bank's STTL1.SPR, started by
  `f_0605F810(1, 0)`) over black for about 700 frames, the map not drawn; (2) after it the game state already names scene 39 (`f_0605E074` writes GS +0x10 = 0x27 at its start),
  but the code running is still X1OP101's `f_0605E074`: black fading in at once on the overworld (sea, coast, forest), the camera flying in over the land to the
  floating city seen from above, ending in the white fade (about 1,150 frames after the card). `x022_wait(n)` is about 2 frames a unit here. The harness's "scene 39 first
  seen" is therefore the start of the flight, not of X1OP102.
- **X1OP102 starts after the white fade** with the Republic district at street level: the camera panning over the roofs and the alleys with townspeople walking, on to the group
  of three (the masked monk approaching the flower girl, `f_0605E268`'s actors 0x3D-0x3F), then Masqurin and Grace. This district flyover with the actors moving is what the
  user's S1O1 asks the Synchronology to start at, and it is the first part of X1OP102, not of `f_0605E074`: the overworld part is all of `f_0605E074` (its camera moves,
  pitch loops and the white fade at its end), the district part begins where it returns.
- **The cut** is therefore the whole picture of `f_0605E074`, the same one `OPT_CAMPAIGN_SELECT` already skipped for the all-in-one's S1 campaign (round 54): the `!bank_sync_on()`
  condition is gone, so the Synchronology skips it too and plays the card, then X1OP102 from its first frame. The state kept is the list in the section above (the chapter card
  stays: it is not this function's). **The two cases now coincide**: the all-in-one's S1 campaign also starts at X1OP102's first frame, which is the district flyover, not at the
  monk's approach (reached in X1OP102 some 300 frames later); starting at the monk would take a second cut inside X1OP102 (open question for the user).
## The monster bank file is not on the disc; the scene-start timing window (30 Nov 2026, wide-mon-fix)

Found by SF3PC's `widecheck` (the same program with `OPT_WIDE_MONSTER_IDS` off and on, game logic logs frame by frame).
- **Hang.** The original S3 disc's directory ends at id 1185; `MON_BANK_FILE` (1186, the builder's appended `_MBANK.BIN`) has no
  record: GFS's directory (descriptor 0x06024610 {0, capacity 1300, table 0x06024620}, 12-byte records {FAD, bytes, unit, gap,
  fn, atr}) holds 0x01 in all 12 bytes of every record past the last file (measured in the b10 state: records 1186-1299). 1ST's part
  read (0x06012510) of such a file never completes ("A part read past a file's end", above), so `mon_bank_load` hung the deploy at
  scene 4.1 (opening_battle1_ai, frame 29,370: message 0x9B0, calls 0x06019BE8 / 0x0601ABAC repeating). Fix (switch's own code,
  `registry_monsters.h` `mon_file_has`): the read is made only when the id is below the capacity, its record has a FAD in a
  CD's range (not 0, below 0x80000) and bytes 8-11 are not the 0x01 filler, and its size covers the read (the head sector at
  `battle * 0x2000 + 2048`; the slot at `(battle + 1) * 0x2000`); otherwise the original monster table is used as with the switch
  off (`mon_look_load(0)` / `mon_name_load(0)` leave the blocks empty). Switch off: no code changed. Test:
  `tools/decomp/wide_ids_bankfile_test.py` (sh2emu, the real `mon_bank_load`, 10 directory cases).
- **The 7-record window at frames 46-52 (power-on) is timing, not logic.** Frame 43 is the first entry of `x002_new_game`
  (0x0602BBB4), which clears the unit records (0x06033BE0, 60 x 0xB0) and calls X033's export 0 (`x033_new_game` 0x06078000): each
  start row's `x033_set_class` / `x033_set_level` builds its record with random level gains (SGL's RNG 0x060FFF3C), a long loop
  that the frame interrupts split. The log samples the table at each frame boundary; the front of the loop sits a few bytes
  apart (27 bytes in all, +3-5 bytes a frame) because the switch's code in X003 costs counted cycles in the text decoder path
  (`x003_open` / `x003_open2` / `x003_expand`'s `MON_NAME_IS` / `SPEC_NAME_IS` tests, running while the opening's text is
  decoded: SF3PC's `--profile` over 60 power-on frames, off against on: 0x060394F4 `x003_huff2`'s attributed cycles 863,332
  against 868,808, entries equal 726, total 26,869,889 against 26,869,909). The loop and the RNG draws are the same, the frame
  boundary falls a few cycles earlier in the loop, and once X033 returns (frame 52) both sides hold the same records and the
  same RNG state. The same holds at later scene starts that rebuild the unit records in a loop (town: frames 8,260-8,267). In
  battle 13.4 the first window (16,783) is followed by single-byte differences in the game state area (0x06030C5E-0x06031B5E,
  0x06035CA4...) for the rest of the run: a phase shift of timers and later random draws, not traced to a logic difference.

- **The combat polygon limit, cause (wide ids phase 2, 30 Nov 2026).** The "512" is X014's gouraud numbering, not a pool size of the parts or
  items. `x014_models_init` (0x06094184) gives 1ST's gouraud library (`sgl_gour_init`, 0x06013274) 0x400 colour records of 8 bytes at
  *0x0609A520 = 0x060B6000-0x060B7FFF and a shade table (a halfword a point, *0x0609A51C = 0x060B5C00, 512 entries); the records are VDP1
  colour tables, handle 0xFA00 + record (VDP1 address handle x 8, 0x7D000-0x7F000). `x014_model_load` (0x060948CC) gives the near model
  base 0xFA00 and the far one 0xFC00; `x014_gouraud_number` (0x0609623C) numbers every polygon of every variant n = 0, 1, ... and writes
  base + n into its attribute word +8, but stops counting at 0x200: with the test `n > 0x1FF`, polygon 513 and every later one still write
  base + 0x200. For the near model that is the far model's first record (a shared colour, harmless); **for the far model it is record
  0x400, 0x060B8000, the head of the part pool** (110 x 0xA4 bytes, *0x0609A554): `sgl_gour_shade` (0x060132A8) stores the polygon's four
  vertex colours there on every lit draw, so part record 0's number and its child pointer become colours (0xDEF7D2A0 is two of them), and
  the part tree is walked through them: the crash, and the reads of the pools around. X044's twin (0x0607A0F0) tests `n > 0x1FE`, one
  lower, so its last record is 0x3FF and it cannot reach the pool. The items pool (146 x 56 at 0x060B0000) is not touched by the numbering;
  it follows the part records. Textures end at 0x7D000 and 0xFF00 (0x7F800) starts the shared tables, so 1,280 records (640 a side) is the
  most the handle space has. PC: `pc_model_polys` (sf3.h), X014 and X044 `*_models_init`, `*_model_load`, `*_gouraud_number`; docs/PC_SIZES.md P30.
- (verified, 30 Nov 2026, PD Standalone, SYNTHETIC battle state) **The PD Standalone's X022 face table was cut up by the recipe, and a battle's
  Advice crashed on it.** The 300 x {file id, offset, bytes} at 0x060765B0 are at the same place in the PD's X022 and S3's, but their records'
  ids differ between the discs, so derive's anchored segments (data/pd_standalone/bases.json) took pieces from wrong PD places: 218 of 300
  records were wrong (a neighbour's file, S3's byte count) and 90 faces that exist on the disc were file 0 / 0 bytes, among them face 246
  (KAO121.DAT). X002 export 67 gives actor 60 (the leader) the face 0xF6 for game state +0x102 = 1 (the PD's hub sets it), and every PD
  battle scene's Advice (map menu LEFT icon, scene hook 14, X1BTLP01 0x0605E968: begin cutscene, message 0xA93 + 3 (force - 1) + n,
  `x022_say(0x3c, 0x80)`) opens that portrait: x022_face_load(246) read "file 0, 0 bytes" into 0x060B9000 and x022_portrait_open_face
  decompressed it to 0x060BC800, which wrote over work RAM up to 0x060E1564, through X003's sprite-command pool (0x060C9000-0x060CC000,
  48-byte nodes, free list head at 0x0603C1C0): the next X003 0x060372C8 allocation read a freed node's next word as 0x301C0009 (code
  bytes), a CPU address error (vector 9), and 1ST's handler at 0x06014200 (the builds' address: it prints and halts with `bra self`)
  stopped the machine with the portrait box and message window on screen, empty. The text was there all along: X5BTL399's block 10 holds
  0xA93-0xA9B (the bank has 11 block entries: the last entry is a block start, not the text end; tools/x5decode.py's docstring says
  otherwise). Fixed in tools/decomp/pd_base.py `pd_face_table`: the PD's own table, file ids by name into S3's order. With the corrected
  table poked in after the cutscene loaded X022, the Advice showed the hero's portrait and the whole line.
  Audit of the other tables (30 Nov 2026): X002's NPC face table (66 entries) is the PD's own; the registry's 40 module tables
  (tools/data, every table of both discs) equal the PD's bytes at their S3 places but for the PD's own re-pointed words and
  CHOICES; wrong were X014's model pack rows 48-51 (file ids 583, 584, 0, 0: X1FIELD.BIN for character 48), the PD's pack row 59
  (Jane, X8PC59X: S3's row 59 is the attack animation table), X022's field sprite rows 11, 21, 56 (sector and size words that
  derive took for a message id +271 or a file id), and the PD's element row 75 (class 0x6B: it read X013's monster table).
  `pd_base.py` now writes the ID_TABLES' rows from the PD (ids by name), puts pack row 59 at 0x0609A1B0 and element row 75 at
  0x0602FF3C (x014_pack, x013_element_mod with BANK_PD_COMBAT), and `check_tables` stops `make` when a row is not the PD's.
- **The combat polygon limit, the Saturn fix `FIX_X014_POLY_LIMIT` (1 Dec 2026, sheet round 63 BF1 "A", a Core bug fix).** The cause is the paragraph above: `x014_gouraud_number` (0x0609623C, `decomp/s3/x014.c:7295`) writes `base + n` into every polygon's attribute word +8 but stops counting at `n > 0x1FF`, so polygon 513 and every later one write `base + 0x200`; for the far side (base 0xFC00) that is record 0x400 = 0x060B8000, the head of the part pool. X044's twin (0x0607A0F0, `x044.c:1303`) tests `n > 0x1FE`. With the switch on, X014's test is `n > 0x1FE` as well (`x014.c:7311-7312`: `n > (OPT_FIX_X014_POLY_LIMIT ? 0x1FE : 0x1FF)`; the constant folds, so an off build is byte-identical): the highest record a side reaches is its base + 0x1FF (near 0xFBFF, far 0xFDFF = record 0x3FF), never 0xFE00 = 0x060B8000. A polygon past 511 shares record 0x1FF with polygon 511, so its colours may be wrong; the discs' models (all under 512) are untouched. Switch in `decomp/include/options.h`, in the Definitive preset (`decomp/presets/definitive.txt`), catalog item `x014-poly-limit-fix` (Core, bug fixes). The PLATFORM_PC code of phase 2 (a 640-polygon limit, `pc_model_polys`) is unchanged. Test: see ENGINEERING_LOG 1 Dec 2026 (`emu/poly_limit_test.py`, SYNTHETIC padded model in battle 1's state). Result (1 Dec 2026, bf1d_*, SYNTHETIC far-side model padded in S3 battle 301's capture state f1363 on the S3 JP disc): 490 polygons open; 513 and 600 crash at f480 with the disc's X014 and the switch-off build (record 0x200 = the pool head, then 1ST's address-error screen 0x0601058E); with the switch on 513 and 600 open, records capped at 0x1FF, the pool head equal to the control, VDP1 0 problems. The limit is per model, not per variant: X014 numbers a model's later variants on from the first variant's count, so the records a model reaches are the sum over its variants (this model's variant 1 has 22 polygons, so any count above 490 already reached record 0x200 without the fix); new art's 512 rule (ART_STYLE.md) is therefore that sum.

- **Combat entry: `OPT_COMBAT_FAST_LOAD`** (1 Dec 2026, branch combat-fast; evidence Work/runs/agents/2026-12-01_entryprof.md: S3 battle 301, ~85 dark V-blanks at the entry). `x013_action` 0x06080B5C called `s1st_wait_frames(1)` (= `s1st_frame_wait`, 1ST 0x060111C0: one SGL frame, 2 V at 30 fps; it runs 1ST's level-0x100 jobs, SGL's frame sync, the slave's pass and the pad edges) right after `x013_snapshot` and again after `x013_cmd2(32, -1)`; `x013_cast` 0x06083D7C called it after the effect word and MP cost. `x007_battle` has run `s1st_task_off()` and `s1st_callbacks_reset()` before `x013_combat`, X013 queues no read (only the debug action editor does) and only writes the command script at 0x060C8000, and no sound call sits in them; so the waits let nothing run but 1ST's frame jobs. With the switch they are `ACT_WAIT(1)` = nothing; the counter roll's debug wait stays. A read still open from the entry is waited for by `x014_scene`'s own loops, so a cold entry moves its time. Measured (cfl_ runs, mean dark V against the same engine without it): S2 82.6 -> 75.7, S3 90.7 -> 86.4. *Tried and dropped:* skipping the reciprocal table rebuild in `x014_vdp2_init` (sampled check, ~2 V, a glitch risk the sampling cannot exclude) and queueing the exit's map load before the frame-buffer restore (no measurable gain). Not done: the exit's restore inside the fade (the scene task 0x0608AC48 still runs on that region); the map read-ahead earlier (no provable last-load point in the runner's script); `fs_cpu_copy` by DMA (SCU cannot write work-RAM-H); `s1st_decompress` (already word-wise).
- **Combat entry, stretch C's CPU time: `OPT_COMBAT_FAST_LOAD`, second part** (2 Dec 2026, branch combat-entry-cpu; profile: Work/tmp/entryprof, S3 battle 301, img_main window 30620, frames 30699-30729 = 29.2 V of master cycles, the slave idle; per-instruction cycles from the profile's address tables). Four 1ST routines made faster with the same bytes out:
  - `sgl_recip_table` 0x0600DFEC (`x014_vdp2_init`'s 32,768 words, 2.2 V): the 16,382 divisions were 41 cycles of waiting each (0x0601A130 669,562 cycles) and about 13 of other work. The word for k = i + 2 is q = floor(2^23 / k) (the divider's 2^32 / (0x200 k)); 2^23 = q k + r (0 <= r < k) carries to k + 1 with r - q: a non-negative result keeps q, a negative one takes q - 1 and adds k + 1 (one pass for k >= 2,896 where q <= k + 1; checked for k = 2,901..16,383 in Python, and the code loops anyway). The first 2,899 words (k = 2..2900) still use the divider; the remaining 13,483 take about 8 cycles. The exponent byte logic and the 16,386 words of 0xFF000000 (now 8 stores a pass) are as before. About 1.4 V.
  - `fs_cpu_copy` 0x0601D7D0 (the loader's copy loop, every file read to a CPU-written area: 80,418 words and 4.9 V in the window, 29 cycles a word): destination stride 1 with source stride 1 (memory buffer) or 0 (the CD block's data port) takes four loads and four stores a pass, in the same order; the loop's add/add/dt/bf (about 6 of the 29 cycles) is paid a quarter as often. About 0.7 V here, and every other loader read in every scene.
  - `s1st_tex_alloc` 0x060138C4 (with FIX_SLOWDOWN: its search along the occupied run of the texture map at 0x06028320, 87,000 steps, 12 cycles a step, 2.1 V): four entries per test (`TEX_SKIP_OCCUPIED`), then single steps to the exact first free entry or the table's end. The first free entry found is the same.
  - `s1st_decompress` 0x06012FF8 (4.5 V): the cost is the back references' reads of the output (0x06013044: 742,308 cycles for 83,576 reads, 9 a halfword) while its stores are 1 cycle (14.8k commands of 5.6 words on average, 15.2k literals). An offset of 1 (a run of the word before) is read once; any other offset reads the output as longs from a 4-aligned source (a first single word when the source is odd), writing the two halfwords as before. A pair read is only ever of words already stored (the source is `off` >= 2 words behind). Offset 0 and the flag-0 literal runs are as before. Checked by a model of old and new on 20,000 random cases (`Work/tmp/centry`), and on the real data by the scene-state proof below.
  Together an estimated 3-4 V (about 4 % of the entry). The 1ST functions are packed by `hybrid.py`: their C is longer than the slots, so with the switch on the relink builds them (like RAMCART_CACHE); off, byte-identical. *Not done:* DMA for the copy (the SCU cannot write work RAM-H), a pre-built reciprocal table kept in VDP2 (the earlier sampled skip was dropped; proving nothing writes the 128 KB would need every writer of VDP2 RAM B1 checked), the slave SH-2 (decompression to buffers the master reads at once; shared buffers), `x014_anim_unpack` (2.7 V, a per-word loop in hybrid code, not looked at beyond the profile), `x014_backdrop` (1.0 V: one halfword read and a doubled store per word).
  The divider's last state after `sgl_recip_table` is now the state after k = 2900 (the original ended after k = 16383: remainder in DVDNTH, quotient in DVDNTL). Checked 2 Dec 2026 (Review A's low item): every reader of DVDNTH/DVDNTL/DVQ in decomp/ (1ST's sgl2/sgl3/sgl5/sgl7, X006 0x..2234, X014 `x014_quat`'s s, X044 the same) follows a write of DVSR and DVDNT in the same function (SGL_DIV_START or the three stores; `x014_quat_len2` starts the division its caller reads), so nothing reads the table's left-over state. Not covered: the 1ST library code that stays binary, which follows the same SGL write-then-read pattern. The old-vs-new models of the four routines are `emu/combat_entry_model_test.py` (no emulator).
- **Combat fade length: `OPT_COMBAT_FADE_PCT`** (1 Dec 2026, branch combat-fade; the user's LT1 choice, a Tweak with 50/60/70/80/90/100 %; evidence Work/runs/agents/2026-12-01_entryprof.md: the entry's two fades are 28 + 13 of ~85 dark V-blanks, the exit's two 11 + 20 of ~80). A fade is 1ST `s1st_fade_black` / `s1st_fade_white` / `s1st_fade_in` 0x0601423C / 0x06014284 / 0x06014260 (mode, len): `s1st_fade_start` 0x060140D0 sets FADE_LEN = len and FADE_STEP = 0, and the frame job `s1st_fade_job` (0x06013EB0) does one step a V-blank: colour offset = start + (target - start) * step / len (`s1st_div`), and at step == len the target colour itself, FADE_LEN = 0. So any len >= 1 ends exactly on the target colour (nothing is skipped, only the number of intermediate colours shrinks); `s1st_fade_wait` 0x06014090 waits for FADE_LEN = 0. The macro `COMBAT_FADE(n, min)` (options.h) is `round(n * pct / 100)` at least `min`, a compile-time constant: with the switch 0 or 100 the original number stays and the modules are byte-identical. Four sites: `x007_battle` 0x0605A1D0 entry fade-out (115, 30; black or white by flag 0x100) -> 15/18/21/24/27 at 50..90 %; `x014_scene` entry fade-in (115, 20) -> 10/12/14/16/18; `x007_battle` exit fade-out (115, 20) -> 10/12/14/16/18, never under 8 (its sound commands 0xF2, 0xFB, 0xFC, 0xFD with `s1st_frame_wait(2)` each take 8 frames before `s1st_fade_wait`); the exit's fade-in in `x007_map_return` 0x060568B0, which takes a second parameter with the switch on (`MAP_RETURN(u, n)`) so only the call after a combat is scaled (the battle's start and a resumed battle keep 20). No sound call or file read moves or is added: the map's song (0xF9) and the combat song only come sooner by the frames saved. Not touched: the scripted fades (30 in `x007_front_change`'s battle-change path, X008, X044, X046, X014's mode-49 fades).

- **An enemy's in-depth status pages: `OPT_ENEMY_STATUS`** (1 Dec 2026, branch enemy-status; X017, S3's engine for all four scenarios; catalog core/quality-of-life/enemy-status.json; the user's 13 Nov decision). *Why the original has none:* the free-look cursor (X007 `x007_map_look` 0x06058EB8, button GS +0x108) calls file 0x1D3's export 3 = `x017_unit_pages` 0x06088C4C, which shows the summary (`x017_unit_view` 0x06088850: name and BOSS, HP / MP, ATK DEF AGL LCK MOV EXP, the worn items, spells and items windows) and, on confirm (GS +0x104, A / C), the pages (`x017_status_page` 0x0608AA88) only for a force member: `if (unit > 59 || record[0x97]) return 0` (a monster, or a unit of another side). A monster's record is the same 0xB0 bytes and X007 fills it with what a member's has: level +0x13, HP / MP +0x82 / +0x84 and maxima +0x10 / +0x12, the current ATK DEF AGL MOV LCK +0x85..+0x89 (the pages print these, so they show the unit as it stands: buffs, statuses and damage included), EXP +0x95, the resistances +0x8D..+0x93 (signed), the spells +0x24 (id, level), worn items +0x2C, items +0x30, the specials +0x38..+0x3B and +0xAE, the status bytes +0x9B..+0xAA, the counters +0x7A (kills) and +0x79 (defeats). With the switch `x017_unit_pages` lets any unit through and sets ES_FLAG (0x0608D899, one of the module's unused zero data bytes: 1 an enemy, 2 an enemy with no portrait, 0 a member) around the call and clears it after, so the member list and the field menu (which call export 1 directly) never see it. With ES_FLAG set: **three tabs** (STATUS, MAGIC, ITEM: `x017_page_input` wraps at ES_LAST = 2 and `x017_page_part` case 4 draws no fourth name; the friendship tab needs Enemy Friendship, which adds the one `#if`), **no member before / after** (PAD bits 8 and 0x80: no sound, no turn), the **portrait window only when the summary has a face** (`x017_npc_face`: a FACE64M class group, or with SPRITE_PORTRAITS the unit's sprite portrait; ES_FLAG 2 skips the window, its draw and its free, so no empty frame), a monster's **class line blank** (its +0x78 is the monster id, not a class: 0x19F + id would name another unit's class; `x017_page_head`, `x017_page_part` 0), the **class page** (`x017_page_class`) with a monster's specials (`x013_specials` mask 3: +0x38..+0x3B and +0xAE) and no weapon skill (headings 0xAF and 0xB0 left out, `x002_weapon_skill` not read). Support types: an empty list (the SUPPORT window shows its heading only); KILLS / DEFEAT show the record's counters. *A crash found on the way:* `x013_support_types` (X013 export 7) returns 0 for a unit above 59 **without writing the out array**, and `x017_page_part` case 2 read `sp[0..1]` uninitialised: a monster's page died on an address error (the garbage became a message index; 1ST's handler 0x0601056C spins) until the array was zeroed first. *Tweaks, one `#if` each, not built yet:* `OPT_HIDDEN_STATS` returns the original refusal in `x017_unit_pages` (the A / C pages gone, the summary stays); `OPT_HIDDEN_HP` makes `STAT_VALUES` print `???` for the page's HP and MP pairs (the same "???" the summary uses above 599; the summary's own hiding and Move / Luck belong to Hidden HP); `OPT_ENEMY_FRIENDSHIP` would raise ES_LAST. The two hooks compile (`OPT_HIDDEN_HP` and `OPT_HIDDEN_STATS` defined by hand once). *Room:* X017's free tail room is the scarce resource (1,888 bytes of 27,032 in the Definitive layout, largest hole 172): the switch takes 208 of them (9 functions moved instead of 7). `x017_status_page` may not pass 2,488 bytes while the RESISTANCE_ICONS helper `x017_ri_rows` sits at 0x0608B440 in its tail, so with this switch that helper lives at 0x06089340 (`x017_list_draw`'s dead tail, free from 0x06089320 at the latest); same function, only with ENEMY_STATUS on, so the off layout is the old one. Beetle (state 20, battle 305, the original disc with the build's X017 quick-patched, X017 reloaded when the page opens): the Brute (boss, no portrait) and a Ghoul: summary, confirm, three tabs wrapping both ways, L2 / R2 change nothing, cancel returns to the summary; the stats window's character elements decoded against the bank font equal the record (HP 110/110, MP 0/0, ATK 55, DEF 32, AGL 16, LCK 8, MOV 5, EXP 0, LV 20; resistances -5 5 0 -5 -20 10 on the MAGIC tab); with the record's values changed by hand (SYNTHETIC) the page shows the changed values. Work/runs/agents/2026-12-01_enemystatus_handover.md.

## Battle Skip: what the combat scene changes, the random numbers, the room (1 Dec 2026, branch battle-skip; item menu-battle-skip, still planned)

- **Where a skip goes.** `x007_battle` 0x0605A1D0, after `x007_targets_last(sub, ACTION)` and `t0 = ACTION[4]`. The scene is `x007_scene_preload` (X014 exports 73, 74, 38: reads), the entry fade, `s1st_128C8` and sound 0xF2, `s1st_heap` over 0x06070000-0x06087FFF (X012 and X013 lost), `x013_combat(sub, ACTION)` (X013 export 0, 0x06080000: works the action out and writes the command script at 0x060C8000, write pointer 0x06087E74), `x007_unit_sound`, X014 export 33 `x014_scene` 0x06089A4C (loads models and stage, runs `x014_runner` 0x0609142C over the script, plays the outro), the exit fade and sounds, `SCENE_HOOK(7)(sub)` (the battle file's after-action slot; non-zero ends the battle), the heap back, `x002_scene_files(2)` (map to 0x00290000), `x007_map_return` 0x060568B0, `x002_scene_files(99)`, sound 0xFE; then `after:` (x007_debug_kills, x013_export4, x007_rest_fall, x007_items_receive, hook 8 ...). X013 needs none of those steps except X014 being resident (it writes X014's variables 0x0609D142 (the acting unit's special) and 0x0609D0BA (the counter's) through the pointers at 0x060884B0 ... 0x060885DC), so `x013_combat` can be called on the map itself.
- **Only X014's script handlers change the game's state** (table 0x0609A254; "Combat scenes, X014" above has the command list; checked against `decomp/s3/x014.c` 1 Dec 2026):
  - cmd 3 (level-up: record +0x95 = 100, then X031 `x031_exp_check`);
  - cmd 9 (gold into GS +12, up to 999,999; EXP into record +0x95 as a byte, of the acting unit, or of the target when the actor is a monster (id > 60) and a counter hit (0x0609D166); then the EXP check; then `x031_skill(actor)`, which raises a weapon skill level and may teach a special; nothing at all when the actor is a character (<= 59) that a counter killed);
  - cmd 23 (`x014_hit`: `x002_hp_add(target, -dmg)`);
  - cmd 27 (attack: both sides' HP = HP before - damage, clamped by `x002_hp_add(unit, 0)`; the banner-only specials 0xD7 and 0xE0 apply the first damage only; a non-zero counter damage sets the counter flag);
  - cmd 28 (`x002_mp_add(target, -n)`), cmds 40-43 (HP, MP, max HP, max MP of the named unit), cmds 51-60 and 62-64 (record +0x9B..+0xA4 and +0xA7..+0xA9 = the value);
  - at the end of `x014_runner`, `x002_recompute` of the two sides' units only (the actor and the LAST target of an area spell: a quirk a skip must keep).
  The target side starts as `t0` (none when the target is the actor) and is moved on by cmd 10 (next target unit) and cmd 11 (target = that unit, none when it is the actor); cmd 1 clears the counter flag. Everything else (animations, effects, voices, sound commands, waits, the HUD) changes nothing in the game. Commands carrying words: 0, 2, 4, 25, 26 one; 3 one; 9 two; 10 one; 23 two; 27 three; 28 two; 30, 31, 34-39, 48, 49 one; 40-43 two; 51-60, 62-64 two; all others none. Messages are commands 30 (routine: `x014_message(msg, 1)` drops it with Battle Message Off), 31 and 39 (always), their arguments set by 34-38, 48, 49 (kinds 5, 3, 1, 4, 2, 7, 8 for `x003_msg_arg_set`) and cleared by 33 and by every message.
- **Random numbers.** The generator (`sgl_rand16` 0x0600E820, state SGL +828, a linear congruential step) is stepped once every frame by `sgl_frame_synch` 0x0600E722 and by every effect, particle, camera and level-up-sparkle draw in X014 (`s1st_rand16`, `s1st_rand_below`). What a scene takes from the stream is therefore its length in frames (loads of models, stage, X045, X031 and ITEM_CG; the waits `x014_msg_wait`, `x014_wait_skip` and `death_wait` of up to 120-450 frames, cut short by a button) plus its particles: not a fixed count per action. X013 draws its rolls (hit, critical, counter, damage, effects) BEFORE the scene, from the same stream, so the first action's script is the same only if X013 starts at the same frame and draw count: it does NOT with a skip on (measured 2 Dec: the scene's lead-in, `x007_scene_preload`, the 30-step fade, waits, is left out, so X013 started at frame 303 against 324 and rolled other numbers: damage 36 against 27, EXP 4 against 3). Every later action differs by the timing too (functional parity, 29 Nov). The level-up's stat rolls (`x031_growth`, `s1st_random(0x80)` twice a stat) come after the scene's draws, so they differ by timing too, with the same distribution. No draws are added to compensate.
- **X031 and the map.** A level-up and a weapon skill rise need X031 (file 0x1DD, 23,596 bytes) at its link address 0x0604C800-0x0605242B (result blocks to 0x06052450). On the battle map that range holds map data (X006's tables: probe `Work/tmp/bskip/run/probe_region.py`, S3 battle 1 on the all-in-one: 11,615 of 23,632 bytes non-zero at a move phase, about the same after each of three combats but not the same bytes; the scene overwrites it with X031 and effect sections and `x007_map_return` rebuilds it with `x006_export0` and `x006_export6(2)`). X031 cannot simply be read in: a skip would fade out, take the map's task off (`s1st_task_off`, `s1st_callbacks_reset`), read X031, run the check and call `x007_map_return(u, n)` (a short fade in) before the windows. The scene reads X031 on every action (cmd 9 queues it); a skip needs it only when `record[0x95] + EXP > 99` (or cmd 3) or the actor's weapon skill is at its next step (the first {type, level, points} of record +98 with the weapon's type: points against 70 / 150 / 250 / 9999).
- **The window.** X003 has what is needed: `x003_window_new` (export 3: centre x, y, inner width, height, kind), `x003_msg_arg_set` (export 23), `x003_text_at` (export 18: a message at (x, y) of a window; the scene's message window is 304 x 32 at (160, 204) with lines at y 0 and 16), `x003_msg_width` (export 29: it keeps the arguments), `x003_window_close` (export 5, no sound; `_se` plays 0x203). The lines are the scene's own message ids with their arguments (0x91C EXP, 0x91D gold, 0x91F level with 0x920 / 0x921 spells and 0x924-0x928 gains, 0x922 a special learnt, the attack and result lines X013 writes), collected from the script in order and shown in one window under Battle Message's rule; the level-up lines (always shown) in a second.
- **Room (the blocker).** The code of this (a script walker 1,064 bytes, the line lists 192, X031 handling 644, the window 352, the driver 220: 2,472 bytes in eight functions, `x007_battle` +44) fits no free part of any module.
  - `build_modules.py --pack --preset decomp/presets/definitive.txt`: X007 3,444 free in parts of at most 372 (348, 208, 196 ...), X012 7,472 (948, 756, 328 ...), X013 3,028 (224, 220 ...).
  - The builder's default template (`tools/builder/data/codespace.json`): X007 4,236 (largest 1,288 at 0x06058020, shared with the Colour-blind helper at 0x06058440), X012 8,828 (948 at 0x0607A7D4 and 756 at 0x0607B2D0, the addresses of TURN_ORDER_STRIP's helpers), X013 2,744 (288), X014 4,710 (604), X031 680 (100), X039 13,844 (708; its free tails already hold SAVE_UNIFIED's, TURN_ORDER_STRIP's and SPLIT_BATTLE's pins: `x039_map.py free` leaves about 2,800 bytes in parts of at most 256 that are free in both the packed and the relinked layout).
  - A function with no ORIG(address) is refused by the packed build ("code or data outside ORIG() sections"), and one larger than every free part fails the module ("finds no place").
  So the item needs a host with room: an overlay file as the battle preparation screen has (`_BPREP.BIN`: bprep.c linked at 0x06078000, tools/decomp/bprep_build.py, a file in each scenario's directory, loaded by X002), here loaded by X007 at the skip over X013's place (which `x013_combat` is done with; the real X013 queued back with `s1st_queue_load(0x1CF, 0x06080000)` while the first window is read), or X007 shrunk by that much. The prototype is `docs/prototypes/battle_skip_x007.c` (compiled, never run).
- **Interactions, on paper.** COMBAT_FADE_PCT and COMBAT_FAST_LOAD touch only the scene's entry and exit: a skip passes through none of their sites (its own X031 fade-out and `x007_map_return(u, n)` are the short fade B2 allows as an interim). Unbroken Music: UM_BEGIN, UM_END and UM_OVER bracket the scene, so a skip sends none and the map's song is never touched. Battle Sounds and Battle Voices: the scene's sounds do not play at all. SPLIT_BATTLE: its arm is checked before the action (res 61), unchanged. `SCENE_HOOK(7)` is kept (after the lines) with its result as now; a scripted combat a battle's script starts by calling X014 itself stays the original (the row covers the player's and the AI's actions through `x007_battle`, not the battle files' own cutscene fights).

## Premium Disc faces and sprite fixes (core-pd, 1 Dec 2026; `tools/data/pd_art.py`, `test_pd_art.py`)

- **Which final-tier dialogue faces the PD draws otherwise** (X022's face table, face = character + 60 x tier; the two discs' KAO block streams compared): Synbios 0, Dantares 1, Irene 6, Julian 7, Medion 20, Campbell 21, Edmund 42 (all tier 2) and Jane 59. Dantares', Irene's, Julian's, Campbell's and Edmund's are new drawings (stills, no eye or mouth frames); Synbios's and Medion's are the same picture recoloured (collar and shading; ~1,000 and ~1,700 of 4,096 pixels differ by more than 16 in a channel) with the overlay frames 1 pixel apart. Every KAO file keeps S3's slot layout (6,144 bytes a block, Synbios's 4,096), the PD's blocks (4,096 or 6,144) fit, so only the files change, S3's face table does not. Jane: S3's blocks are empty, the PD's three are 6,144 bytes against S3's 4,096, 4,096, 6,144: tier 2 fits, tiers 0 and 1 are left (she only has class 0x6B). Campbell was not on the patcher's list nor in `pd_portraits_tiers.md`.
- **Menu faces.** FACE64A-D slots are the face as 15-bit pixels (the dialogue faces are already 64 x 64), found through X017's table; only a slot one (row, tier) reads is written. Jane's tier-2 slot in S3 is FACE64C/D slot 2, one of the three placeholder slots, read by her row alone, so it takes her face (the PD has it at 62 / 182). FACE32A-D: entry 4 c + tier (an empty entry of a file the PD fills, Jane's 238 in C and D, is added); the file is written again with every other picture's bytes kept and the offsets moved; the new pictures are 2 x 2 means of the face set to the file's shared palette, at most 8-24 colours each (plain nearest-colour pictures were 20-30 % over the slots' room), the file kept inside its sectors.
- **Rogan.** All six sets of CBP41.CHP and CBF41.CHP register under 0x36 on S3 and on the PD (CBF41 sheet 0 is 41 on the PD); the id word of each entry becomes 41. Other mismatches seen: CBF53 sheet 5 (0x11C), CBF55 sheet 5 (0x38), CBF56 sheets 1 and 3 (0x37), PD CBF18 sheet 0 (0x12A), PD CBF57 (0x223): not touched, not asked.
- **Dantares.** For every other character S3's CBF sheet 4 (the final tier's small field sprite, variant 0) equals CBP's sheet 4; Dantares' differs by 10,412 pixels (X022 field row of character 1: sectors 75 and 84, sizes 1027 and 3730 x 16). On the PD CBF01's sheet 4 is CBP01's (sizes 1032 and 3901, as X007's party row). The fix puts the PD's sheet 4 in S3's own 9 sectors (it takes 16,512 of the 18,432 bytes), keeps S3's tier byte in the entry (x005_dir_register 0x0603D194 registers a character's set only for the tier of entry +10, 0 for any: S3's sheet 4 is 2, the PD's 0) and patches the row's size word in the built X022 (old bytes checked); CBF01.CHP keeps its size. Sheet 5 (variant 1, the PD's has 6 directions and 31 frames, S3's 4 and 37) and every other sheet stay S3's: the PD's CBF files are other content throughout (all 59 characters' sheets 1, 3 and 5 differ). The PD also re-draws CBP01 sheet 2 and CBF01 sheet 2 (the first tier's barding colours): not part of "after his final promotion", not taken.
- **Eldar's final tier against Zero's and Fynnding's (all on S3 and the PD, identical there):** combat models X8PC09X containers 6-8: 28, 28, 27 parts, 440, 439, 413 polygons, 30 bones, 10 animations with Zero's and Fynnding's frame counts (Idle 41 ... Special 3 191), against Zero's 29 / 27 / 26 parts, 447 / 446 / 420 polygons, 31 / 29 / 29 bones and Fynnding's 31 / 31 / 30, 405 / 404 / 396; sprite sets CBP09 / CBF09 sheets 4 and 5: 48 x 40, 4 and 6 (CBP) or 4 (CBF) directions as theirs; X007 and X022 rows' sector and size words cover every sheet of all 59 characters on both discs (0 mismatches). No defect found; the only odd thing is the PD's CBF09 sheet 3 (40 x 40, 13 frames) against S3's (48 x 40, 37), which Zero's and Fynnding's PD sheets show too.

- **Core fixes of 1 Dec 2026 (branch core-fixes; switches in `decomp/presets/definitive.txt`, catalog items with `x-built`).**
  - `FIX_PD_YASHA_RULE`: `x013_snapshot` (0x0608030C) gives barrier nibble 15 (`U_BARRIER |= 0xF0`) to units of class 145, 162, 166, 185, 187 (and 164 while flag 0 is clear). The class byte is the monster's id; the PD's Yasha of Special Battle 2 (X1BTLP02, battle 122) has id 0xB9 = 185, S3's Fortress Gate, so it was invulnerable at the barrier (`Work/analysis/special_variant_battles_2026-11-15.md`). With the switch and `SCENARIO_BANKS`, `BANK_ACTIVE == BANK_PD` skips 185; S3's bank, the other classes and the PD Standalone (`BANK_PD_COMBAT` list, which has no 185) are as before. The PD's other three S3 ids (162, 166, 187) were dropped by the PD's own X013 too; they are not touched here (nobody asked, and no PD unit is known to carry them).
  - `FIX_GAROSH_GROWTH`: Garosh's (0x24) second-promotion row (class 0x4C, row 119 of the 123-byte class rows) has 12 for the HP curve's level-30 value (the curve is 61 71 81 91 101 12 161; `x033_growth_promoted` interpolates levels 20-29 towards it: -8 HP a level at level 25). It is 0x79 with the switch. The class rows exist in X033 (0x06079030, `x033_class_row`) and X031 (0x0604D7F4, the level-up in combat); both get the byte (DATA_AT 0x0607C965 and 0x06051129). X046 (the debug combat test) has a third copy at 0x06046E05, left. **Hagane:** S1's disc row (MP 26 at level 30) is never read: every scenario build runs S3's X033 and X031 (`banks_build.py` replaces only X033's start rows at 0x0607D4E6), and S3's row has 36, so S1 already has the fix.
  - `DIFFICULTY_ALWAYS`: X018's `OPTIONS_PLUS` (0x060214D1, set by X032 for a COMPLETE save) gated the difficulty row and the sound test together. `DIFF_SHOWN` (1 with the switch) replaces it at the row's five uses (label, row count `last`, cursor offset `dy`, value text, and the config page's `c.n--`); the two sound-test tests (Down past the last row) still read the flag.
  - `RESERVES_IN_SHOPS`: surveyed with `tools/sh2/scenedis.py` on the discs' scene files (pool words of X002 export 20: S1 0x060288F0, S2/S3 0x0602A0F0). S3: `x023_shop` and `x027_windows_init` ask mode 0 (the force with its reserve). S1's and S2's shops run S3's X023 in every build: mode 0. S2's inline shop/blacksmith window start (X1S_RM51, X1STIN, X1SHOP_T: `mov #0,r4`): mode 0. S1's scene library function `s1_my_bar_060604E8` (X1MY_BAR, X1MY_RM, X1MY_RM2, X1RINOIN, X1SHOP_T; the copy at 0x06060DAC in X1RINOIN) asked for mode `flag 0x22E ? 0 : 1`: the active party only outside HQ. That one call is the only place a reserve was left out; with the switch it is mode 0. The PD has no shop module of its own (its shops are S3's X023). Church member lists (flag 0x22E in about 40 scene files) are Reserves in town's, not this item.
  - `PD_FRIENDSHIP_RATES`: X013's rate table 0x0608736C (1,770 signed bytes, pair (a < b) at b (b - 1) / 2 + a; `x013_pair_rate` 0x06085FDC). The PD raises 196 pairs against S3 and lowers 621; each pair takes the higher. The bytes are game data: `friend_rates.table` makes them from the two discs' X013 files at build time (`recipes.with_friend_rates` writes `friendship_gen.h` beside the translation's generated header, one CPATH folder; `python -I tools/builder/friend_rates.py` writes a developer's `decomp/include/friendship_gen.h`, git-ignored); x013.c puts them over the table with `DATA_AT` when the file exists (`__has_include`), else the table is S3's. The banks builds' cache key includes the file's text.
- **Where a character's name lives (1 Dec 2026, Rename characters; `tools/text/rename_names.py`, `tools/builder/renames.py`).** One table, read once.
  *The table:* string 0x13A + c (c = 0-59; S1's own disc 0x137 + c) of the text bank loaded when a new game starts: S3's X5DREAM (Gabriel's room; the
  Definitive's one room for all four campaigns, S1's and S2's directories reuse the root's file; the PD Standalone's X5DREAM is the port's bank in S3's
  numbering). Each is a string of one-byte font codes ended by 0 (the Japanese discs: half-width katakana, 0xDE / 0xDF the dakuten marks that sit over the
  letter before); the translated S2, S3 and PD discs carry the same table in every bank, but only the loaded one is read. *The copy:* X033 `x033_new_game`
  0x0607807C reads string 0x13A + c (literal 0x06078328) through X003 slot 31 for c = 0-59 and stores up to 14 bytes at the record's +0x00 (+0x0E = 0); the
  records are at 0x06033BE0 (176 bytes each), so the name is part of the save (the field save writes the record). *The readers:* message code 0x10 (leader),
  0x11 (character by the next code - 1), 0x12 (unit by text parameter 1; above 59 a monster's name 0x648 + id) copy 15 bytes of the record (`x003_expand`
  0x060398B4 `name[i] = rec[i]`, i 0-14, so 14 characters and the end byte), code 0x1C P1 P2 (`x003_name_cat` 0x06039854) the first P2 - 1 characters; the
  menus, status pages and shops print the record the same way. Code 26 ("three names", used where the party's names run together) takes 2 + 2 + 3
  characters of Julian, Medion and Synbios (TRV_X003_NAME_CAT_U20 / _U0; 2 + 1 + 2 in the original): a renamed hero shows the first letters of the new
  name there. *The name entry:* X032 export 1 (0x0608974C) offers characters 0, 20 and 7 at a new game: `x032_name_entry` (0x06089414) starts from the
  record's name (up to 12 bytes copied into ENTRY_OLD / ENTRY_NAME, a window of 86 x 32 pixels) and lets the player type 6 characters (ENTRY_NAME[13] <= 5);
  Done writes the typed name back to the record only when something was typed (ENTRY_NAME[14]), so a name given in the table survives an untouched Done.
  *Dialogue:* the ported banks (S1's 80, S2's 84) and S3's translated banks name the force only through those codes; the dialogue strings (ids from
  0x850) that spell one of the 60 names out are a handful ("the Julian army", "the Thousand Year War", "Arthur", "Pappets", "Unoma" in some lines, one
  "Synbios" in a bird scene of S1's text, `_ST02D7`: `python -I tools/text/rename_names.py literals`). *The limits that follow:* the record 14
  characters; the windows' width is the engine's own layout for the widest of the 60 names in the font (translation: 62 px, Murasame; the Japanese
  discs 69 px, six kana and marks), measured as the sum of the base font's glyph advances with the marks counted as 0; the font's glyphs 0x21-0xFF
  (every code a name can hold is one byte). The builder rewrites the bank with `x5lib.encode` (a new Huffman tree: the translated X5DREAM 39,320 bytes
  before and after) and lays it out tight only when the directory table's place needs it (`banks_build.rename_root`, as `room_lines_root`). Not covered:
  the monster-name entries (0x648 + m) of the enemy versions of Edmund, Marky, Produn and the White Dragon keep their own names (the randomizer renames
  them with the character, `cast.rename`; this item does not), and characters of the extended roster (ids 60 and up, a mod's) have no entry in the table.

- **New attack targeting, phase 1: ranges 4 and 5, `OPT_NEW_ATTACK_TARGETING`** (1 Dec 2026, branch new-attack-targeting; the user's 23 Nov Framework decision; plan Work/runs/agents/2026-12-01_natgt_plan.md). X012's reach diamonds (0x0607B97C: radius 0-3 of 1/5/13/29 squares {dx, dy, largest height difference}, entry 4 empty) gain radius 4 (41 squares) and 5 (61): the plain |dx|+|dy| diamonds, the "chequered" pattern of radius 1 and 2. Radius 3's 29 squares are the 25-square diamond plus the four (+-2,+-2) corners (the extra diagonal tiles), which the new radii do not copy. Height tolerances extend the original rule, 38 + 9 (R - Euclidean distance) rounded (reproduces R=2, 3 within 1 except radius 1's 18). Every reach goes through `DIAMOND(r)` / `DIAMOND_N(r)` (x012_collect 0x06071AEC, x012_best_attack_cell 0x0607277C, x012_mark_shape 0x0607233C, x012_weapon_reach_ring 0x06072984 which X013's counter and ranged flag use, the spell ring), so a weapon (item +5 high nibble 4 or 5, low 0..max) or a spell level's range byte reaches 4-5 for the cursor, the overlay, the counter and the AI at once; a radius above 5 has no squares (the original reads other data). With the switch the macros call `x012_dia_p` (HELPER 0x06071E2C) and `x012_dia_n` (0x06071E5C); radius 4's squares are the bytes of `x012_dia4_tab` (HELPER 0x06071E80, x012_collect's dead tail, host budget 832 of its 1,212-byte slot) and radius 5's of `x012_dia5_tab` (HELPER 0x06072640, x012_list_spell_targets' tail, host budget 520 of 836); the hybrid linker has no data sections, so the table is a function's inline bytes (as x012_ts_table). Cost: X012 packed 8,828 -> 8,408 bytes free; other modules unchanged; off, X012 identical. A min above max (0x15) is not a weapon: the off build marks the radius-max cells (its empty near diamond cuts nothing), the on build cuts them all. `emu/new_attack_targeting_test.py` (S3 battle-10 state, item +5 planted: a mod build's synthetic state): 16 ranges, cells marked equal the independently built pattern, ranges up to 3 equal the off build. State note: in the Beetle states X002's item getter (0x0602A1EC) returns rows at 0x060F6740, not 0x0602D54C: plant through the getter.
- **Weapon areas Cleave and Pierce, scene mode A, `OPT_ATTACK_AREA`** (3 Dec 2026, branch cleave-pierce; the user's round-82 answers NA1-NA8; plan Work/runs/agents/2026-12-02_cleave_plan.md). Data: a weapon's area is an item-row MODIFIER of kind 23 (one of the four {kind, value} pairs at row +14..+21; value 1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3). Row +4's top bits are NOT free: `x012_usable_items` 0x06077B30 reads `row[4] >> 5` as a spell item's tier; kind 22 is the extended specials'; `x002_recompute` 0x0602AB00 leaves an unknown kind alone and is the only reader of the pairs. X012 (HELPERs in the dead tail of 0x0607A284, X012's end region, which the shop/town overlays share but battle never loads): `x012_weapon_area(unit)` 0x0607A7D4 = the first worn item of weapon type 2-119 (the one `x012_weapon_range` reads) with a kind-23 pair; `x012_area_filter` 0x0607A870 and `x012_weapon_cells` 0x0607A97C; `x012_area_aims(area, dx, dy)` (always_inline): Cleave the four orthogonally adjacent cells, Pierce the cells on the four lines. `x012_mark_weapon_from` 0x06072010 (the player's export 13 and the AI's `x012_ai_attack_from`) drops the units off those lines from the list and the cells off them (both coordinates non-zero) from the overlay; the AI's attack cell (`x012_best_attack_cell` 0x0607277C) takes a weapon mark in `far` bit 0x100 from `x012_ai_move_to_attack`, `x012_ai_strategy_weapon2` and `x012_list_targets_for` and then only stands on a line from the target. The area list is export 18 (`x012_list_spell_targets` 0x06072438) with spell -1: unit = the aimed unit, level = the actor: the area's cells come from `x012_weapon_cells` (the aimed unit's (0, 0), then Cleave's two beside it across the line from the actor, or Pierce's one / two behind it, as {dx, dy, height limit} like the spell areas' table: the plus's 18, the second Pierce cell's 38) and go through the area spells' own loop and dedupe, over the occupancy of the actor's enemies (the collector's type-1 build: Charm / Confuse / Berserk as `x012_collect`), so an ally in the area is never listed; the aimed unit alone when it is not on a line the weapon may aim along. X007 `x007_command_targets` 0x06059704 kind 0 returns that list, which `x007_target_pick` already lights (mode 1 sprites) with the marker on the aimed unit; `x007_area_list` (always_inline, in `x007_battle` and `x007_skip` before `x013_combat`) works the list out again where the actor stands (the AI's plan only held the aimed unit) into the action's +6 / +8..; X014 is handed that count as for a spell (its cmd 11 counts it down; only a cast reads it). X013 `x013_action` calls `x013_area_hits` (HELPER 0x060805AC, the dead tail of x013_snapshot's slot, X013's compute-phase region) after `x013_attack` when the count is above 1: it plays each other unit as an area spell's target through `x013_area_one` (HELPER 0x06083BC4): `x013_next_target(i)` (commands 32, 10 t, 0 20, 11, 0 10), a plain `x013_attack_hit(0)` (ACT_CRIT, ACT_COUNTER and the attack special's word 0x06087EB4 zeroed and put back: critical, special and counter are the aimed unit's), command 33 and command 23 (0x8BE, damage) or the no-effect line (`x013_say_8D1`), `x013_unit_down`; each hit adds `x013_damage_exp` and `x013_damage_points`; the others' points are compressed once (`x013_e90_hundreds5`) and added to the aimed unit's, at most 5, the EXP held to 49. Known limits: a monster attacker killed by the aimed unit's counter credits the kill to the last unit `x013_results` visits (the last extra unit), not the aimed one; the free-look attack overlay (`x012_attack_overlay`) and counters by the defender's own reach (`x012_weapon_reach_ring`) are not filtered; SNOW_FREEZE's helper pins the same tail of x013_snapshot (0x060805AC), so the two options do not pack together. Sizes (Definitive layout, packed): X012 -952 bytes free (the radius-5 table moved to 0x06076CC8, its old tail now x012_list_spell_targets' own), X007 -116, X013 -360; the dev layer (retail-debug-mode) packs too. `emu/cleave_pierce_test.py` (S3 battle-10 state, the modifier and units' cells planted: SYNTHETIC, a mod build's state).

- **Weapon areas, scene mode B, `OPT_ATTACK_AREA` = 2** (3 Dec 2026, branch cleave-pierce-2; the owner's NA2 "B" and CP1-CP5). *How the game chains scenes:* it does not. One action is one `x013_combat` (X013 export 0: a command script at 0x060C8000) and one `x014_scene` (OVL88 slot 33); a counter-attack and a hit's follow-ups are commands inside that one script, and several defenders (an area spell) are cmds 10 / 11 switching the right-hand model inside it (mode A uses that). There is no second scene in the original, so mode B runs the whole scene part of `x007_battle` again: `x007_area_split` (before the first scene, X012 still resident) works the list out once and hands X013 the aimed unit alone (count 1, action +10 = -1); after each scene `X007_AREA_MORE` (unit left, the action's kind still 0, the actor's HP above 0) sets +8 to the next unit and +10 to -2 and jumps back to the label before `t0 = ACTION[4]` (the stages `sa` / `sb` and the pick are worked out for that unit's terrain; the fade out of one scene and in of the next is the scene's own; the map is not shown between them, nor `MAP_RETURN`, the sounds 0xF9 / 0xFE, flag 0x137 or UM_END: those come once after the last; UM_BEGIN only before the first). `h` / `h2` and the X011-X013 reload run every time, so X013 is back before the next `x013_combat`. Each scene reads the records fresh (X014 applied the one before), so the snapshot, the EXP check, friendship and the level-up are the ordinary ones per scene; the battle file's after-action hook 7 runs after each scene (a hook that ends the battle ends the chain). *X013:* a follow-up scene is `x013_attack` as always except `x013_counter_roll` returns at once with the flag clear (NA5) and `x013_action` makes no new lost-turn roll; EXP and weapon-skill points are cut by `x013_b_cap` (HELPER 0x060805AC, x013_snapshot's tail) to 49 and 5 over the chain: the action record's +12 carries the total (EXP low byte, points high; an action's +10 and +12 are list slots of a one-unit weapon action, which nothing reads). *The kill credit bug (A and B):* `x013_results` ended with `s3_unit_record(ACT_TARGET)[0x7A] += 1` for a monster attacker the counter killed, but its loop had left ACT_TARGET on the last unit of the list; it now uses the aimed unit (`*(ACT_F4C + 8)`; the original's single target gives the same). *Height rule (CP5):* the area's cells use the spell areas' table entries, 18 for a cell beside the aimed unit (the weapon diamonds' radius-1 entries are 18 too) and 38 for the second Pierce cell (radius 2, straight line: 38 in the weapon diamonds); the difference is taken from the aimed unit's cell, as an area spell takes it from its centre, not from the attacker's. *The miss lines* (battle text bank, e.g. S3 X5BTL304): 0x8CF "{unit} blocks!" and 0x8D0 "{unit} dodges!" (`x013_attack_script`: 0x8CF + `x014_miss_kind(target)`, kind 2 reads as 0: the characters listed at 0x0609AECA (24 ids) and the monster models listed at 0x0609AEFC (51 models) dodge, every other character or model blocks), 0x8D6 "{unit}'s attack misses!" (a far scene, 0x06087F50 == 96, naming the attacker), 0x8D1 "There is no effect on {unit}" (spells that fail; mode A's miss line for the units after the aimed one). *Data:* the items table has a column `area` (0 none, 1 Cleave, 2 Pierce 1x2, 3 Pierce 1x3; tools/data/items.py `AreaField`), stored as the kind-23 modifier.
- **Weapon areas, scene mode A as the owner's CP7 flow, `OPT_ATTACK_AREA` = 1** (3 Dec 2026, branch cleave-pierce-4; round 84 CP4 B, CP6 A, CP7). *The flow:* the combat scene shows the aimed unit alone (the main command script at 0x060C8000 has no cmd 10 / 11 / 32 for the others, and `x013_action` hands X014 a target count of 1 for a kind-0 action: `*0x060884C8`); on the battle map each other unit gets a notice, unless the aimed unit countered. *X013* (compute phase, at the place of mode A's old call in `x013_action`): `x013_area_hits` (HELPER 0x060805AC) returns at once when the counter roll succeeded and the aimed unit still stands in the snapshot (`ACT_COUNTER && SNAP_HP > 0`, the condition `x013_attack` itself counters on: no effect, no EXP, no hit list entry); else it points SCRIPT_PTR (0x06087E74) at the action record +0x20 and runs `x013_area_one` (HELPER 0x06083BC4) for each other unit: `x013_next_target(i)` ({32} {10 unit} {0 20} {11} {0 10}, as for an area spell's targets), the units with record +0x45 bit 1 skipped, then the critical (0x06087EA0), the attacker's special word (0x06087EB4, EA5) and the counter flag zeroed around one plain `x013_attack_hit(0)` (the hit roll, `x013_damage`: no critical, no special, no counter; the snapshot HP; the unit joins the hit list), a miss writes {98}, a hit {99 damage}, then `x013_unit_down` (its {36 unit}{31 message} when the snapshot HP is 0: 0x8C5 / 0x8BD / 0x8C4; `x013_ko`'s drop lines), `x013_damage_exp` and `x013_damage_points`; the points are compressed once and added to the aimed unit's (5 at most), the EXP held to 49 (as NA6). SCRIPT_PTR is put back, so the scene's script is exactly the aimed unit's. The side script ends at the -1 words X007's `x007_area_list` fills the action's words 16-67 with (0x0605DC20-0x0605DC87) for every weapon action; a spell's target list can reach into that range but a weapon's holds three units at most and nothing reads it for another action; the longest side script is 2 x 19 words. After `x013_results` (which reads the records as they were: "alive before") `x013_area_apply` (HELPER 0x060818C0, after x013_snow_tex in x013_equip_bonus's dead tail) takes each {99 damage} off the unit's HP with X002 export 55 (kept in 0..max): X014 changes no HP for a unit the scene does not show (the damage commands 23 / 27 are what apply HP), so this is what lets the battle file's hook 7, the victory tests and the units-down list see the other units as down as a scene would have left them. *X012* `x012_area_notes(sub, p)` (HELPER 0x0607AB00, 404 bytes; export 18 `x012_list_spell_targets` with spell -2 reaches it: the unit the attacker, `out` the side script) is called by X007 at `after:` (after MAP_RETURN, before `x007_debug_kills` and the actor's turn end `x013_export4`) for a kind-0 action with more than one unit; X012 is resident there. It walks the side script and shows each notice: for a hit the sentence with the unit's name (message code 0x12, the first kind-1 argument), the damage (0x16, kind 5) and the attacker's name (0x12, the second kind-1 argument), through `x003_say(address, 0xA0, 0x98, 1)` as the poison lines of `x013_poison_tick` are shown (the same window place, the wait flag, the {0006} wait of up to 60 frames or a button before it closes); for {98} 0x8CF / 0x8D0 (`x014_miss_kind(unit)`, battle file export 80, 2 as 0: CP4 B); {36} / {38} / {31} are the unit-down and drop lines' arguments and message. The kind word is the attacker's weapon area from `x012_weapon_area` (1 Cleave, 2 and 3 Pierce). The code lives in X012 because X007 has little room in the relinked layouts (S1 / S2 / all-in-one: about 460 bytes spare of its 30,000) and X013 has no dead tail for it; hook 7's time (right after the scene) is why the HP is taken in X013, where nothing needs X012. *Words:* the owner's "{extra target name} took x {cleave/pierce} damage from {attacker}!" is the wording key game.area.took with game.area.cleave / game.area.pierce (tools/builder/area_text.py, `gen_area_text.py` -> decomp/include/area_text.h, written fresh by banks_build): plain ASCII bytes and the message codes (0x12 a unit, 0x16 a number, 6 the wait, 0 the end) as word stores into a buffer on `x012_area_notes`'s stack, widened to u16. *X003* `x003_open` takes a message given as an address (`(u32)msg >= 0x06000000`): it sets the open flag 0x0603B6D8 to 1 and the stream pointer 0x0603B6E0 to it, and `x003_code` (X003_RAW_TEXT, now also on with this mode) reads u16 codes from such a pointer as it does for an appended item's text; `x003_msg_size` (export 30, the arguments kept) measures it: the sentence is broken into two lines (code 3 for the space before the last word ahead of {attacker}, ART_BREAK_*) when it is wider than 300 pixels (the message window keeps 304 on screen; "Dantares took 99 Pierce damage from Synbios!" is 298 in S3's English font, "Skeleton Warrior took 123 Pierce damage from Dantares!" 362). PC: X003 takes no address there; the notice falls back to the game's 0x8BE line (SF3PC to choose its words). *Not measured:* no scene was run with a weapon of this kind (no image played); a notice is not shown when the scene's hook 7 ends the battle (the battle goes to `done` without the map); the other units' EXP and gold are in the scene's EXP lines (their death shows after them). Sizes (C bytes added to the packed modules; plain packed layout free bytes): X012 +424 (free 7,456 -> 7,020), X013 +556 over NEW_ATTACK_TARGETING alone (2,744 -> 2,132 free), X007 +200 (4,236 -> 4,032), X003 +72 (3,344 -> 3,264); mode B unchanged (X007 3,932, X013 2,572).
- **Weapon areas, scene mode A: the map's EXP line and level-up window (CP8 B)** (3 Dec 2026, cl6). The owner's "B)": the scene's EXP line counts the aimed unit alone; after the last notice the map shows the other units' EXP and gold, and the level-up window when the attacker levels there. *X013:* `x013_area_hits` writes the side script's head {97, EXP, gold} at the action +0x20 (the notices start at +0x26): EXP = the others' `x013_damage_exp` sum (held to 49, times the attacker's support-4 bonus as `x013_results` does the scene's), taken out of `ACT_EXP` (the scene's keeps the aimed unit's); `x013_results` adds a monster down's gold (record +0x48 x support-5 bonus) to the head's word (+0x24, `gp`) instead of 0x06087E8C for every target after the first of a kind-0 action with a head (28 bytes inside its slot: 536 of 552; the 0x7FF4 cap is the head's own); the weapon skill points stay summed in the scene (5 at most). `x013_area_apply` skips the head. *X012:* `x012_area_notes` (HELPER 0x0607AB00) reads the head and, after the last notice, calls `x012_area_exp` (HELPER 0x0607AB40): one window (`x012_area_lines`, HELPER 0x0607AB20: X003 exports 3 / 18 / 29 / 5, the way Battle Skip's `bsk_show` makes its) with the scene's own lines 0x91D (gold) and 0x91C (EXP), until a button or 60 frames; gold added to GS +12 (999,999 at most), EXP to the attacker's record +0x95. The game has no map-side EXP or level-up window: the scene's are X014's; these use the same message ids in X003's window. Above 99 EXP it does what Battle Skip's `bsk_x031` does (fade out 10 frames, task off, callbacks reset, `x002_scene_files(2)`, file 0x1DD read to 0x0604C800, X031 export 0 `x031_exp_check(unit)`), keeps the result block (level, spell index, five gains) and the force-member flag in the script's first eight words and returns 1; `X007_AREA_SHOW` then calls `x007_map_return` (10-frame fade in) and export 18 with spell -3 = `x012_area_levelup` (HELPER 0x0607AB60): one window of 0x91F (unit, level), 0x920 / 0x921 (a spell learnt), 0x924-0x928 (gains) as `x014_levelup` lists them. PC: lines and EXP / gold only (no X031 there; the level comes with the unit's next EXP). Not measured on a real image: the window place and the fades. Sizes (plain packed, free before -> after): X012 7,020 -> 5,900 (+1,120: the lines 340, exp 388, level-up 252 bytes, notes 452 against 404), X013 2,132 -> 2,028, X007 4,032 -> 4,008, X003 unchanged; mode B and off byte-identical to the cl4 head. `emu/cleave_pierce_test.py exp map`.
- **Weapon areas, scene mode A: CP9 / CP10, no EXP from the other units, the map's windows close as Battle Skip's** (4 Dec 2026, cl7; replaces the EXP and level-up part of CP8 B above). The owner's CP9: the other units' hits earn no EXP and no weapon skill points, only the aimed unit's (in the scene as the game does); gold from a monster they defeat stays. CP10 "A)": the map's windows close after the scene's Message Speed wait, a button sooner. *X013:* `x013_area_hits` (HELPER 0x060805AC) saves `ACT_EXP`, `ACT_E90` (points) and `ACT_EA2` (the miss flag) before the loop and puts them back, so the scene keeps exactly the aimed unit's (the other units' EA2 no longer leaks into the aimed unit's points); `x013_area_one` no longer calls `x013_damage_exp` / `x013_damage_points`; the head is two words {97, gold} at the action +0x20 (the notices start at +0x24), `x013_results` adds the others' kills' gold at +0x22; `x013_area_apply` skips one word for 97. *X012:* `x012_area_lines` (HELPER 0x0607AB20) shows every window now (the notice through the codes' address `adr`, the miss and unit-down lines, the gold line): each line's height from `x003_msg_size` (a notice broken in two is 32 high), 10 frames, then until a button or the Message Speed wait ({45, 30, 20, 10} frames for GS +0xFC 0..3, X014's table at 0x06099E74; 4 = Instant counts as Fastest; X014 itself is not loaded on the map, so the values are in this code). `x012_area_gold` (HELPER 0x0607AB40) shows 0x91D and adds the gold to GS +12 (999,999 at most); `x012_area_exp`, `x012_area_levelup` (0x0607AB60), export 18 spell -3 and the X031 read are gone. The notice's codes now end with 30 (the window is left to its owner, closed by `x012_area_lines`) instead of 6 (a 60-frame wait of its own): `gen_area_text.py`, `area_text.h`. *X007:* `X007_AREA_SHOW` is the plain call again (no `MAP_RETURN`, no second call); the new `X007_AREA_GOLD` adds the head's gold to the force's where the battle file's hook 7 ends the battle before the map (`if (res)` in `x007_battle`), no window. PC: the lines as before (x003_say), the gold added, no wait change. Sizes (plain packed, --pack-keep, free before -> after): X012 5,900 -> 6,328, X013 2,028 -> 2,148, X007 4,008 -> 3,968, X003 3,264 unchanged; off and mode B byte-identical to the cl6 head. Not measured on a real image: the windows' look and the code-30 end (X003 `x003_task` leaves the window to the next close-all; here `AA_WIN_CLOSE`); `X007_AREA_GOLD` is compiled only (x007_battle cannot run in sh2emu). `emu/cleave_pierce_test.py notes12 exp map` (SYNTHETIC).

## Restored Friendships, phase 1 (code, 2 Dec 2026, branch restored-friendships)

- **No room for new support types in place.** X013's 15 value pointers (0x06087330, types 0-14) are followed at once by the pair rates (0x0608736C); the 8 five-byte value rows (0x060872F0-0x0608732F, 8 bytes each) are all used. `x013_support_bonus` (0x060863E4) and `x013_pair_support` (0x06086524) index the pointer table with the type, so a type 15 would read the first pair rates as a pointer. `RESTORED_FRIENDSHIPS` makes both call `x013_support_value(type, level)`: types 0-14 as before, types 15-24 from `rf_levels` (`decomp/include/restored_friends.h`, four signed bytes packed in a word, made from `data/restored_friendships/types.csv`; comparisons, since the hybrid linker has no data sections). A shift by a variable is a libgcc call on SH-2 (`__lshrsi3_r0`, not linked): the value is shifted a byte at a time.
- **Types**: 15 HP regeneration, 16 MP regeneration (`x013_hp_regain` 0x060815F8 / `x013_mp_regain` 0x06081658 add the bonus to the record's rate and the cap by what is missing stays; `x013_hp_regen_due` 0x060812E8 and `x013_mp_regen_due` 0x06081320 also pass for it, so a unit with rate 0 still regenerates), 17-22 resistance to fire, ice, spark, wind, light, dark (element index 1-6 of the record's +0x8D row: type 16 + element), 23 fire + spark + light (odd element index), 24 ice + wind + dark (even): added to the resistance in the `RESISTED` macro (`x013_power_0/1/2`, 0x06081B50 / 0x06081C20 / 0x06081CB4) and in the fixed-element special damage (`x013_special_damage` 0x060829F0), before the -100..100 clamp. The bonus follows `x013_support_bonus`: party side only, the best adjacent partner's level (1 cell, 2 at level 4). Earth (index 0) and row 7 take none. Not added: the status page's resistance numbers (read from the record), the AI's own damage guesses (X012 reads the record's resistances).
- **EXP and Gold already work** (types 4 and 5: `x013_results` 0x0608067C, 5/7/10/15 % at levels 1-4 to the attacker, EXP x (100 + bonus) %, a defeated monster's gold likewise); no character gives them, so Restored Friendships only needs to give them in the data.
- **Per-character types** are X013's table 0x06087278 (2 signed bytes per id 0-59, 120 bytes). The restored columns (`data/restored_friendships/characters.csv`) fill their slot over the original's; the merged bytes are written back by DATA_AT. The originals are disc data: `tools/builder/restored_friends.py` reads them from the player's S3 X013 at build time (`restored_types_gen.h`, git-ignored). The engine table is S3's for every scenario's characters (the PD's differing rows, e.g. Jane's type 3, are not followed).
- **Friendship tab words**: X017 `case 4` shows message 0x18A + the first type (14-18 for the five pairs of types); a type of 15 or more reads other texts (phase 2). Case 2 draws the "+value" only for types 1, 7, 12. The battle-map marker: `x013_band_6_13` (0x06086470) gives a type above 13 band 0, no balloon (OPT_COLOURED_FRIENDSHIPS makes it band 2).
- **Guard (type 13), phase 2** (2 Dec 2026, branch restored-friendships-2): X013 does not choose the defender; the action's first target (word 4 of the action at 0x0605DC00) is read by X007 *before* X013 runs: `x007_battle` 0x0605A1D0, after `x007_targets_last`: `t0 = ACTION[4]`, the terrain of `t0` (`x007_unit_terrain`, OVL88 export 77), `x007_scene_preload(sub, t0)` (models), the fade, `x013_combat(sub, ACTION)` (X013 export 0, which reads the target from the same word) and X014 export 33 `(sub, t0, ...)`. So Guard is in X007 (`decomp/include/rf_guard.h`, always-inline: `rf_guard_pick` between `t0 = ACTION[4]` and the terrain reads, for `ACTION[0] == 0` only): a hostile attacker (record side +0x97 not 0) on a party character (side 0, id <= 59); each living side-0 character j in the target's group (+0x98) is asked through X013 export 6 (0x06080048: level and {type, value} pairs); a giver of type 13 within `x013_in_reach`'s distance (1, 2 at level 4; heights within 64) counts, the best level wins; the chance is that pair's value of type 13 (the original row, 15/17/20/25), a draw `s1st_137BC(100) < value`; on success the two records' +0x7C/+0x7D/+0x7E are exchanged, `ACTION[4]` is the friend and `t0` too (X013's attack, counter, EXP, the scene's models and terrain all follow). The two units' map objects (X005's +12 x, +16 height, +20 z) are exchanged after `s1st_fade_wait()` (the screen is dark), `rf_guard_sprites`. No message line, no animation; a friend that is asleep or paralysed still guards (plainest forms, open questions in the handover).
- **Friendship tab, phase 2**: `x017_page_friends` case 4 (0x0608BED8): when `sp[0]` or `sp[2]` (X013 export 6's pairs) is 15 or more, `x017_rf_words` draws a line for each such type: "+" (S_PLUS) at x 0, the value (x003_number, 2 digits) at x 4 and the name (types.csv, 1-16 ASCII characters; `x003_string` export 16 over a 16-byte stack buffer filled by `rf_name`, stores of the name's words, no table) at x 24, 13 down for the second; the pair's original words are not drawn. Case 2's value column (rows 85 / 98 / 124, labelled by the tab's art) is unchanged. The text lines' x and y are unmeasured on a screen (the test checks the calls, not the picture).
- **PD Standalone's own table**: the recipe read S3's X013 for every build; for `definitive-pd` it now reads the build's own X013 (`Work/pdstand/base/X013.BIN`: the PD's rows in S3's places; only id 59 differs from S3's on the developer's discs), so the restored columns replace the PD's originals and the other characters keep the PD's rows.
- **Guard as two HELPERs (RESTORED_FRIENDSHIPS phase 3, 2 Dec 2026)**: inlined into `x007_battle` the Guard made its C 488 bytes bigger (3,312 -> 3,800) and fitcheck S2 with retail-debug-mode was over by 30 bytes in X007. `x007_rf_guard(sub, t)` (0x060581D0, 384 bytes of C, slot 432) and `x007_rf_guard_sprites(a, b)` (0x06058380, 96 bytes) are now HELPERs in the dead tail of `x007_player_turn`'s slot (its C ends at 0x06058020 of its 0x06058528 slot; `x007_cb_make`'s HELPER 0x06058440 stays above); `x007_battle` pays two calls: 3,372 bytes (+60) in the plain build, 3,508 with the Definitive preset's switches. The code is `rf_guard.h`'s, unchanged. Test pitfall: under PyPy an unclosed `open(...).write()` is not flushed before gcc reads the file (the guard case's empty wrapper -> `KeyError: 'test_pick'`); the test files are written in `with` blocks.

### Boot reads of the all-in-one (2 Dec 2026, load-layout)

The boot window of the loadbase study (`Work/tmp/loadbase/win/m_s3.reads.md`, original `o_s3.reads.md`): the all-in-one reads the same 31 files as the original disc in the same order, plus four: `_BANKL.BIN` (8 sectors, the layer), `_PAD08.BIN` (= `_BANK0.BIN`, the S3 bank file: 3 sectors then 8, read twice) and `_SPBK.BIN` (2), between X001 and X032, 80-88 ms of seek and a 3-frame gap each (about 25 V-blanks); they are `bank_boot` / `bank_load_block` loads of banks.c, not file placement, so only a layer change removes them (not done: engine change). The module set the report calls "read twice" is the original's own too: the boot's modules (X002, X003, X005, X006, X033, X001, X032, X039, X4SF3WK), then the scene loader's (X008, X013, X017, X021, X022, X009) for X1OPMOV, then after the opening film the next scene's again (X003 ... X4SF3WK); the original has all three runs at 111k, ours at 77k. The long seeks of the boot are PVD (FAD 166), root directory, 1ST.BIN, PVD, directory, NOWLOAD.SPR: 265-277 ms in ours (directory at FAD 77,753 behind the modules, 1ST.BIN at 76,793) against 342-362 ms in the original (1ST.BIN at 111,196, the directory at 170): the root directory placed at its old place would still seek to 1ST.BIN, so nothing is gained there. The root directory is read only at boot (2 reads at FAD 77,753 in every recorded run since the bank directory is baked into `_BANKn`). The opening file `_FOPEN2.CPK` (182 sectors read against F33OP's 13) is content.

## Replacing an original save when the memory is full (2 Dec 2026, branch unified-save-replace, US3 B)

- The refusal comes in two places: `x032_fm_setup` (mode 1, command 0, `x032_dev_problem(0, 0) == 9`: neither device has room, message 4) and `x032_fm_dev_pick` (the chosen device's `x032_dev_problem(d, 1) == 3`, message 7 or, for a new file, 8). With OPT_SAVE_UNIFIED setup lets the device menu follow when an original is replaceable, and the pick makes the offer.
- Status record (`x032_stat`, the BIOS's BupStat, 6 words): +4 total blocks, +16 free blocks, +20 the count of files of the asked size that fit (the game's room test). Directory entry (BupDir, 36 bytes): +24 date, +28 data size, +32 blocks (u16). The offer needs free (+16) + the original's blocks (+32) >= SU_BLOCKS (326); layout taken from the BIOS's documented structs and checked by the us4_ real-play cases with an extra file (86/100 blocks).
- `x032_list(0)` lists SF3DEF and SFORCE3 files, newest first (ORDER, ended by an empty record); a record's name is at +0, device at +27 (0 after the sort), leader's name +12, play time +36. The offer takes the SFORCE3<1-3> record on device 0 whose name equals the system bytes' (the file this game was loaded from: `x032_load` keeps it, slot byte 99), else the newest. The listing reads files into the save buffer, which is fine before `x032_fm_do` saves the game into it.
- (3 Dec 2026, US5 B / US6 B, branch unified-save-replace-2) The offer is the game's own file list: `x032_replace_ask` opens the two list windows (51, 92, 82 x 0x88 rows; 0xCF, 92, 0xCA x 0x88 details and faces) as `x032_file_menu` does, sets FILES[2] (count), FILES[3..5], FM_LIST (a stack array of the candidates' records from `x032_replace_find`), FM_STATE 1, FM_INPUT 1, FM_FORCE -1, runs the same input loop (`x032_fm_arrows`, `x032_fm_rows`, `x032_fm_detail`, `x032_fm_members`, `x032_fm_input`) and restores those variables on the way out. A help window (centre 0xA0, 0xCA, 32 high, as the file menu's help line but two lines) is sized to its widest line by `x032_str_px` (each glyph's first halfword in the font at *0x00200000), so any wording fits; the third line is a label window at the delete question's place (0xA0, 0xB6) and the question `x032_answer0` below it. The old fixed 296-pixel window and its 34-character cap were an assumption: the owner's longest line (36 characters) is 238 pixels in the engine's font (S3's X5DREAM base font, measured with tools/text/rename_names.py widths; S1's and the port's banks equal).
- **Built (2 Dec 2026, phase 2, branch battle-skip; checks queued, `Work/runs/agents/2026-12-02_battleskip2_handover.md`).** The host phase 1 recommended: `decomp/s3/bskip.c` (2,293 bytes of the 4,096 it is given) linked at 0x06080000 = X013's place by `tools/decomp/bskip_build.py`, on the disc as `_BSKIP.BIN` at file id 1207 in every directory (a builder step as `_BPREP.BIN`'s: banks_build.py `bskip_file`, recipes.py `build_bskip`; X007 is built with `-DBSKIP_FILE=id`). `x007_battle` (0x0605A1D0) with the row On: after `*(q + 0x80) = ...` it calls the inlined `x007_skip(u, sub, t0)` in place of the scene: the other actions' set-up (`x007_partners_unmark`, `x011_export20(0)`, `x012_range_clear`, `x006_export6(0)`), `x013_combat(sub, ACTION)` (script at 0x060C8000), then `s1st_load_at(BSKIP_FILE, 0x06080000, 0, 0x1000)` (the overlay over X013's code, which is done), `BSKIP_ENTRY(&S, mode, sub, t0)` (the walker `bsk_run`, `bsk_show`), then X013 back (`s1st_queue_load(0x1CF, 0x06080000)` + `s1st_load_wait`) and `SCENE_HOOK(7)`. X013 is read back right after the overlay, not while the first window is read as phase 1 suggested: the overlay's own code is what waits for the button and sits in the place the read would overwrite. When X031 was needed (a level-up or a weapon skill rise: fade out for BSKIP_FADE_FRAMES, `s1st_task_off`, file 0x1DD to 0x0604C800) the overlay returns before its windows with `S.x031` set: the host reads X013 back, calls `x007_map_return(u, fade)` (X013 is resident there, as after a scene) and reads the overlay again for the windows (mode 1). The lines live in a `BskipLines` (396 bytes) on `x007_battle`'s stack (the overlay has no state of its own). `x007_battle` grows 216 bytes (3,312 to 3,528, slot 3,660); nothing else of X007 changes; with the row's switch off the module is byte-identical (fitcheck --ident). The three open answers are one define each in `decomp/include/battle_skip.h`: BSKIP_LINES_SCENE (SK1), BSKIP_WAIT_FRAMES (SK2: 0 a button, n frames at most), BSKIP_FADE_FRAMES (SK3).
- **Overlay calls.** 1ST by FN1ST (frame_wait 0x060111C0, load_wait 0x060120D8, queue_load 0x060124BC, fade_black 0x0601423C, fade_white 0x06014284, fade_wait 0x06014090, task_off 0x060150CC, callbacks_reset 0x06010BA8; the builder checks them against the image's relinked 1ST pins), X002 and X003 by their export tables, battle file slot 73 (0x06088000 + 12 * 73), X031's two exports at 0x0604C800 / 0x0604C80C. `x007_map_return` is deliberately not called from the overlay (a module's inner function may move in a relinked layout; the host is in the same file).
- **Phase 3 (2 Dec 2026): the first action's records, the X031 hang.** (1) The records that differed with the skip on (HP -9, EXP +1, weapon skill points +1, status byte) were X013 rolling at another frame (above), not the skip's walker: with the random seed (`lockstep.RNG_SEED` 0x060FFF3C) rewritten with one value after every frame in both runs, the same real Scenario 3 state (first action: unit 7 hits monster 136) gives every record byte, the game state and the gold equal; the one remaining byte, record index 123 +0xA9 = flag byte 0x39 (0x06030FD9), is the harness's own poke of the Battle Skip row (it sits inside the records' range). The same holds for a kill (SYNTHETIC: every monster's HP 1: target 136 defeated in both, gold 6212 to 6492 in both) and for a level-up (SYNTHETIC: EXP 99: the rolled stat gains equal too with the seed frozen; without it +0x16 / +0x87 differ by one point, the rolls). (2) A level-up or weapon skill rise hung the map return: after `x007_map_return` called `x006_export0`, X006's set-up (`x006_map_init`, which reads the map file at 0x00290000 in place) found the file already worked on. The scene's own return reloads it first (`x002_scene_files(2)`, export 1 of X002); `bsk_x031` now does the same before it reads X031 (11 bytes: overlay 2,301 of 4,096). Test screenshots of the emulator (`Run.shot`) are black: the checks use memory (windows at 0x0603BEC0, records), not pictures.

- **X006 window tables, readers outside x006.c (2 Dec 2026).** The places (10 bytes) and models (20 bytes) of the block window sit at 0x0604AD00 / 0x0604AF80 on the Saturn but at PC_SZ_X006_PLACES / _MODELS on PC (wide ids phase 4); the only valid way to find them is X006's pointers 0x06048960 / 0x060489B8, and the count is X006_N. 13 scene functions read the fixed addresses (listed in the x6ptr handover) and now use X006_WIN_PLACES / X006_WIN_MODELS (pc_sizes.h). Other hits of 0x06048D00-0x0604B7FF in the decomp are module bases (X014 effect section, X048, X049, the endings) or effect code, not table readers.
**Unit records and the wide ids' planes (2 Dec 2026, wide-ids-fixes).** `x002_copy(a, b, n, dir)` copies b to a when dir is 0 (a load) and a to b when dir is not 0; the C helpers `pc_spell_unit_copy` / `pc_cls_unit_copy` take (src, dst).
The carry-over's three copies through MON_REC(0x80) had them the other way round until this fix. The scratch record (unit 127 at 0x06030EF0) is 0x70 bytes into the grid cell 122 of the 0xB0 records, so the planes give it
the element 127 (no record has that index). `pc_save_in(buf)` restores all 60 characters' elements, so an import that copies only a range must use `WIDE_CHARS_IN` (wide_units.h).
### S1 targeting vs S3 targeting (2 Dec 2026, branch s1-targeting; scratch Work/tmp/targeting; Work/runs/agents/2026-12-02_targeting_handover.md)
- **What the cursor starts on.** `x007_target_pick` (S3 0x06058804; the player's, mode 0) puts the cursor on `cand[0]`, the first of the list `x007_command_range` (0x06059614) fills from X012: weapon export 13 (S1 0x06071F24), spell 14, item 15, adjacent 16 (S1's export slots are one higher). Nothing in X007 sorts, weighs HP, distance or threat: the AI's own pick is elsewhere (X012 scoring) and the player's cursor only steps through the list (pad up/left back, down/right on, wrapping). The list is `x012_collect` (S3 0x06071AEC, S1 0x06071AC8): the squares of the far diamond (0x0607B97C; radius 1/5/13/29 squares, byte-identical in S1 and S3) in table order, which is row by row from the smallest map y, west to east, not by distance and not turned with the camera; each occupant at its first square, duplicates dropped, the caster last. Same function (same squares, same side rules, same dedupe) in S1, S2, S3 and the PD.
- **The one difference: heals.** S3 `x012_spell_mark` (0x06072100) calls `x012_hurt_first` (0x06072EA0) when the spell's row byte 1 is 2 and the list has more than one unit: the wounded (HP +0x82 below max +0x10) first, lowest HP first (selection sort, `x012_sort` ascending), then the unwounded in the collector's order. Spells with byte 1 = 2 (S3): Heal 0x11, Aura 0x12, *Heal 0x16, *Restore 0x17, *Meat 0x2B, Blood Cane 0x33, Blessing 0x46; healing items go through export 15 into the same function. S2's and the PD's X012 are identical to S3's in these functions (moddiff: collect, spell_mark, hurt_first, sort, dedupe, adjacent all identical); S1's X012 has no `x012_hurt_first` (S3's function is "only in A"): its `x012_spell_mark` (S1 0x060720D4) is the reach lookups and one `x012_collect` call.
- **Not different:** attacks (`x012_mark_weapon_range` -> collect type 1), attack and support spells of byte 1 other than 2, items' non-heal spells, the area lists (`x012_list_spell_targets`: the same area table logic), kinds 4/96/adjacent. Format only: S1's command words carry a slot (`cmd[1]`) where S3's carry the item id (`cmd[2]`); S3 clamps a spell area above 4 to 1 for the ground marker; S1's item range sets item 0xE6's reach word to 4. AI cursor hop: `x007_target_pick` mode 1 waits 5 frames in S1, 10 in S3 (the AI's target hop shown to the player; S3's own OPT_FAST_AUTO_CURSOR changes it).
- **Built:** `MENU_SMART_TARGET` (the options row on page 1, flag byte 0x3A bits 0-1, field 0 = default) now means this: On (default, CFG_DEF_SMART_TARGET 1) = S3 targeting = the original `x012_hurt_first` call; Off = S1 targeting, the call skipped (`CFG_F_GET(CFG_F_SMART_TARGET, ...)` in `x012_spell_mark`, `#if CFG_HAS_SMART`). +16 bytes of X012 with the switch; the switch off, the module is the original's. The smart-target branch's weakest-first rule is not used.
- **Test:** emu/s1_targeting_test.py, real state GS-9203_V1.001 b10.state5 (S3 battle 10: force 7 HP 25/40, 31 HP 9/37, 69 HP 16/30, 70 HP 36/36): Heal level 3 from each of the four: row default/On = the original's list byte for byte, Off = the unsorted collector order worked out from the records and the diamond table. Real HP: caster 31's list is [31, 69, 7, 70] with S3 targeting (itself, the most hurt) and [7, 70, 69, 31] with S1's (north-west first); casters 7 and 70 give the same order in both. SYNTHETIC HP sets (poked) also differ.
- **Phase 4 (2 Dec 2026, branch battle-skip-4): the action's lines in one scrolling three-line window (SK1: "A for now, but try one scrolling window of 3 lines").** Build choice `BSKIP_ONE_WINDOW` (battle_skip.h, default 0 = today's windows; the builder passes -DBSKIP_ONE_WINDOW=1 when the environment variable BSKIP_ONE_WINDOW is 1, bskip_build.py). The game's own scroll is the cutscene message window (S3 x1lecha f_06062954, window centre (160, 172) 236 wide, up to four rows): the first row removed with X003 export 8 (0x06036860: rect 0,0,0xFA,0x10), 5 frames, the rest moved up with export 9 (0x0603686C: rect 0,0x10,0xFA,rows x 16, dy -16), 2 frames, the new line drawn at the last row (export 18). `bsk_show3` does the same with a window of min(lines, 3) rows: lines 1-3 are drawn with a 10-frame pause each and no button; every later line waits for a button first (scroll), and the last waits for the button that closes. The level-up window stays as before. Overlay 2,649 of 4,096 bytes (today's form 2,301); the host (X007) is unchanged.
- **Phase 5 (3 Dec 2026, branch battle-skip-5): SK2 and SK3 answered (round 82).** SK2 "B)": every line waits the scene's own Message Speed wait and a button pressed sooner closes the window; the window closes by itself. The scene's wait is `x014_message`'s last statement: `x014_wait_skip(MEMS8(0x06099E74 + (GS[0xFC] & 3)))` (Instant, +0xFC 4 with INSTANT_TEXT, takes entry 3), `x014_wait_skip` being n frames cut short by a held button (PAD_HELD & 0xF788); the table on the S3 disc is {45, 30, 20, 10} frames (Message Speed 0-3). The overlay holds that table (`kWait`) and `bsk_hold(n)`: n frames, cut short by a button PRESSED (PAD_EDGE & 0x0F00, as before: a button still held from the confirm would close the window at once). Form 0 (windows up to nine lines): one window waits `BSKIP_WAIT_PER_LINE` (1) times its lines (the scene waits once after each line, so the total is the scene's); form 1 (`bsk_show3`): each line waits its own wait before the next scrolls in, the last before the window closes; the old "a button to scroll / to close" waits are gone. SK3: no fade for a level-up or a weapon skill rise, their lines in the action's own list (the same window(s); the second window and `BSKIP_LV` are gone). X031 is not read over the map any more: `bsk_x031` queues file 0x1DD to X013's place behind the overlay (0x06081000, `BSKIP_X031_SCRATCH`), frames pass while it loads (the map is untouched), then with the interrupts masked (SR I = 15, `SF3_SR_SET`) the 0x5C50 bytes (the file's 23,596 and the result blocks to 0x06052450) at 0x0604C800 and the scratch are EXCHANGED word by word (`bsk_swap`): X031 now sits at its link address, the map's data waits in the scratch; the walker's `x031_exp_check` / `x031_skill` calls run (no frame wait inside them: X031's exports only call X002 and `s1st_random`), and the exchange is undone and the mask restored (`bsk_x031_end`) at the end of `bsk_run`, before the windows: no frame ever passes with X031 at its address, so the map's tasks, `x006` tables and the VDP1 lists never see it. The map is not torn down: `bsk_x031`'s old fade, `s1st_task_off`, `s1st_callbacks_reset`, `x002_scene_files(2)` and the host's `x007_map_return` + second overlay read are removed (`x007_map_return` is the original's again: fcd85800's `|| CFG_HAS_SKIP` is undone). Room: X013 is 32,364 bytes + variables (0x06080000-0x06087F54); it is done during the skip and read again afterwards (0x1CF, as before), so 0x06081000-0x06087000 (assuming the loader writes whole sectors: 12 x 2,048 = 24,576 bytes, to 0x06087000) is free scratch EXCEPT what X013 keeps there that is not in its file: the only writable variables of X013 below 0x06087E6C are DROP_N (0x06086A10, an s16; the word at 0x06086A0C is the constant snapshot pointer 0x060B2000 and is in the file); the other variables (0x06087260-0x06087268 and 0x06087E70-0x06087F50) are above the scratch and untouched (searched: every VAR8/VAR16S/VAR32/MEM32/MEM16 address of x013.c and every raw store to 0x0608[1-6]xxxx in decomp/s3). The two words at 0x06086A0C / 0x06086A10 are saved in `BskipLines.v` and written back by the host after X013 is read again. Not proven by me: that no interrupt handler or the slave SH-2 reads 0x0604C800-0x06052450 (the mask covers the master's interrupts only); the level-up test with the call trace (bs5_ jobs) shows the exports ran and no fade or map return was called. Overlay: see ENGINEERING_LOG.
- **Phase 5b (3 Dec 2026, branch battle-skip-5b): the X031 exchange waits for the slave SH-2 (SK3 stays without a fade).** What the range 0x0604C800-0x06052450 holds on a battle map (S3 engine, every scenario build): X006's tables, set by `x006_blocks_init` (0x06047448): the 64 block models at 0x0604AF80 (SGL PDATA, 20 bytes) point at `BLOCK_POINTS` (0x0604B480 + 300 a block, to 0x0604FF80: the range holds the points of blocks 16-63), the shared polygons (0x0604FF80, 16 x 20) and `CELL_ATTRS` (0x060500C0 + 192 a block, to 0x060530C0: the range holds the attributes of blocks 0-47); nothing else is mapped there (X006 ends at 0x06048700, X007 starts above 0x06052450, the scene files and EFFECT.BIN come in later; S1's hooks that kept S1's 0x0604C800/CA80/CF80 are translated to 0x0604AD00/AF80/B480, below the range). Readers: (1) the master, only in X006's frame function and its `x006_view_attrs`, none during the skip (the map tasks run inside frame waits); (2) the slave SH-2: the object commands (type 20) that `x006_model_draw` queues for each block read the points, polygons and attributes through the PDATA when the slave RUNS them, and the job `x006_44E38` (0x06044E38, queued last by `s1st_slave_func`) clears X006's busy byte 0x06048892, which X006 itself waits on before it changes these tables (`x006_view_attrs`); no interrupt handler, SCU DMA or sound/CD callback reads it (the SCU table's sources are the slave's records in SGL's command buffers, the CD loads write to the scratch and X013's place; `tools/decomp/range_readers.py 0x0604C800-0x06052450` over all C, tools and every *.BIN of S1/S2/S3/PD: 8,307 C hits, 8,688 words in the binaries, all of them X031 / X033 / X014's own calls of X031, the effect library and scene files that load over the range only inside a scene, constant compares, X049 (the movie player) / X004 (dead): not loaded on a battle map, by their roles, not by a state check, or X006's own allocation above; a literal-pool search does not see the pointers' reads, which the X006 C above covers). The fix: `bsk_slave_idle` (decomp/s3/bskip.c) is called after the mask is set and before `bsk_swap`; it is 1ST's own wait in `s1st_frame_wait` (0x060111C0, before `sgl_frame_synch`): `while (MEM32(0x260FFC44) != MEM32(0x260FFC48))`, GBR+68 the slave's read pointer, written by `slv_run` after each command is DONE (1st_sgl7.c), against GBR+72 the master's write pointer. After `sgl_frame_synch` the slave still has the frame-start command (44) that its queue holds one word past the write pointer; it runs it on the kick that follows the reset, the pointers meet at the queue start, and the slave idles on the timer flag (0xFFFFFE11 bit 7). Between the wait and `bsk_x031_end` nothing queues a slave command: `bsk_run` between them calls only X002 exports and X031's two (they touch records and `s1st_random`), no frame passes and the interrupts are masked, so the slave stays idle with X031 at its address. Proven by reading the code (the dispatcher C is proven equal to the original in sh2emu), not by a state run: the bs5_ levelup runs do not read the pointers; to measure it, read 0x060FFC44, 0x060FFC48 and the byte 0x06048892 at the exchange (all equal / 0). Overlay form 0: 2,197 bytes (+20). The master's interrupts stay masked for the walker only (X031's exports, a few thousand cycles); a V-blank interrupt arrives late, not lost.
- **X007 room, loops over both unit ranges (RESTORED_FRIENDSHIPS phase 4, 2 Dec 2026)**: X007's relink is a plain sum (its functions one after another before 0x0605BB88; a HELPER at a dead-tail address saves nothing by its place, only by its size). The original wrote eight loops twice, once for the characters 0-59 and once for the monsters 0x80-0xBB (8 places: x007_units_list 0x06059998, x007_units_down_list 0x06059B58, x007_turn_order 0x06056B18, x007_front_change 0x06056D68 [counts nc / nm], x007_unit_objs_create 0x06054FCC [i and i + 128], x007_map_menu's find at the cursor, the player turn's units-on-the-cell count) and the debug kills (0x06059C14, two loops over the pad bits 0x20 / 0x10). With `X007_TIGHT` (= OPT_RESTORED_FRIENDSHIPS; other items short of room OR theirs into that define) each is one loop `for (ALL_UNITS(id))` (id 0-59 then 0x80-0xBB, the same tests and order, a test that differed between the ranges kept as `id < 60 ? ... : ...`); about 380 bytes over the whole module (C sum 28,906 -> 28,526 with RESTORED_FRIENDSHIPS + DEBUG_PAD1). Off, the original shape stays (the baseline's packed X007 is byte for byte the same). Not done: the pairs in x007_battle's callers that differ more, the 1ST-side loops.
- **X007 room for Restored Friendships, Battle Skip and Smart Target together (x7r, 2 Dec 2026)**: `X007_TIGHT` (decomp/s3/x007.c) is now `OPT_RESTORED_FRIENDSHIPS || OPT_MENU_BATTLE_SKIP || OPT_MENU_SMART_TARGET` (each defaulted to 0 there, so a switch absent from options.h counts as off); every switch off leaves the original text. Besides the eight two-range loops, four more shared-code rewrites under it (same behaviour): the sprite-sheet tables 0x0605D840 (60 words) and 0x0605D930 (16) are one run of 76 words (x007_sheets_register 0x06054DB4 and x007_sheets_load's clearing), x007_unit_obj_free 0x06055070 / x007_unit_obj_replace 0x060550BC test `id <= 59 || id - 128 <= 59` once, x007_action_subject 0x060572EC merges its two last monster searches (0xA3 looks for 0x9E, 0xBB for 87; the unit has one legacy id so never both; these four together -52), and two HELPERs in x007_player_turn's dead tail (4-aligned inside 0x06057F64-0x060581D0, below the Guard's): `x007_face_find` 0x06058090 (the four neighbouring event cells' direction) and `x007_face_turn` 0x06058030 (the angle +8 moved to it, 0x1000 a frame), each written twice in the original (x007_ai_turn, x007_player_turn: -64), and `x007_map_set_up` 0x06058100 (1ST 0x06013814 (-1), X005 exports 33 and 0, sheets, X003 export 0, load wait, X006 export 0, scene slot 0, X006 export 6 (2)), the first nine calls of both x007_map_reset 0x060569F8 and x007_map_return 0x060568B0 (-64). C sum with RESTORED_FRIENDSHIPS 28,526 -> 28,346 (-180); with Battle Skip and Smart Target (share) too 28,942 -> 28,762. A HELPER's place does not matter for the relink, only its size.
- **Record +0x99 (on the field) and the Guard's partner test (rf5, 2 Dec 2026)**: a character (id 0-59) with HP above 0 and the battle's group in +0x98 always has +0x99 = 1, so `rf_guard_pick` needs no `+0x99` test. Who writes it: `x012_battle_deploy` 0x06074BF8 clears +0x98 and +0x99 of all 60 characters; `x012_deploy_members` 0x06074CD0 sets +0x98 = the table and +0x99 = 1 only for a member placed on a slot, +0x99 = 0 (+0x98 = the table) only for a member with HP 0 or less, and the members left over go to the reserve with +0x97-0x99 all 0 (so a different group); `x012_unit_move_to_group` 0x06075D0C sets +0x98 and +0x99 = 1 together; every other writer clears it: `x007_units_warp_out` 0x060561D4 (only units listed by `x007_units_down_list`, HP 0 or less), and the scenes' own clears (monsters 0x80-0xBB: X1BTL303 / 306 / 310 / 312 / 316 / 319 / 323 with HP set to 0 first, X1BTL313 / 321 / 325 / 326 / 328 / 329 with +0x98 cleared as well; lib_battle1's drops, S1's lib_scnpipe 2147 / 4056 / 4067 / 4819 and the PD's 157 on monsters or with +0x98 cleared too). No code gives a unit HP in a battle after its +0x99 was cleared (no in-battle revive, line 1960), so +0x99 = 0 with HP above 0 and the front's group does not occur; the guard's HP and group tests cover it, nothing added.
- **The dead tail of x007_player_turn's slot is read by nothing (rf5, 2 Dec 2026)**: the slot is 0x06057418-0x06058528 in the original (the original player turn's own body and literal pools; the C ends 0x06057F64 with Restored Friendships on, 2,892 bytes; the five HELPERs sit at 0x06058030 (84 bytes), 0x06058090 (104), 0x06058100 (96), 0x060581D0 (392), 0x06058380 (96), all below the next one and 0x06058528 x007_ai_turn; the build refuses a HELPER whose host is not C or whose address is outside its host's slot, `hybrid.helper_slots`). Evidence (Work/tmp/rfriend5/scan.py over the four discs' extracted files: every module, every X1 and X5 file, EFFECT, as 32-bit words at every even offset, range 0x06057F60-0x06058528; and a linear disassembly of the S3 X007 outside the player turn for branch / mova / PC-relative targets in 0x06058020-0x06058528): the only words are (a) the module's own export table word 0x06058528 (x007_ai_turn, the first byte after the slot), (b) other overlays' own code (X008 at the same base 0x06054500 is loaded in the field, never with X007: its words 0x060580F4 / 0x06058480 are its x008_item_give / x008_item_drop; S1's and the PD's X007 are other binaries), (c) X1BTL99 (the developer test battle, byte-identical on S1, S2 and S3, S1-shaped, no scene row loads it: its two calls 0x0605800C / 0x0605803C are S1's engine addresses), (d) two odd data coincidences in X5S2SRM2 (0x06057F73, odd) and X5GL_J (0x06057FFE at a 2 mod 4 offset), map data, not pointers. No branch, mova or literal outside the player turn targets the tail (the one hit, 0x06058FC6, is half of a literal 0x0605B9F4). x007_player_turn's original literals are PC-relative loads inside the slot (not data reads by other code). Run time: `emu/rf5_tail_reads.py` on the original S3 disc from the user's real battle states (battles 81, 85): see the handover for the numbers. The built images are packed (their X007 has the functions one after another; the bytes at 0x06058020-0x06058528 of the switch-off Definitive's X007 are other functions, 102 of the slot's 4,368 bytes equal the original's), so a read watch on those addresses in a packed image would name unrelated code: the claim is about the original layout and the relink's own tables (`not updated (names the middle of a C function)` lines of the relink map list any word that would name the middle of a function).
- **Friendship tab, Guard (type 13) (rf6, 2 Dec 2026)**: no character of S3 or the PD Standalone has type 13 in X013's table at 0x06087278 (types in use: 1-3, 7-12 and the five pairs 2/10, 3/10, 9/12, 10/11, 11/12); Guard is in the value table (0x06087330 + 13 * 4: 15 / 17 / 20 / 25) and has its own text. `x017_page_friends` case 4 draws message 0x18A + the first type, so a Guard-only pair shows 0x197 "Chance to Divert Enemy Attack" (the same id and wording in the S2 and PD banks; S1's own bank puts it at 0x194 with the table starting at 0x187). A pair with a restored type (15+) takes `x017_rf_words`, which now also draws type 13: "+" value, then "Guard" (`rf_name(13)`, fixed in the generator, not in types.csv). A pair of Guard and an ORIGINAL type (e.g. 7 and 13) still shows one message by the first type, as every non-combo pair of original types does.
- **Guard, the user's answers (round 81 RF4-RF7, rf7, 2 Dec 2026)**: (RF4 B) the helper `x007_rf_guard` (0x060581D0) shows one line before the scene once a friend steps in: `x003_msg_arg_set(friend, 1)`, `x003_msg_arg_set(attacked, 1)`, `x003_say(0x892, 0xA0, 0x98, 1)`, `x003_close_all()`, the message "{0012} is guarding {0012}!{0006}" (two unit names by the game's own name code, {0006} a pause of up to 60 frames or a button); the map is on screen and the cells are already swapped in the records, the objects follow behind the fade as before. The id 0x892 is the weapon-type name 0x81B + 119 ("?" in all 75 S3 banks but the four outliers X5FED89 / X5JINMEI / X5NEOPRO / X5OP201, which have other layouts, and in every port bank of S1, S2 and the PD): an appended id differs in every bank, so the line is put in place of that placeholder by `tools/text/shared_lines.py` from `data/text/shared_lines.csv` in the item text step (`tools/text/item_text.py`, spec token `+rf_guard` after the item text's own token, `recipes.item_text_spec` = `item_text.switch_spec`; the bank is encoded again with its own fonts and laid out tight, 1 KB smaller than the disc's own). A bank holding any other text at that id is left as it is. (RF5 B) the friend only takes the hit: `x007_rf_guard` writes `RF_GUARD_MARK` (0x4752, `decomp/include/rf_guard_mark.h`) into word 8 of the action buffer (0x0605DC10; an attack has one target at word 4 and the -1 at word 5), `x013_counter_roll` (0x06082DDC) returns right after clearing ACT_COUNTER when it finds it, and `x013_action` clears the word at its end for a kind 0 action (a counter missed by the early return of an attack on a unit with +0x45 bit 1 would otherwise leave it). The defender's EXP and weapon-skill points exist only through a counter (`x013_damage_exp` returns for a monster attacker; `x013_weapon_exp` gives the target points only when ACT_COUNTER is set; `x013_results` returns for a monster attacker without a counter), so no counter is no EXP and no skill points. The hit roll is as for any attack: with no counter the friend can be missed. (RF6 A) `rf_guard_pick` skips a friend whose record has +0x9E (sleep), +0xA2 (paralysis), +0xA4 (charm), +0xA8 (berserk) or +0xA9 (frozen feet, the status the game's icon 10 "frozen" shows) non-zero, before the friendship lookup; confuse, illusion, silence, poison and curse (+0x9F, +0xA0, +0xA1, +0xA3, +0xA6) still guard (not in the list). (RF7 A) the guard runs for action kind 0 only. Kind 0 is the attack of the command menu, close or ranged (the weapon's reach decides; one target, `x007_command_targets` returns the unit alone), and the weapon special attacks are inside it: `x013_attack` -> `x013_crit_roll` -> `x013_pick_special(1)` (the critical's special of the weapon's learnt ones, `x013_specials`) and `x013_special_side`, all aimed at the attack's one target, so the swap covers them. Not covered by design: spells (kind 1, including the menu's "special" icon, which is spell 66 [icon 93], and the scene handler 96 / search 98 icons), items (2, 3), kind 4, 91 (give) and 97, 99. (RF1) HP/MP regeneration is 1 / 2 / 4 / 6 by friendship level (`data/restored_friendships/types.csv`, `rf_levels` 0x06040201).

### Battle preparation: film backgrounds (2 Dec 2026)

`_BPREP.BIN` table version 3: `film_n` (the old `reserved` word's first byte) says the file holds that many frames, `pic[0]` the first, each `BPREP_PIC_STRIDE` (77,824 = 38 sectors; a picture is 77,312) after the one before. `bprep_main` (0x06078000 overlay) picks `b = game state (0x0602A054) +0x18` as an s16, subtracts `film_n` while `b >= film_n` (no division: libgcc is not linked) and loads `pic[0].offset + b * stride` with one `s1st_load_at`, as for a single picture. The cut is `tools/decomp/bprep_film.py` (standard library only, runs under the builder's `python -I`): a plain-Python Cinepak decode (`tools/video/cinepak_lite.py`) of the first clip's n-th video frame, started at the nearest key frame before it (every 5th video frame is one: at most 5 frames decoded per picture), the user's pipeline (BP20 B, 2 Dec 2026): the whole 320 x 224 frame box-squeezed to the Lookover's 224 x 224 view (area weights per column, rows unchanged, rounded to 8 bits), the scope effect in that view (fade full to radius 95, black by 110 from the view centre, TOMEGA.SPR measured), then the S1-S3 widening `sin(1.2 t) / sin(1.2)` (the columns `bprep_build.widened` takes), 8 black rows above and below, `bprep_build.quantise`. The BP20 A pictures (undistorted frame under a stretched mask) were byte-equal to the reference PNGs; B differs by design (centre about 0.7x wide, sides stretched, the Lookover look). Same sizes, table and overlay. The three intro films are each scenario's own and the PD's (F31OP = S1's F3.CPK).

BP21 (the sheet `bp21_film_frames_template.xlsx`, 2 Dec 2026): the table also holds `film_first`, `film_len` (the old `reserved` bytes 13-14) and `film_map[40]` after the lock array (`BPREP_LOCKS_MAX` 28 -> 20 to make room; the most any scenario uses is S2's 15): battle id `film_first + i` shows frame `film_map[i]` when that is below `film_n`, else the default (id modulo `film_n`). `film_first` is 1 / 41 / 81 (S1 / S2 / S3's own numbering, `bprep_build.FILM_IDS`). The builder fills the map from `tools/builder/data/bprep_film_picks.csv` (env `BPREP_FILM_PICKS` names another; columns scenario, battle_id, frame number), which `tools/decomp/bprep_film_sheet.py export` writes from the filled sheet; no file or an empty cell = the default. Overlay +52 bytes (3,530 free). Checked by hand: three picks in a CSV give the right map bytes and `emu/battle_prep_play.picture` returns the picked frame, the default for the others.
- **Show High HP: `OPT_SHOW_HIGH_HP`** (3 Dec 2026, branch show-high-hp; X011, X015, X017; catalog tweaks/ease-of-use/show-high-hp.json, id tp-show-high-hp; the user's 12-13 Nov decision). *Why the original prints ???:* every window tests the HP against 599 (`x011_readout` 0x0606A29C: `*(s16 *)(S + 0xF0) > 599`, the maximum +0xF4 the same; `x015_side_text` 0x0609F3C0 `> 0x257` for the current and maximum words; `x017_unit_stats` 0x060894E8 `> 599`) and prints the string "???" instead. *What decides the width:* `x003_number_str` 0x0603910C returns the last `digits + 1` characters of its 12-digit buffer, so the windows' `digits` 3 (X011, X015, the summary) is a field of 4 characters that already holds 9,999: only the limit moves (`HPD_MAX` in decomp/include/hp_display.h, 599 off, 9,999 on). The summary's maximums sit at x 81 right beside the slash drawn at x 81: with a thousands digit they would touch it, so under the switch the maximums (HP and MP) start at 89 and the ??? at 97 (`HPD_SUM_DX`). X017's in-depth page (`STAT_HPMP`, called from `x017_page_part` case 1 at 0x0608B570 and the member page at 0x0608BED8) used `digits` 2 (3 characters, current value at x 36, slash at 60, maximum at 68): with the switch the HP pair is `digits` 3 with the current value at 28 (field 28-60) and the maximum at 68 (field 68-100); the page never had a ??? limit and has none. *Not changed:* the HP gauge. X011 `x011_snapshot` and X015 `x015_gauge_start` / `HP_CLAMP` / `HP_UPDATE` still split an HP into hundreds (0-5, the band) and the rest, and from 600 up draw the full brown bar (their own `> 599` tests); the decided bands up to 999 and the grey full bar above are phase 2 (the colour table is the 64-byte image at X011 0x0606EBD0, unpacked to 0x060BE480 / X015's 0x0609FEC0 whose end is the variables at 0x0609FF00; its 15 band entries 0x30-0x3E are taken, so new bands need either a longer table in X011 or palette entries measured in a battle state). The member list (`x017_list_draw`) and X008's page print force members' HP with `digits` 3 and keep it. Size: no function grows (X011, X015, X017 free unchanged); off the three modules equal main's (hybrid compare, `--pack`).
- **Hidden HP: `OPT_HIDDEN_HP`** (3 Dec 2026, branch hidden-hp on show-high-hp; X011, X015, X017; catalog tweaks/difficulty/hidden-hp.json). An enemy is a unit whose record side (+0x97) is 1-5 (`HPD_ENEMY`, hp_display.h; 0 the player, 6 allied (S2's White Knights), 7-8 allies, 9 guests and barrels), so a monster of the player's own side prints normally. The value ??? is the one the windows already print above 599: X011 `x011_snapshot` makes an enemy's shown HP and maximum (+0xF0, +0xF4) 32,767 and `x011_readout` prints ???; its MP pair is ??? by the window's plate colour (S+0x104 = 1, set by the window's opener from the same side byte); X015 `x015_side_text` sets the two words to 32,767 for an enemy; X017's summary (`x017_unit_stats`) prints four ??? and ENEMY_STATUS's in-depth page (`STAT_HPMP`) hides its HP and MP pairs for an enemy (before it hid them for ES_FLAG: any other side too, allies included). The gauges stay. Off, X011, X015 and X017 are byte-identical to main (also with ENEMY_STATUS). *Room:* X011 -60, X015 -32, X017 -88 bytes of free space (`x017_unit_stats` 832 bytes moves out of its 796 slot). *Pack:* with WIDE_MONSTER_IDS `x011_readout` is 640 bytes against its 608 slot and finds no free part (largest 332): the pair does not pack yet (catalog x-open).
- **Show High HP: the gauge** (3 Dec 2026, branch show-high-hp-gauge, phase 2). *The original:* a gauge is three pixels (light end cap, main fill rows 4-5, dark rows 3 and 6) and the empty part, as indices into a 64-byte table (the name plate's image, X011 0x0606EBD0 LZSS, unpacked by X011 to 0x060BE480 and by X015 to 0x0609FEC0, whose end is the variables from 0x0609FF00); a band is three indices (band 0: 1-3, band k: 0x30 + 3 (k - 1), the empty part the band below's), the table's bytes CRAM indices of VDP1 8-bit sprites (CMDPMOD 0xA0, CMDCOLR 0x2000: colour bank 0, sprite type 4, CRAOFB 0, CRAM mode 1). Measured in S3's battle 10 (Work/states) and S2's (T24 states 55 and 398): band 0 yellow (CRAM 0x5A, 0x30, 0x31: (248,248,96), (248,248,0), (248,160,0)), 1 green-teal (0xB5, 0xB8, 0x3E), 2 blue (0x73, 0xB2, 0xD2), 3 pink-purple (0x91, 0x58, 0x4D), 4 brown (0x26, 0x29, 0x2B), 5 grey-blue (0x22, 0x25, 0x3B); HP above 599 is value 99 in band 5, so today's gauge above 599 is the GREY-blue one (the decision text and the brief call it brown). *Room:* in those states the 8-bit sprites of bank 0 use only the 18 table pixels, and every pixel of every VDP1 command (4-bit banks, LUT rows, 8-bit banks) that reaches CRAM 0-255 is one of 0-16 and 23 plus the table's (31 or 32 entries); CRAM 19-22 and 24-31 are black and unreferenced (X003's table has them 0; 17 and 18 are TI_COLOURS', 213-216 the icons'; 23 cycles: Soulmate). VDP2 screens were not measured here (the 24 Nov evidence covered 213-216 only). The 12 new colours (4 bands) take 19-22 and 24-31 (hp_display.h hpd_cram). *Build* (SHOW_HIGH_HP, decomp/include/hp_display.h): the cap moves 599 -> 999 and the highest band 5 -> 9 (X011 x011_snapshot, X015 gauge_start / HP_SIDE / HP_CLAMP / HP_UPDATE); bands 5-8 (orange, purple, teal, white: the owner's 13 Nov list, round 84 HP2) are table indices 0x40-0x4B (x011_gauge_colors, x015_side_sprites) and band 9 is grey = the original band 5's indices 0x3C-0x3E (today's grey-blue 500s colour moves to the 900s), bands 0-4 untouched; above 999 the band HPD_OVER_TIER (HPD_OVER_999_GREY 1 = band 9 grey, 0 = band 4), the gauge full; X011 writes the 12 pixel bytes after its unpacked image (0x060BE4C0, a buffer much larger than 64 bytes) so its gauge code is unchanged; X015's table has no room, so x015_gauge_draw looks the six indices up once (HPD_PIX into pv[6]); both set the 12 CRAM entries (hpd_cram: x011_status before the plate, x015_scene_start). A fall from over 999 (shown HP over the cap) to a band, or from a higher band, runs the gauge down from 99; a rise starts at 0, as the original does between bands. Test: emu/hp_gauge_test.py (sh2emu on the real battle state, SYNTHETIC HP poked): the buffers' pixels and the colour RAM.

## Weapon colours: `OPT_WEAPON_COLOURS` (4 Dec 2026, branch weapon-colours; X014; catalog core/quality-of-life/weapon-colours.json)
- *Why:* X014 picks a combat model per character, tier and weapon slot (`x014_model_of_unit` 0x06098AC8: unit * 16 + tier * 4 + slot), never by item; every sword a character holds is one model. The owner (4 Dec): "bring in the coloured weapon models as a QoL mod". Phase 1 = colours only (1 Dec: "colours first, shapes later"): no polygon, no shape, no texture changes.
- *Where the weapon part is in RAM* (measured from `x014_model_step` 0x06094A10, read 4 Dec): the mesh chunk is at `*0x0609CF94` after state 5 turned its offsets into addresses: header {list table, hierarchy}; the list table (`*(u32 *)MEM32(m)`) holds one pointer per part list (list 0 the body; the weapon lists from 1 on: `m +0x4A` (pose, clamped to the list count by state 5) names the one drawn: `x014_weapon_pose` 0x06098BB4); a list is 24-byte records {points, count, polygons, count, attributes, normals} ended by 0xFFFFFFFF; an attribute is 12 bytes, its colour halfword at +6 (flat polygons: dir halfword +10 & 0xF == 4).
- *The hook:* state 8 starts with `wc_apply(m)` (decomp/include/weapon_colours.h; before `x014_model_textures` moves the texture numbers and before the parts are built from the lists). `m +0x44` (a character's id, < 60), the worn weapon item = unit record +0x2C (the same word `x014_scene` passes to `x014_weapon_pose`), id in the low 9 bits. Item row found in `wc_items[]` (variable rows, a scan); a colour per role code; each weapon-list record hashed (FNV-1a over its point words, the polygon corner words (+12, +16) and the attribute halfwords +2, +6, +10; not +4, which `x014_list_fix` changes, nor +8, the Gouraud table `x014_model_gouraud` numbers later) and found in `wc_hash[]` (the same bytes on every disc that has the model, so the table needs no model id and no bank); its role blob `{polygon count, runs (code << 4 | run - 1)}`; each polygon with code != 0 gets `col[code]` at attribute +6. The colour is lit by the polygon's Gouraud table as before (SGL).
- *Role codes:* 0 as it is (textured polygons, `keep`, gems, bands), 1 blade, 2 blade's +y bevels (blade2), 3 tip, 4 tip's +y bevels, 5 middle (fuller), 6 grip, 7 guard, 8 jewel, 9 pommel, 10 inner; what each item colours: `weaponcolour.colour_of` (resolved in `weapon_colours.resolve`; tested for all 213 items). No hash, no item row, a monster (unit > 59), pose 0: the model keeps its colours.
- *Data and where it lives:* generated at build time (`tools/builder/weapon_colours.py`, `recipes.with_weapon_colours`; the item table is the project's `item_colours.json`, the roles come from the player's S3 and Premium Disc models by `Weapon.roles()` and are never committed): `weapon_colours_gen.h`. Since 4 Dec (BJ, wcol2) the arrays are a HELPER of their own, section `.orig.0x06096E0C` (`HELPER(0x06096E0C)` in x014.c: a 4-aligned address in the dead tail of the function that holds the tint rows' slot, 0x06096C9C; the relinked layout places the section freely, the packed layout refuses it: "it stays original (kept)", which banks_build tolerates, the relink builds X014), no longer after `x014_tint_rows`: the switch needs no other (options.h no longer refuses it without BATTLE_TINTS, the catalog item no longer requires battle-tint-list). Final sizes (4 Dec): the data 4,217 bytes in three HELPER sections (`HELPER(0x06096E0C)`: hashes 16 bits, blob index, texture offsets, blob offsets, palette, 979 bytes; `0x06096E10`: the item rows, 1,193; `0x06096E14`: the role blobs, 2,045) so the relink fills three holes instead of one; `x014_model_step` 1,856 -> 2,808 bytes (+952). History: the first phase 2 build (3-byte texture entries, 16-bit nothing, one 5,404-byte section, hook +1,036) left X014 a 12-byte function short in all three targets (wcol2_fit2); the entries became two bytes (step << 4 | role, reference byte), the hash its high 16 bits (the low halfword had 35 collisions among the 176 models, the high none; the builder refuses two models that share it; an unknown model matches by chance about 0.3 % and then still needs the same polygon count), Turk's records are found by hash in the whole body list, the first texture numbers kept only for the 71 textured models, textures of 16 texels or fewer stay as they are (a sliver: 113 bytes). With retail-debug-mode (STRIP_DEBUG off, X014 +1,084 bytes) the last build before the split and the sliver rule was 5 bytes short (wcol2_dev7).
- *Data moved to X039* (4 Dec 2026, wcr): the three sections took X014's room (a real Definitive build stopped in `banks`: "S2's stage lists in X014 (640 bytes) doesn't fit: 0 bytes left"; `put_in_region` puts S2's 10 lists of 64 bytes after the relinked code). They now live in X039 (resident from x002_main's first load; x039.c defines them with `WC_DEFINE_DATA`): HELPER marks 0x060C0590 (items), 0x060C0594 (roles), 0x060C0598 (head, pal, off), placed freely by the relink, and the pin `x039_wc_head` at 0x060C0584 (12 bytes, in the dead tail of pcm_obj_create's slot after `x039_single_refuses`), which returns `&wc_head`; `wc_apply` calls it once (`WC_AT_HEAD`). `struct wc_head`: +0 items, +4 roles, +8 pal, +12 off (pointers), +16 hash[WC_MODELS] (u16), then idx[WC_MODELS] (u8) at 16 + 2 * WC_MODELS, then t0[WC_TEXN] at 16 + 3 * WC_MODELS. PLATFORM_PC defines the same data in the including unit (x014.c) and `WC_HEAD()` is `&wc_head`. Fit checks now see it: `fitcheck.gen_headers` writes weapon_colours_gen.h from the S3 and Premium Disc images when WEAPON_COLOURS is in the run (CPATH), and the relink reserves `S2_X014_ROOM` (640 bytes) at X014's end in every build but the Standalones (banks_build.relink ROOM, x14t da9ad6a8; S1's lists would fit after its records, so its reservation is spare). Since 7271dcaa (x14t) the fitcheck's gen_headers runs the builder's own steps (recipes.with_friend_rates / with_weapon_colours / with_restored_friends). Turk's body weapon is found by `"character": 57` in weapon_roles.json, not by his translated name.
- *S1 and S2 item ids* (4 Dec, measured against Work/registry/items_full.json and items_remap.csv): in every build with OPT_SCENARIO_BANKS (the S1 and S2 Standalones, the all-in-one) S1's own items are at 0x12C-0x137 (Gladius 0x12C, Dark Rapier 0x12D, Pulsar Shot 0x12E, Elbesem Orb 0x12F, Negate Cane 0x130, Spark Blade 0x131, then the six maps) and S2's six maps 0x138-0x13D (docs/REGISTRY.md 1.2, banks.h BANK_ITEM_S1); every other S1 / S2 item that S3 also has keeps S3's id (228 of S1's, all but the maps of S2's), so its colours are S3's. `item_colours.json` names S1's items by SF3X's 0x1D0-0x1DB (the owner's workbook): with those ids the hook would never have found them. `weapon_colours.game_id` maps 0x1D0-0x1DB to 0x12C-0x137 when the table is written (tested). S2 has no weapon of its own; the PD's Thunder Wand (0x12B, a Wand, in the PD's own table) has no colours in `item_colours.json` (a gap for the owner).
- *Phase 2, textures* (4 Dec, BJ): after a record's polygon runs the blob holds the texture list {count, then per entry two bytes: step from the previous texture number << 4 | role code (a gap past 15 is bridged by entries of role 0; `wc_t0[model]` the first's number), and the texture's reference brightness * 255}: the weapon's own textures that no other part of the sub-model draws (`weaponcolour._colour`'s "others", which it copies; the hook cannot, so such a texture stays as it is), each with the commonest role of the textured polygons that use it (ties by name), roles keep / gem / band / inner not listed (a rod head's jewel and plate need `_tint_inner`'s hue test: left as they are). For each listed texture the hook finds its table entry exactly as `x014_model_textures` will number it (local t > 0xC6: t + 0x12B, else `m +80` + t + 1; entry {w, h, VRAM address / 8, ...} at `*0x06021924` + 8 * slot, written by state 3) and rewrites its texels in VDP1's VRAM (0x25C00000 + 8 * entry[2]), where state 4's copy put them: a texel with bit 15 set and not 0x8000 becomes the role's colour (5 bits per channel) times min(1.3, brightness / reference) in 1/256 (`k = (77 r + 151 g + 28 b) * inverse >> 12`, at most 333; each channel `min(31, (c * k + 128) >> 8)`): `weaponcolour._tint`'s rule in integers, reference = the brightness at three quarters of the texture's texels (computed by the builder, kept as a byte; the hook divides 33693 by it with 1ST's 0x06020E14 once a texture). State 4's copy is the SH-2 DMAC channel 0, started by 1ST's 0x06016E04 and not waited for (the next copy waits: CHCR0 0xFFFFFF8C bits 1:0 == 1), so the hook waits for it before the first texel. No disc read.
- *Phase 2, body weapons:* Turk's anchor is his sleeve (body list record 15), claw (17) and its copy at the weapon mount (36) in the body list (`lt[0]`), model numbers 916 and 920 (character 57 * 16 + tier * 4 + slot 0; weapon_roles.json `body`): for those two model ids (`wc_body_id[]`, written by the builder from the cast's names) the hook runs the same record routine over the whole body list (`lt[0]`, 37 records, about 1,000,000 instructions with the texels; the three are found by hash) instead of a pose list (pose 0). A texture two of the records use (110-113) is listed once (the builder claims it for the first record: the hook would tint it twice, found in the test). Texture 13 (the wrist wrap's polygon 21, which his leg wraps share) stays as it is (not copied).
- *Cost* (emu/weapon_colours_test.py, sh2emu instruction counts, a real battle state with the planted model: SYNTHETIC): phase 1 about 6,700 instructions per weapon; a textured weapon 50,000 for 440 texels; Turk's anchor 978,000 for 10,238 texels, about 95 instructions a texel: roughly 130 cycles = 4.5 microseconds a texel at 28.6 MHz, so an Anchor 2 ms, a typical textured weapon (1,800 texels) 8 ms, Turk's 46 ms (under 3 frames), the largest weapon model (7,976 texels) 36 ms, once per unit at the combat's start (two units: at most about 90 ms), beside the CD loads the model step waits for (hundreds of ms): not measured on a real disc.
- *Pitfall found:* a rotate by 5 / 27 in the hash compiled to libgcc's `__lshrsi3_r0`, which the hybrid does not provide: the hash is FNV-1a (a multiply), the option loop shifts by one; the texel loop's variable shifts (`>> c`) linked to `__ashlsi3_r0` / `__ashrsi3` the same way (the test's link failed): `WC_CH` uses constant shifts.

- **Record +0x5A-0x61 are four weapon types then four accessory types** (3 Dec 2026, class row +115..+122, copied by x033_set_class; item row +2 is the type x002_can_equip compares: weapons 10-99, accessories 100+). The weapon skill entries' types (record +0x62, the start rows' skill1_type) are NOT the item type (item type 62 sits under skill 60, 13 under 11, 22 under 12 / 20: S3's 60 start rows), so a start weapon's skill entry can't be derived from the item type alone.

- **Item rows per disc** (3 Dec 2026): S3 X002 0x0602D54C (base 0x0602A000); S2 0x0602CE9C (base 0x0602A000); PD 0x0602D5FC; S1 0x0602B328 with X002 loaded at 0x06028800 (the registry's "rows"). Every start row's first item word on all four discs is an item of type 10-99 and of one of the class's own types (S1 21 rows, S2 40, S3 59, PD 60), which is the proof of the addresses. The blacksmith is X027 (x027_choose 0x0607BC98), not X008.

- **Single Weapon: which class rows and which Julian a build uses (3 Dec 2026, sw5; measured).** Every scenario build runs S3's X033 with S3's class rows (0x1030): `banks_build.py` replaces only the start rows (0x54E6). The rows it writes come from the port's bank data with S2's Julian already renumbered 31 -> 7 (PORT_S2 12; S2's own row 7 is dropped). A built S2 bank's X033 (`Work/banks/bankfiles_S2/_S2X033.BIN`, start rows at file 0x54E6): 39 rows, ids 0-6, 8-30, 7, 32-39 (no 31), Julian = id 7, class 0, and S3 has the class row (7, 0) with the same types [11, 12, 13, 10] as S2's (7, 0) and (31, 0). Built S1 bank: 21 rows, all with an S3 class row ((20, 0) included). So no start row of a built bank lacks an S3 class row, and S2's own class rows are never read by a build (sw4's own-row lookup, reverted in sw5, drew from rows no build uses). A start row's weapon skill entries ({type, -, points} at +16 + 4k) hold the four own types of the class, the starting weapon's type at 250 points on S3 (the engine raises each entry up to three levels at the new game, `x033_new_game`). Single Weapon's kit (r85 SW3, the owner: the single weapon always gets the points of the weapon type with the most points) sets the new type's entry to the highest points among the row's four entries, the other entries unchanged; when the row has no entry of the new type the replaced type's entry is retyped and takes the highest (`single_weapon.skill_follow`; the earlier swap of sw5 is replaced).

**Growth curves are cumulative stat values (3 Dec 2026, growth-randomizer).** A class row's `<stat>_curve1..7` (X033 row +3.. in 8-byte blocks, promotion bonus first) are the stat's VALUE at the tier's levels (unpromoted 1 5 10 12 14 17 30, promoted 1 5 10 15 20 30 99), not gains: `x033_growth` / `x033_growth_promoted` give, over each of the six segments, (difference / segment length) per level in 1/256 plus two random 0-127 (so a segment's difference of at most cap x length means no level gains more than cap; the stat the character joins with is curve1). S3's and the PD's class rows never exceed 3 per level in a segment and 12 in a promotion bonus; the only falling segment is Garosh's HP before FIX_GAROSH_GROWTH. The rows exist in X033 (0x1030), X031 (0xFF4) and X046 (0x34D0) of S3 (142 rows, byte-identical copies; the PD's X033 has 143 at 0x1204 in its own layout, at S3's offsets in a PD-made base and the PD bank's tables). S1's and S2's builds take S3's rows.
- (code, 3 Dec 2026, cleave phase 3) **Scene exit order in x007_battle**: hook 7 (`SCENE_HOOK(7)`), `s1st_10708`, heap restore, `x002_scene_files(2)` (queues the map file to 0x00290000 for MAP_RETURN's X006 set-up, which works on it in place), the heap-overflow reloads (0x1CD-0x1CF), then MAP_RETURN. The scene's own backdrop buffer is 0x00290000 (`x014_backdrop`, state 3 of the stage loader), so the map header and chunk table are overwritten by every scene; the read-back is only for the return to the map. Mode B skips the hook and the read-back for every scene but the last.

- (code, 4 Dec 2026, sy34) **Where S3's forces first share a purse: nowhere in code.** Gold (game state +0x0C) and the storage (0x060311A0, 256 bytes)
  exist once in S3's engine. The only writers outside shops and rewards are `x033_new_game` (gold 500) and `x002_carry_over`
  (0x0602B3D4: gold from the older save's +24, the depot, deals and friendship replace the live ones; S1's gold is never added
  to S2's). None of X1LEMON, X1LEMONC, X1REMOTE, X1LECHA2, X1BTL326 or X1BTL327 calls `sc_gold_add` / `x002_depot_add` or
  writes +0x0C or the depot (X1LECHA and X1FNKA6 hand out one item each with `x002_depot_add`; searched in decomp/s3/scenes by grep for those files, not every scene). So "the original merge point" is the story's, not the
  code's: scene rows (Work/data/S3/scenes.csv) 29 X1BTL326 Frozen Sea -> exit 1 -> 149 X1REMOTE entry 5; 30 X1BTL327 Remotest Gate
  (battle 0x6B, Medion 20 at 0 HP: flags 0x311 / 0x11A, sound 0x23) -> exit 1 -> 150 X1LEMON entry 5 (flag 0x311) or 6 (always); X1LEMON's
  init 0x0605E114 plays the entry's cutscene (4: 0x0605E1C8, 5: 0x0605EF04, 6: 0x0606248C) before the player has control. The
  Synchronology merges on the move 30 -> 150 (banks.c `bank_transition`, a detour with BANK_TR_KEEP).
- **Changing Weather: `OPT_CHANGING_WEATHER`** (4 Dec 2026, branch changing-weather, agent BO; decomp/include/weather.h; catalog tweaks/graphics/changing-weather.json; the owner's 13 Nov decision, the look for the 4 Dec sample video). *The value:* event flag byte **0x3E** (`0x06030FA0 + 0x3E`, flags 0x1F0-0x1F7): bits 0-1 the weather (0 clear, 1 rain, 2 storm, 3 snow), bit 2 "the battle now loading has no sky". Free by the options pages' census (zero in 6,319 states and 596 real saves for 0x1C0-0x1FF; the pages use 0x38-0x3A, the Difficulty Config branch 0x3B-0x3C; no C of any module, 1ST or scene names 0x3D-0x3F, `tools/scenes/flagindex.py` not re-run for it: NOT measured on the scene side beyond the options pages' own check), kept whole by every save layout, cleared by a new game, copied by S2 -> S3's carry-over with flags 0x100-0xBFF. *The roll:* X002 `x002_main`, after `x002_warp(exit)`: the scene that ended had a battle row (row +4) and the next has none: `x002_weather(0)` (HELPER 0x0602AEE0 in `x002_recompute`'s dead tail) draws one `s1st_random(10)` (1ST 0x060137BC) and keeps bit 2: 0-6 clear, 7 rain, 8 storm, 9 snow (70 / 10 / 10 / 10). A battle that goes straight to another battle (a retry, a split continuation) does not roll. *The indoor mark:* at each battle's load (after the battle set is in, before the scene runs) `x002_weather(1)` sets bit 2 when the battle id (GS +0x18) is on the project's indoor list (`data/first_person_indoor.csv` -> `first_person.h` `fp_kind(id) == 1`, the first-person camera's: S1 train hold, mansion, castle, catacombs, four shrines; S2 caves, prison, nine ruin floors; S3 Bulzome hall and the Ruins of the Wise; none of the Premium Disc's), else clears it; every reader takes the byte as 0-3 and so sees 4-7 as no weather. Measured: the engine has no indoor flag of its own: the scenery record's gradient kind (+12) is 0 on 44 of S3's 45 maps (`battle_scenery.csv`), so it does not mean "no sky". *Readers:* X014 `x014_weather` (HELPER 0x06091398 in `x014_hit_step`'s dead tail; mode 0 after `x014_tint` in `x014_scenery_init`: ramps 1 and 15 of the combat lighting times (r, g, b) in 1.15 held to 31, rain 0x6000 / 0x6A00 / 0x7800, storm 0x4000 / 0x4800 / 0x5800, snow 0x8800 / 0x8C00 / 0x9400, after the tint list's and Sky Tint's own factors; mode 1 sets the combat snowfall's switch byte 0x0609D11A, which the original sets on maps 0x1A3, 0x20, 0x18B, 0x7CF only, before `x014_particles_init`: the 64-flake snowfall is the engine's one particle weather and it needs no new code); X013 `x013_wx_resist` (HELPER 0x06080650 in `x013_snapshot`'s dead tail) added in `RESISTED` (the three spell power formulas) and in `x013_special_damage`: storm fire and ice -15, rain fire +15 and spark and ice -10, on the target's resistance (percent, positive resists) before the clamp to +-100, both sides; `SNOW_ON` (x013.c) lets `x013_snow_freeze` run in snow weather (the same cells with snow textures, `snow_textures.h`; S3 maps only) and `SNOW_CODE` builds Snow Freeze's three helpers with either switch. X006 `x006_wx` (HELPER 0x06047B60 in 0x0604796C's dead tail): `x006_map_init` adds its offsets to the header's tint of the 32 light-ramp colours (the Gouraud ramp the map polygons are shaded by) in a BATTLE (GS +0x18 non-zero): rain -3 -2 -1, storm -6 -5 -3, snow +2 +2 +3 (red, green, blue; mine, not decided). *Not built:* the settlement-left roll (no list of settlement scene rows exists; a scene row's mode and map do not name one), any town or world-map weather (rooms are not tinted; X014 is the combat scene only), a rain or storm particle effect (none exists in the engine). *Proof:* emu/changing_weather_test.py (sh2emu on the real battle state b10.state5, the weather byte poked = SYNTHETIC).
- **Enemy Levelling, basic: `OPT_ENEMY_LEVELLING`** (4 Dec 2026, branch enemy-levelling; catalog tweaks/immersion/enemy-levelling.json; the user's 13 Nov decision and, 4 Dec, "a basic stock growth formula or just say 10 % to Atk/Def/Agi"). X013 only. `x013_action` (0x06080B5C) calls the helper `x013_enemy_level(unit)` (HELPER, declared at 0x06081078 in the dead tail of the slot before it; the packer places its 204 bytes in the plain packed layout at 0x06084E0C) right after the script's start command (`PUT(1)`) and before the lost-turn roll, for every action whose kind is not -1 (an attack, a cast, an item, the use messages). It acts on a monster only (`unit > 59`: enemies, allied monsters and dragons alike; a member's record is never written): a boss (X012 export 57 `x012_is_boss` 0x060702AC: a unit not on side 0 whose placement slot has flag 0x10) levels only when `s1st_random(100) < ELV_BOSS_PCT` (15: "bosses at 15 %" read as a boss levelling on 15 in 100 of its actions; every other monster on every action). Gain: record +0x13 (level) + 1, up to 99 (the engine's own cap, as `x031_level_up`: nothing at 99); base attack, defence and agility (+0x14, +0x15, +0x16) each + `ELV_PCT` (10) % of that base value, at least 1, to at most 250 (the stat cap); then `x002_recompute(unit)` (export 36, 0x0602A1B0) rebuilds the current values +0x85.. from the bases, so equipment and statuses stay on top and the attack that follows in the same action already uses them. HP, MP, move, luck, spells, items, gold (+0x48) and resistances are not touched. The base (not the current) value is the one the 10 % is taken of, so a temporary buff is never baked in (the brief said "current": not measured whether the owner means it with buffs). The level-up line is the game's own: X014's `x014_levelup` shows message 0x91F with the unit (kind 1) and the new level (kind 5); the script gets `{36 unit}{34 level}{31 0x91F}` (commands 36 and 34 set those arguments, 31 shows the message always, as for the level-up lines), so X014 shows it at the start of the scene with the Message Speed wait; no status-window mark, no sparkle animation (that is `x014_levelup`'s, for a member). *EXP:* the game's own rule needs no change: `x013_damage_exp` (0x06081FA8) takes the target's record +0x13 (a monster's: no class bonus) against the attacker's (+10 for a class above 31, +20 more above 71), d = attacker - target + 2 within 0..7, value 50 / 40 / 30 / 20 / 15 / 10 / 5 / 0, EXP = damage x value / target max HP (+ the value when it goes down), at least 1; a monster that levelled is worth more (a level-5 member hitting for 19 of 40 HP: target level 15 gives 14, 16 gives 19, 18 gives 23). Max HP does not rise, so the EXP per hit rises only through the level term and the monster's higher defence cuts the damage. Tested: `emu/enemy_levelling_test.py` (sh2emu on the real S3 battle-10 state, enemy 0x83 level 15 ATK 31 DEF 21 AGI 20 attacking unit 7; the boss answer is SYNTHETIC). Open: the PD's and S1's / S2's battles run X013 from the same C (the S3 engine), so the rule holds for them; a monster scripted to start a fight inside a battle file (not through `x013_action`) does not level.
- (Enemy Levelling, real play, 4 Dec 2026) `emu/enemy_levelling_play.py` on a built standalone S3 image (the base template cannot carry engine switches, so the image's X013 was replaced with the switch-on pack build by `tools/disc/quick_patch.py`; S3's first battle 0x51 from power-on, the force AI-led, 40,000 frames): 9 monster turns levelled, each by exactly +1 level, base ATK/DEF/AGI + max(1, 10 %) (e.g. Masked Monk 0x83: (27,20,18) -> (29,22,19) -> (31,24,20) -> (34,26,22)), the current values by the same, HP/MP/spells unchanged, no level change outside the unit's own turn; the screenshot after one shows the window "Masked Monk is now Level 16!" (message 0x91F) in the scene. Report D:\SF3Sync\runs\elv\play\p2.txt. The Definitive templates did not build on main d7365dd7: X014 "S2's stage lists (640 bytes) doesn't fit: 0 bytes are left" (definitive and definitive-s2; X014 is not touched by this switch; not checked whether main alone shows it), definitive-s3 "can't be built into this template yet".
- (code/test, 4 Dec 2026, sy34fix) **GFS's stop waits on the CD block; the all-in-one layer calls it at every bank load.** `bank_load_block` (banks.c, BANK_ALL) runs `slots_forget(0, 0)` through `bank_swaps`: every 1ST load slot (0x060237E4, 8 x 12 bytes: +0 file id, +4 sectors left, +8 GFS handle) with a handle gets `gfs_stop` (0x0601A344) and `gfs_close` (0x06019C98). A state taken in a field holds half-read slots (sync_run's switch_02: files 0x555, 0x5CB, 0x23F with 15, 22, 246 sectors left), and `gfs_stop` then polls the CD block's HIRQ (0x25890008) and CR1-CR4 (0x25890018-24) for the stop's answer. A harness without the CD block (sh2emu reads 0 there) never returns from `bank_reset`; the real machine answers. Not a code fault. Also since 1 Dec (bank-dir-in-bank) the all-in-one layer refuses a bank file whose head has `dirtab_n` 0 (`bank_load_block` returns -1), so test bank files need a directory table entry.

## First-person view in the field (code + Beetle, 4 Dec 2026; `OPT_FIRST_PERSON_VIEW`, branch first-person-view, phase 1)

- **The camera follows a rig, not the leader.** `x008_map_enter` (0x060561E8) makes an object of code 0 whose +108 is the leader's
  object and gives it X005 export 13: CAMERA_TARGET (0x06041880) is that rig. Its script op 11 (`x005_op_follow` 0x0603F0CC) moves
  it to the leader's x, z at up to +52 (8 units) a frame, **clamped to the camera's bounds** (map header +92, `CAMERA_BOUNDS`),
  and its y to the leader's ground (+80) by quarters. So near a map's edge the rig stops while the leader walks on; a first-person
  eye must be the leader's own place (rig +108), not the rig's.
- **The leader's facing and the walk.** Facing +8 and the camera yaw use the same angle (0 = +z, 0x4000 = +x). `x008_walk` takes
  its heading from the view (atan of CAMERA_AT - CAMERA_POS) plus the pad's direction, and X005's movement turns the object to
  its motion by 0x1000 a frame, so a sideways step turns the leader sideways; talking (0x06056F20: the one faced within 0x2FFF
  beyond 23 units) and examining (the cell 32 ahead by the facing, 0x060558E4) use that facing. With the switch the facing is
  put back to the yaw each frame after the camera's, so both pick what is in front of the view (measured: S3 scenes 54 and 44,
  S2 47: the facing = the yaw after steps right and left).
- **Flags while the player walks (real play).** Talking to a person sets 0x116 and a scripted camera (0x10C or 0x10D) for the
  whole talk (S3 scene 54: frames 608-732; scene 48 2 frames at an arrival), so the dialogue is shown with the normal camera.
  **S1's scene 44 (SFORCE31_04) has flag 0x116 set from its load while the player walks**, cleared by the first talk: 0x116 alone
  doesn't mean "no control". Flag 0x104 does: `x008_field` sets it while it handles a region word (a talk, a menu, an exit, an
  event) and clears it while the leader walks under the player's control. The switch suspends on 0x10C / 0x10D, and on 0x116
  only while 0x104 is set.
- **B in the field** (the cancel mask GS +0x106): nothing reads it in the field loop (X005 export 26 tests the edge word against
  +0x108, +0x104 and +0x110 only); three taps in S3 scene 54 opened nothing (region words clear, no text).
- **SGL's counters**: 0x060FFC74 (GBR+116) and the limit 0x060FFC88 (GBR+136) hold polygons in the high halfword and vertices in
  the low (limit 1,500 / 3,072).
- **The leader's sprite**: a 40 x 40 texel frame drawn 38 x 38 px at the normal camera's 512 units (S3 scene 54, VDP1 command
  464, feet at +17 px under the centre): about 38 units from the feet to the frame's top; the eye at 32 sits at the head.
- **Phase 2 (fpv2, 4 Dec 2026, branch first-person-view-2).** *The walk's stop distance:* `x008_walk` takes a step only when its
  point 8 units ahead is more than 8 units from every wall of the cell, so the leader's centre stops between 8 and 16 units
  from a wall (measured: 8.0-8.2 units at S3 scene 54's walls). An eye at the centre is then 8 units from the wall; the eye now
  stands 8 units behind the centre (`FPV_BACK_SHIFT`: the 256-unit look vector >> 5), at least 16 from a wall, and
  `x005_draw_task` skips the leader (and its shadow) while FPV_ACTIVE, since its sprite, a 38-unit billboard 8 units ahead of
  the eye, would fill the view. *The soft reset:* `s1st_frame_irq` resets on the pad word 0x0F00 (A+B+C+Start) after 0x0700
  (A+B+C) while 0x06021525 allows it; the game's reset function (0x060214C8) or the BIOS's (0x0600026C) goes to the title
  without the logo, so the logo copy that clears 0x060FC000-0x060FCAAF never runs: the wish 0x5A survived the reset, the title
  and the Load (real play, S3 scene 70, the phase-1 image): after the save loaded again the wish was still 0x5A. The soft-reset branch now
  clears FPV_STATE. *The 3D Control Pad:* `s1st_frame_irq` takes SGL's first peripheral record: id 22 (the 3D pad in
  analogue mode) sets 0x06023AC3 = 1 and keeps the stick's x / y at 0x06023AC1 / 0x06023A90 (128 centre) and the next two
  bytes (the triggers, by the 3D pad's data layout) at 0x06023AC0 / 0x06023B14; with no D-pad bit held the stick also sets the D-pad bits past 63 / 0xC0 (the pad word
  0x1000 for the stick up, 0x8000 right). Measured in Beetle (emu/libretro_host.py `set_pad('3d')`): the stick walks along
  the view (up: the yaw, right: the yaw + 90 degrees), both with first person and without; the analogue triggers alone (no
  digital L / R) turn the view (L 0x6800 -> 0x40A8 in 20 frames, R back). *A story event at a load:* S3 scene 70 (FED89, the
  owner's Ch2 save SFORCE33_12) runs a question on arrival (flags 0x104, 0x116 and a scripted camera): B held + Y then sets the
  wish while first person stays suspended; it comes back when the field idles. *The black door picture* (phase 1,
  S3 scene 54 facing the exit cell (31, 18) from 64 units): SGL drew 0 polygons that frame (the VDP1 list holds only the
  system commands): at 64 units the view is a 42 x 30-unit patch, wholly inside the open doorway, and the floor at the feet is
  outside the view (with the eye 32 up and the view's lower edge 16 degrees down it meets the floor about 110 units out, beyond
  the door); beyond a room's door the map holds nothing. Backed 98 units further, 23 polygons: the doorway's side and the
  carpet, the opening still black. Not the drawn window (its near edge is 64 units behind the eye; the door's cells are in it).
- **The owner's FP1-FP3 (round 89; fpv2).** *Indoors and outdoors:* no map header bit tells them apart (above, "The battle
  camera"), so `tools/decomp/gen_first_person_view.py` classes every scene of each scenario's own table from the extracted data:
  a map with walk terrain in its cells is a battle map too (fields, plains and most towns), outdoor unless it is on the battle
  first person's indoor list (castles, caves, ruins); a map that five or more scene rows share is a generic interior (the HQ
  S3HONJ / S2HONJ / HONJIN, the church and shop S3CHUR / S2CHUR / MUCHUR); a still map (no terrain) that any of its scenes
  warps to one of those interiors from is a town; every other still map is a room. Counts: S3 93 outdoor / 76 indoor, S1 89 /
  84, S2 97 / 109, PD 13 / 17 (`data/first_person_view_scenes.csv`, with each scene's reason). The game reads the result as
  `fpv_outdoor(BANK_ACTIVE, GS +0x10)`, eight words a bank in compare trees. *A talk:* `x008_field` keeps the region word +20
  (`REGIONS[5]`, the talked actor | 0x1000) set while `x008_talk` runs, and a message talk sets flag 0x137 (the debug camera's
  "keep the camera's own" bit) before `x002_cutscene_in` (which sets 0x116) and the talk's camera (0x10C); a talk whose event
  is a scene function sets neither 0x138 nor 0x137. The camera's yaw can move under the talk's camera, so the view's yaw is
  held at 0x060FC4FE for the talk. *The sky:* X003's `x003_fp_sky` table (the back screen one colour a line) works in the field
  as in a battle; the field has no battle kind, so the day sky.
- **Round 92 (fpv3): FP6 examining, FP8 the night list, the text boxes.** *Examining:* `x008_field` sets the region word +24
  (`REGIONS[6]`, the examined cell's code; from a facing press of the talk button or the field menu's Search) around
  `x008_examine`, as +20 around `x008_talk`; `x005_fp_input` keeps the view through it like a talk (FPV_ACTIVE = FPV_TALK, the yaw held) unless a
  scripted camera flag (0x10C, 0x10D) is set (an examine whose event is a scene function runs a story). *The night list:* FPV_ACTIVE
  bit 2 (FPV_NIGHT) is set by `x005_fp_input` while `fpv_night(bank, scene, flags)` (`decomp/include/first_person_view_night.h`,
  generated from `data/first_person_view_night.csv` by `tools/decomp/gen_first_person_view.py`) holds: the scene is on the list and
  its story flag is clear; X003's `x003_sky_set` then takes kind 2 (the battle first person's night sky, half each channel of the
  day's) instead of 0. The flags: S1 0x38C (battle 12's won flag, 0x380 + 12: the Quonus mansion's Vandal) for scenes 85, 86, 90;
  S2 0x871 (set by scene 104's morning branch, "arriving by entry 10", X1STAMP.c:11545) for 104, 105; S3 0xC11 (set on entering
  Destonia harbour, scene 50) for 43, 44, 45, 47 and 0x3E2 (battle 0x62's won flag) for the Maya village arrival scene 99 (scene 93 is
  the village after the battle). Scenes are the screenplay workbooks' numbers (= the scene table's rows). FNKA01 (44, 45) counts
  as a town by the owner's FP7. *The text boxes:* `x022_say_keep` places a line by the speaker's screen point (`x022_say_point`: the
  object's centre x, y less +24, z through the camera, from the middle (160, 120)): the box's centre 32 + half its height above the
  point when the point is in the upper half of the screen (y <= 119), below it when in the lower half, kept 8 from the sides and 20
  from the top and bottom; the portrait 64 to the side away from the middle, 48 beyond the box. Per line, by the speaker's
  position, nothing fixed (a line passes a speaker's id with 0x1000 / 0x2000 to force the portrait's side).
  *Proof (owner's saves, 5 Dec):* S3 Ch1 scene 44 night bit and examine hold, S2 Stump scene 105 night + examine of a message cell hold, S1 Quonus scene 86 and S3 Maya 99 night bit; story-function examines suspend the view by design. *Text boxes in first person:* the box and portrait are placed per line from the speaker's projected point (`x022_say_place`), so the placement logic is unchanged; but the talk keeps the yaw held and the speaker (26-34 units ahead) is not in the frame, so the box sits at the top/bottom clamp with nothing covered, and the speaker is not shown. No box covers a visible speaker; no change made (owner item: aim the view at the speaker during a talk).

## Spell slots, phase 1: `OPT_SPELL_SLOTS` (5 Dec 2026, branch spell-slots-1; the owner's SS1-SS13, DECISIONS rounds 85-89; catalog mods/spell-slots.json, planned)
- *What a unit's spells are, measured:* the record (0x06033BE0 + 0xB0 * u, `x002_record` X002 export 11) holds four {id, level} pairs at +0x24 / +0x26 / +0x28 (personal, written by the learn tables: X031 / X033 and X002 export 40) and +0x2A / +0x2B (the weapon spell, rebuilt by `x002_recompute` 0x0602A1B0 from the worn weapon's item modifier kind 17: item rows 0x0602D54C + 24 * id, modifiers {kind, value} at +14 + 2j; the value is a weapon-spell row at 0x0602F734, 5 bytes {spell, level by weapon skill level 0-3}). Every reader indexed +0x24 + 2k for k 0-3 itself: the battle menu (X007 `player_turn` count loop and `x007_entry_reach`, entry k = slot k), the field magic and panels (X008), the spell picks (X011, X021: empty slots kept as entries, only byte-3 spells skipped), the status magic page (X017 `x017_counts`, page_magic, `x017_page_desc`: packed, empty slots left out), the HQ faces (X026, the PD's X026), the level-up lines (X014, X008, the battle skip's overlay). The AI (X012) and the class change (X031 / X033) read the three personal slots only.
- *The accessor* (`decomp/include/spell_slots.h`): slot k 0-7 of unit u: 0-2 personal, 3 weapon, 4 class (a generated compare chain by class id, `data/spell_slots_class.csv` -> `spell_slots_class.h`, `tools/decomp/gen_spell_slots.py`; empty now), 5 accessory, 6 Merchant, 7 Skill. 1ST HELPERs (1ST is resident for the whole game, so wherever a reader runs; the accessor was X003's until 5 Dec 2026, +248 bytes there, which left FIRST_PERSON no room: `fitcheck ALL --with SPELL_SLOTS,FIRST_PERSON` over by the whole 15,104): `s1st_ss_slot` 0x06018090 (id | level << 16, 0 for an empty slot, a monster's slot 4-7 or k > 7) and `s1st_ss_list` 0x06018108 (the eight {id, level} by slot and the filled count), both in the dead tail of the sound library's `sl_cmd09` (0x06018000, command 0x09: slot 344 bytes, its C 144; the original is one unoptimised function, its disassembly shows no entry or table inside it, `slot_refs.py` lists no pointer into its slot, and its C holds no switch). The second is longer than the tail left and keeps its address through a jump to a free part (hybrid.py --pack, the relink), as X003's `x003_spec_in_list` does. `x002_record` (X002 export 11, 0x0602A084) is called from 1ST as X003 called it: every reader has X002 loaded. Readers use `SS_ID / SS_LV (unit, r, k)`: with the switch off the original `+0x24 + 2k` expression (the build byte-identical), with it on the HELPER call. On the PC (runtime switches, both branches compiled) a reader without a record passes `(u8 *)0`.
- *Reader policy in phase 1:* the menus, panels and HQ faces keep drawing four boxes (`SS_SHOWN` 4, slots 0-3) until phase 2's 2 x 4 grid; the status page's packers read all eight and keep the first four filled; the level-up lines read the gains word's slot through the accessor. Not converted by design: X012's AI, X002's learn, X031 / X033 (personal slots), the scene C (S2 x1btl219, the PD's scene libraries: left as they are).
- *The accessory spell:* `x002_recompute` clears slot 5 at its start and, for an accessory's modifier 17 (the worn accessory: k == 1 in its loop over the two worn words), stores the row's spell at one of the row's four levels (`ws[1..4]`, the levels for weapon skill 0-3; an accessory has no weapon skill) picked by the wearer (SS14, 5 Dec 2026, the owner's "character level instead"): record +0x13 (level; a promotion's `x031_set_class` resets it to 0 and runs the 0 -> 1 level-up, so a promoted character starts again at level 1) and the tier of the class (`CLS_GT31` P1, `CLS_GT71` P2): unpromoted below 10 breakpoint 1, from 10 breakpoint 2; P1 below 10 breakpoint 2 (the church needs level > 9 to promote, so everyone passes level 10 unpromoted; X1BTLAHL's silent promotions are at 10 / 20), from 10 breakpoint 3, from 20 breakpoint 4; P2 always `SS_ACC_P2_BP` (spell_slots.h, 4; the owner's sheet recommends the fourth). A 0 level at the breakpoint falls back to the highest non-zero below it; none at all: no spell. The level follows level-ups and promotions because `x031_level_up` and `x033_level_up` both end in `x002_recompute` (X002 export 36), as does equipping. Weapon spell, record and the rest of the result unchanged (tested).
- *Where slots 5-7 live:* the record's extension, 3 pairs {u8 id, u8 level} a character, 60 x 6 = 360 bytes at 0x06020B04-0x06020C6B in 1ST's relinked room (docs/RAM_SLACK.md): `banks_build.spell_slots_ext()` hands it to `relink_modules.HOLE['1ST']` (a third element: reserved, zero-filled, the end check expects zeros); the build stops when 1ST does not relink. 1ST loads once, so the bytes live through every scene and the ending. In the switch-off relinked image the range is 1ST's nop fill (0x0009 words: free space, measured in the off image after a load). First chosen at 0x060211BC (the 424-byte gap between islands 0x06020D3C-0x060211BC and 0x06021364 in an earlier map): the Definitive keeps `sys_irq_handler_set` (ORIG 0x060211BC) pinned in place there (fit1: "pinned functions or islands overlap"); 0x06020B04 ends at the island 0x06020C6C and has no pin, jump or island in any of 15 relinked manifests checked (S1 / S2 / ALL of five fitchecks: plain, sync, debug, other branches). The skill tree's 544-byte block does not fit next to it: it needs its own range. Phase 3 saves slots 6-7 and clears them at a new game; moving the extension is SS_EXT_AT alone.
- *Proofs:* `tools/decomp/spell_slots_test.py` (sh2emu; since the accessor moved to 1ST its switch-on side writes the two helpers' bytes, SS_SLOT_AT to SS_LIST_AT + 128, from a relinked 1ST.BIN: a packed 1ST doesn't build without the relink; seven real states: on vs off equal for every character's eight slots, the list, the recompute, counts and page_desc; then a labelled SYNTHETIC plant on Synbios: an accessory modifier, a Merchant and a Skill pair, a test class row: each reaches ss_slot, ss_list, x017_counts and x017_page_desc); fitcheck S1 S2 ALL `--off --ident --with SPELL_SLOTS` FIT (35 switch-off modules equal the baseline, PC compile ok); `emu/spell_slots_play.py` (the Definitive built the owner's way with and without the switch, the owner's saves continued, the seed set equal after the load, 6,000 frames of lockstep's auto + monkey input): Sc3-Ch4 SFORCE33_05 (scene 19, a battle with combats) identical apart from timing (172 / 175 logic states, frames 117 and 4964 a frame apart), Sc3-Ch1 SFORCE33_02 (scene 44, field menus, the item menu) identical (46 states). `emu/range_watch.py 0x06020B04 0x06020C6C` over the second run: writes only by the BIOS at power-on (pcs below 0x3000, from frame 9: RAM clear and 1ST's load) and by `x002_recompute` (pc 0x0602AB4A, 1,125 writes: slot 5 cleared per recompute); no slave or DMA read. *Pitfall found:* the image's 1ST is not `relink`'s but `high1st`'s (banks_build's DIR_1ST step: its own relink_modules process with BANK_DIR_HIGH), which had no hole: the first image held 1ST's nop fill there, free by chance; `relink_modules.py build --hole MODULE:ADDR:BYTES:zero` now carries the reservation into it, and the data-only builds refuse the switch.

- **Blacksmith Temper, round 92 (5 Dec 2026, bst2)**: (BS11) selling: `x023_sell` keeps the item word (`word`, kind = word & 0x1FF) and `x023_sell_old` / `x023_item_info` (mode 1, called with the whole word from the list's redraw) apply `BS_SALE(w, p)` = 3/2 of the standard price p (3/4, or `SELL_PAID`'s share with Items retain value, rounded down first; capped at 999,999) for a word with bit 12. (BS13 B) `x026_deposit`: after the depot-full check a tempered word asks `x026_question(BS_STORE_MSG 0x821, 0x73)` (shared line `bs_store`, weapon-type name 0x81B + 6); yes clears the slot as before (kind stored, mark lost), no ends the pick like a refusal. Give / trade copy the whole word (x002 give path), so the mark stays. (BS14) `x017_item_marks`: with BLACKSMITH the "E" block is not drawn and the sparkle is always the top left 8 x 8.
- **Blacksmith Temper, round 93 (6 Dec 2026, bst3)**: (BS16) no green name, the sparkle on every item icon drawn from an item word. One shared
  helper in the resident 1ST, so every module (field, shops, HQ, battle, battle preparation) reaches it at a fixed address: `s1st_bs_sparkle(buf,
  word, cg)` (decomp/s3/1st.c, `HELPER(0x06018DB0)`, 88 bytes) in the dead tail of `sl_cmd10` (0x06018D78, decomp/s3/1st_sound.c: the sound
  library's command 10, never called on S3, its C 52 bytes; room 0x06018DB0-0x06018EE0, no pointer into the slot in the 591 binaries scanned).
  For a word with bit 12 (`BS_TEMPERED`) it decompresses the Confuse spell's icon (`BS_SPARKLE_SPELL` 0x0D: `MEM32(0x06068030)[0x0D] + 0x12A48 +
  cg`) into a 576-byte buffer on its own stack (no shared scratch, so any screen can call it) and lays the top-left 8 x 8's non-zero bytes over the
  24 x 24 icon at buf (24 bytes a row). `blacksmith.h`: `BS_SPARKLE(buf, w, cg)` = a `CALLF` to it; cg = `BS_ITEM_CG` 0x002D0000 (the field's and
  battle's ITEM_CG.DAT), the battle preparation passes its own copy 0x002E0000. Callers (each drawn after its own marks, so the sparkle lies over an
  "E"; sizes switch on vs off): X017 `x017_item_marks` 0x0608A9E0 (status screens: its inline sparkle and the scratch 0x060BE6C0 replaced, 0x88 vs
  0xA0) and the green blocks of `x017_worn_view` / `x017_items_view` removed (both now equal to switch-off); X021 `x021_broken_mark` 0x060694E4
  (field item menus, X021's four icons over its frame: +16 bytes); X011 `x011_broken_mark` 0x06069544 (the battle menus' item icons: +16); X008
  `x008_icon_mark` 0x0605A3EC (X008's four icons: +20); X023 `x023_item_list` 0x0607C724 (shop slot pickers: +16); X024 `x024_item_list`
  0x0028D330 (church: +16); X026 `x026_item_list` 0x0607C5F0 (HQ deposit: +16) and `x026_broken_mark` 0x06078C40 (the party screen's worn items,
  via `ICONS_OF`: +16); X027 `x027_item_list` 0x0607ADF0 (the smith's slot pickers: +16); battle preparation `icon_set` (decomp/s3/bprep.c: the
  item word now passed in; +20). Not changed: lists drawn from kinds only (shop buy lists and deals, the depot: no tempered word can be there), X032's item icon menus (nothing calls them), the debug shop scene X1SHOP_T, X023 / X024 / X027's dead `icons4` copies, and PD's
  standalone pd/x026.c and pd/x032.c (no Temper there). The shops', HQ's and smith's slot pickers keep their "E" on a worn usable item, so a
  tempered worn weapon shows the sparkle over the E's top-left corner there (the status screens dropped the E in round 92). Text: the name is
  drawn in the screen's usual colour (no X003 colour 4).

## One unit per cell: where the battle engine assumes it (code read, 7 Dec 2026, shc1; plan Work/runs/agents/2026-12-07_shc1_plan.md; S3 addresses, the same functions in S1 / S2 / PD)
- **The occupancy map** is a 64 x 64 byte map (`OCC`, the pointer at 0x0607B9F0; index y * 64 + x): a unit id (characters 0-59, monsters 0x80-0xBB) or 0xFF. `x012_occ_clear` 0x06072FBC fills 0xFF; `x012_occ_add_side` 0x060730FC writes each live unit of a side (record +0x7C x, +0x7E y; `x012_side_units` 0x060747EC: HP above 0, front +0x98, on the field +0x99, side +0x97) with a plain store, so a second unit on a cell **overwrites** the first (a large unit, +0x45 bit 2 or 5, writes its other cells too: `x012_occ_mark_big` 0x06073218, `x012_occ_mark_diamond` 0x060732E0). `x012_occ_build` 0x06072FF8 calls it per side by mode (3 every side but 3; 2 hostile; else own + allied). The readers: `x012_occ_get` 0x060731D4, `x012_collect` 0x06071AEC (the range collector behind exports 13-16: weapon, spell, item, adjacent) and `x012_list_spell_targets` 0x06072438 (areas); each reads ONE id a cell. Battle scripts reach it through exports 54-56 (about ten S3 scene files call `occ_get` / `occ_build`).
- **Movement does not use the map.** Allies never block a mover: only hostile units' cells get the blocked bit (attribute map 0x060B6000, bit 0x80 of the low byte) from `x012_block_hostiles` 0x06074468 (via `x012_block_units` 0x060743DC and `x012_block_big_monsters` 0x0607459C) around the flood fill in `x012_unit_move_range` 0x060736A0 / `_free` 0x06073740 / `x012_move_range_at` 0x060737E0; `x012_unit_path_costs` 0x06073868 blocks side 9 only. So a unit can already walk THROUGH allies; what stops two units sharing a cell is the check at the END of the move: the player's `x007_player_turn` 0x06057418 counts the other live units of its side whose record word at +0x7C, masked 0xFF00FF00, equals its own (x and y; the height byte and +0x7F are masked out) and refuses (sound 0x202) when any; the AI's cells come from `x012_cell_taken` 0x06072C30 (-> `x012_unit_at` 0x06072B48, any side) in `x012_best_attack_cell` 0x0607277C, `x012_best_ring_cell` 0x06072CCC, `x012_unit_move_to_group` 0x06075D0C, the wander / approach code (x012.c 3236, 3264, 5333-5341) and `x012_tile_is_free` 0x060753FC (deployment: `x012_place_unit` 0x060755A0, `x012_random_place` 0x06076058, reinforcements 0x06076968; X019's rows).
- **Cell lookups by loop over the units** (no map): `x007_unit_on_cell` 0x0605C2E8 (first match; used by `x007_neighbours_handled` 0x0605C3C4 for the scene's handler table), the free look's pick in `x007_map_look` 0x06058EB8 (characters 0-59 then monsters 0x80-0xBB, the first with HP on the cursor's cell), `x007_units_list` 0x06059998 (all live units of the front; Z steps through it), `x007_partners_update` 0x06055EB8 (friendship markers: |dx| + |dz| <= 1 or 2, so a distance of 0 counts), `x007_action_subject` 0x060572EC (a Rollie-type check: a monster at |dx| + |dy| == 1). X013 works on ids and distances only: `x013_in_reach` 0x06085DC8 (support partners within n: 0 counts), the land effect from the unit's own cell (x013.c 1133, 1952).
- **Reach includes the unit's own cell.** The diamonds (0x0607B97C) are filled: radius 0 is 1 square, 1 is 5 (the centre and four), 2 is 13, 3 is 29. `x012_collect` takes the far diamond less the near - 1 one, and for a melee weapon (row +5: far 1, near 1) near - 1 = 0 excludes nothing, so the own cell is in the list (its occupant, the unit itself, is dropped from the list and put last). A second unit on that cell would be listed as an ordinary target at distance 0. `x012_weapon_reach_ring` 0x06072984 (export 21: the counter, `x013_counter_roll` 0x06082DDC, and the ranged-scene tests x013.c 2637 / 3293 use it) returns ring 1 for dx = dy = 0 with a melee weapon, and -1 for bows (near 2: the near - 1 diamond holds the cell). Weapon reach in the data: 1-1 (swords, axes, rods, lances ...), 1-2 (knife, spear, anchor, tomahawk, one 1-3), 2-2 / 2-3 (arrow, quarrel, shell, shuriken).
- **Drawing**: a unit is an X005 object (X007 `x007_unit_obj_create` 0x06054E44; kind 1 sprite, `x005_obj_draw` 0x0603DD30): x +12, y +16, z +20 in 16.16 (a cell is 0x200000, a height step 0x20000, the cell's centre +0x100000), the ground height +80 where the shadow is drawn. A flyer (movement type +0x51 5 or 6) has +93 = 21 (follow the ground, bob, no slowing) and +76 the bob's size (0x80000 / 0x40000); the VM (`x005_vm_task` 0x0603E2C8) moves y by the ground's CHANGE (`py += g - old ground`), so a constant lift added to +16 stays while it walks (`x007_unit_walk_path` 0x06059820 passes the current +16 as the target y). Sorting is SGL's z-sort of each sprite's origin (buckets 0x060D0698): two sprites at one x / z differ only by y. `x007_units_sprite_mode` 0x06058764 sets the target highlight by unit.
- **Record bytes**: +0x7C x, +0x7D height (set from the map's high byte at every step), +0x7E y, **+0x7F never read or written as a byte** (21 word reads mask it out) and **not saved** (SAVE_FORMAT: "zero"); +0xAD likewise. The battle save keeps +0x7C-+0x7E, +0x80-81, +0x98-99 and the status bytes +0x9B-+0xA2, +0xA4, +0xA5, +0xA7-+0xA9, +0xAC. So a layer kept in +0x7F would be lost on a suspend save; a layer derived from cells (an Overhead flyer = the flyer sharing a cell with an ally) or kept in a status byte survives.
- **Death** drops a unit out of every rebuild at once (HP 0 excludes it from `x012_side_units`); `x007_units_warp_out` 0x060561D4 frees its object; its record keeps the old cell. **The turn order** (`x007_turn_order` 0x06056B18) and **the combat scene** (X014 loads the two units' models by id; the stage comes from the battle, not the cell) never look at cells.

## Friendship types: storage, application, merging slot 2, a friend's resistance (code + data, 7 Dec 2026, branch notes-frn1; research only, nothing built)

Owner's report: `Work/reports/friendship_types_2026-12-07.md` (the owner's SKL3 and SKL4).

- **Storage.** X013's table of two signed bytes per id 0-59 (S3 `0x06087278`, PD `0x06087154`, S2 `0x06087390`, S1 `0x06087484` with 24 ids), 120 bytes, followed at once by the value rows from `0x060872F0`. Disc data (not saved); the only reader is `x013_support_types` (export 7, `0x06086428`: the non-zero bytes, a 0 after a lone type, then -1; 0 above id 59). `x013_gives_support` (`0x060862E0`), `x013_support_band` (`0x06086318`) and `x013_pair_support` (export 6) go through it, as do X017's status page (`x017_page_part` case 2, text `0x176 + type`) and friend page (`x017_page_friends` cases 2-4). Buffers are sized for two entries everywhere: `t[3]` in three X013 functions, `sp[4]` in three X017 functions, `w[4]` in X007's `rf_guard_pick`.
- **Data (S3; PD differs in Jane only, slot 1 = 3).** 13 distinct rows over 60 characters: 5 pairs (11+12: Grace, Uryudo, Gracia, Isabella, Primula; 10+11: Irene, Kahn, Hera, Unoma; 3+10: Hagane, Murasame, Hazuki, Jubei; 9+12: Penn, Penko, Pendolf; 2+10: Jade; the lower id is always first), 7 single types (1: 8 characters, 2: 9, 3: 6, 7: 6, 8: 7, 9: 3, 10: 2 = 41), 1 empty (Rogan, Jane). S1's and S2's tables have the same five pairs (12 distinct rows). Value rows are shared by type: 1, 4, 5, 7 = 5/7/10/15; 2, 8, 9, 10, 11, 13 = 15/17/20/25; 3 = 3/4/6/8; 6 = 1/2/3/4; 12 = 1/1/2/2; 0 and 14 = 3/5/7/10. Thresholds `0x06087270` (all scenarios) 0, 10, 20, 30, 45 points.
- **Application.** `x013_support_bonus` (`0x060863E4`) is 0 off the party side, else the type's row at `x013_best_partner`'s level (`0x06086368`: over j 0-59, `x013_gives_support`, `x013_friend_level` above 0, `x013_in_reach` 1 cell or 2 at level 4, heights within 64; the best level wins, no stacking). Dodge (9) does not use its row (1 in 16/8/6/4 in `x013_hit_roll`); Counter (10) adds a flat 20 at any level; Magic Defense (11) is added to the resistance in `RESISTED` for every element in formulas 0 and 1.
- **Merging slot 2 into slot 1 (the owner's SKL4): possible.** Five packaged ids (suggested 25-29, above Restored Friendships' 15-24) in slot 1 of the 17 pair holders, slot 2 zero and free for the Skill Tree's D type. A stored id gives type T when it equals T or T is a component: a compare chain in `x013_gives_support` (about 86 bytes) and `x013_support_band` (about 104), a display-type map for export 6's value (about 24), the shared test (about 78), as stand-alone `-Os -m2` compiles (estimates). X017: the status page prints two lines for a packaged id (`0x176 + id` would hit unrelated texts); the friend page's `m = 14..18` pair mapping becomes a five-id map and the slot 2 type prints as a second line. No buffer changes (a character still gives at most two entries); X007's Guard is unaffected (no pair holds 13). 11 of the 32 Skill Tree friendship-type holders have two types today; Gracia's D (Luck) duplicates her pair's Luck.
- **A friend's elemental resistance (SKL3): possible without a new type.** `x013_friend_resist(target, e)` in place of `x013_rf_resist` at `RF_ADD_RESIST` (the `RESISTED` macro and `x013_special_damage`): over j, the giver's amount for element e (a 7-byte row per character, from the Skill Tree's state), then friendship level above 0 and reach as any support (about 132 bytes stand-alone); Earth (element 0) allowed. It is not on the MAGIC page and not in X012's estimates (both read the record). It takes out Restored Friendships' 17-24, `rf_levels` for them, the names and X017's words.
- **Room.** X013 about 684 bytes spare in the Definitive layout (spell pack 250-350); X017 about 1,200. Cart-only parts: slot 2's content and the resistance rows come from the tree's state; the ids and the code are disc code and belong in the Skill Tree's switch.

## Lasting spell areas: where a rule, a tint and a particle can hook (code reading, 7 Dec 2026, branch notes-lma1; PLAN ONLY, nothing built)

For the owner's Miasma, Snowstorm, Thunderstrike and Nightfall (SPL11, SPL12, SPL14). Plan: `Work/runs/agents/2026-12-07_lma1_plan.md`. Read from `decomp/s3`; none of it run except the mock picture below.

- **The turn-end hook.** `x007_battle` (0x0605A1D0) calls `x013_export4(u)` = `x013_turn_end(unit)` (0x06080F20) at its `after:` label, once a unit's action is done (also for a sleeping unit: the sleep test jumps to `after`), when the unit has HP > 0, not every boss is down and the action was not Egress. `x013_turn_end` runs `x013_hp_regen`, `x013_mp_regen`, **`x013_poison_tick`** (0x060810B8) and the status counters. The poison tick is the model for a lasting area: record +0xA3 > 0, damage from `x013_status_damage` (0x0608168C: max HP x 15 %, 30 % above 4), the unit's name and the number as message arguments (`x003_text_param`), `x003_say(0x919, 0xA0, 0x98, 1)` on the map (no combat scene), HP taken (`x002_hp_add_export` with the PD fix, else `U_HP(r) -= d`), at 0 HP message 0x918 and `x013_ko_friendship(unit, 0)`; the fall itself is `x007_rest_fall` after it. A unit whose turn is skipped by the counter at record +0xA5 (`q[0xA5]--; goto next`) never reaches it (so would not be hit either). A unit's cell is record +0x7C (x) and +0x7E (z), `U_MAPX` / `U_MAPZ`.
- **The round.** `x007_battle` `loop:` (0x0605A1D0): when the turn list is used up (`TURN_CUR == -1`, GS +42 the index, GS +44 the s16 list ended by -1; id 60 ends a round) it runs `x007_front_change` (0x06056D68), counts the round (`GS[0x11F]++`, held to 100, only when the current front GS +0x101 is the group's own front GS +0x102) and rebuilds the order with `x007_turn_order` (0x06056B18). A new battle clears GS +0x11F and the order; a resumed one (flag 0x109) does not. GS +0x120 + (battle & 127) keeps the round count of each battle.
- **Frozen Feet.** `x013_status_64(x)` (0x06085D00) lands status 64 (+0xA9) only when the terrain nibble at the unit's cell (`x012_terrain`, the map word at 0x060B6000 + 2 (z x 64 + x), & 15) is 11 unless forced (x = 1), never on movement type 6 (5 and 6 with `OPT_PD_FLYERS_STATUS40`); terrain 11 occurs on no map of any disc (the earlier note above). The tweak SNOW_FREEZE (`x013_snow_freeze` 0x06084C5C, `x013_snow_target` 0x060805AC, `x013_snow_tex` 0x06081870, `snow_textures.h`) forces it for an ice spell (spell row byte 2 = 2) or ice special that did damage, on a non-flier whose cell's texture (the grid at *0x060489AC: 16 x 16 blocks of 4 x 4 words, texture in the low byte) is in the map's snow list. A Snowstorm area is a second way to say "this cell is snow": one more test in `x013_snow_target`.
- **How a map cell is drawn.** The view window is 8 x 8 blocks of 4 x 4 cells (`x006_block_places` 0x060477D0, `BLOCK_PLACES` *0x06048960, 10 bytes a block), each cell one polygon: attribute record 12 bytes at `CELL_ATTRS` (*0x060489B4; `x006_view_attrs` 0x0604796C sets +4 mode 0x142C, or 0x142E in refresh mode 1 for cells outside any range kind, +8 the texture slot `x006_cell_textures` 0x060476DC gave it, +10 the flip bits, +1 the sort 70 / 127), and four RGB555 corner colours at `CELL_COLOURS` (*0x06048964, 8 bytes a cell). Those colours are the Gouraud shade: neutral 16 per channel, each 0-31; VDP1 adds (colour - 16) to the texel. `x006_gouraud_build` (0x0604716C) lights every corner from the light table (`LIGHT_TAB` 0x060488D6) into `GOURAUD` (*0x06048998, 64 x 64 cells x 8 bytes); `x006_map_colours` (0x06046920, each frame from `x006_frame`) copies it into `CELL_COLOURS` when the window streams (0x060489DC) or a map model's light changed (0x060489A9), runs the tile shading (`x006_shade_tiles` 0x06046F44, or `x006_ring_step` with the Magic Range option) and then **writes each corner's `SHADE_RGB[shade]` over its colour** unless the entry is 0xFFFF. A corner's shade is the count of range tiles round it (the tile kinds at `TILE_KINDS` *0x060489E4 = the range map 0x060B9000: 0xFF none, 1 move, 2 reach, 3 the spell ring); bands 0-9 move glow, 10-19 reach glow, 20-29 the spell ring (`MR_RGB`); the glow's level pulses with `PULSE`. So a per-cell colour tint exists and is the game's own method for the range display; it replaces the light colour of the corner, it does not add to it.
- **No particles on the map.** The engine's particle drawing is in X014 (the combat scene): 64 falling 4 x 4 flakes (`x014_particles_init` 0x0608FF70, `x014_particle_new` 0x0608FEA4, `x014_particles_draw` 0x0608FFD4: world x / y / vx / vy / depth / ground, each a VDP1 sprite command drawn at a depth, only with the switch byte 0x0609D11A set) and the status effects' sprites through `x014_spreff_new` (`x014_rise_new` 0x06092164 for sleep, `x014_drop_new` 0x060922E8 for charm, `x014_dot_new` 0x060921F8). **Poison in X014 is a tint only**: `x014_fx_A3` (0x0608D064) sets the model's light ramp to 9 (`x014_model_light`; ramp 9 holds green-only entries (0, 16, 0) in the ramp table at 0x0609A91C + 4 k), no particle is attached to it. The map has no weather or status drawing: X005 draws objects (80 x 0x74 bytes at 0x060FA000, 64 sprite instances), ground quads (`x005_ground_quad` 0x0603D664: a cell's four corners projected with `s1st_C9F4` into a VDP1 command and drawn with `s1st_05544` at the deepest corner's depth + 0x800000, for the unit shadows), the cursor and ground markers (`x007_ground_obj_create` 0x06055558, `x007_ground_draw` 0x06055934). Scenes (cutscenes) add their own particle tasks as X005 objects (X1SINKO's ice particles: ENGINE_NOTES "X1SINKO's ice particles").
- **Draw budget.** SGL refuses a model or sprite once the frame's count passes 1,500 (1ST 0x06009964 sprites, 0x06016F76 models; the count is checked before each, so it can end above 1,500). A battle map shows up to 8 x 8 blocks x 16 = 1,024 cell polygons; units, shadows and the cursor come on top: about 400 are left in the worst frame (NOT measured; the busiest battle map's count per frame is the first measurement in the plan). Free VDP1 texture space in battles: 23-189 KB (earlier note "Free VDP1 texture space").
- **A battle suspended and resumed.** The save holds the game state (0x1A0 bytes), the event flags (0x200), the 60 monster records verbatim, and the characters' battle bytes (SAVE_FORMAT 3.1: statuses +0x9B-+0xA5, +0xA7-+0xA9, +0xAC, +0xAF, the cell, the facing); a lasting-area table is in none of them, and the free event-flag bytes (0x1C0-0x1FF) are down to two (0x3D, 0x3F; 0x38-0x3A options, 0x3B-0x3C Difficulty Config, 0x3E Changing Weather). The unified save has a block list (`save_unified.h`: ids 1 storage, 2 campaign, 3 continuation; the Skill Tree plan takes 4): a new block is the clean home.
- **Mock picture (SYNTHETIC)**: `Work/reports/lasting_areas_tint_mock_2026-12-07.png`, the Magic Range Display's real battle-map pictures (`Work/analysis/magic_range_build_2026-11-15/priest_orange_*`, which show in the real engine that a coloured corner shade reads as a tinted cell) with the ring's tiles recoloured by adding the proposed offsets x 8 per channel. It is a recolour, not a render of the areas.

## Movement and height, measured from the code and data (mov1, 7 Dec 2026; the owner's SKL9-SKL12)

Full guide for the owner: `Work/reports/movement_rules_2026-12-07.md` and `movement_tables_2026-12-07.xlsx`. The code is in X012 (the same in S1,
S2, S3 and the PD: the factor literals 0x1CCC / 327 / 0x16A and the reach tables are byte-identical; S1's factor literal sits at 0x060707BA, S2's at 0x06070876, the
PD's at S3's 0x0607090E). New or corrected here:

- **The player is steered, not walked along a path.** X012 builds the cost map once (`x012_cost_fill` 0x06070AD8) and the range map from it (export 4
  0x06070EAC, 0x060B9000: 1 = reachable); `x007_unit_steer` (0x06054650) only tests three points ahead of the unit against the range map. The budget is never
  "spent". The AI and scripted walks use `x012_path_search` (0x0607134C) over the same cost map.
- **Budget and step costs.** Budget = current Move (+0x88) << 6 (`x012_unit_move_range` 0x060736A0). A flat step on cost 64 costs 57 (0x1CCC x 64 >> 13), a
  diagonal 81 (cost x 0x16A >> 8 first): Move m takes floor(64 m / 57) flat steps (Move 9 takes 10, Move 15 takes 16). The cost nibble x 32 is the terrain cost: 2 = 57,
  3 = 86, 4 = 115, 5 = 143 per step, 1 would be 28. Equal to the budget is allowed. Hostile units' cells, 0x80, are blocked by `x012_block_hostiles` (0x06074468);
  allies are not blocked (they cannot be stopped on); flyers are blocked by enemy units too.
- **The 0x40 climb flag is a CELL attribute, not a movement-type property** (`a & mv & 0x40`, destination and current cell, `x012_step_cost` 0x060709C4). The sheet's
  SKL12 text "allowed only for movement types marked for it" was wrong; no class or type has such a mark. Ground limit: up 9, down 17 (`x012_cost_table_build`
  0x06070844); flyers and Floating (+0x51 5 and 6, mode 1): up 65, down unlimited. Factors: ground up 16 d^2 + 327 d + 7372, down 8 d^2 + 114 |d| + 7372, flyers up
  2 d^2 + 352 d + 7372, down 2 d^2 + 41 |d| + 7372; the table is rebuilt at every fill (a per-unit version is cheap). Height units: 16 = one cell.
- **Real maps** (S1 33, S2 31, S3 30 main battle maps, PD 1; about 890,000 neighbour pairs): 31 % / 23 % / 42 % of steps change height, 1.6-2.7 % are blocked by the limits,
  an average step costs 1.037 / 1.028 / 1.055 x flat. The commonest wall is 16 units (S1 1,693, S2 1,382, S3 770 steps up), then 24 and 32. Cliffs: grey mountain 10 % of
  the steps onto it, brown mountain almost none. Cells with the flag: S1 61, S2 25, S3 64, PD 0.
- **Battle tables.** Rows of battle_terrain: S2, S3, PD battles all carry the same table; S1 differs only in sand (kind 11 impassable); S3 X1BTL320 gives kinds
  1-13 cost 2 / 15 % to every type, X1BTL325 opens kind 15 (cost 2, 30 %) to every type; slot 37 (`sc_terrain_costs` 0x06062264) refuses kind 12 to units with +0x97 = 0
  and kind 13 to the others. Kind 7 (the community's "desert") is S1 Storich South Desert but also S3 caves and ruins; kind 11 is S2 Elbesem Road only (443 cells);
  kinds 14 / 15 appear in S1 Train Roof (402), S3 Dormant Volcano (253), S2 Elbesem Road (39).
- **Land effect.** Only `x013_attack_damage` (0x06081E0C) uses it: damage = max(attack - defence, 0) x (10 - LE / 15) / 10 in integer maths, so 15 % is x 9/10 and 30 %
  x 8/10; spells and special damage are not reduced. The hook only knows classes 1 and 2 (15, 30).
- **Height in combat.** Reach: `x012_collect` (0x06071AEC) needs |height difference| within the square's limit (radius 1: 18; radius 2: 38 straight / 44 diagonal / 47
  neighbours; radius 3: up to 56). Dodge (`x013_hit_roll` 0x06082F64 by `x013_height_class` 0x060819D4): 1 in 16 / 8 / 6 for a defender 11-30 / 31-50 / over 50 above the attacker, and
  **a defender more than 30 below also counts as class 1** (1 in 16). `x013_height_hit` (0x06081928) is calculated and never used.
- **For the terrain skills.** The hook to change is after `scene_hook37(unit, COST_TABLE)` in `x012_move_range_from` (0x06073560; call 0x06073628): one place per disc's X012, used by
  every fill (range, AI, display). The path trace (`x012_cost_follows` 0x06071770) re-reads the global cost and factor tables of the LAST fill: a per-unit table makes the
  fill-then-trace pairing a rule that must hold (not audited for every caller).

## Spell list, shared ids and the Bulzome golem's boulder (7 Dec 2026, branch notes-spl31, research only)

Report: Work/reports/spell_list_2026-12-07.xlsx and .md; generator tools/data/spell_list_report.py (reads the data CSVs and the owner's Book2 at run time).

- Per id: spell row +0..+3 (target, kind, element, formula; X002 0x0602F16C, 20 bytes, `x002_spell_row`), effect slot (`x014_effect_slot` 0x06098F28, `table[(u8)code % 74]`), icon, name/description text, learn data, AI kind classification, and about 58 id-keyed spots in X013/X012 (divide-damage list 0x060871EC, Soul Steal, Blessing 0x46 -> 0x49 on an enemy, summon voices in X045).
- Per level: range nibbles, area (1-4), MP, power; Drain, `x013_cure`, `x013_confuse`, `x013_stat_up`, `x013_move_luck_up`, `x013_max_up` read the level; `x013_fx_code` 0x06086978 maps {id, level} to an effect code through 45 rows at 0x06087A58 (PD 49), so each level of a stacked id can have its own effect block.
- Stacking is safe only for item uses (row +22/+23 name spell and level) and scene-scripted casts. `x012_castable` 0x0607349C casts every level 1..n a monster holds, so a monster cannot hold a stacked id.
- Merge candidates (M1-M9) are in the report; data-only: Egress/*Egress, Antidote/*Cure, unused Bubble Breath 0x23.
- Bulzome Golem (monster 0x77, Tremor L2 + Rockfall L1) in S3 X1BTL309: the "boulder" is Rockfall 0x32 L1 with a scene-built 1-wide rectangle target list (`btl309_ai` 0x06060604, `btl309_targets` 0x06060D44, `btl309_area` 0x06060EF0; range byte 0x88 is the hook marker) and effect block 66 (e66.c: camera, shake, orbit, target squash, multi-hit loop). No boulder object is drawn.

## What the enemy AI reads of a unit's values, and friendship bonuses (code reading, 7 Dec 2026, branch notes-xs9; PLAN ONLY, nothing built)

For the owner's XS8 (a Difficulty Tweak so enemies read post-friendship values). Plan: `Work/runs/agents/2026-12-07_xs9_plan.md`.

- **Enemies have no friendship; the question is about the party units they score.** `x013_support_bonus` (0x060863E4) returns 0 when `x013_team(unit)` is not 0, so only party units carry bonuses. "Enemies reading post-friendship values" means X012 reading a party unit's values with its bonuses on.
- **X012 reads little of a unit.** Record fields read through `x012_field_*` (record + 0x80 + off): +0x10 max HP, +0x13 level, +0x82 HP, +0x84 MP, +0x88 move, +0x97 / +0x98 side and class, the cell (+0x7C, +0x7E), statuses (+0x9F, +0xA1, +0xA4, +0xA8, +0xA9, +0xAF), +0x44, +0x51-+0x53 (movement type, AI rows). It never reads attack (+0x85), defence (+0x86), luck (+0x89), resistances (+0x8D..) or agility.
- **Weapon attacks: already post-friendship.** `x012_ai_attack_score` (0x06077048) gets the damage from X013 export 1 (stub 0x0608000C = `x013_attack_damage` 0x06081E0C), which adds the attacker's type 1 and the target's types 7 and 14 (defence), the same function the real hit uses. So the weapon damage and kill estimate and the HP-after score already include a party unit's Defence friendship bonuses (enemies' own bonus is 0). It leaves out (as the real hit does not need them) the hit roll (Dodge type 9, `x013_hit_roll`), the counter (type 10, `x013_counter_roll`) and the critical.
- **Spells: neither natural nor friendship.** `x012_ai_spell_score` (0x060770EC) scores the spell row's raw power (+7 + 4 (level - 1), split by the number caught for the split spells) against the target's HP; there is no resistance, defence or Magic Defense (type 11) in it (the note at x012.c "no check of the targets' resistance" for the AI's spell choice). The real damage subtracts the target's resistance + type 11 (+ Restored Friendships' elemental types), so a spell's estimate is the same for every target whatever it resists.
- **Status landing (branch status-caster-targets, not yet on main):** `x012_status_can_land` reads the record's luck (+0x89) for the Sleep / Charm / Dispel / Confuse rows. The game's `x013_luck_level` (0x06085BA0) is the luck plus type 12 (Luck) for characters, at most 9 (`x013_is_character` 0x06081474). This is the one check where a friendship bonus changes the answer today.
- **A post-friendship read needs**: for luck, a new X013 export `x013_luck_of(unit)` (about 16-20 bytes: record luck + `x013_support_bonus(unit, 12)` for a character, cap 9; X012 reaches X013 by stubs from 0x06080000, 12 bytes each, `x013_best_partner` has no stable address in the other scenarios) or the same arithmetic in X012 through a stub; for spells, a resistance read (record +0x8D + element, plus type 11 and the elemental types, i.e. `x013_support_bonus` too) and a change of `x012_ai_spell_score` to weigh it (a new behaviour, not a bug).

## Two units on one cell, P0 measurements (shc2, 7 Dec 2026; plan Work/runs/agents/2026-12-07_shc1_plan.md; note Work/runs/agents/2026-12-07_shc2_handover.md)
- **Room, measured** (fitcheck relink manifests, `banks/new_opt/relinked/manifest.json` of the 6 Dec fitchecks of bkx1, hqx1, spv1, fx1, gt1: `free` = the region's bytes not used by code, `room` = the end the code must leave for another file; spare = free - room). Switches off (`--off`, identical in all five runs and in S1, S2 and ALL): X012 free 9,014 (region 0x06070384-0x607B8E8, code ends 0x0607B48C: a contiguous tail of 1,116 bytes); X007 free 4,274, room 2,688 (S1's battle block, code ends 0x0605BB88 = the room's start), spare 1,586; X013 free 3,238, room 1,920 (S1's AI search), spare 1,318 (code ends 0x0608608C). With the Definitive preset's switches: X012 6,770 in S1, S2 and ALL (code end unchanged), X007 3,146 (S1, S2) / 3,094 (ALL) / 3,358 (ALL with the Synchronology) so spare 458 / 406 / 670, X013 3,170-3,214 (S1, S2), 3,146-3,190 (ALL), 3,422-3,466 (Synchronology) so spare 1,250-1,294 / 1,226-1,270 / 1,502-1,546. The numbers move a little with each branch's switches (bytes, not kilobytes). S3 and PD Standalones (no S1 reserve; the PD's X012 is byte-identical to S3's and X007 / X013 hold the same code: PD_STANDALONE.md): not covered by fitcheck; the packed S3 engine (tools/builder/data/codespace.json, 5 Dec) has X012 8,828 free (largest part 948), X007 4,236 (1,288), X013 2,744 (288). A new function must fit one part: in the relinked layout X012's tail is one 1,116-byte part, X007 has none (its tail is the room), X013's is 448-512.
- **The extras table (16 x 4 bytes = 64) fits X012's tail** (0x0607B48C-0x0607B8E8, data kept by the relink like X012's other tail data) with the new code (plan +250-400 bytes); it is rebuilt at each `x012_occ_clear`, so a module swap (X022 over X012 during a cutscene) loses nothing. The cartridge map (cart-all branch, `decomp/include/cart_map.h`, not on main yet) has CART_BATTLE 0x22422800 (6 KB, 4 KB used by 64 x 64-byte timed-effect records, 2 KB spare at +0x1000) as the alternative: not needed for 64 bytes. Nothing of it is saved: Overhead is derived from cells (record +0x7C-+0x7E, saved) and the Skill Tree's state.
- **Real Overhead-eligible case**: the owner's Sc3-Ch2 SFORCE33_09 (scene 11, battle 0x58): Thousand (id 47, class 57, movement type +0x51 = 5, cell (31, 36)) stands next to Gracia (id 31, class 52, cell (31, 35)); other flyer: id 49 (class 59, also type 5; Ch3 SFORCE33_06 has Thousand (29, 24) beside id 43 at (30, 24)). Save layout read: the original S3 file's character records at +0x35D8 + 0xB0 id, the monsters' at +0xC98. The names are half-width kana (id 47 = the Thousand name's bytes).
- **The occupancy buffer** (probe 08:00, original S3 disc, Ch2 SFORCE33_09, `D:/SF3Sync/runs/shc2/stack1`): a 4,096-byte map at **0x060BC000** (the pointer at 0x0607B9F0), outside X012. Between rebuilds it holds stale bytes, not the field: at the move phase every cell read "occupied", with 0xAD and 0x28 at the two units' cells, not their ids 47 and 31. So an occupancy read is valid only after the game's own `x012_occ_build`. The probe's two confirm taps on Attack cleared the map without building it (1 cell occupied, neither id). The load question (does a stacked pair survive a suspend save?) is still open: the probe needs a command that really builds the map, and the map menu's Save keys checked against a screenshot.

## Spell behaviour on ids 77-127 (Extended Spells phase 4, 7 Dec 2026, branch extended-spells-4)
- X013's `x013_action` copies the spell into 0x060885C4 (and the level into 0x060885D0); X014 (0x0609D160 is its copy of X013's `ACT_SPELL`) and X045 export 1 (`x045_special`) read that cell for the look. Storing the animation spell there is enough for both.
- The id is compared in many places (5, 9, 16, 23, 44, 59, 68, 36, 48, 57, 70, 21, 25-29 ...): each is a behaviour class, so each reads the row's behaves-as. The spell-name message code is 1234 + the id (script word), which is why a planted id's script differs from its game spell's by that word only.
- Statuses with a routine in X013: `x013_status_59` (poison weak/strong), `x013_status_58` (paralysis), `x013_status_53` (slow), `x013_confuse`, `x013_status_64(1)` (frozen feet). Doom, Endure, revive, Burrow, Teleport have none.
- SH-2 builds: a signed shift by 6 bits or a variable shift calls libgcc (not linked: illegal opcode at 0); a `switch` becomes a jump table. Use unsigned constant shifts.
- Test states: the battle state's X002 is partly the decomp's C; replace the whole code region when testing a switch-on X002.

## Effects schema: what an animation is made of (fx3, 7 Dec 2026; workbook Work/reports/effects_schema_2026-12-07.xlsx; generator D:/SF3Sync/runs/fx3)
- **Reachability** (X014 0x0609B0D0 / 0x0609B164): 66 of EFFECT.BIN's 69 blocks are reached by a spell id or an effect type; 16, 40 and 52 are not. Blocks 14 and 15 are reached by effect types 1 (Sky Dragon, Thunder Drop), 3 (Vortex Kick, Wild Rush) and 4 although their C headers say no type uses them; block 55 by effect type 36 (the key 0x103 descriptor, no name) and by spell 0.
- **A zero effect code writes nothing.** X013's rows {29, 0, 0} (*Level L1) and spell 0 give code 0; `x013_cast` / the item cast copy a code to X014's word only when it is non-zero (0x06083E7A: `if (code) X014_FX_WORD = code`), so those casts keep the word of the previous effect. (X014's own default for 0 would be table[0] = block 55; not measured.)
- **Dispel and Confuse play Sleep's block (45)**: the X013 rows {12, *} = 0x030E and {13, *} = 0x020E (spell id 14 with variant 4 / 3); Attack variant 1, Support 2, Slow 3 and Resist 4 are block 1 (rows 0x000B, 0x010B, 0x020B, 0x030B).
- **The stage light writes the battle's own palettes:** `ef_light_set` (LIB(E06) 0x0604A770) mixes palette 97 (X014 0x0609A24C) through `ef_ramp_mix` (0x0604A494: per channel `tint + level x factor`, the factor in 16.16, over 1.0 towards white) and queues 256 colours to CRAM word 0x500 (0x25F00A00): the backdrop. `ef_light_rgb` (0x0604A684) does palette 98 (0x0609A250) to CRAM 0x400 (0x25F00800): the ground.
- **Palette banks used by the blocks' own code** (75 `s1st_cram_queue` calls): CRAM 0x100 x 30, 0x180 x 24, 0x200 (glow) x 19, 0x280 x 1 (block 57), 0x500 x 1 (block 55); 128 colours in 66 of them, 32 in 6, 256 in 3; the shared kits add 32-colour ramps at 0x100 / 0x180 / 0x1A0 and the background plane's 128 at 0x500. Colours are RGB555, bit 15 set by the block; palettes are formulas computed at the block's start except blocks 56 and 60 (their pictures carry the palette).
- **Kit sizes** (C bytes, from the build maps of the block each was written from): ef_start 80, ef_begin 260, ef_ramp_mix 448, ef_view 412, ef_cleanup 316, fx_glow_init_ice / _red 388 each, fx_glow_draw2 428, fx_dsp_flicker 272 (flicker2/3/4 264/252/252), fx_dsp_grid16c 196, fx_ring2_init 560, fx_ring3_init 532, fx_bolts6 628, fx_bg_scroll 284 + fx_bg_fan 220, fx_pal_fire 228, fx_pal_ice 252; the particle systems: e60 sparks 416, e57 puffs 556, e56 flakes 580, e46 sparks 624, e22 sparks 780, e11 / e33 init 928 each. Particle code lives in each block, not in the library.
- Not measured here: whether a special's block works from a spell (and the reverse) for every block (blocks 11, 27, 39, 42, 47, 65, 67, 68 already serve both).
