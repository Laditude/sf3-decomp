# Monster banks: design

Status 12 Oct 2026; approved by the owner. Goal: S1 (142 monsters), S2 (191) and S3 (212) battles keep their
own monster ids, so the merged game holds ~364 monsters, with room for more (PD bosses, new monsters),
although a unit's monster id is one byte (record +0x78).

Inventory of S3 engine data keyed on monster id: below. The core claims were re-checked against the
binaries:
- X007 loads X019 (file 0x1D5) to 0x060A0000;
- X019's first word points to its stats table at 0x060A0EB0 (212 × 0x4C);
- X012 0x0607534C copies stats from `*(0x060A0000) + id × 76`;
- names are message 0x648 + id.

## How the stats get into a battle

- **Loading X019:** X007's battle main (0x0605A1D0) loads X019 (file 0x1D5, literal 0x0605A398) to
  0x060A0000 (literal 0x0605A394). It only does this when flag 0x109 is clear (probably a fresh
  battle, not a resumed one).
- **Placing units:** X012 0x06074BF8 places each force group's units from the scene file's battle
  table; X019's exports place the "Ally Dragon" (0xB7) and "Monster" (0xBC) entries.
- **The one reader:** every enemy gets its stats from X012 0x0607534C, which clears the record and
  copies 0x4B bytes from `*(0x060A0000) + id × 76`, then stores the id byte at +0x78. The table is
  never read again after battle start (X014 later loads X045 over 0x060A0000).

## Data keyed on monster id

| Where | Size | Holds | Bank swap |
|---|---|---|---|
| X019 0x060A0EB0 (pointer at 0x060A0000) | 212 × 0x4C | stats | re-point the pointer after the load |
| X005 0x06041824 (literal 0x0604141C) | 14 byte pairs | monster → sprite-index alias | re-point |
| X007 0x0605CCE0 (literal 0x06054D70) | 192 × 4 | HUD figure in ENEMY.CHP, by sprite index | re-point to a larger copy in the cart |
| X007 0x0605CFE0 (literal 0x06054C74) | 192 × 4 | sprite set in ENEMYS.CHP / ENEMYS2.CHP, by sprite index | re-point |
| X014 0x0609CED0 (literal 0x06099E00) | 14 pairs | monster → model alias | re-point |
| X014 0x06098D3C / 0x06098CC4 | 210 models, file = model + 0x353 | X8PC700–909 | bank-aware (build 35: a bank's own models past 0xD2, cart hook) |
| X014 0x0609AEFC (literal 0x06098EDC) | 51 ids | unit kind flag | re-point |
| X014 0x0609AF64 (literal 0x06098F1C) | 45 pairs | combat scale | re-point |
| X007 0x0605D6D4 (literal 0x06056750) | 31 pairs | enemy → battle music | re-point |
| X017 0x0608E8C8, X008 0x0605C374 | ~45 ids | monster → FACE64M portrait | re-point |
| X013 0x06086CB8 / CDC / CF8 | 33 / 24 / 11 ids | creature categories (meaning to confirm) | re-point |
| X014 0x06098AC8 (+ X044, X045) | 4 ids | enemy → party model | code (SF3X hook 8) |
| X005 0x0603D964 | 6 sprite ids | static-object types (barrel, cannon, gate…) | code |
| Names: message 0x648 + id | 212 (0x648–0x71B) | names, in every X5 file's shared bank | each battle's own X5 carries its bank's names |

**Hard-coded ids in code** (special cases):
- X013: 0x56, 0x6A (Titan), 0xA4 (Dark Kraken), 0x91, 0xA2, 0xA6, 0xB5, 0xB9, 0xBB, 0x76, 0x46,
  0x6C;
- X014: about 15 big-model ids;
- X045: 0x3F, 0x8D–0x90;
- X007: 0xB5, 0xA3, 0x9E, 0xBB, 0x57, 0x77;
- placement tokens 0x5B, 0xB7, 0xBC;
- scene files: 0x5F (barrel), 0x76.

## Mechanism

1. **Bank per battle:**
   - a cartridge table keyed on battle id (GS+0x18) gives the bank;
   - the bank is stored in a saved byte, so a resumed battle (which skips the X019 load) keeps it.
2. **Stats:**
   - X019 stays the S3 bank;
   - the S1 and S2 tables (142 and 191 records, converted from the player's own discs at build
     time) live in the cartridge;
   - one hook after the X019 load writes the bank's table address into 0x060A0000.
3. **Side tables:** at battle start, the same hook re-points the literals above to the bank's
   copies in the cartridge.
4. **Graphics:**
   - **Sprites:** S1/S2 monsters whose look exists only on their disc get sprite indices above 191
     in merged, larger directories in the cartridge.
   - **Models:** they get model numbers above 209; X014's model base and count become bank-aware,
     and new X8PC files are appended by the disc builder.
   - **Shared looks:** monsters that look like an S3 monster use S3's graphics.
5. **Special cases:**
   - S1/S2 banks avoid the ~45 ids S3's code treats specially, unless the monster needs that
     behaviour. Titan keeps 0x6A, for example, and gets the S1 logic as an SF3X hook.
   - Capacity per bank: 256 ids minus those → S2 (191) fits; room remains.
6. **Names:** a battle's X5 file carries its bank's names at 0x648 + id. Battles that share an X5
   file share a bank.
7. **SF3X looks** (recruits' sprites and models) keep using S3's own tables, so they don't change
   with the bank.

## Open points

- The meaning of flag 0x109 and of GS+0xFA.
- What X013's creature-category lists are.
- Whether any scene creates enemies mid-battle through X012 after X045 has replaced X019 (enemies
  would then read code as stats). The cases checked go through X022.
- Sprite ids above 455: check they don't collide with other sprite-id ranges.

## Implemented (SF3X build 23, 12 Oct 2026)

The bank follows the **scenario bank** (`docs/BANKS.md`) instead of a per-battle table: battles of
bank 2 (S2) and bank 3 (PD) use their scenario's monsters.

- **Stats:** each ported scenario has a bank data file (`_2B0000.BIN`, `_PB0000.BIN`: 'SF3B', version
  2, count, stats offset, music offset), written by `tools/port/port_scenes.py` from the player's
  disc (S2 X019 +0x0C, 191 records; PD X019 +0xEB0, 212 records, 30 differ from S3's). `cart_boot`
  loads it to the cart (0x02700000 + 0x10000 × bank); a hook on X007's X019 load (literal 0x0605A39C)
  points 0x060A0000 at the bank's records. Checked: S2 battle 202's enemies have S2's stats.
- **Names:** the ported dialogue banks carry the scenario's names at 0x648 + id (S2 0x5FB + id,
  PD 0x539 + id).
- **Battle music by monster:** S2's per-monster table (X007 0x0605D510, 192 bytes) becomes S3's
  (monster, music) pair list (85 pairs, 0xFF end) in the bank data; the same hook points X007's
  literal 0x06056750 at it. The party table stays S3's (S2 indexes its own differently).
- **Map sprites, sprite sets, HUD figures** (`docs/MONSTER_GRAPHICS_S2.md` 4.1–4.2, 4.5): bank data
  version 3 carries S2's sprite alias (34 pairs), HUD-figure and sprite-set tables (X007) and the
  merged ids of S2's ENEMY.CHP / ENEMYS.CHP / ENEMYS2.CHP. `bank_battle_start` (called from the
  `x007_preload` hook on every battle entry, fresh or resumed) points X005's alias word and X007's
  table / file-id words at them, and puts S3's alias back in other banks; the music list moved
  there too. SF3X's own look code (`battle.c`, `facegen.c`) reads S3's alias directly
  (`s3_mon_sprite`). Checked: the words are set in S2 battle 202 (test_states.py 26/26).
- **Combat scenery** (build 33, `ENGINE_NOTES.md`): bank data version 6 (every bank; header through
  +0x38) adds a scenery block at +0x38: {u16 count, u16 merged id of the bank's background file,
  16-byte records as X014's table (map file id, stage or cache-through pointer to 8 per-terrain
  stages, background, mode, flag, -1), -1 record, per-terrain lists}. `bank_battle_start` points X014's
  table literal (0x060904A0) at it and the two background-file literals (0x06090548, 0x060905D0) at
  the bank's file, and puts S3's back in other banks. S2: 41 of S2's 46 maps (the others are not used
  by a ported scene), S2's BTLENKEI.DAT entries as `_2K0000.DAT` (without its 0x800-byte header).
  **S2's stages** (build 36): its own X2ST files, converted (`s2_stage`, ENGINE_NOTES.md X2ST);
  the ones that convert to S3's file of the same number use S3's.
  **PD** (build 33): its ten bonus battles share PD_MAP.MPD and its X014 tells them apart by battle id,
  so the PD block is keyed by battle id (count | 0x8000, each record followed by its own -1 record):
  `bank_battle_start` points X014 at the current battle's record, which X014 then uses for any map.
  PD stages (X2ST401-410) have S3's layout and run; backgrounds are the PD's BTLENKEI.DAT (51 entries).
  **S1** (build 34): S1's 27 listed maps with their own backgrounds (X4EN, converted to BTLENKEI
  entries: `_SK0000.DAT`, 22 pictures), S3's open-sky entry 7 for the 15 open-field maps and the one
  empty X4EN. **Stages** (build 36): S1's own (31 X2ST files, `s1_stage`: floor page halved to S3's
  width, palette and texture directory as S3's), picked by S1's scenery tables; maps S1 does not list
  use S1's per-terrain stages X2ST900-907.
- **HUD figures** (build 36): S1 monsters with no S3 figure get one made from their S1 map sprite
  (`chpset.hud_set`) unless S3's figure at that index already has all its frames: Sniper Elf, the
  Refugee at index 0x4B, Garosh, in `_SH0000.CHP`. The bank's HUD table marks them with sector bit 15
  and bank data +0x26 names the file; `cart/battle.c x007_hud_face` asks `banks.c bank_hud_face`
  for monsters. Elbesem Statue has no map sprite (part of its map) and keeps S3's Guardian Pillar slot.
- **Combat models** (build 34, bank data version 7, +0x3C): X014's monster-to-model byte pairs; S2
  and PD used S3's pairs until build 35. **PD** (build 35): its own byte pairs (X014 0x0609CF78); 8
  PD-only files ride along (Kraken Leg/Arm, Dark Dragon, Iom x2, Zeon, Darksol, Thanatos 2). **S2** (build 35): S2's own pairs (X014 0x0609A528) with the
  same per-file rules as S1 below; its 6 S2-only files ride along unchanged (S3's layout). **S1** (build 35): S1's own monster -> model chain (X014, read from the
  player's disc), then per model file: the same model in S3 (67 monsters), else S3's newer version of
  the same monster (31), else S3's monster of the same name, else S1's own file rides along
  (`_SMnnnn.BIN`, converted: -1 after the directory) as a model past S3's 0xD2: Sniper Elf, the five
  Refugees, Elbesem Statue, Garosh (8 files, 0xD2-0xD9). Bank data version 8, +0x40: {u16 first
  model, u16 count, u16 merged file ids}; at battle start `scenery()` raises X014's model end
  (0x06098D4C) by the count and turns its model -> file step (0x06098CF0) into a call of
  `hooks.s x014_model_file`, which returns the bank's file for those models and S3's 0x353 + m for
  the others; other banks get S3's code back. A stand-in in `tools/port/s1_lookalikes.json` overrides
  an S1 monster's model. The 14 S1 names still on their own number are monsters S1 never fields
  (dummy model files).
- **Open:** S2's hard-coded monster special cases (`S2_BATTLE_RULES.md`). Done since this list was
  written: battle 202's black screen (build 25, sprite sheet placement), portraits (build 29),
  combat models (build 35), combat floors (build 36).

## Banks of mixed monsters (build 78, 17 Oct 2026)

Question (the owner): how stable would it be to add the extra S1/S2 monsters to S3's own tables, which the
synchronous campaign and the Gaiden chapters (models of all three scenarios) seem to need?

- **Not S3's own tables.** A monster id is one byte; S3 uses 212 of them and its code treats about 45
  specially (above), picks portraits by id (X017, 43 ids) and checks "effective against" lists by id
  (X013, ~90 ids). The names are messages 0x648 + id in every dialogue bank, and past id 211 that range
  is the specials' names. HUD figures and sprite sets have 192 indices. Adding monsters there means
  relocating all of these for every S3 battle too.
- **The synchronous campaign mostly doesn't need it.** Each scenario's battles run in that scenario's
  bank with its full monster data (builds 23-36). Only battles that mix scenarios (the joint battles,
  Gaiden chapters) need monsters from more than one.
- **So: a bank whose monsters are picked from any scenario.** Banks 4 and 5 (cart/banks.c MAX_BANKS 6)
  are built by the scene compiler from `scenes/banks/*.json` (`tools/monsters/mixbank.py`), in the
  scenario banks' bank-data layout, so the machinery every S1/S2/PD battle already uses re-points the
  engine at them at battle start. S3's battles keep their own data untouched. A Gaiden disc can be an S3
  disc whose new game starts in such a bank (to do: a bank's new-game block, below).

**The catalogue** (`tools/monsters/monsters.py WORK [--png]`, output in WORK/monsters): every monster of
S3 (212), S1 (142), S2 (191) and the PD (212) with its stat record, name (and codes), sprite index, map
sprite set (ENEMYS.CHP entry, or the battle sheets of its scenario that hold it: S1 has no ENEMYS.CHP),
HUD figure, combat model (S3's model number or the port's carried file), battle music and S3 special-id
note. S3 from the player's S3 disc; S1/S2/PD from the ports' bank data (the records and tables those
banks' battles use on S3's engine) and the source discs' sprite files. The PD's X007 keeps its HUD and
set tables 0x40 lower than S3's (0x0605CCA0 / 0x0605CFA0); the PD's ENEMY.CHP and ENEMYS.CHP differ from
S3's. Checked: every catalogued set and figure decodes, with the sprite id of its index (HUD figures
don't need it: S3's own Villager figure carries id 0x113).

**Ids** (`mixbank.MixBank._assign_ids`): S3's monsters keep their ids (their special cases, portraits and
categories are theirs); the PD's too (its engine is S3's) unless S3's take them; S1's and S2's keep
theirs (as in their own banks, whose S3 lists apply by id today) unless the id is S3-special for another
monster (S2's Succubus 0xBB, Thor 0x91: S3's Dark Staff and Bulzome ids); the rest take a free id in
none of S3's lists. Ids stop at 0xD3: names are 0x648 + id.

**Looks:** S3's keep S3's sprite index (S3's battle sheets and ENEMY.CHP figures fit as they are); a
look identical to S3's set at the same index counts as S3's; others keep their index if free or take
one. The bank's sprite-set file (`_ZE<bank>000.CHP`, ENEMYS.CHP's role: monsters scripts add) holds
every look under its new sprite id; its HUD-figure file (`_ZF<bank>000.CHP`, sector bit 15 entries)
the figures that aren't S3's (S1's own figures, S2's and the PD's). Carried model files (S1's
converted ones, S2's, the PD's) become the bank's models from 0xD2 with their merged file ids.

**Bank data version 12** (`_ZB<bank>000.BIN`, loaded to 0x02740000 / 0x02750000): version 11's blocks
(stats, music pairs, alias, HUD and set tables, ENEMYS / own-figure file ids, model pairs and files,
place names; faces, scenery and shops 0 = S3's) plus +0x50: each id's origin {u8 scenario bank, u8 id}
(0xFF = none). `cart/banks.c mon_origin(id)` returns scenario bank << 8 | id for any bank, so rules a
monster brings follow it: S1's Titan arms (`rules.c x013_after_hit`, was bank 1 and id 0x6A) and the
S1/S2 exemption from S3's effect immunity ids (`battle.c x013_snapshot`, was banks 1-2).

**Battle sheets:** a unit is drawn from its battle's sheet under 0xC8 + its sprite index. A mixed
battle's sheet is its base battle's with the sets of monsters the bank shows another look at those
indices taken out and the bank's sets for its monsters added (`tools/monsters/sets.py`: a set is
relocatable, its scripts hold no offsets; every composed sheet is read back and compared).

**Checked** (Beetle, unified106, `scenes/test_mixbattle`: S3's first battle with S1's Garosh and Sniper
Elf, S2's Rainblood Queen and Succubus, the PD's Zeon and S3's Masked Pegasus): the engine words
(X005 alias, X007 sets / HUD / ENEMYS file / music, X014 model pairs and model end 0x428) point at bank
4's tables; the six units have their monster ids, origins and the records' HP (Succubus at its moved
id 1, origin S2 0xBB); the map's status box names all six; Zeon fights with the PD's own model; AI vs AI
16,000 frames, 9 combat scenes, no fault. test_states all passed (new: portal rows, monster origins).

**Added the same day (build 78):**
- **New game** (definition `new_game`: start, joins, each character's initial info from S3's X033
  table or a ported bank's rows) as bank data +0x48; scenario-select choices can be `"test": true`.
  Test images: New Game, Gabriel's last choice "a battle with monsters of every scenario".
- **Combat scenery** for battles on any scenario's map: the bank's block (+0x38) is keyed by battle id
  (the PD's way); each battle takes its base battle's record from its scenario (S3's X014 table, the
  ports' blocks), stage lists copied, its background copied into the bank's background file
  (`_ZK<bank>000.DAT`, 64 KB entries).
- **Own battles** (definition `battle_flags`, default `"own"`): the bank keeps its own battle-won flags
  (0x380-0x3FF) and rounds table, so Gaiden battles can take any ids; entering it from a sharing bank
  keeps the shared ones aside (persistent +0x4810), leaving brings them back (`cart/banks.c
  battles_switch`). `"shared"` for joint battles that must set the scenarios' own battle flags.
- **Scenes of other scenarios inside a mixed bank:** what the cart does for S1's and S2's own scene
  files (their short battle headers' stubs, S1's actor numbering and battle backdrops, the S1/S2 battle
  rules) now follows the scene's origin (bank data +0x54, `scene_origin()`), not the bank.
- **Placement tables:** X012 places the table of the scenario byte; a battle of another scenario has
  its table moved to the bank's scenario (S1's and the PD's battles have table 1 only: in a scenario-3
  bank they placed nobody and sat on a black screen). Moved, not shared: X012 deploys every table there
  is, and a table under two numbers placed each monster twice, the second set hidden but counted for
  victory (unified108-109; fixed in unified110: each monster once).

Checked (Beetle, unified108): New Game -> the test choice -> bank 4's room; its exit -> battle on S3's
first battle -> victory -> battle on S1's battle 4 (S1's map, forest stage and sky in combat) -> victory
-> battle on the PD's Yasha battle (the PD's arena map and combat backdrop) -> victory -> the room;
battle-won flags 0x51, 0x04, 0x27 set in bank 4; combat scenes in all three, no fault. test_states
all passed.

- **Creature categories** (X013's four "effective against" id lists, literals 0x06081918-0x06081924):
  a mixed bank has its own lists (bank data +0x58), each id in its source id's lists, set at battle start
  and at each combat (`banks.c bank_categories`). Checked: unified109, the bank's lists in all three
  battles' combats (S3's Masked Pegasus and S1's Garosh keep their categories).

- **Gaiden disc** (`tools/build_unified.py --gaiden PORTAL`, `build_sf3x.py --only-choice`): the
  scenario select has the one choice, taken without asking (choice flag 1, `cart/banks.c
  dream_select`). Checked: gaiden110, New Game -> name entry -> bank 4's room at once.

- **Gaiden COMPLETE and the next story:** `NEW_GAME.md` Gaiden chapters.
- **Monster portraits per bank** (the status screen): S3's X017 looks a monster up in S3's list by id
  (0x0608E8C8; S1's list is at 0x0608E680, S2's 0x0608E8B0, the PD's 0x0608E8D0 in their own X017s),
  so S1's, S2's and the PD's monsters showed S3's portrait for their id or none. The compiler now writes
  each ported bank's own list and faces (its FACE64M.DAT's faces; `_ZP<bank>000.DAT`) and each mixed
  bank's (each monster's from its scenario); the data file carries the lists (+0xD8); `src/sf3x.c
  sf3x_face_select` takes the bank's list and numbers its portraits from 64 (past FACE64M's 60), and
  `cart/facegen.c face_queue` reads those from the bank's file. Checked: test_states (each bank's
  monster gets its bank's portrait and file; bank 0 S3's); Beetle unified116, bank 4's battle 2: the
  Masked Pegasus's status screen shows its S3 portrait from the bank's file.
- **Made portraits for monsters with none** (build 78; campaign.json `"monster_portraits"`: `"made"`,
  the default, or `"game"` for the game's empty frame): a monster in no portrait list gets one made
  from its battle figure, the way the roster's extension characters get theirs (`src/sf3x.c
  sf3x_face_select` gives 0x100 | unit; `cart/facegen.c make_unit` reads the figure through X007's HUD
  table, literal 0x06054D70, and its figure file, literal 0x06054D74; a sector with bit 15 is in the
  bank's own figure file, bank data +0x26). The data file's flags word +0x20 bit 1 turns it on. Made
  each time the status screen asks (one slot, `MON_SLOT`), so a mixed bank's monster from any scenario
  works. Checked: test_states; Beetle unified116 status screens of S2's Rainblood Queen, the PD's
  Zeon, S1's Sniper Elf and S3's Masked Pegasus (with its list entry removed in the state), each
  showing its own battle figure. Build 83: the portrait is the whole figure, centred on its outline at 1.6x (a
  40-pixel window), no longer the top 32 pixels doubled (`make_from`; test_states 53).
- **Victory with a removed enemy:** Beetle unified116, the three test battles with every enemy of the
  active table killed at once: each ends in victory and goes on (scene 2, 3, 4.1), battle 2's removed
  Zeon (slot 1:20) still alive as a hidden reserve.
- **Dialogue portraits of S1/S2/PD rooms inside a mixed bank:** the face tables (dialogue faces, NPC
  faces, leader faces) follow the scene's origin (`cart/faces.c face_data`): a mixed bank's scene on an
  S1 room speaks with bank 1's tables, which are on the cart from boot.
- **Removed enemies keep the unit numbering:** a removed slot stays a monster of reserve group 0x7F,
  which no script calls in (hidden, no turns, not counted for victory), so the battle's later units keep
  the numbers its script uses. Only a script that moves that very unit (X012 export 25) could bring it in.

**Not done yet:**
- The Gaiden chapters' carried flags (`complete.carry_flags`): to be set once the Gaiden stories are
  plotted. Banks: Gaiden 1 and 2 share bank 4, the S3 Gaiden uses bank 5.
- S2's monster rules are all handled (`S2_BATTLE_RULES.md`: the Titan's by monster origin, the rest by
  the scene's origin or at port time); Hedva's own combat clip (M6) has no hook in S3's X014 and stays
  cosmetic.
