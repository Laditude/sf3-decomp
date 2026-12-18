# Challenge Battles: the owner's rules of 18 Dec 2026 as a spec (phase 1: spec, data, questions)

The owner asked on 18 Dec 2026 (about 01:40): "Can we also start on the challenge battle mode for R9?" and pasted the
rules below (verbatim copy: `Work/incoming/challenge_battles_2026-12-18/owner_rules_verbatim.txt`). This document turns
them into engine terms, merges the parts of the 22 Nov design (`BATTLES_DESIGN.md` section 4) that still stand, designs
the global file's part, plans the build and lists every gap as a question (section 8, CB-1 to CB-19).

**Phase 1 is this document and a data tool; no game code.** The tool is `tools/challenge/challenge_tables.py`: it reads
the player's S1, S2 and S3 discs through the data tables and writes one workbook per scenario for the owner to check
(game data: never in the repository; `Work/challenge` by default). Facts read in the decomp's C or the docs are named
with their source; anything not read or measured is *(unproven)*, sizes not measured *(estimate)*.

Status of the older design: `BATTLES_DESIGN.md` section 4 (22 Nov) now points here. Where the new rules and the old
design differ, the new rules are the owner's latest words; each difference is a question (section 8) with the new
reading recommended, nothing silently dropped.

---

## 1. The owner's rules (18 Dec 2026, verbatim)

> **Basic Rules**
> Maps are unlocked once completed in game, tracked via the small Global save file. A pool of available characters is
> made from all recruited characters from that scenario across all saves. Upon completing a scenario campgain, that
> scenario's challenge maps will allow force members from any scenario provided they've been recruited at some point in
> the global file.
> Units scale on algorithm based on battle number - Units gain 80XP, 10WXP in primary weapon (either their initially
> equipped or highest rank weapon. Ignore join WXP bases, just calculate on battle #), 6 in their secondary (if they have
> a melee primary weapon and a ranged weapon. the first ranged weapon type would be their secondary. If all weapon types
> have the same range, use the highest ID) and 2 friendship points per battle number, based on the order in which
> they're picked. Soulmate rules are provisional and should have been established already.
> Units have the highest tier equipment that could have been purchased in the most recent shop in that scenario (through
> shops normally or through special deals) or found so far, prioritising earliest force members first for any unique
> items.
> Before each battle, the battle prep screen is shown, allowing characters to swap items with HQ from the pool of found
> items up to that point.
>
> Every unpromoted unit has 1x Healing Herb and 1x Antidote Herb, at promotion this becomes 1x Healing Drop and 1x Fairy
> Powder. At P2, priest and mage casters replace their Fairy Powder with a Goddess Tear (inlcuding Pendolf, but not
> monks, ninjas, or anyone else with MP who isn't a wand/rod/ankh or staff user), heroes, dragons, werewolves, dragon
> men replace their Healing Drop with a Potion.
> Accessories go on characters in order of attainment during the scenario (including special deals).
>
> In S1 and S2, blacksmiths are accessed after battle 20. From this point on, accessible mithril weapons will replace
> special weaons, which will go to HQ and can be selected during the battle prep.
> Battles 21-24 give all units their highest chance mithril weapon for their primary slot.
> Battles 25-27 give all units their middle chance mithril weapon for their primary slot.
> Battles 28-30 give all units their lowest chance mithril weapon for their primary slot.
> Battles 23-26 give all units their highest chance mithril weapon for their secondary slot.
> Battles 27-29 give all units their middle chance mithril weapon for their secondary slot.
> Battle 30 gives all units their lowest chance mithril weapon for their secondary slot.
>
> In S3, blacksmith is available after B6.
> Battles 7-10 give all units their highest chance mithril weapon for their primary slot.
> Battles 11-14 give all units their middle chance mithril weapon for their primary slot.
> Battles 15 - 20 give all units their lowest chance mithril weapon for their primary slot.
> Battles 9-13 give all units their highest chance mithril weapon for their secondary slot.
> Battles 14-18 give all units their middle chance mithril weapon for their secondary slot.
> Battles 19-23 gives all units their lowest chance mithril weapon for their secondary slot.
> Battles 21-31 give all units their Orichalcum primary weapons.
> Battles 24-31 give all units their Orichalcum secondary weapons.
>
> After a mithril weapon is 'upgraded' into another as the default equipment, it becomes available in the HQ (unlimited
> stock) for the player during battle prep.

---

## 2. The rules in engine terms

Addresses are S3's engine (the Definitive's); S1's and S2's content runs on it through the scenario layer
(`SCENARIO_BANKS.md`). The key of a challenge stays (bank, battle id) (`BATTLES_DESIGN.md` section 2).

| Rule | Engine terms |
|---|---|
| **Battle N** | The owner's chrono cut (`Work/incoming/chrono_2026-11-11/chrono cut.xlsx`) numbers each scenario's battles B1-B30 (S1, S2) and B1-B31 (S3). Battle N's id (game state +0x18) is the scenario's first id + N for N <= 29: S1 0x01-0x1D, S2 0x29-0x45, S3 0x51-0x6D (`SCENARIO_BANKS.md` 15.3). The last ones are several ids: S2 B30 the Ruins 0x46-0x4D (eight rows), S3 B30 the Ruins of the Wise L1-L9 (0x6E-0x73, 0x75-0x77) and B31 L10 (0x74); S1's B30 has no id of its own on the disc (CB-2). |
| **Unlocked once completed** | A battle is completed in a story save when its won flag 0x380 + (id & 127) is set (`x007_battle`, x007.c 4150-4151): save +0x1AC + 0x70, 16 bytes. Recorded as a bit per (bank, id) in SF3GLOBAL's challenge block (section 5). |
| **Pool: recruited across all saves** | A character is recruited in a save when its force nibble is not 0: the save's event flag bytes 0-0x1D hold the nibbles of ids 0-59 (`SAVE_FORMAT.md` 9, +0x1AC). Recorded as a bit per (bank, character) in the challenge block. |
| **Campaign complete opens every pool** | A COMPLETE save of that scenario (the file X1DREAM's complete save writes; `SAVE_FORMAT.md` decisions 5, 6) sets the bank's "complete" bit; then that bank's maps take any character with a recruited bit in any bank *(how a COMPLETE save is told apart in the unified format: to read in step 2, unproven)*. |
| **80 XP per battle** | Record +0x95 EXP. The engine's rule (X031 0x0604D4F0, X033 export 3 0x06078024): at 100 EXP a level (+0x13), the rest x 7/10; unpromoted classes (class <= 0x1F) stop at 20, EXP held at 99. The launcher uses X033 export 2 (level to N, 0x06078D90) and export 3 *(the build-time tool runs the same rule: `simulate`)*. |
| **Promotion** | X033 export 1 set class (0x060785CC): +0x78 = class, level and EXP to 0, the 0 -> 1 level-up adds the promotion bonuses. P1 = class + 0x20; P2 = the promotions table (X024 0x0028E1F4, S3 only). When a unit promotes is not in the rules (CB-5). |
| **10 / 6 WXP per battle** | Weapon skills at record +0x62: four {type, level 0-3, u16 points}; a level at 70, 150, 250 points (`ENGINE_NOTES.md` "Weapon skills"); X002 export 54 adds points. 10 x N on the primary type: skill level 1 from battle 7, 2 from 15, 3 from 25; 6 x N on the secondary: 1 from 12, 2 from 25 (3 never by battle 31). The join's points (characters table skill1-4_points) are ignored. |
| **Primary weapon type** | "Initially equipped": the characters table's starting weapon (X033's starting row; its item's type, item row +2). "Highest rank": the skill type with the most points. The tool takes the first, else the second; if the unit's class can't use it (class row +115 weapon types), the class's first type. |
| **Secondary type** | Among the class row's four weapon types (+0x73..+0x7A) other than the primary: a melee primary and a ranged type: the first ranged type in slot order; all the same range: the highest id. "Ranged": the type's longest range among the disc's items (item row +0x0A range_max) is over 1: on every disc that makes Knife (1-2) and Spear (1-2) ranged, as Arrow, Quarrel, Shell, Shuriken, Tomahawk and Anchor (CB-6). A ranged primary with melee others (S2's and S3's Arthur, a Spear user) is not covered (CB-6). |
| **Friendship 2 per battle** | The pair table at 0x060304E0 + (b - 1) b / 2 + a (a < b), points -100..100 (`x002_friend_points` 0x0602B074, `x002_friend_add` 0x0602B0F0, X002 exports 28-29). Levels at 0, 10, 20, 30, 45 (X013 0x06087270); a Soulmate needs 45 and a roll. 2 x N points with the round-32 cap of 44 reaches the cap at battle 22 (CB-3). |
| **Highest tier equipment** | Equipment = the weapon (record +0x2C) and the accessory (+0x2E) (X002 0x0602BE40: type 10-99 weapon, 100+ accessory). "Tier" read as the weapon's attack (item row +6), then its attack rank (+8), then its price (+0) (CB-10). Equip checks as X002 export 42: the class's weapon types, item row +4 requires (1 promoted, 2 twice promoted, 4 the hero list X002 0x0602D544, 8 male, 16 female). |
| **Most recent shop** | The last town with a shop before battle N in the chrono cut; a town's shops are the scenes' X023 calls (shop id: weapons < 100, items 100+; list = id % 100, + 20 for item shops). X023's 41 lists (`ENGINE_NOTES.md` "The shops, X023"); shops are unlimited. |
| **Special deals** | Entering a shop of town k adds the deal lists 0..k (X023 0x0607D7BC; S3 and the PD: each list waits for a story flag 0x674..). Each deal item once (it is a sold-back rare item). The leaving offer (haggle lists, 0x0607D7F8, one time in eight) is not counted (CB-8). |
| **Found so far** | Chests and locked chests (each scene file's talk table, header slot 1: action 0x01000000 \| item, flags 0xF00..), barrels (monster 0x5F slots' +6 item), and the scenes' gifts (`x022_give_item_force`), in towns before battle N and in battles before N. Monster drops are not counted (CB-13). One each: "unique". |
| **Unique items to the earliest members** | Found and deal items are handed out in join order (first battle the character can take part in, then id) (CB-11). |
| **Battle preparation** | The bprep overlay (`OPT_BATTLE_PREP`, `_BPREP.BIN` at 0x06078000, `tools/decomp/bprep_build.py`) before each challenge, its HQ the challenge's pool: the depot (0x060311A0, a nibble 0-9 per item id) holds the found items not handed out, the replaced mithril weapons and special weapons. "Unlimited" stock does not fit a 0-9 nibble: the overlay refills those items to 9 whenever it opens (CB-19). |
| **Starting items** | The record's four item slots (+0x30, s16 each). Unpromoted: Healing Herb (the discs: Medical Herb 0x54) + Antidote Herb (0x5A). Promoted: Healing Drop (0x55) + Fairy Powder (0x5B). P2 "priest and mage casters" (every weapon type of the class row Rod 0x3C, Wand 0x3D, Ankh 0x3E or Staff 0x3F, and Pendolf, a Beak user): Goddess Tear (0x58) for the Fairy Powder; P2 "heroes, dragons, werewolves, dragon men" (a class name on the character's path containing Hero, Dragon, Wolf: Synbios, Julian, Medion, Frank, Cyclops, Thousand on S3's disc): Potion (0x56) for the Healing Drop. The ids are each disc's; the Definitive maps S1's and S2's through the item registry (`Work/registry/items_remap.csv`). P2 exists on S3's engine only (the promotions table): S1's and S2's challenges never reach it unless the Definitive gives their characters second promotions (a question only if so). |
| **Accessories in order of attainment** | The accessories found, then in the deals, then in shop stock, in story order; each to the earliest-joined member who can wear it and has none (CB-9). |
| **Blacksmith weapons** | The forge's material table (`tools/data/blacksmith.py`; S3 X027 0x0607D830, 40-byte rows {material, weapon type, 8 x {weapon, weight}, price}): material 0x65 Large Mithril, three weapons per type at weights 50 / 30 / 20 = highest, middle, lowest chance; Orichalcum (material 0x11E) one weapon per type, S3 only. From the owner's battles the slot's weapon is the forge's, whatever else is in reach; the weapon it replaces goes to HQ, and an earlier mithril default goes to HQ unlimited. The mithril weapons require a promoted class (item row +4 bit 1): a unit still unpromoted at the owner's battle can't hold it (CB-7). |

## 3. What stands from the 22 Nov design, and what changes

**Stands** (`BATTLES_DESIGN.md` section 4): the way in (4.1: the opening menu's "Challenge Battles", a challenge played
outside any story save, nothing written to a story save); the key (bank, battle id); progress as 4 bits a battle (4.2:
the best level 0-5 and the Innovator flag); the launcher's sequence (4.4), now with the force built by the rules of
section 2 and the battle preparation before X007; levels 1-4 the engine's difficulty presets and Vandal at level 5 (4.5,
4.9, round 31: no raise for Vandal and Innovator by default, the four presets for Vandal too); Innovator's turn limit and
its refusal text (4.8, round 31); the reward bits as a placeholder (4.10); the challenge suspend save in a small format
of its own (round 31); the Ease of Use mod that unlocks every battle from the start (round 31).

**Answered by the new rules:** B-1 (the player picks from the pool and changes equipment at the battle preparation;
round 30 said the same: "customise their force based on the entire roster"); B-5 (battles won in a story save,
tracked in the global file; round 31 had chosen this).

**Changed, each a question in section 8:**
- Forces: 4.6 "preset levels and promotions per battle" (round 20) and round 21's "Force members aren't set, only levels
  and equipment" become levels, skills, equipment and items worked out from the battle number (CB-4, CB-5, CB-16).
- Friendships: 4.7 "random, weighted by the time in the party" (round 20) and round 31's "2 points per pair x the
  difficulty preset x the battle number; past 12 deployed, an extra point per pair counted backwards" become "2
  friendship points per battle number, based on the order in which they're picked"; the 44 cap (round 32) is the
  "provisional" Soulmate rule (CB-3).
- Innovator: "all Innovator parameters are handcrafted" (round 31) is not mentioned in the new rules (CB-16).
- The global file: round 25 "global is only set from the main menu, never in game ... for now" against "tracked via the
  small Global save file" (CB-14).
- The PD: 3 Dec "The PD battles are rolled into Challenge Battles"; the new rules name S1, S2 and S3 only (CB-15).

## 4. The data per scenario (the tool)

`python -B tools/challenge/challenge_tables.py [--tags S1,S2,S3] [--out DIR] [--promote 10] [--p2 20]` (plain python
with openpyxl; about 1.5 minutes for the three discs). It reads from the player's discs through `tools/data` (items,
characters, character_classes, promotions, classes, shop_lists, shop_deals, shop_rare, shop_calls, blacksmith_materials,
scenes) and the randomizer's placements (`tools/randomizer/scenario.py`: chests, locked chests, barrels); joins and
gifts from the screenplay workbook `Work/script/screenplay/<tag>_screenplay.xlsx` when it exists (it is made from the
player's discs by `tools/text/screenplay_sheet.py`). What it holds itself is project knowledge, not disc data: the
battle numbering, the towns between battles (the chrono cut) with their scene files and shop ids, each scenario's
character ids and the rules' item names.

Each workbook (`challenge_S1.xlsx` ...): **About** (the readings used), **Battles** (N, ids, files, place), **Characters**
(first battle, where the join was read, joining class, class path, weapon types with their ranges, primary and
secondary type and why, the P2 item groups), **Kit** (for each battle, every member joined by then: class, level and EXP
by reading A and C, WXP and skill levels, friendship, the primary and secondary weapon and where they come from, the
accessory, the items; then the HQ), **Shops** (per battle: the most recent town's lists, deals, leaving offers),
**Found** (every chest, barrel and gift in story order), **Unplaced** (chests in files the town table doesn't place: S1's
optional shrines and Lookover ruins, S3's debug battle 399), **Blacksmith**, **Items**.

**How "found so far" is read:** a chest, locked chest or barrel of a town's scene files counts from the battle after the
town's place in the chrono cut; one of a battle's own file from the next battle; a gift where the screenplay has it.
Revisited towns (S1's Vagabond, S2's Saraband, S3's Destonia and the Flagship) give every chest at the first visit that
holds its file. The optional areas (S1's Ancient Shrines 0x1E-0x21 and their ruins) are left out (Unplaced).

**Limits of this reading** (for the owner to check in the sheets, the main deliverable):
- **Join points** are read from the screenplay's join calls (`bank_s1_x022_join`, `x022_join_force`, `x022_join_force2`,
  `x002_force_join`, `x002_force_set`) and placed by the town table; where the scene is in no town, the screenplay's own
  order gives an ESTIMATE (marked); where no call was found the character has no first battle ("not read": S1 Kahn,
  Horst, Ratchet; S2 Waltz, Zero, Julian, Donhort, Hera, Robby, Penko; S3 most of the S1 and S2 members and Rogan,
  Harold). In the challenge mode itself the pool comes from the saves (section 5), so join points only order the unique
  items and give reading A's levels.
- **S3's deal lists** wait for story flags (0x674..); the tool counts a list once its town is reached.
- The equipment pick is the rules' reading CB-10 (attack, attack rank, price).

## 5. The global file SF3GLOBAL: the challenge block

**Today** (`SAVE_FORMAT.md` 11.1.3, built 24 Nov 2026, `decomp/include/save_global.h`): 48 bytes, 2 internal-memory
blocks: +0 size, +4 sum, +8 word 0xF3A0, +12 "SF3GLOBAL", +24 format 2, +25 the blocks present (1 options, 2 the
challenge block, not built), +26 the challenge block's offset (reserved: +48), +28 the 20-byte options block. Resident
copy 28 bytes at 0x060FC444 (the 192 free bytes at 0x060FC440, `RAM_SLACK.md`). Read at every boot (X032 export 2,
`SG_READ`), written only by the main menu (`SG_WRITE`).

**The block (format 3; design):** fixed size, five banks always present (the rule of 11 Nov 2026: no variable-size saves).

| Offset in the block | Size | Field |
|---|---|---|
| +0 | 2 | "CH" |
| +2 | 1 | the block's format |
| +3 | 1 | banks (5: S3, S1, S2, PD, Gaidens; `banks.h` numbering) |
| +4 | 1 | complete: bit b set once a COMPLETE save of bank b was seen |
| +5 | 3 | spare |
| +8 | 5 x 16 | unlocked: a bit per (bank, battle id 0-127), set when a save of that bank has the won flag |
| +88 | 5 x 16 | recruited: a bit per (bank, character id 0-127: the engine's wide limit 126), set when a save of that bank has the character's force nibble |
| +168 | 5 x 64 | progress (`BATTLES_DESIGN.md` 4.2: a nibble per battle id, the best level 0-5 and the Innovator bit) |
| +488 | 64 | reward bits (placeholder, 4.10) |
| = 552 bytes | | |

The file grows from 48 to 600 bytes: about **11 internal-memory blocks** *(estimate, the formula of `BATTLES_DESIGN.md`
4.3)*; a Standalone save and the file 337 of 510 blocks, the largest Synchronology save and the file 420. The block is
not resident (only the Challenge menu reads it, with X032 loaded); the reward bits, once there is a reward list, go to the
resident copy (64 of the 164 bytes still free at 0x060FC440, shared with other wants).

**Where it is written** (recommended, CB-14 A): **from the main menu only**, as round 25 has it. Opening "Challenge
Battles" runs a scan with X032 loaded: for every story save the backup library lists on both devices (SF3DEF1/2/3_nn,
SF3SYNC_nn, SF3_PREM_nn), read the save's flag block (+0x1AC: won flags at +0x21C, the nibbles at +0x1AC..+0x1C9; a
Synchronology save's per-bank won flags from its campaign block when the numbering is on, `SCENARIO_BANKS.md` 15), OR
the bits into the block, set the complete bit for a COMPLETE save, then write the file once if anything changed. A save
deleted later keeps what it gave ("at some point"). The bank of a won flag: with the Definitive's one numbering the id
says it (124 unique ids); a Standalone's save is its own bank. Cost: one directory listing and one read of each save
*(estimate: a fraction of a second per save from internal memory; to measure)*. The alternative (CB-14 B) writes the
global file at every story save (X032 is loaded then): no scan, but it is "in game", against round 25.

## 6. The challenge's own data on the disc

The tool's Kit tab is what the build writes, per bank, as a file the launcher loads (`_CHALL_n.BIN`, one per bank
*(estimate)*): per battle, per character of the bank's pool {class, level, EXP, 2 x {weapon type, skill points}, weapon,
secondary weapon, accessory, 2 items} = 16 bytes *(estimate)*, 60 characters = 960 bytes, plus the HQ list (up to 96
{item, count} = 192 bytes) and the battle's town and story-flag list: about 1.2 KB a battle, 31 x 1.2 KB = 37 KB a bank,
about 150 KB for S1, S2, S3 and the PD on the disc. In RAM only one battle's slice (1.2 KB) in the launcher's overlay. A
character from another bank (a completed campaign) takes this bank's row for its class line when it has one, else its
own bank's at the same battle number (CB-18).

## 7. The build plan

Code room below is the packed build's free bytes with no switch on (`tools/builder/codespace.py estimate([])`, main
22f0f63c): X002 1,104; X003 3,344; X007 4,236; X023 1,200; X026 2,220; X027 1,268; X032 3,104; X033 680; X039 13,844.
The owner's plan preset leaves less (the fit decides at each step). Tier (owner, 10 Dec): Challenge Battles is a mod
(Tweaks/Packages/Mods, the lowest): a part that doesn't fit its module goes to the cartridge code block (CART_CODE),
never a new module; the resident parts stay small for that reason.

| Step | What | Code room *(estimates)* | Needs | Touches |
|---|---|---|---|---|
| 1 | **The data at build time**: this tool as a builder step (the player's discs; the owner's answers turned into its readings), writing `_CHALL_n.BIN` per bank; the builder's Challenge item in the catalog (`adds: challenge`), its wording in wording.xlsx | none (build time) | the answers CB-1..CB-13, CB-18 | the screenplay workbook as an input (or the join table checked by the owner, CB-1) |
| 2 | **SF3GLOBAL format 3**: the challenge block, the scan (`SG_SCAN`), the write; format 2 files read as "no block" and kept | X032 export 2: +500-700 B, or the scan's loop in X039 (13,844 free; X039 already holds `sg_apply`, `sg_prep`) and +100 B in X032 | CB-14 | `save_global.h`; the Campaign select's Options (`SG_WRITE`) unchanged |
| 3 | **The Challenge menu**: the Campaign select's new entry; the list of banks and battles (unlocked, best level, Innovator), the level / Innovator choice | an overlay at 0x06078000 (as bprep), 2-3 KB; nothing resident | step 2 | **in5** (begin-import-check, X1DREAM's Begin path and the previous-adventure check): the same menu; build after in5 merges |
| 4 | **The launcher**: the bank entered, the game state built (records via X033 exports 1-3, skills via X002 export 54, equipment via X002 export 45, friendships via export 29 or the pair table, force nibbles, the depot as HQ, difficulty flags 0x11C/0x11D, gold), the battle's story flags *(unproven: the flags each battle's scene tests, from the scene C)*, then the battle preparation, then X007 | an overlay at 0x06078000, 2-4 KB (it loads bprep over itself last) | steps 1-3 | **wf8** (the Synchronology's switch table): a challenge must enter its bank as a single battle, never `BANK_MODE_CUT`, so no hand-over fires; the scenario layer has 12 B left with a Gaiden bank (`BATTLES_DESIGN.md` 3.2): the challenge test goes in X039 or X002, not the layer |
| 5 | **Battle preparation in challenge mode**: the pool as the member list, the HQ as the depot, unlimited items refilled to 9 each time it opens, no Leave to the field | bprep overlay +300-500 B (no resident cost) | step 4 | **bprep** (`tools/decomp/bprep_build.py`, `decomp/s3/bprep.c`, the fu4 bprep-step5 branch): a mode flag in its table |
| 6 | **The end**: X007's result to the launcher, the menu records the level / Innovator bit and writes SF3GLOBAL (the main menu, round 25) | resident: the return path and the turn-limit check, 60-100 B, X007 (4,236 free) or X039 | steps 2-4 | **xsfit** (Extended Spells' room in X002/X003): nothing in X003; X002 only if the return hook lands there (avoid: X002 has 1,104 free and Extended Spells needs it) |
| 7 | Innovator (fixed forces, turn limit), Vandal (sets), rewards | as `BATTLES_DESIGN.md` 4.8-4.10 | the reward list, the mod brief | |

Tests at each step (when the code exists): real play first; any state the game could not produce (a built challenge
force) is SYNTHETIC and labelled; an object comparison with the switch off (identical) and the fit for S1, S2 and ALL.

## 8. Questions for the owner

Each stands on its own; the options are lettered A, B, C in the order shown, the recommended one first. The sheets use A.

- **CB-1 (whose characters make S3's pool).** An S3 save also holds the S1 and S2 characters who rejoin in S3. A) They
  count for S3's maps once recruited in an S3 save (the save shows them recruited, and S3's story has them fight).
  B) S3's maps take only S3's new characters (ids 0x28-0x3A) until S3's campaign is complete. *Also asked:* please check
  the Characters tab's "First battle" column; rows marked ESTIMATE or "not read" need the battle the character joins.
- **CB-2 (battles of several parts).** S2's battle 30 is the Ruins (seven floors and the bottom floor: eight battle ids),
  S3's battle 30 the Ruins of the Wise L1-L9 (nine ids) and 31 L10; S1's chrono cut has a B30 after the Titan of Aspia
  (0x1C, 0x1D) but the disc has no further story battle (0x79 "Battle for Aspia" is a row the story doesn't reach).
  A) A multi-floor battle is one challenge played floor after floor as in the story, one result; S1 has 29 challenges.
  B) Each floor is a challenge of its own with the same battle number. C) Only the last floor is a challenge.
- **CB-3 (friendship and Soulmates).** "2 friendship points per battle number, based on the order in which they're
  picked". A) Every pair of the picked force starts at 2 x N points, capped at 44 (round 32), so no pair starts as a
  Soulmate; the pick order only matters past the cap's reach. B) Each unit has 2 x N points only with the units picked
  before it in order (the first pick none, the twelfth with eleven), capped at 44. C) Round 31's rule: 2 x N x the
  difficulty preset, past 12 deployed an extra point per pair counted backwards by id.
- **CB-4 (what the 80 EXP add to).** A) The character's joining class and level, then 80 EXP for each battle from the
  first one they can take part in up to N (the engine's level rule; S3's Synbios starts as a level-15 Hero). B) The
  joining class and level plus 80 x N whatever the join. C) Level 1 of the joining class plus 80 x N (every unit the same
  level). The sheets show A and C side by side.
- **CB-5 (when a unit promotes).** The rules say what changes at promotion, not when. A) P1 at level 10 (the church's
  minimum) and, in S3, P2 at P1 level 20: in the S1 sheet every member at battle 21 but Penn (joined at 17) is promoted
  and can hold the mithril weapons. B) P1 at level 20 (the unpromoted cap): S1's early members promote at battles 27-29,
  after the mithril weapons start at 21 (CB-7 then matters for most of the force). C) The test-driver rule (P1 after
  battle 10). *Also (S3):* the church offers P2 only once story flag 0x15F is set (X024's decision, -3); the sheets
  ignore it; A) keep ignoring it, B) no P2 before the battle after which the story sets it.
- **CB-6 (which types are "ranged").** On the discs Knives and Spears reach 1-2, so the rule makes Synbios's secondary
  the Knife and Dantares's the Spear. A) Use the discs' ranges as they are (Knife and Spear count as ranged). B) Ranged
  means 3 or more (Arrow, Quarrel, Shell, Shuriken, Tomahawk): Synbios's secondary becomes the highest id of his other
  types. *Also:* a ranged primary with melee other types is not in the rule (with reading A: Arthur, whose Spear primary counts as
  ranged): A) the highest id of the others, B) the first melee type.
- **CB-7 (mithril weapons and unpromoted units).** Mithril weapons need a promoted class. A) A unit still unpromoted at the
  owner's battle keeps its best other weapon; its mithril weapon waits in HQ. B) The challenge lets it hold the mithril
  weapon anyway (the equip rule lifted for challenges).
- **CB-8 ("special deals").** A) The shop's Deals lists (towns 0..k, each item once); in S3 a list counts once its town
  is reached even before its story flag. B) Also the leaving offers (the one-in-eight rare offer on leaving a shop).
  C) Deals only once their S3 story flag would be set.
- **CB-9 (accessories "in order of attainment").** A) The first accessory attained goes to the earliest-joined member who
  can wear it, the second to the next, and so on. B) In the order the player picks the force.
- **CB-10 ("highest tier").** A) The highest attack, then the weapon's attack rank, then the price. B) The highest price.
- **CB-11 ("earliest force members first").** A) In join order (the first battle a character can take part in, then
  the id). B) In the order the player picks.
- **CB-12 (which battle number counts).** A) A challenge of battle N uses N: 80 x N EXP, 10 x N WXP, the blacksmith
  battles as listed, items found before battle N, the most recent shop before it (as the sheets). B) N - 1 (the state a
  save made just before battle N would have).
- **CB-13 ("found so far").** A) Chests, locked chests, barrels and gifts before the battle; monster drops not counted
  (they are random). B) Also the drops of the battles before.
- **CB-14 (writing the global file).** Round 25: "global is only set from the main menu, never in game ... for now".
  A) The Challenge menu scans every story save when it opens and records completed battles, recruited characters and
  completed campaigns (nothing written in game). B) Every story save also updates the global file (X032 is loaded then):
  no scan, but a write during a campaign.
- **CB-15 (the Premium Disc).** 3 Dec: "The PD battles are rolled into Challenge Battles"; the new rules name S1-S3.
  A) The PD's battles become challenges once won in a PD save, with S3's rules at battle 31 (the PD uses S3's roster).
  B) Leave the PD out until the S1-S3 challenges work.
- **CB-16 (levels, Vandal, Innovator under the new rules).** A) Levels 1-4 are the engine's four difficulty presets and
  Vandal level 5, all with the force the new rules make; Innovator stays fully handcrafted (round 31: fixed force,
  equipment, friendships). B) Innovator also uses the new rules' force, with its turn limit only.
- **CB-17 (rewards).** A) Keep the reward bits as a placeholder (64 B) until the reward list arrives. B) Leave rewards
  out of R9.
- **CB-18 (another scenario's characters on a completed campaign's maps).** A) They come at this map's battle number by
  their own scenario's rules (their own class rows, joins and shops). B) By this map's scenario's rules (its shops and
  forge).
- **CB-19 ("unlimited stock" in HQ).** The depot holds 0-9 of an item. A) The battle preparation refills the unlimited
  items to 9 each time it opens. B) A separate unlimited list in the battle preparation (more code in the overlay).
