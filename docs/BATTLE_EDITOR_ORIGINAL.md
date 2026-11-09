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

## Checked

S3 row 4 (X1BTL301, Hinsen harbour) on the player's own S3 image, Beetle: the Masked Monks swapped for the disc's
Masked Pegasus (all six with Pegasus HP), unit 0x80 facing east, force place 1 facing south, place 2 taken away, an
unused place given a cell: Julian on place 1 facing south, Gracia, Donhort and Kate on places 3, 4 and 5, Edmund on
the new place; the engine is the disc's own.

## What comes next

1. **New battles** in rows the game never reaches (no warp, no scene change, no new game asks for them; the debug
   menu's scene select does). S3: rows 165 (X1KANSHO), 166 (X1SAMPLE), 167 (X1SHOP_T), 168 (X1RYUTA), developer
   tools (ENGINE_NOTES "the gallery", X1RYUTA). Of the other 15 rows no warp reaches (2, 45, 77, 79, 134, 138, 142,
   143, 156, 159-164), most are story scenes entered by a scene change in code (the epilogue, the dreams): each to be
   checked before use. A new battle: a copy of a battle or a map into a free row (scene table columns: location, X1,
   battle id, X5, music, MPD, CHR), its own placement tables; the story leads in through a scene's warp section
   (an exit of a room, or an event's exit id) and the battle's exits 1 (victory), 2 (defeat) and 62 (retreat) lead
   back, a flag making it happen once. Files: S3 has 1,184 of the 1,300 directory entries the engine reads.
2. **The Premium Disc**: its engine is S3's with the changes in `ENGINE_S3_VS_PD.md`.
3. **S1 and S2**: their own disc readers (S1's 72-slot tables: `PORT_S1.md`; S2 has about 20 free directory entries,
   and files no row loads: X1SAR_S2, X1FIELD, X1YSKI00), then battle events for their engines (the port's address
   maps, the other way round, each call checked).
4. Battle events, AI regions, points and paths, win and lose rules, music and rewards on all four.
