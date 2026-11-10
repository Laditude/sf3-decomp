# The battle editor for the original discs

A version of the battle editor that works on the player's own discs as they are, for each disc's own engine: no
SF3Sync engine, banks or cartridge code. The editor for the merged SF3Sync project (the scene editor's battle scenes,
`SCENE_EDITOR.md`) is a separate, larger tool; this one edits the games as they shipped.

Open it with the scene editor's server (`tools/editor/server.py`) at **`/?orig=S3`**, **`/?orig=S2`**,
**`/?orig=S1`** or **`/?orig=PD`** (`&row=N` opens a row). Code:
`tools/editor/original.py` (projects, edits, build), the scene editor's page in "original" mode (`editor.js`
`loadOrig` / `openOrig`).

## What it does (10 Nov 2026: S3, S2, S1 and the Premium Disc)

- The picker lists the disc's battles (each row of its scene table with a battle id; 39 on S3, 39 on S2, 36 on S1,
  10 on the PD) with their place names. A battle opens like a game scene (its map from the editor's bank of that
  scenario, the Battle tab, the outline of its own code) but editable; its placement tables and battle id are read
  from the disc's own file (`/api/orig/<disc>/battleinfo`: the banks hold the SF3Sync port's files, and S2's port
  changed some: X1BTL230's six rows, which the disc plays from one file whose code swaps the monsters, and 213, 227).
- **S1**'s battle files have their own layout (loaded at 0x0605F000, P at header +0x18, 72-slot tables with the
  regions, points and paths 0x410 later: `original.LAYOUTS`); its battles are edited in place, AI orders through an
  S3-shaped view of the table (no S1 battle uses more than 47 slots). S1 takes no new battles (below). The AI's words
  read S1's orders as S1's X012 does: every target 1-49 is the unit's focus (the hero it picks each turn; S1
  0x060705D4), and leashes 3 and 4 (within one or two moves of the target) are S1's (BATTLE_TABLES.md "AI orders").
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
- **Run in game** builds, then plays the battle on that image in the editor's Game tab. S3: from a town state
  (`Work/runs/scenes/sc56_end.state`) the row is asked for (game state +0x10, field state +4 = 999); the run's force
  box ("as the save") sets who is in the force. The PD has no town and its menus take no such request: from battle
  prep with a party picked and "Are you prepared to go forth into the temple?" open (`Work/runs/scenes/pd_ready.state`,
  made from a viewer state of the player's PD: the party screen picks with C, cancel asks), YES is pressed and the
  scene number X1BTLPRE's own code sets for the first battle (row 4; it doesn't use its warps) is changed to the
  row's the frame it is set (`original.enter_pd`). `/api/run/units` gives the units on the field while it runs.
- The engine's data is found from the game state (the word at 0x0602A054): S3's is 0x06030C50, the PD's X002 has
  it and everything after it 0x920 lower (0x06030330): the flags at +0x350, the characters' records at +0x2F90, the
  monsters' at -0x51B0 + 0xB0 id. The scene table's pointer: S3 0x06030260, PD 0x0602FA9C.

Battle events (scripted lines, win and lose rules, reinforcements that arrive by an event) are a new battle's own
story on S3, the PD and S2 (below), and the game's own battles there take events of their own beside their story:
**Add battle events** on the Battle tab makes the Script tab theirs (the game's hooks still run first; **The game's
story** shows its outline). Any battle of any of the four discs takes **light, weather and units with stats of their
own** (below). Not yet on original discs: events on S1, barrels (they need the battle's code).

**The left panel in a battle** is the unit palette: the monsters the battle may use (the disc's own, a bank's) as a
table, sprite first, with level, HP, MP, attack, defence and agility, or (resist) their seven resistances; a column
sorts it, a row's tooltip has the name, spells, items, movement and weaknesses, and a row dragged onto the map adds
that monster on the cell it is dropped on (as + Enemy, then the inspector has it). "cast" shows the characters again
(a script's lines), "units" goes back. The Battle tab's list has a short AI column (attacks, holds, near x,y, guards a
unit, patrols, chases; chips for a region trigger, never moves, waits for a flag, picks a target, revenge), the whole
of it in the cell's tooltip.

## Light, weather, a unit's stats (all four discs, 10 Nov 2026)

- **A unit's own stats**: the monster inspector's "own stats" row (level, HP, MP, attack, defence, agility, move,
  luck; empty: the monster's, shown greyed) gives one unit numbers of its own, so units of the same monster can
  differ. They are what the unit shows on Normal: the build stores how far each is from the monster's own row (X019)
  and adds that to base and current alike, so worn items and the harder difficulties (X012 0x06074EC0 raises attack
  and defence) work on them as on any monster. The Battle tab's list shows them in gold. `"stats"` on a "slots" or
  "add" entry: {level 1-99, hp 1-999, mp 0-250, attack, defence, agility, luck 0-250, move 0-15}.
- **Light**: "light" on the Battle tab: as the map, dusk, night, dawn, overcast or custom: the colour the screen
  fades in to (1ST's fade base, the colour X022 72 sets; added to everything on the field, the map, the units and the
  window frames, not their text: red, green, blue -255..255), the map light's brightness (its 32-colour table scaled,
  percent) and tint (added to its colours, -31..31: the map only) and where it comes from (the X006 light's two
  angles, degrees). `"light": {"preset", "screen": [r, g, b], "level", "tint": [r, g, b], "angles": [x, y]}`.
- **Weather**: rain, a storm (heavier rain, now and then a lightning flash) or snow, drawn in front of the map and its
  units and behind the windows. `"weather": "rain" | "storm" | "snow"`.

All three are code the build compiles into the battle's scene file (`scenes/sdk/battle_extras.c` with the disc's
addresses, `build_scenes.EXTRAS_AT`; `original.battle_extras`), placed as a new battle's events are (the top of the
scene window, at least 0x200 bytes above the battle's data), beside the battle's own hooks, which it calls first:
- header slot 0 (the scene set up: when the battle starts and again after each combat scene, as X007 0x060568B0
  sets the field up again): the map light (its table and angles are the map's again by then, so nothing adds up), the
  fade base (the fade-in that follows goes to it) and a frame job (1ST's jobs are cleared before each combat scene
  and each scene change: slot 0 adds it again);
- the frame job: the weather (each drop or flake an SGL sprite command at the screen's near depth + 0x40000; X003's
  windows are at + 0x20000) and the tint kept: a cutscene sets the fade base back to black (X022 export 1) and a
  battle's first fade-in doesn't go through the base, so whenever no cutscene runs (flag 0x116), no fade runs and the
  screen shows another colour (not black or white: faded out), it sets the base and fades to it over 30 frames;
- slot 27 (after deployment; S1's 26) and slots 6 and 8 (before each unit's turn, after its action): a unit's own
  stats, once a record: the mark 0xA5 at record +0x0E (padding after the name, which X012 clears when it makes a
  monster's record) says it is done and stays with the record in a battle save; reinforcements are done when they
  arrive;
- slots 9, 10, 11 (victory, defeat, retreat): the fade base back to black and the job no longer keeps it (else the
  next scene would fade in to the tint).
S1's battle headers have no warp slot: its slot k is S3's k + 1 from 2 on (`build_scenes.HEADER_SLOT`), and its
scenes load at 0x0605F000. The addresses each disc uses (X006's light table and angles and its tint export, 25 on
S3 and the PD, 22 on S2, 21 on S1; 1ST's fade, jobs and SGL's sprite put; the near depth) were found by their code
on each disc (`EXTRAS_AT`).

Checked (10 Nov 2026, Beetle on the player's images): `tools/editor/orig_extras_test.py`, each disc's first battle
with night (screen (-40, -40, 24), map light 85 %, tint (0, 0, 2), angles 40 and 120 degrees), weather and one unit
of a monster placed twice given its own numbers; the force on the AI (999 HP: the test's own) until a combat scene:
- S3 row 4 (X1BTL301, rain): unit 0x80 (Masked Monk) with HP 126, level 25, attack 56 shown (base 51 + its item's
  5), agility 20, move 7; its twin 0x81 as the monster (42, 15, 41); the tint shown once the intro was over; after
  the first combat scene the light table as before it (nothing added twice), the job back, the tint kept; after the
  won battle the fade base black and the job gone.
- The PD row 4 (X1BTLP01, snow): the unit's numbers, the twin's, the tint, the job, the light; no combat scene came
  while the force was on the AI there, so the PD's return from one wasn't seen (its X007 is S3's).
- S2 row 7 (X1BTL201, storm) and S1 row 6 (X1BTL101, snow): the same as on S3 (the unit's numbers and its twin's,
  the tint, the job, the light, all of it again after a combat scene with nothing added twice, the tint off after
  the battle). S2's engine sets the plain colour outright at each turn's start and the keeper puts the tint back
  in 2 frames.

Battle scripts on the PD and S2: a new battle (PD row 29 a copy of row 4, S2 row 1 a copy of row 7) whose `on battle
start` says a line and sets a flag and whose `when Foe falls` wins it: the line said, the flag set, unit 0x80 alone
brought down won the battle (its won flag set, the force on where the way in's exit goes: PD 5.1, S2 48.14).

## New battles (S3)

**New battle like this one...** (the Battle tab, on any of the disc's battles) makes a copy of the battle in a row the
game never reaches, with its own battle id; it opens like the others (the base's map and units, editable) and appears
under "New battles" in the picker. The project keeps it as `"new": {row: {"base", "battle_id", "from": {"scene",
"exit"}, "lost": {"scene", "entry"}, "keep": [hooks], "after": flag, "name"}}`, its unit edits under `"battles"` as
any battle's.

- **The way in**: a scene's exit (a door, or an exit an event asks for) leads into the battle while its won flag
  (0x380 + id, set by the engine on victory) is clear: a warp word (entry 1, as every story warp into a battle)
  guarded by the flag, as the game guards its own (row 50's exit 2 into battle 5 under 0x3D2). It goes before the
  exit's first unguarded word, so the story's own turns on that exit (a pending event or battle, guarded words) still
  come first. Once won, the exit goes where it always went. The dialog offers the scene and exit that lead into the
  base battle first.
- **Not before a story flag** ("after"): one more word first, the exit's usual way guarded by that flag, so until the
  flag is set the exit leads where it always did (an exit with no unguarded word can't take it).
- **Its exits**: won (1), the force goes on where that exit leads (a copy of each of its words, guards included;
  when they all have guards, a last one back to the way in's scene); lost (2) and left (62: Egress, the Angel Wing),
  back to the scene it came from (the entry the next scene's way back uses) or a scene and entry chosen. A loss
  leaves the flag clear, so the way in leads into the battle again.
- **The base battle's story**: a battle file's header hooks 4-11 are its script (its start, each turn and action, the
  victory, defeat and retreat scenes: talk, cutscenes, story flags, people joining). A new battle runs with them off
  (pointed at an empty hook of the file) unless ticked in the dialog, which lists what each does (from the scene
  decomp's comments, `tools/editor/orig_hooks.py` -> `orig_hooks_S3.json`). Setup, deployment (26, 27), AI (19, 20,
  33, 34) and round (31) hooks stay. With them off the battle is won when every monster that counts is down and lost
  when the leader falls (the engine's own rules, X007 0x0605A1D0: a monster counts with HP, a side other than 0, 3,
  6-9 and a front 1-127, wherever it stands).
- **Fronts**: twelve S3 battles have more than one table (front). In most, hooks 6 and 8 move the force between
  fronts (ruins entrances, gates) along with their talk and recruit questions; X1BTL328's three tables are the three
  scenarios' forces. A monster on another front counts for victory out of reach, so with hooks 6 and 8 both off a
  copy plays the force's own front only (S3's force is group 3, S2's 2, the PD's 1: game state +0x102; its table,
  else the first): the other fronts' monsters are kept off the field as reserves no event calls in, and inert (slot
  +48 flag 0x40: X007 leaves them out of the victory count and the turn order) in case a kept hook brings one in by
  its number, and the row's multi-front mode (column +12, modes 1-3) is 0. Copies of the bonus
  battles (ids above 109) keep their fronts: X012 uses only the active group's table there.
- **Place name**: a save made during a battle lists the scene's place name (string 0x20A + row, X032 0x0608B948); the
  free rows' own are "Polygon Character Test" and the like. The build sets it in every dialogue bank (71, re-encoded
  by `x5lib.encode`, byte for byte as the disc's when nothing changes) to the base battle's or the name given.
- **The files**: the free row's own file (a developer room's) is replaced by the copy; the row's scene table entry
  (X002) gets the base's columns with that file and the new id. The scene led in from gets one more warp word: its
  warp table can't grow in place (data follows it, and the scene's variables follow the file), so it moves to the top
  of the scene window (0x06068000, where X011/X021 load), at least 0x200 bytes above the highest address the file's
  data points at, and the file grows to reach it. `tools/editor/orig_tails.py` checked every S3 scene for it
  (`orig_scenes_S3.json`: the room above its data, and a canary over the window's top 0x400 bytes while the scene
  plays); the dialog marks each scene, and one whose data reaches there or that wrote over the canary can't be a way
  in. Grown
  files mean a rebuilt image (`tools/disc/build_disc.py`: Track 1 and Track 2 files). A state saved on the player's
  disc holds what the game read before: GFS's directory (where each file is), X002 (read once at boot, with the scene
  table) and the scene it stands in. Run in game points the directory at the rebuilt image
  (`emu/state_patch.gfs_dir_writes`) and writes the new rows over the table (`original.table_rows`); a way in from
  the state's own scene works once that scene has been left and entered again. A game started on the image (a new
  game, or a save loaded) reads them all from the disc.

### A new battle's own story (S3, the PD, S2)

A new battle's Script tab holds its own script (saved with it: `original/<DISC>/battles.json` "battles" {row:
{"battle", "script"}}), the scene editor's battle events (`SCENE_EDITOR.md` "Battle events"): `cast Boss = unit
0x80` (the slot inspector's "Name it in the script"), `on battle start:`, `after each action:`, `when Boss falls:`,
`on victory:`, `on defeat:`, lines with the speaker's portrait, `[the battle is won]` / `[the battle is lost]` (win
and lose rules), `[Boss arrives]` for a unit ticked "a reinforcement" (it waits off the field until then), flags,
items, the camera. The build compiles it as the SF3Sync build compiles a mixed bank's battle
(`build_scenes.battle_code`: header slots 6, 8, 9, 10 call the battle's own hook, then the events; once-events on
flags 0x360-0x37E, which no game battle uses and the engine clears when a battle loads) at the top of the scene
window, below a warp table moved there and at least 0x200 bytes above the battle's data; its lines go after the base
battle's dialogue bank's own strings (no id of the game's moves). The code reaches the engine through its modules'
export slots only (`scenes/sdk/sf3.h`), as on the original disc; what needs SF3Sync's cartridge (a complete save, a
character leaving the force, the roster's characters past 59, items past 0xFF) is refused (`original.battle_events`).
The PD's modules are S3's with the same export slots (their code alike), its 1ST's functions and variables the SDK
names directly 0x2C / 0x30 lower (`sf3.h` `SF3_PD`). S2's modules load elsewhere (X003 0x06036000, X005 0x0603C100,
X007 0x06054800) and its X022 has 92 export slots, S3's renumbered: the SDK reads the port's address table the other
way (`tools/port/xlate.py`, `Work/port/xlate_S2_S3.json`: every slot it calls has S2's counterpart with the same
code; `sf3.h` `SF3_S2`). S2 has no counterpart of S3's actor tints (X022 46-48), camera rig and object moves (61-69)
or X002 73 (the depot): a script that needs one is refused by name (`original.compile_error`).

Checked in Beetle on the player's S3 image (a copy of X1BTL301 in row 165): `on battle start` said its line before
the first turn with the monster's portrait; with Monk (unit 0x80) alone brought down and five monsters standing,
`when Monk falls` said his line and `[the battle is won]` won the battle (won flag 0x3A2 set), `on victory` said
the leader's line, and the force went on indoors. A reinforcement: the copy's last monster (0x85) ticked "a
reinforcement" waited off the field (its front byte +0x98 0x83: the top bit keeps a unit out, and out of the
victory count) until `when Monk falls: [Late arrives]` put it on front 3; left standing, Monk's fall never came and
it stayed out.

### How many (per disc, without engine work)

The scene table can't grow, so new battles and new scenes share the rows the game never reaches; battle ids are the
other limit. Rows no warp leads to were listed from each disc's own tables (S1's warps are one table in X002; S2, S3
and the PD keep theirs in each scene file); of those, only developer rooms are counted as free.

| Disc | Scene rows | Free rows (new battles + new scenes) | Battle ids for new battles | Directory entries left |
|---|---|---|---|---|
| S3 | 169 | **4**: 165 X1KANSHO, 166 X1SAMPLE, 167 X1SHOP_T, 168 X1RYUTA. 15 more rows no warp reaches (2, 45, 77, 79, 134, 138, 142, 143, 156, 159-164) are mostly story scenes a scene change in code enters: each to check before use | **8** (0x22-0x28, 0x50); 5 more (0x78, 0x7C-0x7F) for copies of the bonus battles (rows 33-42) | 114 of 1,300 (a new battle replaces its row's file: none used) |
| PD | 30 | **1**: 29 X1SHOP_T (28 X1SAMPLE is the illustration gallery's) | **6** (0x22, 0x26-0x28, 0x50, 0x78: none of S1-S3's, as the PD reads an S3 record); its X012 has no bonus-battle rule, so any of them serves any base | 480 |
| S1 | 173 | **none without engine work**: S1 keeps every scene's exits in one table in X002 (0x0602DBB8, 790 words, one literal points at it, other data follows it), so a new battle's exits and a way in have nowhere to go; its developer rows (1 X1SHOP_T, 168-172 X1SAMPLE) stay unused. Its own battles can be edited | - | 106 |
| S2 | 206 | **9**: 1 X1SHOP_T, 195 X1TMAP01, 196 X1TEST01, 197 X1TM_OC, 198 X1AMIDA, 199 X1T_KABE, 201 X1LVD_A, 202 X1LVD_B, 204 X1HOR (203 and 205 share X1SAMPLE with row 0, so a new battle can't take its file; 200 X1T_MIZU is reached from row 188) | **13** (0x22-0x28, 0x50, 0x78, 0x7C-0x7F: none of S1-S3's battles; S2's X012 has no bonus-battle rule, so any serves any base), the same ids S1 and S3 draw on | 20 |

The PD, S1 and S2 numbers come from their discs' tables; the editor builds new battles on S3, the PD and S2, and each
disc's rows are to be checked in its own game before use. A battle id's won flag also stays set through S3's New Game+ (it clears
only S3's own 0x3D1-0x3F7), so a new battle won once doesn't come back there.

## Checked

**New battles, every S3 battle as a base** (`tools/editor/orig_test.py`, 9 Nov 2026, Beetle on the player's S3 image
rebuilt each time): the 39 battles copied four at a time into rows 165-168 (led in from Foothill Village's door, row
56 exit 4), each played from the town state as Run in game plays it, the force under the AI. Each copy deployed with
its own id (0x22-0x25; the bonus battles 0x78, 0x7C-0x7E), no monster that counts for victory off the field or off the
force's front, and a forced win (every counting monster down, reinforcements as they came) led to Foothill Indoors
(row 57 entry 1) with the won flag set; losses (the leader down) on X1BTL303, 306, 310, 319, 323, 324, 328, 330 and
337 went back to the village (row 56 entry 5). What the run found and the editor now does: X1BTL328's tables are the
three forces (the copy keeps table 3, S3's own); X1BTL324 and X1BTL327 use multi-front mode 4 for their own units'
sprite sheets (a copy with mode 0 drew nothing: mode 4 is kept) and put party members on the enemy side until their
victory hook (always kept; after a copy's win no character is left on another side). The first image was also
booted cold: the scene table X002 reads at boot has the new rows and GFS's directory has every moved file where the
image has it, as Run in game writes them into a state.

**The Premium Disc** (`orig_test.py --disc PD`, `orig_tails.py --disc PD`): its ten battles copied one at a time into
row 29, led in from Special Battle 1's victory (row 4 exit 1), each entered from battle prep as Run in game enters it:
every copy deployed (ids 0x22, 0x78), nothing out of reach, a forced win went on to Special Battle 2 (row 5 entry 1)
with the won flag set, losses (copies of battles 1, 5 and 8) went where battle 1's defeat goes (battle prep, row 23
entry 4); cold boot as on S3. What it found: the PD's X012 has no bonus-battle rule (no compare with 109), so a copy
of Special Battle 5 (three tables) kept its fronts 2 and 3 out of reach until the front rule applied to it as to S3's
battles (`BONUS_ABOVE`). Ways in: 24 of its 30 scenes kept the canary; X1MOVSEL (row 25, the movie select) uses the
top of its memory and is refused; rows 0, 2, 15, 23 and 27 (the opening, a second X1DREAM row, the settings, battle
prep itself and the mode menu) did not load from the prep state and stay unchecked.

**Scenario 2** (`orig_test.py --disc S2`, 10 Nov 2026, the player's GS-9188 V2.000 image): Run in game's state is a
new game's (Saraband Docks, row 47, after its first battle, made on that image: the T24 states on file are an older
core's and don't load). Its 39 battles copied nine at a time into its free rows, led in from the docks' exit 2:
every copy deployed, a forced win went on to the West District (row 48 entry 14) with the won flag set, losses
(copies of 201, 227, 230, 222) went back to the docks (row 47 entry 2); cold boot as on S3. What it found: S2's
guests (0x5B slots) keep their slot's side after a battle, as the game leaves them (the next deployment sets it);
X1BTL222's kept hooks brought front-4 monsters onto front 4 by their numbers though kept off (and, with those
slots taken out, a stale record under the same number), so a dropped front's monsters are now also inert (slot flag
0x40), keeping their numbers (S3's 303, 310, 328 and the PD's Special Battle 5 run again with it). Ways in (`orig_tails.py --disc S2`): 200 of its 206 scenes kept the canary; X1B_ROYA and X1FED68
(rows 118, 184) are refused (their data points within 0x300 bytes of the window's top); the opening movie's two rows
didn't load from the docks state and X1OP201 and X1BTL43 moved on by themselves within a few hundred frames: those
stay usable, marked as checked briefly.

**Scenario 1** (the player's MK-81383 V1.001 image): Run in game's state is a new game's opening (row 39, made on
that image), the scene word changed as the opening leaves for row 40 by itself (`enter_switch`). X1BTL101 (battle
1) edited: its first monster moved a cell and turned east with orders to hold, the next swapped for monster 0x10;
in Beetle after the battle's intro unit 0x80 stood on the new cell facing east and unit 0x81 was monster 0x10. Every
S1 battle reads in its own layout and comes back byte for byte from an empty edit.

**Ways in** (`tools/editor/orig_tails.py` -> `orig_scenes_S3.json`): every S3 row asked for from the town state on
the player's disc, the top 0x400 bytes of the scene window filled with a pattern once the scene ran, then 1,200 frames
played. 161 kept it with room to spare and can lead into a new battle; refused: X1OPMOV (row 0, the opening, uses
that memory at once), X1BTL310, X1BTL312 and X1BTL328 (their variables reach it: rows 13, 15, 31), and X1Z_AS,
X1DLMANT and X1LEMON (rows 75, 102, 150: their data points within 0x300 bytes of the top). X1FNK6_J (row 111) did not
load from that state: it stays usable, marked unchecked. The "not before a flag" word was checked in the same way on
Foothill Village's door: with the flag clear the door led indoors, set it led into the battle (after a trip indoors
and back through the indoors' own door; a scene asked for by writing the scene number straight after a warp can leave
the field not taking exits, a test artifact). The place name: all 71 dialogue banks carried it.

S3 row 4 (X1BTL301, Hinsen harbour) on the player's own S3 image, Beetle: the Masked Monks swapped for the disc's
Masked Pegasus (all six with Pegasus HP), unit 0x80 facing east, force place 1 facing south, place 2 taken away, an
unused place given a cell: Julian on place 1 facing south, Gracia, Donhort and Kate on places 3, 4 and 5, Edmund on
the new place; the engine is the disc's own.

## What comes next

1. **Events on S1** (its X022 would need the same reading of the port's address table as S2's: `xlate_S1_S3.json`).
2. **The Premium Disc's hook descriptions**: its scene C is still Ghidra's drafts, so the dialog lists the PD battles'
   story hooks as "not described yet" (`orig_hooks.py` once `decomp/pd/scenes` is read and named). The PD's battles
   are also shown from the editor's PD bank, which needs the port's files (`Work/port/PDbank`); reading the disc's own
   map would drop that.
3. **S2's missing calls**: actor tints and the camera rig have no S2 export; S2's own camera code could stand in.
4. **More free rows on S3**: the 15 rows no warp reaches besides the developer rooms (see the table above), each
   checked in a playthrough for a scene change in code that enters it. New scenes (rooms, towns, cutscenes) for the
   original discs would take the same rows.
5. AI regions, points and paths, music and rewards on all four.
6. Real hardware and other emulators: the rebuilt images are checked in Beetle only.
