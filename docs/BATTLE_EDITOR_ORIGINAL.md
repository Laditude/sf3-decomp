# The battle editor for the original discs

A version of the battle editor that works on the player's own discs as they are, for each disc's own engine: no
SF3Sync engine, banks or cartridge code. The editor for the merged SF3Sync project (the scene editor's battle scenes,
`SCENE_EDITOR.md`) is a separate, larger tool; this one edits the games as they shipped.

Open it with the scene editor's server (`tools/editor/server.py`) at **`/?orig=S3`** (`&row=N` opens a row). Code:
`tools/editor/original.py` (projects, edits, build), the scene editor's page in "original" mode (`editor.js`
`loadOrig` / `openOrig`).

## What it does (9 Nov 2026: S3)

- The picker lists the disc's battles (each row of its scene table with a battle id; 40 on S3). A battle opens like a
  game scene (its map, its units, the Battle tab, the outline of its own code) but editable.
- **Edits**, in the inspector and the Battle tab: a unit's monster (the disc's own monsters only: their sprites,
  models and records are on the disc), every slot of one monster at once, its cell (drag), facing, AI presets and
  extras (never moves, waits for a flag, attacks first, whoever hit it last), an ally (side 0), kept off the field;
  the force's places (move, face, take away, add up to 12); more monsters (+ Enemy, after the table's slots). The
  scene editor's schema (`scene.json` "battle": "enemies", "slots", "add"; `SCENE_EDITOR.md` "The Battle tab").
- **Save** keeps a battle's edits in the disc's project, `original/<DISC>/battles.json` ({"battles": {row: {"battle":
  ...}}}). An empty battle drops out of it.
- **Build disc** applies every battle of the project to its scene file and patches the files into a fresh copy of the
  player's image: `Work/original/<DISC>/<DISC> edited.cue`. A battle's tables have a fixed size (0x1022 bytes, 52
  slots), so a scene file keeps its size and is written in place (`tools/disc/quick_patch.py`).
- **Run in game** builds, then plays the battle on that image in the editor's Game tab: from a town state of the disc
  (S3: `Work/runs/scenes/sc56_end.state`) the row is asked for (game state +0x10, field state +4 = 999). The run's
  force box ("as the save") sets who is in the force. `/api/run/units` gives the units on the field while it runs.

Not yet on original discs: battle events (scripted lines, win and lose rules; they compile to code that calls the
disc's engine), reinforcements (they need an event to arrive), barrels (they need the battle's code), naming units
for the script.

## New battles (S3)

**New battle like this one...** (the Battle tab, on any of the disc's battles) makes a copy of the battle in a row the
game never reaches, with its own battle id; it opens like the others (the base's map and units, editable) and appears
under "New battles" in the picker. The project keeps it as `"new": {row: {"base", "battle_id", "from": {"scene",
"exit"}, "lost": {"scene", "entry"}, "keep": [hooks]}}`, its unit edits under `"battles"` as any battle's.

- **The way in**: a scene's exit (a door, or an exit an event asks for) leads into the battle while its won flag
  (0x380 + id, set by the engine on victory) is clear: a warp word (entry 1, as every story warp into a battle) put
  first among that exit's words, guarded by the flag, as the game guards its own (row 50's exit 2 into battle 5 under
  0x3D2). Once won, the exit goes where it always went.
- **Its exits**: won (1), the force goes on where that exit leads (a copy of each of its words, guards included);
  lost (2) and left (62: Egress, the Angel Wing), back to the scene it came from (the entry the next scene's way back
  uses) or a scene and entry chosen. A loss leaves the flag clear, so the way in leads into the battle again.
- **The base battle's story**: a battle file's header hooks 4-11 are its script (its start, each turn and action, the
  victory, defeat and retreat scenes: talk, cutscenes, story flags, people joining). A new battle runs with them off
  (pointed at an empty hook of the file) unless ticked in the dialog, which lists what each does (from the scene
  decomp's comments, `tools/editor/orig_hooks.py` -> `orig_hooks_S3.json`). Setup, deployment (26, 27), AI (19, 20,
  33, 34) and round (31) hooks stay. With them off the battle is won when every monster is down and lost when the
  leader falls (the engine's own rules, X007); a base whose turns move units between fronts (X1BTL303's ruins
  entrances: hook 8) needs that hook kept.
- **The files**: the free row's own file (a developer room's) is replaced by the copy; the row's scene table entry
  (X002) gets the base's columns with that file and the new id. The scene led in from gets one more warp word: its
  warp table can't grow in place (data follows it, and the scene's variables follow the file), so it moves to the top
  of the scene window (0x06068000, where X011/X021 load), at least 0x200 bytes above the highest address the file's
  data points at, and the file grows to reach it (a scene with no such room is refused: lead in from another). Grown
  files mean a rebuilt image (`tools/disc/build_disc.py`: Track 1 and Track 2 files). A state saved on the player's
  disc holds what the game read before: GFS's directory (where each file is), X002 (read once at boot, with the scene
  table) and the scene it stands in. Run in game points the directory at the rebuilt image
  (`emu/state_patch.gfs_dir_writes`) and writes the new rows over the table (`original.table_rows`); a way in from
  the state's own scene works once that scene has been left and entered again. A game started on the image (a new
  game, or a save loaded) reads them all from the disc.

### How many (per disc, without engine work)

The scene table can't grow, so new battles and new scenes share the rows the game never reaches; battle ids are the
other limit. Rows no warp leads to were listed from each disc's own tables (S1's warps are one table in X002; S2, S3
and the PD keep theirs in each scene file); of those, only developer rooms are counted as free.

| Disc | Scene rows | Free rows (new battles + new scenes) | Battle ids for new battles | Directory entries left |
|---|---|---|---|---|
| S3 | 169 | **4**: 165 X1KANSHO, 166 X1SAMPLE, 167 X1SHOP_T, 168 X1RYUTA. 15 more rows no warp reaches (2, 45, 77, 79, 134, 138, 142, 143, 156, 159-164) are mostly story scenes a scene change in code enters: each to check before use | **8** (0x22-0x28, 0x50); 5 more (0x78, 0x7C-0x7F) for copies of the bonus battles (rows 33-42) | 114 of 1,300 (a new battle replaces its row's file: none used) |
| PD | 30 | **1**: 29 X1SHOP_T (28 X1SAMPLE is the illustration gallery's) | 117 of its own (PD saves carry nothing into S1-S3); the ids above 109 follow the bonus-battle rule there too (to check on its engine) | 480 |
| S1 | 173 | **6**: 1 X1SHOP_T, 168-172 X1SAMPLE (row 0 X1SAMPLE left alone) | the same 8 (+5) as S3: S2 imports S1's won flags and S3 S2's, so one id serves one new battle across the three | 106 |
| S2 | 206 | **11**: 1 X1SHOP_T, 195 X1TMAP01, 196 X1TEST01, 197 X1TM_OC, 198 X1AMIDA, 199 X1T_KABE, 201 X1LVD_A, 202 X1LVD_B, 203 X1SAMPLE, 204 X1HOR, 205 X1SAMPLE (200 X1T_MIZU is reached from row 188) | the same shared 8 (+5) | 20 |

The PD, S1 and S2 numbers come from their discs' tables; the editor builds for S3 only so far, and each disc's rows
are to be checked in its own game before use. A battle id's won flag also stays set through S3's New Game+ (it clears
only S3's own 0x3D1-0x3F7), so a new battle won once doesn't come back there.

## Checked

S3 row 4 (X1BTL301, Hinsen harbour) on the player's own S3 image, Beetle: the Masked Monks swapped for the disc's
Masked Pegasus (all six with Pegasus HP), unit 0x80 facing east, force place 1 facing south, place 2 taken away, an
unused place given a cell: Julian on place 1 facing south, Gracia, Donhort and Kate on places 3, 4 and 5, Edmund on
the new place; the engine is the disc's own.

## What comes next

1. **More free rows on S3**: the 15 rows no warp reaches besides the developer rooms (see the table above), each
   checked in the game for a scene change in code that enters it. New scenes (rooms, towns, cutscenes) for the
   original discs would take the same rows.
2. **The Premium Disc**: its engine is S3's with the changes in `ENGINE_S3_VS_PD.md`.
3. **S1 and S2**: their own disc readers (S1's 72-slot tables: `PORT_S1.md`; S2 has about 20 free directory entries,
   and files no row loads: X1SAR_S2, X1FIELD, X1YSKI00), then battle events for their engines (the port's address
   maps, the other way round, each call checked).
4. Battle events, AI regions, points and paths, win and lose rules, music and rewards on all four.
