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
| `bank` | the scenario bank (0 Scenario 3, default; 1 Scenario 1, 2 Scenario 2, 3 Premium Disc; 4, 5 a mixed monster bank, `scenes/banks/`): the scene is a new row of that bank's table, on one of its rooms (the port's files: tools/port/port_scenes.py output) |
| `from` | banks 4 and 5: the bank of the base row (`"S3"`, `"S1"`, `"S2"`, `"PD"` or 0-3; default S3): their scenes start from any scenario's rooms and battles |
| `place` | banks 4 and 5: the scene's place name (save slots, the location banner) |
| `battle` | banks 4 and 5: the scene is a battle on the base battle; see "Battles of a mixed monster bank" |
| `scene` | the new scene's number in the bank's scene table (S3: 170 on, 169 is a test row; S1 173 on, S2 206 on, PD 64 on: after the ported rows; banks 4, 5: 0 on, every row is a compiled scene) |
| `base` | the row of that bank it starts from (map, sprites, NPCs, scripts, dialogue bank) |
| `actors` | NPCs to add: `name`, `sprite` (a sprite id from the room's sheet, e.g. one of the base NPCs'), `x`, `y`, `z` (16.16 fixed: `0x02700000` = 624 units; a map cell is 32 units), `angle` (`0x4000` = 90°), `script` (`"base"` = the base NPCs' idle script; `"still"`, `"wander"`, `"look"`, `"pace X,Z"`: an idle behaviour; or a script address) |
| `talk` | `{actor, call}`: talking to the actor runs the C function `call` |
| `on_enter` | a C function run when the scene starts (after the base scene's own start event) |
| `base_start` | `false`: leave the base scene's own start event out (a story room's arrival cutscene; whatever else it sets up, such as the camera, goes with it) |
| `links` | the scene's own doors: `[{door, to: [scene, entry]}]` (its warp section; without it the scene takes its room's); `"until": flag` on a link: it applies while that flag is clear, and goes before the door's plain link |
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
        flag_set(0xF88);            // an extension character (61-126): recruit(id, level) creates its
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

**Flags:** SF3Sync's own event flags: 0xF88-0xFBF; chests and barrels 0xE00-0xEFF (none of these are used by
Scenario 3, whose chests take 0xF00-0xF87; 0xD00-0xDFF are free too).

**After a battle** (`masked_mage`): a battle join rule with `announce_flag` creates the character and
sets the flag; a detour in `patches/sf3x/campaign.json` (a hand-over to its own bank with `"flag"`)
sends the battle's move to its after-battle scene to the compiled scene instead, which calls
`recruit()` and ends with `goto_scene(scene, entry)` to where the battle was going. Pick an entry of
the base scene that its start event ignores (X1HARBOR's reacts to 4 and 5; the scene uses 1). Flags
in use: 0xF88 (test_recruit; 0xF80 until build 79, S3's Murasame chest flag), 0xF90-0xF92 (test_force), 0xFA0 (Piper's join),
`test_mixbattle` also has a battle script (an intro, a line when Garosh falls, a victory line; flags 0x360,
0x361 are the build's "once" flags of its battle). Flags 0xFB0 (play_demo), 0xFB2 (test_camera: every camera direction, scene 194), 0xFB3 (test_emotes: every emote
balloon, scene 195), 0xFB4 (test_cells: a step event and an examine spot, scene 196), 0xFB5 (test_text: captions, values in lines,
portraits, scene 197), 0xFB6 (test_colour: screen and sprite tints, scene 198), 0xFB7 and the counter 0xF98-0xF9F
(test_story: a counter, the force, items, gold, healing, camera speed, scene 199), 0xFB8 (test_moves: paths,
gestures, height, placing at once, scene 200), 0xFB9 (test_rig:
the camera rig, timed pans and turns, scene 201). test_shop (scene 202, no flag): S3's weapon shop 6 and an item
shop of its own list and greeting. test_talkshop (scene 205, no flag): a shop from a talk event (a hand test: walk up to the merchant). test_hq (scene 206 on the Aspinia HQ, no flag): the HQ's advisor from the start event. test_shop1 (S1 bank scene 174 on X1BAL_1, no flag): a shop and the forge in the S1 bank. test_shop2 (S2 bank scene 207 on X1AIRO, no flag): the shops and the forge in a ported bank, the room's own start event left out. test_door (scene 204, flag 0xFBB: exit 5 leads elsewhere until it is set). test_church (scene 203 on the Aspinia church, no flag): the room's own church and a person's own line from the start event. 0xFBA (test_aiflags, bank 4 scene 6: a monster that never moves, one that waits
for the flag, set from round 3).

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

## Mixed monster banks and their battles (build 78)

A bank of its own for scenes whose battles field monsters of several scenarios (Gaiden chapters, the
synchronous campaign's joint battles): `scenes/banks/<name>.json` defines bank 4 or 5 and its monsters,
from any scenario (`tools/monsters/mixbank.py`, `docs/MONSTER_BANKS.md` "Banks of mixed monsters"):

```json
{"bank": 4, "name": "Mixed monster test", "test": true, "scenario": 3, "leader": 7,
 "monsters": ["S3:0xA8", "S1:Garosh", "S1:Sniper Elf", "S2:0xAD", "S2:0xBB", "PD:0x7E"]}
```

A monster is `"TAG:Name"` or `"TAG:0xID"` (a name several monsters share needs the id), or
`{"monster": ..., "id": "0x40"}` to force its id in the bank. `scenario` and `leader` are the bank's
game-state bytes on its first entry. The build reports each monster's id, sprite index, figure and
model. Its scenes have `"bank": 4`, rooms from any bank (`"from"`), and battles:

| `battle` key | Meaning |
|---|---|
| `enemies` | `{base monster: bank monster}`: every slot of that monster in the base battle (`"0x51"` or a name of the base's scenario) |
| `slots` | `{"table:slot": bank monster}` or `{"table:slot": {"monster", "x", "y", "remove": true}}`: one placement slot (table 1-5, slot index as in docs/BATTLE_TABLES.md): its monster, its cell (the force's places too), or not on the field (`remove`: kept as a reserve of group 0x7F that no script calls in, hidden and idle and not counted for victory, so the other monster units keep the numbers the battle's script may use) |
| `ally` (in a `slots` entry or an `add` entry) | `true`: the monster fights for the force on the AI (slot side 0; X012 makes side-0 monsters AI-controlled) |
| `reserve` (in a `slots` entry or an `add` entry) | `true`: the monster waits off the field (not counted for victory) until a battle event's `[Name arrives]` brings it onto its cell |
| `ai` (in a `slots` entry or an `add` entry) | the monster's AI: `"attack"`, `"hold"`, `"guard"`, `"wait N"`, `"guard 0x80"`, `"go X,Y"`, `"patrol X,Y [X,Y X,Y]"`, or `{"mode", "orders", "triggers", "flags", "boss"}` (docs/BATTLE_TABLES.md "AI orders") |
| `add` | `[{"table", "monster", "x", "y", "like": "table:slot", "item"}]`: more monsters after the table's slots (52 at most), with the AI settings of the `like` slot (default the table's first monster slot); `item` is held (dropped when it falls). A **barrel** (monster 0x5F, S3's or S1's Barrel) is set up as S3's and needs a `flag`: set once it is broken (the battle's slot 8 gets the check S3's barrel battles have), it stays broken |

**Chests and map edits** (any scene, rooms and battles; build 79): `"chests": [{"x", "z", "item" or "gold",
"flag", "facing": "+z"/"+x"/"-z"/"-x", "locked"}]` adds chests (a cell of the map, a talk entry; the
flag keeps it open: take 0xE00-0xEFF, unique in the bank); `{"base": id, ...}` changes a chest of the
base map (`x`/`z` moves it, `"remove": true` takes it away). `"map": {"events", "terrain", "slope",
"tiles", "heights"}` edits the map (keys `"x,z"`; tools/mpd/mpd_edit.py). Either gives the scene its
own copy of the map (`_ZN<bank><scene>.MPD`). Example: `test_mixroom` (a gold chest), `test_mixbattle`
(a chest and a barrel).

Monsters the base battle has that neither replaces must be in the bank. A battle of another scenario
has its placement table moved to the bank's `scenario` (X012 places that one). The bank definition's
`new_game` (`start`, `joins`, `characters`: `"S1:0"` = that character's S1 initial info, default S3's)
starts a new game in the bank through a `"new_game": true` portal; `complete` (`question`, `next`: [{`portal`,
`text`}], `carry_flags`: ["0x400-0x4FF"]) is what Continue on the bank's COMPLETE record offers (its last
scene's `[complete save]`; the Gaiden's force keeps its records, docs/NEW_GAME.md Gaiden chapters); `battle_flags` `"own"` (default) keeps
the bank's battle-won flags and rounds apart from the other banks', `"shared"` shares them. The battle gets the base's
scene file with the new monster ids, the base's dialogue bank with the bank's monster names, and a
sprite sheet with the bank's sets for its monsters (`_ZC<bank><scene>.CHR`); `links` gives its exits
(1 victory, 2 defeat, 62 retreat; portals work). Example: `scenes/test_mixroom` (the bank's room: the
scenario select's test choice starts there, test portal 0x1CE too), whose exits lead to
`scenes/test_mixbattle` (on S3's first battle), then `test_mixbattle2` (S1's battle 4) and
`test_mixbattle3` (the PD's Yasha battle), each victory leading to the next and the last back to the room.
