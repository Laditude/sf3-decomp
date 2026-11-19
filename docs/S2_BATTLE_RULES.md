# S2 battle-id special cases vs the S3 engine (static analysis, 12 Oct 2026)

**Status in Definitive S2 (16 Nov 2026; S2 on S3's engine through the scenario layer):** A is done, at port time
(section 5, verified in game); B, C, D and E's mode 2 (battles 68 and 77) are done in the engine (section 7, checked
against the S2 disc in game); battle 69 follows the user's decision of 16 Nov 2026 (section 8: E's mode 7, H, I and S2's
losing rule done; F, G, J and K not needed on S3's engine; the second force's choice by the user's answers of the same
day and of 17 Nov: force 1's reserve, Fynnding then Eldar as S2, the rest lowest level first with a promotion counted
as 11 levels, eight places, S2's stand-ins for the rest). Before that
(below, kept as written): B-J were not done; K is not needed (the column "Definitive S2" in section 2; the sizes in
section 6). SF3X's `cart/rules.c` (the build-43 notes below, PORT_S2.md's build 26) is SF3X's own code and is in no
SF3Sync build. What the layer has that comes near: S1's front-mode-2 rules (`BANK_BT_S1_RULES`, banks.h: X012
`x012_deploy_members` deploys table 4 from the controlled force's benched members, S1's battle 28; the layer's
`bank_sheet_members` loads the whole force's sprite sets in mode 2), which S2's battle 68 needs in S2's own form (B: S2
takes the force of the first non-empty table, 0x06075EFC, not +0x102; E), and the slot-40 defaults (`BANK_BT_SLOTS_40`:
X012's hooks 41, 43 and 44 give S3's default answers), where battle 69 needs its own (G, H). Checked by a search of the
layer (decomp/s3/banks.c, banks.h), X007's, X012's and X013's C, and S2's scene C (x1btl228.c, x1btl229.c, x1btl237.c:
S2's own scene code, none of the engine's rules) for the battle ids, +0x103 and the sites below.

**Battle 69 on S3's engine (SF3X build 43, cart/rules.c):** E7 (sprite sets: the S1 characters in
force 1 list as active members of the played force during the original preload), H (X012 0x06075AC0,
six literals: a unit maps to the stand-in whose +8 names it, S2's rule), I (X012 0x0607792C, literal
0x06073558: no Soul Steal, level 4 cast as 3, for ids 0-19) and the after-action check counting only
units on the player's side (S3's rule, `deployed` in rules.c). G is not needed: S3's list function
scans force-list mode 4 (everyone deployed, any force), which includes the guests. The scene's guest
choice takes force 1 active or benched (port patch at X1BTL229 0x06061876; S2 wanted value 9). AI vs
AI in Beetle: S1's Cybel, Grace, Masqurin and Eldar fight Medion's force, 21 combat scenes, no fault.
After the battle (the owner): the S1 characters keep their EXP; the living get HP and MP back, the fallen
stay down and are revived at a church as usual. X007's end-of-battle heal (X002 65, literal
0x0605B014) is hooked: in battle 69 the scene's guests (flag byte 0x50 count, ids from 0x51) count as
members of the played force for a second heal, then their force values come back and their battle
fields (+0x96..+0x99) are cleared. Still open: whether the S1 characters' level-ups show during the
battle (hands-on), and the scene's own +0x2C swap (it restores it itself).

**Other S2 rules (build 43):** M1 done: S3's snapshot effect immunity for ids 0x91, 0xA2, 0xA6, 0xB9,
0xBB and 0xA4 (S3's bosses) is undone in banks 1 and 2 (`x013_snapshot` keeps those monsters' +0x9A
high nibble as it was; S1's and S2's X013 have no such rule, the PD's has S3's). M7 done (the Kraken
fix, at port time). M3 moot (Fiale only as an inert actor). M5 moot (build 46 check): S3's Melinda
check (0x76, X013 0x060834EA / 0x060845D6) only changes which defeat message a unit with +0x46 = 1 gets
(0x8C5 "{name} is broken..." instead of 0x8C4 "is utterly destroyed!"); S2's Masked Monk 0x76 has
+0x46 = 0 in its record, so it gets S2's message either way. M6 left as noted (cosmetic): S2's X014
0x0608D6DC (callers 0x0608D828, 0x0608D97C) returns a per-unit pair for the combat scene next to the
0x3DE-0x3E5 ids (likely a voice or cut-in clip): units 14 and 38 a random entry of 9 / 6 from
0x06098EC4, monster 0xA3 Hedva the fixed 0x1333 (0x06098F00); S3's X014 has no such function, so
Hedva's combat in battle 212 lacks it.

Method: a register-tracking scan of every S2 and S3 module (Work/S2, Work/S3, linear sweep so
jump-table code is included) for loads of game state +0x18 (battle id), +0x10 (scene), +0x103 and
their compares; pairs by `moddiff.compare` (S2 → S3 function). No accessor functions exist: every
reader loads 0x0602A054 itself. (Research scripts were not kept in the repository.)

## 1. S2 scene table (X002 +0x4BD8, 206 rows; table pointer slot X002 0x0602F8B8)

- Battle ids 41–79 (39 rows, scene rows 7–45). **Id 80 does not occur.** No id is used by two rows.
- One X1 file serves several ids: **X1BTL230 = ids 70–76** (rows 36–42, LVD_A.MPD) and
  **X1BTL237 = ids 77–79** (rows 43–45, LVD_B.MPD; 78/79 use CHR XBTL230 and music 50).
- 16 rows with battle id 0 use battle-map X1 files (event scenes, not battles): X1BTL42, 43, 45,
  X1HASBTL, X1BTL47, 49, 51A, 51B, 52, 53, 54, 56, X1ELBTL, X1BTL63, X1BTL65 (rows 173 *and* 175),
  X1AT_BTL, X1ATBTL2 (rows 74–189).
- **Column 6 (row +12, the "?" column) is copied to game state +0x103 (multi-front mode)** by the
  scene loader (S2 X002 0x0602C4BC, S3 X002 0x0602CB5E). This is the writer ENGINE_NOTES lists as
  unknown. S2 values: 1 for ids 43, 49, 51, 54, 57, 58, 62, 64, 66, 67; **2 for id 68; 7 for id 69**;
  0 elsewhere. S3 uses only 0, 1, 3 (id 108), 4 (ids 104, 107, 110–119).

## 2. S2 special cases (all in X012/X013/X007; none in 1ST, X002, X006, X011, X014, X015, X017, X019, X022, X031, X033)

| # | S2 site | Id(s) / scene | What it does | S3 engine | Definitive S2 (16 Nov 2026) |
|---|---|---|---|---|---|
| A | X012 0x06075354 (init monster record), 0x06075372 | **71–76** (X1BTL230) | `id−71 ≤ 5`: placement monster **23 → byte table 0x0607BA11[id]** = 48, 17, 45, 104, 44, 18 and **19 → 0x0607BA19[id]** = 22, 151, 17, 29, 114, 30 (ids 71..76). Battle 70 keeps 23/19. X1BTL230's table has one 23 and twelve 19. (SF3Tools S2 names: Zombie/Scaven → Succubus/Skeleton, Hellhound/Scissor Crab, Harpy/Hellhound, Queen Worm/Hydra, Wyvern/Blood Born, Cerberus/Minotaur; name mapping unverified.) | **Missing** (S3 0x0607534C has no check). Without it 71–76 replay battle 70's monsters. | **Done at port time**: rows 37-42 play their own copies of X1BTL230 with the swaps applied (section 5) |
| B | X012 0x06074BC4 (deploy, S3 export 8 0x06074CD0), check at 0x06074C1C–0x06074C4E | **68** (X1BTL228) | When +0x103 = 2 and deploying table 4: table 4 takes force members that are **benched** (nibble bit 8) **and** whose force (nibble&7) = first non-empty table index (0x06075EFC → 2). Normal rule: not benched and `table & (nibble&7)`. X1BTL228 benches char 29 as force 2 (X002 0x0602A108(116, 10)). | **Missing** (S3: not benched and nibble&7 == table; no id check). | **Done** (16 Nov 2026, X012 `x012_deploy_members`; section 7) |
| C | X012 0x060755E8 (place unit; S3 0x060755A0), 0x0607564A–0x0607567C | **68**, only while +0x101 = 2 | Units placed from a spawn point (slot +13 bit 7; X1BTL228 table 2 has four, mode 0x84) go to **(37, 24)**; after round 9 (+0x11F > 9) y = 4·round − 16. | **Missing.** S3's slot has ids 99 (use slot x/y) and 90 instead. | **Done** (X012 `x012_place_unit`; section 7) |
| D | X012 unit/reinforcement loop 0x06076974 (S3 0x06076968): case 1 at 0x06076AB0, cases 4–6 at 0x06076C24 | **68 (while +0x101 = 2) and 77** (X1BTL237) | Reinforcement mode (slot +13 & 0x7F) 1 = respawn when dead, 4–6 = scene stub 0x108 decides. Normally a countdown in unit record +0 must reach 0. In 68/77 the countdown is skipped: the unit returns unless record +6 == round counter (+0x11F), then record +6 := 0xFF. X1BTL237 has four mode-1 slots; X1BTL228 four mode-4 slots. Record +6 is written by the battle files' own hooks 27 (0xFF) and 31 (the round a fallen unit is found; section 7). | **Missing** (S3 case 1: countdown, plus a >109 check on record +5). | **Done** (X012 `x012_reinforcements`; section 7) |
| E | X007 0x06054D6E (battle sprite-set list), switch on +0x103 | **68 (=2), 69 (=7)** via column 6 | 0/1: list mode 1 (active). **2: mode 0 (whole force incl. benched)**. 3–6: +0x101 \| 0x1000. **7: mode 1 + mode 2 with +0x102 temporarily 1 (force 1 benched: the S1 characters battle 69 can field)**. | **Missing**: S3 0x06054A80 handles 0/1, 3, 4 (mode 1 + stub 0x1F8); 2 and 7 fall through with count 0 (r11 = 0 at 0x06054A44): no party sprite sets are loaded. | **Done**: mode 2 (the layer's `bank_sheet_members`, section 7), mode 7 (X007 `x007_sheets_load`, section 8) |
| F | X007 0x060571BE / 0x06057200 (front change each round, flag 0x22D) | 69 (=7) via column 6 | +0x103 1–2: +0x101 alternates 4 ↔ +0x102. **> 2: +0x101 rotates 1→2→3→1.** | 1–2 same. 3 rotates via X002 0x0602BB1C. **7 does not rotate.** | **Not needed** (16 Nov 2026): S2 rotates only under flag 0x22D, which nothing sets in battle 69 (section 8) |
| G | X012 0x06074640 (list units by side/group; S3 0x060747EC), 0x06074726 | **69** (X1BTL229) | Also scans units 0x84–0x8A: the byte at record +8 is a linked character id; adds that character if group/HP/on-field/side match. | **Replaced by scene stub 0x1EC** (S3 0x0607480E). SF3X bstub gives −1 (default) in bank 2: missing. | **Not needed**: S3's list takes force-list mode 4 (every character on the field), which holds the fielded S1 characters (checked, section 8; S2 lists them twice) |
| H | X012 0x06075870 (find slot of unit; S3 0x06075818), 0x0607587C; X012 0x06075B1C (unit → table index; S3 0x06075AC0, export at 0x06070318), 0x06075B28; mapper 0x060760E0 (S2 only) | **69** | Maps a character id to its stand-in unit 0x84–0x8A (the one whose record +8 = character), unless the unit has a side and is > 127. | find_slot: **replaced by stub 0x210** (default = unchanged) → missing. 0x06075AC0 (called by place unit, export, 0x06075D4E…): **no hook point at all**. | **Done** (X012 `x012_slot` at hook 44's place, `x012_home_table`; section 8) |
| I | X012 0x06077930 (usable spells; S3 0x0607792C), 0x060779D4, 0x060779FE | **69**, unit id ≤ 19 (S1 characters) | Drops spell 5 (Soul Steal) and lists level-4 spells as level 3. | **Missing.** | **Done** (X012 `x012_unit_spells`; section 8) |
| J | X013 0x060802DC (battle-start unit snapshot; S3 0x0608030C), 0x060802EE | **69** | Count = event-flag byte 0x50 (flag 0x280), ids = bytes 0x51… (flags 0x288 + 8i, read by X002 0x0602A0C0). Those units take snapshot slots 14+ ahead of monsters (table 0x06086E94: id, HP, MP, stats). X1BTL229 writes these bytes itself (X002 0x0602A0CC ×2). Purpose inferred: results/EXP tracking for the S1 guests. | **Missing** (S3: slots 14+ = monsters only). | **Not needed**: S3's snapshot covers all 60 characters (section 8) |
| K | X013 0x06083DCC (eligible specials, S2-only function), 0x06083E00 | **69**, unit ≤ 19 | An S1 character with side ≠ 0 still uses the weapon-slot specials path, not the monster path. | **Not needed**: S3 0x060839D4 decides by id (≤ 59 = character). | Not needed |

Generic reads, identical in both engines: X006 0x06046162 (S3 0x0604575A, "in battle?"), X007 0x0605AFEA/
0x0605B002 (S3 0x0605AF3A: +0x120 + (id & 0x7F) = rounds taken, flag 0x380 + (id & 0x7F)). Scene number
(+0x10) is read only by X002 (scene loader, generic), X008 and X018 (debug display): **no
scene-number special cases**.

## 3. S3 special cases (none fire for S2 ids 41–79)
X012 0x0607309C/0x06076D30 (101), 0x060735C2 (100), 0x06075608 (99), 0x06075664/0x06076DA2 (90),
0x06075F14/0x06075F94/0x06076AFC (> 109); X013 0x060800D8 (103); X019 0x060A0054 (98), 0x060A0182/
0x060A01D0/0x060A04E4/0x060A0AF0/0x060A0D82 (108); X002 0x0602B934 (> 93, only when +0x102 = 3).
Result bytes and won flags (& 0x7F) don't collide between 41–79 and 81–119.

## 4. Hooks the port needs (bank 2)
1. **A** (71–76 monster swap): hook S3 X012 0x0607534C or rewrite at port time (the battle's own table
   cannot, because 70–76 share X1BTL230: give 71–76 their own retargeted copies of X1BTL230 with the
   swapped ids, which avoids a hook). **Done at port time** (section 5).
2. **B, C, D, E (68)**: deploy table 4 from benched force-2 members; spawn point (37,24)/moving y;
   countdown bypass for modes 1/4–6; X007 sprite list for +0x103 = 2 (mode 0). Column 6 = 2 can stay
   (S3 alternates fronts the same way).
3. **D (77)**: the respawn rule (one id, one hook site pair).
4. **E–J (69)**: either port S2's stand-in scheme (stubs 0x1EC and 0x210 in bank 2 for id 69, a hook on
   S3 0x06075AC0, spell filter I, snapshot list J, sprite list E, rotation F for +0x103 = 7), or, as
   S1_S2_GAPS suggests, make the S1 characters real force-1 members and use S3's multi-force mode
   (column 6 = 3). Then G, H, J lose their purpose; I (spell filter) and E's sprite loading still
   need checking. Unverified: the exact roles of record +6/+8 and who sets them (scene code is the
   likely writer).

## 5. Case A, the Ruins: done at port time (checked 16 Nov 2026)

**S2's rule, from the disc.** S2's X012 0x06075354 (a monster record's init, unit > 127; the JP Rev A and the translated
discs' X012 are the same file): while the battle id (+0x18) is 71-76 (`id - 71 <= 5`, unsigned), monster 23 becomes
the byte at 0x0607BA11 + id and monster 19 the byte at 0x0607BA19 + id. Read from the disc:

| Floor (battle) | Row | 23 (unit 0x80, one) becomes | 19 (units 0x81-0x8C, twelve) become |
|---|---|---|---|
| 230 (70) | 36 | 23 Zombie (no swap) | 19 Scaven (no swap) |
| 231 (71) | 37 | 48 (0x30) Succubus | 22 (0x16) Skeleton |
| 232 (72) | 38 | 17 (0x11) Hell Hound | 151 (0x97) Scissor Crab |
| 233 (73) | 39 | 45 (0x2D) Harpy | 17 (0x11) Hell Hound |
| 234 (74) | 40 | 104 (0x68) Queen Worm | 29 (0x1D) Hydra |
| 235 (75) | 41 | 44 (0x2C) Wyvern | 114 (0x72) Blood Born |
| 236 (76) | 42 | 18 (0x12) Cerberus | 30 (0x1E) Minotaur |

The names are S2's own monster table's (Work/data/S2/monsters.csv), and the doc's SF3Tools names above were right. The
swap is in S2's monster init, so it applies to any monster made with id 23 or 19 in those battles; X1BTL230 makes them
only from its placement table 2 (one 23 and twelve 19; no extra sets, no monster made by id in its code), so swapping
the table's ids gives the same records. X1BTL230's own code (library 0x060608E8) then raises the 13 monsters' levels
by the battle id - 66 and recomputes them (ENGINE_NOTES, the ruins), on both engines alike.

**How Definitive S2 does it (no engine hook).** `tools/port/port_scenes.py` (`SOURCES['S2']['monster_swaps']` =
(71, 76, ((23, 0x0607BA11), (19, 0x0607BA19))), `swap_monsters`: the byte values read from the player's S2 X012) gives
scene rows 37-42 their own copies of X1BTL230 with the ids swapped in the placement tables' 13 slots (`_2V0025.BIN` to
`_2V002A.BIN`, report.txt "own copy"); row 36 (battle 70) keeps `_2S01B7.BIN`. The ids are S2's own: Definitive S2's
bank 2 reads S2's X019 rows by S2's ids (no translation of monster ids, no wide ids in the template). `scenes.py
port_files` names the copies X1BTL230_R37 to _R42, `scene_pipe` builds them as it builds X1BTL230 (the same library C;
the files differ only in the 13 slots' ids), and `banks_build.py image` puts them on the disc (`originals/index.json`;
s2x007: 196 S2 scene files built). This has been in the port since SF3X build 26 (PORT_S2.md) and came into SF3Sync with
the port; nothing new was needed in the engine, the layer, `banks_build.py` or the builder.

**Checked in Beetle (16 Nov 2026; scripts and states in Work/tmp/s2ruins, shots in Work/analysis/s2_ruins_2026-11-16).**
The monster records (units 0x80-0x8C: id +0x78, level +0x13, HP +0x82 / +0x10) after each floor's deploy, from a state
of each game's own play with the floor's scene row asked for from it (**SYNTHETIC**: the field's scene request, as
`bestiary_test.py --scene`; no native state reaches the Ruins: the user's S2 states end at scene 31):
- *S2 disc* (JP Rev A, S2's own engine; the user's state 21, scene 62 X12BAL): every floor as the table above, the
  levels raised by +4 ... +10 (230: Zombie 9, Scaven 7; 231: Succubus 13, Skeleton 12; 232: Hell Hound 17, Scissor Crab
  14; 233: Harpy 23, Hell Hound 18; 234: Queen Worm 33, Hydra 28; 235: Wyvern 32, Blood Born 31; 236: Cerberus 35,
  Minotaur 42), HP the rows' (26, 23; 28, 30; 52, 28; 220, 70; 80, 58; 75, 110).
- *Definitive S2* (image s2x007, `--cart 4mb`; the state after battle 201 of its own new game, `Work/tmp/rebuild/s2/
  b201_end.state`, the force AI-led through battle 201 by the harness): on every floor the 13 records equal the S2
  disc's in monster id, level and max HP (91 of 91), side 1, HP full, units 0x80-0x84 on table 2's field and 0x85-0x8C
  hidden (group 0x82), as on the disc. No fault on either engine. (The cells of 0x81-0x84 differ by a step or two:
  both dumps follow the first enemy phase, and the two forces differ.)
- *Floors played AI-led* (Definitive S2, s2x007, `--cart 4mb`; the force's two members on the field AI-led by the
  harness as `banks_s1test.battle_play` does, lockstep's auto input, faults from the image's own vectors,
  `crash_handlers.py`; **SYNTHETIC**: from the deploy states above, the force made stronger first, max HP and attack /
  defence / agility x3 or x4, levels 20, as levels could make them: Medion and his companion are level 2 after battle
  201, the floors' monsters 12-33): floor 231 (Succubus, 12 Skeletons) won in 11 rounds at frame 18,559 (x3), floor
  234 (Queen Worm, 12 Hydras) won in 12 rounds at frame 24,159 (x4), each with the won flag set and the game's own
  warp on to the next floor's row (38, 41); a third run of 231 from 2,400 frames after the deploy (x4) won in 13
  rounds and went on to 232, whose records after its deploy (reached by the game's warp, not a request) are Hell
  Hound 17 and twelve Scissor Crabs 14, as the S2 disc's. No fault in any run.

**The Bestiary** (`tools/data/bestiary.py --scenario S2`) takes the same swaps (`monster_swaps`, from the player's X012
and port_scenes' definition), so each floor lists its own monsters (BESTIARY.md).

**For later writers:** anything that takes a battle's monster types from the disc's placement tables by file must take
floors 71-76's own (the swaps, or the port's copies): `tools/data/monsters.py bank` (the wide ids' per-battle bank, not
wired for the scenario banks yet) would give battles 71-76 Zombie and Scaven from `X1BTL230.BIN` unless the floor's types
are added after `+`.

## 6. The rest (B-J): what each needs (estimates, 16 Nov 2026)

Sizes: S = a few lines of C behind the bank's S2 flag and one battle's test; M = some research first; L = several sites
and a long test. Room: the layer has 140 bytes left (15,460 of 15,600), so new code goes into the engine modules (X007,
X012, X013), whose Definitive S2 builds are relinked; X013 has the least room (with every switch on it already finds
none for all of them: tools/builder/data/codespace.json).
- **B** (68, deploy table 4 from benched members): S. `x012_deploy_members` already has S1's form of it (battle 28,
  force = +0x102); S2's takes the force of the first non-empty table (0x06075EFC). Test: battle 68.
- **C** (68, spawn point (37, 24), then y = 4 x round - 16 after round 9): S. X012's place-unit (S3 0x060755A0), while
  +0x101 = 2.
- **D** (68 and 77, the reinforcements' countdown bypass): M. X012's unit loop (S3 0x06076968) cases 1 and 4-6; who
  writes record +6 (the round a unit stays out) was not found in any module: the scene code (X1BTL228, X1BTL237) first.
- **E** (sprite sets: 68's mode 2 whole force, 69's mode 7): S. Mode 2 is S1's code in `bank_sheet_members` (a flag for
  S2 too, S2's list mode 0); mode 7 is mode 1 plus mode 2 with +0x102 at 1 for the call.
- **F** (69, the front rotation 1 -> 2 -> 3 for mode 7): S. X007 0x06057200.
- **G, H, I, J** (69, S2's final battle: S1's characters through the stand-ins 0x84-0x8A): L together. G: hook 41's
  answer for battle 69 (the list scan of record +8's linked characters), perhaps not needed (the build-43 note above); H: hook 44 and S3 0x06075AC0, which has no hook
  (X012's C, several callers); I: the spell list (S3 0x0607792C: no Soul Steal, level 4 shown as 3, for ids 0-19); J:
  X013's battle-start snapshot (slots 14+ for the guests from flag bytes 0x50/0x51). SF3X's build 43 also needed the
  after-action check to count only the player's side (the build-43 note above). Then a play test of battle 69 with the
  S1 characters. The other way (S1's characters as real force-1 members in S3's mode 3) changes S2's scene, so it is
  the user's call.

## 7. Cases B-E (battles 68 and 77): done in the engine (16 Nov 2026)

**Where.** Behind `OPT_SCENARIO_BANKS` and the S2 bank's battle-block flag `BANK_BT_S2_RULES` (banks.h; the battle
block is in the S2 bank's own X007 build, so S3's and S1's battles never take these paths), commit 0fdae9a:
- **B**, X012 `x012_deploy_members`: in battle 68 with front mode 2 (+0x103), table 4 takes the benched members whose
  force is the first table's (`x012_active_table`, S3 0x06075F0C = S2 0x06075EFC for ids up to 109) and no one else.
- **C**, X012 `x012_place_unit`: in battle 68 while +0x101 = 2, a spawn-point unit's target is (37, 24), after round 9
  (37, 4 x round - 16); the move range and ring search around it are S3's own (the same as S2's).
- **D**, X012 `x012_reinforcements`: in battle 77, and in 68 while +0x101 = 2, kinds 1 and 4-5 come back without the
  countdown (record +0) and, for kind 1, without the count of returns (+0x47 against slot +18), unless record +6 holds
  this round; then +6 = 0xFF and the unit is placed. **Who writes +6** (the open question of section 2): the battle
  files' own code, which Definitive S2 runs unchanged: hook 27 after the deployment (0xFF: X1BTL228 0x06061BE8 for
  0x80-0x83, X1BTL237 0x06060F44 for 0x81-0x84) and hook 31 at the start of each reinforcement call (the round, for a
  fallen unit whose +6 is 0xFF: X1BTL228 0x06061CD0 while +0x101 = 2, X1BTL237 0x06060FB4); S3's engine calls both hooks
  at the same places (`x012_battle_deploy`, `x012_reinforcements`). S2 takes kind 6 as 4 and 5, S3 not at all; no S2
  battle has a kind 5 or 6 (a scan of the 31 battle files' tables), so S3's is kept.
- **E**, mode 2, the layer's `bank_sheet_members`: front mode 2 loads the whole force's sprite sets (list mode 0) for
  S2's battles as for S1's; the layer stays 15,500 bytes (the flag test's immediate only).

Switch off: X012 is byte-identical with the commit before (hybrid default, packed with no switch, with the Definitive
preset, with every switch but SCENARIO_BANKS); D's two places are `#if OPT_SCENARIO_BANKS` blocks (a runtime test of a
constant 0 changed the packed function by 4 bytes). The Definitive S2 relink (the 57 switches of s2x007,
`banks_build.py relink`, relink_modules' room check and ROOM entries): 34 of 34, every module the same as the shared
build's but X012, whose code still ends at 0x0607B4B8 (332 of its 7,562 free bytes used).

**Checked in Beetle** (scripts in Work/tmp/s2rules: `b68.py`; runs in Work/tmp/s2rules/runs). Every run starts from a
field and asks for the battle's row (**SYNTHETIC**: the field's scene request; no state of the user's reaches rows 34
or 43, the last is battle 65), the force AI-led (record +0x96, lockstep's auto input), and **boosted x4 at the
deployment (SYNTHETIC**: levels at least 20, max HP and attack / defence / agility x4, as Work/tmp/s2ruins's floors),
so it kills the returning units over many rounds:
- *S2 disc* (JP Rev A, the user's state 125, scene 111): battle 68 deploys table 2 with 20, 21, 22, 23, 24, 25 and 28
  and table 4 with 29 alone (nibble 0xA) at (15, 3), all on the field; the sprite sets of all eight are loaded. Over 13
  rounds (80,000 frames) 0x80, 0x81 and 0x83 fall 22 times; each time hook 31 writes the round into +6 within the same
  round and the unit is back at the start of the next round on table 2's turn (rounds 2-10 at (36-38, 23-25), 11 at
  (36-37, 27-28), 12 at (36-37, 31-32), 13 at (37, 35)). Battle 77: 0x82 (round 3), 0x84 and 0x83 (round 4) fall, +6
  takes the round, and each is back at the start of the next round at its slot's cell ((13, 22), (13, 12), (3, 12)).
- *Definitive S2 before* (s2x007, its own state after battle 201, the S2 state's flags 0x000-0xFFF and 60 character
  records written into it, **SYNTHETIC**): battle 68 leaves 29 off the field (table 4's +0x98 = 4 from the scene's hook
  27, but +0x99 = 0), loads no party sprite set, and brings a fallen 0x83 back by S3's countdown (+0 from 6 down, +6
  written by the hook but not read) at its slot's cell (39, 22).

- *Definitive S2 after* (image s2r = 0fdae9a with s2x007's 57 switches, `--cart 4mb`; its own new game from power-on,
  battle 201 won AI-led with no fault, then the S2 state's flags and character records written in at the request,
  **SYNTHETIC**): battle 68 deploys exactly as the S2 disc (the same members on the same tables and cells, 29 on table 4
  at (15, 3) on the field, the eight sprite sets loaded). x4 (80,000 frames): 16 falls of 0x81 and 0x83 in rounds 1-8,
  each back at the start of the next round on table 2's turn at (36-38, 23-24); the leader fell in round 9 (a loss: the
  AI-led force). x10 (**SYNTHETIC**, so the force lives on; 100,000 frames, 13 rounds, no fault): 36 falls of 0x80-0x83,
  35 returns, each the round after: rounds 2-10 at (36-38, 23-25), 11 at (36-38, 27-29), 12 at (36-38, 31-32), 13 at
  (36-38, 35-36), as the disc's. Battle 77, x10: 0x82, 0x83 and 0x84 fall in round 3 and are all back at round 4's start
  at their slots' cells ((13, 22), (3, 12), (13, 12)), 0x81 (round 4) at round 5 at (3, 22), 0x83 again (round 6) at
  round 7: a second return, which S3's count of returns (slot +18 = 1) would refuse. (At x4 the leader fell in round 3,
  a loss, before any return.)
- *A fault met on the way, not from these cases:* the x10 battle-77 run stops in round 7 (frame 26,400) with an
  illegal instruction: X006's map shading called `MAGIC_RANGE_DISPLAY`'s `x012_ring_shade` (0x06075218) while X022,
  not X012, was at 0x06070000 (the call landed in X022's `x022_face_test`), because the switch's masks at 0x060F8614
  held other data: in the frames before, 0x060EB5E0-0x060F83FF is written over wholesale (seen by filling the RAM below
  the switch's area with a pattern) and the words at 0x060F8600-0x060F863F are another user's. No module or scene
  build names that area but the switch's; the cases above don't touch it. Reported separately (an open item).
  **Cause and fix (17 Nov 2026):** round 7 is where that run won the battle; the fault is in battle 77's victory
  cutscene, whose frame task called S3's X022 `say_at` for S2's actor getter (a port error, `retarget.py`), re-entering
  the frame's task pass until the draw-job queue ran over everything up to 0x060FD894. Fixed in the port and the scene's
  C (`ENGINE_NOTES.md` "The draw-job queue overflows in a battle cutscene", `BUGS_AND_FIXES.md` section 3); the
  cases above are not involved.

## 8. Battle 69 (X1BTL229): the user's decision and its port (16 Nov 2026)

**The user's decision** (16 Nov 2026, verbatim): "Port S2 faithfully, with the exception of how the second force is
handled due to our cross-scenario unified roster."

**What S2 does** (read from the S2 disc and run on it; ENGINE_NOTES "S2's battles 68, 69 and 77"): in battle 69 the
second force is S1's characters, fighting Medion's force as enemies, with their own character records. The scene
(0x06061850) picks force 1's **benched** characters 0-19 (nibble 9: S2's way of holding S1's force, its reserve), 19
first, then 9, then the others but 1, eight at most; 19 takes table 2's guest entry, each later one the place of a
stand-in monster 0x84-0x8A (its cell, AI, side 1, front), the stand-in taken off the field and linked to it by record
+8. A stand-in no character replaces fights as the monster it is. So the stand-ins are placeholders for table slots;
the units the player meets are the real characters. The engine's part (cases E7, H, I below, and S2's losing rule)
makes the real characters behave as S2 has them: their slots are the stand-ins' (AI modes by round from the scene's
hook 19, home table), their spells are S2's for them, their sprite sets are loaded at the start.

**Done in the engine** (behind `OPT_SCENARIO_BANKS` and `BANK_BT_S2_RULES`, battle 69 only unless said):
- **E, mode 7**, X007 `x007_sheets_load`: the active members, then force 1's benched (list mode 2 with +0x102 at 1 for
  the call), as S2 X007 0x06054DA8. (The layer had 100 bytes left and this took 124, so it is in X007.)
- **H**, X012 `x012_slot` and `x012_home_table`: a character, or a monster of side 0, is looked up as the stand-in
  0x84-0x8A whose +8 names it (S2 X012 0x060760E0, which S2's 0x06075870 and 0x06075B1C call first in battle 69); in
  `x012_slot` at the place of S3's hook 44 (the scene's id remap, which S2's files don't have: BANK_BT_SLOTS_40).
- **I**, X012 `x012_unit_spells`: S1's characters (0-19) leave out spell 5 and take a level-4 spell as level 3 (S2 X012
  0x060779D4, 0x060779FE). S1's characters in the user's S2 states (level 15) carry spells at level 4 (2: spell 1; 3,
  6 and 10: spell 17) and spell 5 (11, 17).
- **S2's losing rule**, the layer's `bank_key_record` (all S2 battles): S3 loses a battle when character 0, 20, 31 or 7
  falls (and 31 before each turn); S2 by the leader alone. In S2's battles every key but the leader now reads as
  standing. Battle 69 can field S1's 0 and 7 as enemies, so without it beating them would lose the battle. Layer: 15,536
  of 15,600 bytes (the stubs at the same places).

**Not needed on S3's engine:**
- **F** (the front rotation for +0x103 = 7): S2 rotates only while flag 0x22D is set, and nothing sets it in battle 69:
  X1BTL229 names no 0x22D, X1BTL228 sets it in its battle-start hook 5 (0x0605E1F0) for 68, and X002's scene loop clears
  flags 0x200-0x2FF at each scene (x002.c), so it doesn't carry over. Battle 69 has one table (2); on the S2 disc its
  rounds stay on front 2.
- **G** (the list by side): S3's list takes every character on the field (force list mode 4: record +0x99, any force),
  so the real characters are on it. S2's mode 4 is the same (S2 X002 0x0602A9C4), so S2's extra scan of the stand-ins'
  linked characters puts each fielded S1 character on the list **twice**; S3's list has it once. Not copied (open,
  section 8's questions): the list feeds the AI's target candidates, where a second entry only doubles the character's
  chance when several targets tie for the best score.
- **J** (the battle-start snapshot): S3's covers all 60 characters and 60 monsters (120 entries); S2's the deployed force
  and then the guests.
- **K**: as section 2.

**Checked in Beetle** (16 Nov 2026; `b68.py` row 35, `calls69.py`, `deploy_of.py` in Work/tmp/s2rules; runs there).
Battle 69 asked for from a field (**SYNTHETIC**), with S1's 2, 3 and 9 put in force 1's reserve (**SYNTHETIC**: nibble
9, as S2's guest choice takes them; 19 is benched in the user's data), the force boosted x4 at the deployment
(**SYNTHETIC**) and AI-led:
- *S2 disc* (JP Rev A, the user's state 125): guests 19, 9, 2, 3 (flag bytes 0x50-0x54); 19 at (37, 51), 9, 2, 3 on
  0x84-0x86's cells, side 1, AI-led; the three stand-ins off the field with +8 = 9, 2, 3; 0x87-0x8A fight as monsters;
  the sprite sets of 2, 3, 9, 19 and the force's eight loaded. With S1's 0 benched as well (0, 2, 9), S2's own engine
  stops with an address error during the set-up (X005 0x0603CA22; S2's sprite table has no row for 0).
- *Definitive S2* (image s2r69 = d569ac8 with s2x007's 57 switches, `--cart 4mb`; its own state after battle 201, which
  it won AI-led from power-on, with the S2 state's flags and character records written in, **SYNTHETIC**): the same
  deployment in every character's cell, side, AI byte and front, the same stand-ins off and linked, the same guest
  bytes and the same sprite sets. X012's functions called on both deploy states (tools/sh2emu): the slot of 2, 3, 9 is
  the stand-in's (0x06062A22, 0x06062A56, 0x060629EE), 19's the guest entry, their home table 2, on both engines (S2's
  quirk too: 0, not fielded, finds unlinked 0x87's slot by +8 = 0); the spells of S1's 2, 3, 10 at level 4 come as 3
  and 11's and 17's spell 5 is left out, on both. The image without the battle-69 code (s2r = 0fdae9a) gives the S1
  characters no slot (0, home table -1), their spells unchanged and no party sprite set, and its S1 characters leave
  their places at once (on S2's engine and s2r69 they keep them until their round in the scene's hook 19). S1's characters fall in rounds 2-4 on both engines; the
  battle then goes on (Definitive: to round 9, where the leader falls, HP 0 at frame 47,049, a loss; the S2 disc: 60,000
  frames, no end).
- *S3's key characters as enemies* (Definitive only: S1's 0, 7 and 9 in force 1's reserve, **SYNTHETIC**; S2's own engine
  can't field 0): s2r69 fields 19, 9, 0, 7 (0 and 7 on 0x85 and 0x86, S3's sprite table having their rows); 7 falls in
  round 2, 0 in round 3, and the battle goes on to round 15 (then lost, back in a church: scene 181). On s2r (S3's
  losing rule) the battle is lost the moment 0 falls (round 1, frame 3,270). No fault in any battle-69 run (the image's
  own exception vectors).

**The second force, under the unified roster: the question as it was put (answered below, 16 Nov 2026).** S2's
scene picks force 1's *benched* S1 characters, and the scene file is S2's own (the port carries the disc's code;
SF3X's patch "force 1, active or benched" was taken out on 12 Nov 2026, f24c292). What S2 itself fields depends on
where S1's characters are:
- *S2's own data* (the user's S2 states, from battle 41 on): 0, 1, 2, 3, 5, 8, 9, 10 and 18 in force 1 active, 19
  benched: battle 69 fields 19 and seven stand-in monsters.
- *Definitive S2 Standalone*: its new game joins S2's own characters only (the bank's joins, 20), so force 1 is empty
  and battle 69 fields eight stand-in monsters, as S2 started without S1's characters would.
- *The unified roster* (an image with S1 and S2, S1's force kept in force 1 as S1's play left it): S2's test takes only
  its reserve.
Options for "how the second force is handled": (a) S2's test as it is (force 1's reserve; the rest stand-in
monsters); (b) force 1 whole, active and benched, in S2's order (19, then 9, then the others but 1, eight at most):
the scene's reserve-bit test at 0x06061870-0x06061876 (x1btl229.c `f_06061850`) and X007's mode-7 list (force 1
whole: list mode 0 with +0x102 at 1);
(c) force 1's active members only. With (b) or (c) S1's 0 and 7 can be fielded on S3's engine (its sprite table has
rows for all 60; S2's has none for 0 and 7, which is why S2's own engine stops when 0 is benched), and S2's losing rule
above keeps their fall from losing the battle. Also open: S2's list counts each fielded S1 character twice (G above).

**The user's answer (16 Nov 2026, verbatim):** "1 - S2's rule, A, up to the maximum placement of 8, lowest level first,
with fallback generic units as per S2 to fill any gaps. 2 - list them once if that's stable."

**Built** (x1btl229.c `f_06061850`, behind `OPT_SCENARIO_BANKS`, so only in Definitive S2; the switch-off scene builds
are byte-identical): S2's test as it is (force 1's benched characters 0-19 but 1, nibble 9) and S2's eight places (table
2's guest entry and the stand-ins 0x84-0x8A). 19 stays first: table 2's guest entry is his (code 91, character 19) and
fields him whatever the list says, and hook 27 (0x06061668) puts the list on the stand-ins from its second entry on, so
the list must start with him when he is benched (S2's own order does the same). The others are taken lowest level
(+0x13) first, up to eight in all; a tie goes in S2's order (9, then by id), so with equal levels the list is S2's. The
stand-ins no one takes fight as the monsters they are (S2's fallback). The list is made once a battle: hook 18
(0x0605E714) makes it at the battle's start and swaps the guests' weapons (each guest's +0x2C saved in record 0x99 + its
place, the scene's weapon for its best weapon skill put in), and the end slots 9, 10 and 11 (0x0605E7CC) make it again
to put each saved weapon back by place. S2's order depends only on the force nibbles, which a battle doesn't change; a
level does change on S3's engine, which gives EXP to any character 0-59 on any side (S2's only to the player's side), so
a list made again by level could put a weapon back on the wrong guest. A count already in flag byte 0x50 (flag 0x280) is
this battle's list: X002 clears flags 0x200-0x2FF when the battle's scene starts and keeps them on a resumed battle
(flag 0x109), as it keeps the saved weapons. 2 (the list once): nothing to build; S3's list takes every character on the
field once (case G above); stable with eight guests on it: the long run below goes 11 rounds with no fault.

**Checked** (16 Nov 2026; `b69.py`, `choice_test.py`, `summ.py` in Work/tmp/s2b69; runs there):
- *The choice as a function* (`choice_test.py`: the built X1BTL229 with and without the switch in tools/sh2emu on S3's
  X002, SYNTHETIC planted records and nibbles), 8 cases, all as expected, packed, unpacked and as relinked for the
  image: with the levels of the user's S2 state 125 (S1's characters level 15, Julian 4, Penn 1) and 2-19 in force 1's
  reserve the list is 19, 14, 7, 9, 2, 3, 4, 5 (S2's: 19, 9, 2, 3, 4, 5, 6, 7); varied levels take the eight lowest,
  ties by id; all at one level give S2's own list; Eldar at level 30 is left out where S2 takes him second; three in the
  reserve give 19, 9, 2, 3 (both); only nibble 9 counts and 1 never; a second call after two levels changed keeps the
  first list; none in the reserve gives an empty list (both).
- *S2 disc* (JP Rev A, the user's state 125; S1's 2-6 and 8-18 put in force 1's reserve, **SYNTHETIC**, 19 there in the
  user's data; 7 and 0 left out: S2's sprite table has no row for them; the force boosted x4 at the deployment and
  AI-led, **SYNTHETIC**): S2's list 19, 9, 2, 3, 4, 5, 6, 8; 19 on his entry at (37, 51), the seven others on
  0x84-0x8A's cells, side 1, the stand-ins off and linked; the sprite sets of all 17 in the reserve and the force's
  eight loaded (25); the eight fall in rounds 2-5, the battle ends in round 8 (frame 31,130: the end slot puts the
  weapons back, each guest's own as at the request) and its closing scene plays; no fault in 60,000 frames.
- *S2 disc, Fynnding not in the reserve* (the user's state 125 with 19 in force 1's active part and 2, 3 in its reserve,
  **SYNTHETIC**): S2's list is 2, 3; 3 goes on 0x84, 2 is listed (its weapon swapped) but never placed (hook 27 starts
  at the second entry), and 19 is fielded by his table entry anyway, his sprite set not among those X007 loads: S2's own
  quirk for a case S2's data never has (19 is always in the reserve there). Definitive S2 keeps it (the question below).
- *Definitive S2 before* (image s2r69, d569ac8; its own state after battle 201, the S2 state's flags and records written
  in, S1's 2-18 in force 1's reserve, **SYNTHETIC**): S2's list 19, 9, 2, 3, 4, 5, 6, 7 on the S2 disc's cells; 26
  sprite sets (the lowest at 0x00228320), 36 of the sprite directory's 63 slots. With 19 in force 1's active part as
  well (**SYNTHETIC**): S2's list 9, 2, 3, 4, 5, 6, 7, 8; Eldar listed (weapon swapped) but sitting out, 19 on the field
  from his entry, unlisted (S2's quirk on S3's engine too).
- *Definitive S2's own data* (s2r69, its own state after battle 201, nothing written: force 1 is empty in its new game):
  the list is empty, Fynnding is fielded by his table entry at (37, 51) (his sprite registered all the same, from a
  sheet at 0x002E8000 outside X007's list) and the seven stand-ins fight as monsters (S2's fallback; not eight
  stand-ins, as section 8 said before); the force of two (levels 2) loses in round 1, back in a church (scene 181).
- *Definitive S2 after* (image s2b69: the working tree with s2x007's switches, as s2r69, `--cart 4mb`; its own state
  after battle 201, won AI-led from power-on, the S2 state's flags and records written in, **SYNTHETIC**): with the S2
  disc run's reserve (2-6, 8-18) the list is 19, 14, 9, 2, 3, 4, 5, 6 (the S2 disc: 19, 9, 2, 3, 4, 5, 6, 8: Penn, level
  1, in, Cybel out), each on its stand-in's cell (0x84 for the first after 19), side 1, the stand-ins off and linked, 25
  sprite sets as the disc's; with 2-18 in the reserve (Julian too) 19, 14, 7, 9, 2, 3, 4, 5 (s2r69: 19, 9, 2, 3, 4, 5,
  6, 7), 26 sets, 36 directory slots, the listed guests' weapons swapped and the others' not; with the S2 state's own
  data (19 alone in the reserve) 19 and the seven stand-ins as monsters, as the S2 disc. Played on (2-18 in the reserve,
  the force boosted x4 at the deployment and AI-led, the eight guests' EXP set to 99 there so their next EXP levels them
  up, **SYNTHETIC**): Penn levels up in round 1 (to 2) and 2, 3, 5, 9 and 19 in round 2 (to 16); the list at the
  battle's last check is still 19, 14, 7, 9, 2, 3, 4, 5 (made again by the new levels it would be 19, 14, 7, 4, 6, 8,
  10, 11, as the choice function gives for those levels, so the end slot's restore would put 9's, 2's, 3's, 4's and 5's
  saved weapons on 4, 6, 8, 10 and 11); the eight fall in rounds 2-4; the battle goes on to round 11 and is lost at
  frame 49,120 (back in a church, scene 181), where every S1 character holds the weapon and accessory he held at the
  request, the levels gained kept; no fault in the run (the image's own exception vectors). Its own data (force 1 empty)
  as s2r69's: an empty list, Fynnding and the seven stand-ins as monsters. With 19 in force 1's active part
  (**SYNTHETIC**) the list is 14, 7, 9, 2, 3, 4, 5, 6: Penn, the lowest, listed but sitting out, Fynnding on the field
  from his entry (question 3 below).

**Questions from the build (16 Nov 2026):**
1. *Eldar (9).* S2 takes him right after Fynnding whenever he is in the reserve; his presence drives the scene's Eldar
   event next to unit 0x80 (flag 0x970, hook 8) and turns 0x81-0x83 to AI mode 1 (flag 0x972, hook 19). As built he is
   taken by level like the others (a tie goes to him). Options: (a) as built; (b) S2's priority: Fynnding, Eldar, then
   the rest lowest level first.
2. *Promotion.* "Level" is the level shown (+0x13), which starts again at a promotion: a promoted level 5 counts below
   an unpromoted level 18. Options: (a) as built; (b) a promotion counts as levels (e.g. +20 each).
3. *Fynnding outside the reserve* (S2's own quirk above, kept): his table entry fields him whatever his force, and the
   list's first entry (with this rule the lowest level) is listed but sits out. Options: (a) as S2; (b) the list always
   starts with Fynnding (his entry fields him anyway), so the seven stand-in places go to the reserve, lowest level
   first, and his weapon is swapped and given back like the others'; (c) Fynnding fielded only when he is in the reserve
   (hook 27 taking him off the field otherwise), his place then empty.

**The user's answers (17 Nov 2026, verbatim):** "1. Keep priority for Eldar." "2. Count promotion as a +11." "3. Keep
that behaviour, it's important."

**Built (17 Nov 2026,** x1btl229.c `f_06061850`, still behind `OPT_SCENARIO_BANKS` only): 19 first as before; Eldar (9)
next whenever he is in force 1's reserve, as S2 takes him (his key sorts before every other); the rest lowest level
first, a promoted character (class +0x78 above 31, X002 export 37's rule for tier 1) counted as its shown level + 11; a
tie by id, as S2's order. Made once a battle as before. Fynnding outside the reserve stays as S2 has it (question 3,
answer 3: the list's first entry is listed and sits out; BUGS_AND_FIXES / bugs.csv `s2-battle69-first-guest` now
"left"). A twice-promoted character (class above 71, which S2's order of play can't give a guest of battle 69) counts
+11 too, as built (a question below). Switch off: X1BTL229 byte-identical with HEAD (unpacked with its overflow area,
packed, the Definitive preset and every switch but SCENARIO_BANKS, packed); on: `f_06061850` 372 bytes in its 448-byte
slot (packed and unpacked).

**Checked (17 Nov 2026;** `choice_test.py`, `b69.py --lv`, `summ.py` in Work/tmp/s2round3; runs there):
- *The choice as a function* (tools/sh2emu on S3's X002, SYNTHETIC planted records), 11 cases, all as expected, packed,
  unpacked and the image's relinked file (`f_06061850` at 0x06061774): the user's state 125 as it holds them (S1's
  characters level 15 and promoted, classes 32-44; Julian level 4 class 0, Penn level 1 class 9) with 2-19 in the reserve:
  19, 9, 14, 7, 2, 3, 4, 5 (16 Nov's rule: 19, 14, 7, 9, ...; S2's: 19, 9, 2, 3, 4, 5, 6, 7); promoted 4 (level 2) and 5
  (level 1) against unpromoted 3 (12) and 6 (13): 19, 14, 7, 3, 5, 4, 6, 2 (by the shown level alone 5 would come before
  7); a twice-promoted guest counted +11 as a once-promoted one; Eldar second at level 25 and at 30; all at one level
  give S2's own list; only nibble 9 counts; with 19 active and Eldar benched the list starts with Eldar (the entry that
  sits out, answer 3); a second call after level changes keeps the list; none benched: empty.
- *Definitive S2* (image s2r3: HEAD b3205bb with this change and s2x007's 57 switches, `--cart 4mb`; its own state after
  battle 201, won AI-led from power-on; the S2 state 125's flags and records written in, S1's 2-6 and 8-18 put in force
  1's reserve and S1's promoted 2 and 3 given levels 1 and 3, as right after a promotion, all **SYNTHETIC**): the list
  19, 9, 14, 2, 3, 4, 5, 6 (Eldar second; Penn, unpromoted level 1, before 2 and 3, promoted levels 1 and 3, counted 12
  and 14; then the level 15s, 26, by id; 16 Nov's rule would give 19, 2, 14, 3, 9, 4, 5, 6), each on its stand-in's
  cell (0x84-0x8A), side 1, 25 sprite sets. Played on (the force x4 at the deployment and AI-led, the guests' EXP 99,
  **SYNTHETIC**): 19, 2, 3, 4 and 5 level up in rounds 2-3, the list stays as made; lost in round 9 (frame 44,030, back
  in a church: scene 181), every S1 character with the weapon and accessory he held at the request; no fault.
- *S2 disc* (JP Rev A, the user's state 125, the same reserve and levels, **SYNTHETIC**): S2's list 19, 9, 2, 3, 4, 5,
  6, 8 (its order; levels play no part), each on its stand-in's cell.

**Answer to the 17 Nov question and the build (19 Nov 2026).** The user's answer, verbatim: "It should be 32, Innovator
requires level 20 to promote." So a twice-promoted guest (class +0x78 above 71, the Innovator tier; X002 export 42's
tier-2 test, `x002_eff_level`'s "20 more above 71") counts its shown level + 32; a once-promoted one stays + 11 (class
32-71). `f_06061850`'s key is `(level + (class > 71 ? 32 : class > 31 ? 11 : 0)) << 6` + id + 1; still behind
`OPT_SCENARIO_BANKS`, so every other build is unchanged (X1BTL229 byte-identical with HEAD, unpacked with its overflow
area, packed, the Definitive preset and every switch but SCENARIO_BANKS, packed); on: 380 bytes in its 448-byte slot,
packed and unpacked. Checked (`choice_test.py` in Work/tmp/small19, tools/sh2emu, **SYNTHETIC** planted records, packed
and unpacked): the 11 cases of 17 Nov unchanged, case 3 now twice promoted level 10 (class 80) counted 42, after a once
promoted level 10 (21) and the unpromoted 10s; a new case: twice promoted level 1 (33) against once promoted level 21
(32), unpromoted 32 and 33 (a tie by id): 6, 3, 4, 2, 5.

## 9. Check runs (moved from ENGINE_NOTES, 19 Nov 2026)

Run details of the 17 Nov 2026 checks; the findings stay in `ENGINE_NOTES.md` ("The draw-job queue overflows in a
battle cutscene" and "S3's monster-id rules in S1's, S2's and the PD's battles").

### The other cutscenes the overlay-state rule changed, run (17 Nov 2026, evening)

- **The other cutscenes the rule changed, run (17 Nov 2026, evening;** `Work/tmp/s2follow/cut.py`: the write log on; per
V-blank the queue's highest write, the master's stack pointer, and how many frame waits are open inside each other, i.e.
how often the frame wait's return address from its `jobs_run(0x100)` call (0x06011278 in Definitive S2's 1ST, 0x060112BA in
S2's) is on the stack above SP; the overlay at 0x06070000; faults). The S2 disc: the translation's T24 image
(`Discs/Backup/SF3 - Scenario 2 (Rev A) (T24).cue`: GS-9188 V2.000 differs from it, and the user's T24 states stall in
their first combat scene there) from the user's T24 states. Definitive S2: built from this tree (the Definitive set and
EXTENDED_SPECIALS, on the translated S3 image, no cartridge), its own power-on, new game and battle 201, then each battle
asked for with a T24 state's progress written in (flags, records; the records' names the image's). SYNTHETIC as named;
the force AI-led. **No nested frame wait anywhere (at most one open, on both), no fault, the queue at the disc's depth:**
- battle 55 (X1BTL215, the Kraken rising; its task 0x0605F808 moves the bubbles with X022's actor calls): SYNTHETIC flag
  0x217 (region 7's trigger, which brings units 0x80-0x83 in: hook 17 with group 4), from state 220 / its progress: the
  disc 1,693 frames, the image 1,820 (the English lines type longer), the same sequence side by side (bubbles, the head
  rising, the white flash, "That! That must be the gigantic thing Zero saw!"); queue 0x060EF268 on both, to the byte;
- battle 60 (X1BTL220, the task 0x0605EE6C's flashes and tints): SYNTHETIC unit 0x81 to 0 HP (its hook 8 then plays the
  scene), from state 299: the disc 1,151 frames, the image 1,453; on both the white flashes and then a tint every 31
  frames, its colour random (each channel 64-127 from `s1st_rand16`: pink on the disc's run, cyan on the image's);
  queue 0x060F0F08 / 0x060EFAB0;
- battle 66 (X1BTL226, round 3's tint 0x0605F410, called through a pointer): SYNTHETIC row 32 asked for from state 389's
  field, AI-led: round 3's scene 650 / 685 frames, the red tint brightening, then darkening and back, the same frame for
  frame; queue 0x060F4068 / 0x060F3140 (round 2's scene 0x060F4518 / 0x060F41E8);
- battle 77 (X1BTL237) again on this image: 1,618 frames, queue 0x060F3A88 (the T24 disc's 1,577 and 0x060F3A88);
- battle 62 (X1BTL222, front 4's throne room; the task 0x06060730 lights unit 0x8D): SYNTHETIC flag 0x22D (set by its hook
  8 when a member steps through the teleporter: the second front opens), from state 349 on the disc: 11,004 frames,
  queue 0x060F16C8 (the same from state 353). Definitive S2 can't play the battle as it is (the next entry): asked for
  with state 348's progress (the field before it), SYNTHETIC Dessheren put back after the deployment as the disc places
  him (unit 0x8D: table 4, his 130 HP, on the field) and flag 0x22D at round 1: the same throne-room scene and lines
  side by side, 12,354 frames, queue 0x060F16F8 (48 bytes past the disc's), at most one frame wait open, no fault,
  flag 0x8FA set after it as on the disc.

### Checks of S3's monster-id rules in S1's and S2's battles (17 Nov 2026)

- **Checks** (Beetle; scripts and runs in `Work/tmp/s2b62`): the S2 disc (the T24 image, `--cart bram`, the user's
  state 348, battle 62's row 28 asked for, SYNTHETIC) deploys Dessheren as unit 0x8D (id 0xB7, table 4, 130 HP, on
  the field) and plays rounds 1 and 2 in 6,000 frames, not won; Definitive S2 (the standalone's 53 switches and
  WIDE_MONSTER_IDS, no cartridge; its own power-on, the field before battle 201 with state 348's progress written in,
  SYNTHETIC) the same: unit 0x8D id 0xB7, table 4, 130 HP, on the field at the deployment, rounds 1 and 2, not won.
  Battle 68 (row 34) with SYNTHETIC stored monsters 0x1E and 0x21 in flag bytes 0x180 / 0x188 (the S2 disc: the JP
  image, the user's state 125; Definitive S2: state 125's progress): on both, units 0x92 and 0x93 hold 0x1E and 0x21
  on side 0, +0x96 0, table 4, on the field at (17, 2) and (13, 2), +15 0x80 and 0x81, HP 110 / 170, attack (+20)
  60 / 60 and defence (+21) 34 / 39, the current 81 / 34 and 81 / 39; the other five spots plain 0xBC off the
  field; character 29 on table 4 at (15, 3): the same bytes. The switch-off builds: x003.c, x007.c and x012.c
  preprocessed from HEAD and from the change give the same tokens with no switch, with the Definitive preset and with
  every switch but SCENARIO_BANKS (the S3 builder's sets), so those builds are byte-identical.
