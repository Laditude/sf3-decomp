# Scenario banks (SF3X build 23)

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
  across the change: the S3 system flags 0x103 (in battle), 0x110–0x113 and 0x13E so far. A flag
  census of all four discs will settle the shared list.
- **Saving.** The current bank (persistent block +0x6000) and the inactive banks' flags
  (+0x6100, 4 × 512 bytes) are part of SF3X's persistent block, which the compressed save stores
  with the game. After a save is read or a new game starts, `bank_apply` points the scene table at
  the saved bank. The live flags are the game's own (saved as usual).

## Data (`build_sf3x.py`)

- Data file header +0xF0: offset of the bank block: u16 banks, u16 portals, u16 shared flags, u16 0;
  banks × {u8 bank, u8 0, u16 rows, u32 rows offset}; portals × {u8 bank, u8 0, u16 scene, u16 entry,
  u16 0}; u16 shared flag ids; then each bank's scene rows (16 bytes: location, X1, CHP, X5, music,
  MPD, ?, CHR).
- `campaign.json`: `portals` and `shared_flags` (`"test": true` entries: test-roster builds only).
- `--port scenes.json` (from `port_scenes.py`): `banks` (rows per bank) and `file_maps` (the file-id
  map that ported scenes' loads go through, build 22).

## Tested (Beetle, 12 Oct 2026)

From the S3 field state (scene 50), portal 0x1C0 takes the game into bank 2 (S2 Balsamo), whose
opening plays. Entered from bank 2, the ported S2 scenes run under their own S2 numbers. See
`docs/PORT_S2.md` §9 for the smoke test over all 148 ported S2 field scenes.

## Still to do

- Flag census, then the real shared-flag list (and whether some flags map between scenarios rather
  than being shared).
- Location ids and music ids per bank (the scene rows keep each scenario's values; the engine reads
  location ids for place names and music ids for its sound table).
- Debug mode's scene select and banner know bank 0 only.
