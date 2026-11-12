# Screenplay workbooks

Every scene of the four discs as rows a writer can read and edit in Excel, in story order, with the machine columns
the builder needs to re-stitch scenes (the user's spec of 12 Nov 2026). Generated, never hand-kept:

    python tools/text/screenplay_sheet.py sample     Work/script/screenplay/sample_chrono_ch1.xlsx
    python tools/text/screenplay_sheet.py disc [S1 S2 S3 PD]   Work/script/screenplay/<disc>_screenplay.xlsx
    python tools/text/screenplay_sheet.py chrono     Work/script/screenplay/chrono_screenplay.xlsx
    python tools/text/screenplay_sheet.py system     Work/script/screenplay/system_text.xlsx
    python tools/text/screenplay_sheet.py all        all of them (about 6 minutes)

Plain `python` (openpyxl). The workbooks stay in Work: their text is the player's own translation. The machine
columns name each line's text bank and message id, so the builder can ship only lines the user wrote or changed.

## Sources

| What | From |
|---|---|
| Scene table rows, places, map/music/CHR names, entry points, exits | `Work/data/<disc>/scenes.csv`, `entries.csv`, `warps.csv` (`tools/data/scenefiles.py`); places from the text banks (S3 0x20A + row in the scene's bank, S1 0x593, S2 0x1E5, PD 0x20B + row in the disc's first bank) |
| Files and text | every disc's own files, read raw from the player's translated discs (`x5lib.DISCS`): X1 scene files, X5 text banks; each disc's own layouts (load address S1 0x0605F000, else 0x0605E000; field header S1: actors slot 2, start slot 4; text tables `TEXT_BANKS.md`). Nothing shown comes from the SF3X port's output (it is only the bridge that maps the S1/S2/PD C's ids, below). |
| The code (S3) | each scene file's whole C as the scene build compiles it: `Work/decomp_build/S3/scenes/src/<X1>.c` (the file's own functions and the library copies, each at its `ORIG` address; `tools/decomp/scenes.py build`) |
| The code (S1, S2, PD) | the same reading of the decomp's scene C, `Work/decomp_build/<disc>/scenes/src/<X1>.c`: our code, the original scenes' logic retargeted mechanically to S3's engine (`scenes.py --disc`). It is the code of the port's files (`Work/decomp_build/<disc>/originals`, from `tools/port/port_scenes.py`), which differ from the disc's own files only in addresses and ids; `Bridge` maps them back (below), so the C gives the logic and the disc gives everything shown. A scene file the port did not carry (a bank with its own layout) has no C: its scene start, townspeople, exits and every line of its bank in id order. |
| Actor lists, talk tables | read from each scene file's bytes (header slots; lists passed to `cutscene_start` / `actors_add`; other talk tables found by `dialogue_sheet.find_talk_tables`). Conditions as X008 reads them: a flag f without 0x1000 = while f is clear, 0x1000 \| f = while f is set |
| NPC names | `server.npc_names()` (scenes/npc_names.json, dialogue faces, proposed names); else "NPC (sprite 0xNN)" |
| Battle enemies' names | the battle's placement table (`server.battle_info_tables`) and the monster-name table |

## S1, S2 and the PD: the C mapped to the disc's own files

The port's output (`Work/port/<disc>bank`: `report.txt`, `scenes.json`, `mod/`) is used only as a bridge, never as a
source of text or tables:

- **Addresses.** S1's port files have S3's longer header (`tools/port/s1layout.py`): the body moves by a per-file delta
  = -0x1000 + (port size - disc size); every one of S1's 1,436 header code slots lands on a C function that way. S2's
  and the PD's files keep their addresses. Header events and talk handlers (the disc's addresses) are looked up in the
  C at the port's; actor lists and talk tables the C passes are read from the disc's file at the disc's address. The
  Function column has the disc's own address.
- **Message ids.** The port moved each bank's dialogue to S3's family start (0x966 field, 0x985 battle: `report.txt`
  "shift"), and the shared-range ids its scenes use to S3's id of the same text or past the dialogue ("shared-range
  ids"). The C's id is mapped back with these and checked on every line: the port bank's message and the disc's (name
  codes resolved to names on both sides, since the port writes some names out) must be the same text. Bank and Msg
  name the disc's own bank and id; Arguments end with `C message 0x...: checked | by text | kept | not mapped`. "kept"
  is a shared-range id the port left as it was (so the code's id is the disc's own; the port bank has S3's message
  there, so the text cannot be compared). The About sheet lists every kept and not-mapped line.
- **Ids the port renumbered.** S2's characters Julian (0x1F -> 7) and Gracia (0x28 -> 0x1F) and the items `report.txt`
  lists ("items: ... remapped") are mapped back for the ids the C passes.
- **SF3X's code patches** (`port_scenes.py` `code_patches`) are undone in the C before it is read (`CODE_PATCHES`), and
  a Note row says what SF3X changes there: S1 X1DREAM's complete save (SF3X asks whether to go on to Scenario 2; the
  disc shows the save menu, then the closing lines), S2 X1BTL229's battle 69 guests (SF3X: force 1 active or benched;
  the disc: force value 9 only). S2 X1DREAM's own complete save is in a function not in C yet (not read).
- An event whose function is not in the C yet (S2 X1DREAM's start, PD X1F3BKUP's) is a raw Event row; its lines are
  among the bank's other lines.
- S1 engine functions the port copied to the cartridge (`report.txt` "S1 X008 0605B700 -> 02718098") are named by the
  disc's own module and address (`x008_0605B700(...)`, a raw row); SF3X's file-load and force-list thunks are plumbing.

## How a scene is read

The C is tokenized and parsed into statements (`if`/`else`, loops, `switch`), macros expanded (object- and
function-like, from the file's own `#define`s). From the scene's header slots (field: slot 5 "On entering"; battle:
4 init, 5 start, 6 before a unit's turn, 8 after every action, 9 victory, 10 defeat, 11 egress, 26/27 deployment) and
the header talk table's door / step / examine entries, each event's function is walked in order:

- a call into a function the file has in C is read in place (its parameters bound to the call's constant
  arguments; a condition on a bound parameter picks its branch), as `dialogue_sheet.walk()` does; a helper with
  nothing to show (no dialogue, staging, flags or scene changes) is left out;
- the current message (`*(u32 *)0x06023B04`) is followed through stores and each say call (+1), so a line gets the
  message the game shows; `x003_msg_window` / `print_msg` with a message id are lines too (no speaker);
- `x002_flag_test` conditions, Yes/No answers (`ask_yes_no`), the arrival entry (game state +0x12) become readable
  conditions; other tests keep their C on the right (Condition rows in brown are raw);
- counted loops (`v < N` with a known start and a constant step) become "Repeat N times";
- the game state's scene (+0x10) and entry (+0x12) and the field state's exit (+4, 999 = the scene and entry
  written) give the scene change: a small "(next scene set: ...)" direction where it is written, and a Transition
  row "When this ends -> place (scene, entry)" at the end of the event (the field loop takes it then; ENGINE_NOTES
  "Scene changes"); an exit id is resolved through the scene's warps;
- writes to the camera's view block (`*0x0603CA80`: +0 tilt, +2 turn, +4 distance) make one "Camera view" row;
  the block's other fields are shown as "field +0xNN = value" (not known yet);
- other memory writes and plumbing calls (loads, prefetches, debug prints, task set-up) are not rows (counted in
  About as "not rows").

Then each scene's town block (below), and, after the first scene that uses a text bank, "Other lines of the text
bank": every dialogue message of that bank (from the bank's dialogue start: S3 `Work/text/ranges_S3.json`, the ports
0x966 field / 0x985 battle) that no row above reached (shop and church blocks, messages chosen at run time, unused
lines), in id order with no speaker, so every line of the game is in the workbook once.

Engine calls are named by their stub address (scene.h), so a battle scene's cutscene code (which reaches X022
through X012's names) reads as X022. The wording table is `DIRECTIONS` in the tool; a call without wording is a raw
row (brown italics): `name(arguments)` with its function's address on the right.

## Row types

| Type | Readable (left) | Machine (right) |
|---|---|---|
| Section | a heading (story order; the unreached scenes) | |
| Step / Hand-over / Note | the chrono cut's step, hand-over (orange) or note | the chrono sheet's row in Source |
| Scene / Battle | `SCENE n: place  \|  map  \|  music  \|  characters placed` | Files (X1 / X5 / MPD / CHR), Entry points (id: (x,z) facing, flag), Arguments (location, battle id, mode) |
| Event | "On entering:", "Victory:", "When stepping on cell 3:", "Exits:" | the event's function |
| Line | Who, the text (names filled in, a line break per window line, a blank line per page); where the code gives no speaker (or only an NPC sprite), the speaker the line's own heading names (`{fmt 09:0004}{fmt 08:0006}{Name}:{lay 07}`, S2 and S1) | Bank, Msg, Portrait (face, portrait flags), Call and its arguments |
| Note | what an SF3X code patch changes where the disc's own code is shown | the call: "(SF3X code patch: ...)" |
| Direction | minimal wording: `Medion -> (12,7)`, `Campbell faces W`, `Camera glides to (20,9)`, `Pause 30f`, `Music: 0x0F`, `Flag 0x828 set`, `Cast: ...` | Call (engine name), Arguments (values), Flags |
| Condition / Choice | `If flag 0x828 is clear:`, `Otherwise:`, `Unless ...:`, `Repeat 60 times:`, `Player chooses:` / `Yes:` / `No:`; the rows under it one indent in | Flags, the C condition in Arguments' place (raw ones) |
| Transition | `When this ends -> Saraband Docks (scene 7, entry 1)`, `Exit 2 -> ... unless flag 0x800 is set` | Target (scene.entry), Arguments (exit id / warp index) |
| Talk | `TOWN: the people of <place>`, `Townspeople (table ...)`, `<person> (while flag 0xNN is set):`, chests | table address, flags; their lines are Line rows |

**Actors with one name.** NPCs the game names alike (two "Young Man") get a letter in the order of the scene's actor
lists: the k-th "Young Man" of any list (the room's placement, a Cast, Also present) is "Young Man" + the k-th letter,
in every row of that scene (`SceneReader.labels`, resolved when the scene is done); a name no list repeats stays plain.
Cast rows list `actor id=sprite` in Arguments. **Place names** are the disc's own text: S1's "*" (after its movie,
logo, ending and opening cutscenes, before its shrines and ruins) is in that text; what it marks is not documented.

Positions are map cells (x,z), as the `.sfs` scripts write them (16.16 map units / 32, the cell's centre a whole
number); facing N/E/S/W (N is +z, up the map). Indentation (the Text column's indent and the Depth column) is the
nesting depth.

## Names and codes in the text

`readable()` (default; `--plain-names` switches back to `clean()`, plain default names) reads the message code by
code, each control code with its parameter words (`x5lib.CTRL_PARAMS`), so a parameter is never taken for a code of
its own. A name code ({0011}{p},
character p-1) shows as `{Medion}`, the force leader's ({0010}) as `{Leader}`: braced names follow the builder's
renames (keyed to the character id); a name in plain letters is fixed text, listed per line in **Literal names**
(to turn into a code if it should follow renames). Values the game fills in are braced (`{item}`, `{number}`,
`{place}`, `{unit}`, `{class}`, `{spell}`, `{special}`, `{friendship}`); the format codes with parameters
(0x08-0x0C, 0x0E, 0x0F) show as `{fmt 09:0004}`, layout codes 0x06/0x07 as `{lay 07}`, 0x05 as `{pause}` (their meaning
is not documented yet); lines and pages are line breaks. **Encoded** (machine side) is the exact
`x5lib.codes_to_text()` string of the message, which round-trips.

## Columns

Readable: Scene (place), Type, Who, Text / direction, Notes (the writer's), Literal names. Machine (grouped, collapsible with the
outline button above column G; header in grey): Row id, Disc, Scene row, Event, Call, Arguments, Bank, Msg, Encoded,
Portrait, Flags, Target, Files, Entry points, Function, Depth, Source.

**Row id** is stable across regenerations while the code does not change: `disc:bank:msg` for lines
(`S2:X5OP201:0x98B`), `disc:sceneN` for scene starts, `disc:file:function.n` for the rest (the n-th row read from
that function in that scene). A repeat gets `~2`, `~3`. **Source** is the build's C file and line.

## Order

- **Per disc** (S1, S2, S3, PD): from the new game's start (X002 slot 10: S1 0x26.1, S2 0x2E.1, S3 0x2B.4), each
  scene where the story first reaches it: depth first, a scene's scripted changes before its exits; battles only in
  their scene-table order, each the next one, so what lies behind a battle follows it. Rows sharing a file with a
  placed row follow it. The PD has no story: table order. Last section: scenes a new game never reaches (boot,
  title, debug, unused). Approximate: the Scene row column re-sorts.
- **Chrono** (`Work/incoming/chrono_2026-11-11/chrono cut.xlsx`): each step, then its scenario's scenes from where
  that scenario stopped up to the next step of the same scenario (battles anchored by number, "Intro" at the start,
  places by name, the known hand-over cuts from CAMPAIGN.md); scenes the list does not name come where they are first
  reachable; then, per scenario, scenes after the last step that names them, and the unreached ones.
- **Town blocks**: a scene's talk tables (the header's and those an event or the story stage chooses) come after the
  scene, or after the battle the scene's own code goes to when that battle comes later: the player has control
  there only after it.
- A scene appears once, at its first visit, with every branch; conditions say which part plays when.

## Limits

- Per-frame tasks and object scripts are named (`performs move script 0x...`), not described.
- A speaker given by a computed actor id shows as "actor N"; a message chosen at run time as "(message not known)".
- The camera view block's fields past +4 are not known; their writes are raw.
- Code reached only through data (tasks, callbacks) is not read unless an event calls it.
- System text (`system_text.xlsx`): each disc's shared tables (menus, names, descriptions, field/battle messages)
  from the bank most of its scenes use, in the original disc's own layout (`TEXT_BANKS.md`).
