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
chests and barrels, map painting, battle placements.

## 1. Events: where a scene's code runs

| Missing | In the game | What it's for |
|---|---|---|
| **Battle events** | of 124 battles: after every action 118, victory 91, before deployment 90, battle init 77, before a unit's turn 71, after deployment 70, egress 69, defeat 67, battle start 17 have code | Boss lines when the battle starts, reactions when a unit falls or is hurt, reinforcements, a changed victory condition, the scene after the win. A compiled battle keeps its base battle's own events and can't add or change any: the build doesn't compile a script for battle scenes. Needs events (`on battle start:`, `after each action:`, `when Boss falls:`, `on victory:`), unit conditions (alive, HP, where; `get_unit_record` 3,620 / 207) and changes (HP, moving units, showing hidden ones: `unit_recalc` 133 / 65, `unit_sync_grid` 101 / 31). |
| **Stepping on a cell** | 1,119 handlers | A cutscene when the player walks somewhere, traps, someone stopping the player at a gate, hidden things. |
| **Examining a spot** | 176 handlers | Signs, bookshelves, statues, searching a spot. Compiled scenes have start, talk and named events only; a chest is the only examine spot they can make. Both kinds are talk-table entries (types 2 and 3) on event cells, which the build already writes for chests and the painters already paint. |

## 2. People and objects

| Missing | In the game | What it's for |
|---|---|---|
| **Movement scripts** | `actor_run_script` 2,523 / 234, with a target 998 / 71, with an argument 692 / 35 | Canned motion: paths of several legs, spins, jumping in place, falling, being thrown, flying. The screenplay has one move at a time. |
| **Placing a group at once** | `cutscene_start` 409 / 254, `actors_add` 149 / 99 | A new arrangement of everyone for the next shot (a cut), or a group walking in. `appears at` places one person. |
| **Tints and poses** | `actor_tint` 43 / 8, `tint_begin/end` 10 / 7, `actor_sprite_mode` 163 / 53 | A darkened or coloured sprite (ghosts, shadows, a hit flash); sprite modes (meaning not known yet). |
| **Map objects** | `obj_create` 80 / 46, `mapobj_get` 28 / 14, `obj_set_pos3` 64 / 13, `obj_run_script` 62 / 16 | Doors opening, things moving or falling, effects placed on the map. |

## 3. Messages and portraits

| Missing | In the game | What it's for |
|---|---|---|
| **Names, items and numbers in a line** | `msg_arg_set` 1,880 / 206 | "{name} the {class} joins!", "You got the {item}", "{number} gold". The value is set before the message (types: unit name, item, class, spell, number, location, special, friendship). Raw codes (`{0011}{0015}`) already work in a script line; nothing friendlier like `{Synbios}` or `{item Medical Herb}` does yet. |
| **Windows at a place on screen** | `msg_window` 1,703 / 191, `windows_close_all` 1,069 / 144 | Captions and narration in a box at a chosen place, a window kept open while something happens, titles. The screenplay places windows left, right or centred. |
| **Portraits without a message** | `portrait_open` 297 / 93, `portrait_close` 244 / 87, `portrait_preload` 296 / 48 | Two faces shown at once, a face held on screen during a moment of silence. |

## 4. Camera

| Missing | In the game | What it's for |
|---|---|---|
| **The camera rig** (an eye and a target moved separately) | `camrig_bind` 330 / 136, `camrig_start` 193 / 130 | Battle intros and sweeping shots: the camera flies along while looking at something else. |
| **Camera speed** | `camera_set_speed` 447 / 148 | Slower or faster follows and glides. |

## 5. Screen

| Missing | In the game | What it's for |
|---|---|---|
| **Colour fades** | `fade_color` 340 / 78, `set_color_base` 42 / 9 | A red flash, dusk, a dream or flashback tint, fading to white. The screenplay fades to black and flashes white only. |

## 6. Story state

| Missing | In the game | What it's for |
|---|---|---|
| **Counters and story values** | `flagbyte_set/get` 308 / 62, 207 / 70; `scenario_var_set/get` 261 / 63, 256 / 63 | Counting (how many times, which answer), story stages beyond on/off flags. |
| **Who is in the force** | `force_nibble_get` 304 / 71, `force_nibble_set` 77 / 29, `force_list` 146 / 47 | "If Kate is with us", someone leaving or going to the reserve. |
| **Items to a person, the depot, gold** | `give_item_to` 34 / 12, `depot_add` 91 / 57, `remove_item` 25 / 13 | "Grace finds the Ring", items sent to storage when bags are full, taking an item away. `give` puts an item with whoever has room. |
| **Healing, music back** | `force_heal` 83 / 23, `play_scene_music` 47 / 40 | Everyone healed after a battle; the room's own music back after a song. |

## 7. Scene kinds the editor doesn't make

Shops (`X1SHOP_T`), churches (`X1FNKA01`: promotion, revival, `church_*` 248 / 45), the headquarters, the
title and opening, Gabriel's room. A compiled scene can stand on such a room (its own code runs) but can't make
a new one.

## Suggested order

1. Cell events (stepping on a cell, examining a spot): common in rooms, and most of the machinery is there.
2. Battle events: the largest gap for battles (start, reactions, reinforcements, victory).
3. Names, items and numbers in lines; captions and placed windows; portraits without a message.
4. Movement scripts and group placement.
5. Colour fades and tints.
6. Counters, force membership, items to a person.
7. The camera rig and camera speed.
