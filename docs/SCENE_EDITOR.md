# Scene editor and screenplay scripts

A local web app for the compiled scenes under `scenes/` (the event compiler, `SCENE_COMPILER.md`,
`scenes/README.md`). It edits the same files the build reads, so everything stays in git and builds
without it.

    scene_editor.bat                     (in the repo folder; or SF3Sync\Scene Editor.bat)
    python tools/editor/server.py [--port 8723] [--work WORK] [--no-browser]

It opens http://localhost:8723 in the browser; keep its window open while editing. Started again
while it runs, it just opens the page. Python with PIL (run it without `-I`: PIL is in the user site).
The server reads base rooms from your Scenario 3 disc (`tools/text/x5lib.py DISCS`) and keeps map
renders and preview frames under `WORK/editor_cache` (game data never goes in the repo).
It answers only pages opened as http://localhost (or 127.0.0.1): a request naming another host is refused, and
a change (POST) must come from its own pages with a JSON body. A scene's file names (`script`, `text`, `sources`)
are plain names in its folder.

A walk through making a town with it (rooms, people, shops, church, doors, testing): `MAKING_A_TOWN.md`.

The build can leave out unfinished scenes that would stop it: `tools/build_unified.py ... --skip-scenes a,b`
(`build_scenes.py --skip a,b`).

## The page

- **Cast** (far left, build 80): a search box, a button for small portraits without names (to find a face
  quickly), and group filters: S1, S2, S3 (each force's playable characters), Mon (monsters); Rep, Imp, Blz, Ind
  (Republican, Imperial, Bulzome, independent). In a row, any chosen group shows; with a choice in both rows a
  character must be in both. The groups are `scenes/cast_groups.json`; right-click a portrait to change its
  groups (filled from the forces, Benetram and Domaric; Mon is a guess from the roster's monster looks; the
  factions of most roster characters are still to fill). Double-click a portrait to pick it for the action bar.
  Portraits of S3's characters 0-59 (their 64 x 64 status portraits, FACE64A/B/C:
  three "not yet" slots, then three tiers a character in 0x2000-byte RGB555 slots; X017's table
  0x0608D8C8) and the roster's (characters_ext.json `portrait`: `M<n>` = FACE64M entry n, else a party
  character's or the base character's), with an "In this scene" group on top, then Scenario 1's force
  (0-19, Synbios's), Scenario 2's (20-39, Medion's), Scenario 3's (40-59, Julian's) and the roster, and a
  search box. The
  numbers under a portrait pick a promoted one. **Drag a portrait into the script**: on a message line
  it becomes that line's speaker; anywhere else it starts a new line `Name: ` at the indent of the
  statement above (deeper under a block header), with `(face N)` for a promoted portrait. A name that
  means another character gets a `cast` line at the top. **Drag an S3 character onto the map**: they
  stand in the room as a scene actor (sprite = their id; dropping again moves them); the leader and
  roster characters can't (the game has the leader; roster characters have no field sprite yet: they
  talk offstage). A character standing in the room has their field sprite set loaded at scene start
  (below); the inspector shows the room's space for them. Roster characters without `dialogue_faces`
  in characters_ext.json carry a "no talk face" note (their picture stays in colour): the game shows no
  portrait for their lines, and neither does the preview. 41 roster characters have one (build 80: S3's
  own faces, or S1's and S2's, `"S1:n"`; ROSTER.md). The message window and the map markers show the
  portraits; "leader" in the timeline bar says who `Leader` is for the preview. A room of the S1 or S2
  bank shows its people's faces in that bank's own numbering (its NPC and face tables).
- **Scenario order**: lists show Scenario 1, 2, 3, then the Premium Disc and the mixed banks (the scene
  picker in groups by bank, Game scenes, New scene, Flags, the Monsters and Maps chips, the campaign map's
  tabs). Bank numbers stay as the game has them (0 = S3, 1 = S1, 2 = S2, 3 = PD).
- **Map** (left): a top-down render of the base room's map (`tools/mpd/mpd_render.py`: ground tiles
  and models, cached per MPD), with the room's own people (grey), the scene's actors (gold, drag to
  move), the arrival points (green, `E<id>`), exits and event cells from the map's event grid (`exit
  n`, `step n` step-on, `look n` examine; type 5 prefetch cells faint), the walk paths of the selected
  event (numbered) and the camera (below). Double-click a cell to put its
  `X,Z` in the script at the cursor (Shift: half cells). The inspector edits the selected actor (name,
  sprite, X, Z, facing). "start at entry" picks where the leader stands for the preview.
- **Script** (right): `script.sfs` with highlighting, line numbers, problems (click to jump). Tabs show
  the generated C, the messages as pages, and scene.json. The snippet bar above the script inserts a
  line, walk, turn, face, nod, emote, wait, camera, together, if flag, yes/no, join, give, set flag or
  go to, for the actor selected on the map, below the cursor (a placeholder selected to type over).
- **Read** (right, 26 Oct 2026): the script as a screenplay, read only. Each event is a heading; each line has
  the speaker's portrait on the left (the one the message window shows: the character's dialogue face at the
  tier picked in the cast, a room person's face, an initial where the game shows none) and the text beside it,
  pages as paragraphs with `{leader}` and the other values shown by name; the directions are italic lines
  between them, in three colours that can each be hidden: stage (walks, turns, gestures, pauses), camera
  (camera, rig, screen tints) and story (flags, items, gold, joins, go to, shops). `if` / `else`, `ask` and
  `together` are indented blocks under their condition; `code` shows the `$` lines. Click any line to edit it in
  the Script tab. A **game scene** (Game scenes) reads the same way from its outline: its dialogue with portraits
  (the text codes read aloud: 0x11 P is character P - 1's name, 0x10 the leader's, a value the event fills in as
  "(an item)"; a speaker the outline can't name but the text does, "Leon:", takes that name), and its engine
  calls as directions in the screenplay's words (actor_walk_to → "Julian walks to 26,26" in cells,
  actor_turn_to → a compass direction, actor_boing → jolts, actor_emote by icon name, camera_follow / move /
  rotate / yaw_to, fade_in / to_black / color, flag_set / clear, join_force, give_item, ask_yes_no); the rest of
  its calls show with `code`. **People by name** (27 Oct 2026): actors 61 and up follow the scene's own tables
  as the game numbers them: the room's people until an event places its own (`cutscene_start` clears and places
  the table's sprites above 59 as 61, 62 ...; `actors_add` from the next free id), so each line and direction
  names the sprite placed there, with its portrait. When a room's on-enter event places a cast of its own, the
  room's people are gone for every other event too: they start with on enter's cast (its first table, since
  branches aren't followed; S1's X1MARO2 shows Tristus and Margaret that way). 60 reads as the scenario's leader,
  0x80 and up as the battle unit's monster. A person the game's own text names ("Margaret: I'm relieved ...")
  goes by that name for the whole scene. A sprite's name is one set in the editor, else the roster character with
  its dialogue face, else a proposed name (*in italics*, `scenes/npc_names_proposed.json`: 233 names from the
  game's speaker tags and dialogue faces, else the sprite's look and lines, e.g. "Imperial Soldier", "Elderly
  Lady"; townspeople the player only talks to have none). Click a dotted name to set it (`scenes/npc_names.json`,
  per bank, used by every room and cutscene showing that sprite, and by the room labels on the map); unnamed ones
  read "NPC 0x15C", numbered "NPC 0x15C 1", "2" when several share a sprite.
- **Town tab** (27 Oct 2026): a game room's repeatable interactions, the things the player starts and can do
  again, apart from the story. The Read tab leaves them out (its **town** box shows them there too).
  - **People:** force members standing in the room, then the townspeople: each with its sprite (the first frame
    from the room's own sheet, `/npcsprite/<bank>/<row>/<code>.png`, cached in `editor_cache/npcsprites`), its
    dialogue face, its cell, and everything it says. Townspeople get no names (the sprite code, and a name only
    if one was set or proposed). Their lines come from the room's **talk tables** (12-byte rows {key, condition,
    0, action}: an actor id gives a message id or a handler): the header's table, and the ones an event
    switches to with `set_talk`, labelled with the event and the flags it tests first (inns, bars and HQs
    keep one per story stage). Each row shows its condition ("while flag 0x412 is clear"; the game takes the
    table's first row whose condition holds). A handler's lines are its outline, its subs followed: flag tests
    as chips, and each run of `MSG = id` read as alternatives ("one of, by story state", since the outline
    doesn't follow branches). The header table goes with the room's own people; a table switched to in a room
    whose on-enter places its own cast goes with that cast (S1 X1MARO2: the room's 61 is a maid, the cast's
    61 Tristus).
  - **Services:** weapon and item shops (shop number, keeper, greeting), church (promotion, save), HQ advisor or
    bookcase menu, the party screen, the blacksmith, each with the event it's reached from (churches and HQs
    often run theirs from code reached through a pointer). Ported rooms load their shops through the port's
    loader thunks with their own disc's file ids; the outline reads those too (`outline.py` PORT_OVL_FILES).
  - **Examine spots:** signs, counters and doors, with their lines and services.

  Click any line to go to it in the outline.
- **Directing on the map**: click anyone (a scene actor, the leader, a room person) to direct them,
  then right-click: on a cell, "walks / runs to X,Z", "faces <direction> (toward here)", "appears at",
  "camera pans to"; on another actor, "walks up to", "turns to", "face each other", "camera follows",
  "says...". The direction goes in below the cursor (after the message it is in) at the right indent,
  and the timeline jumps to the end so the map shows where everyone ends up. A room person gets a
  `cast Name = actor N` line the first time (you name them).
- **Timeline** (bottom): the selected event's steps on lanes (talk, camera, each actor, other) with
  estimated timing; click a block to jump to its line, click anywhere to scrub. Play runs the
  schematic preview on the map (1-8x) with the message window typed out. `ask` takes the answer
  chosen in the bar; `if flag` takes the flags ticked in the bar.
- **Check build** compiles the scene alone (`build_scenes.py --only`): compiler errors point at
  script lines (`#line`).
- **Run in game** saves and compiles the scenes (`tools/build_unified.py --steps scenes`); when the scene
  table and the scenes' DFR edits are the same as the test image's (`WORK/editor_cache/editor_image_scenes.json`),
  it patches the changed scene files into the image in place (`tools/disc/quick_patch.py`: their sectors
  with EDC/ECC and directory sizes; build_scenes pads each compiled file to its sector's end plus 4 KB
  so a grown script still fits): a few seconds. The first time, or after a new scene, room or row, it
  rebuilds the whole test image (`--steps scenes,sf3x,image`, about 2.5 minutes, `WORK/images/editor`).
  Then it upgrades the test save (`WORK/states/GS-9203_V1.001
  b10.state4`, an S3 field state) to it, warps to the scene at the chosen entry and streams the
  emulator's frames to the Game tab (about 20 a second; speed 1x/2x/4x/max). Auto-advance taps A
  every 40 frames while flag 0x116 (in a cutscene) is set; the pad buttons send presses.
- **New scene**: a folder on any field room of Scenario 3, 1, 2 or the Premium Disc (`test: true`). A room of
  a ported scenario makes a new row of that scenario's bank (`"bank"` in scene.json; numbers after the
  ported rows: S1 173+, S2 206+, PD 64+; S3 190+): the room's doors, text and portraits are that
  scenario's. The map is the port's map file; the preview's leader is the bank's (S1 Synbios, S2 Medion,
  S3 Julian). Run in game takes the bank's quiet-room test portal (campaign.json), then warps to the
  scene once the field loop takes the request.
- **Settings**: scene number, room, music (by name, docs/MUSIC_IDS.csv), place (the location, which
  decides the place-name banner), test only.

## Editing aids (build 79, after a survey of RPG Maker, SRPG Studio, Lex Talionis, Tiled and FEBuilderGBA)

- **Undo / redo** (the arrows in the map bar, Ctrl+Z, Ctrl+Y or Ctrl+Shift+Z): every change to the scene's
  settings (actors, arrival points, chests, enemies, map paint, settings) is a step; a drag or a paint stroke is
  one. The script keeps the text box's own undo.
- **Brushes** for the painters: pen, 3x3, box (drag a rectangle) and fill (the connected cells showing the same
  value); Ctrl+click picks what a cell has (terrain, texture, event, corner height) for every painter.
- **Copy, paste, duplicate** map objects: Ctrl+C on a selected actor, chest or enemy, Ctrl+V pastes it under
  the mouse, Ctrl+D duplicates it beside itself (chests and barrels get the next free flag). A character
  (sprite 0-59) can't be pasted: the actor id is the character's, so a scene shows each character once.
  The shortcuts leave text selected on the page to the browser's copy, and do nothing while a popup is open.
  A click on an empty part of the map (no drag) drops the selection.
- **Minimap** (bottom right of the map; the "minimap" box hides it): the whole map with the view's frame;
  click or drag it to move. The readout above the map shows the cell under the mouse, its event, terrain and
  height.
- **Flags** (header): every story flag the scenes use, per bank (`tools/scenes/flagindex.py`): where each is
  set, cleared or tested (scripts, C sources, chests, barrels, arrival conditions, hand-overs, Gaiden carry
  ranges), what its range is for, warnings (an engine range, S3's own chests, two chests on one flag), the
  next free numbers, and a name and note for any flag (`scenes/flags.json`). A named flag can be written by
  name in that bank's scripts (`[set flag MIXROOM_GOLD_CHEST]`, `if flag MIXROOM_GOLD_CHEST:`). With the caret
  on a line with a flag, the status line shows its name and uses. A name can't be a word the scene SDK
  already uses (`LEADER`, `GOLD`, `MSG`, `NOBODY`, `PORTRAIT`, `flag_set`..., any word of `scenes/sdk/sf3.h`
  or the compiled prelude), a C keyword, or start with the build's own prefixes `ACTOR_`, `MSG_`, `sp_`:
  every name becomes `#define NAME` in the C. A script's `define` follows the same rule.
- **Check all** (header): problems across every scene (script errors and warnings, doors and go-tos to scenes
  that don't exist, Gaiden scenes nothing leads to, flags tested but never set, a character joining in two
  scenes of a bank, enemies or chests on no-entry cells or the map edge, chests over other event cells, a room
  whose own start event shows lines (a cutscene before the scene's, with the flag that gates it), and a
  mixed bank's battle keeping base monsters the bank doesn't hold, which stops the build: its "add ... to bank"
  button adds the monster to the bank, or, when the bank already has a monster of that name from another
  scenario (S3's barrel for S2's), "use the bank's ..." maps it in the scene's `"enemies"`); a problem opens
  its scene at the line. It checks what the build checks: every monster slot (reserves too), `"enemies"` by
  number or name, a slot counted as replaced only with a `monster` or `remove`; a chest on another event cell
  is an error (the build stops) unless the cell is its own or a moved base chest's.
- **Find in all scenes** (header box, Enter): every line of every scene's script, text, C and settings that
  holds the text (a number also matches its other spellings: 0xE00 / 3584); a hit opens the scene at it.

## The camera rig (build 80)

- S3's sweeping shots: the camera's eye and the point it looks at move separately. `[camera is at 25,48 height 6]`
  puts the eye at a cell, so many cells up, at once; `[camera flies to 13,48 height 3 over 90]` flies it there;
  `[camera looks at Veteran]` keeps the view on someone (it follows them), `[camera looks at 19,38 over 60]` turns it to
  a cell. Eye and look-at moves can run together in `together:`. `[camera rig off]` (or the event's end) gives back
  the normal camera with its pitch, yaw and distance as they were.
- The preview's camera overlay follows the rig (its look-at point, direction, tilt and distance).
- It works in battle events too (a battle intro in `on battle start`; Beetle: test_aibattle).
- Timed camera moves now take the frames they are given: pans, turns, faces and tilts `over N` passed N to calls
  that count 30 ticks a second and took twice as long (Beetle, scenes/test_rig).
- Checked in Beetle: `scenes/test_rig` (scene 201).

## Room people's idle behaviour (build 80)

- Click one of the scene's own people: **idle** says what they do while nobody talks to them: as the room's own
  people (the default), stands still, wanders about (S3's town wanderers: steps within 3 cells of the place),
  looks around now and then, or paces to a cell and back (X, Z). scene.json actor `"script"`: `still`, `wander`,
  `look`, `pace X,Z`. Checked in Beetle (scenes/test_moves: a wanderer, a pacer and a watcher, also during a
  cutscene).

## Enemy AI (build 80)

- Click a monster on a battle's map: the inspector says what its AI is (the base battle's in words, e.g. "orders 0:
  keeps to 27,34, within 4 cells; a hero in 0,31-62,63: orders 1 (keeps to monster 0x80, within 4 cells)") and
  offers: attacks freely (S3's default); holds its place (fights within 2 cells of it, 4 once hurt); guards its
  place (within 4 cells); waits until a hero comes within N cells, then attacks; guards a monster (keeps within
  4 cells of it, attacks freely once it falls); goes to a cell within its move, then attacks; patrols a route (1-3
  cells, each within a move of the last: a point a turn, there and back, until a hero comes within 3 cells of the
  route; S3 303's own chain of two paths). The map shows the
  selected monster's AI: its reach (a diamond: the game counts steps), the region that wakes it (red), a line
  to where it goes or whom it guards. Game battles (Game scenes) show their monsters' AI in words too.
- **Never moves; waits for a flag:** under the AI choice, "never moves" keeps the monster on its cell (it still
  attacks and casts from there: S3 321's statues) and "doesn't move until flag" keeps it there until a battle event
  sets that flag (`after each action:` / `if round is at least 3:` / `[set flag F_GO]`), as S3 311 holds five
  monsters on flag 0xC41. **Attacks first** (a character id or monster unit) and **whoever hit it last**: of the
  units it can attack this turn, it picks that one (it doesn't walk out of its way for them; S3 319 favours Gracia,
  301's harbour monsters take revenge). Checked in Beetle from a saved turn: with two heroes in reach the monster hit
  the favoured one, or the one named as its last attacker. scene.json: `"still": true`, `"until_flag": "0xFBA"`,
  `"favours": 1`, `"revenge": true`. The map frames such monsters
  in a yellow square (dashed while waiting for a flag); the Flags list counts the wait as a test of the flag. The inspector says the base battle's own extras in words too (301's harbour monsters go for
  whoever hit them last, else Gracia); choosing an AI preset drops those (docs/BATTLE_TABLES.md "Slot flags").
  Checked in Beetle (scenes/test_aiflags, bank 4 scene 6): the still monster stayed on 35,28 for five rounds; the
  waiting one stayed through rounds 1-3 and walked in once round 3 set its flag.
- **Allies:** tick "an ally" on a monster's slot: it fights for the force on the AI (side 0, as S3's guests), an
  escort or a monster that helps; it isn't needed for victory. The map rings allies blue (reinforcements: a dashed
  ring).
- **Where someone stands:** `if Kate is at 30,10:` / `if Kate is within 2 of 30,10:` (steps, as the game counts
  them; in a battle the unit's cell): with `after each action:` and `[the battle is won]` a battle is won by
  reaching a spot (Beetle, test_aibattle: character 0 came within 2 of 25,31 and the battle ended as won).
- **Rounds and HP:** `if round is at least 3:` (the battle's round, 1 the first), `if Boss's HP is below half:` /
  `is below 20:`; `[Boss heals]` (HP and MP full), `[set Boss's HP to 10]`, `[Boss loses 20 HP]`, `[Boss gains 20
  HP]` (kept between 1 and its max); `[Boss gains 10 attack]`, `[Boss loses 5 defence]`, `[set Boss's agility to
  40]`, `[Boss loses 2 move]`, `[set Boss's luck to 30]` (base and current value together, 0-250, move 0-15); `[Boss falls asleep]`, `[Boss is poisoned / confused / silenced /
  paralysed]`, `[Boss is cured]` (statuses as the spells set them; Beetle: an asleep monster kept still). The If... panel has the round and "has HP below half"; the assume box takes
  the round as a number and HP conditions as boxes.
- **Reinforcements:** tick "a reinforcement" on a monster's slot: it waits off the field (it doesn't count for
  victory) until a battle event says `[Spare arrives]` (name it in the script first); it comes in on its own cell
  and takes turns from then on. The preview keeps it hidden until then.
- Battle events switch a unit: `[Boss attacks]` (attacks freely from now on), `[Boss takes orders 1]` (its slot's
  orders 0-3). E.g. `when Captain falls:` / `[Guard attacks]`, as S3's 301 does in its own code.
- scene.json: battle `"slots": {"3:12": {"monster": ..., "ai": "wait 3"}}`; the dict form for anything else
  (docs/BATTLE_TABLES.md "AI orders").
- Checked in Beetle (scenes/test_aibattle, bank 4 scene 5, AI against AI): holding monsters stay on their cells,
  one with a 2-cell reach stepped out two cells to hit a hero, a march to a point 7 cells off didn't move its
  unit. 301's own hook drives three of its units (above), so a cleaner base battle would show more.

## Paths, gestures, placing at once (build 80)

- `[Veteran walks along 17,41 17,38 21,38]` (or `runs along`): a path of several legs as one move, so it can run
  with others in `together:` (two people each on their own path, or a walk while the camera pans). With the
  cursor in the list (the action bar's path button leaves it there), each double-click on the map adds the next
  point. The game rounds the corners a little.
- `[Veteran stands at 21,40 facing west]` places and turns at once (no turning on screen); several such lines in a
  row set up a new shot. `[A appears at X,Z facing DIR]` is the same.
- Gestures from S3's own scenes: `[A looks around]` (45 degrees one way, 90 back, then forward), `[A spins]` (two
  turns), `[A shrinks away]` (then off the map), `[A grows]` (from nothing, after `stands at`).
- `[A leaps to 21,41]` (or `jumps to`): an arc to the cell, a cell high plus a quarter of the distance (about half
  a second), landing exactly on it. `[A is thrown to 21,41]`: the same arc spinning (two turns).
- Height: `[A rises 2]` and `[A sinks 1]` (cells; it stays up, through walks, until it sinks back, `[A lands]` or
  `[A drops in]`), `[A drops in]` / `[A drops in at 19,41]` (falls from 7.5 cells above onto its spot).
- People a path or gesture moved go back to their own idle script (wandering, pacing...) when the event ends (the
  leader's control comes back with the cutscene's end as before).
- The preview shows paths as walks (numbered on the map), the turns, the size and the height.
- Checked in Beetle: `scenes/test_moves` (all of these, and the player walks again afterwards).

## Colours, counters, the force, items (build 80)

- **The screen's colour:** `[screen tint dusk]` (also red, white, black, dark, dim, night, fire, blue, or
  `R,G,B` from -255 to 255 each), `[screen tint red over 20]` (frames), `[screen tint normal]`. A tint stays
  after the event, and through a fade out and in, until the script changes it or the player leaves the room.
  First thing in a start event, the room fades in straight to it (a dusk room).
- **A sprite's colour:** `[Veteran tints dark]` (also black, red, blue, green, purple, bright, white, or
  `R,G,B` from 0 to 31 each, 16 = as it is), `[Veteran tints normal]`. Tints last until the event ends.
- **Counters:** `counter Visits = 0xF98` at the top names a number 0-255 kept in the 8 flags from a flag id
  that is a multiple of 8 (saved with the game). `[add 1 to Visits]`, `[subtract 1 from Visits]`,
  `[set Visits to 0]`; `if Visits is 3:` (`is not`, `is at least`, `is at most`, `is more than`, `is less
  than`, or `>=` and the like); `{number $flagbyte_get(Visits)}` shows it in a line.
- **The force:** `if Kate is in the force:` (the force being played; the reserve counts), `if Kate is not in
  the force:`, `if Kate is in the reserve:`; `[Kate leaves the force]` (no message; `[Kate joins]` brings her
  back).
- **Items and gold:** `[give Medical Herb]` (to the force, as before; a name or a number now), `[give Medical
  Herb to Kate]` ("Kate receives the Medical Herb." with the jingle; when her bag is full it goes to storage
  with a message), `[take Medical Herb from Kate]` (from her bag), `[send Medical Herb to storage]`, `if Kate
  has Medical Herb:` (`does not have`: the bag or equipped), `[give 100 gold]`, `[take 50 gold]`.
- `[heal the force]` (HP and MP back to full, statuses cleared; the fallen stay down), `[room music]` (the
  room's own song again after a `[music N]`), `[camera speed slow]` / `fast` / `normal` / `N` (how fast
  the camera glides and follows: 2 is about a cell in 32 frames, 16 a cell in 4 or 5).
- The preview shows screen tints over the map and sprite tints on the actors, and the gift's window.
- **Conditions from lists:** the **If...** button above the script opens a panel: a story flag (the bank's
  named flags and the script's defines, with each flag's note and the scenes that use it; name the game's
  own flags in the Flags list to find them here) set or not set; someone (the leader, the room's people, the
  whole cast) in the force, not in the force, in the reserve, carrying an item or not, alive or dead in a
  battle; a counter compared with a number (**New counter** declares one on the next free 8 flags of
  0xF88-0xFBF). Insert writes the `if` line with `else:` (optional) at the cursor. The action bar's **if**
  button opens it for the chosen person.
- **What the preview assumes:** the timeline bar's **assume** box lists every condition the script asks
  (flags, the force, the reserve, items, counters, battle units, `$` conditions) with a box to tick (a number
  for a counter). The preview plays the branch that follows, and the event's own steps change it as it plays:
  `[set flag F]`, `[add 1 to C]`, `[A joins]`, `[A leaves the force]`, `[give X to A]` and `[take X from A]`
  count for the `if` lines after them. Unticked by default: flags, the reserve, carrying items; ticked:
  in the force, alive, `$` conditions; counters start at 0. The box is kept per scene in this browser (local
  storage): reopening the scene brings back what was ticked.
- **Run in game as assumed** (the Game tab's "as assumed", on by default): before the scene starts, the
  emulator gets the same facts for the conditions the script asks: flags set or cleared, counters, who is in
  the force or the reserve (the character's force nibble: the active force, bit 3 the reserve), who carries an
  item (into a free bag slot, or taken out). Everything else stays as the test save has it; the run's log
  lists what it set. Checked: `test_story` with Visits 4, Kate in the force and the flag clear showed "Visit
  5." and no "Kate is not in the force." line.
- **The force for a run** (the Game tab's "force"): names or character ids, the leader first; they become the
  active force (12 in the battle party, the rest in its reserve) and the force's other members leave it for the
  run (kept per scene in this browser, as the assume box is); past 12 the rest go to the force's reserve (checked:
  14 listed, the 13th and 14th got the reserve bit; other forces' members untouched). A battle deploys them: `test_aiflags` with "7, 0x1F, 0x28" put exactly those three on the field (with
  301's own two guests). Empty: the test save's force.
- **Live flags:** while the game runs, a line under the picture shows the flags and counters the script tests or
  sets, read from the game about four times a second ("live: F_STORY set, visits = 1").
- Checked in Beetle: `scenes/test_colour` (dusk from the start, red, night through a fade, the veteran dark,
  red and purple) and `scenes/test_story` (the counter on two visits, the force, the herb given and taken
  back, gold, healing, slow and fast pans), with no button pressed.

## Shops (build 80)

- `[Merchant opens the weapon shop 6]`, `[Merchant opens the item shop 106]`: the game's own shop (X023: buy,
  sell, repair, deals; the gold window, who gets the item, equipping it) kept by a person of the scene, as
  S3's town rooms do it (the keeper turns to the leader, the shop runs until the player leaves it, the keeper
  turns back). Shop numbers are the bank's lists: weapons 1-20, items 101-120 (S3 uses weapons 4-13 and items
  101-113; a port bank's scenes get that scenario's own lists).
- `[Merchant opens an item shop: Medical Herb, Antidote Herb, Delicious Meat]`: a list of the scene's own (names
  or numbers, up to 30), for this shop only; a number before the colon picks which list it stands in for
  (default weapon 20, item 120).
- `, greeting "Only the finest, all made here."` at the end: the shop's first line (wrapped to three lines of
  26 letters). Every other line is the game's: the build copies the 9 labels and the 45 lines of a kind from
  Beerin's shops (S3's X5BEERIN, read from the player's disc) into the scene's dialogue bank, so each kind of
  shop (and each greeting) costs 45 messages, plus 9 once.
- The keeper's portrait opens at the top left if the keeper is someone with a portrait (the room's own
  shopkeepers are); a scene actor with a room person's sprite shows none. Field scenes only.
- `[Smith opens the forge]`, `[Smith opens the forge, face 0x118]`: the blacksmith (X027: rare materials such as
  mithril made into equipment for a member, tempering), with the smith's face portrait if a face is given (S3's
  smiths use 0x118); 48 of Beerin's messages (12 labels, then its lines; `, greeting "..."` replaces its first
  line). Checked in Beetle (test_shop): the portrait, the greeting, the member choice and the material list.
  Without the face loaded first (X022 100) the portrait read garbage and the game crashed: the screenplay loads it.
- The action bar's cart button writes `[A opens the weapon shop 6]`; the preview shows the keeper's greeting
  and what the shop sells.
- Checked in Beetle: `scenes/test_shop` (scene 202): S3's weapon shop 6 (Hunter Knife and the rest), then an
  item shop of four items of the scene's list with its own greeting; two Medical Herbs bought (gold 5000 ->
  4980) and given to Julian. In a ported bank (`scenes/test_shop2`, S2 bank scene 207 on X1AIRO; `scenes/test_shop1`, S1 bank 174 on
  X1BAL_1) the copied lines read the same and the shops use that bank's lists (S1's weapon shop 6: Steel Knife
  250 G...); a face number there is the bank's own face (0x118 isn't the
  smith in the S2 bank; the **Faces...** button shows the open scene's bank's faces with their numbers). In the S2
  bank the scene's own item list (two items) showed in the buy window and a herb bought there went to Medion.
- Not run headless: a shop opened from a `talk to` event (`scenes/test_talkshop`, scene 205, is set up for a hand
  test). The harness can't talk to anyone: beside the room's own NPC, facing it, every button opened the field menu
  or searched ("Nothing found"); the story runner has the same limit.

## Churches and the room's own events (build 80)

- **The room's start event:** a scene runs its base room's own start event first, then its own. On a story room
  that is often an arrival cutscene (X1AIRO's plays while flag 0x8F0 is clear); Settings' "the room's own start
  event first" (scene.json `"base_start": false`) leaves it out, with whatever else it sets up (the camera, people's
  places). Check all names the rooms that show lines there. Checked in Beetle (`scenes/test_shop2`, S2 bank 207 on
  X1AIRO): with it left out the room faded straight in to the scene's own caption.

- A compiled scene keeps its base room's code and talk table, so a scene on one of the game's church rooms has
  its church: the counter (an examine spot) runs it as in the game (raise, cure, promote, save). S3's church
  rooms: 44 / 45 (X1FNKA01), 54 (X1DST_C), 58 (X1FUTT_C), 63 (X1GL_C), 68 (X1BEERCH), 82 (X1ASPI_C), 87
  (X1OHRA_C), 91 (X1HOWIN), 97 (X1MAYA_C), 105 (X1DLMA_C), 115 (X1LEMO_C), 119 (X1LECHA). The same goes for
  HQ rooms (`*_H`, `*_J`: the advisor's menus) and the rest.
- `[room event examine 1]`, `[room event talk 0x3D]`, `[room event step 2]` run one of those events from the
  scene's own event: the church from a talk with a priest of the scene, an HQ menu after a cutscene, a person's
  own line. The build looks the event up in the base room's talk table (a person's entry is a function or a
  line; an entry without a flag wins over conditional ones) and stops with the list when it isn't there. The
  script bar's **Room...** button lists the base room's events and inserts one.
- Checked in Beetle: `scenes/test_church` (scene 203 on the Aspinia church, 82): its start event opened the
  room's church (examine 1) with a caption before and after; the priest's greeting, the health check, the
  Revive / Cure / Promote / Save menu and the blessing ran, then the scene's own caption; `[room event talk 0x3D]`
  then gave that person's own line (a line entry, said with its portrait). `scenes/test_hq` (206 on the Aspinia HQ,
  81): `[room event talk 0x3D]` opened the HQ's advisor ("What do you desire?", the ADVICE menu), then the scene's
  own caption.

## Captions, values in lines, portraits (build 80)

- `Caption (top): Aspinia, the barracks at dawn.` shows a window of its own, no portrait: at the top, bottom
  or centre, for 120 frames (`Caption (bottom, 180): ...`), or until `[close captions]` (`Caption (centre,
  stay): ...`), or anywhere: `Caption (at 90,40, stay): ...` (the window's centre in screen pixels, 320 x 224). A
  caption that stays stays under people's lines until `[close captions]` (Beetle, test_text). One page. The
  Caption button above the script starts one. A caption's message ends with the
  game's code 0x1E, so it closes by itself (the first version ended with 0x02 and waited for a button).
- In a line: `{leader}`, a character's name (`{Kate}`), `{item Medical Herb}` (a name or a number),
  `{number 50}` / `{number gold}` (the force's gold) / `{number $C expression}`, `{class N}`, `{spell N}`,
  `{place N}`. One of each kind a message (the game keeps one value of each kind). The preview shows them by
  name.
- `[show portrait Kate]` (left; `right`, `centre`), `[hide portrait Kate]`, `[hide portraits]`: a portrait
  without a message (the action bar has both). `scenes/test_text` uses all of these (checked in Beetle).

## Battle events (build 80)

A battle scene (a mixed bank's) takes a script with battle events:
- `on battle start:` before the first turn, once (the game's own intros run there too: X1BTL303's slot 6);
- `after each action:` after every action (it opens a cutscene only when it shows something, so an event that
  only tests and sets flags costs nothing on screen);
- `when Boss falls:` after the action that brings the unit to 0 HP, once;
- `on victory:` / `on defeat:` when the battle is won or lost, before the game moves on;
- named events (`event NAME:`, `call NAME`) as in rooms.

A unit gets a name with `cast Boss = unit 0x8A`: click a monster slot and press "Name it in the script" (the
inspector and the map show each slot's unit: monster slots in table order from 0x80, a table's added monsters
after its slots; a slot kept off the field keeps its number). Then `Boss: ...` lines, `[Boss walks to X,Z]`
(the unit's battle cell follows), `[camera follows Boss]`, `if Boss is dead:` / `if Boss is alive:`; the force's
characters and `Leader` by name as in rooms. `[the battle is won]` / `[the battle is lost]` end the battle from an
event. The timeline plays a battle event with the units on their slots and the leader on the force's first place.

The build hooks them into the battle's header slots 6, 8, 9 and 10, calling the battle's own function first,
with flags 0x360-0x37E for "once" (no game battle uses them; the engine clears 0x300-0x37F when a battle loads),
and appends the script's messages to the battle's dialogue bank. `scenes/test_mixbattle` has one of each
(checked in Beetle: the intro before the first turn, Garosh's line after the action that followed his HP set to
0, the victory line, then the move on to the next battle).

## The Battle tab (9 Nov 2026)

A battle as a whole, beside Script, Read and Town (a battle scene of a Gaiden bank, or a game battle from Game
scenes, read only):
- a summary: the enemies on the field (their level range and mean, all their HP), reinforcements, allies, the units
  not needed for victory (barrels and other slots with flag 0x40), those kept off the field; the force's places and
  guests; the base battle and where victory, defeat and retreat lead;
- every unit in table order: its number in battle events (0x80 on), its name in the script (`cast NAME = unit
  0x..`), the monster with its map sprite, level, HP, MP, attack, defense, agility and move (its record:
  `tools/monsters`), cell, facing (slot +16 bits 5-7: north is +z), whether it is on the field, and under it its AI in
  words (the scene's preset or the base battle's orders and slot flags) and what it holds (slot +6). A boss mark for
  slot +16 bit 4 (the default-target search skips it). Click a unit to select it on the map (centred) and in the
  inspector, where its settings are;
- the force's places in table order (and guests by name), each selecting its slot;
- the script's battle events (on battle start, after each action, when NAME falls, on victory, on defeat, named
  events): click one to go to it in the script.

It follows the map: any change to a unit (its monster, cell, AI, reserve, ally) shows there. A unit holding a monster
the bank lacks is marked: the build refuses the battle until it is replaced or added to the bank.

**Facing and the force's places** (9 Nov 2026, the inspector):
- **faces** on any slot: monsters, added monsters, the force's places (scene.json `"facing"`: north, north-east ...
  north-west or 0-7; slot +16 bits 5-7). X012 gives a force member its place's facing too (0x06074CD0).
- **take this place away** on a force place (`"remove": true`): the build sets its x to -1, which X012 skips without
  using up a member, so one fewer member fights and the later ones move up a place.
- **+ place** (the Battle tab): one more place beside the last, 12 at most. The table's next unused place (x = -1;
  most S3 battles have 12 places, the first battle uses 5) gets a cell (`"slots"` x, y); a table with none left gets a
  new one after its slots (`"add"` `{"table", "force": true, "x", "y"}`, a copy of its first place). Drag it where it
  goes; Remove puts an unused place back.
- Unit numbers (0x80 on) now skip monster slots without a cell, as X012 does (0x06074EC0): S2's X1BTL209 and S1's
  X1BTL128 have such slots, and names in battle events after them pointed at the next unit.

Checked in Beetle (`scenes/test_battleplaces`, bank 4 scene 7, a force of six): Julian on place 1 facing south,
Gracia on place 3 (place 2 taken away), the others on places 4, 5 and the new place 6, the sixth member in reserve;
unit 0x80 started facing east. While a game runs, `/api/run/units` gives the battle's units on the field (cell,
facing angle, table, side, HP) every 60 frames.

## Stepping and examine events (build 80)

- `on step 12,8:` runs when the player steps on the cell (several cells: `on step 12,8 13,8:`), every time
  unless the head says otherwise: `on step 12,8 if not flag F_SEEN:` runs while the flag is clear (set it in
  the event to run it once). `examine 14,9:` runs when the player examines the cell with the field menu's
  INSPECT, facing it. Both are for rooms.
- On the map (the "exits/events" layer) the script's step cells are green and its examine cells violet, the
  selected event's brighter; right-click a cell for "on step" / "examine" (a new event at the end of the
  script, with a line to type over) or "go to the event" when it has one.
- The build gives each event a free id of its type (1-15: no game scene uses 0) and paints its cells into the
  scene's own copy of the map; a cell may hold no other event, except the faint type-5 cells (they only preload
  a door's files, and the doorways of many rooms are full of them). `scenes/test_cells` has one of each
  (checked in Beetle).
- Run in game now patches a scene's own map into the image too (before, only its code: map paint and these
  cells needed a full rebuild to show).

## The shortcut column (build 80)

- A narrow column right of the script has a link on the row of each line that names something: `[go to scene
  S entry E]` opens that scene in a new tab (a compiled scene of the bank, else the game's scene read only; a
  portal 0x1C0+ resolves through campaign.json to where it leads: `[go to scene 0x1D1 entry 1]` -> S3's title);
  a flag opens the Flags list; a cell `X,Z` in a direction marks it on the map; `cast Boss = unit 0x85` selects
  that monster's slot; `[room event ...]` opens the room's events. The page also opens a game scene from its
  address: `/?game=bank.row` (`/?scene=name` for a compiled one).

## The command palette (build 80)

- **Ctrl+K** (or the script bar's **All...**) opens a search over every example in the Help tab's tables:
  events, conditions and directions, found by their own words or their description ("heals" finds `[Boss
  heals]` and the HP directions; "shop" the shops). Arrows choose, Enter inserts it below the cursor as the
  snippet buttons do, Esc closes. It reads the Help tab, so new directions appear in it with their help row.

## The action bar (build 80)

Between the snippet buttons and the script:
- **Who**: the characters picked (double-click a portrait on the left; the Leader is always there). Click one
  to direct it, double-click for a line of theirs, x to drop it. The one chosen before is the other party for
  "walks up to", "turns to" and "face each other".
- **What**: says, walks / runs to (the cell last double-clicked on the map, else X,Z to type), walks up to,
  turns to, face each other, faces north / east / south / west, nods, shakes head, hops, jumps, jolts, appears,
  vanishes, joins, camera follows, and the twelve emote balloons with the game's own pictures (captured from
  the game by `tools/editor/emote_icons.py` into WORK/editor_cache/emotes; without them the buttons show
  symbols). Each button writes its line below the cursor, as the snippet buttons do.
- Emotes go by name in the script: `[Kate emotes heart]` (surprise, sword, shield, flag, heart, silence, idea,
  question, sweat, anger, angry, blush; numbers still work). The map shows the balloon's picture during
  playback.
- Every button of the snippet bar and the right panel's tabs explains itself on hover.

## Directing the camera (build 80)

- **The camera on the map** (the "camera" layer): at the time in the timeline, the screen's ground area (the
  dashed shape: narrow near the camera, wide far away), the way the screen faces (the arrow at the point it
  looks at), and the camera itself with its direction ("camera 101° east"). A room starts as the game starts
  it: yaw = the arrival point's angle + its camera value + 0x800 (S3 scene 78: entry 1 looks 101.25°, entry 2
  281.25°, both as in Beetle), 28° down, 16 cells away.
- **The Camera button** (map bar) turns on the camera tool. Click the map: `[camera pans to X,Z over N]` at the
  caret; drag: a `together:` of the pan and `[camera faces DEG over N]`, the way you dragged (5° steps). The bar
  turns the view 45° either way, faces it north, east, south or west, tilts it (10° steps), zooms it (4 cells),
  puts it back to normal (16 cells, 28° down), follows the selected person, shakes it; "over" sets the frames.
  While the tool is on, the map shows the camera at the script line the caret is on, and the bar says it in
  words ("looks 45° (north-east), 28° down, 16 cells away, following Leader"). Shift+drag still pans the map.
- Right-click on the map also offers "camera faces N° (toward here)".
- The directions (screenplay): `[camera faces north|east|south|west|DEG over N]` (absolute: 0 looks north, up
  the map; 90 east), `[camera turns DEG over N]` (relative), `[camera tilts up|down DEG over N]`,
  `[camera zooms to CELLS over N]` (16 is the normal view), `[camera pans to X,Z over N]` (a timed pan),
  `[camera shakes N]` / `[camera stops shaking]`. Turns, faces, tilts and timed pans run in `together:`
  blocks; a zoom blocks (it eases the distance frame by frame). `scenes/test_camera` uses them all
  (checked in Beetle, unified127 preview).
- The view area is drawn on flat ground at the target's height (hills and walls aren't taken into account),
  with the field of view measured in the game: about 37° across and 25.5° high.

## Game scenes, the Monsters popup, portraits (build 79)

- (build 80) Calls into the modules that load over 0x06078000 are named by the one the scene loaded
  (`weapon_shop`, `item_shop`, `blacksmith`, `party_screen`, `hq_advisor_menu`, X033's), where they used to read
  as X033's (`set_class(0x56, 6, ...)` for a weapon shop); 1ST's loaders read `file_load` / `load_wait`. Under
  an event, `-> in a script:` lines give the screenplay's way to do the same: `[Keeper opens the weapon shop
  6]`, `[Smith opens the forge, face 0x118]`, `[room event examine 1]` from a scene on that room. Room people
  (actor 61 and up) are named by the room's labels, not by the character with that number.
- **Game scenes** (header, or the scene picker's last entry): opens any scene of the game (Scenario 1, 2, 3,
  the Premium Disc) read only, as a template. The map shows its people, arrival points, exits, chests and battle placements (click to read
  them); the script panel holds an outline of its events (`tools/scenes/outline.py`): its exits with their
  conditions, then each event (scene start, talk and examine handlers, a battle's numbered slots, the
  functions they call) as the engine calls it makes, with constant arguments and its lines as text
  ("Narrator: ..."). The outline reads the code in a straight line, so both sides of an `if` follow each
  other; it skips the literal pool after an unconditional jump, and outlines code that nothing in the header
  or talk table reaches (tasks, callbacks, table entries: "code at 0x...") under its own heading. An event
  with nothing to name says what is there: "nothing here: returns at once" (the game's way of having no
  handler: many battles have no defeat or egress event, rooms without a start event), or "no engine calls
  or lines" with its size and the addresses it reads and writes; a called helper like that is noted on its
  call line instead of a section of its own. A room's header slots 6 and 7 aren't events: they hand X022 the
  scene's own objects by id (X022 slots 75-82). A game
  scene is read only: its script takes no typing, drops or inserted cells, its settings show locked.
  **New scene from this** opens New scene on it (a battle as a mixed bank's battle).
- **Monsters** (header, or "Monsters of the bank..." on a battle slot) opens the Monsters page as a popup
  over the editor; closing it reloads the battle's bank monsters.
- **Portraits**: a monster card shows the monster's status portrait (its scenario's FACE64M through its
  X017 list), or the one the game makes from its battle figure (dashed) when it has none. Roster
  characters in the cast take theirs as the game does (patches/sf3x/ROSTER.md): their `portrait`, else
  their `face`, else their look monster's status portrait, else one made from that monster's figure, else
  (no look monster) their base character's, in the build's order (a later tier keeps tier 0's look unless it
  names its own; `"look": "base"` means none). The cast's pictures renew when characters_ext.json changes. 15 roster characters now carry the portraits S3's own status table names
  for them (Kudan, Fiale, Dessheren, Basanda, Goriate, Defenda, the three Yashas, Stella, Braff, Melinda,
  Domaric, Shiraf, Arrawnt). Abdark's own portrait is only on the Scenario 1 disc (FACE64M entry 20), which
  the game can't show for a roster character yet.

## Objects: chests and barrels (build 79)

- **Chests** (any scene): the map shows the base map's chests (brown) and the scene's (light brown)
  with what they hold; the arrow is the side their front faces. **+ Chest** adds one where you last
  double-clicked (the next free flag from 0xE00); drag to move. The inspector picks the item (the
  merged item table) or gold, the flag, the facing, locked (only monsters open it) and the cell; a
  base chest can be taken away. The "chests" box hides the layer. In the game, rooms open a chest
  with the field menu's INSPECT facing it, battles with the command menu's INSPECT from the next cell.
- **Barrels** (battle scenes): **+ Barrel** adds the bank's barrel (monster 0x5F; add "S3:0x5F" or S1's
  Barrel to the bank first) with a flag; the inspector gives it an item. Added monsters can hold an
  item too.
- Changing a base chest writes `{"base": id, ...}` into scene.json; the build gives the scene its own
  copy of the map with the cells (scenes/README.md "Chests and map edits").

## Painting the map (build 79)

The **paint** picker in the map's toolbar turns the map into a canvas; left-click and drag paint,
Alt+click puts back the map's own value, Shift+drag pans, the bar's Clear drops that tool's edits. The
edits go into scene.json `"map"` and the build gives the scene its own copy of the map
(`tools/mpd/mpd_edit.py`); the base map is never changed.
- **terrain**: 16 swatches (no entry, grassland, dirt, forest, mountains, water, sand, enemy-only,
  force-only, ...). In a battle the cells show what they cost a movement type (move points and land
  effect, from the battle file's table; pick the type in the bar). The map's edge can't be painted (the
  game blocks it). Rooms walk by their walls, so terrain only matters in battles.
- **slopes**: the steep-step flag (a walking unit may climb more than 9 or drop more than 17, in 1/16
  cell, only between two cells that both have it).
- **heights**: raise, lower or set the corners you click or drag over (1/16 cell); the numbers show the
  corners near the cursor, edited ones in yellow. The ground mesh, the walk heights and the light follow;
  trees, houses and decks (models) keep their own height.
- **textures**: the map's own textures as a palette (only those a tile may use); flip H/V, turn (maps
  that allow it); Ctrl+click picks the tile under the cursor. Painted tiles show on the map. Rooms and
  towns have no tiles (their floor is a picture), and ship decks are models above the tiles.
- **event cells**: exits, step-on and examine cells with their id (an exit needs a link for its door;
  chests have their own tool).
- **copy from a map** (15 Nov 2026): a panel over the map shows a map from above, this map or any map of the four
  discs (the Maps page's list); drag a box on it to copy its cells, then click the map to paste them, the box's
  middle on the cell clicked (a dashed outline shows where). From another map only its **shape** comes: corner
  heights, terrain, slopes (each map has its own textures); from this map its **textures** too. **Event cells**
  only with their box ticked. Map models (trees, houses) don't come. The bar turns the copy a quarter left or right
  and flips it; its heights are moved to this map's ground where the box lands (the mean of the box's edge) unless
  "match the ground" is unticked, plus an offset. A quarter turn of textures needs a map that turns tiles. Drag the
  panel by its title; hiding it keeps the copy. Each paste is one undo step.

## Maps (`/maps`)

Every map (MPD) of the four discs: 98 S3, 109 S1, 119 S2, 15 PD (341; 332 are on the merged disc). A
scene names its map in its row as `"mpd": "S1:TURI00.MPD"` (stable when the ports are rebuilt); the build
resolves it through the port's file map, and a map the merged disc lacks (9, which no ported scene used)
is copied from its source disc and converted as the ports convert theirs (S3 header layout, S1 streaming
models, no S1 tint or back-light) as an added file `_ZMnnnn.MPD`. A map's merged-disc file id is S3's
own or the port's (`WORK/port/<tag>bank/scenes.json` file_maps); the rows of every bank that use it are
listed with their place names, as rooms or battles (S3's battles are mostly fought on town maps). Thumbnails
are rendered on demand (`WORK/editor_cache/maps/<key>/thumb.png`); the scene editor uses the same renders.

- Click a map: its rooms (click one: a new scene on that room, with its people, scripts and doors) and
  battles. **New scene on this map** works for any map on the merged disc, battle maps and unused ones
  included: a Scenario 3 scene on S3's empty room X1A_RM02 (row 79: no start event, people, talk entries
  or doors) with the map in its row (scene.json `row: {mpd: "TAG:NAME.MPD"}`), one arrival point on the walkable
  cell nearest the middle of the map's ground (terrain other than no entry / air / can't stay), and no
  doors yet (`links: []`).
- In the scene editor such a scene has its own **arrival points** (scene.json `entries`, world units):
  drag them, "+ Arrival" adds one where you last double-clicked, the inspector sets id / X / Z / facing.
  **Doors** (Settings): every exit of the map's event grid (type 1) with the scene and entry it leads to;
  set ones become `links` (the scene's own warp section) and `doors` (the door sound). Each door can also lead
  somewhere else **until a flag** is set (build 80: a first visit, a cutscene scene on the way out): the guarded
  link goes first in the warp section, as the game's own guarded moves (`"until": "0xFBB"`; the campaign map and
  the Flags list show it). Checked in Beetle (`scenes/test_door`, scene 204): exit 5 led to test_story while flag
  0xFBB was clear and to the room's own 74 entry 5 once it was set.

## Monsters and Gaiden banks (`/monsters`, the editor's Monsters popup)

Every monster of the four discs (`tools/monsters/monsters.py`: 212 S3, 142 S1, 191 S2, 212 PD) in one list
(build 79): a card with its status portrait and one sprite (its map sprite, else its battle figure;
rendered from the player's discs into `WORK/editor_cache/monsters`), level and stats, its scenario (with
the scenarios that have an identical copy: "hide identical copies" folds them), spells, movement type,
what it is weak to (red) and its weapon's bonus (green); badges for ids S3's code treats specially and for
combat models only that scenario has. Sort by name, scenario and id, level, HP, MP, attack, defense,
agility, move or luck (the arrow flips the order); the scenario chips and the search (name, id, spell,
item) narrow it; the trait chips filter (all that are on must hold): casts magic, flies, holds items, own
portrait, S3 treats specially, weak to / bonus for each weapon kind (Sword, Lance, Axe, Bow, Magic, Holy,
Demon, Vandal), and weak to / resists each element. "Weak to" is what SF3Sync's engine does
(`docs/WEAPON_TYPES_AUDIT.md` 1.3): swords against an axe-holder, lances against a sword-holder, axes
against a lance-holder (from the effective types of the items it holds), bows against flyers, and rods,
ankhs, wands and vandal weapons against the ids in S3's X013 lists (undead and demons for Holy, golems and
sorcerers for Demon, beasts and dragons for Magic, Bulzome's priests for Vandal). Every bank checks those
lists by the monster's own id, so an S1 or S2 monster whose id S3 gives to another creature gets that
creature's weaknesses (S1/S2's Golem 0x1F shows weak to Holy). The right panel edits a mixed monster bank (banks 4 and 5,
`scenes/banks/*.json`, `docs/MONSTER_BANKS.md`): its name, the scenario number it runs as (the battles'
placement table and force), its leader, its battle flags (its own, so Gaiden battles take any ids, or
shared with the scenarios for joint battles), test-only. Click a card to add or take out a monster;
**Save the bank** checks it by building its monster table and shows each monster's id in the bank
(gold: moved off its own id) and whether it shows S3's look. **New game** sets where the bank's new game
starts, who joins and whose initial info each starts with (S3's, or "S1:0"-style); **After its COMPLETE
save** sets Gabriel's question, the next stories (new-game portals, each with its line) and the flags
carried (docs/NEW_GAME.md Gaiden chapters).

**Scenes of a Gaiden bank** (New scene: pick bank 4 or 5): a room or a battle of any scenario
("from"). A battle scene opens on its battle map with the placement slots: blue squares are the force's
places, circles the monsters (their sprite; red when the monster isn't in the bank, which the build
refuses). Click a slot to give it one of the bank's monsters, for that slot or for every slot of that base
monster; drag any slot (monsters and the force's places) to move it; "not on the field" takes a monster out
(kept as a hidden reserve, so the other units keep the numbers the battle's script uses);
**+ Enemy** adds one of the bank's monsters where you last double-clicked (gold ring; it copies the AI
settings of the table's first monster). Settings has its victory, defeat and retreat exits. Check build compiles it with the ports;
Run in game enters the bank through its test portal (test_mixroom) and warps to the scene. The campaign
map shows a mixed bank as its own tab, from its new game's scene.

## The campaign map (`/campaign`, `tools/editor/campaign.py`)

A compiled scene's panel lists its **story flags** (build 80): each flag its script or C tests or sets, by name,
and for a flag it only tests, the compiled scenes that set it (links that open them), or "no compiled scene
sets it" (from the Flags list's index: `tools/scenes/flagindex.py`).

Every scene of every scenario and how the game moves between them, from the game's own data: each
scene's section of its warp table (doors and event exits of rooms; a battle's exit 1 victory, 2 defeat,
62 retreat; a move applies while its guard flag is clear, and guard flags 0x380 + battle id read "until
<battle> is won"), campaign.json's hand-overs and detours, and the compiled scenes (their room's doors and
their `go to scene` directions). Scene changes a scene makes by writing the scene number itself are not
in the tables and not shown (S3's scenes mostly change scene through exit ids, which are).

- One tab per scenario (S3, S1, S2, PD). Scenes are laid out left to right by distance from the
  scenario's new-game start; scenes nothing reaches follow below. Rooms blue, battles red, compiled
  scenes gold; victories green, `go to` gold, guarded moves dashed, detours dotted. Moves between the
  same two scenes are one line; "defeats and retreats" and "way back" (moves to earlier scenes) are off
  by default. Find (Enter) selects the first scene whose name, place or number matches.
- Click a scene: where it leads (with guard flags), what leads to it, hand-overs from it, compiled
  scenes on its room; "New scene on this room" or "Open in the scene editor".
- Click a move: "Insert a bridging scene here" makes a compiled scene on the destination room (or the
  source room) whose start event plays and then goes on to where the move went, and adds a campaign.json
  detour on the move (fires once; optionally only while a flag is set; test-only while the scene is, kept
  in step when the scene is saved). The scene's Settings tab has "Delete this scene": the folder goes to
  `WORK/editor_cache/trash` and its detours are removed. campaign.json is edited as text (its hand-written
  sections are kept as they are).

## Screenplay scripts (`scenes/<name>/script.sfs`, `tools/scenes/screenplay.py`)

```
# comments are whole lines
define F_MET = 0xFB1                 # a name for a number (#define in the C)
cast Piper = 77                      # a character id; `cast Guard = actor 63` for a room person

on enter:                            # the scene's start event (scene.json on_enter)
  if not flag F_MET:
    Piper (offstage): Wait...{pause} please.
      A second line in the same window.

      A blank line, then an indented line: a new page.
    [Veteran walks up to Leader]
    together:
      [Veteran walks by 0,-3]
      [camera pans to 19,37]
    ask:
      yes:
        [Piper joins]
      no:
        Veteran: Then I'll wait.
    [set flag F_MET]

talk to Veteran:                     # talking to a scene.json actor
  [Veteran turns to Leader]
  Veteran: The barracks are just ahead.

event warn_guards:                   # a named event; others `call warn_guards`
  ...
```

- Messages: `Name: text`; indented lines continue the window; a blank line before an indented line
  starts a page; `{pause}` pauses; other `{XXXX}` codes pass through. Messages in a row by one
  speaker (same options) are one `say_lines` (the portrait stays up). Speakers: scene actors,
  `Leader`, `Narrator` (no portrait), character names (S3's 0-59: string 0x13A + id of the dialogue
  bank; the roster's from `characters_ext.json`) or `cast` names. A character who isn't one of the
  scene's actors talks offstage: the window centred with their portrait, `char_face(c)` (sf3.h: X002
  slot 67, c + 60 x the character's promotion tier now; extension characters `EXT_FACE(c, 0)`). Options: `(offstage)`, `(face N)`, `(left)` / `(right)` (window side). The checker
  warns at more than 3 lines a page or 38 characters a line.
- Directions, one per line in brackets (cells: `X,Z`, fractional allowed; cell X is centred at map
  unit (X + 0.5) x 32):

  | Direction | SDK |
  |---|---|
  | `[A walks to X,Z]`, `[A runs to X,Z]` | walk anim, X022 33 (+ speed 0x40000 for runs), X022 34, idle anim |
  | `[A walks by DX,DZ]`, `[A walks up to B]` | relative; one cell short of B on A's side (longer axis) |
  | `[A turns to B]`, `[A and B face each other]`, `[A faces north / N]` | X022 42 / 43 / 44 |
  | `[A nods]`, `[A shakes head]` | anim 3 / 4, X022 37, idle |
  | `[A hops]`, `[A jumps]`, `[A jolts]`, `[A emotes N]`, `[A anim N]` | X022 39 (1 / 2), 40 + 32, 95, 36 |
  | `[A appears at X,Z]`, `[A disappears]`, `[A vanishes]`, `[A speed fast]` | X022 35, 35 off the map, 45, 29 |
  | `[camera follows A]`, `[camera snaps to A]`, `[camera pans to X,Z]`, `[camera turns DEG over N]` | X022 49 (1 / 0), 53 + 54, 56 + 57 |
  | `[camera faces north / DEG over N]`, `[camera tilts up/down DEG over N]` | X022 58 (yaw to) + 57, X022 56 (pitch) + 57 |
  | `[camera pans to X,Z over N]`, `[camera zooms to C over N]` | X022 53 (stop following) + 55 + 69 (timed move), then N frames; the view block's distance (*0x0603CA80 + 4), eased each frame |
  | `[camera shakes N]`, `[camera stops shaking]` | X005 36 (N world units, 0 = off) |
  | `[wait N]`, `[fade in]`, `[fade out]`, `[flash]`, `[music N]`, `[sound N]` | X022 0, 1ST fades, X022 73 + 74, 1ST 0x060128E8 |
  | `[A joins]`, `[A joins at level N]`, `[give N]` | `recruit` (SF3X creates an extension character first), X022 13 |
  | `[set flag F]`, `[clear flag F]`, `[go to scene S entry E]` | X002 13 / 14, `goto_scene` |

- Blocks: `together:` (directions started at once, then waited for: walks, camera pans, gestures,
  emotes, waits), `if flag F:` / `if not flag F:` / `if $ <C expression>:` with `else:`, `ask [A]:`
  with `yes:` / `no:` (the actor, default the leader, nods or shakes its head). `call EVENT` runs
  another event's body inside this cutscene, `stop` ends the event, `$ <C>` is a line of C.
- Every event runs in a cutscene. `on enter` runs before the engine fades the scene in, so its
  cutscene (and a fade-in) starts at the first thing shown; an `on enter` that shows nothing (a flag
  already set) leaves the scene as it was. The compiled form: each event is `<name>_body(int *cs)`
  plus a wrapper that brackets it (`on_enter`, `talk_<actor>`, the event's name).
- Scene actors showing a character (sprite 0-59) aren't in the scene's load-time actor table (the scene
  would stall: ENGINE_NOTES "Characters standing in a field room"): the scene start loads their field
  sprite sets after the room's sheet (X022 slot 4; the full sets if they all fit below 0x290000, else
  the small ones; the build stops if neither fits) and adds them (X022 slot 9), before `on enter`.
- `build_scenes.py` compiles the script after `text.txt` and the C sources: its messages follow the
  text file's (`MSG_sp_<event>_<n>`), its start event becomes `on_enter` (scene.json must not have
  one too) and its talk events join `talk`.

## Not yet / to check

- What the game's own scenes do that compiled scenes can't yet (battle events, stepping and examine events,
  movement scripts, names in lines, placed windows, colour fades, counters...), counted over all 576 game
  scenes, with a suggested order: `docs/SCENE_GAPS.md`.
- From the survey (`WORK/runs/research/editor_ux.md`), still to build: test profiles for Run in game beyond
  the assume box and the force (levels, a saved set of facts), a "changed from the original" overlay with
  bulk revert. Built in build 80: the AI and reinforcement overlays, the assume box and force for runs, the
  live flag line, the command palette, story flags on the campaign map.

- Facing: angle 0 faces +z, 0x4000 +x, 0x8000 -z, 0xC000 -x (checked: S3's arrival points face away
  from their doors, 95 of 125 next to a door). `north` is +z, up on the editor's map; the in-game
  camera looks from its own side, so screen directions differ.
- The emote icons (0, 4-11) are unverified; the camera's view area is measured (build 80) but drawn on flat
  ground; the timeline's
  timing is an estimate (walking 16 frames a cell, 8 running; messages by length).
- Battle scenes as bases and the battle editor are next (`ROADMAP.md`); the campaign map doesn't yet show
  moves between banks as links (they are listed on the scene). In
  ported banks: `(face N)` takes S3's face numbering (the bank's own is not mapped yet), room people show
  no portraits in the editor, S1 rooms with conditional people refuse new actors (S1 numbers them by
  who is present), and links into a ported room's doors (`rows` / `from`) are bank 0 only.
- Room people (NPCs) have no portraits in the editor (their dialogue faces are KAO files, not decoded
  yet); roster characters can't stand on the map until they have field sprites.

Checked (17 Oct 2026): `scenes/test_onmap2`, on S1's MGMA00 (not on the merged disc: added and
converted by the build), loads in Beetle (unified105): a lava cavern, the leader speaks. `scenes/test_onmap`, a scene on S1's battle map TURI00 ("FSS Suspension
Bridge", no room uses it) made with "New scene on this map", played in Beetle (unified104): the leader
stands on the cliff top beside the bridge and speaks. A bridging scene made from the campaign map on S3's move 50 -> 44 (Destonia
Harbour -> Flagship Church) played in Beetle when the move was taken, in a normal and in a
single-scenario game (build 77), and went on to 44 entry 1; deleting it restored campaign.json byte for
byte. `scenes/test_s1room` (S1 bank scene 173 on X1BAL_1) in Beetle (unified103 and
the editor's image): bank 1 has 174 rows, the portal and warp reach it, Synbios (the S1 leader) speaks
by the leader with his portrait and Masqurin offstage with hers, the Guard stands in the room, exit 1
leads to S1 scene 58 entry 2. `scenes/cast_demo` (scene 191) in Beetle (unified102): Synbios standing in
the room (his full sprite set at 0x243800) speaks with his portrait and walks up to the leader;
Masqurin speaks offstage with hers (char_face); Garvin without one (no dialogue face yet); the leader
with Julian's. Before the scene-start load, the same scene stalled on a black screen.
`scenes/play_demo` (scene 190 on S3 row 78) compiled (1,152 bytes) and played
in Beetle (unified99): the six messages in order, walk-up and face each other, the walk and camera
pan together, Yes branch, flag 0xFB0 set, no fault.
