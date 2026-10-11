# Porting Scenario 1 and 2 content onto the Scenario 3 engine

Status 11 Oct 2026. First measurements; nothing ported yet.

## How far apart the engines are

From `tools/sh2/engine_diff.py` on the translated discs (`engine_s1_vs_s3*.txt/json`,
`engine_s2_vs_s3*`). Functions identical to S3's after filtering file and message renumbering:

| Module | S2 → S3 identical | S1 → S3 identical | Notes |
|---|---|---|---|
| 1ST.BIN | 397 / 404 | 289 / 389 | S1 has 73 functions S3 lacks, S3 92 S1 lacks |
| X002 game state | 50 / 76 | 46 / 75 | S1 loads at 0x06028800 (S2/S3 0x0602A000) |
| X003 | 62 / 67 | 42 / 67 | S1 0x06034B00, S2 0x06036000, S3 0x06036800 |
| X009 | 147 / 148 | 41 / 148 | |
| X012 scene/battle library | 140 / 180 | 90 / 179 | Most-called module from scene files |
| X013 battle results | 43 / 123 | 30 / 122 | |
| X014 combat | 167 / 318 | 92 / 292 | |
| X022 | 88 / 98 | 72 / 95 | |
| X039, X049, X004, X015 | all or nearly | X004 all, X039/X049 ~half | |

S2's engine is close to S3's. S1's (the US release, a month or more older) differs a lot in
battle, combat and the scene library. Several S1/S2 modules also load at different addresses.

## How scene files call the engine

Scene/battle files (`X1*.BIN`) are part data, part compiled code. Their references into engine
code, counted over all X1 files (coarse word scan):

| Target | S1 | S2 | S3 |
|---|---|---|---|
| Module jump-table entries (X012, X002, X005, X003, X006 …) | 14,925 | 19,761 | 22,605 |
| 1ST.BIN functions directly | 10,446 | 17,747 | 20,639 |
| Module internals (non-exported) | 2,724 | ~3,000 | 3,503 |

Jump-table slots, S1/S2 → S3 (does slot k point at the matching function in both?):

| Module | S2 | S1 |
|---|---|---|
| X002 | 64 of 71 | 64 of 71 |
| X003 | 43 of 43 | 41 of 42 |
| X005 | 29 of 35 | 32 of 35 |
| X006 | 17 of 31 | 13 of 28 |
| X012 | 61 of 63 | **5 of 63** (53 have an S3 match in another slot; 10 have none) |

## Approach

1. **Translation table per scenario:** every S1/S2 engine address that scene files use → the S3
   address of the matching function (or jump-table slot), from `moddiff.compare`. S2 maps almost
   one-to-one. S1's X012 needs the table rather than slot numbers.
2. **Retarget scene files mechanically:** rewrite each X1 file's engine references through the
   table, and re-point file ids and message ids to the merged disc's numbering.
3. **Shims for the gaps:** S1/S2 functions with no S3 counterpart (S1 X012: 10 exports) get small
   replacement functions in SF3X's code space, written once the functions are understood in
   Ghidra.
4. **Behaviour check:** a scene can call an S3 function that matches by shape but behaves
   differently (balance, rules). Each ported battle is played through and compared with the
   original.
5. **Data files:**
   - Dialogue (X5): S1's older layout is converted to S3's.
   - Maps (MPD) and sprites (CHR/CHP): checked for format differences.
   - Monsters, items and spells: merged into the S3 tables with new ids.

## Scene load table and reference tools

- **Scene load table (X002):** 16 bytes per scene: location id, X1 file id, CHP, X5 file id, music,
  MPD file id, unknown, CHR file id (all 16-bit). S3 at X002 offset 0x57D0, PD 0x58BC, S2 0x4BD8
  (V1.003: 0x4B94), S1 0x47A4 (original JP: 0x4798). S3 has 169 rows. Each ported scene becomes a
  new row pointing at new files (new ids at the end of the merged directory). The table is
  fixed-size inside X002, so it will move to the cartridge the way SF3X moved the item table.
  **X046 has an identical copy** (0x060479B0, 168 rows): update or redirect both.
- **SF3Tools (Synival), `Rika\SF3Tools_v2024-11-10`:** full C# source (`src/SF3Lib`) with table
  layouts and per-scenario offsets for X002 (items, spells, presets, load list, warps, weapon
  ranks, attack resist, stat boosts), X013, X019, X031/X033 and X1 (battle header, slots, AI,
  spawn zones, treasure, NPCs, enters, warps, custom movement, tile movement, arrows). Resources
  per scenario (`Resources/S1…PD`: characters, classes, items, monsters, specials, spells, file
  indexes, load list). This is the reference for every data table we merge.
