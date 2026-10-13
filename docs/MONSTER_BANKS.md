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
| X014 0x06098D3C / 0x06098CC4 | 210 models, file = model + 0x353 | X8PC700–909 | bank-aware base and count |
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
  **S2's own X2ST stages fault in S3's X014** (same container, different data after loading; checked
  with S2 battle 41: S3's X2ST001 runs, S2's X2ST001 faults 125 frames into the combat), so for now
  every S2 map uses S3's per-terrain stages (X2ST900-907) under S2's background. PD and S1 have no
  block yet (S3's table, first record).
- **Open:** in S2 battle 202, after the intro's last choice the screen stays black (display on,
  units placed with S2 stats, CPU in the frame wait) with or without the graphics tables: not yet
  understood. Combat models and portraits (4.3–4.4) are not done; S2's hard-coded special cases.
