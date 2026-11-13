# Unification: fitting S1, S2 and the PD into an S3-based trilogy

This document records what changes when Scenario 1, Scenario 2 and the Premium Disc run on Scenario 3's engine with one set of tables (Definitive, Enhanced and the merged builds). These changes are not bug fixes and not quality-of-life items. Each one is a choice about which version of something the trilogy keeps. Every decision here is the user's; this file records it, with the date.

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
| Tremor (0x31), Rockfall (0x32) | range 0 | range 9 / 8 (markers for the Golem battles' scene code); damage the same everywhere | **S3's values, provided S1's Golem battle behaves exactly as in S1** (to be checked in a run of the battle; any change in behaviour is an issue) | 13 Nov 2026 |

**Port facts:** these follow from the engine and were not choices.
- S2's Julian (character 0x1F, S2-only class ids) is S3's Julian (7).
- S1's Elbesem Orb key item 0xE5 becomes S3's Orb (0xEF).
- Five S1-only items that share ids with S3 items get new ids: Gladius, Dark Rapier, Negate Cane, Spark Blade and the Orb key.
- The full list is in `S1_S2_GAPS.md` B2-B4.

## 2. Open

1. **Tremor and Rockfall check.** Run S1's Golem battle (Lookover Wall) with S3's values and compare the Golem's targets and damage with S1's own. The damage is the same everywhere (Tremor 12, Rockfall 20). S3's 9 and 8 are markers for the battle's scene code (`ENGINE_NOTES.md`, "Tremor / Rockfall"), and S1's scene supplies the same targeting.
2. **S2 consumables.** 23 S2 consumables differ from S3's (herbs, stat items, Mithril, Force Blade, Kusanagi, Freeze Ball; `S1_S2_GAPS.md` A6). They are not in the foundation tables' differences, so they need checking first.

## 3. Engine behaviour that changes with S3's engine

S1 and S2 content runs on S3's engine, so it takes S3's behaviour wherever the engines differ. The user named these. They still need writing up with what each engine does:

- the camera during battles;
- the lighting;
- the automatic choice of target for healing spells (the weakest unit).

Others go here as they are found. The routine-by-routine differences are in the engine comparison files, and the ones already handled are in `S1_S2_GAPS.md` A2-A6 and D.
