# S2 battle-id special cases vs the S3 engine (static analysis, 12 Oct 2026)

**Status in Definitive S2 (16 Nov 2026; S2 on S3's engine through the scenario layer):** A is done, at port time
(section 5, verified in game); B-J are not done; K is not needed (the column "Definitive S2" in section 2; the sizes in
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
| B | X012 0x06074BC4 (deploy, S3 export 8 0x06074CD0), check at 0x06074C1C–0x06074C4E | **68** (X1BTL228) | When +0x103 = 2 and deploying table 4: table 4 takes force members that are **benched** (nibble bit 8) **and** whose force (nibble&7) = first non-empty table index (0x06075EFC → 2). Normal rule: not benched and `table & (nibble&7)`. X1BTL228 benches char 29 as force 2 (X002 0x0602A108(116, 10)). | **Missing** (S3: not benched and nibble&7 == table; no id check). | Missing (S1's own rule only, `BANK_BATTLE_S1`) |
| C | X012 0x060755E8 (place unit; S3 0x060755A0), 0x0607564A–0x0607567C | **68**, only while +0x101 = 2 | Units placed from a spawn point (slot +13 bit 7; X1BTL228 table 2 has four, mode 0x84) go to **(37, 24)**; after round 9 (+0x11F > 9) y = 4·round − 16. | **Missing.** S3's slot has ids 99 (use slot x/y) and 90 instead. | Missing |
| D | X012 unit/reinforcement loop 0x06076974 (S3 0x06076968): case 1 at 0x06076AB0, cases 4–6 at 0x06076C24 | **68 (while +0x101 = 2) and 77** (X1BTL237) | Reinforcement mode (slot +13 & 0x7F) 1 = respawn when dead, 4–6 = scene stub 0x108 decides. Normally a countdown in unit record +0 must reach 0. In 68/77 the countdown is skipped: the unit returns unless record +6 == round counter (+0x11F), then record +6 := 0xFF. X1BTL237 has four mode-1 slots; X1BTL228 four mode-4 slots. Who writes record +6 was not found in any module (scene code?). | **Missing** (S3 case 1: countdown, plus a >109 check on record +5). | Missing |
| E | X007 0x06054D6E (battle sprite-set list), switch on +0x103 | **68 (=2), 69 (=7)** via column 6 | 0/1: list mode 1 (active). **2: mode 0 (whole force incl. benched)**. 3–6: +0x101 \| 0x1000. **7: mode 1 + mode 2 with +0x102 temporarily 1 (force 1 benched; inferred: the S1 characters)**. | **Missing**: S3 0x06054A80 handles 0/1, 3, 4 (mode 1 + stub 0x1F8); 2 and 7 fall through with count 0 (r11 = 0 at 0x06054A44): no party sprite sets are loaded. | Missing: mode 2 loads the whole force in S1's battles only (`bank_sheet_members`); mode 7 none |
| F | X007 0x060571BE / 0x06057200 (front change each round, flag 0x22D) | 69 (=7) via column 6 | +0x103 1–2: +0x101 alternates 4 ↔ +0x102. **> 2: +0x101 rotates 1→2→3→1.** | 1–2 same. 3 rotates via X002 0x0602BB1C. **7 does not rotate.** | Missing |
| G | X012 0x06074640 (list units by side/group; S3 0x060747EC), 0x06074726 | **69** (X1BTL229) | Also scans units 0x84–0x8A: the byte at record +8 is a linked character id; adds that character if group/HP/on-field/side match. | **Replaced by scene stub 0x1EC** (S3 0x0607480E). SF3X bstub gives −1 (default) in bank 2: missing. | Missing (hook 41 gives S3's default -1: `BANK_BT_SLOTS_40`); maybe not needed: SF3X's build 43 found S3's list takes force-list mode 4, which holds the guests (not checked here) |
| H | X012 0x06075870 (find slot of unit; S3 0x06075818), 0x0607587C; X012 0x06075B1C (unit → table index; S3 0x06075AC0, export at 0x06070318), 0x06075B28; mapper 0x060760E0 (S2 only) | **69** | Maps a character id to its stand-in unit 0x84–0x8A (the one whose record +8 = character), unless the unit has a side and is > 127. | find_slot: **replaced by stub 0x210** (default = unchanged) → missing. 0x06075AC0 (called by place unit, export, 0x06075D4E…): **no hook point at all**. | Missing (hook 44 gives the unit; 0x06075AC0 has no hook) |
| I | X012 0x06077930 (usable spells; S3 0x0607792C), 0x060779D4, 0x060779FE | **69**, unit id ≤ 19 (S1 characters) | Drops spell 5 (Soul Steal) and lists level-4 spells as level 3. | **Missing.** | Missing |
| J | X013 0x060802DC (battle-start unit snapshot; S3 0x0608030C), 0x060802EE | **69** | Count = event-flag byte 0x50 (flag 0x280), ids = bytes 0x51… (flags 0x288 + 8i, read by X002 0x0602A0C0). Those units take snapshot slots 14+ ahead of monsters (table 0x06086E94: id, HP, MP, stats). X1BTL229 writes these bytes itself (X002 0x0602A0CC ×2). Purpose inferred: results/EXP tracking for the S1 guests. | **Missing** (S3: slots 14+ = monsters only). | Missing |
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
