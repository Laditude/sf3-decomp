# Character randomizer

A mod for the original scenarios (S1, S2, S3, PD), with or without the translation, that replaces
the playable cast with characters drawn from pools. It is separate from SF3Sync's own builds. It
needs no engine code, because the game finds almost everything about a character through its slot
(id 0-59). The owner's scope (27 Oct 2026):

- gameplay and graphics only: no story or dialogue rewrites; but the new character's **name**
  replaces the old one wherever the game prints a character name (dialogue labels and name codes,
  status and other menus);
- one CSV per scenario for the characters (stats, curves, classes, promotions, spells, specials,
  items) and one for the pools (same scenario, Shining the Holy Ark, SF1, SF2, ...);
- leaders can be swapped too;
- at most 4 weapon types, 4 spells and 4 items per character (the engine's limits);
- the output is a mod folder for the translation wizard's Custom Mods, so players keep the
  translation and their other options.

Added the same day: items replaced within pools ("Items"), a list of every item placement of the four
discs ("All-scenario item list") and enemies replaced by type per battle, with a story scope that
follows bosses into cutscenes ("Enemies").

## What a character is, per slot (S3)

| Piece | Where | How the swap moves it |
|---|---|---|
| stats, curves, spells, specials, movement, element bonus | X033 stats rows (file 0x1030, 123 bytes, `{character, class, ...}`, 0xFF ends) | rewrite the character byte: X033 0x06078594 scans for (character, class), order does not matter |
| starting class, level, kit | X033 starting rows (0x54E6, 32 bytes) | character byte |
| second promotion | X024 0x21F4 `{character, from, to, 0}` | character byte |
| dialogue portrait | KAO0nn via X022's face table (0x65B0, 300 x `{file, offset, size}`, face c + 60 t) | faces P + 60 t take S's entries |
| status / HQ / encyclopedia portrait | FACE64A/B/C slot 3 + 3 (c % 20) + t, FACE64D slot 3 + 3 c + t (0x2000 bytes each) | copy the pictures between slots |
| menu face | FACE32A-D entry 4 c + t (u32 offset into the same file). X026 (HQ, Reserves) loads the **active force's** file: game state +0x102 = 1 A, 2 B, 3 C, to 0x06090000; C holds Julian's force (40-59 plus 7, 31, 32); D holds everyone | every file with an entry for P: the entry of S's picture in that file, or FACE32D's picture of S re-coloured to the file's palette (nearest colour) and the file rebuilt (whole file, kept under 0x10000 bytes) |
| combat and equip-screen model | X014 0x12A00 and X044 0x6304, 12-byte rows `{X8PC file, stride, mask}` | copy the row |
| battle-map sprite and HUD figure | X007 0x8150, 60 x 28 bytes `{u16 character, u16 file (CBPnn, its directory index), 6 x {sector, size / 16}}` | copy all but the character word; the sets at those sectors register under P |
| field sprite | X022 0x5EE0, same layout (CBFnn) | same |
| leaders' scene-start sprites | X008 table (0x6BF4: Synbios's row points at file 0xA4, CBW00) and CBW00/07/20 | not yet |
| name (dialogue code 0x11, status and other menus) | the record's +0x00 (14 bytes), copied at a new game from string 0x13A + c of the loaded bank (X033 0x0607807C) | X5DREAM re-encoded with strings 0x13A + P = 0x13A + S (whole file); `--no-names` keeps them |
| friendship / support | X013 60-id tables | stay with the slot for now |

P = the slot, S = the character moved into it, t = promotion tier.

A sprite set starts with 0x18-byte entries `{u16 sprite id, ...}` ended by 0xFFFF, and the engine
registers a loaded set under that id. That is why a set loaded for another slot needs its id
rewritten, as the wizard's Rogan Sprite Fix does for CBP41. The disc's own ids are not always the
character's: every set of CBP41/CBF41 (Rogan) registers under 0x36, and CBF53, CBF55 and CBF56 have
sets under 284, 56 and 55. The swap takes each set's first entry id as its owner and gives the
moved character's sets its new slot, so a moved Rogan is fixed as a side effect. Don't combine a
mod that moves Rogan with the wizard's Rogan Sprite Fix: both rewrite the same bytes.

## Tool

`tools/randomizer/s3_swap.py IMAGE.bin OUT_DIR P=S ... [--title T] [--no-names]` writes
`OUT_DIR/T/metadata.json` and `OUT_DIR/T/GS-9203/`: DFR records against the disc it is given (the
translated S3 disc), whose old bytes the wizard checks, plus whole files where a file must be
rebuilt (X5DREAM for the names; FACE32A/B/C when a face is re-coloured). Whole files carry no such
check, so build the mod from the same translated disc the player patches. It refuses the leaders
(0, 7, 20) and Jane (59) for now. Slots are decimal (or 0x..).

Known limits:
- An S1 or S2 save imported into a swapped S3 brings records 0-39 with their own classes; a slot
  whose character moved has no stats row for that class until S1/S2 are swapped the same way.
- Friendship and support tables stay with the slot.

## Tests

`tools/randomizer/test_randomizer.py` (37 tests; the disc tests read `../GS-9203_V1.001.bin` or
SF3_S3_IMAGE): the DFR run merging (200 random cases against the wizard's apply rules); 2- and
3-cycles across portrait files, checked table by table on the mod as the wizard applies it; swapping
back restores every file; Rogan's and the stray set ids; FACE32 rebuild is an identity on all four
files and moved faces equal their re-coloured source; refusals and argument parsing; the item
randomizer, the per-disc tables and the item list, the enemy randomizer (below); the importer's checks, auto-fill, path rebasing and checklist. A review of the
first commit found 12 issues; each has a fix and a test.

## Proof on S3 (27 Oct 2026)

Two mods, 14 DFR files and a rebuilt X5DREAM.BIN each: `Work/randomizer/swap_30_33` (Hedva and Hera) and
`Work/randomizer/swap_40_43` (Kate and Isabella). Test images `Work/images/rando/swap3033`,
`swap4043`: the translated GS-9203 V1.001 plus the mod, applied by `emu/make_image.py` the way the
wizard does (every old byte checked); baseline `Work/images/rando/base`. Runs: cold boot, new game
(`emu/story_run.py ... --vanilla --states`), through battles 1 and 2; `Work/runs/rando_*`.

- **Join:** on a new game slot 30 is created with Hera's class 0x26 and 55 HP and slot 33 with
  Hedva's 0x0F and 19 HP, the exact mirror of the original run; every other record is identical.
  Kate's slot joins at Isabella's level 7 with her 36 HP (Kate: level 5, 32 HP).
- **Conversation:** Kate's line in the opening (X1HNSNOP, message 0x967) shows Isabella's dialogue
  portrait under the label "Isabella:", and Isabella's field sprite stands on deck in Kate's place
  (`Work/runs/rando_talk_compare.png`: original, swap without names, swap with names).
- **Names** (image `swap4043n`): after the new game slot 40's record is named "Isabella" and slot
  43's "Kate"; the dialogue label and the battle display follow.
- **Battle:** battle 1 played AI against AI from the same state on both images (scratch
  battleshots.py): Kate's slot shows Isabella's map sprite and her combat model, which attacks
  with her staff, under "Isabella LV7" (`Work/runs/rando_battle_compare.png`); 19 combats, no fault.
- **Promotion** (game code in sh2emu, scratch promo_test.py, on a vanilla S3 state): with the mod,
  slot 30 at class 0x26 level 20 promotes to 0x50 with Hera's growth row; slot 33 at 0x2F level 20
  to 0x57 with Hedva's. The original files give exactly the mirror image.

- **Full shuffle** (27 Oct 2026, after the review fixes): all 55 movable slots shuffled (seed 2026,
  Rogan included; `Work/randomizer/full2026`) plus the item mod (seed 1), applied together (189
  files; FACE32A/B/C rebuilt with 36-42 re-coloured faces each, all smaller than 0x10000). Cold boot
  through the opening, battle 1, four towns and battle 2: no fault. Kate's opening line now reads
  "Irene:" with Irene's portrait (slot 40 holds character 6).

Not checked yet: the church screen itself, the status and equip screens (FACE64, FACE32, X044 model)
and the mod run through the real wizard's Custom Mods (`priority` 900 is a guess: the wizard's
order of priorities is not known here). Hedva and Hera are not deployed in S3's first two battles
(their line-ups are scripted) and speak in only four lines, hence the second pair.

## Items

`tools/randomizer/s3_items.py` (any of the four discs; checked in game on S3): every item placement
on the disc is replaced only by items of the same **pool**, from a CSV you edit, and the result is a
mod folder like the swap's (its own Custom Mod: it touches different files), in the folder of the
disc's product code (S1 MK-81383, S2 GS-9188, S3 GS-9203, PD 6106979). Each disc's tables are in
`tools/randomizer/scenario.py`.

    python -I s3_items.py pools IMAGE.bin pools.csv          every item and a default pool
    python -I s3_items.py list IMAGE.bin pools.csv out.csv   every placement, its item and pool
    python -I s3_items.py make IMAGE.bin pools.csv OUT [--seed N] [--mode shuffle|random]
                               [--sources chest,locked,barrel,held,drop,shop,deal,haggle]

| Placement | Where | S1 | S2 | S3 | PD |
|---|---|---|---|---|---|
| chest | each X1 scene's talk table (header +0x0C; 12-byte rows {u32 key, u16 flag, u16 0, u16 action, u16 item}, action 0x100) | 135 | 165 | 161 | 1 |
| locked | the same rows with action 0x101: a chest only enemies (the ruins' thieves) open | 27 | 13 | 7 | 0 |
| barrel | battle placement slots of monster 0x5F, +6 | 19 | 9 | 7 | 0 |
| held | other enemies' slots with an item at +6 (S2's prison guard holds the Saraband Key) | 0 | 1 | 0 | 0 |
| drop | X019 monster records (0x4C bytes; S1/S2 from +0x0C, S3/PD from +0xEB0), +58 | 78 | 121 | 149 | 159 |
| shop | X023 shop lists (u32 items, 0 ends) | 298 | 299 | 361 | 361 |
| deal | X023 deal lists (S3/PD: a u32 game flag first) | 14 | 14 | 28 | 28 |
| haggle | X023 haggle prizes ({u32 item, u32 flag}); list 0 aliases shop list 0, left alone | 24 | 28 | 29 | 29 |

Correction (27 Oct 2026): the 0x101 rows were first called "hidden" search spots; they are locked
chests (ENGINE_NOTES "Chests, barrels and map painting": only units above 59 open them). Gold rows
(action 0x200, S1's battles 125 and 129) hold an amount and are left alone.

- **Pools:** any names you like in the CSV's `pool` column; `Fixed` (or empty) keeps an item where
  it is and out of every draw. The default file puts story and quest items (flag 0x20), items that
  can't be unequipped (0x08), price-0 items, type-0 placeholders and the ruin maps (names ending in
  "Map": the story battles check for them) in Fixed; then Healing, Booster (the stat foods), Mithril
  (blacksmith materials), Weapon T1-T4 (by price: < 1000, < 5000, < 15000, more) and Accessory
  T1-T2 (< 3000).
- **Shared pickups:** talk rows that share a flag are one pickup (battle 1's and battle 2's chest
  on the same deck, a spot listed once per facing) and always get the same new item.
- **Modes:** `shuffle` deals the found items (chest, locked, barrel, held, drop) of each pool out
  again, so every pool keeps its counts; `random` draws each from its pool's members. Shop, deal and
  haggle lists always draw from the pool, without repeats inside one list.
- **Not touched:** items handed over by story scripts in code, the monsters' own weapons and items,
  and starting kits (the character CSV's).
- The spoiler (`OUT/spoiler.csv`) lists every placement in play with its old and new item.
- **Tests:** pools and Fixed items respected, shuffle keeps each pool's found items, shared
  pickups stay together, no repeats inside a shop list, the seed decides the result, sources
  filter, and the mod read back from the disc gives exactly the planned items.
- **In game** (seed 1, image `items1`, cold boot through battles 1 and 2 with the same frames as
  the original disc): battle 1's chest row in RAM holds Goddess Tear (was Fairy Powder; battle 2's
  chest shares its flag and got the same), and the battle's Masked Monks carry Medical Herb in
  record +0x30 (their X019 drop, was Healing Drop); the Fixed Freeze Orb of the other monster
  stayed. Not yet seen: a chest opened on screen, a shop menu. S1, S2 and the PD: built and read
  back by the tests, not run in game.

### All-scenario item list

`tools/randomizer/item_catalog.py OUT.csv [IMAGE ...]` (default: the four translated discs of
`tools/text/x5lib.py` DISCS) writes every placement of every disc in one CSV for reading: scenario,
kind, item id, name, type and price (gold rows: the amount), location (the scene's place names from
X002's scene table; for drops the battles the monster fights in; for shops the towns that open the
list), map (the rows' MPD files), scene (X1 file), battle, detail (spot and object type, table and
slot, list and entry and which scene opens it as which shop), monster, flag, file and offset. 2,567
rows (S1 597, S2 650, S3 742, PD 578). It is game data: it stays out of the repository.

Shops are named by the scenes that open them: a scene that loads X023 calls its slot 1 (weapons) or
2 (items) as (keeper actor, shop id, first line, labels); list = id % 100, + 20 for item shops; deal
and haggle list k belong to town k. Churches load at the same address (0x06078000) and call their
slot 1 with 3 and no lines, so calls without the two message arguments are not shops. A few lists no
scene opens (S3 lists 0-2, 7, 22; X1DST_I opens 3 and 23 through registers the first scan missed). X1BTL399 (S3, a battle file no scene row uses) is marked
unused.

## Enemies

`tools/randomizer/s3_enemies.py` (S3): every enemy type of a battle becomes another type of its
**pool**, all of them (all X of battle Z become Y, so the battle keeps its numbers and layout), and
the monsters of a **story** pool are replaced the same way in every battle and in the rooms and
cutscenes that show them.

    python -I s3_enemies.py pools IMAGE.bin pools.csv        every monster with a default pool and scope
    python -I s3_enemies.py make IMAGE.bin pools.csv OUT [--seed N]

The CSV lists each monster's level, HP, movement type (record +0x41), sprite index, map-set size,
status portrait, dialogue face and the battles it fights in, then `pool` and `scope` (`battle` or
`story`). Put Garzel, Franz, Crewart and Defenda in one story pool and Garzel becomes one of the
other three everywhere (S3's tables carry the S1/S2 bosses with their sprites, figures and models,
unused by S3's own battles).

What a monster id brings by itself (MONSTER_BANKS.md): stats, name, HUD figure, combat model, status
portrait, battle music, X013's effect lists. Only the map sprite is the battle's: units draw sprite
id 0xC8 + their sprite index (X005 0x06041824 aliases) from the battle's sheet (scene row "chr").

- **Slots:** +0 of every slot of a replaced type on an enemy side (+17 not 0, 3, 6, 7, 8 or 9:
  allies, staged actors and objects keep their monster). Unit numbers don't change, so the scripts
  that move, wake or check units still find them.
- **Battle sheets:** rebuilt (`tools/monsters/sets.py`, the composition SF3X's mixed banks use):
  the sheet's sets in order, the new types' sets from ENEMYS.CHP added (X007 0x0605CFE0), sets no
  unit shows any more left out unless the battle's code passes their sprite id to a call (battle
  313's Kudan cutscene does) or spawns monsters by id (X012 export 70). A rebuilt sheet may not be
  larger than the largest battle sheet S3 uses (255,064 bytes, battle 311): a battle that would be
  is drawn again with sets no larger than the ones they replace (seed 1: none needed). Two battles
  draw one type from a set they preload instead of their sheet (324's High Shinobi, 327's Blue
  Priests: X007 0x06054A30, game variables); their replacements go on the sheet.
- **Story scope:** a boss's look is also on room and cutscene sheets under its battle sprite id
  (Defenda in XBARRIE, Kudan in XBORO, Fiale in XJASN00/XNEOPRO), and a few have a second sprite with
  the same portrait (Goriate's and Dessheren's room sprites 0x75 / 0x73, the Masked Monk's 0x9D).
  X002's NPC face table (0x0602D3B0, {s16 sprite id, u16 face, u16 face}) gives a speaking actor its
  portrait by sprite id. A story replacement puts the new monster's set under the old one's ids on
  every sheet that has them (its room sprite if it has one, else its battle set) and its portrait into
  those face entries (its own entry's face, else dialogue face 180 + its status portrait, when X022
  has a picture for it; with neither the entry is removed: no portrait). Second looks are found
  the same way: Yasha's room sprite 0x83 has face 208 = 180 + Yasha's status portrait 28. Room and cutscene sheets **may not grow**: a first version
  appended the new sets, and X1HARBOR faulted on entry (exception handler 0x0601058E); the same
  growth with S3's own sets re-appended faulted too, the original sheet ran (Beetle, 27 Oct). They
  also hold more than their entry lists (rebuilt, XNEOPRO lost 90 KB) and interleave their sets'
  pieces. So the new set's scripts, tables and frames are written into the bytes only the old set
  used (4-aligned, wherever they fit), the sheet keeps its size and every other byte, and the entry
  is repointed; when they don't fit, the new set goes in with fewer poses (frame i shows frame i % k:
  3, 2, 1 poses in every direction, then 2 or 1 frames for a one-pose slot such as Defenda lying). A
  monster with a look that has no room on some sheet keeps all its looks and its portraits (seed 1:
  Goriate, whose room sprite 0x75 has no room on XDESUTO).
- **Scripted portraits:** most cutscene lines pass their portrait explicitly: X022 slot 24
  say_face(who, pflags, face) at 204 sites in 30 scenes (X1BARRIE loads Defenda's 182 once and passes
  it for each of his lines). The randomizer follows each say_face face argument back to its literal
  (through register copies) and rewrites it to the new monster's face, when every load of that
  literal feeds a say_face face (28 faces, 68 literals on S3). The same scan finds a speaker's other
  looks: an actor placed by the function's cutscene_start table (actors 61, 62...) that speaks with
  a monster's face shows that monster (Defenda lying is 0x200 on XBARRIE). Sprite ids past the
  monsters' (0x189 on) are each sheet's own (0x200 is someone else on XHARBOR), so those looks are
  kept per sheet. Text that names the old monster is story text and stays.
- **Pools:** Fixed (never moved or drawn) for the ids S3's code treats specially (Galm, Titan,
  Walcuray, the Dark Priests, Jane, Bulzome, Fiale, Melinda, cannons, gates, tokens, barrels...), map
  objects (record +0x36), monsters without a map set, thieves (the ruins' chest AI), villagers and
  placeholders: 64. Boss 1-19 / 20-29 / 30-39 / 40+ (story) for monsters with a status portrait or
  a dialogue face, by the level of the lowest record of their look. The rest (battle) by movement
  type and level: Flying (+0x41 = 5) and Floating (6: fish, Lich, Colossus) in bands, Ground in
  bands of ten. A battle never gets two types with one look, nor a type it already has.
- **Story draws:** each story pool is permuted with no monster keeping its place (when the pool has
  two or more looks); records that share a look (Goriate's two, Yasha's two) move together, matched
  by level rank.
- **Padding:** a set that takes another's place gets the other's counts: animations (copies of its
  idle script) and frame-table entries (its frames repeated). Room sets have up to 13 poses x 4
  directions (52 frames, 6 animations: the harbour's masked monks) where battle sets have 3 poses
  (12 frames, 2 animations), and cutscene code may pick a pose or a frame by number.
- **Output:** the mod folder (X1BTL DFRs, X002's face table, whole sheets), `spoiler.csv` (battle,
  type, units, new type, pool, scope) and `report.txt`. Seed 1: 39 battles, 182 types replaced, 33
  story replacements, 61 sheets, 28 say_face literals; Goriate keeps his looks.
- **In game** (Beetle, seed 1, image `enemies1f`, `emu/story_run.py --vanilla`):
  - From a cold boot: battle 301's units are 3 Masked Mages (0x9F, 46 HP) and 3 of the other Masked
    Monk (0x52, 42 HP), drawn on the map and named in the status box; 13 combat scenes with their own
    models ("Masked Mage 24/46" against Julian).
  - The harbour (X1HARBOR), battle 302 (9 enemies) and seven more rooms of the port, 70,000 frames,
    no fault.
  - From battle 308: 26 enemies (Defenda's slot is the Masked Monk 0x50), then the fortress cutscene
    (X1BARRIE): Defenda's lines show the Masked Monk's portrait, and the actor that was Defenda lying
    shows the Masked Monk; the next scene runs (the runner's "FAULT pc 00001FB0" there was its
    600-frame PC sample landing on a one-frame BIOS call: per-frame replay, 1 frame in ROM).
  - Found on the way: room sheets may not grow (above), scripted portraits are say_face literals,
    cutscene poses are sheet-local sprites.
- **Tests:** default pools; every original sheet holds its units (but the two preloads); every
  patched battle's units have their sprites on its sheet and the sheet is within the limit; pools,
  scopes and counts kept (all X became Y), distinct looks per battle; story permutations have no
  fixed points and are the same in every battle; room sheets keep their size and every byte outside
  the replaced sets, show the new looks, and the face entries follow (or stay with the old look);
  the seed decides the draw.
- **Not yet:** S1, S2 and the PD (S1 has no ENEMYS.CHP: its looks are only on its battle sheets);
  the story replacement's name in dialogue (story text).

## Character importer

`randomizer_importer.bat` (`tools/randomizer/importer.py`, the list in `charspec.py`): one window
per new character. It lists every source file by promotion stage (Unpromoted, Promotion 1,
Promotion 2), weapon version (at most 4) and animation, with a Browse button for each, checks them,
and saves `character.json` for the converter. Docs list: `RANDOMIZER_FILES.csv` (117 entries, 48
required, for three stages and one weapon version).

- Per stage: portrait 64 x 64 (≤ 256 colours), optional eye frames (3) and mouth frames (6) with
  their position, optional 32 x 32 menu face; map sprite strips (frames across, one row per
  direction SSE, ESE, ENE, NNE, plus S and N with 6 directions; 40 x 40 by default) for Idle 3,
  Walking 5, Nodding 2, Shaking head 2, On the ground 1, optional Getting up 2, Idle in towns 3 and
  Flying 5 (required for flyers), or one whole sheet with its `.SF3Sprite`; per weapon version a
  combat model (X8PC block or .glb/.gltf/.fbx/.obj) and its animations by engine code: Idle, Hurt,
  Block, Attack close (0x30), Attack at range (0x60), Magic (0x40), Item (0x50), Counter (0x70),
  Specials 1-3 (0x80/0x90/0xA0), Weapon special (0xF0), Extra 2 (0xF1), Death (0xE0). An animation
  can be its own file, inside the model file, or "same as" another (new models reuse the attack for
  the specials).
- Options make entries required: flies, close / ranged attacks, magic, counter, weapon special.
- Checks: file exists and has the right type; PNG sizes; portrait colours; strip size = frames x
  directions; eye/mouth frames all one size; x,y inside the portrait; "same as" points at a real
  file. `importer.py --check character.json` prints the same report (exit 1 on problems).
- Auto-fill: a folder laid out as `<stage>/<group>/<item>.<ext>` (the entry ids, e.g.
  `P1/sprite/walking.png`, `P2/model1/anim/attack_close.glb`) fills every entry at once; Export
  checklist writes that list for the artists.
- Tested with a pack built from S3 art plus three planted mistakes (eye frames of two sizes, a
  walking strip one row short, a 60 x 60 portrait): all three reported, nothing else.
