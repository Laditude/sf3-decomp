# Unification: fitting S1, S2 and the PD into an S3-based trilogy

This document records what changes when Scenario 1, Scenario 2 and the Premium Disc run on Scenario 3's engine with one set of tables (Definitive, Enhanced and the merged builds). These changes are not bug fixes and not quality-of-life items. Each one is a choice about which version of something the trilogy keeps. Every decision here is the user's; this file records it, with the date.

**Terms (13 Nov 2026):** Definitive, Enhanced and the single-scenario Definitive builds (formerly the Complete builds) are *templates* of the builder (once editions); the unified tables are the *Reference tables*, the comprehensive set of ids and tables every mod is keyed to. "Reference" here means those tables and nothing else; the untouched original game is the *Base* template. See `BUILDER_GUIDE.md`, Terms.

**Sources:**
- The full data comparison: `Work/analysis/scenario_differences.md` and `.xlsx` (2,059 cases from the foundation tables; rerun `scenario_differences.py` after the tables change).
- The engine comparisons: `engine_s1_vs_s3_detail.txt`, `engine_s2_vs_s3_detail.txt` and `ENGINE_S3_VS_PD.md`.
- The gap survey: `S1_S2_GAPS.md`.

**Reading the data list:** a disc's rows for characters it doesn't have (S1 past 0x13, S2 past 0x27; S2's 0x1F is a second Julian record) are placeholders, so differences on those ids are not real.

## 1. Decided

| What | S1 / S2 | S3 (PD) | Decision | When |
|---|---|---|---|---|
| Death Drive (special 0xAE) | power 6/8/10 | 20/22/24 | **Two specials with the same name.** The S1/S2 one stays for S1/S2 users (Spiriel as an enemy in S1 must not be too strong); S3's for S3. Needs a new special id. | 13 Nov 2026 |
| Frost Blade (special 0xE5) | level 3: 8 (S2) | 24 | **Two specials with the same name**, as Death Drive. | 13 Nov 2026 |
| Destruction (0x8C) | 18/20/22 | 20/23/27 | S3's values | 13 Nov 2026 |
| Force Edge (0x2E) | level 3: 26 | 40 | S3's values | 13 Nov 2026 |
| Inferno (spell 0x06) | level 1 area 3, 30 MP; level 2 power 70, area 1; element 5 | area 2, 20 MP; power 40, area 3; element 1 | S3's values | 13 Nov 2026 |
| Resist (0x0A) | power 0 | 30 | S3's values | 13 Nov 2026 |
| Chant (0x13) | power 15, range 1 | 30, range 2 | S3's values | 13 Nov 2026 |
| Chaos (0x25) | level 1 power 45 | 25 | S3's values | 13 Nov 2026 |
| Demon Breath (0x22) | level 1 area 1, power 34; a level 2 | area 3, power 35; no level 2 | S3's values | 13 Nov 2026 |
| Julian's spell line (class row 0x07/0x20) | spell 0x03 at 2/8/14/20 | spell 0x15 at 1/2/8/14 | S3's line | 13 Nov 2026 |
| Summoner class (0x2F) | tier 2 in S1 | tier 1 | S2/S3's (S1's class is unused) | 13 Nov 2026 |
| Base special and counter chance | 0 in S1 | 3 | S3's values | 13 Nov 2026 |
| Friendship (soulmate) rates | S1 55 pairs, S2 87 pairs differ | S3 vs PD 817 pairs | **The highest of the four discs** for each pair | 13 Nov 2026 |
| Growth curves | the same rows on every disc, except S1 Hagane's MP at 30 (26) | 36 | Every story uses the S3 class rows of the foundation tables (`Work/analysis/growth_variations.md`). Garosh's level-30 HP is a bug fix (Growth Curves). | 11-12 Nov 2026 |
| Illusion | S2: Penguin Flash causes Illusion | S3: Plasma Shell | **Both cause Illusion**, same chance and duration. In the catalog as `tp-sc2-special-illusion-fix`. S3's Illusion list in X013 (0x0608719C) needs Penguin Flash added. | 11 Nov 2026 |
| Weapon rank 0 display | | | Weapon Rank shows a spell rank of 0 as a dash: "(C/-)" | 13 Nov 2026 |
| The PD's extra spell levels | | Confuse level 3, Chaos level 2 (PD only) | **Canon: kept** | 13 Nov 2026 |
| Counter on weapons | S1: "Counter +3" on about 135 weapon modifier slots (modifier kind 20, which only S1's engine reads), base chances 0 % | S2/S3: no counter on weapons; every unit has a base 3 % counter and 3 % special-trigger chance (`special_chance` row 0) | **S3's**: the S1 weapons lose the modifier, which frees those slots | 13 Nov 2026 |
| Cursed Siren (0xFE), Dazzle Curse (0xFF) | | S3: no trigger; PD: trigger with anti-magic / slow | **The PD's versions everywhere** | 13 Nov 2026 |
| Looks of Oni Hyakusoku, Rocket Punch (and Force Edge, Destruction) | S1/S2 animations | S3's | **S3's** | 13 Nov 2026 |
| Tremor (0x31), Rockfall (0x32) | range 0 | range 9 / 8 (markers for the Golem battles' scene code); damage the same everywhere | **S3's values.** Checked 13 Nov 2026 (code reading, below): S1's Golem battle (Lookover Wall, X1BTL123, S1 battle 28 / scene 28) behaves the same under S1's range 0 and S3's 9 / 8, because nothing on the Golem's path reads those bytes. See "Tremor and Rockfall check" below | 13 Nov 2026 |

**Tremor and Rockfall check (13 Nov 2026).** The Golem's targets, damage and casting are the same under S3's range bytes (9 / 8) and S1's (0), and the same as on the S1 disc. The question was whether S3's range bytes change the Golem. They do not, because the scene supplies every list and X013 reads none:
- **Battles.** Only one: S1 X1BTL123 (battle 28), the Golem is unit 0x80 (monster 0x1F at 19, 55). Nothing else in S1 or S2 casts spell 0x31 / 0x32 (`ENGINE_NOTES.md`, "Spell tables by scenario"; no other S1 scene file builds these casts).
- **Original S1 and our build take the same path.** In both engines the scene's AI override (X1BTL123 stub 19, `f_0605F4F4`) is the first strategy of every monster class list (S3 X012 table 0x0607BAA4, classes 0-3: 0x060787A0 first; S1's own classes list its override first). For unit 0x80 it calls `golem_act` (`decomp/s1/scenes/x1btl123.c`, `f_06060CB4`), which writes the whole act itself: spell 0x31 L1, 0x31 L2, 0x32 L1, then again, with the hit list from the scene's own box collector (`f_06061A14`: Tremor the 5 x 9 box around it, Rockfall one of three 3 x 25 strips north). No range or area byte of the spell table is read. The AI's reach functions (`x012_spell_reach`, 0x060733FC) are only called after a strategy has chosen a spell, and the override returns "handled" before that.
- **The scene's range and area hooks (stubs 29 and 30)** answer only while the Golem's mode flags are set by `golem_act`, and otherwise return -1 so that the engine's collector would run. They don't read the bytes either way.
- **X013** (cast, damage, apply) takes the act list as given; it never calls the range or area collectors (its only X012 reach call, export 21, is the weapon counter check). Damage comes from the unchanged power (Tremor 12, Rockfall 20) and formula 2.
- **Verdict per data choice:** S3's values (9 / 8), same behaviour; S1's values (0 / 0), same behaviour; both the same as the disc, as far as the Golem's own casts. The only data-dependent difference is the cast animation: the effect slot (18 / 66) comes from X014's own table, so it is S3's engine presentation under either choice (a presentation change that Section 3 already covers).
- **The port's old bug is fixed** (17 Oct 2026, `tools/port/xlate.py`: S1 X012 slot 57 paired to S3's `occ_build`). The current scene C calls it correctly (`x012_occ_build` = 0x06070294).
- **Run evidence** (an earlier run, not repeated now): Beetle unified100, S1 battle 28, AI against AI (`Work/runs/golem100c/run.log`): cast 49 L1 listed all four units in the box and each lost 10-12 HP; the cycle was 49 L1, 49 L2, 50, 49 L1, 49 L2 as in S1; Rockfall hit the unit in its strip. That build's table isn't recorded, which doesn't matter given the above. No new run was made: the game's own battle needs the Golem's scene to reach this point, and the code shows the bytes are not read.
| Force Blade (item 0x082) | S1/S2: attack 28, price 21,000 ... (the S1 version appears unused) | attack 45, price 29,000 ... | **S3's** (canon) | 14 Nov 2026 |
| Penguin Beak equip rule | S1: none | S3: male only | **S3's** | 14 Nov 2026 |
| Thunder Wand | S2: its own item 0xF5 | PD: item 0x12B (cannot unequip; the player never receives it there) | **S2's Thunder Wand is canon** | 14 Nov 2026 |
| Charm level 2 | not in S1 | S2/S3 have it | **S3's: level 2 everywhere** | 14 Nov 2026 |
| Thanatos' look | | S3 block 22; PD block 69 | **S3's look everywhere** | 14 Nov 2026 |
| Weapon type names | S2 'Hatchet', S1/S2 'Ordinary Weapon', 'Ring accessory' | S3 'Tomahawk', 'Regular Weapon', 'Ring' | **S3's names** (Tomahawk, Regular Weapon, Ring) | 14 Nov 2026 |
| Battle camera, lighting, heal targeting | S1/S2 engines | S3's | **S3's behaviour for all** | 14 Nov 2026 |
| Monster tables | | | **S1 and S2 battles keep their own monster tables** (S3's differ; any monster, character or item deviation from the original is a concern) | 14 Nov 2026 |
| Kusanagi (item 0x0C8) | S1/S2 values unused (nothing gives it out) | S3: attack 37, price 27,000, rank 3 | **S3's** (canon) | 14 Nov 2026 |
| Battle loss when a hero falls | S1: the leader only | S3: the leader, and units 0, 20, 31, 7 at 0 HP, deployed or not | **S3's rule everywhere** (a universal rule; none of them should be at 0 HP without a game over) | 14 Nov 2026 |
| Monster portraits | S1 has faces for about a third of its monsters | | **The existing portraits stay**; Sprite Portraits only fills monsters with no art | 14 Nov 2026 |
| S3's boss rule (no knockback, fewer criticals; ids 145, 162, 166, 185, 187, 164) | S2: no such rule | S3 | **Keep S2's behaviour** (no change unless necessary) | 14 Nov 2026 |
| Weapon effectiveness lists (Magic, Holy, Demon, Vandal) | S2's own categories | S3's lists by monster id | **S2's own rule for S2's monsters** (no wrong weaknesses) | 14 Nov 2026 |
| Item 0x80 counter (0-99 in depot/deals) | S2: Orichalcum only | S3: 22 items | **S3's flags everywhere**, no extra items | 14 Nov 2026 |
| Combat stages for terrains 8-15 | each disc's own lists (S1 differs on 900-909, 914) | S3's fill | **Each disc's full 16-entry lists carried over**, S3's only where a disc has none; S1 must look as intended | 14 Nov 2026 |
| Monster tables across scenarios | per-scenario banks | | **Safe route now: a master table (Reference tables) loaded per battle into the one-byte banks**; a wide monster id (512-2048) as a separate, planned Extension patch to test once developed | 14 Nov 2026 |
| Field copy of the monster portrait list (X008) | | | Left for now; trace whether it is reached, then fold into the master table | 14 Nov 2026 |
| Save layout of the single-scenario Definitive Editions | S1: its own (version word 0xF310: 21 characters, 34 monsters); S2: its own | S3's | **S3's layout and save version word on every single-scenario Definitive Edition** (unification kept consistent) | 14 Nov 2026 |
| Character slots | S1: 21 characters of its own numbering | S3: 0-59 | **All 60 recruitable characters of every scenario in slots 0-59, in every build** (part of the Core unification) | 14 Nov 2026 |
| S1's 12 and S2's 6 own items in the depot and deals | 0-9 each | | **Keep 0-9** | 14 Nov 2026 |
| What a COMPLETE save carries | | | **What the original's COMPLETE save carries** | 14 Nov 2026 |
| Kahn's bound Elbesem Orb (S1) | S1: its own 'bound' Orb (cannot unequip) until the story unbinds it | S3: the Orb (0xEF) | **Scrapped: the standard Orb**; battles 111, 112 and 122 look for the standard Orb, and if the player takes it off Kahn, his AI simply doesn't use it (the player's choice) | 15 Nov 2026 |

**Port facts:** these follow from the engine and were not choices.
- S2's Julian (character 0x1F, S2-only class ids) is S3's Julian (7).
- S1's Elbesem Orb key item 0xE5 becomes S3's Orb (0xEF).
- Five S1-only items that share ids with S3 items get new ids: Gladius, Dark Rapier, Negate Cane, Spark Blade and the Orb key.
- The full list is in `S1_S2_GAPS.md` B2-B4.

## 2. Open

1. **S2 consumables.** 23 S2 consumables differ from S3's (herbs, stat items, Mithril, Force Blade, Kusanagi, Freeze Ball; `S1_S2_GAPS.md` A6). They are not in the foundation tables' differences, so they need checking first.

## 3. Engine behaviour that changes with S3's engine

S1 and S2 content runs on S3's engine, so it takes S3's behaviour wherever the engines differ. The user named these. They still need writing up with what each engine does:

- the camera during battles;
- the lighting;
- the automatic choice of target for healing spells (the weakest unit).

Others go here as they are found. The routine-by-routine differences are in the engine comparison files, and the ones already handled are in `S1_S2_GAPS.md` A2-A6 and D.
