# New game and the scenario select (SF3X build 53)

Phase 1 of the roadmap: a new game can start any scenario on the one disc. Built 14 Oct 2026.

## How each disc starts a new game

Each disc's X002 game reset (slot 10) clears the game state, calls X033 at 0x06078000 (slot 0,
the new-game routine) and sets the first scene:

| Disc | Initial-info table (X033 file offset) | Start scene, entry | Extra |
|---|---|---|---|
| S1 | 0x1D80 (21 rows: Synbios's force at S1's start levels, and Medion) | 0x26 X1OP101, 1 | S1 X002 0x06028E70(0): Synbios joins; leader 0 |
| S2 | 0x2EBE (40 rows: S1's characters promoted at L15, Medion's force at S2 levels) | 0x2E X1OP201, 1 | none |
| S3 | 0x54E6 (59 rows) | 0x2B X1HNSNOP, 4 (the title) | none |
| PD | 0x5734 (60 rows) | 0x0E X1HNSNOP, 4 | none |

The rows are SF3Tools' InitialInfo: 32 bytes {character, class, level, sex, weapon, accessory,
4 items, 4 x (weapon type, weapon EXP)}, ended by character 0xFF. Class ids are the same numbering
on all four discs; item ids too, apart from S1/S2's renumbered ones (`tools/port/items.py`) and the
PD's item 299. Character ids are S3's, apart from S2's Julian (0x1F -> 7) and Gracia (0x28 -> 0x1F).

**S3's X033 slot 0** (0x0607807C) does more than the rows: it names characters 0-59, sets each row's
class, equipment, items, level and weapon skills, then sets the game state's defaults (+0 = 0xF331,
gold 500, scenario 3 at +0x101/+0x102, button and config bytes +0xF5-+0x11E), the stereo setting,
joins S3's starters (7 Julian, 31 Gracia, 32 Donhort, 40 Kate, 42 Edmund) and makes Julian the
leader.

**S3's title and New Game:** 1ST resets the state at boot (before SF3X loads) and the title runs as
scene 0x2B. New Game doesn't reset again: it goes on to scene 0 entry 1 (X1OPMOV, the opening
movie), then X1DREAM (the questionnaire). The other X032 calls of the reset are hooked by SF3X
(`sf3x_hook_reset`).

## What SF3X does

- **Scene select:** `scenes/scenario_select` (scene 174 on an Aspia castle room, S3 row 78) asks
  Yes/No for Scenario 1, 2, 3 and the Premium Disc in turn. Scenario 3 goes to scene 0 entry 1 (S3's
  own new game); the others go through new-game portals.
- **Getting there:** `campaign.json` `scenario_select` (data file +0xE8). After boot or a reset
  (`NEWGAME_PENDING`, cart scratch 0x02560D04) the first scene load is checked: if it is bank 0's
  scene 0 entry 1, it becomes the select scene (`cart/banks.c scene_load`). Reading a save clears the
  flag.
- **New-game portals:** `campaign.json` portals with `"new_game": true` (0x1CB S1, 0x1CC S2, 0x1CD
  PD; flag bit 0 of the portal record). After the bank switch, `bank_new_game` runs the cart copy of
  X033 slot 0 with its table pointer (pool word 0x0607831C) swapped for the bank's rows. It then
  restores the bank's leader and scenario bytes, removes S3's five starters (X002 27, force 0) and
  joins the bank's starters (S1: Synbios).
- **The rows:** `tools/port/port_scenes.py` `new_game` per source disc writes them into the bank
  data (version 10, +0x48: {u16 start scene, u16 entry, u8 joins, 3 x 0, join ids padded to 4,
  rows, 0xFF}), converted for the merged roster. Left out: S2's spare Julian (id 7, used by the
  merged Julian) and the PD's Jane (class 0x6B, which S3's engine lacks).
- **One scenario at a time:** a game started from the select (any choice) sets the persistent
  byte +0x6030 (saved with the game), and the campaign's hand-overs don't apply to it. Games that
  reach the campaign another way (today: the test portals) keep them.
- **Play builds:** test portals stay in the list as dead entries (bank 0xFF), so the new-game
  portals keep their numbers in every build.

## Found along the way

- **Bank data was cut to 16 bytes on every cold boot (fixed in build 53).** `bank_boot` copied as
  many bytes as 1ST's file loader returned, and that loader (0x060124F4) always returns 16. So since
  build 23, on a cold boot, each ported bank's data held only its header. Monster stats, battle music
  by monster, portraits, scenery, models and shops read zeros. Save-state tests wrote the whole file
  and didn't show it. The size now comes from the file's GFS directory record (12 bytes per id, +4).

## Not done yet

- Gold, items in storage and other new-game state stay S3's (500 gold) for every scenario.
- The PD's own new game (its opening and menu) is reached but not checked further.
- Each scenario's opening and its first hours still need playing through (ROADMAP phase 1).
