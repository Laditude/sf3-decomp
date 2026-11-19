# Scene compiler (design draft, 12 Oct 2026)

Goal: write new scenes for the unified campaign — recruitment scenes, rewritten or new dialogue,
new events, towns and battles — as source files in the repository, built into scene files the
engine loads like its own. Nothing from Sega's data is needed to build them; they only call the
engine on the player's disc.

## 1. What a scene file is

A scene (`X1*.BIN`) is SH-2 code and data loaded at 0x0605E000 when the game enters its scene-table
row. It starts with 12-byte header slots: most are stubs the engine calls at fixed moments
(initialise, every frame, talk to an NPC, battle start, before a turn, after an action, victory,
defeat…), some are data pointers (NPC tables, warp table, battle placement tables and side masks).
The code calls engine functions through the export tables at the start of the resident modules
(X002, X003, X005, X008, X022 in the field, X012 in battle, X033 for joins…). Its dialogue lives in
the row's X5 text bank, by message id. Detail: `PORT_S2.md`, `BATTLE_TABLES.md`, `TEXT_BANKS.md`.

## 2. Approach: C with an engine SDK, plus a script layer

The SH-2 toolchain that builds SF3X (`Toolchain/sh-gcc-14.2.0`) can build scenes too:

- **`scenes/sdk/scene.h`** — the engine API: one inline wrapper per export (dialogue, choices,
  actors, camera, fades, flags, items, force, battles, scene changes), with names and argument
  meanings from the export census (`SCENE_API.md`, being researched), plus SF3X's cart API (force
  context, silent EXP and promotion, `FORCE_CONTEXT.md`).
- **`scenes/sdk/scene.ld` and a header source** — link at 0x0605E000; the header's slots are
  filled from a table in the scene source (`SCENE_HEADER(.init = ..., .talk = ...)`), unused slots
  get the engine's default stubs. Field and battle headers differ (battle: 40 slots on S3's
  engine, with placement tables and side masks).
- **Dialogue** — written as text next to the code (`scenes/<name>/text.txt`: one message per id,
  with speaker and portrait markers); `tools/text/x5encode.py` builds the X5 bank (S3's shared
  part plus the scene's own messages) and a header of message-id constants for the C code.
- **Battles** — placement tables, sides and masks, AI orders and required units from a JSON file
  (`scenes/<name>/battle.json`), checked against the 0x1022-byte table layout.
- **Build** — `tools/scenes/build_scenes.py` compiles every scene, encodes its text, and adds
  scene-table rows (`scenes_ext.json` for bank 0 or a bank's rows) so portals, warps and debug
  scene select reach them. The files go on the test disc like ported ones (`build_unified.py`).
- **Actor numbering by bank** — all compiled scenes so far are rows of bank 0, where every record of
  an actor list takes an id (61, 62...) whether its condition flag lets it appear or not. A scene
  given a row in the S1 bank would get S1's numbering instead (`cart/objects.c s1_list`, build 66):
  an NPC whose condition fails takes no id, so the ids of the NPCs after it move down by one.
- **Script layer, later** — a small text format for the common cases (say, ask, move, join, give,
  fight) that generates the C. Recruitment and dialogue-only scenes won't need any C.

Why C first: everything the engine does is reachable on day one (the same calls the game's own
scenes make), the compiler checks types, and sh-gcc's output is small enough for the 0x0605E000
area. The script layer then covers the everyday cases without limiting what a scene can do.

## 2b. Built so far (12 Oct 2026)

Version 1 works on top of an existing S3 scene (see `scenes/README.md`): the base scene's file keeps
its own code and tables (Sega's per-scene framework: NPC scripts, map objects, its events), and the
build appends the new scene's compiled C after the base file and the memory the base uses past its
end, then re-points the header:

- field scene header (12-byte slots; `docs/SCENE_API.md`): 0 init, 1 talk table, 2 warps, 3 actor
  placement, 4 entry points, 5 scene-start event, 6/7 scene-object lookup, 8 place-name list;
- talk table: 12-byte entries {u32 key, u16 condition flag (0xFFFF = always), u16 0, u32 action}
  ended by key 0xFFFF0000. Key < 0x10000 = actor id; action = a message id or a handler address.
  Other keys are map interactions, treasure (action 0x01000000 | item) and the HQ member entries
  (0x0101xxxx). X008 copies the pointer to 0x06023AA0 + 16 at scene start;
- actor placement: 24-byte records {s16 code (≤ 59 = that character, else a sprite id), u16
  condition flag, u32 object script, fixed x, y, z, u16 angle, u16 0}, ended by code −1; non-character
  actors get ids 61, 62… in order;
- scene-start events run before the engine fades the scene in.

Checked in the emulator: a new scene (170) from an Aspia castle room with an added NPC, whose
scene-start event says new dialogue, asks Yes/No and makes Leon join (flag set, force value 3).
The talk-table binding has the format of the base scene's own entries; walking the leader to the
NPC by script was not automated.

## 3. Milestones

1. **Scene API names**: done (`SCENE_API.md`).
2. **Hello scene**: done (test_recruit, scene 170).
3. **Recruitment scene**: done for talk, yes/no, flag and join; silent level set and the post-battle
   recruitment check (count surviving monsters of a type) still to add.
   **Join messages (build 42):** `recruit(chr, level)` (sf3.h) creates an extension character's record
   (scene API 8, `create_char`) when it is empty and joins with X022 11's message and jingle. Checked
   with `scenes/test_joins` (scene 172, test portal 0x1CA): Leon, Garvin, Piper (monster look), Yasha,
   Varlant and Dongo each show "{name} the {class} joins the force!" with SF3X's names and classes.
   Joins after a battle: the victory handler runs with X012 loaded (X022's message can't run there),
   so a join rule with `announce_flag` (characters_ext.json) creates the character and sets that flag,
   and the next compiled scene calls `recruit()`.
   **First post-battle scene (build 44):** `scenes/masked_mage` (173, on the harbour, S3 row 49). A
   conditional detour (`campaign.json`, `CAMPAIGN.md` Detours) sends battle 2's move to the harbour
   there only when Piper's rule held; the scene shows the lines and the join in one cutscene and ends
   with `goto_scene(49, 5)`, where S3's own after-battle talk plays. New SDK calls: `goto_scene`,
   `say_face` / `say_face_keep` / `say_face_lines` (a portrait that isn't the speaker's, or `NOBODY`
   for a centred window), `EXT_FACE(chr, tier)`. Checked in Beetle.
4. **Edited dialogue in an existing scene**: replace or add messages in a ported or S3 scene's bank
   (message ids stay stable for its code).
5. **Battle scene**: a small map with a placement table, sides and a scripted victory condition;
   then a battle with a temporary force (force context API).
6. **Script layer** for the common cases.

## 4. Open questions

- Dialogue banks are 64 KB (`TEXT_BANKS.md`): a new scene gets its own bank; editing a busy
  existing bank may need a second one.
- New maps (MPD) and sprite sheets are out of scope for now: new scenes reuse existing maps and
  sprites (S1/S2/S3/PD), which covers recruitment scenes, events and most new battles.

## 5. The compiler's side of the 17-19 Oct engine checks (moved from ENGINE_NOTES, 19 Nov 2026)

The scene compiler's and the screenplay's side of the engine checks of 17-19 Oct 2026 (test scenes, screenplay
behaviour, build_scenes); the engine facts stay in `ENGINE_NOTES.md` ("Work RAM and other October findings").

### Characters standing in a field room (17 Oct 2026)

- The scene builder loads its character actors' sets after the room's sheet at scene start and adds them (`build_scenes.char_sprites`, `scene_chars`).

### Sprite modes (X022 41)

- Checked with a temporary test in test_rig.

- Not in the screenplay: `[A tints X]` covers recolouring.

- The half-transparency test: test_colour, the veteran.

- Half-transparent sprites are not offered by the screenplay.

### The camera rig; camera timing

- So the screenplay passes half (pans, rig moves, turns, faces, tilts now take N frames). Test scene: `scenes/test_rig`.

### Idle scripts for room people

- With field 30 = 1, scene actors with a still / wander / look / pace script (build_scenes idle_script) moved as S3's do, during a cutscene and after (scenes/test_moves). The screenplay keeps an actor's first script each event and sets it back at the event's end (X005 slot 5): the wanderer walked a path in the event and wandered again afterwards.

### Arcs and exact landings

- The screenplay's sp_leap and sp_lift do this; checked in scenes/test_moves.

### A monster on the force's side

- scene.json's "ally" sets slot +17 to side 0.

### Reinforcements in compiled battles

- The screenplay line was `[Spare arrives]` in `when Lead falls:`.

### Object scripts for paths, gestures and height

- Test scene: `scenes/test_moves`.

### A battle's field around its combat scenes

- `scenes/test_colour`, `scenes/test_story`.

### Captions, message values, portraits

- Test scene: `scenes/test_text`.

### Emote balloons

- Captured from
  `scenes/test_emotes` by `tools/editor/emote_icons.py` (the editor's emote icons; game pictures, kept in
  WORK/editor_cache/emotes).

### The field camera

- Test scene: `scenes/test_camera`.

### A scene number without a warp section keeps the player in the room

- Compiled scenes at new numbers (170+) had no section of their own: since
  17 Oct 2026 build_scenes copies the base room's section under the new number (play_demo, scene 190:
  exit 5 -> scene 74 entry 5, checked in Beetle).

### Facing angles

- The screenplay's north / east / south / west are +z / +x / -z / -x (`tools/scenes/screenplay.py`;
  the editor's map draws +z up).
