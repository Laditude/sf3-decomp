# The data editor (16 Dec 2026)

The game's tables in the editors program, without CSV files: each table is a tab with a grid of every row and a form for
the selected row; changes go into a named **edit set**, which the builder lists on its Mods step. The owner's answers
(round 115, `Work/incoming/open_questions_2026-11-14/answers_115.md`):

| Question | Answer |
|---|---|
| Q1 look | A: the editors' dark blue and gold (`tools/editor/static/editor.css`) |
| Q2 one window | A: every editor is a tab of one window (one program, one shortcut) |
| Q3 layout | A: a grid of all rows (cells change in place) and a form for the selected row |
| Q4 scenarios | A: a change is every scenario's; the form's "By scenario" section sets a scenario's own value (`<column>@<disc>`) |
| Q5 edit sets | A, "basically functioning the same as profiles": new, use, rename, copy, delete, save as a file, load a file |
| Q6 order | Items, Shops, then spells and skills, characters and classes, the rest |
| Q7 Try in game | B: none |

The agreed look is the mockup of 16 Dec (`WorkingFiles/editors/data_editor_mockup/data_editor_mockup.html`, not in the
repo).

## Start it

    python tools/editor/server.py --index

opens `http://127.0.0.1:8723/editors`: the window (`tools/editor/static/editors.html`, `data.js`, `data.css`). The left
column lists the tables by group (Equipment, Shops, Magic, Force, Friendship, Monsters, Battles) and the editors (Scenes,
Maps, Monsters (sets), Audio, Spell looks, Weapons, Campaign map); an editor opens as a tab of the window (its own page
in a frame, kept open while you switch). A table not built yet says so and where its values are until then.

The values are the merged tables (`Work/data/merged`: the discs' tables with `data/overrides` applied), read by
`tools/editor/data_api.py` (`Data`, routes `/api/data/*`).

## Edit sets

An edit set is a player mod of the builder (`docs/BUILDER_MODS.md`, format 2) in the builder's data folder
(`tools/builder/app_paths.py` `DATA_DIR`: `Work\builder` beside a checkout, else `%APPDATA%\SF3Sync Builder`):

    <DATA_DIR>/mods/<set>/mod.json                     the manifest: id edits-<set>, kind mod, category Mods; files and
                                                       changes written from the set's tables; "x-edit-set" marks it
    <DATA_DIR>/mods/<set>/tables/<table>.csv           override rows: data/overrides' columns (docs/DATA_TABLES.md §6),
                                                       only the changed cells filled; files entry action "changes"
    <DATA_DIR>/mods/<set>/tables/shop_inventories.csv  the shop lists: scenario, shop ("Weapons N", "Items 1NN"), items
                                                       (the Definitive's ids), note; files entry action "replaces"
    <DATA_DIR>/editor.json                             the set in use

The header: the set in use, and the Set menu: New set, Rename, Copy, Save as a file (`<name>.sf3edits.json`: kind
`sf3sync-edit-set`, each file's text by table), Load a file (a new set from such a file), Delete (the folder moves to
`<DATA_DIR>/editor_deleted/<set>-<time>`, so it can be put back by hand). Save (Ctrl+S) writes the open table's changes;
the first save makes a set when there is none. Undo and Redo (Ctrl+Z, Ctrl+Y) go back over the changes not saved; a
change to a shop list and the lists sharing its bytes is one step. Changes lists every change of the set against the
table's values, with Revert, and the room of the open table.

Changed cells are gold (hover: the table's value); a change not saved yet is gold and italic.

## Items

Grid: icon, id, name, price, ATT, DEF, range, effective against, modifiers, the spell it casts, the discs it comes from;
chips filter by weapon type (Accessories, Items); a dot after a name: a scenario has its own value. Double-click a name,
price, ATT or DEF cell to change it in place.

Form: name, description, price (and what it sells for: half), type, attack, defence, range (with the reach drawn),
weapon ranks, area, effective against (2), modifiers when worn (4), the spell it casts and its level, who may equip it,
flags; Worn by (the classes whose weapon types include the item's), Used by (characters who start with it, the shop
lists, deals and rare items that hold it with the places that open them, the monsters that drop it); By scenario (each
disc's record, the scenario's own values, "Give it its own value").

Limits shown: each value against its field's size (`tools/data` `Col.lo`/`hi`) as you type, and the values that make
sense (`valid`) as a warning; the spell it casts must exist. Builds hold 318 items (0x000-0x13D,
`decomp/include/registry_items.h`; `docs/REGISTRY.md` 1.3 keeps 0x13E-0x1FF for the project): **New item** is not
available until the build work for more items is done, and the window says so.

## Shops

Scenarios 1, 2 and 3 (the Premium Disc opens no shops; its X023 lists are S3's). The left list: each scenario's shop
lists by the places whose scenes open them (`shop_calls`, `scenes`), then the lists no scene opens. The selected list:
its items in the shop's order (drag to reorder, x takes one out, "Add an item" searches names, types and ids), the rows
of 7 the shop shows, and the scenario's deals and rare items (shown only: changing them is not built yet).

The lists are in the Definitive's item ids: S1's and S2's own items are mapped from the disc's records by
`data/registry/items.json` (`tools/data/shop_inventory.py` `registry_map`), so any item may go in any scenario's list.
Lists that share their bytes on the disc (`shop_lists.shared`; S3's list 0 and its 13 unused rows) change together, and
the note says which they are and whether a scene opens them.

Limits (the Extended shop lists, `tools/data/shop_inventory.py`, the build's own checks):
- at most 63 items a list (`MAX_ITEMS`, 9 rows of 7: the owner's decision);
- items 0x001-0x13D, not 0x0FF (the equip menus' Remove entry);
- a list a scene opens keeps at least one item;
- a bank's lists, deals and rare items share 5,440 bytes (2,112 in the disc's place, 3,328 after X023's variables).
  The editor estimates the bytes from the tables as `pack()` lays them out (equal lists once; a deal list 8 bytes + 4 an
  item, a rare list 8 + 8 an item: `shop_inventory.room_need`, which the build's pre-check uses too) and refuses a save
  past the room; the build counts its own X023.

## Builds

**Shops: built in.** A set with shop lists names `needs_extensions: ["extended-shop-lists"]`, so ticking it on the Mods
step turns on Extended shop lists. The builder gives the build the ticked sets' `tables/shop_inventories.csv` in the Mods
step's order (`recipes.shop_sets`, the environment variable `SF3_SHOP_SETS`):
- `tools/data/shop_inventory.py` reads them with the workbook's checks (`read_set`) and takes the workbook's lists, then
  each set's (`combine`); a list a later set names again replaces the earlier one, and the Mods step shows that as a note
  (`recipes.shop_notes`) and the build's report names it.
- Before the build, the plan and the build's first step (`shop_check`, `shop_inventory.py check --set ... --merged ...`)
  estimate each bank's bytes from the merged tables (`room_need`, the same count the editor shows and refuses a save by),
  and refuse a bank past 5,440 bytes with the bytes over and the longest lists. The merged tables are the build's own
  from the discs (`workdisc`: the Scenario 1 and 2 standalones, the Definitive), else the project's `Work/data/merged`;
  where neither is there (a Scenario 3 image from a setup), the X023 step's `pack()` refuses it, with the bytes over.
- The X023 steps (the Scenario 3 image's `shop_lists_step`, the banks' `banks_build.shop_lists_x023`) lay the lists out;
  `pack()` still checks the room of the X023 it builds.
- With no set ticked, or sets with no lists for a scenario, X023 is the same bytes as before
  (`tools/builder/test_shop_sets.py`).
- The build record lists the sets' shop files (`shop_sets`: name, SHA-1).

**Items: built in** (16 Dec 2026, the lead's option A: `tools/data/table_pass.py`). The set's files have the action
`changes` (`docs/BUILDER_MODS.md`); the builder gives the build the ticked sets' tables folders in the Mods step's order
(`recipes.table_env`, `SF3_TABLE_SETS`):
- Only what the sets change: the build's own item rows with `data/overrides`, then with `data/overrides` and the sets
  (`merge.apply_overrides`, `apply_sets`); the cells that differ are written, nothing else. A cell a later set changes
  again takes the later value, noted on the Mods step (`recipes.table_notes`) and in the build's report.
- The place from the build: the build's map (`X002.BIN.map`) says where `x002_item_row` is; its literal names the table,
  which must lie outside the relinked code region and its islands. Not found: the build stops with that message.
- Where: the banks' X002 (`banks_build`: the Definitive and the Scenario 1 and 2 standalones, every bank the same X002),
  the banks' rows 0x12C-0x13D (`item_rows`, on the source discs' records before the weapon specials are renumbered), and a
  Scenario 3 image's X002 (`recipes.table_pass_step`, `--file X002.BIN=`).
- Each value against its column's range (`items.py`'s `Col`): the editor refuses it, the plan refuses it
  (`edit_set_issues`), and the writer refuses it again.
- Not applied yet, shown on the set on the Mods step ("not applied in builds yet") and the build refused: the other
  tables, an item's name and description (the text steps don't take them yet), a scenario's own value (`price@S1`:
  every bank shares one X002; the form's "By scenario" section says so before you edit, and Q9 on the Editors tab asks
  the owner what comes next), new entries (Q8 is open).
- With no set ticked, or an empty set, the build is the same bytes; tests `tools/builder/test_table_pass.py` (SYNTHETIC
  map on S3's X002, a moved table, the refusals) and real builds (below).
- The build record lists the sets' table files (`table_sets`: name, id, SHA-1 per file; `shop_sets` the same for the shop
  file); `build_contents.py` (CONTENTS.txt) calls a set it names built in, also on a Scenario 3 image, and an empty set
  "nothing of it to build in".
- With Revised Soundtrack on a Scenario 3 image, the pass reads the soundtrack's X002 and takes the place of its `--file`
  argument (`recipes.given_file`), so the image gets one X002 with both (17 Dec 2026, the lead's review).
- Real builds (17 Dec 2026, the owner's path: `build.py definitive --developer`, no `--force`; jobq ded1_main, ded1_empty,
  ded1_set; script and images in `P:\Projects\Modding - SF3 Project\WorkingFiles\editors\build_test`): main 527414d4
  with no set against this branch with an empty set ticked: all 4,220 files the same, both track files the same bytes.
  With a set (item 0x004 price 220, row 0x12C price 77, S1's Weapons 1 with 0x005 added) against main: only X002 (its
  three copies, 2 bytes each: 0x0602D5AD and 0x0602D1DD, the two prices) and S1's `_S1X023.BIN` (decoded: only
  Weapons 1 differs, 0x005 at its end; deals and rare items the same) differ.

## Files

| File | What |
|---|---|
| `tools/editor/data_api.py` | the tables, the edit sets, the checks; routes `/api/data/state`, `/table/<name>`, `/icon/...`, `/face/...`, `/save`, `/set` |
| `tools/editor/static/editors.html` | the window |
| `tools/editor/static/data.js` | the tabs, the grid and form, Shops, edit sets, undo, Changes |
| `tools/editor/static/data.css` | the window's layout (the colours are `editor.css`'s) |
| `tools/data/shop_inventory.py` | the sets' shop files in builds (`read_set`, `combine`, `room_need`) |
| `tools/data/merge.py` | `override_problems`, `apply_sets` (the action `changes`) |
| `tools/data/table_pass.py` | the item changes in builds (`scan`, `item_changes`, `x002_place`, `apply_x002`, `bank_rows`, `apply_to_module`) |
| `tools/builder/test_shop_sets.py`, `test_table_changes.py`, `test_table_pass.py` | the builder side's tests |

## Review fixes (17 Dec 2026, the lead's review of data-editor-1)

- **One editor server, two pages.** tools/data's `extract`, `items`, `mpd` and `monsters` share names with tools/port's and
  tools/monsters' modules (the Monsters page). `data_api.data_module` loads tools/data's modules by file as
  `sf3data__<name>`, each with an `__import__` that gives tools/data's modules for those names, and takes tools/data off
  `sys.path` again after a load or a request. Test: `tools/builder/test_data_modules.py` (both orders).
- **Only the editor's own sets.** A folder of the player's mods whose `mod.json` has no `x-edit-set` mark (a downloaded mod, one
  made by hand) is refused by every editor action: save, rename, copy, delete, use, reading its tables.
- **Words.** An edit set's summary, description and file lines (what the Mods step shows) and the plan's "replaces" notes
  come from wording.xlsx (`msg.editset.*`, `editset.table.<table>`, `msg.plan.edit_set_value_replaced`,
  `msg.plan.edit_set_list_replaced`); `wording.py check` reads `tools/editor/data_api.py` too.
- **The room estimate** runs only with an edit set ticked (the workbook alone is checked as before). It now reads S1's and
  S2's deal lists as their discs hold them ({item, flag} pairs, laid out by banks_build as {flag, items, 0}): for the
  Definitive of 16 Dec its figure equals the built X023's bytes for S1 (1,416), S2 (1,520) and S3 (1,520); it was 28 over
  for S1 and S2.
- A set row with no cells is not read (any id); a stale row of a set's shop file is kept and counted when the set is saved.

## On a player's install (17 Dec 2026, the lead: the data editor from the setup)

- **Its tables.** The editor server's Work folder (`--work`, the developer's `P:\...\Work`) when it has the merged tables, as
  before. Otherwise the newest folder the builder made from the player's discs, `<builder data folder>\from_disc\<key>`
  (`tools/builder/workdisc.py`; a build or the setup's ports step makes it), with its `.done` and `data\merged`. It is looked
  for again at each request, so a build made while the editor is open is picked up. With neither, a table says: "No tables
  yet. The data editor shows the tables the Builder makes from your discs: link your discs in the Builder and make a build
  once, then reload this page." The page's list names the source when it is the builder's ("The tables the Builder made
  from your discs").
- **Pictures.** Those folders hold no item icons or portraits (`tools/data/icons.py` and `portraits.py` are not among the
  builder's steps): the page shows empty boxes in their place. Names, values and all edits work the same.
- **Its edit sets** go in the builder's data folder (`SF3SYNC_BUILDER_DATA`, inherited from the builder), where the Mods step
  lists them. The Mods step shows a new set after the builder's page is reloaded (it reads the catalog with its state).
- **Starting it from the builder** (`tools/builder/launch.py`, tool `data`, page `/editors`): the editors program gets the
  builder's Work folder (`--work`, empty on a player's install) and a port of 8723 to 8729. An editors program already
  running is opened only when its `/api/data/who` names the same builder data folder; otherwise the first free port is
  used. So the developer's own editors (8723, the developer's data folder) and a setup's builder on the same machine don't
  open each other's. The builder's UI has no button for it yet (proposed to the lead, 17 Dec).
- Test: `tools/builder/test_data_source.py`. Checked by hand on 17 Dec with R7's setup Python (`python\python.exe` of
  SF3PC-setup-45ce796a-89c0986), `--work ""` and a builder data folder holding only a from-disc folder: the Items table
  (318 rows), a price edit and a shop list saved into `<data folder>\mods\player-test`, icons as empty boxes; the launcher
  found that editors program on 8727 and the developer's builder took 8723.
