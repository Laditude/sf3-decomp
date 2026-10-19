# What the game's scenes do that compiled scenes can't yet

A review (18 Oct 2026) of what it takes to rebuild the game's own scenes with the scene editor and the
screenplay language. Method: the event outlines of all 576 game scenes of the four discs
(`tools/scenes/outline.py`, the editor's Game scenes), counting each engine call the scenes make, by the names
in `docs/SCENE_API.md`. "1,703 / 191" means 1,703 calls in 191 scenes. Engine plumbing (sprite loading, tasks,
graphics set-up) is left out: the build does that.

Already covered: messages (speakers, offstage, sides, face numbers, pages, pauses), walks and runs, turns and
facing, nods, head shakes, hops, jolts, emotes, animations, speeds, appear / vanish, the camera (follow, cut,
glide and timed pans, turns and compass directions, tilt, zoom, shake: build 80), fades to black, the white
flash, waits, `together:` blocks, flags, Yes/No questions, joins, items, music and sounds, scene changes,
chests and barrels, map painting, battle placements; and since build 80 cell and battle events, captions,
values in lines, portraits, screen and sprite tints, counters, force membership, items to a person, gold,
healing, the room's music, camera speed, paths, gestures, leaps, placing at once, room people's idle behaviour
(still, wander, look, pace), enemy AI (presets, patrols, script switches), reinforcements, allied monsters, rounds and
unit HP in battle events.

## 1. Events: where a scene's code runs

| Missing | In the game | What it's for |
|---|---|---|
| ~~Battle events~~ | of 124 battles: after every action 118, victory 91, before deployment 90, battle init 77, before a unit's turn 71, after deployment 70, egress 69, defeat 67, battle start 17 have code | **Done (build 80):** `on battle start`, `after each action`, `when NAME falls`, `on victory`, `on defeat`, units by `cast NAME = unit N`, `if NAME is dead/alive`, `[the battle is won/lost]`. AI orders per monster (presets in the editor) and `[Boss attacks]` / `[Boss takes orders N]` (build 80). Reinforcements: `"reserve": true` slots and `[Name arrives]` (build 80). Rounds and HP: `if round is ...`, `if Boss's HP is below half:`, `[Boss heals]`, `[set Boss's HP to N]` (build 80). Still to do: other stats (`get_unit_record` 3,620 / 207, `unit_recalc` 133 / 65), a changed victory condition beyond ending the battle from an event. |
| ~~Stepping on a cell~~ | 1,119 handlers | **Done (build 80):** `on step X,Z:`. |
| ~~Examining a spot~~ | 176 handlers | **Done (build 80):** `examine X,Z:`. |

## 2. People and objects

| Missing | In the game | What it's for |
|---|---|---|
| ~~Movement scripts~~ (build 80: paths, looks around, spins, shrinks, grows, rises, sinks, lands, drops in, leaps; idle wander / pace / look for room people, thrown with a spin) | `actor_run_script` 2,523 / 234, with a target 998 / 71, with an argument 692 / 35 | Canned motion: paths of several legs, spins, jumping in place, falling, being thrown, flying. The screenplay has one move at a time. |
| ~~Placing a group at once~~ (build 80: `[A stands at X,Z facing DIR]` lines in a row; scene.json actors take a `cond` flag to be there only while it is set or clear) | `cutscene_start` 409 / 254, `actors_add` 149 / 99 | A new arrangement of everyone for the next shot (a cut), or a group walking in. `appears at` places one person. |
| ~~Tints~~ and poses (build 80: `[A tints X]`; sprite modes still to do) | `actor_tint` 43 / 8, `tint_begin/end` 10 / 7, `actor_sprite_mode` 163 / 53 | A darkened or coloured sprite (ghosts, shadows, a hit flash); sprite modes (meaning not known yet). |
| **Map objects** | `obj_create` 80 / 46, `mapobj_get` 28 / 14, `obj_set_pos3` 64 / 13, `obj_run_script` 62 / 16 | Doors opening, things moving or falling, effects placed on the map. |

## 3. Messages and portraits

| Missing | In the game | What it's for |
|---|---|---|
| ~~Names, items and numbers in a line~~ (build 80: `{leader}`, `{Kate}`, `{item X}`, `{number X}`, `{class X}`, `{spell X}`, `{place X}`) | `msg_arg_set` 1,880 / 206 | "{name} the {class} joins!", "You got the {item}", "{number} gold". The value is set before the message (types: unit name, item, class, spell, number, location, special, friendship). Raw codes (`{0011}{0015}`) already work in a script line; nothing friendlier like `{Synbios}` or `{item Medical Herb}` does yet. |
| ~~Windows at a place on screen~~ (build 80: captions at the top, bottom, centre or `at X,Y`, kept open under people's lines with `stay`) | `msg_window` 1,703 / 191, `windows_close_all` 1,069 / 144 | Captions and narration in a box at a chosen place, a window kept open while something happens, titles. The screenplay places windows left, right or centred. |
| ~~Portraits without a message~~ (build 80: `[show portrait X]`, `[hide portrait X]`) | `portrait_open` 297 / 93, `portrait_close` 244 / 87, `portrait_preload` 296 / 48 | Two faces shown at once, a face held on screen during a moment of silence. |

## 4. Camera

| Missing | In the game | What it's for |
|---|---|---|
| ~~The camera rig~~ (build 80: `[camera is at / flies to X,Z height H]`, `[camera looks at A / X,Z]`, `[camera rig off]`) | `camrig_bind` 330 / 136, `camrig_start` 193 / 130 | Battle intros and sweeping shots: the camera flies along while looking at something else. |
| ~~Camera speed~~ (build 80: `[camera speed slow / fast / N]`) | `camera_set_speed` 447 / 148 | Slower or faster follows and glides. |

## 5. Screen

| Missing | In the game | What it's for |
|---|---|---|
| ~~Colour fades~~ (build 80: `[screen tint X]`, kept through fades by the base colour) | `fade_color` 340 / 78, `set_color_base` 42 / 9 | A red flash, dusk, a dream or flashback tint, fading to white. The screenplay fades to black and flashes white only. |

## 6. Story state

| Missing | In the game | What it's for |
|---|---|---|
| ~~Counters~~ and story values (build 80: `counter C = F`, `[add 1 to C]`, `if C is 3:`; scenario_var as `$` C) | `flagbyte_set/get` 308 / 62, 207 / 70; `scenario_var_set/get` 261 / 63, 256 / 63 | Counting (how many times, which answer), story stages beyond on/off flags. |
| ~~Who is in the force~~ (build 80: `if A is in the force:` / `in the reserve`, `[A leaves the force]`) | `force_nibble_get` 304 / 71, `force_nibble_set` 77 / 29, `force_list` 146 / 47 | "If Kate is with us", someone leaving or going to the reserve. |
| ~~Items to a person, the depot, gold~~ (build 80: `[give X to A]`, `[take X from A]`, `[send X to storage]`, `if A has X:`, `[give N gold]`) | `give_item_to` 34 / 12, `depot_add` 91 / 57, `remove_item` 25 / 13 | "Grace finds the Ring", items sent to storage when bags are full, taking an item away. `give` puts an item with whoever has room. |
| ~~Healing, music back~~ (build 80: `[heal the force]`, `[room music]`) | `force_heal` 83 / 23, `play_scene_music` 47 / 40 | Everyone healed after a battle; the room's own music back after a song. |

## 7. Scene kinds the editor doesn't make

Shops and the blacksmith: done in build 80 (`[Merchant opens the weapon shop 6]`, or a list of the scene's own;
`[Smith opens the forge]`; the game's lines copied into the scene's bank). Churches and HQs: a compiled
scene on one of the game's church or HQ rooms keeps that room's own events (the church counter, the advisor),
and `[room event examine 1]` runs one from the scene's own events (build 80). A church of its own on any other
room would mean rewriting the church template (16 rooms run one copy of it). The title and opening, Gabriel's
room: not made.

## Suggested order

1. ~~Cell events (stepping on a cell, examining a spot)~~: done in build 80.
2. ~~Battle events~~: done in build 80 (start, reactions, victory and defeat, AI, reinforcements, allies, rounds, HP).
3. ~~Names, items and numbers in lines; captions; portraits without a message~~: done in build 80.
4. ~~Movement scripts and group placement~~: done in build 80.
5. ~~Colour fades and tints~~: done in build 80.
6. ~~Counters, force membership, items to a person~~: done in build 80.
7. ~~The camera rig and camera speed~~: done in build 80.

## What's left (19 Oct 2026, end of day)

- Map objects: S3's 80 obj_create calls are nearly all prop sprites (obj_create(0x1000 | sprite): 0x186, 0x191,
  0x197...), which a scene actor with that sprite code already places; moving map models (X005 export 5) have no
  scene callers.
- Sprite modes (`actor_sprite_mode`): replace / gouraud / half-luminance, used around white flashes; `$ CALL2(X022(41),
  ACTOR_X, 1)` does it from a script. Half-transparency (0x42B) shows nothing over a room's VDP2 floor.
- Unit stats: done (HP, attack, defence, agility, move, luck, statuses). Victory and defeat are events.
- Enemy AI: presets, still, waiting for a flag, reinforcements, allies, mode switches from events. The slot's
  "favourite target" bit (0x10) and the four strategy orders are read from the code but showed no effect yet.
- Scene kinds: shops and the blacksmith anywhere; a church or an HQ on a church or HQ base room (its own events
  run, also from the scene's: `[room event examine 1]`). A church or HQ menu on any room would mean rewriting the
  church template or swapping the HQ text file in and out.
- The title, the opening and Gabriel's room: not made.
