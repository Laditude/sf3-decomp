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
- **Edits**, in the inspector and the Battle tab: a unit's monster (the disc's own monsters, which the battle's sprite
  sheet holds; on S3 and the PD up to 8 kinds more, their sprite sets loaded beside the sheet: "What fits" below),
  every slot of one monster at once, its cell (drag), facing, AI presets and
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

S1, S2 and S3 have their own battles edited, nothing added to the story; the Premium Disc also takes **new battles**
(below). The game's own battles on S3, S2 and the PD take **battle events** of their own beside their story (scripted
lines, win and lose rules, reinforcements that arrive by an event): **Add battle events** on the Battle tab makes the
Script tab theirs (the game's hooks still run first; **The game's story** shows its outline). Any battle of any of
the four discs takes **light, weather and units with stats of their own** (below). Not yet on original discs: events
on S1, barrels (they need the battle's code).

**The left panel in a battle** is the unit palette: the monsters the battle may use (the disc's own, a bank's) as a
table, sprite first, with level, HP, MP, attack, defence and agility, or (resist) their seven resistances; a column
sorts it, a row's tooltip has the name, spells, items, movement and weaknesses, and a row dragged onto the map adds
that monster on the cell it is dropped on (as + Enemy, then the inspector has it). "cast" shows the characters again
(a script's lines), "units" goes back. The Battle tab's list has a short AI column (attacks, holds, near x,y, guards a
unit, patrols, chases; chips for a region trigger, never moves, waits for a flag, picks a target, revenge), the whole
of it in the cell's tooltip.

## What fits (10 Nov 2026)

So that no one builds a battle that can't be played, the Battle tab's **what fits** box checks the battle as it is
being edited (`original.fit`, `/api/orig/<disc>/fit/<key>` with the page's unsaved battle and script) and the palette
and the inspector show what a monster costs:

- **The map and the sprite sheet** come with the scene table row (columns mpd and chr): a battle's units can be moved,
  swapped, added and given orders, the map stays (unless it is painted: the row then gets its own copy, "Painting a
  battle's map"). A battle draws its units from its row's sheet (at 0x00210000; sprite
  id 0xC8 + the monster's sprite index, X005 export 39's alias pairs, S3 0x06041824, the PD 0x06041834; S2's and S1's
  from the monster catalogue). The party's sets are loaded downward from 0x00290000 (X007 0x06054A30), so the sheet
  and the party share 512 KB, and S3's largest battle sheet (XBTL92.CHR, 0x4BE44 bytes) plays with any party of
  twelve beside it. A row in mode 4 (column +12) also loads the sets its file's header slot 42 lists (bit 12 marks a
  monster) from ENEMYS.CHP below the party's, as the bonus battles, X1BTL324 and X1BTL327 do. So on **S3 and the
  PD** (S3's X007) a battle may field monsters its sheet lacks: up to 8 kinds (X007 keeps 16 such sets at 0x0605D930,
  8 of them for the group's ally counters, X002 export 79), their sets beside the sheet within that largest sheet's
  size. The build sets the row's mode to 4 and gives the file a slot 42 that lists them after its own
  (`original.sprite_plan`, `build_scenes.battle_code`); a game battle's file shared by several rows has all of them set
  to 4. A battle that switches fronts (modes 1-3) can't load more. **S2** (its battle files have no slot 42) and **S1**
  (no ENEMYS.CHP) field the monsters on the sheet only. The palette marks each monster: ● on the sheet, +K its set's
  size loaded beside it, ✕ (greyed, last, not draggable) not possible here; the inspector's monster lists say the same.
  The base battle's own monsters are always fine (map objects such as barrels and gates, another front's sheet).
- **The engine's counts**: 60 monster units (records 0x80-0xBB; a monster kept off the field keeps its number, so it
  counts; the build refuses a 61st), 52 slots a table, the force fields 12.
- **The scene's memory**: a scene file and its variables sit in the scene window (0x0605E000-0x06068000, 40 KB);
  what a battle adds (a longer warp table, its code: a script, stats, light, weather, the sprite list) goes above its
  data. A game battle shows the room left for its code, a new battle on the PD its row's (below).
- **On the PD, battle ids and free rows left** for new battles.

The PD's **New battle** dialog says the same before anything is made: the map and sheet the copy keeps, the monsters
it can field, how many battles like it the row holds (with every unit changed, 1-3 KB each; fewer with code), the ids
left, and the room in each place it can go (the free row, or beside the battles already there).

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

## Battle events (S3, S2, the PD)

A battle's Script tab holds events of its own, saved with it (`original/<DISC>/battles.json` "battles" {key:
{"battle", "script"}}): on a game battle **Add battle events** makes the tab theirs (the game's hooks still run
first; **The game's story** shows its outline); a new battle on the PD has its own story there. They are the scene
editor's battle events (`SCENE_EDITOR.md` "Battle events"): `cast Boss = unit 0x80` (the slot inspector's "Name it in
the script"), `on battle start:`, `after each action:`, `when Boss falls:`, `on victory:`, `on defeat:`, lines with the
speaker's portrait, `[the battle is won]` / `[the battle is lost]` (win and lose rules), `[Boss arrives]` for a unit
ticked "a reinforcement" (it waits off the field until then), flags, items, the camera. The build compiles them as the
SF3Sync build compiles a mixed bank's battle (`build_scenes.battle_code`: header slots 6, 8, 9, 10 call the battle's
own hook, then the events; once-events on flags 0x360-0x37E, which no game battle uses and the engine clears when a
battle loads) at the top of the scene window, at least 0x200 bytes above the battle's data; its lines go after the
dialogue bank's own strings (no id of the game's moves). The code reaches the engine through its modules' export
slots only (`scenes/sdk/sf3.h`), as on the original disc; what needs SF3Sync's cartridge (a complete save, a character
leaving the force, the roster's characters past 59, items past 0xFF) is refused (`original.battle_events`).

The PD's modules are S3's with the same export slots (their code alike), its 1ST's functions and variables the SDK
names directly 0x2C / 0x30 lower (`sf3.h` `SF3_PD`). S2's modules load elsewhere (X003 0x06036000, X005 0x0603C100,
X007 0x06054800) and its X022 has 92 export slots, S3's renumbered: the SDK reads the port's address table the other
way (`tools/port/xlate.py`, `Work/port/xlate_S2_S3.json`: every slot it calls has S2's counterpart with the same
code; `sf3.h` `SF3_S2`). S2 has no counterpart of S3's actor tints (X022 46-48), camera rig and object moves (61-69)
or X002 73 (the depot): a script that needs one is refused by name (`original.compile_error`).

Checked in Beetle: S3 row 4 (X1BTL301) with events beside its story: `on battle start` said its line and set its flag
after the game's intro; with Foe (unit 0x80) alone brought down and five monsters standing, `when Foe falls` won the
battle and the story went on to row 43 as after the game's own win. On a copy of X1BTL301 (while S3 took new
battles) a reinforcement ticked "a reinforcement" waited off the field (its front byte +0x98 0x83: the top bit keeps
a unit out, and out of the victory count) until `when Monk falls: [Late arrives]` put it on front 3, and `on victory`
said the leader's line. The PD (a new battle in row 29, a copy of row 4) and S2 (a copy of row 7, while S2 took new
battles): `on battle start` said a line and set a flag, unit 0x80 alone brought down won the battle (its won flag
set, the force on where the way in's exit goes: PD 5.1, S2 48.14).

## New battles (the Premium Disc)

New battles are made on the Premium Disc only. S1, S2 and S3 take none: the main story's battles are edited, nothing
is added to it (10 Nov 2026). On S1 it would also need engine work: S1 keeps every scene's exits in one table in X002
(0x0602DBB8, 790 words, one literal points at it, other data follows it), so a new battle's exits and a way in would
have nowhere to go.

**New battle like this one...** (the Battle tab, on any of the PD's battles) makes a copy of the battle in a row the
game never reaches, with its own battle id; it opens like the others (the base's map and units, editable) and appears
under "New battles" in the picker. The project keeps it as `"new": {key: {"base", "battle_id", "from": {"scene",
"exit"}, "lost": {"scene", "entry"}, "keep": [hooks], "after": flag, "name"}}`, its unit edits under `"battles"` by
the same key.

- **The way in**: a scene's exit (a door, or an exit an event asks for) leads into the battle while its won flag
  (0x380 + id, set by the engine on victory) is clear: a warp word guarded by the flag, as the game guards its own.
  It goes before the exit's first unguarded word, so the story's own turns on that exit (a pending event or battle,
  guarded words) still come first. Once won, the exit goes where it always went. The dialog offers the scene and exit
  that lead into the base battle first.
- **Not before a story flag** ("after"): one more word first, the exit's usual way guarded by that flag, so until the
  flag is set the exit leads where it always did (an exit with no unguarded word can't take it).
- **Its exits**: won (1), the force goes on where that exit leads (a copy of each of its words, guards included;
  when they all have guards, a last one back to the way in's scene); lost (2) and left (62: Egress, the Angel Wing),
  back to the scene it came from (the entry the next scene's way back uses) or a scene and entry chosen. A loss
  leaves the flag clear, so the way in leads into the battle again.
- **The base battle's story**: a battle file's header hooks 4-11 are its script (its start, each turn and action, the
  victory, defeat and retreat scenes: talk, cutscenes, story flags, people joining). A new battle runs with them off
  (pointed at an empty hook of the file) unless ticked in the dialog, which lists each that does something (the PD's
  scene C is Ghidra's drafts, so they aren't described yet). Setup, deployment (26, 27), AI (19, 20, 33, 34) and round
  (31) hooks stay. With them off the battle is won when every monster that counts is down and lost when the leader
  falls (the engine's own rules, X007 0x0605A1D0: a monster counts with HP, a side other than 0, 3, 6-9 and a front
  1-127, wherever it stands).
- **Fronts**: Special Battle 5 has three tables (fronts), and hooks 6 and 8 move the force between them. A monster on
  another front counts for victory out of reach, so with hooks 6 and 8 both off a copy plays the force's own front
  only (the PD's force is group 1, game state +0x102; its table, else the first): the other fronts' monsters are kept
  off the field as reserves no event calls in, and inert (slot +48 flag 0x40: X007 leaves them out of the victory
  count and the turn order) in case a kept hook brings one in by its number (as S2's X1BTL222's hooks do), and the
  row's multi-front mode (column +12, modes 1-3) is 0. The PD's X012 has no bonus-battle rule (no compare with 109),
  so this applies to all its battles.
- **Place name**: a save made during a battle lists the scene's place name (string 0x20B + row on the PD, X032
  0x0608B948); row 29's own is a developer room's. The build sets it in every dialogue bank (re-encoded by
  `x5lib.encode`, byte for byte as the disc's when nothing changes) to the base battle's or the name given.
- **The files**: the free row's own file (a developer room's) is replaced by the copy; the row's scene table entry
  (X002) gets the base's columns with that file and the new id. The scene led in from gets one more warp word: its
  warp table can't grow in place (data follows it, and the scene's variables follow the file), so it moves to the top
  of the scene window (0x06068000, where X011/X021 load), at least 0x200 bytes above the highest address the file's
  data points at, and the file grows to reach it. `tools/editor/orig_tails.py` checked every PD scene for it
  (`orig_scenes_PD.json`: the room above its data, and a canary over the window's top 0x400 bytes while the scene
  plays); the dialog marks each scene, and one whose data reaches there or that wrote over the canary can't be a way
  in. Grown files mean a rebuilt image (`tools/disc/build_disc.py`: Track 1 and Track 2 files). A state saved on the
  player's disc holds what the game read before: GFS's directory (where each file is), X002 (read once at boot, with
  the scene table) and the scene it stands in. Run in game points the directory at the rebuilt image
  (`emu/state_patch.gfs_dir_writes`) and writes the changed rows over the table (`original.build`'s "rows"); a way in
  from the state's own scene works once that scene has been left and entered again. A game started on the image (a new
  game, or a save loaded) reads them all from the disc.

### Several battles in one row

The PD has one free row (29, X1SHOP_T; 28 X1SAMPLE is the illustration gallery's), and it holds its new battles side
by side on its map and sprite sheet: **another battle in this row** (the what fits box of a new battle) or "beside the
battles in row 29" in the New battle dialog. Each is a battle of its own: its units, edits, battle id (its won flag),
way in, exits, script, stats, light and weather, its monsters off the sheet. It shares the row's map, sprite sheet,
music, dialogue bank, place name and the base battle's story hooks (set on the row's first battle). The project keys
them by row and entry: `"new": {"29": {...}, "29.2": {...}}`, their edits under `"battles"` by the same keys.

- **Entered by the warp's entry number.** The row's first battle is entry 1 (as every story warp into a battle); the
  others 2, 3, ... (31 at most: a warp word's entry is 5 bits). X002 sets game state +0x12 from the warp and leaves it
  alone in a battle (X007 runs a battle with `SCENE_RUN(0)`: the entry isn't used there).
- **One file.** The row's file is its first battle's. Each later battle is built as its own file on the same base,
  what it adds above the base's data (a moved warp table, its code) placed below the battles before it, and is kept as
  the bytes where its file differs from the row's (`original.make_row`, `diff_runs`): its tables' changed slots, its
  header slot targets, where its warp table is. A small selector (`scenes/sdk/battle_row.c`, below all of them) holds
  header slots 0, 4, 18, 26 and 42 until a battle is chosen: X007 calls 18 first in a fresh battle (`x007_battle`), 0
  first in one resumed from a save (`x007_map_return`), and 4, 26 and 42 come before the deployment. Whichever comes
  first reads the entry, writes that battle's bytes over the file once (they put back every slot's own target, the
  selector's too) and sets game state +0x18 to the battle's id, then calls the slot as the battle has it. X002 reads
  a scene file again when the scene before had another (0x0602CE78), and every way into the row and out of it is
  another scene's: the editor refuses a loss that leads into a new battle's row.
- **Its id** decides its won flag (X007 sets 0x380 + GS +0x18 after slot 9) and its rounds (GS +0x120 + id). The way
  in is a warp word into (row, entry) guarded by that flag; several battles on one exit follow each other ("not
  before" the one before's won flag: the dialog says so).
- **How many**: one per free battle id, 6 (0x22, 0x26-0x28, 0x50, 0x78: none of S1-S3's battles', as the PD reads an
  S3 record), as memory allows. A later battle costs its changed bytes (with every unit changed, the size of its
  tables' used slots: 1-3 KB), what its code takes, and the selector (about 0x200 bytes once); the row's memory is the
  room above the base's data (7-14 KB on the PD's battles). The what fits box and the dialog show it, and the build
  refuses a row whose battles don't fit.

## Painting a battle's map (15 Nov 2026, all four discs)

The map's **paint** picker works on an original disc's battle as in the scene editor (`SCENE_EDITOR.md` "Painting the
map": terrain, slopes, heights, textures, event cells, and **copy from a map**). The edits belong to the battle's row
(a row's battles share its map) and are kept in the disc's project as `"maps": {row: edits}` beside `"battles"`
(`original.save_battle`, `GET /api/orig/<disc>/map/<key>`).

- **The row's own copy.** The build (`original.map_copies`) applies the edits to the row's map from the player's disc
  (`tools/mpd/mpd_edit.py`) and adds it to the image as `_ZB<row>.MPD`, its file id (the ids after the disc's last, in
  name order) in the row's mpd column: towns, cutscenes and other battles on the same map keep the original. The image
  is then rebuilt around the added file (`tools/disc/build_disc.py`), every other file id kept.
- **Shown before you paint, live while you paint** (`original.map_report`, in what fits and at the top of the paint
  bar): the copy's size on the disc, the rows that keep the original (hover), how many files the disc's game can still
  read and how much of an 80-minute CD is left. Each disc's 1ST reads a fixed directory: 1300 files on S3, S2 and the
  PD, 1350 on S1. S3 has 114 free, the PD 480, S1 156, **S2 only 20** (1280 files already): at most 20 S2 rows can have
  a map of their own. A row over the limit, an edited map over 0x70000 bytes or a disc past 80 minutes is a problem in
  what fits and stops the build.
- **Run in game** re-points the state's cached file directory at the rebuilt image, the added file and the bigger count
  included (`emu/state_patch.py`: S3's layout, and since this the PD's, S2's and S1's: `_other_dir_counts`).
- The editor shows the port's copy of an S1 or S2 map; its ground (chunk 5 and the surface tiles) is the same as the
  player's disc's on all 75 S1 and S2 battle maps, so what is painted is what the build paints.

Checked (15 Nov 2026; a throwaway project, `SF3_ORIG_PROJECT`, `Work/runs/paint`): S3 row 10 (Barrier Fortress Valley,
BTL87.MPD) with a plateau beside where the camera starts: built as `_ZB00A.MPD` (file 1186), the row's mpd column 1186,
and in Beetle from the S3 Run in game state the battle played on the edited ground. S2 row 12 (Anafect Docks) likewise
as `_ZB00C.MPD` (file 1280): the battle loaded its map from the added file through the re-pointed directory. In the page
(S3 row 10): a 17 x 15 box of S2's BTL42 copied and pasted (279 corners, 243 terrain cells, moved +3 to the ground), a
box of this map pasted with its textures (44 tiles), event cells left alone, undo and redo a paste at a time.

## Checked

**Scenario 3**, row 4 (X1BTL301, Hinsen harbour) on the player's own S3 image, Beetle: the Masked Monks swapped for
the disc's Masked Pegasus (all six with Pegasus HP), unit 0x80 facing east, force place 1 facing south, place 2 taken
away, an unused place given a cell: Julian on place 1 facing south, Gracia, Donhort and Kate on places 3, 4 and 5,
Edmund on the new place; the engine is the disc's own.

**Scenario 1** (the player's MK-81383 V1.001 image): Run in game's state is a new game's opening (row 39, made on
that image), the scene word changed as the opening leaves for row 40 by itself (`enter_switch`). X1BTL101 (battle
1) edited: its first monster moved a cell and turned east with orders to hold, the next swapped for monster 0x10;
in Beetle after the battle's intro unit 0x80 stood on the new cell facing east and unit 0x81 was monster 0x10. Every
S1 battle reads in its own layout and comes back byte for byte from an empty edit.

**Scenario 2** (the player's GS-9188 V2.000 image): Run in game's state is a new game's (Saraband Docks, row 47,
after its first battle, made on that image: the T24 states on file are an older core's and don't load). Its guests
(0x5B slots) keep their slot's side after a battle, as the game leaves them (the next deployment sets it).

**Monsters off the sheet** (10 Nov 2026, Beetle on the player's images): S3 row 4's first Masked Monk (table 3 slot
12) swapped for monster 0x01, which XBTL301.CHR lacks: the row in mode 4 in RAM, unit 0x80 monster 0x01 on the field,
its set registered (X005 0x06042AF0[0xC9] = slot 5, not 63). The PD row 4's second monster (0x49) likewise: unit 0x81,
its set in slot 1. On S2 the build refuses such a monster (no slot 42).

**The Premium Disc's new battles** (`orig_test.py`, `orig_tails.py`): its ten battles copied one at a time into row
29, led in from Special Battle 1's victory (row 4 exit 1), each entered from battle prep as Run in game enters it:
every copy deployed (ids 0x22, 0x78), nothing out of reach, a forced win went on to Special Battle 2 (row 5 entry 1)
with the won flag set, losses (copies of battles 1, 5 and 8) went where battle 1's defeat goes (battle prep, row 23
entry 4). The first image was also booted cold: the scene table X002 reads at boot has the new row and GFS's directory
has every moved file where the image has it, as Run in game writes them into a state. A copy of Special Battle 5
(three tables) plays the force's front only (above). Ways in: 24 of its 30 scenes kept the canary; X1MOVSEL (row 25,
the movie select) uses the top of its memory and is refused; rows 0, 2, 15, 23 and 27 (the opening, a second X1DREAM
row, the settings, battle prep itself and the mode menu) did not load from the prep state and stay unchecked.
Several battles in row 29 (10 Nov 2026): 29 a copy of row 4 and 29.2 with its second monster (0x49) swapped for 0x01,
off the sheet; entered with entry 2 the battle ran as id 0x26, unit 0x81 monster 0x01 with its set registered, won to
row 5 entry 1 with 0x3A6 set and 0x3A2 (the first's) clear; entry 1 as id 0x22 with its 0x49. (The same was seen
on S3 and S2 while they took new battles.)

## What comes next

Toward complete editing of S1, S2 and S3's own battles:

1. **Events on S1** (its X022 would need the same reading of the port's address table as S2's: `xlate_S1_S3.json`).
2. **S2's missing calls**: actor tints and the camera rig have no S2 export; S2's own camera code could stand in.
3. **AI regions, points and paths** (the tables' regions, target points and paths: shown, not editable yet).
4. **Barrels** (they need the battle's code), music and rewards.
5. **The Premium Disc's hook descriptions**: its scene C is still Ghidra's drafts, so the dialog lists the PD battles'
   story hooks as "not described yet". The PD's battles are also shown from the editor's PD bank, which needs the
   port's files (`Work/port/PDbank`); reading the disc's own map would drop that.
6. Real hardware and other emulators: the rebuilt images are checked in Beetle only.
