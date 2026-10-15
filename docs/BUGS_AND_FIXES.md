# Bugs and fixes register

Every known bug and fix, so the merged campaign can carry them as one coherent patch instead of a
stack of separate patcher mods. Sources: the SF3Translation V25.1 patch wizard (`Patches\*\metadata.json`,
11 Oct 2026), the SF3X notes, and the S3 vs PD engine comparison (`ENGINE_S3_VS_PD.md`).

**How each fix reaches the merged game.** S1 and S2 content will run on the S3/PD engine, so:

- **Engine fixes** must be in our engine code.
- **S1/S2 engine fixes** only matter if the S3/PD engine doesn't already behave correctly. Each
  needs a check, not a port.
- **Content fixes** (scene, battle or map files) are re-applied when that content is ported.

Status: **open** = not yet in the merged build. SF3Sync is applied on its own (no other patches unless the
README names them, the owner 13 Oct 2026), so every fix the campaign wants has to be in this build.

## 1. Engine fixes for the S3/PD engine

| Fix | Patch module(s) | Discs patched | Notes |
|---|---|---|---|
| Garosh levelling (loses stats at 20–29 after final promotion) | X031, X033, X046 | S3, PD | **Done in build 47** (`tools/fixes/build_fixes.py`, the `fixes` step of `build_unified.py`): his stats row (character 36, class 0x4C; X033 row 119, copies in X031 and X046) has 0x0C where its growth curve goes on to 0x79; set to 0x79 (same result as the wizard's fix) |
| Irene healer XP after final promotion | X013 | S3, PD | **Fixed in SF3X build 45:** X013's healer-class list (0x060825CC) gains Irene's final class 0x4E through its three callers (`cart/rules.c x013_healer`); the wizard's own patch rewrites the code SF3X's special-attack hook uses |
| Kraken head/arms ignore Support and Slow | X019 | S2, PD | **Applied at port time (build 43):** `port_scenes.py` `stat_fixes` for banks 2 (records 0xA4, 0xA5) and 3 (0x49, 0xA4), +0x3E = 0x1919 as the wizard's patch. S3's own records 0xA4/0xA5 have the same zeros, but no S3 battle table places them (checked, build 46): nothing to fix there |
| Unpromoted characters play promoted battle music | X007 06056698 | S3 | **Done in build 47** (`tools/fixes/build_fixes.py`, the `fixes` step of `build_unified.py`): X007 0x0605D714 (party music, force x tier) gets S2's unpromoted tracks: 0x01 for Synbios's force, 0x03 for Medion's (Julian has none) |
| Difficulty options ordered and named (Standard, Hard, Harder, Insane) | X012 | all | **Done in build 47** (`tools/fixes/build_fixes.py`, the `fixes` step of `build_unified.py`): X012's two difficulty flag literals (0x06075126) were in the wrong order (0x11D, 0x11C); swapped (the wizard's Difficulty Fix) |
| Thanatos combat animation changed on the PD | X014, EFFECT.BIN | PD | **Done in build 52 (PD version, the owner):** `tools/fixes/build_fixes.py` `thanatos_pd` puts the PD's EFFECT.BIN slot 69 in S3's slot 22 (Thanatos's only), relinked from the PD's addresses to S3's with the map the two discs' slot-22 builds give (61 addresses, MGCIRCLE.BIN's file id); checked in battle (unified44/45) |
| PD 60-character limit | X002 | PD | Superseded by SF3X's roster extension |
| Poison can push current HP below 0 | X013 060810B8 | (PD fixed it) | **Fixed in SF3X build 13** (hook on the unit-down call clamps HP at 0) |
| Battle start doesn't wait for the CD read queue after the sprite preload | X007 0605A1D0 | (PD fixed it) | **Fixed in SF3X build 13** (map loader hook waits for the queue first, as the PD) |
| Turn-list stack buffer of 78 entries can overflow (force + allied guests); worse with SF3X ids to 126 | X007 0605A1D0 | (PD: 128) | **Fixed in SF3X builds 11 and 13:** both lists written into it are capped at the buffer |
| Force-member list overruns 120-byte stack buffers: the enumerator writes up to 60 ids + a -1 end mark (61 halfwords); with 60 members listed the end mark lands on the caller's saved return address. Crashes at the end of every battle (X002 0602B7FC, won or lost) and in four field functions (X008) | X002 0602B7FC; X008 0605946C, 060594D4, 06059940, 06059A4E | none (the PD's enumerator and callers are identical) | **Fixed in SF3X build 14** (hook 33 `enum_short`: those callers get at most 60 halfwords, no end mark when full; all five use the count). Only reachable with a full 60-member list, so the stock games never hit it |
| Mode-3 force lists (members on the current battle side) into small stack buffers: 16 entries in X007 060594D4, 30 in X013 0608649A | X007, X013 | none | Latent: fine at stock deployment sizes. Must be widened before battles deploy more than 15 units (the "more unit slots" work) |
| HUD keeps the last hovered unit's face after map-cursor mode | X007 0605A1D0 | (PD fixed it) | **Fixed in SF3X build 42** (hook `x007_cursor_mode` on the call at 0x0605A7F6: the unit's sprite restored before, the HUD face again after, through hook 5) |
| Kill EXP uses S1/S2's tier boundary: P1 classes 0x40-0x47 count as P2, P2 gets +20 instead of +30 | X013 060822C4/CE | none | **Fixed in SF3X build 42** (two constants: > 0x47, +20; now as damage EXP and X002 0x0602A7F8) |
| Boss rules (Abdark 0x56, Colossus 0x6A, Kraken Head 0xA4 with flag 0x135) also fire for party units with those class ids: David (Commando 0x56), Unoma (Hermit 0x6A) | X013 06080432, 06083B9A | PD: snapshot only, party units skip the block | **Fixed in SF3X build 42** (both compares in place: the id test comes first, party units take the normal path) |
| Elbesem Staff (type 0x3F) shows sword hit sparks | X014 060907B0 | none | **Fixed in SF3X build 42** (types 0x3C-0x3F by one range test in the same 12 bytes) |
| Dead allied guests included in the command-0x61 unit list | X002 0602A958 | (PD fixed it) | **Fixed in SF3X build 11** (guest-list hook requires HP > 0) |
| Blizzard / status 0x40 hit movement type 5 flyers | X013 0608443C, 06085D00 | (PD fixed it) | **Ported in SF3X build 52** (in place): the check spares movement types 5 and 6, and spell 68 goes through it (S3 set its status unconditionally); test_states 40 |
| Party units' status nibbles (+0x9A) never reset between combats; S3's boss list matches by class id, which party classes can share | X013 0608030C | (PD fixed it) | **Ported in SF3X build 52** (`cart/battle.c x013_snapshot`): +0x9A = 0 for every party unit after each snapshot; test_states 40 |
| Confuse-family level index: levels 3-4 act as level 1 | X013 06085458 | (PD fixed it) | **Ported in SF3X build 52** (three compares, in place): > 0 instead of == 1. No unit on any disc casts Confuse above level 2 yet |
| SF3X bank data cut to 16 bytes on every cold boot (since build 23): `bank_boot` copied the byte count 1ST's loader returns, which is always 16, so ported banks' monster stats, battle music, portraits, scenery, models and shops read zeros after a real boot (save-state tests wrote the whole file) | cart/banks.c | SF3X | **Fixed in SF3X build 53**: the size comes from the file's GFS directory record (`docs/NEW_GAME.md`) |
| Pappets' beasts could join beside a full force: X019's room for "Monster" ally spots (12 minus Medion's force) counts only ids 20-39, and the merged roster puts other characters in his force | X019 060A0E68 | none (SF3Sync only) | **Fixed in SF3X build 46** (`cart/rules.c x019_force2_count`: every member of force 2; battles 328, 330-339, PD 5) |

## 2. Scenario 1 / 2 engine fixes: does the S3/PD engine already behave correctly?

| Fix | S1/S2 module | Check on our engine |
|---|---|---|
| Critical hit / counter 3% on characters, not weapons | S1 X002, X013 | **Resolved by S3's engine** (checked build 49): ported S1/S2 battles run on S3's X002/X013, which have the S2-and-later rule |
| Weapon 2nd/3rd affinity bonuses ignored (Holy, Demon …) | S1 X013 | **Resolved by S3's engine** (checked build 49): S3 X013 0x060816E0 collects both (type, power) pairs of the weapon and the accessory (item rows +0x0A..+0x0D) and 0x06081754 applies all four; S1's functions (0x060815B4, 0x06081648) have no S3 counterpart |
| Ratchet gets priest healing XP | S1 X013 | **Resolved by S3's engine** (checked build 49): S1's healer list has Ratchet's Steam classes (0x0A, 0x2A); S3's (X013 0x060825CC) has neither, nor his final 0x53 |
| Party members suffer enemy weaknesses (shared ids) | S1, S2 X013 | **Resolved by S3's engine** (checked build 49): S3 X013 tests a target's id against the demon/undead lists only for monsters (unit > 127, 0x06081838); S1/S2 tested party classes too |
| Titan's arms can't die at exactly 5000/4000 HP; JP-version Orb kill | S1 X013 | **Resolved** (checked build 49): SF3X's own Titan rule (build 40, `cart/rules.c x013_after_hit`) breaks the arms at HP <= 5000 / <= 4000, the fixed behaviour |
| Hagane gets little MP at 21–30 | S1 X031, X033 | **Resolved by S3's data** (checked build 49): S1's Hagane row (class 0x2C) has 0x1A at +0x10 where S3's row, used by the merged roster, has the corrected 0x24 |
| Hero placed in reserve (Leader Always Active, in testing) | S1, S2 X002 | S3's resize never benches the leader or Gracia. **SF3X build 42:** the actual leader (game state +0x100) can't be moved in Reserves and is put back in the active party before a battle deploys |
| Illusion on Penguin Flash instead of Plasma Shell | S2 X013 | **Resolved by S3's engine** (checked build 49): S3's Illusion list (X013 0x0608719C) has 0xC3 (Plasma Shell), not 0xC1 |
| Reserves usable in shops / blacksmith | S1 X023 + scenes | S3 already |
| Actors numbered differently (conditional actors) | S1 X008, X007 | **Fixed, SF3X build 66.** S1 gives ids only to the actors it places, S3 to every record: S1 scenes with conditional actors addressed the wrong actor or a missing one (X1BALSA's first-visit cutscene faulted). In the S1 bank the lists reach S3's placement without the NPC records whose condition fails (`cart/objects.c s1_list`) |

## 3. Content fixes to re-apply when porting scenes and battles

Build 49: the port extracts S1/S2 scene files with the wizard's scene fixes applied as they are (they work on
the player's own discs unchanged; `tools/fixes/wizard.py` SCENE_FIXES, applied by `tools/port/extract.py`),
so conversion, retargeting and item renumbering carry them. Status per row in the last column.

| Fix | Files | Scenario | Status |
|---|---|---|---|
| Elbesem Orb non-functional if Kahn's inventory full | X1RINJIN | S1 | Done by the port itself (S1 items: Rinjin's storage fallback gives the working Orb, 0xEF) |
| Storich HQ chicken appears unearned; Benetram as Vagabond advisor on revisit | X1STRI_H | S1 | Done (build 49, wizard scene fix) |
| Conrad's HP in Battle 20 reflects his state (cosmetic) | X1BTL120 | S1 | Left out: cosmetic (the wizard's General category); it rewrites the battle header stub the S1 conversion reads |
| Irene survivable on Insane in Battle 6 (self-heal once, 15% land effect) | X1BTL106, HRRAIL.MPD | S1 | Left out: an optional balance change (wizard QoL, off by default) |
| Silver Ring missing from HQ stash when inventories full | X1SERM23 | S2 | Not needed: only S2 v1.003; the S2 disc used is v2.000 |
| Syntesis can be in reserve at the arrest, losing the Saraband Key | X1SAR_E5 | S2 | Done (build 49, wizard scene fix) |
| Battle 27 barrels vanish on reload (flags shared with enemies) | X1BTL227 | S2 | Done (build 49, wizard scene fix); S2's flags stay per bank, so the clash was still there |
| Final battle: S1 characters' stats ignore equipment until first turn | X1BTL229 | S2 | Done (build 49, wizard scene fix; its recalculation sits beside SF3Sync's battle 69 rules) |
| Edmund's redemption scene restored (Stella spared, Edmund alive) | X1BTL312 | S3 | **Done in build 47** (`tools/fixes/build_fixes.py`, the `fixes` step of `build_unified.py`): the wizard's own patch, applied by the build from the player's wizard install (it works with SF3Sync unchanged). The patch's flags are battle 12's own: 0xC49 = the escape through the ruins (set in the battle when the force carries the Mountain Map, item 0xEB), 0xC47/0xC48 Edmund's state. The "Stella spared in S2" condition the wizard names comes from S2's outcome flags, which build 48 shares across scenarios (`CAMPAIGN.md`, Shared story outcomes) |
| Ruins of the Wise: no reward if the boss dies on its own turn | X1BTL330–339 | S3 | **Fixed in SF3X build 47:** a monster receiver (the boss fell on its own turn) becomes the force leader (`cart/rules.c ruins_reward_*`, hooks on the three reward literals of all ten battles) |
| S2's ruin maps not recognised at the ruins entrances (port bug: the maps became items 0x1E0-0x1E5, but the story battles' map checks still asked for 0xE9-0xEE) | X1BTL202, 203, 209, 214, 217, 224, 227 | S2 | **Fixed in build 50:** the 14 check sites (a local "does the force carry item r4" over X002 20/11) are listed in `port_scenes.py` S2 `items` and renumbered with the rest; found by an item audit of every S1/S2 scene (S1's six checks were already listed). Town chests and hidden items, X019 monster items and drops, and placement-table held items were checked in the same audit: all intact |

## 4. Optional changes (choose per campaign)

| Change | Files | Scenario |
|---|---|---|
| Titan defeatable with the Orb (JP behaviour) | S1 X013 | S1 |
| Kahn controllable in Battle 11 | X1BTL111 | S1 |
| Donhort controllable | X1BTL214–219 | S2 |
| S1 characters keep their real weapons in S2's final battle | X1BTL229 | S2 |
| Penn / Penko join at level 9 | X031, X033 | S1 / S2 |
| Silver Beak craftable in S1 | ITEM_CG, X002, blacksmith scenes | S1 |
| Gameshark weapons (Moogie Arrow) | X1BTL116 | S1 |
| Walcuray silent in Battles 4 and 28 | X1BTL304, 328 | S3 |
| Centaur movement in sand/desert eased | every X1BTL / S1 X012 | all |
| Haggle 75%, or haggle items become deals | X023 | all |

## 5. Quality of life

| Change | Files | Scenario |
|---|---|---|
| Blacksmith interface like S1, with gold shown | X027 / blacksmith scenes | S2, S3 |
| Blacksmith shows the item before you pay | X027 / blacksmith scenes | all |
| Bookcase (Biographical Encyclopedia) alphabetical | X025 | S2, S3 |
| Difficulty options and sound test without clearing the game | X018 | **Done in build 47** (`tools/fixes/build_fixes.py`, the `fixes` step of `build_unified.py`): X018 offers them while 0x060214D1 is set (X032 sets it for a cleared save; X018 is its only reader); its five reads load 1 instead (the wizard's way) |
| Reserves accessible in town menus | X017 | all |
| Enemy HP of 600+ shown instead of ??? | X011, X015, X017 | all |
| Jane can change weapon in the PD | X002 | PD |
| Shouted lines' windows can run off the screen edge (candidate; found by the story runs, 15 Oct 2026) | X022 say_keep (0x06070F26-0x06070F52 clamps the window centre by X003's measure 0x06039D44, which scales by the font size in force when called) | all: S3's own scenes too (X1HNSNOP after battle 1, X1BTL305) and S2's council (X1S2SRM1 0x97E, 0x98E, 0x990). Big-text lines ({000F}) come out wider than measured, so a speaker near the edge pushes the window ~10 px off. Not compared with a native S3 run yet |

## 6. Art and data

| Change | Files |
|---|---|
| Dantares' Paladin field sprite (from the PD) | **Done in build 47** (`tools/fixes/build_fixes.py`, the `fixes` step of `build_unified.py`): the PD's CBP01.CHP, from the player's PD disc |
| Jane holds the right weapon | **Done in build 47** (`tools/fixes/build_fixes.py`, the `fixes` step of `build_unified.py`): the PD's CBF59.CHP, CBP59.CHP and X8PC59X.BIN (Jane's combat model; S3's is a 2-byte stub) |
| Rogan's sprite usable when added | **Done in build 47** (`tools/fixes/build_fixes.py`, the `fixes` step of `build_unified.py`): CBPnn sprite sets start with character id nn; CBP41's six sets said 0x36, now 41 |
| PD portraits for final promotions (Synbios, Dantares, Irene, Julian, Medion, Edmund, Jane; mouths not animated) | **Done in build 47** (`tools/fixes/build_fixes.py`, the `fixes` step of `build_unified.py`): the PD's FACE32A/C/D, FACE64A/B/C/D/M and KAO files (000, 001, 006, 007, 020, 042, 059, 131) from the player's PD disc, plus the tables that point into them: X022's dialogue faces for Jane, Irene's and Edmund's final tiers; the 64x64 slot tables in X008, X017 and X025, where S3 shows Jane's final promotion from another character's slot (the PD has its own slots 62 / 182) |
| English title, loading, chapter and menu images | LOGO, NOWLOAD, STTL1, PD menu SPRs, ILLUST.ILD | Not included (the owner, 13 Oct 2026) |
| English translation (text, menu alignment) | X5 files; X003, X011, X017, X032, X044 |

## 7. SF3X issues (from the SF3X README and testing)

| Issue | Status |
|---|---|
| NPC speakers in battle cutscenes had no portrait (since build 7, `cart/objects.c`) | **Fixed, build 67.** X002 slot 67 (actor -> face) got the unit table instead of SF3X's cutscene-actor table; it now traces the call to the scene through X022's portrait functions (`ENGINE_NOTES.md`) |
| Frame-rate drop in HQ after Battle 1 in Beetle (seen since build 6) | Gone in build 10 (the owner, 11 Oct) |
| Hang after Battle 2's boss with a large force ("GENERAL UNDEFINED INSTRUCTION"): X007's victory list overran its 78-entry stack buffer (60 members + 48 empty enemy slots counted as guests) | Build 11 fixed that overrun, but it was not the hang. Build 13 still crashed at the end of the battle (won or lost) in Beetle: the jump to 0xFFFFAF92 is X002 0602B7FC's saved return address 0x0602AF92 with its top half overwritten by the force list's end mark (60 test-roster members + -1 in a 60-entry buffer). **Fixed in build 14**; checked in Beetle from the owner's state 5: the boss defeated (victory scenes play) and the battle lost (church) both run on |
| Reserves faces made from NPC portraits had garbage top rows (portrait read buffer 0x060B0000 not free) | Fixed in build 11 (read into the cartridge); in-game test pending |
| Some Reserves faces red garbage (Stella, Varlant, Braff, Tybalt, Crewart on page 4): the 62 KB face area filled up while paging, later faces failed and their cells drew garbage | Fixed in build 12: 768 KB area, plus a fallback face; all 61 test-roster faces checked across every page in sh2emu (state 7) |
| Defenda, Black Knight and Brute have no walking animation | Their monster sprites don't animate either; not a bug |
| Freeze starting a battle with extra characters (CD read queue) | Fixed in build 9 for SF3X's own reads; build 10 is installed but untested. The PD's battle-start queue wait (X007) covers the game's own reads too: port it |
| Active party refills to 12 from reserves (extra characters get benched by id) | **Fixed in build 42** (the owner: leader always active, no auto-fill): resize only trims, the leader stays active |
| Masked Mage "joined the force" message not shown | **Done in build 44:** after battle 2, when the join rule holds, `scenes/masked_mage` shows the join on the harbour (Piper's lines, Julian's reply, "Piper the Priest joins the force!") and goes on to S3's after-battle talk; reached through a conditional detour (`CAMPAIGN.md`). The same pattern serves any join after a battle (build 42: `recruit()`, `announce_flag`). Piper has no dialogue portrait yet (`dialogue_faces`) |
| Extra characters absent from HQ scenes | Open: the scene compiler exists (build 44); the owner plots the HQ actors, and the extra room is S1 battle 21's map (Saraband Prison) between S3's HQ and the monster room (`SF3X_OPEN_ISSUES.csv` 3) |
| Menus other than Reserves stop at 60 members | **Kept** (the owner, 14 Oct 2026): a force never passes 60 (about 30, at most 40-50). Open only for the PD's character select (`SF3X_OPEN_ISSUES.csv` 4) |
| Gracia-based and promoted-base recruits start promoted | Open: unpromoted versions as a new-game option, from the owner's CSV of join levels and stats (ROADMAP phase 1, 5) |
| 11 recruits on their base's graphics (art only on S1/PD discs, or none) | **Placeholder in build 60:** the ten without art of their own use the Masked Monk (monster 0x50) on every tier, so they stand out (the owner); `characters_ext.json` "placeholder". Their own models are being made (`SF3X_OPEN_ISSUES.csv` 24) |
| SGL max polygons lowered 1500 → 1000 by SF3X (1ST.BIN 0xC152) | **Back to S3's 1500 in build 44.** Measured in the busiest test battles (`ENGINE_NOTES.md`, SGL polygon limit): the limit bounds the polygon records (sized for 1500), not the job queue that grows toward SF3X's block; the queue peaks 16 KB below it at either limit and the block is never written. At 1000 an S1 battle asked for more than 1000 polygons in 21% of frames (up to 1368); those frames still drew the same as at 1500 (the count passes the limit by a whole model), so nothing visible was lost there, but heavier scenes could drop models |
| Boot stuck after SF3X build 63 (unified68, found in testing): the new piecewise data-file load read the file's header and then the whole file back to back; a second request for a file whose GFS handle is still busy never starts and 1ST's queue waits for good (the hazard `cart/cdload.c` documents). unified66/67 booted by timing luck, 40 reset timings included | **Fixed in build 64** (`src/sf3x.c cart_boot`): up to 64 KB the file is read whole as before; larger, in pieces, each after the file's handle is idle. Cold boots of unified69 and of a 104 KB data-file variant, 60 reset timings each: all booted |
| Developer debug mode (TCRF) | Patch exists for every disc; keep for testing builds only |
| Scenario select in place of the title (build 53): it took bank 0's scene 0 entry 1, which is X1OPMOV, the title, so Continue was only reachable through the S3 choice, and that choice dropped back onto the title | **Fixed in build 54:** the file menu's reset (X1DREAM, hooked) arms it, and Gabriel asks in his room after Begin and the name entry (`cart/banks.c dream_fade`, `NEW_GAME.md`) |
| S1/S2/PD new games kept S3's world: the file menu's reset puts Synbios's and Medion's S3-era forces in forces 1 and 2, and force values carry over between banks (S1 started with 35 characters) | **Fixed in build 54:** `bank_new_game` makes every character 0-59 leave and clears their force values before the bank's joins |
| Data file +0xEC used twice since build 51: the music block's offset overwrote the second hook table's address, so hooks 64 and up (the three ruins reward receivers, the four join-rule event slots: e.g. Piper after S3 battle 2) jumped through music data; S3 battle 2 crashed after the win | **Fixed in build 54:** the music block moved to +0xE4; the build refuses a clash; test_states 32b checks the built table |
| Plain NPC lines in ported S1/S2 scenes showed "?" or stray text ("Size"): the port shifted message ids in code but not in talk tables (field header slot 1: actor key, message action) | **Fixed in build 54 (port):** `port_scenes.py talk_ids` renumbers them (54 S1 scenes, 64 S2 scenes) |
| Dantares, Masqurin and Grace answered "?" in the Saraband HQ after battle 1 (the owner, unified83): HQs, inns and bars keep several talk tables and switch them in by story stage through X022 slot 10 (`set_talk`, r4 = the table); the port renumbered only the header's table (slot 1, which in S1's X1JIN01 is empty), so the switched tables kept the source disc's ids. 38 scenes switch tables (16 S1: the HQs X1JIN01, X1OBAJIN, X1RINJIN, X1STRI_H, inns/bars X1BAKAIN, X1MY_BAR, X1MAROIN ...; 22 S2: the HQs X1*JI, X1FNJIN, X1S_WJI5 ...). The same tables' actor keys missed the character-id remap: Julian (S2 0x1F) had no line in three S2 HQs | **Fixed in the port (unified84):** `port_scenes.talk_tables` (header table + every table passed to X022 slot 10) for the renumbering and `charmap.remap`'s talk keys. All 929 lines of the 41 scene rows checked against the source discs' text |
| The location banner on entering a scene named S3's place for the scene number in the S1/S2/PD banks ("Destonia Factory" in S1's Saraband, the owner) | **Fixed, build 67 (unified83):** X003's place base points at virtual names 0x1600 + scene, which `src/sf3x.c` resolves to the bank's place (`ENGINE_NOTES.md`) |
| S1 Saraband shop (X1S_SHOP) black in the story run's screenshots: no map polygons drawn | **Not a bug: the story runner.** S1's multi-room maps (S_RM01: room 1, the shop) draw one room through X006 slot 22's window, which the room's scene picks from flags 0x300-0x303 that the town's door handler sets before it takes the exit (X1SARA2: shop door = flag 0x303, exit 6). The runner wrote exit 6 without the handler, so the shop drew room 1's window. Pressing A at the door works (the owner: buildings fine) |
| No NPC portraits in ported S1/S2 scenes: the bank's NPC face table was copied in the source's 4-byte layout {s16 key, u8, u8}; S3's X002 slot 67 steps 6 bytes {s16 key, u16, u16} | **Fixed in build 54 (port):** the port writes S3's layout; Benetram and the council show their portraits in X1OP103 |
| S1 battle 1: Dantares's attack never loads (the owner, unified48): 1ST's CD load queue deadlocks. The current request (the party-turn music STAFF.SEQ, to sound RAM) can't go on while four open files' read-ahead holds 235 sectors of the CD block's 200 (X8PC01X.BIN, the model X014 waits for, 142 of them); the queue processor (0x06011CA0) pauses (0x0602154C) when the buffer is full and only a new request lifts the pause, while X014 only polls | **Watchdog, build 55 (unified54, `cart/boot.c cd_queue_tick`):** after 30 paused frames with the current request pending it closes the open files no queued request uses (read-ahead only, as 1ST's cancel does) and lifts the pause. Build 54's first version (unified51) closed every other file, X8PC01X included with its transfer under way, and work RAM was overwritten (the owner's blue screen; probably also the wiped backup RAM). Checked: lifting the pause alone does nothing (tried on the stuck state); 21 forced evictions during S1 battle 3 by cold boot, no fault. The stuck state itself can't show it (host writes don't reach the SH-2's cached words). **Confirmed by the owner in play (14 Oct 2026, unified56+).** |
| "Menu sounds" while S1 battle 1 loads (the owner): effect 0x200 once per unit placed | **Not a bug: debug mode.** The battle load plays 0x200 per unit only while byte 0x06023A1E (debug mode) is set; the test images carry the Enable Debug Mode patch. Without it (flag 0) no 0x200 is queued. Play images without `--debug-patch` don't beep |
| S1/S2 new games inherited S3's synchronicity defaults: X1DREAM runs X033 slot 6 (S3's no-import outcomes) before the select, and the bank switch carries shared flags, so Synbios's game started with 0x412, 0x420, 0x423-0x427, 0x42A, 0x45E, 0x463, 0x46F, 0x489 and 0x52D set (S1's own scenes test them) and Medion's with S2's 0x831 and 0x88A-0x88E | **Fixed in build 57:** each choice clears the shared outcome flags from its own story on (`campaign.json clear_outcomes_from`). Cold boot unified57: S1 starts with none set; S2 with S2's own defaults for S1's outcomes and none of its own |
| S1 combat backdrop corrupted, every combat on S1 battle 1's map (the owner, unified56: sky colour with black blocks and stray tiles in place of the houses): X007 loads the backdrop into VRAM correctly but relies on the battle map's header bit 0x08 (S2/S3) for X006 to put NBG0 in bitmap mode; S1's battle maps never set it, and S1's fields leave NBG0 in tile mode. Reached from an S3 scene it looked right (my test runs), from an S1 new game always wrong | **Fixed in build 59 (unified61):** `cart/banks.c x006_map_view` (hook 70 on X006's display set-up) sets the bit in RAM for S1 battles only (fields on the same maps untouched). Cold-boot S1 game -> battle 1: unified60 every combat in tile mode, unified61 bitmap mode with the Saraband backdrop |
| S1 battle 1 darker than S1 (the owner, unified56: "like S3B1's dark filter"): S3's per-vertex map light has a back-light step for maps with header byte 0 bit 0x20, which S1's engine lacks but 51 S1 maps set; every vertex of BTL01's light cache came out 0 (darkest). Native S1 B1 (the owner's states): same light angles and ramp, shading mean 16.2-16.6; ours 13.9 with 55% of vertices dark | **Fixed in build 57 (port):** `mpd.clear_backlight` clears the bit in S1's maps; S3's cache then equals S1's own for battle 1 (`ENGINE_NOTES.md`, map light direction) |
| The egg in a Saraband house (S1 X1S_RM02) hangs after its sound (the owner, unified56); the game slows: the ported scene asked X039 to stream S1's VOICE.DAT by S1's id 0x145, which on the merged disc is KAO088.DAT (6 KB), and waited for the clip's end for good (the CD stays "streaming", so the CD queue stands aside). The same in X1MARO_H, X1OBHONJ, X1RINJIN, X1STRI_H | **Fixed in build 57 (port):** X039 calls go through the port thunks (entry 7) like file loads, and S1's VOICE.DAT rides along as `_SF0145.DAT` |
| Boot stuck on "Now Loading" for minutes (the owner, unified54, after a reset): `cart/boot.c big_directory`'s second root-directory read (GFS, main thread) collided with a CD command from 1ST's queue processor, which runs from VBlank; GFS then polls forever. Depends on timing: 4 of 240 headless reset timings hang | **Fixed in build 56 (unified56):** the read holds the queue's own lock (0x06021548), as 1ST's enqueue does around its GFS calls. Reset sweep: 0 of the same 240 hang (`ENGINE_NOTES.md`, GFS root re-read race) |
| Grace/Masqurin's lines at X1OP103's door showed "?" (the owner, unified51): the id is stored to the message global in the delay slot of the speech call (`jsr @r13; mov.l r1,@(20,r2)`), which the port's id scanner did not follow, so it kept S1's numbering | **Fixed (unified52):** `tools/text/x5refs.py classify` checks the call's delay slot; 51 more S1 sites and 16 S2 sites renumbered |
| Only Masqurin's join announced (the owner): S1 joins the two with X022 12 (`join_force2`), whose message 0x3A names both on S1/S2, but ported banks carry S3's shared range, where 0x3A (unused by S3) names one | **Fixed (unified53):** ported banks take the source's 0x3A (`port_scenes.py JOIN_TWO`) |
| S1 battle 1's combats showed S3's ship backdrop with black blocks (the owner): the bank's combat scenery, model pairs and model files are set at battle start only if X014 is in memory then; after a cold boot it isn't at S1's first battles, so the whole battle used S3's tables | **Fixed (unified53):** X014's scenery lookup (0x06090468, five callers) goes through `cart/banks.c x014_scenery`, which sets the bank's tables first (hook 72). Combat test from a field state: Saraband's backdrop in battle 1 |
| No bank-data block alignment check: build 54's 6-byte NPC table made S1's table length odd, so every later block (leader/actor faces, combat scenery, new game) sat at a 2-byte offset and X014's scenery lookup faulted at the start of S1 battles (unified49; S2's table was even) | **Fixed for unified50:** the table is padded and `port_scenes.py` refuses misaligned blocks |
