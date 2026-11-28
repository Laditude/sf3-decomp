# Battle map music (Revised Soundtrack)

`battle_music.csv` is the Revised Soundtrack item's data: the background song of every battle map, one row per **area**
(a battle with a second front has a row for each front; one phase that changes the song mid-battle has its own row; S2 B28's Mad Garvin phase is the only one in the 119 battles).
Decisions: `docs/DECISIONS.md` rounds 40, 42 and 43 (round 43: S2 B18's second floor 0x11, S3 B24 keeps 0x3F, S3 B28 keeps its three force songs, S2 B28 plays 0x09 inside the tank after Mad Garvin; M1: a battle's row is the battle map's own track; the combat scenes'
music is per character and not here). The study behind it: `Work/runs/agents/2026-11-27_soundtrack.md`. It holds song
ids, map file names and code addresses only, nothing from the discs.

## Columns

| Column | Meaning |
|---|---|
| scenario, battle, place, scene_row, scene_file | the battle (battle = its number in scene order; scene_row = the scenario's own scene table row) |
| area | the part of the battle this song belongs to |
| front | the front (game state +0x101) the area is shown on; empty for a one-area battle |
| map | the map file of that front |
| trigger | when the area's song plays |
| source | where the game sets it: `row` (scene row +8), `front` (the front table's music[front]), `code` (the battle file's own request) |
| original | the song the original plays there |
| revised | the song the item plays there (**edit this column**; ids in `docs/MUSIC_IDS.csv`) |
| status | `user` your value as given, or confirmed in round 43; `user-note` placed from your per-area note; `start-area` your one value placed on the area the battle starts in; `open` a value you are reconsidering (provisional, marked `!` on your review sheet); `kept-ask` left as the original until you decide (`!` on the review sheet); `kept` an area your sheet didn't cover, unchanged |
| code_sites | battle code that requests this area's song by its id (they must follow the area's revised song) |
| notes | questions, and the other songs the battle's own code plays (cutscenes, endings: not part of this table) |

## How the item applies it (built 28 Nov 2026, catalog `revised-soundtrack`, switch `REVISED_SOUNDTRACK`)

`tools/music/revised_soundtrack.py` reads this CSV when the item is on. Only rows whose `revised` differs from `original`
change anything, so the item with every row at its original builds the original bytes. Each target is checked first (the
table must hold the CSV's `original`, else the build stops) and an id outside 0x01-0x47 is refused.

1. `source = row`: the battle row's music halfword (+8). S1, S2 and the PD: the bank's rows (`bank['rows'][row]['music']`,
   `tools/decomp/banks_build.py` `banks` / `banks_pd`); S3: X002's scene table (0x0602F7D0), patched in the built X002.BIN
   (`banks_build.py` `banks`, which the all-in-one and the S1/S2 images use; `tools/builder/recipes.py` `s3_base_run` for
   the S3 builds, as a `--file X002.BIN=` replacement).
2. `source = front`: the front table entry's `music[front - 1]` (S1/S2/PD: `bank['fronts']`; S3: X002's table at 0x06030264).
   Every front of a battle in the CSV is written together (a 0 byte, which takes front 1's song, never drifts). The engine
   plays it at the battle's start (`x002_front_row` overwrites row +8) and at every front change (`x007_front_change` ->
   export 5, then X002 export 3), so no code changes are needed for these.
3. `code_sites`: the scene files' requests of an area's song by its literal id (S1 X1BTL128, S2 X1BTL226 and X1BTL228, S3
   X1BTL328 and X1BTL329) are `RS_PLAY(id)` (decomp/include/revised_soundtrack.h): the literal with the switch off, X002's
   export 3 (the current row's song, which export 5 set to the current front's) with it on. The one `source = code` row (S2
   X1BTL228, inside the tank after Mad Garvin arrives) is the valued switch `RS_GARVIN_SONG=N` (`catalog.soundtrack_switches`;
   no switch while it is the original's 0x09).
