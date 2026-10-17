# Scenes (event compiler)

Each folder here is one scene or event, built into the unified disc by `tools/scenes/build_scenes.py`
(the `scenes` step of `tools/build_unified.py`). A scene starts from an existing Scenario 3 room or
town (its map, sprites, music, NPCs and its own scripts), and adds actors, talk events, scene-start
events and dialogue. Nothing from the game's discs is stored here: the build reads the base scene from
your own S3 disc.

## Files

```
scenes/<name>/scene.json   what the scene is built from and what it adds
scenes/<name>/script.sfs   its events as a screenplay (dialogue and directions; docs/SCENE_EDITOR.md)
scenes/<name>/text.txt     dialogue for C events
scenes/<name>/*.c          events in C, using scenes/sdk/sf3.h
```

A scene can be all screenplay (`scenes/play_demo`), all C, or both. The scene editor
(`python tools/editor/server.py`, docs/SCENE_EDITOR.md) edits scene.json and script.sfs on a map of the
room, previews them on a timeline and plays them in the emulator.

`scene.json`:

| Key | Meaning |
|---|---|
| `bank` | the scenario bank (0 Scenario 3, default; 1 Scenario 1, 2 Scenario 2, 3 Premium Disc): the scene is a new row of that bank's table, on one of its rooms (the port's files: tools/port/port_scenes.py output) |
| `scene` | the new scene's number in the bank's scene table (S3: 170 on, 169 is a test row; S1 173 on, S2 206 on, PD 64 on: after the ported rows) |
| `base` | the row of that bank it starts from (map, sprites, NPCs, scripts, dialogue bank) |
| `actors` | NPCs to add: `name`, `sprite` (a sprite id from the room's sheet, e.g. one of the base NPCs'), `x`, `y`, `z` (16.16 fixed: `0x02700000` = 624 units; a map cell is 32 units), `angle` (`0x4000` = 90°), `script` (`"base"` = the base NPCs' idle script) |
| `talk` | `{actor, call}`: talking to the actor runs the C function `call` |
| `on_enter` | a C function run when the scene starts (after the base scene's own start event) |
| `links` | the scene's own doors: `[{door, to: [scene, entry]}]` (its warp section; without it the scene takes its room's) |
| `row` | overrides for the scene row: `location` (decides the place-name banner), `music`, … |
| `text` | the dialogue file (default `text.txt`) |
| `sources` | the C files |
| `test` | `true`: test builds only |

`text.txt`: one message per `@label`; the build names it `MSG_label` for the C code.

```
@greet
First line of the window.
Second line.

An empty line starts a new page.{pause} {pause} pauses.
```

## Events in C

```c
#include "sf3.h"
#include "scene_gen.h"              // ACTOR_<name>, MSG_<label>

void talk_veteran(void)
{
    cutscene_begin();               // every event that talks or moves actors runs in a cutscene
    actor_turn_toward(ACTOR_VETERAN, LEADER);
    say_lines(ACTOR_VETERAN, MSG_greet, 1);
    if (ask_yes_no(ACTOR_VETERAN)) {
        say_lines(ACTOR_VETERAN, MSG_yes, 1);
        join_force(0x30);           // "{name} the {class} joins the force!"
        flag_set(0xF80);            // an extension character (61-126): recruit(id, level) creates its
                                    // record first, then joins with the same message
    }
    cutscene_end();
}
```

The calls available so far are in `scenes/sdk/sf3.h`: flags, cutscene bracket, dialogue (`say`,
`say_keep`, `say_lines`), yes/no, actors (turn, animate, emote, walk), fades, waits, sound, join,
items, unit records (`unit`, `unit_hp`, `monsters_alive`), silent `give_exp` / `level_to` /
`set_class`, and the force context (`ctx_push`, `ctx_set`, `ctx_join`, `ctx_pop`, `store_bind`,
`store_merge`; `docs/FORCE_CONTEXT.md`). Every engine function the game's own scenes use is documented in `docs/SCENE_API.md`; more
wrappers are added as scenes need them.

**Flags:** SF3Sync's own event flags start at 0xF80 (Scenario 3 uses up to 0xF11).

**After a battle** (`masked_mage`): a battle join rule with `announce_flag` creates the character and
sets the flag; a detour in `patches/sf3x/campaign.json` (a hand-over to its own bank with `"flag"`)
sends the battle's move to its after-battle scene to the compiled scene instead, which calls
`recruit()` and ends with `goto_scene(scene, entry)` to where the battle was going. Pick an entry of
the base scene that its start event ignores (X1HARBOR's reacts to 4 and 5; the scene uses 1). Flags
in use: 0xF80 (test_recruit), 0xF90-0xF92 (test_force), 0xFA0 (Piper's join).

## Building and testing

`python -I tools/build_unified.py WORK IMAGE --test-roster --debug-patch <patch> --steps scenes,sf3x,image`
rebuilds the scenes, the SF3X data (scene rows, portals) and the test disc. Test scenes are reached
through test portals in `patches/sf3x/campaign.json` (`test_recruit`: portal 0x1C5).

## Example: `test_recruit`

An Aspia castle room (S3 row 78) as scene 170 with an old soldier who asks to join; on Yes, Leon
joins the force. Checked in the emulator (12 Oct 2026): the dialogue, the Yes/No choice, the join
message and jingle, the flag and Leon's force membership.

## Rooms with their own doors (build 65)

A scene can be a room the player walks into through doors, on any map, as `hq_prison` is:

| Key | Meaning |
|---|---|
| `entries` | arrival points: `id`, `x`, `y`, `z`, `angle` (`cam`, `cam2`, `flag` optional). An unknown entry id takes the first one |
| `doors` | the map's exit regions that play the door sound (region k takes exit k) |
| `rows` | one scene-table row each, all on this scene's files: `scene`, `of` (copy that S3 row's location, sprite sheet and music), `location`, `links` |
| `links` | `{door, to: [scene, entry], from: [scene, exit]}`: door k leads to `to`; the `from` scene's exit is re-pointed to this row's entry k |
| `row.mpd` | `"bank2:157"` names a ported scene's map by its bank and row |

The `from` edits are checked 4-byte DFR edits of the game's own scene files, found by reading their
warp tables. Door regions are the map's (its event grid), so a map's doors are used as they are.
