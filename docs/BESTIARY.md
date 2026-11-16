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
| 6. Earth on the main page between Wind and Light (the record's MAGIC order; the user, 16 Nov; shots in `Work/analysis/bestiary_all_games_2026-11-16`) | done | the commit "HQ Bestiary: Earth ..." |
| 7. S1 (the user, 16 Nov: "the Bestiary for all games"): the data tool per scenario (`--scenario S1/S2/PD`), S1's lists made; S1's HQ has no bookcase: **the user's design call** (below, "S1") | lists done, the way in waits | the commit "HQ Bestiary for all games, S1 ..." |
| 8. S2 | next | |
| 9. The PD | | |

Built and tested on S3 (16 Nov 2026): the results are in `decomp/README.md`'s `HQ_BESTIARY` row, the screens against
the mockups in `Work/analysis/bestiary_build_2026-11-16/index.html`.

Next:
- S2 (its HQ is S3's: the same bookcase at the same cells), then the PD (no HQ: the user's call).
- S1's way in, once the user has chosen (below).
- The Bestiary Trackers mod (the record's STATUS right half is kept empty for it; not asked for yet).
- The X003 element pool (256 in the field) has about 40 left on the main screen with the JP names; with the
  translation's longer names check it again (a 9-row list of long names is the largest user).

How to rebuild and test (scratch outputs under `Work/tmp/bestiary`):
1. `python -I tools/data/bestiary.py` (the block, `Work/decomp_build/S3/bestiary/`); `python -I tools/data/bestiary.py
   mpd --out DIR` (the map).
2. `python -I tools/decomp/bestiary_build.py --out DIR` (X004.BIN, its map and ELF).
3. The 13 HQ scene files: `SCENES_OUT=DIR SCENES_PACK=1 HYBRID_EXTRA_CFLAGS=-DOPT_HQ_BESTIARY=1 python -I
   tools/decomp/scenes.py build X1ASPI_H.BIN ...`.
4. An image: `python -I tools/decomp/decomp_image.py --out PREFIX --scenes DIR --file X004.BIN=... --file
   S3HONJ.MPD=...` (the builder does 1-4 itself when the item is chosen).
5. `python -I emu/bestiary_test.py game IMAGE.cue OUT [--enter] [--won 0x53,...]` and `states`.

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
  Size (16 Nov 2026): 9,744 bytes (code 8,668, constants 620, the block 456), 2,720 free.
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
| Sprite sheets | X007's tables of {sector, size / 16} at 0x0605CCE0 (HUD figures, ENEMY.CHP 0xC3) and 0x0605CFE0 (map sets, ENEMYS.CHP 0xC4), from X007.BIN's sectors 16-17, by X005's alias pairs (0x06041824; the disc's: WIDE_MONSTER_IDS' look rows are battle-only) | when it opens |
| The walk, the sprite portrait | the sheet's first sector (entry, scripts, frame table) and each frame's sectors | when the cursor rests |
| Creature categories (WEAK TO) | X013's lists at 0x06086C98 / CB8 / CDC / CF8 (u8 ids, 0-ended; X013 is resident in the field) | the record |
| "Arrows" | movement types 5 and 6 (X013's kind-4 bonus) | the record |
| Names, spell / item / special names, descriptions, the record's labels | the scene's text bank (shared part: monsters 0x648 + id, spells 0x4D2, items 0x51C, specials 0x71B, types 0x81B, spell text 0x35C, item text 0x3A6; tabs 0x99-0x9B, stats 0x9D-0xA2, 0xA8 MAGIC, 0xA9-0xAE the elements, 0xAF / 0xB0 / 0xB1, 0xBA power) | run time |
| Portrait | X017's FACE64M groups (`x017_npc_face`'s list at 0x0608E8C8), drawn by X017 export 7 | when the cursor rests |
| Spell levels' marks, icons | X017 (`x017_marks`, `x017_icon`), X021's icon tables, ITEM_CG.DAT at 0x002D0000 | run time |
| Chapters, their entries in level order, each entry's battles | the data tool, from the placement tables (`Work/data/merged/battle_units.csv`, `battle_extra_sets.csv`), the scene table (battle ids), the monster rows (levels, HP) and the title cards | build time |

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
Earth between Wind and Light as on the record's MAGIC row, the user, 16 Nov).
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
battle file with several ids (S2's Ruins: X1BTL230 is battles 230-236, X1BTL237 237-239) gives its monsters every id.
S3's block, listing and map are byte-identical to the S3-only tool's.

### S1: no bookcase (the user's design call)

S1's HQ map (HONJIN.MPD, its 8 HQ scenes: X1JIN01, X1STRI_H, X1OBAJIN, X1RAIL_H, X1RINJIN, X1ASPI_H, X1OBHONJ,
X1MARO_H) has no bookcase model and no bookcase cell; S1 has no records bookcase at all (X025 is S2's, S3's and the
PD's). Its only examine cell is (27, 32), type 4 id 1, which X1STRI_H's and X1ASPI_H's talk tables name. Options:
1. **Add S3's bookcase to S1's HQ**: its model (the 5 polygons and 3 textures, from the player's S3 disc, which every
   Definitive build reads) placed in HONJIN.MPD at a free spot, two event cells, and a talk entry in the 8 scenes'
   tables (packed back to back: each table needs room made); its back shows the books as in S2 and S3, and with no
   records to ask about, any side could open the Bestiary. The largest change (a map edit and 8 scene files).
2. **The existing examine spot** (27, 32) opens the Bestiary (in the scenes whose tables name it, after their own use;
   a talk entry where they don't).
3. **Another way in** for S1 only (an HQ person's menu, the field menu): a different design from the bookcase.
4. **No Bestiary in S1.**

S1's lists, ready for any of them (`--scenario S1`): 6 chapters (the cards end them after battles 105, 110, 115, 120,
124), 16 / 17 / 20 / 18 / 11 / 24 entries. Its battle ids 0x79-0x7B (X1BTL113's second id, X1BTL198, X1BTL199) are
listed as ids.

## Limits

- `OPT_WIDE_MONSTER_IDS`: the Bestiary lists the disc's own (legacy) monster ids from the disc's placement tables, and
  names them by message 0x648 + id from the bank. A battle bank's wide types (ids past 255) are not listed: their names
  outside battle need the permanent name copy (`docs/WIDE_MONSTER_IDS.md` phase 6). The overlay builds the same with
  the switch on.
- S3 only for now. On the JP disc the game's words are Japanese and the mockups' own words English (code text).
- A four-digit HP touches its label (Walcuray's 2500).
