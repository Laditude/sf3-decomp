# S2 battle-id special cases vs the S3 engine (static analysis, 12 Oct 2026)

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

| # | S2 site | Id(s) / scene | What it does | S3 engine |
|---|---|---|---|---|
| A | X012 0x06075354 (init monster record), 0x06075372 | **71–76** (X1BTL230) | `id−71 ≤ 5`: placement monster **23 → byte table 0x0607BA11[id]** = 48, 17, 45, 104, 44, 18 and **19 → 0x0607BA19[id]** = 22, 151, 17, 29, 114, 30 (ids 71..76). Battle 70 keeps 23/19. X1BTL230's table has one 23 and twelve 19. (SF3Tools S2 names: Zombie/Scaven → Succubus/Skeleton, Hellhound/Scissor Crab, Harpy/Hellhound, Queen Worm/Hydra, Wyvern/Blood Born, Cerberus/Minotaur; name mapping unverified.) | **Missing** (S3 0x0607534C has no check). Without it 71–76 replay battle 70's monsters. |
| B | X012 0x06074BC4 (deploy, S3 export 8 0x06074CD0), check at 0x06074C1C–0x06074C4E | **68** (X1BTL228) | When +0x103 = 2 and deploying table 4: table 4 takes force members that are **benched** (nibble bit 8) **and** whose force (nibble&7) = first non-empty table index (0x06075EFC → 2). Normal rule: not benched and `table & (nibble&7)`. X1BTL228 benches char 29 as force 2 (X002 0x0602A108(116, 10)). | **Missing** (S3: not benched and nibble&7 == table; no id check). |
| C | X012 0x060755E8 (place unit; S3 0x060755A0), 0x0607564A–0x0607567C | **68**, only while +0x101 = 2 | Units placed from a spawn point (slot +13 bit 7; X1BTL228 table 2 has four, mode 0x84) go to **(37, 24)**; after round 9 (+0x11F > 9) y = 4·round − 16. | **Missing.** S3's slot has ids 99 (use slot x/y) and 90 instead. |
| D | X012 unit/reinforcement loop 0x06076974 (S3 0x06076968): case 1 at 0x06076AB0, cases 4–6 at 0x06076C24 | **68 (while +0x101 = 2) and 77** (X1BTL237) | Reinforcement mode (slot +13 & 0x7F) 1 = respawn when dead, 4–6 = scene stub 0x108 decides. Normally a countdown in unit record +0 must reach 0. In 68/77 the countdown is skipped: the unit returns unless record +6 == round counter (+0x11F), then record +6 := 0xFF. X1BTL237 has four mode-1 slots; X1BTL228 four mode-4 slots. Who writes record +6 was not found in any module (scene code?). | **Missing** (S3 case 1: countdown, plus a >109 check on record +5). |
| E | X007 0x06054D6E (battle sprite-set list), switch on +0x103 | **68 (=2), 69 (=7)** via column 6 | 0/1: list mode 1 (active). **2: mode 0 (whole force incl. benched)**. 3–6: +0x101 \| 0x1000. **7: mode 1 + mode 2 with +0x102 temporarily 1 (force 1 benched; inferred: the S1 characters)**. | **Missing**: S3 0x06054A80 handles 0/1, 3, 4 (mode 1 + stub 0x1F8); 2 and 7 fall through with count 0 (r11 = 0 at 0x06054A44): no party sprite sets are loaded. |
| F | X007 0x060571BE / 0x06057200 (front change each round, flag 0x22D) | 69 (=7) via column 6 | +0x103 1–2: +0x101 alternates 4 ↔ +0x102. **> 2: +0x101 rotates 1→2→3→1.** | 1–2 same. 3 rotates via X002 0x0602BB1C. **7 does not rotate.** |
| G | X012 0x06074640 (list units by side/group; S3 0x060747EC), 0x06074726 | **69** (X1BTL229) | Also scans units 0x84–0x8A: the byte at record +8 is a linked character id; adds that character if group/HP/on-field/side match. | **Replaced by scene stub 0x1EC** (S3 0x0607480E). SF3X bstub gives −1 (default) in bank 2: missing. |
| H | X012 0x06075870 (find slot of unit; S3 0x06075818), 0x0607587C; X012 0x06075B1C (unit → table index; S3 0x06075AC0, export at 0x06070318), 0x06075B28; mapper 0x060760E0 (S2 only) | **69** | Maps a character id to its stand-in unit 0x84–0x8A (the one whose record +8 = character), unless the unit has a side and is > 127. | find_slot: **replaced by stub 0x210** (default = unchanged) → missing. 0x06075AC0 (called by place unit, export, 0x06075D4E…): **no hook point at all**. |
| I | X012 0x06077930 (usable spells; S3 0x0607792C), 0x060779D4, 0x060779FE | **69**, unit id ≤ 19 (S1 characters) | Drops spell 5 (Soul Steal) and lists level-4 spells as level 3. | **Missing.** |
| J | X013 0x060802DC (battle-start unit snapshot; S3 0x0608030C), 0x060802EE | **69** | Count = event-flag byte 0x50 (flag 0x280), ids = bytes 0x51… (flags 0x288 + 8i, read by X002 0x0602A0C0). Those units take snapshot slots 14+ ahead of monsters (table 0x06086E94: id, HP, MP, stats). X1BTL229 writes these bytes itself (X002 0x0602A0CC ×2). Purpose inferred: results/EXP tracking for the S1 guests. | **Missing** (S3: slots 14+ = monsters only). |
| K | X013 0x06083DCC (eligible specials, S2-only function), 0x06083E00 | **69**, unit ≤ 19 | An S1 character with side ≠ 0 still uses the weapon-slot specials path, not the monster path. | **Not needed**: S3 0x060839D4 decides by id (≤ 59 = character). |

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
   swapped ids, which avoids a hook).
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
