# New game and the scenario select (SF3X build 54)

Phase 1 of the roadmap: a new game can start any scenario on the one disc. Built 14 Oct 2026 (build
53); the select moved to its proper place in build 54.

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

**S3's boot, title and New Game** (verified by cold boot, build 54):

1. Boot: 1ST resets the state (before SF3X loads); scene 0 entry 0, then 0x2B entry 4 (X1HNSNOP)
   as the attract, both loaded outside X002's scene loader (SF3X's `scene_load` doesn't see them).
2. Start: scene 0 entry 1, **X1OPMOV, the title** ("PRESS START BUTTON"; its start event loops the
   title picture and the attract until Start, then asks for exit 2).
3. Start: scene 1 entry 1, **X1DREAM, Gabriel's room**. His lines, then X1DREAM calls the reset
   (X002 slot 10, 0x0605EFB8) and the file menu (X032): Begin / Continue / Copy / Delete (Begin
   first on an empty backup RAM).
4. Begin: the reset has set scene 0x2B entry 4; X1DREAM goes on with Gabriel's new-game lines
   (Fey, "the final hero", the hero's nature) and the **name entry** (Start = Done), then loads
   0x2B.4 through X002's loader: X1HNSNOP entry 4, S3's opening (the ship).

## What SF3X does

- **The question (build 54):** after Begin, Gabriel's hero descriptions and the name entry (all
  three heroes, so the names serve every scenario), Gabriel asks whose story to follow, in his room:
  "Whose story will you follow?", then Yes/No for Scenario 1, 2, 3 and the Premium Disc in turn
  ("Then let us choose again." after four Noes). `cart/banks.c dream_fade` runs before X1DREAM's
  exit (on its sound command, 1ST 0x060128E8 sound_cmd(0xF5), through X1DREAM's literal 0x0605FC94, hook 71), with X1DREAM's own speech
  call (X022 19, helper actor 61, as Gabriel's lines) and Yes/No (0x0605E480, 0 = Yes). The lines are
  SF3X virtual messages 0x1200-0x1205 (data file names block, range 4; `src/sf3x.c virtual_name`),
  from `campaign.json scenario_select` (welcome, again, one question and portal per choice; data
  file +0xE8: u16 first message, u16 choices, u16 speaker, u16 0, per choice {u16 portal, u16 0}).
  A portal answer becomes the exit's scene (that bank's new game); Scenario 3 (portal 0) keeps 0x2B
  entry 4, S3's opening. Checked by cold boot (unified51): S1 to X1OP101, the PD to its opening, S3
  to the ship; the heroes' names kept.
- **Before the synchronicity questions (builds 56-57):** after the name entry X1DREAM calls X033
  slot 6 (0x0605F37C, literal 0x0605F42C: S3's defaults for S1's and S2's outcomes when no save is
  imported; S2's own new game sets the same ones for S1's, the PD's all of them) and then asks
  "Would you prefer to remind me what happened in your previous adventures?" (0x96E); Yes leads to
  the S1/S2 questions (0x96F-0x990), which set those outcome flags and join the characters asked
  about. Originally only in debug mode (byte 0x06023A1E; X1DREAM 0x0605E3D8 turns it on from a
  button code in this room, pad word 0x060214BA = 0x150). The select now runs from that call
  (`dream_ask`, hook 69), and since build 57 X1DREAM asks when the call returns nonzero
  (`build_sf3x.py dream_edits`: 0x0605F382 `mov r0,r1; nop` in place of the debug byte's load):
  `dream_ask` returns nonzero for Julian's story only, so his players always get the questions;
  without a cartridge X033 slot 6 itself returns 0x102 and plain S3 asks by default too.
- **Each story's outcomes (build 57):** a choice first clears the shared outcome flags from its
  own story on (`campaign.json` `clear_outcomes_from`; S1 0x400: every outcome, S2 0x800: S2's and
  later ones), so Synbios's game no longer starts with S3's guesses about S1 (0x412, 0x420,
  0x423-0x427, 0x42A, 0x45E, 0x463, 0x46F, 0x489, 0x52D were set) and Medion's no longer with S2's
  own (0x831, 0x88A-0x88E). Then its own questions (`quiz`, data file select block; `cart/banks.c
  dream_quiz`): Medion gets "remind me...?" and X1DREAM's S1 part (0x970-0x980 and the egg
  questions 0x979/0x97A when the chicken followed), flags only (joins don't apply: S2's new game
  sets its own force). The PD keeps S3's defaults (the same as its own).
- **When it asks:** only on a new game. The file menu's reset (X1DREAM's call and X032's two,
  `sf3x_hook_reset`) sets `NEWGAME_PENDING` (cart scratch 0x02560D04); Continue reads a save, which
  clears it; the title exit (scene 0.1) and loaded saves only fade. Build 53/early 54's scene 174
  (`scenes/scenario_select`, removed) and its scene_load redirect are gone.
- **New-game portals:** `campaign.json` portals with `"new_game": true` (0x1CB S1, 0x1CC S2, 0x1CD
  PD; flag bit 0 of the portal record). After the bank switch, `bank_new_game` keeps characters
  0-59's names (Gabriel's entry) and runs the cart copy of X033 slot 0 with its table pointer (pool
  word 0x0607831C) swapped for the bank's rows. It then restores the bank's leader and scenario
  bytes, makes every character 0-59 leave the forces and clears their force values (build 54: the
  file menu's reset has put S3's whole world there, Synbios's and Medion's S3-era forces in forces 1
  and 2), then joins the bank's starters (S1: Synbios). Checked by cold boot: S1 starts with force
  values {Synbios: 1} only.
- **The rows:** `tools/port/port_scenes.py` `new_game` per source disc writes them into the bank
  data (version 10, +0x48: {u16 start scene, u16 entry, u8 joins, 3 x 0, join ids padded to 4,
  rows, 0xFF}), converted for the merged roster. Left out: S2's spare Julian (id 7, used by the
  merged Julian) and the PD's Jane (class 0x6B, which S3's engine lacks).
- **One scenario at a time:** a game started from the select (any choice) sets the persistent
  byte +0x6030 (saved with the game), and the campaign's hand-overs don't apply to it. Games that
  reach the campaign another way (today: the test portals) keep them.
- **Play builds:** test portals stay in the list as dead entries (bank 0xFF), so the new-game
  portals keep their numbers in every build.

## Finished scenarios (build 62)

How the discs end (agent read of all four discs, 14 Oct 2026; addresses in `ENGINE_NOTES.md`):
- **S1:** X1ENDING (scene 5) → X1AS_OKU 125.1 → X1Z_AS 122.1 (epilogue) → X1DREAM 4.3. Gabriel
  asks to record the adventure, sets +0xFF, moves the game to scene 160 entry 10 ("COMPLETE") and
  opens the save menu (X032 slot 9), then explains that the record carries on into Scenario 2, shows
  the end logo and goes to scene 2.1 (the title). Scene 160 itself only says the record is finished.
- **S2:** X1ENDING → X1HNEND 194.1 → X1DREAM 4.9: the same at scene 5 entry 10, "the record will be
  used for the next adventure".
- **S3:** X1ENDING → X1DREAM 1.9: the same at scene 2 entry 10; then the epilogue or the title.
- **PD:** no completed record; its X1ENDING returns to its main menu.
- **Imports:** S2's Begin offers to continue a completed S1 record: it copies S1's characters 0-19,
  their force nibbles, gold and flags, sets 0x160 and skips the naming, the S1 questions and X033
  slot 6. S3's offers S1/S2/S3 records (S2: characters 20-39 too, 0x161; S3: everything, a New
  Game+, 0x162).

In SF3Sync every save is S3's type (SFORCE33, 0xF331), so the scenario comes from the bank:
- **Continue on a completed S1 record** (bank 1, scene 160) starts S2's new game in its own bank,
  as S2's import would: characters 0-19 keep their records and force nibbles (Synbios's force as
  the S1 game left it), the shared outcome flags stay (S2's and later cleared, as the select's S2
  choice does), 0x160 is set (S3's X033 slot 6 then keeps S1's outcomes), and Medion's force gets
  S2's start and 500 gold. No select, no quiz: the outcomes come from the record
  (`cart/banks.c finished`).
- **Straight on (build 63, the owner):** on one disc there's no need to stop. Right after the COMPLETE
  save Gabriel asks "Would you like to go on to Scenario 2 right away?" (`campaign.json` carry_on,
  virtual message 0x1210). Yes: S2's opening at once, with the same carry-over as Continue. No: his
  closing lines, the end logo and S3's title, and the record carries on later through Continue. The
  ported S1 X1DREAM calls `cart/banks.c complete_ask` (scene API 9) in place of X032 slot 9, with his
  talking flag in r4; its next six instructions branch to the scene's exit on Yes
  (`port_scenes.py` S1 code_patches, checked against the bytes they replace).
- **S2 -> S3 (build 64):** S2's Gabriel and ending scenes are ported (`PORT_S2.md`), with the same
  question after S2's COMPLETE save ("go on to Scenario 3 right away?", 0x1211). Continue on a
  completed S2 record (bank 2, scene 5) or Yes starts S3 as S3's import of an S2 record does
  (`cart/banks.c s3_new_game`): S3's bank and X033's S3 set-up (rows, 500 gold, scenario 3, Julian's
  starters and leadership), Medion's force kept (records and force values 20-39) and Synbios's (0-19)
  when the game came from S1 (0x160), 0x161 set, Julian/31/32 in force 3, X033 slot 6 for its joins
  (Synbios's S3-era force as reserves when the game didn't come from S1) with the game's own story
  outcomes kept, then S3's opening (0x2B.4), no naming or questions.
- **After the COMPLETE save** S1's code goes to scene 2.1, S1's own title and file menu. A scenario
  bank's scene 2 is S3's title instead (or S2's new game after a Yes), so the menus are always S3's.
- **A bank's completed record is not an S3 one:** reading it clears +0xFF (and fixes the game's
  checksum), so S3's Gabriel never offers it as an S3 import and X032 doesn't draw "COMPLETE"
  over the place name; the slot reads "Scen. 1 / COMPLETE" from the scene (`cart/save.c`).
- Checked (build 64): test 42c (both cases); unified69 from a record saved in S2's bank at 4.9:
  S2's Gabriel, the save, the question on screen, Yes -> S3's opening on the flagship (Julian leads,
  scenario 3), No -> his closing lines and S3's title; Continue on the completed S2 record -> S3's
  opening.
- Checked (build 63): test 42b (Yes / No through scene_load, the three patches in the ported file);
  unified67 from the owner's S1 save warped to S1's COMPLETE scene: the save, the question on screen, Yes
  -> S2's opening; No -> the closing lines, the end logo, S3's title.
- Checked: test_states 42 and the read-back test; on unified65, S1's COMPLETE scene reached by warp
  from the owner's S1 save: Gabriel's lines, the save, the end logo, S3's title; then Continue on that
  record: S2's opening with Medion, Synbios's four still in force 1 at their S1 levels, 0x160 set.

## Gaiden chapters: COMPLETE and the next story (build 78)

The owner (17 Oct 2026): three Gaiden scenarios, one side story beside each main scenario; each Gaiden's
chapters lead on to the next; a Gaiden's last scene records a COMPLETE save, and any COMPLETE record can
start a new game. Every character of the roster keeps level, class, equipment and items, and the flags of
minor story outcomes carry; a main scenario still starts at its usual opening (the variations come later
in it; only the synchronous campaign weaves them together).

- **The COMPLETE save:** a Gaiden's last scene has `[complete save]` (screenplay; C `complete_save()`,
  scene API 10, `cart/banks.c`): X032 loaded over X017 as the churches load it, the message window
  closed, game state +0x14 = the scene (as the church), flag 0x109, +0xFF = 1 while X032's save menu
  writes the record, then X017 again. The scene then goes on, e.g. to S3's title (portal 0x1D1).
- **Continue on it** (`cart/save.c` notes a mixed bank's record with +0xFF; `banks.c gaiden_next`):
  Gabriel asks for the bank's next story (scenes/banks "complete": the question and one line per story,
  virtual messages 0x1220 + 0x10 (bank - 4) + k) with his Yes/No, or takes the only one; its new-game
  portal follows (a scenario's: 0x1CB S1, 0x1CC S2, 0x1CD PD, 0x1D0 S3's opening; or the next Gaiden
  bank's).
- **The carry-over** (`bank_new_game`, CARRY_FROM): the story's own new game as usual (its X033 rows,
  its joins; S3's: X033 slot 0's whole set-up), then every character who was in the Gaiden's force (any
  force value) gets their Gaiden record back, every force value is cleared before the story's joins
  (extension characters' too: they join through the story), and the bank's `carry_flags` ranges are
  copied from the Gaiden's flags. The game is a single scenario (P_MODE).
- **Checked** (Beetle, unified113/114, `scenes/test_mixend` after the three test battles): the save menu
  wrote the record; Continue -> Gabriel's question -> Scenario 1: S1's opening, Synbios leading, only
  him in the force, the Gaiden's records kept, flag 0x401 (set in the Gaiden) set; -> Scenario 3: S3's
  opening, scenario 3, Julian leading, S3's starters in force 3 and no one else, Synbios at his Gaiden
  level 1 (S3's own rows make him 15), flag 0x401 set.

## Found along the way

- **Build 53 put the select in place of the title (fixed in build 54).** It took bank 0's scene 0
  entry 1, read as "New Game's first scene", but that is X1OPMOV, the title. The select came up
  at the first Start, before the file menu, so Continue was only reachable through the S3 choice,
  and that choice dropped back onto the title. Found by the story runs (S3 sat on the title).

- **Bank data was cut to 16 bytes on every cold boot (fixed in build 53).** `bank_boot` copied as
  many bytes as 1ST's file loader returned, and that loader (0x060124F4) always returns 16. So since
  build 23, on a cold boot, each ported bank's data held only its header. Monster stats, battle music
  by monster, portraits, scenery, models and shops read zeros. Save-state tests wrote the whole file
  and didn't show it. The size now comes from the file's GFS directory record (12 bytes per id, +4).

## Not done yet

- Gold, items in storage and other new-game state stay S3's (500 gold) for every scenario.
- S3's own completed records keep S3's New Game+ import (Gabriel's offer at Begin).
- Not carried as the discs do: the S2 import's item sell-off and parked gold (SF3Sync keeps each
  force's store; one purse from S3 on); S3's import also revives characters who were down and marks
  them (flags 0xE00 + c): not done.
- The PD's own new game (its opening and menu) is reached but not checked further.
- Each scenario's opening and its first hours still need playing through (ROADMAP phase 1).
