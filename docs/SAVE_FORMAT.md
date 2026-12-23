# Save format for Definitive (design, step B1)

The user's decisions (11 Nov 2026, `STRUCTURE.md` §9):
- 100 characters, all with friendship (one byte per pair).
- A tighter save. Fields that change only on promotion (elemental bonuses, equippable weapon types, ...) and the
  names of non-hero characters come from the data files, not the save.

This file designs that save. It builds on the census in `SAVES_AND_CAPACITY.md` §3 and the record writers found in
the decomp's C (11 Nov 2026). Nothing is implemented yet.

**22 Nov 2026:** §11 is the one save design for every build (names, words, layouts, conversions, the content mark, the
extra blocks, the byte budget, the build order). It replaces §6-§7 where they differ.

**23 Nov 2026 (rounds 21-23):** every Definitive save uses one unified layout, the compact layout of §3 at 60 characters
(each scenario keeping its word); §11 is revised to it and stage a-b are built (§11.7). §0's "60 characters: the
original layout" rows and §3.3's file table are superseded by §11.1 for the 60-character builds.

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

*(23 Nov 2026: built in the unified layout, §11.1, with these 93 bytes and sex (+0x0F) in record order rather than the
order of the table below.)*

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

## 11. One save design (22 Nov 2026; revised 23 Nov 2026 for rounds 21-23)

The user agreed on 22 Nov 2026 (round 19: "Sounds good") to one design for every build's saves. **Rounds 21-23 (23 Nov
2026) changed it; this section is revised to them.** What changed is marked *(changed 23 Nov)*. The decisions
(`DECISIONS.md`, "Saves", "Synchronology", "Bug fixes", "Planning"):
1. **One unified layout** for every Definitive save, each scenario keeping its original word: S1 0xF310, S2 0xF321,
   S3 0xF331 (the PD's Special Battle games 0xF332). It replaces round 19's "each scenario's own layout".
2. **Compacted, not compressed** (round 22: "ideally no cartridge, compacted (not compressed) saves"; round 23:
   "Compacted would be the unified layout with the names for non hero characters removed, elemental damage bonus
   removed, etc - anything that's static data based on disc data. Content mods would add to the space required as
   should be counted and displayed on the builder"). So the unified layout is the compact layout of §3 at 60
   characters: each character's fixed record of kept and battle bytes, everything static from the discs rebuilt on load.
   Uncompressed by default (round 22).
3. **The carry-over is unity:** the whole force, every character, with the unified ids (round 21).
4. **File names by game:** SF3DEF1/2/3_nn, SF3SYNC_nn (the Synchronology; SF3DEFS_nn until the user's round 31, 24 Nov:
   "call it SF3SYNC if that's not already used"), SF3_PREM_nn, SF3GLOBAL (was SF3CHAL; 23 Nov).
5. **S3's new game** takes S1's characters from the S2 COMPLETE save when that S2 game imported an S1 save, and reads
   an S1 COMPLETE save only when it didn't (round 22, 1: two 421-block files don't fit together in internal memory).
6. **The COMPLETE file as a save slot:** the next scenario's save menu offers it; saving there replaces it, nothing is
   replaced unless the player picks it (round 22, 2).
7. **Original discs:** no copy for them (round 22: "1a"); the PD's Special Battle saves get a byte sum of the
   Definitive's own, so the original PD refuses them (round 22).
8. **The file list's directory overrun** fixed by capping the list at the room there is (round 22; built:
   `FIX_SAVE_DIR_ROOM`, §11.7 a).
9. **No cartridge** for any Definitive (Standalone or Synchronology), with the bug fixes and room for QoL (round 22).
10. **The waiting battle** (Synchronology split battles): its record lives in X039's free tail at run time; every save
    copies it into the file; saving is always available (round 22, 3; round 23: "No objection").
11. Each scenario's own place names show in the file menu (round 19, 3).

Built so far: §11.7. *(estimate)* marks a figure not measured; *(unproven)* a statement not read in the code or tested.
The questions: §11.8.

### 11.1 The unified layout *(changed 23 Nov: replaces each scenario's own layout and the trailer)*

Built (stage b, `OPT_SAVE_UNIFIED`, `decomp/include/save_unified.h`; the model and the sizes: `tools/save_unified.py`):

| Offset | Size | Field |
|---|---|---|
| +0x0000 | 4 | the size - 8 (X032 writes it) |
| +0x0004 | 4 | the byte sum from +8 (X032; the Special Battle saves: the Definitive's own sum, below) |
| +0x0008 | 4 | the word: S1 0xF310, S2 0xF321, S3 0xF331, the PD's Special Battle game 0xF332 |
| +0x000C | 0x1A0 | the game state |
| +0x01AC | 0x200 | the event flags (bytes 0-0x1D: the force nibbles of characters 0-59; (16 Dec 2026) bytes 0x1FB-0x1FF, at +0x03A7-+0x03AB, with Difficulty Config: its page's values, below) |
| +0x03AC | 0x100 | the depot (0x060311A0) |
| +0x04AC | 0x100 | the deals (0x06030DF0) |
| +0x05AC | 0x6EA | the friendship (1,770 pairs) |
| +0x0C96 | 2 | spare (not written) |
| +0x0C98 | 0x2940 | the 60 monster records, verbatim (a battle save's enemies; a monster's record isn't rebuildable: scenes boost them) |
| +0x35D8 | 60 x 83 | the character records: each record's kept and battle bytes (§2) but +0x19-+0x23, and sex, in record order |
| +0x494C | 32 | the mark: "SF3D", format 2 (1 until 24 Nov 2026: no place name; refused), layout 1 (unified, 60 characters), the scenario (the word's digit; the Synchronology: the active bank, stage campaign), bits (0 a battle save: flag 0x103), 8 Extension steps, 16 bytes of content bits (all 0 until built) |
| +0x496C | 14 | the leader's name (the file menu's row, the directory comment; Ch7 saves have Synbios as leader) |
| +0x497A | 3 x 14 | the heroes' names (characters 0, 7, 20: the only names a player gives, `x032_names_new_game`) |
| +0x49A4 | 24 | the place's name (24 Nov 2026, format 2; round 19, 3): the save's scene in its own scenario's names, ASCII, 0-ended (`su_place`: the active bank's from its bank file, else the text's message `BANK_PLACE_MSG` + scene) |
| +0x49BC | | the build's blocks, each {id, version, u16 size} + data: the storage block (stage h), the continuation record (§11.1.2, stage g; id 3), the campaign block (the Synchronology: id 2, built 25 Nov 2026, §11.1.4), the Skill Tree's block (id 4, version 1, u16 540: the 60 characters' 9 bytes, the last block, content byte +16 bit 0; Skill Tree phase 2, 6 Dec 2026; ENGINE_NOTES "The Skill Tree's state"), a content mod's block |

**Difficulty Config's bytes (16 Dec 2026, dfc1; `OPT_DIFFICULTY_CONFIG`, `config_page.h` `CFG_FB_DC1`-`5`).** The options' Difficulty page keeps its values in event flag bytes 0x1FB-0x1FF (save +0x03A7-+0x03AB), saved and loaded with the flags as they are: 0x1FB HP (bits 0-3) and MP (4-7), 0x1FC Attack and Defence, 0x1FD Agility and Luck, 0x1FE Move (0-3) and HP Regen (4-6), 0x1FF MP Regen (0-2) and Custom (bit 3; the AI row's Custom, the four other choices being flags 0x11C / 0x11D); bits 4-7 of 0x1FF and bit 7 of 0x1FE are never set (flag 0xFFF, bit 7 of 0x1FF, is the warp tables' "no guard" flag on every disc and must stay clear). A percent or points field holds its slider position XOR the default (5), a regen field its points, so a save made before (all zero there) reads as no change. No original scenario reads or writes those flags (the proof: `ENGINE_NOTES.md`, "Difficulty Config"). Not in the global file's options block (the owner's DC1 A: the settings stay with the save); the carry-overs (S1 -> S2: flags 0x380-0x7FF; S2 -> S3: 0x000-0x09F and 0x100-0xBFF) don't copy them, so a carried new game starts at the defaults. In the unified save's campaign block (id 2) the story copies keep their 384 bytes; with the switch their last five stay zero (`SCENARIO_BANKS.md` 7.2).

**18,876 bytes, 326 internal-memory blocks** (S3's original 24,344, 421; 18,852 before the place name). The first 0x35D8 bytes are S3's layout as it
is, so X002 still writes and reads them verbatim and the list reads the game state where it always did.

**The record's 83 bytes** (record order, in the C one 176-bit mask, `su_runs`): +0x0F-+0x18 (10: sex, max HP .. luck),
+0x24-+0x29 (3 spells), +0x2C-+0x37 (12: weapon, accessory, items), +0x45, +0x47, +0x62-+0x71 (16:
weapon skills), +0x74-+0x7E (11: AI word, class, times defeated, kills, cell), +0x80-+0x84 (facing, HP, MP),
+0x95-+0x99 (EXP, AI-controlled, side, battle group, on the field), +0x9B-+0xA5 (11: statuses, poison, charm, turn
skipped), +0xA7-+0xA9, +0xAC, +0xAF. §3.1's per-field offsets are superseded by this order (its 93 bytes and sex, less
+0x19-+0x23: left out since 23 Nov, the user's sheet, round 23's rule standing).
**Sex is kept** (static, but not rebuildable everywhere): a bank's X033 build holds only its own scenario's start rows
(S1's 21, `banks_build.py`), so in the S1 and S2 banks characters 21-59 have no start row (theirs came from S3's new
game, which runs first). 60 bytes.

**Left out, rebuilt on load (93 bytes a record):**

| Bytes | Rebuilt from |
|---|---|
| +0x00-+0x0E name | heroes 0, 7, 20: the save; the others: the text (message 0x13A + id, X003 export 31, as X033's new game writes it) |
| +0x38-+0x43 specials | the character's class row, for each weapon skill up to its level (`x033_weapon_skill`'s rule, §9) |
| +0x19-+0x23 (turns, HP and MP regeneration, the 8 resistances) | the class row's +0x5C-+0x66 (set-class's; the census: equal in every save) |
| +0x4E-+0x61 | the class row's +0x67-+0x7A (slow %, boost %, the element row = the "elemental damage bonus", movement type, AI class, AI weight and slots, weapon and accessory types) |
| +0x44, +0x46, +0x48-+0x4D, +0x72, +0x73, +0x7F, +0x9A, +0xAD | zero for characters (§2) |
| +0x2A, +0x2B, +0x85-+0x94, +0xA6, +0xAA, +0xAB, +0xAE | X002's recompute (export 36), run for each character after the rest |

The class rows come from X033's file (0x1DF; after X002's load has switched the bank, the active bank's build through
its swap: the banks' builds keep S3's class rows), read into X032's save buffer once the records are in RAM (bytes
0x1000-0x54E6 of the file: 17,638 bytes, inside the buffer).

**What the census and the tests show** (`tools/save_unified.py census`; `emu/save_unified_test.py`):
- 109 distinct real S3 saves of the user's (6,540 character records) packed, unpacked and rebuilt with S3's X033: every
  byte but the recompute's equal, except +0x52 (the AI class) in 63 records saved after a battle (every battle zeroes
  it, the rebuild takes the row's; its one reader, `x012_ai_choose`, forces class 0 for unit ids up to 127, so it
  changes nothing) and the 3 debug-edited class saves (73 records with classes the character has no row for).
- In sh2emu on 12 of them with the switch-on X002, X032, X039: `su_save` equals the model byte for byte; `su_load`
  leaves the game state, flags, depot, deals, friendship, monsters and all 60 records as the original's verbatim load,
  except +0x52 as above and +0xAB of characters 0-19 imported from S1 (S1's counter bonus, kept until their first
  recompute in S3; the load's recompute is that first one: the S3 rule decided 11 Nov, §9) and the names, which the
  test state's text spells otherwise than the saves' game (the real-play test checks them, §11.7 b).

**The content mark replaces the trailer** *(changed 23 Nov)*: a fixed place (+0x494C) right after the records, so any
reader finds it whatever blocks follow. An original S3 file has character 28's +0x34-+0x37 there (its third and fourth item words), which would have to be
0x5346 and 0x3344 (ids past every item table) for the mark to match. The 16 content bytes (one bit per save-affecting catalog item) and the 8 Extension steps are as
§11.1 had them for the trailer; they are written 0 until those items exist.

**Content mods add bytes, counted in the builder** (round 23). Each addition is a block of a fixed size per build (the
user's rule: every save of one build is one size), listed for the save bar in `tools/save_unified.py` (`BLOCKS`,
`size()`):

| Addition | Bytes | Note |
|---|---|---|
| the campaign block (the Synchronology) | 2,640 / 2,304 / 2,688 by battle numbering off / 1 / 2; +12 with `OPT_SCENARIO_COLOURS` (2,652 / 2,316 / 2,700) | as built (`BankCampaign` + 4). PWC2 (11 Dec 2026, the owner WC4 B): `BankCampaign.win[4]` (bank 0 S3, 1 S1, 2 S2, 3 PD; three bytes each {colour +0xF5, brightness +0xF6, transparency +0xF9}), the last field, each INACTIVE bank's window settings (the active bank's are the live bytes); the block grows by 12 and its version byte stays (a 2,644 block was never released). A block of the size before (2,640) is still read (`su_camp`: the bytes it lacks 0xFF) and `bank_after_load` gives every scenario the file's own settings, so an old save loads with its settings for all scenarios; a save of a build without the switch is read the same way |
| a Gaiden bank in it | +408 (numbering 1) / +536 (2) | *(computed)* |
| the continuation record | 3,204 (1,604 until 22 Dec 2026) | the worst case of the waterfall battles and, since 22 Dec 2026 (wfw1, the owner's WX3 A), the waterfall's restart copy (§11.1.2) |
| the weapon-type trainer | 8 + 4 at 60 characters | *(assumption)* |
| Extended items past 448 ids | +64 single / +192 the Synchronology, + 4 | *(estimate)* |
| the merchant special | 60 + 4 (1 a character) | |
| the Storage Extension (stage h): a left-out field group kept, each for every character | names 855 (57 non-heroes x 15), specials 720, turns and regeneration 180, resistances 480, element row 60, weapon types 240, accessory types 240, the rest of the class block 660; one 4-byte head for all | built (§11.7 h); every group: 3,439 |
| Extra characters (61-126) | 93 a character + its friendship pairs + a name block | layout 2 (not built) |
| Extended specials, wide monster ids, the personal special, traded spells | 0 | a character's weapon special's high bits (+0x7F) are the recompute's; wide monster ids and monsters' special bits (+0x72, +0x73, +0x7F) are in the monster records, saved whole; the rest is data or the spell slots *(to re-check when each is built: +0x72, +0x73, +0x7F of characters are left out)* |

**Sums.** X032 writes +0 = size - 8 and +4 = the byte sum from +8, as the original does, for every Definitive save but
the PD's Special Battle games (SF3_PREM_nn), which get the Definitive's own sum (round 22: the original PD refuses
them). Built (stage f, `SU_SUM_ADD`): a unified file of word 0xF332 gets the byte sum from +8 plus "SF3D"
(0x53463344); an original SF3_PREM file (no mark) keeps the original's sum, so the Definitive still reads it; the
original's rule (`x032_read`) finds the unified file's sum wrong and lists it broken (`emu/save_unified_test.py sum`,
S3's and the PD's X032).

#### 11.1.1 File names by game *(changed 23 Nov: the layout column is gone)*

X032 opens files by name prefix only (`x032_list` 0x06088544 asks the backup library for "SFORCE3<n>", the template at
0x06088150; a name is at most 11 characters).

| Game | File | Word | Written by |
|---|---|---|---|
| an S1 game | SF3DEF1_nn | 0xF310 | the Standalone S1; the Definitive's Scenario 1 |
| an S2 game | SF3DEF2_nn | 0xF321 | the Standalone S2; the Definitive's Scenario 2 |
| an S3 game | SF3DEF3_nn | 0xF331 | the Standalone S3; the Definitive's Scenario 3 |
| the Synchronology | SF3SYNC_nn (SF3DEFS_nn until round 31) | the active scenario's word at the save (0xF310, 0xF321, 0xF331), the campaign block (§11.1.4) | the Definitive built with the Synchronology |
| a Special Battle game | SF3_PREM_nn | 0xF332, the Definitive's sum | the PD Standalone; the Definitive's PD content |
| Options defaults and Challenge Battles progress | SF3GLOBAL (one file; was SF3CHAL) | its own | every Definitive build |
| a Gaiden game | SF3DEFG_nn (kept for it) | with the Gaiden design | |

No original disc lists a SF3DEF, SF3SYNC or SF3CHAL file. The original PD lists SF3_PREM files; the Definitive's sum
makes it show them broken (above).

#### 11.1.2 The waiting battle's record *(changed 23 Nov: its home)*

At run time the record lives in **X039's free tail**, at 0x060C6D4C-0x060C7390 (reserved 23 Nov 2026 in `tools/decomp/x039_map.json`, above X039's data islands; decision 10; §11.5 measures it): X039 is loaded by `x002_main`
before the first scene and nothing writes its range afterwards in play, except during the ending's movie, where no
battle waits. Every save copies it into the file as a block (1,600 + its 4-byte head, the worst case); every load puts
it back. Saving is always available. **Built (stage g, 24 Nov 2026; `OPT_SAVE_UNIFIED` with `OPT_SPLIT_BATTLE`)**: `su_cont`
(X039, laid out by the relink: only the relinked Synchronology has the home) copies the home's 1,600 bytes (split.h
`SPLIT_REC_ADDR`, else 0x060C6D4C) into a block {3, 1, 1600} after the storage block on every save; `su_prepare` puts it
back on a Continue (the block found among the file's blocks by the file's size) before the records unpack over the blocks,
and clears the home's state byte on a carry-over (`su_import`, `su_carry`) and for a file without the block. 20,480 bytes
without the storage block. sh2emu `cont` step PASS (SYNTHETIC record bytes). The switch flow (arming, capture at the cut,
apply on re-entry) is the Synchronology phase 1's.

*(22 Dec 2026, wfw1: the owner's WX3 "A)": a save made during the waterfall's alternation keeps the restart point whole.)* The
block's **version 2** holds the waterfall's restart copy too (split.h `SPLIT_RST`, 0x06001640: B15 as it stood right after the
ambush's tail, which a fall while both battles are on puts back, `sync_fall.h`; 1,600 bytes): {3, 2, u16 3200}, the record, the
copy; 3,204 bytes with the head. `su_cont` writes both on every save and puts both back on a Continue; a version 1 block (a file
made before, {3, 1, 1600}) puts back the record and clears the copy (that file's fall restarts B15 from its beginning, as before);
a carry-over and a file without the block clear both. The layer's clear of the copy at a load (`banks.c` `bank_after_load`)
runs only for a load without the file's campaign (x018's bank read, a build without the unified save). The Synchronology's file
is then 24,732 bytes with the owner's plan, over X032's buffer: the build takes the larger-save layout of §11.5.4. sh2emu
`cont` step (version 2, SYNTHETIC bytes): `emu/save_unified_test.py`.

**Built and measured (22 Nov 2026; `SYNC_BATTLES.md` "The continuation record", `decomp/s3/splitbtl.c`, `emu/split_battle_test.py`).**
The record is smaller than estimated above: a unit costs a 6-byte bitmap and its non-zero bytes among 41 named fields
(about 11-17 bytes), 60 bytes are fixed. Measured at three real battles' mid-points (a state of each, by the emulator
playing the battle as the AI plays it): S3 battle 1 (6 monsters, 5 characters, round 2) 273 bytes, S2 battle 10 (27 monsters,
2 characters, round 2) 556, S1 battle 15 (30 monsters, 2 characters, round 2) 621-692; S3 battle 2 (12 monsters, round 7) 286.
That is 11% of the same units kept verbatim (5,104 and 5,632 bytes for the two waterfall battles). A **synthetic** worst case
(every present unit with every status set, which no battle reaches) takes 1,581 bytes (S1 battle 15) and 1,425 (S2 battle
10); the capture refuses (returns -1, the record cleared) when fewer than 63 bytes, a unit's most, are left in the block. The block is therefore 1,600 + its 4-byte head;
a build whose largest split battle has few units may take a smaller one (about 15 bytes a unit + 90 plus statuses).
- **Fits without compression** *(changed 23 Nov)*: yes, in every build, with room to spare: in the unified layout the
  tightest Synchronology (numbering 2, a Gaiden bank, the record) is 23,680 bytes, 409 of internal memory's 510 blocks,
  inside X032's buffer as it is (§11.5).
- **With compression**: not needed (and not wanted: uncompressed by default, round 22). The record is already a zero-run
  coding (a bit for a zero byte).
- **Where it waits** *(changed 23 Nov)*: in X039's free tail at run time (0x060C6D4C-0x060C7390), the cartridge's RAM not needed (§11.1.2, §11.5).

#### 11.1.3 The global file SF3GLOBAL (was the Challenge file SF3CHAL; changed 23 Nov 2026)

The user, 23 Nov 2026: "since we have the small file for challenge battles planned, can we have another small save (or
roll it into challenge battles) that reflects the options selected in the main menu Options section, which then serve
as the defaults for any campaign started?"; on the proposal of one global file under a neutral name: "SF3GLOBAL would
be sufficient". So one global file, **SF3GLOBAL**, shared by every Definitive build:
- **The options block, always:** the values of the original options menu (X018 export 0, 0x060895C8; ENGINE_NOTES
  "The options menu (X018) and the config bytes"): Message Speed (game state +0xFC), Message Shadow +0xF8, Window
  Colour +0xF5, Brightness +0xF6, Transparence +0xF9, Sound +0xFD, Voice +0xFA, Auto Camera +0x11B, Battle Guide
  +0x11D, Battle Message +0xFB, Battle Difficulty (flags 0x11C / 0x11D). The main menu's Options (the Campaign
  select's Options entry) writes them; a new campaign's game state takes them in place of the hard-wired new-game
  values. A campaign's own changes stay in its save (the open sheet rows: whether they also update the defaults, and
  the Sound default against the Saturn's own setting).
- **The challenge block, once Challenge Battles is built** (below, unchanged).
**Built (stage i, 24 Nov 2026; `OPT_SAVE_UNIFIED`, `decomp/include/save_global.h`).** The file, 48 bytes (40 in format 1,
the same day's first builds), 2 internal-memory blocks:

| Offset | Size | Field |
|---|---|---|
| +0 | 4 | the size - 8 (`x032_save_write`) |
| +4 | 4 | the byte sum from +8 |
| +8 | 4 | the word 0xF3A0 (`x032_save_write`'s size case 9) |
| +12 | 12 | "SF3GLOBAL" and zeros: the mark, and the directory comment |
| +24 | 1 | format 2 (24 Nov 2026, the options menu's second page; a format-1 file reads as no file) |
| +25 | 1 | the blocks present: 1 the options, 2 the challenge block (not built) |
| +26 | 2 | the challenge block's offset (0: none; **its place reserved**: it follows the options block at +48 when built) |
| +28 | 20 | the options block: +0 set (1 written by the main menu, 2 its Sound set there), then Message Speed (+0xFC), Message Shadow (+0xF8), Window Colour (+0xF5), Brightness (+0xF6), Transparence (+0xF9), Sound (+0xFD), Voice (+0xFA), Auto Camera (+0x11B; off sets flag 0x125, X018's rule), Battle Guide (+0x11D), Battle Message (+0xFB); +11-+15 the second page's game-state bytes as they are (`config_page.h`: +0x112, +0x113, +0x11A, +0x118, +0xF7; 0 the build's default; +0x118's low nibble is Text Pause since 27 Nov 2026, options2a), in every build with the file; +16 Battle Difficulty (flags 0x11C / 0x11D as they are: flag byte 0x23 bits 4-5; +11 in format 1); +17-+19 (26 Nov 2026, options1) the options pages' new rows: event flag bytes 0x38-0x3A as they are (`config_page.h` CFG_FB_*; 0 in a file written before = the defaults), into the flags by `sg_apply`, from them by the Campaign select's Options before SG_WRITE |

- **The resident copy:** 28 bytes at 0x060FC444 (`RAM_SLACK.md`; 20 in format 1): 'SG01' once the file was read or
  written, the options block, the device it was found on.
- **Reading:** `x002_main` calls X032 export 2 with `SG_READ` right after X032's export 11, at every boot: the file from the
  Saturn's memory, else the cartridge, into the resident copy, then the copy into the game state (the title, Gabriel's room
  and the Campaign select run with the stored options). Not in the PD Standalone (its own X032 has no such export yet:
  OPEN_ISSUES).
- **Writing, from the main menu only** (the user's rule, round 25): X032 export 2 = `x032_global` (the retail debug loop it
  replaces ran only from X003's debug menu). The Campaign select's Options entry (the campsel-mockup agent's) calls, with X032
  loaded at 0x06088000 and its export 11 run: `SG_CALL(SG_SHOW)` (the stored options into the game state, the Sound as
  shown kept), then X018's options menu (export 0) on the game state, then X032 again and `SG_CALL(SG_WRITE)`: the game
  state's options into the resident copy and the file, on the device it was found on, else the other (the library's
  result; the save slot cleared). Nothing in a campaign calls it.
- **A new campaign:** X033's new game (`x033_new_game`, every scenario's and bank's build: X002's export 10, the bank's new
  game) takes the resident copy (`sg_apply`, X039 0x060C4DB4) after its hard-wired values; the Sound only once the main
  menu set it (the user, round 25: it follows the Saturn's setting until then). X039 must be in memory (its first export
  word), so X001's power-on new game, before `x002_main`, keeps the hard-wired values.
- X039 pins: `sg_prep` 0x060C2F2C, `sg_done` 0x060C2E5C (X032), `sg_apply` 0x060C4DB4 (X033; 0x060C15A8 until the
  second page's bytes made it 176 bytes for 156).
- sh2emu `global` step PASS: the write (name, size, comment, sum, bytes, the other device on a failure, the slot cleared),
  the read (from the cartridge; none), the Sound not set in the menu following the Saturn's, X033's new game with the
  stored options, with none, and with X039 not in memory.

The challenge block (as designed for SF3CHAL):

One file in backup memory, read and written through X032 (the backup library is set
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

#### 11.1.4 The Synchronology's save (25 Nov 2026; playtest P14 / P15)

**Built** (`OPT_SAVE_UNIFIED` with the layer's `BANK_SYNC`, the all-in-one built with `BANKS_SYNC=1`; every other build
unchanged). Until now a save made in the cut was a single scenario's: **the cut's game state keeps the version word of its
first new game** (the portal into S2's 46.1 runs `bank_new_game` with `other` 1, which writes S2's 0xF321; every later
first entry is the keep path, which puts the word back), so a save as Synbios in S1's Saraband was SF3DEF2_01, word 0xF321,
listed "Scen. 2" (P14), and no campaign block went into the file, so its load took the bank by the word (`bank_after_load`
with no block: S2, single scenario) and played S1's scene number 44 (Saraband Church) from S2's table: row 44 there is
X1BTL237, the Trials' end with the Thunder Wand, with S1's game state (leader 0: Synbios's name in the text, Medion's sprite
from the scene), its end moving on and back (P15). Reproduced on the playtest image (`emu/sync_save_play.py`, report
`Work/tmp/syncsave/repro25b`).

What a save in the cut (the layer's campaign mode `BANK_MODE_CUT`) now writes, and how it loads:
- **The name SF3SYNC_nn** (the user, round 31). X032's scenario digit is `SU_SYNC` (5) while the game is the cut's
  (`x032_save_menu`); X032's `x032_prefix` writes "SF3SYNC" for it (seven characters, as SF3DEF<n>, so `x032_free_name`'s '_' at 7
  stays; not X039's `su_prefix`: its pinned slot, 80 bytes to the next pin, has no room in the relinked layout), `x032_files_count` / `x032_dev_problem` / `x032_fm_message` count and size it as every unified save (one size).
  Its save slot is an SF3SYNC file only: a slot left from another game of the same power-on (a title return keeps X002's
  system bytes) counts as none, so "save here?" never replaces another game's file. A copy of an SF3SYNC file is one.
- **The word of the active scenario** at +8 and in the game state at +12 (`su_save`: S1's bank 0xF310, S2's 0xF321,
  S3's 0xF331): the file menu shows "Scen." with the scenario being played and its place (`su_place` already took the
  active bank's names), and a reader without the campaign block takes that bank.
- **The campaign block** {id 2, version 1, u16 2,636} + the layer's `BankCampaign` (the active bank and the mode, the banks
  entered, each inactive bank's game-state bytes, resume point and story flags 0x400-0xFFF, the switches done, the four
  stores), after the storage block and the continuation record (`su_camp`, X039, relinked only). Every save of the build
  carries it (one size: 21,516 bytes, 372 internal-memory blocks; §11.5's row), a single scenario's too (its mode single).
- **Continue** (the one Continue lists SF3SYNC too: `x032_count_files` and `x032_list` with n 4 take a third prefix):
  `su_prepare` (before the records unpack over the blocks) copies a block whose mode is the cut's into the layer's
  campaign, the area unknown when the bank changes; X002's load (`x002_load`, with `BANK_SYNC`) hands the layer its own
  campaign (`bank_after_load(&bank_campaign, word)`), which it keeps; any other load (no block, a single scenario's block,
  an original file, an import) marks the campaign unread (version 0), so the layer clears it and takes the word's bank, as
  before. The layer is unchanged (0 bytes: its 36 left stay).
- Not in it: the PD's X032 (O26: none of the save stages).
- **The list label** (4 Dec 2026, the owner's round 87 SY3 "A)"; was "Scen. <n>" of the scenario played): the details' first row
  shows "Sync." before the scenario's digit for an SF3SYNC file (`x032_scen_label`: the list record's name at +0 has 'S' at 3 and 'Y'
  at 4; drawn as an ASCII string at the same x, `FM_SCN_X`, no text bank changed), "Scen." (message 0x2D) for every other file.
- **Proof** (25 Nov 2026, real play, `emu/sync_save_play.py` on the all-in-one rebuilt with the fix, the playtest image's
  switches and `BANKS_SYNC=1`: Work/tmp/syncsave/img_sync; states from `emu/sync_run.py` on it; the church reached by a
  SYNTHETIC scene request, as banks_s1test.py's save): (1) Synbios in S1's Saraband church after switch 3: SF3SYNC_01,
  21,516 bytes, word 0xF310 at +8 / +12, mark scenario 1, place "Saraband Church", the campaign block equal to the layer's;
  after a power cycle the Campaign select's Synchronology, Gabriel's Continue lists it as word 0xF310 ("Scen. 1", the
  place; the row's class, "Lv" and "Scen." apart: screenshot proof/s1/05), it loads into bank 1's church (scene 44), the
  campaign 0 bytes different from the save's (cut, bank 1, switches 0-2 done, resume points, story slots, stores), leader
  Synbios, the player in control, 3,000 frames later still the church: **PASS 13 of 13**. (2) Medion at S2's Saraband
  docks before switch 1, saved in S2's church (54): SF3SYNC_01, word 0xF321, the cut with no switch done, loads back into
  bank 2's church with Medion: **PASS**. (3) The cut goes on after the load: `emu/sync_run.py --from` the loaded state
  (Synbios in the church, 3 switches done) plays S1's battle B2 and passes switch 4 (S1 54 -> 8 into S2's 49.16) and
  switch 5 (S2 51 -> 49 back into S1's battle 8), every check ok (Work/tmp/syncsave/after_load). The same checks on the playtest image fail as the user saw (SF3DEF2_01 "Scen. 2",
  bank 2 single scenario at S2's row 44; for Medion the cut lost: mode single). sh2emu `save load list write places slot
  names carry global` PASS on the switch-on and switch-off builds without BANK_SYNC.

### 11.2 Build by build *(changed 23 Nov)*

| Build | Writes | Continue lists | A new game's carry-over lists | Its save slots also offer | Also |
|---|---|---|---|---|---|
| Standalone S1 | SF3DEF1_nn | SF3DEF1; SFORCE31 (converted) | none (S1 starts the series) | | SF3CHAL |
| Standalone S2 | SF3DEF2_nn | SF3DEF2; SFORCE32 (converted) | COMPLETE S1 games: SF3DEF1, SFORCE31 | the COMPLETE file the new game took (decision 6) | SF3CHAL |
| Standalone S3 | SF3DEF3_nn | SF3DEF3; SFORCE33 | COMPLETE S2 games, else COMPLETE S1 games (decision 5); COMPLETE S3 games (New Game+) | the COMPLETE file the new game took | SF3CHAL |
| PD Standalone | SF3_PREM_nn (its Special Battle games, the Definitive's sum). X1F3BKUP's "Scenario III backup data" stays an original S3 save, SFORCE33_01, for the original S3 disc | its own SF3_PREM files | the party: SF3DEF3 and SFORCE33 of any progress (`PD_STANDALONE.md` §9.3), each through the import check | | SF3CHAL |
| Definitive (all-in-one) | SF3DEF1/2/3_nn (single campaigns), SF3SYNC_nn (the Synchronology, §11.1.4), SF3_PREM_nn | SF3DEF1/2/3, SF3SYNC; SFORCE31/32/33 | as the Standalones; SF3SYNC for the PD content. Gabriel's "Will you continue?" after S1 and S2 carries the game in RAM, with no file | as the Standalones | SF3CHAL |
| Enhanced (a preset of the Definitive) | as the Definitive; Extra characters a layout of their own (layout 2: 61-126 records, not built) | as the Definitive | as the Definitive | | SF3CHAL |
| Reference; Base (Scenario 3) | unchanged: SFORCE33, the original | | | | |

**The carry-over is unity** (decision 3): the whole force, every character (0-59) with its unified id, the depot,
deals, friendship, gold and settings, and the earlier scenario's flags as the originals take them. Not the originals'
fixed ranges (S1 0-19 into S2; S1 0-19 and S2 20-39 into S3). For S3's new game (decision 5): an S2 COMPLETE save
whose game imported an S1 save (its flag 0x160) already holds S1's characters, so S3 reads only it; an S1 COMPLETE save
is read only when the S2 game had none. *Open details, for the build of stage d:* which flags of the source each
scenario takes (the originals' byte ranges stay unless a question changes them), S2's character 31 becoming S3's 7
(the original's swap, §6), and what the Synchronology does (no file: the game carries on in RAM).

**As built (stage d, 23 Nov 2026; the reading taken, for the user to confirm, §11.8 (3)):** the originals' two
carry-overs stay as they run, and unity is added to them: *every character the source game had in a force* comes over
with its record (and force nibble), besides the originals' ranges. A character outside the range that the source game
never had keeps the new game's record: in an unmodded game, the S1 file's records 21-59 are S3's X033 records from
power-on, never played, and taking them would replace S2's own start records (S2's Medion, Julian ...) with them.
- *S2's new game* (S2's X1DREAM, X032 `fm_do` load k 0: the S1 COMPLETE file read whole, then the new game's word back):
  `su_import` (X039 0x060C1BF0): records 0-20 and every character with a nibble in the file; the others the new game's.
- *S3's new game and the PD's import* (X032 `fm_do` k 9, X002 export 32): `su_carry` (X039 0x060C37C8). An original
  file goes to export 32 as it is (the original's carry, bit for bit). A unified file is unpacked, the characters
  outside export 32's range that its game had in a force are taken (record and nibble), the records go back to the
  word's own layout (S1 21 / S2 40 at +0x23F8) and the depot and deals back to S1's / S2's byte per id (`su_bytes`:
  S3's X1DREAM 0x06060584 and S2's 0x0605F84C read them so), then export 32 runs as the original's (its flags, ranges,
  S2's 31 into 7, the heals) and the characters are rebuilt (`su_rebuild`).
- *S3 importing an S1 save (US1 A, 3 Dec 2026, `answers_85.md`: "A) sounds more stable, go for it"):* S3's new game lists the COMPLETE
  files of every scenario (`x032_file_menu` k 9, FM_SCEN 0), so an S1 file is offered and goes through `su_carry` / export 32 as
  before: characters 0-19 and 20's name, the force nibbles, flags 0x380-0x7FF. One import per new game (one file picked; with both an
  S1 and an S2 save the player picks one: an S2 file that imported S1 already holds S1's characters and outcomes, flag 0x160). New:
  of the S1 file's flags, the ones S1 AND S2 both write keep S3's assumed Scenario 2 value (`x002_carry_over`'s F310 branch, under
  `OPT_SAVE_UNIFIED`, only when the game state's word names S3, not the PD's import): **0x406** and **0x46F**, both set. Found in the
  scene C of S1 and S2 (every `x002_flag_set` / `_clear` of 0x380-0x7FF): S2 writes only 0x3B2 (its own won flag, clear in S1's
  file too), 0x406 (X12BAL_6, the scene S1's X1BAL_6 runs: once, then set) and 0x46F (X1ANAJI, when 0x463 and 0x45E are set and
  0x46D clear). S3 reads neither (CAMPAIGN.md: readers S1 X1STRI and S2 X1ST2OLD); the 0x46F value is X033 export 6's no-import
  guess; 0x406 has no value in S3's lists, S2's scene always leaves it set. Writers made through raw memory are not in the scan.
  Proof: `emu/us13_import_play.py` (real S1 COMPLETE file and a labelled synthetic one with both cleared).
- *Decision 5's second read* (an S1 COMPLETE save when the S2 COMPLETE save's game had none) is not built: it needs
  S3's X1DREAM to offer a second file (only S1's) after an S2 import without flag 0x160, and which of the S1 file's
  flags it takes (§11.8 (3)).

**What the file menu shows** for an entry: the class and level, "Scenario 1", "2", "3", "Synchronology" or "PREMIUM";
COMPLETE where S1's and S2's originals draw it; the place name from the save's own scenario (round 19, 3); a refused file
greyed, with its reason when picked.

**The first row's layout, as built (25 Nov 2026, `OPT_SAVE_UNIFIED`; playtest P14: "'Lv' is clipping with the class name
for Synbios"):** `x032_fm_detail` draws the class name (message 0x19F + class) at x 12, "Lv" at 109 (was 72), the level at
125 (was 88), "Scen." (message 0x2D) at 147 (was 0x8A), the scenario's digit at 0xBA as before. The translated class names
run to 93 pixels (Sacred Dragon; Pegasus Knight 92, Dragon Master 91; Synbios's Swordsman 70, which met "Lv" at 72),
measured with each bank's own font over every text bank of the all-in-one: S3's root, S1's and S2's folders hold the same
107 names (the X033 builds' 142 class rows use 83 of them; S1's own and S2's own class names are not in any bank). So the
widest ends at 105, "Lv" 109-122, the level 125-140, "Scen." 147-177, the digit 186-193. (The translation's own X032 moved
"Lv" and the level of an S1 save to 88 / 104: `TRANSLATION_CHANGES.md` §2; the C is the original's.) sh2emu `places`
step: the positions for S1, S3, COMPLETE and original files.

**The place names, as built (24 Nov 2026, `OPT_SAVE_UNIFIED`):** the save carries its scene's name (+0x49A4, format 2),
so any build's file menu shows it whatever text is loaded (S1's and S2's names are in no loaded text: the Standalones'
text banks hold S3's shared part, and an S1 COMPLETE save is listed in S2's and S3's games too).
- *Where the names come from:* the translated discs' text holds one name per scene row, in row order: S1 0x593 + row
  (0x5B9 is row 38's "Opening 1*", the first field scene; 0x5BF row 44's "Saraband Church"; rows 0-37 the battles and
  system scenes), S2 0x1E5 + row (0x21B row 54's "Saraband Church"), S3 0x20A + row, the PD 0x20B + row. The scene rows'
  "location" field (S1 0x593 + location - 1, the original S1 file menu's) names fewer places: `Work/data/S1/scenes.csv`'s
  place column shows rows 38-57 as "FSS Suspension Bridge" by it. The port's bank data (version 11) already holds the
  per-row names; `banks_build.py place_block` appends them to each S1 / S2 bank's X033 build at 0x6000 as ASCII ('PLC1',
  u16 count, u16 offsets, the names; X033's whole load at a new game stays inside the 0x06078000 overlay's 32 KB). Not in the
  bank file: the layer has about 100 bytes left (15,500 of 15,600) and reading a root file needs its directory switch.
- *At a save* (`su_save` -> `su_place`, X039): in S1's or S2's bank (`BANK_ACTIVE` 1-2) the block through X033's file id
  0x1DF, which the bank's swap maps to its build (the block's first two sectors in one read, `SU_PLACE_READ` 4,096 bytes,
  into X032's buffer from 0x4A00; 18 Dec 2026: O81's read of the table's sector, then the name's, stopped S1 saves at places
  whose names are past 0x800 on the CD error screen, as a second read of one file started in the frame the first ended
  never ends, ENGINE_NOTES "Two reads of one file in a row"; `banks_build.py` stops a block longer than the read); the S3 and PD banks and builds without the layer: X003's decoder on message `BANK_PLACE_MSG` + scene. sh2emu
  `bankplace` step PASS (S1 rows 44, 6; S2 rows 54, 46; the S3 bank's text).
- *In the file menu:* `x032_list` copies each listed unified file's name into X032's 1,024 dead bytes behind its buffer
  (0x06096674, 24 bytes a record, 42 records; the record's +26 its entry + 1), and `x032_fm_detail` draws it right-aligned
  at x 0xC4 through `su_place_out` (X039 0x060C1998: X003's string export, the width from the loaded font). An S1 / S2
  COMPLETE file shows COMPLETE there, as their originals; an original S3 file S3's message 0x20A + scene as before;
  original S1 / S2 files no place (as S3's original lists them).
- sh2emu: the `save` step (the place = the text's, e.g. scene 54 "Destonia Church"), `list` and `places` PASS; the bank
  path in real play (§11.7.1).

**One Continue in the all-in-one (24 Nov 2026, `OPT_SAVE_UNIFIED` with `BANK_ALL`):** the file menu's Continue (load k 1,
`x032_fm_setup`) lists every scenario's games whichever scenario's Gabriel scene opened it (FM_SCEN 4: `x032_list(4)` asks
SF3DEF and SFORCE3 and keeps words 0xF31x-0xF33x, the secret file and others broken; the count `x032_files_count` which
4); the loaded save's word takes the game into its bank (`bank_after_load`). Saving over a file (save k 1) keeps the
scenario's own. With the Campaign select's flow (title -> the generic Gabriel's room -> the list -> each scenario's own
Gabriel scene), each scenario's own file menu shows the one Continue; a Continue entry on the Campaign select itself can
open the same menu (X032 export 6, mode 0, command 1). sh2emu `continue` step PASS.

### 11.3 Conversions *(changed 23 Nov)*

**A unified file into the game** (built, stage b): the first 0x35D8 bytes as they are; the records expanded in place
(the last first, each record's 83 bytes to the stack before its 176 are cleared and filled); X002's load (export 31);
then each character's left-out bytes rebuilt (§11.1) and its stats recomputed. The blocks (campaign, the record) are
taken out of the buffer before X033's file is read into it (stages campaign and g).

**An original save into a Definitive game** (stage c). The original file is never written: the next save goes to a
SF3DEF file, so both stay listed.
1. Its size must be the one its word names (12,904, 16,248 or 24,344 bytes); its sum is checked as now.
2. An original S3 file (24,344 bytes, no mark): loaded as it is (S3's layout is the unified layout's first part and
   its records are whole). Built (stage b).
3. An original S1 or S2 file: widened to S3's layout (S1's 21 records at +0x23F8, S2's 40; 34 monsters at +0xC98; the
   records past them from the build's new game, X033's start force) and its items mapped to their registry ids
   (`Work/registry/items_remap.csv`, records +0x2C-+0x37, the depot and the deals). Built (stage c, `su_widen`, X039
   0x060C5700): the depot and deals, which S1 and S2 keep a byte per item id (S3: a nibble, or a byte from 150 for its
   22 rare items), go into the build's counts through X002's count set on a Continue, and stay a byte per id for a
   carry-over (the X1DREAMs read them so); the list shows the file as the original lists it (+0x23F8). An original of
   another size than its word's is refused (`su_refused`, X039 0x060C2E60: SF3X's compressed saves). Item 0's byte (10
   in four of the user's late S1 saves, "no item") is left out.
4. The import check (round 19 (a), every listed file): each record's class has a row, each item, spell and special id
   is in the build's tables, the depot and deals hold nothing past the last item. A failure refuses the file.

**Carry-over at a new game** (stage d, built: §11.2 "As built"): `su_import` and `su_carry`; X002's export 32 stays
the original's and runs inside `su_carry`.

**The class rows and S2's Julian** (found 23 Nov 2026 by a census of the user's 232 S1 and S2 saves against X033's
rows): S3's X033 (and the banks' builds, which keep its rows) has no row for character 31 with class 0x20, S2's Julian:
S3 numbers him 7. `su_fix_row` takes 7's rows for 31 in an S2 game (game state word 0xF32x): his record rebuilds exactly
(124 saves). S1's character 20 (Medion's record on the S1 disc, never in S1's force) has class-row bytes of S1's own
(+0x19-+0x23, +0x4E-+0x5E differ from S3's row for him in all 108 S1 saves); a unified file rebuilds them from the build's
row, which the Standalone S1's own games have anyway (its X033 keeps S3's rows), so only an original S1 save converted
by a Definitive save changes them.

**S2's Julian in the unified game is 7** (dfx1, 22 Dec 2026): the S2 bank's scenes name him 7 (tools/port/charmap.py), so
`su_widen` moves an original S2 file's Julian from 31 to 7 (his record, force nibble and friendships with the others; 31
takes the game's record, nibble 0, friendships 0), and `su_carry` puts a unified S2 file's Julian back at 31 (7's record
to 31, the nibbles and friendships swapped) as the records go back into the original layout, so X002's F320 (31 into 7)
carries the file as the original's. Both are `su_julian` (save_unified.h), one copy of the code, in `su_widen` (`su_carry`
calls `su_widen(buf, -1)` for it). A unified S2 file an earlier build saved from a continued original S2 game (31 of class
0x20 or 0x48: Julian still at 31) is carried as it is (no swap). `su_fix_row` is as before dfx1: in an S2 game 31 takes 7's
class rows, which such a file's Julian needs; S3's Gracia at 31 (never in S2's force) has no row of 7 for her class, so
after a Continue her class-row bytes stay 0 in the S2 game, unseen (X002 writes S3's 31 whole at the carry).

**The campaign block between battle-numbering values:** as before (off into 1 or 2: the inactive banks' won flags and
rounds from the shared tables; 1 or 2 into off only without a Gaiden bank and with no id reused).

**A Definitive save into an original disc:** never (decision 7: "it's not expected for players to try and continue a
Definitive save on an original disc"). Original discs don't list SF3DEF files; the original PD lists SF3_PREM files and
finds their sum wrong.

**What can't convert, and what the player sees:**

| Save | Why | The file menu |
|---|---|---|
| A modified disc's save of another size (SF3X's: compressed with a 32 KB block, `SAVES_AND_CAPACITY.md` §1) | the size isn't the word's | greyed: "can't be used" |
| A save with ids past the build's tables | the import check | greyed: "content this game doesn't have" |
| The secret file (0xF390, SFORCE39_01) | not a game | as on the original (debug) |
| A unified file with a content bit or step the build lacks | the mark | greyed, as the second row |
| A unified file of a newer format | the mark's format | greyed: "made by a newer version" |

### 11.4 Compatibility cases and failure modes *(changed 23 Nov)*

| Case | What the build does | What the player sees |
|---|---|---|
| An original save of the build's own scenario | listed, checked, converted on load (§11.3) | the save as on the original disc, with the scenario's own place name |
| A save with a content bit the build lacks | refused | greyed; "made with content this game doesn't have" |
| A save needing a bigger Extension step than the build's | refused | the same |
| A save needing a smaller step, or fewer mods | accepted; the build's extra state starts at its defaults | the save as made |
| A save from a newer build (a mark format the build doesn't know) | refused | greyed; "made by a newer version" |
| A save with a wrong sum | as now | the original's broken entry ("Can't use this record") |
| A Definitive save on an original disc | never listed (names) | nothing |
| A Definitive Special Battle save (SF3_PREM) on the original PD | listed (the same name), its sum wrong (decision 7) | the original's broken entry |
| A Standalone's game in the Definitive, or the reverse | listed when the bits and steps allow | the save as made |
| A game of another scenario in a Standalone | not listed for Continue; COMPLETE games of earlier scenarios listed for the carry-over | |
| Internal memory too full to save | the original's device check (X032 export 27) with the unified size; the message's block count the unified file's (326 blocks, the BIOS's count: the original's 203/255/381 were short of its 224/281/421) | the original's message |
| Internal memory too full to save, an original save in it that frees enough (2 Dec 2026, US3 B; 3 Dec 2026, US5 B and US6 B) | the file menu's New file, Saturn's memory, opens the game's own file list (its two windows, rows as the Load list) holding the original saves (SFORCE3<1-3>, at most 8, newest first) whose deletion would free enough, under a help window with "Not enough room in storage." / "Which save do you want to overwrite?"; the cancel button leaves (nothing deleted); the confirm button picks, the help window gives way to a label "This save will be permanently lost" and the game's own yes / no (`x032_replace_ask`); yes deletes the picked file and writes, no changes nothing. Listed only when the memory's free blocks (BupStat +16) plus the file's blocks (BupDir +32) reach the unified file's 326 (`x032_replace_find`): with real originals (S1 224, S2 281, S3 421 blocks) that is one file at a time, two or more only with originals under 93 blocks | the offer; with no such original the message above |
| More than 20 files on one device | `FIX_SAVE_DIR_ROOM`: 20 listed (the library's order) | 20 entries per device |

Refusing rather than loading follows the user's rule ("I just don't want players loading their files and having the game
break", 20 Nov).

### 11.5 Byte budget per build *(changed 23 Nov: recomputed for the unified layout)*

**The limits.** Internal memory: 510 blocks of 64 bytes, a file taking (bytes + 30) / 58 rounded up (the BIOS's count:
a 30-byte entry, a 2-byte block number per block, 60 bytes a block; S3's 24,344: 421); one file at most 29,548 bytes.
X032's save buffer: **24,344 bytes** (0x0609075C-0x06096673), and 1,024 bytes behind it that nothing uses while X032
runs (measured 22 Nov, below), so a file up to **25,368 bytes** needs no variable moved. A Power Memory cartridge has
1,024 blocks of 512 bytes. The 4 MB RAM cartridge keeps nothing at power-off.

| Build, save | Body | Blocks inside | Bytes | Internal blocks | Room in X032's buffer (24,344) |
|---|---|---|---|---|---|
| any Standalone (S1, S2, S3), the Definitive's single campaigns, the PD's Special Battle games | 18,876 (18,852 before the place name, 24 Nov 2026; the rows below keep the old body) | 0 | **18,876** | **326** (the originals: S1 224, S2 281, S3 421) | 5,468 |
| the Synchronology, battle numbering off | 18,852 | 2,640 | 21,492 | 372 | 2,852 |
| the same, with the continuation record | 18,852 | 4,244 | 23,096 | 399 | 1,248 |
| the Synchronology, numbering 1 and a Gaiden bank | 18,852 | 2,712 | 21,564 | 373 | 2,780 |
| the same, with the record | 18,852 | 4,316 | 23,168 | 400 | 1,176 |
| the Synchronology, numbering 2 and a Gaiden bank | 18,852 | 3,224 | 22,076 | 382 | 2,268 |
| the same, with the record | 18,852 | 4,828 | **23,680** | **409** | 664 (1,688 with the dead 1,024) |
| *for comparison:* the earlier design, S3's layout, the Synchronology numbering 2, a Gaiden bank, the record | 24,344 | 4,828 + 32 | 29,204 | 505 | -4,860 |
| The Challenge file | | | 76; 140 with a Gaiden bank *(estimate)* | 2; 3 | |

*Correction:* the table of 22 Nov gave "the Synchronology in the compact layout at 60 characters" as 24,008 bytes (415
blocks). That added the campaign block (2,640) to §0's compact field-save formula, whose 3,396-byte constant already held
the campaign block's earlier estimate (1,600) and two depots per force (now in the campaign block's stores). Without the
double count (and with the 83-byte record) it is 21,492 (above).

**The result for the no-cartridge target (decision 9):**
- **The Synchronology fits X032's buffer as it is**, in every variant, with the continuation record. The file menu's
  variables need not move (the plan of 22 Nov, "What it would take" below, is not needed). Content mods' blocks (§11.1)
  have 664-5,492 bytes in the buffer by build, and 1,024 more behind it at no cost; past 25,368 bytes a build would need
  the variables moved (to X039's tail: §11.5.2) or the cartridge, which the builder shows.
- **Internal memory**: a Standalone's save takes 326 blocks, so one Standalone save plus a COMPLETE save of another
  doesn't fit (652 of 510), as two S3 saves didn't on the originals; decision 5 (S3 reads one COMPLETE file) and
  decision 6 (the COMPLETE file as a save slot) are what make the chain work in internal memory alone. A Standalone
  save and the Challenge file: 328. The Synchronology: 372-409, with the Challenge file 374-412.
- **Code room**: the helpers (pack, unpack, rebuild: about 940 bytes) are in X039, not X032 (§11.5.2); X032 grew by about
  120 bytes (the list and the write) and the sum checks about 150, leaving 2,940 bytes packed with the Definitive preset (pieces of 100 at most).

#### 11.5.1 X039 and the title's load menu (measured 23 Nov 2026)

The question: does the title's load menu (S3: Gabriel's room's file menu, scene 1 and the load menu at scene 163; the
Standalones: their own title flow, scene 2 the title and 4 X1DREAM's file menu) run before X039 is loaded? **No.**
- *Code:* `x002_main` (0x0602C7E4) queues X032 (0x1DE, 0x06088000) and X039 (0x1E1, 0x060C0100) and waits for them
  (`s1st_load_file(chapter)`) before X032's export 11 and before the first scene; every title, file menu and load runs
  inside its loop (`decomp/s3/x002.c` 1637-1647).
- *S3's states* (`Work/runs/scenes`; `Work/tmp/savebuild/x039_resident.py`): `sc1_end` (Gabriel's room, the file menu),
  `sc163_end` and `sc163_complete_end` (the load menu): X032 loaded, X039's 29,404 bytes equal its file but 4 bytes of
  its variables, its relinked tail range (0x060C3BBC-0x060C7390, 14,292 bytes) equal in all three. `sc0_end` (the title)
  the same, X032 not loaded.
- *Write watch on the Standalone S1* (tonight's nightly image, 2026-11-23, power-on to frame 7,000, the writes core over
  0x060C0100-0x060C73DC; `Work/tmp/savebuild/x039_watch.py`, `x039watch_s1.json`): the BIOS writes the range at frames
  11-472 and 1ST (0x060136DA) 0x060C0100-0x060C2AFE at frames 104-105 (the boot, before any X039); the loader (1ST
  0x0601D7F2) writes X039 whole at frames 1079-1085 in the title scene (2.1); X032's export 11 runs at 1108; X1DREAM's
  file menu (4.1) from 1866 to the new game at 4611, then scenes 43.4, 38.1, 39.1: **no write to X039's range from frame
  1086 to 7000.**
So X039's tail is available for the file menu's variables and the waiting battle's record wherever X032 runs; the
exceptions stay those of `Work/analysis/coresident_2026-11-22.md` (before `x002_main`'s first load; X1ENDING's movie).

#### 11.5.2 X039's free tail: the budget (round 23; corrected 23 Nov 2026)

*(changed 23 Nov 2026: `Work/analysis/x039_scrutiny_2026-11-23.md`)* The relinked layout (the Standalones S1 and S2 and the
Definitive) has **not** one 14,292-byte block after X039's code: four of X039's data islands (464 bytes the PCM player
reads on every voice clip: 'NONE' 0x060C4AB8, the chunk tags 0x060C54F8, the channel bits 0x060C5954, the bit-count table
0x060C5CEC) and TURN_ORDER_STRIP's pin `x039_ts_show` (0x060C4C20) lie in it. Every use is now in X039's allocation table,
`tools/decomp/x039_map.json` (`x039_map.py check` holds it against the C; `x039_map.py free CODE_END` lists the pieces). Its uses:

| Use | Bytes | State |
|---|---|---|
| X039's own islands inside the span | 464 (never placed over: the relinker keeps them) | live |
| the unified save's and the strip's helpers | part of X039's relinked code: with SAVE_UNIFIED, TURN_ORDER_STRIP, FIX_PCM_RETURN and SCENARIO_BANKS the code ends at 0x060C5084 (unrelaxed; 10 pins), with the switches off at 0x060C3BBC | built (stages b-h) |
| the waiting battle's record (data) | 1,604 at **0x060C6D4C-0x060C7390** (the region's end: `relink_modules.py` ends X039's code below it; relinked builds only) | reserved; stage g |
| the file menu's variables (`NEW_NAME`, `ORDER`, `DIR`, `FM_RECS`, `FM_FORCE` / `FACES`) | 0 (2,508 if ever needed: not, the unified save fits the buffer) | not needed |
| left for code placement (other modules' overflow, `coresident_2026-11-22.md` §6) | **6,912 in 4 pieces with every switch on** (the largest 3,936, 0x060C5DEC-0x060C6D4C); 11,940 in 6 pieces with the switches off | |

The packed layout (the Standalone S3, the PD Standalone) has no one tail: X039's dead slot ends (708, 632, 596, 468 ...)
hold the helpers (HELPERs, each in an original function's dead tail: the scrutiny's §7 lists every one); the waiting
battle exists only in the Synchronology (the relinked Definitive).

*(22 Dec 2026, wfw1)* **Two corrections to this section.** (1) The 1,024 bytes behind the buffer are **not** free: `x032_list`
keeps the place names of the listed files there (`SU_PLACES`, 0x06096674, 42 x 24 = 1,008 bytes: written while the list is
built, read by `x032_fm_detail`), so a file larger than 24,344 bytes would be overwritten by the list (and write over the names)
in a build without §11.5.4; the builder's room was 25,368 until this date. (2) The Synchronology's continuation block was not
in the builder's sum. Both are fixed: the builder counts the block (3,204 bytes with the Synchronology) and its room is 24,344,
or 26,428 with the larger-save layout (§11.5.4), past which it refuses the build.

#### 11.5.3 RAM where a save larger than 24,344 bytes could be built (measured 22 Nov 2026; kept for reference)

With the unified layout no build needs more than the buffer and the dead 1,024 bytes behind it; the measurement stays
for a content-heavy build.

*Measured* = read in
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

*Result (22 Nov, superseded 23 Nov by the unified layout, which fits the buffer: §11.5).* The contiguous 5,584 bytes behind the buffer (once shown not live during a save) are the cheapest place: no extra
RAM, no cartridge, a new size case and moved variables. Failing that, in-place compression keeps the buffer at 24,344
bytes with room to spare. Two files is the fallback for any size, at a cost in atomicity and menu code. Outside X032's
BSS there is **no** work RAM-H or work RAM-L run of 5 KB that the game leaves unused, in a build without the cartridge;
the cartridge's RAM is free but not for every player.

#### 11.5.4 The larger-save layout (22 Dec 2026, wfw1: the owner's WX3 "A)")

A build whose file is larger than X032's buffer (`save_unified.h` `SU_BIG`: `SU_BYTES` > 24,344; the Synchronology with the
restart copy, 24,732 bytes with the owner's plan) moves the file menu's list memory out of the way of the file, into the
chapter sector (0x06097040, 2,048 bytes):

| What | Before | `SU_BIG` | Bytes |
|---|---|---|---|
| `SU_PLACES`, the listed files' place names | 0x06096674 (42 names) | 0x06097040 (41 names: the list's 41st file and later show none) | 984 |
| `ORDER`, the list's order | 0x06096A74 | 0x06097418 | 328 |
| `DIR`, the library's directory read | 0x06096BBC (up to 99 entries asked) | 0x06097560 (at most 20 entries asked and kept: `DIR_ROOM`, as `FIX_SAVE_DIR_ROOM` does) | 720 |
| `NEW_NAME`, the free name | 0x06096E8C | 0x06097830 (ends 0x0609783B, before `FM_FORCE` 0x06097840) | 12 |

The buffer then runs from 0x0609075C to `FM_RECS` (0x06096E98, which stays): **26,428 bytes** (`SU_ROOM`; `_Static_assert`s
in `save_unified.h` stop a build whose file is larger, and the builder refuses it first). *Why the chapter sector is free for
them (from the C):* its only writers are `x032_load_menu`'s end (`s1st_load_at(chapter, 0x06097040, 0, 0x800)`, then
`x003_palette` reads it) and the layer's window palette (`banks.c` `BANK_PALETTE_BUF`, in `bank_after_load` during
`su_load`'s X002 load); both run after the list was built and the file chosen (`x032_fm_do` reads `list[FILES[4]]` before the
load and the save), and `NEW_NAME` is written after `x002_save`. The PD's import variant (0x060970F0) is the PD Standalone's,
whose file is 18,876 bytes (no `SU_BIG`). The emulator check of reads and writes over 0x06096674-0x06097848 during the file
menu's list, a save and a load: `emu/range_watch.py`, the wfw1 handover. Without the larger layout the alternative was the
cartridge (the owner's WX3 A asked to try this first). Saves stay uncompressed.

| Build (the owner's plan) | File | Internal blocks | Room |
|---|---|---|---|
| S1 or S2 Standalone | 18,876 | 326 | 24,344 (+5,468) |
| the same with the Skill Tree and Extended Items (xit3, layout A: +68) | 19,488 | 337 | 24,344 (+4,856) |
| the all-in-one with the Synchronology (campaign 2,652 + continuation 3,204) | 24,732 | 427 | 26,428 (+1,696) |
| the same with Extended Items (+196) | 24,928 | 431 | 26,428 (+1,500) |
| the same with the Skill Tree and Extended Items | 25,472 | 440 | 26,428 (+956) |
| the all-in-one with numbering 2, a Gaiden bank, the continuation and every storage group | 28,743 | 497 | refused |

(`python -I tools/save_unified.py sizes` prints these; the measured sizes of the wfw1 builds are in its handover.)

### 11.6 Trade-offs *(changed 23 Nov)*

1. **Original discs can't continue a Definitive chain** (decision 7, accepted: "1a"). Every Definitive build reads
   original saves.
2. **One Definitive save per internal memory.** A unified save takes 326 of 510 blocks, so internal memory holds one
   (two would take 652). The originals held two S1 saves (448) or an S1 COMPLETE save and an S2 game (505), but one S3
   save. The chain S1 -> S2 -> S3 works in internal memory alone through decisions 5 and 6 (one COMPLETE file read; the
   COMPLETE file offered as the slot to save over); a second save needs a backup cartridge or a deletion. The user's
   reasoning in round 21 ("the two aren't able to exist on the same internal ram simultaneously") holds for the unified
   layout. Question 11.8 (2) names the one lever that would give two saves.
   *(2 Dec 2026, US3 B)* With no room, the save menu offers to write the unified save over an original save (see 11.4's row); the
   original is lost on yes.
3. **The Synchronology's save** takes 372-409 blocks (the earlier design: 467-510).
4. **Original saves stay as they are:** a converted game saves to a new SF3DEF file, so both show until the player
   deletes one.
5. **Refusing protects, and also blocks:** a save with a content bit the build lacks can't be loaded at all.
6. **A load reads X033's file** (10 sectors) to rebuild the left-out bytes: about 70 ms at 2x *(estimate)*, inside the
   load's fade.
7. **+0x52 and +0xAB after a load** (§11.1): the AI class takes the row's value (no effect: its reader forces class 0
   for characters) and S1-imported characters lose S1's counter bonus at the load instead of at their first recompute
   in S3 (the S3 rule, decided 11 Nov).

### 11.7 Build order *(changed 23 Nov: the stages of the brief, with their state)*

| Stage | What | State |
|---|---|---|
| a | The file list's directory overrun (`FIX_SAVE_DIR_ROOM`, X032 `x032_list`, S3's and the PD's) | **built, on main** (77678d3): off byte-identical; `emu/fixbatch_test.py save_dir save_dir_pd` PASS; catalog `save-dir-room-fix`, in the Definitive preset |
| b | The unified layout's writer and reader (`OPT_SAVE_UNIFIED`): X002's layout constant, the helpers in X039, X032's save, load, list, write and sizes (S3's and the PD's X032); original S3 files load as before, original S1/S2 files refused | **built** (in no preset; catalog `unified-save`, planned): census and sh2emu tests (§11.1); real play on an S3 image: §11.7.1. The relinked Standalone S1: its image test is queued (§11.7.1) |
| c | Names by game (SF3DEF1/2/3_nn, SF3DEFS_nn) and the per-build listing (Continue: the game's own name plus the original's, converted; S1/S2 originals widened); each scenario's own word | **part built** (sh2emu `names` step PASS): new files SF3DEF<n>_nn (`x032_free_name`), the count and the list take SF3DEF<n> and SFORCE3<n> on each device (S3's and the PD's X032; the X039 helper `su_prefix` 0x060C1650), an original file loaded gives no save slot so it is never written over (`x032_load`), the Standalones S1 and S2 take their own words 0xF310 / 0xF321 with the switch (`banks_build.py new_game_values`), also at power-on (the layer's `bank_reset`, `BANK_BOOT_WORD`: X001's boot new game is S3's X033, 0xF331, so Continue after a power cycle listed S3's files: §11.7.1). +0x19-+0x23 left out (the 83-byte record; census and sh2emu PASS). **S1/S2 originals widened** (`su_widen`, `su_refused`; sh2emu `widen` step: the user's 108 S1 and 124 S2 saves and 2 SYNTHETIC equal the model after `su_load` with the S1 Standalone image's relinked X002; their list records equal the switch-off X032's). The Synchronology's SF3SYNC (was SF3DEFS) and the place names: built since (§11.1.4, §11.2) |
| d | The carry-over of the whole force (unity) and S3's single-file import | **built but decision 5's second read** (§11.2 "As built"; sh2emu `carry` step, the user's real COMPLETE saves: S1's, S2's (its S1 import, flag 0x160), S3's through `su_carry` as original and as unified files equal X002's export 32 on the original in every region (but +0xAB of the carried characters, recomputed, and the non-heroes' names, the text's); S1's into an S2 new game through `su_import` equal the original's whole load; a unified chain S1 COMPLETE -> S2 new game -> S2 COMPLETE (SYNTHETIC: word, COMPLETE and flag 0x160 set by hand) -> S3 new game brings S1's characters 0-19 (7 aside: S2's Julian) as the S1 file has them; unity, SYNTHETIC: character 45 in force 1 in the S1 game comes over in both). The blocker of the earlier note is gone: export 32 no longer meets a unified file. Not yet: decision 5's second read |
| e | The COMPLETE file as a save slot | **built** (24 Nov 2026): the new game's import keeps a unified COMPLETE file's slot (`x032_load` for S2's k 0; `x032_fm_do` k 9 no longer clears it); `x032_save_menu`'s "save here?" answered yes on a slot SF3DEF<m>_nn of another scenario deletes it and saves under the scenario's next free name (`su_slot`, X039 0x060C1930, through X032's exports 21 and 23); "No" replaces nothing; an original file never gives a slot. sh2emu `slot` step PASS; real play: §11.7.1 |
| f | The PD's sum for SF3_PREM saves (`SU_SUM_ADD`, under `OPT_SAVE_UNIFIED`, S3's and the PD's X032) | **built** with stage b: sh2emu `sum` step PASS (written sum + "SF3D"; the switch-on read takes the unified and the original file; the original's rule refuses the unified one) |
| g | The continuation record's home in X039's tail and its block in the save | **built, the save side** (24 Nov 2026, with `OPT_SPLIT_BATTLE`; §11.1.2): sh2emu `cont` step PASS |
| h | **The Storage Extension** (the user, 23 Nov 2026: "we might as well add an Extension for Storage ... Certain mods which affect those 'removed' areas of character storage would necessitate bringing them back"; then "We need to spit out resistances, and elemental damage bonuses, and weapon type also"). The unified record is the floor; each field group it leaves out and rebuilds can be kept instead, for every character, written and read whole: the groups below. A mod's manifest names the groups it changes (`keeps_fields`); the Extension (Core's Extensions, `storage-extension`) turns on just those (or the player sets one on), each its own switch (`OPT_SAVE_KEEP_<GROUP>`); their bytes show on the save bar; the content mark's first Extension step byte (+8) holds the groups, so a build without one of them refuses the save (a save with fewer groups loads, the rest rebuilt). In the file: the storage block, the first block after the names, {id 1, version 1, u16 bytes} then each group's runs in bit order, each run every character's bytes in turn. On a load the block waits in the monster records' RAM (0x060312A0) while the records unpack over its place, goes into the records, and that RAM is cleared again. With every group the Synchronology's file passes X032's buffer and the 1,024 bytes behind it (24,931 bytes at numbering off fits by 437; 27,119 with numbering 2, a Gaiden bank and the continuation record does not): the builder warns (the file menu's variables moved, not built, or the 4 MB cartridge). | **built** (no mod uses it yet: mods are parked): X039 `su_store` 0x060C18F8, `su_keep` 0x060C6104, `su_prepare`, `su_fix` / `su_fix_row` leave a stored group as the file has it; `su_refused` moved to 0x060C1CB0 (the mark). sh2emu `storage` step: a state with every left-out field changed by hand (SYNTHETIC) saved and loaded by a build of each single group, of every group and of none: each stored group as changed, the others the class row's; the block equals `tools/save_unified.py storage_block`; refusals (a group the build lacks) and acceptances (fewer groups) as above. `tools/builder/test_storage_extension.py`: SYNTHETIC manifests (one a group, one of three) turn on exactly their groups' switches and add their bytes to the save bar; the all-in-one template adds the campaign block and warns past the buffer |
| i | **SF3GLOBAL** (the user, 23 Nov 2026; 11.1.3): the options block written by the main menu's Options, read as a new campaign's defaults; the challenge block added when Challenge Battles is built | **built** (24 Nov 2026; 11.1.3): read at boot, written by X032 export 2 for the main menu (the Campaign select's caller), taken by X033's new game; the challenge block's place reserved. sh2emu `global` step PASS |

The groups (record offset, bytes a character; the class row's source):

| Group (`keeps_fields`) | Bit | Record | Bytes | Characters | Rebuilt from (when not kept) |
|---|---|---|---|---|---|
| `names` | 1 | +0x00-+0x0E | 15 | the 57 non-heroes (0, 7, 20 are always in the file) | the text, message 0x13A + id |
| `specials` | 2 | +0x38-+0x43 | 12 | 60 | class row +0x4E + 3j + l for each weapon skill's level |
| `turns_regen` | 4 | +0x19-+0x1B (turns, HP and MP regeneration) | 3 | 60 | class row +0x5C-+0x5E |
| `resistances` | 8 | +0x1C-+0x23 (8 x s8) | 8 | 60 | class row +0x5F-+0x66 |
| `element` | 16 | +0x50 (the element row: the elemental damage bonus) | 1 | 60 | class row +0x69 |
| `weapon_types` | 32 | +0x5A-+0x5D | 4 | 60 | class row +0x73-+0x76 |
| `accessory_types` | 64 | +0x5E-+0x61 | 4 | 60 | class row +0x77-+0x7A |
| `class_rest` | 128 | +0x4E-+0x4F (slow %, boost %), +0x51-+0x59 (movement type, AI class, AI weight, 6 AI slots) | 11 | 60 | class row +0x67-+0x68, +0x6A-+0x72 |
| - | The place names (round 19, 3) | **built** (24 Nov 2026; §11.2 "The place names, as built") |
| - | One Continue for every scenario's saves in the all-in-one | **built** (24 Nov 2026; §11.2) |
| - | The campaign block in the Synchronology's save (§11.1, block 2), SF3SYNC_nn | **built** (25 Nov 2026; §11.1.4). The import check: not built |

#### 11.7.1 Real play (23 Nov 2026)

On a copy of tonight's S3 Standalone image (nightly 2026-11-23 `img_s3`, the Definitive preset, packed) with X002, X032
and X039 rebuilt with the same preset plus `SAVE_UNIFIED` (`tools/disc/build_disc.py --replace`, the three files in
place; the three equal tonight's when built without the switch), `emu/save_unified_play.py ... --points early --cycle
early` (Beetle, no input but the title taps; outputs `Work/tmp/savebuild/play_s3p`):
1. **An original real save loads as before.** The user's Ch1 save (`ExternalBackupRAM-Sc3-Ch1.bin`, SFORCE33_02, made
   at the flagship church's priest, scene 44) in internal memory, the game booted and Continue taken in Gabriel's room:
   the game state, flags, depot, deals, friendship and all 60 character records equal the save's bytes.
2. **Saved in the unified layout.** At the priest: Save, "make a record?" Yes, New, the Saturn's memory: X032's buffer
   holds word 0xF331, 19,512 bytes, the mark "SF3D"; the file is SFORCE33_01 (names by game come with stage c).
3. **Loaded after a power cycle.** Continue (the newest record first) loads SFORCE33_01 into scene 44: the game state and
   flags equal those at the save; the character records too, but +0xAB of the S1-imported characters (expected, §11.1)
   and the names of 22 characters (30, 31, 40-59: the user's game spelled them otherwise, e.g. "Hedoba", this image's
   text "Hedva"; the heroes' names kept).
4. **Again, a save of this image's own game:** saved at the priest, power cycle, Continue: **0 bytes of the 60
   character records and the game state differ**; one flag byte (0x06030FC0, flags 0x100-0x107, the scene loop's).

**The Standalone S1** (relinked, the S1 bank's X033 swap; `tools/builder/build.py definitive-s1 --enable unified-save`,
`emu/banks_s1test.py` boot, base, `save`, `save --reset`; outputs `Work/tmp/savebuild/bt/<tag>`, logs
`Work/tmp/savebuild/<tag>_*.log`):
5. *Image of 23 Nov morning (tag su1):* a save at S1's Saraband church (row 44; the church reached by a request from the
   base: SYNTHETIC) writes word 0xF310; Continue after the title return loads it (the records equal). **After a power
   cycle Continue began a new game (scene 43.4):** X001's boot new game is S3's X033, so the game state's word at the
   title was 0xF331 and X032 listed scenario 3's files (traced: X032's digit 3, files 0; ENGINE_NOTES "The game state's
   word at power-on").
6. *With the fix (bc28318: the layer's `bank_reset` writes `BANK_BOOT_WORD`, the boot bank's word; tag s1v, image
   `Work/tmp/savebuild/img_s1v`):* the save is SF3DEF1_nn, 18,852 bytes, word 0xF310, the mark; the title return and
   Continue as before; **the power cycle (970 frames to the title) and Continue: the church after 3,112 frames, the player
   in control, word 0xF310, all 60 character records equal to those at the save**, the game state but one byte (+0x28,
   as before 18 Nov) and the flags but one byte (0x06030FC1, as before).
7. *With stages c and d (main 7f4ddb3: the widening, `su_import` / `su_carry`, the helpers moved; tag s1x, image
   `Work/tmp/savebuild/img_s1x`):* the relinked build lays the new X039 helpers out and the same two runs give the same
   results (the title return and the power cycle: the church, word 0xF310, all 60 character records equal).

The no-cartridge verdict (decision 9): **no blocker found.** Every build's save fits X032's buffer and internal memory
uncompressed; the code is in X039's tail and X032's own room; nothing needs the cartridge.

### 11.8 Questions *(changed 23 Nov)*

The round-19 rows (`Work/incoming/open_questions_2026-11-14/new_rows_save_design.md`) were answered in rounds 21-23.
New, from building stage b (23 Nov: on the user's sheet with these recommendations as the assumptions; a blank answer
lets them stand, so 1 is built, +0x19-+0x23 left out, and 2 waits for stage g's proof):
1. **+0x19-+0x23 (turns, HP and MP regeneration, the 8 resistances: 11 bytes a character, 660 in all)** were kept on
   11 Nov "for design freedom". They are static class-row data (only set-class writes them, from the row's +0x5C-+0x66;
   the census finds them equal to the row in every save), which round 23's rule ("anything that's static data based on
   disc data") would leave out. Leave them out (an 83-byte record, rebuilt from the row on load; a mod that gives a
   character other values adds them back as its block, counted in the builder), or keep them? *Recommended: leave them
   out* (round 23's rule; one mask and one copy in the code).
2. **Two saves per internal memory.** The 60 monster records are 10,560 of the 18,852 bytes; they are kept whole
   because a scene boosts its monsters and rebuilding them from the battle's placement is unproven. Rebuilt from the
   placement with only what the battle changed laid over (the continuation record's coding, measured at 11 % of the
   records whole; a fixed block for the worst case, about 3,200 bytes for 60 monsters *(estimate)*), a save would be
   about 12,150 bytes, 210 blocks: two saves (and the Challenge file) fit internal memory. Do that, or keep one save per
   internal memory? *Recommended: do it after stage g* (it reuses the record's coder), once a test shows the placement
   rebuilds each battle's monsters exactly; until then whole. Phase 1 (2 Dec 2026): §11.9 (the proof so far, the design).
3. **Unity's reading in the carry-over (stage d, built as below; new 23 Nov 2026).** "The whole force, every character"
   is built as: the originals' carried ranges (S1 0-20 into S2; S1 0-19 + 20's name, S2 20-39 and its S1 import 0-19,
   S3 all into S3) *plus every character the source game had in a force* (record and force nibble). A character the
   source game never had keeps the new game's record: taking the S1 game's untouched records 21-59 (S3's X033 records
   from power-on) would replace S2's and S3's own start records. Unmodded games carry exactly what the originals carry;
   a mod's cross-scenario member comes along. The flags stay the originals' ranges. Keep this reading, or take every
   record whatever the source game did with it? *Recommended: keep it.* Decision 5's second read (an S1 COMPLETE save
   when the S2 COMPLETE save's game had none): S3's file menu would offer the S1 saves after such an S2 import; take
   from the S1 file only characters 0-19 and their nibbles (the S2 file's flags, gold and depot kept), or also S1's flags
   that the original S1 import takes (0x000-0x04F, 0x380-0x7FF; these would overwrite the S2 file's)? *Recommended:
   characters only* (not built until answered).


### 11.9 Rebuilt monsters: the proof and the design (phase 1, 2 Dec 2026; no engine change)

Question 2 of 11.8 (decided 23 Nov, round 24: "(a) rebuilt from the battle's placement plus what changed ... if A can be proved,
that's optimal"): is a battle save's monster table (60 records, 10,560 of the 18,876 bytes) reproducible from the placement, so a
save keeps only what the battle changed? Stage g's continuation coder (`decomp/s3/splitbtl.c`) is the "what changed" half.

**How a battle's monsters are made** (read in `decomp/s3/x012.c`, `x019.c`, `x007.c`):
- `x007_battle` (0x0605A1D0) with flag 0x109 clear: scene hook 18, `x002_scene_files`, flags and rounds reset, X019 loaded
  (file 0x1D5 at 0x060A0000), then **`x012_battle_deploy`** (X012 export 8, 0x06074BF8). With 0x109 set (a load or a return from
  another scene) it skips all of that: the records are whatever RAM holds. A battle save sets it on load, so today's records
  come whole from the file.
- `x012_battle_deploy`: bank load (`OPT_WIDE_MONSTER_IDS`: the battle's monster rows), scene hook 26 (may replace it), next
  monster id 0x80, characters 0-59 off the field, then for each placement table k = 1-4 of the battle file (52-byte rows from the
  pointer array at 0x0605E024; +0 monster code, +2 x, +4 y, +6 and +8 item, +13 kind, +15 AI mode, +16 facing, +17 side, +48
  flags, +50 a flag number): `x012_deploy_members(k)` (the characters) and **`x012_deploy_monsters(k)`**, then X019's two passes
  ("Ally Dragon" 0xB7 and "Monster" 0xBC spots from the stored monsters in flag bytes 0xE80+8n / 0x180+8n), then scene hook 27.
- A monster: `x012_monster_init(unit, id)` (export 70): record cleared, +0 = 6, +1..+8 = 0, +0x10-+0x5A from the 76-byte row of
  that id (X019's table, or the battle's bank row), +0x78 the id, +0xAF = 0xFF; then attack and defence less the worn items'
  rows (+6, +7), the difficulty (flags 0x11D, 0x11C: attack +25 % / +50 %, defence +25 % / +50 %), carried items marked
  0x2000, the slot's item given; placed (cell, facing, side +0x97, group +0x98, on the field +0x99); `x012_stats_from_base`
  (+0x82-+0x94 from the maximums); AI mode bits (a random draw, `s1st_random(6)`, for mode 3: in the AI word, which the record
  codes); statuses cleared; `x002_recompute`.
- Inputs of the whole set-up: the battle file (placement tables, hooks), the monster rows, the item rows, flags 0x11C / 0x11D,
  the stored-monster flag bytes, flag 0x244 (table 5), the force (X019's room count), the scene-local flags 0x200-0x2FF that
  hooks may read, and one random draw. After it, play writes the records (combat, AI, statuses, reinforcements moved onto
  the field by `x012_unit_move_to_group`).

**The proof** (`emu/usmon_proof.py`; its table `emu/usmon_report.py`; both in branch usave-monsters): the game's own code in the
tracing Beetle core. A battle row's scene state (`emu/scene_states.py`'s sc<N>_load.state: the battle file just in RAM,
deployment ahead; S1, S2, the PD in the unified image) is loaded, the monster table cleared, and
- **real play**: the user's save is written in as the loader does (game state, event flags with 0x103 and 0x109 cleared, depot,
  deals, characters; never its monsters), the battle runs its own fresh set-up, and the table is read at the frame
  `x012_battle_deploy` returns (the core's call capture: entry, then the caller's return address; one frame for S1 and S2,
  280 frames for S3 battle 108, 5,640 for S1 battle 15, whose intro plays first). That table, "the set-up", is compared
  byte for byte with the save's own 60 records. The entry is a clean scene entry with the save's flags: what the load of
  a battle save would do under 11.9's design. The S1 and S2 saves are put into the image's banks by a poke, not by the
  Definitive's own import (SYNTHETIC load of real data); no PD save exists.
- **played rows** (every battle row of S1, S2, S3, the PD, 169): the set-up of a row from its scene state (SYNTHETIC entry:
  the debug scene select's) and then 3,500 frames with the player's side AI-led (SYNTHETIC play), the table compared with
  the set-up at 500-frame steps: which bytes the battle changes, and whether it creates units.
Each byte that differs is sorted: **kept** (the coder's 41 fields and the 16 current-stat bytes), **in the model** (below) or
**outside** (what a record of that shape would lose).

*Result so far* (11 real saves run by hand, 2 Dec; the queued sweep over all 247 battle saves, 82 S3 / 95 S2 / 70 S1, and the
169 rows is in the handover, `emu/usmon_report.py` prints it):

| Save (the user's) | Battle | Set-up units / in the save | Bytes differing | Not kept by the 41 fields |
|---|---|---|---|---|
| S3 Ch1 01 | 81 | 6 / 6 | 0 | none |
| S3 Ch5 14 | 98 | 38 / 38 | 3 | none |
| S3 Ch2 09 | 88 | 36 / 36 | 161 | +0x00 (6 -> 1, 6 units), +0x05 (8 units), +0x31 (5) |
| S3 Ch4 06 | 96 | 31 / 38 | 227 | +0x31; 7 stale records |
| S3 Ch6 09 | 105 | 22 / 39 | 63 | none; 17 stale records |
| S3 Ch7 09 | 108 (60 monsters) | 60 / 60 | 421 | +0x31 (14 units) |
| S2 Ch2 06, 09 | 50 | 27 / 27 | 39, 187 | +0x31 |
| S2 Ch4 14 | 58 | 34 / 34 | 142 | +0x31, +0x59 (5 units) |
| S1 Sc1-1 28 | 10 | 17 / 23 | 36 | none; 6 stale |
| S1 Sc1-2 08 | 15 | 30 / 32 | 56 | +0x59 (2 units); 2 stale |

- **The set-up reproduces every byte the battle does not change**: stats, spells, rows, items as given, boosts and difficulty
  (the 41 fields hold what play wrote). In all 11, no byte outside the lists above differed; no unit the save has on the
  field is missing from the set-up. *Stale records* are slots of an earlier battle (maximum HP set, +0x98 = +0x99 = 0, HP 0):
  the deployment clears only +0x98, +0x99, +0x82 and +0xAF of the slots past its last unit, and every reader of the engine
  goes through those; a rebuilt table has zeros there (a new game's state).
- **Four things the 41 fields of the continuation coder do not carry** (found in these 11 and by the first played rows): the
  item words +0x2C-+0x37 (a kill drops the carried item, +0x30/+0x31; a monster uses one), +0x00 and +0x05 (the init's 6 and 0:
  changed in play on some units of S3 battle 88 and in the played PD row 4, battle 38), and the AI's action slots +0x54-+0x59 (a used slot is
  zeroed: +0x59 5 -> 0). The model adds all of +0x00-+0x08, +0x2C-+0x37, +0x54-+0x59: 61 kept fields.
- **Units created in play**: none in the 11 (S1 battle 10's 6 extra records were stale, side 0 and off the field). The sweep
  lists any slot that has +0x98 or +0x99 set in the save and is absent from the set-up ("late"); the model gives such a unit
  its whole record (a 22-byte bitmap and its non-zero bytes).

**What a save keeps per monster** (`usmon_proof.model_bytes`, the coder of `splitbtl.c` widened):
- two 60-bit present maps (monsters, characters; 8 bytes each); a monster slot absent from its map is cleared on load;
- per present slot: a bitmap over the 61 kept fields + 1 bit for the 16 current-stat bytes +0x85-+0x94 (8 bytes), and the
  non-zero kept bytes (absent = 0, as the coder does; the value overrides the rebuilt one whatever it was). The kept fields:
  +0x00-+0x08, +0x2C-+0x37, +0x45, +0x47, +0x54-+0x59, the AI word +0x74-+0x77, cell +0x7C-+0x7E, facing +0x80-+0x81, HP and
  MP +0x82-+0x84, +0x96-+0xAF; the stat block only when a status that changes stats is on (`split_stats_on`);
- a created unit: a 22-byte bitmap over its 176 bytes and the non-zero ones;
- two bits: flags 0x11C / 0x11D as the set-up read them (the options menu can change the difficulty during a battle; the
  rebuild runs with the saved pair and puts the current one back), and the battle id (as the continuation record's +4).
The units' typical cost: 9 + about 11 bytes (characters the same, at most about 12 deployed). **Sizes**: measured (model, 11 saves) 440-750 bytes for 22-38 units and 1,217 for
the 60 monsters of battle 108 (older 41-field list; the sweep gives the largest of 247). The worst case, every kept byte non-zero
and every unit's stat block: 8 + 9 + 61 + 16 = 94 a unit, 5,650 for 60; with the continuation record's own assumption (every
status on, no item or slot bytes: 63 a unit) 3,790. **Recommended block: 3,300 bytes (+4 head)**, the earlier estimate (monsters and the deployed characters): more than
twice the largest measured, the capture refusing (as the continuation record's, "63 bytes left" rule) in a state no play
reaches. A build whose largest battle has fewer units sizes it by units x 63 + 80 (S1, S2: 34 units: 2,220).
**Saves**: 18,876 - 10,560 + 3,304 = **11,620 bytes, 202 blocks** (a Standalone, the Definitive's single campaigns, the PD); two
saves and SF3GLOBAL take 406 of 510. The Synchronology with numbering 2, a Gaiden bank and its continuation record:
11,620 + 2,692 + 1,604 = 15,916 bytes, 276 blocks (one save, as today's 409).

**The rebuild on load** (the continuation record's own path, `x007_battle` with `x039_split_begin` / `x039_split_resume`):
1. X032 reads the file; its mark says format 3 (monsters coded; a format 2 file, monsters whole, loads as today); `su_prepare`
   puts the block where the record waits and the unpack leaves the buffer's monster area zero.
2. X002's load writes game state, flags, depot, deals, friendship and characters (the saved ones, as now); the monster table
   stays zero; the scene is the battle's row (game state +0x10), flag 0x103 is the battle save's mark.
3. `x007_battle` finds the record of this battle (the id byte): the intro hooks (slots 18 and 4) are skipped, flags 0x11C /
   0x11D take the record's pair, scene-local flags 0x200-0x2FF are cleared for the set-up (the sweep's first runs left them as
   saved and passed; a second sweep with `--clear-local` is queued only if one fails), X019 is loaded, `x012_export8()` runs the
   deployment, the pair and the local flags go back, then **the record is laid over the monsters** (present units: the kept
   fields; created units: whole; absent slots: cleared) and flag 0x109 is set: X007 resumes as the engine's own resume does
   (`x007_map_return` rebuilds the map objects from the records' cells).
4. The deployment's member pass writes the characters too (cell +0x7C-+0x7E, facing +0x80-+0x81, AI word, +0x98, +0x99, +0x97,
   +0xA5, +0xAF): the record's *characters* part (the coder's, as the continuation record has it) lays the saved ones back,
   so the record is the coder's two unit tables without the game-state parts (round, fronts, camera, turn list, flags are in
   the save already). Checked on the sample: after the set-up of S3 battle 88's save the 10 present characters differ from the
   file's only in +0x7C-+0x7E, +0x80, +0x81, +0xAF (the record's own fields); nothing outside them.
Cost of a load: the set-up's own time on top of today's, 0 frames (S1 and S2 saves measured) to 280 frames (S3 battle 108
with its hooks, where the intro hooks of 18 and 4 are skipped in the real path: measure with the build). 

**Room** (`tools/builder/data/codespace.json` of 1 Dec 2026, free bytes): X039 13,844 (its relinked tail pieces: 6,912 in 4, the
largest 3,936 with the continuation's 1,604 home already taken), X032 3,104, X007 4,236 (the relinked all-in-one: 326 spare
with the Synchronology, 414 for S1 / S2: the four `OPT_SPLIT_BATTLE` hooks, 52 bytes, are the only X007 cost, and they now
go into every Definitive build, not only the Synchronology), X002 1,092 (untouched). Estimated, phase 2: a "monsters only"
mode of `split_capture` / `split_apply` (the game-state, flags, joining-list parts skipped: they are in the save) about +100
bytes in X039 over the 856 / 776 of the continuation's, the kept-field widening +40, `su_*` block copies +100 in X039 and +60
in X032. **The wait place is the open point**: 3,304 bytes while the file loads and the scene starts. The continuation home
(0x060C6D4C, 1,604) is too small and is the continuation's; the "second place" (0x06001000-0x06001CFF, 3,328 bytes, the slave
stack's unused depth, `SYNC_BATTLES.md`) fits and was proved free in play, not on the load path (a write watch of a Continue is
the first phase 2 step); X039's 3,936-byte piece fits if code placement leaves it; there is no spare resident RAM (`RAM_SLACK.md`).

**What the proof does not show** (listed, not hidden): (1) the sweep's results beyond the 11 runs by hand; (2) battles without
any real save (the AI-played rows stand in, SYNTHETIC); (3) the load path's characters and flags order (point 4);
(4) the PD, which has no save; (5) an uncommon field no play of ours writes: a byte the coder does not keep reverts to the
set-up's value on load (the effect is that one field of that monster, not a crash), and the sweep's "outside" column lists
every such byte seen.

## Block 5: the Bestiary Trackers (9 Dec 2026, fu3)
After the mark, `{id 5, version 1, u16 size}` and the 4,746 bytes of the counters (14 bytes a listed monster id: S3 112, S1 106, S2 121
ids, bestiary_ids.h), content byte bit 2 for "has the block" (as skill block 4). A file without it loads as zero counters; SU_FORMAT stays 2
(a reader that does not know a block id skips it by its size). The file with the block is 4,750 bytes longer: the all-in-one's longest file
then needs 26,278 bytes (with main 44d68b07's 2,652-byte campaign block; 26,266 when the Trackers were built) where X032's buffer is 25,368 (24,344 + 1,024 dead), so the builder refuses the Trackers on it. The internal memory's
longest file is 29,548 bytes, so the buffer is the limit, not the memory.
On the PC (16 Dec 2026, the owner's BT1, PC Native's option B) the game save has no block 5 (save_unified.h: SU_BT_* 0 and no su_bt under
PLATFORM_PC; content bit clear): the file stays the size without the Trackers, still a Saturn image's file, and the counters (CART_BT's
BT_DATA bytes after its head) go in the `.sf3sav` container's wide key (SF3PC savewide.cpp, a "bt_records" row): written at every save,
read back at every Continue and carry-over, the state cleared (bt_clear) when the container has no row, as the Saturn's su_bt does.

