# Scenario 1 and 2 content with no Scenario 3 equivalent

Status 11 Oct 2026. Sources:
- engine diffs (`engine_s1_vs_s3_detail.txt`, `engine_s2_vs_s3_detail.txt`);
- SF3Tools' source and resource XMLs (`Rika\SF3Tools_v2024-11-10`);
- the disc survey;
- checks on the extracted discs.

Re-checked: SF3Tools loads S1 scene files at 0x0605F000 (S2/S3 0x0605E000), and the monster ids
differ between scenarios (0x03 is Gladiator in S1, Demon Knight in S2/S3; S2's Kraken Arm/Leg
0xA5/0xA6 are Jane (Dark)/Bulzome 2 in S3).

Effort: S small, M medium, L large.

## Biggest items

| # | Gap | Suggestion | Effort |
|---|---|---|---|
| 1 | **Monsters.** S1 has 142 records, S2 191, S3 212. Ids don't line up across scenarios. About 152 S1/S2 records used in battles have no S3 match, ~364 in all. The monster id is one byte in unit records (+0x78). | **Monster banks:** each battle loads its scenario's monster table (X019, loaded per battle by X007) and the tables indexed by monster id (models, sprites/HUD figures, names come with the scene's X5 bank). S1/S2 battles keep their enemy ids. This is also the route for the PD bosses later. | L |
| 2 | **S1 scene files** have a different layout. They load at 0x0605F000, the header pointer is at 0x18 (S2/S3 0x24), battles have 72 unit slots (0xE9A bytes; S2/S3 52), and there are no per-battle terrain-movement or arrow tables. Town warps are in X002. All 44 S1 battles use ≤ 46 slots. | **Converter:** relocate by −0x1000 (the same literal scan as the retargeting), rebuild the battle tables in S3's layout, build terrain tables from S1's global X012 tables, move warps into the X1 files. **Field scenes done** (12 Oct 2026, `tools/port/s1layout.py`, `PORT_S1.md` §2): 135 of 137 run on S3's engine (maps: `mpd.model_chunk`, `PORT_S1.md` §4c); battles to do. | M–L |
| 3 | **Script libraries:** S1's X012 has 10 jump-table slots with no exact S3 match; S2's X022 is renumbered against S3's. | **Translation tables** (as planned), plus shims where the arguments differ (see A2–A4). | S–M |
| 4 | **Titan/Colossus (0x6A):** S1's X013 tests for Titan in 5 functions (arm thresholds at 5000/4000 HP, the Orb); S3's tests once. | **Port** the arm and Orb logic as an SF3X hook in X013, with the exact-HP fix. | M |

## A. Engine and rules

- **A2: S1 X012 slots.**
  - **Map after checking arguments in Ghidra:** 23 (0x06070300, 102 uses in 35 battles, a "command this unit" routine) → S3 slot 21; 40 (71 uses) → 38; 15 → 13; 20 → 14; 7 → 4.
  - **Drop** (unused by scenes): slots 5, 6 and 16.
  - **Port S2's versions into SF3X** (genuinely missing on S3; S2 uses them too, S2 slot 49 in battles 202, 207, 209, 215, 222, 226 and 228):
    - S1 slot 51 (2 KB; battles 11 and 12) = S2 slot 49 (84% similar);
    - S1 slot 56 (battles 12, 14, 19, 23 and 28) = S2 slot 54.
- **A4: X022 (town/cutscene library).** *Corrected by `PORT_S2.md`: `disasm.exports()` only scanned the first 0x400 bytes; S2 X022 has 92 slots and S3's 107, and every S2 slot has an S3 slot (55–91 move by +15), so S2 needs no shims or export stubs here. The notes below predate that.*
  - **Renumbered:** S2 slots 26–70 sit 2–15 slots later in S3.
  - **Not exported on S3:** S2 slots 71, 74, 75 and 77–82 match S3 functions that S3 doesn't export (slot 80: 131 uses, slot 78: 77). **Add export stubs.**
  - **No match:** S2 slots 83–85 and S1 slots 81–83 have no S3 counterpart (≤ 4 uses each). **Shims.**
- **A5: small helpers.**
  - S1 X005 slot 5 (0x0603ED48, resets an actor's motion fields; 181 uses in towns): shim.
  - S1 X003 slot 10 and S1 X006 slot 0: shims.
  - X002 slots 25, 29, 46, 48 and 50 are unused by scenes: drop.
- **A6: rules stored in data.**
  - About 96 S1 weapons carry "Counter +3" (S1's counter-on-weapons rule).
  - 12 S1 spells and 11 S2 spells differ from S3 (Inferno, Shining, Resist, Drain, Chant, Charm, Breath of Demon, Conjure Chaos, …).
  - 23 S2 consumables differ (herbs, stat items, Mithril, Force Blade, Kusanagi, Freeze Ball).
  - **Suggestion:** S3's records, one rule set across the campaign; play-test the ported battles.

## B. Data

- **B2: items.** Five S1-only items share ids with different S3 items:
  - Gladius 0x43 (S3: Chaos Ring);
  - Dark Rapier 0x7D (Final Rapier);
  - Negate Cane 0xE7 (Hell Rod);
  - Spark Blade 0xE8 (Penko Beak);
  - the Elbesem Orb key item 0xE5 (Saraband Prison Key).

  **New ids in SF3X's item table.** S2 has no items missing from S3. (S)
- **B3: spells and specials.**
  - Breath of Wind (0x21; no S1/S2 monster uses it, and S3 reuses the id for Bulzome's laser): drop.
  - S1 special "Demon Call" (unused): drop.
- **B4: characters and classes.** S2's Julian is character 0x1F with S2-only class ids, and S2's
  Penko P1 is class 0x40 (S3 0x3F). **Map** S2's Julian to S3's Julian (7) and renumber S2 classes. (S)

## C. Files and assets

| Asset | Gap | Suggestion | Effort |
|---|---|---|---|
| X3 spell-effect overlays | S1 55, S2 60; S3 has its own effect code + EFFECT.BIN | Drop; check S2's BUBBLE, CHARM, DEAD, ELEM7 and ELEM8 have S3 equivalents | S |
| S1 battle backgrounds | 31 raw 256×256 15-bit bitmaps (X4EN, 3.8 MB); no BTLENKEI.DAT | Compress into new BTLENKEI entries; reuse S2's where the place is the same | M |
| Combat models | S1 characters: per-weapon models + X8AN animations (covered by S3's X8PCnnX). S1 monsters: 145 models, none identical to S3's. S2 monsters: 118 of 190 identical | Drop the S1 character models. Reuse S3/S2 monster models or recolours; convert only S1-only looks | L if done fully |
| X2ST combat stages | Same container; battle-specific numbers collide (S1 100–112, S2 103–128, S3 …) | Renumber; test S1's on S3's X014 | M |
| X5 dialogue | S1 has no kanji section; shared message ids shifted (S1 0x7E9 = S3 0x916) | Re-encode into S3's layout and renumber | M |
| VOICE.DAT | S1 4.6 MB, S2 13.8 MB, S3 25.2 MB | Check that S3's covers S1/S2 combat voices | S |
| S1 logos, no SOUND.DAT | | Drop the logos; use S3's SOUND.DAT | — |

## D. Story mechanics

- **Elbesem Orb:** S1's key item 0xE5 → S3's Elbesem Orb item (0xEF), with the full-inventory fix.
- **Kraken:** the arm and leg need new ids (solved by monster banks), plus the Support/Slow fix.
- **S1 characters in S2's final battle (X1BTL229):** fight the real S1 force with S3's multi-force
  battle. This fits the sync design.
- **Content fixes to re-apply:** Syntesis and the Saraband Key, Silver Ring, Battle 27 barrels,
  and optionally making Kahn and Donhort controllable.

## E. Looks missing, but S3 covers it

- **Modules:** every S1/S2 module type exists on S3 (blacksmith, bookcase, equip model).
- **Data:** every S2 item; every spell except Breath of Wind; the Titan record and spells.
- **Characters and rules:** all 60 character models; the counter rule on characters.
- **Battle size:** S1's battles fit S3's 52 slots.
- **X002 item counters** (slots 68/70): S3 has them with packed storage (retarget).
