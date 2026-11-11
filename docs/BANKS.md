# Scenario banks (SF3X builds 23–24)

SF3X is deprecated (`STRUCTURE.md` §9, 11 Nov 2026): this is research. Definitive's design, written in the decomp's C,
is `SCENARIO_BANKS.md`.

The unified campaign runs scenes from all four discs on the S3 engine. Each scenario's scene files
were written against their own **scene numbers** (warps, scripted scene changes, battle exits) and
their own **event flags** (story progress). Renumbering them into one merged space fails on 8-bit
immediates: `mov #47,r1` cannot hold a merged scene number of 170 or more, and flag ids below 128
are immediates too. So each scenario keeps its numbers in a **bank**.

| Bank | Scenario | Scene table |
|---|---|---|
| 0 | Scenario 3 (base game) | the game's 169 rows + `scenes_ext.json` rows from 169 (cart, boot) |
| 1 | Scenario 1 | rows from `tools/port/port_scenes.py` (data file) |
| 2 | Scenario 2 | rows from `tools/port/port_scenes.py` (data file), all 206 S2 scene numbers |
| 3 | Premium Disc | rows from `tools/port/port_scenes.py` (data file) |
| 4, 5 | mixed monster banks (build 78: Gaiden chapters, joint battles) | rows of compiled scenes only (`tools/scenes/build_scenes.py`, `scenes/banks/*.json`; `MONSTER_BANKS.md`) |

## How it works (`src/cart/banks.c`)

- **Scene table.** X002 reads the scene table through the pointer at 0x06030260 (build 18), indexed by
  the 16-bit scene number at game state +0x10. The pointer always points at the current bank's
  table. Only two engine functions read the scene number: the scene loader (X002 slot 1, 0x0602CE78)
  and the warp resolver (0x0602C706). Scene-specific behaviour lives in the scene files.
- **Portals.** Scene numbers 0x1C0–0x1FE are portals in every bank: portal k is entry k of
  `campaign.json`'s list (target bank, scene, entry). The scene loader is hooked (`scene_load`, hook
  40, X002 slot 1 and its four callers in X002). When it sees a portal number, it switches the bank
  and writes the target scene and entry before any file of the scene is loaded. A warp or a scripted
  scene change in any scenario can therefore cross into another scenario by naming a portal.
  Warp tables hold 9 bits (scenes 0–0x1FE), so portals are reachable from warps.
- **Flags.** Event flags are a 512-byte bit array at 0x06030FA0 (flag n: byte n >> 3, bit
  1 << (n & 7); X002 slots 12/13/14). On a bank change the live array is stored as the old bank's
  and the new bank's array is loaded. The flags in `campaign.json` `shared_flags` keep their values
  across the change (0x100–0x1FF, below).
- **Flags the engine clears itself.** On every scene entry X002 (0x0602D088) clears flags
  0x200–0x2FF; when the scene's location id (scene row column 0) differs from the previous scene's,
  it also clears 0x300–0x37F, sets 0x12F and resets the place-name cycle. Location ids are per
  scenario, so a bank change marks the previous location unknown (0x060303DC = -1): the first scene
  of the new bank always counts as a new location.
- **Engine flag census** (static scan of every engine module's calls to X002 slots 12–14 with a
  constant id): S3 uses 129 flags, S2 86, almost all in 0x100–0x17F with the same ids in both
  engines (in battle 0x103, menus, chapter state), so **0x100–0x1FF is shared**. Others the engine
  touches: 0x200–0x2FF (scene-local, see above), and X031/X033's character-join flags 0x405–0x951
  (story: per bank).
- **Saving.** The current bank (persistent block +0x6000) and the inactive banks' flags
  (+0x6100, 4 × 512 bytes) are part of SF3X's persistent block, which the compressed save stores
  with the game. After a save is read or a new game starts, `bank_apply` points the scene table at
  the saved bank. The live flags are the game's own (saved as usual).
- **Leader and scenario (build 24).** Game state +0x100 is the force leader's character id (X007
  loses the battle when that unit falls), +0x101/+0x102 the scenario number S3's engine runs as (1
  Synbios, 2 Medion, 3 Julian); most modules read it, and battle scenes pick their force's placement
  table by it (`docs/PORT_S2.md` §9). S3's own scenes change +0x102 mid-game (X1DREAM: 1, 2, 3;
  X1LECHA: the force the player picks). Each bank keeps its own three bytes: on a bank change the old
  bank's go to the persistent block (+0x6900, 4 × 4 bytes) and the new bank's come back, or, on the
  bank's first entry, its defaults from `campaign.json` `banks` (S2: Medion 0x14, scenario 2; PD:
  Synbios 0, scenario 1, as its pre-battle scene sets them). In banks 1/2 S3's extra loss check on
  unit 31 (Gracia) reads the leader instead (`x007_unit_req`).

- **Battle ids (13 Oct 2026).** A scene row's battle id (column 2, game state +0x18) keys the
  battle-won flag 0x380 + id and the rounds table at game state +0x120 + (id & 0x7F) (both shared by
  all banks: the flags are in `campaign.json` `shared_flags`), SF3X's battle rules (`campaign.json` `battles`, by id alone), keyed combat scenery and the
  PD's tint table. So every battle keeps one id across the banks:

  | Scenario | Ids | Count |
  |---|---|---|
  | S1 | 0x01-0x21, 0x79-0x7B (second visits) | 36 |
  | PD | 0x23-0x25 (battles 8-10), 0x26-0x28 (battles 1-3, moved from 0x79-0x7B by `port_scenes.py` `battle_ids`), 0x7C-0x7F (4-7) | 10 |
  | S2 | 0x29-0x4F | 39 |
  | S3 | 0x51-0x77 | 39 |
  | Free | 0x22, 0x50, 0x78 | 3 |

  No PD scene names its battle ids or battle-won flags in code (scan of all 30 PD scene files), so the
  move is the scene rows plus the scenery keys. New battles beyond three need a wider rounds table
  (or rounds kept per bank) and bank-qualified battle rules.

## Data (`build_sf3x.py`)

- Data file header +0xF0: offset of the bank block: u16 banks, u16 portals, u16 shared flags, u16
  hand-overs; banks × {u8 bank, u8 scenario (0 = keep), u16 rows, u32 rows offset, u16 bank data file id,
  u16 0x8000 | leader (0 = keep)}; portals × {u8 bank, u8 0, u16 scene, u16 entry,
  u16 0}; u16 shared flag ids; hand-overs × {u8 bank, u8 target bank (| 0x80 = resume), u16 from scene,
  u16 to scene, u16 scene, u16 entry, u16 0} (build 41); then each bank's scene rows (16 bytes:
  location, X1, CHP, X5, music, MPD, ?, CHR).
- `campaign.json`: `portals`, `handovers` (`CAMPAIGN.md`), `shared_flags` (`"test": true` entries:
  test-roster builds only) and `banks` (each bank's leader and scenario on first entry).
- Persistent block (build 41): +0x6010 16 bytes, hand-over k done = bit k; +0x6020 4 × {u16 scene + 1
  (0 = none), u16 entry}, where each bank resumes. Cart scratch 0x02560D00: bank << 16 | the scene
  loaded last (reset by `bank_apply` after a reset or a save is read).
- `--port scenes.json` (from `port_scenes.py`): `banks` (rows per bank) and `file_maps` (the file-id
  map that ported scenes' loads go through, build 22).
- Bank data files (`<prefix>B0000.BIN`, 'SF3B', loaded to the cart at 0x02700000 + 0x10000 × bank at
  boot): the header grows by one offset per version (`port_scenes.py`, the comment above `head`).
  Version 11 (build 61), +0x4C: the source disc's place names, {u16 count, u16 offset per scene (0 =
  none)}, then 0-ended code strings; the file menu shows them for the bank's saves through virtual
  messages 0x1300 + 0x100 (bank - 1) + scene (`src/sf3x.c bank_place`, `cart/save.c sf3x_slot_draw`).
  Strings that every bank needs at once stay out of the main data file, which must fit 64 KB.

## Tested (Beetle, 12 Oct 2026)

From the S3 field state (scene 50), portal 0x1C0 takes the game into bank 2 (S2 Balsamo), whose
opening plays. Entered from bank 2, the ported S2 scenes run under their own S2 numbers. See
`docs/PORT_S2.md` §9 for the smoke test over all 148 ported S2 field scenes.

## Still to do

- Force membership (flags 0x000–0x0EF) is shared by all banks since build 27: one roster
  (`FORCE_CONTEXT.md`).

- Story flags that should carry between scenarios (e.g. a character's fate) map via portals' scripts
  or a mapping list, once the campaign is laid out.
- Music: none needed for scenes. S2's 50 music ids play byte-identical songs under the same ids on S3
  and the PD (S1 too, except id 0x09 → S3 0x07), `docs/MUSIC_AUDIT.md`. Battle music is chosen by
  X007 per monster/party table and needs banking with the monster banks; 13 S2 sound-effect ids
  changed in S3 (listening pass, then rewrite at port time). Location ids need nothing more.
- Debug mode's scene select and banner know bank 0 only.

## Banks 4 and 5; portal rows (build 78)

- **Banks 4 and 5** are mixed monster banks (`MONSTER_BANKS.md`). Their bank data loads to 0x02740000 and
  0x02750000 at boot; their inactive flags, game-state bytes and resume points are kept at persistent
  +0x4400 (2 x 512), +0x4800 (2 x 4) and +0x4808 (2 x 4), after the item counters (banks 0-3 stay where
  builds 23-77 put them, so older saves read as before). Save slots name their places from virtual
  messages 0x1B00 + 0x100 (bank - 4) + scene and their number "G1" / "G2" (`src/sf3x.c bank_place`,
  `cart/save.c`).
- **Own battles** (bank entry leader word bit 14, mixed banks' default): the bank's battle-won flags
  0x380-0x3FF are not carried across its bank changes, and the rounds table (game state +0x120) swaps:
  the sharing banks' values wait at persistent +0x4810 (16 + 128 bytes) while it runs, banks 4-5's own
  rounds at +0x48A0 (2 x 128) while they don't (`banks.c battles_switch`).
- **Portal rows.** X002's scene loop (0x0602CB2C) computes the row pointer from the scene number before it
  calls the scene loader (slot 1, `scene_load`), which resolves portals; it then takes the battle id
  (+0x18), map (+0x1A), column 6 (+0x103) and whether to load the battle or the room modules from that
  row, which for a portal number lay past the table: a portal into a battle ran the battle file with the
  room module (the PD battle portal 0x1C4 faulted at frame ~175), and a battle's exit through a portal ran
  a room with the battle modules. At boot (`banks.c portal_rows`) the scenario banks' tables are copied to
  the cart (0x02680000 + 0x2000 (bank - 1), 512 rows each) and every table, bank 0's cart table too, gets
  at row 0x1C0 + k a copy of portal k's target row. `table_of(b)` is the copy. `emu/state_patch.py`
  writes the same when it upgrades a state. Checked: test_states (portal rows), the PD battle portal and a
  bank 4 battle's victory exit through portal 0x1C1 run without fault.
