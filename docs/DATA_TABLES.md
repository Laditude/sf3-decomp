# Game-data tables: the editable source of the game's data

Every character, class, item, special, spell and monster table, and the tables they link to, as CSV
(`STRUCTURE.md` §3a). Each build's data comes from these tables: the bug-fixed S3 engine with the S1, S2, S3 and PD
content. The builder's tabs will edit them later.

**Distribution (the user, 11 Nov 2026).** The builder ships only the project's overrides (`data/overrides/`). On the
player's machine it extracts the full tables from the player's own discs, then applies the overrides. So the extractor
is the build's real input, and no Sega data is in the repository (`STRUCTURE.md` §2, §7a).

**Which disc (12 Nov 2026).** Every value comes from the **original discs**: S1US, S2JP, S3JP, PDJP
(`tools/text/x5lib.py` ORIGINALS; `common.Disc(tag)` opens `x5lib.original(tag)`). The fan translation's images
(x5lib.DISCS 'S1', 'S2', 'S3', 'PD') are read for one thing only: the **name labels** (the info columns that name a
character, class, item, spell, special, monster, type, place or description: the shared bank X5SAMPLE.BIN), when the
player has them; without them the labels come from the original's own bank (the Japanese discs' names as codes). Until
12 Nov the tables were extracted from the translated images; re-extracted from the originals, **no value cell and no
label changed** on any of the four discs (`Work/data_review/2026-11-12/originals_diff.md`): the translation's changes
to the modules are code (`TRANSLATION_CHANGES.md`), not table data.

```
player's discs --extract.py--> Work/data/<disc>/*.csv --merge.py (+ data/overrides)--> Work/data/merged/*.csv --> build
                  (round trip: CSV -> binary = the disc's bytes)
```

**Reading the merged tables (`Work/data/merged`):**
- **`sf3sync_id`** (the first column of every table) is the row's project id: the id the build uses. In an id table it
  replaces the disc's `id` (items, spells, specials, classes, characters, weapon types; `row` of element_bonus and
  weapon_spells; enemy types). A table keyed by several ids joins them with `/`: character_classes `0x00/0x20`
  (character / class), promotions (character / from_class), friendship_pairs (a / b); small rule tables use their own
  key (`3` in special_chance).
- **`S1_id`, `S2_id`, `S3_id`, `PD_id`** are raw: exactly that disc's own id (or `/`-joined key) for the thing, never
  derived or translated; several space-separated when a disc has it more than once; blank only when that disc doesn't
  have it.
- **References inside a table** (a character's class, an item's spell, a monster's drop, a class row's specials) hold
  sf3sync_ids.
- **New rows** (in `data/overrides`) have an sf3sync_id (and `based_on` if they vary a row) and no per-disc ids.
- The plain columns hold the value of the first disc in the order **S3, PD, S2, S1** that has the thing.
- A column `<column>@<disc>` (`price@S1`) exists only where that disc differs from those values in at least one row.
  Its cells say, for every row: **`same`** (that disc has the same value), **`none`** (that disc has no entry here: it
  lacks the thing, or the slot is empty there, as Synbios's fifth learned spell on S1 and S2), or the disc's own value.

**Where to find things:**

| You want | Table and columns |
|---|---|
| a character's base stats | character_classes, the row of the class it joins in: `<stat>_curve1` |
| growth curves | character_classes `<stat>_curve1`-`7` (the levels each point is at: the row's `curve_levels`) |
| **promotion stat gains** | character_classes `<stat>_promo_bonus` of the class promoted **into** (the only place) |
| promotion paths | first promotion: classes `promotes_to` (class + 0x20); second: promotions.csv (character, from_class, to_class) |
| spells learned | character_classes `learn1`-`12`: `_level` (character level), `_spell`, `_spell_level` |
| specials learned | character_classes `slot1`-`4_special1`-`3` (weapon slot = `weapon_type1`-`4`) |
| join data | characters `start_class`, `start_level`, equipment, `skill1`-`4` (when and where they join: the scenes) |
| friendship | characters `support1`/`2`; support_bonuses; friendship_pairs; friendship_levels |
| enemies | monster_types (one row per type, its id on each disc) |
| model and sprite references | characters `battle_sprite`, `field_sprite`, `walk_sprite`, `dialogue_faces`, `combat_model_row`; monster_types `sprite_index`, `model` (`@disc` columns where discs differ) |

## 1. Tools

| Tool | What |
|---|---|
| `tools/data/extract.py` | every table of every disc to `Work/data/<disc>/`, each table's round trip, then the merge; `Work/data/report.txt` |
| `tools/data/merge.py` | the merged tables (`Work/data/merged/`) with the overrides applied and checked; `--init` writes the missing header-only override files |
| `tools/data/diff_overrides.py` | an edited copy of the merged tables -> override rows (§7); `--schema BASE`: what changed since an older copy |
| `tools/data/schema_doc.py` | writes §11 from the tables' column definitions (`--check`: is this file current) |
| `tools/data/common.py` | discs, text, column codecs, CSV, the round trip, `ArrayTable` (records by id) and `ListTable` (records to an end mark) |
| `tools/data/items.py`, `spells.py`, `specials.py`, `classes.py`, `characters.py`, `monsters.py`, `friendship.py`, `art.py` (§9a) | the tables: reader, writer, columns; `python -I <table>.py [DISC]` runs the round trip |
| `tools/data/scenefiles.py`, `battles.py`, `shops.py` (§9c) | the scene table, the scene files' tables, the battle placement tables, the shops: written back in place |
| `tools/data/battlerules.py`, `sceneobjects.py`, `bookcase.py` (§9d) | the battle files' terrain rules, AI lists, map objects and monster sets, the scene objects, the HQ bookcase |
| `tools/data/textbanks.py` (§9e) | the original Japanese discs' text banks as CSV (one per bank) and their writer |
| `tools/data/blacksmith.py` (§9h) | the blacksmith's material table: what a mithril forges, by weapon type, with weights and price |
| `tools/data/check_templates.py` | the content templates for the planned mods (`Work/templates`, `MOD_IDEAS_2026-11-17.md`): `--make` writes them (openpyxl), a plain run checks filled ones against the id lists and the target files' columns, `--structure` the columns and example rows only (nightly) |
| `tools/data/music.py` (§9f), `voices.py` (§9g) | the music and sound id tables; the tables that name voice clips (`voices.py` also extracts the clips, `DATA_FORMATS.md` §6h) |

Discs: `tools/text/x5lib.py` `DISCS` (the translated images: S1 MK-81383, S2 GS-9188, S3 GS-9203, PD 6106979). Run
everything with `python -I`.

## 2. The CSV files

- UTF-8, a header row, one row per record. Ids and bit fields as hex (`0x1A`), everything else decimal; a writer takes
  either. A `raw` column is hex digits (bytes nothing reads yet). Empty = none.
- **Stored** columns are written back. **Info** columns (names, descriptions, derived values) are for reading; the
  writer ignores them. §11 marks each.
- Lists that end with a mark (start rows, class rows, promotions, the hero list, special effects, the monster aliases)
  are written in the CSV's order (`start_order`, `order`, `position` give it). Tables of records by id need every id.
- The `where` column of §11 gives the engine's address in S3 (other discs: the table modules' address tables).

## 3. Tables and the round trip

Round trip: read the disc's blocks, write the CSV, read the CSV back, write the binary from the CSV alone, compare with
the disc. Every copy of a table (class rows in X033, X031, X046 and the PD's X044, ...) is written and compared too, so
the round trip also proves the copies are identical. **Every table round-trips on all four discs** (11 Nov 2026,
`Work/data/report.txt`).

| Table | S1 | S2 | S3 | PD | Binary (S3) |
|---|---|---|---|---|---|
| items | 256 | 256 | 300 | 300 | X002 item rows 0x0602D54C (24 B), X011 icon offsets |
| spells | 52 | 61 | 74 | 77 | X002 0x0602F16C (20 B); X014 effect slots 0x0609B0D0 (S3, PD) |
| weapon_spells | 21 | 24 | 31 | 31 | X002 0x0602F734 (5 B) |
| specials | 188 | 201 | 256 | 256 | X013 0x06086D18 (4 B, 0xFF after); status lists 0x0608711C-0x060871DC (S3, PD) |
| special_effects | 155 | 167 | 216 | 216 | X013 0x06087B0C to the file's end ({u16 key, u16 descriptor}) |
| special_chance | 8 | 8 | 8 | 8 | X013 0x060871DC, 0x060871E4 |
| effect_types | - | - | 37 | 37 | X014 0x0609B164 (s16) |
| classes | 70 | 70 | 107 | 108 | none (text and code: see the table) |
| weapon_types | 32 | 33 | 37 | 37 | none (text; the id decides the kind) |
| characters | 60 | 60 | 60 | 60 | X033 start rows 0x0607D4E6 (+ X031; S1 + X046), X013 support types 0x06087278 |
| character_classes | 32 | 65 | 142 | 143 | X033 class rows 0x06079030 (123 B; + X031, X046, PD X044) |
| promotions | - | - | 60 | 60 | X024 0x0028E1F4 (+ X018, X023, X027) |
| hero_list | 6 | 6 | 5 | 5 | X002 0x0602D544 |
| monsters | 142 | 191 | 212 | 212 | X019 records 0x060A0EB0 (0x4C B); X013 creature lists 0x06086C98 (S3, PD) |
| monster_aliases | - | - | 28 | 26 | X005 0x06041824, X014 0x0609CED0 |
| friendship_pairs | 1770 | 1770 | 1770 | 1770 | X013 0x0608736C |
| support_bonuses | 15 | 15 | 15 | 15 | X013 0x06087330 (pointers) and its value rows |
| friendship_levels | 8 | 8 | 8 | 8 | X013 0x06087270 |
| element_bonus | 20 | 32 | 75 | 76 | X013 0x06086A40 (8 B; S1 32 B: a word per element) |
| weapon_ranks | 5 | 5 | 5 | 5 | X002 0x0602D39C, X013 0x06086D04 |

Each disc's addresses are in its table module (`PLACES`, `SPELLS`, `POWER`, ...). They were found by following S3's
code that loads each table into the other discs' modules (the same instructions, another literal), or by the content
where the code differs (S1's attack-rank table, X002 0x0602B1F8, then checked against S1's code).

## 4. The merged tables: one project id per thing

The four discs number many things differently. The merged tables (`Work/data/merged/`) give each thing **one project
id** and keep each disc's own id beside it.

- **Project ids (`sf3sync_id`).** S3's id (S3 is the engine and the base). A thing only another disc has keeps that
  disc's id where it is free (the PD's spells 74-76, class 0x6B, item 0x12B), else it is appended after the highest id.
- **Per-disc id columns** `S1_id`, `S2_id`, `S3_id`, `PD_id`: the thing's own id (or `/`-joined key) on that disc, raw,
  several space-separated when a disc has it more than once. Empty: that disc doesn't have it.
- **Values:** the first disc in the order **S3, PD, S2, S1** that has the thing. Where another disc holds a different
  value in at least one row, a column `<column>@<disc>` (`price@S1`) gives that disc's value in every row: `same`,
  `none` (no such entry on that disc: it lacks the thing, or 0 / blank in a column where 0 means none: learned
  spells, specials, items, types, modifiers, supports) or the value. Before comparing, every reference is translated to
  project ids (items, spells, specials, classes, characters, element rows, weapon-spell rows; an item modifier's value
  by its kind: 17 a weapon-spell row, 18 a special).
- **One place per value.** No table repeats another's values. `name_slots.csv` is a table of its own (the disc slots
  that are no character). Name columns next to an id (`class_name`, `character_name`, `learn1_spell_name`, ...) are
  **informational and ignored on import**.
- **Matching** (how a disc's thing is found to be the same thing):

| Table | Rule |
|---|---|
| items | the item registry (`data/registry/items.json`, `REGISTRY.md`): S3's ids, the PD's 0x12B, S1's and S2's own items from 0x12C |
| spells, specials, classes | the same id with the same name (case, spacing and the item-spell `*` ignored), a near name (S2's "Sumonner") or the same values; else the same name at another id; else appended (S2's Pacify, Tsunami, Wind Wing, Holy Cane, Discharge: other spells at S3's ids). Unused slots ("Reserve", "???") are left out |
| characters | **by identity**, not slot: S3's slots are the ids; another disc's slot is the port's map first (`tools/port/port_scenes.py` charmap: S2's Julian 0x1F -> 7, Gracia 0x28 -> 0x1F), then the character of the same name. Every other slot is a **name slot** (`name_slots.csv`): a story speaker who never joins, or a name the text uses (Imperial, Republic, PC52, ...), with its id on each disc |
| weapon_types | the same id (the id decides the kind: type / 10) |
| element_bonus, weapon_spells | by content |
| monsters | enemy types (§5) |
| the rest | by their own key (pairs, levels, ranks, types) |

- **References to characters** (class rows, promotions, friendship pairs) go through the character map; a disc's rows
  for name slots (S1's and S2's friendship rates of speakers) are left out and counted in the report.

### 4.1 The project's id ranges

The merged tables and the overrides take the expanded lists' ids. The engine's byte fields are widened by the decomp
where an id passes 255 (specials, items: `REGISTRY_SITES.md`).

| Ids | Range | Note |
|---|---|---|
| items | 0x000-0x1FF | 9-bit item words (0x4000 cracked) |
| characters | 0-126, not 60 | 60 is the leader alias and turn mark (registry plan A); 127 the scratch record |
| classes | 0x00-0xFF | the merged table states each class's `tier` and `promotes_to` instead of the id rule |
| specials | 0x000-0x1FF | the merge already needs 0x100 (S2's Flame Prison) and 0x101 (S1's Demon Call) |
| spells | 0x00-0xFF | text code 0x15 masks with 0x7F today |
| enemy types | 0x000-0xFFFF | numbered by the merge; a battle's bank maps them to its unit ids (`MONSTER_BANKS.md`) |
| element rows, weapon-spell rows, support types | 0x00-0xFF | |

### 4.2 How a disc's ids resolve at build time

A disc's content (its scenes, battles, shops) names that disc's ids. For each disc the build makes a lookup from the
merged tables: disc id -> the row whose `<disc>_id` holds it -> the project id. The scene compiler and the battle
converter write project ids (S3's content keeps its ids). A value a scenario should keep (S1's Force Blade) is in the
row's `<column>@S1`; a build of that scenario's content can take it (`items.json` `values.per_scenario`). Enemy types
resolve per battle: a battle's placements name its disc's monster ids, the lookup gives the types, and the build
writes the battle's bank (types -> the unit ids 0x80-0xBB).

## 5. Enemy types

An enemy **type** (stats, AI, attacks, drops, model, sprite) is separate from **where it is used** (battle
placements: battle data, the battle editor). `monster_types.csv` has one row per type:

- `sf3sync_id`: the type's project id. S3's monsters keep their ids (0x000-0x0D3); a record no earlier disc has (in
  the order PD, S2, S1) gets the next id.
- `S1_id` .. `PD_id`: the monster id on each disc. **A record with the same name and the same values on another disc
  (references translated) is the same type.** Of 757 records (S3 212, PD 212, S2 191, S1 142), 290 are an earlier
  disc's type: PD 179, S2 73, S1 38. That leaves **467 types**.
- `based_on`: an earlier type of the same name that this one varies (239 such: the same monster with other stats on
  another disc). The merged row is always complete; `based_on` says where it comes from.
- `sprite_index`, `model`: the map sprite set and combat model (S3, PD: the alias lists or the id; S1 and S2: not
  located yet). The project's types may name any sprite and model, also past the discs' counts.

**Adding a variation:** an override row in `data/overrides/monster_types.csv` with a new `sf3sync_id` (any free id), its
`based_on`, its `name`, and only the columns that change (`max_hp`, `attack`, ...). The merge copies the base type's
values, then the filled cells. A battle then places the new type id.

An override row for an existing type may also give the type's `S1_id` .. `PD_id`: they name the type even if the merge
renumbers it (the diff tool writes them).

## 6. Overrides (`data/overrides/<table>.csv`)

The project's own values: changes and new entries. Each file has `sf3sync_id`, `based_on` where the table takes it,
the project's text (`name`, `description`), every stored column, `@disc` columns where wanted, and `note` (ignored).

- **A row with an existing sf3sync_id** changes only its filled cells.
- **A row with a new sf3sync_id** is a new entry: its `based_on` row's values first (if given: another sf3sync_id of
  the table, `0x07/0x20` for a class row), then the filled cells; the parts of a `/`-joined sf3sync_id fill the key
  columns (character, class) left blank. Every stored column that all merged rows have must then be filled.
- Info columns are ignored, except `name` and `description` (the project's text: the text compiler takes it).
- **Checks** (`merge.py`, in the report): ids in §4.1's ranges, not reserved; every reference names an entry of the
  merged table it refers to; every value within its column's size.
- The files hold the project's data only: they are empty until the user's edits come in through the diff tool.
- **What a build applies (16 Dec 2026).** Builds don't write `data/overrides` into the engine's records: the items come
  from the built X002 and the banks' rows (`banks_build.item_rows`), and the merged tables are read only where a step
  names them (the specials block, the monster bank's battle units). A player's **edit set** (the data editor,
  `docs/DATA_EDITOR.md`; the mod file action `changes`, `docs/BUILDER_MODS.md`) is applied by `tools/data/table_pass.py`:
  for a table a ticked set changes, the build's own rows with `data/overrides`, then with `data/overrides` and the sets
  in load order; only the cells that differ are written, so `data/overrides` alone still writes nothing. Applied today:
  **items** (X002's rows, ids 0x000-0x12B, the table's place from the build's map; the banks' rows 0x12C-0x13D). Not
  applied yet, and refused by the builder by name: the other tables, an item's `name` and `description`, a scenario's
  own value (`<column>@S1` ...: every bank shares one X002), new entries. Each value is checked against its column's
  range (`Col`) before the build and again when written.

## 7. Editing a copy of the merged tables

The user edits a copy (`Work/data_edit`, copied from `Work/data/merged` at 19:52 on 11 Nov 2026; that state is kept as
`Work/data/snapshots/merged_2026-11-11_1952`). The diff tool turns the copy into override rows:

    python -I tools/data/diff_overrides.py "Work/data_edit" [--dry-run]

- An edit is a cell where the copy differs from BASE, the merged tables it was copied from, so the merge's own changes
  since are not taken for the user's. Every `extract.py` run keeps a snapshot of the merged tables
  (`Work/data/snapshots/merged_<date>_<time>`, only when they changed); without `--base` the tool takes the snapshot
  that shares the most rows with the copy. `--no-base` compares with the fresh merge instead (every difference counts).
- In a `@disc` column an older copy's blank means `same` and 0 means `none`; a blank there is never an edit.
- Rows are matched by sf3sync_id (a copy made before it existed: by its `id`, `type`, `row` or natural key); enemy
  types by their per-disc ids (their project ids can move).
- A column the schema renamed takes the edit (`RENAMES` in the tool, or a new column that holds BASE's values of the old
  one); edits it cannot place are listed.
- New rows become override rows with all their filled cells. Deleted rows are reported, never applied.
- Existing override rows are kept; the diff's cells are written into them by key. The copy is never written.
- `--schema BASE` lists what changed between BASE and the fresh merge: rows, columns added, removed and renamed, and per
  column the values that changed (`Work/data/changes_since_copy_1952.txt`).

## 8. The roster sheet

**Nothing from the user's roster sheet is used.** The sheet is a draft; the overrides are empty and the merge does not
read it. `tools/data/roster_import.py` is kept, and refuses to run without `--confirm`: it imports only on the user's
request.

## 9. Unknowns (named, not silent)

| Table, column | What is not known |
|---|---|
| spells.target | value 3 (Blessing 0x46): its exact targeting |
| specials.unknown | the status list 0x060871BC: empty in S3 and the PD, its effect unknown |
| specials (S1, S2) | the status lists: S1's and S2's code keeps them elsewhere (not located); their columns are empty |
| hero_list (S1, S2) | the values (0x03, 0x23, 0x07, 0x27, 0x2B, 0x2A) look like class ids, S3's are character ids: what S1's and S2's equip check passes is not checked |
| monsters.caster_kind | 0-3 per record: what each value makes the AI cast |
| monsters.ai_flags | the bits are not all named |
| monsters.special5-12, reinforcement, weapon_type1, pad | 0 on every disc (the unit record's character fields) |
| character_classes.ai_class, ai_weight, ai_slot1-6 | characters' AI bytes: a few rows hold 1; the engine zeroes ai_class at every battle |
| characters.skillN_unused | the start row's byte the new game doesn't read |
| special_effects.key | keys past 0xFF (0x103): the engine's other uses of the list |
| support_bonuses.type_name | only types 2, 4, 8, 10, 12 are named by code; the rest are not named by code |
| items.flags 0x20, 0x40 | names from the registry ("rare message only", "healing (higher tier)") are not confirmed |

## 9a. Art mappings: faces, portraits, sprites, icons, models (`tools/data/art.py`, 11 Nov 2026)

Which picture, sprite sheet or model belongs to which character, tier, NPC, monster, item or spell. Tables like the
others (per disc, raw ids, the round trip; `extract.py` writes them, `merge.py` merges them under the project's ids).
A cell names an **asset**: `<FILE>:<n>`, a KAO block, a FACE64 slot, an icon, a sprite sheet or a model's sub-model
(the pictures are in `Work/data/<disc>/portraits`, `icons`, `sprites`: `DATA_FORMATS.md` §6-6b); in the merged tables
`<disc>/<FILE>:<n>`, so a row whose discs use their own pictures shows them in its `@<disc>` cells; two discs'
assets with the same bytes count as the same (`same`: the merge compares an asset cell by the content hash of the
block, slot, icon, sheet or model container it names, `art.same_asset`, 12 Nov 2026). The module bytes
hold file ids, offsets, sectors and sizes; the writers work them out from where the assets are in the built files
(a bigger picture moves the ones after it, and nothing in the CSV changes). What is neither mapping nor derivable (the
'none' form of a few entries, the sprite rows' order, S2's first model files) is in
`Work/data/<disc>/art/<table>.json`, written when the table is read. Every table rebuilds its module bytes on every
disc that has it (round trips in `Work/data/report.txt`).

| Table | Key | Asset / values | Module bytes it writes (S3 address) | Discs |
|---|---|---|---|---|
| `dialogue_faces` | face (c + 60 x tier for characters, NPC faces above) | `portrait`: a KAO block | X022's face table, its last 300 x 12 bytes (S1, S2: 256; 0x060765B0): {KAO file id, block offset, slot size} | all |
| `npc_faces` | a sprite's key (its sprite data +0x22) | `face`, `face_b` (face ids; S3's code reads `face`) | X002 0x0602D3B0 list, -1 ended (S1 +0x2A0C, S2 +0x2D14 with 4-byte rows) | all |
| `portrait_slots` | row = FACE64 file x 64 + index (character c: (c / 20) x 64 + c; FACE64D from 0xC0) | `tier0`-`tier3`: the slot in the row's FACE64 file | X017 0x0608D8C8 [4][64][4] u32 offsets, copies in X008 and X025 (S1: X032) | all |
| `monster_portraits` | FACE64M slot | `classes` shown with it | X017 0x0608E8C8 (groups split by 999, -1 ended), copy in X008 (S1: X032) | all |
| `character_sprites` | character, tier | `battle_sprite`, `hud_figure` (CBPnn), `field_sprite_small`, `field_sprite` (CBFnn), `walk_sprite_small`, `walk_sprite` (CBWnn): sheets | X007 0x0605C650, X022 0x06075EE0, X008 0x0605B0F4 rows {character, file, per tier two {sector, size / 16}} | S2, S3, PD |
| `monster_sprite_sets` | monster sprite index | `hud_figure` (ENEMY.CHP), `map_sprite` (ENEMYS.CHP = ENEMYS2.CHP): sheets | X007 0x0605CCE0, 0x0605CFE0: 192 x {sector, size / 16} | S2, S3, PD |
| `item_icons` | item | `icon`: an ITEM_CG picture | X011 0x0606BAAC u32 offsets, copies in X021 and X026 (S2 on) | all |
| `spell_icons` | spell | `icon`: an ITEM_CG picture | X011 0x0606B980 u32 offsets from the first spell icon, copies in X021, X026 (S2 on), X032 | all |
| `combat_models` | character, tier, slot | `model`: S3 / PD a sub-model (container) of the character's X8PCnnX pack (n counts the present ones in tier x 4 + slot order); S1 / S2 an X8PC file | X014 0x0609AA00 packs {file, stride (the file's container spacing), mask} (S3 59 rows, the PD 60); S2 0x0609A5C4 {first file, nibbles}; S1 0x060975A8 u32 files | all |
| `monster_model_files` | monster model | `file`: an X8PC file | X014 S1 0x060975A8 + 4 x (168 + model) (the other discs find it by rule) | S1 |
| `monster_models_s2` | monster (S2's id) | `model` | X014 S2 0x0609A528 u16 pairs to 0xFFFF (S3's and the PD's are `monster_aliases`) | S2 |

Notes:
- X011's item icon offsets are `item_icons`' alone: the items table's `icon_offset` is info since 12 Nov 2026 (shown
  for reading, ignored on write; the merge makes no `icon_offset@<disc>` columns, overrides of it are ignored).
- S1 keeps no party, field or leader rows of this layout (its X008 has 52-byte rows, not mapped) and no ENEMY*.CHP;
  S1's monster -> model is a chain of compares in X014's code (0x06091ED4), not a table.
- The writers refuse lists that outgrow the disc's (npc_faces, monster_portraits, monster_models_s2) and sprite rows
  whose sets are in more than one file; an asset of another disc must be copied into this disc's file first.
- The art tables are in `MERGED_TABLES` (12 Nov 2026): each has its header-only override file in `data/overrides`
  (`merge.py --init`) and `diff_overrides.py` turns edits of their merged copies into override rows. An override names
  an asset as the merged tables do (`PD/KAO005.DAT:1`); a builder writing it to another disc copies the asset first.

## 9b. Combat scenery: stages and backgrounds by battle and terrain (`tools/data/scenery.py`, 12 Nov 2026)

Which stage (X2ST file: the 3D ground) and background (BTLENKEI.DAT entry; S1: X4EN file) a combat uses. The pictures
and geometry themselves are `DATA_FORMATS.md` §6f. Round trip into X014 on every disc (OK, 12 Nov 2026).

| Table | Key | Stored | Where (X014) | Discs |
|---|---|---|---|---|
| `battle_scenery` | map (the battle map's file id; the PD's own battles 4401-4410) | `stage` (X2ST file id, or the address of a `terrain_stages` list), `background` (BTLENKEI.DAT entry), `mode` (1-3: which VDP2 bank x014_backdrop fills; 0 none), `flag`, `end` (0xFFFF) | S3 0x06099EDC, S2 0x060999A0, PD 0x0609A110: 16-byte records to -1; not listed: the first record's | S2, S3, PD |
| `terrain_stages` | list, terrain (0-7) | `stage` (X2ST file id) | the lists the records point at (S3 0x06099E9C; S2 three) | S2, S3 |
| `s1_battle_scenery` | map | `scenery` (number: n, 0x100 + n, 0x200 + terrain) | 0x06097A8C pairs to -1 (28); not listed: 0x200 + terrain | S1 |
| `s1_scenery_stages` | scenery | `stage` (X2ST file id, -1 none) | 0x06097BB0 (30), 0x06097C64 (12), 0x06097C28 (15) | S1 |
| `s1_gdi_terrain` | terrain (0-15) | `scenery` | 0x06097B70 (GDI.MPD picks by terrain) | S1 |

Info columns name the files (`map_name`, `stage_name`), the background asset (`BTLENKEI.DAT:<n>`; S1 `X4ENnnn.BIN`).
The merged copies stack the discs (`sf3sync_id` = `<disc>/<key>`: file ids are each disc's own); they are in
`MERGED_TABLES` (12 Nov 2026, `merge.STACKED_TABLES`), each with its header-only override file in `data/overrides`.

## 9c. Scenes: the scene table, the scene files' tables, battles, shops (12 Nov 2026)

`tools/data/scenefiles.py` (X002's scene table and every X1*.BIN's field tables), `tools/data/battles.py` (the battle
placement tables), `tools/data/shops.py` (X023's lists and the scenes' shop calls). Tables like the others: per disc
(`Work/data/<disc>/<table>.csv`, raw values, nothing changed), the round trip (CSV -> the bytes, compared with the
disc), `extract.py` writes them, `merge.py` stacks them. **Every table round-trips on all four discs** (12 Nov 2026,
`Work/data/report.txt`; `python -I tools/data/<module>.py [DISC]` runs one module's).

**The tables keep their places.** Each table is written back where it is in its file (the decomp's builds keep the data
in place too): a list may get shorter (zeros after its end mark) but not longer than the bytes it has; a fixed array
(the battle tables' 52 slots, 16 regions ...) holds what it holds. Where each table is, how much room it has and the
bytes nothing reads (below) are machine values in one manifest per file: `Work/data/<disc>/scenes/manifests/<FILE>.json`
(the scene files, S1's X002.BIN for its warps), `Work/data/<disc>/shops/manifests/X023.BIN.json` and `shop_calls.json`.
The writers take the values from the CSV and the places from the manifests; they patch the original file. (The shop
lists have a second way since 14 Dec 2026: the Extension Extended shop lists, `tools/data/shop_inventory.py`, lays the
owner's workbook out anew in each bank's X023 at build time, longer lists included; ENGINE_NOTES "The shops, X023". Since
16 Dec 2026 the ticked edit sets' `tables/shop_inventories.csv` follow the workbook there, a later set's list replacing an
earlier one: `docs/DATA_EDITOR.md`, Builds.)

**Keys and merged copies.** Rows are keyed by the file (`X1BEER.BIN`), the list's address where a file has several
(`list`: the address in the scene's memory, as the scene's code names it; the header's comes first), and the place in
the list. Scene files, file ids, message ids, flags and monster ids are each disc's own, so the merged copies stack the
discs: `sf3sync_id` = `<disc>/<key>` (`S3/X1BEER.BIN/0x060625C8/0`), `scenario` the disc, and the key again in that
disc's `<disc>_id` column (blank on the others). In `MERGED_TABLES` (`merge.STACKED_TABLES`, 12 Nov 2026) with a
header-only override file each (`data/overrides/<table>.csv`): an override row names a disc's entry by its
`sf3sync_id` and changes its filled cells; a new row needs every stored column. Applying the merged rows
back to a disc's files is the builder's step (each table's writer, the disc's own rows).

| Table | Key | One row is | Where | S1 | S2 | S3 | PD |
|---|---|---|---|---|---|---|---|
| `scenes` | row | a scene (room, town, battle, cutscene): location, X1 file, battle id, X5 bank, music, map, mode, sprite sheet | X002 16-byte rows (S3 0x0602F7D0) | 173 | 206 | 169 | 30 |
| `scene_fronts` | entry | a battle row's map, music and sheet per front (1-4) | X002 40-byte entries after the scene table's pointer | 8 | 11 | 9 | - |
| `warps` | file, index | a way out: the section (the row being left), exit, the scene and entry it leads to, the guard flag | header slot 2 (+0x18); S1: one table in X002 0x0602DBB8 | 631 | 865 | 888 | 62 |
| `entries` | file, index | where the leader stands for an entry number | field header slot 4 (+0x30; S1 slot 3) | 844 | 759 | 605 | 19 |
| `place_names` | file, index | a place the guide names (message, flag, map id or x, z) | field header slot 8 (+0x60) | - | 127 | 84 | 0 |
| `actors` | file, list, index | a person or object placed (code, condition, script, x, y, z, angle) | field header slot 3 (S1 2); the casts passed to X022 exports 8 / 9; a battle's map objects (slot 32, §9d) | 1546 | 2079 | 2113 | 53 |
| `talk` | file, list, index | an event: talking to an actor, an item used on it, a chest or a cell examined (kind, who, condition, action) | header slot 1 (+0x0C); the tables passed to X022 export 10 | 2542 | 3037 | 2723 | 1 |
| `battle_units` | file, table, slot | a unit placed: who, cell, item, arrival, AI mode, facing, side, flags | the placement tables (`BATTLE_TABLES.md` §1) through P (battle header slot 3, S1 slot 2) | 1404 | 1361 | 2392 | 229 |
| `battle_ai_triggers` | file, table, slot, trigger | a trigger set (region, action, param, mode); the unset ones (0xFF) have no row | slot +19 | 543 | 407 | 538 | 20 |
| `battle_ai_orders` | file, table, slot, mode | an order set (target, p1, p2); unset (0xFF 0xFF 0) no row | slot +35 | 617 | 928 | 945 | 45 |
| `battle_regions` | file, table, region | a region (kind, 4 corners) | table +0xA9A (S1 +0xEAA) | 213 | 192 | 276 | 10 |
| `battle_points` | file, table, point | an AI point | +0xBBA | 213 | 361 | 426 | 18 |
| `battle_paths` | file, table, path | a path (stop, count, 4 points) | +0xC3A | 61 | 94 | 135 | 8 |
| `battle_spawns` | file, table, spawn | a spawn point and its flag | +0xEFA, P+8's byte arrays | 325 | 339 | 204 | 0 |
| `battle_sides` | file, side | per side: the sides it doesn't attack, the sides it supports | P+0x0C, P+0x10 u16[16] | 576 | 512 | 656 | 160 |
| `shop_lists` | list | a shop's stock (items, space-separated) | X023's shop pointers (S3 0x0607D718) | 40 | 40 | 40 | 40 |
| `shop_deals` | list | a town's deals (S3, PD: its flag) | X023 deal lists | 13 | 14 | 14 | 14 |
| `shop_rare` | list | a town's rare items and their flags | X023 rare-item lists | 12 | 13 | 13 | 13 |
| `shop_calls` | file, call | a scene's call that opens a shop: keeper, shop id, first line, first label | the scene's code (X023 exports 1, 2) | 30 | 27 | 24 | - |

**How the tables are found.** A scene file's header is a row of 12-byte slots, each a jump stub or a data word; the
layout tells field from battle (S2, S3, PD: field `SDDDDSSSD` = init, talk, warps, actors, entries, start, objects x2,
places; battle `SDDDS...` = init, talk, warps, P, hooks; S1: field `SDDDSSS` = init, talk, actors, entries, start,
objects x2, battle `SDDS...` = init, talk, P, hooks). More talk tables and actor lists are passed in code: to X022
export 10 (set_talk: the HQs' and inns' tables by story stage), 8 (cutscene_start: a cast that replaces the scene's
people) and 9 (actors_add), the same three slots on every disc; they are found from the scene code's calls (the
register r4 at each call, followed through a helper that passes its own r4 on), and each must be well formed (a talk
table: 12-byte records with +6 zero, ended by `FFFF0000` and 8 zero bytes; an actor list: 24-byte records ended by
code -1). The library's cutscene openers copy a cast template to the stack (a block move with r4 = r15, r5 = the
template) and pass the copy: the template is the list (`source` "cutscene_start (copied)"). Beside the header's: talk
tables S1 38, S2 35, S3 35, PD 0; casts S1 106, S2 130, S3 296, PD 35. Calls left unresolved: S1 1 (X1S_RM04), S2 5
(X1AIROJI, X1STJI, X1SUWAN, X1SWA_JI and X1BTL228's actors_add), S3 and PD 0 (`problems.txt`). Checked against S3's scene
C: every table its calls name (23 set_talk, 123 cutscene_start / actors_add) is found (an empty list, as X1D_SAN's
cast at 0x06062110, has no rows: its end mark is all it has).

**What the ids refer to** (the column reference, §11, has every column):
- `scene`, `section` / `from_scene`, `row`: rows of `scenes` (the disc's scene numbers). `entry`: the `entries.entry`
  of the scene led to. `exit`: the way out the field takes (its exits, the scene's exit requests; a battle's 1 won, 2
  lost, 62 egress); 63 any.
- `x1`, `x5`, `mpd`, `chr`, `map1-4`, `chr1-4`: the disc's file ids (directory indexes; info columns name the files).
- `music`: music ids (`MUSIC_AUDIT.md`). `location`: the place name, text `PLACE + location - 1` of every bank. S2's rows 33-35 (battles 227-229, whose text names Storich and Aspia Castle) are named by their maps instead (`tools/data/place_fix.py`, 20 Nov 2026): Ruins outside Anafect, Anafect West Plains, Edmund's Camp; the disc's text is unchanged.
- `battle`: the battle id (won: flag 0x380 + id). `mode`: game state +0x103 (1-3 fronts, 4 extra monster sets).
- Message ids (`talk.action` 0x100-0xFFFF, `place_names.message`, `shop_calls.first_line` / `first_label`): the
  row's dialogue bank (`scenes.x5`). Flags (`condition`, `flag`, `guard`, the battle `param` of flags 0x8 / 0x2000):
  event flags (`tools/text/flagindex`, `TEXT_BANKS.md`); 0xFFFF none.
- `actors.code`: 0-59 a character (`characters`), else a sprite id of the row's sheet (`scenes.chr`; `npc_faces`
  maps a sprite's key to its portrait). `talk.who`: an actor id (61, 62 ... in the order of the scene's list; info
  `actors.actor`) or a cell / chest id (the map's event grid, `DATA_FORMATS.md` §6e).
- `battle_units.unit`: a monster id on that disc (`monsters`; X019 records), or the codes in §11. `character`: a
  character id. `item` (and the shops' items, the chests' `talk.action` low 9 bits): `items` ids.
- `script`, handler actions (0x06xxxxxx): addresses in the scene's code or data (the scene C names them).
- `shop`: a shop id (its list: id % 100, + 20 from 100); `keeper`: an actor id.

**Bytes nothing reads** (kept in the manifests, laid back by the writers): the battle tables' slots, regions, points,
paths and spawn points past their counts (leftover placements on every disc, the most in S3's X1BTL330-339 and
X1BTL399; 0xFFFF fill in the points), the spawn-flag bytes past the count, a warp table's end word (S2 X12BAL_2's
table ends on 0xFFFFFFFF, which ends it for X002's resolver). Constant on every disc and kept as columns: `talk.unused`
(0), `battle_units.unused47` (0), `battle_regions.unused` (0), `battle_paths.unused` (-1). `actors.unused` (+22) is
not read by X008 but varies (kept as a column). The S3-layout tables' last 8 bytes (zero on every disc) are not written.

**Disc notes.** S1 keeps its warps in X002 (one table, sections by scene) and has no place names; its battle tables
have 72 slots (regions 0x410 later, no 8-byte tail); its actor ids count only the actors shown (`ENGINE_NOTES.md`
"Scenario 1's engine"). X1BTL99 (the debug battle, the same file on S1, S2 and S3) is S1-shaped and loads at
0x06060000. S2 X1SAR_S2.BIN has no header the tables use (no tables). The PD has no scene_fronts table and no shop
calls (its X023 lists are S3's).

**Writing order.** `battle_units` before `battle_ai_triggers` and `battle_ai_orders`: a unit added past the disc's
count starts with no orders and no triggers (its stale slot's AI is not taken over); its rows in the AI tables then set
them. Lists that share bytes (`shop_lists` whose `shared` names other lists) must stay equal.

**Open.** The battle files' terrain rules, map objects and monster sets, the scene objects and the bookcase are §9d.
`shop_calls` patches the call's literal or immediate in the original scene file; a decomp build has the values in its
C (the C would take them from the CSV: not wired). Tables passed in code through a data table or a register no call
site resolves are not found: the scan lists the calls whose r4 it could not resolve in
`Work/data/<disc>/scenes/problems.txt` (in battle files the same three addresses are X012's exports, called without a
table, so not every one there is a miss).

## 9d. Battle rules, map objects, scene objects, the bookcase (12 Nov 2026)

`tools/data/battlerules.py` (the battle files' terrain table, the AI's lists by movement type, the map objects' lists
by front, the monster sets of slot 42), `tools/data/sceneobjects.py` (the scene files' object lists),
`tools/data/bookcase.py` (X025). Like §9c: per disc, raw values, the round trip, written back in place (a list may
shorten, not grow past its bytes), `extract.py` writes them, `merge.py` stacks them (`sf3sync_id` = `<disc>/<key>`).
Places and room in machine manifests: `Work/data/<disc>/battle_rules/manifests/<FILE>.json`,
`Work/data/<disc>/scene_objects/manifests/<FILE>.json`; what the scan could not resolve in each folder's `problems.txt`.
**Every table round-trips on all four discs** (12 Nov 2026).

| Table | Key | One row is | Where | S1 | S2 | S3 | PD |
|---|---|---|---|---|---|---|---|
| `battle_terrain` | file, type | a movement type's 16 terrain bytes (low nibble cost / 32, high nibble land effect 1 15 %, 2 30 %; 0xFF impassable) | the table header slots 37 and 38 read (S1: X012 0x0607B65C, one for every battle) | 13 | 434 | 420 | 126 |
| `battle_type_lists` | file, type | the rank list (slot 39) and bonus list (slot 40) movement type 0-15 reads | the two pointer arrays (S1: X012 0x0607B7AC, 0x0607B8DC) | 16 | 496 | 640 | 160 |
| `battle_lists` | file, list | a rank or bonus list's bytes (space-separated hex) | what the pointers name, each up to the next list or table | 8 | 248 | 320 | 80 |
| `battle_objects` | file, front | front 1-4's map objects: an actor list (0 none) | header slot 32 (+0x180), four words | - | 124 | 160 | 40 |
| `battle_extra_sets` | file, site | a 16-bit literal 0x1000 \| id the slot-42 hook lists: a monster set loaded beside the sheet in mode 4 | the hook's pool words | - | - | 4 | - |
| `scene_object_lists` | file, list, index | an object list entry: its places, work area and place (16.16) | the array the scene passes to sc_lists_start (20-byte entries, ended by places 0) | 598 | 954 | 943 | 20 |
| `scene_objects` | file, places, index | a scene object: the map's scenery record it takes over, parent, kind, script | the places lists (8-byte records, ended by -1) | 895 | 1439 | 1312 | 20 |
| `bookcase` | entry | an HQ bookcase entry: portrait, condition, the message ids it shows | X025's table (S3 0x06078C24, 16 bytes each; 0x7FFF starts a section) | - | 137 | 198 | 198 |

**How they are found.** The S2, S3 and PD battle files carry the rules in their own data, read by header hooks that
are the same code in every file (`lib_battle1.c`: 37 a unit's terrain costs, 38 its land effect, 39 a tied target's
rank, 40 a score bonus). Each table is the in-file literal its hook loads; 39 and 40 load an array of 16 pointers (by
movement type, unit record +0x51) to the lists; a list's bytes run to the next list or table. S1 keeps the same rules
once in X012 (functions 0x06070F4C, 0x06071048, 0x060710A8: its rank lists are 32 bytes, its bonus lists class / value
pairs ended by 0xFFFF); its rows have `file` X012.BIN. Where the hook is the scene's own code (S3 X1BTL330-339 and PD
X1BTLP05: slot 37 gives terrain costs by unit) there are no terrain rows: the unread table in the file stays as the disc
has it. The terrain table's rows run to the first list (14 types on S2, S3, PD; 13 on S1). Map objects: slot 32's four
words (by front, game state +0x101) name actor lists, read with `actors` (source "map objects (slot 32, front n)";
X007 0x0605B67C places them, from the first free actor id). The monster sets: slot 42 is code (the scene's units for
X007's list); its 16-bit literals with bit 12 set are the sets (S3 X1BTL324 0x10BD twice, X1BTL327 0x1041 twice; S2's
battle files have no slot 42, the PD's return none). Scene objects: every scene file carries the library's object code
(`lib_objects.c`); the lists are the arguments of the calls to the file's sc_lists_start (found by its literals,
0x0029210C and 0x060A000C). Unresolved: S1, S2, S3 X1BTL99 (the debug battle) and S2 X1BTL222 (the call's r4 is not
a constant; their lists are not in the table). The bookcase: export 0's literal that points at a 0x7FFF entry; the
entries run to the next variable (S3 and PD 198, S2 137: the loop counts 0xC5 / 0x88 + 1).

**What the ids refer to.** `type`: the movement type (unit record +0x51; `movement` labels the ones `common.MOVEMENT`
names). Terrain numbers: the map's cell terrain (the low nibble of the cell word, `DATA_FORMATS.md` §6e). A rank list
holds unit ids (slot 39 compares the first 40 with the target); a bonus list a byte per character id (S2, S3, PD) or
class / value pairs (S1). `battle_objects.list` and `scene_object_lists.places` / `objs`: addresses in the scene's
memory (`objs` is a work area past the file: 56 bytes a place, so a places list can't get more places than it has).
`scene_objects.record`: a scenery record of the scene's map (the map's model records, `DATA_FORMATS.md` §6e; 0x2000 | n
the second table); `script` an object script in the scene. `bookcase`: `portrait` a character id (0x1000 | n a portrait
of file 0xD1), `condition` kind << 12 | argument (1 joined, 2 flag set, 3 flag clear, 5 joined and promoted twice), the
other six message ids of the HQ text (file 0x300) as offsets from each field's base (x025.c).

**Open.** The scene's start may pass more object lists through a register no call resolves (above). The extra sets'
values are code literals: a decomp build has them in its C (not wired, as `shop_calls`). S1's battles have no
map-object slot (its header has no slot 32).

## 9e. Text as CSV: the original Japanese banks (`tools/data/textbanks.py`, 12 Nov 2026)

Every X5 text bank of the **original Japanese discs** (`x5lib.DISCS` S1JP, S2JP, S3JP, PDJP), one CSV per bank,
one row per string: `Work/data/<disc>/text_jp/<BANK>.csv`, machine facts in `text_jp/manifests/<BANK>.json`, the
report `Work/data/text_jp_report.txt`. The English translation is a user-supplied mod: it is never read into these
files (the other tables' discs are the translated images; the text alone comes from the originals). Not part of
`extract.py` or the merge (each bank is its own file: about 590,000 strings on the four discs).

| Column | |
|---|---|
| `bank` | the file (X5*.BIN) |
| `index` | the string's place (0 first) |
| `id` | the message id the engine opens (block = id >> 8, place = id & 0xFF): the same number, in hex |
| `text` | the codes: 0x20-0x7E as characters, the base font's kana as kana (0xA1-0xDF the JIS X 0201 half-width katakana with separate voicing marks, hiragana at 0x86-0x8F, 0x91-0x9F, 0xE0-0xFD), every other code and every control code's parameters as `{XXXX}`, a line break after `{0003}` (ignored on reading). Kanji are `{0100}` + n: the bank's own glyph n (each Japanese bank carries only the kanji it uses, `TEXT_BANKS.md`). One code, one character: nothing translated or changed. |

**The round trip** (CSV -> the bank's bytes, compared with the disc): **byte-identical on all four discs**: S1 82 of 82
banks (180,813 strings), S2 85 of 85 (200,696), S3 75 of 75 (189,173), PD 9 of 9 (20,535). The writer keeps the bank's
own Huffman trees (everything up to the first string) and codes each string with them; S1's layout puts the block
table 16-byte aligned from +4. A string with a code its trees lack: the S2, S3 and PD banks are rebuilt with new trees
(`x5lib.encode`: valid, not the disc's bytes); S1's own layout is refused (the project builds S1's text in layout S2).
`python -I tools/data/textbanks.py build S3 X5SAMPLE.csv -o X5SAMPLE.BIN` builds one bank from its CSV.

**Open.** The kanji glyphs have no character map (each bank's own 12 x 12 glyphs; a map would make them readable); the
codes 0x80-0x85, 0x90, 0xA0 and 0xFE-0xFF stay `{XXXX}`. Building a bank in layout S2 for S1 from these CSVs (the
translation's form) is the builder's step.

## 9f. Music and sound ids (`tools/data/music.py`, 12 Nov 2026)

1ST's sound tables (the pump at 0x06012E00, `MUSIC_AUDIT.md` §1.2) and X007's battle music (S3 `x007_unit_sound`),
per disc, raw values, written back in place; `extract.py` writes them, `merge.py` stacks them (`sf3sync_id` =
`<disc>/<key>`). File ids are GFS directory indexes (`Work/assets/inventory.csv`'s `dirindex`). The songs and tone banks
themselves are `DATA_FORMATS.md` §6g. **Every table round-trips on all four discs** (12 Nov 2026).

| Table | Key | One row is | Where | S1 | S2 | S3 | PD |
|---|---|---|---|---|---|---|---|
| `music_groups` | group | a group's SEQ file (loaded as SEQ bank 3; group 0 the resident bank, file 0) and tone index (99: none) | 1ST group table (S3 0x06021558, 8 bytes a group) | 18 | 21 | 31 | 31 |
| `music_tones` | tone | the TON file a tone index loads as tone bank 2 | 1ST tone table (S3 0x06021650) | 9 | 12 | 12 | 12 |
| `music_ids` | group, id | an id the group plays and its song; consecutive rows of a group form one block of the map, searched in this order | 1ST id map (S3 0x06021680; up to the volume table: a longer map is refused) | 43 | 50 | 75 | 74 |
| `music_volumes` | id | the level a music id plays at | 1ST volume table (S3 0x0602182C) | 48 | 60 | 72 | 72 |
| `effect_slots` | id | a sound effect id's (0x200 + n) byte, read where the pump starts the effect (1ST 0x06012A34) | 1ST (S3 0x06021874; the code adds the id to 0x06021674) | 104 | 132 | 152 | 152 |
| `battle_music_party` | entry | the music of a force member's turn: entry = force nibble x 3 + class tier | X007 (S2 0x0605D5D0, S3 0x0605D714); S1 decides in code, the PD's X007 has none | - | 12 | 12 | - |
| `battle_music_pairs` | monster | a listed monster's turn music (others play 5) | X007 pairs {monster, music} until 0xFF (S3 0x0605D6D4, PD 0x0605D694); a shorter list zero-fills, a longer one is refused | - | - | 31 | 9 |
| `battle_music_monsters` | monster | a monster's turn music, by monster id | X007 (S1 0x0605E49C, 154 bytes to the next table; S2 0x0605D510, 192) | 154 | 192 | - | - |

Located by measurement: the effect table's base on each disc from the code the pump uses (S1 0x0601FCCC, S2
0x060214FC, S3 0x06021674, PD 0x06021644 + 0x200), its length to the variables after it; the volume table runs to the
effect table. Code values stay in the code (S3: character 58's 56, the default 5).

## 9g. Voice clips: the sound test's list and the combat voices (`tools/data/voices.py`, 12 Nov 2026)

The tables that name a clip of VOICE.DAT (the clips themselves: `DATA_FORMATS.md` §6h, one WAV each). They hold the
clip's start sector; a sector that starts a clip is written as the clip, `VOICE.DAT:<n>` (the WAV `voices/VOICE/<n>.wav`),
any other as the number, and the writers turn clips back into start sectors from the voice file as built: a clip that
grows or shrinks moves the ones after it, and every row follows with no CSV edit. On the discs every value starts a
clip. Per disc, raw values, written back in place; `extract.py` writes them, `merge.py` stacks them (`sf3sync_id` =
`<disc>/<key>`). **Every table round-trips on all four discs** (12 Nov 2026).

| Table | Key | One row is | Where | S1 | S2 | S3 | PD |
|---|---|---|---|---|---|---|---|
| `voice_test` | entry | the debug sound test's voice n (X039 plays it from VOICE.DAT) | X018 u16 sectors (S1 +0x1B80, S2 +0x1E00, S3 and PD +0x200C = 0x0608A00C); the count is the sound test's limit (the u32 before the table) + 1 | 134 | 314 | 547 | 547 |
| `voice_actions` | row | a unit's clip for an action (an attack, a spell or item, or a kind of them), searched in row order | X045 export 0's table (0x060A0660), {s16 unit, s16 action, s16 sector, s16 length} | - | - | 321 | 323 |
| `voice_specials` | row | a unit's clip for a special, searched in row order | X045 export 1's table (S3 0x060A1068, PD 0x060A1078), {s16 unit, u8 kind, u8 n + 1, s16 sector, s16 length} | - | - | 206 | 208 |
| `voice_picks` | table, index | an entry of X045's small tables (characters 14, 38, 58; models 0x203F, 0x2090, 0x208D-0x208F) | X045 0x060A05C8-0x060A065F, {s16 sector, s16 length} | - | - | 38 | 38 |

- The counts and places are the code's: X045's table addresses are literals at 0x060A0414 and 0x060A057C, the loop
  limits at 0x060A0464 and 0x060A05C2 (S3 0x140 and 0xCD, PD 0x142 and 0xCF: the PD has two more rows of each).
  S1 and S2 have no X045. S2's sound test lists one entry past its clips (entry 313: the 0 after the table, clip 0).
- `length` is raw: the time X014 holds the combat scene for the voice (`x014_voice`); on the discs it is the clip's
  sectors (header and gap included) x 128 in every row, so an edited clip may want its rows' length changed with it.
- Not tables yet: the clips the code names as literals (X007's cries when a key character falls: S3 sectors 107,
  0xC39, 0x1BC1, 0x48A, 0x1C98, 0x2FD6 = clips 7, 151, 323, 56, 332, 536; the scenes' voice_start calls: S1 X1MARO_H,
  X1OBHONJ, X1RINJIN, X1STRI_H, X1S_RM02, S3 X1DORA, the ending's VOICEEG.DAT clips at sectors 0, 39, 82, 111, 198),
  and the PD's X1SEWIN list (412 u16 sectors at +0x2810, every one a clip start).
  They stay in the code; a moved clip leaves them pointing at the old sector until they are written as calls (like
  `shop_calls`).

## 9h. The blacksmith: what a material forges (`tools/data/blacksmith.py`, 13 Nov 2026)

One table, `blacksmith_materials` (`Work/data/<disc>/blacksmith_materials.csv`), the one the forge reads (ENGINE_NOTES.md
"The blacksmith, X027"). A row is one material (item 101 Large Mithril, 102 Small Mithril, 103 Dark Matter, 286
Orichalcum) for one weapon type: the weapons it can make (up to eight), each one's weight (the chance is the weight over
the row's sum, after the forge drops the weapons the member can't equip) and the gold asked. The row is chosen by the type
of the weapon or accessory the member wears, else by one of the member's eight weapon types; type 0x81 matches any. Rows of
one material are together; the same material may have several rows. Chances and prices are the only per-row rules in
the table: the rest (the first row that fits, class 72 or below retried with promotion, character 31) is code, not data.
**S3 and the PD 58 rows, S1 31, S2 33**; the round trip is byte-identical on all four discs (`python -I
tools/data/blacksmith.py [DISC]`). S1 and S2 have no X027: their forge code sits in the scene files and X023, with the same
table (shorter: S1's has no Silver Beak row); the project uses S3's table for S1 and S2 too. The table
is found by its first row's bytes, in every file of the disc: every copy is written with the same bytes (S3 and the PD
three: X027 twice, X023; S1 three scenes; S2 eight). The row count is fixed (the rows keep their places; a weapon list may be
shorter, not longer than eight). The manifest `Work/data/<disc>/blacksmith/manifests/materials.json` lists the copies. The
table is not in the merged set yet. TABLE_E2A0, the second table the forge's code looks in (12-byte rows keyed by item),
is empty on every disc.

## 10. Later work

- **Not located on S1 and S2:** the specials' status lists, the creature lists, the effect-slot tables (X014), the
  monster sprite and model aliases. Their columns are empty there.
- **Linked tables not done yet:** the X013 table at 0x06087A58 ({spell, level,
  ?, ?} rows before the effect list: meaning unknown), monster art tables not in §9a (X014 unit
  kinds and scale: `MONSTER_BANKS.md`; X007's battle music is §9f), friendship-level names, the difficulty multipliers. The NPC faces, portraits,
  sprite rows, icons (items and spells, with their copies) and model tables are §9a.
- **The build side:** packing the merged tables into the engine's binaries (items: `items.pack_merged`), the per-disc
  id lookups (§4.2), the widened id fields. Started 16 Dec 2026 for the edit sets: `tools/data/table_pass.py` writes the
  cells a set changes (items' rows today; §6 "What a build applies").

## 11. Column reference

Written by `tools/data/schema_doc.py` from the tables' definitions. The merged tables add: the per-disc id columns,
`sf3sync_id` (in place of `id` / `row` in id tables), `based_on`, `<column>@<disc>`, and for enemy types
`sprite_index` and `model` as columns of the type.

<!-- columns:begin -->

### items

Key: id.

Record: X002 item row (x002_item_row 0x0602BC48: 0x0602D54C + 24 x id). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `id` | id/hex 16 | item id (S3 numbering on S3; each disc its own numbering in Work/data/<disc>; the merged table uses the registry's ids, docs/REGISTRY.md) (refers to items) | record words +0x2C/+0x2E/+0x30 (low 9 bits) |
| `name` | info | English name (text bank, message items + id) | X5 bank |
| `description` | info | English description (message descs + id) | X5 bank |
| `price` | u16 | price in gold (selling: half) | +0 |
| `type` | id/hex 8 | item type: 1 consumable, 0-9 not worn, 10-99 weapon types (type / 10 < 10), 100+ accessory types, 0x81 an accessory any class may wear | +2; X002 0x0602BE40, 0x0602BC84 |
| `type_name` | info | the type's name (message types + type) |  |
| `flags` | id/hex 8 | bits: 1 cursed, 2 can crack, 4 healing, 8 cannot unequip, 0x10 rare (counted when sold), 0x20 rare message only, 0x40 healing (higher tier), 0x80 depot byte counter (S3) | +3 |
| `flag_names` | info | the flags in words |  |
| `requires` | id/hex 8 | equip rules, bits: 1 promoted, 2 second promotion, 4 hero list (hero_list), 8 male, 0x10 female | +4; x002_can_equip 0x0602BC84 |
| `requires_names` | info | the equip rules in words |  |
| `range_max` | nibble | attack range, farthest (cells; 4 and 5 need the Framework item New Attack Targeting, whose reach is the plain diamond: cells within that many steps; 6 and more reach nothing) | +5 high nibble; X012 0x0607337C, diamonds 0x0607B97C |
| `range_min` | nibble | attack range, nearest (cells; at most the farthest; 0 and 1 are the same) | +5 low nibble |
| `attack` | u8 | attack added when worn | +6 |
| `defence` | u8 | defence added when worn | +7 |
| `attack_rank` | u8 | row of the weapon-skill attack bonus (weapon_ranks): bonus = attack_bonus[rank][skill level] | +8; X002 recompute, table 0x0602D39C |
| `spell_rank` | u8 | row of the weapon-skill magic bonus (weapon_ranks) | +9; X013 0x06081A54, table 0x06086D04 |
| `eff1` | u8 | effectiveness type 1: 1 Sword, 2 Lance, 3 Axe/Mace, 4 Bow, 5 Magic, 6 Holy, 7 Demon, 8 Vandal (the weapon triangle and creature lists) | +10; X013 0x06081754 |
| `eff1_name` | info |  |  |
| `eff1_power` | u8 | damage added when effectiveness 1 applies | +11 |
| `eff2` | u8 | effectiveness type 2: 1 Sword, 2 Lance, 3 Axe/Mace, 4 Bow, 5 Magic, 6 Holy, 7 Demon, 8 Vandal (the weapon triangle and creature lists) | +12; X013 0x06081754 |
| `eff2_name` | info |  |  |
| `eff2_power` | u8 | damage added when effectiveness 2 applies | +13 |
| `mod1_kind` | u8 | stat modifier kind: 1 attack, 2 defence, 3 agility, 4 move, 5 luck, 6 turns, 7 HP regen, 8 MP regen, 9-16 resistances (earth .. poison), 17 weapon spell (value = weapon_spells row), 18 weapon special (value = special id), 19 critical, 20 counter (S1 engine only), 21 effect 21, 23 weapon area (needs the Framework item New Attack Targeting and its Cleave/Pierce setting: value 1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3) | +14; X002 recompute 0x0602AB00 |
| `mod1_name` | info |  |  |
| `mod1_value` | s8 | its value: signed for the stat kinds; for kind 17 the weapon_spells row and for kind 18 the special id (written unsigned) | +15 |
| `mod2_kind` | u8 | stat modifier kind: 1 attack, 2 defence, 3 agility, 4 move, 5 luck, 6 turns, 7 HP regen, 8 MP regen, 9-16 resistances (earth .. poison), 17 weapon spell (value = weapon_spells row), 18 weapon special (value = special id), 19 critical, 20 counter (S1 engine only), 21 effect 21, 23 weapon area (needs the Framework item New Attack Targeting and its Cleave/Pierce setting: value 1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3) | +16; X002 recompute 0x0602AB00 |
| `mod2_name` | info |  |  |
| `mod2_value` | s8 | its value: signed for the stat kinds; for kind 17 the weapon_spells row and for kind 18 the special id (written unsigned) | +17 |
| `mod3_kind` | u8 | stat modifier kind: 1 attack, 2 defence, 3 agility, 4 move, 5 luck, 6 turns, 7 HP regen, 8 MP regen, 9-16 resistances (earth .. poison), 17 weapon spell (value = weapon_spells row), 18 weapon special (value = special id), 19 critical, 20 counter (S1 engine only), 21 effect 21, 23 weapon area (needs the Framework item New Attack Targeting and its Cleave/Pierce setting: value 1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3) | +18; X002 recompute 0x0602AB00 |
| `mod3_name` | info |  |  |
| `mod3_value` | s8 | its value: signed for the stat kinds; for kind 17 the weapon_spells row and for kind 18 the special id (written unsigned) | +19 |
| `mod4_kind` | u8 | stat modifier kind: 1 attack, 2 defence, 3 agility, 4 move, 5 luck, 6 turns, 7 HP regen, 8 MP regen, 9-16 resistances (earth .. poison), 17 weapon spell (value = weapon_spells row), 18 weapon special (value = special id), 19 critical, 20 counter (S1 engine only), 21 effect 21, 23 weapon area (needs the Framework item New Attack Targeting and its Cleave/Pierce setting: value 1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3) | +20; X002 recompute 0x0602AB00 |
| `mod4_name` | info |  |  |
| `mod4_value` | s8 | its value: signed for the stat kinds; for kind 17 the weapon_spells row and for kind 18 the special id (written unsigned) | +21 |
| `use_spell` | id/hex 8 | the spell it casts when used (0 none) (refers to spells) | +22 |
| `use_spell_name` | info |  |  |
| `use_level` | u8 | that spell's level (1-4) | +23 |
| `area` | u8 (virtual) | a weapon's area (needs the Framework item New Attack Targeting and its Cleave/Pierce setting): 0 none, 1 Cleave 3x1, 2 Pierce 1x2, 3 Pierce 1x3. Not stored of its own: it is the modifier of kind 23 (read from the first pair of kind 23; written into it, or into the first free pair; an empty cell leaves the modifier columns as they are; an area that disagrees with a kind-23 pair in the same row is an error) | +14..+21 |
| `area_name` | info | the area in words |  |
| `icon_offset` | info | the icon's byte offset in ITEM_CG.DAT, for reading: the writer ignores it; which icon an item shows is the art table item_icons (DATA_TABLES.md §9a), whose writer works these offsets out from ITEM_CG.DAT as built | X011 icon offsets (u32 per item; copies in X021, X026) |

### spells

Key: id.

Record: X002 spell record (x002_spell_data, export 39: 0x0602F16C + 20 x id). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `id` | id/hex 8 | spell id (one byte everywhere: record +0x24.., learn lists, item +22, monster slots) | record +0x24..+0x29 |
| `name` | info | English name (message spells + id) |  |
| `levels` | info | levels defined (a level with a range, MP or power) |  |
| `target` | u8 | 1 enemies (attack), 2 allies (heal/support), 3 the caster's side as in Blessing 0x46; spells are doubled in EXP unless 2 | +0; X013 0x060821C8 |
| `kind` | u8 | 0 damage, 2 healing (X013 0x06081DA8) | +1 |
| `element` | u8 | 0 earth (none) 1 fire 2 ice 3 spark 4 wind 5 light 6 dark (resistance index) | +2 |
| `element_name` | info |  |  |
| `formula` | u8 | damage formula: 0 magic (power + magic bonus vs resistance), 1 breath, 2 fixed | +3; X013 0x06081AD8 |
| `L1_range_max` | nibble | level 1: farthest target (cells; at most 3, 5 with the Framework item New Attack Targeting: X012's diamond table; 9/8 = Tremor's and Rockfall's scene markers) | +4 high nibble; X012 0x060733FC |
| `L1_range_min` | nibble | nearest target (cells) | +4 low nibble |
| `L1_area` | u8 | area: 1 one cell, 2 plus (5), 3 diamond radius 2 (13), 4 everyone; an unused level reads range 0, area 1, MP 0, power 0 | +5; X012 0x06072450, shapes 0x0607B9D8 |
| `L1_mp` | u8 | MP cost | +6 |
| `L1_power` | u8 | power (damage or healing; Attack/Resist buffs: not used, the engine adds 15 / 30) | +7 |
| `L2_range_max` | nibble | level 2: farthest target (cells; at most 3, 5 with the Framework item New Attack Targeting: X012's diamond table; 9/8 = Tremor's and Rockfall's scene markers) | +8 high nibble; X012 0x060733FC |
| `L2_range_min` | nibble | nearest target (cells) | +8 low nibble |
| `L2_area` | u8 | area: 1 one cell, 2 plus (5), 3 diamond radius 2 (13), 4 everyone; an unused level reads range 0, area 1, MP 0, power 0 | +9; X012 0x06072450, shapes 0x0607B9D8 |
| `L2_mp` | u8 | MP cost | +10 |
| `L2_power` | u8 | power (damage or healing; Attack/Resist buffs: not used, the engine adds 15 / 30) | +11 |
| `L3_range_max` | nibble | level 3: farthest target (cells; at most 3, 5 with the Framework item New Attack Targeting: X012's diamond table; 9/8 = Tremor's and Rockfall's scene markers) | +12 high nibble; X012 0x060733FC |
| `L3_range_min` | nibble | nearest target (cells) | +12 low nibble |
| `L3_area` | u8 | area: 1 one cell, 2 plus (5), 3 diamond radius 2 (13), 4 everyone; an unused level reads range 0, area 1, MP 0, power 0 | +13; X012 0x06072450, shapes 0x0607B9D8 |
| `L3_mp` | u8 | MP cost | +14 |
| `L3_power` | u8 | power (damage or healing; Attack/Resist buffs: not used, the engine adds 15 / 30) | +15 |
| `L4_range_max` | nibble | level 4: farthest target (cells; at most 3, 5 with the Framework item New Attack Targeting: X012's diamond table; 9/8 = Tremor's and Rockfall's scene markers) | +16 high nibble; X012 0x060733FC |
| `L4_range_min` | nibble | nearest target (cells) | +16 low nibble |
| `L4_area` | u8 | area: 1 one cell, 2 plus (5), 3 diamond radius 2 (13), 4 everyone; an unused level reads range 0, area 1, MP 0, power 0 | +17; X012 0x06072450, shapes 0x0607B9D8 |
| `L4_mp` | u8 | MP cost | +18 |
| `L4_power` | u8 | power (damage or healing; Attack/Resist buffs: not used, the engine adds 15 / 30) | +19 |
| `effect_slot` | s16 | EFFECT.BIN overlay slot of its combat animation (shared: Tornado/Wind Storm, Heal/Aura, ...); S3 and the PD only | X014 0x0609B0D0 + 2 x id (PD 0x0609B1B0); X014 0x06098F28 |

### weapon_spells

Key: id.

Record: X002 weapon-spell row (0x0602F734 + 5 x row; item modifier kind 17). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `row` | id/hex 8 | row number: the value of an item's modifier of kind 17 (row 0 is empty) | item row +14.. (kind 17) |
| `spell` | id/hex 8 | the spell cast on a hit (refers to spells) | +0 |
| `spell_name` | info |  |  |
| `level_skill0` | u8 | its level while the wielder's skill in the weapon type is 0 (0 = none) | +1; X002 recompute -> record +0x2A/+0x2B |
| `level_skill1` | u8 | its level while the wielder's skill in the weapon type is 1 (0 = none) | +2; X002 recompute -> record +0x2A/+0x2B |
| `level_skill2` | u8 | its level while the wielder's skill in the weapon type is 2 (0 = none) | +3; X002 recompute -> record +0x2A/+0x2B |
| `level_skill3` | u8 | its level while the wielder's skill in the weapon type is 3 (0 = none) | +4; X002 recompute -> record +0x2A/+0x2B |

### specials

Key: id.

Record: X013 special power row (0x06086D18 + 4 x id; x013 0x060829F0 power, 0x060839D4 candidates). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `id` | id/hex 8 | special id (0 none; 1 Critical Hit, 2 Counter: the defaults) | record +0x38..+0x43, +0xAE; class rows +0x4E..; item modifier kind 18; monster record +0x28 |
| `name` | info | English name (message specials + id) |  |
| `mode` | info | random or fixed (power1 = 100) |  |
| `trigger` | id/hex 8 | when it can fire, bits: 1 on an attack, 2 on a counter | +0 |
| `power1` | u8 | 100: fixed-power mode; else the least power added (random mode) | +1 |
| `power2` | u8 | random mode: the middle power; fixed mode: the element (0-6, the resistance it tests) | +2 |
| `power3` | u8 | random mode: the most power; fixed mode: the power (x (100 - resistance) / 100) | +3 |
| `drain` | u8 | 1: on the drain list (drains HP); S3 and the PD | X013 0x0608711c (0-ended list; PD -0x124); x013 0x06082608 |
| `death1` | u8 | 1: on the death1 list (kills outright, one roll); S3 and the PD | X013 0x06087128 (0-ended list; PD -0x124); x013 0x06082608 |
| `death2` | u8 | 1: on the death2 list (kills outright, two rolls); S3 and the PD | X013 0x06087140 (0-ended list; PD -0x124); x013 0x06082608 |
| `list_copy` | u8 | 1: on the list_copy list (a copy of the start of the drain list nothing reads (S3)); S3 and the PD | X013 0x06087148 (0-ended list; PD -0x124); x013 0x06082608 |
| `freeze` | u8 | 1: on the freeze list (freezes); S3 and the PD | X013 0x06087150 (0-ended list; PD -0x124); x013 0x06082608 |
| `sleep` | u8 | 1: on the sleep list (puts to sleep); S3 and the PD | X013 0x06087158 (0-ended list; PD -0x124); x013 0x06082608 |
| `slow` | u8 | 1: on the slow list (slows); S3 and the PD | X013 0x06087160 (0-ended list; PD -0x124); x013 0x06082608 |
| `paralyse` | u8 | 1: on the paralyse list (paralyses); S3 and the PD | X013 0x0608716c (0-ended list; PD -0x124); x013 0x06082608 |
| `charm` | u8 | 1: on the charm list (charms); S3 and the PD | X013 0x06087180 (0-ended list; PD -0x124); x013 0x06082608 |
| `confuse` | u8 | 1: on the confuse list (confuses); S3 and the PD | X013 0x06087188 (0-ended list; PD -0x124); x013 0x06082608 |
| `illusion` | u8 | 1: on the illusion list (illusion); S3 and the PD | X013 0x0608719c (0-ended list; PD -0x124); x013 0x06082608 |
| `antimagic` | u8 | 1: on the antimagic list (silences (antimagic)); S3 and the PD | X013 0x060871ac (0-ended list; PD -0x124); x013 0x06082608 |
| `poison` | u8 | 1: on the poison list (poisons); S3 and the PD | X013 0x060871b4 (0-ended list; PD -0x124); x013 0x06082608 |
| `unknown` | u8 | 1: on the unknown list (an empty list (S3: nothing on it)); S3 and the PD | X013 0x060871bc (0-ended list; PD -0x124); x013 0x06082608 |
| `penetrate` | u8 | 1: on the penetrate list (ignores 30% of the target's defence); S3 and the PD | X013 0x060871c0 (0-ended list; PD -0x124); x013 0x06082608 |
| `monster_ban` | u8 | 1: on the monster_ban list (not used against some monster classes); S3 and the PD | X013 0x060871c8 (0-ended list; PD -0x124); x013 0x06082608 |

### special_effects

table E in its own order (a key is a special id, or a key the engine uses otherwise: 0x103)

Key: order.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `order` | info | position in the table (the CSV's order is written) |  |
| `key` | id/hex 16 | special id (the linear search 0x060869CC compares the full u16) (refers to specials) | X013 0x06087B0C + 4 x n +0 |
| `name` | info | the special's name |  |
| `descriptor` | id/hex 16 | bits 0-7 effect type (effect_types), 8-11 variant (a per-overlay switch), 15 set by X014 for specials | X013 0x06087B0C + 4 x n +2 -> X014 0x0609D36C |
| `effect_type` | info |  |  |
| `variant` | info |  |  |

### special_chance

Key: eligible.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `eligible` | u8 | how many of the unit's specials can fire (0-4; 5-7 pad) |  |
| `attack_pct` | u8 | trigger chance on an attack, % (then + record +0xAA, +-20 effectiveness, supports; at most 100) | X013 0x060871DC + n (x013 0x06082CE4) |
| `counter_pct` | u8 | counter chance, % | X013 0x060871E4 + n (x013 0x06082DDC) |

### effect_types

Key: id.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `type` | u8 | effect type (special descriptors' bits 0-7; X014 takes it modulo 37) |  |
| `slot` | s16 | EFFECT.BIN overlay slot (32 KB each, shared with spells) | X014 0x0609B164 + 2 x type (PD 0x0609B24C); X014 0x06098F28 |

### classes

Key: id.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `id` | id/hex 8 | class id (record +0x78; one byte: the project may use ids to 0xFF) | record +0x78; class rows +1 |
| `name` | info | English name (message classes + id) | X5 bank 0x19F + id (S1 0x19C) |
| `tier` | u8 | 0 unpromoted, 1 promoted, 2 second promotion. The engine derives it from the id (S3/PD: > 71 -> 2, > 31 -> 1; S1/S2 0x20 / 0x40); the project's classes past the discs' ids say it here | X002 0x0602B044 and ~20 inline checks (CLASSES_AUDIT.md 3.3) |
| `promotes_to` | id/hex 8 | first promotion: id + 0x20 by rule (unpromoted classes); the second promotion is per character (promotions) (refers to classes) | church 0x0028D628 |
| `healer` | u8 | 1: heal EXP rules of a healer (S3/PD code list) | X013 0x060825CC (code) |
| `unarmed` | u8 | 1: may fight with no weapon (Monk, Master Monk) | X007 0x06057C0A (code) |
| `held_by` | info | characters with a class row for it |  |
| `used` | info | 1 if any class row uses it |  |

### weapon_types

item types (weapon and accessory types): a name each (text). The engine has no type table: the kind follows

Key: id.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `id` | id/hex 8 | type id (items +2; class rows +0x73..+0x7A; weapon skills) | item row +2 |
| `name` | info | English name (message types + id) | X5 bank 0x81B + id |
| `kind` | info | by the id: none (0-9), weapon (10-99), accessory (100+), any accessory (0x81) | X002 0x0602BE40 (type / 10) |
| `items` | info | items of this type on the disc |  |
| `class_rows` | info | class rows that may wear it |  |

### characters

one row per character id 0-59: start row (if the disc has one), support types (if the disc's table covers the

Key: id.

Record: X033 start row (x033_new_game 0x0607807C: 0x0607D4E6 + 32 x n, -1 ends). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `id` | id/hex 8 | character id (0-59: S1 0-19, S2 20-39, S3 40-58, 59 the PD's Jane; S2's Julian is 31, S3's 7) | record 0x06033BE0 + 0xB0 x id |
| `name` | info | English name (message characters + id); renameable: 0, 7, 20 |  |
| `start_order` | u8 | position in the start list (empty: no start row; X033 runs the list in this order) | X033 start row (x033_new_game 0x0607807C: 0x0607D4E6 + 32 x n, -1 ends) |
| `start_class` | id/hex 8 | class it joins in (set_class) (refers to classes) | +1 |
| `start_class_name` | info |  |  |
| `start_level` | u8 | level it joins at (set_level) | +2 |
| `sex` | u8 | 1 male, 2 female (record +0x0F; equip rules 8 / 0x10) | +3 |
| `weapon` | id/hex 16 | weapon worn (item word: id, 0x4000 cracked) (refers to items) | +4 |
| `accessory` | id/hex 16 | accessory worn (item word: id, 0x4000 cracked) (refers to items) | +6 |
| `weapon_name` | info |  |  |
| `item1` | id/hex 16 | item 1 carried (item word: id, 0x4000 cracked) (refers to items) | +8 |
| `accessory_name` | info |  |  |
| `item2` | id/hex 16 | item 2 carried (item word: id, 0x4000 cracked) (refers to items) | +10 |
| `item3` | id/hex 16 | item 3 carried (item word: id, 0x4000 cracked) (refers to items) | +12 |
| `item4` | id/hex 16 | item 4 carried (item word: id, 0x4000 cracked) (refers to items) | +14 |
| `skill1_type` | id/hex 8 | weapon skill: weapon type (record +0x62 + 4k) | +16 |
| `skill1_unused` | u8 | not read (0) | +17 |
| `skill1_points` | u16 | its skill points (70 / 150 / 250 per level; the level is raised from them) | +18 |
| `skill2_type` | id/hex 8 | weapon skill: weapon type (record +0x62 + 4k) | +20 |
| `skill2_unused` | u8 | not read (0) | +21 |
| `skill2_points` | u16 | its skill points (70 / 150 / 250 per level; the level is raised from them) | +22 |
| `skill3_type` | id/hex 8 | weapon skill: weapon type (record +0x62 + 4k) | +24 |
| `skill3_unused` | u8 | not read (0) | +25 |
| `skill3_points` | u16 | its skill points (70 / 150 / 250 per level; the level is raised from them) | +26 |
| `skill4_type` | id/hex 8 | weapon skill: weapon type (record +0x62 + 4k) | +28 |
| `skill4_unused` | u8 | not read (0) | +29 |
| `skill4_points` | u16 | its skill points (70 / 150 / 250 per level; the level is raised from them) | +30 |
| `support1` | s8 | support (friendship bonus) type it gives (support_bonuses; 0 none) (refers to support_bonuses) | X013 0x06087278 + 2 x id (x013_support_types 0x06086428) |
| `support2` | s8 | second support type (refers to support_bonuses) | X013 0x06087279 + 2 x id |
| `classes` | info | the classes it has rows for (character_classes), tier order |  |
| `hero` | info | 1 if on the hero list (item rule 4) |  |
| `battle_sprite` | info | battle-map sprite file (X007 sprite row) |  |
| `field_sprite` | info | cutscene sprite file (X022 sprite row) |  |
| `walk_sprite` | info | field-walk sprite file (X008: the force leaders) |  |
| `dialogue_faces` | info | dialogue face files per tier (X022 face table, face = id + 60 x tier) |  |
| `combat_model_row` | info | combat model row (X014; S3/PD {X8PC file, stride, mask}, S2 8 bytes, S1 8 file ids) |  |

### character_classes

Key: character, class.

Record: X033 class row (x033_class_row 0x06078594: 0x06079030 + 123 x n, -1 ends). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `character` | id/hex 8 | character id (refers to characters) | +0 |
| `character_name` | info |  |  |
| `class` | id/hex 8 | class id (the row is found by character and class) (refers to classes) | +1 |
| `class_name` | info |  |  |
| `tier` | info | 0 unpromoted, 1 promoted, 2 second promotion (by class id) |  |
| `curve_levels` | info | the character levels of curve1..curve7 for this tier |  |
| `hp_promo_bonus` | u8 | hp: added on promotion into this class (level 1 with stats already set) | +2; x033_level_up 0x060789BC |
| `hp_curve1` | u8 | hp: the curve's value at its level 1 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +3; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `hp_curve2` | u8 | hp: the curve's value at its level 2 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +4; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `hp_curve3` | u8 | hp: the curve's value at its level 3 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +5; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `hp_curve4` | u8 | hp: the curve's value at its level 4 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +6; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `hp_curve5` | u8 | hp: the curve's value at its level 5 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +7; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `hp_curve6` | u8 | hp: the curve's value at its level 6 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +8; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `hp_curve7` | u8 | hp: the curve's value at its level 7 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +9; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `mp_promo_bonus` | u8 | mp: added on promotion into this class (level 1 with stats already set) | +10; x033_level_up 0x060789BC |
| `mp_curve1` | u8 | mp: the curve's value at its level 1 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +11; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `mp_curve2` | u8 | mp: the curve's value at its level 2 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +12; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `mp_curve3` | u8 | mp: the curve's value at its level 3 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +13; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `mp_curve4` | u8 | mp: the curve's value at its level 4 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +14; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `mp_curve5` | u8 | mp: the curve's value at its level 5 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +15; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `mp_curve6` | u8 | mp: the curve's value at its level 6 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +16; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `mp_curve7` | u8 | mp: the curve's value at its level 7 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +17; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `attack_promo_bonus` | u8 | attack: added on promotion into this class (level 1 with stats already set) | +18; x033_level_up 0x060789BC |
| `attack_curve1` | u8 | attack: the curve's value at its level 1 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +19; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `attack_curve2` | u8 | attack: the curve's value at its level 2 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +20; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `attack_curve3` | u8 | attack: the curve's value at its level 3 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +21; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `attack_curve4` | u8 | attack: the curve's value at its level 4 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +22; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `attack_curve5` | u8 | attack: the curve's value at its level 5 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +23; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `attack_curve6` | u8 | attack: the curve's value at its level 6 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +24; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `attack_curve7` | u8 | attack: the curve's value at its level 7 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +25; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `defence_promo_bonus` | u8 | defence: added on promotion into this class (level 1 with stats already set) | +26; x033_level_up 0x060789BC |
| `defence_curve1` | u8 | defence: the curve's value at its level 1 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +27; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `defence_curve2` | u8 | defence: the curve's value at its level 2 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +28; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `defence_curve3` | u8 | defence: the curve's value at its level 3 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +29; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `defence_curve4` | u8 | defence: the curve's value at its level 4 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +30; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `defence_curve5` | u8 | defence: the curve's value at its level 5 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +31; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `defence_curve6` | u8 | defence: the curve's value at its level 6 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +32; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `defence_curve7` | u8 | defence: the curve's value at its level 7 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +33; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `agility_promo_bonus` | u8 | agility: added on promotion into this class (level 1 with stats already set) | +34; x033_level_up 0x060789BC |
| `agility_curve1` | u8 | agility: the curve's value at its level 1 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +35; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `agility_curve2` | u8 | agility: the curve's value at its level 2 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +36; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `agility_curve3` | u8 | agility: the curve's value at its level 3 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +37; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `agility_curve4` | u8 | agility: the curve's value at its level 4 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +38; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `agility_curve5` | u8 | agility: the curve's value at its level 5 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +39; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `agility_curve6` | u8 | agility: the curve's value at its level 6 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +40; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `agility_curve7` | u8 | agility: the curve's value at its level 7 (unpromoted levels 1, 5, 10, 12, 14, 17, 30; promoted 1, 5, 10, 15, 20, 30, 99); curve1 = the base stat of a character who joins in this class | +41; x033_growth 0x06078874 / x033_growth_promoted 0x0607871C |
| `learn1_level` | u8 | character level at which the spell is learned (0: none) | +0x2a |
| `learn1_spell` | id/hex 8 | spell learned (refers to spells) | +0x2b |
| `learn1_spell_name` | info |  |  |
| `learn1_spell_level` | u8 | its level (1-4) | +0x2c |
| `learn2_level` | u8 | character level at which the spell is learned (0: none) | +0x2d |
| `learn2_spell` | id/hex 8 | spell learned (refers to spells) | +0x2e |
| `learn2_spell_name` | info |  |  |
| `learn2_spell_level` | u8 | its level (1-4) | +0x2f |
| `learn3_level` | u8 | character level at which the spell is learned (0: none) | +0x30 |
| `learn3_spell` | id/hex 8 | spell learned (refers to spells) | +0x31 |
| `learn3_spell_name` | info |  |  |
| `learn3_spell_level` | u8 | its level (1-4) | +0x32 |
| `learn4_level` | u8 | character level at which the spell is learned (0: none) | +0x33 |
| `learn4_spell` | id/hex 8 | spell learned (refers to spells) | +0x34 |
| `learn4_spell_name` | info |  |  |
| `learn4_spell_level` | u8 | its level (1-4) | +0x35 |
| `learn5_level` | u8 | character level at which the spell is learned (0: none) | +0x36 |
| `learn5_spell` | id/hex 8 | spell learned (refers to spells) | +0x37 |
| `learn5_spell_name` | info |  |  |
| `learn5_spell_level` | u8 | its level (1-4) | +0x38 |
| `learn6_level` | u8 | character level at which the spell is learned (0: none) | +0x39 |
| `learn6_spell` | id/hex 8 | spell learned (refers to spells) | +0x3a |
| `learn6_spell_name` | info |  |  |
| `learn6_spell_level` | u8 | its level (1-4) | +0x3b |
| `learn7_level` | u8 | character level at which the spell is learned (0: none) | +0x3c |
| `learn7_spell` | id/hex 8 | spell learned (refers to spells) | +0x3d |
| `learn7_spell_name` | info |  |  |
| `learn7_spell_level` | u8 | its level (1-4) | +0x3e |
| `learn8_level` | u8 | character level at which the spell is learned (0: none) | +0x3f |
| `learn8_spell` | id/hex 8 | spell learned (refers to spells) | +0x40 |
| `learn8_spell_name` | info |  |  |
| `learn8_spell_level` | u8 | its level (1-4) | +0x41 |
| `learn9_level` | u8 | character level at which the spell is learned (0: none) | +0x42 |
| `learn9_spell` | id/hex 8 | spell learned (refers to spells) | +0x43 |
| `learn9_spell_name` | info |  |  |
| `learn9_spell_level` | u8 | its level (1-4) | +0x44 |
| `learn10_level` | u8 | character level at which the spell is learned (0: none) | +0x45 |
| `learn10_spell` | id/hex 8 | spell learned (refers to spells) | +0x46 |
| `learn10_spell_name` | info |  |  |
| `learn10_spell_level` | u8 | its level (1-4) | +0x47 |
| `learn11_level` | u8 | character level at which the spell is learned (0: none) | +0x48 |
| `learn11_spell` | id/hex 8 | spell learned (refers to spells) | +0x49 |
| `learn11_spell_name` | info |  |  |
| `learn11_spell_level` | u8 | its level (1-4) | +0x4a |
| `learn12_level` | u8 | character level at which the spell is learned (0: none) | +0x4b |
| `learn12_spell` | id/hex 8 | spell learned (refers to spells) | +0x4c |
| `learn12_spell_name` | info |  |  |
| `learn12_spell_level` | u8 | its level (1-4) | +0x4d |
| `slot1_special1` | id/hex 8 | weapon slot 1 (weapon_type1): the special learned at skill level 1 (refers to specials) | +0x4e -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot1_special2` | id/hex 8 | weapon slot 1 (weapon_type1): the special learned at skill level 2 (refers to specials) | +0x4f -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot1_special3` | id/hex 8 | weapon slot 1 (weapon_type1): the special learned at skill level 3 (refers to specials) | +0x50 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot1_names` | info | the three specials' names |  |
| `slot2_special1` | id/hex 8 | weapon slot 2 (weapon_type2): the special learned at skill level 1 (refers to specials) | +0x51 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot2_special2` | id/hex 8 | weapon slot 2 (weapon_type2): the special learned at skill level 2 (refers to specials) | +0x52 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot2_special3` | id/hex 8 | weapon slot 2 (weapon_type2): the special learned at skill level 3 (refers to specials) | +0x53 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot2_names` | info | the three specials' names |  |
| `slot3_special1` | id/hex 8 | weapon slot 3 (weapon_type3): the special learned at skill level 1 (refers to specials) | +0x54 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot3_special2` | id/hex 8 | weapon slot 3 (weapon_type3): the special learned at skill level 2 (refers to specials) | +0x55 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot3_special3` | id/hex 8 | weapon slot 3 (weapon_type3): the special learned at skill level 3 (refers to specials) | +0x56 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot3_names` | info | the three specials' names |  |
| `slot4_special1` | id/hex 8 | weapon slot 4 (weapon_type4): the special learned at skill level 1 (refers to specials) | +0x57 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot4_special2` | id/hex 8 | weapon slot 4 (weapon_type4): the special learned at skill level 2 (refers to specials) | +0x58 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot4_special3` | id/hex 8 | weapon slot 4 (weapon_type4): the special learned at skill level 3 (refers to specials) | +0x59 -> record +0x38..+0x43; x033_weapon_skill 0x06078E0C |
| `slot4_names` | info | the three specials' names |  |
| `luck` | u8 | luck (record +0x18, set only if 0) | +0x5A |
| `move` | u8 | movement points (record +0x17, set only if 0) | +0x5B |
| `turns` | u8 | turns a round (record +0x19) | +0x5C |
| `hp_regen` | u8 | HP regained each turn (record +0x1A) | +0x5D |
| `mp_regen` | u8 | MP regained each turn (record +0x1B) | +0x5E |
| `res_earth` | s8 | earth resistance, percent (record +0x1c) | +0x5f |
| `res_fire` | s8 | fire resistance, percent (record +0x1d) | +0x60 |
| `res_ice` | s8 | ice resistance, percent (record +0x1e) | +0x61 |
| `res_spark` | s8 | spark resistance, percent (record +0x1f) | +0x62 |
| `res_wind` | s8 | wind resistance, percent (record +0x20) | +0x63 |
| `res_light` | s8 | light resistance, percent (record +0x21) | +0x64 |
| `res_dark` | s8 | dark resistance, percent (record +0x22) | +0x65 |
| `res_poison` | s8 | poison resistance, percent (record +0x23) (read with the Poison element, POISON_ELEMENT, whose build sets a 0 to the average of Dark, Wind and Ice: tools/data/poison_res.py; nothing reads it without) | +0x66 |
| `slow_pct` | u8 | Slow: defence and agility lowered by this % of the base (record +0x4E) | +0x67 |
| `boost_pct` | u8 | Boost (Support): raised by this % (record +0x4F) | +0x68 |
| `element_row` | u8 | row of element_bonus (magic bonus per element) (record +0x50) (refers to element_bonus) | +0x69; X013 0x06086A40 |
| `movement_type` | u8 | movement type (terrain costs; 5 and 6 fly): 0 Unknown, 1 Normal, 2 Centaur, 3 Beast, 4 Tank, 5 Flying, 6 Floating, 7 Aquatic, 8 Archer, 9 Bowknight, 10 Elf, 11 Mage, 12 Healer | +0x6A (record +0x51) |
| `movement_name` | info |  |  |
| `ai_class` | u8 | AI class (record +0x52; zeroed at every battle and forced to 0 for characters) | +0x6B |
| `ai_weight` | u8 | AI action weights (record +0x53) | +0x6C |
| `ai_slot1` | u8 | AI action slot (record +0x54..) | +0x6d |
| `ai_slot2` | u8 | AI action slot (record +0x54..) | +0x6e |
| `ai_slot3` | u8 | AI action slot (record +0x54..) | +0x6f |
| `ai_slot4` | u8 | AI action slot (record +0x54..) | +0x70 |
| `ai_slot5` | u8 | AI action slot (record +0x54..) | +0x71 |
| `ai_slot6` | u8 | AI action slot (record +0x54..) | +0x72 |
| `weapon_type1` | id/hex 8 | weapon type it may wear, slot 1 (the slot picks the combat model and the specials row) | +0x73 (record +0x5a); x002_can_equip |
| `weapon_type1_name` | info |  |  |
| `weapon_type2` | id/hex 8 | weapon type it may wear, slot 2 (the slot picks the combat model and the specials row) | +0x74 (record +0x5b); x002_can_equip |
| `weapon_type2_name` | info |  |  |
| `weapon_type3` | id/hex 8 | weapon type it may wear, slot 3 (the slot picks the combat model and the specials row) | +0x75 (record +0x5c); x002_can_equip |
| `weapon_type3_name` | info |  |  |
| `weapon_type4` | id/hex 8 | weapon type it may wear, slot 4 (the slot picks the combat model and the specials row) | +0x76 (record +0x5d); x002_can_equip |
| `weapon_type4_name` | info |  |  |
| `accessory_type1` | id/hex 8 | accessory type it may wear | +0x77 (record +0x5e) |
| `accessory_type2` | id/hex 8 | accessory type it may wear | +0x78 (record +0x5f) |
| `accessory_type3` | id/hex 8 | accessory type it may wear | +0x79 (record +0x60) |
| `accessory_type4` | id/hex 8 | accessory type it may wear | +0x7a (record +0x61) |

### promotions

Key: character, from_class.

Record: X024 second-promotion row (church decision 0x0028D628: 0x0028E1F4 + 4 x n, 0xFF ends). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `character` | id/hex 8 | character id (refers to characters) | +0 |
| `character_name` | info |  |  |
| `from_class` | id/hex 8 | its first-promotion class (the first promotion itself is class + 0x20, by rule) (refers to classes) | +1 |
| `from_name` | info |  |  |
| `to_class` | id/hex 8 | the class it is promoted into (level 20, flag 0x15F) (refers to classes) | +2 |
| `to_name` | info |  |  |
| `unused` | u8 | 0 | +3 |

### hero_list

Key: position.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `position` | info | its place in the list (the CSV's order is written) |  |
| `who` | id/hex 8 | an id x002_item_listed compares with what the equip check passes (S3/PD: a character id; S1/S2's values look like class ids: question) | X002 0x0602D544 (S1 0x0602B320, S2 0x0602CE94, PD 0x0602D5F4) |
| `character_name` | info |  |  |
| `class_name` | info |  |  |

### monsters

Key: id.

Record: X019 monster record (0x060A0EB0 + 0x4C x id; X012 0x0607534C copies +0..+0x4A to unit +0x10..). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `id` | id/hex 8 | monster id on this disc (unit record +0x78 holds it; battles place by it) | battle placement slot +0 |
| `name` | info | English name (message monsters + id) |  |
| `sprite_index` | info | map sprite index (alias or the id; S3/PD) |  |
| `model` | info | combat model alias or the id (S3/PD) |  |
| `max_hp` | u16 | maximum HP | +0x00 |
| `max_mp` | u8 | maximum MP | +0x02 (unit +0x12) |
| `level` | u8 | level (EXP for a kill is worked out from the levels) | +0x03 (unit +0x13) |
| `attack` | u8 | attack | +0x04 (unit +0x14) |
| `defence` | u8 | defence | +0x05 (unit +0x15) |
| `agility` | u8 | agility | +0x06 (unit +0x16) |
| `move` | u8 | movement points | +0x07 (unit +0x17) |
| `luck` | u8 | luck | +0x08 (unit +0x18) |
| `turns` | u8 | turns a round | +0x09 (unit +0x19) |
| `hp_regen` | u8 | HP regained each turn | +0x0a (unit +0x1a) |
| `mp_regen` | u8 | MP regained each turn | +0x0b (unit +0x1b) |
| `res_earth` | s8 | earth resistance, percent | +0x0c |
| `res_fire` | s8 | fire resistance, percent | +0x0d |
| `res_ice` | s8 | ice resistance, percent | +0x0e |
| `res_spark` | s8 | spark resistance, percent | +0x0f |
| `res_wind` | s8 | wind resistance, percent | +0x10 |
| `res_light` | s8 | light resistance, percent | +0x11 |
| `res_dark` | s8 | dark resistance, percent | +0x12 |
| `res_poison` | s8 | poison resistance, percent (read with the Poison element, POISON_ELEMENT, whose build sets a 0 to the average of Dark, Wind and Ice: tools/data/poison_res.py; nothing reads it without) | +0x13 |
| `spell1` | id/hex 8 | spell slot 1 (refers to spells) | +0x14 |
| `spell1_name` | info |  |  |
| `spell1_level` | u8 | its level (1-4) | +0x15 (unit +0x25) |
| `spell2` | id/hex 8 | spell slot 2 (refers to spells) | +0x16 |
| `spell2_name` | info |  |  |
| `spell2_level` | u8 | its level (1-4) | +0x17 (unit +0x27) |
| `spell3` | id/hex 8 | spell slot 3 (refers to spells) | +0x18 |
| `spell3_name` | info |  |  |
| `spell3_level` | u8 | its level (1-4) | +0x19 (unit +0x29) |
| `weapon_spell` | id/hex 8 | weapon spell (characters: from the weapon; monsters: as set here) (refers to spells) | +0x1A |
| `weapon_spell_level` | u8 | its level | +0x1b (unit +0x2b) |
| `weapon` | id/hex 16 | weapon worn (item word: id, 0x4000 cracked) (refers to items) | +0x1c |
| `accessory` | id/hex 16 | accessory worn (item word: id, 0x4000 cracked) (refers to items) | +0x1e |
| `item1` | id/hex 16 | item 1 carried (item word: id, 0x4000 cracked) (refers to items) | +0x20 |
| `item2` | id/hex 16 | item 2 carried (item word: id, 0x4000 cracked) (refers to items) | +0x22 |
| `item3` | id/hex 16 | item 3 carried (item word: id, 0x4000 cracked) (refers to items) | +0x24 |
| `item4` | id/hex 16 | item 4 carried (item word: id, 0x4000 cracked) (refers to items) | +0x26 |
| `special1` | id/hex 8 | special 1 (a monster's four specials) (refers to specials) | +0x28 |
| `special1_name` | info |  |  |
| `special2` | id/hex 8 | special 2 (a monster's four specials) (refers to specials) | +0x29 |
| `special2_name` | info |  |  |
| `special3` | id/hex 8 | special 3 (a monster's four specials) (refers to specials) | +0x2a |
| `special3_name` | info |  |  |
| `special4` | id/hex 8 | special 4 (a monster's four specials) (refers to specials) | +0x2b |
| `special4_name` | info |  |  |
| `special5` | id/hex 8 | special 5 (the record's character special slots 5-12: monsters use only 1-4; 0 on every disc) (refers to specials) | +0x2c |
| `special6` | id/hex 8 | special 6 (the record's character special slots 5-12: monsters use only 1-4; 0 on every disc) (refers to specials) | +0x2d |
| `special7` | id/hex 8 | special 7 (the record's character special slots 5-12: monsters use only 1-4; 0 on every disc) (refers to specials) | +0x2e |
| `special8` | id/hex 8 | special 8 (the record's character special slots 5-12: monsters use only 1-4; 0 on every disc) (refers to specials) | +0x2f |
| `special9` | id/hex 8 | special 9 (the record's character special slots 5-12: monsters use only 1-4; 0 on every disc) (refers to specials) | +0x30 |
| `special10` | id/hex 8 | special 10 (the record's character special slots 5-12: monsters use only 1-4; 0 on every disc) (refers to specials) | +0x31 |
| `special11` | id/hex 8 | special 11 (the record's character special slots 5-12: monsters use only 1-4; 0 on every disc) (refers to specials) | +0x32 |
| `special12` | id/hex 8 | special 12 (the record's character special slots 5-12: monsters use only 1-4; 0 on every disc) (refers to specials) | +0x33 |
| `caster_kind` | u8 | caster kind (unit +0x44: 0-3; what the AI casts; meaning of each value not confirmed) | +0x34 (unit +0x44) |
| `ai_flags` | id/hex 8 | AI and movement flags (unit +0x45; bits not all named) | +0x35 |
| `never_missed` | u8 | unit +0x46: 1 for map objects (barrels, gates: never missed); name from the unit record | +0x36 (unit +0x46) |
| `reinforcement` | id/hex 8 | reinforcement bits (unit +0x47; 0 in every record: set by battles) | +0x37 |
| `gold` | u16 | gold for the kill | +0x38 (unit +0x48) |
| `drop_item` | id/hex 16 | item it may drop (item word: id, 0x4000 cracked) (refers to items) | +0x3a |
| `drop_name` | info |  |  |
| `unit_type` | u16 | unit type (14: X013 halves damage, no counter) | +0x3C (unit +0x4C) |
| `slow_pct` | u8 | Slow % | +0x3e (unit +0x4e) |
| `boost_pct` | u8 | Boost % | +0x3f (unit +0x4f) |
| `element_row` | u8 | row of element_bonus (refers to element_bonus) | +0x40 |
| `movement_type` | u8 | movement type (5 flying, 6 floating, 7 sea; terrain costs) | +0x41 (unit +0x51) |
| `movement_name` | info |  |  |
| `ai_class` | u8 | AI class (unit +0x52: the turn handler X012 picks) | +0x42 (unit +0x52) |
| `ai_weight` | u8 | AI action weights (unit +0x53) | +0x43 (unit +0x53) |
| `ai_slot1` | u8 | AI action slot 1 (unit +0x54) | +0x44 (unit +0x54) |
| `ai_slot2` | u8 | AI action slot 2 (unit +0x55) | +0x45 (unit +0x55) |
| `ai_slot3` | u8 | AI action slot 3 (unit +0x56) | +0x46 (unit +0x56) |
| `ai_slot4` | u8 | AI action slot 4 (unit +0x57) | +0x47 (unit +0x57) |
| `ai_slot5` | u8 | AI action slot 5 (unit +0x58) | +0x48 (unit +0x58) |
| `ai_slot6` | u8 | AI action slot 6 (unit +0x59) | +0x49 (unit +0x59) |
| `weapon_type1` | id/hex 8 | unit +0x5A, the first weapon type (copied; 0 on every disc) | +0x4A |
| `pad` | id/hex 8 | not copied (X012 copies 0x4B bytes); 0 on every disc | +0x4B |
| `creature_magic` | u8 | 1: on X013's creature list 5 (magic: effectiveness type 5 applies); S3 and the PD | X013 0x06086c98 (0-ended) |
| `creature_holy` | u8 | 1: on X013's creature list 6 (holy: effectiveness type 6 applies); S3 and the PD | X013 0x06086cb8 (0-ended) |
| `creature_demon` | u8 | 1: on X013's creature list 7 (demon: effectiveness type 7 applies); S3 and the PD | X013 0x06086cdc (0-ended) |
| `creature_vandal` | u8 | 1: on X013's creature list 8 (vandal: effectiveness type 8 applies); S3 and the PD | X013 0x06086cf8 (0-ended) |

### monster_aliases

Key: kind, order.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `kind` | raw 0 B | sprite (X005 0x06041824: the map sprite index a monster draws) or model (X014 0x0609CED0: the combat model it uses); monsters not listed use their own id |  |
| `order` | info | position in the list (the CSV's order is written) |  |
| `monster` | id/hex 8 | monster id (refers to monsters) |  |
| `monster_name` | info |  |  |
| `alias` | id/hex 8 | the sprite index / model it takes (another monster's) |  |
| `alias_name` | info |  |  |

### friendship_pairs

Key: a, b.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `a` | id/hex 8 | the lower character id of the pair (refers to characters) |  |
| `a_name` | info |  |  |
| `b` | id/hex 8 | the higher character id (refers to characters) |  |
| `b_name` | info |  |  |
| `rate` | s8 | friendship points the pair gains when they fight side by side | X013 0x0608736C + b (b - 1) / 2 + a (x013 0x06086014) |

### support_bonuses

one row per support type; a type points at one 8-byte row of 5 signed levels (types may share a row)

Key: type.

Record: value row. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `type` | u8 | support type (characters' support1/support2); 0 none | X013 0x06087330 + 4 x type |
| `type_name` | info | the types the code names: 2 Critical, 4 EXP, 8 Crit Evade, 10 Counter, 12 Luck |  |
| `value_row` | u8 | which value row it points at (types sharing a row share the values) | X013 0x06087330 + 4 x type: a pointer to 0x060872F0 + 8 x row |
| `level0` | s8 | its bonus at friendship level 0 | +0 |
| `level1` | s8 | its bonus at friendship level 1 | +1 |
| `level2` | s8 | its bonus at friendship level 2 | +2 |
| `level3` | s8 | its bonus at friendship level 3 | +3 |
| `level4` | s8 | its bonus at friendship level 4 | +4 |
| `row_pad` | raw 3 B | the row's 3 bytes after the levels (not read) | +5 |

### friendship_levels

Key: level.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `level` | u8 | friendship level 0-4 (Partner .. Soulmate); 5-7: padding |  |
| `points` | u8 | points the level needs (taken relative to level 0's) | X013 0x06087270 + level (x013_friend_level 0x06085EC0) |

### element_bonus

Key: id.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `row` | u8 | row number: class rows +0x69 and monster records +0x40 name it |  |
| `earth` | s8 | magic bonus for earth spells | X013 0x06086A40 + 8 x row (S1 0x06086E70 + 32 x row); X013 0x06081A54 |
| `fire` | s8 | magic bonus for fire spells | X013 0x06086A40 + 8 x row (S1 0x06086E70 + 32 x row); X013 0x06081A54 |
| `ice` | s8 | magic bonus for ice spells | X013 0x06086A40 + 8 x row (S1 0x06086E70 + 32 x row); X013 0x06081A54 |
| `spark` | s8 | magic bonus for spark spells | X013 0x06086A40 + 8 x row (S1 0x06086E70 + 32 x row); X013 0x06081A54 |
| `wind` | s8 | magic bonus for wind spells | X013 0x06086A40 + 8 x row (S1 0x06086E70 + 32 x row); X013 0x06081A54 |
| `light` | s8 | magic bonus for light spells | X013 0x06086A40 + 8 x row (S1 0x06086E70 + 32 x row); X013 0x06081A54 |
| `dark` | s8 | magic bonus for dark spells | X013 0x06086A40 + 8 x row (S1 0x06086E70 + 32 x row); X013 0x06081A54 |
| `poison` | s8 | magic bonus for poison spells (read with the Poison element, POISON_ELEMENT; nothing reads it without) | X013 0x06086A40 + 8 x row (S1 0x06086E70 + 32 x row); X013 0x06081A54 |

### weapon_ranks

Key: rank.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `rank` | u8 | an item's attack_rank / spell_rank (0-4) |  |
| `attack_skill0` | s8 | attack added at weapon skill level 0 | X002 0x0602D39C + 4 x rank + 0 (recompute) |
| `attack_skill1` | s8 | attack added at weapon skill level 1 | X002 0x0602D39C + 4 x rank + 1 (recompute) |
| `attack_skill2` | s8 | attack added at weapon skill level 2 | X002 0x0602D39C + 4 x rank + 2 (recompute) |
| `attack_skill3` | s8 | attack added at weapon skill level 3 | X002 0x0602D39C + 4 x rank + 3 (recompute) |
| `magic_skill0` | u8 | magic bonus at weapon skill level 0 (by the weapon's spell_rank) | X013 0x06086D04 + 5 x skill level + rank (x013_weapon_table 0x06081A54) |
| `magic_skill1` | u8 | magic bonus at weapon skill level 1 (by the weapon's spell_rank) | X013 0x06086D04 + 5 x skill level + rank (x013_weapon_table 0x06081A54) |
| `magic_skill2` | u8 | magic bonus at weapon skill level 2 (by the weapon's spell_rank) | X013 0x06086D04 + 5 x skill level + rank (x013_weapon_table 0x06081A54) |
| `magic_skill3` | u8 | magic bonus at weapon skill level 3 (by the weapon's spell_rank) | X013 0x06086D04 + 5 x skill level + rank (x013_weapon_table 0x06081A54) |

### dialogue_faces

Key: face.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `face` | id/hex 16 | face id: a character's c + 60 x tier (S1, S2: one promotion), NPC faces above | X022 say_face, X002 export 67 portrait_id |
| `character` | info |  |  |
| `tier` | info |  |  |
| `character_name` | info |  |  |
| `portrait` | raw 0 B | the dialogue face: a KAO block ('KAO005.DAT:1') (an asset name, '<FILE>:<n>'; empty: none) | X022 face table (the module's last 300 x 12 bytes on S3 and the PD, 256 on S1 and S2; 0x060765B0 on S3): {KAO file id, the block's offset, its slot size}, worked out from the asset |

### npc_faces

Key: key.

Record: X002 NPC face list (x002_portrait 0x0602B918: 0x0602D3B0 on S3, -1 ended). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `key` | id/hex 16 | the sprite's key (its sprite data +0x22: a room sprite code, a battle sprite 0xC8 + n, ...) | +0 |
| `face` | id/hex 16 | its dialogue face (dialogue_faces) | +2 |
| `face_b` | id/hex 16 | a second face (S3's portrait code reads only the first; on the discs the two are equal or 0) | +4 |

### portrait_slots

Key: row.

Record: X017 FACE_OFF 0x0608D8C8 (S3) [file][character][tier] u32 byte offsets (copies X008, X025 / X032); x017_face_draw. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `row` | id/hex 16 | file x 64 + index: character c's status portrait is row (c / 20) x 64 + c (FACE64A-C); the rows from 0xC0 are FACE64D's |  |
| `file` | info | the FACE64 file the row's offsets point into |  |
| `index` | info |  |  |
| `character_name` | info |  |  |
| `tier0` | u8 | promotion tier 0: the slot in the row's FACE64 file (empty: none) | +0 |
| `tier1` | u8 | promotion tier 1: the slot in the row's FACE64 file (empty: none) | +4 |
| `tier2` | u8 | promotion tier 2: the slot in the row's FACE64 file (empty: none) | +8 |
| `tier3` | u8 | promotion tier 3: the slot in the row's FACE64 file (empty: none) | +12 |

### monster_portraits

Key: slot.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `slot` | u8 | the FACE64M slot (portrait 0x80 \| slot) | X017 NPC_FACES 0x0608E8C8 (S3; s16 classes, a group per FACE64M slot split by 999, -1 ended; copy in X008) |
| `classes` | raw 0 B | the monster classes (record +0x78) shown with it, space-separated hex | X017 NPC_FACES 0x0608E8C8 (S3; s16 classes, a group per FACE64M slot split by 999, -1 ended; copy in X008) |
| `class_names` | info |  |  |

### character_sprites

Key: character, tier.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `character` | id/hex 8 | character id (refers to characters) |  |
| `tier` | u8 | promotion tier (X002 export 37) |  |
| `character_name` | info |  |  |
| `battle_sprite` | raw 0 B | the battle map sprite set (party row, CBPnn sheet) (an asset name, '<FILE>:<n>'; empty: none) | sprite rows, 28 bytes {s16 character, u16 file, per tier two {u16 sector, u16 size / 16}}: X007 0x0605C650 (party), X022 0x06075EE0 (field), X008 0x0605B0F4 (leaders) on S3; sector and size from the sheet |
| `hud_figure` | raw 0 B | the combat HUD figure (party row, CBPnn sheet) (an asset name, '<FILE>:<n>'; empty: none) | sprite rows, 28 bytes {s16 character, u16 file, per tier two {u16 sector, u16 size / 16}}: X007 0x0605C650 (party), X022 0x06075EE0 (field), X008 0x0605B0F4 (leaders) on S3; sector and size from the sheet |
| `field_sprite_small` | raw 0 B | the small field set, variant 0 (field row, CBFnn sheet) (an asset name, '<FILE>:<n>'; empty: none) | sprite rows, 28 bytes {s16 character, u16 file, per tier two {u16 sector, u16 size / 16}}: X007 0x0605C650 (party), X022 0x06075EE0 (field), X008 0x0605B0F4 (leaders) on S3; sector and size from the sheet |
| `field_sprite` | raw 0 B | the full field set, variant 1 (field row, CBFnn sheet) (an asset name, '<FILE>:<n>'; empty: none) | sprite rows, 28 bytes {s16 character, u16 file, per tier two {u16 sector, u16 size / 16}}: X007 0x0605C650 (party), X022 0x06075EE0 (field), X008 0x0605B0F4 (leaders) on S3; sector and size from the sheet |
| `walk_sprite_small` | raw 0 B | the leader's first set (leader row, CBWnn sheet) (an asset name, '<FILE>:<n>'; empty: none) | sprite rows, 28 bytes {s16 character, u16 file, per tier two {u16 sector, u16 size / 16}}: X007 0x0605C650 (party), X022 0x06075EE0 (field), X008 0x0605B0F4 (leaders) on S3; sector and size from the sheet |
| `walk_sprite` | raw 0 B | the leader's field-walk set (leader row, CBWnn sheet; x008_char_sprite) (an asset name, '<FILE>:<n>'; empty: none) | sprite rows, 28 bytes {s16 character, u16 file, per tier two {u16 sector, u16 size / 16}}: X007 0x0605C650 (party), X022 0x06075EE0 (field), X008 0x0605B0F4 (leaders) on S3; sector and size from the sheet |

### monster_sprite_sets

Key: sprite.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `sprite` | id/hex 8 | the monster sprite index (X005 export 39 of the class) |  |
| `hud_figure` | raw 0 B | the HUD figure (an ENEMY.CHP sheet) (an asset name, '<FILE>:<n>'; empty: none) | X007 monster sprite sets, 192 x {u16 sector, u16 size / 16} (0x0605CCE0 HUD figures, 0x0605CFE0 map sets on S3) |
| `map_sprite` | raw 0 B | the map sprite set (an ENEMYS.CHP sheet; ENEMYS2.CHP is the same file, loaded by turns) (an asset name, '<FILE>:<n>'; empty: none) | X007 monster sprite sets, 192 x {u16 sector, u16 size / 16} (0x0605CCE0 HUD figures, 0x0605CFE0 map sets on S3) |

### item_icons

Key: item.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `item` | id/hex 16 | item id (refers to items) |  |
| `item_name` | info |  |  |
| `icon` | raw 0 B | its icon ('ITEM_CG.DAT:<n>') (an asset name, '<FILE>:<n>'; empty: none) | X011 item icon offsets (u32, the picture's byte offset in ITEM_CG.DAT; copies in X021 and X026 (S2 on)) |

### spell_icons

Key: spell.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `spell` | id/hex 8 | spell id (refers to spells) |  |
| `spell_name` | info |  |  |
| `icon` | raw 0 B | its icon ('ITEM_CG.DAT:<n>') (an asset name, '<FILE>:<n>'; empty: none) | X011 spell icon offsets (u32 from the first spell icon, the picture after the item icons; copies in X021, X026 (S2 on), X032); the first spell icon's own offset is a literal in nine modules (the builder's) |

### combat_models

Key: character, tier, slot.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `character` | id/hex 8 | character id (refers to characters) |  |
| `tier` | u8 | model tier (S3 / PD 0-2 by class tier; S1 / S2 0-1) |  |
| `slot` | u8 | slot 0-3 (X002 export 64: the weapon's look) |  |
| `character_name` | info |  |  |
| `model` | raw 0 B | its combat model: S3 / PD a sub-model of the character's pack ('X8PC05X.BIN:<n>', n counting the present ones in tier x 4 + slot order); S1 / S2 a file ('X8PC05C.BIN:0') (an asset name, '<FILE>:<n>'; empty: none) | X014 combat models: S3 / PD packs 0x0609AA00 {X8PCnnX file, stride, a bit per tier x 4 + slot}, S2 sets 0x0609A5C4 {first X8PCnnA-H file, a nibble per tier x 4 + slot}, S1 0x060975A8 {u32 file per character x 8 + tier x 4 + slot} |

### monster_model_files

Key: model.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `model` | id/hex 8 | the monster model (0x2000 \| model reads entry 168 + model) |  |
| `file` | raw 0 B | its X8PC file ('X8PC700.BIN:0') (an asset name, '<FILE>:<n>'; empty: none) | X014 S1 0x060975A8 + 4 x (168 + model); S2, S3 and the PD find the file by a rule (file id 0x353 + model on S3) |

### monster_models_s2

S2's monster -> model exceptions (u16 pairs to 0xFFFF; S3's and the PD's byte pairs are monster_aliases)

Key: monster.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `monster` | id/hex 16 | the monster id (S2's own) | X014 S2 0x0609A528 (u16 pairs to 0xFFFF); not listed: the monster's own id +0 |
| `monster_name` | info |  |  |
| `model` | id/hex 16 | its model: X8PC(700 + model) | X014 S2 0x0609A528 (u16 pairs to 0xFFFF); not listed: the monster's own id +2 |

### battle_scenery

Key: map.

Record: X014 battle scenery records (S3 0x06099EDC, S2 0x060999A0, PD 0x0609A110); x014_stage_of 0x06090468. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `map` | id/hex 32 | the battle map's file id (its MPD; the PD's battles 4401-4410 their own keys) | +0 |
| `map_name` | info | the map file |  |
| `stage` | id/hex 32 | the stage: an X2ST file id, or the address of a per-terrain list (terrain_stages) | +4 |
| `stage_name` | info | the X2ST file, or "terrain list" |  |
| `background` | u16 | the background: BTLENKEI.DAT entry | +8 |
| `background_asset` | info | the picture (tools/data/stages.py) |  |
| `mode` | u16 | how the background is drawn (x014_backdrop: 1 the first bank, 2 the second, 3 both; 0 none) | +10 |
| `flag` | id/hex 16 | a flag word (0-3 on the discs) | +12 |
| `end` | id/hex 16 | 0xFFFF on every record | +14 |

### terrain_stages

the per-terrain stage lists the records point at: 8 X2ST file ids each

Key: list, terrain.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `list` | id/hex 32 | the list's address (battle_scenery.stage) |  |
| `terrain` | u8 | the terrain type (0-7) |  |
| `stage` | id/hex 32 | the X2ST file id for that terrain | X014 |
| `stage_name` | info | the X2ST file |  |

### s1_battle_scenery

Key: map.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `map` | id/hex 32 | the battle map's file id | X014 S1 0x06097A8C pairs; 0x0609216C +0 |
| `map_name` | info |  |  |
| `scenery` | id/hex 32 | its scenery number (s1_scenery_stages; background X4ENnnn) | X014 S1 0x06097A8C pairs; 0x0609216C +4 |
| `stage_name` | info |  |  |
| `background_name` | info |  |  |

### s1_scenery_stages

Key: scenery.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `scenery` | id/hex 16 | the scenery number: n, 0x100 + n (the 100 series), 0x200 + terrain |  |
| `stage` | id/hex 32 | its X2ST file id (0xFFFFFFFF none) | X014 S1 0x06097BB0 / 0x06097C64 / 0x06097C28 |
| `stage_name` | info |  |  |
| `background_name` | info | the X4EN file of that scenery (0x2nn: none) |  |

### s1_gdi_terrain

Key: terrain.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `terrain` | u8 | the terrain type |  |
| `scenery` | id/hex 32 | the scenery number for that terrain on GDI.MPD | X014 S1 0x06097B70 (16 u32) |

### scenes

every scene (room, town, battle, cutscene): its files, music and battle

Key: row.

Record: X002 scene table (S3 0x0602F7D0, S2 0x0602EBD8, S1 0x0602CFA4, PD 0x0602F8BC), read at 0x0602CB2C / 0x0602CE78. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `row` | u16 | the scene number (game state +0x10; the warps' scene) |  |
| `location` | u16 | the place (the save files' and the guide's name: text PLACE + location - 1; 0 none) | +0 |
| `place` | info |  |  |
| `x1` | id/hex 16 | the scene file (X1*.BIN) by file id | +2 |
| `x1_name` | info |  |  |
| `battle` | id/hex 16 | the battle id (0: not a battle; flag 0x380 + id when won); to game state +0x18 | +4 |
| `x5` | id/hex 16 | the dialogue bank (X5*.BIN) by file id | +6 |
| `x5_name` | info |  |  |
| `music` | id/hex 16 | the music id | +8 |
| `mpd` | id/hex 16 | the map (*.MPD) by file id; to game state +0x1A | +10 |
| `mpd_name` | info |  |  |
| `mode` | u16 | to game state +0x103: 1-3 the fronts a battle switches between (scene_fronts), 4 the monster sets of header slot 42 loaded beside the sheet | +12 |
| `chr` | id/hex 16 | the sprite sheet (*.CHR) by file id | +14 |
| `chr_name` | info |  |  |

### scene_fronts

a battle row's map, music and sprite sheet by the active front (S1, S2, S3)

Key: entry.

Record: X002 per-front table (S3 0x06030264, S2 0x0602F8BC, S1 0x0602DA78; x002_front_row 0x0602CDC0). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `entry` | u8 | the entry's place in the table |  |
| `scene` | u32 | the scene (row) it is for | +0 |
| `music1` | id/hex 8 | front 1's music (0 keeps the row's; an unset front takes front 1's) | +4 |
| `music2` | id/hex 8 | front 2's music (0 keeps the row's; an unset front takes front 1's) | +5 |
| `music3` | id/hex 8 | front 3's music (0 keeps the row's; an unset front takes front 1's) | +6 |
| `music4` | id/hex 8 | front 4's music (0 keeps the row's; an unset front takes front 1's) | +7 |
| `map1` | id/hex 32 | front 1's map (MPD file id; 0 keeps) | +8 |
| `map2` | id/hex 32 | front 2's map (MPD file id; 0 keeps) | +12 |
| `map3` | id/hex 32 | front 3's map (MPD file id; 0 keeps) | +16 |
| `map4` | id/hex 32 | front 4's map (MPD file id; 0 keeps) | +20 |
| `chr1` | id/hex 32 | front 1's sprite sheet (CHR file id; 0 keeps) | +24 |
| `chr2` | id/hex 32 | front 2's sprite sheet (CHR file id; 0 keeps) | +28 |
| `chr3` | id/hex 32 | front 3's sprite sheet (CHR file id; 0 keeps) | +32 |
| `chr4` | id/hex 32 | front 4's sprite sheet (CHR file id; 0 keeps) | +36 |

### warps

where each way out of a scene leads: sections by the scene being left, words {entry, guard, exit, scene}

Key: file, index.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the scene file (S1: X002.BIN, one table for every scene) |  |
| `index` | u16 | the warp's place in its file's table (0 first; the section words not counted) |  |
| `section` | u16 | the section's place in the table (0 first): a new value starts a section |  |
| `from_scene` | u16 | the scene (row) the section is for: its words are used when leaving that row (the first section for the row counts) | scene header slot 2 (+0x18; S1: X002 0x0602DBB8), X002 export 2 0x0602C6F8 |
| `exit` | u8 | the way out (1-62; 63 any; the field's exits, the scenes' prefetch_exit and exit requests; a battle: 1 won, 2 lost, 62 egress) | scene header slot 2 (+0x18; S1: X002 0x0602DBB8), X002 export 2 0x0602C6F8 bits 9-14 |
| `scene` | u16 | the scene (row) it leads to | scene header slot 2 (+0x18; S1: X002 0x0602DBB8), X002 export 2 0x0602C6F8 bits 0-8 |
| `entry` | u8 | the entry number there (entries.entry) | scene header slot 2 (+0x18; S1: X002 0x0602DBB8), X002 export 2 0x0602C6F8 bits 27-31 |
| `guard` | id/hex 16 | skipped while this event flag is set (0x7FF and 0xFFF: never); the first word of the exit that isn't skipped is taken | scene header slot 2 (+0x18; S1: X002 0x0602DBB8), X002 export 2 0x0602C6F8 bits 15-26 |
| `scene_file` | info | the X1 file of the row it leads to |  |

### entries

where the leader stands when the scene is entered by each entry number

Key: file, index.

Record: scene header slot 4 (+0x30; S1 slot 3), X008 0x06055A74 scene_enter. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the scene file (X1*.BIN) |  |
| `index` | u16 | the record's place in the list (0 first) |  |
| `rows` | info | the scene table rows that use the file |  |
| `entry` | u16 | the entry number a warp gives (game state +0x12); the first row that matches and whose flag is set is used, else the list's first | +0 |
| `flag` | id/hex 16 | the event flag it needs (0xFFFF none) | +2 |
| `x` | s16 | position (map units) | +4 |
| `y` | s16 | height | +6 |
| `z` | s16 | position | +8 |
| `angle` | id/hex 16 | the leader's facing (game state +0x28) | +10 |
| `camera` | id/hex 16 | the camera's angle from the leader's (game state +0x116 = angle + this) | +12 |
| `camera_b` | id/hex 16 | to game state +0x114 (the camera) | +14 |

### place_names

the guide's places (the button that names the buildings and points at them)

Key: file, index.

Record: scene header slot 8 (+0x60), X008 0x06055BB4 the guide. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the scene file (X1*.BIN) |  |
| `index` | u16 | the record's place in the list (0 first) |  |
| `message` | id/hex 32 | the place's name (a message id); 0xFFFFFFFE a row passed over | +0 |
| `flag` | id/hex 16 | passed over while this flag is set (0xFFFF never) | +4 |
| `map_id` | id/hex 16 | the event map id whose cells' centre it is (0xFFFF: x and z below) | +6 |
| `x` | s16 | position when no map id | +8 |
| `z` | s16 | position when no map id | +10 |

### actors

the scene's people (the header's list) and the casts its events place

Key: file, list, index.

Record: scene header slot 3 (S1 slot 2), X022 exports 8 and 9 cutscene_start / actors_add; X008 export 2 0x06055FE8. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the scene file (X1*.BIN) |  |
| `list` | id/hex 32 | the list's address (in the scene's memory: file offset + its base) |  |
| `index` | u16 | the record's place in the list (0 first) |  |
| `source` | info | header (the scene's people), cutscene_start (a cast that replaces them), actors_add; "(copied)": a template the code copies to the stack first; map objects: a battle's header slot 32 by front (battle_objects; X007 0x0605B67C places them) |  |
| `code` | id/hex 16 | who: 0-59 that character (the force member), else a sprite id (the NPC's sprite set); codes up to 0x2705 take the next actor id (61, 62 ...), higher ones keep the one before | +0 |
| `actor` | info | the actor id it takes (S3's numbering: every NPC record takes one, shown or not; S1 numbers only the ones shown; map objects take ids from the first free one: blank) |  |
| `condition` | id/hex 16 | shown while: 0xFFFF always, 0x1000 \| f flag f set, f flag f clear | +2 |
| `script` | id/hex 32 | its object script (an address in the scene; 0 none) | +4 |
| `x` | fixed 16.16 | position (map units, 16.16 fixed) | +8 |
| `y` | fixed 16.16 | height | +12 |
| `z` | fixed 16.16 | position | +16 |
| `angle` | id/hex 16 | facing (0x10000 a full turn) | +20 |
| `unused` | id/hex 16 | not read by X008 (nonzero in some files) | +22 |

### talk

what talking to an actor or examining a cell does (the scene's talk tables)

Key: file, list, index.

Record: scene header slot 1 (+0x0C; X008 0x06023AB0 the current one), X022 export 10 set_talk. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the scene file (X1*.BIN) |  |
| `list` | id/hex 32 | the list's address (in the scene's memory: file offset + its base) |  |
| `index` | u16 | the record's place in the list (0 first) |  |
| `source` | info | how the table is found: header (slot 1), set_talk (passed to X022 export 10) |  |
| `kind` | id/hex 16 | the event kind in the low nibble (X008 0x06056418): 0 talking to the actor `who`, 1 an item used on it, 3 a chest (0x13 with its map cell), 8-11 cells examined; 0x0101 an HQ member (S1, S2 HQs) | +0 |
| `who` | id/hex 16 | low byte: the actor id (61 on the scene's people, 0-59 characters) or the cell's or chest's id; bit 11: only while the leader faces within 0x17FF of bits 12-15 (x 0x1000) | +2 |
| `condition` | id/hex 16 | the event flag the row waits on: 0xFFFF always, 0x1000 \| f while flag f is set, f while it is clear (X008 0x060563E4; the first row that holds is used) | +4 |
| `unused` | id/hex 16 | 0 on every disc (nothing reads it) | +6 |
| `action` | id/hex 32 | a message id (0x100-0xFFFF: said by the actor), a handler in the scene (0x06xxxxxx: its code), 0x01000000 \| item (a chest: 0x02000000 \| gold; \| 0x00010000 locked) | +8 |
| `action_kind` | info | message, handler, item, gold, value |  |

### battle_units

who a battle places where: monsters, the force's places, guests

Key: file, table, slot.

Record: the placement table (BATTLE_TABLES.md §1; X012 0x06075818 the slot, 0x06074EC0 deployment). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle's scene file (X1*.BIN) |  |
| `table` | u8 | the placement table: 1-4 the fronts (the active one: game state +0x101), 5 the alternate layout under flag 0x244 (S3 X1BTL311) | P+0 (Q[table - 1]) |
| `slot` | u8 | the slot (0 first; monster units are numbered 0x80 + their order across fronts 1-4, guests 0x5B not counted) |  |
| `unit` | id/hex 16 | who: a monster id (its X019 record), or 0xFFFF a force member's place (filled in order), 0xFFFE a placeholder, 0xFFFD an override slot (front 4: the character id at +12, or the n-th monster), 0x5B a guest (character +12), 0x5F a barrel (side 9) | +0 |
| `unit_name` | info | the monster's or character's name |  |
| `x` | s16 | the cell (0xFFFF in x: the slot unused) | +2 |
| `y` | s16 | the cell | +4 |
| `item` | id/hex 16 | the item it holds and drops (0 none; given to the unit at deployment, record +0x4A) | +6 |
| `drop` | s16 | to record +0x4C: barrels 1 (it drops the item) | +8 |
| `group` | s16 | the reinforcement group: once one of a group arrives in a round only its group follows | +10 |
| `character` | id/hex 8 | the character of a 0x5B guest or 0xFFFD override slot | +12 |
| `arrival` | id/hex 8 | low 7 bits: how it arrives (0 at the start; 1 again after falling, up to `returns` times; 2 when its triggers fire; 3 both; 4 and 5 when the scene's hook 22 says); bit 7: placed near its arrival_mode's target, not on its own cell (X012 export 24, 0x060755A0) | +13 |
| `arrival_mode` | id/hex 8 | bits 5-7: the AI mode whose order target an arrival with bit 7 is placed near | +14 |
| `ai_mode` | id/hex 8 | low nibble: the AI mode at the start (0-3 its orders; 15 free attack) -> record +0x74 | +15 |
| `facing` | id/hex 8 | bits 5-7 the facing (record +0x80 = n x 0x2000); bit 4 a boss (skipped by the default-target search) | +16 |
| `side` | u8 | the side (record +0x97; 0 an AI ally: +0x96 = 1); who fights whom: battle_sides | +17 |
| `returns` | u8 | how often an arrival kind 1 or 3 comes back after falling | +18 |
| `unused47` | id/hex 8 | 0 on every disc | +47 |
| `flags` | id/hex 16 | AI flags: 0x40 inert (no turns, not counted for victory), 0x100 a guest keeps its place, 0x1000 no full heal at deployment, 0x8 no moves until flag `param`, 0x2 never moves, 0x4 / 0x400 / 0x10 target preferences, 0x80, 0x200, 0x800, 0x2000, 0x4000 (BATTLE_TABLES.md "Slot flags") | +48 |
| `param` | id/hex 16 | with flag 0x8 / 0x2000 the event flag that wakes it; with 0x10 / 0x400 the preferred target; barrels the "broken" flag; target byte 2's unit | +50 |

### battle_ai_triggers

what switches a unit's AI mode: a player's unit in a region

Key: file, table, slot, trigger.

Record: slot. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle's scene file (X1*.BIN) |  |
| `table` | u8 | the placement table: 1-4 the fronts (the active one: game state +0x101), 5 the alternate layout under flag 0x244 (S3 X1BTL311) | P+0 (Q[table - 1]) |
| `slot` | u8 | the unit's slot (battle_units) |  |
| `trigger` | u8 | the trigger (0-3; fired ones are kept in the AI word's bits 8-11) |  |
| `region` | id/hex 8 | low 7 bits: the region (battle_regions) a live side-0 unit must stand in; bit 7: fires again each time the region is entered anew (0xFF none) | +19 + 4 k (X012 0x06076740 region_check, 0x060768D0) +0 |
| `action` | id/hex 8 | low nibble the action (1: the param is the new mode, followed by ai_decide); 0x10 switch to `mode` | +19 + 4 k (X012 0x06076740 region_check, 0x060768D0) +1 |
| `param` | id/hex 8 | the action's value | +19 + 4 k (X012 0x06076740 region_check, 0x060768D0) +2 |
| `mode` | id/hex 8 | the AI mode it switches to (0-3, 15) | +19 + 4 k (X012 0x06076740 region_check, 0x060768D0) +3 |

### battle_ai_orders

where a unit goes in each AI mode

Key: file, table, slot, mode.

Record: slot. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle's scene file (X1*.BIN) |  |
| `table` | u8 | the placement table: 1-4 the fronts (the active one: game state +0x101), 5 the alternate layout under flag 0x244 (S3 X1BTL311) | P+0 (Q[table - 1]) |
| `slot` | u8 | the unit's slot (battle_units) |  |
| `mode` | u8 | the AI mode (0-3) whose order this is |  |
| `target` | id/hex 8 | the target byte: 0 the force leader's cell, 1 the unit's focus, 2 the unit in param, 3-49 a character, 50-82 an AI point (battle_points, n - 50), 128-160 monster unit 0x80 + n - 128, 192-224 a path (battle_paths, n - 192); 0xFF none (free attack) | +35 + 3 m (X012 0x06073954, ai_follow_order 0x060781CC) +0 |
| `p1` | id/hex 8 | high nibble: the next mode when done; bits 2-3 when it is done (8 on arrival, 4 when the guarded monster fell, 0 never); bit 1 march (heads for the target itself) | +35 + 3 m (X012 0x06073954, ai_follow_order 0x060781CC) +1 |
| `p2` | u8 | how far from the target it may fight: 0 no limit, 1 within 2 cells (4 when hurt), 2 within 4, 3 a move from it, 4 two moves | +35 + 3 m (X012 0x06073954, ai_follow_order 0x060781CC) +2 |

### battle_regions

the map areas the AI triggers test (and region flags 0x200 + r: a player's unit stood there)

Key: file, table, region.

Record: regions (S3 table +0xA9A, S1. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle's scene file (X1*.BIN) |  |
| `table` | u8 | the placement table: 1-4 the fronts (the active one: game state +0x101), 5 the alternate layout under flag 0x244 (S3 X1BTL311) | P+0 (Q[table - 1]) |
| `region` | u8 | the region (0-15): AI triggers name it |  |
| `kind` | u8 | 3 a triangle (corners 1-3), else a quad of the four corners (X012 tests it as two triangles; 4 on the discs) | +0xEAA; X012 region_check 0x06076130) +0 |
| `unused` | u8 | 0 on every disc | +0xEAA; X012 region_check 0x06076130) +1 |
| `x1` | s16 | corner 1 | +0xEAA; X012 region_check 0x06076130) |
| `y1` | s16 | corner 1 | +0xEAA; X012 region_check 0x06076130) |
| `x2` | s16 | corner 2 | +0xEAA; X012 region_check 0x06076130) |
| `y2` | s16 | corner 2 | +0xEAA; X012 region_check 0x06076130) |
| `x3` | s16 | corner 3 | +0xEAA; X012 region_check 0x06076130) |
| `y3` | s16 | corner 3 | +0xEAA; X012 region_check 0x06076130) |
| `x4` | s16 | corner 4 | +0xEAA; X012 region_check 0x06076130) |
| `y4` | s16 | corner 4 | +0xEAA; X012 region_check 0x06076130) |

### battle_points

the AI points orders aim at

Key: file, table, point.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle's scene file (X1*.BIN) |  |
| `table` | u8 | the placement table: 1-4 the fronts (the active one: game state +0x101), 5 the alternate layout under flag 0x244 (S3 X1BTL311) | P+0 (Q[table - 1]) |
| `point` | u8 | the point (0-31): order target 50 + n |  |
| `x` | s16 | the cell | AI points (S3 table +0xBBA; X012 0x06073ACC) |
| `y` | s16 | the cell | AI points (S3 table +0xBBA; X012 0x06073ACC) |

### battle_paths

the routes orders follow

Key: file, table, path.

Record: paths (S3 table. The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle's scene file (X1*.BIN) |  |
| `table` | u8 | the placement table: 1-4 the fronts (the active one: game state +0x101), 5 the alternate layout under flag 0x244 (S3 X1BTL311) | P+0 (Q[table - 1]) |
| `path` | u8 | the path (0-31): order target 192 + n |  |
| `stop` | s16 | 1: the unit stops at the end; 0: back to the first point | +0xC3A; X012 0x0607AB88) +0 |
| `unused` | s16 | -1 on every disc | +0xC3A; X012 0x0607AB88) +2 |
| `count` | s16 | how many of the four points it has | +0xC3A; X012 0x0607AB88) +4 |
| `x1` | s16 | point 1 | +0xC3A; X012 0x0607AB88) |
| `y1` | s16 | point 1 | +0xC3A; X012 0x0607AB88) |
| `x2` | s16 | point 2 | +0xC3A; X012 0x0607AB88) |
| `y2` | s16 | point 2 | +0xC3A; X012 0x0607AB88) |
| `x3` | s16 | point 3 | +0xC3A; X012 0x0607AB88) |
| `y3` | s16 | point 3 | +0xC3A; X012 0x0607AB88) |
| `x4` | s16 | point 4 | +0xC3A; X012 0x0607AB88) |
| `y4` | s16 | point 4 | +0xC3A; X012 0x0607AB88) |

### battle_spawns

where units moved in from another front or held back appear (X012 export 25)

Key: file, table, spawn.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle's scene file (X1*.BIN) |  |
| `table` | u8 | the placement table: 1-4 the fronts (the active one: game state +0x101), 5 the alternate layout under flag 0x244 (S3 X1BTL311) | P+0 (Q[table - 1]) |
| `spawn` | u8 | the spawn point (0-71) |  |
| `x` | s16 | the cell | spawn points (S3 table +0xEFA; X012 export 25 0x06075D0C) |
| `y` | s16 | the cell | spawn points (S3 table +0xEFA; X012 export 25 0x06075D0C) |
| `flag` | id/hex 8 | who may appear there (P+8's byte array for the table; blank: the battle has none): low nibble a group, 0x20 any, 0x40 side-0 units, 0x80 others | P+8[table - 1][spawn] |

### battle_sides

who fights whom: per side, the sides it doesn't attack and the sides it supports

Key: file, side.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle's scene file |  |
| `side` | u8 | the side (slot +17) |  |
| `no_attack` | id/hex 16 | bit s: side s is not a target of this side (side 3 never is) | P+0x0C / P+0x10 u16[16] (X012 0x06074038, 0x06074058; BATTLE_TABLES.md §2) |
| `support` | id/hex 16 | bit s: this side heals and buffs side s (its own always) | P+0x0C / P+0x10 u16[16] (X012 0x06074038, 0x06074058; BATTLE_TABLES.md §2) |

### shop_lists

what each shop sells

Key: list.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `list` | u8 | the list: shop id % 100, + 20 for shop ids from 100 (shop_calls.shop) |  |
| `items` | text | the items for sale, in order (u32 item words, space-separated) | X023 (0x06078000) shop lists (S3 the pointers at 0x0607D718; X023 0x0607AF70 the literal) |
| `item_names` | info |  |  |
| `shared` | info | other lists whose bytes are the same list (they must stay equal) |  |
| `opened_by` | info | the scene calls that open it (shop_calls) |  |

### shop_deals

the deals: items sold back to the shops, offered again (by town)

Key: list.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `list` | u8 | the town (the shops of town k open deal lists 0 to k) |  |
| `flag` | id/hex 32 | the story flag the list waits for (S3, PD; blank on S1 and S2) | X023 (0x06078000) deal lists (S3 0x0607D7BC) |
| `items` | text | the items (u32 item words, space-separated) | X023 (0x06078000) deal lists (S3 0x0607D7BC) |
| `item_names` | info |  |  |

### shop_rare

the rare items a town's shops may offer on leaving (one time in eight), each once

Key: list.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `list` | u8 | the town (S3: town 14 uses list 7, town 15 list 10) |  |
| `items` | text | the items (u32, space-separated) | X023 (0x06078000) rare-item lists (S3 0x0607D7F8; offered by 0x0607A004) |
| `flags` | text | each item's flag, in the same order (set once it was offered) | X023 (0x06078000) rare-item lists (S3 0x0607D7F8; offered by 0x0607A004) |
| `item_names` | info |  |  |

### shop_calls

the scenes' calls that open a shop: who keeps it, which shop, its lines

Key: file, call.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the scene file |  |
| `call` | id/hex 32 | the call's address (its jsr) in the scene |  |
| `kind` | info | weapon (export 1) or item (export 2) |  |
| `keeper` | s32 | the shopkeeper (an actor id: their portrait and lines) | the scene's call of X023 export 1 / 2 (0x0607800C / 0x06078018): r4-r7 r4 |
| `shop` | s32 | the shop id (its list: shop_lists; 101 doesn't buy back) | the scene's call of X023 export 1 / 2 (0x0607800C / 0x06078018): r4-r7 r5 |
| `first_line` | id/hex 32 | the first of the shop's lines (a message id; +0 greeting ... +45, ENGINE_NOTES.md) | the scene's call of X023 export 1 / 2 (0x0607800C / 0x06078018): r4-r7 r6 |
| `first_label` | id/hex 32 | the first of its labels (a message id) | the scene's call of X023 export 1 / 2 (0x0607800C / 0x06078018): r4-r7 r7 |
| `list` | info | the shop list it opens (shop id % 100, + 20 from 100) |  |
| `sites` | info | where each value is: pool (a literal word; "shared" when other code loads it too) or imm (an 8-bit immediate: -128..127) |  |

### battle_terrain

terrain costs and land effects by movement type: a byte per terrain

Key: file, type.

Record: the terrain table (header slots 37 / 38: lib_battle1.c sc_terrain_costs, sc_land_effect; S1 X012 0x0607B65C). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle file (S1: X012.BIN, its one table for every battle) |  |
| `type` | u8 | the movement type (unit record +0x51) |  |
| `movement` | info | the movement type's name (common.MOVEMENT) |  |
| `t0` | id/hex 8 | terrain 0: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +0 |
| `t1` | id/hex 8 | terrain 1: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +1 |
| `t2` | id/hex 8 | terrain 2: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +2 |
| `t3` | id/hex 8 | terrain 3: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +3 |
| `t4` | id/hex 8 | terrain 4: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +4 |
| `t5` | id/hex 8 | terrain 5: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +5 |
| `t6` | id/hex 8 | terrain 6: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +6 |
| `t7` | id/hex 8 | terrain 7: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +7 |
| `t8` | id/hex 8 | terrain 8: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +8 |
| `t9` | id/hex 8 | terrain 9: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +9 |
| `t10` | id/hex 8 | terrain 10: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +10 |
| `t11` | id/hex 8 | terrain 11: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +11 |
| `t12` | id/hex 8 | terrain 12: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +12 |
| `t13` | id/hex 8 | terrain 13: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +13 |
| `t14` | id/hex 8 | terrain 14: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +14 |
| `t15` | id/hex 8 | terrain 15: low nibble the cost / 32, high nibble the land effect (1 15 %, 2 30 %, else 0), 0xFF impassable; S2, S3, PD: terrain 12 is closed to side-0 units, 13 to the others | +15 |

### battle_type_lists

the AI's lists by movement type: the rank list and the bonus list each type reads

Key: file, type.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle file (S1: X012.BIN) |  |
| `type` | u8 | the movement type (unit record +0x51) |  |
| `movement` | info | the movement type's name (common.MOVEMENT) |  |
| `rank_list` | id/hex 32 | its rank list (battle_lists): slot 39 gives a tied target its place in the first 40 bytes (0 when not there) | header slots 39 / 40 (lib_battle1.c sc_target_rank, sc_score_bonus; S1 X012 0x06071048, 0x060710A8): the first array |
| `bonus_list` | id/hex 32 | its bonus list (battle_lists): slot 40 adds the byte for a character victim (S2, S3, PD: a byte per character id; S1: key / value pairs by class) | header slots 39 / 40 (lib_battle1.c sc_target_rank, sc_score_bonus; S1 X012 0x06071048, 0x060710A8): the second array |

### battle_lists

the AI's rank and bonus lists (their bytes)

Key: file, list.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle file (S1: X012.BIN) |  |
| `list` | id/hex 32 | the list's address (battle_type_lists names it) |  |
| `kinds` | info | rank (slot 39) and / or bonus (slot 40): what battle_type_lists uses it as |  |
| `size` | info | its bytes (up to the next list or table) |  |
| `values` | text | its bytes in hex, space-separated (a rank list: unit ids, 0 after the end; a bonus list: S2, S3, PD a byte per character id, S1 class / value pairs ended by 0xFF 0xFF); shorter is filled with zeros | header slots 39 / 40 (lib_battle1.c sc_target_rank, sc_score_bonus; S1 X012 0x06071048, 0x060710A8) |

### battle_objects

the map objects' list for each front (the lists themselves are rows of actors)

Key: file, front.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle file |  |
| `front` | u8 | the front (1-4: game state +0x101) |  |
| `list` | id/hex 32 | its objects: an actor list (actors, source "map objects"), 0 none | header slot 32 (+0x180): four words by front (X007 0x06055114 statics_create) |

### battle_extra_sets

the monster sets a battle's slot-42 hook adds (code literals)

Key: file, site.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the battle file |  |
| `site` | id/hex 32 | the literal's address (a 16-bit pool word of the slot-42 function) |  |
| `value` | id/hex 16 | 0x1000 \| the id of a monster set loaded beside the sheet when the scene row's mode is 4 (X007 0x06054A30) | header slot 42 (the scene's units for X007's list): its pool word |
| `loads` | info | the instructions that load it (another load elsewhere: "shared") |  |

### scene_object_lists

a scene's object lists: each list's places, work area and place

Key: file, list, index.

Record: the scene's object lists (lib_objects.c sc_lists_start: an argument of the scene's start). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the scene file (X1*.BIN) |  |
| `list` | id/hex 32 | the array's address (in the scene's memory), as the scene passes it |  |
| `index` | u16 | the entry (0 first) |  |
| `places` | id/hex 32 | its places (scene_objects; the same list may serve several entries) | +0 |
| `objs` | id/hex 32 | its objects' work area: 56 bytes a place, in the scene's memory past the file | +4 |
| `x` | fixed 16.16 | the entry's place (16.16): where record 0xFFFE objects stand, the origin of a parent whose record is 0xFFFE | +8 |
| `y` | fixed 16.16 | height | +12 |
| `z` | fixed 16.16 | place | +16 |

### scene_objects

a scene object: the map's scenery record it takes over, its parent, kind and script

Key: file, places, index.

Record: a list's places (lib_field1.c sc_objs_spawn). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `file` | text | the scene file (X1*.BIN) |  |
| `places` | id/hex 32 | the places list's address (scene_object_lists names it) |  |
| `index` | u16 | the place (0 first) |  |
| `record` | id/hex 16 | the map's scenery record it takes (hidden in the map from then on; 0x2000 \| n: the second table), 0xFFFE a free object at the entry's place | +0 |
| `parent` | s8 | the place it hangs from (an index of this list; its record 0xFFFE: the entry's place), -1 none | +2 |
| `kind` | u8 | 1 a model object (from the pool of 96), else an X005 object | +3 |
| `script` | id/hex 32 | an X005 object's script (+0; 0 none) | +4 |

### bookcase

the HQ bookcase's entries: portrait, condition and the messages each shows

Key: entry.

Record: X025's entries (x025_bookcase, export 0). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `entry` | u16 | the entry (0 first; in the table's order) |  |
| `portrait` | id/hex 16 | a character id (its portrait and name), 0x1000 \| n portrait n of file 0xD1, 0x7FFF a section starts (the other fields unused) | +0 |
| `character` | info | the character's name (portrait < 60) |  |
| `condition` | id/hex 16 | kind << 12 \| argument: 1 the character (portrait) joined, 2 story flag set, 3 flag clear, 5 joined and promoted twice, others always (story flag 0x170: every entry) | +2 |
| `list_label` | id/hex 16 | the list row: 0x1000 the character's name, else message 0x4E6 + n | +4 |
| `title` | id/hex 16 | message 0x535 + n | +6 |
| `info1` | id/hex 16 | 0x1000 \| id the name (0x425), else message 0x5F0 + n | +8 |
| `info2` | id/hex 16 | 0x1000 the character's class, else message 0x64E + n | +10 |
| `info3` | id/hex 16 | message 0x6AD + n | +12 |
| `text` | id/hex 16 | the main text: message 0x42B + n | +14 |

### music_groups

the music groups: the SEQ file each loads into SEQ bank 3 and its tone index

Key: group.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `group` | u8 | the group (0 the resident songs of SEQ bank 2) |  |
| `seq_file` | id/hex 32 | the SEQ file's GFS id (0 in group 0) | 1ST's sound tables (the pump 0x06012E00, MUSIC_AUDIT.md §1.2) |
| `tone` | u32 | the tone index (music_tones; 99 none: no tone bank 2) | 1ST's sound tables (the pump 0x06012E00, MUSIC_AUDIT.md §1.2) |

### music_tones

the tone banks a group loads into tone bank 2, by tone index

Key: tone.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `tone` | u8 | the tone index (music_groups.tone) |  |
| `ton_file` | id/hex 32 | the TON file's GFS id | 1ST's sound tables (the pump 0x06012E00, MUSIC_AUDIT.md §1.2) |

### music_ids

the music ids: which group and which song of its SEQ bank each id plays (searched in this order)

Key: group, id.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `group` | u16 | the group (music_groups); consecutive rows of one group form a block | 1ST's sound tables (the pump 0x06012E00, MUSIC_AUDIT.md §1.2) |
| `id` | id/hex 16 | the music id (the scene table's music column, the scripts' calls) | 1ST's sound tables (the pump 0x06012E00, MUSIC_AUDIT.md §1.2) |
| `song` | u16 | the song of the group's SEQ bank | 1ST's sound tables (the pump 0x06012E00, MUSIC_AUDIT.md §1.2) |

### music_volumes

the level each music id plays at

Key: id.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `id` | id/hex 8 | the music id |  |
| `volume` | u8 | the level (the pump sets it as the song starts) | 1ST's sound tables (the pump 0x06012E00, MUSIC_AUDIT.md §1.2) |

### effect_slots

a byte per sound effect id (0x200 + n), read where the pump starts an effect

Key: id.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `id` | id/hex 16 | the sound effect id (0x200 the first) |  |
| `slot` | u8 | the effect's byte (1ST 0x06012A34: the slot) | 1ST's sound tables (the pump 0x06012E00, MUSIC_AUDIT.md §1.2) |

### battle_music_party

the music a force member's turn plays: force nibble x 3 + class tier

Key: entry.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `entry` | u8 | force nibble (0-3) x 3 + class tier (0-2) |  |
| `music` | id/hex 8 | the music id | X007's unit music (x007_unit_sound) |

### battle_music_pairs

the music a monster's turn plays, for the monsters listed (others: 5)

Key: monster.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `monster` | id/hex 8 | the monster id (unit +0x78) | X007's unit music (x007_unit_sound) |
| `music` | id/hex 8 | the music id | X007's unit music (x007_unit_sound) |

### battle_music_monsters

the music a monster's turn plays, by monster id

Key: monster.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `monster` | id/hex 8 | the monster id |  |
| `music` | id/hex 8 | the music id | X007's unit music (x007_unit_sound) |

### voice_test

the debug sound test's voice list: entry n plays this clip

Key: entry.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `entry` | u16 | the sound test's voice number | X018 sound test (S3 0x0608A00C; the limits before it, 0x06089FFC: the last entry at -4) |
| `clip` | text | the clip: 'VOICE.DAT:<n>' (the WAV voices/VOICE/<n>.wav; written back as its start sector), or a sector number that starts no clip | X018 sound test (S3 0x0608A00C; the limits before it, 0x06089FFC: the last entry at -4) |

### voice_actions

the combat voices for actions: a unit's clip for an attack, a spell or an item (the first row that fits)

Key: row.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `row` | u16 | the row, searched in this order | X045 action table (S3 0x060A0660) |
| `unit` | id/hex 16 | the unit: a character id, or 0x2000 + a monster id or combat model | X045 action table (S3 0x060A0660) |
| `action` | id/hex 16 | bits 0-11 the action (0 an attack, else the spell or item; 0x3DD-0x3E5 the kinds X045 tests), bit 14 far or boss scenes only (as stored) | X045 action table (S3 0x060A0660) |
| `clip` | text | the clip: 'VOICE.DAT:<n>' (the WAV voices/VOICE/<n>.wav; written back as its start sector), or a sector number that starts no clip | X045 action table (S3 0x060A0660) |
| `length` | s16 | the time X014 holds the combat scene for the clip (raw; on the discs the clip's sectors, header and gap included, x 128) | X045 action table (S3 0x060A0660) |

### voice_specials

the combat voices for specials: a unit's clip for a special (the first row that fits)

Key: row.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `row` | u16 | the row, searched in this order | X045 special table (S3 0x060A1068, PD 0x060A1078) |
| `unit` | id/hex 16 | the unit: a character id, or 0x2000 + a monster id or combat model | X045 special table (S3 0x060A1068, PD 0x060A1078) |
| `kind` | u8 | the special (99 any; 0xBE-0xC1 groups X045 tests) | X045 special table (S3 0x060A1068, PD 0x060A1078) |
| `n` | u8 | the value X014 keeps at 0x0609D0B6, + 1 (99 any) | X045 special table (S3 0x060A1068, PD 0x060A1078) |
| `clip` | text | the clip: 'VOICE.DAT:<n>' (the WAV voices/VOICE/<n>.wav; written back as its start sector), or a sector number that starts no clip | X045 special table (S3 0x060A1068, PD 0x060A1078) |
| `length` | s16 | the time X014 holds the combat scene for the clip (raw; on the discs the clip's sectors, header and gap included, x 128) | X045 special table (S3 0x060A1068, PD 0x060A1078) |

### voice_picks

the combat voices X045 picks in code for a few characters and models: its small tables of clips

Key: table, index.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `table` | id/hex 32 | the table's address (0x060A05C8 character 14's nine, 0x060A05EC character 38's six, 0x060A0604 character 58's six (attacks), 0x060A061C model 0x203F's four, 0x060A062C model 0x2090's four, 0x060A063C models 0x208D-0x208F, three each) | X045 small tables (0x060A05C8-0x060A065F) |
| `index` | u8 | the entry | X045 small tables (0x060A05C8-0x060A065F) |
| `clip` | text | the clip: 'VOICE.DAT:<n>' (the WAV voices/VOICE/<n>.wav; written back as its start sector), or a sector number that starts no clip | X045 small tables (0x060A05C8-0x060A065F) |
| `length` | s16 | the time X014 holds the combat scene for the clip (raw; on the discs the clip's sectors, header and gap included, x 128) | X045 small tables (0x060A05C8-0x060A065F) |

### blacksmith_materials

what a material forges: per material and weapon type, the weapons that may come out, their weights and the price

Key: row.

Record: material table row (S3 X027 0x0607D830, 40 bytes). The Engine column gives each field's offset in it.

| Column | Kind | Meaning | Engine (S3) |
|---|---|---|---|
| `row` | info | the row (0 to the last; the rows keep their places) |  |
| `material` | id/hex 16 | the item put in (101 Large Mithril, 102, 103, 286): rows of one material follow each other | +0 |
| `material_name` | info |  |  |
| `weapon_type` | id/hex 16 | the weapon type the row is for: the kind of the weapon or accessory the member wears (item row +2), or 0x81 for any | +2 |
| `type_name` | info |  |  |
| `weapons` | text | the weapons the row can make, in order (item ids, space-separated, up to 8); the member must be able to equip them | material table row (S3 X027 0x0607D830, 40 bytes) +4, 8 pairs (weapon word) |
| `weapon_names` | info |  |  |
| `weights` | text | each weapon's weight, in the same order (the chance is its weight over the sum) | material table row (S3 X027 0x0607D830, 40 bytes) +6, each pair's second word |
| `chances` | info | each weapon's chance, weight over the row's sum (before the member's equip test drops some of them) |  |
| `price` | u32 | the gold the smith asks | +36 |

<!-- columns:end -->
