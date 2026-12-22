# Sync battles: design draft (11 Nov 2026, for the user's review)

The chronological cut (`Work/incoming/chrono_2026-11-11/chrono cut.xlsx`, `CAMPAIGN.md`) has three battles where the
forces fight together:

| Sync battle | Scenarios' battles | From the draft |
|---|---|---|
| 1 | S1 B8 + S2 B5 | "Perspective switches per turn." |
| 2 | S1 B15 + S2 B10 | Dantares: flanked; Campbell: Medion surprises them; Benetram thanks Medion; "when the player regains control of Synbios, perspective switches after each turn" |
| 3 | S3 B30 + a new battle for Synbios (BX) + one for Medion (BX), then S3 B31 | three forces |

## What the engine already does (decomp, S3's engine)

- **One placement table per force:** every battle file has up to four placement tables. Deployment fills **every**
  table at once: each force's characters fill its own empty slots, by their force number. S3's multi-force battles
  use tables 1, 2 and 3 together (`BATTLE_TABLES.md` "Deployment").
- **Switching who is controlled:** game state +0x101 (the force the engine runs as, which decides whose units are
  shown and moved) and +0x102 (the controlled force) can change mid-battle. Front mode +0x103 = 3 rotates forces
  1 → 2 → 3 at the start of each round (S3 battles 328 and 329, through X002 export 83). Mode 1/2 alternates a
  second army each round (table 4, S3 battle 303). Both fade and reload the camera on the switch.
- **Loss conditions:** Synbios, Medion, Gracia or Julian at 0 HP loses the battle, deployed or not. Other losses
  are scripted per battle.
- **Experience:** every character earns EXP for its own actions, whichever force it belongs to.
- **Saves:** a save holds every character's force number, so both forces' members and their state live in one
  save (late S3 saves already hold all three forces).

So a sync battle needs no new deployment or save machinery. The open questions are the rules of play.

## Proposed structure

- **One battle file per sync battle, based on one of the two original battles** (its map, enemies and script),
  with a placement table for each force: table 1 Synbios, table 2 Medion (table 3 Julian for battle 3). The other
  scenario's battle is not played; the sync battle replaces both in the chronological cut. In single-campaign play
  (Definitive with one scenario, or one campaign of Definitive with all four) the original battles stay as they are.
- **Switching:** the engine's own mode (forces take turns by round, with a short fade and camera move to the
  active force) costs no new engine code and matches S3's penultimate battle. Switching on *every unit's turn*
  (whoever acts, their force's portraits and camera) is possible but needs new engine code and is harder on the
  player's view; I suggest the round-based switch unless you want the other.
- **Arrivals:** battle 2's script (Medion flanking the enemy) fits the existing reserve units: Medion's force is
  deployed but held back, then brought in by the script at the moment of Dantares's and Campbell's lines, after
  which switching starts ("when the player regains control of Synbios").
- **Deployment counts:** each force deploys its own table's slots (12 each in S3's battles). Two full forces is 24
  characters plus the enemies; S3's three-force battles show the engine and its sprite memory handle that. The
  count per force is a battle-file choice.
- **After the battle:** each force keeps its own EXP, items and level-ups (they are per character). Gold and the
  battle's item rewards go to the force whose scenario the story continues in.

## Questions for you

1. Switch per round (engine-native, as S3's penultimate battle) or on every unit's turn?
2. Which original battle is the base for battles 1 and 2 (map and enemies): Synbios's or Medion's? Or a mix
   (one map, both enemy sets)?
3. Battle 2: Medion's force arrives mid-battle by script, as above?
4. How many of each force deploy (for example 8 + 8, or each force's usual 12)?
5. Battle 3: what are the two new BX battles: separate fights just before S3 B30, or parts of one three-front
   battle? They need maps, enemies and scripts.
6. Who gets the battle's gold and item rewards?

## The user's answers (11 Nov 2026)

- Sync battles are **optional** in the chronological cut; the standard cut runs without them (the editable order is
  `Work/incoming/chrono_2026-11-11/chrono_cut_template.xlsx`).
- Switching: per round and/or at trigger points set per sync battle (battle 2: Medion's pre-battle dialogue and first
  turn start when Edmund's reinforcements appear). Never per unit's turn.
- Each scenario's battle plays out in full, on its own map, as in the original scenario. So a sync battle alternates
  between two battles (two maps), unlike S3's penultimate battle (one map, three forces): switching between maps
  mid-battle, with each battle's state kept, is the new engine work this needs.
- Forces must be able to arrive mid-battle by script. Deployment is standard, as in S3's pre-final battle.
- Battle 3 ("BX") is the user's name for the three-part final battle; its conventions are the template for sync battles.
- Gold and items go to the force that won them.
- Measured 11 Nov: the paired battles take place at the same locations but on different maps. Railway Switching
  Point: S1 `_SM011C` 253 KB, S2 `_2M001B` 133 KB. Suspension Bridge: S1 `_SM0144` 301 KB, S2 `_2M0158` 179 KB.
  Options in the reply to the user: switch battlefields through the mid-battle save and resume path, a merged
  map, or one scenario's map with both forces.

## The user's plan of 16 Nov 2026 (sync battles 1 and 2)

- **Battle 3** (the final battle): default order, Synbios > Medion > Julian (the user, 16 Nov 2026).
- **Battle 1, the switching point**: Medion's pre-battle scene cut after Syntesis's "We can barely hear them..."; S1's
  pre-battle scene from its start; Synbios's battle to its victory; Medion's battle from its start to its victory;
  S1's post-battle scene. The two battles run one after the other: nothing is held.
- **Battle 2, the waterfall**: Synbios's battle cut after Dantares's "flanked"; Medion's pre-battle scene and battle
  until his force reaches the end of the map; Synbios's battle again until the bridge scene's "One problem down";
  Medion's from "Damned Empire" to his victory; Synbios's to his victory, the waterfall scene, Uryudo's scene, a new
  chapter end in place of both originals.
- The plan as a script, with the questions it raises: `Work/script/screenplay/transitions_switching_point_waterfall.xlsx`
  (`tools/text/screenplay_plan.py`; the vocabulary: `SCREENPLAY.md` "Authoring (proposal)").

## Split battles (16 Nov 2026, the user's suggestion; code and data)

A cut ends the battle and keeps its end state; the continuation is a new scene row with the same files and battle id,
whose set-up restores that state. The engine's resume path does the rest: a battle entered with flag 0x109 set skips
slots 18, 4 and 5 and the deployment, keeps the turn order and rebuilds the map through slot 0 (`x007_map_return`;
ENGINE_NOTES "The battle module, X007"). S2's battle 10 already leaves itself this way for scene 102 and comes back
(X1BTL210 slots 6 and 8: flag 0x10B, next scene 102.1, result 61; scene 102: flag 0x109, scene 16 entry 0); what is new
is another battle using the same memory in between.

**A battle's end state** (what a continuation restores):

| Part | Where | Size |
|---|---|---|
| the enemies: cells, HP, MP, statuses, deaths (HP 0), AI words, the reinforcements' arrival state (countdown +0, returns +0x47, on the field +0x98: X012 keeps these in the record, `x012_field`) | monster records 0x060312A0, 176 bytes each | the battle's monsters x 176: S1 battle 15 30 (5,280), S2 battle 10 27 (4,752); 60 at most (10,560) |
| the held force's units: cell, facing, HP, MP, statuses, battle group and on-field bytes (the other battle's deployment clears +0x98/+0x99 and the AI word of every character) | character records | about 31 bytes x the deployed (12: 372) |
| the battle's game-state fields: leader +0x100, fronts +0x101-+0x103, battle id and map +0x18/+0x1A, turn index +0x2A, the turn list +0x2C-+0xFF, round +0x11F, camera +0x114/+0x116 (not gold or play time) | game state 0x06030C50 | about 230 |
| scene-local flags 0x200-0x2FF (region triggers 0x200-0x26F, S1's bridge flags 0x280-0x282; X002 clears them on every scene entry unless flag 0x109) and the battle's system flags (0x10B, 0x114, 0x22A, 0x22D) | event flags | 32 |
| the joining list | 0x060C8000 | 60 |
| the battle file's own variables (per file, from its C: X1BTL210 keeps a round number at 0x060610EC, which a fresh read of the file resets) | the scene file | a few bytes each |

About 6 KB for each of these two battles (11.3 KB at most). Story flags 0x400-0xFFF need nothing: the bank switch saves
and restores them per bank (SCENARIO_BANKS §7.2).

**Where it waits.** The waterfall holds one battle at a time (Synbios's while Medion's runs, then Medion's while
Synbios's runs). With the 4 MB cartridge: its RAM. Without it there is no guaranteed room (SAVES_AND_CAPACITY §6: about
19 KB at 0x0020B400 with the translation's text, none with the original text), so either split battles need the
cartridge or the held state goes into the save at the cut. **In the save** only if the player can save while a battle
is held (the battle map's Save during the other battle): S3's own layout (24,344 bytes, 60 monster records; S1's and S2's
saves hold 34, monsters 0x80-0xA1) plus 6 KB is about 30.3 KB, over one internal-memory file (29,548); the compact layout
(SAVE_FORMAT: 21,490 worst with 61 characters) plus 6 KB fits; or no saving between the halves.

**New scene rows** (8-bit scene numbers per bank: S1 173 rows, S2 206; about 82 and 49 free). The switching point: none.
The waterfall: S1 +2 (battle 15, parts 2 and 3), S2 +1 (battle 10, part 2), +1 if Medion's part C starts mid-scene at
"Damned Empire" (a scene row whose set-up is the state at that line). If the cut originals must stay unchanged in the
same bank (standalone S1/S2 played from the same disc), each cut scene needs a row too, or a chrono flag tested in its
code: S1 +2-3 (battle 15 part 1, scene 97 before its chapter end, scene 71 if cut at Benetram's line), S2 +3-4 (scene 83
cut, scene 102 with the new chapter end, battle 10 part 1, scene 83 entry 2 trimmed).

**What the build lacks today.** `banks_build.py banks` writes the port's rows only (`j['banks'][...]['rows']` from
`scenes.json`), with an empty transitions block (`n_transitions` 0): there is no input for added rows. A new row also
needs its scene file: the original's C with the cut or the restore set-up added, built by `scenes.py --disc` under a
new file name, given a file id in the image's directory and the file map. And the keep / restore code itself (at a
`keep state` cut, and before the continuation's battle starts with flag 0x109), which is engine work in the decomp's C.

**Battle ids.** One shared numbering 0x00-0x7F (won flag 0x380 + (id & 127), round count game state +0x120 + (id & 127)):
S1 0x01-0x21 and 0x79-0x7B, the PD 0x23-0x28 and 0x7C-0x7F, S2 0x29-0x4F, S3 0x51-0x77; free 0x22, 0x50, 0x78. A split
battle's parts reuse their battle's id (one won flag, one round count), so the waterfall needs none. Brand-new battles
(the final battle's two BX, the Gaidens) need more than three: (a) per-bank battle flags, as SF3X's build 78 did for its
mixed banks (the bank keeps its own 0x380-0x3FF and rounds table; a switch puts the shared ones aside, 16 + 128 bytes
per bank, MONSTER_BANKS.md "Own battles"), so a new bank's battles take any id; or (b) ids 0x80-0xFF with a second won-flag
range and 128 more round bytes in the save, X007's two writes and their readers changed in the C.

## The user's answers on the switching point and the waterfall (18 Nov 2026, verbatim)

From the open-questions sheet (round 15; also Work/incoming/open_questions_2026-11-14/answers_15.md). To apply in tools/text/screenplay_plan.py:

- **Switching point: Medion's pre-battle scene after Syntesis's line** (row 3): Drop the last 3 lines but make a note as this is an actual cut.
- **Switching point: The two battles one after the other** (row 4): Synbios battle is fought to the end, yes.
- **Switching point: After Synbios's post-battle scene** (row 5): C, the entire post-battle scene until boarding the train in S1 plays out, and then on the normal fadeout, we go to Medion for his post battle scene omitting the duplicated dialogue.
- **Waterfall: Synbios's ambush after "flanked"** (row 6): Option A - this can be dropped as it's played from Medion's perspective.
- **Waterfall: Medion's first interlude (S2 part B)** (row 7): a, part B plays in full since Medion is remote and not actually talking to Synbios, so the overlap is ok. I just realised I forgot to mention what happens with the mid-battle scene (region 2?) which starts "-fuming- What a persistent lot… Our army is being pushed back!" - it should end after Grantack says "The Edmund army appears to be folding under our offensive!" and fadeout back to the Medion battle instead of playing the rest of the scene revealing Edmund revealing himself, which will play from S1 perspective.
- **Waterfall: "Damned Empire... Set us up..." is not a scene's first dialogue** (row 8): Finish the S2 scene and fadeout after "We're facing annihilation. General, please, we need reinforcements…!", cut the rest of that scene as it will be viewed from S1 perspective, up until just before "Damned Empire". Cut then, and 

Applied in tools/text/screenplay_plan.py on 18 Nov 2026 (flow: Work/script/screenplay/transitions_flow_2026-11-18.md). Open: the row-8 answer stops at "Cut then, and"; Medion's arrival (S2 0x8FC-0x90C) now plays nowhere; the "region 2?" scene is part B (region 3 in the code).

## The user's answers of 19 Nov 2026 (verbatim)

To the questions of the 18 Nov plan (flow: Work/script/screenplay/transitions_flow_2026-11-19.md). Applied in tools/text/screenplay_plan.py.

- **"Damned Empire" (6):** "I meant to say, cut from that s1 perspective once the S1 perspective dialogue scene goes back into battle, then cut to S2 and the unit saying "Damned Empire" etc"
- **A battle won before its switch point (7):** "7 - a"
- **Medion's meeting at the bridge (S2 scene 103, 8):** "Zero moving to Synbios' force will be part of a Zero/Eldar character patch and not part of the synchronology."
- **The new chapter end (9):** "I think for now, just play S1 chapter end and then S2 chapter end text afterwards, then offer a save option for Medion who then continues to Stump. All Chapter Ends flags should retain their original function."
- **Who goes on after it (10):** "Once the Synbios post-battle scene plays out in full, it would go to the rest of Medion's pre-Stump scene after his force leaves the bridge, starting with Uryudo "Once the Synbios army crosses that suspension bridge, the captial Aspia is not much farther is it?", the continuing into Stump>B11>B12."
- **What a dropped row's state does (11):** "11 - a, yes, it only drops dialogue and staging, not anything else."
- **Saving while a battle waits (12):** "I think we might have to concede and do a separate cut for the waterfall, but is there any way we could strip some save requirements from this specific battle? For example, we know how many enemies there are and what save data is unused within the battle."
- **Masqurin (13):** "These are border guards...stationed at the switching point" sounds right; "Go with that for now."
- **Medion's post-battle scene after S1's train scene (3):** "1 - skip these" (Medion's "..." beats and the differently worded lines before 0x93B); "2 - go without it, but you won't be able to tell whose line the stage direction relates to so this may need to be approached case by case with me"; "3 - keep here for now" (S2's chapter 1 end).

Applied 19 Nov: the split battles stay as planned; a compact continuation record for each waiting battle (the monster records of a known battle, only the used character, game-state and flag fields) is marked "compact continuation (to build)" and fits in the save; no engine code changed. A skipped line's staging rows (the rows leading into it, bar flags, music, sound, pauses and scene changes) are skipped with it and marked "review: stage direction tied to a skipped line". Open: the order of the two chapter ends and the number of save screens; Medion's arrival (S2 0x8FC-0x909) plays nowhere; "region 2" is region 3 in the code; saving while a battle waits.

## The user's answers of 20 Nov 2026

Logged in `docs/DECISIONS.md` ("Synchronology"), the one decision log from 20 Nov 2026: saving while a battle waits
(optional where it doesn't fit; split battles a general mechanic), Medion's arrival from his side (lines to confirm),
part B confirmed, stage directions that write a flag or saved variable stay, the chapter-end order with one heal for
both forces and one save as Medion.

## The continuation record (22 Nov 2026; built, measured and tested)

The user, 20 Nov 2026: the split-battle mechanic is general ("one I'd like to use elsewhere"), so the record is a
mechanism of X007's battle, not the waterfall's alone. Built behind `OPT_SPLIT_BATTLE` (`options.h`, in no preset; off, X007
is the base build's code: the preprocessed C differs only by one unused typedef). Files: `decomp/include/split.h`,
`decomp/s3/splitbtl.c` (`split_capture`, `split_apply`), two hooks in `x007_battle`, `emu/split_battle_test.py`.

**How it runs.** A scene's cut (the `keep state` row) arms the record (`SPLIT_REC[0] = SPLIT_ARMED`) and ends the battle
with result 61. At `done:` X007 sees result 61 and the armed byte and calls `split_capture` (before `x002_export65`
clears the battle). The continuation is a scene row for the same battle file with no flag 0x109 set: X007 does the fresh
set-up (slot 18, deployment, X012 export 8: the monsters from the file's placement with the difficulty boosts, the sheets,
the map), then finds a record (byte 0 = `SPLIT_VERSION`), calls `split_apply` and sets flag 0x109, so slots 5 and 6 are
skipped and the loop resumes as the engine's own resume does (S2 battle 10's cut and return, `x007_map_return` rebuilding
the map objects from the records' cells). The record is cleared when applied.

**What it keeps** (everything else comes from the set-up, or persists in tables the other battle does not touch):

| Part | What | Bytes |
|---|---|---|
| header | version, variable count, size | 4 |
| game state | round +0x11F, leader and fronts +0x100-+0x103, camera +0x114-+0x117, turn index +0x2B | 10 |
| turn order | the list's length and its ids (a byte each; +0x2C on, 60 = the round's end) | 1 + n |
| flags | a bitmap of the bytes 0x40-0x5F (flags 0x200-0x2FF, the scene-local ones) and the set ones; one byte for the system flags 0x10B and 0x114 | 5 + set |
| joining list | 0x060C8000: its length and its s16 entries | 1 + 2 n |
| file variables | the bytes of a table the caller gives (X1BTL210's round number 0x060610EC) | their size |
| characters, monsters | a 60-bit map of the units present (a character: +0x98 or +0x99 set; a monster: maximum HP), then per unit a 6-byte bitmap over 41 record bytes and the non-zero ones; a 42nd bit adds the 16 current-stat bytes +0x85-+0x94 when a status is on | 8 + units x (6 + about 11) |

The 41 bytes: +0x01 (the monster's state), +0x45, +0x47, the AI word +0x74-+0x77, cell +0x7C-+0x7E, facing +0x80-+0x81, HP and
MP +0x82-+0x84, +0x96-+0x9A (AI-controlled, side, group, on the field, barrier), the statuses and counters +0x9B-+0xAF.
Absent means zero, so a byte at zero costs a bit. Chosen from what changed over the real battles (measured by playing
S3 battle 1, S2 battle 10 and S1 battle 15 from their set-up for 4,000-6,000 frames and comparing the tables): a monster's
+0x01, +0x74/+0x76/+0x77 (the AI word; +0x76 bit 7 flips when it engages), +0x7C, +0x7E, +0x80, +0x81, +0x82-+0x83, +0x99,
+0xAF; a character's +0x74, +0x77, +0x7C-+0x7E, +0x80-+0x81, +0x83-+0x84, +0x96, +0x98-+0x99, +0xAF, and, in the tables
that persist, EXP +0x95, weapon-skill points +0x65 and +0x6D, level-up stats (+0x11-+0x16, +0x85-+0x87); the game state's
+0x2B, the turn list, +0x116, +0x11F (gold +0x0C moves too, and is not kept: it belongs to the force's store); event-flag
bytes 0x22 (0x114 and neighbours), 0x45, 0x48, 0x49, 0x50. Not kept: the random seed (1ST 0x060FFF3C advances with time and
nothing reads its value), the map objects, the sprite, camera-rig and sound state (rebuilt by the resume), the per-bank flags
and rounds (the layer's).

**Measured sizes** (22 Nov 2026, a state in the middle of each battle, real play by the emulator's auto input; the sizes
come from the C run in sh2emu on the state, and an independent reader in the test parses the record to the byte):

| Battle (state) | Units | Record | The same units kept verbatim | Of which |
|---|---|---|---|---|
| S3 battle 1 (round 2, 3,500 frames after set-up) | 6 monsters, 5 characters | 273 bytes (230-236 at earlier points) | 1,936 | characters 80, monsters 103, turn order 13, joining list 41 (20 stale entries) |
| S3 battle 2 (Beetle state of the user's play, round 7) | 12 monsters, 2 characters | 286 | 2,464 | |
| S2 battle 10 (round 2, 3,500 frames after set-up) | 27 monsters, 2 characters | 556 | 5,104 | monsters 456, characters 36, turn order 24, the variable 1 |
| S1 battle 15 (round 2, 4,000 frames after set-up) | 30 monsters, 2 characters | 621 (692 a little earlier) | 5,632 | monsters 511, characters 37, turn order 34 |
| *synthetic:* S1 battle 15, every unit with every status | 30 + 2 | **1,581** | | the largest the record can take |
| *synthetic:* S2 battle 10, the same | 27 + 2 | 1,425 | | |

So a unit costs 16-18 bytes, 11% of its verbatim 176; the fixed part is about 60. **The worst case** is every present unit
carrying all 14 battle statuses at once (63 bytes a unit: 1,581 bytes for the larger waterfall battle), which no play reaches;
the block is sized 1,600 (`SPLIT_REC_MAX`) and the capture refuses when fewer than 63 bytes remain for a unit. A battle of
60 monsters and 12 characters would take about 1,300 typically, and does not fit the worst case (a build with such a battle
sizes the block up: 63 x units + 80). The old estimate (1,660-1,900 for S1 battle 15) was about three times too high.

**Tests** (`emu/split_battle_test.py NAME CUE S0.state SA.state`; S0 the battle just after its set-up, SA part-way; the
record code is compiled with the build's flags and run in sh2emu on the state; `--counter-rng`'s generator in the core runs):
1. *In-place cut and return.* The battle's memory is put back to the fresh set-up's (the whole monster table, every present
   character's battle bytes, the turn order, round, fronts, camera, scene-local and system flags, joining list and the file
   variable, all from S0), then `split_apply` runs. Every byte of the monster and character tables, the game state's
   recorded fields, the flags and the joining list must equal SA's. S3 battle 1: 23 monster, 16 character, 10 game-state, 1
   flag and 21 joining-list bytes differed after the cut and 0 after the return; S2 battle 10: 32, 5, 19, 2, 2 and the variable;
   S1 battle 15: 40, 8, 7, 3, 0. **All three: PASS.**
2. *The battle goes on.* From SA, 450 (S3 battle 1) and 900 (S2 battle 10, S1 battle 15) frames, both forces AI-led as
   `lockstep.auto_buttons` plays, SGL's random a counter generator: the logic memory (unit tables, game state, flags; the
   hash of every frame) of the original continuing and of the restored memory written into the same state are **equal in
   every frame** (18, 59 and 28 distinct logic states). The control, the same memory left at the set-up's values and no
   record applied, differs from frame 0 (the test sees what the record repairs).
3. *The test is sensitive.* A record with one bit flipped (bytes 60, 150, 230 of S3 battle 1's) fails the return (1, 117 and
   1 bytes differ).

**What is not proven.** (a) The X007 hooks compile with the switch on (`gcc -fsyntax-only` over all of x007.c) but were
never run: the emulator tests call `split_capture` and `split_apply` directly. A run of the hooks needs a build with the
code placed (below) and a scene row that arms and a second that continues. (b) The "other battle" is modelled by S0's memory,
not a real other battle's deployment and play; the restore is in place, so the map objects, sprites and camera were not
rebuilt: that is the engine's resume path, proven only for S2 battle 10's own cut and return, not with this record. (c) The
characters' kept fields (EXP, level-ups, items) are assumed to persist in the table while the other battle runs, true if the
other battle's units are other characters (the waterfall). (d) S3 battle 1 also changes flags 0x130-0x13F (their own,
not scene-local); the record has no place for them except the variable table: `SplitVar` names any address, so the flag bytes
0x06030FC6-0x06030FC7 go in a battle's table. The table is the scene's to give (`SPLIT_VARS` is empty in the hook). (e) Not
tested on a battle with reinforcements walking in, or a mid-battle front change (+0x101 is kept; the camera is not
rebuilt). (f) S3 battle 2's size is from a state with no set-up state of its own (the test restored the state onto itself:
size only).

**Where the code goes** (not decided: the layer has 80 of 15,600 bytes left, and the instruction was to say, not force it).
`split_capture` + `split_apply` + their tables are **1,436 bytes** with the build's flags (1,368 code, 68 data; `-Os`).
Places, in the order I would take them: (1) the cartridge's overflow area beside X007's (0x026FA000-0x026FC000, 8 KB,
hybrid.py `OVL_AREAS`), linked as a block and called by absolute address (`SPLIT_CAPTURE_ADDR`, `SPLIT_APPLY_ADDR`: the macros
in `split.h`): free in the builds that have the cartridge, which the waterfall needs anyway while the record waits in its
RAM; (2) a second small file loaded with the cut's scene (X1 scene code, 1.4 KB), so builds without the mechanism pay
nothing; (3) shrinking: the two functions walk the same layout, one walker with a mode flag would be about two thirds of the
size *(estimate, not built)*, which would still not fit the layer's 80 bytes. The record's own place: the campaign block
(`SAVE_FORMAT.md` §11.1 block 2: 1,604 bytes) or the cartridge RAM (`SPLIT_REC_ADDR`).

## Phase 1: the chronological order at scene and battle ends (23 Nov 2026; built)

The user, 23 Nov 2026 (`DECISIONS.md`, "Synchronology"): build (1) the chronological order switching only at scene and
battle ends, each switch like a Continue of that scenario, whole scenes and battles, duplicates played twice, the
waterfall's two battles each fought whole; then (2) the line cuts from the workbook and (3) the split battles; with a
scripted chronological run checking every switch ("Sounds good, go for it"). Phase 1 is built; phases 2 and 3 are not.

### The switch table (`tools/sync/switch_table.py`, `data/sync/phase1_switches.json`)

Generated from `Work/script/screenplay/chrono_screenplay.xlsx`: the chrono cut's steps and its 39 hand-overs, each
scenario's scenes with their scene changes, exits and lines. The readable listing for the user, switch by switch with
the workbook's evidence and the phase-2/3 marks: `Work/script/screenplay/sync_phase1_order.md`.
- **A hand-over becomes the scene end nearest it**, a move in the outgoing scenario's scene table: a line's hand-over the
  end of the scene or battle the line is spoken in (Benetram's "Let us all board this train": S1 scene 71 -> 110); a
  place's the exit that leaves or enters it (Medion leaves Saraband Docks: S2 47 -> 48). Every move is checked against the
  workbook (a scene change or exit of that scene to that target; the line's message in that scene's rows); one the
  workbook cannot show (S2 48 -> 49.16, a computed scene change) is marked. The resume points follow from the order.
- **53 switches** since 13 Dec 2026: the owner's revised table (`Work/runs/sync_flow_2026-12-13_rev3.tsv`, its
  answers SY1-SY9 on `Work/incoming/lead_questions_2026-12-12`; `Work/runs/agents/2026-12-13_flow2.md`) replaces the
  chrono sheet up to "Grantack: Well, there is little time" (the waterfall's switches 24-30, the retry 53 with its arming
  bit 54 and the stores' merge, done bit 55, as before). In the first half: the B3 split dropped (SY1 A: S2's generals'
  conversation plays its rest whole, from Mageron's "I am concerned about Franz", when S1 leaves the Docking Pier, switch
  8; B3 whole after it); new switches S1 53 -> 52 (leaving the Republic's command building, SY5 A), S1 58 -> 255 (after
  Obright joins on Balsamo's roof: X1BALSA cell 15 fades out, S1 comes back at the street door 58.2, `SYNC_CUT_S1_OBRIGHT`,
  SY4) and S2 8 -> 62 (S2 B2's after-battle scene, 0x924); "Synbios leaves Railhead" and "Medion exits mountain pass" gone:
  S1 plays B4 to B7 in one stretch (SY8 A: no switch at Dwarf Valley), S2 Dusty after S1 leaves the B7 map (SY2). The
  table's Time and Force Limit columns are data in the JSON and the listing; the battles deploy by their own tables (SY9 A).
  The B3 split's C (X1BTL103 slot 8, X1S2SRM1's second cut) stays, never armed (`sync_cuts.h` 255).
- **55 switches** from 30 Nov to 13 Dec 2026 (S1's battle B3 in two, below: two more); **47 switches** since phase 2 (26 Nov 2026: the generals' conversation is three switches, "Phase 2" below; S1 20, S2
  21, S3 6). Before it: **45 switches** (25 Nov 2026, with the opening replan below; 43 before): S1 19, S2 20, S3 6. The opening's 9 come from
  the replan's 11 hand-overs (three in the generals' conversation are one switch); the chrono's other 32 hand-overs give
  30 (the waterfall's three are one switch); the switching point adds four from the 22 Nov plan (S1 battle B7 won -> S2's
  pre-battle scene 83 -> S1's scene 70 -> battle B8 won -> S2 battle B5 -> won -> S1's scene 71); the two endings add two
  (S1's after its ending, 122 -> 4; S2's after its epilogue, 194 -> 4). The cut starts with S2's intro; S1's first entry
  is switch 1 (its new game, 38.1), S3's switch 29 (its new game, 43.4). After switch 45, S3 plays to its end.
  `--chrono-opening` writes the table of 23-25 Nov (43 switches, byte for byte).
- **The opening replan** (the user, 25 Nov 2026, playtest of `test_builds/2026-11-25b`; verbatim in
  `Work/incoming/playtest_2026-11-25/opening_replan.tsv`, read by the tool in place of the chrono sheet's steps and
  hand-overs up to "Medion enters Dusty"). Its switches as phase 1 makes them (row by row with the evidence:
  `Work/runs/agents/2026-11-25_syncopen.md`):
  1. S2 47 -> 48.14 (Medion leaves the docks; S1's new game, 38.1, S1's own chapter-1 card);
  2. S1 43 -> 6.1 (phase 2; **28 Nov 2026, the user's round 55**, replacing the replan's cut inside the meeting and round
     36's "c"): Synbios's side leaves at the start of the meeting's cutscene (X1SARA3 cell 2, `f_0605E17C`, flag 0x432 set,
     before the guards' first line; his walk into West Saraband is the last of it shown) through exit 1 into battle B1; S2
     (X1SAR_W's first visit, `f_0605E180`) then plays the **whole** meeting from Medion's side, Synbios's party in it
     ("The Imperial district meeting from Medion's side" below). No scene change or fade inside the conversation;
     before round 55 the replan's switch was after Medion's 0x85B "I think we have much in common" and Synbios's reply;
  3. S2 49 -> 50.16: Campbell's 0x8FD "Please enter, Prince Medion" at the Imperial HQ's door (cell 12, flag 0x802), a
     fade, then X1SAR_W's exit 16 (scene 49's warp section: 50.16; the workbook shows it as computed);
  4. S1 51 -> 52.3: Synbios leaves the central district for the Republic district after battle B1;
  5. S2 50 -> 56.1: Syntesis and Uryudo's scene (flag 0x803) ends with Uryudo's 0x91E and a fade into the Imperial HQ;
  6. S1 54 -> 8.1: leaving the Docking Pier for battle B3 (the replan names no destination: the next step's, S2);
  7. (phase 1; phase 2 below makes it three switches, 7-9) S2 56 -> 49.12: the generals' conversation in the Imperial HQ (flag 0x801) plays whole, then Medion leaves
     the building; the replan cuts it at the fade after Arrawnt's 0x906 to S1's battle B3, back after B3 is won (S1 8 ->
     73.1: "both bosses are killed", the battle's leaders) from Mageron's 0x907, then switches when Medion leaves (56 ->
     49.12): phase 1 folds the three into one (the 23 Nov table had this switch at Medion's own HQ, 51 -> 49.13);
  8. S1 58 -> 9.1 and 9. S2 9 -> 77.1 as before.
  The Join Lvl column's numbers are in the listing as [Join Lvl n]; nothing uses them yet (a question to the user).
- **Phase 1's simplifications, marked for the later phases**: the waterfall is one switch (S1 battle B15 whole, its
  victory's scene 97 with S1's chapter end, then S2's scene 102 and battle B10 whole with its own cut and return; phase 3:
  the six switches of the plan, phase 2: the cuts of 97 and 102, scene 103 dropped, one heal and one save); S2's scene
  83 plays whole (phase 2: cut after Syntesis's line). Duplicated scenes played from both sides in phase 1 (the opening's
  meeting in the Imperial district: S1's version, then S2's); since round 55 (28 Nov 2026) that meeting plays once, from
  Medion's side (the options and the joint-dialogue merge for P9 are in `Work/runs/agents/2026-11-25_syncopen.md`).
- **The shared story flags** (35, every bank file's list): the flags of 0x400-0xFFF one scenario writes and a later one
  reads, from the workbook's flag rows and `CAMPAIGN.md`'s list, less those two scenarios write (0x46F).
- **Room for phases 2 and 3.** A switch is a `BankTransition` (16 bytes: from, to, the target, its order; since 22 Dec 2026 a
  `BankSyncTransition` of 12, the same fields less the unused flag condition: SCENARIO_BANKS.md 18.2); the line cuts and
  the split battles are data of their own (a scene's cut list; the continuation record above), the transition's bank
  byte keeps bits 0x04-0x20 free, and the table's `phase2` / `phase3` marks name the switches they refine.

### The mechanism

The scenario layer's cut transitions (`SCENARIO_BANKS.md` 7, 18), with `BANK_SYNC`: the switches chained in the table's
order, a bank's first entry with its new game's start keeping the campaign, the Campaign select's Synchronology entry
starting the cut (S3's Gabriel's room, then X002's new game to 0x1F4, S3's bank file's portal). A switch saves the
leaving bank's story flags,
game-state bytes and resume point and its force's gold and storage into the campaign block, and enters the other bank
at its resume point as a Continue of it would: its file, directory and swapped modules, its flags, its force (the
controlled force +0x102) with its own gold and storage. 292 bytes (the all-in-one's relaxed layer on main of 24 Nov:
15,272 -> 15,564 of 15,600, 36 left); X039 not used.

### Tests

- sh2emu: `emu/sync_switch_test.py` (SYNTHETIC banks and X033): the whole table in order, 322 checks PASS on main of
  24 Nov (`SCENARIO_BANKS.md` 18.3).
- The image: `emu/sync_run.py IMAGE OUT --layer-map BANKS_MAP --states` (Beetle; AI-led like `story_run.py`: B taps,
  forced wins, the guide's forced moves toward the next switch when the game stands; at every done bit it checks the
  order, bank, scene and entry, the resume point, force / leader / scenario bytes, both forces' gold and stores, the
  story-flag slots, the shared flags and the members). Runs of 24 Nov 2026, every check ok at each switch reached:
  - **img_a** (all-in-one before the rebase, the layer's slot fix as a SYNTHETIC `--hotfix` plus `--ghost-slots`):
    switches 1-42 in play (26 by the game, the rest by the guide's moves, the waterfall's 20, S3's first entry 27, the
    "any" switch 38 and S1's ending 42 among them); switch 43 only with `--move-now` (SYNTHETIC: S2's epilogue cannot
    end, below), S3 then playing on (71 -> 72 -> 75).
  - **img_b** (the same, built with the slot fix, no SYNTHETIC help): switches 1-42 in play (S1's ending 42 by the
    game), then S2's epilogue (below).
  - **img_c** (the fresh all-in-one on main with phase 1, `sync-phase1-rb`): the Campaign select's Synchronology entry
    (choice 0x30, S3's room, then the cut's new game at S2 46.1), switches 1-14 in play (the switching point 9-14
    whole). The run stopped twice on the harness, not the game: its fault check took a BIOS call for a crash (fixed),
    and in S2's battle B5 (switch 13) the guide's move was not taken for 150,000 frames on one run and on the first
    try on the next (forced wins from 2,000 frames instead of 3,000); not run past 14.
- **Switch 43 was not reached in play: S2's epilogue (194) stopped in 1ST's ADDRESS ERROR report** (X005 drew actor 7,
  Julian, with no sprite instance), with or without the Synchronology: a port fault, fixed in `tools/port/charmap.py`
  (`OPEN_ISSUES.md` O60, `ENGINE_NOTES.md`). With the fixed port's bytes in img_b's X1HNEND (SYNTHETIC: the image's
  sprite list patched, {0x1F, 1} -> {7, 1}, as the fixed port writes it) and run_b3's state after switch 42, the run
  played S2's last chapter by the game and **switch 43 passed, all checks ok** (frame 138,962 from the state: 194 at
  133,278, 4.9 at 138,896, then S3's 71.4; Work/tmp/o60/sync_hf).

### Choices the plan doesn't settle (for the user; phase 1 runs as recommended until answered)

1. **Where the Synchronology starts**: the chrono sheet's first step, S2's intro and battle B1 at the docks, then S1's
   opening. *Recommended:* as the sheet has it.
2. **Gold and storage**: each force its own store, as the layer's cut binds them (the user, 11 Nov: per force, merging as
   a scene event), merged at S3's Remotest (the user, round 87, SY4: "the same merge point as with the original games ...
   after defeating Medion and before gaining control in Remotest", 4 Dec). *Built* (sy34): the layer's move 30 -> 150 in S3's bank
   (X1BTL327 Remotest Gate, its exit 1, to X1LEMON, entry 5 or 6 as the game picks) is a detour that keeps its scene and entry and
   merges the stores once (`BANK_STORE_MERGE_ALL`, `BANK_TR_KEEP`; table key `merges`, done bit 56, armed after the last switch):
   force 3's (Julian's, the live one) first, then force 1's, then force 2's, gold to 999,999 and each item to X002's 9 (99 for a
   flagged row); what does not fit stays in the joined force's own store, which no later scene reads (no split is built).
   The original S3 has no merge code at all (one gold value and one storage from its new game; its carry-over replaces them
   with the older save's): the point is the owner's reading of the story, see `ENGINE_NOTES.md` "Where S3's forces first share
   a purse".
3. **Start records of characters several scenarios have**: a first entry gives start rows only to characters in no
   force, so S1's characters 0-19 get S1's rows at S1's first entry (S2's new game had given them S2's), Medion keeps
   S2's; at S3's first entry S3's rows go to every character in no force (one in Synbios's or Medion's force then keeps
   that record), and a character in no force whose row the entering scenario has not keeps its own scenario's start
   record. *Recommended:* keep (the carry-over is unity, round 21).
4. **S3's first entry joins 7, 31, 32, 40 and 42 to Julian's force** (S3's new game's members): one of them in
   Synbios's or Medion's force at that point (switch 27) moves to Julian's. *Recommended:* as S3's start; confirm.
5. **Story flags per scenario or one set**: phase 1 keeps each scenario's 0x400-0xFFF apart (a slot per bank) and shares
   the 35 outcome flags; the scenarios write disjoint ranges (S1 0x400-0x6FF, S2 0x800-0x9FF, S3 0xC00-0xCFF and
   0xF00-0xFFF; three ids written by two: 0x406, 0x46F, 0x82F), so one set would also nearly work and would show every
   outcome. *Recommended:* per scenario with the shared list (no collision; the outcomes the originals pass on shared).
6. **Palsis's "more traps" (switch 29)**: his line is spoken after battle 28 (S1's B23), the chrono puts B23 after the
   hand-over; phase 1 switches before B23. *Recommended:* after B23 (28 -> 83), following the line. **The user, round 42
   (27 Nov 2026, BP10):** "S1 B22 transition should be updated to be when Synbios leaves Lookover Tower for Lookover Wall
   (my mistake, I selected the wrong trigger for changing perspective there), and the S1 B23 transition would start from
   Synbios entering the great wall with Masquirin's line describing the famous Great Wall." That is the switch as built
   (now switch 33: S1 134's exit 3 -> 28.1; S1 back at 28.1, whose pre-battle cutscene opens with Masqurin's 0x850): kept,
   "Phase 2" below.
7. **"Medion leaves Seagate" (switch 25)**: phase 1 switches when the Seagate sails (134 -> 136), before battle B19 on
   the ship, as the chrono's step order has it. **"Synbios found the Statue Gem" (switch 36)**: the workbook does not show
   where the gem is found; phase 1 switches when it opens the Catacombs (121 -> 150). *Recommended:* as built.
8. **The endings**: S1's and S2's ending scenes play no film (the decision of 20 Nov: only S3's in the Synchronology;
   built 4 Dec, s2end: S1's clip table is cut unless film-ending-s1 is on, S2's always, `banks_build.end_table_cut_s2`:
   S2's EDCPK.DAT is on no build and its file id 0x78 was a battle chip file on the all-in-one), and the switch skips their after-ending room (X1DREAM's COMPLETE save, "Will you continue?").
   *Recommended:* the films cut with phase 2's cuts.
9. **Saving**: the Synchronology's file (SF3DEFS_nn with the campaign block, `SAVE_FORMAT.md` 11) is not built, so a save
   made in the cut reloads as one scenario (its version word, S2's). *Recommended:* the save stage next. The user, round 31 (24 Nov):
   "Yes ... call it SF3SYNC if that's not already used". **Built 25 Nov 2026** (playtest P14 / P15: a save as Synbios in
   Saraband listed "Scen. 2" and loaded into S2's Trials' end): SF3SYNC_nn with the active scenario's word and the layer's
   campaign block, restored on Continue (`SAVE_FORMAT.md` 11.1.4, `emu/sync_save_play.py`).

## Phase 2: line cuts (26 Nov 2026; built for the opening)

A **line cut** is a switch after a given line of one scene, with the other scenario's scene entered in the middle. The
user's decisions (round 36): the Imperial district meeting's perspective "c would be ideal, but A is fine" (c: Synbios's
side up to Medion's "...I think we have much in common...", Medion's side from Synbios's reply, then Medion leaving;
**replaced 28 Nov 2026, round 55**: "The transition to Medion after Synbios encounters the guards in the Imperial district
is akward, it fades out mid conversation. Would it not be better to basically paste the actions/text of the Synbios S1
script into Medion's so that transition isn't necessary?", built below);
"both bosses are killed": "It should happen after the blackout following the death of the second boss."

### The mechanism (no layer code)

- **The switch is phase 1's.** The leaving scene's C, after its last line, makes the switch's own move (the scene and
  entry in the game state, mode 999 in the leader's region word 1, as the scenes' scripted changes do), and the layer's
  transition for that move fires as in phase 1. What the skipped tail of the scene would have saved, the cut writes
  itself (the user's rule of 20 Nov: flags and saved variables stay; staging, music and sound go).
- **Arming** (`banks.h` `bank_cut_out(k)`): only in the Synchronology's mode, with switch k - 1 fired and k not yet (k the
  cut's switch, its done index, from `decomp/include/sync_cuts.h`, which `tools/sync/switch_table.py` writes from the
  table; a cut no switch makes gets 255 and is never armed). It marks the other half due: the campaign block's `cut`
  byte (offset 58, a padding byte before: the block's layout and size are unchanged) = k + 1. The block is saved with
  the game (SF3SYNC), so a save made between the halves keeps the mark.
- **The other half** (`bank_cut_in(k)`: the mark is k + 1, cleared): the entering scene's cutscene runs from its own
  start with X022's skip flag (FADE[2], 0x06023AF8: the original's debug skip, which skips says and waits) holding the
  message it resumes at, unseen: the display off (`bank_ff_start`: SGL's TV mode image, 1ST 0x0600E6F2), or the scene's
  own fade-in left out where nothing else lights the screen (X1S2SRM1). While it runs so (BANK_SYNC builds only), moves
  end and turns are made at once (X005's move-to, turn-toward and face-each-other; X022's turn-to) and animation waits
  return, so the skipped part's places, facings, objects, flags and music come about as the scene's own code makes them;
  script and camera waits still take their frames. At that message X022's say ends the skip (the display on, the
  colours faded back if faded out); a scene can end it at its own point instead (the generals' blackout: the skip flag
  cleared); X022's cutscene end turns the display back on if a skip never met its message.
- **A set place** (target "scene"): a switch can enter the other bank at a given scene and entry instead of its resume
  point (BankTransition without BANK_TR_RESUME, which the layer already supported): the cut scene's other half.
- Cost (BANK_SYNC builds only; every other build compiles to the same bytes, `fitcheck --off --ident`): X022 +240 bytes,
  X005 +72, X1SARA3 +128, X1SAR_W +60, X1S2SRM1 +84 (its conversation function packs at 8,372 of its 8,392-byte slot,
  `f_0605EA00` at 236 of 240: in the sync build its eleven put-away actors are a loop); the layer 0 (its binary is the
  same). Two transitions more (S1's and S2's bank files +16 bytes each).

### The opening's cuts (switches 2 and 7-9 of 47)

| # | Switch | What happens |
|---|---|---|
| 2 | S1 43 -> 6.1, into S2 48.14 | `SYNC_CUT_S1_MEETING` (**round 55, 28 Nov 2026**: it was after Medion's 0x85B, S2 from Synbios's reply 0x945, until then): X1SARA3's cell-2 cutscene (`f_0605E17C`) leaves at its start, right after `x002_cutscene_begin`, before any line (C 0x96B, not shown): the cutscene ended, flag 0x432 (the meeting's only saved write), the move 43 -> 6.1 (exit 1's battle B1). S2 at 48.14: X1SAR_W's slot 5 (`f_06060B48`) sets region word 0 = 10, so `x008_field` skips the arrival fade and runs cell 10's event at once (`f_06060B24` -> `f_0605E180`): the **whole** meeting (`bank_cut_in` clears the mark; no unseen run), Campbell's 0x946, Grantack's 0x947, Medion leaving, mode 999 to 49.16 as before; "The Imperial district meeting from Medion's side" below |
| 7 | S2 56 -> 49.12, into S1 8.1 | `SYNC_CUT_S2_GENERALS`: X1S2SRM1's generals' conversation (`f_0605EAF0`, run from slot 5 `f_0605EA00`) at the blackout after Arrawnt's 0x906 (C 0x9A0; `s1st_fade_142A8` done): the move 56 -> 49.12 (the scene's exit 1, from its set-up: the conversation's end's own move); flags 0x801 / 0x875 left for its end (`f_0605EA00` tests the mark). S1 resumes at battle B3 |
| 8 | S1 8 -> 73.1, into S2 56.1 (set place) | battle B3 (Balsamo East Plains) won: X1BTL103's after-action hook (`f_0605F1D8`) drops every monster once the boss and unit 0x87 are both down; X007's turn loop then finds no counting monster (won), the battle's blackout, exit 1 to 73.1. S2 enters the HQ again: the conversation runs unseen to the blackout and plays from there: the ticking (0x279) and its 180 frames, the generals re-posed, Mageron's 0x907 (C 0x9A1) |
| 9 | S2 56 -> 49.12, into S1 73.1 | Medion leaves the HQ after Fiderit's 0x93B (flag 0x801): phase 1's switch |

**(30 Nov 2026) Between switches 7 and 8 the table now has two more** (battle B3 split at the first boss's fall, the second
half shown up to Crewart's walk-off: "S1's battle B3 in two" below); the rows 8 and 9 here are switches 10 and 11 of the 55.

The other 38 switches are the 25 Nov table's 8-45 unchanged (compared field by field). The ticking plays on S2's
return, as the time that passed while Synbios fought; the user's row "before screen darkens and ticking sound effect
plays" puts the cut at the darkening.

Real-play proof of the replay's final code (`5fd5db8b`, job s2p_run3, 200,000 frames): switches 1-11 of 47, every check ok;
the other halves show after **246 unseen frames** (S1_MEETING as built then, resuming at 0x9DF; run2: 1,102; no unseen run since round 55) and **92** (S2_GENERALS,
0x9A1; run2: 756). The bank switch's own load before each cut-in (about 430-500 frames black) is phase 1's.

### S1's battle B3 in two (30 Nov 2026; the user's DECISIONS round 59; switches 8 and 9 of 55)

**Dropped on 13 Dec 2026** (the owner's SY1 "A)": the conversation's rest plays whole before B3, B3 whole after it): the
two switches are gone from the table; the code below stays, never armed (`SYNC_CUT_S1_B3`, `SYNC_CUT_S2_GENERALS2` 255).

The user: "the second half of the imperial camp scene (after Franz and Garzel have left and the screen has darkened) up
until Crewart leaves the HQ after blushing, slotted in after Synbios's force defeats either 1 of the 2 bosses in S1B3, and
then resuming at Fiderit saying "It must be hard for you, Prince Medion. But do not lose hope." once Synbios kills the 2nd
boss to finish his fight". The camp scene is S2 scene 56, the Imperial HQ's generals' conversation (flag 0x801; the
workbook's rows 4363-5508). The table has two more switches (**55 in all**, the retry's bit 55; every number after switch 7
below is two higher than in the text above, which the earlier rounds wrote):

| Part | Workbook (S2 56) | C counter (+0x9A) | Where |
|---|---|---|---|
| first half | 0x8CC Arrawnt ... 0x906 Arrawnt "Now that the Imperial force is on the move, victory awaits!"; Garzel and Franz leave, the screen darkens | up to 0x9A0 | switch 7 (S2 56 -> 49.12 into S1 8.1, `SYNC_CUT_S2_GENERALS`), as before |
| the battle, to the first boss's fall | S1 battle B3 (row 8): the boss `x012_find_boss` names and unit 0x87 | | S1 `f_0605F1D8` (slot 8, after every action) |
| second half, part 1 | 0x907 Mageron ... 0x92B Mageron; 0x92C Crewart "-blushes- Er...um. My ship is leaving!" and his walk off the HQ; then (round 61) the six lines 0x92D-0x932: Arrawnt's 0x92D and his walk off, Mageron's 0x92E "Those two sure left in a hurry..." and his offer to Campbell, 0x92F-0x932 with Campbell's answer | 0x9A1 - 0x9CC | switch 8 (S1 8 -> 255 into S2 56.1, hold 8.1, `SYNC_CUT_S1_B3`), shown from the blackout; cut-out after the say of 0x932 (C 0x9CC, +10 frames), before Mageron's turn-to-leave |
| the battle again | B3 from its record, to the second boss's fall (the original's rule: both down, every monster to 0 HP, won) | | switch 9 (S2 56 -> 255 into S1 8.1, hold 56.1, `SYNC_CUT_S2_GENERALS2`) |
| second half, part 2 | 0x933 Fiderit "It must be hard for you, Prince Medion, but don't lose hope." ... 0x93B "Please go now, Prince Medion", Medion leaves the HQ | 0x9CD - 0x9D5 and on | switch 10 (S1 8 -> 73.1 into S2 56.1, set place) enters it: unseen to 0x9CD, shown from there; switch 11 (S2 56 -> 49.12 into S1 73.1) as before |

**The cut point (round 61, the user: "I made a mistake, the cutoff point should be after those 6 lines.")**: the six lines
0x92D-0x932 that round 59's words ("up until Crewart leaves") left in neither half now close part 1; only Mageron's walk off
(between 0x932 and Fiderit's 0x933) is unseen, in the run to 0x9CD. The cut block (fade, `bank_cut_move(255,1)`) sits after
the say of 0x932 in `f_0605EAF0` (X1S2SRM1); the `0x9cd` skip in `f_0605EA00` is unchanged. Proven 1 Dec 2026 (b3g_proofA:
the second boss first; b3g_proofB: the first boss first, its fall inside a combat scene): part 1 to 0x9CC, B3 back from its
record, part 2 from 0x9CD, no line twice.

**The cut in S1** (`decomp/s1/scenes/x1btl103.c` `f_0605F1D8`, with BANK_SYNC): run after every action by X007's slot 8. When
`bank_cut_next(SYNC_CUT_S1_B3)` (switch 6 fired, 7 not) and **exactly one** of the two bosses is down (HP +0x82 below 1: the
record `x012_find_boss(side)` names, unit 0x87), a fade out, `split_arm()`, `bank_cut_move(255, 1)` (the move only names the
switch, S1 comes back at 8.1: BANK_TR_HOLD) and a return of 61: X007 ends the battle (`done:`, result 61), `x039_split_cut`
writes the continuation record (the home place: nothing else waits) with flag 0x10B (no healing), and S2 is entered. The dead
boss's object is not warped out (the fade hides it and `x007_map_return` rebuilds the map's objects from the live records
only, as after any combat scene). Either boss first: the test is the exclusive or of the two HP tests, so both orders cut; with
both down at once (one action kills both) the original's rule below it runs and the battle ends (the fallback below). The
battle comes back through the waterfall's machinery unchanged (`x039_split_begin` finds the record of battle 3: fresh set-up
without the intro hooks, `x039_split_resume` lays the units, turn order, round, flags 0x200-0x2FF (the second group's trigger
0x280 among them) and joining list over it).

**The conversation in S2** (`decomp/s2/scenes/x1s2srm1.c`): `f_0605EA00` (slot 5) reads the campaign's cut mark: switch 7's
mark (7) makes it run `f_0605EAF0` unseen to 0x9A1 (the blackout's end, as before), the mark of the new cut (9) unseen to
0x9CD. In `f_0605EAF0` the blackout resets the skip only when it is 0x9A1 (a run to 0x9CD goes on unseen through the
blackout: the ticking (0x279) is left out there); after Crewart's walk-off `bank_cut_out(SYNC_CUT_S2_GENERALS2)` (7 fired, 8
not: a fade out, `bank_cut_move(255, 1)`, `goto cut`) leaves for S1 with the mark 9. The conversation's end (flags 0x801 /
0x875) is made only when no mark is due (`bank_cut_pending()`, new in banks.h). The tables and the cut header come from
`tools/sync/switch_table.py` (the two cuts `S1_B3`, `S2_GENERALS2` in `EXTRA['Garzel and Franz leave']`).

**The fallback**: switch 10 ("both bosses are killed", S1 8 -> 73) is armed with switch 8's arming (`armed_with`): a battle
that ends before the cut (both bosses down in one action, or a forced win) takes it, S2 enters at 56.1 with switch 7's mark
due and plays the second half whole from the blackout to the end, as before this change (the Crewart cut needs switch 8 done).
A battle B3 lost after it came back is not retried (the second half was seen: B3 is then fought whole from the start, the cut
no longer armed, and its end enters S2 at Fiderit's line). Nothing of this is in a build without the Synchronology
(`--off --ident`).

### The switching point's cuts (27 Nov 2026; switches 15 and 18 of 47)

The plan (`transitions_flow_2026-11-22.md` "The switching point", the user's answers of 18-20 Nov); the phase-1 switches
around it (13-18) keep their moves. Both cuts are halves alone, so they carry no mark: `banks.h` `bank_cut_next(k)` is
`bank_cut_out` without it (the Synchronology's mode, switch k - 1 fired, k not).

| # | Switch | What happens |
|---|---|---|
| 15 | S2 83 -> 11, into S1 70.1 | `SYNC_CUT_S2_SWITCHPOINT`: X1FED45's pre-battle scene (`f_0605E610`, entry 1) stops after Syntesis's 0x8F8 "We can barely hear them from here. Let's get a little closer." (C 0x997) and jumps to its own end: the music fade and 90-frame fade out, flag 0x809 (the tail's only saved write), exit 1 to battle B5. Dropped: the confrontation S1 shows and Uryudo's, Syntesis's and Grantack's 0x911-0x913 (the actual cut the user accepted). S1 then plays scene 70 from its start (phase 1) |
| 18 | S1 71 -> 110, into S2 83.2 | `SYNC_CUT_S2_POSTBATTLE`: S1's post-battle scene plays whole; S2's (`f_0605FDE8`, entry 2), entered after this switch and before the next, runs unseen from its begin (`bank_ff_start(0x9DA)`: X022's skip, the display off): the lines identical to S1 scene 71's, Medion's "..." beats, the lines worded differently, the joint group's nods and Medion's force walking off, to the blackout; `bank_ff_end` there shows the rest from the next shot's own fade-in (Medion's force alone, music 0x17, Campbell's bounce), then Campbell's 0x93B "Come to think of it..." (C 0x9DA) to 0x940 "Let's go, Prince Medion.", S2's chapter end (0x941) and Anafect |

Where it starts showing is the user's (round 44, 27 Nov 2026): "In S2 There's a blackout between the nod and force
leaving, and Cambpells' line "Come to think of it". The cut should come in after that blackout where the scene holding
Campbell's line starts." The first version showed the nods and the force leaving (the plan's rule took only the staging
leading *into* a skipped line); now they run unseen too.

Cost (BANK_SYNC builds only; without it X1FED45's 39 sections compile to main's bytes): X1FED45 +8 bytes in
`f_0605E610` (5,692 of its 6,084-byte slot) and +24 in `f_0605FDE8` (4,092 of 4,224); the layer and the bank files 0
(the table's moves are the same).

**Switch 33 (S1 134 -> 28, "S1 B22") at the user's trigger** (round 42, BP10: "when Synbios leaves Lookover Tower for
Lookover Wall ... the S1 B23 transition would start from Synbios entering the great wall with Masquirin's line"): phase 1
had already put it at Lookover Tower's exit 3 into the Great Wall, and S1 comes back (switch 35) at 28.1, battle B23's
start, whose pre-battle cutscene (X1BTL123 `f_0605E680`, while flag 0x547 is clear) opens with Masqurin's 0x850 "So this
is the famous Great Wall..." (C 0x985). The moves stay; the table's anchor records the decision.

Proof (27 Nov 2026, sync_run on the branch's all-in-one, the nightly's SYNC_EVENTS with S1 134's exit 3):
- **Switch 15 by the game, all 14 checks ok** (run1, image of 3569832c, rebased as f1fc0a52; frame 289,601): the leaving scene's next line
  0x998 (Syntesis's 0x997 the last said), the campaign's mark untouched (0: an out half alone), S2's slot with flag 0x809
  set. S2 83.1's first line 0x990 (Syntesis's 0x8F1) 1,739 frames after switch 14; the cut 3,341 frames after it; S1's
  scene 70 from its first line 0x966 (Masqurin's 0x831) 407 frames after switch 15.
- **S2's battle B5 never ended on the all-in-one** (fixed by branch fix-s2-b5-warp / fix-fake-fns: X1BTL205's warp table had
  been compiled as a fake function; `--battle-exit` and SYNC_BATTLE_EXIT are not needed once that is on main): any end (every enemy or the leader at 0 HP) restarts it (round 0, the
  set-up again, the game state's scene still 11), so the run stopped at switch 16 (no switch for 150,000 frames). Phase 1
  got through it only when the guide's move coincided with a forced win. `sync_run --battle-exit 2:11:83.2` (SYNTHETIC
  like a forced win; the nightly's SYNC_BATTLE_EXIT) sets the victory's scene with each forced win: run2 (from run1's
  switch-16 state) then made switches 17-24 with every check ok (17 and 18 by the game).
- **The first entry-2 version failed its cut-in** (run2, switch 18): the skip set at `x002_cutscene_begin` was cleared by
  `x022_cutscene_start`'s X002 export 68 (`x022_begin`), so 0x9C1 showed after 156 frames. Fixed (the skip after
  `x022_cutscene_start`). run3 (image img2, from power-on with `--battle-exit`): switches 1-18 with every check ok, the
  cut-in shown from 0x9DA after **30 frames unseen** (then still from after 0x93A).
- **Round 44's start point** (the skip ending at the blackout): run4 (image img3 = 390b58da, from run3's switch-17
  state; img2 and img3 differ only in S2/_2S01E0.BIN's contents, same files and sizes): switch 18 by the game at frame
  11,819, the cutscene ran unseen to 0x9DA and was shown from there after **60 frames unseen** (the walk-off and the
  blackout now run unseen too), 0x9DA the first line after switch 18; the cut-in picture 90 frames on
  (Work/tmp/sync3a/run4/cutin_12312.png) shows the new shot, Medion's force alone, not the joint group.
- **Switch 35's return to S1 at 28.1 opens with Masqurin's line**: on phase 1's image (img_b, run_b3's state after its
  switch 31, the same move; X1BTL123 unchanged since) the first message set is 0x985, 753 frames on, and the window reads
  "So this is the famous Great Wall..." (`Work/tmp/sync3a/scratch/b23_first.png`). Switch 33 was not reached in play this
  time (run2 stopped at switch 25: the guide's moves from S2 110.2 to 113 were not taken); run_b3 made it on the move
  134 -> 28 (a forced move) with every check ok.

## Phase 3: the waterfall's split battles (27 Nov 2026; built and proven; the follow-up of the same day, sync5, below)

(22 Dec 2026) The owner's new order of the waterfall replaces switches 24-27 and the cuts below (S1_FLANKED, S2_PARTC, S1_BRIDGE):
"The waterfall in the owner's order (22 Dec 2026)" at the end of this section. The record, X039's code and X007's hooks are as
described here.

The user's plan ("Battle 2, the waterfall" above; `transitions_flow_2026-11-22.md` "The waterfall" steps 1-17) needs both
battles held, one at a time and once both at once, across bank switches. Phase 1 had made the waterfall one switch (S1 97
-> 128: battle B15 whole with scene 97, then S2's 102 and battle B10 whole); phase 2 had built none of the waterfall's cuts.

### The switches (the table's switches 24-30 of 53; 51 on 27 Nov, 47 before)

| # | Switch | Cut | The leaving bank comes back at |
|---|---|---|---|
| 24 | S1 20 -> 255, into S2 102.1 (part A) | `SYNC_CUT_S1_FLANKED`: X1BTL115's ambush (`f_0605E7D4`, slot 17) after Dantares's 0x873 "The gods! We've been flanked!" (C 0x9A8): a fade out, the rest of the ambush unseen (X022's skip to 0x7FFF, never reached, the display off: its X022 export-96 position write-backs of units 0x80, 0x94-0x99 and the caller's flag 0x280 still happen), `split_arm()`; X007 ends the battle after slot 17 (61) and keeps its record | 20.1 (held) |
| 25 | S2 102 -> 255, into S1 20.1 | `SYNC_CUT_S2_PARTC`: (27 Nov) part B in this stretch skips the trap's dialogue (below); X1BTL210's slot 6 (`f_0605E1F4`, region 7, flag 0x217) or slot 8 (`f_0605E2F4`, Edmund at 1 HP) arms the record as the battle leaves for part C; X1EV210's part C (`f_0605F300`) after the soldier's 0x90E "We're facing annihilation..." (C 0x9A8): a fade out, the move, the mark for its other half (`bank_cut_out`); the dispatcher (`f_0605E084`) leaves flag 0x856 and the exit for the return | 102.1 (held) |
| 26 | S1 20 -> 255, into S2 102.1 | `SYNC_CUT_S1_BRIDGE`: B15 back from its record; X1BTL115's slot 8 (`f_0605E2D0`) after the bridge scene (`f_0605ED78`, to Garzel's 0x88A "One problem down...") and `f_0605F6AC`: a fade out, `split_arm()`, 61 | 20.1 (held) |
| 27 | S2 16 -> 103, into S1 20.1 | none: S2's part C again (`bank_cut_in`: unseen from its start to the camera move before "Damned Empire..." 0x918, C 0x9B2, shown from there), then B10 back from its record, won | 103.1 (the move's target; (27 Nov) the Synchronology passes scene 103 over, below) |
| 28 | S1 97 -> 255, into S2 103.1 | (27 Nov) `SYNC_CUT_S1_CHAPTER`: B15 back from its record a second time, won; scene 97 (X1END3 `f_0605E0B0`, `f_0605E5B8`) to its blackout after Kahn's 0x8AB (C 0x9E0), before S1's chapter end: the move (no mark: its other half knows itself by switch 29 done). **(28 Nov) Armed from switch 24 on** (`armed_with` 24; X1END3's `bank_cut_armed(SYNC_CUT_S1_CHAPTER, SYNC_ARM_S1_CHAPTER)`: done bit 22 set, 27 not): the fallback below | 97.1 (held) |
| 29 | S2 102 -> 255, into S1 97.1 | (27 Nov) `SYNC_CUT_S2_PARTD`: scene 103 passed over (its force changes made), then scene 102's part D (`f_0605F7C8`: Uryudo's 0x933 to Campbell's 0x93D, the walk-off) to its blackout (C 0x9D7), before S2's chapter end: the move and the mark; the dispatcher leaves flag 0x858 and exit 2 for the return | 102.1 (held) |
| 30 | S1 97 -> 128, into S2 102.1 | none: S1 back at scene 97 (switch 29 done, 30 not: `bank_cut_next(SYNC_CUT_S2_PARTD + 1)`): both cutscenes passed over, S1's chapter end alone (flags 0x113 / 0x10F, the summary 0x8AC-0x8AE, the chapter-3 card and jingle; S1's force healed as flag 0x119 asks, no save offer), exit 1. (28 Nov) In the chain (after switch 29); armed from switch 24 on until then (sync5's fallback) | 128.1 |

Then S2 at 102.1, part D's other half (`bank_cut_in(SYNC_CUT_S2_PARTD)`): S2's chapter end alone (flags 0x113 / 0x10F, the
summary 0x93E, the chapter-2 card and jingle, flag 0x119: X002's next scene load heals Medion's force and offers the save,
flag 0x859), exit 2 to Stump Village Entrance (105.1). Switch 31 (S2 113 -> 114, phase 1's 29 of 51) follows as before.

**The chapter ends in the user's order** (20 Nov: "Once Synbios' scene blacks out, then Medion's post-battle scene plays,
then Synbios chapter end plays, then Medion's, the heal affects both, the save appears from Medion's perspective only, then
we continue with Medion to Stump"; 19 Nov: "just play S1 chapter end and then S2 chapter end text afterwards, then offer a
save option for Medion who then continues to Stump. All Chapter Ends flags should retain their original function."). Each
chapter end is its own scenario's code in its own bank: its summary text (each bank's text file), its card (each disc's
STTL1.SPR, file 0x132 on S1's: the chapter-end routine, S1 X1END3 0x0605FA08 / S2 X1EV210 0x060610CC, loads stile n at n x
0xD800, the cards differ between the discs) and its jingle (0x102). So S1 comes back once for its chapter end (switches
29-30): two bank loads more than one shared chapter end would cost (about 430-500 frames black each), no text or art moved
between banks. The flags keep their function: 0x113 / 0x10F (the chapter-end screen: no map, no objects) set and cleared
in each, 0x119 (the card routine's "heal and save at the next scene load") set by both; S1's is answered in its scene
(every member at 1 HP and without poison, then X002 export 65, as `x002_main` does) and cleared, so the one save offer is
S2's, as Medion.

**S2's scene 103 dropped** (X1TURI21, the meeting at the bridge from Medion's side; S1's scene 97 shows it; the user,
round 45 "a)": "Its two changes still happen, unseen (Zero leaves Medion's force there)", and "The Zero/Eldar patch is just
going to be a way of swapping them so that Eldar takes Zero's role in the story while Zero stays with Synbios."): in the
Synchronology's mode (`bank_sync_on()`) its `f_0605E080` (slot 5's call) writes force nibble 0x6C = 0 and the party size 12
(`x002_force_nibble_set(0x6C, 0)`, `x002_force_party_resize(0xC)`), clears flag 0x10D, and leaves by exit 1 (102.1) at
once: the scene's files load with the screen black, no cutscene.

**Part B's trap** (transitions_flow_2026-11-22 5; the user 22 Nov, round 19 "1 - agreed", round 22 "Keep it"): in switch 25's
stretch (`bank_cut_next(SYNC_CUT_S2_PARTC)`) X1EV210's part B (`f_0605EB38`, C counter = the disc's id + 0x9A) plays the
soldier's 0x8E3 to Grantack's 0x8E5, then runs unseen (X022's skip to 0x7FFF, the display off) through the trap's dialogue
0x8E6-0x8FB (Garzel's trap, Edmund, the surrender talk, "flanked": S1's ambush showed them): its moves end at once, its
turns are made, its music requests (0xF0, 0x13) left out; `bank_ff_end` after Synbios's hop and the three turns, so the
camera's lead-in to Garzel's 0x8FC (its glide, angle, wait and pause) shows, then the arrival to 0x90C as before. Phase 1's
order (the fallback) plays part B whole: S1 never showed the trap there. (28 Nov 2026; the user, round 48 WF6 "B) for now,
will see how it looks") **a fade out and in** instead of the cut to black: after 0x8E5 the scene's own fade to black
(`s1st_fade_to_black`, then its wait), the skip (`BANK_SKIP_MSG` 0x7FFF) with the display on, and at the lead-in the skip
cleared and the scene's own fade in (`s1st_fade_in`, then its wait), before the camera's glide; the trap's music still left
out.

**The fallback: battle B15 won before its ambush** (the user, round 45 "a)": "Fall back to the earlier order (S2's scene 102
and battle 10 whole, after S1's scene 97)."; round 48 WF2 "B) for now": "Also move S1's chapter end after Medion's scene (one
save, as Medion)"): (28 Nov 2026, sync6) switch 28 is armed from switch 24's arming on (`armed_with`; the layer takes the
first transition whose `after` has fired and whose own bit is clear; sync_cuts.h `SYNC_ARM_S1_CHAPTER` = 22 for the scene
C), so a B15 won before its cut (switch 24 never fires) plays scene 97 to its blackout and cuts there as in the waterfall:
S2 enters at 102.1 (its resume point from switch 23), plays part A, battle B10 whole (no cut armed: switch 24 not done),
part B whole (the trap shown), scene 103 passed over, part D to its blackout (switch 29: `bank_cut_out(SYNC_CUT_S2_PARTD)`
needs switch 28 done only), S1's chapter end alone in S1's bank (switch 30, now in the chain after switch 29), S2's chapter
end with the one save as Medion, and switch 31 follows. sync5's fallback (scene 97 whole with S1's own chapter end and
Synbios's save, switch 30 armed early) is gone. A B15 won during its second part (after switch 25, before the bridge; round
48 WF3 "A)": it takes the fallback) now takes switch 28 the same way: S2 resumes at 102.1 with part C's other half due, B10
from its record, scene 103 passed over, part D to its cut, then both chapter ends (S1's, then S2's with Medion's save).

**The retry: a resumed battle lost** (the user, round 45 "b)": "The whole waterfall again from the first cut (both battles
and their switches)."): `decomp/include/sync_fall.h`, from each battle's defeat hook (X007 runs slot 10 at a result 2):
S1 X1BTL115 slot 10 (`f_0605E344`, the original's an empty function) when switch 25 is done (B15 came back from its record),
S2 X1BTL210 slot 10 (`f_0605E3A8`, after its own clears of 0x855 / 0x856) when switch 26 is done. `sync_fall_retry`:
switches 24-30's done bits cleared (switch 24 the next again), both record places and the arming byte cleared, S2's resume
point 102.1, the cut mark 24 (`SYNC_CUT_S1_FLANKED + 1`: X1EV210's dispatcher, at S2's next entry, clears flags 0x854-0x856
and B10's won flag 0x3B2, so parts A-C and the battle play as the first time), and the waiting force (the other scenario's,
cut without healing) healed with X002 export 65 (`GS[0x102]` set to it for the call). S1's loss goes on by its own defeat
exit (Vagabond 98.6) and its own way back to the bridge: B15 fresh (its intro, its ambush), the cut at "flanked" again.
S2's loss needs a switch to S1: **the retry switch** (the table's `retry`, out of the chain: S2 16 -> 93, B10's defeat exit
to Rhineside Church, into S1 at its resume point 20.1, S2 held at 102.1; done bit 53, `after` 55, so armed only by bit 54,
which no switch sets and X1BTL210's hook sets with bit 53 cleared): B15 fresh at once. A B10 lost before its cut (not
resumed) after that finds the retry switch done and retries as S2 does. EXP gained and items used stay, as after any lost
battle. (28 Nov 2026, sync6; the user, round 48 WF4 "B)": "No: keep battle 10 won and retry only battle 15's parts") **A B15
lost in its third part** (battle B10 won: switch 27 done, sync_cuts.h `SYNC_FALL_WON`; only S1's hook can see it) keeps
B10 won: `sync_fall_retry` clears no done bit, keeps S2's resume point (103.1) and the mark, and clears only the records and
the arming byte (the waiting force healed as before, round 48 WF5 "A)"). With switches 24-27 done no cut is armed, so B15 is
fought again whole (its intro, the ambush and the bridge scene shown: nothing of S2's comes between), then scene 97's cut
(switch 28) into S2 at 103.1 (passed over), part D and both chapter ends as in the waterfall.

The move 20 -> 255 / 102 -> 255 names the switch only (no original scene change goes to 255; S1 has 173 rows, S2 206).
**`BANK_TR_HOLD`** (banks.h 0x20, a RESUME transition's flag; banks.c `bank_transition`, +20 bytes in the sync layer's
object): the leaving bank's resume point is the transition's own scene and entry (unused by a RESUME target) instead of
the move's target. `tools/sync/switch_table.py` writes it from a switch's `hold` (the anchor 'Dantares: The gods' and its
EXTRA list), `banks_build.py sync_blocks` sets the bit.

### The continuation record: X039's code, X007's hooks (OPT_SPLIT_BATTLE on with BANK_SYNC)

- **Where the code is** (27 Nov 2026, sync4b): `decomp/s3/splitbtl.c` compiled into `x039.c` (`SPLIT_IN_X039`: static,
  inlined into three HELPERs, pins in X039's relinked free tail: `x039_split_begin` 0x060C59FC, 108 bytes;
  `x039_split_resume` 0x060C5DF0, 776; `x039_split_cut` 0x060C64A8, 856; `split.h` SP_AT_*, `tools/decomp/x039_map.json`).
  X007's `x007_battle` keeps four hooks (52 bytes): the begin call, the resume call, the arming byte's test after the
  reinforcements' block and the cut's flag (`x002_flag_set_stub(x039_split_cut())` for a result 61). X039 is resident
  from x002_main's first load to the ending, so through every battle. `emu/split_battle_test.py` still compiles the file
  alone. The packed layout holds none of the three (its largest free part is 300 bytes), so with the switch X039's packed
  build stops (tolerated: "not packable with the switches (relink builds them)") and the image takes the relinked X039,
  as it does without the switch. With the switch off no byte changes (x007.c's, x039.c's and x002.c's objects
  byte-identical to main's, with and without SCENARIO_BANKS / BANK_SYNC / SAVE_UNIFIED).
  Why not X007 (sync4's first build): inlined into `x007_battle` the code took 1,744 bytes (3,320 -> 5,064) and the
  all-in-one with the Definitive preset left X007 1,366 bytes over its room (the 2,696 bytes "free at its end" were the
  room S1's battle functions and the battle block take; the preset alone leaves the code 290 bytes). To keep X007 at
  least 300 bytes clear, CONFIG_PAGE's `x007_fac_pick` (72 bytes, the target cursor's speed) moved to X039 as well
  (`x039_fac_pick`, pin 0x060C6B18): the relinked all-in-one's X007 has 326 bytes spare with the Synchronology, S1's
  and S2's 414.
  `banks_build.py` adds `-DOPT_SPLIT_BATTLE=1` with BANKS_SYNC, so X039 also gets SAVE_UNIFIED's `su_cont` (the record
  saved with the game, 1,604 bytes more per SF3SYNC save) and X032 its sizes.
- **Version 2** (`SPLIT_VERSION` 2): +4 the battle id (game state +0x19, the id's low byte), so a record is applied only to
  its own battle (S1's waits while S2's battle B10 starts fresh).
- **Two places**: the home, X039's reservation 0x060C6D4C (saved); the second, 0x06001000 (the slave CPU's stack's unused
  depth, 0x06001000-0x06001CFF zero in all of 1,458 states, SCENARIO_BANKS.md 13.11; 27 Nov 2026, sync4b's write watch,
  `emu/split_tmp_watch.py`, on the S3 disc over 5 of the user's battle states, 12,000 frames each with the force AI-led
  (SYNTHETIC driving: combat scenes, a battle's end and its town), and 3 field states, 6,000 each: no write below
  0x06001DC0, where the stack reaches 0x06001DDC every frame, and no read of the record's 1,600 bytes), for a battle cut while another waits
  in the home (switch 25: Medion's while Synbios's waits; switch 26: Synbios's while Medion's waits). It waits there
  through a cutscene and the bank switch only, where no save can be made, and takes the home as soon as the home's record
  is applied (`x039_split_resume`). Not saved. The second place counts only while the home holds a record, and a new game
  clears both and the arming byte (`x002_new_game`), so a record of an earlier game or of a soft reset is never applied.
- **Arming**: a byte of its own (`SPLIT_ARM`, 0x060C738C, the home's first byte past the record's 1,600: not saved), so
  arming does not touch a waiting record. A scene arms with `split_arm()` (split.h); X007 ends the battle with 61 right
  after the reinforcements' block (a cut in slot 17), or the hook returns 61 itself (slots 6, 8).
- **At the cut** (`done:`, result 61 and armed): the record into the home (or the second place), flag 0x10B set (no
  healing: the force waits as it stands), no flag 0x109 (the next scene and the other battle start as their own).
- **Coming back**: at `x007_battle`'s start, a record of this battle (`x039_split_begin`: home, then the second place)
  clears flag 0x109 (a scene's own return sets it: X1EV210's part C), skips slots 18 and 4 (X1BTL115's slot 4 replays the
  intro while flag 0x582 is clear, and no S1 scene sets it), does the rest of the fresh set-up (the joining list, round,
  turn order, X019, `x012_export8`'s deployment, flags 0x114 / 0x22A), applies the record, sets 0x109 (no slots 5 and 6
  first) and lets the second place's record take the home.
- **Variables**: battle 0x32 (S2 B10, X1BTL210) keeps 0x060610EC (the round of part B; part C waits for a later round).

### Proof (27 Nov 2026, sync4b)

`emu/sync_run.py` (phase 3): a `hold` switch checks that resume point; the guide never forces a hold switch's move; the
split watch logs each record written (battle, place, size, round, units) and, when its battle comes back, compares every
present unit's 41 kept record bytes and the 16 stat bytes, the round, the leader and fronts and the turn order with the
cut's (a report table); a skip to 0x7FFF is an unseen run to a code point. `--split-aids` (SYNTHETIC, like the forced
wins; the nightly passes it): unit 0 on cell (18, 19) in B15 before the ambush (region 3, hook 22's arrival test), flag
0x282 before the bridge scene, flags 0x213 / 0x217 in B10 before parts B / C; no forced win in those battles before their
cut. `--until N` stops after switch N. `tools/decomp/fitcheck.py --sync` lays the all-in-one out with the Synchronology
(the builder's default) instead of without it. Results: `Work/runs/agents/2026-11-27_sync4b.md`: the all-in-one with the
Synchronology from power-on (`Work/tmp/sync4/run1/sync_run.md`), switches 1-28 all checks ok; records kept 0xf 772 bytes at
the home (frame 480,573), 0x32 669 at 0x06001000 (499,338), 0xf 755 at 0x06001000 (503,735); applied 0xf (500,716), 0x32
(505,738), 0xf (509,150), each with every kept byte, the round and the turn order as at its cut; part C unseen 42 frames,
shown from 0x9B2. B15's last continuation was lost (the AI-led leader, OPEN_ISSUES O155), so the guide moved to scene 97.

### Built on 27 Nov 2026 (sync5) and left

The phase-2 parts of the waterfall, scene 103, the fallback and the retry are built (the switch table above,
`Work/runs/agents/2026-11-27_sync5.md`). The unseen tail of the ambush leaves out its music requests (0x17, 0xF0, the area
music back: X1BTL115 `SYNC_TAIL_QUIET`; the user, 20 Nov: music after a cut line is cut); its sound effects play (none in the
tail). Left (questions in the report): the two bank loads of S1's chapter end in its own bank (moving S1's summary and card
into S2's bank needs port and builder work; round 48 WF1 "A for now"). (28 Nov 2026, sync6: round 48 WF2, WF4, WF6 built,
`Work/runs/agents/2026-11-28_sync6.md`.)

### The waterfall in the owner's order (22 Dec 2026, wfp1: its phase 1)

The owner's order (`Work/runs/agents/2026-12-22_wfo1_spec.md` steps 1-8 and 13-14, with `answers_123.md`): W1-W4 take the
table's switches 24-27 (seq 23-26), the ends are out of the chain (`ends` in the table, like the retry). No alternation yet.

| # | Switch | What | The leaving bank comes back at |
|---|---|---|---|
| 24 | W1: S1 78 -> 20, into S2 102.1 | S1 into battle B15 (its emblem shown, WO2 A) | (S1 at B15's start, 20.1) |
| 25 | W2: S2 102 -> 255, into S1 20.1 | `SYNC_CUT_S2_PARTA`: X1EV210 part A (`f_0605E134`) after Medion's 0x8D2 and its 16-frame wait, before Synbios is placed (fade, mark 25, `bank_cut_move`; the dispatcher leaves 0x854 and the exit). In the Synchronology Edmund (actor 0x4D) is put off the map at the part's start and his commands are left out, and Zero's 0x8D0 is left out with the counter kept | 102.1 (held) |
| 26 | W3: S1 20 -> 255, into S2 102.1 | `SYNC_CUT_S1_EDMUND`: X1BTL115's ambush (`f_0605E7D4`) after Edmund's 0x872, before Dantares's 0x873: fade, Garzel's and Edmund's places written back (X022 export 96), `split_arm()`, mark 26; slot 17 returns 0 (the arrived units appear, the screen black) and X007 ends the battle (61) with its record | 20.1 (held) |
| 27 | W4: S2 102 -> 16, into S1 20.1 | part A's second visit (mark 26: unseen from its start to the cut point, then shown from Synbios's walk-in and Zero's 0x8D3 to 0x8E2), its own exit 1 into B10 (16.0) | S2 at 16.0 (B10 not begun) |
| E1 (bit 59) | S2 16 -> 103, into S1 20.1 | B10 won first, while B15 waits in its record (phase 2's alternation only) | S2 at 103 |
| E1' (bit 59) | S1 20 -> 97, into S2 16.0 | B15 won first (phase 1's only end: S1 plays B15 to its end after W4); E1 and E1' share the bit | S1 at 97 |
| E2' (bit 60) | S2 16 -> 103, into S1 97.1 | B10 won after B15 (armed by bit 59) | S2 at 103 |

Then as before: switch 28 (S1 97's cut after Kahn's 0x8AB into S2 103.1), part D, 29, 30 (the Chapter 4 End).

- B15's resume after W4: X1BTL115 slot 16 (`f_0605E3B0`, in `x007_map_return` after the units' objects) sees mark 26 and flag
  0x109 (the record applied): units 0x94-0x98 put out of sight as X007 had them at the arrival, flag 0x147; slot 6
  (`f_0605E2C8`, before the waiting unit's turn) takes the mark and plays the ambush's tail (`ambush_tail`: 0x873-0x881, the
  camera and song 0x13 as the ambush left them, the arrival's music 0x17, the write-backs, sound 0xF0, the scene music), then
  walks 0x94-0x99 to their cells as `x007_units_walk_home` does (X005 script 0x0605D6B0). The bridge scene plays whole on
  Synbios's own trigger (no cut); `SYNC_TAIL_QUIET` is gone (nothing runs unseen in the ambush).
- Part B (B10's first trigger): shown to Grantack's 0x8E5, then the commander's 0x90B (C 0x9A5), the rest unseen with the screen
  faded (0x8E6-0x90A, 0x90C; its music 0x13 / 0xF0 / 0x17 left out, its placings, flags and exit made). Part C on its own
  triggers (region 7 or the commander at 1 HP; WO1 A): unseen to the camera move before 0x918, shown from there (no cut, no
  record), wfs3's flash fix A.
- Emblems (WO2 A, emblem.c `EMB_FALL_QUIET`): none from W2's move to switch 28 (S1 97 into S2); from part D on as before.
- The retry: B15 lost after W4 (`SYNC_FALL_BOTH`) plays the waterfall again from W1 (the group's bits and the ends' cleared,
  mark 24, S2 at 102.1); after E1 (B10 won first, `SYNC_FALL_WON` = bit 59) B10 stays won. B10 lost while B15 waits (W4 done,
  no end: phase 2 only) arms the retry switch; in phase 1 B10 is fought after B15's end, so its loss is the game's own.
  B15 lost before W3: the game's own defeat, W1 and W2 staying done (WO5r A).
- `emu/sync_run.py`: the ends (a new done bit that is an armed end of the playing bank), the guide's due switch the armed end
  of the playing bank first; `--split-aids` by the battles' own flags (B15: 0x280 the ambush, 0x281 the bridge; B10: 0x856).

### The waterfall's alternation (22 Dec 2026, wfp2: phase 2 of the owner's order)

The owner's order: "from this point, alternate between S1 and S2 at the end of every round" and "When one force finishes their
battle, the game simply stops alternating until both are finished" (`Work/incoming/waterfall_order_2026-12-22`; the spec's
step 9). From W4 on the two battles alternate at the end of every round, B15's first (the rest of its ambush round): S1's
ambush round, B10's round 1 (fresh, its intro first), B15's next round, and so on, until one is won; the other then plays
alone to its end, so the ends E1 (B10 won first) and E1' + E2' (B15 won first) are both reached in play.

| Switch | Move | What | The leaving bank comes back at |
|---|---|---|---|
| A1 (bit 61) | S1 20 -> 255, into S2 at its resume point (16.0) | B15's round end: the record armed, X007 ends the battle (61) | 20.1 (held: B15 from its record) |
| A2 (bit 62) | S2 16 -> 255, into S1 at its resume point (20.1) | B10's round end, likewise | 16.0 (held: B10 from its record) |

- The table (`tools/sync/switch_table.py` ALTS): out of the chain like the ends (the JSON's `alternation`), armed by W4's bit
  (after 27); `banks_build.sync_blocks` writes them after the ends. sync_cuts.h: `SYNC_ALT_S1` / `SYNC_ALT_S2` (the bits),
  `SYNC_ALT_Sn_BATTLE` (the battle ids 0x0F and 0x32), `SYNC_ALT_MASK` (both bits in one done byte).
- X007 (`x007_battle` at `loop:`, with the turn list done): `x007_split_alt()`, inline; 1: result 61, to `done:`
  (`x039_split_cut` writes the record, flag 0x10B: no healing). (Until 22 Dec 2026 X039's `x039_split_alt`, pin 0x060C6800,
  168 bytes, called by address; wfi1 moved it into X007: with it X039's relink found no free part for its last functions in
  the all-in-one with the Synchronology and the owner's plan, wfi1_fitpre: 52 bytes left in 17 parts, the largest 4.)
- The alternation's test (`x007_split_alt`): in the Synchronology
  with W4 done (`SYNC_FALL_BOTH`), in bank S1 with battle 0x0F or bank S2 with 0x32: with flag 0x109 set (the first pass after
  a round-end record was laid over the fresh set-up) flag 0x147, so slot 6 runs for the new round's first unit (the engine's
  own resume skips slots 5 and 6; B10's part B and C checks are its slot 6), and no move; else, unless round 0 (a battle's
  first pass) or one battle is won (bit 59, E1 or E1'), `split_arm()`, both alternation bits cleared (each switch fires
  every round) and `bank_cut_move(255, 1)`. The fade out is X002's (as at any battle's end); no music command.
- The records: unchanged code. The cut writes the home, or the second place while the other battle's record waits in the
  home; the resume moves a second-place record to the home after applying the home's. So during play the waiting battle's
  record is always in the home (the one a save keeps); the second place holds one only through A2's switch.
- No growth of the campaign block: the alternation's state is the two done bits (61, 62: free since the ends took 59 and 60)
  and the done bits already there (W4's, the ends'), so every save of a build is still one size and the save bar is as it was.
- Medion's part B and part C and Synbios's bridge scene keep their own triggers in whichever battle is on (slot 6 and slot 8).
- WP1 (the lead under the owner's rule of 20 Nov 2026, "music and sound changes after the specified line are cut too";
  this file: "staging, music and sound go"): part C's unseen stretch requests neither its music nor its sound effects
  (X1EV210 `f_0605F300`: 0x16, 0x218, 0x22E, 0xF0, 0x246, 0x270, 0xF1 and 0x19 under `!ff`): the battle's song plays on, no
  effects in the black.
- Emblems: none (`EMB_FALL_QUIET`, W2 to switch 28).
- The retry is main's: B10 lost while B15 waits (W4 done, no end) arms the retry switch; B15 lost plays the waterfall again
  from W1; the alternation's bits need no clearing (X039 clears them before each move, and W4's bit arms them).
- Tests: `emu/sync_switch_test.py` (A2 not armed before W4; three rounds each way; a stale bit holds the move; E1 from B10's
  round; E1' from B15's round, then E2'); `emu/sync_run.py` (each alternation switch checked as a switch; per switch the black
  frames and the frames from the round's end to the other battle lit; `--first-win BANK:ROW:N` picks the battle won first,
  SYNTHETIC; the triggers' first rises with the round and the waiting record).

### The waterfall's restart, Egress and old saves (22 Dec 2026, wfp3: phase 3 of the owner's order)

The owner's answers (`Work/incoming/open_questions_2026-11-14/answers_123.md`, `answers_124.md`): WO3 "B)" (a leader falls
while both battles are on: both battles start again from the start of the alternation, both forces healed), WO4r "A)" (the
scenes inside the battles play again at their triggers), WO5r "A)" (a fall before the ambush is the game's own defeat),
WO6 "A)" (Egress or the Angel Wing during the alternation), WO9 "A)" (saves made inside the old waterfall load and play on).

**The restart copy** (`split.h` `SPLIT_RST`, 0x06001640-0x06001C7F, 1,600 bytes after the second place): B15 as it stands
right after the ambush's tail. X1BTL115's slot 6, at B15's resume after W4 (the tail and the walk of Edmund's men home),
calls `sync_rst_take` (sync_fall.h): X039's capture as at a cut (`split_arm`, `x039_split_cut`: into the home, free since
B15's record was applied, or the second place), copied to `SPLIT_RST`, and the place it went to cleared again. The place
was taken after a read watch (`emu/ram_watch.py`, the result in `WorkingFiles/decomp/wfp3/results/ram_watch.txt` and
`ram_watch2.txt`): in an S1 battle (B15, 12,000 frames AI-led with combat scenes) and an S2 battle (B10, 20,000 frames), a
battle-map menu and save in each, a save loaded from the title and a town (Dusty Church, 8,000 frames), nothing of the game
wrote, read or ran there; the BIOS uses it at power-on only (frames 0-690 of a boot: its own clear, code and reads, before
the game's first code), when no game exists. Saved since 22 Dec 2026 (wfw1, the owner's WX3 A: below, "The waterfall's
song, saves, forces and cache"); cleared at every new game, carry-over and load without the file's copy (the layer: banks.c
`bank_new_game_arm`, `bank_after_load`; `su_cont`; x002.c until 22 Dec 2026, when X002 had no room left).

**The restart** (`sync_fall_retry`, sync_fall.h; X1BTL115 slot 10 with other 2, X1BTL210 slot 10 with other 1, while W4 is
done and no end is, as before): no done bit changes; the home takes the restart copy (none: the home cleared, below); the
second place and the arming byte cleared (B10's record dropped: B10 from its start); S2's resume point 16.0 (the retry's
hold, now W4's target: `switch_table.py` checks it); the restart's mark, the retry's own (`SYNC_FALL_RETRY` + 1, 54).
- Synbios falls: X007's own defeat ("has fallen", the keys at 1 HP, half the gold, the living healed), S1's defeat exit
  (Vagabond 98.6), the player's own way back to the bridge; B15 comes back from the copy.
- Medion falls: the same defeat; B10's hook also arms the retry switch (`sync_fall_arm`: its bit cleared, its arming bit set),
  so the defeat exit 16 -> 93 goes into S1 at its resume point (20.1: B15 from the copy), S2 held at 16.0.
- B15's next set-up (slot 16, X007's map set-up, after the copy was laid over it) takes the mark and calls
  `sync_restart_forces`: both forces (1 and 2) restored as a battle's end restores the controlled one (X002 export 65: the
  living to their maximum HP and MP, the statuses cleared). This is the ONE function of what the forces keep (the owner's
  WX4 A, checked by wfw1 on 22 Dec 2026: each force keeps its EXP, levels and items, the fallen leader's force loses half its
  gold by X007's own defeat, both forces healed).
- The alternation goes on: B15's round end (A1) into S2 at 16.0, B10 fresh (no record of it: its deployment), and so on.
- The scenes inside the battles (WO4r A): B15's bridge scene by the copy's flags (0x280 set, 0x281 / 0x282 clear as after the
  ambush); B10's parts B and C by its fresh start (flags 0x200-0x2FF cleared by X002 at the scene; 0x855 / 0x856 cleared by
  X1BTL210's new slot 18, at a fresh start in the Synchronology, as the original's slots 10 and 11 clear them).
- B15 lost after B10 was won (E1's bit): B15 again whole, the records cleared (round 48 WF4 "B)", unchanged).
- **A save made while both battles are on** (the owner's WX3 A, wfw1, 22 Dec 2026): the copy is saved with the record, so a
  fall after loading it restarts as above. A file saved before that date (its continuation block version 1) has no copy: a
  fall after loading it clears the home and B15 starts from its beginning (its pre-battle scene as the game shows it after a
  defeat, the ambush whole: no cut, its bits are done), and the alternation goes on from B15's first round's end, B10 from
  its start.

**Egress or the Angel Wing** (WO6 A): no code. X007 takes its own path (result 62: slot 11, the force healed); that side goes
where the game sends it, and no switch fires outside the two battles (the alternation fires only at a round's end inside
them), so the other battle waits in the home. Going back in, the battle's id is not the home's record's: it starts fresh
(B15 from its beginning, with the ambush whole; B10 from its start, slot 18 clearing parts B and C), and its round ends go
on alternating with the waiting battle (from its record).

**A fall before the ambush** (WO5r A): W4 not done, so the hooks do nothing: the game's own defeat, W1 and W2 staying done.

**Old saves** (WO9 A; `sync_old_s1`, `sync_old_s2` in sync_fall.h, called by the battles' slot 16 at the set-up after a load;
each test fails once it has run, and none holds in this order's own play):
- R7 saves, and R8 saves made before R8's switch 24, inside B15 before the ambush (done bit 22 set, 23 not, flag 0x280 clear):
  W1 and W2 counted as played, and `SYNC_OLD_PARTA` (done bit 63, no switch's: `switch_table.py` checks it is past every
  switch's and below the chapters'). The ambush's cut W3 then goes into S2's part A, which X1EV210 shows whole (bit 63 taken:
  no fast-forward of its first half; Edmund still hidden and Zero's 0x96A still out, as in the Synchronology), then W4 and
  the alternation. An R7 save made after the ambush (0x280 set) is left as phase 1 built it: B15 alone to its end.
  The emblem: W3's has none here (`EMB_FALL_QUIET` from W2's bit on), as in this order's own play.
- R8 saves made after R8's switch 24 (its bits 23-27 named other switches: 24 Synbios's cut at "flanked", 25 part C's cut,
  26 the bridge's cut, 27 B10 won):
  - in B10 after R8's switch 24 (bit 23, not 24; B15 waiting at "flanked", where W3 cuts it): W2-W4 counted (both battles on)
    and W3's mark (the ambush's tail due at B15's resume, which then takes the restart copy);
  - in B15 after R8's switch 25 (bits 23-24, not 25; B10's record in the home): W3 and W4 counted, S2's resume point 16.0, the
    mark cleared; B10 comes back from its record (part C plays from 0x918 when its trigger is reached again);
  - in B10 after R8's switch 26 (bits 23-25, not 26): W4 counted, the mark cleared;
  - in B15 after R8's switch 27 (bit 26, no end, S2 at 103.1): E1's bit (B10 won).
  For these (their B15 not resumed after the tail in this order) a fall finds no copy: B15 from its start (as a file saved
  before WX3 A, above).

**Tests:** `emu/sync_switch_test.py` (the retry section: W4, A1, B10's hook as the C makes it, the retry switch into S1 at B15,
S2 held at 16.0, the bits kept, the mark kept for slot 16, A1 into S2 at B10's start; twice); `emu/sync_run.py` (the restart
copy watched; a RESTART row: the home against the copy, the second place, the arming byte, S2's resume, the bits; the set-up:
both forces' living at their maxima; the split watch compares B15's application with the copy; the triggers logged again;
`--force-loss BANK:ROW:FRAMES:NALT`, `--egress BANK:ROW:N`, `--old-save FRAMES`, `--end-after N`; pictures of the fall, the
restart's and the return's first lit frames); `emu/ram_watch.py` (the read watch).

### Faster switches without the cartridge (22 Dec 2026, wfp5: phase 5 of the owner's order)

Engine work for the waterfall's switches only, from wfx1's study (`Work/runs/agents/2026-12-22_wfx1_handover.md`): what is read
and when changes, nothing shown or played. `decomp/include/sync_fast.h`; each of its macros is 0 (no code) without BANK_SYNC, so
every other build's objects are main's. Not the PC's (its reads take no time; T-PC1 is the PC's own). Each trick is its own
commit.

**The W1 fix** (wfx1 2.3): at W1 (S1 78 redirected into S2 102.1, the waterfall's only switch with the switch emblem) X002
read the next scene's files ahead (`x002_scene_files` mode 0: the scene file, its text bank and its sheet, into the CD block's
buffer) before the emblem's own reads (the overlay's code, its picture, tone bank and sequence). The emblem's reads waited
behind the read-ahead and then pushed it out of the CD block's buffer (S2 102's sheet is 166-175 sectors), so the three files
were read a second time after the emblem: about 120 frames of black. The fix has no byte in X002 (the lead's Q4 A, wfp6, 22 Dec
2026; wfp5's first form, a test in X002, did not fit: X002 is full with the Synchronology):
- the layer, as W1's switch fires (banks.c `bank_transition`: the switch whose done bit is `SYNC_FALL_FIRST`, 23), writes X002's
  own mark of a scene read ahead: PREFETCHED (0x0603665C) = the new scene, flag 0x107 set. X002's mode 0 (`if (!flag 0x107)
  PREFETCHED = -1; if (PREFETCHED == scene) return 0;`) then returns at once, as for a scene it read ahead itself;
- the emblem overlay, once its own reads are done (emblem.c `ahead`: W1's done bit on, W2's off; after `file_idle` on its own
  file), sets PREFETCHED to -1 and calls X002's export 1 mode 0, so the read-ahead streams during its picture's fade-in and
  display, and X002's mode 3 finds the three files in the CD block's buffer.
Only where the emblem is built (`sync_fast.h` `SYNC_W1_ON`: BANK_SYNC, OPT_SYNC_EMBLEM, EMBLEM_FILE; the layer is compiled with
the last two since wfp6, `banks_build.py` layer): without the emblem nothing would read ahead in its place. A W1 whose emblem
does not show (its picture missing) loads the three files without a read-ahead: time only. Its cost (wfp6's fit checks, ALL
with the Synchronology, the owner's plan with and without the developer options, with and without the cartridge): the layer
15,500 -> 15,552 of 15,600 bytes (48 left), the emblem overlay 2,952 -> 3,008 of 3,968; no module's room changes.
Measured (wfp6, 22 Dec 2026; SYNTHETIC: the test driver to S1 78, then sync_run AI-led with --switch-black, B15 won first;
before = sync-order-4's 709e29ad, after = sync-order-5's 2e81b43e): W1's black from the done bit to the scene lit 729 -> 420
frames (309 saved, 5.2 s), the done bit to the scene lit 841 -> 550 (291 saved); the emblem's first lit frame 294 -> 114
frames after the done bit. Both of A's plays (B15 won first and B10 won first) show the same W1 numbers.

**No X012 read at W3's cut** (wfx1 T8): X1BTL115's ambush cut (W3, its slot 17) ended its cutscene with X002's export 69,
which reads X012 back over the cutscene module X022 at 0x06070000 (24 sectors, about 27 frames). Nothing calls X012 before the
battle ends there (61), and the switch's scene load reads a module set over that place again (the bank changed; S2's field
scene: X022). The cut now calls only X022's own end (its export 2, 0x06070018, which export 69 calls first). The arrived
units' spawn (`x007_unit_appear`) and X007's end of the battle call X007, X005, X003 and 1ST only. The other cuts that arm a
record (B3's, `sync_rst_take`, `x039_split_alt`) have no cutscene end to drop.
Measured with the W1 fix's runs: W3's black from the done bit is 752 frames before and after (the read was before the done
bit); from the ambush's trigger (0x280) to the done bit 591 frames before, 605 after, inside the spread of the driver's text
timing (the cutscene's lines are pressed on by the driver). The saving (about 27 frames, wfx1) is not shown by these runs.

**X011, X012 and X015 not read again at the alternation's switches (T4a; wfx1 2.5): not kept, it does not fit.** An
alternation switch reads the battle set again (X002 x002_main: the bank changed, `set` -1), but X011, X012 and X015 are the
same files in both banks and mostly still right in RAM after a battle (wfx1: X011 and X012 0 bytes differ, X015 0-7). T4a
would queue X002's battle set through a check that leaves such a file unread when its bytes in RAM have the file's Fletcher
pair. Measured with the builder's fit check (wfp6, 22 Dec 2026), ALL with the Synchronology, the owner's plan and the
developer options, without and with the cartridge (the same result both times):
- **wfp5's form in X039** (`x039_mod_load` 148 bytes pinned at 0x060C68A8, `x039_mod_sums` 28 at 0x060C693C, X002's call
  +4 bytes; on the branch sync-order-5-t4a-x039, fb2a7e43; the lead's revised Q4 step 2): neither module relinks.
  - X039: "the functions still to place need 21434 bytes and the free parts hold 21428": 6 over. Its 382 spare bytes at
    sync-order-4's 8f234fa2 (wfi1_fith3) are gaps between the relinked functions; the two pins take 176 bytes inside the
    largest gap and the functions that filled it no longer fit in the others.
  - X002: its last function (12 bytes) finds no free part: 8 bytes left in all, the largest part 8. X002's 56 spare bytes are
    gaps too; the 4 bytes of x002_main moved the layout, and the relaxed sizes grew (calls farther apart: bsr becomes jsr):
    48 bytes in all.
- **The slim form in the layer** (the lead's first Q4 B: X011 and X012 only, the sums in the bank head at +84, the retired
  stub `bank_cd_stall`'s slot as the entry; sync-order-5-t4a, 12eb6da4): `bank_mod_load` is 136 bytes of C and the layer
  has 48 left after the W1 fix (15,552 of 15,600 bytes, wfp6_Afdn), so 88 over (a local link with the layer's flags: 15,688
  bytes). It also needs X002's +4 bytes for the call, which X002 cannot take (above).
Its estimated saving (wfx1 2.5, Beetle): 41 frames at each S2 -> S1 and 43 at each S1 -> S2 switch of the alternation
(wfp6's B15-first play: 5 A1 and 4-5 A2 switches before the first win). S1's own copies of X011, X012 and X015 hold the
root's bytes (wfp6's image check), so the sums would hold in both banks.
The bank files' head is unchanged (84 bytes): no format change for SF3PC's installer. What would make room is for the lead:
see wfp6's handover (`Work/runs/agents/2026-12-22_wfp6_handover.md`).

**Not built in phase 5:**
- **T7 (COMMON1.SEQ not read again while sound RAM holds it):** 1ST reads a SEQ group only when the group asked for differs
  from the one loaded (`SND_GROUP`, 0x0602831C). Whether the alternation's switches read COMMON1.SEQ at all is measured by
  `emu/sync_run.py --switch-black` (its SEQ group column: a change is a read); code only if that shows a read of the group
  already loaded.
- **T3 (one streaming read for the map sprite parts):** the parts (CBPnn.CHP, 7-12 sectors each) are separate files, already
  next to each other on the disc (wfx1's reads: 1-2 frames between them, each at the drive's 80 ms floor). One read over them
  would take the whole span, other files included, and the parts are written one under the other in VDP1 RAM by 1ST's
  queue: a change of 1ST's queue for about 22 frames of command gaps.
  The lead (22 Dec 2026, Q2): left out.
- **T5 (a disc zone per battle):** at the alternation's switches the battle's files are already read in order, close together
  (wfx1's B10 reload: 20 reads, 1-6 frames between them); the time above the drive's 80 ms floor is about 30 frames on the
  S1 -> S2 side and 66 on the S2 -> S1 side, in the battle's own files (X1, X5, the sheet, X007, the CBP group's first part,
  _SK0000, X019). A zone means second copies with the bank's directory pointing at them, so every other battle of that bank
  reads the copies too (the S2 zone's lesson: 1.03 s more seeks elsewhere). For the lead, measured on phase 5's reads.
  The lead (22 Dec 2026, Q1): not built. The copies would make the bank's other battles seek further, and battle loads are
  protected (load times first; battle and exploration loads must not slow).

### The waterfall's song, saves, forces and cache (22 Dec 2026, wfw1: the owner's WP2 B + WP2r A, WX3 A, WX4 A, WX1 A)

**The song (WP2 "B)", "in this Waterfall case they have the same track"; WP2r: "both play 0x19 while both battles are on").**
B15 plays 0x19 (`data/music/battle_music.csv` S1 row 15, scene 20) and B10 its row's song (S2 row 10, scene 16: 0x19, or 0x43
with Revised Soundtrack). 1ST's `s1st_sound` drops a music request of the song already playing (`SND_CUR(0)`, 0x06023850),
so the switches keep 0x19 playing without Revised Soundtrack (wfp6's runs: "music unchanged; SEQ group 10 kept"). With it, B10's
set-up asked for 0x43 at every switch into B10 and for 0x19 back. Now (1st.c `SYNC_SONG`, BANK_SYNC builds only): while both
battles are on (the Synchronology, S2 active in scene 16, W4 done, `SYNC_FALL_END1` not), a request of B10's own row song is a
request of 0x19, so the song playing goes on through every switch (no stop, no new start: the switch's own commands 0xFB and
0xFE stop sound slots 2 and 1, not the music's 0), and a Continue into B10 during the alternation starts 0x19. Outside the
alternation nothing changes: B10 fought alone after B15 is won (E1') and B10 in Scenario 2 on its own play its own song (0x43
with Revised Soundtrack). Other songs inside the battles (B15's arrivals 0x13 / 0x17 / 0x16) are left as they are: a switch
made while one of them plays starts 0x19 in the other battle. Not the PC's concern beyond the shared C (the same code).

**The restart point in a save (WX3 "A)").** `SAVE_FORMAT.md` 11.1.2 and 11.5.4: the continuation block's version 2 holds the
restart copy after the record (3,204 bytes), put back on a Continue, so a fall after loading a save made during the alternation
restarts both battles as WO3 B. The Synchronology's file is then 24,732 bytes with the owner's plan (25,472 with the Skill Tree
and Extended Items), over X032's 24,344-byte buffer: those builds move the file menu's list memory into the chapter sector and
have room for 26,428 bytes; the builder says so on the page (`msg.plan.save_large_layout`) and refuses a plan whose save is
larger (`msg.plan.storage_buffer`, `msg.plan.trackers_buffer`). No cartridge needed; saves stay uncompressed.

**The forces after a fall (WX4 "A)": the game's own defeat rule).** Checked in the C: X007's `done:` (the leader fallen, result
2) shows "has fallen", sets the keys (0, 20, 7, 31) at 1 HP if down, halves the live gold (`*(s32 *)(GS + 12) /= 2`: the active
force's, the fallen leader's; the other force's gold is in its store in the layer and is not touched) and heals the living
(X002 export 65, flag 0x10B clear). `sync_restart_forces` (sync_fall.h, B15's slot 16 at the restart's set-up) heals the living
of both forces the same way. Nothing takes EXP, levels or items (neither the record nor the copy holds them). A member down
when the copy was taken (B15 before the alternation) stays down in B15 at the restart, as the battle had it then. The code
already did this (wfp3); comments updated; `emu/sync_run.py` logs both forces' gold at the forced fall and after the restart
(GOLD lines; the check: the fallen force's halved, the other's unchanged).

**The read cache keeps both battles (WX1 "A)", wfx1's T1; with the 4 MB cartridge and RAMCART_CACHE).** `ramcart_cache.h`
`RC_KEEP` (header word 0x4C): X007's `x007_split_alt` writes 1 at an alternation switch's cut (the other battle's reads to come
are marked kept, whether read from the disc or served from the cache), 2 in a battle of the alternation (kept entries held,
nothing more marked), 0 in any other battle or after one of the two is won (released). While it is not 0 the ring never writes
over a kept entry (the write point steps past kept data, their slots are skipped), so from each battle's second visit on a
switch reads that battle's files from the cartridge. Nothing is read in the background. Kept: about 2.2 MB (wfx1); the ring is
3.68 MB (0x22442000-0x227F0000; 80 KB less with Extended Characters), so about 1.5 MB stays for every other read while both
battles are on. The marks stay after the alternation until the next battle's first turn (a field stretch, or a soft reset
or another game loaded before any battle). Extended Items' item pictures (XQ1 A, its step 5, not built) take cache room sized
by the builder: the ring's end moves down, the kept files stay the same, so the rest shrinks by that room. Measured in the
wfw1 handover (`Work/runs/agents/2026-12-22_wfw1_handover.md`): the switches' black and the combat loads during the alternation
with the cartridge, before and after.
