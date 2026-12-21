# Registries: item and character ids (step B1)

The Definitive milestone (`STRUCTURE.md` §9, 11 Nov 2026) needs two things the original doesn't have:
- an item list that holds every item of S1, S2, S3 and the PD;
- up to 126 characters (the Extension Extended characters, steps 80 / 100 / 120 / 126; `EXTENDED_CHARACTERS.md`).

`STRUCTURE.md` §3a asks for one registry per kind of id: a data file that generates the C's constants and the
editors' lists. This file describes the first two registries. `REGISTRY_SITES.md` lists the C that depends on them, and
`SAVE_FORMAT.md` designs the save.

**No game data in the repository.** A registry holds the project's structure:
- the ids;
- which disc and which record each one comes from;
- the rules and overrides.

Names, descriptions, icons and every value are read from the player's discs when the build runs. The full table goes
to the Work folder, never into the repository.

| File | What |
|---|---|
| `data/registry/items.json` | item ids: sources, ranges, the appended items, named ids, value rule, the discs' fingerprints |
| `data/registry/characters.json` | character ids: capacity, id plan, data sources, the record's field kinds |
| `tools/registry/items.py` | `check` (the registry against the discs), `full` (the merged table to `Work/registry/`), `propose` |
| `tools/registry/gen_headers.py` | writes `decomp/include/registry_items.h` and `registry_chars.h`; `--check` |
| `Work/registry/items_full.json`, `.csv` | every merged item: fields, source, the discs it is on, names and descriptions from the English banks, icon source, differences |
| `Work/registry/items_differences.csv` | every field where a disc's copy of an item differs from the value used |
| `Work/registry/items_remap.csv` | every S1, S2 and PD id that doesn't keep its own number |

## 1. Items

### 1.1 Sources

Each disc's 24-byte item rows sit in its X002. The text is the shared part of every bank (X5SAMPLE.BIN used); the icons
are ITEM_CG.DAT with X011's offsets.

| Disc | Rows | Names / descriptions / type names | Icon offsets | Rows' CRC-32 |
|---|---|---|---|---|
| S3 GS-9203 | X002 0x0602D54C, 300 | 0x51C / 0x3A6 / 0x81B | X011 file 0x3AAC | 2999AAF1 |
| S1 MK-81383 | X002 0x0602B328 (base 0x06028800), 256 | 0x34A / 0x216 / 0x6ED | X011 file 0x3960 | 4E50131D |
| S2 GS-9188 | X002 0x0602CE9C, 256 | 0x4FB / 0x3BE / 0x782 | X011 file 0x3A78 | B431386F |
| PD 6106979 | X002 0x0602D5FC, 300 | 0x40D / 0x294 / 0x70C | X011 file 0x3AB4 | 18B63C04 |

The item rows of the translated images and the original discs are identical (same CRC); only the text differs.

### 1.2 How the discs' items match

`tools/registry/items.py` sorts every record of S1, S2 and the PD:
- **Absent:** the row is all zero.
- **S3's item:** its English name is S3's name at the same id. The item keeps that id, even when some fields differ
  (§1.4).
- **Another S3 id:** it has another S3 id's name and row. None occurs.
- **Its own item:** anything else. The registry must list it with an id; `check` fails otherwise.

| Disc | Records | S3's item, identical | S3's item, fields differ | Its own | Absent |
|---|---|---|---|---|---|
| S1 | 256 | 38 | 190 | 12 | 16 (11 "NOT SET"; Freeze Orb, God Rapier and Silver Beak named but empty; 0 and the Remove entry) |
| S2 | 256 | 225 | 23 | 6 | 2 |
| PD | 300 | 297 | 0 | 1 | 2 (0 and the Remove entry) |

S3 itself has 297 items in 1-0x12A. 0xFF is the equip menus' "Remove" entry (a name over an empty row), 0x12B is
empty, and 0 is "no item".

### 1.3 The id plan

| Ids | Count | From | Note |
|---|---|---|---|
| 0x000-0x12A | 299 | S3, same ids | S1, S2 and the PD use these ids for every item they share with S3 |
| 0x12B | 1 | PD record 0x12B | the PD's Thunder Wand: Jane's starting weapon, a bound copy that can't be unequipped (S3's own Thunder Wand is 0xF5). S3 leaves this slot empty, so the PD's data needs no remap |
| 0x12C-0x137 | 12 | S1 records 0x43, 0x7D, 0xC4, 0xE5, 0xE7, 0xE8, 0xE9-0xEE | Gladius, Dark Rapier, Pulsar Shot, the bound Elbesem Orb, Negate Cane, Spark Blade and S1's six ruin maps |
| 0x138-0x13D | 6 | S2 records 0xE9-0xEE | S2's six ruin maps |
| 0x13E-0x1FF | 194 free | | the project's own items (Canes, Orbs, Scrolls, Gaiden items) |

**318 ids in all** (0x13E): S3 299, PD 1, S1 12, S2 6. The original's 9-bit id is enough (`REGISTRY_SITES.md` §1.1).
The appended items keep their source disc's order. Each scenario's ruins test for their own maps, so each map stays an
item of its own.

The S1 and S2 items borrow nothing from S3:
- **Icons:** each disc has its own icons for them (S1's ITEM_CG.DAT holds Gladius's, for instance). SF3X borrowed S3
  icons instead.
- **Names and descriptions:** from each disc's English text.

**SF3X's merge,** which the plan replaces, put S1's items at 0x1D0-0x1DB and S2's at 0x1E0-0x1E5. It also had two test
items at 300 and 301. Its ports are why the S1 and S2 scene C holds those ids (29 sites, `REGISTRY_SITES.md` §1.5).

Keeping SF3X's numbers would leave those sites alone. The cost is a 486-row table instead of 318: 4 KB more of the
resident X002, plus the text and icons.

The plan appends directly. The sites become named constants either way, and SF3X is deprecated.

### 1.4 Where the same item differs between discs

| Kind | S1 | S2 | PD | What it is |
|---|---|---|---|---|
| Flag 0x80 on consumables and the mithrils | 20 items | 21 (with the Freeze Orb) | - | S3's depot byte counter: S3 added it so the depot holds 99 of those (`x002_rare_init`). An engine feature, not balance |
| Stat effect 20 (counter) +3 | 167 weapons | - | - | S1's engine adds effect 20 to the counter bonus (record +0xAB). S3's rows dropped it and S3's recompute ignores the effect (`SAVE_FORMAT.md` §8, question 2) |
| Real value differences | 3 | 2 | - | **Force Blade** 0x82: S3 price 29,000, attack 45, effectiveness powers 17 and 30 (second type 8, Vandal), a hero's second promotion required; S1/S2 21,000, 28, powers 13 and 15 (second type 6, Holy), a promoted hero. **Kusanagi** 0xC8: S3 27,000, attack 37, spell rank 3, cursed flag set; S1/S2 19,000, 24, 2, not cursed. **Penguin Beak** 0xFE: S3 male only; S1 no requirement but can't be unequipped |

The full lists are `Work/registry/items_differences.csv`.

**Proposed rule:** an item S3 has takes S3's row in every scenario, and an appended item takes its own disc's row. That
is the registry's `values.rule`.

The registry can also give a scenario its own disc's values for chosen fields while that scenario's content runs
(`values.per_scenario`, empty). That would suit Force Blade and Kusanagi in the S1 and S2 campaigns if the user wants
their original balance (question 1).

### 1.5 The header

`registry_items.h` holds:
- `ITEM_ID_MASK` and `ITEM_WORD_CRACKED`.
- `ITEM_COUNT`: 300, or 318 with `OPT_REGISTRY_ITEMS`. `ITEM_LAST` follows it.
- `ITEM_FIRST_<source>` for each range.
- The named ids: the appended items, S3's ruin maps and Orb, `ITEM_REMOVE_ENTRY`.
- The row as `ItemRow`, with its flag and requirement bits.
- The counts tables' layout.
- The text bases.

`OPT_REGISTRY_ITEMS` isn't a build option yet: `options.h` doesn't name it, so every build gets the original's values.

(21 Dec 2026, xit1: the Extended items' step 1) The C names every item-id mask `ITEM_ID_MASK` (`REGISTRY_SITES.md` §1.1), and
banks.h's `BANK_ITEM_*` follow one count, `BANK_ITEM_COUNT`: `ITEM_COUNT_MERGED` (318), or `ITEM_ID_LIMIT` (512) with
`OPT_EXTENDED_ITEMS` (options.h; the Extension's 512 step). The switch is refused at compile time until its tables are built
(the build plan's steps 2-6: `Work/runs/agents/2026-12-21_xit1_handover.md`).

### 1.6 The merged table: what was built (12 Nov 2026, behind `OPT_SCENARIO_BANKS`)

The appended items 300-317 (S1's 12, S2's 6) are built as `SCENARIO_BANKS.md` §13.8.9-13.8.10 describe; option off,
every build is byte-identical.
- **Text.** Names are messages 0x51C + id (into the monster names at 0x648) and descriptions 0x3A6 + id (into the
  spell names at 0x4D2), as before. The plan of a 512-name block in every text bank was dropped: the largest bank ends
  148 bytes before work RAM-L 0x0020B400, where the option puts GFS's directory table. Instead the 29 name and
  description sites add `BANK_ITEM_NAME_MSG` / `BANK_ITEM_DESC_MSG` (banks.h) to the id, and X003's message openings
  resolve S3's ids to S3's messages and ids 300-317 to their text in a table near the end of X003's relinked code
  region (`BANK_ITEM_TEXT_AT`, 0x0603A684, 1,544 bytes: each text's codes as its source disc's X5SAMPLE.BIN holds
  them).
- **The rows' home.** Rows 300-317 at the end of X002's relinked code region (`BANK_ITEM_ROWS`, 0x0602D1DC, 432
  bytes), each the source disc's own; `x002_item_row` reads them there. S3's 7,200-byte table stays where it is.
- **The icons.** 15 of the 18 icons are S3 icons byte for byte (their entries point at S3's); Gladius, Dark Rapier and
  Spark Blade are appended to ITEM_CG.DAT. X011's, X021's and X026's offset tables get 318 entries in their modules'
  code regions; X032 has no item table (its library copy is unused). The tables stay four copies.
- **Depot and deals.** Ids 300-317 count in bytes 255 down of the depot and deals tables, 0-9 each (provisional
  choice 11 in `SCENARIO_BANKS.md` §13.8.6).
- **Still open:** the text as source files for the text compiler (`STRUCTURE.md` §3a), where a block of names could
  come back once the text banks are rebuilt.

## 2. Characters

### 2.1 The roster size and the id plan

The roster size is a build-time choice (the user, 11 Nov 2026):
- **60 characters:** S3's, with the original save. Used by Reference, Definitive (one scenario: S1 or S2 alone, no cartridge) and the
  base Definitive.
- **The Extension Extended characters** (`OPT_EXTENDED_CHARS`, options.h; 9 Dec 2026): 80, 100, 120 or 126 characters with the compact save,
  the value 1-4 of the switch is the step.

`registry_chars.h` takes the count from the switch (`CHAR_COUNT_EXTRA`: 80 / 100 / 120 / 126), so every count-dependent site follows
`CHAR_COUNT`. `SAVE_FORMAT.md` §0 gives the RAM and save space each count costs.


Engine unit ids:
- **0-127: characters.** Id 60 is the current leader as a speaker and the battle turn list's end mark; 127 is the
  scratch record.
- **0x80-0xBB: monsters** (60 battle slots).

There are two ways to fit the characters past 60.

**Plan A (proposed, in the registry): 60 stays reserved.**
- Characters are ids 0-59 (S3's numbering: S1's 0-19, S2's 20-39, S3's own 40-58, the PD's Jane 59) and 61 up to the step (126 at most).
- The save and the friendship triangle use a dense slot: id below 60, id - 1 above (`CHAR_SLOT()`).
- This matches the user's roster numbering ("Story" from 61; `Work/roster/ids.csv`).

**Plan B: free 60.**
- The leader alias and the turn mark become named constants with another value, so the characters are 0-99.
- It costs about 260 speaker sites in the scenes of the four discs, 20 turn-mark sites, and every user Ref moves by
  one.

**Either plan** needs the battle map objects and the scene actors moved off 61-90 (`REGISTRY_SITES.md` §2.6). That is
the largest change the 100 characters need.

The user's roster sheet decides which 40 characters fill 61-100. Its "Ref" ids are an input for later: each entry of
`characters.json` "characters" will map a Ref to an engine id. The list is empty on purpose.

### 2.2 What lives in the record and what in data files

The record keeps what changes in play (`SAVE_FORMAT.md` §2: 55 bytes of 176). Everything else is the character's data.

| Group | Fields | Characters 0-59 (read from the disc) | New characters (the project's character file) |
|---|---|---|---|
| Identity | engine id, slot, the sheet's Ref, our key, origin (disc and monster or character it comes from) | `characters.json` range | `characters.json` entry |
| Name | text; renameable or not | message 0x13A + id; renameable 0, 7, 20 | project text |
| Sex | | start row +3 | file |
| Start | class, level, weapon and accessory, 4 items, 4 weapon skills {type, points} | X033 start rows 0x0607D4E6 (0x20 bytes) | file |
| Class rows, one per class the character can hold | promotion bonus and 7 curve points each for HP, MP, attack, defence, agility; 12 learned spells {level, spell, spell level}; 4 weapon slots x 3 specials; luck, move, turns, HP and MP regen; 8 resistances; slow % and boost %; element row; movement type; AI class, weight and slots; 4 weapon types, 4 accessory types | X033 0x06079030 (0x7B bytes, keyed by character and class; copies in X031, X046) | file (the user's sheet) |
| Promotion paths | first promotion (class + 0x20), second by (character, class), levels 10 and 20 | X024 0x0028E1F4 (copies X018, X023, X027) | file |
| Friendship | the growth rate with every other character (s8 per pair), support type (2 bytes) | X013 0x0608736C (1,770-pair triangle), 0x06087278 | the rates only (the points are a second triangle, `EXTENDED_CHARACTERS.md` 2.4): the pairs of the whole roster, 7,875 for 126 |
| Portraits and faces | FACE64 portrait per tier, FACE32 menu face per tier, dialogue face per tier | X017 / X026 / X022 tables | asset manifest (project art or a disc's) |
| Sprites | battle set (CBP), cutscene set (CBF), field-walk set (CBW, leaders), HQ sprite | X007 0x0605C650, X022 0x06075EE0, X008 0x0605B0F4, the HQ scenes' tables | asset manifest |
| Models | combat model pack per tier and weapon slot (12 bytes), menu model pack | X014 0x0609AA00, X044 0x0607E304 | asset manifest |
| Other | hero list (equip requirement 4), miss kind, unit sounds, combat voices | X002 0x0602D544, X014 0x0609AECA, X007 0x0605D714, X045 | file |
| Joins | when and how a character joins | scene scripts | scenes (the scene compiler), not the character file |

`characters.json` lists where the disc tables are ("sources") and the record's field kinds ("record"): kept, derived,
name, battle, zero. The kinds cover every one of the 176 bytes once.

### 2.3 The header

`registry_chars.h` holds:
- `CHAR_COUNT` (60, or `CHAR_COUNT_EXTRA` = 80 / 100 / 120 / 126 by `OPT_EXTENDED_CHARS` 1-4, up to `CHAR_COUNT_MAX` = 126; a switch value
  outside 0-4 is a compile error; `CHAR_EXT_COUNT` is the characters past 60), `CHAR_ID_LAST`, `UNIT_LEADER` and `UNIT_TURN_END` (60),
  `UNIT_SCRATCH`, `UNIT_MONSTER_FIRST`.
- `CHAR_SLOT()` and `CHAR_ID_OF_SLOT()`.
- `FRIEND_INDEX()` and `FRIEND_BYTES`.
- `CHAR_NIBBLE_BYTES`.
- `REC_*`, a name for every record field.
- `CHAR_RENAMEABLE_IDS`.

## 3. Questions for the user

1. **Item values per scenario:** should Force Blade and Kusanagi keep their S1/S2 values in the S1 and S2 campaigns, or
   S3's everywhere (proposed)? The same question for the Penguin Beak (S3: male only; S1: anyone, can't be
   unequipped).
2. **S1's counter bonus** (stat effect 20 on 167 weapons, and a base of 3): S3's rule (none), or an option for the S1
   campaign? (`SAVE_FORMAT.md` question 2.)
3. **The S1 and S2 items get new ids from 0x12C** rather than SF3X's 0x1D0 and 0x1E0. Is that right? The S1 and S2
   scene C then changes 29 literals to named constants.
4. **Character ids, plan A** (60 reserved, characters 61-100) or plan B (free 60)?
5. **The bound Orb and the bound Thunder Wand** stay items of their own, beside S3's Elbesem Orb and Thunder Wand. Is
   that right? The Orb must survive Zero's transfers; the decision of 13 Oct 2026 applies.
6. **SF3X's test items** (Test Blade, Test Herb at 300-301) are not carried over. Any project items to reserve ids for
   now (Canes, Orbs, Scrolls)?
