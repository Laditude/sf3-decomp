# Save format for Definitive (design, step B1)

The user's decisions (11 Nov 2026, `STRUCTURE.md` §9):
- 100 characters, all with friendship (one byte per pair).
- A tighter save. Fields that change only on promotion (elemental bonuses, equippable weapon types, ...) and the
  names of non-hero characters come from the data files, not the save.

This file designs that save. It builds on the census in `SAVES_AND_CAPACITY.md` §3 and the record writers found in
the decomp's C (11 Nov 2026). Nothing is implemented yet.

**22 Nov 2026:** §11 is the one save design for every build (names, words, layouts, conversions, the content mark, the
extra blocks, the byte budget, the build order). It replaces §6-§7 where they differ.

**Three editions, later the same day** (the user, 11 Nov 2026):
- **Definitive Standalone:** S1 or S2 alone on the S3 engine, without the 4 MB cartridge.
- **Definitive:** S1-S3 and the PD on one disc, for hardware too. Extra characters, battles and content are options,
  and the builder warns when a choice needs the cartridge.
- **Enhanced:** for emulators; it pushes the limits.

The base Definitive likely keeps S3's 60 character slots and the original save format. **The 100 characters and the
compact save are one option, "Extra characters".** So the roster size is a build-time choice (§0). The Reference build
keeps the original format byte for byte in any case.

## 0. The two choices and what each costs

| Choice | Save format | Used by |
|---|---|---|
| **60 characters** | the original layout (§7's table), plus the campaign extension that any merged campaign needs | Reference, Definitive Standalone, base Definitive |
| **Extra characters: 61 to 100** (`CHAR_COUNT_EXTRA`, `registry_chars.h`) | the compact layout of §3 | the Definitive option (up to 100) |
| **Extra characters: up to 126** (the engine's maximum) | the compact layout of §3 | Enhanced (107 and up need the external backup cartridge for battle saves) |

**Save sizes** against one internal-memory file (29,548 bytes, 510 blocks). Updated 11 Nov 2026 (later) for the
user's decisions (§9): the compact record is now a **fixed 93 bytes** per character, battle data included, so the
character part of a save never depends on play.

| Choice | Field save | Blocks | Worst battle save | Blocks | Room left (worst) | Where it saves |
|---|---|---|---|---|---|---|
| 60, original layout (S3 alone) | 24,344 | 421 | 24,344 | 421 | 5,204 | internal memory |
| 60, original layout + campaign extension (3 banks' flags, resume points, per-force gold, 2 more depots) | 26,456 (*estimate*) | 457 | 26,456 | 457 | 3,092 | internal memory |
| *60, compact (for comparison, question 0)* | *10,776* | *187* | *21,336* | *369* | *8,212* | *internal memory* |
| 61, compact | 10,930 | 189 | 21,490 | 372 | 8,058 | internal memory |
| 80, compact | 14,036 | 243 | 24,596 | 425 | 4,952 | internal memory |
| 100, compact | 17,696 | 306 | 28,256 | 488 | 1,292 | internal memory (tight) |
| 126, compact | 23,052 | 398 | 33,612 | 581 | -4,064 | **external backup cartridge** (the worst battle save is 4,064 bytes too big) |

- **Which counts fit internal memory.** 60 (either layout), 61, 80 and 100 fit, in the field and in the worst battle.
  100 leaves only 1,292 bytes (22 blocks: the campaign block is still an estimate). The largest count that
  still fits is **106** (worst battle 29,432 bytes, 508 blocks); 107 and above need an **external backup cartridge**
  (512 KB, about 524,288 bytes: 126 characters leave 490,676 bytes spare). Only the worst battle save is too big at
  107 to 126: the 126-character field save (23,052 bytes) fits internal memory, so a player without the backup
  cartridge could save in the field but not mid-battle. The builder treats the worst battle save as the size.
- **Saves per empty internal memory** (510 blocks), for the field save: 2 up to 80 characters (2 x 243 blocks), 1 for
  100 and 126. A battle save takes 372 to 488 blocks, so only one fits.
- **Fixed size.** The character part is the same in the field and in battle. A field save has the same size in every
  game state (the user did not want a hardware player to find that a save "suddenly doesn't fit"). A battle save adds
  the battle's enemy records (176 bytes each, up to 60), so it varies with the battle: the table's worst case is the
  size to budget. Writing 60 enemy slots in every save would make that fixed as well (§10, point 6).
- **The original layout** is the same size in the field and in battle, because it always stores 60 monster records.
- **The compact layout** stores each character's record in full (including the battle data) and, in battle saves,
  the battle's enemies.
- **Formulas.** Compact field save = 3,396 + N/2 (nibbles) + N(N-1)/2 (friendship) + 93 N. Worst battle = that +
  60 x 176. Blocks = (bytes + 32) / 58, rounded up. `tools/builder/catalog.py` computes the same.
- **The merged item list fits both layouts.** The original 256-byte depot and deals tables hold 318 item nibbles
  (159 bytes) and S3's 22 byte counters (`ITEM_RARE_FIRST` moves from 150 to 159).

**RAM** (resident, beyond S3's own 60):

| Choice | Records (0xB0 each) | Friendship | Force nibbles | Total |
|---|---|---|---|---|
| 60 | 0 | 0 | 0 | 0 |
| 61 | 176 | 60 | 1 | 237 |
| 80 | 3,520 | 1,390 | 10 | 4,920 |
| 100 | 7,040 | 3,180 | 20 | 10,240 |

- **Cost per character.** Each character above 60 costs 176 bytes of record, plus a byte for each partner already
  there.
- **The campaign extension** is the same in both choices: about 2 KB of RAM for the inactive banks' flags and the
  extra depots.
- **Without the cartridge,** about 20 KB of work RAM is guaranteed free (`SAVES_AND_CAPACITY.md` §6). So 100
  characters take half of it: that is one of the choices the builder should flag.
- **Data files grow too,** loaded with X013 and X033: the pair growth rates (the same triangle, s8: 4,950 bytes for
  100) and the class rows (0x7B bytes per character and class).

**What the design has to meet:**
- **The size.** One internal-memory save is at most 29,548 bytes (`SAVES_AND_CAPACITY.md` §1). The 4 MB RAM
  cartridge has no backup memory (§6).
- **The source of truth.** The record stays 0xB0 bytes in RAM, because every module reads its offsets. Only the file
  changes.
- **Original saves.** Saves of the original S1, S2 and S3 discs can be imported (§7).

## 1. How each field was classified

**What the census tested.** `tools/sf3save.py` and a model of the rebuild were run on 114 distinct S3 saves of the
user's (`Work/incoming/saves_2026-11-02`: 108 S3, 123 S2 and 108 S1 files after removing duplicates; 6,732 initialised
character records). Results:
- **Class block.** The bytes copied from the class row equal the row in every record except three debug-edited saves
  (`Sc3-class1/2/3`).
- **Specials.** The specials rebuilt from the row and the weapon-skill levels match 6,732 of 6,732.
- **Recompute.** Every field `x002_recompute` writes matches, except +0xAB (below).

**What the C was checked for.** Every write to every record offset in the module C and the scene C of the four discs
(`decomp/s3/*.c`, `decomp/*/scenes`). In particular X002, X013, X032, X033/X031 (set-class, level-up, new game) and
X024 (the church). The finding:
- No item, event, scene or level-up writes a character's turns, regeneration, resistances, element row, movement type
  or weapon and accessory types. Only set-class does (X033 0x060785CC, X031 twin 0x0604CD90).
- No save load calls set-class or the recompute. `x002_load@0x0602B374` copies the regions verbatim.

**The kinds of field:**
- **kept:** it changes in play and nothing rebuilds it.
- **derived:** it is rebuilt on load from data (the class row, the start row, the item rows) or by the recompute.
- **name:** it comes from data, unless the character is a hero the player can rename (heroes only).
- **battle:** it matters only in a battle (or holds a status that can outlast one). **Always saved** in the
  character's fixed record (§3), at a fixed size, whether or not it is set (11 Nov 2026, the user). It used to be a
  sparse block written only when set.
- **zero:** never set for a character.

## 2. The 176-byte record, field by field

| Offset | Field | Kind | Rebuilt from / note |
|---|---|---|---|
| +0x00-+0x0E | name (12 used, +0x0E always 0) | name | Message 0x13A + id. The name entry offers characters **0, 20 and 7** (`x032_names_new_game@0x0608974C`): their names are saved (§3). The census was wrong to say only the hero |
| +0x0F | sex | derived | start row +3 (equal in every record). Rebuilt (user, 11 Nov) |
| +0x10-+0x18 | max HP (u16), max MP, level, attack, defence, agility, move, luck | kept | level-ups are random; items raise them (exports 57-63) |
| +0x19-+0x23 | turns, HP regen, MP regen, 8 resistances | kept | **Kept in the save (user, 11 Nov), for design freedom.** They were rebuilt from the class row (+0x5C-+0x66, set-class only); no play changes them, so the saved value equals the row today, but a mod may now give a character values the row doesn't. 11 bytes |
| +0x24-+0x29 | 3 spells {id, level} | kept | |
| +0x2A-+0x2B | weapon spell, its level | derived | recompute |
| +0x2C-+0x37 | weapon, accessory, 4 items (item words) | kept | |
| +0x38-+0x43 | weapon specials, 4 slots x 3 | derived | class row +0x4E + 3j + i for each i below the skill level of the weapon type in slot j (`x033_weapon_skill@0x06078E0C`). Holds only while each character's classes keep each weapon type in the same slot with the same specials, true on all four discs (question 6) |
| +0x44, +0x46, +0x48-+0x4D | monster fields (caster kind, never missed, gold, slot items) | zero | **Monster-record fields.** Monsters come from the monster table and are never saved; a character who fights as an enemy keeps their own character record, so they need no caster kind or dropped gold (user's note, 11 Nov) |
| +0x45 | AI and movement flags | battle | written into a character only when it takes a monster's place (S3 battle 324, S2 battle 229); always saved |
| +0x47 | monsters: reinforcement bits; S2's guest 32: the unit it escorts | kept | **S2's guest/escort byte** (user's note, 11 Nov): character 32 holds 30 in 112 saves (S2 history). Kept for every character |
| +0x4E-+0x61 | slow %, boost %, element row, movement type, AI class, AI weight, AI slots, weapon types (4), accessory types (4) | derived | class row +0x67-+0x7A. +0x52 (AI class) is zeroed at every battle and its only reader forces class 0 for characters, so the row's value is as good |
| +0x62-+0x71 | weapon skills 4 x {type, level, u16 points} | kept | types are claimed first come |
| +0x72-+0x73 | (SF3X's class shown) | zero | |
| +0x74-+0x77 | AI word | battle | reset at every deployment; always saved |
| +0x78 | class | kept | the key for every derived field |
| +0x79 | times defeated | kept | shown on the status page |
| +0x7A-+0x7B | kills (u16) | kept | |
| +0x7C-+0x7E | map cell x, height, y | battle | |
| +0x7F | | zero | |
| +0x80-+0x81 | facing (u16) | battle | |
| +0x82-+0x84 | HP (u16), MP | kept | |
| +0x85-+0x94 | current attack .. resistances (with equipment and statuses) | derived | recompute (it reads the statuses +0x9B, +0x9C, +0x9D, +0xA7, +0xA8, +0xAC, so the battle block is restored first) |
| +0x95 | EXP | kept | |
| +0x96 | AI-controlled | kept | it outlasts battles (544 records hold 1) |
| +0x97 | side | kept | 81 records not 0 |
| +0x98-+0x99 | battle group, on the field | battle | cleared for every character at each deployment; always saved |
| +0x9A | barrier / boss bits | zero | only classes no character has |
| +0x9B-+0xA2, +0xA4, +0xA5, +0xA7-+0xA9, +0xAC | statuses, counters | battle | can outlast a battle for characters outside the current group; always saved (8 + 2 + 3 + 1 bytes), whether or not they are 0 |
| +0xA3 | poison | kept | outlasts a battle; cured at the church |
| +0xA6 | cursed item worn (bit 0), effect-21 item (bit 7) | derived | recompute |
| +0xAA, +0xAB, +0xAE | critical bonus, counter bonus, weapon-granted special | derived | recompute. +0xAB is 0 in S3 (effect 20 isn't handled), but S1-imported characters 0-19 keep S1's value (3 + effect 20) until their first recompute in S3: 878 records (question 2) |
| +0xAD | | zero | |
| +0xAF | the last unit to hit it | battle | 0xFF at deployment; always saved |

Counted over the 176 bytes: kept 66, derived 55, name 15, battle 27, zero 13. The saved record is the kept and the
battle bytes: 66 + 27 = **93 bytes** (the name is saved only for the heroes, §3.3).

**On load**, per character:
1. Copy the class row's +0x67-+0x7A to +0x4E. (+0x19-+0x23 come from the save: they are kept.)
2. Rebuild the specials from the row and the skill levels.
3. Set +0x0F from the start row, and the name from the text (or the saved hero name).
4. Restore the battle bytes, then call `x002_recompute(id)`. It rebuilds +0x2A/+0x2B, +0x85-+0x94, +0xA6, +0xAA, +0xAB
   and +0xAE; claiming a skill entry is a no-op for a saved record.

**Set-class must not be called:** it resets level and EXP and rolls promotion gains.

## 3. The compact layout (the option Extra characters)

The tables below are sized for the maximum; a build with fewer characters scales by §0's formulas.

### 3.1 Character record: 93 bytes, one per slot, fixed

The slot is dense: `CHAR_SLOT(id)` = id below 60, id - 1 above (`registry_chars.h`, `REGISTRY.md` §2.1). Every slot
has the whole record, always (11 Nov 2026, the user): nothing is "saved only when set", so the size never depends on
play. It is the old 56-byte record, plus the 11 kept bytes of +0x19-+0x23, plus the 27 battle bytes that used to be
the sparse 28-byte entry (whose slot byte is no longer needed).

| Offset | Size | Field | Record |
|---|---|---|---|
| 0x00 | 2 | max HP | +0x10 |
| 0x02 | 1 | max MP | +0x12 |
| 0x03 | 1 | level | +0x13 |
| 0x04 | 5 | attack, defence, agility, move, luck | +0x14-+0x18 |
| 0x09 | 1 | class | +0x78 |
| 0x0A | 1 | EXP | +0x95 |
| 0x0B | 1 | MP | +0x84 |
| 0x0C | 2 | HP | +0x82 |
| 0x0E | 2 | kills | +0x7A |
| 0x10 | 1 | times defeated | +0x79 |
| 0x11 | 1 | AI-controlled | +0x96 |
| 0x12 | 1 | side | +0x97 |
| 0x13 | 1 | poison | +0xA3 |
| 0x14 | 6 | spells | +0x24-+0x29 |
| 0x1A | 4 | weapon, accessory | +0x2C-+0x2F |
| 0x1E | 8 | items | +0x30-+0x37 |
| 0x26 | 16 | weapon skills | +0x62-+0x71 |
| 0x36 | 1 | escort / reinforcement byte (S2's guest) | +0x47 |
| 0x37 | 11 | turns, HP regen, MP regen, 8 resistances (kept) | +0x19-+0x23 |
| 0x42 | 1 | AI and movement flags | +0x45 |
| 0x43 | 4 | AI word | +0x74 |
| 0x47 | 3 | cell x, height, y | +0x7C-+0x7E |
| 0x4A | 2 | facing | +0x80 |
| 0x4C | 1 | battle group | +0x98 |
| 0x4D | 1 | on the field | +0x99 |
| 0x4E | 8 | statuses | +0x9B-+0xA2 |
| 0x56 | 2 | charm, turn skipped | +0xA4-+0xA5 |
| 0x58 | 3 | regen turns, berserk, +0xA9 | +0xA7-+0xA9 |
| 0x5B | 1 | regen HP | +0xAC |
| 0x5C | 1 | last to hit | +0xAF |

Item words are stored with their flags (bit 0x4000 cracked). An original save's S1 or S2 ids go through the registry's
remap (§7). The battle bytes are always written, with the values the game holds (the reset values, 0 and 0xFF for
+0xAF, when no battle has set them). On load the loader writes them back as they are.

### 3.2 (folded in)

The 28-byte battle entry of the earlier draft is part of the record (§3.1). A battle save and a field save store the
same character part.

### 3.3 The file

| Block | Bytes (100 characters) | Note |
|---|---|---|
| Header | 16 | magic, format version, kind (field or battle), the counts of the variable blocks, checksum |
| File-menu summary | 48 | Leader's name, class, level, scenario bank, and up to 14 active members' {id, class}. X032 draws its list from the raw file (the leader's name, +0x78 and +0x13, members' +0x78), so this block lets it skip the compact records |
| Game state | 416 | S3's 0x1A0 bytes as they are (scene, gold, play time, leader, 128 round counts, the turn list) |
| Event flags | 512 | the running bank's 4,096 flags. Flags 0x000-0x0EF no longer hold the force nibbles |
| Campaign | 1,600 (*estimate*); as built 2,636 (`BankCampaign`, 12 Nov 2026), 2,300 or 2,684 with per-bank battle numbering (19 Nov 2026, `SCENARIO_BANKS.md` §15) | The other three banks' flags (3 x 512), bank number, resume points, hand-over bits, per-force gold. Modelled on SF3X's persistent block (`BANKS.md`); the size depends on the campaign design. As built: 4 x 384 B of story flags 0x400-0xFFF, four stores of 260 B. With `OPT_BANK_BATTLES` one slot per inactive bank holds its game-state bytes, flags 0x380-0xFFF (the battle-won flags with the story flags) and, at 2, its 128 round counts: 3 x 404 or 3 x 532 B. Not yet written by any build (the Standalones run one bank) |
| Force nibbles | 50 | 100 x 4 bits, by slot |
| Depot | 3 x 192 = 576 | Per force until the forces join (SF3X's rule, `FORCE_CONTEXT.md`). One nibble per item id (318) and 32 byte counters for flagged items: `ITEM_COUNTS_BYTES_MERGED` (S3: 256 for 300 items) |
| Deals | 192 | the same layout |
| Hero names | 36 | 3 x 12 (characters 0, 7, 20) |
| Friendship | 4,950 | one byte per pair, `FRIEND_INDEX` over slots; the first 60 slots keep S3's indices |
| Character records | 9,300 | 100 x 93 (§3.1, battle data included) |
| Enemy records | m x 176 | Battle saves only: the battle's monster records, verbatim (a monster's record isn't rebuildable from the monster table alone, because scenes boost them). The only part of a save whose size depends on play; up to 60 |

### 3.4 Size against one internal-memory file (29,548 bytes)

| Save | Bytes | Internal blocks (of 510) | Room left |
|---|---|---|---|
| Field save, 100 characters | 17,696 | 306 | 11,852 (40%): one such save fits an empty internal memory, not two |
| Battle save, 100 characters, 30 enemies | 22,976 | 397 | 6,572 (22%) |
| Battle save, worst case: 60 enemies (S3 X1BTL328/336) | 28,256 | 488 | 1,292 (4%) |
| Field save, 126 characters | 23,052 | 398 | 6,496: fits |
| Battle save, 126 characters, worst case | 33,612 | 581 | doesn't fit internal memory: external backup cartridge |
| *For comparison:* original S3 (60 characters) | 24,344 | 421 | 5,204 |
| *For comparison:* original layout widened to 100 characters (176-byte records, full friendship) | 34,562 | 597 | doesn't fit |

The worst case at 100 fits, with 22 blocks of room, so the campaign block's final size decides whether 100 stays inside
internal memory. If it grows there are three levers:
- Enemy records without the recompute fields (22 bytes each, 1,320 in all), once the monster records' writers are
  checked as the characters' were.
- Enemy records only for units still in the battle.
- Dropping the 11 bytes of +0x19-+0x23 again (1,100 bytes at 100 characters), a decision the user has just made the
  other way.

Compression (SF3X's zero-run coding) stays unnecessary.

## 4. Fitting it in the game

- **RAM.** 100 records in RAM take 17,600 bytes, 7,040 more than S3's 60. The friendship table takes 4,950, 3,180
  more. That is about 10.2 KB more resident data. The original packs friendship, game state, deals, flags, depot,
  monsters, characters and the byte-counter index into one block (0x060304E0-0x0603664C), so it can't grow in place.
  The no-cartridge budget is about 20 KB guaranteed free (`SAVES_AND_CAPACITY.md` §6).
- **X002 save/load** (`x002_save_data@0x0602B1D4`, `x002_load@0x0602B374`) become the pack/unpack of §3 behind an
  option. The Reference build keeps the verbatim copy.
- **X032's file menu** reads the summary block. It needs the file size by kind instead of 0x5F18 (`REGISTRY_SITES.md`
  §3) and a new version word for Definitive saves.
- **New game** (`x002_new_game@0x0602BBB4`): its friendship clear (0x6EA words, four times the table) must become the
  table's size.

## 5. Devices: internal memory, backup carts, the RAM cart

- **Hardware:** a Saturn has one cartridge slot. A build that uses the 4 MB RAM cartridge can only save to internal
  memory, because the RAM cart has no backup memory: its 4 MB is cleared at power-off.
- **Why the RAM cart doesn't matter for saves:** the compact format fits internal memory uncompressed up to 106
  characters, so nothing depends on it. (SF3X kept its extra records on the RAM cart and compressed the save to fit.)
- **Backup carts:** without the RAM cart, a Power Memory (512 KB) holds dozens of these saves, and is where 107 to 126
  characters have to save (§0). X032 already offers the
  cartridge as a device.
- **Emulators** can have both a RAM cart and backup memory. The builder lets the player choose the save target there:
  internal memory (29,548 bytes) or an external backup cartridge (512 KB).

## 6. Carry-over between scenarios

Inside Definitive the S1, S2 and S3 campaigns are one game and one save, so no carry-over file exists. The force
moves between banks with the hand-overs (`CAMPAIGN.md`), and the save holds every bank's flags (§3.3).

The original discs pass a completed save on. X002 export 32 (`x002_carry_over@0x0602B3D4`) and the 0x0602B28C path
copy:

| From (version) | Into | What the original copies |
|---|---|---|
| S1 complete (0xF310) | S2 new game | gold, settings, battle rounds (+0x120-0x19F), deals, depot, nibbles of 0-19, flags 0x380-0x7FF, records 0-19, Julian 7 -> 31, flag 0x160. Then S2's X1DREAM turns the carry table's items into flags and sells the rest (the old gold parked in flag bytes 0x6C0-0x6DF), and sets gold to 500 |
| S1 complete | S3 new game | as into S2, plus flags 0x000-0x04F |
| S2 complete (0xF320) | S3 new game | flags 0x000-0x09F and 0x100-0xBFF, records 20-39, and 0-19 if the S2 save has flag 0x160 |
| S3 complete (0xF330) | S3 New Game+ | everything, the battle-won flags cleared |
| any | S3 | Characters 0-39 healed, with flag 0xE00 + id for those that had fallen. Then X1DREAM's 0x06060584: items by the active force, gold parked, 500 |

## 7. Reading original saves (import)

| Original | Size, layout | Into the Definitive save |
|---|---|---|
| Header | +0 (4), +4 checksum (byte sum from +8), +8 version: 0xF31x S1, 0xF32x S2, 0xF33x S3, 0xF39x secret file | the source scenario and kind |
| Game state, +0x0C | 0x1A0 | Game state. For S1 and S2 saves, the fields the original's import takes (gold, settings, rounds) |
| Event flags, +0x1AC | 512 | The flags of that scenario's bank. Bytes 0-0x1D become the force nibbles of ids 0-59 |
| Depot, +0x3AC; deals, +0x4AC | 256 each | Per item id. S1 and S2 ids go through the remap (`Work/registry/items_remap.csv`: S1 0x043 -> 0x12C, ...). S1 and S2 rows have no byte counters (no 0x80 flags), so their counts are nibbles |
| Friendship, +0x5AC | 1,770 | Slots 0-59 keep their indices; pairs with slots 60+ start at 0 |
| Monster records, +0xC98 | S3: 60 x 176; S1, S2: 34 x 176 | Enemy records (battle saves) |
| Character records | S3 +0x35D8: 60; S1 +0x23F8: 21 (0-20); S2 +0x23F8: 40 (0-39) | Compact records by id (slot = id). The kept fields are copied, item words remapped, names kept for 0, 7 and 20 only. The derived fields are checked against the class rows and a difference is reported: only debug-edited saves have one |

- **Sizes:** S1 12,904 bytes (0x3268), S2 16,248 (0x3F78), S3 24,344 (0x5F18). The user's saves cover all three: 108
  S1, 123 S2 and 108 S3 files. PD saves weren't in the set: the PD's X002 matches S3's, so the S3 layout is assumed
  (to check).
- **Items:** the original's import avoids S1's item ids clashing with S3's by turning the carried items into flags
  and selling the rest. Definitive's import can keep them through the remap instead (question 7).
- **Writing:** a Definitive save can't be read by the original discs (other format, other bank flags, 100
  characters). The user asked for saves readable by the originals "where possible" (`STRUCTURE.md` §4a); the merged
  campaign makes it impossible, so Definitive reads original saves and doesn't write them.

## 8. Questions for the user

0. **The compact layout with 60 characters.** The base Definitive keeps the original layout (§0). The compact one
   would also work at 60: a field save of 10,776 bytes instead of 26,456, so two saves fit in internal memory. It
   also leaves room for later growth. Should the 60-character builds use it too, or keep the original layout?

1. **The original discs can't read Definitive saves.** Definitive imports original S1, S2 and S3 saves but writes only
   its own format (§7). Is that right?
2. **S1's counter bonus.** In S1 every character has a counter bonus of 3, and 167 weapons add 3 more (stat effect
   20). S3's engine ignores both: S3's rows don't have them and its recompute sets the bonus to 0. S1 characters
   imported into S3 lose it at their first recompute. Keep S3's rule (proposed), or make S1's counter an option for
   the S1 campaign?
3. **Character 32's escort byte (+0x47) and the AI-controlled flag (+0x96)** are kept (answered: +0x47 is S2's guest/escort byte, kept, §9), because S2's history leaves
   them set. Confirm that a guest's state should carry over this way.
4. **Mid-battle saves** need up to 60 enemy records: 10,560 bytes of the worst case (answered: essential, §9). Keep battle
   saves (proposed), or allow saving only outside battle?
5. **Storage per force** until the forces join (SF3X's rule) costs two more depots (384 bytes). Keep it?
6. **Specials are rebuilt.** They are left out of the save because each character's classes keep each weapon type in
   the same slot with the same three specials, on all four discs. Should the editors and the builder enforce that
   rule? The alternative is keeping the specials in the save (12 bytes a character, 1,200 in all).
7. **Imported S1/S2 items keep their own ids through the registry,** instead of the original's convert-and-sell.
   Confirm.
8. **Renameable characters:** 0, 7 and 20, as the original's name entry. Should any other character be renameable
   (a Gaiden lead, for instance)? Each one costs 12 bytes.

## 9. The user's answers (11 Nov 2026)

**The compact layout is a proposal, not a decision.** The user decides field by field which are saved; the breakdown
is `Work/saves_design/character_record_breakdown.xlsx`. Answers so far:
- Items: S3's values everywhere; per-scenario values as listed options. S1's counter bonus: dropped, no option.
  S1/S2 items at 0x12C and up. Bound Orb and Thunder Wand stay separate items. No reserved ids yet.
- Character ids: Definitive Standalone keeps 60; Definitive and Enhanced need more (one of the first engine changes).
- Definitive writes its own format and reads original saves (carry-over of items is fundamental).
- Mid-battle saves are essential. Only the heroes are renameable in game; a builder mod "Rename Characters" edits
  other names.
- Specials: they are often per character. Open: confirm that a character's specials always follow from its weapon
  skills and class data, before deciding whether the save keeps them.
- Storage and gold: separate per force (the HQ depot and the gold pool), as SF3X kept storage (the user, 11 Nov).

**Specials (checked 11 Nov 2026): rebuild them; nothing needs saving.** The specials are per character, and the
rule already reads them that way: the class rows are one per (character, class), so the rule takes the character's
own row. Checked on the original S1, S2, S3 and PD discs' class tables (X033, with the X031 twin identical on every
disc; the translated discs are identical too) and on all 341 distinct saves of the user's (S1 2,160 records, S2 4,960,
S3 6,396; PD has no saves):
- **Saves:** the rebuilt specials equal the saved ones in every one of the 13,516 records. No saved record differs
  from the rule. The only records without a row are never-joined dummies (S1 character 20, S3 character 59, specials
  all 0) and the debug-edited class saves (`Sc3-class1/2/3`), whose classes the debug editor set to ones the
  character has no row for; the game's own set-class refuses those, so they cannot arise in play.
- **Tables:** inside every character, all the classes carry the same four weapon types in the same slots with the same
  twelve specials (S1 20 characters, S2 40, S3 59, PD 60: no exception), so promotion cannot move or change them. The
  discs agree with each other wherever a (character, class) row exists on both. Across characters the specials
  differ only in classes 0x35 and 0x5E (S3 and PD; four characters: 41, 42, 50, 53); every other class has one
  special set for all its characters.
- **Writers:** the only code that writes record +0x38-+0x43 is the weapon-skill level-up (`x033_weapon_skill`,
  X031 twin): it copies one special from the character's own row at the moment the skill reaches a level. Set-class
  (promotion) does not touch the specials. No event, scene, item, church or debug tool writes them (a weapon's own
  special, +0xAE, is a different field, rebuilt by the recompute).
- **Conclusion: rebuild.** The record keeps the skill levels (already saved) and the specials follow from them and
  the row. There are no exceptions to save, so no hybrid. The rule holds because each character's rows agree with
  one another; the builder and the editors must enforce that for a character's data: "the same weapon types in the
  same slots and the same specials in every class of a character". A mod that breaks it (a class with the sword in
  another slot, or other specials) would give a different result for a character who levelled the skill in the
  earlier class. It also means that editing a character's specials in the data changes existing saves at the next
  load, which is the wanted behaviour.

## 10. The user's decisions of 11 Nov 2026 (later): fixed record, kept bytes

1. **+0x19-+0x23 are kept in the save** (turns, HP regen, MP regen, the 8 resistances: 11 bytes). They were rebuilt
   from the class row; now they are saved, for design freedom (a mod can give a character values its row doesn't).
2. **No variable-size data.** Everything that was "saved only when set" (the battle data: +0x45, +0x74-+0x77,
   +0x7C-+0x7E, +0x80-+0x81, +0x98-+0x99, the statuses and counters, +0xAF) is always saved, at a fixed size per
   character. The 28-byte sparse battle entry is folded into the fixed 93-byte record (§3.1). The reason: a hardware
   player must not find that a save suddenly doesn't fit. A field save is the same size in every game state; only a
   battle save's enemy records (up to 60 x 176) vary, and the budget uses the worst.
3. **Specials are rebuilt** (§9). **Names: heroes only** (characters 0, 7 and 20). **Sex: rebuilt** (start row +3).
4. **Answers to the user's two notes** (in `character_record_breakdown_user_notes.xlsx`, column F):
   - Caster kind and dropped gold are monster-record fields. Monsters come from the monster table and are never
     saved; a character who fights as an enemy keeps their own character record, so they don't need these.
   - +0x47 is S2's guest/escort byte (kept).
5. **Sizes with the fixed record** are in §0 and §3.4. Internal memory holds 60 (both layouts), 61, 80 and 100
   characters, in the field and in the worst battle (100 leaves 1,292 bytes), up to 106 at most. 107 to 126 (the
   Enhanced edition's range) need the external backup cartridge for the worst battle save.
6. **Decided:** a battle save always writes all 60 enemy slots, so every save of one build is exactly one size (the user's rule: no variable-size saves, 11 Nov 2026).

## 11. One save design (22 Nov 2026)

The user agreed on 22 Nov 2026 (round 19: "Sounds good") to one design for every build's saves, answered in one round
of questions and then built. The decisions it follows (`DECISIONS.md`, "Saves", "Extensions and Tweaks",
"Synchronology", "Campaigns, titles and films"; rounds 16-20):
- **Superseded 23 Nov 2026 (round 21): one unified layout.** Every Definitive save uses the unified layout (S3's, 60
  characters, 24,344 bytes), with each scenario's original word (S1 0xF310, S2 0xF321, S3 0xF331). The carry-over
  takes the whole force, every character, with the unified ids ("We want a default base of unity between the 3
  scenarios, all characters interchangeable"). A COMPLETE save goes into the next scenario, and, where viable, the
  next scenario's saves may overwrite it. Open on the sheet: S3 reading S1's characters from the S2 COMPLETE save (two
  421-block files don't fit together in internal memory), the COMPLETE file as a save slot, compression. The sections
  below that assume each scenario's own layout (11.1's table, 11.6) are to be revised to this.
- (Round 19, replaced above:) each scenario keeps its original version word and layout. Definitive saves get file names of their own, so original
  discs never see them. Definitive builds list their own saves and the originals, converting the originals on load
  (round 19).
- (Round 19, replaced above:) a Standalone whose mods need more room uses S3's layout under its Definitive name; the builder shows it up front
  (round 19, 2).
- Each scenario's own place names show in the file menu (round 19, 3).
- The PD accepts original S3 saves, with (a) an import check of each copied record against the build's tables and (b) a
  content mark in Definitive saves. The Special Battle's saves keep SF3_PREM_nn (round 19).
- A Standalone's save carries over to another Standalone. The Challenge Battles' progress is a file of its own (2
  blocks), shared by all Definitive builds and shown in the builder as part of the save size (round 16; 18 Nov).
- Saving while a battle waits for its continuation is optional where the record doesn't fit (20 Nov).
- Specials data goes into the save only when a mod that needs it is on (20 Nov).
- Every Extension switches on at the smallest step the chosen content needs (20 and 22 Nov).

Nothing here is built. It replaces the build of 18 Nov 2026 in `SCENARIO_BANKS.md` §13.3 (the S1 and S2 Standalones
writing S3's word 0xF331 as SFORCE33_nn) and §6-§7 above where they differ. *(estimate)* marks a figure not measured;
*(unproven)* a statement not read in the code or tested. The questions: §11.8.

### 11.1 What every build shares

**The words and the original layouts.** `x002_save_data` (0x0602B1D4) copies the same first 0xC98 bytes for every word
(the 12-byte header: +0 the size - 8, +4 the byte sum from +8, +8 the word; then the game state, 0x1A0 bytes; the flags,
512; the depot and the deals, 256 each; the friendship, 0x6EA), then picks the records by the word at +8 (& 0xFFF0):

| Scenario | Word | Characters | Monsters | Size | Internal blocks |
|---|---|---|---|---|---|
| S1 | 0xF310 | 21 at +0x23F8 | 34 at +0xC98 | 12,904 (0x3268) | 224 |
| S2 | 0xF321 | 40 at +0x23F8 | 34 at +0xC98 | 16,248 (0x3F78) | 281 |
| S3 | 0xF331 | 60 at +0x35D8 | 60 at +0xC98 | 24,344 (0x5F18) | 421 |
| PD, a Special Battle game | 0xF332 | as S3 | as S3 | 24,344 | 421 |

`x002_load` (0x0602B374) clears the 60 monster records and then copies, so the layouts differ only in how many
character and monster records they hold. The word also decides X002's carry-over (export 32, 0x0602B3D4), X032's file
name (the digit from bits 4-7, `x032_free_name` 0x06088FC0), X032's write size (`x032_save_write` 0x06088B30), X032's
slot drawing (`x032_fm_detail` 0x0608B948, by the exact word: a place name only for 0xF331) and the bank a save without
a campaign block reads into (`bank_after_load`: 0xF31x S1, 0xF32x S2, else `BANK_SAVES`).

**The file names.** X032 opens files by name prefix only: the list (`x032_list` 0x06088544) asks the backup library for
"SFORCE3<n>" (the template at 0x06088150); a name is at most 11 characters. Definitive names follow the game, not the
build (question 1):

| Game | File | Word | Layout | Written by |
|---|---|---|---|---|
| an S1 game | SF3DEF1_nn | 0xF310 | S1's, or S3's when the build's content needs it | the Standalone S1; the Definitive's Scenario 1 |
| an S2 game | SF3DEF2_nn | 0xF321 | S2's, or S3's | the Standalone S2; the Definitive's Scenario 2 |
| an S3 game | SF3DEF3_nn | 0xF331 | S3's | the Standalone S3; the Definitive's Scenario 3 |
| the Synchronology | SF3DEFS_nn | 0xF331 | S3's, with the campaign block | the Definitive |
| a Special Battle game | SF3_PREM_nn (decided) | 0xF332 | S3's | the PD Standalone; the Definitive's PD content |
| Challenge Battles progress | SF3CHAL (one file) | its own | its own (below) | every Definitive build |
| a Gaiden game | SF3DEFG_nn (kept for it) | with the Gaiden design | | |

- No original disc lists a SF3DEF, SF3DEFS or SF3CHAL file: S1, S2 and S3 ask for SFORCE3 names, the PD for SFORCE3 and
  SF3_PREM. The PD's name is the exception: the original PD lists SF3_PREM files, and its reader checks no size
  (`x032_read` 0x06088E6C reads the whole file and sums as many bytes as its +0 word says), so it would load a
  Definitive Special Battle save, trailer and all, unless the Definitive's sum differs from the original's (question 4).
- The Synchronology takes S3's word: it ends in S3, its layout is S3's, and the PD's import takes it as an S3 game. Its
  name tells it apart; its campaign block names the active bank.
- With names by game, an S1 game saved by the Standalone S1 can be continued in the Definitive's Scenario 1, and the
  reverse, when the content mark allows it.

**The layout of each scenario's game: the smallest that holds the build's content.** The scenario's own layout,
unless the chosen content needs:
- (a) a character in a force past the layout's records (above 20 in S1, above 39 in S2: the randomizer, the roster's
  recruits);
- (b) more than 34 monsters in one of the scenario's battles (a mod's larger battles; Vandal sets with more enemies);
- (c) Extra characters (61 and up: the compact layout, §3, not changed here).

Then S3's layout (the compact one for (c)). The builder works it out per scenario from the chosen mods and shows it
with the reason (decided, round 19). X002 takes the layout from a build constant per word family (S1's or S3's for
0xF31x, S2's or S3's for 0xF32x), not from the word alone: a few bytes in `x002_save_data` (X002 has 236 bytes left
relinked). So X002 only ever reads and writes the build's own layout, and X032 converts any other on reading (§11.3).

**The trailer: the content mark.** Every Definitive file in an original layout ends with 32 bytes. In the compact layout
the same fields go in its header (§3.3).

| Offset | Size | Field |
|---|---|---|
| +0 | 4 | "SF3D" |
| +4 | 1 | the trailer's format (1); a reader refuses a higher one (§11.4) |
| +5 | 1 | the layout: 1 S1's, 2 S2's, 3 S3's |
| +6 | 1 | the active bank: the scenario's for a single-scenario game, the Synchronology's at the save |
| +7 | 1 | bit 0 a battle save; the rest 0 |
| +8 | 8 | the Extension steps the save needs, a byte each: characters in use (60-126), items step, specials step, wide monster ids, battle numbering (0-2), Gaiden banks (0-3), two spare |
| +16 | 16 | the content bits: one per save-affecting catalog item (128), each item's bit fixed by the builder for good |

- **Why 32 bytes.** S1's and S3's Definitive saves keep the originals' block counts (224 and 421; up to 56 and 42 bytes
  would); S2's takes one block more (282 for 281; only 18 bytes would keep it).
- **Which catalog items get a bit** (question 3): those whose saves a build without them can't read: new ids
  (characters, classes, items, spells, specials, monsters), scene rows, battles, a block in the save. A mod that only
  changes values in tables (stats, prices, rates) gets none.
- **No place-name text.** The file menu takes every save's place name from its scenario's own table (§11.2), the same
  way for originals and Definitive saves, so the trailer needs no text (the earlier proposal, `SCENARIO_BANKS.md` §12
  question 7, put about 24 bytes of text in the save).
- The sum stays the original's: X032 writes +0 = size - 8 and +4 the byte sum from +8, so it covers the blocks and the
  trailer (on the Special Battle saves, possibly a sum the original PD rejects: question 4).

**The extra blocks.** Between the body and the trailer, each with a 4-byte head {id, version, u16 size}. A build writes
the same set in every save (the user's rule: every save of one build is one size, §10.2).

| Block | Size | In which saves |
|---|---|---|
| 1 campaign (`BankCampaign`, `banks.h`) | 2,636 bytes (battle numbering off), 2,300 (1), 2,684 (2), as built (`SCENARIO_BANKS.md` §15.1); a Gaiden bank adds 408 (1) or 536 (2) *(computed from banks.h, not built)* | games of more than one bank: the Synchronology. Not the Standalones (one bank, `BANK_MODE_SINGLE`; their templates exclude the cut and the Gaidens), nor the Definitive's single campaigns |
| 2 continuation record (below) | 1,604 with its head (the worst case, 1,600); the real battles 230-700 *(measured, 22 Nov)* | the Synchronology, with saving while a battle waits on |
| 3 specials | the trainer bits: 1 bit per character, 8 bytes at 60 *(assumption: question 7)* | builds with the weapon-type trainer |
| 4 items | 32 bytes for each of the depot and the deals past 448 item ids, and 32 for each of the four stores of the campaign block *(estimate: the Extended items layout isn't designed)* | builds whose Extended items step passes 448 ids |

**What needs no block** (0 bytes in the original layouts, which save the 176-byte records whole):
- Extended specials: monsters' and the weapon special's high bits ride in record +0x7F; class specials come from data
  (`EXTENDED_SPECIALS.md` §3.7). The trailer's specials step marks the save, so a build without the Extension refuses it
  (it would read 0x101 as 0x01).
- Wide monster ids: in record +0x72-+0x73, saved with the record (`WIDE_MONSTER_IDS.md` §3; its §4.7 "header capability
  byte" is the trailer's step).
- The merchant special: record +0x7F bits 2-7 (`MOD_IDEAS_2026-11-17.md` §2); in the compact layout +1 byte per
  character.
- The personal special: derived from data (the same).
- Traded spells: the record's spell slots; the level-up tells a traded slot by comparing it with the class's learn
  list (`MOD_IDEAS_2026-11-17.md` §4, answer 9).
- Battle numbering in a game of one bank: the live won flags and rounds table are in the body (flags 0x380-0x3FF, game
  state +0x120); only the other banks' need the campaign block.

**The continuation record** (a battle waiting for its continuation, `SYNC_BATTLES.md` "Split battles"). What a
continuation restores, kept verbatim, is about 6 KB for each waterfall battle: the monster records (S1 battle 15, 30
monsters, 5,280 bytes; S2 battle 10, 27, 4,752), plus about 700 bytes (the held force's battle bytes, about 31 x 12;
the battle's game-state fields, about 230; flags 0x200-0x2FF and the battle's system flags, 32; the joining list, 60;
the battle file's own variables). The compact record keeps, for each known battle, only what that battle changes (the
user's suggestion of 19 Nov):
- the waiting battle's monsters are rebuilt at the continuation from its placement (X012's monster set-up: the monster
  table, the difficulty boosts) and the battle file's own boosts; the fields a battle changes are laid over them: HP,
  MP, cell, facing, statuses and counters, the AI word and flags, the reinforcement bytes (+0x47, +0x98), the last to
  hit: about 32-40 bytes a monster *(estimate; unproven that the placement rebuilds a battle's monsters exactly)*;
- the rest as above.

That is about 1,660-1,900 bytes for S1 battle 15 and 1,570-1,780 for S2 battle 10 *(estimate)*; the block is sized for
the largest split battle of the build. Kept verbatim it doesn't fit beside S3's layout and the campaign block (33,002
bytes, §11.5). It is built and measured before its option is set for any build (§11.7, step 7).

**Built and measured (22 Nov 2026; `SYNC_BATTLES.md` "The continuation record", `decomp/s3/splitbtl.c`, `emu/split_battle_test.py`).**
The record is smaller than estimated above: a unit costs a 6-byte bitmap and its non-zero bytes among 41 named fields
(about 11-17 bytes), 60 bytes are fixed. Measured at three real battles' mid-points (a state of each, by the emulator
playing the battle as the AI plays it): S3 battle 1 (6 monsters, 5 characters, round 2) 273 bytes, S2 battle 10 (27 monsters,
2 characters, round 2) 556, S1 battle 15 (30 monsters, 2 characters, round 2) 621-692; S3 battle 2 (12 monsters, round 7) 286.
That is 11% of the same units kept verbatim (5,104 and 5,632 bytes for the two waterfall battles). A **synthetic** worst case
(every present unit with every status set, which no battle reaches) takes 1,581 bytes (S1 battle 15) and 1,425 (S2 battle
10); the capture refuses (returns -1, the record cleared) when fewer than 63 bytes, a unit's most, are left in the block. The block is therefore 1,600 + its 4-byte head;
a build whose largest split battle has few units may take a smaller one (about 15 bytes a unit + 90 plus statuses).
- **Fits without compression**: yes, in every build of the table (§11.5): the Synchronology with numbering 2 and a Gaiden
  bank, the tightest, leaves 344 bytes in the one internal-memory file with the 1,604-byte block (505 of 510 blocks; with
  the Challenge file's 3 blocks, 508); the smallest builds leave 928.
- **With compression**: not needed. The record is already a zero-run coding (a bit for a zero byte); coding it again
  gains nothing. The in-place coding of the whole save (§11.5, option 2: 24,344 -> about 11,900) is independent of it and
  would leave about 17,000 of 29,548 bytes for the Synchronology with the record, so it makes the record's room a
  non-issue; it is not wanted for the record's sake.
- **Where it waits** is unchanged (the 4 MB cartridge's RAM, or this block in the save).
- **Where it waits.** With the 4 MB cartridge, in its RAM. Without it no RAM is known for it (`SYNC_BATTLES.md`: none
  guaranteed; the scenario layer is 80 bytes from full), so it is written to backup memory at the cut, or the waterfall
  needs the cartridge (question 6).

**The Challenge file** (SF3CHAL). One file in backup memory, read and written through X032 (the backup library is set
up only while X032 is loaded, its export 11); its resident copy (64-128 bytes) in the 192 free bytes at 0x060FC440
(`RAM_SLACK.md`; `MOD_IDEAS_2026-11-17.md` §1).

| Offset | Size | Field |
|---|---|---|
| +0 | 4 | the size - 8 (as the saves) |
| +4 | 4 | the byte sum from +8 |
| +8 | 2 | "CH" and the format |
| +10 | 1 | how many tables |
| +11 | 1 | spare |
| +12 | 64 each | one table per battle numbering: a nibble per battle id, the best level beaten (0-5) and the Innovator flag (option B, `MOD_IDEAS_2026-11-17.md` §4, answers 3-4) |

- One table holds S1, S2, S3 and the PD: the port's ids are unique (124 of 128) whatever the battle-numbering setting. A
  Gaiden bank adds one (its ids reuse 0x00-0x7F).
- 76 bytes, **2 blocks**; with a Gaiden bank 140 bytes, **3 blocks** *(estimate: the decision's 2 blocks counted one
  table)*. Each further Gaiden bank (three at most, still open) adds about a block.
- A Standalone writes the entries of its own battles and keeps the others as read, so progress made in any Definitive
  build counts in all of them.
- It lives on the device it is found on, else in internal memory; the Challenge Battles menu says so when neither has
  room (`MOD_IDEAS_2026-11-17.md` §4, answer 1).

### 11.2 Build by build

| Build | Writes | Continue lists | A new game's carry-over lists | Also |
|---|---|---|---|---|
| Standalone S1 | SF3DEF1_nn | SF3DEF1, SFORCE31 | none (S1 starts the series) | SF3CHAL |
| Standalone S2 | SF3DEF2_nn | SF3DEF2, SFORCE32 | COMPLETE S1 games: SF3DEF1, SFORCE31 (X032 export 10 (2, 0) and the file menu's command 9, then X002's carry-over for 0xF310) | SF3CHAL |
| Standalone S3 | SF3DEF3_nn | SF3DEF3, SFORCE33 | COMPLETE S1, S2 and S3 games (S3's New Game+): SF3DEF1/2/3, SFORCE31/32/33 (X032 export 26, X002 export 32) | SF3CHAL |
| PD Standalone | SF3_PREM_nn (its Special Battle games). X1F3BKUP's "Scenario III backup data" stays an original S3 save, SFORCE33_01, meant for the original S3 disc (the PD's own feature) | its own SF3_PREM files (0xF332) | the party: SF3DEF3 and SFORCE33 of any progress, less a Special Battle game and the backup data (`PD_STANDALONE.md` §9.3); S1 and S2 games as well (question 4); each through the import check | SF3CHAL |
| Definitive (all-in-one) | SF3DEF1/2/3_nn (single campaigns), SF3DEFS_nn (the Synchronology), SF3_PREM_nn (the PD content) | SF3DEF1/2/3, SF3DEFS, SFORCE31/32/33 | as the Standalones; SF3DEFS too for the PD content. Gabriel's "Will you continue?" after S1 and S2 carries the game in RAM, with no file | SF3CHAL |
| Enhanced (a preset of the Definitive) | as the Definitive; its mods decide the layout (Extra characters: the compact layout; 107 characters and up need the external backup cartridge for battle saves, §0) | as the Definitive | as the Definitive | SF3CHAL |
| Reference; Base (Scenario 3) | unchanged: SFORCE33, the original | | | |

**What the file menu shows** for an entry (the row: the leader's name and play time; the details, `x032_fm_detail`):
- the class and level, "Scenario 1", "2", "3", "Synchronology" or "PREMIUM"; for a COMPLETE save, COMPLETE in the
  place name's spot (S3's original draws the place there, S1's and S2's draw COMPLETE and no place);
- **the place name from the save's own scenario:** S3's at 0x20A + scene in S3's text (resident, as now); S1's, S2's
  and the PD's from their bank file's place-name table (`SCENARIO_BANKS.md` §3.1: a count, an offset per scene, the
  strings; S1 5,644 bytes, S2 7,208, the PD 864). They are read into X032's save buffer once the list is built: the
  buffer is free until a file is picked, and loading reads the picked file again (export 20). *(Unproven: the Copy
  command reuses the buffer, so the names are read again after a copy; `x003_string`, which draws the leader's name from
  the record, draws the bank file's strings too.)* The bank comes from the word for a single-scenario save and from the
  trailer's byte for the Synchronology, kept in a spare byte of the list's 76-byte record (+26 and +33 are not written
  by `x032_list`: *unproven* free elsewhere). A Standalone needs only its own bank's names: its Continue list holds its
  own scenario only, and its carry-over list shows COMPLETE saves, which the originals show without a place. The PD
  Standalone keeps the PD's names (`BANK_PLACE_MSG` 0x20B). The Definitive has every bank's file.
- a refused file: listed, greyed, with its reason when picked (§11.4; question 3).

### 11.3 Conversions

**An original save into a Definitive game** (Continue, or a carry-over). The original file is never written: the next
save goes to a SF3DEF file, so the original and the new save both stay listed (question 1).
1. Its size must be the one its word names (12,904, 16,248 or 24,344 bytes); its sum is checked as now (`x032_read`
   0x06088E6C: "Can't use this record").
2. Into the build's layout for that scenario: as it is when the build uses the scenario's own layout; widened to S3's
   when it doesn't (characters 21-59 or 40-59 from the build's new game, X033's start rows; monsters 34-59 cleared).
3. Item ids: S1's and S2's own items to their registry ids (0x12C and up, `Work/registry/items_remap.csv`) in the
   records' item words (+0x2C-+0x37), the depot and the deals (decided 11 Nov: items carry over, §9).
4. The import check (below).
5. The game state, the flags and the friendship as they are (the same id spaces). A battle save keeps its monster
   records *(unproven on the Definitive engine: to test with the user's mid-battle saves in `Work/saves`)*.

**The import check** (decided for the PD, round 19 (a); run on every file a build lists, at list time, since the list
reads every file anyway). For each record the build would copy:
- the class has a row for that character in the build's class table;
- each item word's id is below the build's item count and its row isn't empty;
- each spell id and level is in the build's spell table;
- each special (+0x38-+0x43) is 0 or below the build's special count;
- and the depot and the deals hold nothing past the build's last item.

A failure refuses the file. About 300-400 bytes of X032 *(estimate)*; the PD Standalone's X032 is the PD's own C
(`decomp/pd/x032.c`), with its own room *(not measured)*.

**Between Definitive layouts.** S1's or S2's layout into S3's: widened, as above. S3's into S1's or S2's: never needed;
a save in S3's layout under an S1 or S2 word was made by a build whose content needed it, and that content's bits
refuse it in a build without it. Original layouts into the compact one: §7; the compact one into an original layout:
refused (the trailer's characters step).

**Carry-over at a new game.** The source (any listed COMPLETE file) is first put into its scenario's original layout in
the buffer; then X002's own import runs as on the originals (S2: S1's characters 0-19; S3: export 32, S1's 0-19 and
character 20's name, S2's 20-39 and 0-19; the PD: export 32 with `BANK_PD_IMPORT`). A source in S3's layout under an S1
or S2 word is narrowed for the import only, which takes characters 0-20 (S1) or 0-39 (S2) at most anyway. A character
a mod put in the force outside those ranges stays behind, as the originals' rule has it (question 5).

**The campaign block between battle-numbering values.** Off into 1 or 2: each inactive bank's won flags and rounds come
from the shared tables, by the bank that owns each id (the port's ids are unique per scenario, `SCENARIO_BANKS.md`
§15.3). 1 or 2 into off: only without a Gaiden bank and with no id reused. Between 1 and 2: the per-bank rounds added
(from the shared table) or dropped. Today a block of another layout is not read back (`BANK_CAMPAIGN_VERSION`); this
replaces that.

**A Definitive save into an original disc:** not by name (§11.6, 1), except a COMPLETE save under option (c) of
question 2.

**What can't convert, and what the player sees:**

| Save | Why | The file menu |
|---|---|---|
| A modified disc's save of another size (SF3X's: the save and a 32 KB block compressed together, `SAVES_AND_CAPACITY.md` §1) | the size isn't the word's | greyed: "can't be used" |
| A modified disc's save of the right size with ids past the build's tables | the import check | greyed: "content this game doesn't have" |
| The secret file (0xF390, SFORCE39_01) | not a game | as on the original (debug) |
| A compact save in a build without Extra characters | the characters step | greyed, as the second row |

### 11.4 Compatibility cases and failure modes

| Case | What the build does | What the player sees |
|---|---|---|
| An original save of the build's own scenario | listed, checked, converted on load (§11.3) | the save as on the original disc, with the scenario's own place name |
| A save with a content bit the build lacks (made with a mod the build doesn't have) | refused | greyed; "made with content this game doesn't have" |
| A save needing a bigger Extension step than the build's (more characters, items or specials) | refused | the same |
| A save needing a smaller step, or fewer mods, than the build has | accepted; the build's extra state starts at its defaults (nobody trained, no merchant special, a mod's recruit not joined) | the save as made |
| A save from a newer build: a trailer format the build doesn't know | refused | greyed; "made by a newer version" |
| A save from an older build: an older trailer format or campaign block | converted by that format's reader (each kept) | the save as made |
| A save with a wrong sum | as now | the original's broken entry ("Can't use this record") |
| A Definitive save on an original disc | never listed (names) | nothing |
| A Definitive Special Battle save (SF3_PREM) on the original PD | listed (the same name); loaded as its own, unless the Definitive writes a sum the original rejects | question 4: loaded, or the original's broken entry |
| An S1 or S2 game in S3's layout, read by a build that uses the scenario's own layout | that build lacks the content that needed S3's layout: refused by its bits | greyed, as the second row |
| A Standalone's game in the Definitive, or the reverse | listed when the bits and steps allow | the save as made |
| A game of another scenario in a Standalone | not listed for Continue; COMPLETE games of earlier scenarios listed for the carry-over | |
| Internal memory too full to save | the original's device check (X032 export 27) with the Definitive sizes; the builder shows the block counts beforehand (§11.5) | the original's message |

Refusing rather than loading follows the user's rule ("I just don't want players loading their files and having the game
break", 20 Nov). The new lines are drafts (question 3).

### 11.5 Byte budget per build

**The limits.** Internal memory: 510 blocks of 64 bytes, 58 usable each, a 32-byte header per file; blocks = (bytes + 32)
/ 58 rounded up; one file at most 29,548 bytes (`SAVES_AND_CAPACITY.md` §1). Every other game's saves share it. A Power
Memory cartridge has 1,024 blocks of 512 bytes: a 29,548-byte file takes about 58 *(estimate: its per-file overhead isn't
measured)*. The 4 MB RAM cartridge keeps nothing at power-off, so a build that needs it saves only to internal memory
(§5).

| Build, save | Body | Blocks inside | Trailer | Bytes | Internal blocks (original) | Room left in one file |
|---|---|---|---|---|---|---|
| Standalone S1, own layout | 12,904 | 0 | 32 | 12,936 | 224 (224) | 16,612 |
| Standalone S2, own layout | 16,248 | 0 | 32 | 16,280 | 282 (281) | 13,268 |
| Standalone S1 or S2 in S3's layout; Standalone S3; the Definitive's Scenario 3 (its Scenarios 1 and 2 as the rows above, by the same rule) | 24,344 | 0 | 32 | 24,376 | 421 (421) | 5,172 |
| PD Standalone, a Special Battle game | 24,344 | 0 | 32 | 24,376 | 421 (421) | 5,172 |
| Definitive, the Synchronology, battle numbering off | 24,344 | 2,640 | 32 | 27,016 | 467 | 2,532 |
| the same, numbering 1 and a Gaiden bank | 24,344 | 2,712 | 32 | 27,088 | 468 | 2,460 |
| the same, numbering 2 and a Gaiden bank | 24,344 | 3,224 | 32 | 27,600 | 477 | 1,948 |
| the Synchronology, numbering off, with the continuation record | 24,344 | 4,244 | 32 | 28,620 | 494 | 928 |
| the same, numbering 1 and a Gaiden bank, with the record | 24,344 | 4,316 | 32 | 28,692 | 496 | 856 |
| the same, numbering 2 and a Gaiden bank, with the record | 24,344 | 4,828 | 32 | 29,204 | 505 | 344 |
| *for comparison:* the Synchronology with the record kept verbatim | 24,344 | 8,626 | 32 | 33,002 *(estimate)* | 570: doesn't fit | -3,454 |
| *for comparison:* the Synchronology in the compact layout at 60 characters (not decided, §8 question 0) | 21,336 | 2,640 | 32 | 24,008 | 415 | 5,540 |
| The Challenge file | | | | 76; 140 with a Gaiden bank *(estimate)* | 2; 3 | |

**What each option costs** (the builder's save bar adds these and the Challenge file's blocks to the largest save, as
decided on 19 Nov):

| Option | Save bytes | Note |
|---|---|---|
| A Standalone S1 or S2 in S3's layout (its content needs it) | +11,440 (S1), +8,096 (S2) | 224 -> 421 or 282 -> 421 blocks |
| The campaign block (the Synchronology) | 2,640 / 2,304 / 2,688 by the battle numbering (the head included) | as built |
| A Gaiden bank in the campaign block | +408 (numbering 1) / +536 (2) | *(computed, not built)*; a Gaiden bank needs numbering 1 at least |
| The continuation record | 1,600 + 4 (the worst case; 230-700 in the real battles) | *(measured 22 Nov 2026, §11.1)*; the Synchronology only (or another split battle's build) |
| Extended items past 448 ids | +64 in a single game, +192 in the Synchronology (the four stores), + 4 | *(estimate)* |
| The weapon-type trainer | 8 at 60 characters, + 4 | *(assumption: question 7)* |
| The merchant special | 0 (original layouts) / 1 a character (compact) | |
| Extended specials, wide monster ids, the personal special, traded spells | 0 | the trailer's steps and bits |
| Extra characters (61-126) | the compact layout, §0 | not changed here |
| The Challenge Battles mod | the Challenge file: 2 blocks (3 with a Gaiden bank) | a file of its own |

**What fits together in internal memory** (510 blocks):
- A Standalone S1's COMPLETE save, a Standalone S2 game and the Challenge file: 224 + 282 + 2 = 508 (the originals' S1
  and S2: 224 + 281 = 505). This holds only while S1's save stays at 224 blocks: a trailer above 56 bytes breaks it.
- Two Standalone S1 games and the Challenge file: 450.
- One save in S3's layout and the Challenge file: 423. Two such saves don't fit (842), as on the originals: the PD's
  Special Battle saves need a backup cartridge while an S3 save is in internal memory (`PD_STANDALONE.md` §9.3).
- One Synchronology save: 467-510 blocks. The Challenge file fits beside every variant but numbering 2 with a Gaiden
  bank and the continuation record; the builder flags that one.

**Code room** *(estimates)*. X032 has 3,218 bytes left relinked (`MOD_IDEAS_2026-11-17.md` §0): names and sizes by
layout about 150, the trailer and the content check about 250, the place names about 300, the conversions about 300,
the import check about 350, the carry-over lists about 200, the Challenge file about 250, the blocks about 250: about
2,050, and about 500 more for option (b) or (c) of question 2. X002: the layout constant and the block hooks, a few
dozen of its 236 bytes.

**RAM: where a save larger than 24,344 bytes can be built (measured 22 Nov 2026; no code changed).** *Measured* = read in
`decomp/s3/x032.c` or in saved states (`Work/runs/scenes` sc163_end and sc163_complete_end, the only two of 1,294 scene
states that have X032 loaded; scan `Work/tmp/janedef/scan32.py`); *unproven* = not traced.

*X032's buffer.* One word, `SAVE_BUF` (0x06097C54), holds the buffer's address; `x032_bup_init` (0x0608815C) sets it to
**0x0609075C** and every user (`x002_save` / `x002_load` through exports 30 / 31, `x032_save_write` 0x06088B30,
`x032_read`, `x032_bup_verify`) reads the word. The buffer is **0x5F18 = 24,344 bytes, 0x0609075C-0x06096673**: X032's
file (34,652 bytes from 0x06088000) ends exactly at 0x0609075C, and the buffer is the first of its BSS. The write size is
chosen by the version word (`x032_save_write`: 0x3268, 0x3F78, 0x5F18, 0x1BC; any other word returns 7), so a larger file
needs a new word-to-size case; the library takes the size from the directory entry (+28). X032's BSS,
0x0609075C-0x0609FCD7 (62,884 bytes), in address order (from the C's references):

| Range | Bytes | Holds |
|---|---|---|
| 0x0609075C-0x06096673 | 24,344 | the save buffer |
| 0x06096674-0x06096A73 | 1,024 | **no reference in x032.c**; in the two states 990 bytes are non-zero (stale from the overlay's earlier module, or live: *unproven free*) |
| 0x06096A74-0x06096BBB | 328 | `ORDER`, the list's order table (80 pointers + end) |
| 0x06096BBC-0x06096E8B | 720 | `DIR`, the library's directory read (36-byte entries) |
| 0x06096E8C-0x0609703F | 12 + 420 | `NEW_NAME`; `FM_RECS`, 15 image records of 28 bytes |
| 0x06097040-0x0609783F | 2,048 | a chapter file's first sector (`s1st_load_at(..., 0x06097040, 0, 0x800)`, the window palette) |
| 0x06097840-0x06097C43 | 4 + 1,024 | `FM_FORCE`; `FACES`, the faces' offsets |
| 0x06097C44-0x06097C5F | 28 | `BUP_NEST`, `BROKEN`, `SAVE_BUF` |
| 0x06097C60-0x06099CDF | 8,320 | `BUP_WORK`, the library's work area |
| 0x06099CE0-0x0609B4A0 | 6,080 | `RECS`, the list: 80 records of 76 bytes |
| 0x0609B4F0-0x0609F4EF | 16,384 *(to the next reference; the library's size is a BIOS figure, unproven)* | `BUP_LIB`, where `x032_bup_lib_init` puts the library |
| 0x0609F4F0-0x0609FCD7 | about 2,000 | the menus' windows, entries, icons, saved BIOS vectors (0x0609FCCC / 0x0609FCD0) |

*What a Synchronology save needs:* 29,506 bytes at most (the table above), i.e. **5,162 more than the buffer**; the file
limit is 29,548.

*Room inside X032's own BSS: the verdict (traced 22 Nov 2026, `decomp/s3/x032.c` and write logs of `sc163_end`; no code changed).*
**No: the buffer can't simply grow into the 5,584 bytes.** The bytes are 0x06096674-0x06097C43, right behind the buffer, but
only 3,072 of them are dead while files are read and written; the other 2,512 are live. What each holds:

| Bytes | Variable | Live? |
|---|---|---|
| 0x06096674-0x06096A73 (1,024) | the gap | **Dead.** Its 990 non-zero bytes are X014's file (85,744 bytes, the combat module, loaded at 0x06088000 before X032 overlays it): X014 offsets 0xE674-0xEA73 equal them byte for byte in both X032 states. Nothing writes the gap while X032 runs; the module loader (1ST `s1st_load_file`) wrote it when X014 was loaded. X032 never reads it. |
| 0x06096A74 (328) | `ORDER` | **Live in the file menu.** `x032_list` returns it and `FM_LIST` points at it for the whole menu; `x032_fm_do` reads `list[FILES[4]]` after the selected file was read into the buffer (the copy and the load: `x032_fm_write` mode 0 takes the date from it, `x032_load` takes the name). |
| 0x06096BBC (720 as named) | `DIR` | **Live during every list build.** `x032_list` (0x06088544) calls `x032_bup_dir(dev, name, 99, DIR)`, then reads *each* file into the buffer (`x032_read`) while it still walks `DIR + j * 36`. A buffer over `DIR` is overwritten by the first file read. (Side finding: BUP_Dir's third argument is the table's size in entries, 99 x 36 = 3,564 bytes, but the next variable is 720 bytes on: with more than 20 files `DIR` already runs through `NEW_NAME`, `FM_RECS` and the chapter sector (all rebuilt later), and with 90 or more through `FM_FORCE`. `x032_file_menu` sets `FM_FORCE` to -1 before the list.) |
| 0x06096E8C (12) | `NEW_NAME` | **Live in the file menu's save.** `x032_free_name` writes the new name here *after* `x002_save` filled the buffer, and `x032_save_write` hands the pointer on (`x032_bup_write`, then `x032_bup_verify(dev, name, ...)` at its end): over the buffer it corrupts 12 bytes of the file being saved. The church's and the field's save don't use it (`x032_save_now` passes the system bytes). |
| 0x06096E98 (420) | `FM_RECS` | **Live while the file menu's windows are open** (15 image records, +4 each one's sprite handle): `x032_fm_members` / `x032_face_out` write them at each cursor move (write log: x032_image_redo 0x0608D978/0x0608D98C, x032_face_out 0x0608DAF2-FA, x032_fm_device 0x0608BE5E-6A), and `x032_fm_close` frees the 15 handles from them. The selection's `x032_read` into the buffer comes *before* the close. |
| 0x06097040 (2,048) | the chapter's first sector | **Dead** except at the end of `x032_load_menu` (`s1st_load_at(..., 0x06097040, 0, 0x800)`, then `x003_palette`), after `x002_load` has taken the buffer. |
| 0x06097840 (4 + 1,024) | `FM_FORCE`, `FACES` | **Live while the file menu is open** (the faces' offsets, read by every `x032_face_out`; set by `x032_force_load`); dead once the menu is closed (`FM_FORCE` is set to -1 again at the next `x032_file_menu`). |

*By save path.* (1) **The church's and the field's save** (`x032_save_menu` -> `x032_save_now`, export 13): `x032_bup_init`, `x002_save`
into the buffer, `x032_save_write` with the system bytes as the name, one frame wait, `x032_bup_verify`. It touches nothing in the
5,584 bytes, and no list is live (the menu isn't open), so a bigger buffer is safe *for the write itself*. (2) **The file menu's
save** (`x032_save_menu` after "No", or the debug `Sav`; `x032_fm_do` mode 1): the file picked is read into the buffer first
(`x032_read`, windows open), the windows are closed (`x032_fm_close`, which reads `FM_RECS`), then `x002_save` fills the buffer and
`x032_free_name` writes `NEW_NAME`, then `x032_save_write`. The list build before it already read every file into the buffer over
`DIR`. Every read of a Synchronology file (up to 29,506 bytes) goes into live variables: not safe. (3) **The chapter-end COMPLETE save** has no writer of its own: `x032_save_write` (0x06088B30) is called only by
`x032_save_now`, `x032_fm_write` and the secret file (`x032_secret_file`, 0x1BC bytes, no list), so a COMPLETE save is path (1) or
path (2) (the COMPLETE byte, +34, comes from X002's `x002_save`). *Not traced: which X002 scene call opens the save menu at the chapter's end.*
The load menu (`x032_load_menu`, `x032_complete_any`, `x032_complete_tally`) reads files over `DIR` and `FM_RECS` too.
*Not run as a real-play save:* no state of the three save screens is saved in `Work/runs` (`sc163_end` and `sc163_complete_end` are
the load menu at Gabriel's room, scene 163), and driving the church to its Save entry headless wasn't done; the verdict comes from the
code (`x032.c` is the decompiled original, matching) and from the write log of the load menu (the variables above written at the
named instructions).

*What it would take.* Moving the live variables out of the way: `NEW_NAME` (12 bytes, trivial: any 12 dead bytes), `ORDER` (328),
`DIR` (the real 3,564 for 99 entries, or read entries two at a time with a smaller table), `FM_RECS` (420), `FM_FORCE` and
`FACES` (1,028): 2,508 bytes at least (5,300 with `DIR` at its real size) to a place that nothing else writes while X032 runs.
Then the buffer gets the 1,024-byte gap and the chapter sector (3,072 bytes: **27,416 bytes**), plus whatever the variables
leave: it needs all 5,584 for 29,928. No free run of that size has been found: the 808 bytes at 0x0609FCD8 and 192 at
0x060FC440 (below) are too small. The candidates that are big enough are the library (`BUP_LIB`, 16 KB) and its work area
(`BUP_WORK`, 8 KB), which can only move with a BIOS-side check *(unproven)*, or `RECS` (6,080 bytes, the list's 80 records, needed
whenever the list is). What needs saving and restoring if the variables stay: only reads and the file menu's save conflict, so
the buffer could be *saved and restored* around them only by reading each file into a temporary area, which is what is missing
(none free). A save that doesn't read (the quick save) could use the larger buffer alone.

*Free RAM outside X032, work RAM-H, without the cartridge* (`RAM_SLACK.md`):
- Past the overlay, 0x060A0000-0x060EE227 holds the scene's map, model, sprite and battle data; 0x060EE228-0x060F9DA7 is
  **SGL's draw-job queue, not free** (the queue reached 0x060F6E40 in play and has no bound); from 0x060F9DA8 SGL's matrix
  stack and X005's object pool (to 0x060FC43F). 0x060FC440-0x060FC4FF (192 bytes) is the only unowned run;
  0x060FC500-0x060FE207 belongs to the Magic Range display, the specials block and the monster blocks;
  0x060FE208-0x060FEC5F is the stack's margin.
- Zero in the two X032 states (one scene, the ending's, so not a guarantee): 0x060B2000 28,704 bytes, 0x060BA800 15,488,
  0x060D8E80 14,336, 0x060E6240 14,336; and the queue's 0x060F0E40 20,928 and 0x060F6700 2,304. A field or battle scene
  fills the first four (`SAVES_AND_CAPACITY.md` section 6: over 411 and 1,458 states no 1 KB of work RAM-H is zero in
  all, nothing over 3.3 KB). **No work RAM-H range of 5 KB is guaranteed free, so a buffer outside X032's own BSS would
  overwrite live scene data**: the save menu runs over a live field or battle.

*Work RAM-L (0x00200000-0x002FFFFF), without the cartridge.* No stable free range (`RAM_SLACK.md`, 1,708 states). Zero in
every state of S3's own play only: **0x0020B400-0x0020FFFF (19,456 bytes)**, but every build with the scenario layer puts
GFS's directory table there (S1 from 0x0020B400, S2 from 0x0020B800, the PD Standalone; 12 bytes an entry, up to 1,536
entries, to 0x0020FC00), leaving about 1,000 bytes at the end *(computed from the table size, not read in a state)*; the
Japanese text banks fill the range too. `x032_bup_write(dev, dir, data, flag)` takes any data address (*unproven for low
work RAM*), but no free run is there.

*With the 4 MB RAM cartridge* (0x02400000-0x027FFFFF): none of our builds uses it (SF3X's map in `SF3X_REFERENCE.md` is
research only), so it is wholly free and a 29,548-byte buffer fits (`SAVE_BUF` set to a 0x024xxxxx address; the library
reading from it is *unproven*). But it has no backup memory and the slot is single: a player saving to a Power Memory
cartridge cannot have it in (`SAVES_AND_CAPACITY.md` section 1), and the cartridge-less builds (every Standalone) cannot
use it. So it is an option only for a build that already needs it.

*Written in parts, through the existing buffer.* The library writes one file from one pointer, whole: `BUP_Write` takes the
device, the entry (name, size at +28), the data address and a flag (`x032_bup_write` 0x0608DF90); there is no append, no
seek and no second pointer, and `x032_bup_verify` compares the whole file against the buffer. So one file cannot be streamed
through a smaller buffer. With the 24,344-byte buffer unchanged, two ways:
1. **Two files, one pass each.** Part 1 as today (the S3 body); part 2 (the campaign block 2,640, the continuation record
   about 1,800, the content mark) packed into the same buffer afterwards and written under a second name. The campaign block
   is resident in the layer already (`bank_campaign`, contiguous), so it could be written from its own address without the
   buffer (the continuation record has no resident copy yet). Costs: a second 32-byte header (about one block more in
   467-510), a second directory entry per save, **no atomicity** (a power cut between the files: write part 2 first and
   part 1 last, a pair checksum in both), and the file menu, copy and delete handling pairs (about 300-400 bytes of X032,
   *estimate*; X032 has 3,218 relinked and the other items already take about 2,050).
2. **Compress the S3 body in place, then append the extras to the same buffer.** On the user's own late-game S3 save
   (`Work/saves/mednafen_SFORCE33_01.bkr`, 24,344 bytes) a zero-run coding (the SF3X format, `tools/sf3save.py`; runs of 3
   zeros or more as one byte, literals with a header byte) gives **11,914 bytes (49%)**; the S2 save (16,248) 7,451 and the S1
   save (12,904) 5,738. With the extras (up to 5,162) the Synchronology's file would be about 17,100 bytes: inside the buffer,
   and about 300 blocks instead of 467-510. Costs: a coder and a decoder (the coder reads ahead of where it writes, so it can
   run in place; the decoder needs the file at the buffer's end and expands forward, which works only where the
   compression is better than about 2:1). The worst case is not guaranteed, so a save checks its size before writing; one
   save per scenario measured. Such files are unreadable by an original disc, which the Definitive's own names already
   exclude.

*Result.* The contiguous 5,584 bytes behind the buffer (once shown not live during a save) are the cheapest place: no extra
RAM, no cartridge, a new size case and moved variables. Failing that, in-place compression keeps the buffer at 24,344
bytes with room to spare. Two files is the fallback for any size, at a cost in atomicity and menu code. Outside X032's
BSS there is **no** work RAM-H or work RAM-L run of 5 KB that the game leaves unused, in a build without the cartridge;
the cartridge's RAM is free but not for every player.

### 11.6 Trade-offs

1. **An original disc can't carry a Definitive Standalone's COMPLETE save over.** The original S2 looks for SFORCE31
   files (X032 export 10 (2, 0)), S3 for SFORCE31/32/33 (export 26), the PD for SFORCE3 files; a Definitive COMPLETE save
   is SF3DEF1/2/3. So a player who plays S1 on a Definitive Standalone and S2 on the original disc (or S3 on the
   Standalone and then the original PD) starts without the carry-over. The other way works: every Definitive build reads
   original saves. Options (question 2):
   - (a) Leave it: a Definitive chain and an original chain; Definitive builds read both.
   - (b) An original-format copy at the COMPLETE save: the Standalone also writes SFORCE3<n>_nn when every value fits
     the original disc (item ids back to S1's or S2's own; no character, class, spell or special past the original's
     tables). A second file: S1 224 + 224 blocks; S2 282 + 281 = 563, more than internal memory holds, so only with a
     backup cartridge or after deleting one. About 500 bytes of X032.
   - (c) The COMPLETE save itself in the original format and under the original name when every value fits (as in
     (b)), otherwise under the Definitive name, and the builder says up front which content keeps a build's COMPLETE
     saves Definitive-only. One file. A COMPLETE game can't be played on (S1 and S2 say it is finished, S3 shows
     0x9CA), so an original disc listing it does no harm. About 500 bytes of X032. *Unproven:* that the original discs
     read every game-state byte a Definitive game writes the same way (to test: the original S2, S3 and PD importing
     such a save).
2. **The S2 save is one block bigger than the original's** (282 for 281); S1's and S3's keep theirs.
3. **The Synchronology's save takes most of internal memory** (467-510 of 510 blocks, against S3's 421), which every
   other game shares: a player may have to free memory or use a backup cartridge.
4. **Original saves stay as they are:** a converted game saves to a new SF3DEF file, so the original and the
   Definitive save both show until the player deletes one.
5. **Refusing protects, and also blocks:** a save with a content bit the build lacks can't be loaded at all, even where
   it would mostly have worked (question 3: which mods give a bit).
6. **Names follow the game,** so one file shows in the Standalone and in the Definitive. A save that needed more than
   the Standalone allows (S3's layout for a mod's recruits, the compact layout) is refused there by its bits, which is
   the intent.
7. **The Special Battle's name is the original PD's** (decided), so the original PD sees those saves and, with the
   original's sum, loads them, whatever Definitive content their party holds (question 4).

On the user's question ("If there's no downside to the proposal for standalone integration/experience"): inside the
Definitive builds none was found. Each Standalone keeps its scenario's word, layout, progression and carry-over, and
reads the originals. The downsides are 1 (a chain that goes from a Definitive Standalone into an original disc), 2 (one
block on S2) and 4 (two entries after continuing an original save).

### 11.7 Build order

1. **Measure first (done 22 Nov 2026, 11.5):** X032's room for a buffer of the largest save while it runs (the Synchronology's):
   the 5,584 contiguous bytes behind today's buffer, which are the list's variables (to trace: live during a save?); the list record's spare bytes; X032's and X002's room in the relink with
   today's switches. Unblocks: the choice, for the Synchronology without the cartridge, between that buffer and
   question 6's options.
2. **Names, words, layouts and the trailer:** X032's names from a template per build, the lists' prefixes and sizes by
   layout; the Standalones S1 and S2 back to their own words (0xF310, 0xF321) through `banks_build.py new_game_values`;
   X002's layout constant; the trailer with the content bits (a `save_bit` per save-affecting catalog item); the
   builder's save bar from the real sizes (the templates' save limits: 12,936 for S1, 16,280 for S2). Unblocks: the
   Standalone S1's own file menu (round 19, 1-a), which draws by S1's word; the PD Standalone telling Definitive saves
   from originals (`DEF_SAVE_MARK` in `decomp/pd/x032.c` becomes the trailer's test).
3. **The place names:** the bank files' place-name tables (in the bank file's layout already, `SCENARIO_BANKS.md` §3.1)
   and X032's slot drawing for every word. Unblocks: round 19's answer 3.
4. **The conversions and the import check,** one piece of code for Continue, the carry-over and the PD's party.
   Unblocks: the PD accepting original saves (round 19); Continue with original saves.
5. **The carry-over lists** of S2, S3 and the PD (SF3DEF and SFORCE together), and question 2's option. Tests: the
   user's real-play saves (`Work/saves`: S1 COMPLETE, S2 by chapter, S3) through each chain: original S1 -> Definitive
   S2 -> Definitive S3 -> PD; Definitive S1 -> S2 -> S3 -> PD; and the chosen option against the original discs.
6. **The campaign block in the Synchronology's save** (`bank_before_save` / `bank_after_load` with the block; the
   Definitive's file menu over every scenario; the block's conversion between numbering values). Unblocks: saving in
   the Synchronology at all (no build writes the block yet, `SCENARIO_BANKS.md` §15.4).
7. **The continuation record:** built compact, measured on S1 battle 15 and S2 battle 10, the option set per build where
   it fits; split battles elsewhere use the same record. Unblocks: saving while a battle waits.
8. **The Challenge file,** with the Challenge Battles mod (the format above, the read and write through X032, the
   resident copy).
9. **The mods' and Extensions' blocks** (items past 448 ids, the trainer bits) as those are built.

### 11.8 Questions

`Work/incoming/open_questions_2026-11-14/new_rows_save_design.md`: 7 rows, 14 questions (the names; COMPLETE saves and
the original discs; the content mark and refused saves; the PD's saves; the carry-over of a mod's characters; the
continuation record; the mods' save data).
