# Monster graphics for bank 2 (S2 battles)

Research, 12 Oct 2026. Static analysis of the S2 (GS-9188 V2.000) and S3 (GS-9203 V1.001) images
and of the extracted modules in `Work/S2`, `Work/S3`. Nothing here has been tried in the emulator
yet. Read it with `MONSTER_BANKS.md` (the approved design and the S3 inventory) and `PORT_S2.md` §9.

## Summary

- Every S3 graphics table has an S2 counterpart. S2's monster-to-sprite alias table sits in X007,
  where S3 has it in X005, but the format is the same. The sprite and HUD tables are identical in
  format and size (192 × 4 bytes). The model alias, kind list, scale table and portrait list exist
  in S2 too; only the model alias has a different format.
- **The field sprites of a battle's units come from the battle's own `XBTLnnn.CHR`**, not from
  `ENEMYS.CHP`. The ported S2 battle rows already load S2's CHR files, so S2's sprites are in memory.
  What breaks them is the alias: the S3 engine looks each unit's sprite up under
  `0xC8 + S3alias(id)`, and for **24 of the 123 monster ids** in S2's battle tables that sprite id
  isn't in S2's CHR.
- 45 of those 123 ids need bank-2 data for at least one of: map sprite, HUD figure, combat model.
  30 ids need a portrait fix. Details are in §3.4.
- No new hooks are needed for sprites, HUD figures or models:
  - the existing `x007_preload` hook runs at the start of every battle, fresh or resumed, before
    any unit is placed. It can re-point the X005 and X007 literals.
  - the existing `x014_model` and `x014_kind_flag` hooks cover models.
- Portraits need one new hook, or a literal redirect in merged builds only (§4.4).
- **Files to add:**
  - S2's `ENEMY.CHP`, `ENEMYS.CHP` and `ENEMYS2.CHP` are already on the merged disc
    (`port_scenes.py` adds every S2 `.CHP`).
  - New: 16 S2 model files (1.18 MB), S2 `FACE64M.DAT` (384 KB, or 96 KB for its 12 faces S3
    lacks), and optionally S2 `X8PC30B.BIN` for Hedva.

## 1. S3 tables and their S2 counterparts

Addresses are RAM addresses. "Literal" is the literal-pool word that holds the table's address.

| S3 table (literal) | S2 counterpart (literal) | Entries | Same format? |
|---|---|---|---|
| X005 0x06041824 sprite alias. Function 0x060413FC, called through X005 slot 0x0603CAD4 by X007 0x06054BE0, 0x06054D28, 0x06054E86 (literal 0x0604141C) | **X007** 0x0605D0D4. Function 0x060553E4 inside X007, called by 0x06054EBA, 0x06054FD8, 0x06055142 (literal 0x06055404) | S3 14 pairs, S2 34 | yes: byte pairs (id, sprite index), 0xFF ends |
| X007 0x0605CCE0 HUD figure in ENEMY.CHP. Literal 0x06054D70; file id 0xC3 at 0x06054D74 | X007 0x0605CAD4. Literal 0x0605501C; file id 0x80 at 0x06055020 | 192 / 192 | yes: (u16 sector, u16 size/16) per sprite index |
| X007 0x0605CFE0 sprite set in ENEMYS.CHP. Literal 0x06054C74; file ids 0xC4 / 0xC5 at 0x06054CD0 / 0x06054CD4 | X007 0x0605CDD4. Literal 0x06054F80; file ids 0x81 / 0x82 at 0x06054F84 / 0x06054F88 | 192 / 192 | yes |
| X014 0x0609CED0 model alias. Function 0x06099DE0 (literal 0x06099E00) | X014 0x0609A528, inline in the model function 0x06097E7C (literal 0x06097F30) | S3 14, S2 30 | **no**: S3 byte pairs ending 0xFF, S2 u16 pairs ending 0xFFFF. S3's 14 pairs are identical to its sprite alias. S2's 30 differ from S2's sprite alias (S2 adds 0x29→0x8F; it lacks 0x6F, 0x61, 0x6A, 0xA4 and 0xBD). |
| X014 0x06098D3C model count, returns 0x425 − 0x353 = 210 (literals 0x06098D48 / 0x06098D4C). Model→file 0x06098CC4: file = code − 0x2000 + 0x353 (literal 0xFFFFE353 at 0x06098D24) | Count 0x060980FC returns 0x479 − 0x3BB = 190 (0x06098108 / 0x0609810C). Model→file 0x06097FC8: file = code − 0x2000 + 0x3BB (literal 0xFFFFE3BB at 0x060980E4) | – | base and count differ. S3's model function remaps 0x2070→0x2F4, 0x2080→0x2A4, 0x209C→0x384, 0x20A7→0x324. S2 instead remaps 0x20A3→party 0xF1 (`X8PC30B`) and 0x2086→0x12E (`X8PC37G`) in model→file. |
| X014 0x0609AEFC kind flag, monster models (literal 0x06098EDC); party list 0x0609AECA | X014 0x0609A844 (literal 0x060981FC); party list 0x0609A824. Function 0x0609817C | S3 51 + 24 party, S2 34 + 15 party | yes (s16, 0xFFFF ends). S3 also returns 2 for codes 0x203F, 0x2041, 0x203B. |
| X014 0x0609AF64 combat scale (literal 0x06098F1C). Function 0x06098EE0, keyed on the unit's model code | X014 0x0609A88C (literal 0x0609823C). Function 0x06098200 | S3 45 (20 party + 25 monster), S2 18 (4 + 14) | yes: (u32 code, u32 16.16 scale), 0xFFFFFFFF ends; default 1.0 |
| X017 0x0608E8C8 portraits (literal 0x0608D68C). Function 0x0608D640, 7 literal sites | X017 0x0608E8B0 (literal 0x0608D674). Function 0x0608D628, 7 sites | S3 61 groups / 43 ids, S2 49 / 45 | yes: s16 ids; 0x3E7 starts the next portrait; 0xFFFF ends. Group k gives portrait 0x80 + k. |
| X008 0x0605C374 portraits (literal 0x0605AF44, function 0x0605AEF8) | X008 0x0605C5CC (literal 0x0605B1CC, function 0x0605B180) | same as X017 | yes. Identical content to the module's X017 list. |
| X013 0x06086C98 / CB8 / CDC / CF8 categories (literals 0x06081924, 0x06081918, 0x0608191C, 0x06081920) | none: S2 X013 hard-codes category 5 as id compares near 0x06081940 (0x0F, 0x11.., 0x1A, 0x1D.., 0x29, 0x2C, 0x2E, 0x67.., 0x70..); to confirm | 31 / 33 / 24 / 11 | Byte lists ending in 0. They are item and attack "effective against" checks (gameplay, not graphics). |
| X007 0x0605D6D4 battle music (literal 0x06056750) | X007 0x0605D510 (literal 0x0605698C) | S3 31 pairs, S2 192 bytes indexed by id | no (see `MUSIC_AUDIT.md`) |

## 2. How the S3 engine draws a monster

- **Field sprite.** The battle scene's CHR file (scene row column `chr`, `XBTLnnn.CHR`) holds a
  sprite set for every unit in the battle, under sprite id 0xC8 + sprite index. Each set is
  0x18-byte entries ending with 0xFFFF; S2 and S3 use the same format.
  - X007 0x06054E44 spawns a unit's map object with sprite id `0xC8 + X005alias(record+0x78)`
    (call at 0x06054E86, then X005 0x0603C918).
  - S2's `XBTL202.CHR` holds ids 0x10A, 0x15C, 0xED, 0x118, 0x124, 0x134, 0x11B and 0x13D: S2's
    alias indices for its units.
  - For Crewart Leader (0x9C → S2 index 0x42), S3's alias gives 0x164, which the file does not
    have.
  - Bank-2 rows already point at S2's CHR files (merged ids 1199–1228).
- **Extra sprite sets** (monsters a script adds). X007 0x06054A30 (`x007_preload`, called at
  0x0605A1F8 at the start of every battle and at 0x06056FA8 when the side changes) loads up to 8
  sets from ENEMYS.CHP:
  - the monster ids come from 0x0602A3B4(k), game variables 0x180 + 8k in force 2, the same bytes
    S2 uses (S2 X007 0x06054E9A, gated by flag 0x27F);
  - offset = sector × 0x800, size = n × 16; files 0xC4 and 0xC5 alternate;
  - each set is allocated downwards from the pointer at 0x0605DBB4 (which starts at 0x00290000),
    then registered by 0x060549F4.
- **HUD figure.** X007 0x06054CE0 (`x007_hud_face`) loads `ENEMY.CHP` (0xC3) asynchronously to
  0x002E8000; the index comes from the same alias. S2: 0x06054F90, file 0x80.
- **Combat model.** X014 0x06098AC8 (`x014_model`) returns code 0x2000 | alias(id), clamped to
  the count. Callers:
  - 0x06098CC4 (X014 slot 0x06088378, also called by X007 0x06059ABC and X013 0x06080BBE) turns
    the code into a file id;
  - kind flag (0x06098E3C) and scale (0x06098EE0) look the code up in their tables.
- **Portrait.** X017 0x0608D640 maps the unit to 0x80 + k. The face is read from FACE64M.DAT (S3
  0xD2, S2 0x8D) at k × 0x2000, through `face_queue` (SF3X hook at X017 0x0608D7D8 and X008
  0x0605B090). The mapping of group k to face k is probable, checked against content only (§3.3).

## 3. What differs

### 3.1 Sprite sets and HUD figures

S2's sets are, almost entirely, the same sets as S3's at the **same index**. S3's files are larger
because S3 fills 36 more indices and enlarges some sets.

| | S2 sets (non-empty) | Identical at the same index | Same after decoding | In S3 under another index | S2-only |
|---|---|---|---|---|---|
| Sprite sets (ENEMYS.CHP) | 132 (S3 168) | 112 | 0xAB | 0x5C (= S3 0x51), 0x6D (= S3 0x6C) | **16**, 276,320 bytes: 08, 1F, 29, 5A, 66, 70, 71, 7A, 86, A3, AC–B1 |
| HUD figures (ENEMY.CHP) | 133 (S3 167) | 111 | 0xAB | 0x6D (= 6C), 0xA5 (= 87), 0xA6 (= 88) | **18**, 587,328 bytes: as for sprites, plus 5C and 80 |

0xA7 (Produn) is not counted as S2-only: S3's set has 24 frames and includes all 12 of S2's.

The sets embed their sprite id (0xC8 + index), so a set only works under its own index.
Indices that S2's battles use and that differ from S3's: 14 sprite sets (220 KB) and 15 HUD
figures (389 KB).

### 3.2 Combat models

- **Numbering:**
  - S2: X8PC700–889, models 0–189, file id = model + 0x3BB;
  - S3: X8PC700–909, models 0–209, file id = model + 0x353.
- **Comparing S2's 190 files with S3's:**
  - 62 S2 files are 2-byte stubs (S3 has 25);
  - 99 are byte-identical to S3's file with the same number;
  - 7 are identical to an S3 file under another number: 731 = S3 896, 812 = 898, 841–845 =
    890–894;
  - 22 differ: 700, 729, 734, 748, 749, 752, 790, 813, 816, 846, 865, 866, 872–878, 886, 888, 889.
    - 700, 729 and 749 keep S3's texture chunks (only mesh or animation chunks differ).
    - 752 keeps the texture directory.
    - 846, 886 and 888 are stubs on S3.
  - The format is the same: S3 itself loads the 99 identical files.

**Monsters in S2's battle tables:** 104 S2 models are used.
- 17 ids need one of **16 S2-only files** (1,181,696 bytes): X8PC729, 748, 749, 752, 865, 866,
  872–878, 886, 888, 889 (S2 file ids 0x3D8, 0x3EB, 0x3EC, 0x3EF, 0x460, 0x461, 0x467–0x46D,
  0x475, 0x477, 0x478).
- 18 ids use a file that S3 has under another model number.
- Stub models in S2:
  - 5C, 6F and 9D: S2 shows its fallback model.
  - 86 (Jade) and A3 (Hedva): S2 redirects them to party models.
  - A7 (Produn): S3 remaps it, see below.
- 3 hit S3's party remaps: 70, 9C, A7.
- Hedva (A3) and Jade (86) use party models in S2:
  - `X8PC37G` (Jade) has textures identical to S3's `X8PC37X`;
  - `X8PC30B` (Hedva) shares only its texture directory with S3's `X8PC30X`.

### 3.3 Portraits

- S2 `FACE64M.DAT` holds 48 faces of 0x2000 bytes; S3's holds 60.
- Faces 0–47: 35 are identical at the same position, and face 11 is S3 face 52.
- **12 are S2-only:** 2, 24, 25, 31–36, 38, 39, 44 (98,304 bytes).
- The lists assign different ids, so 30 of S2's battle ids get the wrong portrait or none.

### 3.4 Per monster id

The table covers the ids in S2's battle tables. The tables are parsed through scene header +0x24
in the 31 `X1BTL2xx` files that the battle rows use; the id is the s16 at +10 of each 52-byte slot.
That gives 123 ids, plus token 0x5B. Ids that are fine in every column are left out (74).
- "Map sprite index" is shown only where S2's and S3's aliases differ; there, the unit's sprite
  isn't found in S2's CHR.
- "HUD figure: differs" compares the decoded figure at S2's index with the one at S3's.
- Battles = the number of battle files the id appears in.

| Id | S2 name (S3 name) | Battles | Map sprite index S2 / S3 | HUD figure | Combat model (S2 file → bank 2) | Portrait group S2 / S3 |
|---|---|---|---|---|---|---|
| 1D | Hydra | 2 |  |  | X8PC729: add |  |
| 29 | Arch Dragon (Green Dragon) | 1 |  | differs | X8PC843 = S3 X8PC892 (model 0xC0) |  |
| 30 | Succubus | 6 |  |  | X8PC748: add |  |
| 31 | Sniper | 4 |  |  | X8PC749: add |  |
| 34 | Mega Loader | 2 |  |  | X8PC752: add |  |
| 57 | Masked Monk (Walcuray) | 1 | 0x50 / 0x57 | differs | X8PC780 = S3 X8PC780 (model 0x50) | 15 / - |
| 5C | Masked Priest (Killer Fish) | 1 |  | differs | S2 stub (no model) | 18 / - |
| 5D | Saraband Guard (Skull Fish) | 2 | 0x01 / 0x5D | differs | X8PC701 = S3 X8PC701 (model 0x01) |  |
| 62 | Wing Knight (Brute) | 2 | 0x28 / 0x62 | differs | X8PC740 = S3 X8PC740 (model 0x28) |  |
| 6F | Aspinia Soldier (Kudan) | 2 | 0x43 / 0x6F | differs | S2 stub (no model) | - / 39 |
| 70 | Baby Dragon (White Dragon) | 1 |  | differs | X8PC812 = S3 X8PC898 (model 0xC6); S3 code remaps id 0x70 to party model 0x2F4 | - / 51 |
| 73 | Domaric (Defenda) | 2 | 0x59 / 0x73 | differs | X8PC789 = S3 X8PC789 (model 0x59) | 3 / 2 |
| 76 | Masked Monk (Melinda) | 3 | 0x50 / 0x76 | differs | X8PC780 = S3 X8PC780 (model 0x50) | 15 / 11 |
| 77 | Masked Mage (Bulzome Golem) | 3 | 0x52 / 0x77 | differs | X8PC782 = S3 X8PC782 (model 0x52) | 16 / - |
| 78 | Masked Priest (Rin Ninja) | 4 | 0x53 / 0x78 | differs | X8PC783 = S3 X8PC783 (model 0x53) | 18 / - |
| 79 | Aspinia Mage (Zai Ninja) | 1 | 0x4E / 0x79 | differs | X8PC778 = S3 X8PC778 (model 0x4E) |  |
| 7A | Arrawnt | 2 |  | differs (S3 has none) |  |  |
| 81 | Giant Armour (Jin Ninja) | 1 | 0x0D / 0x81 | differs | X8PC713 = S3 X8PC713 (model 0x0D) |  |
| 83 | Royal Guard (Earth Dragon) | 2 | 0x0B / 0x83 | differs | X8PC711 = S3 X8PC711 (model 0x0B) |  |
| 86 | Jade (Black Dragon) | 1 |  | differs | S2 uses party model X8PC37G (= S3 X8PC37X textures) | 47 / - |
| 87 | Silver Knight (Green Dragon) | 1 | 0x05 / 0x29 | differs | X8PC705 = S3 X8PC705 (model 0x05) |  |
| 97 | Scissor Crab (Jane) | 3 | 0x97 / 0x90 | differs | X8PC851 = S3 X8PC851 (model 0x97) | - / 38 |
| 9A | Varlant | 1 |  |  |  | 23 / - |
| 9C | Crewart Leader (Marky) | 1 | 0x42 / 0x9C | differs | X8PC766 (model 0x42); S3 code remaps id 0x9C to party model 0x384 | - / 50 |
| 9D | Priest (Yasha) | 1 | 0x9D / 0xB8 | differs | S2 stub (no model) | 22 / 28 |
| 9E | Destonia Soldier (Ancient Mural) | 1 | 0x94 / 0x9E | differs | X8PC848 = S3 X8PC848 (model 0x94) |  |
| A0 | Edmund Soldier (Masked Priest) | 1 | 0x43 / 0xA0 | differs | X8PC767 = S3 X8PC767 (model 0x43) | - / 48 |
| A1 | Edmund Soldier (Masked Mage) | 1 | 0x95 / 0xA1 | differs | X8PC849 = S3 X8PC849 (model 0x95) | - / 49 |
| A2 | Edmund Commander (Ice Pillar) | 1 | 0x02 / 0xA2 | differs | X8PC702 = S3 X8PC702 (model 0x02) |  |
| A3 | Hedva (Clay Doll) | 1 |  | differs | S2 uses party model X8PC30B (S2-only textures) | 44 / - |
| A4 | Dark Kraken | 1 | 0x56 / 0xA4 | differs |  |  |
| A5 | Kraken Arm (Jane) | 1 | 0xA5 / 0x90 | differs | X8PC865: add | - / 53 |
| A6 | Kraken Leg (Bulzome) | 1 |  | differs | X8PC866: add | - / 59 |
| A7 | Produn | 1 |  |  | S2 stub; S3 code remaps id 0xA7 to party model 0x324 | 25 / 54 |
| A9 | Tybalt | 1 |  |  |  | 46 / - |
| AA | Crewart | 2 |  |  |  | 29 / - |
| AC | Rainblood Bishop | 1 |  | differs | X8PC872: add | - / 31 |
| AD | Rainblood Queen | 1 |  | differs | X8PC873: add | - / 32 |
| AE | Rainblood King | 1 |  | differs | X8PC874: add |  |
| AF | Rainblood Pawn | 1 |  | differs | X8PC875: add | - / 34 |
| B0 | Rainblood Knight | 1 |  | differs | X8PC876: add | - / 35 |
| B1 | Rainblood Rook | 1 |  | differs | X8PC877: add | - / 36 |
| B2 | Rogan | 2 |  |  | X8PC878: add | 38 / - |
| B6 | Mad Garvin | 1 |  |  |  | 43 / - |
| B7 | Dessheren (Ally Dragon) | 1 | 0x99 / 0xB7 | differs | X8PC853 = S3 X8PC853 (model 0x99) |  |
| B9 | Rogan (Fortress Gate) | 2 | 0xB2 / 0xB9 | differs | X8PC878: add | 38 / - |
| BA | Garvin | 1 |  |  | X8PC886: add | 40 / - |
| BC | Monster | 1 |  |  | X8PC888: add |  |
| BD | Water (High Shinobi) | 1 | 0x56 / 0xBD | differs | X8PC889: add |  |

Counts: map sprite 24, HUD figure 37, combat model 42, portrait 30. 45 ids need at least one
graphics fix; 4 more (9A, A9, AA, B6) need only the portrait. The "32 ids" in `PORT_S2.md`
counted name differences. The graphics differ for more ids: same-name monsters such as Hydra,
Succubus, Sniper, Rogan and the Rainblood pieces have different S2 models or figures. Several
renamed monsters share a look with S3.

## 4. Recommendation

### 4.1 Bank-2 graphics block

Extend the bank data file `_2B0000.BIN` (`SF3B`, loaded to cart 0x02720000 at boot) with a
version-2 directory of offsets. `port_scenes.py` builds it from the player's S2 disc, as it already
does for X019's stats. Total < 3 KB, next to the 14.5 KB of stats (limit 64 KB).

| Table | Built from | Size |
|---|---|---|
| alias | S2 X007 file offset 0x88D4 (0x0605D0D4), verbatim: 34 byte pairs + 0xFF | 69 |
| hud | S2 X007 offset 0x82D4 (0x0605CAD4), verbatim | 768 |
| sets | S2 X007 offset 0x85D4 (0x0605CDD4), verbatim | 768 |
| file ids | merged ids of S2 `ENEMY.CHP`, `ENEMYS.CHP`, `ENEMYS2.CHP` (the port's `_2F0080`–`_2F0082`; 1360–1362 in the current file map) | 6 |
| model | 191 × u16 model codes, see below | 382 |
| kind | S2 X014 0x0609A844 (34 s16), each converted to the bank-2 model (code & 0x1FFF), 0xFFFF end | ≤ 70 |
| scale | S3's 20 party rows (codes < 0x2000) + S2 X014 0x0609A88C's 14 monster rows with codes converted, 0xFFFFFFFF end | ≤ 280 |
| portraits | S2 X017 offset 0x68B0 (0x0608E8B0), verbatim (49 groups, 0xBC bytes) | 188 |
| (music) | S2 X007 0x0605D510 converted to pairs (`MUSIC_AUDIT.md`) | ≤ 130 |

**Model code per S2 monster id:**
1. Start from S2's model: its u16 pairs, else the id; ≥ 190 → 0.
2. Map the model by the content of S2's file:
   - an S3 file with identical bytes, model k: code **0x2000 | k**. Example: Golem 0x1F → 0x20C4,
     whose S3 file is X8PC896.
   - S2-only, added as merged file F: code **0x2000 + (F − 0x353)**. S3's unchanged model→file
     function then yields F, so the count and file base can stay.
   - S2 stub: the code of an S3 stub model (e.g. 0x205B → X8PC791, 2 bytes). This keeps S2's
     behaviour:
     - model→file rejects the file when 0x06094660 returns 10 or less (probably the file's
       sector count);
     - it then falls back to file 0x396, X8PC767 (S2: 0x3FE, the same file);
     - it returns none only when flag 0x120 is set.
   - Jade (0x86): S3 party code 0x250 (character 37, file X8PC37X).
   - Hedva (0xA3): S3 party code 0x1E0, or `X8PC30B` added as a monster file. Both are guesses;
     check in the emulator.
3. The codes for added files depend on merged file ids, so generate the table after the port has
   assigned them. The port already computes those ids (S3 directory size + rank).
4. **Decision for the owner:** Produn (0xA7) has no combat model in S2. S3 code remaps it to party
   model 0x324: keep that improvement, or use a stub.

### 4.2 Literals to re-point, from the existing `x007_preload` hook

- `x007_preload` (X007 0x06054A30) runs at 0x0605A1F8:
  - on every battle entry, before the X019 load at 0x0605A284 (which is gated by flag 0x109, so
    `x019_load` is not a reliable trigger) and before X012 places units;
  - again on a side change.
- X005 is resident, so its word must be written back in every other bank. X007 is reloaded for
  each battle. The SH-2 cache is write-through, so cached writes are enough.
- None of these words is among the hook literals in `hooklist.py`.

| Module | Literal word | S3 value | Bank 2 value |
|---|---|---|---|
| X005 | 0x0604141C | 0x06041824 | bank-2 alias (restore 0x06041824 in other banks) |
| X007 | 0x06054C74 | 0x0605CFE0 | bank-2 sets table |
| X007 | 0x06054CD0, 0x06054CD4 | 0xC4, 0xC5 | merged ids of S2 ENEMYS.CHP, ENEMYS2.CHP |
| X007 | 0x06054D70 | 0x0605CCE0 | bank-2 HUD table |
| X007 | 0x06054D74 | 0xC3 | merged id of S2 ENEMY.CHP |
| X007 | 0x06056750 | 0x0605D6D4 | bank-2 music pairs (when converted) |

With these set, S2's alias gives S2's index everywhere:
- the CHR sprite id, which fixes the 24 map sprites;
- S2's HUD figure from S2's ENEMY.CHP;
- S2's extra sets from S2's ENEMYS.CHP, still alternating between two file ids.

The sector numbers fit their u16 fields (max 2,414). This uses S2's index space unchanged, so no
sprite index above 191 is needed.

### 4.3 Models: existing `x014_model` and `x014_kind_flag`

- `x014_model`, in bank 2, for a non-extension enemy (id ≥ 0x80): return the model table's code
  for record +0x78. This bypasses S3's alias, its count clamp and its four party remaps.
- In the same call, write X014's literals:
  - 0x06098F1C (scale table) and 0x06098EDC (kind list) → the bank-2 tables;
  - in other banks, write them back to 0x0609AF64 / 0x0609AEFC.
- Why that works:
  - X014 is reloaded per combat;
  - `x014_model` runs before both lookups: the original kind-flag function calls the model function
    first, and scale reads the code that `x014_model` stored at unit +0x46.
- No count, base or alias literal changes. Other code that tests codes against 0x1FFF only
  distinguishes party from monster.
- Check that no other X014, X007 or X044 path needs `code − 0x2000 < 210`. 0x06098DC4's table
  (0x0609AEAC) has only wildcard codes.
- X044 (menu model) has its own alias and model functions behind `x044_model`. Route bank-2 enemies
  through the same table if X044 ever shows monsters (not seen).

### 4.4 Portraits

- X017 is loaded on demand (at 0x06088000), so a literal written at battle start would not
  survive. Two options:
  - **(a) One new hook** `mon_portrait` (8 bytes of WRAM) on X017 0x0608D640, at its 7 literal
    words 0x060885E4, 0x060889A4, 0x0608AD38, 0x0608AEE0, 0x0608B210, 0x0608B46C and 0x0608D318.
    It looks the id up in the current bank's list.
  - **(b) No WRAM:** in merged builds only (which need the cartridge anyway, `DISC_BUDGET.md`),
    the build redirects X017's word 0x0608D68C, and X008's 0x0605AF44, to a fixed cart address.
    `bank_switch` copies S3's or S2's list there.
- Then `face_queue`, already hooked, sends FACE64M reads (file 0xD2, size 0x2000) in bank 2 to the
  added S2 `FACE64M.DAT` at the same offset.
- To save space, add only the 12 S2-only faces and give `face_queue` a 48-entry face map.
- X008's copy (the field module) is reached for monsters only through units above 59 in the field.
  It's low priority.

### 4.5 SF3X's own code

- `battle.c` (`sprite_source`, `x007_hud_face`) and `facegen.c` find an extension character's
  look sprite through `MON_SPRITE` = X005 0x0603CAD4.
- With the X005 word re-pointed, looks in bank-2 battles (and in the field after one) would take
  S2's alias.
- Fix: give them a private copy of S3's 14 alias pairs.
- `ENEMY_SPR`, `ENEMY_FACE`, `FILE_ENEMYS` and `FILE_ENEMY` stay S3's, as they should (SF3X looks
  are S3 monsters).

### 4.6 Files on the merged disc

| File | Size | Status |
|---|---|---|
| S2 ENEMY.CHP, ENEMYS.CHP, ENEMYS2.CHP | 4,945,920 + 2,398,208 (ENEMYS2 identical; `build_disc` shares identical added files) | already added by `port_scenes.py` (`_2F0080`–`_2F0082`) |
| S2 X8PC729, 748, 749, 752, 865, 866, 872–878, 886, 888, 889 | 1,181,696 | **add** (e.g. `_2F03D8` … `_2F0478`, the port's naming). 729 and 749 have S3's textures; using S3's models 0x1D and 0x31 saves 194,560 bytes if the look is enough. |
| S2 FACE64M.DAT | 393,216 (or 98,304 for 12 faces) | **add** |
| S2 X8PC30B.BIN (Hedva) | 194,560 | optional |

That is 1.6–1.8 MB of new data and about 18 directory entries. The cart's 4096-entry directory has
room.

### 4.7 Saving disc space later

S2's two sprite files cost about 7.3 MB, but only the S2-only blobs are needed:
- 16 sprite sets, 276 KB;
- 18 HUD figures, 587 KB.

The space-saving variant:
- append those blobs to the replaced S3 `ENEMY.CHP` / `ENEMYS(2).CHP` (`build_disc` keeps their
  file ids);
- build the bank-2 tables from S3's sector entries for indices whose content is identical, plus
  the appended sectors;
- leave the file-id literals alone.

That saves ~6.4 MB once the port stops adding S2's `ENEMY*.CHP`. Check first that no ported field
scene loads them.

### 4.8 Test plan (Beetle, bank 2)

| Battle | Monsters | Checks |
|---|---|---|
| 202 | Crewart Leader 0x9C, Masked Priest 0x5C | map sprite, HUD, combat model |
| 218 | Rainblood pieces AC–B1 | S2-only models and figures, scale |
| 215 | Dark Kraken A4, arms and legs A5/A6 | sprite 0x56 path, added models |
| 212 | Hedva | party-model choice |
| 223 | Jade | party-model choice |
| 222 | Dessheren 0xB7 | see §5 |

## 5. Related, outside graphics

- **Placement tokens.** S2 uses 0xB7 (Dessheren, battle 222) and 0xBC ("Monster" ×7, battle
  228) as ordinary ids. S3's X019 places 0xB7 ("Ally Dragon") and 0xBC ("Monster") itself, so these
  units may not be placed as S2 intends.
- **AI special cases in X007.** Ids 0xB5, 0xA3↔0x9E and 0xBB↔0x57 (0x06057328–0x060573E6), and
  0x77 (0x06059A84). In bank 2 they would hit S2's Hedva, Destonia Soldier and Succubus.
- **X013 categories.** These are gameplay. Bank 2 needs lists derived from S2's hard-coded
  compares (see the X013 row in §1, still to confirm).

## Open points and guesses

- Portrait group k = FACE64M face k: inferred from matching content and from `face_queue`'s offset
  0 for portrait 0. Not traced through the draw code.
- S3's X014 loading an S2-only X8PC file (fewer chunks than S3's newer versions, e.g. Rainblood 6–7
  vs 7–8): same format, but untested.
- Models encoded as 0x2000 + (F − 0x353) (F up to ~0x700) are outside S3's 0..209 range. They
  should be checked against any X014, X007 or X013 table indexed by model number; none was found.
- The S2 battle-table parse covers the 31 `X1BTL2xx` files that the battle rows use.
  - Scripts can add more monsters, through the extra-sprite variables or X012.
  - Battles 230 and 237 are reused for rows 0x46–0x4F and may be set up by script.
