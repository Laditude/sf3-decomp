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
| Friendship rates | | S3 and PD differ for 817 pairs | **The higher of S3's and the PD's** for each pair | 13 Nov 2026 |
| Growth curves | the same rows on every disc, except S1 Hagane's MP at 30 (26) | 36 | Every story uses the S3 class rows of the foundation tables (`Work/analysis/growth_variations.md`). Garosh's level-30 HP is a bug fix (Growth Curves). | 11-12 Nov 2026 |
| Illusion | S2: Penguin Flash causes Illusion | S3: Plasma Shell | **Both cause Illusion**, same chance and duration. In the catalog as `tp-sc2-special-illusion-fix`. S3's Illusion list in X013 (0x0608719C) needs Penguin Flash added. | 11 Nov 2026 |
| Weapon rank 0 display | | | Weapon Rank shows a spell rank of 0 as a dash: "(C/-)" | 13 Nov 2026 |

**Port facts:** these follow from the engine and were not choices.
- S2's Julian (character 0x1F, S2-only class ids) is S3's Julian (7).
- S1's Elbesem Orb key item 0xE5 becomes S3's Orb (0xEF).
- Five S1-only items that share ids with S3 items get new ids: Gladius, Dark Rapier, Negate Cane, Spark Blade and the Orb key.
- The full list is in `S1_S2_GAPS.md` B2-B4.

## 2. Open

1. **Tremor (0x31) and Rockfall (0x32).**
   - The damage is the same on every disc: Tremor 12 at both levels, Rockfall 20.
   - The only difference is the range. S1/S2 have 0; S3 and the PD have 9 and 8. Those are not distances: they mark the spell for the Golem battles' own scene code, which picks the targets (everyone in range on every side; `ENGINE_NOTES.md`, "Tremor / Rockfall"). S1's Lookover Wall battle supplies the same targeting in its own scene.
   - So a second, stronger level isn't needed. Proposed: S3's values. To confirm.
2. **The PD's extra spell levels.** Confuse level 3 and Chaos level 2 exist only on the PD. Keep them (they add a level), or S3's (none)?
3. **Friendship rates on S1 and S2.** 55 pairs differ on S1 and 87 on S2. Should they also take the highest value, or S3/PD's?
4. **S1's counter on weapons.** About 135 modifier slots on S1 weapons carry "Counter +3"; S3 has counter on characters, not weapons. Keep S1's on S1's weapons, or S3's (none)?
5. **PD special changes.** The PD lets Cursed Siren (0xFE, with anti-magic) and Dazzle Curse (0xFF, with slow) trigger; S3 doesn't. Should the PD's version be used everywhere, or only in PD content?
6. **Special looks.** Oni Hyakusoku and Rocket Punch (and Force Edge and Destruction, which take S3's values) look different on S1/S2. Use S3's looks?
7. **S2 consumables.** 23 S2 consumables differ from S3's (herbs, stat items, Mithril, Force Blade, Kusanagi, Freeze Ball; `S1_S2_GAPS.md` A6). They are not in the foundation tables' differences, so they need checking first.

## 3. Engine behaviour that changes with S3's engine

S1 and S2 content runs on S3's engine, so it takes S3's behaviour wherever the engines differ. The user named these. They still need writing up with what each engine does:

- the camera during battles;
- the lighting;
- the automatic choice of target for healing spells (the weakest unit).

Others go here as they are found. The routine-by-routine differences are in the engine comparison files, and the ones already handled are in `S1_S2_GAPS.md` A2-A6 and D.
