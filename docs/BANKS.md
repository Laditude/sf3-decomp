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

- Story flags that should carry between scenarios (e.g. a character's fate) map via portals' scripts
  or a mapping list, once the campaign is laid out.
- Music: none needed for scenes. S2's 50 music ids play byte-identical songs under the same ids on S3
  and the PD (S1 too, except id 0x09 → S3 0x07), `docs/MUSIC_AUDIT.md`. Battle music is chosen by
  X007 per monster/party table and needs banking with the monster banks; 13 S2 sound-effect ids
  changed in S3 (listening pass, then rewrite at port time). Location ids need nothing more.
- Debug mode's scene select and banner know bank 0 only.
