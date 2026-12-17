# The HQ Bestiary (switch `OPT_HQ_BESTIARY`)

The catalog item `tools/builder/catalog/tweaks/headquarters/hq-bestiary.json` (a Tweak: off by default, in no preset).
The design is the user's, final as of 16 Nov 2026 (the item's `x-decided`; mockups `Work/analysis/mockups_2026-11-16a`,
layout A, with the record pages of rounds 3-4 and the walk panel of round 6). This file is the build's plan, its
facts and its state, so that a fresh session can carry on.

## Where we are / next

| Part | State | Commit |
|---|---|---|
| 1. The data tool (`tools/data/bestiary.py`) | done | 2479be7 |
| 2. The bookcase: its back's books (S3HONJ.MPD), the HQ scenes' examine event, the switch, the overlay's build (`tools/decomp/bestiary_build.py`, an empty overlay), the builder's step (`recipes.build_bestiary`) | done | 4b4b1a8 |
| 3. The screen (overlay `decomp/s3/bestiary.c`: the list, the page, the pictures) | done | 0771d15 |
| 4. The record (STATUS / MAGIC / ITEM) | done | e2b611f |
| 5. "Met so far" (battle-won flags) and its test (`emu/bestiary_test.py`); the catalog item available, README row, ENGINE_NOTES | done | 7d040aa |
| 6. Earth on the main page between Wind and Light (the record's MAGIC order; the user, 16 Nov; shots in `Work/analysis/bestiary_all_games_2026-11-16`) | done | 2d097eb |
| 7. S1 (the user, 16 Nov: "the Bestiary for all games"): the data tool per scenario (`--scenario S1/S2/PD`), S1's lists made | done | 8931e3a |
| 7b. S1's way in (the user, 16 Nov: "place a bookcase with bestiary on the back in the same place as it is in S3"): S3's bookcase put into S1's HQ map at S3's cells in place of two crates, its back opening the Bestiary through X008 (S1's talk tables have no entry for it); `banks_build.py` adds S1's own Bestiary file and the map; Definitive S1 built and tested (below, "S1") | done | aa6c3f8 and the commit "HQ Bestiary, S1: Definitive S1 built and tested" |
| 7c. S1 (the user, 16 Nov, verbatim below, "S1"): the bookcase's front opens the Bestiary too (until S1 has records); S1's chapters in alphabetical order (`--order`, S1's default); every S1 monster checked against the placement tables and the scene C (no list change: the 35 rows no battle places were never listed) | done | 1101672 and the commit "HQ Bestiary, S1: the front and the alphabetical lists tested ..." |
| 7d. Every scenario's chapters alphabetical (the user, 17 Nov 2026, verbatim: "Move to alphabetical"): `--order name` the default for S3, S2 and the PD too (below, "Alphabetical") | done | the commit "HQ Bestiary: every scenario's chapters alphabetical ..." |
| 8. S2 (Definitive S2, on S3's engine): its 13 HQ scenes, its block and map, the bank's swap (`banks_build.py`), the overlay's bank alias pairs and its two internal calls placed per build; tested (below, "S2") | done | 06075c9 |
| 9. The PD: its list made (`--scenario PD`); no HQ: **the user's design call** (below, "The PD"); the PD Standalone doesn't boot yet | list done, the way in waits | the commit "HQ Bestiary for all games, the PD ..." |

Built and tested on S3 (16 Nov 2026): the results are in `decomp/README.md`'s `HQ_BESTIARY` row, the screens against
the mockups in `Work/analysis/bestiary_build_2026-11-16/index.html`.

Next:
- The PD's way in, once the user has chosen (below; the user, 16 Nov: "Leave PD for now").
- Definitive S2's image with the switch through the whole scenario pipeline: `banks_build.py` (`copy`, `new modules
  --opt`, `relink`, `new S2 --opt`, `banks`, `image`, each with `--switches ...,HQ_BESTIARY --scenario S2`); `banks`
  stops today on the X007 room with the Definitive set (SCENARIO_BANKS.md 14), not on the Bestiary.
- The Bestiary Trackers mod: built 9 Dec 2026, see "Bestiary Trackers" below.
- The X003 element pool (256 in the field) has about 40 left on the main screen with the JP names; with the
  translation's longer names check it again (a 9-row list of long names is the largest user; Definitive S2's English
  names drew in full on the pages tested, not measured).

How to rebuild and test (scratch outputs under `Work/tmp/bestiary`):
1. `python -I tools/data/bestiary.py` (the block, `Work/decomp_build/S3/bestiary/`); `python -I tools/data/bestiary.py
   mpd --out DIR` (the map).
2. `python -I tools/decomp/bestiary_build.py --out DIR` (X004.BIN, its map and ELF).
3. The 13 HQ scene files: `SCENES_OUT=DIR SCENES_PACK=1 HYBRID_EXTRA_CFLAGS=-DOPT_HQ_BESTIARY=1 python -I
   tools/decomp/scenes.py build X1ASPI_H.BIN ...`.
4. An image: `python -I tools/decomp/decomp_image.py --out PREFIX --scenes DIR --file X004.BIN=... --file
   S3HONJ.MPD=...` (the builder does 1-4 itself when the item is chosen).
5. `python -I emu/bestiary_test.py game IMAGE.cue OUT [--enter] [--won 0x53,...]` and `states`.

S2 (scratch `Work/tmp/bestiary2`): `tools/data/bestiary.py --scenario S2` (and `mpd --scenario S2 --src` the port's
`_2M0129.MPD`); `bestiary_build.py --data ... --modules Work/banks/new_opt/relinked`; the 13 scene files with
`OPT_SCENARIO_BANKS` need a banks copy (`banks_build.py copy --scenario S2 --copy NAME`, then its `scenes.py --disc S2
build` with `HYBRID_EXTRA_CFLAGS="-DOPT_SCENARIO_BANKS=1 -DOPT_HQ_BESTIARY=1"`, `SCENES_CACHE=Work/banks/cache`); the
test: `bestiary_test.py game IMAGE.cue OUT --scenario S2 --scene 51:0 --cart 4mb --build DIR --state
Work/banks/test/s2k/after201.state`. Baselines: `Work/tmp/bestiary2/s2_base_*` (no banks) and `bk_base_*` (banks), HEAD
2d097eb.

Baselines for the switch-off checks: the 13 HQ scene files built from HEAD 09a7dd1 before any edit, default and packed,
in `Work/tmp/bestiary/base_default` and `base_packed`.

## Design

### The pieces

- **The HQ scenes** (13 files on S3HONJ.MPD with the bookcase: X1ASPI_H, X1BEERJI, X1DLMA2J, X1DLMA_J, X1DST_J,
  X1FUTT_J, X1GL_J, X1HOW_J, X1LEMO1J, X1LEMO2J, X1LEMO3J, X1MAYA_J, X1OHRA_J; 25 talk tables). The bookcase is two
  cells of the event grid, (28, 29) and (29, 29), type 3 id 15 (byte 0x3F). X008's examine (C, Saturn's 0x0200;
  A is the field menu) looks at the cell 32 units ahead of the leader (`x008_search`) and takes the scene's first talk
  entry of kind 3, id 15 whose facing check holds (`x008_event_find`: key bit 11 set: the leader's angle within 0x17FF
  of bits 12-15). Every HQ table's entry 0 is the bookcase's front, `{0x0003, 0x080F, 0xFFFF, handler}`: facing 0
  (looking +z) from z 896-927, the scene's records question (X025). The back is looked at from z 960-991 facing 0x8000.
  The tables are packed back to back (no room for an entry), so with the switch on each table's entry 0 takes any
  facing (`DATA_AT` on its `who`: 0x000F) and the scene's handler sorts the facing out first (`HQ_BOOK_SIDE()`,
  `decomp/include/hq_bestiary.h`): front, the original records question; back, the Bestiary; a side, the field menu
  as the original opens it when nothing is found (X008's region word 2, a frame later). X1DLMA2J and X1DLMA_J share
  their handler in `lib_scnpipe.c`: a library may not test a switch (the builder can't rebuild "just" a library's
  files), so both files take it as an own function (scenes.py: an own function replaces the library copy at its
  address; the off builds stay byte-identical).
- **The overlay**: `decomp/s3/bestiary.c`, linked at 0x06078000 (the overlay slot the HQ's X025 / X026 use) by
  `tools/decomp/bestiary_build.py`, with the data block from the data tool after the code. It goes on the disc in
  place of **X004.BIN** (file 0x1C7, 12,464 bytes; dead: nothing loads it, MODULES.md), padded to that size, so the
  disc's layout is unchanged. The HQ handler loads it (`s1st_load_file(0x1C7, 0x06078000)`) and calls 0x06078000.
  Size (16 Nov 2026): 9,828 bytes (code 8,752, constants 620, the block 456), 2,636 free; with S2's block (508) 9,880.
- **RAM** (`decomp/include/bestiary.h`): the file, then its state (.bss, 2,236 bytes, to about 0x0607AED4), then the
  entries' table (each entry's X019 row and its two sheets' {sector, size}: 84 bytes, 113 entries), then a sheet's
  first sector (0x0607E800) and a frame's sectors (0x0607F000-0x0607FFFF); all only while it is open. X013 is resident
  from 0x06080000 in the field: not touched. No resident RAM is used (`docs/RAM_SLACK.md` unchanged): "met" is worked
  out from the save's flags each time the Bestiary opens.
- **The bookcase's back** (S3HONJ.MPD): its polygon 1 (normal -z, vertices 4 5 6 7, texture 31: the 48 x 32 panel the
  sides share) takes the front's books (texture 30) with the vertex order 6 5 4 7 (texture as drawn, shelves level),
  in the model's 8 attribute sets. Made at build time from the player's disc (`tools/data/bestiary.py mpd`), the
  builder puts it on the image (`decomp_image.py --file S3HONJ.MPD=...`).

### Data, and where it is read

| What | From | When |
|---|---|---|
| Stats, spells, items, the drop, resistances, movement type | X019's monster rows (file 0x1D5, 0x4C bytes each from file offset 0xEB0), read in 6 KB parts | when it opens |
| Sprite sheets | X007's tables of {sector, size / 16} at 0x0605CCE0 (HUD figures, ENEMY.CHP 0xC3) and 0x0605CFE0 (map sets, ENEMYS.CHP 0xC4), from X007.BIN's sectors 15-17, by X005's alias pairs (0x06041824; the disc's: WIDE_MONSTER_IDS' look rows are battle-only), or a scenario bank's own (its X007 build's battle block at file offset 0x7F00) | when it opens |
| The walk, the sprite portrait | the sheet's first sector (entry, scripts, frame table) and each frame's sectors | when the cursor rests |
| Creature categories (WEAK TO) | X013's lists at 0x06086C98 / CB8 / CDC / CF8 (u8 ids, 0-ended; X013 is resident in the field) | the record |
| "Arrows" | movement types 5 and 6 (X013's kind-4 bonus) | the record |
| Names, spell / item / special names, descriptions, the record's labels | the scene's text bank (shared part: monsters 0x648 + id, spells 0x4D2, items 0x51C, specials 0x71B, types 0x81B, spell text 0x35C, item text 0x3A6; tabs 0x99-0x9B, stats 0x9D-0xA2, 0xA8 MAGIC, 0xA9-0xAE the elements, 0xAF / 0xB0 / 0xB1, 0xBA power) | run time |
| Portrait | X017's FACE64M groups (`x017_npc_face`'s list at 0x0608E8C8), drawn by X017 export 7 | when the cursor rests |
| Spell levels' marks, icons | X017 (`x017_marks`, `x017_icon`), X021's icon tables, ITEM_CG.DAT at 0x002D0000 | run time |
| Chapters, their entries in name order (every scenario; `--order level` the earlier order), each entry's battles | the data tool, from the placement tables (`Work/data/merged/battle_units.csv`, `battle_extra_sets.csv`), the scene table (battle ids), the monster rows (levels, HP) and the title cards | build time |

Movement names ("keep the data's movement names"), the WEAK TO words and the mockups' headings are the overlay's own
ASCII strings (X003 export 16 draws them in the bank's font, which has Latin upper and lower case on the JP disc too).
The chapter arrows and the drop's d are characters of the overlay's own made by X003's glyph maker (the JP font has no
arrows).

### Chapters (the title cards)

`sc_title_card(n, end)` (lib_town3.c; 15 copies) shows "Chapter n" (end 0) or its end card (end 1). The end cards
and the battle each follows (the battle whose win warps into the card's scene, warps.csv): chapter 1 ends after
battle 304 (X1DESUTO), 2 after 308 (X1BARRIE), 3 after 310 (X1Z_AS: reached through Aspia's scenes, not from a battle;
the story order places it after battle 310 and before chapter 4's card in X1S3C4OP, which leads to battle 311), 4
after 317 (X1FED97), 5 after 322 (X1SNRK00), 6 after 327 (X1LEMON); chapter 7 (X1LECHA) the rest, the Ruins of the
Wise (330-339) included. Battle 301 comes before chapter 1's card (X1HNEND2) and is listed in chapter 1. Entries per
chapter: 11, 15, 10, 27, 13, 16, 20.

### "Met so far" (16 Nov 2026, the user)

A monster counts as met when a battle it is placed in has been won: the battle-won flags the save already keeps
(0x380 + battle id, set by X007 on victory). Each entry of the data block carries the battles (ids) it is placed in,
reinforcements included (every placement table and front, the battle's extra monster sets); the overlay tests their
flags with X002 export 12 when it opens. Nothing new goes into the save: the overlay writes no flag and no save byte,
and keeps nothing after it closes. `emu/bestiary_test.py` compares the overlay's array with the flags' answer.

### The screens

Main (round 10, layout A): the list (9 rows, X003's box cursor, ????? in grey 15 skipped, left / right the chapter
round the ends), the name and Lv, the portrait or the sprite portrait, the walk (the map sheet's walk script, up to 4
frames in one texture, its frames' times), the stats, Magic (spells 30 apart, centred by count, the level digit at the
icon's bottom right; a spell the disc leaves without a picture, 2 colours at most, gets the placeholder: a dark tile,
a grey edge, a ?), Equipment (slots 236 / 261 / 286: the weapon, the accessory, the drop when it isn't worn; the d on
the drop), the resistances (the element spells' icons: Blaze, Freeze, Spark, Tornado, Golem's, Shining, Soul Steal:
Earth between Wind and Light as on the record's MAGIC row, the user, 16 Nov). With POISON_ELEMENT (7 Dec 2026, the owner's
round 95, 2A) an eighth column, Poison (the row's +0x13), under the Poison element icon (the text bank's icon block: the
status page's; the word "Psn" without it): eight columns of 38 from x 8; and the record's MAGIC row an eighth word "Psn".
The record (A or C): portrait, movement type, WEAK TO (up to 3), the page, the tabs, the description line; left /
right the tabs, up / down the spell or item, B back. X003's shading darkens RGB sprites on a whole line between shaded
windows, so the windows on the pictures' lines are kind 2 with the body drawn as two half-transparent polygons.

## The other scenarios (16 Nov 2026, the user: "the Bestiary for all games")

The overlay is the same for every scenario: what differs is each scenario's HQ (the way in), its data block (its own
monster ids, battle ids and title cards) and how its file reaches the disc. `tools/data/bestiary.py --scenario S` makes
each block from the scenario's own tables (Work/data/<S>, the merged placement tables, its scene files' title-card
calls), into Work/decomp_build/<S>/bestiary. The chapter rule is S3's, with three cases S3 doesn't have: a card shown in
a battle's own file ends its chapter after that battle (S1 105 and 124, S2 215); a card no battle warps into is
followed back through the warps into scenes without a battle (S2's chapter 4: X1UMI <- X1HNSN01 <- battle 220); and a
battle file with several ids (S2's Ruins: X1BTL230 is battles 230-236, X1BTL237 237-239) gives its monsters every id,
through the engine's own swaps by battle id where the scenario has them (`monster_swaps`: S2's X012 places other
monsters for X1BTL230's 23 and 19 on floors 231-236, S2_BATTLE_RULES.md case A; read from the scenario's X012 at the
tables the port uses, port_scenes.py `SOURCES`).
S3's block, listing and map are byte-identical to the S3-only tool's.

The overlay needs two functions no export reaches (X003's glyph maker 0x06038CA8, X017's icon 0x0608A28C): the
scenario builds' relinked modules move every function, and the original's places crashed Definitive S2's first run
(an illegal instruction). `bestiary_build.py --modules` takes their places from the image's module builds (a packed
set's manifest, a relinked set's maps); the S3 builder passes its merged or packed folder (both keep them in place
today: the S3 overlay is unchanged). Its X007 read is sectors 15-17 now (6 KB), so that a bank's battle block (its
own alias pairs, banks.h `BankBattle`; X008 holds that place in the field) is read from the bank's X007: without one
(S3) the pairs are X005's, as before.

### S2: the HQ is S3's (built, Definitive S2)

S2HONJ.MPD has S3's bookcase at the same cells (ENGINE_NOTES "The other scenarios' HQs"); its 13 HQ scenes
(X1S_WJI, X12BALJI, X1DUSJI, X1LINE_H, X1ANAJI, X1STAJI, X1ELBEJI, X1S_WJI5, X1S_EJI, X1AIROJI, X1SWA_JI, X1STJI,
X1BLANJI; 24 bookcase entries in their tables, 20 with the facing check) ask "Will you consult the biographical encyclopedia?" from the front. With
`OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS` (S2's scene C runs only on S3's engine; the Bestiary's S2 file comes through
the bank) each bookcase entry's who goes to 0x000F (`DATA_AT`, wherever it is in its table) and the handler starts
with `HQ_BOOK_SIDE()`; X1DUSJI's and X1ELBEJI's entries take any facing on the disc, so theirs is `HQ_BOOK_BACK()`
(the back the Bestiary, the front and sides the question as before). X1S_WJI and X1BLANJI take the scene library's
shared handler as their own function (as X1DLMA2J / X1DLMA_J). `banks_build.py banks` with the switch (S2 only)
makes the S2 block, `_S2X004.BIN` (the overlay with it, placed after every other file so no id moves) and the bank's
swap of file 0x1C7 to it (13 swaps of 16), and the port's S2HONJ.MPD (`_2M0129.MPD`) with the bookcase's back showing
books; `image` puts both on the disc.

S2's lists: 6 chapters (cards end them after battles 205, 209, 215, 220, 224), 20 / 12 / 18 / 28 / 17 / 26 entries.
The Ruins' floors list each floor's own monsters (16 Nov 2026, evening; until then the tool gave every floor battle
230's Scaven and Zombie): 230 Zombie and Scaven, 231 Succubus and Skeleton, 232 Hell Hound and Scissor Crab, 233
Harpy and Hell Hound, 234 Queen Worm and Hydra, 235 Wyvern and Blood Born, 236 Cerberus and Minotaur, as the S2 disc
and Definitive S2 place them (S2_BATTLE_RULES.md section 5: the port's per-floor copies of X1BTL230; both engines
checked in Beetle). All of them are met earlier in the story, so the entries and chapters stay (the same 506 bytes);
only their battle lists change (Scaven and Zombie lose 231-236, eleven monsters gain their floor, Cerberus's first
battle is now 236). The S3, S1 and PD blocks, listings and json are byte-identical to before. No image was rebuilt
for it: a Definitive S2 build with `HQ_BESTIARY` takes the new block at its next `banks` step. "Water" (battle 218,
HP 1) is listed by the rule (a battlefield entity with stats, as Walcuray).

Tested (16 Nov 2026; shots in `Work/analysis/bestiary_all_games_2026-11-16`): switch off, the 13 files byte-identical
to HEAD's, default and packed, with and without `OPT_SCENARIO_BANKS`; on, packed, nothing kept original. Beetle, the
14 Nov Definitive S2 image (`Work/banks/images/s2k`, needs the cartridge) with the files patched in (the scene X1S_WJI,
the map, and the S2 overlay in X004.BIN's place, standing in for the bank's swap; built for that image's relinked X003 /
X017): the s2k test run's state after battle 201 (`Work/banks/test/s2k/after201.state`, real play), scene row 51 asked
for from it (SYNTHETIC), the back examined: chapter 1 shows the 4 monsters of battle 201, the game's array equals the
flags' answer; with battles 202-220 and 230 set by hand (SYNTHETIC): chapters 1-4 all met, 5-6 none, equal. The front
still asks its question. `banks` itself can't run with today's relinked modules (the X007 room), so its Bestiary step
was run alone (the file's id after every other, the same ids for the rest as without the switch, the swap, the map).

### S1: S3's bookcase put in (built, Definitive S1)

The user (16 Nov 2026): "place a bookcase with bestiary on the back in the same place as it is in S3. Leave PD for now."

S1's HQ map (HONJIN.MPD, its 8 HQ scenes: X1JIN01, X1STRI_H, X1OBAJIN, X1RAIL_H, X1RINJIN, X1ASPI_H, X1OBHONJ,
X1MARO_H) is S3's HQ room without the bookcase: the same walls (S2HONJ's exactly), exits, floor and entry point. Where
S3's bookcase stands, cells (28, 29) and (29, 29), S1 has two crates, inside the same wall outline (x 900-964, z
926-964) that holds S3's bookcase: S2 and S3 replaced those two crates with it (ENGINE_NOTES "S1's HQ room is S3's
without the bookcase"; top-down: `Work/analysis/bestiary_s1_2026-11-16/map_topdown_s3_s1_s1new.png`). So the bookcase
goes there, in their place; no other place was considered.

- **The map** (`tools/data/bestiary.py mpd --scenario S1 --src <the port's _SM00AF.MPD>`, `s1_hq_map`): S3's bookcase
  read from the S3 disc's S3HONJ.MPD (every Definitive build has it; `--donor` another S3 image), its back patched
  with the books as S3's and S2's: its textures 30-32 after S1's 21-29 in chunk 7 and chunks 8-10 from id 33 (the four
  chunks come out byte-identical to S2HONJ.MPD's, Sega's own S2 edit of this map); its model (8 PDATA records sharing
  8 points and 5 polygons, 8 attribute sets: 836 bytes) after the file's last chunk (the map is read in place at
  0x00290000, as chunk 1's own PDATAs); the first crate's instance (38) the bookcase at S3's place (928, 0, 944), the
  second's (39) hidden by its first PDATA pointer's top bit (X006 skips it), so no instance number moves; the two
  cells event 0xCF. The walls are unchanged (they already fit it). 136,548 -> 142,652 bytes, to 0x002B2D3C (below
  ITEM_CG.DAT at 0x002D0000).
- **The way in**: S1's 8 HQ scenes have no bookcase entry in their 21 talk tables (packed back to back, no room; the
  packed S1 files' free parts are 52 bytes at most, too few for a handler and a table copy per file), and S1 has no
  records to ask about from the front. So the cells take an event type no map of the four discs uses, 12
  (`hq_bestiary.h` HQB_CELL_TYPE), and X008 handles it itself with OPT_HQ_BESTIARY and OPT_SCENARIO_BANKS:
  `x008_search` takes a type-12 cell when the leader faces 0x8000 (from behind, as the S2 and S3 backs), and
  `x008_examine` then opens the Bestiary (HQB_OPEN: X004's id, which S1's bank swaps for its own file). The sides find
  nothing: the field menu opens, as at S3's sides. **The front opens the Bestiary too** (16 Nov 2026, the user,
  verbatim: "S1 should open the records, but I understand that's a bit more involved. I still have to do the new
  bookcase format and I don't know what flags determine when people appear in the bookcase, or how that appearance is
  triggered even. Until that's done, open the bestiary."): `x008_search` takes the cell facing 0 as well as 0x8000
  (until then the front found nothing and the field menu opened). S1 has no records (X025 is S2's, S3's and the PD's;
  how S3's records appear: `Work/analysis/s3_bookcase_records_2026-11-16.md`). No S1 scene file changes. With the
  switch off, or HQ_BESTIARY without the banks option (the S3 builder), X008 is byte-identical (preprocessed: with no
  switch, HQ_BESTIARY alone, the banks option alone, the 58 Definitive switches with the banks option, and the 58 with
  HQ_BESTIARY; only HQ_BESTIARY with the banks option differs).
- **The files** (`banks_build.py banks` with the switch, as S2): S1's block (`--scenario S1`), `_S1X004.BIN` (the
  overlay with it, built for the relinked modules' places, the id after every other file) swapped for file 0x1C7 (the
  bank's 13th swap of 16), and the map in place of the port's `_SM00AF.MPD` (plan.json `port_files`); `image` puts both
  on the disc.

S1's lists (`--scenario S1`): 6 chapters (the cards end them after battles 105, 110, 115, 120, 124), 16 / 17 / 20 / 18 /
11 / 24 entries. Its battle ids 0x79-0x7B (X1BTL113's second id, X1BTL198, X1BTL199) are listed as ids.

**Alphabetical** (16 Nov 2026, the user, verbatim: "Chapter lists should be ordered alphabetically."): the data tool's
`--order level|name` orders a chapter's entries by level (as before) or by the name the Bestiary shows (case ignored;
the same name, as Masked Monk's, Refugee's and Thief's rows, then as the level order). S1's default is `name`, the
others' `level`, so the builder's S1 block comes alphabetical and S3's, S2's and the PD's blocks, listings and json
stay byte-identical; `--scenario S1 --order level` gives the earlier S1 block byte for byte. Same entries, same 468
bytes; only the order within each chapter moves.

**Every scenario alphabetical** (17 Nov 2026, the user, verbatim: "Move to alphabetical"): `name` is now every
scenario's default (S3, S2 and the PD as S1), so the builder's and `banks_build.py`'s blocks come alphabetical; `--order
level` gives each scenario's earlier block byte for byte. Checked against the tool before the change (scratch
`Work/tmp/s2round3/best_*`): S1's block, listing and json byte-identical; S3 456 bytes (11/15/10/27/13/16/20), S2 506
(20/12/18/28/17/26), the PD 106 (32): the same entries in each chapter with the same battles, the same sizes, the
chapter ends and title cards the same, only the order within each chapter moves (108, 115 and 31 entries in another
place), each chapter in name order (case ignored). The names are monsters.csv's (message monsters + id of the scenario's
disc); the port's S1 text banks hold the same names at 0x648 + id, the message the overlay draws (40 banks of
Work/port/S1bank/mod checked, 142 names each: no difference).

**Level 0** (16 Nov 2026, the user, verbatim: "I think a lot of the level 0 monsters are unused, so if you can parse the
monster table against the deployment tables, you should be able to determine which can be dropped. Any left over would
be labelled level 0 rather than a dash."): every S1 monster row checked against every placement table of the 35 battle
files with a battle id (tables 1 and 4, every slot, reinforcements and second fronts included) and the S1 scene C (no
scene writes a monster id or makes a monster outside the tables; S1's X012 swaps none by battle: ENGINE_NOTES "S1 makes
its monsters from the placement tables only"). S1's table has 35 level-0 rows: **30 are placed by no battle** and were
never listed (the tool lists placed monsters only): 0x00 and 0x8D (empty rows) and 28 placeholder rows of HP 20
(0x03 Gladiator, 0x06 Pegasus Knight, 0x08 Horseman, 0x0A Black Knight, 0x0B White Knight, 0x0C Saint, 0x0E Giant
Armour, 0x10 Dragonewt, 0x17 Zombie, 0x18 Wolf Baron, 0x19 Clay Golem, 0x1B Durahan, 0x20 Mad Muscle, 0x22 Taros, 0x23
Brover, 0x24 Titan, 0x26 Slash Bat, 0x29 Arch Dragon, 0x2A Wyrm, 0x2B Dragon Knight, 0x2F Chimera, 0x33 Hell Sniper,
0x35 Chariot, 0x36 Catapult, 0x3A Necromancer, 0x3B Demon Mage, 0x3F Monk, 0x41 Blue); the barrels (0x5F) are placed
and left out by the rule; **4 are placed and stay, shown "Lv 0"**: Bat 0x25 (battles 102-105, 0x7B), Saraband Knight
0x44 (battle 103's six knights, reinforcements with Commander 0x5D: group 1, arrival kind 4), Masked Monk 0x50 (101-103)
and 0x57 (101). Five rows of other levels are placed by no battle either and not listed: 0x01 Saraband Guard (Lv 1),
0x51 Masked Monk (Lv 6), 0x52 Masked Monk (Lv 3: only in X1BTL99, a copy of X1BTL103 that no scene row loads), 0x5B
(Lv 5: the id placement tables use for a guest character) and 0x73 Aspia Soldier (Lv 15). The overlay draws the level as
a number ("Lv 0"), never a dash.

Tested (17 Nov 2026; shots and logs in `Work/analysis/bestiary_s1_front_2026-11-17`):
- **The build.** Definitive S1 from a worktree of 1101672 through the whole pipeline (copy, layer, the option-off
  modules, `new modules --opt`, `relink` 34 of 34, `cart1st`, S3's scenes, `new S1 --opt`, `banks`, `image`). Every
  folder was the run's own (`BANKS_DIR`, `BANKS_NEW`, `BANKS_TMP`, `BANKS_CACHE` under `Work/tmp/bestiary3`), with
  s1book's 59 switches. The image is `Work/tmp/bestiary3/image` (needs the cartridge).
- **Against s1book.**
  - The 159 S1 scene files are byte-identical.
  - Of the relinked modules, X008 differs (this change) and so do X007 and X012 (0fdae9a and d569ac8, S2's battle
    rules).
  - `_S1X004.BIN` differs only inside its data block.
- **Play.** Beetle, the image's own play: boot, base, battles 101 and 102 won AI-led (tags s1best3, s1best3b), then
  the HQ's row 46 asked for (SYNTHETIC) and pad input only. Each pass started from the HQ as entered:
  - **front**: C loads S1's own file with its block; met equals the flags (chapter 1: 7 of 16); chapter 1 reads Bat
    (Lv 0), ?????, ?????, Domaric, Garosh, Impostor, Masked Monk, Masked Monk, Masked Priest;
  - **east side** (x 974, z 953, facing 0xD2B9): C opens the field menu; nothing is loaded at 0x06078000;
  - **back**: C opens the Bestiary as before, with met equal to the flags.
- **Every chapter.** With every S1 battle-won flag set by hand (SYNTHETIC), all six chapters show in name order, with
  met equal to the flags (106 of 106).

Tested (16 Nov 2026; shots and logs in `Work/analysis/bestiary_s1_2026-11-16`): Definitive S1 built through the whole
pipeline (SCENARIO_BANKS.md 14) with the 58 switches of the 16 Nov build plus HQ_BESTIARY, in a run's own folders
(`BANKS_OPT_OUT=new_opt_s1book`, `BANKS_FILES=Work/banks/bankfiles_s1book`, `--copy sf3sync_banks_new_s1book`, from a
worktree of aa6c3f8): `copy`, `new modules --opt`, `relink` (34 of 34; only X008 differs from the shared build's),
`cart1st`, `new S1 --opt` (the 159 files byte-identical to the shared build's: no S1 scene tests the switch), `banks`
(13 swaps; 1,620 directory entries of the table's 1,621), `image` -> `Work/banks/images/s1book` (needs the cartridge).
Beetle, the image's own play: power-on to S1's opening (`banks_s1test.py boot`, `base`), battles 101 and 102 won with
the force AI-led (each entered by a scene request, the tests' usual poke), then the HQ's row 46 asked for (SYNTHETIC);
in the HQ only pad input (scratch `Work/tmp/s1book/hq_check.py`): VDP1 draws the bookcase's three textures (found in
VDP1 VRAM by their bytes; one distorted sprite each in front and behind); pushed into it 60 frames the leader stops at z
917 in front (its wall 926) and 974 behind (964); C at the front opens the field menu and loads nothing (as built then;
the front opens the Bestiary since 1101672); C at the back
loads S1's own file at 0x06078000 with S1's block (6 chapters), its met array equal to the flags' answer (chapter 1: 7
of 16 met, the rest none; from the new game: none, equal). The same from the new game's state.
Not checked: S1's other 7 HQ scenes (the map and X008 are the same for all 8; only X1JIN01 was entered); a real walk
into the HQ through its door.

### The PD: no HQ (the user's design call)

The Premium Disc has no HQ and no field: its scenes are the Mode Select's (the main menu X1OPPREM, the Special Battles
on PD_MAP.MPD, the character viewer X1KANSHO, the illustrations, the movies, the sound test, the Scenario III backup
data). The PD Standalone (docs/PD_STANDALONE.md) is in phase 1 and doesn't boot yet, so nothing can be built or run on
it now. Its list (`--scenario PD`): the ten Special Battles' 32 monsters, Lv 16-99, one list (no title cards). Options:
1. **A Mode Select entry** ("Bestiary" on the main menu): the Special Battles' monsters, one list or a page per battle.
2. **In the character viewer**: a monster section beside the characters.
3. **No Bestiary on the PD.**
And with any of them, which monsters show: those of the Special Battles won (their won flags, 0x380 + 0x79-0x7F,
0x23-0x25: whether the PD's save keeps them is unproven), or all of them (a bonus disc's gallery). Note: the PD's
scene table gives Special Battles 1-3 the ids 0x79-0x7B, which are S1's too (S1's X1BTL113 second id, X1BTL198,
X1BTL199); SCENARIO_BANKS.md 2 lists the PD's as 0x23-0x28 and 0x7C-0x7F, so a combined Definitive needs those
checked before any "met" rule shares the flags.

## Limits

- `OPT_WIDE_MONSTER_IDS`: the Bestiary lists the disc's own (legacy) monster ids from the disc's placement tables, and
  names them by message 0x648 + id from the bank. A battle bank's wide types (ids past 255) are not listed: their names
  outside battle need the permanent name copy (`docs/WIDE_MONSTER_IDS.md` phase 6). The overlay builds the same with
  the switch on.
- `OPT_EXTENDED_SPECIALS` (16 Nov 2026): the ITEM page names a monster's specials by `SPEC_NAME_MSG` (a special past 255
  would be a mark X003 answers from the specials block). The rows it reads are the disc's X019 rows of the scenario's own
  monster ids, whose special bytes are that scenario's whole ids (all below 256), so the names are the same as without
  the switch (the overlay with the switch off is byte-identical). A monster whose specials are past 255 in the master
  table (S2's Tybalt, Flame Prison 0x100) has them only in the battle bank's column, with the master's low byte: the
  Bestiary shows the disc row's (S2's 0xC4) as before.
- S3, Definitive S2 and Definitive S1 (the PD: the user's call). In S1 the bookcase's front opens the Bestiary too, until
  S1 has records (the user's redesign of the bookcase, 16 Nov 2026). On the JP disc the game's words are Japanese and the
  mockups' own words English (code text).
- The order: every scenario's chapters alphabetical (the user: S1 on 16 Nov 2026, S3, S2 and the PD on 17 Nov 2026,
  "Move to alphabetical"); `--order level` makes the earlier level order.
- Definitive S2's WEAK TO reads X013's creature lists, which the S2 bank leaves as S3's (S3's ids): its battles use the
  same lists by id (MONSTER_BANKS.md), so the record shows what the engine does, not S2's own disc.
- Long translated names reach the list's right edge (S2's "Elbesem Temple Core").
- A four-digit HP touches its label (Walcuray's 2500).

## Bestiary Trackers (built 9 Dec 2026, fu3, branch bestiary-trackers; catalog `bestiary-trackers`, switch BESTIARY_TRACKERS)
The owner's rounds 37 and 40 (docs/DECISIONS.md): four counters per monster type, on the right half of the STATUS record: Damage Dealt
(the player's units to this type), Damage Taken (this type to the player's units), Defeated, and Losses (the names of the player's units it
has defeated; the first that fit, then "+n more"). BT1 b, BT2 a (overkill counts; only force members' blows; poison and healing are not hits),
BT3 a, BT4 a (caps 9,999 / 9,999 / 999), BT5 A (one record per scenario's own Bestiary list). Where it lives:
- decomp/include/bestiary_trackers.h: the state in the 4 MB cartridge (cart_map.h CART_BT, 0x227F0800, 6 KB): head 'BTRK', version 1, 339;
  a 14-byte record per listed id (S3's 112, S1's 106, S2's 121: bestiary_ids.h, generated by `tools/data/bestiary.py ids`), +0 dealt,
  +2 taken, +4 defeated, +6 an 8-byte bit string of the characters it defeated. Code in the cartridge code block (bt_hit, bt_rec).
- X013 `x013_snap_hp_add` (0x06081498), the one place every attack, counter, Cleave and spell hit takes HP from a unit (it changes the
  snapshot HP, the records follow): `x013_bt_note` sorts it by ACT_ATTACKER / unit (character 0-59 against monster above 127), checks the
  teams (x013_team 0 / 1) and the force nibble of flag byte chr >> 1, then calls bt_hit through CART_CALL with the monster id
  (U_CLASS of the record). A new game (X002) clears it; the unified save carries it as block 5 (save_unified.h su_bt, X039 helper
  0x060C5B30). The overlay (bestiary.c tracker_page, columns 188 / 312) draws it.
- Save size: the block is 4,746 bytes of data (4,754 resident). The X032 save buffer holds 25,368 bytes and the all-in-one's save with the
  block is 26,278 (main 44d68b07's campaign block, 2,652: ag2b's R7 merge): too big, so the builder refuses the item there (a 'bad' plan
  issue, msg.plan.trackers_buffer); the single-scenario builds fit (23,626 bytes, the builder's plan, 16 Dec 2026). At the R7 merge (ag2b,
  16 Dec 2026, the lead's BT-SHIP A) the item stays planned (the builder does not offer it) until a template can take its save, and
  default_off (as a Quality of life item it would otherwise be on in every Definitive and refuse it). Moving the file menu's buffer to the cartridge would lift it (an owner question in the handover).
  The format note: a block is {id, version, size}, a file without it (made before) loads as zero counters; SU_FORMAT stays 2.
- NOT proven on real hardware. emu/bestiary_trackers_sh2test.py (the C in sh2emu), emu/bt_play.py (real play).

