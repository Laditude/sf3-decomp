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
| 4. The record (STATUS / MAGIC / ITEM) | done | this commit |
| 5. "Met so far" (battle-won flags) | to do | |

Baselines for the switch-off checks: the 13 HQ scene files built from HEAD before any edit, default and packed, in
`Work/tmp/bestiary/base_default` and `base_packed` (HEAD in `base_head.txt`).

## Design

### The pieces

- **The HQ scenes** (13 files on S3HONJ.MPD with the bookcase: X1ASPI_H, X1BEERJI, X1DLMA2J, X1DLMA_J, X1DST_J,
  X1FUTT_J, X1GL_J, X1HOW_J, X1LEMO1J, X1LEMO2J, X1LEMO3J, X1MAYA_J, X1OHRA_J; 25 talk tables). The bookcase is two
  cells of the event grid, (28, 29) and (29, 29), type 3 id 15 (byte 0x3F). X008's A press looks 64 units (two cells)
  ahead of the leader (`x008_search`) and takes the scene's first talk entry of kind 3, id 15 whose facing check holds
  (`x008_event_find`: key bit 11 set: the leader's angle within 0x17FF of bits 12-15). Every HQ table's entry 0 is the
  bookcase's front, `{0x0003, 0x080F, 0xFFFF, handler}`: facing 0 (looking +z), the scene's records question (X025).
  The back is looked at from z 31 facing 0x8000. The tables are packed back to back (no room for an entry), so with
  the switch on each table's entry 0 takes any facing (`DATA_AT` on its `who`: 0x000F) and the scene's handler sorts
  the facing out first (`HQ_BOOK_SIDE()`, `decomp/include/hq_bestiary.h`): front, the original records question;
  back, the Bestiary; a side, the field menu as the original opens it when nothing is found (X008's region word 2).
  X1DLMA2J and X1DLMA_J share their handler in `lib_scnpipe.c`: a library may not test a switch (the builder can't
  rebuild "just" a library's files), so both files take it as an own function (scenes.py: an own function replaces
  the library copy at its address).
- **The overlay**: `decomp/s3/bestiary.c`, linked at 0x06078000 (the overlay slot the HQ's X025 / X026 use) by
  `tools/decomp/bestiary_build.py`, with the data block from the data tool after the code. It goes on the disc in
  place of **X004.BIN** (file 0x1C7, 12,464 bytes; dead: nothing loads it, MODULES.md), padded to that size, so the
  disc's layout is unchanged. The HQ handler loads it (`s1st_load_file(0x1C7, 0x06078000)`) and calls 0x06078000.
- **RAM**: the overlay's file and its working buffers live in 0x06078000-0x0607FFFF only while it is open (X013 is
  resident from 0x06080000 in the field: not touched). No resident RAM is used (`docs/RAM_SLACK.md` unchanged): "met"
  is worked out from the save's flags each time the Bestiary opens.
- **The bookcase's back** (S3HONJ.MPD): its polygon 1 (normal -z, vertices 4 5 6 7, texture 31: the 48 x 32 panel the
  sides share) takes the front's books (texture 30) with the vertex order 6 5 4 7 (texture as drawn, shelves level).
  Made at build time from the player's disc (`tools/data/bestiary.py mpd`), the builder puts it on the image
  (`decomp_image.py --file S3HONJ.MPD=...`).

### Data, and where it is read

| What | From | When |
|---|---|---|
| Stats, spells, items, the drop, resistances, movement type | X019's monster rows (file 0x1D5, 0x4C bytes each from file offset 0xEB0): the two sectors holding the row read on selection | run time |
| Creature categories (WEAK TO) | X013's lists at 0x06086C98 / CB8 / CDC / CF8 (u8 ids, 0-ended; X013 is resident in the field) | run time |
| "Arrows" | movement types 5 and 6 (X013's kind-4 bonus) | run time |
| Names, spell / item / special names, descriptions | the scene's text bank (shared part: monsters 0x648 + id, spells 0x4D2, items 0x51C, specials 0x71B, types 0x81B, spell text 0x35C, item text 0x3A6) | run time |
| Portrait | X017's FACE64M groups (`x017_npc_face`'s list at 0x0608E8C8), drawn by X017 export 7 | run time |
| Sprite portrait, walk | the monster's sheet (X005 export 39's sprite id; X007's tables of {sector, size / 16} at 0x0605CCE0 HUD figures (ENEMY.CHP, 0xC3) and 0x0605CFE0 map sets (ENEMYS.CHP, 0xC4), read from X007.BIN's sectors 16-17), its first sector and the frames read on selection | run time |
| Chapters, their entries in level order, each entry's battles | the data tool, from the placement tables (`Work/data/merged/battle_units.csv`, `battle_extra_sets.csv`), the scene table (battle ids), the monster rows (levels) and the title cards | build time |

Movement names ("keep the data's movement names") and the WEAK TO words are the overlay's own ASCII strings (X003
export 16 draws them in the bank's font, which has Latin upper and lower case on the JP disc too).

### Chapters (the title cards)

`sc_title_card(n, end)` (lib_town3.c; 15 copies) shows "Chapter n" (end 0) or its end card (end 1). The end cards
and the battle each follows (the battle whose win warps into the card's scene, warps.csv): chapter 1 ends after
battle 304 (X1DESUTO), 2 after 308 (X1BARRIE), 3 after 310 (X1Z_AS: reached through Aspia's scenes, not from a battle;
the story order places it after battle 310 and before chapter 4's card in X1S3C4OP, which leads to battle 311), 4
after 317 (X1FED97), 5 after 322 (X1SNRK00), 6 after 327 (X1LEMON); chapter 7 (X1LECHA) the rest, the Ruins of the
Wise (330-339) included. Battle 301 comes before chapter 1's card (X1HNEND2) and is listed in chapter 1.

### "Met so far" (16 Nov 2026, the user)

A monster counts as met when a battle it is placed in has been won: the battle-won flags the save already keeps
(0x380 + battle id, set by X007 on victory). Each entry of the data block carries the battles (ids) it is placed in,
reinforcements included (every placement table and front, the battle's extra monster sets); the overlay tests their
flags with X002 export 12. Nothing new goes into the save.

## Limits

- `OPT_WIDE_MONSTER_IDS`: the Bestiary lists the disc's own (legacy) monster ids from the disc's placement tables, and
  names them by message 0x648 + id from the bank. A battle bank's wide types (ids past 255) are not listed: their names
  outside battle need the permanent name copy (`docs/WIDE_MONSTER_IDS.md` phase 6).
