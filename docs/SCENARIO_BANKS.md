# Scenario banks: four scene sets on one engine (design, 11 Nov 2026)

Definitive is S1-S3 and the PD on one disc, with the chronological cut (`STRUCTURE.md` §9, 11 Nov 2026), and runs on a
Saturn without the RAM cartridge. One engine (S3's, decompiled) runs four scene sets. This file designs the scenario
layer that switches between them, and its prototype:
- `decomp/include/banks.h` and `decomp/s3/banks.c`: the API, behind `OPT_SCENARIO_BANKS` (`options.h`, off in every
  preset). Wired into 1ST and X002 since 12 Nov 2026 (§13).
- `tools/decomp/unthunk.py`: the mechanical rewrite of the S1/S2/PD scene C's cartridge calls. Applied 12 Nov 2026.
- `tools/decomp/banks_build.py`: the layer's link, the bank files, the "Definitive S1" test image; `emu/banks_s1test.py`
  its tests (§13).

SF3X's banks (`BANKS.md`, `patches/sf3x/src/cart/banks.c`, `cart/hooks.s`) are the research it builds on. None of
their code is carried over.

## 0. In brief

- **A bank is one scenario's content:** its scene table, file numbers, story flags, monsters, portraits, shops and
  new game. Bank 0 is S3's (the engine's own tables). Banks 1-3 are S1, S2 and the PD. Their scene C keeps its own
  scene, file, flag and monster numbers.
- **Little stays in RAM.** Only the active bank's resident part is kept: its scene table, file map, per-front maps,
  NPC faces, transitions. Everything else comes from the disc:
  - Tables of *overlay* modules (X007, X008, X013, X014, X017, X019, X022, X023, X033) come as per-bank builds of
    those modules: the same C with the bank's tables. 1ST's loader swaps the file id.
  - Only the resident modules (X002, X005) read bank tables through the layer.
- **Switches** happen at New Game, at the cut's transitions, through portals and when a save is read.
  - Per bank: the story flags 0x400-0xFFF and the game-state bytes +0x100..+0x103.
  - Shared: the roster, battle results, the shared outcome flags.
- **Gold and storage are per force:** four stores. Merging and splitting are a scene event or part of a transition.
- **RAM on the no-cart target:** about 21 KB as prototyped, about 15-16 KB with the levers in §8. About 20 KB is
  guaranteed free (`SAVES_AND_CAPACITY.md` §6).
- **The scene C:** 483 call sites in 149 files become 23 names. With the option off every name is the old thunk
  address. The rewritten C compiles to the same bytes (§9.3).
- **The module rebuild:** with the option added, a packed rebuild of the 35 modules is byte-identical to
  `modules12p` (§9.3).
- **Two latent SF3X port bugs found:**
  - PD X1ENDING and X1SEWIN load X039 into cartridge RAM over SF3X's scene API.
  - 8 calls map S3-numbered chapter-file ids through the source disc's map (§9.2).

## 1. What a bank holds

| Piece | Bank 0 (S3) today | Banks 1-3 | Read by | On the disc | In RAM |
|---|---|---|---|---|---|
| **Scene table** (16-byte rows: area, X1, battle id, X5, music, MPD, front mode, CHR) | X002 0x0602F7D0, 169 rows, through the pointer 0x06030260 | S1 173 rows, S2 206, the PD 30 | X002 (scene loop, export 1, warps, export 5) | bank file | resident buffer (rows are written to by export 5) |
| **File map** (the scene set's own file numbers to this disc's) | none | S1 1,194 ids, S2 1,280, the PD 820 (u16 each) | the scene C's loads (§9) | bank file | resident buffer, or none (build-time ids, §4.2) |
| **Story flags** 0x400-0xFFF | live flags 0x06030FA0 | the same flags while active | every module and scene | (the save) | 384 bytes per inactive bank (`BankCampaign`) |
| **Game-state bytes** +0x100 leader, +0x101 scenario, +0x102 force, +0x103 front mode | live game state | the same | X007, X012, menus, scenes | first-entry values in the bank file | 4 bytes per bank (`BankCampaign`) |
| **Text banks** | each scene row's X5: S3's shared part + the scene's dialogue | the same layout: `x5port` rebuilt every ported X5 in S3's layout (`TEXT_BANKS.md` §7) | X003 | the scene sets' X5 files | the X5 buffer at 0x00200000 (as now) |
| **Monster bank**: stats, names, battle music, sprite alias, HUD figures, sprite sets, models, scale, kind flags, categories, FACE64M portraits (`MONSTER_BANKS.md`) | X019, X007, X005, X014, X013, X017, X008 tables | the bank's own (S1 142 monsters, S2 191, the PD 212) | battle modules | per-bank builds of X019, X007, X014, X013, X017/X008 (§3.2); names in each X5 | the overlays' own space (no resident cost), X005's alias pointer |
| **Portraits**: face table (300 x 12 bytes: file, offset, size; 0-119 the characters, 120-299 NPCs) | X022 0x060765B0 | the bank's NPC faces at 120-299, S3's character faces | X022 (dialogue) | per-bank X022 (§3.2) | X022's own space |
| **NPC and leader faces** (X002 export 67: model/sprite key to face; the leader's face by force) | X002 0x0602D3B0, constants 0xF6/0xF0/0xB4/0xD9 | S1 416 bytes, S2 576 | X002 (resident) | bank file | resident buffer |
| **Shops**: 41 item lists | X023 (literal 0x0607AF70) | S1 1,824 bytes, S2 1,800 | X023 | per-bank X023 | X023's space |
| **New game**: start scene and entry, members, gold, X033's start rows (32 bytes each) | X033 export 0, X002 export 10 (scene 0x2B entry 4) | S1 21 rows (688 bytes), S2 39 (1,264), the PD 59 (1,912) | X002, X033 | bank file (start, members, gold) + per-bank X033 (rows) | read once at New Game |
| **Per-front maps** (a battle row's map, music and sheet by force) | X002 0x06030264, 9 x 40 bytes | S1 8 entries, S2 11 | X002 export 5 | bank file | resident buffer |
| **Combat scenery and models** (stage and background per battle map, model pairs, a bank's own model files) | X014 tables | S1 500 + 108 bytes, S2 996 + 116, the PD 372 + 72 | X014 | per-bank X014 | X014's space |
| **Place names** (the file menu's save slots) | S3's text | S1 5,644 bytes, S2 7,208, the PD 864 | X032 | bank file | not resident: the save carries its place's name (§5) |
| **Transitions and portals** (the cut, §7) | the cut's data | the same | the layer | bank file | resident buffer |
| **S1's engine extras**: 13 S1 functions S3 lacks (9 for the scenes, 4 terrain rules the battle headers name) and their data (7,692 bytes, `transplant.py`) | - | S1 only | S1 scenes, X012 through S1's battle headers | S1's scene library C | in the scene files (§10) |

## 2. Numbering: what is per bank and what is shared

| Per bank (each scene set keeps its own) | Shared by all banks |
|---|---|
| scene numbers (8-bit immediates: `BANKS.md`) | the roster: force nibbles (flags 0x000-0x0EF) |
| file numbers in the ported C (through the map) | system flags 0x100-0x1FF |
| story flags 0x400-0xFFF (join flags 0x405-0x951 included) | battle-won flags 0x380-0x3FF and the rounds table (game state +0x120): one battle-id numbering (S1 0x01-0x21 and 0x79-0x7B, the PD 0x23-0x28 and 0x7C-0x7F, S2 0x29-0x4F, S3 0x51-0x77; free 0x22, 0x50, 0x78) |
| area (location) ids: a switch makes the next area new | the outcome flags one scenario passes on (`CAMPAIGN.md`, about 35 ids in 0x400-0xFFF, listed in every bank file) |
| monster ids (and names at 0x648 + id in that bank's X5) | character records, friendship, settings, play time |
| face numbers 120-299, shop ids, front tables | item ids (the merged registry, `REGISTRY.md` §1) |
| message ids (per scene file: each X5 is in S3's layout) | deals (items sold to shops): one table, proposed (question 3) |

(19 Nov 2026) With `OPT_BANK_BATTLES` (section 15) the battle-won flags and, at 2, the rounds table move to the per-bank
column: battle ids then need to be unique only within a bank.

Flags 0x200-0x2FF (scene-local) and 0x300-0x37F (area) aren't kept. X002 clears them on scene entry (0x0602D088), and
the switch marks the area unknown (0x060303DC = -1).

## 3. On the disc

### 3.1 The bank file

Each bank has a file, `BankFile` in `banks.h`:
- a head of 72 bytes, then blocks at offsets from it;
- big-endian and 4-aligned, as the engine reads it;
- written by the builder from the port data (§11).

The *resident part* (the head up to `resident` bytes, padded to whole sectors) is read into the layer's buffer when the
bank becomes active. The rest is read when needed: the new game at New Game, the place names (until the save carries
them).

| Block | Resident | Content |
|---|---|---|
| head | yes | magic 'BANK', version, bank, source scene set, the game-state bytes for the first entry, counts, offsets |
| rows | yes | the scene table, this disc's file ids |
| map | yes | {u16 runs, u16 pad, runs x {u16 first, u16 id}}: the source's files from first on are this disc's id, id + 1, ...; 0xFFFF not on this disc (12 Nov 2026: runs, §13.9; was one id a file) |
| swaps | yes | {u16 engine file, u16 the bank's file}: X019, X007, X013, X014, X017, X022, X023, X033, FACE64M.DAT, ENEMY*.CHP, BTLENKEI.DAT ... |
| fronts | yes | X002's per-front maps |
| NPC faces, leader faces | yes | X002 export 67's tables |
| transitions | yes | 16 bytes each (`BankTransition`); the Synchronology's 12 bytes each (`BankSyncTransition`, 22 Dec 2026, §18.2): the cut's moves out of this bank |
| portals | yes | 8 bytes each (`BankPortal`) |
| shared | yes | the shared outcome flags (u16 ids) |
| new game | no | start scene and entry, gold, members (`BankNewGame`) |
| place names | no | {u16 count, u16 offset per scene}, code strings |

### 3.2 Per-bank builds of the overlay modules

Most bank tables belong to modules that are loaded for a battle, a shop or a dialogue and replaced afterwards: X007,
X013, X014 and X019 in battle, X022 in the field, X023 in shops, X033 at New Game.
- For those, the builder links the module once per bank with that bank's tables: the same C, other data.
  `STRUCTURE.md` §3a already makes tables data that the build compiles.
- The bank file's swap list tells 1ST's loader to load the bank's build instead.
- Cost: no RAM, no new code in the modules, about 0.9 MB of disc for three extra copies of nine modules (X007, X008,
  X013, X014, X017, X019, X022, X023, X033 total 314 KB; X033 and X008 only for the banks whose tables differ). The
  disc budget is 540 MiB.
- Where a bank's table is larger than S3's (S2's combat scenery: 996 bytes), its build is a few hundred bytes longer.
  Each region has room: X014 ends at 0x0609CEF0, and X015 starts at 0x0609D800.

The alternative, the bank's tables in RAM with the modules reading pointers (SF3X's way), costs about 9 KB of resident
RAM for S2 and changes every reader.

## 4. File ids and directories

### 4.1 The directory table

GFS keeps one 12-byte entry per file of the current directory in RAM. 1ST's table holds 1,300 entries (0x06024620,
15,600 bytes, `s1st_cd_init`).
- S3 has 1,184 files.
- The ports add S1 579, S2 638 and the PD 208 (`Work/port/*bank/report.txt`).

| Layout | Entries | RAM beyond 1ST's table | File ids |
|---|---|---|---|
| one directory with everything (SF3X: a 4,096-entry table in the cartridge) | 2,609 | +15,708 | as SF3X |
| **a directory per bank** (proposed): S3's 1,184 files, then the bank's own. ISO 9660 records can point at the same extents, so S3's files are listed again without being stored again | at most 1,822 (S2) | +6,264 | S3's ids the same in every bank (its names sort first; the bank's files are named `_<set>...`) |
| engine files shared, scene files per bank (later) | about 1,300-1,400 | about 0-1,200 | renumbers S3's engine file ids: needs the disc-file registry of `STRUCTURE.md` §3a |

The switch reads the bank's directory: `bank_directory()` uses GFS's directory change (1ST 0x06019914) and table
registration (0x060199BC), back to the root through the parent entry. That is one directory file, about 40 sectors for
S2, so under a second with the bank file.

### 4.2 How a load resolves

- **Scene rows:** they hold this disc's ids, written by the builder.
- **Engine loads** with S3's ids (X002's module loads, X007's X019 at 0x0605A264, ...): the bank's swap list, applied
  in 1ST's loader (0x06012238, which every loader calls).
- **The ported scene C's loads** with its own disc's numbers: `bank_file(set, id)`, through the bank's map (§9).
  - 356 of the 374 calls that pass a source-numbered id pass a literal, and 7 more pass a named constant. The builder
    can map those at compile time (a generated header), which drops the map from RAM.
  - The other 11 compute the id: movie lists and the PD's chapter table, read from the scene file's data. They need
    the runtime map until those tables are C data the builder also maps.
- **Engine-numbered ids passed by ported scenes** (X002 export 6, the chapter file): no mapping
  (`bank_<set>_s3_file_load...`).

## 5. How the engine finds the active bank

- **In RAM:** `bank_campaign.bank` (`BankCampaign`, 2,636 bytes) holds:
  - the active bank and the mode (one scenario, or the cut);
  - which banks were entered;
  - every bank's game-state bytes and resume point;
  - the transitions done;
  - the inactive banks' story flags;
  - the four stores and the force-to-store bindings.
- The game-state bytes +0x100..+0x103 stay where the engine reads them; the layer swaps them on a switch.
- **In the save:** the struct is the save's campaign block (`SAVE_FORMAT.md` §3.3; its estimate there was 1,600
  bytes). X002's save and load call `bank_before_save()` and `bank_after_load()`. *(25 Nov 2026, as built: with `BANK_SYNC` and
  `OPT_SAVE_UNIFIED` the unified save writes the struct as its block id 2 on every save and puts a cut's block back into
  `bank_campaign` before X002's load, which then hands the layer its own campaign (`SAVE_FORMAT.md` 11.1.4); the layer's
  code is unchanged and `bank_before_save` stays uncalled: the live gold and depot are in the file, and the live store's
  slot is written over before any read.)* Loading then:
  - reads the bank's resident part and directory;
  - sets X002's scene-table pointer;
  - marks the area unknown;
  - binds the live store.
- **An original save** (no campaign block): the bank comes from its version word (+8): 0xF31x S1, 0xF32x S2, else S3,
  in single-scenario mode. PD saves are assumed to use S3's word and layout (`SAVE_FORMAT.md` §7: to check). The file
  menu draws each slot from the save's own data. Proposed: the save carries its place name's text (about 24 bytes),
  so X032 needs no bank data (question 7).

## 6. How things resolve per bank

- **Scene loads.** X002's scene loop (0x0602C7E4) calls `bank_scene_request()` before it reads the row:
  - the cut's transitions for the move from the scene that ran last, and portals for the requested number;
  - either can switch the bank and rewrite scene and entry;
  - then the row is read from the bank's table, through the pointer 0x06030260 the layer set.
  - Resolving before the row is read removes SF3X's portal rows (`BANKS.md`, build 78).
  - Export 5 takes the bank's per-front maps.
- **File loads:** §4.2.
- **Message ids** need nothing per bank:
  - every scene file names its own X5, which holds S3's shared ranges (with the merged names) and its dialogue at S3's
    dialogue start;
  - a bank's monster names are at 0x648 + id in its battles' X5 files;
  - the merged item names need a 512-entry block in every bank's shared part (`REGISTRY.md` §1.6, a text-build item).
- **Monster ids** are the bank's own (the port already moved the few that collide with S3's special cases:
  `monster_swaps`):
  - stats come from the bank's X019 (X012 0x0607534C reads them once per battle);
  - music, sprites and HUD figures from its X007, models and scenery from its X014, categories from its X013;
  - X005's alias pointer is set at battle start.
  - Code that tests an S3 monster id (Titan 0x6A, Kraken 0xA4, X045's 0x3F and 0x8D-0x90: `MONSTER_BANKS.md`) tests
    it in bank 0 only, unless the bank lists that id for the same behaviour (§10).
- **Portraits:**
  - faces 0-119 are S3's character faces in every bank (one roster); 120-299 are the bank's NPC faces, from its X022
    build;
  - the leader's face by force (X002 export 67's 0xF6/0xF0/0xB4/0xD9) goes through `bank_leader_face()`;
  - NPCs by sprite key go through `bank_npc_faces()`;
  - S1's portrait-only speakers (actor 0x18, Benetram) are in the leader/actor pairs;
  - monster portraits: FACE64M.DAT through the swap list.
- **Shops:** the bank's X023 build; shop ids stay the bank's.
- **New game:** below.

## 7. The switch

### 7.1 When

| Trigger | How |
|---|---|
| New Game | the new opening menu (to design) chooses a scenario or the cut: the bank's block is loaded (so its swaps apply to X033), X002's new game runs (export 10: the clear, then X033's start rows from the bank's build), then `bank_new_game(b, mode)` sets the bank's leader, scenario and force bytes, takes every character out of the forces, joins the bank's members, sets its gold, start scene and entry |
| a transition of the cut | `bank_scene_request()`: the first time the game moves from scene A to B in a bank (a warp or a scripted change), it goes to another bank's scene and entry, or resumes that bank where it was left. A transition in the same bank is a detour (SF3X's Masked Mage scene). A flag can condition it. Each fires once (`done` bits) |
| a portal | a scene number listed in the bank file leads to a bank, scene and entry (a warp table holds 9 bits, so warps can name one), optionally with that bank's new game |
| a scene's call | `bank_enter(b, scene, entry)`: for new scenes (the opening menu, the Gabriel intro, debug) |
| a save read | `bank_after_load()` (§5) |
| sync battles (later) | switching between two battles' maps in two banks (`SYNC_BATTLES.md`, S1 B8 in bank 1 and S2 B5 in bank 2) is a bank switch plus the mid-battle suspend and resume; the switch already keeps +0x103 and nothing in it assumes the field |

### 7.2 What is saved, reloaded and kept

| | Bank A (leaving) | Bank B (entering) |
|---|---|---|
| story flags 0x400-0xFFF | saved to A's slot | B's slot, or all clear on its first entry; the shared outcome flags keep their live values. (16 Dec 2026, dfc1) With Difficulty Config (`OPT_DIFFICULTY_CONFIG`) the last five bytes, flags 0xFD8-0xFFF, are not swapped (below) |
| game state +0x100..+0x103 | saved to A's slot | B's, or the bank file's first-entry values |
| resume point | the move a transition replaced (scene + 1, entry) | read when a transition resumes B |
| gold and storage | the live values written to the controlled force's store | the store of B's controlled force made live |
| resident block | dropped | read from B's file (rows, map, swaps, fronts, faces, transitions, portals, shared list) |
| X002's scene-table pointer | | B's rows, or X002's own for S3 without a bank file |
| GFS directory | | B's (§4.1) |
| area | | unknown (0x060303DC = -1): the next scene clears flags 0x300-0x37F, as for any new area |
| **kept as they are** | the roster nibbles, flags 0x000-0x3FF, the rounds table, character records, friendship, deals, settings, play time; with Difficulty Config flags 0xFD8-0xFFF (flag bytes 0x1FB-0x1FF, the options' Difficulty page: `banks.c` `BANK_KEEP_TAIL`, below) | |

If B's file is missing, the switch doesn't happen and A stays as it was (`bank_enter` returns -1).

**The options' Difficulty page's bytes (16 Dec 2026, dfc1; the owner's DFC1 "A)").** Difficulty Config keeps its values in the last five event flag bytes, 0x1FB-0x1FF (flags 0xFD8-0xFFF; `config_page.h` `CFG_FB_DC1`-`5`), story bytes no scenario uses (the proof: `ENGINE_NOTES.md`, "Difficulty Config"). With the switch, both swaps stop `BANK_KEEP_TAIL` (5) bytes short of the flags' end: `story_switch` (level 0, the Definitive's "auto") copies flag bytes 0x80-0x1FA to and from `bank_campaign.story[bank]`, `slot_switch` (levels 1 and 2) bytes 0x70-0x1FA of its slot's flags (level 2 then steps over the five to the rounds table). The copies keep their size and the save's campaign block its layout: their last five bytes stay zero. So the live bytes are the save's one setting, whichever scenario is running, as the engine range 0x100-0x1FF (the debug hotkeys' and the other options pages' bytes) always was. The layer's code: level 0 +4 bytes (the all-in-one layer 15,596 of 15,600), level 1 +0, level 2 +24 (that layer is 60 bytes over at main already, 84 with the switch: level 2 is not in any template). Off, `banks.c` compiles to main's bytes.

### 7.3 Gold and storage per force; merging and splitting

The user's rule (11 Nov 2026): separate per force; merging when forces join is a scene event that scenes can trigger,
end or split.
- **Stores:** four stores of {gold, the 256-byte storage counts} in `BankCampaign`, one per force value 1-4 (force f's
  own store is f - 1). `bind[f]` names the store force f uses.
- **The live values** (game state +0x0C and the storage counts at 0x060311A0) are the controlled force's (+0x102).
  `bank_store_sync()` swaps them after anything that changes +0x102: every scene request, a switch, the context calls.
  S3's X1LECHA and the dreams change it.
- **Merging** `bank_store_merge(a, b)`: b's store joins a's.
  - Gold is added, up to 999,999 (X023's limit).
  - Each item's count is added, up to X002's 9 (or 99 for flagged items).
  - What doesn't fit stays in b's store, so nothing is lost.
  - Every force bound to b's store then uses a's.
- **Splitting** `bank_store_split(a, gold)`: force a gets its own store back, with whatever a merge left there, plus
  the gold the scene names, taken from the shared store.
- **Who triggers it:** a scene (an API call), or a transition's store action. A transition can carry
  `BANK_STORE_MERGE` or `BANK_STORE_SPLIT` with two forces, so the cut's sheet places them.
- **Single-scenario S3:** S3's own game has one gold value for all three forces. Its scenes switch forces at Remotest.
  So a single S3 game binds forces 1-3 to one store from its new game. That is part of S3's bank data: the first-entry
  bindings (question 4).

### 7.4 Time

A switch reads the bank file's resident part (3-4 sectors) and, with per-bank directories, the directory (about 40
sectors for S2), during a scene change that loads files anyway.

## 8. RAM on the no-cartridge target

Measured: `banks.c` compiled with the project's flags (sh-gcc 14.2 -Os, as `hybrid.py`); the bank sizes come from
the port's bank data and scene tables.

| Item | Bytes | Note |
|---|---|---|
| the layer's code | 4,152 | .text 4,128 + .rodata 20 + .data 4; the 21 scene-facing wrappers are about 900 of it (3 unused could go) |
| (23 Nov 2026) relaxation | -352 | the layer is linked with `-mrelax`/`ld --relax` (BUILDING.md): .text 5,840 -> 5,488, whole layer 15,536 -> 15,184 of 15,600 (room 64 -> 416); `BANKS_LAYER_RELAX=0` turns it off |
| `BankCampaign` (saved) | 2,636 | 4 x 4 game-state bytes, 4 resume points, 128 transition bits, 4 x 384 story slots, 4 stores x 260 |
| other state | 16 | |
| the resident buffer | 8,192 | the largest resident part, S2's: head 72, rows 3,296, map 2,564, fronts 444, NPC faces 576, leader faces 24, transitions, portals and shared list about 500, swaps about 40 (about 7,500), padded to 4 sectors. S1 about 6,550, the PD about 2,450, S3 about 620 |
| the GFS directory | +6,264 | per-bank directories (§4.1); +15,708 with one merged directory |
| **total as prototyped** | **21,260** | |

Levers:

| Lever | Saves |
|---|---|
| build-time file ids for the ported C (§4.2): no map in the buffer, 3 sectors | 2,048 |
| X002's own scene table and per-front maps moved into S3's bank file (bank 0 uses the buffer too), once X002 links normally | 3,064 |
| no story slot for the active bank (rotate the slots) | 384 |
| only the 18 wrappers the scene C calls | about 200 |
| engine and scene files in separate directories (§4.1, with the file registry) | up to 6,264 |

With the first four, about 15.6 KB, leaving about 4.4 KB of the guaranteed 20 KB. That fits the base Definitive (60
characters). The option Extra characters (10 KB, `SAVE_FORMAT.md` §0) then needs the cartridge or the directory split.
The builder should show that when the option is chosen.

Where it lives: the layer and its state are resident. The candidates:
- the 19 KB at 0x0020B400-0x0020FFFF that is zero in every scene state (work RAM-L; the layer runs only at scene
  changes, so the slower RAM costs nothing that shows) (12 Nov 2026: only with the translation's text; the original
  Japanese text banks fill it, and nothing else in RAM is free in every state: §13.11);
- the space X002 frees when it links normally.

## 9. SF3X's cartridge routines and the new API

### 9.1 What the thunks did

The ported scene C calls fixed addresses in cartridge RAM: 0x02431200 + 8 x (8 x source + routine), with source 0 S2,
1 S1, 2 the PD (`cart/hooks.s` port_load).
- Each thunk maps r4 (the file id) through the data file's port map, notes ids not on the merged disc (0x02462220),
  and jumps to the routine with every other register and the stack untouched.
- The brief counted 10 routines. The scene C names 18 thunk entries, for 8 routines: S1 7, S2 5, the PD 6.

| Routine | Entries used (S2 / S1 / PD) | What it ran | The layer's name (`bank_<set>_...`) | With the option on |
|---|---|---|---|---|
| 0 | 0x02431200 / 0x02431240 / 0x02431280 | 1ST 0x06012238: part of a file with a callback (id, to, offset, bytes, callback, argument) | `file_load_cb` | 1ST's loader, id through `bank_file()` |
| 1 | - / 0x02431248 / - | 1ST 0x0601249C: a whole file with a callback | `file_load_whole_cb` | the same |
| 2 | 0x02431210 / 0x02431250 / 0x02431290 | 1ST 0x060124BC: a whole file queued (id, to) | `file_load` | the same |
| 3 | - / - / 0x02431298 | 1ST 0x060124DC: part of a file queued | `file_load_part` | the same |
| 4 | 0x02431220 / 0x02431260 / 0x024312A0 | 1ST 0x060124F4: a whole file loaded now | `file_load_wait` | the same |
| 5 | 0x02431228 / 0x02431268 / 0x024312A8 | 1ST 0x06012510: part of a file loaded now | `file_load_part_wait` | the same |
| 6 | 0x02431230 / 0x02431270 / - | not a loader: X002 export 20 (the force list) capped at 60 entries, no end mark when full (`enum_short`: the original's end mark overruns 60-entry buffers) | `force_list` | `bank_force_list()`: the same cap |
| 7 | - / 0x02431278 / 0x024312B8 | X039 export 0, a voice clip (id, sector), so a ported scene streams its own VOICE.DAT | `voice_play` | X039 export 0, id through `bank_file()` |

Two more names cover what the thunks got wrong:

| Name | Sites | Off | On |
|---|---|---|---|
| `bank_<set>_s3_file_load(_wait, _part_wait)` | 8: S1 X1DREAM, X1OPMOV; the PD's X1DREAM (2, through its macro `DM_LOAD_AT`), X1F3BKUP, X1BTLPRE, X1OPMOV, X1OPPREM | the thunk, as now | 1ST's loader with the id as given |
| `bank_<set>_x039_base` | 2: PD X1ENDING, X1SEWIN | 0x024312B8, as now | 0x060C0100 |

### 9.2 Two port bugs the survey found

- **The PD loads X039 over SF3X's scene API.** `port_scenes.py`'s `redirect_loads` turns every literal 0x060C0100 into
  the voice thunk, because X039's export 0 is at its base. Two of those literals are a load's destination: PD X1ENDING
  0x0605F8E8 and X1SEWIN 0x0605E32C/0x0605E944 (the PD's disc has 0x060C0100 there). So in SF3X those scenes load the
  PD's file 0x1A4 to 0x024312B8, over the scene API and cart code. That fits the fault `decomp/README.md` records for
  X1SEWIN (an undefined instruction at 0x060C25B4, from cart code 0x0243677C).
- **Chapter files through the wrong map.** The 8 calls above pass X002 export 6's file id, which is S3's numbering
  (0x2CA/0x2CB). The thunks map it as the source disc's: S1's map turns 0x2CB into 0xA04 (a port file), the PD's into
  0x3CD. So those scenes' window palettes are read from other files.

Both can be confirmed on unified131 by the test round. The layer's names fix both when the option is on.

### 9.3 The rewrite and its checks

`python -I tools/decomp/unthunk.py [--files] [--diff DIR] [--copies DIR] [--apply]` (dry run by default). It replaces
the callee of each call, and nothing else:
- `(*(code *)0x2431250)(0x153,0)` becomes `bank_s1_file_load(0x153,0)`;
- `#define DM_FILE_LOAD ((s32 (*)())0x02431290)` becomes `#define DM_FILE_LOAD bank_pd_file_load`;
- the arguments, junk ones included, stay as they are.

`banks.h` defines each name as the thunk's own address while the option is off. `--apply` (not run: round 13 is
testing the scene C) also adds `#include "banks.h"` to `decomp/s3/scenes/scene.h`, which every scene file and library
block includes.

**Dry run** (11 Nov 2026; the full per-file list is `Work/banks/unthunk_dryrun.txt`, diffs in
`Work/banks/unthunk_diff/`). 483 sites in 149 files, 23 names: 472 direct calls, 9 calls through 3 macros (the PD's
X1DREAM) and 2 values.

| Routine | Sites | Files | S1 | S2 | PD |
|---|---|---|---|---|---|
| 0 file_load_cb | 6 | 5 | 1 | 2 | 3 |
| 1 file_load_whole_cb | 2 | 2 | 2 | - | - |
| 2 file_load | 250 | 99 | 104 | 95 | 51 |
| 3 file_load_part | 1 | 1 | - | - | 1 |
| 4 file_load_wait | 98 | 51 | 34 (1 engine-numbered) | 37 | 27 (2) |
| 5 file_load_part_wait | 16 | 9 | 4 (1) | 3 | 9 (4) |
| 6 force_list | 99 | 54 | 41 | 58 | - |
| 7 voice_play | 9 | 3 | 1 | - | 8 |
| X039's base as a value | 2 | 2 | - | - | 2 |
| **total** | **483** | **149** | **187 in 69 files** | **195 in 64** | **101 in 16** |

The files with the most sites:
- lib_scnpipe_s2.c 35, lib_scnpipe_s1.c 24;
- PD X1OPPREM 17, S2 X1STJI 11;
- S1 and PD X1OPMOV 10 each;
- PD X1MOVSEL, X1EPILOG, X1DREAM (all through its macros), X1BTLPRE 9 each.

**Not rewritten:** the other cartridge addresses the S1 scene C names, which need the engine work in §10.
- S1's transplanted engine functions, 81 calls:
  - 0x02718000 (S1 X008 0x0605B5CC) 5;
  - 0x02718098 (X008 0x0605B700) 17;
  - 0x027180E0 (X022 0x0607082C) 20;
  - 0x02718184 (X007 0x060566C4) 2;
  - 0x027183D4 (X012 0x0607230C) 6;
  - 0x02718428 (X022 0x0607140C) 22;
  - 0x02718480 (X012 0x0607997C) 2;
  - the port's return-0 stub 0x027191D4: 7.
- One read of X008 slot 10's data pointer, 0x027191D8.
- One call of SF3X's scene API 9 (`complete_ask`) in S1 X1DREAM.

**Byte-identity checks:**
- **Modules:** `build_modules.py --pack --pack-keep --out Work/decomp_build/S3/modules_banks`, with
  `OPT_SCENARIO_BANKS` in `options.h`. All 35 modules are byte-identical to `modules12p`, and the manifests are
  equal. The reports differ only in their output path.
- **The rewritten scene C** (a scratch check; outputs in `Work/banks/scene_check` and `Work/banks/cover_check`). Every
  file the rewrite changes was compiled as `hybrid.py` compiles, before and after the rewrite, with the option off:
  - 133 of the 149 files compile on their own, and their objects are byte-identical.
  - The other 16 compile only inside the build's generated sources (`Work/decomp_build/<D>/scenes/src` of round 13:
    library blocks and the file's C in one source, as `scenes.py` hands them to `hybrid.py`). So the generated
    sources were checked too: 151 of them hold every one of the 481 site positions of the repository's C (by their
    `#line` marks; 478 there, the other 3 in S2 `x1ending.c`, which compiles on its own). All 151 are byte-identical.
  - With the option on, every rewritten file and generated source compiles (the 133 with no new warnings).

## 10. What the engine's C needs (module by module)

All of it goes behind `OPT_SCENARIO_BANKS`, as `if (OPT_SCENARIO_BANKS) ...` with the original's code in the other
branch, so the Reference build stays byte-identical.

| Module | Function | Change |
|---|---|---|
| 1ST | `s1st_cd_init` 0x06011B54 | the directory table: the size of the largest bank directory (1,822 entries) at the layer's address |
| 1ST | `s1st_load_cb` 0x06012238 | `id = bank_swap_file(id)` before the read (every loader calls it) |
| X002 | `x002_main` 0x0602C7E4 | `bank_scene_request()` before `row = SCENE_ROW` |
| X002 | `x002_front_row` 0x0602CDC0 (export 5) | the table and its count from `bank_fronts()` (0x06030264 and 9 now) |
| X002 | `x002_portrait` 0x0602B918 (export 67) | leader faces through `bank_leader_face()`, the key table 0x0602D3B0 through `bank_npc_faces()` |
| X002 | `x002_save_data` 0x0602B1D4, `x002_save` 0x0602B304, `x002_load` 0x0602B374 | the campaign block (`bank_before_save`, `bank_after_load`), with the save format of `SAVE_FORMAT.md` |
| X002 | `x002_new_game` 0x0602BBB4 (export 10) | after X033: `bank_new_game()`; the start scene from the bank, not 0x2B entry 4 |
| X002 | `x002_carry_over` 0x0602B3D4 (export 32) | not used in the cut: S1/S2 saves are read as imports (`SAVE_FORMAT.md` §7) |
| X005 | export 39 (the monster's sprite alias, pairs at 0x06041824) | the bank's pairs (in its X007 build), set at battle start |
| X006 | the display set-up 0x06045504 | S1's battle maps lack header bit 0x08 (combat backdrop): set it for a battle in bank 1 (SF3X build 59) |
| X007 | the battle start (0x0605A1D0) | X005's alias pointer. X019, music, HUD and sprite tables come with the swaps |
| X007 | the loss checks | the per-battle required units (`FORCE_CONTEXT.md` §2.3) instead of Gracia (unit 31) in banks 1-2 |
| X012, X007 | the 4 battle-header stubs S3's battle files have and S1/S2's don't (X012's `scene_hook41/43/44`: 0x0605E1EC, 0x0605E204, 0x0605E210; X007's 0x0605E1F8) | in a ported S1/S2 battle the defaults (-1, -1/0, -1, the unit): their addresses are code there |
| X012 | S1's battle-header slots 37-40 (terrain rules) | they point at S1's functions, which become S1 scene-library C in the battle files (below) |
| X013 | creature categories (0x060817A8), special-case ids (Titan 0x6A, ...) | the bank's X013 build; special ids only in banks whose list names them |
| X014 | scenery, model pairs, model files past S3's 0xD2 (0x06098CF0), scale, kind flags | the bank's X014 build (its tables, and its own model-file range in its C) |
| X017, X008 | monster to FACE64M tables (0x0608E8C8, 0x0605C374) | the bank's builds |
| X019 | the stats table | the bank's build |
| X022 | the face table 0x060765B0 | the bank's build |
| X023 | the shop lists (0x0607AF70) | the bank's build |
| X032 | the file menu | slot place names from the save's own text; the campaign block in the file size; the version word of a Definitive save |
| X033 | export 0 (0x0607807C) | the start rows from the bank's build. The S3-only rest (joins 7, 31, 32, 40, 42, leader 7, scenario 3) is overwritten by `bank_new_game()`, or read from the bank under the option |
| X045 | special-case monster ids (0x3F, 0x8D-0x90) | bank 0 only, as X013 |
| scenes | S1's 13 transplanted functions and their data (§9.3) | S1 scene-library C (`decomp/s1/scenes`, LIB blocks in the files that call them; the battle headers' slots 37-40 name the battle file's copies). The return-0 stub becomes a local function returning 0 |
| scenes | `x1dream.c` (S1, S2: SF3X's code patches calling scene API 9 after the COMPLETE save) | the new opening menu's "go on to the next scenario" (`bank_enter` / `bank_new_game`) |
| scenes | `scene.h` | `#include "banks.h"` (unthunk.py --apply) |
| the builder | | the bank files, the modules' per-bank builds, per-bank directories, file ids, the cut's transitions from the sheet |

## 11. What comes from the existing data

The ported banks (`Work/port/S1bank`, `S2bank`, `PDbank`: `mod/<prefix>B0000.BIN` version 11 and `scenes.json`) hold
most of it already, made from the player's discs by `tools/port/port_scenes.py`.

| SF3X data | Becomes |
|---|---|
| `scenes.json` `banks` rows | the bank file's scene table (the PD needs only its 30 rows: SF3X padded to 64 for its portal rows) |
| `scenes.json` `file_maps` | the bank file's map, or the builder's compile-time ids |
| `scenes.json` `fronts` | the bank file's fronts |
| bank data stats (S1 10,792 bytes, S2 14,516, the PD 16,112) | the bank's X019 build |
| music by monster (S1 160, S2 172), alias (64, 72), HUD (768, 768), sprite sets (S2 768), ENEMY*.CHP ids | the bank's X007 build; the alias also for X005 |
| faces (3,600 each) | the bank's X022 build |
| NPC faces (S1 416, S2 576), leader and actor faces (24, 24) | the bank file's resident part |
| scenery (S1 500, S2 996, the PD 372), models and model files | the bank's X014 build |
| shops (S1 1,824, S2 1,800) | the bank's X023 build |
| new game (S1 688, S2 1,264, the PD 1,912) | the bank file's new game + the bank's X033 build (start rows) |
| place names (S1 5,644, S2 7,208, the PD 864) | the bank file (not resident), or the save's text |
| S1's transplants (7,692 bytes at bank data +0x8000) | S1 scene-library C, decompiled like the scene files (13 functions, 3,860 bytes of code; 3,824 bytes of data: terrain tables 704, X008 slot 10's sprite parts 3,120) |
| `campaign.json` `portals`, `handovers`, `shared_flags`, `banks` | the bank files' portals, transitions, shared list and first-entry bytes; the cut's sheet (`Work/incoming/chrono_2026-11-11/chrono_cut_template.xlsx`) replaces SF3X's handover list |
| mixed banks 4-5 (Gaiden chapters) | not in Definitive. The format allows them: a bank's `source` names the scene set its map takes |

What it doesn't have yet:
- the S3 bank file (its transitions and the first-entry store bindings);
- the cut's transitions;
- the per-bank directory layout;
- the opening menu.

## 12. Questions for the user

1. **Per-bank module builds:** X007, X013, X014, X017/X008, X019, X022, X023 and X033 written once per scenario on the
   disc (the same code, each scenario's tables; about 0.9 MB). They keep the tables out of RAM. Agreed?
2. **Directories:** a directory per scenario (+6.3 KB RAM, about half a second when the scenario changes) now, and
   the split of engine and scene files (near zero RAM, but S3's engine file numbers change) once the disc-file
   registry exists?
3. **Deals** (items sold to shops that come back as special offers): one table for everyone, or per force like
   storage?
4. **Merging and splitting** (§7.3): a merge adds gold and items, and what doesn't fit (9 of an item, 999,999 gold)
   stays with the merged force for a later split. A split gives the force back its own store plus gold the scene
   names. In a single S3 game, Synbios's, Medion's and Julian's forces share one store from the start, as in the
   original. In the cut, which points merge them: a transition into Remotest, or a scene you write?
5. **File numbers at build time:** the builder maps 363 of the 374 file numbers in the S1/S2/PD scene code when it
   compiles them, saving 2 KB of RAM. The other 11 come from the scenes' own data tables and keep a small table in RAM
   until those tables are converted. OK?
6. **Portals:** keep SF3X's portal scene numbers (a warp or a scene can name another scenario's place), or only the
   cut's transitions and direct calls from new scenes?
7. **The file menu:** each save carries its place name as text (about 24 bytes), so the file menu doesn't need any
   scenario's data loaded. OK?
8. **The two port bugs** (§9.2) show in SF3X/unified131 too: the PD's save window (X1SEWIN) and ending loading X039
   into cartridge RAM, and wrong window palettes in 8 S1/PD scenes. Should round 13 or the next round check them on
   unified131?

## 13. The prototype: Definitive S1 (called Complete S1 until 15 Nov 2026; its image file names still say Complete) (12 Nov 2026)

The first image where the decomp engine with `OPT_SCENARIO_BANKS` runs S1's scenes on its own layer, with no SF3X code
and no cartridge: `python -I tools/decomp/banks_build.py layer | banks | image` (after the option-on builds, below) ->
`Work/banks/images/s1/SF3 Complete S1.cue`. Handover notes: `Work/runs/banks_notes.md`.

### 13.1 What is wired (all behind the option; off, every build is byte-identical, §13.4)

| Where | What |
|---|---|
| 1ST `s1st_cd_init` | GFS's directory table at `BANK_DIR_TABLE` (work RAM-L 0x0020B400, 1,621 entries) instead of 0x06024620 (1,300). The same size of code: the packed 1ST keeps it in C at its slot |
| X002 `x002_main` | at its start the layer file (`BANK_LAYER_FILE`, 1186) loaded to `BANK_LAYER_ADDR` (0x06024620, 1ST's old table) and `bank_reset()`; before each row is read `bank_scene_request()`, and after a switch (it returns 2) the module set is loaded again, so the bank's X022/X033 builds come in |
| X002 `x002_front_row` | the bank's per-front maps and their count (`bank_fronts`) |
| X002 `x002_portrait` | the leader's faces (`bank_leader_face`), speakers whose portrait is the bank's own (`bank_actor_face`, S1's actor 0x18), the NPC table (`bank_npc_faces`) |
| X002 `x002_new_game` | arms the bank's new-game portals (`bank_new_game_arm`) |
| X002 `x002_load` | `bank_after_load(0, version)`: the bank by the save's version word |
| X008 `x008_statics_place` (export 2), `x008_static_entry` | in a bank of S1's scenes, S1's numbering of a scene's actors: a record whose condition fails takes no id (S1's X008 0x0605767C tests the condition first; S3's gives the id first), noted per list in the layer and skipped by the look-up by id (`bank_s1_numbering`, `bank_s1_leave_out`, `bank_s1_left_out`). Found by the tests: X1BALSA's cutscene moves actor 73, S1's 13th actor placed (SF3X's `cart/objects.c` research had the same) |
| the S1/S2/PD scene C | `unthunk.py --apply`: 555 sites in 157 files (the 483 thunk calls, 71 calls of the 5 S1 engine functions the layer has in C, and the read of S1 X008 slot 10's data pointer, `bank_s1_x008_parts`) |
| per-bank builds | S1's X033 (its 21 start rows at 0x0607D4E6), X022 (its face table at 0x060765B0), X008 (S1 X008 slot 10's field sprite parts for characters 0-20, 1,092 bytes, at the end of X008's code region, 0x0605AC58-0x0605B09C): the relinked modules with the bank's data written in, swapped for the engine's files |

Each hook calls the layer only once it is loaded (`BANK_LAYER_READY`: its first word). The other builds name the
layer's functions through `banks_map.h` (`BANKSYM_*`), the addresses of fixed 12-byte stubs right after its head, so
they stay the same whatever the layer's code becomes.

### 13.2 Departures from the design (and why)

- **Swaps** (§4.2, §10's 1ST loader hook): the layer swaps the engine file's *directory entry* in GFS's table with the
  bank's file's (and closes 1ST's load slots holding those ids), so every loader, GFS's own included, reads the bank's
  build by the engine's id; no hook in 1ST's loader. (The packed 1ST keeps `s1st_load_cb` original for want of room,
  so a hook there would have been lost, and loads that bypass it, X022's portraits, would have needed their own.)
- **The directory** (§4.1): Definitive Standalone is one scenario alone, so its root directory is S1's bank directory: S3's records,
  with the places of S3's own scene files (the X1 files only S3's rows load, 159 of them; not the title's, Gabriel's
  room's and the attract's) given to S1's files, and the rest after S3's (1,610 entries). Definitive keeps the
  design's per-bank directories; the layer's `bank_directory()` is in place but unused (every bank's `dir` is 0).
- **Where the layer lives** (§8): its own file in 1ST's old directory table (15,600 bytes), the table in work RAM-L's
  19 KB. The design had both in the 19 KB.
- **S1's actor numbering** wasn't in §10: X008's placement of a scene's actors in S1's way (above). S1's battle
  placement (X007 0x0605C29E) will need the same.
- **S1's engine functions** (§10, "scenes"): the 5 the field scenes call are C in the layer (about 400 bytes resident),
  not in the S1 scene library: one copy instead of one per file, and no new functions in the scene files' layouts.
- **The save's hook** (`bank_before_save`) isn't wired: a single scenario's save needs no campaign block (its bank is
  its version word), and X002's packed `x002_save` has no room for it.
- **Formats** (§3.1): `BankFile` gained `actor_faces_at`; `BankNewGame` the version word and X033's file id (its
  export 0 runs again from the bank's X033 build, the names kept). Portals with `BANK_PORTAL_NEW_GAME` open only
  while a new game is armed. A single scenario binds every force to one store (§7.3: each original game has one gold
  value for all its forces); the cut binds each force to its own.
- **The bank files** are padded to the buffer's size (the layer reads `BANK_BUFFER_BYTES` from the start: a read past
  a file's end waits for ever), and the new-game part sits inside that read: the scene file's area isn't free when
  `bank_scene_request()` runs (the previous scene's tasks and callbacks run until X002 turns them off after the row is
  read; the first image copied the names there and ran into 1ST's exception screen).

### 13.3 Provisional choices (the user's to make)

The user, 20 Nov 2026: each scenario's save should keep its original version word where compatibility allows
(`docs/DECISIONS.md`, "Saves"); the 14 Nov choice below is under review on the sheet.

1. **How Definitive S1 starts:** S3's boot, title, Gabriel's room, file menu and name entry (all three heroes are
   named), then S1's own new game (scene 38 entry 1, X1OP101) through a portal on S3's opening (0x2B) in the S3 bank
   file. The original S1 boots into its own title and file menu (S1 scenes 2-4).
2. **S1's game-state values at its new game** are S1's own (its X033 export 0 on the S1 disc): 500 gold, scenario and
   force 1, Synbios (0) the leader and the only member; the version word was S1's 0xF310 too until 18 Nov 2026 (the
   save then took S1's layout, 21 characters and 34 monsters, X002 0x0602B1D4, and read back as bank 1). Decided (the
   templates' `x-decided`, 14 Nov 2026) and built (18 Nov 2026): S3's version word, below.
3. **Characters 21-59** keep what S3's new game gave them (as SF3X); none is in S1's force.

**Choice 1 decided (14 Nov 2026, the templates' `x-decided`): each standalone boots to its own title. What that needs
(18 Nov 2026, read from the S1 and S2 discs' X002; built 20 Nov 2026 behind a switch, see below):**
- *The engine numbers* (ENGINE_NOTES, "S1's and S2's boot, new game, title return and title routine"): S1's and S2's
  X002 boot to scene 2 entry 1 (X1OPMOV, their title), S3's to 0.1; their new game goes to 0x26.1 / 0x2E.1 (S3's 0x2B.4);
  their title return (warp 0x309) to 4.2 (X1DREAM's "quit" lines and logo, then 2.1), S3's to 1.2.
- *What needs no choice:* the layer booting into the scenario's bank (`BANK_BOOT`, as the PD Standalone), X002's boot
  scene 2 (`BANK_TITLE_SCENE`, as the PD's), and the bank's own portals: 0x2B (after a new game) -> its new game (S1
  38.1, S2 46.1) and 1 -> 4.2, in place of the S3 bank file's portal and the portals to bank 0. S1's ending already goes
  to S1's own title (2.1, no portal on 2).
- *The open choice, the title's films and logo:* X1OPMOV calls X002 export 71, which on S3's engine plays S3's
  F33OP.CPK (0xC8; after the first run SEGALOGO.CPK 0x1AD first) and loads S3's LOGO.SPR (0x191) with sound 39. S1's
  own export 71 plays S1's F3.CPK and SEGALOGO.CPK and S1's LOGO.SPR, S2's its F32OP.CPK, SEGALOGO.CPK (the same bytes as
  S3's) and LOGO.SPR (each disc's LOGO.SPR is its own; all three 143,360 bytes). Options: (a) the scenario's own files
  under S3's ids on its image (no engine change; S3's films and logo are used nowhere else on these images); (b) S3's, as
  the engine plays them now; (c) no film. *Decided 20 Nov 2026 (`DECISIONS.md`, "Campaigns, titles and films"): (a), and the films a section
  of the builder: below.*
- *Built 20 Nov 2026, behind `BANKS_OWN_TITLE=1` (tools/decomp/banks_build.py `own_title_wanted`; in the run's flags as
  `-DBANK_OWN_TITLE=1`, so every stage's stamp says which boot it was built for):* the layer boots into the scenario's
  bank (`-DBANK_BOOT`), the relinked X002 boots to the scene its disc's X002 names (`BANK_TITLE_SCENE`, read from S1
  0x0602A848 / S2 0x0602C308: 2), the bank file's portals are 0x2B (armed) -> its new game and 1 -> 4.2 (S2's 2 and 3 to
  bank 0 dropped), and the image takes the scenario's LOGO.SPR. **The default since 22 Nov 2026** (`BANKS_OWN_TITLE=0` turns it off): both flows passed on rebuilt images that day
  (S1: title 2.1, file menu 4.1, new game 43.4, 38.1, 39.1, with 2b6528b's X006 load at 0x06043D00 and b053692's xlate
  fix; S2: 2.1, 4.1, 43.4, 46.1, 47.1, with 032c69c's chapter-file load, X003's window tables at 0x0603C1D0 equal to
  S1's and the text-graphics file's pointer list at 0x002E0000). It was not the default on 20 Nov because of what the builder
  images showed (Work/analysis/standalone_titles_2026-11-20/; `boot_check --scene 2 --cart none` passes on both, about
  1,050 frames):
  - *S1 (cause found 22 Nov 2026; the earlier reading below was wrong):* its film, then its title (2.1); Start goes to
    4.1 (X1DREAM entry 1, S1's file menu), which stopped for good. The stop was not in the X032 exports: S3's X032
    exports sit at S1's addresses (0x06088000 + 12 k, the same eight calls S3's Gabriel's room makes) and S1's X1DREAM
    loads them fine. It was **X006** (the field map code, S3's file 0x1C9): S1's title scene X1OPMOV loads the engine
    modules itself, and S1's list puts X006 at 0x06046000 (S1's engine's address; S2's list has S3's 0x06043D00). On
    S3's engine X008's room set-up (0x06055190, the leader's sprite prefetch, then a call at 0x06043D00) ran into zeros:
    "GENERAL UNDEFINED INSTRUCTION", 1ST's handler looping at 0x0601B3B2 (the "CD read" seen was the leader's sprite
    prefetch, file 0xA5 at 0x1C000, queued just before). Fix: `decomp/s1/scenes/x1opmov.c` loads X006 at 0x06043D00
    with the layer on (`OPT_SCENARIO_BANKS`). Proved in the emulator on the 20 Nov own-title image by copying X006 to
    0x06043D00 at the start of 4.1 (Work/tmp/titles/fixtest.py): the file menu's dialogue (Gabriel's lines, the fairy),
    Begin, X002's new game (43.4) and the name entry ("He shall be named Synbios") all run with real input. **Not
    yet proven on a rebuilt image**: the builder run of 22 Nov stopped in Scenario 3's scene compile ("no file
    X1BTL301.BIN" in scenes.py while the tree was shared). The save calls still go through S3's X032 (export 9, 6, 17), so
    the 22 Nov save design (each scenario's own word and layout) only changes X032's side.
  - *S2:* its film, its title ("PRESS START BUTTON"), its file menu (4.1, the old wizard's room), Begin, the name entry,
    X002's new game (43.4) and the bank's portal to 46.1, then 47.1 (the ship) with the player in control: the flow
    works, but the name entry's window is drawn as scattered wrong tiles over the lower half of the room (frame 5,000:
    `s2/f5000.png`). *Traced 22 Nov 2026 (not fixed):* it is not the name entry but S2's X1DREAM's first dialogue
    window (from about 500 frames into 4.1, message 0x966, wizard's text; it persists to the end of the scene). The
    modules at 0x06036800-0x06088000 are the bank's relinked builds, the text bank's header, font ('A' glyph) and strings
    decode correctly, S1's identical window code draws right (8 x 8 frame pieces, `pmod 0x0080`), while S2's window is one
    168 x 122 VDP1 sprite (`pmod 0x1504`, `colr 0x400D`, texture at VDP1 0x09808, 5,579 non-zero bytes) whose pixels come out as
    checkered garbage, and the glyph sprites (16 x 14, `pmod 0x0808`) sit at VDP1 0x10080 on, where S1's are at 0x11C80.
    The scene's own function (0x0605E5D0) is still the original machine code, the one thing S1's port has in C; the
    *Cause found 22 Nov 2026 (second pass; the window code and its arguments are the same as S1's):* it is X1OPMOV, not
    X1DREAM. S2's title (`decomp/s2/scenes/x1opmov.c`, hand-converted that morning with the port's raw thunks) loads the chapter
    file, whose id X002 returns (`x002_chapter_file_id`, S3's numbering), through S2's file mapping (0x02431220 = `bank_file(S2, id)`),
    so another S2 file lands at 0x002E0000, X003's `x003_text_graphics_load` (export 1) copies its "window part tables" from it
    to 0x0603C1D0 / 0x0603C250 and they come out as garbage (measured in the S2 own-title image at the start of 4.1: the tables hold
    random bytes and 0x80008000 fills where S1's hold six-word part records, and 0x002E0000 does not start with the graphics file's
    pointer list): `x003_window_open` then builds a window out of those. S1's title calls `bank_s1_s3_file_load_wait` for the same
    id (banks.h: S3's id, 1ST's loader). Fixed: S2's X1OPMOV uses `bank_s2_*` names and `bank_s2_s3_file_load_wait` for the chapter
    file, and S2's X1DREAM (0x0605E5D0, 3,532 bytes, now C: `scene_pipe --disc S2`, funcdiff grid and captured calls 0 differ) has
    the same for its window palette (`bank_s2_s3_file_load_part_wait`, the end of the scene; before, the palette came from another
    file too). With the layer off the code is the same bytes as before. X1DREAM's complete-save branch (entry 9, the ending) called SF3X's scene
    API 0x0243132C in the C of 14 Nov (032c69c), which was not there in a no-cartridge Standalone; S1's had been right since 12 Nov.
    Cause (23 Nov 2026): the Ghidra drafts of Work/decomp/full/S2SC2 are from 5 Nov, made from the unified image of those days
    with SF3X's three code patches in X1DREAM (the port has made none since 12 Nov). The Japanese disc's own code, read in
    the original (Work/decomp_build/S2/originals, the Japanese file retargeted; the translated S2 disc's X1DREAM is
    byte-identical to the Japanese one): +0xFF 1, game state +0x10 = 5 (scene), +0x12 = 10 (entry), `jsr 0x0608806C` (X032
    slot 9, the COMPLETE save, no argument, no result used), +0xFF 0, then the closing lines, unconditionally. The C does that
    now (`decomp/s2/scenes/x1dream.c`, as S1's): no "go on to Scenario 3?" question, `+0x12` a plain 10 (the draft stored
    `+0x10` as a pointer into the halfword). X1DREAM's built file has no 0x024xxxxx call but the three layer-off file-load
    thunks (0x02431210, 0x02431220, 0x02431228). Other scenes' C taken from those drafts, found by a grep for
    0x0243xxxx calls: none in S1, S2 or S3; the PD's X1DREAM names the port's loader thunks 0x024312A8 and 0x024312A0
    (not touched here).
    Proof (23 Nov 2026): funcdiff of X1DREAM 0x0605E5D0 on a captured call (X032 slot 9 and the dialogue waits stubbed,
    SYNTHETIC entry 4.9 requested from the field after battle 201 of a Standalone's own new game): new C 0 differ against the
    Japanese file, the old C differed (its call into 0x0243132C ran zero memory). Same for S1 (0x0605E5D8, entry 4.3): 0 differ.
    Whole image (Definitive Standalone S2 rebuilt, no cartridge, emu/ same request): +0xFF 1, continue 5.10, X032 resident, +0xFF 0,
    scene 2.1 (frame 2,775), no PC in 0x02400000+ in 6,000 frames.
  The default (no `BANKS_OWN_TITLE`) stays as before: S3's title, Gabriel's room, file menu and name entry, then the
  bank's new game through the S3 bank file's portal; the films chosen still play there (below).
- *The films (20 Nov 2026, the builder's Films section, catalog `core/films/`; tools/disc/films.py):* each film one item,
  read from the player's disc at build time: the openings (S1 F3.CPK, S2 F32OP.CPK, S3 F33OP.CPK), the Sega logo films
  (each disc's SEGALOGO.CPK) and the endings (S1 END01-END33.CPK, built 23 Nov 2026, below; S3 F33ED.CPK). The first opening chosen goes in
  S3's place F33OP.CPK (0xC8), the first logo in SEGALOGO.CPK (0x1AD): with one of each the engine plays them as it is.
  More than one (or none): X002 is built with `OPT_FILM_PICK` and the ids (`FILM_OPEN_ID0..2`, `FILM_LOGO_ID0..2`; the
  further films at 1202 on, `banks_build.FILM_ID`, after the specials block's and the monster bank's ids), and its
  opening (x002_opening) picks one of each with 1ST's random number (0x060137BC) every time it runs; none: none plays.
  Proof on the builder images (`films` folders there): the Standalone S1 with its own opening only plays S1's F3.CPK from
  0xC8 (fire, the burning figure at frame 3,000); the S1 image with S1's and S3's openings and logos picked the film at
  1202 (S3's F33OP.CPK, as `_FOPEN2.CPK`) on its first power-on (other pictures at the same frames, the S3 logo scene at
  3,000). In an emulator a power-on always takes the same pick (the random number's state starts the same); on a Saturn
  the CD's timing varies it, and each later run of the title routine draws again. The Synchronology plays only S3's
  ending film (the user, 20 Nov 2026): its template leaves `film-ending-s1` out.
- *S1's ending films (`film-ending-s1`, 23 Nov 2026; the user, 20 Nov 2026: "Ending FMVs would also be optional. Only S3 ending
  FMV would be played during Synchronology campaign."):* the ending is S1's scene 5, X1ENDING (S1 disc file 0x1B6), which
  scrolls the credits (a task, 0x0605EFDC, text in a VDP2 bitmap drawn from a font decompressed to 0x060B0000) while its main
  routine (0x0605F1C0) plays 32 clips one after the other: it loads the movie player (S1 file 0x166, X049) to 0x06048D00,
  waits 300 frames, then for each pair of a table at 0x060610E4 (32 pairs (S1 file id, end mark) ended by -1; the ids
  0x78-0x98 are END01-END33.CPK, in a shuffled order, END23 = 0x8E is in no pair) takes a texture owner id from 1ST (0x06013C38),
  a random place (x = rand(160) - 75, y = rand(120) - 55) and calls the player, which returns when the clip ends. Each clip is a
  160 x 112 Cinepak film of 0.9-4.2 MB, 250 to 1,200 frames (4 to 20 seconds); with the credits the scene runs about 26,400 frames, then goes on
  to X1AS_OKU 125.1, as before (ENGINE_NOTES, "End of game").
  *What the Standalone did before:* the port (`port_scenes.py`) had put one generated black placeholder clip in the 32 pairs,
  all with its port-numbered file id (2610), which is not a file of the image (1,554 entries): each call returned in 2 frames
  with no clip, and the 5-argument call went to S3's player, which takes 6 (file, start sector, texture owner, x, y, end mark),
  so every argument after the file was one place off. Measured on the 22 Nov builder image: the 33 table reads 2 frames
  apart from frame 798, no player start.
  *What it does now:* (1) `decomp/s1/scenes/x1ending.c` (with OPT_SCENARIO_BANKS) calls the player with the start sector 0
  in its second place; (2) the same scene moves the player's picture buffer (its data word at 0x0604F384, 0x060AA000,
  160 x 112 x 2 bytes) to 0x060BC000: it lay over the credits' font (glyphs 0x20-0x4B, 44 of them, were overwritten when a
  clip began: broken letters in the credits); (3) with `FILM_END_S1`, `banks_build.py image` puts the 32 clips played on the
  image as `_FEND01.CPK` ... `_FEND33.CPK` (END23 left out: the table never names it) and `end_table_link` writes their image
  file ids into the table of the built X1ENDING (the order and end marks of the disc's own table, compared word for word with
  the port's); without it the table's first id is -1 and the loop plays nothing (the ending goes on to its credits and X1AS_OKU
  as before). The bank file's map is not used: the player takes the file id straight to GFS, so the ids in the table are the
  image's, and the layer (15,520 of its 15,600 bytes) needs no new entry point. The item is on in the Standalone S1 template
  and off in the Synchronology's.
  *Disc cost* (builder template defaults, S1 Standalone): +32 clips = 58.3 MiB (29,887 sectors: Track 1 506.1 -> 564.5 MiB of
  data, under the 650 MiB of a 74-minute CD-R) and 32 directory entries: the template's 1,554 become 1,586 of the table's 1,621
  in work RAM-L (the "disc files" limit counts the item's 32). A build with no other file added (no specials block) would go
  from 1,619 to 1,585: the item makes it a build that adds files, which gives S1's files S3's text places too (`reuse_more`).
  *Proof* (emulator, `emu/s1_ending_films.py`; S1 scene 5 requested from a state the game produced, S1's new game played
  through its opening to the field, 29,999 frames: the jump to the ending is SYNTHETIC, what follows is the game's code): on the
  image built with the item all 32 table pairs call the player and each plays to its end (the player's file handle holds the
  pair's id and the clip's size; frames of the clip on screen), 17,400 frames for the 32 clips, the scene ends at frame 26,437
  to scene 125.1. The credits' font stays intact (0 glyphs changed, against 44 before the buffer was moved). With the table's
  first id -1 (the item-off data: written into the loaded table, the build's own file for the item off was not built), no clip
  is called and the scene runs its credits to the same scene 125.1 (frame 27,056).
  The default builds with the films (`build.py definitive-s1` / `definitive-s2 --force`, 20 Nov 2026, the templates'
  defaults: the scenario's own opening and logo; 48 and 57 minutes with three builds side by side; no cartridge): power-on
  plays the scenario's opening from 0xC8 before S3's title (S1's burning figure at frame 3,000, `s1_default_films`),
  `boot_check --cart none` PASS (the title after about 1,110 frames), and `banks_s1test boot` (real input) goes S3's title,
  Gabriel's room, the new game (43.4) and the bank's portal into S1 38.1 (frame 5,353), 39.1, 40.1 / S2 46.1 (5,360),
  47.1, as on 18 Nov.

- *S2's title, ported 18 Nov 2026:* the port had skipped S2's rows 2-3 (X1OPMOV), whose text bank is X5JINMEI;
  `text_blocks` now lists them beside 4-6 and the port was made again (Work/port/S2bank: the new file `_2S01FC.BIN`,
  rows 2 and 3, the ids after it one higher; `PORT_S2.md` 2.2). S2's scene build compiles it (30 of 33 functions C, the
  packed build; not relinked until all are C). Still to do with the boot: S2's portals on 2 and 3 to bank 0 dropped.

**The save version word (decided 14 Nov 2026, the templates' `x-decided`: a single-scenario edition uses S3's save
layout and version word; the user, 18 Nov: "the Definitive Edition save ideally needs to be unified across all
scenarios"). Built 18 Nov 2026:**
- *What changed:* the Standalones S1 and S2 write S3's 0xF331 (`banks_build.py new_game_values`, the bank's new game;
  the disc's own word is still read and checked). The layer reads a save with S3's word into the image's own bank
  (`banks.c` `BANK_SAVES`: `BANK_BOOT` by default, the scenario's bank on S1 and S2 from `banks_build.py layer`); before,
  such a save went to `BANK_BOOT`, S3's. The PD Standalone keeps its 0xF332 and its layer is built as before.
- *What follows from the word, with no other code changed:* X002's save and load (0x0602B1D4) take S3's layout (60
  characters at +0x35D8, 60 monsters); X032's scenario digit (the word's bits 4-7) is 3, so the save is SFORCE33_nn,
  24,344 bytes (the templates' save limit), where S1's were SFORCE31 (12,904 bytes) and S2's SFORCE32 (16,248, 40
  characters); X032's list shows it as S3's (class, level, the place name message 0x20A + scene, i.e. S3's name for the
  scenario's scene number, and "Scenario 3": question 7's place names are still open).
- *Other readers checked:* X002's load is the only bank choice by the word (`bank_after_load(0, version)`); X002's
  carry-over (export 32) treats the Standalones' saves as scenario 3's (all 60 characters, flag 0x162); X032's
  complete-save count (export 26) counts them as before (it takes 0xF31x-0xF33x); S3's
  own new-game import looks for scenario 2's complete saves as SFORCE32 (0x3F78 bytes), so a Standalone S2's COMPLETE
  save is no longer one it finds (question below). The PD's rules (`decomp/pd/x032.c`, de95661) are unchanged: its
  Special Battle games keep 0xF332 and their SF3_PREM files; among S3's files the PD Standalone's list refuses 0xF332 and
  0xF33x at scene 0x2B (S3's opening backup), so a Standalone save now passes as an S3 save, except one made at its own
  scene 0x2B (S1 X1SARA3, S2 X1BTL237); nothing tells a Standalone save from an original S3 save (`DEF_SAVE_MARK` is
  not defined).
- *Proof, Definitive Standalone S1* (`tools/builder/build.py definitive-s1`, 31 minutes, no cartridge needed; the bank's
  new game "version 0xf331"; `emu/banks_s1test.py`, outputs Work/tmp/s2title/test/s1v): `boot --cart none` through S3's
  title, file menu and name entry into S1's new game (38.1, 39.1, 40.1); `base` 1,360 frames later in X1OP103 with the
  player in control (real play); `save`: S1's Saraband church (row 44) entered by a request from the base (a jump:
  SYNTHETIC), the save made through the priest's menu: the save buffer's +8 0xF331, X032's digit 3 (SFORCE33_nn, 24,344
  bytes); "No", the title return (S3's Gabriel's room after 52 frames), Continue: bank 1's church again after 3,832
  frames, the player in control, the version word 0xF331, the character records as saved (game state +0x28 and flag
  byte 0x06030FC1 as before 18 Nov). `save --reset` (new: a power cycle after the save): S3's title on the fresh boot
  after 962 frames, Continue: the church after 2,752 frames, the same results.
- *Proof, Definitive Standalone S2* (`build.py definitive-s2`, 38 minutes, no cartridge; "version 0xf331"; tag s2v):
  `boot --cart none` into S2's new game (46.1, 47.1, battle 201 at 7.1); `emu/battle_cont.py` from the boot's end: battle
  201 AI-led, left at frame 4,955 with no forced win, back to X1SNIOKI; `base` 2,040 frames later at 47.9 (real play
  throughout); `save --church 54 --priest-dx 60`: S2's Saraband church (row 54) by a request (SYNTHETIC), saved: +8
  0xF331, digit 3; the title return (185 frames) and Continue: bank 2's church after 3,958 frames, the player in control,
  0xF331 after the load, the records as saved (game state +0x28, flag byte 0x06030FC1); `--reset`: the fresh boot's title
  after 962 frames, the church after 2,758, the same.
- *Question for the user (open):* with one word, a Standalone S1/S2 save and an original S3 save look alike to every
  file menu (the same SFORCE33 name, size and word): an original S3 disc lists a Standalone save as its own and would
  load it as an S3 game, a Standalone lists an original S3 save and would read it into its scenario's bank, and S3's
  import doesn't find a Standalone S2 COMPLETE save. Options: (a) leave it (the Definitive saves are only for Definitive
  discs); (b) a mark of Definitive saves (`DEF_SAVE_MARK`, the PD's hook) that every Definitive file menu checks; (c) a
  name of their own, as the PD keeps SF3_PREM_nn apart (then also the PD Standalone's import list and S3's import).

### 13.4 Byte identity with the option off

`banks_build.py ref WHAT` (a `git archive` of HEAD: the reference and the frozen build tools) against `new WHAT` (the
repository's C with everything above), `compare WHAT`, 12 Nov 2026: the packed build of the 35 modules
(`build_modules.py --pack --pack-keep`) 35 of 35 byte-identical and the manifests equal; the packed scene builds
(`scenes.py build`, SCENES_PACK=1) S3 169 of 169, S1 159 of 159, S2 196 of 196, PD 28 of 28. (S1 first had 5 files
apart: one call through `((void (*)(int))0x2718098)` rewritten to an s32 name took another register; `unthunk.py` now
keeps such a cast and names only the number.)

### 13.5 RAM without the cartridge (measured)

| Item | Bytes | Where |
|---|---|---|
| the layer's code and constants | 6,344 (12 Nov 2026, §13.9.1; of it the 45 entry stubs 540, S1's 5 engine functions and its actor numbering about 550, X007's battle reads and S1's COMPLETE save about 250, the map's look-up by runs about 90; the CD queue's stall watch, 216, retired) | 0x06024620, 1ST's old directory table |
| its state | 9,116: the resident buffer 6,144 (3 sectors: S1's resident part is 4,384 with the map as runs, S2's 5,540; their new games 20), `BankCampaign` 2,636, the swaps' saved entries 224, S1's actor numbering 88, the rest 24 | the same |
| **the layer, in all** | **15,456** of the old table's 15,600 (12 Nov 2026: the table's place read from GFS's descriptor, §13.11; 15,440 on 12 Nov evening: `bank_s1_complete_save` retired, §13.10; 15,460 before; 15,420 before the module reload after a save read, 13.9.1; 15,592 with the stall watch and one map id a file; 15,056 before X007's reads) | |
| GFS's directory table | 19,452 (1,621 entries; Definitive S1 uses 1,619, Definitive S2 1,608 with its battle builds, §13.9; with the files switches add, the HQ Bestiary's and the specials block, S1 1,555 (its files then take S3's text places too) and S2 1,610, §14; 17 Nov 2026: S2 1,508, its files in S3's sprite-sheet places too) | work RAM-L 0x0020B400-0x0020FFFF when every text bank ends before it (the translation's); Definitive S2 from the translation (17 Nov 2026): work RAM-L 0x0020B800-0x0020FFFF, 1,536 entries (18,432 bytes), after its `_2T02D2` laid out tight (47,068 bytes; §14, "Definitive S2 without the cartridge: done"); on the original discs, whose Japanese banks reach 0x0020FFD0, the RAM cartridge (§13.11) |
| S1's battle block and battle functions | 0 more: in S1's X007 and X013 builds, the free ends of their code regions (§13.8) | |
| X002's hooks | in X002's own region (relinked: 828 bytes still free) | |
| 1ST's hook | 0 (the same code size) | |
| the scenarios' own items (§13.8.9-13.8.10) | 0 more: their rows (432) at the end of X002's relinked code region, their text (1,544) near the end of X003's, the icon tables' 72 more entries and moved spell tables in X011's, X021's and X026's; their 3 icons (734) after ITEM_CG.DAT's end, before 0x002E8000; their counts in bytes 238-255 of the depot and deals tables | |
| stack | about 1 KB once, at the new game (the names kept while X033 runs) | |

New RAM against the original game: 15,456 + 19,452 - 15,600 = **19,308 bytes** (12 Nov 2026; 19,292 on 12 Nov evening; 19,312 before §13.10, 19,272 before 13.9.1; 19,444 with the stall
watch; 18,908 before X007's reads), all of it the 19 KB of work RAM-L
that is zero in every scene state of the translated discs (with the original discs' text the table goes to the RAM
cartridge instead, §13.11); nothing in work RAM-H beyond what 1ST's table had. (The design's estimate, §8, was
21,260.) The levers of §8 still apply: build-time file ids (the map: 716 bytes for S1 and 1,068 for S2 as runs, §13.9), the stubs
(432) once the layer's link is settled, no story slot for the active bank (384).

### 13.6 Tests (12 Nov 2026; `emu/banks_s1test.py`, outputs `Work/banks/test`)

The reference for S1 on S3's engine is the unified image (`Work/images/unified131.cue`, SF3X's build, the cartridge
on), used only to test; the Definitive S1 image runs with the cartridge off.

- **Power-on to S1's opening** (`boot`, the title input, 40,000 frames): the title, Gabriel's room, Begin and the name
  entry, then the portal into bank 1 at frame 5,354 and S1's scenes 38 (X1OP101), 39 (X1OP102) at 5,882 and 40
  (X1OP103) at 9,494; the unified image (its scenario question answered Scenario 1) reaches them at 5,541, 5,973 and
  9,587. The pictures match (the town at 8,000, the hall with S1's portrait from the S1 X022 build at 20,000, the
  player's control in X1OP103 at 40,000). After it: GFS's table in work RAM-L equal to the disc's records (1,608
  files, the swaps applied), the game state's version 0xF310, gold 500, leader 0, scenario and force 1, Synbios and
  Dantares in force 1 (X1OP103's join through `bank_s1_x022_join`), the layer's campaign in bank 1, single mode.
- **Every S1 row** (`rows`, 3,000 frames, the auto input, the same seed; both sides from a field base in X1OP103,
  the image's given the reference's logic bytes first: a SYNTHETIC base, since two new games on two engines roll
  other stats; the version word and the map's file id left out). The 137 rows without a battle id: 43 identical,
  91 the same values apart from speed (the decomp engine's speed against the original's with SF3X, the accepted
  class), 3 differ: S1's own title (2 X1OPMOV) and file-menu and ending scenes (4 and 160 X1DREAM), which run the new
  game's reset: X033's start rows are S1's here (the swap) and S3's in SF3X, and X1DREAM's ending calls SF3X's scene
  API 9. Not on Definitive S1's path (§13.3, 1). The 36 battle rows: 1 identical and 12 the same values apart from
  speed within 3,000 frames (their opening scripts), 22 with other monster values (S3's monster tables: no per-bank
  X019/X007/X013/X014/X017 builds yet), 1 stopped (8 X1BTL103, packed: 1ST's exception screen, not yet traced; the
  battle files still name cartridge RAM, below).
- Two faults the tests found and the layer now handles: X1JIN01 (and 9 more field files) read S1 X008 slot 10's data
  from cartridge RAM (now S1's X008 build); X1BALSA's cutscene needed S1's actor numbering (X008 above).

### 13.7 Not done yet

(12 Nov 2026: S1's battles, the title return and S1's ending are §13.8.)
- S1's 12 own items: done (ids and rows §13.8.9; names, icons and counts §13.8.10, 12 Nov 2026).
- The save: the file menu shows S3's place names for an S1 save (question 7); the campaign block and
  `bank_before_save` (the cut).
- S2 and the PD: the same path (their bank files, transplants and their own engine differences). S2's first steps: §13.9.

### 13.8 S1's battles (12 Nov 2026)

#### 13.8.1 The monster bank as per-bank builds

The bank file's swaps (§13.2) now give 11 engine files S1's builds: X033, X022 and X008 (§13.1), and
- **X019** with S1's 142 stat records where S3's 212 are (0x060A0EB0; X012 0x0607534C reads them once per battle);
- **X007** with S1's HUD figure table in place (0x0605CCE0, 192 x 4, the same size), S1's battle functions after its
  code (13.8.2) and the bank's **battle block** (`BankBattle`, banks.h) at the end of its code region,
  `BANK_BATTLE_ADDR` 0x0605C400 (520 bytes): the tables that don't fit in place, with the flags of S1's rules. X007
  runs every battle and stays in memory through it, so the battle modules read the block while its magic is there
  (`BANK_BATTLE_READY`): S3's own X007 has nops there, X008 in the field its data;
- **X013** with S1's battle AI search after its code (13.8.2);
- **X014** with S1's combat scenery (28 maps, their per-terrain stage lists) in place of S3's table (0x06099EDC,
  736 bytes), file ids to Definitive S1's;
- **X017** with S1's monster portrait list (S1 X017 0x0608E680) where S3's is (0x0608E8C8);
- **X023** with S1's 41 shop lists in S3's place (lists 0x0607CED8, table 0x0607D718);
- **BTLENKEI.DAT** -> the port's `_SK0000.DAT` (S1's combat backdrops), **FACE64M.DAT** -> S1's own (from the S1 disc),
  **ENEMY.CHP** (file 0xC3, the HUD figures) -> S3's with S1's own figures appended (the port's `_SH0000.CHP`: Sniper
  Elf, the Refugee, Garosh), S1's table entries for them rebased: no code for them.

The module C reads the battle block behind the option (off, every object is the same as HEAD's):

| Module | Function | With the block |
|---|---|---|
| X005 | export 39 (0x060413FC) | the monster -> sprite alias pairs (S1: 30) |
| X007 | 0x06056698 (a unit's sound) | the monster -> sound pairs (S1: 79; S3's room holds 31): `bank_sound_pairs` |
| X007 | 0x06054A30 (the battle's sheets) | `BANK_BT_NO_SETS`: no extra monsters preloaded (S1 has no ENEMYS.CHP: S3's campaign variables would name S3's sets through S1's alias; SF3X build 30 found battle 103 faulting on it): `bank_extra_monster` |
| X014 | 0x06099DE0, 0x06098CC4, export 76 | the monster -> model pairs (S1: 43; S3's room 14, X014's variables follow its file); S1's own 8 models past S3's 0xD2 (Sniper Elf, the five Refugees, Elbesem Statue, Garosh) are files of their own |

X007's reads go through the layer (`bank_sound_pairs`, `bank_extra_monster`, `bank_sheet_members`, `bank_key_record`),
so X007's own code grows by 20 bytes: its relink places the functions in the original's order around two data
islands, and `x007_battle` must still fit before the one at 0x0605A1CC (40 bytes spare); the first version, with the
checks in X007's C, pushed it past the island and left 3.2 KB unused (500 bytes free at the region's end).

#### 13.8.2 S1's battle functions and the cartridge words

S1's battle files name S1 engine functions S3 lacks, which SF3X's port copied to cartridge RAM (0x02718000+,
`tools/port/transplant.py`): the battle header's terrain rules (slots 37-40: S1 X012 0x06070F4C, 0x06070FF4,
0x06071048, 0x060710A8, with their 704 bytes of tables), X007 slot 20 (a unit's map sprite refreshed, X1BTL102),
X012 slot 20 (a spell's area, X1BTL111/112) with its inner routine 0x060724C4, X012 slot 47 (the battle AI's search,
1,920 bytes, X1BTL114/115). `banks_build.py banks` links S1's own code of these (from the player's S1 disc, its engine
references translated by the port's address map and then through the relinked modules' maps: `transplant.build`'s
new `remap`) after the code of S1's X007 build (2,168 bytes) and, for the AI search, of S1's X013 build (X013, like
X007, stays in memory through a battle; X012's place is X022's during a battle's cutscenes).

`banks_build.py image` then links the built S1 scene files (`link_s1`, copies in `Work/banks/s1link`): every word
naming SF3X's cartridge code becomes what replaces it. The headers' slots 37-40 (35 battle files) and the calls of the
three battle functions name S1's code in X007 and X013; in the packed files' original code (X1BTL101, X1BTL103,
X1BTL107) the loader thunks and the field functions name the layer's entry points; X1DREAM's call of SF3X's scene API
9 named the layer's `bank_s1_complete_save` (13.8.4) until the port lost SF3X's patch (12 Nov 2026 evening, §13.10: S1's
own code calls X032 slot 9 again; the layer's entry retired). No built S1 file names cartridge RAM any more.

#### 13.8.3 S1's battle rules (`BANK_BT_S1_RULES`, as SF3X ran S1's battles)

| Module | What |
|---|---|
| X007 export 2 (0x0605B67C) | S1's numbering of the battle's actors: one whose condition fails takes no id (SF3X's `objects.c` did it for X007's placement as for X008's) |
| X007 battle (0x0605A1D0) | the key characters 0, 20, 31, 7 lose the battle only when deployed on the player's side (+0x98, +0x97 0), at the round's start and after each action (SF3X's `rules.c`, build 27): S1 loses with its leader, and a character an S1 game doesn't field keeps whatever its record says (one fallen and not revived lost every later battle). `bank_key_record` gives such a character's checks a record standing at 1 HP |
| X012 0x06074CD0, X007 0x06054A30 | front mode 2 (S1's battle 28, the dam team): table 4 deployed from the controlled force's benched members, and the battle's sheets for the whole force (`bank_sheet_members`; S1 X012 0x0607494C, X007 0x060564FA; SF3X's rules B and E) |
| X013 0x06082584 (after every hit) | S1's Titan (monster 0x6A) breaks its arms at 5,000 and 4,000 HP left, each once (flags 0x2F0, 0x2F1), with the cut-in and messages 0x94E / 0x94F; the left arm raises S3's no-damage barrier (+0x9A low nibble 7) |
| X006 map init | an S1 battle's map gets header bit 0x08 in RAM (the combat backdrop's bitmap screen; SF3X build 59), by the layer (`bank_s1_numbering`) and the battle id, since X007 may not be in yet when the map loads |

#### 13.8.4 The title, S1's ending

- **The title** (the engine's warp 0x309, scene 1 entry 2): S1's bank file has a portal on its scene 1 (X1SHOP_T,
  S1's debug shop, which no S1 scene requests) to bank 0's scene 1 entry 2, S3's Gabriel's room and file menu: the
  title flow Definitive S1 starts with (§13.3, 1). From there Begin starts S1's new game again (the portal on 0x2B),
  Continue reads a save into its bank. S1's churches ask "quit?" after a save and take this warp.
- **S1's ending** (X1DREAM 4.3, after the last battle): the COMPLETE save (X032 slot 9), then S1's closing lines and
  logo, as S1 does (§13.10: S1's own code since 12 Nov 2026 evening; before, the layer's `bank_s1_complete_save` stood in
  for SF3X's scene API 9). SF3X's port asked there whether to go on to Scenario 2.

#### 13.8.5 Tests (`emu/banks_s1test.py`, image `Work/banks/images/s1d`, outputs `Work/banks/test/s1d`)

- **Power-on to S1's opening** (`boot`): as §13.6 (scenes 38, 39, 40 at frames 5,353, 5,881, 9,495).
- **Save and continue** (`save --tag s1d`): from the field base (X1OP103), S1's Saraband church (row 44, X1CHUR01);
  the leader beside the priest (actor 0x3D), C talks: his greeting and menu, Save, "make a record?" Yes, New, System
  memory, saved; "continue now?" No: the church's quit (the warp 0x309) through the portal to bank 0's Gabriel's room
  (51 frames), his goodnight, the intro and title (Start), his file menu, Continue, the record: bank 1 again (its
  rows, the version word 0xF310), the character records, game state and event flags as they were saved (apart from
  game state +0x28, the leader's facing the save writes, and flag byte 0x06030FC1: flags 0x108-0x10F), Gabriel's
  continue lines, then the church with the player in control. Passed.
- **S1's battles to their end** (`battles ref TAG [ROWS] --cap 60000 --roster`; `Work/banks/test/TAG/battles`, the
  reference's runs kept in `Work/banks/test/ref/battles_cache`): each battle row requested from the field base on
  both images, S1's 21 characters in force 1 (12 active, 9 in reserve; with all 21 active X007's sheets for them ran
  over the battle's own sheet, and the reference faulted too), every unit of the player's side AI-led, the auto
  input, the random seed the same every frame; to the end of the battle (the scene leaves the row), or at 60,000
  frames every enemy on the field to 0 HP and on to the end (a forced win, as `story_run.py`). SYNTHETIC bases (the
  reference's logic bytes; on images with the registry's item ids the characters' item words translated from SF3X's,
  so Kahn wears S1's bound Orb as 0x12F). The verdict leaves out the play time (game state +4..+7) and item bytes that
  differ only by the renumbering (§13.8.9). Final round (12 Nov 2026, 07:45): image **s1g** (Work/banks/images/s1g:
  the stall watch §13.8.8, S1's items §13.8.9), row 8 on **s1h** (s1g with S1's stage lists padded, §13.8.6 10):

  | Row | Battle | Reference (unified131) | Definitive S1 | Logic |
  |---|---|---|---|---|
  | 6 X1BTL101 | 0x01 | won, round 2, frame 8,845, scene 51 | won, round 2, frame 8,707, scene 51 | the same values apart from speed |
  | 7 X1BTL102 | 0x02 | won, round 11, frame 43,166, scene 54 | won, round 11, frame 41,858, scene 54 | the same values apart from speed |
  | 8 X1BTL103 | 0x03 | **stops** (the same picture 3,000 frames) at frame 17,475 | won, round 10, frame 29,492, scene 73 | the same values apart from speed until the stop |
  | 9 X1BTL104 | 0x04 | won, round 20, frame 44,423, scene 10 | won, round 20, frame 41,824, scene 10 | course: 20 bytes |
  | 10 X1BTL105 | 0x05 | won, round 12, frame 33,888, scene 102 | won, round 12, frame 32,056, scene 102 | the same values apart from speed |
  | 11 X1BTL106 | 0x06 | forced win (round 29), frame 63,259, scene 102 | forced win (round 33), frame 63,468, scene 102 | course: 1 byte |
  | 12 X1BTL107 | 0x07 | won, round 16, frame 57,724, scene 70 | won, round 16, frame 52,987, scene 70 | the same values apart from speed |
  | 13 X1BTL108 | 0x08 | forced win (round 14), frame 60,766, scene 71 | forced win (round 15), frame 60,574, scene 71 | course: 2 bytes |
  | 14 X1BTL109 | 0x09 | forced win (round 8), frame 65,023, scene 15 | forced win (round 10), frame 64,864, scene 15 | course: 9 bytes |
  | 15 X1BTL110 | 0x0a | forced win (round 12), frame 65,169, scene 72 | forced win (round 13), frame 65,646, scene 72 | course: 1 byte |
  | 16 X1BTL111 | 0x0b | won, round 8, frame 39,633, scene 90 | won, round 8, frame 36,279, scene 90 | course: 27 bytes |
  | 17 X1BTL112 | 0x0c | forced win (round 16), frame 67,706, scene 92 | forced win (round 18), frame 67,938, scene 92 | course: 5 bytes |
  | 18 X1BTL113 | 0x0d | forced win (round 10), frame 61,770, scene 98 | forced win (round 10), frame 61,742, scene 98 | the same values apart from speed |
  | 19 X1BTL114 | 0x0e | forced win (round 11), frame 67,356, scene 78 | forced win (round 12), frame 67,898, scene 78 | course: 55 bytes |
  | 20 X1BTL115 | 0x0f | forced win (round 12), frame 60,238, scene 97 | forced win (round 12), frame 60,109, scene 97 | the same values apart from speed |
  | 21 X1BTL116 | 0x10 | forced win (round 15), frame 62,675, scene 130 | forced win (round 16), frame 63,027, scene 130 | course: 4 bytes |
  | 22 X1BTL117 | 0x11 | forced win (round 19), frame 62,367, scene 80 | forced win (round 20), frame 62,598, scene 80 | course: 4 bytes |
  | 23 X1BTL118 | 0x12 | forced win (round 15), frame 61,457, scene 24 | forced win (round 16), frame 62,456, scene 24 | course: 10 bytes |
  | 24 X1BTL119 | 0x13 | **stops** (the same picture 3,000 frames) at frame 21,137 | forced win (round 8), frame 68,298, scene 113 | the same values apart from speed until the stop |
  | 25 X1BTL120 | 0x14 | not won, frame 30,745, scene 115 | not won, frame 28,145, scene 115 | the same values apart from speed |
  | 26 X1BTL121 | 0x15 | **stops** (the same picture 3,000 frames) at frame 33,813 | forced win (round 11), frame 61,514, scene 136 | the same values apart from speed until the stop |
  | 27 X1BTL122 | 0x16 | forced win (round 12), frame 66,378, scene 135 | forced win (round 13), frame 66,766, scene 135 | course: 3 bytes |
  | 28 X1BTL123 | 0x17 | not won, frame 45,654, scene 139 | not won, frame 56,604, scene 139 | course: 6 bytes |
  | 29 X1BTL124 | 0x18 | not won, frame 43,287, scene 99 | not won, frame 38,502, scene 99 | course: 4 bytes |
  | 30 X1BTL125 | 0x19 | not won, frame 16,206, scene 149 | not won, frame 15,043, scene 149 | the same values apart from speed |
  | 31 X1BTL126 | 0x1a | not won, frame 35,574, scene 149 | not won, frame 33,872, scene 149 | the same values apart from speed |
  | 32 X1BTL127 | 0x1b | not won, frame 31,506, scene 149 | not won, frame 28,408, scene 149 | the same values apart from speed |
  | 33 X1BTL128 | 0x1c | not won, frame 48,590, scene 149 | not won, frame 35,196, scene 149 | course: 28 bytes |
  | 34 X1BTL129 | 0x1d | not won, frame 38,672, scene 149 | not won, frame 34,774, scene 149 | the same values apart from speed |
  | 35 X1BTL113 | 0x79 | forced win (round 20), frame 75,000, no end | forced win (round 22), frame 75,000, no end | course: 1 byte |
  | 36 X1BTL198 | 0x7a | forced win (round 34), frame 65,447, scene 2 | **fault (1ST's address-error report)** at frame 40,199 | the same values apart from speed until the stop |
  | 37 X1BTL199 | 0x7b | won, round 9, frame 30,231, scene 2 | won, round 9, frame 27,362, scene 2 | course: 6 bytes |
  | 152 X1BTL130 | 0x1e | forced win (round 6), frame 60,026, scene 156 | forced win (round 7), frame 60,513, scene 156 | course: 8 bytes |
  | 153 X1BTL131 | 0x1f | forced win (round 12), frame 60,713, scene 157 | forced win (round 12), frame 60,240, scene 157 | course: 1 byte |
  | 154 X1BTL132 | 0x20 | forced win (round 10), frame 60,686, scene 158 | forced win (round 10), frame 60,464, scene 158 | course: 2 bytes |
  | 155 X1BTL133 | 0x21 | not won, frame 6,052, scene 149 | not won, frame 5,800, scene 149 | the same values apart from speed |

  "Course" is the battle going another way after a combat that rolls differently (HP and MP, positions, AI words,
  EXP, weapon-skill points, statuses, the round count): the image a round or two further when the forced win comes;
  values the battle produces, not tables. Every row ends as the reference's but four: 8, 24 and 26 stop on the
  reference (24 a black picture, 26 its "CD READ ERROR"; 8 a wait the auto input doesn't answer) and go to their end
  on the image; 36 (battle 198) faults on the image only (§13.8.7, the twelfth member's sprites over its sheet).
  On the way (images s1d-s1f): the black pictures of 107-109 were the CD queue's stall (§13.8.8); battles 127 and 129's
  bosses had other attack and defence (S1's own items, §13.8.9); and before the harness's item translation every
  image ran Kahn with an unknown accessory (his Orb's SF3X id has no row on the image), which also changed battles
  111/112's Orb scans.
- **Option off, byte-identical** (12 Nov 2026, after each change: the stall watch (`--newout new9m|new9`) and S1's
  items (`new10m|new10`), each against `--refout ref6`, the frozen copy `sf3sync_banks_ref2` = HEAD 476038f with
  scenes.py VERSION 6): the 35 packed modules and their manifest, the packed scene builds of S3 169, S1 159, S2 196,
  PD 28.

#### 13.8.6 Provisional choices (the user's to make)

1. **The title from inside S1** (the warp 0x309: a church's quit, the battle map's free-look exit): back to S3's
   Gabriel's room and title (bank 0), the way Definitive S1 starts (§13.3, 1). S1's own engine goes to its X1DREAM
   (scene 4 entry 2).
2. **S1's Titan** breaks its arms in SF3X's form (5,000 / 4,000 HP left, each once by its flag; the left arm's barrier
   S3's no-damage status). S1's own code compares 4,999 / 3,999 against the HP before the hit, so a hit past both
   thresholds breaks only the right arm (ENGINE_NOTES).
3. **Defeat in S1's battles:** the leader, and Synbios, Medion, Gracia, Julian only when deployed (SF3X's rule).
4. **S1's ending:** the COMPLETE save, then S1's closing lines and logo (S1's flow); SF3X asked there whether to go
   on to Scenario 2.
5. **Monster portraits:** S1's own list and FACE64M.DAT: a monster S1 gives no portrait shows the game's empty frame.
   SF3X makes one from its battle figure.
6. **S1's battle functions are S1's own machine code** (the port's transplants, linked by the builder), not C yet:
   2,168 bytes in S1's X007 build, 1,920 in its X013 build.
7. ~~The CD queue's stall watch comes with the scenario layer.~~ Settled 12 Nov 2026: it is the engine's own bug fix,
   `OPT_FIX_CD_STALL` (on by default, every edition; §13.8.8), and the Definitive S1 builds compile with it.
8. **Battle sheets past S3's largest** (§13.8.7) are left where they are: in a battle with 12 active members, the
   twelfth member's map sprites overwrite XBTL198's last 4,780 bytes (and XBTL102's with a twelfth member); battle 198
   then ends in 1ST's address-error report (with 11 active it runs to its end). Battle 198 goes to S1's title when it
   ends and is in the register's unused list (`CODE_DATA_REGISTER.md`); battle 102 is S1's second battle. Where the
   ~20 KB could go and the ways to do it: §13.8.7 (12 Nov 2026: no place shown free yet).
9. **S1's own items take S1's own rows** (§13.8.9; `REGISTRY.md` §1.4's proposed rule), with the registry's ids
   0x12C-0x137, and their own names, descriptions and icons (§13.8.10).
10. **Combat stages for terrains 8-15 on S1's maps:** S3's X014 picks a stage by terrain 0-15, S1's per-terrain lists
    have 8; terrains 8-15 take S3's own stages (X2ST908-915, S3's default list), as the graphics fallback rule does.
    Before, they read past S1's list: X1BTL103's combat on terrain 12 took a sprite file for a stage and ended in 1ST's
    address-error report (x014_bounds_add, image s1g). SF3X's lists had the same 8 entries (whatever followed them in
    its bank data).
11. **How many of S1's own items the depot and the deals hold:** 0-9 each, as S3 holds its items without row flag 0x80
    (S1's rows have none), in the tables' last bytes (255 down), which S3 never writes, so S3's layout and its saves
    stay as they are (§13.8.10). The registry's merged layout (`registry_items.h`: nibbles for every id, then the
    counters) would move S3's counters. S1's own engine kept its depot otherwise; a byte would allow 99.

#### 13.8.7 Not done

- ~~S1's 12 own items: their names, icons and counts~~: done 12 Nov 2026 (§13.8.10).
- **Battle sheets past S3's largest** (SF3X `chr_register`, the cartridge copy of their last frames): S1's
  XBTL102/XBTL198 sheets have their last frame at 0x5194C and 0x511AA (S3's largest 0x4B8AC), and end at 0x51DF4 and
  0x5175C from 0x00210000. Checked on the image (12 Nov 2026, `Work/banks/scratch/sheet_watch.py`): **combat scenes
  don't reach them** (battle 102 whole, 11 rounds: the sheet equal to its file from the battle's start to the end;
  X014's work RAM-L loads start at 0x290000). **X007's battle start does**: it loads each active member's map sprites
  downwards from 0x290000, and with 12 active members the twelfth starts at 0x002604B0, over XBTL198's last 4,780
  bytes (battle 198 in the test). Battle 102 loaded 11 (lowest at 0x00263D10, clear); a twelfth would overlap its
  sheet by about 6.4 KB. S3's largest sheet leaves about 12 KB clear of 12 members. The test's run of battle 198 with
  12 active members ends in 1ST's address-error report at about frame 40,100 (x011_readout -> x003_print_codes ->
  x003_char -> x003_elem_alloc, X003's text-element pool), with 11 it runs to its end. Not handled: the frames would
  need about 20 KB elsewhere (SF3X moved everything past 0x4A000 to the cartridge), and the layer is full. In S1's
  own play battle 102 is the second battle (a force of a few members); battle 198 (row 36) goes on to S1's scene 2
  when it ends, in the reference's run too.
  **Where 20 KB could go** (12 Nov 2026, `Work/banks/scratch/sheet_room.py`: battles 198 and 102 on image s1h with 12
  active, zero runs of 2 KB and more at frames 1,000, 6,000 and 12,000): work RAM-L has none outside X014's combat
  area (0x002CA200-0x002CE1FF, 16 KB, is X014's while a combat scene runs) and the directory table now fills
  0x0020B400-0x0020FFFF; work RAM-H stays zero at 0x060D5A00-0x060DC8FF (28 KB) and 0x060E5000-0x060E9CFF (19 KB) in
  both battles, but no module's C names those places (SGL's work areas sit at the top of work RAM-H), so they would
  need a check across combat scenes and other battles first. The member sheets themselves are each class tier's
  own file part (15 KB for the twelfth here): no smaller form without other art. Options, none taken (provisional
  choice 8): (a) leave it; (b) X007's sheet loading (`x007_sheets_load`, under the option) stops its descent at the
  scene sheet's end and puts the rest in such a place, once it is shown free; (c) as SF3X, the scene sheet's frames
  past S3's largest (about 22 KB) moved there and X005's frame table pointed at them. Neither battle can have 12
  active members in S1's own play at that point (198 is unused), so nothing a player meets depends on it now.
- **X013's packed build with the option fails** (`--pack-keep`: `x013_after_hit`, 0x06082584, an empty function in
  the original, takes S1's Titan code and finds no place). The image uses the relinked X013, so nothing runs it; a
  packed option-on build would need the Titan check moved (into the layer, which the stall watch's 216 bytes would
  make room for, or after another X013 function in its slot, as 1ST's stall watch is) or that function's C shorter.
- **Row 37's flags** (battle 199, in the register's unused list): 0x841, 0x8A4, 0x8DB, 0x8E7, 0x90A/B and 0x951 set
  only in the reference's run: both win in round 9, then go to S1's scene 2 (X1OPMOV); the reference's run reaches
  scene 0 within the 600 frames after the battle and the image's stays in scene 2, row 2's known difference (S1's own
  title flow against SF3X's, §13.6). Not traced flag by flag.

#### 13.8.8 1ST's CD queue stalls in a combat scene (the black pictures of battles 107-109)

Image s1d stopped in three of S1's battles (107, 108, 109) on a black picture during a combat scene. The cause is
the engine's own (`ENGINE_NOTES.md`, "The queue's stall inside a combat scene"; `BUGS_AND_FIXES.md`, "S1 battle 1:
Dantares's attack never loads"): X014 queues its model and stage files with no address before reading their parts,
1ST then sets each whole file reading, and their read-ahead fills the CD block's 200 sectors (battle 109: a monster
model 52, X8PC01X 142, S1's stage 33). The combat's sound bank (F_HONE.TON), queued first, gets no sectors; 1ST's
load job pauses and nothing lifts the pause, since X014 only polls. The reference (unified131) stalls at the same
point and SF3X's watchdog (build 55, `cart/boot.c cd_queue_tick`) frees it 31 frames later. Not S1's Refugee
models nor its stage lists, the leads before.

The layer now does what SF3X's watchdog does: `bank_cd_stall` (banks.c), called by 1ST's load job
(`s1st_load_job`, under the option, once the layer is in) while the queue is paused. After 30 calls on the same
stalled read (its record and the frames it has taken unchanged) it stops and closes the open load slots no queued
read uses (their later reads open them again) and lifts the pause. Files with a queued read stay open (SF3X's first
version closed one under transfer and work RAM was overwritten). 216 bytes of layer code, a stub and 8 bytes of
state; 1ST's job is 732 bytes with the call, its slot's size, so the packed 1ST keeps it in place. With the option
off every build is byte-identical (12 Nov 2026: the 35 packed modules and manifest, S3 169, S1 159, S2 196, PD 28).
Image s1e: battles 107-109 to their end as the reference (§13.8.5).

**Since 12 Nov 2026 it is the engine's own bug fix**, `OPT_FIX_CD_STALL` (options.h; on by default in every edition,
the builder's "No black screen in combat"; `BUGS_AND_FIXES.md` §1): the same watch in 1ST itself
(`s1st_load_unstall`, after `s1st_sound_pump` in that function's slot, since the packed 1ST has no room in the
job's; the paused frames counted in the high half of the read's frame count 0x06021554, the slots dropped as
`s1st_load_drop` drops a file), so S3's own builds have it without the layer. The Definitive S1 builds compile with
it (`banks_build.py` OPT_FLAGS), so the layer's `bank_cd_stall` is no longer called. (12 Nov 2026: retired. Its 216
bytes of code and 8 of state are gone; its stub slot stays as a bare return, `banks_build.py` RETIRED, so the later
stubs keep their addresses; 1ST's load job no longer names it, so with OPT_SCENARIO_BANKS and without the fix the
original stall stays, as in every build without the fix.) Checked: option off, byte-identical; on, S3's
battles 301, 305, 311, 317, 323 and 329 from power-on against an image differing only in 1ST's option
(`emu/game_lockstep.py`, tag cstall, 6,000 frames each): the same logic values (3 identical, 3 apart from speed,
the packing's other layout: battle 311's watch never counts past 29, `Work/banks/scratch/stall_probe.py`). Image s1j
(the layer and 1ST's fix, the layer's watch not called): battles 107-109 to their end as on s1e (107 won in round 16
as the reference; 108 and 109 the forced win at the cap, the next scene the reference's), 127 and 129 the reference's
values apart from speed.

#### 13.8.9 S1's own items: the registry's ids and their rows

The port's data and the S1 scene C named S1's 12 own items by SF3X's ids (0x1D0-0x1DB); X002 has rows for 0-299
only, so X002's look-up (export 41) read other bytes for them. Battles 127 and 129 showed it: their bosses carry the
Negate Cane and the Spark Blade, and their attack and defence came out other than the reference's (battle 127's
defence 0). Now (12 Nov 2026), behind the option:

- **Ids:** the registry's 0x12C-0x137 (`data/registry/items.json`). The builder rewrites SF3X's ids in S1's builds of
  X019 (the monster records' weapon, accessory, items and drop: 3 words), X033 (the start rows' items), X023 (the shop
  lists) and in the S1 scene files' treasure rows (6 files, `tools/port/items.py remap_treasure`); the 12 sites of the
  S1 scene C name them `BANK_ITEM_S1(ITEM_S1_...)` (banks.h: the registry's id with the option, SF3X's without, so
  the option-off builds stay byte-identical). X1BTL107's packed build keeps its ruin-map test as original code, so the
  builder rewrites that one pool word (0x0605E814, checked: the one `mov.w` naming it).
- **Rows:** ids 300-317 (S1's 12 and S2's 6) at the end of X002's relinked code region (`BANK_ITEM_ROWS`,
  0x0602D1DC-0x0602D38C, 432 bytes of the region's 620 free), each the source disc's own row (the registry's rule; S1's
  bound Elbesem Orb is S3's 0xEF row with flag 0x08, as SF3X built it). `x002_item_row` reads them there (44 bytes
  with the option, 24 without). No RAM beyond X002's own region.
- **Checked** (image s1f): the bosses of battles 127 and 129 have the reference's records (base attack and defence
  equal, the item word 0x130 / 0x131 where the reference has 0x1D4 / 0x1D5); option off, every build byte-identical
  (the 35 modules and manifest, S3 169, S1 159, S2 196, PD 28).
- Names, icons, the depot and deals: §13.8.10.

#### 13.8.10 S1's own items: names, descriptions, icons, depot and deals (12 Nov 2026)

All behind `OPT_SCENARIO_BANKS`; option off, every build is byte-identical (§13.4's round, 12 Nov 2026). Each item's
text and icon is its source disc's own (`data/registry/items.json`'s sources), copied by the builder from the
player's discs; nothing is written by hand.

- **Text.** The text banks have no room for a block of their own: the largest end 148 bytes before 0x0020B400, where
  the option puts GFS's directory table (§13.5; `REGISTRY.md` §1.6 had planned a 512-name block in every bank). So
  the 29 item-name and description sites (X003's expander, X008, X011, X017, X021, X023, X026, X027, X032, X035) add
  `BANK_ITEM_NAME_MSG` / `BANK_ITEM_DESC_MSG` (banks.h) to the id: S3's 0x51C / 0x3A6 without the option, marks
  0x6000 / 0x6200 with it. X003's two message openings resolve a mark: an S3 id to S3's message, ids 300-317 to
  their text in X003's table (`BANK_ITEM_TEXT_AT`, 0x0603A684, before the data the relink keeps at 0x0603ACA4: u16
  offsets, then each text's 16-bit codes as the source bank holds them, 1,544 bytes for S1's 12 and S2's 6), which
  the two readers return without decoding (a stream address in work RAM-H; a bank's is in work RAM-L). X003's
  relinked code grows 280 bytes (it ends at 0x0603A540).
- **Icons.** 15 of the 18 icons are byte for byte S3 icons (ENGINE_NOTES "Room for items past 299"): their entries
  point at S3's. Gladius, Dark Rapier and Spark Blade (734 bytes from S1's ITEM_CG.DAT) follow S3's icons in the
  image's ITEM_CG.DAT, which then ends at 0x002E7B5A, before the leader's field sprites at 0x002E8000. The offset
  tables get 318 entries: the spells' table to the end of the module's code region, the items' table 72 bytes
  earlier, ending where it ended; X011 and X021 by their data words 4 and 5 (the builder), X026 by its C
  (`BANK_X026_SPELL_ICONS`, `BANK_X026_ITEM_ICONS`). X032's library copy has no item table (left as it is).
- **Depot and deals.** `x002_count` / `x002_count_set` take ids 300-317 in the tables' bytes 255 down (S3's counters
  end at 171), 0-9 as S3's items without row flag 0x80 (provisional choice 11); the lists that walk the ids (X023's
  and X027's deals, X026's depot) run to `BANK_ITEM_LAST` (317). The bank's per-force stores copy the whole 256
  bytes, so they hold them too. (X026's depot list has room for 301 kinds and X023's deals list for 311: both more
  than any play can hold at once.)
- **Checked** (image s1j, 12 Nov 2026; boot as s1d's: scenes 38, 39, 40 at frames 5353, 5881, 9495):
  `Work/banks/scratch/items_check.py` runs the image's own resident X002 and X003 in the base state (S1's field) in
  sh2emu: X003 export 31 gives all 36 names and descriptions of ids 300-317 as their discs' X5SAMPLE.BIN holds them
  (Gladius / "Sword" ... Subsurface Map), and S3's ids through the marks the same as through 0x51C / 0x3A6 (items 5,
  0xE9, 0x12B); the depot (X002 exports 73-75): 3 each of ids 300, 305 and 317 in bytes 255, 250 and 238, twelve of
  301 stop at 9 (the add returns -1), a take leaves 2, id 318 reads -1, no other byte written; X021's data words name
  the moved tables, S3's 300 item and 75 spell entries as on the disc, and ITEM_CG.DAT in RAM holds each of the 18
  icons' bytes where its entry points. In play (`menu_shot.py`): Synbios given four of them, the field menu's Use
  shows "Gladius", "Sword" and their icons (`Work/banks/test/s1j/menu_5.png`).

### 13.9 Definitive S2: the first steps (12 Nov 2026)

The same path as Definitive S1, for S2: `banks_build.py layer | banks | image --scenario S2` -> `Work/banks/images/s2a/SF3
Complete S2.cue` (the S3 engine with the option, S3's files and S2's, no SF3X code, no cartridge). Its first milestone
is S2's opening: the boot, the opening scenes, the first field scenes, save and continue. (First S2's battles ran on
S3's monster tables; S2's own battle builds and the hang's causes: §13.9.1.)

**The layer's room.** The CD queue's stall watch (`bank_cd_stall`, 216 bytes of code, 8 of state) is retired: 1ST's
`OPT_FIX_CD_STALL` does it in every build (§13.8.8); its stub slot stays a bare return (the stubs keep their
addresses), 1ST's load job no longer names it. The layer is 15,420 of its 15,600 bytes (§13.5).

**The directory.** S2's port has 637 files besides its bank data (Definitive S1: 578). With S1's rule (S2's files in the
places of S3's scene files only S3's own rows load, 159, the rest after S3's) the disc would need 1,678 directory
entries; GFS's table holds 1,621. The least invasive change: S2's files also take the places of the X5 text files
that only S3's own rows name, not the boot's rows (67 of them; X5SAMPLE and X5SHOP_T are left alone). Definitive S2
needs 1,602 entries, 19 to spare; S1's layout is unchanged (1,619). Only the builder changed: the engine loads a
scene's text by its row, and in bank 2 the rows are S2's. (Six of S2's port files are byte copies of another file;
they could share an entry if room runs short again.) (16 Nov 2026: S1 takes 66 of the same text places when its
switches add files, §14; not X5KANSHO, 0x301, which X046's combat-scene test loads by number: S2's layout gives that
place to one of its files, reached only by that debug test, X001's B start; open.)

**The resident buffer.** S2's resident part was 7,044 bytes with one map entry per S2 file id (1,280 ids, 2,564
bytes): more than the 6,144-byte buffer (3 sectors). The map is now a list of runs (`BankFile.map_at`: {first id, this
disc's id}, consecutive files in one run; `bank_file()` finds the run by halves, 52 bytes more code): S2's map 1,068
bytes, its resident part 5,500; S1's map 716, its resident part 4,384 (was 6,068). The builder checks every id
through the runs against the plain map.

**S2's bank** (`_BANK2.BIN`, file 1188; the layer built with `BANK_FILE_S2`, Work/banks/layer/S2, the same entry points
as S1's): S2's 206 rows, the map, 11 per-front maps, NPC faces, the leader's faces; swaps X033 (S2's 39 start rows)
and X022 (S2's face table). No X008 build (S2's scene C reads no X008 data of its own disc). The new game: scene 46
entry 1 (X1OP201), Medion (20) the leader and only member, scenario and force 2, version 0xF321, 500 gold (S2's own
X033 export 0, ENGINE_NOTES). The S3 bank's portal on S3's opening (0x2B) leads there; the title return (warp 0x309,
S2's row 1 is its debug shop X1SHOP_T as in S1) goes to S3's Gabriel's room as in Definitive S1.

**S2's own items in its scene C:** the 21 sites with SF3X's ids 0x1E0-0x1E5 (the ruin maps: X1AIRO's gift, battles
202, 203, 209, 214, 217, 224, 227 and the S2 library) name `BANK_ITEM_S2(ITEM_S2_RUIN_MAP_k)` (banks.h: the registry's
0x138-0x13D with the option, SF3X's ids without); the builder gives S2's X033 rows and its scene files' treasure rows
the registry's ids as S1's.

**Byte identity with the option off** (12 Nov 2026, copy sf3sync_banks_new11 against ref6): the 35 modules and their
manifest, S3 169, S1 159, S2 196, PD 28, all byte-identical. **Definitive S1 again** (image s1k: the map as runs, the
retired stub): boot as s1j's (scenes 38, 39, 40 at frames 5,353, 5,881, 9,495), the pictures at 8,000, 20,000 and
40,000 the same.

**The reference for S2** (unified131): its scenario question (SF3X's, NEW_GAME.md: Yes/No for each scenario in turn,
then whether to recall the earlier adventures) answered by input: No to Scenario 1 (Right, confirm), Yes to Scenario 2,
No to the recall question. The state after the answers is `Work/banks/test/ref_s2/answered_s2.state` (a real-play
state: inputs only; `Work/banks/scratch/ref_s2_probe.py`); from it the boot (`banks_s1test.py boot ... --start`, tag
ref_s2b) reaches S2's scenes 46 at frame 188, 47 at 580 and 7 at 10,671.

**Power-on to S2's first battle** (image s2a, the cartridge off, 40,000 frames, the title input): S3's title, Gabriel's
room, Begin and the name entry, then the portal into bank 2 at frame 5,359 and S2's scenes 46 (X1OP201), 47
(X1SNIOKI) at 5,882 and 7 (X1BTL201, S2's first battle) at 16,011: the reference's order, and 47 to 7 in 10,129
frames against the reference's 10,091. The pictures show the same scenes: the opening's flight over the sea, the
harbour with Medion's portrait (from S2's X022 build), battle 201's map (`Work/banks/test/s2a/cmp_ref.png`). The
built S2 scene files name no cartridge RAM but one word: S2's X1DREAM (rows 4-5, its file menu and ending) keeps
SF3X's scene API 9 at 0x0605F700, the port's COMPLETE-save patch (`tools/port/port_scenes.py` code_patches, with two
more at 0x0605F53C and 0x0605F544); not on the opening's path, open for S2's ending. (Gone from the port since 12 Nov
2026 evening, §13.10.)

**Provisional choices for S2** (the user's to make; the same as S1's): 12. Definitive S2 starts as Definitive S1 (§13.3,
1): S3's boot, title, Gabriel's room and name entry, then S2's new game through the portal on S3's opening; S2's own
title scenes (rows 2-3, X1OPMOV with its own X5JINMEI, which the port skipped) are not on the path. 13. S2's
game-state values at its new game are S2's own (above: 0xF321, 500 gold, scenario and force 2, Medion the leader and
only member), as §13.3, 2. 14. The title return from inside S2 goes to S3's Gabriel's room, as §13.8.6, 1.

**Battle 201 and after** (12 Nov 2026, `Work/banks/scratch/s2_after_btl.py`: the battle harness's play from the boot's
end, the force on the AI, a forced win after 40,000 frames): the reference leaves battle 201 after 4,397 frames into
X1SNIOKI entry 9, where the field takes a request 1,960 frames later (its base, tag ref_s2b). The image **hangs** in
battle 201 about 13,400 frames into that play (the boot's own confirm-only play had run on through its 40,000
frames): the picture and 1ST's game-frame counter stand still, the master processor loops at 1ST 0x0601B3B6 (PR
0x0601B3B2), no CD read is queued (0x0602154C 0, no load record), the stack holds 0x06072520 and 0x0601060E; the
state is `Work/banks/test/s2a/hang201.state`. Traced in §13.9.1. The battle runs on S3's monster tables (S2's monster
records, the battle block and the rest of §13.8's builds are not made for S2 yet), and S2's battle 201 has scripts for
its own monsters (0x82's AI mode after 2 turns, 0x83's flag 0x46), so S2's battle builds come first. Until then the
field rows (47-56, the first town and its church) and save and continue (`banks_s1test.py save --church 54`; S2's
priest is actor 0x3D as S1's) have no base on the image.

#### 13.9.1 The hang's cause, S2's battle builds (12 Nov 2026, session 6)

**The hang** (traced from `hang201.state`, a rerun of the same play and a trap on the battle file's code;
`Work/banks/scratch`: find8a.py, units201.py, b201_probe.py, act_watch.py, ovl_watch.py, trap_handler.py): not a loop
but 1ST's "GENERAL UNDEFINED INSTRUCTION" report. In one frame, about 13,334 frames into the play, a halfword fill
(0x0039 x 1,090, then 0x008A x 216) ran up the master stack and, the next frame, past its top into SGL's work area at
0x060FFC00, where the VBlank handler finds the function it calls (GBR+0x14): it called 0x008A008A (ENGINE_NOTES, "S2's
battles on S3's engine"). Two causes, both S3's engine meeting S2's data:
1. **S3's engine calls battle-file slots S2's files don't have.** A battle file starts with 12-byte slots (jumps) the
   engine calls; S3's X012 calls slots 41, 43 and 44 and X007 slot 42 (a side's unit list, a monster's placement
   entry, the unit id remap, the extra sheet members). S2's engine stops at slot 40, so in all 37 of S2's battle files
   the file's own code begins where slot 41 would be (S1's port files have the slots: the port gave them S3's
   defaults). In battle 201, X012's slot-44 call (`x012_slot`, at every unit's AI turn) ran into the middle of the
   scene's talk handler for the priest (unit 0x86): "There is no time to talk now!" at every AI turn, the round never
   ending (with S2's records: image s2b); slot 41 runs a two-instruction function whose delay slot writes GBR+0x168
   and returns a bogus count for a list `x012_side_units` then reads: with S3's records (image s2a) the turn of unit
   0x85 ended in the stack overrun. SF3X's port answered these slots for bank 2 with the defaults (its bank stubs).
   The layer does the same (`BANK_BT_SLOTS_40`, banks.h; X012's three call sites): the defaults S3's files and
   the port's S1 files give (-1, -1, the unit). X007's slot 42 runs only in front mode 4, which no S2 battle has
   (S2's modes are 0, 1, 2 and 7), and is left alone: checks there pushed X007's battle function past its data
   island at 0x0605A1CC and its code past the battle block (§13.8.1). The builder checks every battle file of the
   bank against the flag (`link_scenes`: S2's 37 end at slot 40, S1's have 41-44).
2. **S3's monster tables under S2's ids:** unit 0x85, S2's monster 0x57 (Masked Monk: 15 HP, no spells) on side 3,
   ran on S3's record 0x57 (Walcuray: 2,500 HP, move 0, two spells). S2's battle builds below.

**S2's battle builds** (`banks_build.py` `battle_builds`, `s1_battle_builds` generalised; `SCENARIOS[..]['battles']`:
the X017 list's place on the scenario's disc, S1's own engine code or none, the rules flag). Swaps in S2's bank (12 of
16): X033, X022 as before, and
- **X019** with S2's 191 stat records (the port's bank data, `_2B0000.BIN`: S2's own records from the S2 disc; until 12
  Nov 2026 evening with the community Kraken fix, records 0xA4 and 0xA5 +0x3E = 0x1919, now the engine's option
  `FIX_KRAKEN_SLOW` in this build, 20/20, §13.10; no S2 item words in them);
- **X007** with S2's HUD figure table (S2 X007 0x0605CAD4) and S2's sprite-set table (0x0605CDD4) in S3's places
  (0x0605CCE0, 0x0605CFE0, 192 x 4 each), and the battle block (388 bytes: bank 2, flags `BANK_BT_S2_RULES` and
  `BANK_BT_SLOTS_40`, S2's 34
  sprite-alias pairs, 85 sound pairs, 48 model pairs, its 6 own models from 0xD2);
- **X014** with S2's combat scenery: its 41 map records in S3's table (672 of 736 bytes), its 10 stage lists (16
  terrains each, 8-15 S3's own as for S1, §13.8.6 10) after X014's code in its region (0x0609952C, 640 of the 2,286
  bytes free there; X014 stays in memory through a combat), since S3's table has room for the records only;
- **X017** with S2's monster portrait list (S2 X017 0x0608E8B0, 188 bytes) in S3's place;
- **X023** with S2's shop lists (40 lists, 1,636 bytes);
- **ENEMY.CHP, ENEMYS.CHP, ENEMYS2.CHP** (files 0xC3-0xC5) swapped whole for S2's own (the port's copies of S2's
  files): S2's HUD figures and sprite sets in S2's tables' sectors. S1 has no set files and appends its own figures
  to S3's ENEMY.CHP; S2 needs neither;
- **FACE64M.DAT** S2's (from the S2 disc), **BTLENKEI.DAT** the port's S2 backgrounds.
No S2 engine code: S2's battle files name no S2 engine function S3 lacks (13.9: no cartridge words but X1DREAM's).
S1's builds are byte-for-byte as before (bank file and all builds compared).

**S2's rules** (`BANK_BT_S2_RULES`, banks.h; X013 0x0608030C): S3's engine gives every unit of class 145, 162, 166,
185, 187 (164 while flag 0 is clear) the barrier high nibble 15 at each action's start: S3's bosses. S2's X013 has no
such rule, and these are S2's own monsters by S2's ids (0x91, 0xA2 Edmund Commander, 0xA4 Dark Kraken, 0xA6 Kraken
Leg, 0xB9 Rogan's Fortress Gate, 0xBB); in S2's battles the snapshot skips it (SF3X's `battle.c` did the same for banks
1 and 2). Option off, every build is unchanged (13.9.3). S2's special cases of battles 68-77 (`S2_BATTLE_RULES.md`
A-K): A, the Ruins' monster swaps on floors 71-76, is done at port time: the port gives scene rows 37-42 their own
copies of X1BTL230 with S2's swaps applied (`_2V0025`-`_2V002A`, built as X1BTL230_R37-R42), checked in Beetle on
16 Nov 2026 (s2x007: every floor places what the S2 disc's own engine places; S2_BATTLE_RULES.md section 5). B-E
(battles 68 and 77: table 4 from the benched, the moving spawn point, the returns by round that the battle files' own
hooks 27 and 31 drive through record +6, the whole force's sprite sets in front mode 2) are done in the engine under
the same flag (16 Nov 2026, 0fdae9a: X012 and the layer's `bank_sheet_members`; S2_BATTLE_RULES.md section 7).
Battle 69 under the user's decision of 16 Nov 2026 (S2 faithfully, the second force by the unified roster;
S2_BATTLE_RULES.md section 8): X007's mode-7 sprite list, X012's stand-in look-up and S1's spells there, and S2's
losing rule for every S2 battle (the layer's `bank_key_record`: only the leader's fall loses, as S2's X007; S3's keys
0, 31 and 7 read as standing in the S2 bank). The layer: 15,536 of 15,600 bytes. The guest choice by the user's
answer (16 Nov 2026: force 1's reserve, lowest level first, eight places, S2's stand-ins for the rest) is in S2's
scene C (x1btl229.c, under `OPT_SCENARIO_BANKS`), nothing in the engine or the layer.

**S2's ending** (X1DREAM 4.9): the built file keeps the original code there, which SF3X's port had patched in three
places (`port_scenes.py` code_patches) to call its scene API 9 (the question whether to go on to Scenario 3). The
image step took them out again (`PORT_REVERTS`; since 12 Nov 2026 evening the port has no such patch, §13.10): S2's own code, which sets game
state +0xFF and the continue point (scene 5 entry 10), calls X032 slot 9 (the COMPLETE save), clears +0xFF and goes
on with S2's closing lines. Definitive S2's files now name no cartridge RAM at all.

**A save read into a bank** (found by S2's save test, image s2b): X002's scene loop loads its room modules (X008,
X013, X017, X022 and the rest) only when the set changes (room or battle) or when `bank_scene_request` says the bank
changed. A Continue from S3's file menu switches the bank inside the save read (`bank_after_load`), so the next scene
request saw no change and S3's builds stayed resident: S3's X022 (its face table: S2's priest showed an S3 elf's face
after the read) and, in Definitive S1, S3's X008 (S1's field sprite parts) until the next battle. The layer now marks
any change of its swaps (`bank_stale`) and the next scene request answers 2, so the module set is loaded again (40
bytes; the layer is 15,460 of its 15,600 bytes). The new-game portal was not affected (the switch happens inside the
request).

#### 13.9.2 Provisional choices for S2's battles and ending (the user's to make; 12 Nov 2026)

15. **S2's battles on S3's engine with S2's monster tables** (13.9.1): S2's records, sprite and figure tables, sets,
    models, scenery, portraits and shops; the engine's rules S3's, except the two S2 rules below. As for S1 (§13.8.6,
    10), combat stages for terrains 8-15 on S2's maps are S3's own (S2's lists have 8, as S1's).
16. **No S3 boss barrier in S2's battles** (`BANK_BT_S2_RULES`): S2's monsters with the class ids S3 gives its bosses'
    barrier (0x91, 0xA2 Edmund Commander, 0xA4 Dark Kraken, 0xA6 Kraken Leg, 0xB9 the Fortress Gate, 0xBB) are
    affected by statuses as in S2 (SF3X did the same). The other way: S3's barrier for those ids.
17. ~~**The Kraken fix** comes with the port's records~~: settled 12 Nov 2026 (the user: a bug, 20 % Slow and Support):
    the engine's option `FIX_KRAKEN_SLOW`, on by default, in S2's X019 build here (§13.10); the port carries S2's records.
18. **S3's "effective against" lists by id** (X013's creature categories) apply to S2's monster ids as they did in
    SF3X (S2's own X013 hard-codes its own category checks); S2's own rule would need S2's lists in an S2 X013 build.
19. **S2's ending** (X1DREAM 4.9): S2's own code, the COMPLETE save and S2's closing lines; SF3X asked there whether
    to go on to Scenario 3. What a COMPLETE save of S2 carries into S3 is open (the S3 carry-over question).
20. **X008's copy of the monster portrait list** (0x0605C374, the same content as X017's; MONSTER_GRAPHICS_S2.md)
    stays S3's in S1's and S2's banks (S2 has no X008 build); where X008 shows it was not checked (open, not a choice
    yet).
21. **After S2's ending** the engine goes to scene 2 (S2's title, X1OPMOV with its own name bank X5JINMEI), which the
    port did not take (its rows 2-3 name row 62's files: a town scene ran after "End"). S2's bank file has portals on
    its scenes 2 and 3 to S3's title flow (bank 0, Gabriel's room), as the title return (14).

#### 13.9.3 Byte identity and tests (12 Nov 2026, session 6)

**Byte identity with the option off** (copy sf3sync_banks_new13: X012's slot checks, X013's S2 rule, banks.h; X007
back at HEAD in the final copy new14): the 35 modules and their manifest (new16m), S3 169, S1 159, S2 196 (new16),
PD 28 (new15): all byte-identical.

**Definitive S1 again** (image s1m: the X013 and X012 builds, the layer's module reload after a save read): boot as s1k
(scenes 38, 39, 40 at 5,353, 5,881, 9,495; the pictures at 8,000, 20,000, 40,000 and scene 2's the same); save and
continue in S1's church passed as before (title return, Continue, the player in control, the version word 0xF310).

**Definitive S2** (images s2d, s2e; tests `Work/banks/test/s2d`, `s2e`; SYNTHETIC where the AI plays):
- **Battle 201 from its start** (`Work/banks/scratch/b201_probe.py`: from the boot's state at the battle's start,
  the battle harness's play, the force on the AI): the rounds go on as on the reference (round 4 at frame 7,750 on
  both); before the slot fix the image stayed in round 1 (s2b).
- **Battle 201 to its end** (`s2_after_btl.py` from the boot's end): won after 4,193 frames of the play (the
  reference 4,397), 31 rounds (the reference 41: the two runs' AI plays differ from the boot's end on, and the
  reference's force has SF3X's start rows), then X1SNIOKI entry 9 as on the reference; no forced win.
- **The field rows 47-56** (image s2b with S2's builds, the reference's base and logic: `rows ref_s2b s2b 47,...`; the
  battle fixes don't touch them): 9 rows the same values apart from speed; row 52 one byte (0x060FA5EA in X005's
  object pool: the reference base's value 0x42 at frame 0, then the same values).
- **Save and continue** in S2's Saraband church (row 54, X1SARCHR; `save --church 54 --priest-dx 60`: its priest,
  actor 0x3D, is talked to across the counter): the save, "No" to S3's Gabriel's room (186 frames), Continue into
  bank 2's church (the version word 0xF321), the player in control (the church resumes in the priest's menu: the
  harness cancels it); the character records, game state and flags as saved apart from game state +0x28, flag byte
  0x06030FC1 (as S1's) and 26 bytes at +0xAF of monster records 0xA2-0xBB (battle 201's leftovers; monster records are
  not saved).
- **S2's ending** (`Work/banks/scratch/s2_ending.py`: from the base, the request of X1DREAM 4.9, the auto input,
  SYNTHETIC): game state +0xFF 1 and the continue point 5.10, X032's COMPLETE save ("Saving. Don't power down,
  please."), +0xFF 0, S2's closing lines and "Shining Force 3 Scenario 2 End", then scene 2; on s2e (the portals of
  21) scene 2 leads to bank 0's Gabriel's room (frame 2,886 of the run) and S3's title (3,614).
- **The module reload after a save read** (s2e, the save test's new check): after Continue X022's face table in RAM
  is the bank's build, no longer S3's (the priest's face is his own again).
- s2e repeats s2d's boot, battle 201 (won after 4,193 frames) and save and continue.

### 13.10 SF3X's content taken out of the port (12 Nov 2026, evening)

The user: nothing from SF3X or the translation patcher. The port (`tools/port`) had baked some of both into the files
Definitive S1/S2 are built from; they are out, and the scene C has the discs' own code again (`Work/runs/sf3x_cleanup_notes.md`,
docs/BUGS_AND_FIXES.md §1 and §3):
- **port_scenes.py**: no community Kraken fix in the S2 and PD records (now the engine's option `FIX_KRAKEN_SLOW`,
  in the scenario X019 builds: `banks_build.py` KRAKEN_SLOW, on by default; the user's 20 %), no SF3X code patches (S1's
  and S2's X1DREAM "go on to the next scenario?" through SF3X's scene API 9; S2 X1BTL229's battle 69 guest choice), no
  override of S1 X1RINJIN's storage fallback (S1's own: the bound Orb goes to storage, a known S1 bug).
- **extract.py**: the patch wizard's scene fixes are no longer applied (S1 X1STRI_H, S2 X1BTL227, X1BTL229, X1SAR_E5);
  `tools/fixes/wizard.py` removed. The fixes are planned catalog items (`tp-...`), the user's to decide.
- The port re-run from the discs as it was made on 20 Oct differs from the old output only at those sites (S2 5 files,
  PD 1, S1 3; scenes.json equal).
- **Scene C** back to the discs' code: S1 x1dream.c (the COMPLETE save as S1 has it; also a draft bug, game state +4 for
  the continue point's +0x10 in four places), x1rinjin.c, x1stri_h.c; S2 x1btl229.c (S2's guest test: S1's force
  benched, nibble 9; the wizard's appended routine gone), x1sar_e5.c. Option off, only those files' builds differ (S1
  156 of 159 identical, S2 192 of 196); funcdiff of each changed function against the clean originals: the same.
- **The image step**: no PORT_REVERTS (S2's X1DREAM comes clean from the port), S1's X1DREAM calls X032 slot 9 itself:
  the layer's `bank_s1_complete_save` is retired (its stub slot a bare return; the layer 15,440 bytes).

**Tests** (images s1n and s2f: the clean port, the translated S3 base; `Work/banks/test/s1n`, `s2f`; SYNTHETIC where a
base or the AI plays):
- S1: boot as s1m (scenes 38, 39, 40 at 5,354, 5,882, 9,496); save and continue passed; rows from s1m's base to s1n's:
  69, 101, 132 (X1STRI_H) and 116 (X1RINJIN) identical apart from timing, 4 the same values, 160 differs (X1DREAM's
  corrected +0x10 test). **S1's ending** (`ending.py s1n 4 3`): +0xFF 1, the continue point 160.10, X032's COMPLETE save,
  +0xFF 0, S1's closing lines and "Shining Force 3 End", then scene 2.1 (S1's own title movie, X1OPMOV). On s1m it was
  broken: the play time overwritten (0x00A00000), entry 3156, scene 4 again and again.
- S1's 36 battle rows (`battles ref s1n --cap 60000 --roster`): every one ends as before and as the reference's (won,
  or the forced win, the same next scene), 13 the same values apart from speed, the rest course-of-battle bytes
  (positions, HP, rounds); 8, 24 and 26 the reference stops and the image ends; 36 the image's known fault at frame
  40,199 (the twelfth member's sprites over XBTL198, §13.8.6 8), as on s1g.
- S2: boot as s2e (46, 47, 7 at 5,360, 5,923, 16,052); battle 201 won after 4,193 frames as s2e, then 47.9; the field
  rows 47-56 against the reference: all ten the same values apart from speed; rows 4, 5, 33, 35, 143 (the changed
  files) from s2e's base: identical; save and continue passed; S2's ending frame for frame as s2e's.

**On the original S3 disc** (`banks_build.py image --base original`, images s1p and s2h; the default stays the
translated image): both stop at the first scene change of the boot (scene 43.4: 1ST's undefined-instruction report). The
original's text banks are larger (S3JP's X5 files 0xB5xx-0xFFD0 bytes, the translation's at most 0xB35C), are loaded
at 0x00200000 and overwrite GFS's directory table, which the option moves to 0x0020B400 (§13.5: the 19 KB measured free
on the translated image; checked in the stopped state: 17,692 of 17,692 bytes there equal X5SAMPLE.BIN's from +0xB400).
The table needs another place (19,452 bytes) before the original disc can be the base; S2's and the PD's original banks
are as large (S2JP to 0xFCF8, PDJP 0xE9D8). (12 Nov 2026: §13.11.)

### 13.11 The directory table on the original discs (12 Nov 2026)

**No free place in RAM.** Every 256-byte block of work RAM-H and -L, sound RAM and VDP1/VDP2 VRAM was checked for
being non-zero in 1,458 save states (scratch `Work/tmp/main/dirhome/ramscan.py`, `ramscan2.py`, `zeroruns.py`): 364 of
the original S3 disc (`Work/states/s3jp`: boot, battle 1, captures), 879 scene states of the translated S3 (every scene
row, `Work/runs/scenes`), 75 Definitive S1 and 55 Definitive S2 states (`Work/banks/test`), 85 of unified131. Zero in all of
them: work RAM-H only 3,328 bytes (0x06001000-0x06001CFF, the slave stack's unused depth); work RAM-L, sound RAM and
VDP2 VRAM nothing of 1 KB; VDP1 VRAM 10 KB (0x09400-0x0BBFF, the tail of the command table SGL sizes for 1,500
polygons). What is free in some sets is a busy frame's buffer in others: SGL's polygon records (two halves, about 17 KB
each at 0x060D7D00 and 0x060E5100, used by the scene states), the draw-job queue's slack (0x060F3B00-0x060F5FFF), X014's
combat area in work RAM-L. The 19 KB at 0x0020B400 (SAVES_AND_CAPACITY.md §6, §13.5) is free only while the text banks
are the translation's:
- an original Japanese bank is its base font (5,824 bytes), the kanji it uses (15,552-22,128: each bank its own), the
  trees (about 2.3 KB), the engine's shared messages (about 20 KB; X5JINMEI's names 30,914) and the scene's dialogue
  (up to 12,612): S3JP 0xC508-0xFFD0 bytes, all 75 over 0xB400 (the translation's 0x88F8-0xB35C);
- the 64 KB at 0x00200000 takes only text banks: X002's scene loader (the row's +6), 1ST's X5SAMPLE at boot (before
  X002 runs: on S3JP 0xF91C bytes, so the table is lost before the first scene), X001's X5BTL99, X5JINMEI for X025-X027,
  X1ASPI_H and X1BEERJI, X5KANSHO for X046; 1ST's start clears 0x00200000-0x002FFFFF;
- the rest is as full by construction: S3JP's largest scene file 39,060 bytes of the scene area's 40,960 (the PD's
  X1MOVSEL 39,924), its TON files 208,516 bytes of the tone area's 208,896 (SOUND.ENV's area map covers sound RAM from
  0xB000 to its end).

**Not by shrinking.** The engine's file ids are directory places: S3's 2-1185 stay where they are, so a table holds at
least 1,186 entries (14,232 bytes) even with every place of a file only S3's rows load given to the scenario; 1ST's old
table area (15,600) holds the layer (15,456); either of the two needs about 15 KB more than the original game leaves on
the Japanese text. The reclaims looked at: one resident copy of the banks' shared part (little: the kanji are per bank),
SGL's polygon limit 1,500 -> about 1,230 (19 KB, but models drop in busy frames: a visible change, the user's), the
draw-job queue's slack (unbounded: BUGS_AND_FIXES §7).

**Two places, chosen by the builder from the disc's text** (`banks.h` BANK_DIR_*, `banks_build.py text_room`):
- work RAM-L 0x0020B400-0x0020FFFF when every text bank on the disc ends before it (S3's X5 files of the base disc,
  all counted, and the port's `_?T` text files): the translation's text. By construction: the builder checks each one;
- else the **RAM cartridge**, 0x22400000 (A-bus CS0, cache-through): the original discs. S3 never uses the cartridge,
  and the option-on builds name no cartridge word (the image report's check). 1ST is built with `BANK_DIR_ON_CART`
  (`banks_build.py cart1st`, Work/banks/new_opt/modules_cart): it differs from the work RAM-L build in one word, the table
  in s1st_cd_init's pool (0x06011C08). The image then needs the cartridge (its report says so).
The layer finds the table through GFS's descriptor (0x06024618, which s1st_cd_init fills): one layer build for both
(15,456 bytes; `bank_directory`'s descriptor static, as GFS keeps its address). Same entry count (1,621) in both places.

`banks_build.py image` builds on S3JP by default (`--base translated` for the translated image). Open: on real
hardware the cartridge wants SCU's A-bus set-up before 1ST's GFS start (the values are in Sega's cartridge
documentation; emulators don't need it); not done.

**Tests** (images s1q and s2i: S3JP, the table on the cartridge, `--cart 4mb`; against s1o and s2g, the same build on
the translated image, whose checks past the boot were run now too; `Work/banks/test/<tag>`; SYNTHETIC where a base or the
AI plays). Image s1r (the translated base with this layer, the table in work RAM-L) boots as s1o.
- **Definitive S1**: boot through S3's title, Gabriel's room and name entry to the portal and S1's scenes 38, 39, 40 at
  frames 4,425, 4,953, 8,567 (s1o 5,353, 5,881, 9,495): S1's part takes the same frames, S3's part 928 fewer; save and
  continue passed; S1's ending as on s1o (160.10, X032's COMPLETE save, scene 2.1). The 36 battle rows: the same
  verdicts as s1o's and s1n's (15 the same values apart from speed, 21 course-of-battle bytes; rows 8, 24, 26 the
  reference stops and the image ends, 36 the known XBTL198 fault, §13.8.7) but one: see below.
- **Definitive S2**: boot to 46, 47 and battle 201 at 4,430, 4,993, 15,122 (s2g 930 frames later each); battle 201 won after
  4,218 frames (s2g 4,193) -> 47.9; the field rows 47-56 against the reference: nine the same values apart from speed,
  row 52 one byte of the object pool at the base's frame 0 (0x060FA5EA, the case seen on s2b); save and continue
  passed (0xF321); the ending as s2g (the COMPLETE save, scene 2.1, the portal to Gabriel's room and S3's title).
- **From the Japanese text, as expected**: S3's own scenes on the way in (Gabriel's room, the name entry, the file menu)
  are Japanese and print faster, so every later frame count is lower (the boot's 928-930 frames, Continue 150-270
  frames sooner, the scene pictures an animation frame apart); the heroes' default names are Japanese (half-width
  katakana, e.g. シンビオス for Synbios) and appear so in S1's and S2's English dialogue and battle windows, which
  shifts battle timings by a few frames (battle 201 25 frames).
- **A fault that isn't the table's** (found and fixed 13 Nov 2026: §13.12): late in some S1 battle rows a combat scene goes black or shows "CD READ
  ERROR! PLEASE CHECK CD AND PICKUP LENS." and the battle never ends: on s1q row 17 (battle 0x0C; the main loop waits
  in SGL's frame sync), on s1o rows 23 (0x12; 1ST's undefined-instruction report) and 154 (0x20); s1n, the build before
  the original modules and the Kraken option, passed all three, and each image passes the others' rows: it moves with
  the timing. Rerun of s1o's row 23 with the table checked every 300 frames: unchanged to the end (s1q's is on the
  cartridge, which the game doesn't touch).

### 13.12 The late battle faults: three causes, none from the original modules (13 Nov 2026)

**Bisect.** s1n and s1o differ in seven files only, each at the same place and size: X003 (2 bytes), X011 (1), X017
and `_S1X017` (116 each), X032 (2), X019 and `_S1X019` (the 4 Kraken bytes; the module-data feature with the option off
gives s1n's bytes, d1e9196's own test). Images of s1n with one change each (b03, b11, b17 with `_S1X017`, b32, bkr with
`_S1X019`; `Work/tmp/main/dirhome/mkbisect.py`) all boot as s1o (scenes 38, 39, 40 at 5,353, 5,881, 9,495) and give
s1o's results to the frame (row 17 won at 68,232; row 23 stopped at 62,171; row 154 not won by 75,000), and so does
s1n's own image booted again (s1n2). s1n's boot of 12 Nov had run one frame later (5,354 ...): another base state,
another course of battle. The changes are not the cause; the faults are latent and show with the course of a battle.
Each row replays to the frame from a saved state (`dirhome/replay.py`), which found them:

- **Row 23 (s1o, battle 0x12, X1BTL118): a dropped argument in the S1 scene C.** The Ghidra draft calls
  `f_06060C48(iVar12)`: sc_unit_home(unit, s16 *x, s16 *y) without the two out-pointers the original passes (r5 = sp,
  r6 = sp + 2), so it writes through what r5 and r6 hold. At frame 38,669 r5 was 0x060415A8 (left by X005's
  obj_stop), X005's END script word: three units' x (0x20, 0x26, 0x22) went there (the write watch: pc 0x06060B4C).
  About 20,000 frames later object 16, stopped on that script, read 0x00220010 (skipped), then the countdown
  (0x060415AC = 15) as op 15 with the frame counter (0x060415B0) as its jump index, op 48, handler 2: 1ST's
  undefined-instruction report. The same function also left out btl310_unit_mark's slot (twice). `call_args.py --own`
  (new) finds the class: S1 10 calls in six files, all fixed (x1btl103, 107, 108 x3, 111, 114, 118 x3; 107's function
  stays original in the packed build, 114's build is unchanged); S2 4 and S3 2 open (decomp/README).
- **Row 154 (s1o, battle 0x20): a race in the original engine.** X014's file-size check (0x06094660, every combat's
  model) opens, sizes and closes a file through GFS from the main program without 1ST's loader busy flag, while 1ST's
  load job runs from the frame interrupt and serves the queued reads through GFS too. At frame 33,415 the interrupt
  came between GFS's drop-sectors slot's "queued" mark and its values (0x0601E848; the original has the same order):
  its wait drove the slot's previous request (drop 23 sectors from partition 2, which held 11; CD command 0x62
  refused) for about 1,130 frames until the pump's time-out, whose reset marks all 24 buffer partitions free while open
  files keep theirs. Two files then shared partition 1 (0x577 _SF0235's read-ahead and 0x317 X8PC00X), X014's drop of
  0x317 after its model emptied it, and 0x577's read never ended: "CD READ ERROR!" every 300 frames from frame 36,777.
  Fixed as an engine bug fix in option `FIX_CD_STALL` (BUGS_AND_FIXES §1 "The file system entered from the frame
  interrupt"): x014_file_size and its X044 twin hold the loader busy over their GFS calls, as 1ST's own load calls do.
  The layer's own GFS calls (slots_forget, bank_directory) hold it too (the layer 15,500 bytes).
- **Row 17 (s1q, battle 0x0C, X1BTL112): the test's forced win, not the engine.** At frame 59,999 the harness writes 0
  into every live enemy's HP; a combat under way then wrote its own result back (x014_hp_step, x014_cmd_attack: the
  boss, unit 0x80, at 1 HP), and the boss heals itself every other turn: the battle plays on (combats, experience) to
  frame 95,000 and beyond. Not a lock: the main loop waiting in SGL's frame sync is any frame's wait. The harness
  (`emu/banks_s1test.py` battle_play) now writes the forced win again every 600 frames until the battle ends, and
  names the option-on 1ST's moved report loops (CRASH; the undefined-instruction report at 0x0601B38C).

**Tests** (13 Nov 2026; images s1s and s2j on S3JP with the table on the cartridge, s1t on the translated base; built
from SF3Sync/sf3sync_banks_new18; `Work/banks/test/<tag>`; SYNTHETIC where a base or the AI plays):
- Option off: the 35 packed modules byte-identical to the build before (new19m against new18m). With the option the
  packed X014 and X044 place the guarded check (moved, not kept original); the relinked ones carry it.
- funcdiff of every changed S1 function: the same (x1btl103's and 114's in the packed build; 118's, 107's, 108's
  two and 111's in an unpacked build, the packed one keeping them original). `call_args.py --own` on the new build:
  S1 0.
- Boots as before: s1s at s1q's frames (4,425, 4,953, 8,567), s1t at s1o's (5,353, 5,881, 9,495), s2j at s2i's
  (4,430, 4,993, 15,122). Definitive S2's battle 201 on s2j left after 4,218 frames to 47.9, as on s2i.
- Row 154 played from the base with the GFS time-out reset (0x0601F998) watched: s1o once (frame 34,544, then the CD
  error from 36,777), s1s never (the forced win at 59,999, the battle left).
- s1s, all 36 battle rows against s1q and s1o: every row ends as the reference's but the known four (8, 24 and 26
  the reference stops, 36 the XBTL198 fault at 40,199, §13.8.7); rows 17 (won at 68,228), 23 (61,615) and 154
  (60,081) end now. 15 the same values apart from speed, 21 course-of-battle bytes (s1q 15 and 21).
- s1t (the translated base), rows 8, 12, 13, 16, 17, 19, 23 and 154 (the changed files' battles and the three faults)
  against s1o: every row ends as the reference's but 8 (the reference stops); 23 won at 61,595 and 154 at 60,543 (on
  s1o the undefined instruction and the CD READ ERROR); 12, 13, 17 and 19 at s1o's frames, 16 one frame later. Row
  13's first run hung in its worker after frame 60,000 (the process busy, the game state sound: a replay from 60,500 and
  a rerun of the row both won at 61,319): a harness hiccup, not the image.

### 13.13 The Definitive's title and Campaign select (22 Nov 2026: first version)

**Superseded in part (28 Nov 2026, DECISIONS round 52, ENGINE_NOTES "The one Gabriel's room")**: the list no longer opens at the
fade-in of Gabriel's room and no longer leaves for S1's or S2's own room (portals 0x1E1 / 0x1E2 are unused; 0x1F1 / 0x1F2 / 0x1F4
stay): Begin in S3's room, after S1's wake-up lines and the menu, opens it; the campaign's opening plays in that room, then the
portal. Cancel returns to the menu. The text below describes the 23 Nov flow.

The user's decisions: "new definitive title, using the s3 title as a placeholder for the art" (20 Nov, round 18); the
Synchronology "its own entry, at the top" and the top window with the info window "yes, as it is currently" (20 Nov); Start
game opens a StHA-style list, then Gabriel's room (14-15 Nov, `DECISIONS.md` "Campaigns, titles and films"; the layout is the
15 Nov round 7 mockup, `campaign_select.html`).

- **What exists**: the Standalones' own titles (13.3, `BANKS_OWN_TITLE`, `BANK_TITLE_SCENE`) boot a bank's own title scene;
  the Definitive has no recipe yet (`recipes.py` has `definitive-s1`/`-s2`/`-s3` only), so no image carries more than S3
  and one bank. The title of the all-in-one is S3's (scene 0, entry 1, X1OPMOV: film, "PRESS START BUTTON"), as the
  placeholder, and Start leads on to scene 1 (X1DREAM, Gabriel's room).
- **Where the list sits** (the user, 23 Nov 2026, playtest P2: "Title>'Press Start'>Pressing start takes player to a
  generic Gabriel's room>Campaign select list opens>if choosing 1/2/3 then continue into their scenarios' Gabriel scene.
  If choosing synchronology then load the synchronology Gabriel room (which should be currently S3 as a placeholder)";
  until then it opened on the title's Start): `OPT_CAMPAIGN_SELECT` (`options.h`) makes the title (X1OPMOV,
  `decomp/s3/scenes/x1opmov.c`, the Start branch of `f_0605E194`) clear the choice byte and go on to S3's Gabriel's room
  as always, and S3's X1DREAM (`decomp/s3/scenes/x1dream.c`, scene 1 entry 1, after the room's fade-in, before the
  introduction) open the list while the choice byte is clear: `CAMPSEL_OPEN(0)` (`campsel.h`) loads the overlay's code
  part from the disc file `CAMPSEL_FILE` (the builder gives the id, as the specials block's, `-DCAMPSEL_FILE=id`) to
  0x06078000, where the room has just loaded X033, and calls it. The routes (`campsel.c`, the overlay writes the game
  state's scene and entry and returns `CAMPSEL_LEAVE`; the room then ends as its own leaving does, the exit word 999):
  - *Scenario 3*: `CAMPSEL_STAY`, the room goes on (its introduction, Gabriel, the file menu), X033 loaded again;
  - *Scenario 1, 2*: scene `CAMPSEL_ROOM_SCENE` + bank (0x1E1, 0x1E2) entry 1, past every scene table: the S3 bank
    file's portals (`all_s3_bank`) -> that bank's own X1DREAM, scene 4 entry 1 (its room, Gabriel's lines and file
    menu, as its title's Start leads there on the scenario's disc and on its Standalone);
  - *the Synchronology* (action 0x30; grey until its campaign is built): scene 1 entry 1 again, S3's room as the
    placeholder, with the choice byte set so the list stays shut;
  - *cancel*: the title, scene 0 entry 1.
  The generic room is S3's own (ENGINEERING_LOG): it is the mockup's background, it is bank 0's (no bank switch before
  the choice), and the user named S3's as the Synchronology's placeholder. X003 is not reset there (`x003_init` frees
  the kind-64 textures, X1DREAM's three sprites among them); the title needed the reset (below).
  *Proven 24 Nov 2026* (`emu/campsel_routes.py`, no cartridge, the all-in-one built by the recipe): Scenario 3 (the room
  goes on, Begin, 0x2B), Scenario 1 (0x1E1 -> bank 1 4.1, Begin, 0x1F1 -> 0x26.1), Scenario 2 (-> bank 2 4.1, 0x1F2 ->
  0x2E.1), cancel (0.1); the Synchronology on the S3 test image built with it open (1.1 again, the list shut); the
  quit (below) in S1's field with a SYNTHETIC request (1.2 -> bank 1 4.2 -> 2.1 -> 0.1 on S3's table). S2's quit not
  run (no S2 field loop took a request within 20,000 frames of its opening); its portals read back from the image.
- **The overlay** (`decomp/s3/campsel.c`, built by `tools/decomp/campsel_build.py` as the Bestiary's is: linked at 0x06078000,
  entry first, data block after the code, no state; about 2.5 KB of code): X003's windows, text and selection box. Three
  windows from the mockup's geometry: the top (73, 1, 174 x 64) with the chosen entry's banner, the list (73, 64, 174 x 120:
  eight rows of 13 px, the engine's box cursor) and the info window (4, 183, 312 x 40, two lines wrapped at the font's
  widths, each centred). Up and down move (held: repeat; wraps), the confirm buttons and Start choose, cancel backs out. An
  entry that is not open is grey, its info line says so, and choosing it sounds 0x202 and does nothing.
- **The mockup's refinements** (23 Nov 2026, playtest P3: "missing all the refinements we made with images and wording";
  the user's final round, `Work/analysis/mockups_2026-11-15g`, its geometry round 5's, its banners rounds 5-7's):
  - *Banners* (160 x 52 at (80, 7), 3 px of the frame's blue at the sides, 2 above and below): Synchronology round 4's crop
    B of the user's World Book Cover; Scenario 1, 2 and 3 their discs' title screens (LOGO.SPR) halved, rows 7-58, 9-60,
    9-60; Challenge Battles the Premium Disc's title, rows 3-54; Extras the PD's Mode Select picture with its plate and
    top boxes 8 rows up, the boxes rebuilt shorter in the PD's tint (3 banner rows of clouds under them); Gaiden Chapters
    and Options their names. `tools/decomp/campsel_art.py` composes them at build time from the player's discs
    (`common.Disc`, SF3_DISCS in the builder), a plain-Python port of the mockup scripts (`make_campaign4-7.py`,
    `make_pd_menu.py`): the Extras and Synchronology banners come out the same as the mockup's pixel for pixel; the title
    screens, which the mockup kept as 8-bit averages, are each pixel's nearest 15-bit colour. The Synchronology banner is
    read from `Work/reference/user_art/campsel_synchronology.png` (made from the user's own art with the mockup's code; not
    game art, not in the repository); without it (a player's machine) the entry shows its name. An entry whose disc is not
    linked (the PD's two) shows its name too.
  - *The file* (`campsel.h`): code and block padded to 32 KB (`CAMPSEL_CODE`, the part a scene loads: `CAMPSEL_OPEN()`,
    which any scene can call: it moved from the title's Start to Gabriel's room with no change to the overlay's
    drawing, P2), then the banners
    (6 x 16,640 bytes, 49 sectors). The overlay reads them through its own slot's free part (0x06079000-0x0607FFFF, the
    loader flushed and a frame given before each part, as the Bestiary's part_load) into the top of 1ST's texture map
    (0x25C64800-0x25C7CFFF, marked as one handle's, freed when the list closes). At the title the map's lower part is
    not free although the map says so: the title's picture (0x25C30000-0x25C52FFF) and "PRESS START BUTTON"
    (0x25C20000-0x25C22FFF) are drawn from outside the map (measured, `ENGINE_NOTES.md` "The Campaign select's banners").
  - *The top window* is unshaded (X003 kind 2) while a banner shows (X003's shading would darken it), shaded (kind 0, as
    the list) with a name; the span rebuild flag (0x0603C860) set when it changes.
  - *Geometry*: the list and info windows 1 and 2 px lower than the first version (each starts on the last row of the one
    above, round 5); the box cursor 156 x 12, 162 x 18 at the pulse's widest (the mockup's). Measured on an image: every
    frame line and the cursor box where the mockup has them (`emu/campsel_shots.py`, `Work/analysis/campsel_vs_mockup_2026-11-24.md`).
  - *A fault of the first version*: it wrote the list's names again at every move; X003's 255 elements ran out after two
    moves, and the info lines and the top window's name were left out. The names are now written once.
  - *Left as decided*: a grey entry's info window shows its "isn't built yet" line (the user, 23 Nov 2026: "ok, use
    placeholder for now"), where the mockup showed every entry's description; grey names (23 Nov). The background is
    Gabriel's room since the user's flow of 23 Nov (P2), as the mockup's.
- **The data block** (`campsel.h`): entries in the user's order (Synchronology, Scenario 1, 2, 3, Gaiden Chapters, Challenge
  Battles, Options, Extras), each with open/closed, an action, its banner (or none) and three strings from
  `wording.xlsx` (`game.campaign.<entry>.name`, `.info`, `.info_off`; `tools/builder/campsel_text.py`).
  `campsel_build.py --open scenario3,...` says what a disc can start. The info texts are the user's own placeholders
  (15 Nov, `new-opening-menu`); the `.info_off` lines are drafts the user kept as placeholders (23 Nov).
- **The choice** is one byte, `CAMPSEL_CHOICE` 0x060FC440 (the first of the free run in `RAM_SLACK.md`): 0x10 + the bank whose
  new game follows. Not wired yet beyond Scenario 3 (which needs nothing: Gabriel's room, the name entry and S3's
  opening as always): for S1, S2 and the PD the new game must start the chosen bank, which needs (a) X002's new game
  (export 10) to set a scene number per choice (0x1F1.. beyond the table) in place of 0x2B, (b) bank 0's file to hold a
  `BANK_PORTAL_NEW_GAME` portal for each of those numbers (today `_BANK0.BIN` holds the one image's, 0x2B), and (c) the
  Definitive's image, which does not exist yet. Open: nothing of this changes with the switch off.
  *Built 23 Nov 2026 as planned here (section 17): X002's new game goes to 0x1F0 + bank, the all-in-one's `_BANK0`
  holds the portals 0x1F1 and 0x1F2, and the image is the builder's `definitive`. First run on an image the same day:
  the overlay faulted at its first window (X002's opening leaves the movie player in X003's window table:
  ENGINE_NOTES "The all-in-one's directories, the title's X003 ..."); it now resets the text system first (X003 export 0).*

## 14. Switches in the scenario builds (15 Nov 2026)

`tools/decomp/switch_reach.py` prints the table below from `option_index.py` (which C tests each switch). The 54 switches of
`decomp/presets/definitive.txt`:

| Kind | Switches | S1 | S2 | PD |
|---|---|---|---|---|
| Engine modules (41 of 54) | the `FIX_*`, `PD_*`, `FIRE_THAW`, `FAST_AUTO_CURSOR`, `COLOUR_BLIND_PALETTE=1` (valued) ... | yes: `new modules --opt` (1ST) and `relink` take the flags (`HYBRID_EXTRA_CFLAGS`), DATA_AT too (`FIX_ACID_BREATH_ELEMENT`, `FIX_KRAKEN_SLOW`) | yes | no PD scenario in `banks_build.py` (`SCENARIOS` is S1, S2) |
| Scene files, S1 | `FIX_JULIAN_ITEMS`, `FIX_ELBESEM_ORB`, `FIX_STORICH_CHICKEN` | yes: `new S1 --opt` | nothing to change | no PD scenes tested |
| Scene files, S2 | `FIX_S1_STATS_IN_S2`, `FIX_SYNTESIS_KEY`, `FIX_BATTLE27_BARRELS` | nothing to change | yes: `new S2 --opt` | nothing to change |
| Effect block 34 | `FIX_ELBESEMS_LIGHT` | **was no**: `image` never rebuilt EFFECT.BIN | same | same |
| Sound driver (6) | `FIX_SND_*` | **was no**: `image` never rebuilt SOUND.ENV | same | same |

Before 15 Nov: engine, scene and valued switches reached S1 and S2 only if every stage (`new modules --opt`, `relink`, the
scene builds, `banks`) had been run with the same `--switches`, and nothing checked that (Work/banks/new_opt held 12-14 Nov
builds; its X002 had the Acid Breath byte 1). Reach then: 44 of the 54 on S1 and on S2 (the 41 engine, the 3 own-disc scene
switches), 0 on the PD (the PD has no scenario here); the 7 effect and sound switches missed. The index also missed the
module part files (`x039_p2.c` for `FIX_PCM_RETURN`, `1st_*.c`, `x009_p*.c`): `option_index.py` now counts them under their
module (the S3 builder had stopped `FIX_PCM_RETURN` as "changes no engine part").

Wired (15 Nov 2026, `banks_build.py`): `image` now rebuilds EFFECT.BIN with the effect blocks whose C tests a switch that is on
(`effects.py build` / `image`, as `recipes.build_effects`) and SOUND.ENV with the `FIX_SND_*` switches
(`decomp_image.sound_driver`), both into the image's replaced files; each stage (`new modules --opt`, `relink`, `new S1|S2
--opt`, `banks`) writes `flags.txt` with the flags it was built with and `image` stops when one differs from the run's
`--switches` (a stage without one is listed as unchecked). The full order, each with the same `--switches A,B,...` and
`--scenario`: `copy`, `new modules --opt`, `relink`, `new S1 --opt`, `layer`, `banks`, `image`. No switches: nothing
rebuilt, no file replaced, so the image is as before.

Found while checking (15 Nov 2026), fixed: the frozen copy's `hybrid.py` / `relink_modules.py` had no DATA_AT, so the relinked
modules of every Definitive build lacked `FIX_ACID_BREATH_ELEMENT` and `FIX_KRAKEN_SLOW` (X002's byte stayed 1); `copy` now
refreshes those three build-chain files (`fresh_new`). `relink_modules.py` lets a pinned function outgrow its slot into free
bytes (X013 `x013_ko` is 644 bytes with `FIX_COUNTER_ITEMS`, slot 624); with that all 34 modules relink with the full
Definitive set and X002 holds 6 at 0x0602F43E (checked in `Work/banks/new_opt/relinked`). The packed build still cannot do
X002 and X013 with the set (`--pack-keep`: it is the S3 builder's path too: `build_modules.py --pack --pack-keep --preset
decomp/presets/definitive.txt X013` fails on x013_ko and x013_special_status, see below).

**Fixed 16 Nov 2026 (was: Open, blocks the Definitive S1 image).** `banks` stopped at "S1's battle functions in X007 ... don't
fit". Cause: with the layer and a switch such as `FIX_HUD_FACE_CURSOR`, X007's relinked code was laid out in the original's
order (`layout()`); a big function that did not fit before the island at 0x0605A1CC jumped past it and left 2,800 bytes
unused, so the last functions ended at 0x0605C4BC, past the battle block, though the functions themselves (29,226 bytes)
would have ended at 0x0605B882. Fix, `relink_modules.ROOM` (set by `banks_build.relink`, so the relinked set is the same for S1
and S2): the layout is told that the region ends `ROOM[module]` bytes early (X007: `S1_X007_ROOM` 2,168 (2,176 until 30 Nov 2026) before the battle block,
plus the block's 520 bytes; X013: `S1_X013_ROOM` 1,920, S1's AI search). The original's order then fails and `layout_fit`
(biggest first, best fit) takes over; if that fails too (X013: its combat-data parts hold only the functions that were there,
so best-fit strands bytes) `layout_backfill` (new: the original's order, later functions into the parts it skipped; or the
biggest first from the start with the smaller ones into the skipped parts) is tried. Only when none fits, the error names the
sizes (functions + islands against the bytes left); nothing is dropped, and `banks` still checks the real transplant sizes
(`put_in_region`). Without `ROOM` (the S3 builder, no switches) the first two layouts are tried exactly as before.
X007 ends at 0x0605BB88 (S1's functions 0x0605BB88-0x0605C400; X007 ended at 0x0605BB80 until 30 Nov 2026; the block at 0x0605C400), X013 at 0x06086134 (the AI search at
the same place). Three more things stopped the full Definitive set on the way, all fixed: (1) the relink knew no `HELPER()`
(16 Nov: X007's 06058CE8, X012's five, X013's 06084C00 are not in the option-off packed build the relink follows): it now
adds a report line for a `HELPER` function the C defines, its slot the tail of the function holding it; (2) the 55ef9fe
guard (`--pack-keep`, header macros count as option code) stopped the S1 and S2 scene builds even with no switches: the
kept loader thunks name `bank_s1_*` / `bank_s2_*` (and X1BTL107's item site `BANK_ITEM_S1`), which the image's scene link
(`link_scenes`, `S1_KEPT_ITEM_SITES`) writes in; `hybrid.option_code` leaves exactly those names out (any other header name,
`BANK_ITEM_S2`, `bank_pd_*`, the Bestiary's `HQ_BOOK_*` still count); (3) the switch list: the preset plus the catalog
template (`definitive-s1`: 58 names incl. `FIX_BLAZE_THAW`). Nothing is dropped: all 58 reach the relinked modules.
Pipeline (S1; S2 the same with `--scenario S2`): `copy`, `new modules --opt`, `relink`, `new S1 --opt`, `banks`, `image`, all
with the same `--switches`; the relink reads the packed report from the option-off `new/modules` (run `new modules` without
`--opt` first when the C has new functions).
Results (Definitive preset plus the template's switches, 58 names): S1 and S2 each ran `copy`, `new modules --opt`, `relink`
(34 of 34), `new S1|S2 --opt`, `banks`, `image` to the end; `boot_check.py` reaches the title on both images
(Work/banks/images/s1x007, s2x007); S1's first battle (row 6, battle 1) won in 8,728 frames with the logic the reference's,
apart from speed (`banks_s1test.py battles ref s1x007 --one 6 --cart 4mb`, the image needs the RAM cartridge: its GFS
directory table). Switch off (`--switches ""`), S1: the 23 staged files of `bankfiles` and the 34 relinked modules have the
same md5 with the old and the new `relink_modules`/`banks_build` (S2 not repeated: the same two files, the same code paths).
`new modules` without `--opt` was rebuilt on the way (Work/banks/new/modules had been built on 11 Nov).

**Fixed 16 Nov 2026: a HELPER another build calls by address kept no address.** The relink placed every `HELPER` freely, but
some are called by number from another module's C: magic_range.h's `x012_spell_ring` 0x06076CCC (X007) and `x012_ring_shade`
0x06075218 (X006); turn_strip.h's `x012_ts_show` 0x06079340, `x012_ts_select` 0x060776E8, `x012_ts_step` 0x06078648 (X007,
`TURN_ORDER_STRIP`); `FIRST_PERSON`'s `x003_fp_sky` 0x06038740, `x003_fp_kind` 0x0603882C (X006) and `x006_fp_ceiling`
0x06047330 (X003). The pins come from scan.json, which follows the option-off packed build (no helpers), so none was pinned:
the images s1x007 and s2x007 (built before the fix: rebuild them) have `x012_spell_ring` at 0x060760A8 and `x012_ring_shade`
at 0x06074978, while their X007 and X006 call 0x06076CCC and 0x06075218, the middle of other code (C on a unit in the free
cursor; the ring's tile shading). `relink_modules.helper_pins` now pins a compiled HELPER that any C outside the module's own
sources names by number (a module's own C naming an address of its own file excepted: an overlay); it fits there, its host's
dead tail, as in the packed build. Checked (Work/tmp/helperpins): with the switches s1x007 and s2x007 were built with
(new_opt/S2/flags.txt, 58) the 34 relink with X012's two pinned, every module byte-identical to both images' but X012 and the
five `banks` writes into (X002, X003, X011, X021, X026); S1's template set now (51) relinks 34 of 34 with the same two pins;
the 58 plus `TURN_ORDER_STRIP` and `FIRST_PERSON` put all seven at their addresses (X003, X006, X007, X012); switch off (`--switches ""`), the 34 relinked modules and the 19 bank files (and plan.json, banks.txt)
have the same md5 as before. The reverse case (a helper calling another module's function by number): none, the helpers'
numbers name data. Not checked in game: X012 can't be swapped into s1x007 alone (S1's AI search in `_S1X013` names X012's
functions at their relinked addresses); a new image is the whole pipeline.
Found on the way, both fixed below (646da3b): (1) the layer, banks.c, calls X002's `x002_count` 0x0602C140 and
`x002_count_set` 0x0602C1A0 (`bank_store_merge`) and X008's `x008_icon_show` 0x0605A510 (`bank_s1_x008_stat_pair`) by
number, and the relink moved them (to 0x0602BF44, 0x0602BF9C, 0x06059E10, switch off too): scan.json dated from 11 Nov,
before those calls. (2) `FIRST_PERSON` in an S1 or S2 build: X003's relinked code ended past the items' text at 0x0603A684
(0x0603A6E0 without the pins, 0x0603A7D4 with them), so `banks` stopped.

**Fixed 16 Nov 2026 (646da3b): the relink follows a scan of the C it relinks; X003 keeps the items' text free.**
- *The scan's age.* scan.json now holds a digest of what the scan read (`relink_modules.scan_inputs`: every line of the C,
  comments and markers left out, naming a work RAM address inside a module's file, with its file and the modules that
  build it; each module's file, C functions and slots from the packed build's report, pools, marks and stubs; the scan's
  rules, `SCAN_RULES`). `scan_pins(dir)` reads the pins and scans again (34 s) when there is no scan.json or its digest
  differs, printing why. `relink_modules.py build`, `banks_build.py relink` and `link_game.py` take their pins through it,
  each from its own scan beside its output (`banks_build`: `Work/banks/new_opt/relinked/scan.json`, the new copy's C over
  `Work/banks/new/modules`; the PD Standalone's in `new_opt_pd`; S3's `Work/decomp_build/S3/modules_relinked/scan.json`,
  left as it was, is redone at its next `build`). A scan older than the C it covers can't be used silently any more.
- *What a plain fresh scan would have pinned, and the scan's two new readings.* Besides the three calls above: 29 numbers of
  the effect blocks' C (`decomp/s3/effect/`, 13 Nov) naming their own variables in the 32 KB block area at 0x06048D00, over
  X031's and X049's code (21 in X049, 8 in X031), and banks.h's `BANK_X026_ITEM_ICONS (0x0607D758 - 72)`, X026's icon table,
  over X044's code; four of those were larger than the slot of the X049/X031 function they hit and X044's was too, so those
  three relinks would have failed. Now (`SCAN_RULES` 2): a number in an overlay's C inside its own load area is its own
  (`OVERLAY_C`, the effect blocks), and a number under a data pointer cast (`(u16 *)`, `(E34Vars *)`, `(s16 (*)[2])`), a
  memory macro (`MEMS32(`) or with an offset added or taken is data (`DATA_RE`, `OFFSET_RE`; reported as INFO). No pin of the
  11 Nov scan is lost.
- *Newly pinned by the fresh scan* (all checked): X002 `x002_count` 0x0602C140 and `x002_count_set` 0x0602C1A0, X008
  `x008_icon_show` 0x0605A510 (banks.c, the fix); X003 `x003_glyph` 0x06038CA8 and X017 `x017_icon` 0x0608A28C (bestiary.c's
  `BST_X003_GLYPH` / `BST_X017_ICON` defaults: bestiary_build.py passes the image's places anyway, so the pins are only a
  second safety; both fit their slots); 1ST 14 (effect.h's and banks.c's `FN1ST()` calls, and four of 1ST's own
  fall-throughs): 1ST isn't relinked here (the image takes the packed 1ST), so they matter only to the whole-game link.
- *`pin_grows` back.* `x002_count_set` with OPT_SCENARIO_BANKS (the scenarios' own items) and the 58 switches is 136 bytes in
  a 128-byte slot: a pinned function may again grow into the free bytes after its slot (inside the region, no island, the
  same overwrite set; the other pins checked after), as it did for X013's x013_ko on 15 Nov.
- *X003's room.* `banks_build.relink` adds `ROOM['X003']`: X003's code ends before `ITEM_TEXT_AT` (0x0603A684, the items'
  text `banks` puts there). Without the switches and with the 58 the original's order already fits (unchanged); with
  `FIRST_PERSON` it doesn't, and `layout_backfill` takes over: the 58 plus `FIRST_PERSON` relink 34 of 34 (X003 ends at
  0x0603A4F0, its helpers and the bestiary's glyph maker at their addresses) and `banks` runs to the end; `FIRST_PERSON`
  alone ends X003 at 0x0603A4D4; the 58 plus `TURN_ORDER_STRIP` and `FIRST_PERSON` relink 34 of 34 too (checked in
  Work/tmp/rebuild/fp58, fp_only, fp_ts).
- *cart1st's stamp.* Both images take the cartridge build of 1ST (GFS's directory table on the RAM cartridge), and `cart1st`
  wrote no flags.txt: s1x007 and s2x007 had a 1ST of 14 Nov 01:12, whatever switches the run had. `cart1st` now stamps
  its flags and `image` checks them.
- *Unchanged:* the S3 builder's switch-off packed modules (build_modules / hybrid: neither file changed; Work/banks/new/modules
  rebuilt, all 35 md5-identical to the 05:14 build). The S1/S2 relinked set changes (the pins), as intended.
- *Rebuilt* (16 Nov 2026, the 58 switches of new_opt/S2/flags.txt for both): `copy`, `layer` (S1, S2: byte-identical),
  `new modules`, `new modules --opt`, `relink` (34 of 34; X002 code to 0x0602D19C, X003 to 0x0603A578, X008 to 0x0605A8AC,
  X017 to 0x0608D4AC, the pins at their addresses), `cart1st`, `new S1 --opt` (159 built, 117 relinked), `new S2 --opt` (196,
  188), `banks`, `image` into Work/banks/images/s1x007 and s2x007 (replacing the 16 Nov morning images). `boot_check.py`:
  PASS on both (the title after about 1,110 frames).
- *In game* (`--cart 4mb`, faults from the image's own vectors; scripts and states in Work/tmp/rebuild; bases from each
  image's own new game, `banks_s1test.py boot` + `base`, tags s1fix, s2fix; a battle entered by a scene request, the
  tests' poke, the force AI-led by the harness, record +0x96):
  - S1 battle 1 (row 6) won at frame 8,699, no level gained (Synbios 98 EXP, Dantares 49); from a base made after it (its
    end state, the game's own) battle 2 (row 7) won at frame 39,937 with no forced win, Synbios 1 -> 3, Dantares 1 -> 2,
    Hayward 1 -> 2. No fault.
  - The level-up panel does not reach the layer's stat pair: in a battle X007 is loaded over X008, and the only caller of
    `bank_s1_x008_stat_pair` in the images is S1's shop library function `s1_my_bar_0605FE68` (lib_scnpipe_s1.c, the
    equipment comparison: five rows of old and new values with up/down arrows; LIB in X1MY_BAR, X1MY_RM, X1MY_RM2,
    X1RINOIN, X1SHOP_T). None of them was reached trading from a new game's start (a request for row 1, X1SHOP_T, goes
    through the bank's portal to S3's Gabriel's room; X1MY_RM's townsman is "packing up"; X1RINOIN by its entry 0 shows
    a mostly black screen; a shop at a later story stage is a long play), so it was checked
    by a SYNTHETIC call (statpair_check.py, tools/sh2emu, on the s1fix X1MY_BAR state at frame 900): X008's relinked code
    in RAM is the image's `_S1X008.BIN`, an X003 window made as X008's item info makes its own, X008's icons loaded
    (export 11), then the layer's stub as the shop calls it: both calls return 0, and the sprite commands of the header
    icon (40, 58, icon 3) and the arrows (0xBE, 8, icon 1 up; 90, 38, icon 2 down) hold those places, the icons' VRAM
    (char 0x97A0 ...), mode 0x2000, size 8 x 8; no exception vector entered. PASS.
  - The Magic Range Display (battle 2, the s1fix2 base; Synbios's AI flag the harness had left set restored to 0): at his
    turn, cancel to the free cursor, C on him: the masks 01 02 04 ... 80 set, 25 ring cells in the bitmap, and VDP1
    draws 60 Gouraud polygons, 43 of them with a corner in the ring's glow colours (MR_RGB; none before C); after B the
    masks are clear and no ring polygon is drawn; leaving the cursor, his turn ended (Stay) and the battle played on
    6,000 frames to an enemy's turn. No fault.
  - `bank_store_merge`: no image reaches it (only `bank_transition` calls it, for a transition of the chronological cut,
    BANK_MODE_CUT; the S1 and S2 bank files have no transitions and the campaign is BANK_MODE_SINGLE); test_states.py's
    store_merge is SF3X's cartridge code. SYNTHETIC call (merge_check.py, sh2emu, on the s1fix and s2fix states): two
    stores set with X002's own `x002_count_set`, then the merge: gold 500 + 999,800 -> 999,999 and 301 left, item 5 and
    160 3 + 8 -> 9 and 2 left, forces 2-4 bound to store 0, no exception. PASS. Found: item 300 (the scenarios' own
    items, 300-317) is not merged (below).
  - S2: battle 1 (X1BTL201), which the S2 image's own new game reaches by itself (boot_end.state, frame 15,133), played
    on with the force AI-led: won (flag 0x380 + 0x29), left the battle at frame 5,852 for scene 47; character 22 1 -> 2.
    No fault.
- *Found here, fixed 16 Nov 2026:* `bank_store_merge` looped over items 1-299 (banks.c `ITEM_KINDS` 300, written before
  X002's counts took the scenarios' own items 300-317), so in the chronological cut a merge would have left those items
  behind in the second store. `ITEM_KINDS` is now `BANK_ITEM_LAST + 1` (the compiled loop ends at 318). The current
  S1/S2 images still carry the old layer; no build reaches the merge yet, and their next `layer` step takes the fix.
`SCENARIOS['PD']` exists since 5926b2b (the PD Standalone, docs/PD_STANDALONE.md). (Fixed 15 Nov 2026, 104fdb2: the
S3 builder's packed X013 with the Definitive preset: x013_ko's FIX_COUNTER_ITEMS code made smaller, FIRE_THAW moved into a
helper placed by the new `HELPER(addr)` mark; all 35 modules build packed with the preset. Still open: FIRE_THAW together
with SNOW_FREEZE, a Tweak a player may tick, doesn't pack: x013_special_status needs a second helper.)

16 Nov 2026 (the HQ Bestiary for S2, docs/BESTIARY.md): with `HQ_BESTIARY` among the switches, `banks --scenario S2`
makes S2's own Bestiary file (`_S2X004.BIN`, given the id after every other file, so the switch moves no id) and the
bank's swap of file 0x1C7 to it (13 swaps; `banks` now stops past BANK_SWAPS_MAX 16, which the layer would silently
cut), and `image` puts it and the port's S2HONJ.MPD with the bookcase's back showing books (plan.json `port_files`) on
the disc; for S1 it only says that S1 has no bookcase. `BANKS_FILES` names another folder for the bank files (a test's).
Found on the way: `copy` left out `option_index.py`, which hybrid.py loads by path since 4ebea8d, so every scene and
module build from a fresh copy stopped; `fresh_new` copies it now.

16 Nov 2026 (the HQ Bestiary for S1, docs/BESTIARY.md "S1"): `banks --scenario S1` with `HQ_BESTIARY` makes S1's own
Bestiary file (`_S1X004.BIN`, the id after every other file; the bank's 13th swap) and S1's HQ map with S3's bookcase
put in (the port's `_SM00AF.MPD` replaced, plan.json `port_files`); X008's C tests the switch (with the banks option),
so the relinked X008 carries it. `BANKS_OPT_OUT` names a run's own switch-on folder in place of `new_opt` (with
`BANKS_FILES`, `--copy` and `image --name`, a run with other switches leaves the shared builds as they are).
Run (16 Nov 2026) with the 58 switches of new_opt's flags.txt plus `HQ_BESTIARY`, from a worktree of aa6c3f8: every
step to the end (`copy`, `new modules --opt`, `relink` 34 of 34, `cart1st`, `new S1 --opt`, `banks`, `image` ->
Work/banks/images/s1book); against the shared 16 Nov build only X008 differs among the relinked modules and none of
the 159 S1 scene files; the bank 13 swaps; GFS's table 1,620 entries of 1,621 (one left). In Beetle (BESTIARY.md "S1"):
boot, battles 101 and 102 won, the HQ entered, the Bestiary from the bookcase's back. Without `HQ_BESTIARY` X008's C
preprocesses identically with the 58 switches, so the switch-off builds stay as they were.

16 Nov 2026 (the specials block, docs/EXTENDED_SPECIALS.md phase 7; the directory's room):
- *The block on the disc.* With `EXTENDED_SPECIALS` among the switches, `banks` writes `_SPBK.BIN`
  (`tools/data/specials_block.py`, the names from the player's discs) and `image` puts it at file **1200** in S1 and S2
  (`SPBK_ID`: right after S1's 14 bank files; S2's 1197-1199 stay port files), so one relinked X002 serves both. The run's
  flags carry `-DSPEC_BLOCK_FILE=1200`, so every stage's stamp checks it; the PD Standalone stops with the switch (no
  block there yet).
- *X002's room.* With the switch and the block's id `x002_main` grew and the relink's original order ended X002's code at
  0x0602D1E8, past the items' rows (0x0602D1DC), so `banks` would stop: `relink` now gives X002 a `ROOM` of the rows' 432
  bytes, as X003's for the items' text; with the switch `layout_fit` ends it at 0x0602D1DC. A layout that fitted before is
  the same: relinked with no switches and with the 58, the 34 modules are byte-identical to HEAD's `banks_build.py`.
- *The directory.* The block takes the table's last entry in S1's old layout (1,621 of 1,621 with the Bestiary). A build
  whose switches add files (`added_files`: the Bestiary's, the block) now gives S1's files S3's own-row text places too
  (`reuse_more`, as S2's layout always does), after the scene places: **66 entries freed** (S1 with both: 1,555 of 1,621;
  S2 1,610). X5KANSHO (0x301) is kept: X046's combat-scene test (X001's B start, a debug path) loads it by number. A build
  whose switches add no file keeps its layout (`plan()` gives plan.json's ids for the 58 switches and for none). Why the 66
  are unreached in an S1 image: (1) only S3's own rows name them (their text field), not the boot's rows (0-3, 0x2B), and
  S1's file map names none; in bank 1 the rows are S1's. (2) The engine's own text loads are X002's (the row's +6), 1ST's
  X5SAMPLE, X001's X5BTL99, X5JINMEI (X025-X027, two S3 scenes) and X046's X5KANSHO (§13.11); a scan of the decomp C
  (modules, 1ST, effect blocks, S3 and S1 scene C, headers) for any of the 66 ids on a load or file line finds only
  X046's 0x301. (3) A load log of s1book (1ST's 8 load slots and 16 read records polled every frame; power-on through
  S3's title, Gabriel's room and the name entry to S1's scene 40, then rows 6 and 7, battles 1 and 2 won, and 44): 127 file
  ids opened, none of the 66. (4) S2's images have had S2's files in those 66 places since 12 Nov. Not freed: S3's own-row
  maps and field sprites (88 MPD, 101 CHR places): none was in the load log, but the engine loads S3 sprite files by
  computed number (CBP00/01/04.CHP in S1's battles), so each would need its own check.
- *Built* (from a worktree of c145b45 with this change, so before the Extension's phases 3 and 4, 5d8dcae and 5de4a91,
  which landed meanwhile; the 58 switches plus `HQ_BESTIARY` and `EXTENDED_SPECIALS`, 60
  names; `BANKS_OPT_OUT=new_opt_spbk`, `BANKS_FILES` bankfiles_spbk_s1 / _s2, images s1spbk and s2spbk; `image --newout
  new` for S3's scene builds, as s1book): `relink` 34 of 34; against s1book's builds only the Extension's seven modules
  differ (X002, X003, X013, X017, X031, X033, X046; X003's helpers pinned at 0x06038600 / 0x06038690), 1ST is the same, the
  159 S1 scene files and their relinked builds are byte-identical.
- *Tested* (Beetle, `--cart 4mb`, Work/banks/test/s1spbk, s2spbk): `boot_check.py` PASS on both (the title after about
  1,110 frames). S1 from power-on (real play, the title input): scenes 38, 39, 40 at frames 4,436, 4,963, 8,575; the 3,584
  bytes at 0x060F7600 equal `_SPBK.BIN` ('SPBK', version 1, 0x100 Flame Prison and 0x101 Demon Call by name) in scenes 38
  and 40 and at the boot's end. S1 battle row 6 (battle 1) from the image's base (SYNTHETIC: the reference's logic bytes;
  AI-led): won at frame 8,707 (the reference 8,805), the logic the same values apart from speed, no fault (the image's own
  vector table watched). S2 from power-on: 46, 47 and battle 201 at 4,441, 5,003, 15,133 (as s2fix); battle 201 played on
  AI-led from there (SYNTHETIC from that point): won (flag 0x380 + 0x29), back in scene 47 at frame 4,812; the block equal
  to the file in scenes 47 and 7 and after the battle.

16 Nov 2026 (the builder's recipes, docs/BUILDER_GUIDE.md "How a Definitive Standalone S1 or S2 build works"): the
builder makes Definitive Standalone S1 and S2 with this pipeline (`tools/builder/recipes.py` banks_run; for now from the
command line, `tools/builder/build.py definitive-s1 --force`, the templates being planned):
- *From the player's discs.* SF3_DISCS (tools/text/x5lib.py) gives every step and every tool it runs the player's linked
  images, {tag: .cue}: each stands for both entries of its scenario (the tag and the original's), every other entry is a
  path that doesn't exist, so nothing falls back to the developer's discs (S3's directory and the base image, ENEMY.CHP,
  FACE64M.DAT, the scenarios' own items' names and icons, the specials block's names via `specials_block.py --disc`,
  the sound driver's SOUND.ENV). `--base` then only says which the image given is; with the translation's S3 image the
  directory table fits work RAM-L (no cart1st), with the original's the recipe runs `cart1st` when `image` asks for it
  and says the image needs the cartridge. The other scenario's disc is needed too (the items 300-317 are S1's twelve
  and S2's six on both images); the plan lists it (recipes.recipe_discs).
- *Into its own folder.* BANKS_DIR (in place of Work/banks), BANKS_NEW (the copy, in the job's folder; its tools find
  Work by SF3_WORK: emu/paths.py and now scenes.py), BANKS_REF = the repository (the copy takes the repository's tools,
  not the frozen ref's: scenes.py VERSION 6), BANKS_COPY_DIRS tools,emu, BANKS_TMP, `image --out` the builder's image;
  all under `<output>/build_work/<image name>/`. The option-off modules, S3's option-off scene files and the scenario's
  scene files with the same switches are kept in `<data folder>/banks_cache` by what they are built from; the analysis
  cache in banks_cache/analysis.
- *The room.* The relink's own check is the build's: a module it can't lay out stops the build with the relink's figures
  ("X013 (Battle results): its code needs 25,392 bytes where 25,072 are free.") and d287148's advice; so does `banks`'
  put_in_region (S1's battle functions in X007, the AI search in X013, the items' text and rows, the icon tables, S2's
  stage lists). The code space bars estimate the relinked layout (tools/builder/codespace.py relinked_estimate,
  data/codespace_relinked.json from `tools/decomp/codespace.py --relinked`): the room is the region less ROOM, the need
  the measured relink's bytes plus the change of the functions' C bytes. Checked against real relinks over the builder
  run's copy (`--relinked-check`): SCENARIO_BANKS alone, the S2 set (52) and the older 58: all 34 modules' free bytes
  exact but X013's 4; every switch on: X003 and X013 refuse in both (X013 320 bytes over in both; X003 376 real, 320
  estimated: "pinned functions or islands overlap" too, FIRST_PERSON's helpers), the others within 100 bytes (X008,
  X002, X012: the estimate roomier).
- *Built through the builder* (`build.py definitive-s1 --force`, the template's default switches: 51; the dev's translated
  images, hard-linked into a folder of their own, linked as the player's; 16 Nov 2026, alongside the comparison run):
  copy 1 s, layer 4 s, the option-off modules 208 s, `new modules --opt` 233 s (X002, X008 and X013 not packable, as
  expected), relink 106 s (34 of 34), S3's scene files 853 s, S1's 1,084 s (159 built, 117 relinked), banks, image 90 s:
  43 minutes, the directory table in work RAM-L (no cartridge). `boot_check.py`: PASS (past the title, scene 43, after
  about 1,050 frames). The dev pipeline with the same switches (`banks_build.py` steps with their defaults: the frozen
  ref's tools, the dev's discs, `image --base translated`, only its folders moved: BANKS_DIR) gives the same: the layer,
  the 35 option-off and 32 switch-on packed modules, the 34 relinked, the 169 S3 and 159 S1 scene files (and the 154
  relinked), the 23 bank files and plan.json byte-identical, and the two images byte-identical (both tracks; 1,617
  files, the same ids). Only the logs and scan.json differ (the folders' paths). No step named a developer's folder or
  disc: the run's log and every log, report and map its steps wrote name only the player's images (every other x5lib
  entry pointed nowhere), and nothing under Work/banks (but another session's Beetle test folders), Work/tmp/main,
  Work/port, Work/S1-S3 or the decomp_build originals was written while the runs went.
- *Definitive S2 through the builder* (`build.py definitive-s2 --force`, 52 switches, from a worktree of 9a5bb02: the
  working tree held another session's unfinished banks.h, banks.c and x012.c): 48 minutes (S3's scene files 738 s,
  the analysis cache warm by then; S2's 1,354 s: 196 built, 188 relinked). S2's own text bank `_2T02D2` ends at
  0x0020BC0C, past the table's place in work RAM-L, so `image` asked for `cart1st`: the recipe built it, wrote the image
  and said it needs the cartridge (as the dev's S2 images do). `boot_check.py`: PASS (scene 43 after about 1,050
  frames). Against the dev pipeline (the same switches, cart1st as `image` asked): every stage and the bank files
  byte-identical (the 34 relinked modules, 196 S2 scene files and 193 relinked, the 19 bank files, plan.json) and the
  two images byte-identical (1,606 files). The same log check: only the player's images named.
- *Definitive S1 again with the recipe's final code* (58e156b, which carries 0fdae9a's S2 battle rules in the engine, so
  no cached build matched): 36 minutes, 34 of 34 relinked, `boot_check.py` PASS, only the player's images named. Built
  once more with the same choices: 6 minutes (the option-off modules, S3's and S1's scene files reused from banks_cache;
  `new modules --opt` 204 s and the relink 83 s run every time), the image byte-identical to the one before.
- *S3 recipes unchanged:* the Base build and Definitive Standalone S3 (its default switches) through HEAD's builder
  (8d634c6) and through 9a5bb02's: both images byte-identical; every template's plan identical but definitive-s1 / -s2
  (b0dbc79).

16 Nov 2026 (late; the user's answers of the day, verbatim in the templates' `x-decided`):
- *The standalones' switches from their campaign.* The user: "Use unified numbering, the idea is that the standalones are
  the same exact experience as that specific campaign on the Definitive Edition Synchronology disc, and that they're all
  stable. We aim to get everything compatible across all scenarios." The single-scenario templates had left out their own
  campaign item, so the builder's Definitive S1 / S2 lacked what `campaign-s1` / `campaign-s2` pull in
  (`needs_extensions`): no `EXTENDED_SPECIALS`, so not the Definitive's numbers 0x100 (Flame Prison) and 0x101 (Demon
  Call). Now each campaign applies to its own scenario, the single templates name `"standalone_of": "definitive"` and
  take their campaign by the ordinary rule, and `catalog.template_switches` (also `banks_build.py`'s default switch
  set, `catalog_options`) includes the Extensions the campaign needs; the catalog check compares each standalone's
  switches with its campaign's on the Definitive (BUILDER_MODS "standalone_of"). Derived sets, nothing changed:
  - **S1, 52** (51 + `EXTENDED_SPECIALS`): `COLOURED_FRIENDSHIPS`, `COLOUR_BLIND_PALETTE=1`, `EXTENDED_SPECIALS`, `FAST_AUTO_CURSOR`, `FIRE_THAW`, `FIX_ACID_BREATH_ELEMENT`, `FIX_ACTOR_TINT`, `FIX_BATTLE_START_QUEUE`, `FIX_BLAZE_THAW`, `FIX_BOSS_RULES`, `FIX_CD_STALL`, `FIX_COUNTER_ITEMS`, `FIX_DEAD_GUESTS_LIST`, `FIX_DIFFICULTY_ORDER`, `FIX_ELBESEMS_LIGHT`, `FIX_ELBESEM_ORB`, `FIX_EQUIP_USE_ITEM`, `FIX_EQUIP_USE_SPEED`, `FIX_EXP_TIERS`, `FIX_FOUR_ICON_CURSOR`, `FIX_GLYPH_OUTLINE`, `FIX_HEALER_CLASSES`, `FIX_HORIZON_SCROLL`, `FIX_HUD_FACE_CURSOR`, `FIX_ITEM_COUNTER`, `FIX_JULIAN_ITEMS`, `FIX_MODEL_TEXTURE_COPY`, `FIX_PARTS_POOL`, `FIX_PARTY_STATUS_NIBBLES`, `FIX_PCM_RETURN`, `FIX_POISON_FLOOR`, `FIX_RAISED_TILE_FLIPS`, `FIX_SAVE_LIST_FACES`, `FIX_SLOWDOWN`, `FIX_SND_33RD_LAYER`, `FIX_SND_COMMAND_06`, `FIX_SND_COMMAND_10`, `FIX_SND_EVENT_IRQ`, `FIX_SND_HOLD_PEDAL`, `FIX_SND_PAN_CONTROLLER`, `FIX_SPRITE_UNLOAD_SLOT`, `FIX_STAT_CAP`, `FIX_STORICH_CHICKEN`, `FIX_TELEPORT_MOVE_TARGET`, `FIX_TEXT_CODE_14`, `FIX_TEXT_STREAMS_WAIT`, `FIX_TURN_LIST_SIZE`, `FIX_VOICE_TIMING`, `MAGIC_RANGE_DISPLAY`, `PD_CONFUSE_LEVELS`, `PD_FLYERS_STATUS40`, `PD_SPELL68_CHECK`
  - **S2, 53** (52 + `EXTENDED_SPECIALS`): `COLOURED_FRIENDSHIPS`, `COLOUR_BLIND_PALETTE=1`, `EXTENDED_SPECIALS`, `FAST_AUTO_CURSOR`, `FIRE_THAW`, `FIX_ACID_BREATH_ELEMENT`, `FIX_ACTOR_TINT`, `FIX_BATTLE27_BARRELS`, `FIX_BATTLE_START_QUEUE`, `FIX_BLAZE_THAW`, `FIX_BOSS_RULES`, `FIX_CD_STALL`, `FIX_COUNTER_ITEMS`, `FIX_DEAD_GUESTS_LIST`, `FIX_DIFFICULTY_ORDER`, `FIX_ELBESEMS_LIGHT`, `FIX_EQUIP_USE_ITEM`, `FIX_EQUIP_USE_SPEED`, `FIX_EXP_TIERS`, `FIX_FOUR_ICON_CURSOR`, `FIX_GLYPH_OUTLINE`, `FIX_HORIZON_SCROLL`, `FIX_HUD_FACE_CURSOR`, `FIX_ITEM_COUNTER`, `FIX_KRAKEN_SLOW`, `FIX_MODEL_TEXTURE_COPY`, `FIX_PARTS_POOL`, `FIX_PARTY_STATUS_NIBBLES`, `FIX_PCM_RETURN`, `FIX_POISON_FLOOR`, `FIX_PRISON_GLITCH`, `FIX_RAISED_TILE_FLIPS`, `FIX_S1_STATS_IN_S2`, `FIX_SAVE_LIST_FACES`, `FIX_SLOWDOWN`, `FIX_SND_33RD_LAYER`, `FIX_SND_COMMAND_06`, `FIX_SND_COMMAND_10`, `FIX_SND_EVENT_IRQ`, `FIX_SND_HOLD_PEDAL`, `FIX_SND_PAN_CONTROLLER`, `FIX_SPRITE_UNLOAD_SLOT`, `FIX_STAT_CAP`, `FIX_SYNTESIS_KEY`, `FIX_TELEPORT_MOVE_TARGET`, `FIX_TEXT_CODE_14`, `FIX_TEXT_STREAMS_WAIT`, `FIX_TURN_LIST_SIZE`, `FIX_VOICE_TIMING`, `MAGIC_RANGE_DISPLAY`, `PD_CONFUSE_LEVELS`, `PD_FLYERS_STATUS40`, `PD_SPELL68_CHECK`
  - The Definitive's 58 less what applies only to other scenarios: S1 drops `FIX_BATTLE27_BARRELS`, `FIX_KRAKEN_SLOW`,
    `FIX_PRISON_GLITCH`, `FIX_S1_STATS_IN_S2`, `FIX_SYNTESIS_KEY`, `FIX_UNPROMOTED_MUSIC`; S2 drops `FIX_ELBESEM_ORB`,
    `FIX_HEALER_CLASSES` (healer-xp applies to S1, S3, PD), `FIX_JULIAN_ITEMS`, `FIX_STORICH_CHICKEN`,
    `FIX_UNPROMOTED_MUSIC` (S3's only, correct). `FIX_STAFF_SPARKS` is in neither (efcabf8: the user left it out, no
    catalog item). S3 (50) and the PD (43) unchanged; the PD template still leaves out `pd-content` and the extended item
    list (its build keeps the PD's own item numbers; no switch differs): a question for the user. (17 Nov 2026: the PD
    template takes both now, its default items equal to its campaign's on the Definitive, still 43 switches; the PD's
    own ids are the unified ones: Thunder Wand 0x12B, spells 74-76, class 0x6B.)
- *`boot_check.py --cart none|4mb`.* The check always ran with the 4 MB cartridge in (libretro_host's default options),
  so a cartridge image passed too: the 16 Nov builder images, `--cart none`: S1 (51 switches) PASS (scene 43 after about
  1,050 frames), S2 FAIL (no title in 3,600 frames: its directory table is on the cartridge). Default now: the build
  record's `needs_cart` (the S1 / S2 recipe writes it), else the cartridge in as before.
- *Definitive S1 with the derived set* (`build.py definitive-s1 --force`, 52 switches, from a worktree of 3895889, the
  dev's translated images as the player's, out Work/tmp/builderq/out_s1): 39 minutes (the option-off modules from
  banks_cache, S3's scene files 720 s, S1's 987 s: 159 built, 117 relinked), relink 34 of 34, `_SPBK.BIN` at file 1200,
  1,554 directory entries (S1's files take S3's own-row text places too, as with any added file), GFS's table in work
  RAM-L (the largest bank `_ST02DA` ends at 0x0020B36C): no cartridge, record `needs_cart` false.
  `boot_check.py --cart none`: PASS (the title after about 1,110 frames). From power-on with no cartridge
  (`banks_s1test.py boot --cart none`, tag builderq_s1ns): through S3's title and Gabriel's room to S1's scenes
  38, 39, 40 at frames 5,353, 5,882, 9,494; the 3,584 bytes at 0x060F7600 equal the image's `_SPBK.BIN` in scenes 38
  and 40.
- *Definitive S2 with the derived set* (`build.py definitive-s2 --force`, 53 switches, the worktree at 7658f3a, out
  Work/tmp/builderq/out_s2): 42 minutes (the option-off modules and S3's scene files rebuilt, their cache keys having
  moved; S2's scene files 1,177 s: 196 built, 188 relinked), relink 34 of 34, `_SPBK.BIN` at 1200, 1,609 directory
  entries; `_2T02D2` ends at 0x0020BC0C, so the table went to the cartridge (cart1st), record `needs_cart` true.
  `boot_check.py` (default: the record's cartridge): PASS (scene 43 after about 1,050 frames); `--cart none`: FAIL, as
  expected. From power-on with the cartridge (tag builderq_s2): S2's scenes 46 and 47 at frames 5,360 and 5,923, the
  block in RAM equal to the file in 47. The two images' `_SPBK.BIN` are byte-identical (version 1, two rows: 0x100
  Flame Prison, 0x101 Demon Call): the unified numbers in both.

**Definitive S2 without the cartridge (the user: "the standalones should ideally be playable without a RAM cart, so if
there are stable ways to get around this then that would be ideal."): the options (16 Nov 2026; C done 17 Nov, below).** Measured on the port
(Work/port/S2bank, the translation's text) and the 16 Nov S2 image (1,608 directory entries):
- *What doesn't fit.* One bank: `_2T02D2` (S2's X5BTL227) is 48,140 bytes and ends at 0x0020BC0C, 2,060 bytes into the
  table's place (0x0020B400); the next largest S2 bank is 45,532 (`_2T0307`), every S1 bank and the translated S3 disc's
  X5 files end before 0x0020B400. It is the battle-family bank of eight rows, the Juggernaut chapter: 33-35 (X1BTL227,
  X1BTL228, X1BTL229) and 184-189 (X1FED68, X1AT_BTL, X1TANK00, X1SENNAI, X1ATBTL2): S3's shared part 0x000-0x984 and
  276 lines of dialogue (12.2 KB, the largest of any bank: TEXT_BANKS.md 6).
- *A. Split the bank by rows, each without the others' dialogue.* Not safe by analysis alone: which lines a scene shows
  is not known exactly. A cut at each scene's first message ids (x5refs' sites; 57 ids over the eight files) would have
  cut X1SENNAI's run, which the screenplay walk shows going on from 0x96F through 0x970-0x97F, ids X1BTL229's code names
  first; 0x8EA-0x90A are an indexed table (computed ids); 115 lines 0x987-0x9F9 are reached by no event the walk reads
  (battle 229's lines through tasks and data). A wrong cut is a blank line in game. Cost: an exact reachability analysis
  of the eight files (their tasks and callbacks too) and a play-through of every branch.
- *B. Fewer directory entries, the table moved up.* The table only needs as many entries as the disc has files. S2's
  files already take S3's own-row scene and text places (226); S3's own-row maps (87) and field sprite sheets (101) that
  the boot rows don't use and S2's map doesn't share would take 188 more: 1,420 entries, which fit after `_2T02D2`
  (from 0x0020BC10 there is room for 1,449). Needs 1ST built with the table's place (banks.h's `BANK_DIR_RAML` made
  overridable, as `cart1st` builds it with `BANK_DIR_ON_CART`) and the layer's entry count to match. Risk: the engine
  keys behaviour on the battle map's file id (game state +0x1A: X014's combat stage and scenery, `x014_stage_of`,
  `x014_scenery_init`, x014.c's `== 0x1AC`; X013's snow textures, snow_textures.h): an S2 map in an S3 map's place could
  take S3's (to check: what S2's swapped X014 keys on). The sprite-sheet places alone give 1,507 entries: not enough.
- *C. B with the sprite sheets only, and the bank laid out tighter (recommended to ask about).* X003 reads a context's
  Huffman entry only for a context the bank's strings use (101 of 256, the highest 0x7A) and every part through the
  header's pointers, so the context table can end at entry 0x7A with the trees and the block table after it: 48,140 ->
  47,060 bytes, every one of the 2,713 strings decoding the same (Work/tmp/builderq/compact.py). The table after it then
  holds about 1,540 entries; with the 101 sprite-sheet places S2 needs 1,508 (380 bytes to spare). Cost: banks_build
  (the tighter layout at the image step, the sprite-sheet places, the table's place, a 1ST build), banks.h, and
  tools/text/x5lib.py's reader (it reads all 256 entries; it would take only the contexts reachable from context 0).
  Checks: each of the 101 S3 sprite sheets (ids 1,062-1,179, `X*.CHR`; a first scan of the modules' and 1ST's C and the
  headers finds none of them on a load line) loaded by no engine code by number in the S2 bank (the binary parts and a
  load log too),
  the image boots without the cartridge, the Juggernaut chapter's scenes show their text, a battle won.
- *Not possible:* a resident font for the banks (no RAM: 13.11), or text in the font's unused glyphs: the rebuilt
  engine's name entry (X032's grids at 0x0608FDF4 / 0x0608FE78) offers kana, codes 0x86-0xFD, so names draw glyphs
  0x80-0xFF. *D. Keep the cartridge* (until 17 Nov 2026).

**Definitive S2 without the cartridge: done (17 Nov 2026, option C; the user's wish above).** The tight text bank and S3's
sprite-sheet places, as C proposed; the 16 Nov images (and every Definitive S2 built before) needed the cartridge.
- *The text bank* (`tools/text/x5lib.py`). The reader takes the context table as running to the first string: 256 entries
  in all 824 banks of the discs (S1-S3 and the PD, original and translated) and the ports, so it reads every one of them as
  before (checked: strings, offsets, fonts, contexts identical to HEAD's reader). `compact()` ends the table at the last
  used context and moves the strings and the block table up (the header's block pointer and the block pointers follow; the
  fonts and trees stay), and checks that every string decodes the same. X003's readers (`x003_huff`, `x003_huff2`) read
  the entry of the byte decoded before, and every decoded byte but the end's 0 is followed by another, so every entry they
  read is a used one, below the cut. `_2T02D2`: 123 of 256 entries (contexts 0-0x7A), 48,140 -> 47,068 bytes, ending at
  0x0020B7DC (the 240 port banks all compact and decode the same; S1's largest would be 44,860).
- *The table's place* (`banks.h`, `banks.c`, `banks_build.py`, `recipes.py`). `BANK_DIR_HIGH` puts GFS's directory table at
  0x0020B800, a sector's boundary after the bank (1,536 entries, 18,432 bytes; the cartridge keeps 1,621). `image` lays out
  tight the port's text banks that end past 0x0020B400 (`text_tight`, into BANKS/text_tight_s2; after the project's added lines, `tools/text/added_lines.py`, so a bank with one is laid out as built) only when the base disc's banks
  leave no room there, and uses 0x0020B800 when every bank then ends by it and the disc's files fit; else the cartridge
  with the banks as they are (the original S3 disc: unchanged). It asks for `high1st` (1ST built with `-DBANK_DIR_HIGH=1`
  into `new_opt/modules_high`, stamped like `cart1st`), as it asks for `cart1st`, and stops if the files outnumber the
  table. high1st's 1ST differs from the work RAM-L build in two words of `s1st_cd_init`'s pool: the entries 0x655 -> 0x600
  (0x06011BE0) and the table 0x0020B400 -> 0x0020B800 (0x06011C08). The layer reads the table's size from GFS's descriptor
  (`BANK_DIR_COUNT`, 0x06024614, which `s1st_cd_init` fills; it bounds the swaps), as it already read the table's address,
  so one layer serves every place: 15,524 bytes (12 fewer), its stubs where they were (banks_map.h changes only in
  `bank_campaign`, 0x06025F1C, which no build names). The builder's recipe runs `high1st` when `image` asks and records
  `needs_cart` false; its log says the bank was laid out tighter (`msg.build.banks.high1st`).
- *S2's files in S3's sprite-sheet places* (`SCENARIOS['S2']['reuse']` (1, 3, 7)): the row's +14 sheets of S3's own rows
  (`X*.CHR`, ids 1062-1179 but the boot rows' 1126, 1141, 1161 and those no own row names: 101 places) go to S2's files
  after the scene and text places; S2's map shares none. 1,508 entries (1,509 with the HQ Bestiary): 28 spare.
- *No load names one of the 101 by number.*
  - The C (`Work/tmp/builder3/load_scan.py`): every call of 1ST's six load entry points and GFS's open by id, by the
    address each file's name for it resolves to (x006's `s1st_file_load` is 0x060124F4 ...), in the modules, 1ST, the
    layer, the effect blocks, S3's scene C and libraries, S2's scene C and the headers: 340 sites. 253 constant ids: none
    of the 101 but X1DLMA_J (0x464), X1GL_J (0x471) and X1HOW_J (0x478), S3's own HQ scenes loading their own sheets, whose
    places S2's files take (they never run in bank 2). 15 scene-row fields (X002: the active bank's rows, S2's). 69
    computed: 1ST's and GFS's own pass-through; the layer (the bank's map, its files); tables of S3's engine files: X002's
    chapter files (X4BLUE, X4SF3WK; X018 and X032 read the same), X007's character table (CBP00.CHP-: the computed CBP
    loads; S2's X007 build keeps it), X008's character sheets, X022's faces (KAO*.DAT), 1ST's sound groups and TON files,
    the portrait files 0xCD-0xD2 (constants in X008, X017, X025); the combat model files (`x014_model_file`: below 0x2000
    a pack's file from X014's pack table, from 0x2000 file 0x353 + k with k below `x014_monster_models()`, to which
    `x014_model_of_unit` clamps every monster, the bank's own k 0xD2-0xD7 mapped to its files: at most 0x424, X8PC909);
    X014's stage and scenery lists (S2's X014 build: its 41 scenery records come from the port's numbering through the
    plan, so the new image's hold the same 41 maps by name at their new ids); X044 (the model viewer, debug only); S3's
    scene libraries (`lib_town1`, X1DREAM, X1OPMOV: S3's rows). Read from the new image: none of those tables holds an id
    of the 101.
  - Code keyed on the battle map's file id (game state +0x1A): `x014_stage_of` / `x014_scenery_init` (S2's table, above),
    x014.c's 0x1AC, snow_textures.h (0x20, 0x18B, 0x18F, 0x1A3, 0x1A7, 0x1B2, 0x7CF): none in 1062-1179, so S2's maps now
    there (`_2M0019.MPD` at 1090 ...) can't take an S3 map's behaviour (option B's risk doesn't arise).
  - Load logs (`Work/tmp/builder3/s2test.py`: 1ST's 8 load slots, its 16 read records and GFS's 9 open handles, every
    frame). On the 16 Nov builder image (the 101 places still S3's sheets; the cartridge in): from power-on through S3's
    title, Gabriel's room and the name entry to S2's 46, 47 and battle 201 (real play, 21,000 frames; then AI-led to the
    win, 6,236 frames), the nine rows 33-35 and 184-189 (3,000 frames each), all 39 battle rows (2,500 each) and all 167
    field rows (600 each) from the image's own base after battle 201 (SYNTHETIC: scene requests): 217 runs, 726 file ids,
    of 1062-1179 only 1126 and 1161 (the boot rows' own sheets, kept), none of the 101. On the new image the same boot,
    battle and nine rows load the same files by name (boot 87, battle 30, rows 12-40; two battle rows add monster models
    and one map the course of play brings), and every load in the 101 places is one of S2's maps (`_2M*.MPD`).
- *Built* (`build.py definitive-s2 --force`, the 53 switches, from a worktree of 8d48eb7 with this change, out
  Work/tmp/builder3/out_s2): 52 minutes (other sessions' builds alongside), relink 34 of 34, `image` asked for `high1st`
  and wrote the image: `_2T02D2.BIN` laid out tight, GFS's table at 0x0020B800, 1,508 entries of 1,536, record
  `needs_cart` false.
- *Tested* (Beetle, no cartridge; Work/banks/test/b3_new, b3_new3):
  - `boot_check.py` (the record) and `--cart none`: PASS (the title after about 1,110 frames).
  - Power-on, real play: S2's 46 and 47 at frames 5,360 and 5,923, battle 201 at 16,053 (as the 16 Nov image); AI-led from
    there: won (flag 0x380 + 0x29) after 8,738 frames, back in 47.9. In RAM: GFS's descriptor 1,536 entries at
    0x0020B800, the bank's swapped entries (X033, X022, X007, X014) equal to S2's builds'.
  - The Juggernaut chapter, rows 33-35 and 184-189, from the image's base after battle 201 (SYNTHETIC: a scene request),
    3,500 frames each: the tight bank in RAM equal to the file in the eight rows that use it; X003's two stream pointers
    always inside its strings and the context byte always below 0x7B (the lines read, as x5lib decodes them from the image's file: rows 33-35 the battle's names and messages, 10-16 lines each: Swordsman, Barrel, Pegasus Knight, Spark, "Barrel takes 26 damage!" ...; row 184 the scene's own dialogue 0x9B4-0x9B7, "The Medion battalion will go to the front of the tank and distract Garvin ..."; rows 185-187 and 189, requested out of the story's order, run no event of their own there: the field menu's and a spell's lines, INSPECT, "0 MP are sucked out of ..."; row 188 has another bank); GFS's table in RAM unchanged through every
    row (compared every 60 frames); 0xA5 written over 0x0020B7DC-0x0020B7FF before row 33 still there after the bank's
    load (a load writes only the file's bytes, ENGINE_NOTES: the same on the 16 Nov image over the 1,012 bytes after the
    untight bank). On screen (screenshots every 250 frames, Work/banks/test/b3_new3; the earlier run's in b3_new): the lines as decoded, in the battle windows, the combat scene's message and the dialogue windows; nothing garbled.
- *Definitive S1 with this change* (the layer's count; `build.py definitive-s1 --force`, 52 switches, the same worktree,
  out Work/tmp/builder3/out_s1): 25 minutes, 1,554 entries of 1,621 at 0x0020B400 (its banks fit, nothing tight, no
  high1st), `needs_cart` false. `boot_check.py --cart none`: PASS; from power-on with no cartridge S1's scenes 38, 39, 40 at
  frames 5,353, 5,882, 9,494 (as the 16 Nov image); GFS's descriptor 1,621 at 0x0020B400, the swaps applied.
- *Unchanged:* the S3 builder's builds (banks.h's change compiles 1st.c to the same object with no switch, the
  definitive-s3 set and that set plus HQ_BESTIARY, and the other 18 C files that include it preprocess the same); the
  cartridge path (the original S3 disc).
- *Left as it was:* a message id past the bank's strings (no valid id; in the original a garbage line) could now read a
  context entry past the cut table (string bytes as pointers) where it read zeros; none of the eight files' lines was
  outside the strings in the runs above.

**17 Nov 2026 (evening): the S2 port regenerated, the monster bank's file id, the heroes' names.**
- *The port* (`Work/port/S2`, `S2bank`) made again with `retarget.py`'s task rule (22de177): 6 of S2bank's 638 files
  change, in the 10 literals the rule names; `scenes.json` and `report.txt` the same; S2's scene build and relink from
  the new originals equal those from the old (`PORT_S2.md` 2.2). The builder's cached S2 scene builds key on the port
  folder's files, so its next Definitive S2 build compiles S2's scene files again (the same bytes).
- *The Extended monster list's bank* (`WIDE_MONSTER_IDS`): file 1201, `_MBANK.BIN`, in the S1 and S2 images, every stage
  built with `-DMON_BANK_FILE=1201` (1186, the default, is the layer here); `banks` writes it from the scenario's battle
  rows, each row keyed by the battle file's own monster id (`WIDE_MONSTER_IDS.md`, "The bank's own file"). One entry more
  with the switch: S2 1,509 with the specials block too (27 spare of high1st's 1,536), S1 1,555 (66 of 1,621). Checked
  in a Definitive S2 image with the switch alone (battle 201's monsters read their rows from file 1201); with
  EXTENDED_SPECIALS too X003 finds no room in its relink (the scenarios' item text at its region's end), so `image`
  refuses that pair (`WIDE_MONSTER_IDS.md`).
- *The heroes' names* on an image built on the original S3 disc are its Japanese ones (half-width katakana), in S1's and
  S2's English text too: S3's new game in Gabriel's room names the records from the base disc's X5DREAM and
  `bank_new_game` keeps them; the ports print names only through the records (`ENGINE_NOTES.md`, "Japanese names in
  Definitive S1 / S2's English text"). On the translated S3 image they are English.
- *Battle 62 on Definitive S2* is won at its first action: S3's "Ally Dragon" rule (X019 export 1, monster 0xB7) takes
  S2's Dessheren (0xB7) off the field, and X1BTL222's hook 8 ends the battle when he has no HP (`ENGINE_NOTES.md`,
  `BUGS_AND_FIXES.md` section 2; open: no ally pass in S2's bank would fix it). Fixed later the same day (below).

**17 Nov 2026 (late): S3's monster-id rules in S1's and S2's battles; both Extensions in the S1/S2 images.**
- *No X019 pass in an S1 or S2 battle* (`x012_battle_deploy`, banks.h `BANK_BATTLE_S1S2`: the S1 or S2 rules flag of the
  bank's battle block): S1's and S2's X019 are the monster rows alone and their X012 calls neither export, so their 0xB7
  and 0xBC are monsters of their own (S2's Dessheren, battle 62). S2's own "Monster" rule (0xBC, battle 68's table 4: the
  stored monsters in flag bytes 0x180 + 8 n) is S2's X012's, now in `x012_deploy_monsters` behind `BANK_BATTLE_S2`. X007's
  class-119 stage pick and its action subject (0xB5, 0xA3 -> 0x9E, 0xBB -> 87) are no rules of S1's or S2's X007 and give
  their defaults in those battles. The audit of the other id rules (X013's, X045's voices: open, a choice) and the
  Beetle checks against the S2 disc: `ENGINE_NOTES.md`, "S3's monster-id rules in S1's, S2's and the PD's battles";
  `BUGS_AND_FIXES.md` section 2. The PD keeps the passes (its engine has them, its 0xB7 / 0xBC are S3's tokens).
- *WIDE_MONSTER_IDS with EXTENDED_SPECIALS* now builds in both images (`WIDE_MONSTER_IDS.md`, "Room", "The S1 / S2
  looks"): X003's two message openings share one mark look-up (X003's code ends 232 bytes before the items' text, the
  relink's room checks as they were); `banks` checks X019's rows without the Kraken patch under that switch; the monster
  bank's look rows of an S1/S2 battle take the bank's own alias, model and sound pairs by the row's id (the first images
  faulted at the first monster turn); `new modules --opt` lets X012 through when the packed build keeps its HELPER's host
  original (the scenario layer's rules with the Definitive set: the relink builds it).
- *Checked* (Definitive S1 / S2 with the standalones' switches and WIDE_MONSTER_IDS, on the translated S3 image, no
  cartridge): `boot_check --cart none` passes on both; S2's own power-on wins battle 41 (201) AI-led; S1's battle 1 asked
  for from its own field (SYNTHETIC, S1's roster) is won AI-led; all 34 modules relink on both.

## 15. Per-bank battle numbering: `OPT_BANK_BATTLES` (19 Nov 2026)

The user (19 Nov 2026): "Build now for testing. ... If possible, we should provide breakpoint variants for each extension,
as with the recruits, so people can compromise." The need: battle ids are one 7-bit numbering for all banks (124 of 128
used, §2), and the Gaidens (about 60 battles, the user's answer 7 in `MOD_IDEAS_2026-11-17.md` §4) don't fit it.

### 15.1 What it does

- **Each bank keeps its own battle-won flags (0x380-0x3FF) and, at 2, its own rounds table** (game state +0x120, a byte
  per battle id), as it keeps its story flags. The active bank's are the live ones, where every reader and writer
  already looks (15.2): nothing outside the layer changes.
- **The switch** (`banks.c` `slot_switch`, in place of `story_switch`): at a bank switch the live game-state bytes
  +0x100..+0x103, flags 0x380-0xFFF (the won flags and the story flags are one run, bytes 0x70-0x1FF of the flag array)
  and, at 2, the rounds table are exchanged with the slot that holds the entered bank's; that slot then holds the bank
  left. One slot per inactive bank (`BankCampaign.owner[3]`, `slot[3][]`): the active bank's story slot of the design is
  dropped (§8's lever), which pays for the battle tables. A bank's first entry takes a free slot, which is all zero (a
  slot is written only while it has an owner and keeps one until the campaign is cleared), so its tables start cleared;
  its game-state bytes then come from its bank file as before (a bank without a file, bank 0 on a Standalone, which no
  portal enters, would start them at 0 where the switch-off code kept the old bank's). The shared flags (the bank file's
  list) keep their live value, and may now name won flags (0x380-0x3FF) too.
- **Variants** (the switch's value):

| Value | Per bank | The layer (S1 / S2 / Definitive; PD Standalone) of 15,600 B | `BankCampaign` (the save's campaign block) | A further bank costs |
|---|---|---|---|---|
| off | story flags; won flags and rounds shared by all banks (128 ids in all) | 15,520 B; 15,544 B | 2,636 B | 4 + 4 + 384 B |
| 1 | won flags and story flags; one rounds table for all | 15,180 B; 15,204 B (code -4 B, state -336 B) | 2,300 B | 404 + 4 B |
| 2 | won flags, rounds and story flags | 15,580 B (code +12 B, state +48 B); the PD Standalone's 15,604 B does not fit (it has one bank and no use for it) | 2,684 B | 532 + 4 B |

  At 1 a battle id reused in two banks shares one rounds byte: harmless today, as nothing in S3's engine reads the rounds
  table but X002's carry-over copy (15.2). A per-bank count past 128 is not built: `EXTENSION_LIMITS.md`, "Battles".
- **Files:** `options.h` (`OPT_BANK_BATTLES`, default 0, in no preset); `banks.h` (`BANK_SLOT_*`, the campaign's layout,
  `BANK_CAMPAIGN_VERSION` 2: a block of the other layout is not read back); `banks.c` (`slot_switch`, `bank_enter`);
  `tools/decomp/banks_build.py layer` passes `-DOPT_BANK_BATTLES=N` from `--switches BANK_BATTLES=N` (only the layer
  reads it) and reports the campaign block's real size.
- **PC (27 Nov 2026, SF3PC request 36):** under `PLATFORM_PC` the block holds both layouts (`game[]`, `owner[]`, `slot[][]` at
  the level-2 size, `cut`, `pad`, `story[]`: `BANK_BB_SLOTS` / `BANK_BB_OLD`), and `OPT(BANK_BATTLES)` at run time picks the
  fields `bank_enter` uses (0 `story_switch_old`, 1 and 2 `slot_switch`) and whether `BANK_S3_RULES` holds in every bank;
  the version is `1 + OPT(BANK_BATTLES)`. The Saturn layouts and bytes are unchanged.

### 15.2 Every reader and writer of the won flags and the rounds table (all read the live tables)

| Where | What | With the switch |
|---|---|---|
| X007 `x007_battle` (x007.c 4150-4151, 0x0605AF48) | on a win: game state +0x120 + (id & 127) = the round counter (+0x11F, at most 100); flag 0x380 + (id & 127) set | the active bank's |
| X002 save and load (`x002_save_data` 0x0602B1D4, export 31) | the whole flag array and game state | the active bank's; the others are in the campaign block (15.4) |
| X002 `x002_carry_over` (export 32, 0x0602B3D4) | an older scenario's complete save: the 128 round bytes copied; 0xF310: flag bytes 0x70-0xFF (0x380-0x7FF); 0xF330: flags 0x380 + 81-119 cleared | into the active bank (not used inside Definitive: one game) |
| The HQ Bestiary (`bestiary.c` `data_load`) | "met": `x002_flag(0x380 + (id & 0x7F))` for each battle of the entry (the bank's own block, `BESTIARY.md`) | the active bank's battles, which its block lists |
| The scene C | 323 flag tests (`x002_flag_test`), no writes: S3 33 in 16 files, S1 210 in 37, S2 80 in 31, the PD none | each scene tests its own bank's battles |
| X023 (flag 0x3EB: S3's battle 0x6B), X027 (0x3DF: battle 0x5F) | S3 rules by a won flag (items 87 and 89 back in the deals; the forging line) | the active bank's flag of that id |
| The scenario layer (`banks.c`) | `slot_switch`; `bank_after_load` copies the block | (new) |

No other reader: a search of the C of every module, 1ST, the effect blocks and the four discs' scene C for game state
+0x120 (0x06030D70-0x06030DEF), flag 0x380 + an id and the flag bytes 0x70-0x7F. **What ties to a battle id besides the
tables** (a reason not to reuse an id yet; gated by scenario since 22 Nov 2026, 15.7): X012's rules for S3's battles 90, 99, 100, 101 and above 109 and X019's for
98 and 108 (`*(s16 *)(GS + 24)`; S2's 68, 69 and 77 are already gated by `BANK_BATTLE_S2`), X023's and X027's won flags
above, and the Extended monster list's bank file (slot = battle id, `WIDE_MONSTER_IDS.md` phase 4: one file per image
today, one per bank needed in an image of several banks).

### 15.3 Reusing an id: what must hold first

The port's ids are unchanged (S1 0x01-0x21 and 0x79-0x7B, the PD 0x23-0x28 and 0x7C-0x7F, S2 0x29-0x4F, S3 0x51-0x77):
the switch only makes reuse possible. Before a bank (a Gaiden) uses one of S3's ids, S3's id rules above (X012, X019,
X023, X027) need a bank-0 gate (as `BANK_BATTLE_S1S2` gates S3's monster-id rules), and the bank's monster bank file must
be its own (a swap).

### 15.4 Saves

The save carries the live tables (the active bank's) as before. The other banks' are in `BankCampaign`, which no build
writes into the save yet (§13.2, "The save's hook": a single scenario needs none); an inactive bank's story flags wait
for the same block. Its sizes are registered in `SAVE_FORMAT.md` §3.3 and in the table above.

### 15.5 Tests (19 Nov 2026; scripts and outputs in `Work/tmp/battlenum`)

- **Switch off, byte-identical.** The layer built off (`banks_build.py layer` into a BANKS_DIR of its own) equals the
  2026-11-19 nightly's Definitive Standalone S1 and S2 layers byte for byte (the PD Standalone's is 15,544 B as before).
  All 663 C files of `decomp/` preprocess to the same text with HEAD's headers and with this change, with and without
  SCENARIO_BANKS (`pp_two.py`). **Switch on (2, with SCENARIO_BANKS):** the 548 files that include `banks.h` differ only
  in the `BankCampaign` typedef; the 450 of them that compile on their own give `.o` files byte-identical to HEAD's
  (`obj_two.py`; the other 98 are scene files that compile only in `scenes.py`'s set-up). No file but `banks.c` uses the
  campaign's layout, so every module, scene file and relink is the same with the switch: what packs or relinks without
  it does with it.
- **Two banks, one battle id** (`emu/bank_battles_test.py`, sh2emu, SYNTHETIC: test bank files for banks 0-3 answered by
  1ST's part read, flags and rounds written as X007 writes them; on the real-play state below, its layer replaced): S1's
  bank (1) entered, battles 5 (in 7 rounds) and 7 won there; S2's bank (2) entered: battle 5 not won, rounds 0, bank 1's
  story flag clear, the shared won flag 0x386 kept; battle 5 won there in 3 rounds; back and forth: each bank reads its
  own (5 won with 7 or 3 rounds; 7 won in bank 1 only), its own story flags and game-state bytes; the Bestiary's read
  (X002 export 12 on 0x387) gives 1 in bank 1 and 0 in bank 2; the campaign block, flags and game state copied as a save
  would carry them, the layer reset and the tables wiped, all put back with `bank_after_load`: bank 1's tables return.
  **22 of 22 checks at 1 and at 2; off, the same 22 with the shared numbering's answers** (bank 2 sees bank 1's battle 7,
  the rounds overwrite each other), so the test tells the variants apart.
- **Real play, the Definitive Standalone S2** (the 2026-11-19 nightly image with its layer replaced by the one at 2,
  `build_disc.py --replace _BANKL.BIN`, in place): power-on, S2's new game, battle 201 (id 41) AI-led
  (`emu/standalone_battle.py`): won at frame 8,075, back to X1SNIOKI; won flag 0x3A9 set, rounds byte 41 = 4; the
  state's layer code is the switch-on build's. Then `banks_s1test.py base` (2,080 frames on, 47.9) and `save --church 54
  --priest-dx 60` (the church entered by a request: SYNTHETIC): saved (0xF331, SFORCE33), the title return, Continue:
  the logic after the load equals the saved but game state +0x28 and flag byte 0x06030FC1, the same two bytes as the runs
  of 18 Nov without the switch (13.3): the won flag and the rounds byte survive the save and load.
- **Nightly:** `tools/nightly.py` step `bank_battles` (after img_s2) repeats the layer builds and their identity, the S2
  image with the layer at 2, its battle 201 and the win's record (the battle's id read in the boot's end state: back in
  the field +0x18 is 0 again), and the sh2emu test at off, 1 and 2. Run by hand on the 2026-11-19 images (Work/nightly/2026-11-19/bank_battles): the layers, both identities, the image,
  battle 201 (won at frame 8,015) and the sh2emu test at off, 1 and 2 PASS; the win's check first read the id after the
  battle (0) and failed, fixed as above (that run's states: battle 41, won flag set, rounds 4).

### 15.6 Open (the user's choices)

The user, 20 Nov 2026 (one Gaiden bank acceptable, three the most; costs asked): `docs/DECISIONS.md`, "Extensions and
Tweaks".

1. **Gaidens: a bank each, or one bank for all?** (a) a bank each: 128 battles and 3,072 story flags each, 408 or 536 B
   of layer RAM and save each (ten Gaidens: about 4-5 KB, more than the layer has: its §8 levers or the cartridge);
   (b) one "Gaidens" bank: ids unique among the Gaidens (about 60 of 128), one slot; (c) a few banks, grouped.
2. **Which value the Definitive takes:** off (the ported ids are unique already), 1 (frees 340 B of the layer), or 2
   (per-bank rounds, 60 B more than off; nothing reads the rounds today).
3. The catalog item (an auto Extension, `adds: battles`) waits for 1 and 2. *Built 22 Nov 2026 (round 20): the user's answers (one Gaiden
   bank, "if everything can be fit on a single bank"; the Definitive off while its content fits one numbering) became the Extension
   `battle-numbering` with steps (off / 1 / 2 by the chosen content, `docs/BUILDER_GUIDE.md`, "Extensions and their steps") and `gaiden-bank`
   (planned: the bank itself is not built).*

### 15.7 S3's battle-id rules by scenario (22 Nov 2026, round 20)

The user (round 19, question 3): "if we know the gaiden will need it, worth resolving now". With `OPT_BANK_BATTLES` (1 or 2) a
Gaiden's, S1's or S2's battle may take an id S3's engine keys a rule on. banks.h `BANK_S3_RULES` (`BANK_ACTIVE == BANK_S3` with
the option, 1 without it: every build without it compiles to the same code, checked by the packed X012, X019, X023, X027
equal to the nightly baseline's hashes) gates every such rule. Every one found (a search of the C of all modules and 1ST for
game state +24, the battle id, and for the won flags 0x380 + id; S2's 68, 69 and 77 are already `BANK_BATTLE_S2`'s):

| Module | Function (address) | Rule | Gate |
|---|---|---|---|
| X012 | `x012_occ_build` (0x06072FF8) | battle 101: unit 0x80 with the cell's s == 9 skipped (the occupancy build) | `S3_BATTLE == 101` |
| X012 | `x012_move_range_from` (0x06073560) | battle 100: unit 31 (Gracia's) has 0 movement | `S3_BATTLE == 100` |
| X012 | `x012_region_triggers_round` (0x06076D90) | battle 90 with game state +0x11F bit 0: the function returns 1 at once | `S3_BATTLE == 90` |
| X012 | `x012_place_unit` (0x060755A0) | battle 99 (its own block of the placement), battle 90 (the size forced to 0) | `S3_BATTLE == 99`, `== 90` |
| X012 | `x012_reinforcements` (0x06076968) | battles above 109: a unit with field byte +5 skipped; battle 101: flag 0x2F0 cleared | `S3_BATTLE > 109`, `== 101` |
| X019 | `x019_allies` (0x060A0034), `x019_monsters` (0x060A0A30) | battle 98: the extra allies; battle 108: the placement rooms (1 and 3) | `BATTLE` (= `S3_BATTLE`) |
| X023 | `x023_uniques` (0x06078F2C) | S3's won flag 0x3EB (battle 107): items 87 and 89 back in the deals | `BANK_S3_RULES &&` |
| X027 | `x027_forge` (0x0607C1C0) | S3's won flag 0x3DF (battle 95): the forging line for items 101-102 | `BANK_S3_RULES &&` |

`S3_BATTLE` (x012.c) and `BATTLE` (x019.c) read the battle id, or -1 outside S3's bank, so every test of them is false there
(`> 109` too). Not gated, by decision of the code: X019 export 1's "Ally Dragon" pass (monster 0xB7, `x019_deploy_a`/`_b`, called
in `x012_battle_deploy`) is keyed by a monster id: it stays in the S3 and PD banks (`BANK_S3_PD_RULES`, the PD's own engine has
it, as `BANK_BATTLE_S1S2` already skips it in S1 and S2) and is off in any other bank, which a Gaiden bank will be. X002's carry-over
clears S3's won flags 0x3D1-0x3F7 for a F330 save: an import of S3's save, not a rule of a battle, so not gated.
Not found elsewhere: no module reads the battle id otherwise but X007's win record (`x007_battle`, 15.2: it writes the active
bank's tables) and X002's table row copy. Tested (`emu/bank_rules_test.py`): X012 `x012_region_triggers_round` (battle 90,
+0x11F bit 0) and X023 `x023_uniques` (flag 0x3EB) with the switch on (`BANK_BATTLES=1`, SCENARIO_BANKS): bank 0 the same as the
switch-off build, bank 2 not (the rule off: 844 calls where the rule returned at once, 0 calls where the function ran 129).

## 16. Engine cases by scenario (22 Nov 2026, round 19)

The user's answers on the voices list and the PD differences 11 and 34 (`DECISIONS.md`, round 19) are three switches that
read the active bank. The tests are `BANK_BATTLE_S1`, `BANK_BATTLE_S2` (the battle block's flags in X007's build,
section 13.8: present in a battle of S1 or S2 only, so S3 and the Premium Disc have none) and `BANK_ACTIVE` (banks.h: the
layer's byte `bank_campaign.bank`, read from another module through `banks_map.h`; 0 with the layer off). Each is off in the
Base build, which is byte-identical (X005, X014, X045 built with the base preset, code and overflow, equal to HEAD's).

### 16.1 `FIX_BANK_VOICES`: the combat voices and the party-model swap by scenario

X045 `x045_voice_id` (0x060A024C) turns a monster's id (record +0x78; the 16-bit id with `WIDE_MONSTER_IDS`) 0x70, 0x80,
0x9C or 0xA7 into the voice table key 0x2070, 0x2080, 0x209C or 0x20A7 (S3's White Dragon, Edmund, Marky, Produn);
X014 `x014_model_of_unit` (0x06098AC8) draws the models 0x2070, 0x2080, 0x209C and 0x20A7 as the party models of characters
0x2F, 0x2A, 0x38 and 0x32 (0x2F4, 0x2A4, 0x384, 0x324). The list per scenario (banks.h `BANK_VOICE_CHR`):

| Scenario | Voice | Party model |
|---|---|---|
| S3, the Premium Disc | the four, as now | the four, as now |
| S2 | Produn (0xA7) | Produn |
| S1 | Spiriel (0x80; since 23 Nov 2026 also 0x54, her level-18 entry, battle 14) as character 0x35 (the voice id 0x10035: a key past 0xFFFF is a character's, and `x045_action` / `x045_special` take it as the row key 0x35, S3's tables have her clips) | none in X014 (her model, since 23 Nov 2026 S3's party model, is the bank's data: 16.4) |
| S1 and S2, the others of the four (Baby Dragon 0x70, Crewart Leader 0x9C) | none (-1) | none |

The Premium Disc's battle bank has no battle block yet (PD_STANDALONE.md phase 4), so it takes the S3 branch: the four.
Tested (`emu/bank_voices_test.py`, funcdiff's runner, off build against on): S3 and PD the four; S2 0xA7 only;
S1 0x80 as 0x10035; every other monster id returns its model, in all four. Not run on a captured S1 or S2 battle: the
models are checked only as the switch-on build of X014 (248 bytes, a slot of 200: it moves in a packed build).

**Boss voice keys against S1/S2 combat models** (the recheck the user asked for). S3's tables key 37 ids of 0x2000 + a
model directly (0x203F, 0x2055-0x20B8). The banks' monster-to-model pairs (X014 table, `_SB0000.BIN` and `_2B0000.BIN`)
send some S1/S2 monsters to S3 models that have such rows, so those monsters speak with S3's boss clips; the switch
leaves them alone (they were not on the user's list):
S1 monster 0x6D (model 0x6C: key 0x206C) and monster 0x82 (model 0x75: key 0x2075); S2 monster 0x73 (model 0x59:
0x2059), 0xB7 (model 0x99: 0x2099, Dessheren) and 0xB9 (model 0xB2: 0x20B2). Checked against the monster tables
(Work/data/S1, S2, S3 monsters.csv, 22 Nov): each is the same character as the S3 model it borrows (S1 0x6D Fiale and
0x82 Basanda; S2 0x73 Domaric, 0xB7 Dessheren, 0xB9 Rogan; S3's models 0x6C Fiale, 0x75 Basanda, 0x59 Domaric, 0x99
Dessheren, 0xB2 Rogan), so the clips are their own voices and stay, as the user's rule asks (voices tied to their
character, DECISIONS.md 22 Nov).

### 16.2 `PD_WATER_SHADOW`: difference 11

X005 `x005_vm_task` (0x0603E2C8) hides an object's shadow (+92 bit 6) on map terrain 1 and 14 (S3). With the switch,
terrain 9 (water) does too when `BANK_ACTIVE == BANK_PD` (the Premium Disc's own map, PD_MAP.MPD, is its bank's; S3
and the others are unchanged). The PD Standalone boots into bank 3, so it has the rule; the Definitive's PD campaign too.

### 16.3 `PD_MODEL_CASES`: difference 34

X014 `x014_model_step` (0x06094A10) and `x014_fall_start` (0x06097DBC): the Fortress Gate's cases (model 0x20B9: shadow flag
+0x103 cleared, no fall) apply only to S3's bank (`!OPT_SCENARIO_BANKS || BANK_ACTIVE == BANK_S3`), so the PD's slot
0xB9, Yasha, keeps a shadow and falls (the PD's own X014 dropped both cases; in S1 and S2 the id is another model too).
In the PD's bank the models 0x20A4 (Dark Kraken), 0x2049 and 0x204A (the Kraken Leg and Arm) get `+0x10D = 1` (raised by
size), as the PD's X014 does (read from the PD's `Work/PD/X014.BIN` at 0x06095544: three more compares beside S3's
0x2034, 0x2035, 0x2066 and classes 37 and 51). S2's Kraken keeps S3's behaviour. Jane's aura (0x2090 with flag 0x285
clear) is unchanged, S3's.

### 16.4 S1's and S2's characters on S3's party models (23 Nov 2026, round 22)

The user's answers (DECISIONS.md, "Campaigns, titles and films", round 22): S1's Spiriel "Use her S3 party model", and
the S1/S2 character models that differ from S3's: "use S3 models/sprites/animations". Done in the port's data, no C:
`port_scenes.py` `SOURCES[...]['party_models']` names the source's monsters that are S3 party characters with the
character, tier and slot of S3's sub-model to draw, and `party_model` makes that sub-model a model of the bank's own
(after the carried source files: model 0xD2 + carried + n, file `<prefix>M1<party id>.BIN`, from the player's S3 disc).

| Scenario | Monsters | S3 party model | File (S3) | Model, file | Clip ids |
|---|---|---|---|---|---|
| S1 | Spiriel 0x54 (battle 14), 0x80 (battle 27) | character 0x35, tier 1, slot 1 (halberd): 0x355 | X8PC53X.BIN entry 1, 157,696 bytes | 0xDA, `_SM1355.BIN` | 0x80 -> 0x70 (distance 0), 0xA0 -> 0x80 (distance 87) |
| S1 | Garosh 0x5A (battle 2) | character 0x24, tier 1, slot 0 (bow): 0x244 | X8PC36X.BIN entry 0, 153,600 bytes | 0xD9, `_SM1244.BIN` | none (S1's ids are S3's) |
| S2 | Spiriel 0x54, Garosh 0x5A (no S2 battle fields either) | the same | the same | the next own models | as S1's |

- **The clips.** `party_model` keeps each of the source model's actions on the clip it played: where S3's sub-model holds
  one of the source's clips under another id (the same start frame, frames and commands; S3's files kept S1's timeline),
  that definition takes the source's id and distance (four bytes of chunk 3's definitions; every other byte is S3's).
  Spiriel's halberd sub-model holds S1's Counter as its Special 1 (the same keys) and S1's Special 1 (the special her
  critical shows: Tornado / Death Drive) as its Special 3 (the same timing and hits, re-keyed motion): ENGINE_NOTES.md,
  "S1's Spiriel is in S3's halberd sub-models". So the user's recollection holds for the counter; her S1 special is there
  in its S3 form. Nothing of S1's is lost but that special's S1 motion (S3's version plays) and her S1 mesh and textures.
  S3's other clips stay under S3's ids (Magic, Item, Special 2: S1's Spiriel has no spell, item or second-place special,
  so S1 never asks for them).
- **Provisional (the user's to confirm):** tier 1 (the tier S3's party has them at when they join; tier 2 is entries 4 and
  3) and the weapon slot of their S1 weapon (halberd, bow); the renamed clips take S1's distances (placement as in S1).
- **Party characters** were S3's already: X014 draws a force unit by its unified id from S3's pack table (no bank replaces
  it), so S1's and S2's members whose own models differ (model_dupes: S1's Masqurin, Hayward, Noon, Penn, Ratchet, Frank;
  S2's Synbios, Masqurin, Penn, Syntesis, Hera ...) show S3's X8PCnnX sub-models, and their map sprites S3's CBPnn sets
  (X007's character table). Seen in a short run of battle 27 on the nightly's image: force units drawn with pack ids
  (Cybel 0x82, Dantares 0x10, Synbios 0x0).
- **Not changed:** the monsters' map sprites and HUD figures (Spiriel's and Garosh's battle sprites are S1's monster
  sprites from each battle's own sheet; S3's party sets are another format and frame layout), S1's field sprites of
  characters 0-20 (S1's X008 slot 10 parts, its scenes' frame numbers), the voices (16.1: S1's 0x80 and, since 23 Nov 2026,
  0x54 speak as character 0x35; `x045_bank_key` lets 0x54 through, S2's 0x54 gets none). S2's Produn (0xA7) stays the engine's swap (16.1).
- **Tests: run 23 Nov 2026, on a full from-disc S1 image with this port, deduped.** Battle 14 (S1's 0x54, model 0x20DA):
  attack 0x30 (scene 5), special 0x80 (scenes 45, 58), counter 0x70 (scene 60), no fault, VDP1 0 problems in 6 of her 7
  scenes (scene 18, a defence of 119 frames, ended before the +120 check). Battle 2: Garosh 0x20D9 plays 0x60, VDP1 0
  problems. S2 battle 201: every force unit on an S3 pack model, no fault. The deduped S1 and S2 images boot and win
  their first battle. Battle 27 (0x80) reached her in one scene only in 150,000 frames (coverage, not a fault; same
  model as battle 14). Logs: `Work/jobq/um_c14c.log`, `um_c27c.log`, `um_c02b.log`, `um_c201b.log`.
  The test: `emu/combat_models_test.py` (a battle row requested from a boot's base,
  SYNTHETIC: S1's roster, the force AI-led with 999 HP and attack 250, the watched monster's critical / counter bonuses
  stepped so its attack 0x30, special 0x80 and counter 0x70 each play; per scene the units, models, clips and a VDP1
  check). Queue: `um_inc_s1` / `um_inc_s2` (the nightly's 23 Nov build with this port, `Work/tmp/unitymodels/run_inc.py`),
  `um_dd_*` (--dedupe), `um_sb_*` (emu/standalone_battle.py), `um_cm27` (0x80, model 0x20DA), `um_cm14` (0x54),
  `um_cm02` (Garosh, 0x20D9), `um_cm201` (S2, --in-battle --party-packs); outputs `Work/tmp/unitymodels/test/`.

### 16.5 Exact duplicates kept once: `build_disc.py --dedupe` (23 Nov 2026, round 22)

The user's answer on the unified disc, "1 - agree" (exact duplicates kept once, no visible change). The all-in-one
Definitive has no recipe yet (tools/builder/recipes.py: s3-base, definitive-s3, definitive-s1, definitive-s2), so the step
is a pass of the disc writer every image can take:

- `tools/disc/build_disc.py BASE.cue OUT --dedupe` (or `build(..., dedupe_files=True)`): after the replacements and
  additions, every group of records whose files are the same byte for byte (base files included) points at one extent, the
  lowest (`dedupe()`); repack then fills the freed sectors from the end of the track, and a root directory that lay after
  every file (a built image's) is written after the files again, so the track is cut. Records keep their order: every
  file id stays. With no --replace / --add it dedupes an image as it stands (how the all-in-one's recipe can call it last).
- What was already kept once: an added file identical to one on the disc shares its sectors (`build()`, since the
  start), and the ports map a source file identical to an S3 file to S3's id (port_scenes.py's file map), so the
  Standalones already hold S1/S2 = S3 duplicates once. What --dedupe adds: the duplicates among the base's own files and
  any left by replacements.
- **Replacing a shared file** (the user's condition): `build()`'s replacements and `quick_patch.py` replace a file whose
  extent other records share for every record that points at it (their sizes rewritten too; the log names them). They
  are one file: a later change to one is a change to all (unity), and no record is left reading a part of a new file.
- **Tested on Definitive S1** (the nightly's image of 23 Nov 2026): 41 records in 11 groups re-pointed, 1,921 sectors
  (3.8 MB) freed: S3's ENEMYS.CHP = ENEMYS2.CHP, KAO094 = KAO155, KAO102 = KAO156, C_MELLO.TON = MELO.TON, 10 X2ST
  stages in two groups, 26 two-byte dummy X8PC files and 4 X8PC pairs (S3's own duplicates; the port had left none). With the repack Track 1 is 5,238
  sectors (10.2 MB) shorter: the S3 scene files whose places S1's files took were no record's either. Every one of the
  1,584 records reads the same bytes at the same place in the directory (`Work/tmp/unitymodels/cmp_images.py`). Booted 23 Nov
  2026: the deduped S1 and S2 Standalone images boot and win their first battle (16.4).

### 16.6 The data-only space passes (26 Nov 2026, rounds 35-36)

The user's answers: "Go with B" (the passes that need no engine change now, before the PD joins the all-in-one), "Stick
with A" (fixed build steps of the Definitive templates, no switch), "a - yes, provided this has 0 impact on gameplay
experience and isn't noticable by players", and on load times "any increase is bad". The plan was the unify review's
three passes (`Work/runs/agents/2026-11-25_unify_review.md` 2.1-2.2, about 55 MiB). Done: the sprite-sheet pass, 12.6 MiB.
Report: `Work/runs/agents/2026-11-26_space1.md`.

**What runs.** `tools/disc/space_share.py`, called by `banks_build.py image_all` after the directories are written (the
all-in-one only; the Standalones, Base and switch-off builds don't run it). It reads each bank's tables from the modules
its directory and swaps give (`_BANK0-2`: dir, swaps, map) and keeps each sprite sheet once inside its file:

| Table | Where | Files |
|---|---|---|
| party rows (60 x 28 B: {character, file, 3 tiers x {map set, HUD figure} as {u16 sector, u16 size / 16}}) | X007 0x0605C650 | CBPnn.CHP |
| field rows | X022 0x06075EE0 | CBFnn.CHP |
| leader rows (-1 ended) | X008 0x0605B0F4 | CBWnn.CHP |
| HUD figures (192 x {sector, size / 16}, file 0xC3) | X007 0x0605CCE0 | ENEMY.CHP; S1's `_S1ENEMY.CHP`, S2's `_2F0080.CHP` by the swaps |
| S1 X008 slot 10's field sprite parts (21 x {u32 file of S1's numbering, 3 tiers x 2 x {u32 offset, u32 size}}) | S1's X008 build 0x0605AC58 | S1's own CBF files `_SF0040`-`_SF0053`, `_SF0068` |

Each file is rebuilt with every range a table reads once (whole sectors compared, the slack of the last one included;
the first copy kept; ranges no table reads kept unless the same sectors are already in the file), the tables pointed at
the new places, the freed sectors removed by sliding everything after them down (the files' order kept: no distance
between two files grows). S3's ENEMY.CHP and S1's build of it (S3's file with S1's 24 sectors of own figures appended,
`battle_builds`) become one file both records name, in S3's place. A file is taken only when every record naming it has
an id the tables read it by. The step proves its result or stops: every table entry of every bank (3,474) reads the same
whole sectors before and after, every other record (3,760 of 4,163) reads the same file, the modules the same but for
their table entries, and a sample of moved sectors carries what a rebuild writes (header, EDC, ECC: a moved sector gets
its new address through the codes' linearity, 38 us a sector against 1.3 ms for a rebuild).

**Measured (the 25 Nov all-in-one, `Work/test_builds/2026-11-25b/Definitive_sync`):** 326,825 -> 320,358 sectors, 12.63 MiB:

| Part | Sectors | MiB |
|---|---|---|
| S3's ENEMY.CHP + S1's build of it, one file (6,117 -> 3,063) | 3,054 | 5.96 |
| 37 CBF files (tier sets repeated inside a file) | 1,535 | 3.00 |
| 36 CBP files | 1,456 | 2.84 |
| S1's 21 field-part files (the 28-byte tier-2 placeholders; 6 files' tiers 0 and 1) | 305 | 0.60 |
| S2's own figure file `_2F0080` (inside itself only) | 71 | 0.14 |
| CBW20 | 9 | 0.02 |

**Load times.** The CD log of the all-in-one's Synchronology run (954 seeks, `Work/tmp/loadtime/sync_all.jsonl`: S2's
opening and battle 201, S1's battles, the switches' scenes) replayed on the new layout (`Work/tmp/space1/scratch/seeksim.py`,
Beetle's seek model fitted to the log: 80 ms + 2.38 us a sector + 13.2 ms backwards): no seek slower (largest change
+0.0 ms), seek time 162.8 s -> 159.3 s; S1's monster turns 427 ms faster each (their figures now beside S3's). Two
choices came from the replay:
- **S2's own figure file is not merged** into S3's (4.0 MiB more): in S3's place each S2 monster turn (figure, then its
  model at 205k) seeks farther, +25 to +106 ms a turn.
- **Files inside another** (FACE64A in FACE64D, FACE64M in FACE64J, 5 KAO files: 0.99 MiB, records only) are left out:
  a KAO read became a backward seek (+13 ms). `space_share.py --near N` keeps the trial.

**Not taken (the review's other 42 MiB), each the user's to decide:**
- **The party packs' animation pool (19.3 MiB).** 1ST's loader keeps a file's read as a stream: `x014_preload` (0x06094854)
  seeks to the sub-model and sets the read length to the pack's stride, and while sectors are left a later read of that
  file takes the stream's next sectors whatever its offset (`s1st_load_cb` 0x06012238). X007 reads the acting unit's model
  ahead at its turn (`x007_ovl_73_0` 0x06059A48), so the CD buffer already holds the sub-model with every on-demand
  animation when the combat starts; `x014_anim_preload` (0x060953AC) reads the entries before the action's id only to move
  the stream on (its offset without the pack base never seeks), and `x014_anim_load` takes the id's chunk next. Retail S3,
  battle 301 (`Work/tmp/loadtime/p_s3ret_b301.jsonl`): X8PC07X.BIN's 91 sectors at the unit's turn, then the combat reads
  only the stage, the target's model and X045. Pooled, the animation is no longer in that stream: one more seek (80 ms or
  more) and its sectors on the black screen of each player combat whose animation is pooled. Keeping the first on-demand
  chunk in place (0x30 in 312 of 384 sub-models, 0x40 in 50, 0x50 in 22) saves 16.5 MiB with attack combats unchanged,
  magic, item, special and ranged combats one seek slower; the stride padding alone (6.4 MiB, no speed change) needs
  per-sub-model offsets in `x014_preload` and `x014_anim_load` (an engine change). Either way `x014_anim_preload` must drop
  the stream in C.
- **The S1 voice clips:** done in 16.7 (S1's VOICE.DAT trimmed to its nine clips, 4.27 MiB).
- **S1's field sprite parts against S3's sets.** 64 of their 126 sheets (2.0 MiB) are S3's CBF / CBP sheets byte for byte,
  20 differ (S1's look: the full field set, variant 1, tiers 0 and 1 of characters 1, 2, 4, 5, 6, 11, 12, 14, 15; both
  sets of character 7's tier 0), 42 are 28-byte placeholders. The identical ones would need the table's file to name S3's
  files (S1's numbering has no number for them) and would move S1's HQ-scene reads into S3's region; left as they are.
- **S1's and S2's own CB* sets and S1's CBE sets:** census done in 16.7. S2's town scenes read S2's own CBF/CBP sets through tables in their own data, so those 58 stay; 27 sets (3.9 MiB) have no reader and are cut.
- **S2's map sets** (`_2F0081`/`_2F0082`, 1.9 MiB the same sheets as S3's ENEMY.CHP): S2's scenes load them by id and the
  map-set table reads ENEMYS and ENEMYS2 by turns at one offset. Left as they are.

### 16.7 The second space step: S1's voice file and the sprite sets nothing reads (26 Nov 2026, space-2)

Two more fixed parts of `tools/disc/space_share.py`, run in the same step (the user's rules, DECISIONS.md rounds 35-36:
only where nothing changes for the player and no load gets longer). Both rewrite what is read through a table the build
can find, and each stops the build unless its census holds.

**S1's voice file** (`_SF0145.DAT`, S1's file 0x145, 2,340 sectors). The only reader is `s1_maro_h_06060638`'s copy in
five scene files (S1's X1MARO_H, X1HNKO00, X1LEMIN1, X1OHRA_J and X1PARIN; `_SS01CD`, `_SS01DC`, `_SS01E7`, `_SS01FB`,
`_SS01FD` on the disc): `bank_s1_voice_play(0x145, table[k])`, k = `s1st_rand_n(9)`, a table of nine sector numbers
(1403, 1414, 1431, 1450, 1459, 1476, 1493, 1512, 1533) that is the same in all five. X039's export 0 opens the file at that
sector. A clip is a header sector (u32 data length, one channel, 8 bits, 22,050 Hz: the rate is an 80-bit float, 0x400DAC44...;
26 Nov 2026, shared1: not 44.1 kHz), the data and one zero pad sector; the
nine sit one after the other in sectors 1403-1557. The step keeps those 155 sectors and writes each table entry again
(0, 11, 28, 47, 56, 73, 90, 109, 130): 2,340 -> 155 sectors, 4.27 MiB. A table entry is read as `Ref(form 'u32s')`, so
the same proof as the sprite tables applies: before and after, every entry reads the same whole sectors (header, data and
pad). In the emulator (26 Nov 2026, `emu/s1_voice_play.py`, SYNTHETIC entry into X1S_RM02's egg room, row 49 entry 4): X039
opens the trimmed file and plays a clip to its end on the all-in-one and on the S1 Standalone, the room's table reading the
original clips byte for byte. The census (`voice_census`, run on the old and on the new image):
- the sites are found by structure, so one finder reads both images: in each `_SS` file of S1's directory a `mov.w` literal
  0x0145, then the literals {`s1st_rand_n`, the table's address, the voice function, 0x060C0118} at +2, +6, +10, +14;
- each site's function has one literal, loaded by one `mov.l` whose `jsr` has `mov #-1,r4` in its delay slot: the table is
  only ever indexed by the random pick, k = 0..8;
- the voice function's address (and SF3X's thunk of it) is a literal in those five files only, once each, in all of Track 1
  (every directory, module and scene of S2, S3 and the PD); no `_SS` scene of S1 has a `mov.w` / `mov.l` literal 0x145
  but those five, and none calls X039's export 0 itself;
- the voice file's record is named once; no table but the 45 entries names it.
The S1 Standalone's image takes only this part (`banks_build.py image`, `only=('voice',)`): its directory is S3's with
S1's files in it, the finder works the same (id 1311 there).

**The sprite sets** (`unused_sets`). S1's and S2's own `.CHP` files (`_SF`/`_2F` names) are cut to their first sector (a
2,048-byte file; the records and ids stay, the freed sectors slide out) when all of this holds, per directory record and
for every file number a scene can pass that reaches it (a number the bank's map doesn't take loads the record of that
number):
1. no table entry of any bank reads it (`collect`: the X007/X022/X008 rows, the HUD figures, S1's X008 parts) and no other
   record names its extent (S1's CBP sets 85-103 are S2's byte for byte: one extent, read by S2);
2. no loader call in the bank's scene files has its number as a literal: `loader_sites` finds every `jsr` of the bank's
   `bank_s1_file_*` / `bank_s2_file_*` addresses (the layer's `banks_map.h`) and follows r4 back through `mov #imm`,
   `mov.w` / `mov.l` literals and register copies. S1: 206 calls, 14 whose number the code computes; S2: 213, 48. The
   numbers it resolves in the sprite ranges are 154 (ENDLOGO.SPR, X1DREAM), 156 and 118 (S1), 127 and 116 (S2): none a
   `.CHP`;
3. no sprite-set table in a scene's own data names it (`scene_rows`: five or more rows in a row of X022's 28-byte form
   {s16 character, u16 file, 3 x {map set, HUD figure}} or of X008 slot 10's 52-byte form). **S2's town scenes have
   such a table**: 27 scenes (`s2s_2balji_0605FA84` and its copies in X12BALJI and its kin) hold 20 or 38 rows naming
   S2's CBF20-39 and CBP01-39, and `lib_scnpipe_s2.c`'s loader calls `bank_s2_file_load_cb((int)psVar9[1], ...)` read
   them for any character whose sprite `x005_sprite_get_entry` doesn't hold. The review's "no table reads S2's sets" was
   wrong; those 58 files stay (pass 1 never touched them either: no X007/X022/X008 row reads them). S1's scenes have no such table (its field parts come from X008's 21 rows, which pass A reads);
4. it is not S1's CBE15.CHP (source file 0x37): port-3 builds Garosh's map set and HUD figure from it (`SPRITE_KEEP`).

The calls whose number the code computes were each read in the scene C (`decomp/s1/scenes`, `decomp/s2/scenes`): S1's are
X008's parts rows (`bank_s1_file_load_cb(*puVar5, ...)`, table-read by pass A) and S3-numbered chapter files
(`bank_s1_s3_file_load_*`); S2's are the scene tables of point 3 (`lib_scnpipe_s2.c` lines 101 and 143, `x1atbtl2.c`),
the map sets 0x81/0x82 and the S3-numbered chapter files. Every other loader call in the C has a constant number.
Result on the 25 Nov all-in-one: 27 sets, 3.9 MiB (S1: CBE00-CBE23 but CBE15, CBP00, CBP07 and CBW07; S2: CBW20). The
proof adds: each cut set's record is 2,048 bytes and equals the old file's first sector.

### 16.8 Disc layout: files where their reads happen (P13, 25 Nov 2026)

The playtest P13 ("some transitions seem to take a while"): `build_disc.build()` left every added file, and every
replaced file that outgrew its sectors, at the end of Track 1, while the modules and common data every scene change reads
stay at FAD 111k-165k. A scene start crossed the disc 4-8 times at 300-530 ms (S2 battle start 4.4 s of seeks against
2.2 s on the original disc; Work/runs/agents/2026-11-25_loadtime.md). `tools/disc/layout.py` orders the track again; a
build asks for it with `build(..., layout=True)` / `build_disc.py --layout` (the S1/S2 Standalones, the all-in-one and the
Base build, `decomp_image.py --layout`, all pass it). No file's bytes, no record's size and no file id changes (the
directory order stays; only extents move), so the same game results; a build that changes a file set (phase 2 adds files)
needs no new table.

- **Unit**: an extent (the sectors one or more records name; identical files kept once). Each gets a role from its names
  and its place on the base disc: `pre` (base files before 1ST.BIN: movies, logos, VOICE.DAT: first, base order), `core`
  (the base's modules X0xx, faces, KAO, sound data, BTLENKEI, FIELD.MPD ...) with the port's per-scenario modules
  (`_S1X017`, `_BANK*`, `_SPBK`, `_CAMPSEL`) put right after the base's module run, `core2` (CBW/CBF/CBP .CHP, ENEMY*.CHP,
  ITEM_CG.DAT: read with every scene and combat), `tail` (X8PC*, X2ST*, EFFECT.BIN, MGCIRCLE.BIN), `S3` (the base's own
  scene data: X1*, X5*, *.CHR, *.MPD), `S1` / `S2` (the port's scene data: `_S<type>nnnn` / `_2<type>nnnn`, `_S1ENEMY`, `_S1F64M`;
  by name inside a scenario, which is the retail disc's type blocks), `rest` (added movies, unknown names: last).
- **Order**: a build with no S1/S2 files (S3 Standalone, Base) keeps the base order exactly: a grown file (the translation's
  X5 files) stays in its place and the files behind it shift by the extra sectors, instead of going to the end. One
  scenario beside S3's (a Standalone: S3's scene data is dead weight, its places reused by the port): `pre, tail, core,
  scenes, core2, S3, rest` (`layout.ORDER_ONE`). The all-in-one (S3's data is live; 26 Nov 2026 p13d, which replaced the
  first all-in-one order below): `rest, pre, base, pcore:S2, pcore:banks, S1:F, S2:FKMSTC, pcore:S1, S1:KMSTC`
  (`ORDER_ALL`): the films first; then every base file in the base disc's order with nothing between them (`base`: the
  modules, S3's scene data, the sound, the maps, the CB*.CHP and the combat models), so no read of S3's game seeks farther
  than on the base disc; then, on the combat models' side (S2 and S1 read them in every combat), S2's own modules
  (`_S2Xnnn`), the banks (`_BANK*`, `_CAMPSEL`, `_SPBK`), S1's F files (read with S3's portraits in S1's dialogue), S2's
  files by type (F K M S T C, each by name), S1's own modules and S1's other files (K M S T C, then the rest by name).
  The first all-in-one order (`pre, S3, S2, S1, core2, core, tail, rest`, 26 Nov morning) put the ports' data between S3's
  scene files and its modules: S3's scenes on the all-in-one got slower (Gabriel's room 3.43 -> 4.92 s; the S3
  Standalone's read log mapped onto it: 40.1 -> 48.7 s of seeks). The orders were chosen on the loadtime read logs (the seek time of every logged read on each candidate
  order, Beetle's model: 80 ms + 2.3 us/sector; all 720 orders of the six blocks for the all-in-one, the S1/S2/S3
  Standalone and the all-in-one sync run): the S1 Standalone's log 156 s -> 71-76 s of seeks, S2 62 -> 43-55 s, the
  all-in-one's sync run 62 -> 39-41 s, S3 unchanged; orders within a few percent of the best were treated as equal.
- **Moving sectors without recomputing them**: a Mode 1 sector holds its address in the header, and its EDC (a CRC with no
  preset and no final XOR) and P/Q parities are linear in the bytes they cover, so a sector valid at address A is valid at
  B after XOR-ing a code that depends only on the header difference: `layout.shift_sector()` builds it from 24 basis
  codes (one per header bit), 9 us a sector (a Python `build_sector` is 760 us); the whole disc takes about 2 s. Tested
  against `build_sector` and on every sector of a built image sample (`tools/disc/test_layout.py`, `python -I
  tools/disc/test_layout.py`).
- **Limits**: the track is cut after the last file as before (the root directory stays in front of the files, or is
  written after them as `build()` always did; `write_dirs` is unchanged); a warning prints above 333,000 sectors (74-minute
  CD; 80 minutes 360,000); the GFS directory limits are the directory's, not the layout's. Deterministic: the order is a sort
  on (base place, name).
- **Measured on built images (26 Nov 2026, Beetle's seek model: 80 ms + 2.3 us/sector, so real drives, which seek far jumps
  slower, gain more).** From-disc builds with the step, the same scripted runs as the loadtime report, before = the
  25 Nov images without it. S2 Standalone (story run, 36,000 frames): seek time of the whole run 62.7 s -> 46.2 s; the S2
  battle start (map fade to first combat frame, scene 47 -> 7) 8.55 s -> 6.72 s (seeks 3.83 -> 2.02 s); two Saraband
  district changes 6.75 -> 6.23 s (48) and 5.93 -> 4.98 s (52), seeks 1.83 -> 1.03 and 1.14 -> 0.89 s; a combat's entry
  1.54 -> 1.56 s (frames, CD-bound by the three reads' sectors; seeks 716 -> 562 ms), its exit 1.78 -> 1.56 s (seeks 376 ->
  153 ms). The all-in-one (plain Definitive, a story run into its first chapter, 30,000 frames): seek time 30.1 s -> 23.8 s;
  the chapter's first scene start 9.10 -> 6.93 s, the next 11.40 -> 8.85 s, a field scene 4.72 -> 3.62 s; Gabriel's room
  (S3's scene 1, behind the title) is the one that gets slower, 3.43 -> 4.92 s (its modules now sit after S1's files).
  Track 1: S2 Standalone 260,123 sectors, all-in-one 326,788 (was 326,825; limit 333,000).
- **The all-in-one's order again (26 Nov 2026 p13d; Work/runs/agents/2026-11-26_p13d.md).** Requirement: no transition
  slower than before the layout step. Chosen with a seek simulator on the read logs (`Work/tmp/p13d/ev.py`: Beetle's
  formula from cdb.cpp, 80 ms + |d| x 26 (forward) or 28 (back) / 11,289.6 ms + 6.67 ms back or >= 150 forward, exact to
  0.1 ms on every logged seek; build_disc.lay_out's extents reproduced for all 2,357 extents of the built image): the
  all-in-one's story run (title, Gabriel's room, S1), its sync run (S1 and S2, 121k frames) and the S3 Standalone's run
  mapped onto it: 0 of the logged transitions slower than the 25 Nov images, where the first order had 31. Measured on the
  built all-in-one's content re-laid with this order (`Work/tmp/p13d/relayout.py`: the build's own plan, every file read
  back), the same story run as the report (fade to first drawn frame): title 15.77 -> 13.92 s, Gabriel's room 3.30 ->
  3.30 s (the same reads and 0.84 s of seeks; the first order 4.38 s), S1's first scene 9.03 -> 7.85 s, the next
  11.27 -> 10.08 s, 38 -> 39 0.90 s, 40 -> 40 4.35 -> 4.12 s; the run's seeks 30.1 -> 26.2 s (the first order 23.8 s:
  S1's and S2's scene starts keep part of its gain, about 1 s of the 2 s each, as the price of S3's). The analyze2 window
  (from the luminance plateau before the fade) reads Gabriel's room as 3.70 s against 3.43 s: the title stayed lit 19
  frames longer before the scripted press (the boot is 1.9 s faster); fade to picture is 198 frames in both. The 26
  1-sector placeholder models (X8PC59X, X8PC791 ... one shared extent) are at their first name's base place, as on the
  base disc; the 25 Nov image had them in a hole beside ITEM_CG.DAT (compact()).
- **The all-in-one's order, third version (29 Nov 2026, load2; `Work/runs/agents/2026-11-29_load2.md`).** The user's reports
  ("a lot of instances where the game takes longer to load, notably after winning S1B1"). Measured on the test build
  (2026-11-28c, S1 battle 1 from the 004 state, victory forced, SYNTHETIC; the loads after it are the game's): the black
  screen from the scene change to the first lit field frame lasts 7.4 s on the all-in-one against 5.6 s on the S1 Standalone
  and 5.3 s on the original disc, with the same 12 reads and 545 sectors; the whole difference is seek time (2.84 s against 1.30 s
  and 1.09 s: five reads of 390-480 ms between S1's modules and data at FAD 227k-255k and the base's sound, combat models and
  modules at 77k-127k). The relink changed no extent size (every X0nn module has the size it has on the 23 Nov images) and no
  read; the 23 Nov all-in-one, before the relink and the layout step, is slower (S1 start 12.3 s dark against 9.8 s). The step's
  third order, `ORDER_ALL = rest pre basem S1:F S2:FKMSTC S1:KMSTC` (`basem`: the base in its order with the port's
  per-scenario modules, banks and _CAMPSEL, 386 sectors, right after the base's module run, as in `ORDER_ONE`), plus
  `space_share.dirs_anchor`: the root and the banks' directories right behind them (old: at the track's end), so that a bank
  load and every scene change read modules and directories within 100 sectors of each other. p13d's simulator (`Work/tmp/p13d`, the
  logs of this report): the seek time of the b1 run 12.7 -> 9.9 s, the story opening 24.4 -> 20.6 s, the sync run 56.3 -> 50.1 s,
  the S3 Standalone's run 39.1 -> 39.2 s; the victory window 3.3 -> 2.7 s; measured in the emulator on the test build re-laid this way: the boot's seeks 5.26 -> 3.95 s, S1's first scene 11.1 -> 9.9 s dark;
  one window of 40 slower (+372 ms: a battle's second
  `_S1X019` read follows the map at 237k, the module now sits at 78k).
- **S2's battle scenes near the modules (2 Dec 2026, load-layout; `layout.ORDER_ALL_NEAR`, `layout.S2_NEAR`, `banks_build.s2_near_names`).** S2's scene files
  lay 120k sectors from the modules (the base block holds S3's data between them), so a battle start crossed 4 times at 360-390 ms (+0.9 s over the original disc).
  The files of the scene rows with a battle id (column 2 non-zero: 39 rows, script / text / map / sprite sheet by directory id, read from `_BANK2.BIN`'s rows
  at the offset in its header; 115 extents, 7,587 sectors) and S2's K file (1,088 sectors, read at every battle start) are moved, in type order K S T C M, to
  between the films and VOICEEG.DAT (tokens `pre1`, `S2near`, `pre2`): 13k sectors in front of the modules instead of 120k; the base block, its order
  and its distances do not change, only its place (8,675 sectors later). An extent the S1 directory or the root also names stays. Chosen with
  `Work/tmp/loadlay/run/lsim.py` (the seek model fitted on the logged seeks, the loadbase logs replayed on each candidate; it ignores the content of
  reads and so what a scene does between them): in front of 1ST.BIN S2's battle start -0.83 s, but S3's two VOICE.DAT reads in a combat +21 ms each; in front
  of VOICEEG.DAT -0.70 s, S3 unchanged (only the boot, +0.13 s of seeks: the opening's reads cross the block once). The same replay: S2 combat exit -0.26 s
  each, entry -0.1 s, battle end -0.4 s, field scene -0.06 s (the shared maps), S1 combat -0.08 s (S1's zone now lies nearer the base block's end).
  `BANKS_NEAR=0` or `--no-zones`: the 30 Nov order. No gain was found for the boot's root-directory reads (placing the root directory at LBA 20 as the
  original does: the three long seeks of the boot are PVD to directory to 1ST.BIN either way, 1ST.BIN lies at 76.8k).
- **Not done**: per-scene clusters inside a scenario (a scene's script, text, sprite sheet and map are in four type blocks;
  the scene-to-file mapping is in the bank plans, not in the build step), the re-reads of ITEM_CG.DAT and CBW00.CHP (OPEN_ISSUES
  O85), the second `_SxX017` read at a bank's first scene. (p13d) The directories after every file: the boot reads the
  root twice and a bank (re)load reads the root and the bank's directory (`bank_directory`), 0.3-0.8 s a seek each at the
  track's end; placed after the banks (`write_dirs` writing into a gap the layout leaves, `space_share.write` keeping
  segments with the directories in place order) the simulator gives the sync run 133.3 s instead of 139.0 s and the
  title 0.3 s less; not done (build_disc, write_dirs and the space pass change, every all-in-one image). Done 29 Nov (load2, above).

- **Per-scenario zones (30 Nov 2026; DECISIONS round 58 LD1, "load time savings are far more valuable than disc space"; `tools/disc/zones.py`,
  `zone_hot.py`, `zone_hot.json`; `Work/runs/agents/2026-11-30_zones_handover.md`).** The third order still leaves S1's and S2's data 100k+ sectors
  from the base's small shared files a scene reads (X012, X021, the songs, KAO faces, ITEM_CG, CBW/CBP/CBF), each 390-480 ms of seek against 80-100 ms
  beside. The all-in-one now lays out `ORDER_ALL_ZONES = rest pre basem2 S2:FKMSTC pcore:S1 S1:STFKMC` (third round, 30 Nov: S2 has NO zone, its zone cost 1.03 s of seeks in select -> scene 46 (4.30 s against 3.27 s): the directory in its zone, 134k sectors from the root directory and `_BANK2` the engine alternates with, cost three 400 ms crossings per scene change, and X008 (module, rewritten by the passes, not copyable) crossed twice more; S1's directory now lies in the base's run too, only its modules, copies and data are in the zone) (second run, 30 Nov: scripts and text S, T first in a zone, S2's were 27k sectors away) (`basemb`: the base in order with the
  banks right after its modules; each scenario's own modules in front of its data) and `space_share.write` builds each scenario's zone: its directory
  in front of its modules, then in front of its scene data copies (second extents, the same bytes) of the files `zone_hot.json` lists, and the
  scenario's directory records name the copies. The root directory (S3) names the originals, so S3 reads what it read. 1ST's file table and the banks'
  directory keys are untouched: the engine finds a file by id in the bank's directory, only the extent a scenario record names changes. Where it
  lives: `zones.pick` (names -> extents, minus modules whose table entries the passes rewrote, hosts of pass B, files with rewritten ranges; each
  at most 300 sectors; a listed name the directory lacks is skipped and logged), `zones.insert` (the positions), `space_share.write` (the records, the
  copies written from the final bytes or the original sectors with `moved_sector`, `dirs_anchor(ignore=)` leaves the scenarios' modules out of the
  module run), `space_share.collect(copies=True)` (the proof accepts two banks naming one file by two extents when the bytes are equal: the shared modules
  X007/X008/X022 resolve a sheet's file id through each bank's directory), `prove()` (every record of every directory, the copies too, reads the old
  bytes). Off with `--no-zones` / `BANKS_ZONES=0`. About 1,400 sectors for S1 and 1,200 for S2 (2.7 and 2.4 MiB). Measured in the study
  (Work/tmp/load1, simulator on the read logs, one prototype in the emulator): S1's first scene 9.9 -> 9.3 s dark, victory window seeks 2.7 -> 1.5 s,
  the sync run 50.1 -> 41.4 s of seeks, S3 untouched. The hot lists are file names from play logs (`zone_hot.py` regenerates them; how they go stale:
  its docstring). Tests: `python -I tools/disc/test_layout.py` (order, pick, insert, the checked-in lists).

### 16.9 The art pass: the monster/NPC art review applied (26 Nov 2026, art1)

The user's review (DECISIONS.md "the monster/NPC art review and widescreen" and the entries after it, c14c6c53) as a fixed
step of the all-in-one (`banks` and `image` with `BANKS_ALL`) and, from 27 Nov 2026 (DECISIONS round 43: "they should all
be drawing from the same pool of definitive models"), of the Definitive Standalones S1 / S2 (`banks` and `image` without
it): `tools/decomp/art_pass.py` holds the per-item lists (ids, slots, names; the bytes come from the player's discs),
`banks_build.py` applies them. Reports: `Work/runs/agents/2026-11-26_art1.md`, `2026-11-27_art3.md`.

- **What the all-in-one showed before.** The port (`port_scenes.py`, "S3's version": the same model number and name in S3)
  already draws S3's model for every S1/S2 monster whose model the review's S3 list names (Mercenary, Cerberus, Giga
  Breaker, Wolf Baron, Mega Loader, the mages, Thief, Queen Worm, Fiale, Blue Dragon, Hydra, Taros, Succubus, Sniper,
  Assassin, Wyvern, Harpy, Zephyrus as S3's X8PC895). It also drew S3's for the looks the user kept distinct.
- **Kept looks** (`OWN_MODELS`): S1's and S2's Braff (0x74), S2's Rainblood (0xAC-0xB1, cloaked) and Rogan (0xB2, 0xB9) are
  the bank's own models again: the battle block (banks.h BankBattle) pairs them with models after the port's own (S1 0xDB;
  S2 0xD9-0xE0), files `_SA0816.BIN`, `_2A0816.BIN`, `_2A0872-878.BIN` (the source disc's X8PC files) added after the port's
  files in the scenario's directory (S1 1,458 entries, S2 1,521 of 1,536). S1's Braff is S2's X8PC816.BIN: S1's own file is
  the same model (chunks 0-3 equal byte for byte) without the three on-demand animation chunks (S1 keeps those clips in
  X8AN files, not decoded); the two directories' copies are one extent (identical bytes, `--dedupe`).
- **Status portraits** (`F64M`): the bank's FACE64M.DAT build (`_S1F64M.DAT`, `_S2F64M.DAT`) takes S3's slots: S1 3, 6, 7,
  10, 18, 19 (Domaric, Arrawnt, Braff, Basanda, Masked Priest, Fiale), S2 24, 33 (Stella, the Rainblood King) and S3's slot
  54 into S2's 25 (Produn). The masked monks' 15-17 keep their own.
- **Dialogue faces** (`FACES`): the bank's face table (its X022 build) gives the face of key 0x0C3 (S1), 0x163 (Stella),
  0x176 (the Rainblood King) and 0x212 (S2) S3's entry of the same key (KAO143, KAO083, KAO092, KAO131: S3 root files, ids
  outside the reused places). The port's files those faces named (`_SF00F9.DAT`, `_2F00E0.DAT`, `_2F00E9.DAT`,
  `_2F0104.DAT`, 20 KB) are named by no face any more but stay: their source numbers still map there (no load census).
  Left out: key 0x13E (S1/S2: a masked monk, S3: Melinda) and S2's 0x0C5 (another man): the sheet drew one picture for every
  dialogue face (Work/runs/agents/2026-11-26_art1.md), and these are other characters.
- **Sprite entries** (`SPRITES`): S2's Hermit Crab (sprite index 0xAB) in S2's ENEMY.CHP, ENEMYS.CHP and ENEMYS2.CHP
  (`_2F0080-82.CHP`) takes S3's entry: the same size, one byte differs (+9, the shadow).
- **Names** (`NAMES`, message 0x648 + id where the bank has the old name): S3's text banks (the root's X5 files, as
  replacements) 0x0B White Knight -> Royal Guard, 0xCC Scissor Crab -> Brute; S1's banks 0x0B White Knight -> Royal Guard, 0x69
  White Knight -> White Lord (S3's and S2's translations already call 0x69 White Lord, S2's 0x0B and 0x83 Royal Guard). Each
  bank is encoded again (a new Huffman tree) and laid out tight (x5lib.compact). Shorter names can still give a few bytes
  more: S1's banks may then grow within the directory table's place, as Leaders Speak's (`item_text.place_limit`; on the
  26 Nov image S1's `_ST02B2.BIN` 37,592 -> 37,608 bytes after the item text step, the largest bank 0xB38C of 0xB400); S3's
  never longer (`text_room` counts the base disc's sizes before they are replaced). A Japanese bank keeps its names (reported).
- **The names against the user's terms** (round 43: "Royal Guard = Emperor Domaric's guard unit in S2 that never appears as
  an enemy, and White Lords are Spiriel's force unit that appears as an enemy in S1"; pictures in
  `Work/reports/art_names_2026-11-27/`): X8PC711 (plumed helmet, gold) is S2's 0x0B / 0x83 Royal Guard, side 6 allies in S2
  battles 22-26, the same file on S3 and the PD; S3's 0x0B has S2's 0x0B's stats and S2's Royal Guard map sprite (sprite
  0xD3, X1BTL63's set). X8PC805 (white armour, red sword) is S1's 0x69, Spiriel's troops (S1 battles 13 and 14), the same
  file on S2, S3 and the PD; the all-in-one already drew S1's 0x69 with S3's copy (the PD's White Lord was on it). S1's 0x0B
  is an unused placeholder (level 0, in no battle, a 6-byte X8PC711) with the plumed knight as its map sprite. S3's
  X8PC904 (0xCC) is S3's X8PC798 (0x62 Brute's) byte for byte. So the four renames stand; the PD keeps its 0x69 "White
  Knight" (in no PD battle).
- **The Standalones** (27 Nov 2026): the same lists on Definitive S1 and S2. The kept looks' files take the next ids of the
  scenario's root after the port's (the Bestiary's file still last): S1 1,589 entries of 1,621 (`_SA0816.BIN`), S2 1,519 of
  1,536 (from 0x0020B800; `_2A0816.BIN`, `_2A0872-878.BIN`). S1's names in its 80 banks after the item text and Leaders
  Speak steps (`image`), within the table's place (`item_text.place_limit`: 0xB400 there; only `_ST02B2.BIN` grows,
  +16 bytes; the largest stays `_ST02E1.BIN`, 0xB38C). S3's own banks keep their names on a Standalone (no S3 monster is
  shown there).
- **Not needed:** the Kraken Arm and Leg: S2's X8PC865 / X8PC866 are the PD's X8PC773 / X8PC774 byte for byte; the PD swapped
  the two names (S2's Arm is the PD's Leg, the same monster: FIX_KRAKEN_SLOW's S2 0xA5 and PD 0x49), so the review's
  name pairing compared Arm with Leg. S2's Scissor Crab (0x97) is drawn with S3's X8PC851, the same file as S2's.
- **Test:** `emu/art_pass_test.py` (battles requested from `own_start.py` fields, SYNTHETIC): the battle's text bank in
  work RAM-L and its names, each watched monster's combat model and the VDP1 commands' textures against the kept file's
  and S3's, S3's portraits and faces in work RAM, then in VDP1 VRAM with the command that draws them.

## 17. The all-in-one Definitive: S1, S2 and S3 on one disc (23 Nov 2026)

The builder's template `definitive` (recipe `definitive`, `tools/builder/recipes.py` `definitive_run`): one image on S3's
engine with S3's own game and S1's and S2's banks; S3's title opens the Campaign select (13.13), and Scenario 1, 2 or 3
starts that scenario's new game. The PD, the Synchronology flow, Challenge Battles and the Gaidens are not on it yet (the
list shows them grey). The layout keeps every directory the engine reads within GFS's table, and lets the Synchronology
switch banks later without another disc layout: all three banks are on the disc, and the campaign block is in the layer.

### 17.1 What one disc needs (measured 23 Nov 2026)

From the 23 Nov nightly's Standalone images (S1 and S2, the translation's discs) and the S3 disc, by content
(`Work/tmp/allinone/scratch/measure.py`):

| | Files | Sectors | MiB |
|---|---|---|---|
| S3's disc (its 1,184 files) | 1,184 | 215,389 | 420.7 |
| S1's own (not S3's bytes; S1's 32 ending clips left out: the Definitive's template excludes them) | 642 | 58,785 | 114.8 |
| S2's own | 693 | 59,949 | 117.1 |
| of these, the same in S1's and S2's | 67 | 3,208 | 6.3 (the relinked modules, EFFECT.BIN, SOUND.ENV, ITEM_CG.DAT ...) |
| **the all-in-one** (estimate; built: 326,701 sectors, 638.1 MiB, with `--dedupe`) | | **about 330,900** | **about 646** |

A 74-minute CD holds 333,000 sectors (650 MiB), an 80-minute one 360,000 (703 MiB: the template's limit). The PD's
content, later, needs the 80-minute disc.

Directory entries: one directory with everything would be about 2,400 entries (S3 1,184, S1 579, S2 638 and the
added files); GFS's table holds 1,621 from 0x0020B400, 1,536 from 0x0020B800 (BANK_DIR_HIGH, which S2's tight text bank
needs: 14). **A directory a bank** (section 4.1's design) fits:

| Directory | Entries | Holds |
|---|---|---|
| the root (bank 0) | 1,204 | '.', '..', S3's 1,184 files (ids 2-1185) with S3's own scene files, then 1186 `_BANKL`, 1187 `_BANK0`, 1188 `_BANK1`, 1189 `_BANK2`, 1190 `_CAMPSEL`, 1191 the directory `S1`, 1192 the directory `S2`, the padding records `_PADnn` (the S3 bank file's extent) to the fixed ids: the specials block 1200 (`SPBK_ID`), the films past the first 1202, 1203 (`FILM_ID`) |
| `S1` (bank 1) | 1,456 | S1's Standalone root as `plan()` lays it out: S3's records, S1's files in the places of S3's own-row scene, text **and sprite-sheet** files (`reuse_all`: 326 places; the Standalone takes scene and text places only), then S1's files from 1186 (the same NEW_FILES order, the specials block and films at their fixed ids) |
| `S2` (bank 2) | 1,512 | S2's Standalone root (scene, text and sprite-sheet places: 327) |

Every record of a file names one extent: S3's records in the subdirectories are the root's records, the layer and bank
files the root's, and identical files are kept once (`build_disc --dedupe`, 16.5).

### 17.2 What the layer and the engine do

- **The bank's directory.** Each bank file's head names its directory (`BankFile.dir`, unused until now): `_BANK1`'s is
  1191, `_BANK2`'s 1192, `_BANK0`'s 0 (the root). `bank_load_block` reads the bank file in the root, then
  `bank_directory(dir)`: GFS's directory change (1ST 0x06019914, `fs_dir_change`: the file opened by its id in the table,
  its records read into the same table, `fs_dir_table_read` 0x0601C7A8 refusing a record without the directory flag) and
  the table registered again (0x060199BC); back to the root through the subdirectory's '..' (id 1). With `BANK_ALL` the
  layer then closes every idle load slot of 1ST (0x060237E4, 8 x 12 bytes; `slots_forget(0, 0)`): a slot keeps its file
  open by id, and in the other directory the same id is another file. The swaps (13.2) are applied in the bank's own
  directory, as on its Standalone.
- **The choice.** The Campaign select's choice byte (`CAMPSEL_CHOICE` 0x060FC440, 0x10 + bank) reaches the layer through
  X002's new game (`x002_new_game` 0x0602BBB4, export 10, with `OPT_CAMPAIGN_SELECT`): Scenario 1 or 2 chosen, the new
  game's scene is `BANK_CHOICE_SCENE` + bank (0x1F1, 0x1F2: numbers past every scene table), else 0x2B as before. S3's
  bank file `_BANK0` holds a new-game portal for each (`banks_build.py all_s3_bank`: 0x1F1 -> bank 1 scene 38 entry 1,
  0x1F2 -> bank 2 scene 46 entry 1, `BANK_PORTAL_NEW_GAME`), which `bank_scene_request` takes before the row is read
  (the new game armed by export 10), so the bank's new game runs (`bank_new_game`: its X033 build, version word, gold,
  members) and its opening follows. Scenario 3 chosen: 0x2B, S3's opening, no portal.
  - *Why X002 and not the layer:* the layer's first version of this (a portal flag tested against the choice byte in
    `bank_scene_request`) made the layer 15,668 bytes, past its 15,600 (main's layer, unrelaxed, is 15,552). With the
    choice in X002 (20 bytes in its relinked region, which has 828 free) the all-in-one's layer is 15,560.
- **The save word.** With `OPT_SAVE_UNIFIED` (the Definitive's switches) each scenario's game keeps its word (S1 0xF310,
  S2 0xF321, S3 0xF331, `banks_build.new_game_values`) and `bank_after_load` reads a save into the bank its word names
  (0xF31x S1, 0xF32x S2, else S3). X032's file menu lists the files of the game state's word (SF3DEF<n>, SFORCE3<n>), so
  the Campaign select writes the chosen scenario's word into the game state (`campsel.c`, with `OPT_SAVE_UNIFIED`):
  Gabriel's Continue lists that scenario's files. *Provisional:* the save design's listing for the all-in-one is every
  scenario's files in one menu (`SAVE_FORMAT.md` 11.2), X032's work. Without `OPT_SAVE_UNIFIED` every game writes S3's
  word, and the layer reads such a save into the bank its scenario byte names (+0x101: S1 1, S2 2; `BANK_ALL &&
  !OPT_SAVE_UNIFIED`, 68 bytes the layer then lacks room for: the build stops at the layer step).
- **A save read into another bank switches at the next scene request.** `bank_after_load` (from X002's load, inside
  X032's file menu in Gabriel's room) sets the campaign's bank only; `bank_scene_request` then reads the bank's block,
  directory and swaps when the block is not the active bank's, between scenes, as a new game's portal does. Switched in
  the file menu (the first image), the directory changed under Gabriel's room, which still loads S3's files by S3's ids,
  and under its reads in flight: 1ST's "CD READ ERROR!" after Continue (S1 and S2 alike). The debug scene select's
  bank change (17.4) goes the same way.
- **The title return** (warp 0x309, a quit after a save) in bank 1 or 2: the user, 23 Nov 2026, "back to the title
  screen", each scenario with its own room flow: the bank file's portal 1 -> the bank's own X1DREAM 4.2 (its leaving
  lines and logo, as on its disc), which ends in its title (2.1) -> portal 2 -> bank 0 scene 0 entry 1, the Definitive's
  title (S2's scene 3 too). The same portal 2 takes the end of a scenario's ending (2.1) and a cancel in its file menu
  to the title. (Until 23 Nov: portal 1 -> bank 0 1.2, S3's Gabriel's room and its leaving lines, then S3's title.)
- **The new game in a bank's own room**: its Begin runs X002's new game with the list's choice (0x11 / 0x12), whose
  scene is then `BANK_CHOICE_SCENE` + bank (x002.c): each bank file holds that new-game portal itself (0x1F1 -> bank 1
  38.1, 0x1F2 -> bank 2 46.1, `BANK_PORTAL_NEW_GAME`), taken in the same bank, so `bank_new_game` runs with `other` 0:
  X002's new game already ran the bank's own X033 build (the swap). The S3 bank file keeps its 0x1F1 / 0x1F2 portals
  (a new game begun in S3's room with such a choice, which the list no longer leaves).
- **Nothing else changes:** the boot is S3's (X002's boot scene 0, the layer `BANK_BOOT` S3), the layer is loaded from
  1186 in the root at power-on, the specials block from 1200, the films from S3's places and 1202-1203 (X002's random
  pick: all three openings, the user's decision). Every switch-on module, S1's and S2's scene files and bank files are
  the Standalones' (the same steps, `--scenario S1` / `S2` with `BANKS_ALL=1`); one layer for the disc
  (`Work/banks/layer/ALL`: `BANK_ALL`, `BANK_FILE_S3/S1/S2` 1187-1189), whose map every build names (its campaign block
  is 8 bytes later than the S1 layer's: `BANK_ACTIVE` reads it).

### 17.3 How it is built

`banks_build.py` with `BANKS_ALL=1` (the recipe runs it): `copy`; `layer` (S1's, the map the stubs are checked against)
and `layer` with the option (the disc's); `new modules`, `new modules --opt`, `new S3`, `relink` (one engine, its flags
with `-DOPT_CAMPAIGN_SELECT=1 -DCAMPSEL_FILE=1190`: X002 and X1OPMOV test them); for S1 and for S2 `new <S> --opt` and
`banks` (each bank file's `dir` set, S1's `plan()` with `reuse_all`); `image` (`image_all`): each directory's files
gathered as a Standalone's `image` gathers them (the scene files linked, the port's, the bank step's, the project's added
lines, S2's tight text bank), the directory table's place from every text bank of the disc (S2's: `high1st`, 0x0020B800),
S3's scene files that test a switch rebuilt with them (X1OPMOV with the Campaign select, X1DREAM with `STRIP_DEBUG`;
the other S3 scene files are the option-off build, as on the Standalones), the Campaign select's overlay
(`campsel_build.py --open scenario1,scenario2,scenario3`), EFFECT.BIN and SOUND.ENV with the switches, then
`build_disc.build(..., dedupe_files=True)` with every file of the three directories added to the root under one name each
(a name two directories hold with other bytes gets `_DUPnnnn`), and `build_disc.write_dirs`: the root and the two
subdirectories written after the last file, each record re-pointed or renamed, CDDA2 re-pointed at the audio track,
the PVD's volume size, root record and path tables (the root and both subdirectories) written.
The builder's work folder made from the player's discs holds both scenarios' ports (`workdisc.prepare(..., 'ALL')`).

### 17.4 The debug scene select across the scenarios (the user, 23 Nov 2026)

The user: "I'm guessing the debug scene selection will need updating for all the areas across all scenarios." The
retail debug menu's Scn (X018 export 5, `x018_scenes` 0x06088FE0; `DEBUG_FUNCTIONS.md` #16) knew S3's rows only (0-0xA8,
names from messages 0x2B3 + n and the place 0x20A + n). With `BANK_ALL` (the all-in-one's engine flags) and the layer:
- a third row, the scenario (Scenario 3, 1, 2: banks 0, 1, 2; up and down go scene -> entry -> scenario), starting on the
  active bank (`BANK_ACTIVE`);
- the scene's range that bank's rows (169, 173, 206); S3's named as before, S1's and S2's "S1 row" / "S2 row" and the
  number (their own scene names are not in the text the engine has loaded);
- A or C into another bank: the game state's version word that bank's (0xF331, 0xF310, 0xF321) and the bank read in
  as a save of it would be (`bank_after_load(0, word)`: its block, directory and swaps, the campaign cleared to one
  scenario), then the warp as before (the field's exit word 999); X002's next scene request reloads the module set.
- Compiled only into the all-in-one with the layer, and out with `STRIP_DEBUG` (`DBG_BANKS`); with the switches off
  X018 is byte-identical (packed build, 23 Nov 2026). The test image is built with the Tweak Retail debug mode (the
  user: "all bugfixes, and all QoL switches active at default values, with Debug tweaks enabled"), so the debug code
  is in; debug mode itself is the retail one (pad 2 B + X + Z in Gabriel's room, then the options button in the field).

## 18. The Synchronology's phase 1: switches at scene and battle ends (23 Nov 2026, `BANK_SYNC`)

The user, 23 Nov 2026 (`DECISIONS.md`, "Synchronology"): phase 1 is the chronological order switching only at scene and
battle ends, each switch like a Continue of that scenario. The order, its evidence and the questions: `SYNC_BATTLES.md`
"Phase 1"; the table `data/sync/phase1_switches.json` (`tools/sync/switch_table.py`). This section is the layer's side.

### 18.1 What the layer does (`BANK_SYNC`, the all-in-one built with `BANKS_SYNC=1`)

The switch is the cut's transition of section 7 (`bank_transition`, `bank_enter`), which was there and unused (no bank
file had transitions). Phase 1 adds, compiled only with `BANK_SYNC` (banks.h; every other build's layer is as before):
- **The order.** `BankTransition`'s last byte (a pad, 0) is `after` (`BankSyncTransition`'s too, 22 Dec 2026): the switch that must have fired first (its `done`
  index + 1). The builder numbers the switches in the chronological order (`done` = their place, `after` = the one
  before), so of the 43 only the next is armed, whichever bank holds it and however often its move happened before (a
  town's exit taken on an earlier visit). 128 done bits, so a table of up to 128 switches.
- **Any move.** `to` 0xFFFF (`BANK_TR_ANY`): any move out of `from` (a scene whose scripted end the table names by its
  line, not its target: S2's volcano aftermath, 175).
- **A bank's first entry.** `bank` | `BANK_TR_NEW_GAME` (0x40): after `bank_enter` (story flags clear, the bank file's first
  game-state bytes, its force's own store live), `bank_new_game(0, 0, 2)` (`other` 2: keep; the campaign, the block and
  the bank as `bank_enter` left them): the bank's new game with the campaign kept. X033's export 0 from the bank's build
  runs (its swap; S3's own X033 by its root id) on start rows compacted in place to the characters in no force (S1's
  rows 0-20 at S1's first entry: Medion, 20, is in S2's force and keeps S2's record), and only those rows' records are
  cleared before it (main's playtest fix P4, `bank_new_game`'s `other`: X033's set-class, 0x060785CC, takes a record
  with HP as a promotion; a character in no force whose row this X033 has not keeps the record its own scenario's X033
  gave it). The game state's first 0x120 bytes, the force nibbles and 1ST's play time (0x060214CC) are put back after it
  (X033 writes the version word, gold, options, +0x100-+0x102, zeroes the play time and joins 7, 31, 32, 40 and 42 to
  force 3), as are the names (as before); then the bank's members join its force and its new game's gold is the
  store's. S3's first entry runs S3's X033 too: the cut's first new game (the portal into S2, `other` 1) clears every
  record before S2's X033, so the start records X002's new game in S3's room wrote are gone by then.
- **The start.** The Campaign select's Synchronology entry (campsel.h `CAMPSEL_ACT_SYNC` 0x30, open on this image) leaves
  into S3's Gabriel's room (main's flow of 23 Nov 2026, the choice byte kept); its new game (X002 export 10) goes to
  `BANK_CHOICE_SCENE` + 4 (0x1F4; x002.c: the choice `CAMPSEL_ACT_SYNC` with `BANK_SYNC`), which S3's bank file holds a
  portal for: bank 2 scene 46 entry 1, `BANK_PORTAL_NEW_GAME | BANK_PORTAL_CUT`. A portal's new game
  now takes its mode from the portal (cut or one scenario), not from the last game's campaign (with `BANK_SYNC`: a title
  return from the cut followed by Scenario 2's new game would have kept the cut's mode, and its switches).
- **Cost:** 292 bytes (the all-in-one's layer on main of 24 Nov, relaxed: 15,272 -> 15,564 of 15,600; 36 left; the
  keep path is a branch of `bank_new_game`, whose code without `BANK_SYNC` is main's instruction for instruction). The
  new game's keep path holds 318 bytes more on the stack (the game state and nibbles) beside the names' 900.
- **The directory change and half-read files** (`BANK_ALL`, every all-in-one; 24 Nov 2026, found by the scripted run):
  `bank_directory` closes every load slot after 1ST's queue is empty, a slot whose file is half read too (+4 sectors
  left: a field's part reads keep their file open), and zeroes its +4; with three such slots open the open of '..' at S2's
  exit 48 -> 49 failed and the bank files read by their root ids were S2's own, and a closed slot that kept +4 counted as
  busy for good (S1's battle B4 stalled for combat loads). `slots_forget` +12 bytes (main's layer 15,260 -> 15,272).

What a switch saves and restores is section 7.2's: each bank's story flags 0x400-0xFFF in its slot (the 35 shared flags
of the table keep their live value: every bank file lists them), its game-state bytes +0x100-+0x103, its resume point
(the replaced move's target and entry), and each force's gold and storage in its own store (the cut binds force f to
store f - 1). The force nibbles, records, system flags 0x000-0x3FF, won flags and rounds are one set for all banks.

### 18.2 The bank files

`banks_build.py` with `BANKS_ALL=1 BANKS_SYNC=1` (`SYNC`): `-DBANK_SYNC=1` in every stage's flags; `sync_blocks(bank)`
writes each bank's own switches (16 bytes each; 12 since 22 Dec 2026, below) and the shared list into its resident part; `all_s3_bank` gives `_BANK0`
S3's first-entry bytes (7, 3, 3, 0: Julian, scenario 3, force 3), its new game (43.4, gold 500, 0xF331, joins 7, 31, 32,
40, 42, S3's X033), its switches, the shared list and the portal 0x1F4; `all_campsel` opens the Synchronology entry.
Sizes (resident part, of the 6,144-byte buffer): S2's 5,584 + 19 switches (304) + the shared list (72); S1's 4,440 + 18
(288) + 72; S3's 268 (portals, 6 switches, the shared list) + its new game.

**12-byte switches (22 Dec 2026, wfi1).** The owner's new waterfall order (phases 1-3: the ends E1 and E2' and the
alternation's A2 out of S2, E1' and A1 out of S1) took S2's bank over its buffer: the image build stopped with "S2's new
game ends past the buffer (6160)". The bank's new game is read with the resident part (`bank_new_game` reads it from the
buffer: the builder places it right after the resident part, inside `BANK_BUFFER_BYTES`). Measured, the all-in-one with
the Synchronology and the owner's plan, the image builds' own lines ("S2 bank file: ... resident ..."; the phases' 12-byte rows
computed from the records, then confirmed by wfi1's image build):

| Bank | Block sizes (bytes) | Resident | New game ends | Spare |
|---|---|---|---|---|
| S2, main 1702e49f / eeaa160d | head 84, rows 3,296, map 1,128, swaps 56, fronts 444, npc 576, lead 20, act 4, portals 32, transitions 400 (25), shared 72 | 6,112 | 6,128 | 16 |
| S2, phase 1 (E1, E2') | transitions 432 (27) | 6,144 | 6,160 | -16 |
| S2, phases 1-3 (+A2), 16-byte records | transitions 448 (28) | 6,160 | 6,176 | -32 |
| S2, phases 1-3, 12-byte records | transitions 336 (28) | 6,048 | 6,064 | 80 |
| S1, main | head 84, rows 2,768, map 772, swaps 52, fronts 324, npc 416, lead 20, act 8, portals 24, transitions 368 (23), shared 72 | 4,908 | 4,924 | 1,220 |
| S1, phases 1-3, 12-byte records | transitions 300 (25: + E1', A1) | 4,840 | 4,856 | 1,288 |
| S3 (bank 0), phases 1-3, 12-byte records | portals, transitions 112 -> 84 (7), shared 72, then its new game | far under | | |

The new order needs every S2 record (the switches W2, W4, 29, the retry B10's defeat still takes, E1 and E2' (the two
orders of the first win) and A2), so the records were made denser instead: the Synchronology's table sets no flag
condition (`flag1`, always 0) and has one store action, MERGE_ALL on a move that keeps its scene and entry (SY4;
`store_b` always 0). `BankSyncTransition` (banks.h) is {from, to, scene, entry, bank, done, merge, after}: 12 bytes, `merge`
the merge's force. Only the layer built with `BANK_SYNC` reads it (`bank_transition`); every other layer's object is
byte-identical (no build without the Synchronology has transitions), and the Synchronology's layer is 108 bytes smaller
before relaxing (its `bank_scene_request`, where `bank_transition` is inlined: 0x3B4 -> 0x348). Since c0a7893a the same
layer also clears the waterfall's restart copy (split.h `SPLIT_RST`) in `bank_new_game_arm` and `bank_after_load`, which
X002 did until it had no room left: 20 bytes, under `#if BANK_SYNC` with no `OPT(SPLIT_BATTLE)` test, as the layer's flags
(`layer()`) don't carry `OPT_SPLIT_BATTLE` (every SYNC build has it). No RAM, no read and no
gameplay change. The fit check (`fitcheck.py`) did not build the bank files, so it passed this head (wfp1_fith) and the
image's bank step was the first to stop; since 22 Dec 2026 its 'on' run writes them after the relink (banks_build.py `banks`,
S1's or S2's, both for ALL) and lists each bank file's resident part and new game against the buffer, DOES NOT FIT past it.

### 18.3 Tests

- `emu/sync_switch_test.py LAYER_DIR STATE` (sh2emu, SYNTHETIC bank files and X033, on the 2026-11-23 nightly's S2
  real-play state `bank_battles/run_s2/battle_end.state`): the Synchronology's new game, then all 43 switches in order
  (a later switch's move tried first stays a move; each switch: bank, scene and entry, force, leader and scenario bytes,
  gold, depot, story flags, the shared flag 0x412 set in S1 kept everywhere; first entries: members, the forces' members
  kept, X033's rows for characters in no force on cleared records (the stand-in notes a row whose record has HP), every
  other record kept, the version word, options, play time and names kept; S3's X033 on S3's first entry), then Scenario
  2's own new game after the cut: one scenario, the cut's first switch a move. **322 checks PASS** (on main of 24 Nov).
- The image: `emu/sync_run.py` (`SYNC_BATTLES.md` "Phase 1").

## Window colours per scenario: `OPT_SCENARIO_COLOURS` (10 Dec 2026, pwc1; the owner's WC1 A, WC2 A; 11 Dec, pwc2: WC3 B, WC4 B)
  (12 Dec 2026, the layer's room) With the per-scenario window settings the all-in-one's layer was 15,864 bytes of its 15,600 and the Definitive's build stopped. S1's and S2's seven loading wrappers are one set there now (banks.c BANK_SETS_SHARED: the file id is mapped by the active bank's own map; a scene set's code runs only while its bank is active, and no other code calls them): 15,560 bytes, 40 free (20 with three start colours of one's own). Single-scenario builds and the PC keep the separate wrappers.

Each scenario keeps its own window settings for good (the game state's Window Colour +0xF5, 0-23, Brightness +0xF6 and Transparency +0xF9, WC4 B; the originals are colour 12 on every disc). The in-game row writes +0xF5 as ever, so it changes only the scenario in play; the builder's Colours rows set where each scenario's new game starts; in the Synchronology the colour follows the scenario at each bank switch.
- `BankCampaign.win[BANK_COUNT]` (banks.h, the last field, `BankWindow {colour, bright, trans}`; `BANK_COLOURS`: the Saturn with the switch, always on the PC): the INACTIVE banks' settings, the active bank's are the live bytes. `bank_enter` stores the three live bytes into `win[cur]` and loads the entering bank's (its `win[b]` when it has been entered; else `BANK_START_WIN(b, COLOUR / BRIGHT / TRANS)`), then sets `bank_colour_due`.
- `BANK_START_WIN(b, what)` = `OPT(CFG_START_WIN_<what>_S1 / _S2 / _S3)`, `what` COLOUR, BRIGHT or TRANS (12, 8, 8); the Premium Disc starts with the System's `OPT(CFG_START_WIN_<what>)` (12 Dec 2026: brightness and transparency a scenario too, the Premium Disc's own rows gone). X033 `x033_new_game` writes the active bank's three values to +0xF5, +0xF6, +0xF9; X002 `x002_carry_over` (an import) is as the original: the file's colour, brightness and transparency carry over (WC3 B; pwc1 had the new scenario's start colour win, reverted).
- The windows' palette is made again at the scene request after a switch or a new game (`bank_scene_request`: the chapter file's first 0x800 bytes to X032's own buffer 0x06097040, then X003 export 41 (0x060369EC), as X032 does after a file is read); the text graphics are loaded only at boot.
- Save: the campaign block grows by 12 (2,640 to 2,652; a 2,644 block of pwc1 was never released). A block of the size before is read (`su_camp` fills the missing bytes 0xFF) and `bank_after_load` gives every scenario the file's own settings (also for a file with no block).
- (WC4 B done: colour, brightness and transparency. Shadow +0xF8 and the other options are still shared.)
- **Gabriel's room is in the System settings (14 Dec 2026, P28, DECISIONS "the window colour in Gabriel's room").** No scenario
  is in play there: S3's X1DREAM (`x1dream.c`, the block at `menu:`, the local `pal`) writes the System window settings to +0xF5,
  +0xF6, +0xF9 (SF3GLOBAL's resident copy once the main menu's Options wrote or a boot read the file, else
  `CFG_START_WIN_COLOUR` / `_BRIGHT` / `_TRANS`) and makes the palette from them (the chapter file's first 0x800 bytes to the
  room's buffer 0x0606325C, X003 export 41) before the introduction fades in (the introduction jumps to `menu:` and back to
  `wake:`) and whenever the menu comes back (after a completed record's line 0x9CA, a cancelled list or name entry); the bytes
  are written again at every return, the palette only when it isn't the System one. Load makes it from the save (the closing
  lines in that scenario's colour); a new game keeps it through the room and, when the game stays in S3's bank (Scenario 3, no
  earlier game carried in), the palette of X033's start values is made at `leave:` after the fade to black (the other
  campaigns' at the bank switch). Before, the room kept the title's palette (S3's X1OPMOV runs X003 export 1 from the game
  state): X001's power-on new game's (S3's X033: Scenario 3's start colour), replaced by SF3GLOBAL's values only when that
  file exists (`ENGINE_NOTES.md` "The windows' palette at power-on and in Gabriel's room"). The S1, S2 and PD Standalones'
  own rooms (their X1DREAM drafts) are not changed.
