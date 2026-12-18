# Battles, Gaidens and Challenge Battles: one design (22 Nov 2026)

The user (22 Nov 2026, round 19; `DECISIONS.md`, "Extensions and Tweaks"), on keying everything on (bank, battle id)
from the start and writing one design document before building any of it: "Yes to both". So: per-scenario battle
numbering, the Gaiden bank, Challenge Battles, Vandal and Innovator sets and the battle editor's files all use one key,
(bank, battle id), and this document settles the formats before any of them is built.

Design only, except what is marked built. Facts were read in the decomp's C (`decomp/s3/x007.c`, `x002.c`) and the
docs named; anything not read or measured is *(unproven)*; sizes not measured are *(estimate)*. Addresses are S3's
engine. The questions are at the end (section 9) and as sheet rows in
`Work/incoming/open_questions_2026-11-14/new_rows_designs.md`. **The user's mod brief and full reward list are still to
come:** the parts they decide are placeholders (4.10, 4.11).

**The decisions this design follows:**
- 18 Nov (`MOD_IDEAS_2026-11-17.md` §4): challenge progress is global (a file of its own that the game reads when
  needed); a set force with specific stats (a template); rewards cumulative; option B (a level 0-5 and an Innovator
  flag per battle) with Innovator rewards per battle; Vandal sets hand-made per battle; about 60 Gaiden battles (about
  10 Gaidens, at most 10 battles each, about 6 on average).
- 19 Nov: per-bank battle numbering built for testing (`OPT_BANK_BATTLES`, `SCENARIO_BANKS.md` §15); breakpoint steps
  for every Extension.
- 20 and 22 Nov: every Extension switches itself on, at the smallest step, only when the chosen content needs it; the
  Definitive's numbering is off while the content fits one numbering, per-scenario won flags when it doesn't, value 2
  only if a mod needs it.
- 22 Nov (round 19): one bank for all the Gaidens, an automatic Extension; the gate on S3's battle-id rules built now
  (in progress the same night, another session).
- 22 Nov (the templates' points): (3) forces preset per battle (levels and promotions), not per difficulty; Innovator a
  set force with no transfers or equipment changes; friendships set in both modes, random, weighted by the time a
  character would have been in the party; (4) turn limits only, per battle; (5) difficulty global, the engine's presets
  (difficulty mods may change them); (6) Vandal sets a mix: mostly the same enemies with higher stats, new specials and
  magic, more of them, and new bosses.

---

## 0. In brief

- **The key:** (bank, battle id). Banks: 0 S3, 1 S1, 2 S2, 3 the PD (`banks.h`), 4 the Gaidens (new). Ids 0x00-0x7F.
  Written `S3/0x51`, `GAIDEN/0x0C` in files and sheets.
- **Numbering:** per bank, switched on automatically when the chosen content needs it; the story's ids keep the port's
  values; each Gaiden has a fixed block of ids in the Gaiden bank, so a key means the same battle in every build.
- **Challenge Battles:** 4 bits a battle (a level 0-5 and an Innovator flag), 64 B a bank, 320 B for five banks, in a
  global file of about 8 internal-memory blocks with the reward bits; played from the opening menu, outside any story
  save.
- **Vandal sets:** the listed slots changed and units added, keyed (bank, battle id); new enemy types as rows of the
  monster table.

---

## 1. The engine today

### 1.1 Battle ids, won flags, rounds

- The battle id is game state +0x18 (s16). On a win `x007_battle` (x007.c 4150-4151, 0x0605AF48) writes the round
  counter into game state +0x120 + (id & 127) and sets flag 0x380 + (id & 127): **7 bits**.
- The round counter is game state +0x11F: 0 at the battle's start, +1 at each round's start while the front is the
  group's own (+0x101 == +0x102), at most 100.
- **One numbering for all banks today:** 124 of the 128 ids used (free 0x22, 0x50, 0x78). The port's ids: S1
  0x01-0x21 and 0x79-0x7B, the PD 0x23-0x28 and 0x7C-0x7F, S2 0x29-0x4F, S3 0x51-0x77 (`SCENARIO_BANKS.md` §15.3).
- **Readers** (`SCENARIO_BANKS.md` §15.2): X007's win; X002's save, load and carry-over (`x002_carry_over`, export 32);
  the HQ Bestiary's "met"; 323 flag tests in the scene C (S3 33, S1 210, S2 80, the PD none); X023 (flag 0x3EB, S3's
  battle 0x6B) and X027 (0x3DF, battle 0x5F).
- **What else ties to an id:** X012's rules for S3's battles 90, 99, 100, 101 and above 109; X019's for 98 and 108;
  X013's for 103; X002 0x0602B934 (above 93 when +0x102 = 3); S2's 68, 69 and 77 (gated by `BANK_BATTLE_S2`); the
  Extended monster list's bank file (slot = battle id: 128 slots of 8 KB, 73 rows of 108 B a slot).

### 1.2 A battle's data

- **The scene row** (16 B; S3 169 rows, S1 173, S2 206, PD 30): map, sprite sheet, file, battle id; column 6 is copied
  to game state +0x103 (the multi-front mode).
- **The battle file** (X1BTLnnn, in the scene window 0x0605E000-0x06068000, 40 KB): header slot 3 (+0x24) points at P,
  P+0 at five table pointers (1-3 the forces' layouts, 4 a second front, 5 S3 battle 11's alternate). A table is a fixed
  0x1022-byte block: **52 slots** of 0x34 B (+0 the monster or -1 a force place, +2/+4 x/y, +6 item, +13 group, +15 AI
  mode, +16 facing, +17 side, AI triggers and orders, +48 flags), regions, AI points, paths, spawn points
  (`BATTLE_TABLES.md` §1). Scene stubs 5 (start), 6 (before each turn) and 8 (after each action) may return a result.
- **Counts:** 60 monster units (records 0x80-0xBB; one kept off the field counts); 12 on the field for the force; the
  battle's sheet plus up to 8 more monster kinds from ENEMYS.CHP in a mode-4 row on S3's X007
  (`BATTLE_EDITOR_ORIGINAL.md`, "What fits").
- **Results** (X007): 1 victory, 2 defeat, 62 the egress-like retreat; hard-coded defeats when the leader (game state
  +0x100), character 31, or units 0, 20, 7 or 31 fall (`BATTLE_TABLES.md` §4).

### 1.3 Difficulty

Flags 0x11C and 0x11D (X018's option: 2 x 0x11D + 0x11C, 0-3). X012's deployment raises each monster's attack and
defence: 1 attack +1/4; 2 attack +1/2, defence +1/4; 3 both +1/2. X012's attack scores also read them (table
0x0607BA04).

### 1.4 Friendship

A byte per pair of characters a < b at 0x060304E0 + (b - 1) b / 2 + a: points -100 to 100 (`x002_friend_points`
0x0602B074, export 28; `x002_friend_add` 0x0602B0F0, export 29). Levels at 0, 10, 20, 30 and 45 points (X013
0x06087270); a Soulmate needs 45 and a roll under the pair's rate (0x0608736C). Healing and hitting the same enemy raise
points in battle; a fall drops them.

### 1.5 The scenario layer and per-bank numbering (`OPT_BANK_BATTLES`, built 19 Nov 2026)

The layer is 15,600 B at 0x06024620; at a bank switch it exchanges the live won flags (and at value 2 the rounds
table) with the entered bank's slot (`SCENARIO_BANKS.md` §15.1):

| Value | Per bank | The layer (S1 / S2 / Definitive) | The save's campaign block | A further bank |
|---|---|---|---|---|
| off | story flags only; won flags and rounds shared (128 ids in all) | 15,520 B | 2,636 B | 4 + 4 + 384 B |
| 1 | won flags and story flags; one rounds table | 15,180 B | 2,300 B | 404 + 4 B |
| 2 | won flags, rounds and story flags | 15,580 B | 2,684 B | 532 + 4 B |

Nothing in S3's engine reads the rounds table but X002's carry-over copy, so value 1 loses nothing today.

---

## 2. The key: (bank, battle id)

- **Banks:** 0 S3, 1 S1, 2 S2, 3 the PD, 4 the Gaidens. The same numbers in every build, the Standalones included, so
  a key read from the global Challenge file means the same battle everywhere.
- **The story's ids** are the port's (1.1), unchanged by the switch.
- **The Gaidens' ids:** each Gaiden owns a fixed block of 12 ids in bank 4 (Gaiden k: 12k to 12k + 11; ten Gaidens use
  0x00-0x77), named in its catalog item. The builder numbers a Gaiden's battles inside its block in content order.
  With a fixed block, a Gaiden's key does not move when other Gaidens are added to or left out of a build. A Gaiden
  with more than 12 battles takes two blocks (the user: at most 10 a Gaiden).
- **Text form:** `S1/0x05`, `PD/0x23`, `GAIDEN/0x0C`. The templates' authoring form `gaiden-aspia/0x01` (the Gaiden's
  catalog id and its own battle number) is mapped by the builder.
- **Keyed by it:** the won flags and rounds (live per bank), the monster bank file's slots (one file per bank), the
  challenge records, forces, limits, friendships, Vandal sets and rewards, and the battle editor's project files
  (section 6).

---

## 3. Per-scenario numbering and the Gaiden bank (Extensions)

### 3.1 Per-scenario numbering: automatic

`OPT_BANK_BATTLES` is chosen by the builder from the content (22 Nov):
- **off** while every battle of the build fits one numbering: the Definitive with S1, S2, S3 and the PD (124 ids), every
  Standalone alone;
- **1** when it doesn't: any Gaiden chosen (124 + the Gaidens > 128), or a Standalone with a Gaiden;
- **2** only for a mod that needs per-bank rounds. Nothing in this design does (Innovator reads the live counter, 4.8).

The catalog item (an automatic Extension, `adds: battles`) waits for this design (`SCENARIO_BANKS.md` §15.6, 3).

### 3.2 The Gaiden bank

- **On** only when a Gaiden is chosen (an automatic Extension, 22 Nov). `BANK_COUNT` becomes 5 in that build.
- **What it holds,** as any bank: its scene table, file map, 3,072 story flags (0x400-0xFFF), 128 battle ids, its
  monster bank file, portraits (180 NPC faces), shops, text banks; a bank file on the disc.
- **Its cost at value 1:** 404 + 4 B in the layer and in the save's campaign block. The layer: 15,180 + 408 = **15,588 of
  15,600 B** (12 B left) *(estimate from the measured sizes; the bank's state is the same as any other bank's)*. At value
  2 it would be 16,116 B and not fit without the layer's levers (`SCENARIO_BANKS.md` §8: build-time file ids, unused
  wrappers). The Gaidens' catalog items list S1, S2 and S3 discs: on a Standalone the same numbers apply.

### 3.3 S3's id rules gated to bank 0

A Gaiden's block overlaps S3's ids (0x51-0x77), so S3's id rules (1.1: X012, X019, X013, X023, X027, X002) must test
bank 0 first, as `BANK_BATTLE_S1S2` already gates S3's monster-id rules. **Being built on 22 Nov by another session**
(`SCENARIO_BANKS.md` §15.3); the Gaiden bank waits for it.

### 3.4 The monster bank file per bank

The Extended monster list's file is one per image today (`MON_BANK_FILE`, `banks_build.py`); an image with several
banks needs one per bank, chosen at the bank switch, since the slot is the battle id (`EXTENSION_LIMITS.md` notes).

---

## 4. Challenge Battles

**Superseded in part (18 Dec 2026): `CHALLENGE_BATTLES.md` is the spec now.** The owner's rules of 18 Dec 2026 replace
4.6 (forces preset per battle: now worked out from the battle number) and 4.7 (random weighted friendships: now 2 points
per battle number by pick order), answer B-1 and B-5, and add the global file's unlock and recruit bits (its section 5).
The rest of this section stands as it was written; `CHALLENGE_BATTLES.md` section 3 lists what stands and what changes,
and its section 8 asks each difference (CB-1 to CB-19).

### 4.1 The way in

The opening menu's "Challenge Battles" (catalog `new-opening-menu`, 15 Nov). A challenge is played **outside any story
save**: the launcher builds the game state for the battle, plays it, records the result in the Challenge file and goes
back to the menu. No story save is written, so the battle's won flag and rounds byte, written as usual, are simply
dropped with the game state.

### 4.2 Progress: 4 bits a battle (option B, 18 Nov)

| Bits | Meaning |
|---|---|
| 0-2 | the best level won: 0 none, 1-4 the difficulties, 5 Vandal; 6 and 7 spare (question B-5 may use 6) |
| 3 | Innovator won |

Rewards are cumulative: level k gives every reward of levels 1 to k. Two battles a byte, the even id high (the engine's
convention for the deals' nibbles): **64 B a bank**, indexed by id with no lookup.

### 4.3 The Challenge file

- Global: one file in backup memory that every Definitive build reads (18 and 19 Nov), shown as part of the save size.
  Its name and its place among the saves are the save design's (`SAVE_FORMAT.md`, being written).
- **Layout:** a 16-byte header (magic, version, bank count 5), 5 x 64 B of progress, the reward bits (4.10) *(size to
  come with the reward list; 64 B assumed)*: **400 B, 8 blocks** of internal memory at (400 + 32) / 58 rounded up
  *(estimate)*. Fixed size, all five banks always present, whatever the build holds (the rule of 11 Nov 2026: no
  variable-size saves).
- With no room for it, the Challenge menu says so and plays without recording (`MOD_IDEAS_2026-11-17.md` §4, answer 1).

### 4.4 The launcher

For a key (bank, id) and a mode (level 1-5 or Innovator):
1. the bank entered (the layer's switch) and its scene row for that battle id found;
2. the force written: the preset members' records (class, level, stats, spells, gear, weapon skills: 4.6), the force
   nibbles (joined, group);
3. the story flags the battle's scene tests, set as they stand before that battle in the story (computed by the builder
   from the scene C's flag tests and the screenplay data *(unproven: not built)*);
4. friendships (4.7), the difficulty flags (4.5), gold and the depot empty;
5. for a Vandal level, the battle's file and monster slot redirected to the Vandal set's (section 5);
6. X007's battle; on its end, the result recorded and the menu again (the battle's own exits not taken).

Its code is an overlay loaded by the menu *(estimate: 2-4 KB)*, plus a small resident part: the file-id redirect read
by the layer's file resolver and the turn-limit check. The layer has 12 B left with the Gaiden bank (3.2), so that part
needs the layer's levers or another home (section 7).

### 4.5 Levels 1-4: the engine's difficulties

Global presets (22 Nov, answer 5): level k plays at the engine's difficulty k - 1, with X012's boosts
(`challenge_difficulty.csv`, the template's Difficulty sheet). A difficulty mod that changes the presets changes them
here too ("that's okay, the unlocks are meant to be fun"). The difficulty under Vandal and Innovator is question B-4.

### 4.6 Forces

- **Preset per battle** (22 Nov, answer 3): levels and promotions per battle, not per difficulty; one force for levels
  1-5 (`challenge_force.csv`, the template's Force sheet with `levels` blank or 1-5).
- **Innovator:** its own fixed force (`levels` = I), no transfers and no equipment changes: the launcher skips the
  member and equipment menus.
- Whether the player may pick members and change equipment at levels 1-5 is question B-1.
- Limits: the battle's force places (`force_places`), 12 on the field.

### 4.7 Friendships

Set in both modes (22 Nov): random, weighted by the time each pair would have spent together in the party. The builder
counts, for each pair of the force, the story battles both had joined before this one *(unproven: the join points are
to be read from the scene data and the screenplay workbooks)*. With 12 members, 66 pairs: 66 B a force. When the roll
happens and the curve are question B-2.

**Cap: 44 points** (the user, round 32, 24 Nov 2026: "Capped at 44"). A challenge's friendships are set at most 44, so no pair starts as a
Soulmate (45 points and a roll, 1.4): a Soulmate has to be earned in the battle. The roll's curve is capped at 44 *(nothing is
built for challenges yet; this only records the rule)*.

### 4.8 Innovator: the turn limit

- **Turn limits only, per battle** (22 Nov, answer 4): `challenge_limits.csv`'s `turn_limit` (1-100: the round counter
  stops at 100); the `requirement` columns stay empty for now.
- **The check:** at each round's start, after X007 raises the counter (x007.c 3874), through the battle's stub 6 (a
  wrapper that calls the scene's own stub first) or in X007 behind the switch *(estimate: 40 B)*. What happens when the
  limit passes is question B-3.

### 4.9 Vandal

Section 5.

### 4.10 Rewards: PLACEHOLDER (the user's full reward list is to come)

Known now: cumulative by level; Innovator rewards per battle; the kinds the template's Rewards sheet lists (item,
gold, a behind-the-counter list, a craftable weapon, a merchant, a magic merchant entry, a specials catalogue entry, a
trainer entry, other). The design's frame: each reward that something in the field checks (a shop entry, a merchant, a
craftable) is one **reward bit**, set in the Challenge file when the Challenge menu records the win, copied to a
resident place when the file is read at the title *(estimate: at most 512 bits, 64 B, in the 192 B free at 0x060FC440,
`RAM_SLACK.md`, which other wants share)*. Shops and the forge read only those bits (`SHOPS_DESIGN.md` §2.5). **Open
until the list arrives:** how many bits; how an item or gold reward reaches a story save (once per save, or once in
all); rewards that change a character.

### 4.11 The mod brief: PLACEHOLDER (to come)

The brief may change the modes, the menu and the requirement kinds; this design keeps the formats open for that: spare
level values 6-7, the `requirement` columns, the reward bits.

---

## 5. Vandal sets

### 5.1 What a set changes (22 Nov, answer 6)

Mostly the same enemies with higher stats, new specials and magic, more of them, and new bosses. So the format allows
both **changing the listed slots** and **adding units**; slots not listed keep the story's placement.

| File | Row | Notes |
|---|---|---|
| `challenge_vandal_units.csv` | (bank, battle), table 1-5, slot (the story's, or a new one past the last), the enemy type or none, then `battle_units.csv`'s fields (x, y, item, drop, group, AI mode, facing, side, flags, ...) | none removes the story's monster from that slot |
| `monster_types.csv` (rows appended) | a new type from 0x1D4: `based_on` and the changed cells: stats, resistances, 3 spells {spell, level}, specials 1-4, items, AI | ids are u16 (Extension "Wide monster ids", built phases 1-5) |

### 5.2 Limits a set must keep

| Limit | Value | Source |
|---|---|---|
| Slots a table | 52 | the 0x1022-byte table |
| Monster units a battle | 60 (records 0x80-0xBB; units kept off the field count) | X012's deployment |
| Types a battle | 73 rows in the battle's bank slot (8 KB); names 48 a battle | `WIDE_MONSTER_IDS.md`, `EXTENSION_LIMITS.md` |
| Sprites | the row's sheet, plus up to 8 kinds from ENEMYS.CHP in a mode-4 row (not in a battle that switches fronts) | `BATTLE_EDITOR_ORIGINAL.md`, "What fits" *(unproven for S1's and S2's ported battle files)* |
| Specials past 255 | the specials Extension's step (`SPECIALS_DESIGN.md` §5) | |
| Spells | one byte (0x7F with today's text code) | `EXTENSION_LIMITS.md`, "Spells" |
| New boss models | art; at most 512 polygons a combat model | `ART_STYLE.md` |

### 5.3 Where a set lives

- **The battle file:** the builder writes a Vandal copy of the battle's X1 file with its tables rewritten (a table keeps
  its fixed size, so the copy is the same size) and the launcher redirects the battle's file id to it for that load.
  No scene row is added (the layer's resident buffer has little room: S2 about 37 rows).
- **The types:** new types go into the battle's own slot of the bank's monster file when rows are left there (a battle
  uses at most 60 of its 73), else into a Vandal monster file per bank, redirected the same way.
- Both keyed (bank, battle id).

---

## 6. The battle editor's files

The editor keeps a disc's edits by scene row today (`original/<DISC>/battles.json`, `{"battles": {row: ...}}`; the
PD's new battles under `"new"` with a `battle_id`; `BATTLE_EDITOR_ORIGINAL.md`). For the Definitive's banks they are
rekeyed by (bank, battle id): `{"battles": {"S2/0x47": ...}}`, new battles (the PD's, the Gaidens') by their key, and a
Vandal set as a layer over its base battle (`{"vandal": {"S3/0x51": {...}}}`) in the format of 5.1. The original-disc
projects keep their row keys (each disc is one bank); the builder maps a row to its key.

---

## 7. Costs

| What | Takes | Room |
|---|---|---|
| The Gaiden bank (layer, value 1) | 408 B | 15,588 of 15,600 B (12 B left) *(estimate)* |
| The Gaiden bank (save's campaign block) | 408 B | inside the campaign block's budget (`SAVE_FORMAT.md`) |
| The Challenge file | 400 B, 8 blocks, a file of its own *(estimate)* | internal memory (510 blocks) or the backup cartridge |
| Reward bits, resident | up to 64 B *(estimate)* | 192 B free at 0x060FC440, shared |
| The launcher | an overlay of 2-4 KB *(estimate)*; no resident cost | loaded by the menu |
| The resident part (file-id redirect, turn-limit check) | about 60-100 B *(estimate)* | the layer has 12 B left with the Gaiden bank; X007 has 666 B left relinked (4,236 packed) |
| Challenge data on the disc | forces, limits, friendships: about 1.3 KB a battle *(estimate)*, about 240 KB for 184 battles | the disc |
| Vandal files | one X1 copy per Vandal battle, as large as the battle's file *(unproven: the sizes not listed)* | the disc |
| Art | new boss models and their animations | |

- **Story saves:** no byte for challenges (the file is separate); the Gaiden bank's 408 B in the campaign block.
- **Code room in the modules:** X007 for the turn limit (above), nothing in X012 or X013 (Vandal is data); new AI
  routines, if a set wants them, are X012's C (6,678 B left relinked).
- **Cartridge-only parts:** none (the larger specials steps if a Vandal set needs them: `SPECIALS_DESIGN.md` §5).

---

## 8. Build order

1. **The gate on S3's id rules** (another session, 22 Nov).
2. **The Gaiden bank:** `BANK_COUNT` 5 in the builds that need it, `OPT_BANK_BATTLES` chosen by content, the fixed id
   blocks in the Gaidens' catalog items, the catalog item `adds: battles`. Gate: the two-bank test of
   `SCENARIO_BANKS.md` §15.5 with bank 4; switch off byte-identical.
3. **The key in the tools:** the templates (the Battles sheet already keys by bank/id), the editor's project files, the
   builder's battle tables.
4. **The Challenge file and menu; the launcher** for one story battle at levels 1-4 (force, friendships, difficulty,
   the return); real play first, a synthetic state only where none exists (labelled).
5. **Innovator:** the fixed force, the turn limit.
6. **Vandal:** the writer of the X1 copies and the monster slots, the file-id redirect, the editor's Vandal layer.
7. **Rewards** (after the reward list): the reward bits, the shops' and the forge's unlock filter.

---

## 9. Questions for the user

As rows B-1 to B-6 in `Work/incoming/open_questions_2026-11-14/new_rows_designs.md`:

- **B-1** The force at levels 1-5: picked and re-equipped, or fixed (4.6).
- **B-2** Friendships: when they are rolled, and the weighting (4.7).
- **B-3** What happens when Innovator's turn limit passes (4.8).
- **B-4** The engine difficulty under Vandal and Innovator (4.5).
- **B-5** Which battles the Challenge menu offers: all from the start, or those won in a story save (4.2).
- **B-6** Saving inside a challenge (4.1).
