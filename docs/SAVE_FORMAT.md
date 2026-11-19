# Save format for Definitive (design, step B1)

The user's decisions (11 Nov 2026, `STRUCTURE.md` §9):
- 100 characters, all with friendship (one byte per pair).
- A tighter save. Fields that change only on promotion (elemental bonuses, equippable weapon types, ...) and the
  names of non-hero characters come from the data files, not the save.

This file designs that save. It builds on the census in `SAVES_AND_CAPACITY.md` §3 and the record writers found in
the decomp's C (11 Nov 2026). Nothing is implemented yet.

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
