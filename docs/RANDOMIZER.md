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

## v1 (the owner, 27 Oct 2026; supersedes the scope above where they differ)

- **Narrative replacement:** a newcomer plays the replaced character's part in the story: every scene, battle,
  menu and name that is that character's shows the newcomer, including the character's sprites on room,
  cutscene and battle sheets and the character's enemy and guest versions. No table grows: newcomers take
  existing slots.
- **Dialogue:** no rewording in v1. The names the game prints from the records (dialogue labels, name codes,
  menus) and the enemy versions' names follow the newcomer. v2, if it can be done: direct name, species and
  gender references in the script.
- **Pools** in CSV files: characters (any source: the SF3 discs, Shining the Holy Ark, SF1, SF2 ... through art
  packs), classes (groups for the class mode), items, enemies.
- **Modes** decide only who goes where: random, class (the newcomer's base class is in the same class pool as
  the slot's), scenario (from the same scenario). Classes and promotion paths are never randomized: a newcomer
  brings their own class line.
- **Level and tier:** a newcomer joins at the slot's level and promotion tier, in their own class line (their
  nearest tier when the line has none at that tier); their own sex, equipment, items and weapon skills.
- **Output:** a patched copy of the player's own disc (unmodded, or translated with any wizard options),
  through `tools/disc/build_disc.py` (file ids kept). The wizard mod folder of the earlier tools stays for the
  item and enemy tools' own CLIs.

### Tools

`tools/randomizer/randomize.py`:

    python -I randomize.py init DISC.cue POOLS_DIR      characters.csv, classes.csv, items.csv, enemies.csv
    python -I randomize.py make DISC.cue OUT_PREFIX [--seed N] [--mode random|class|scenario] [--pools DIR]
                                [--draw POOL,...] [--no-items] [--no-enemies] [--no-names]

`make` writes `OUT_PREFIX (Track 1).bin`, `(Track 2).bin`, `.cue` and `OUT_PREFIX_spoiler/` (characters.csv,
items.csv, enemies.csv: what went where; report.txt: every table and file touched). The plan is a random
maximum matching of slots to characters under the mode; a slot no one fits keeps its character, or gets a
leftover when its own went elsewhere (the report says so). Order: items, enemies, then characters, whose sheet
edits go on the sheets the enemy randomizer rebuilt; enemy versions of moved characters are held Fixed in the
enemy pools (they follow the character randomizer).

- `characters.csv`: key (`SF3:<id>` for the disc's characters), name, origin, scenario (the character's
  force: S1 0-19, S2 20-39, S3 40-58 and Julian 7, Gracia 31, Donhort 32), cls / class_name (base class), pool,
  enabled, art (`disc`, or an art pack's path for a character from elsewhere: listed and pooled, not placed yet),
  notes.
- `classes.csv`: cls, name, tier, pool (by default each base class its own pool: exact class = class; merge
  pools to loosen it).

`tools/randomizer/cast.py` places this disc's characters (S3 so far; Tables holds each disc's offsets). On top
of the slot swap below:

- **Every copy of a table:** stats rows in X033, X031 (the in-combat level-up module, X033's code relinked) and
  X046 (test driver); starting rows in X033 and X031; promotion rows in X024, X018 (debug), X023 and X027 (dead
  code). The earlier swap rewrote only X033's, so a moved character levelled up mid-combat on the slot's old
  growth row.
- **Characters who leave** (their slot goes to someone else, they go nowhere): their rows are taken out of every
  table copy and the 0xFF moved up (X033's new-game routine runs every starting row by its character byte, so a
  row can't be renumbered to an unused id). Tables keep their room.
- **Placements need not be permutations:** any injective placement, as long as a character who moves has their
  own slot filled.
- **Leaders** (0, 7, 20): X008's scene-start rows (0x6BF4, only these three, then 0xFFFF; same layout as
  X022's field rows) point at CBW00/07/20, the CBF sets with full sets of 66 frames (six directions) where CBF's
  have 44. The slot's row takes the newcomer's CBW row, or their CBF field row when they are no leader; a
  four-direction set leads fine (Beetle: Arthur walking the Destonia port as Julian's slot).
- **Story promotions:** scenes call set_class(character, class) (X033 export 1 at 0x0607800C) with literal
  arguments; on S3 only X1BTLAHL: Gracia to 0x58, Julian to 0x20 then 0x48. Those `mov #imm` bytes become the
  newcomer's class of the same tier. The calls are told from other modules at 0x06078000 (shops, HQ) by
  (character, class) having a stats row.
- **Sheets:** room, cutscene and battle sheets carry characters' sets: under the character's own id where the
  character stands in a room (XBORO: 31, 32, 40, 43, 49, 51; XZ_AS: 0, 1, 19, 20, 21, 31, 32, 43, 49), and under
  other ids as guest or enemy units and cutscene poses (battle 306's 0x138 is character 47; XJASN02's 0xCF is
  Julian, 12 of its 36 frames his). Found by frame equality with the characters' own CBP, CBF and CBW sets. Each
  gets the newcomer's set of the same kind, tier and variant (the best-matching one; for a pose none of the
  character's sets has, the full field set of the tier they join at), padded to the old set's counts and written
  into the old set's bytes (sheets keep their size; fewer poses where it doesn't fit: s3_enemies.overwrite_sets).
  Seed 1: 36 sheets; XDLMANT, XFUTTIN and XHONJIN3 have one-frame slots too small for any set and keep them.
- **Enemy versions:** four monsters are playable characters met as enemies: the White Dragon 0x70 (character
  47, battle 306), Edmund 0x80 (42, battle 312), Marky 0x9C (56, battle 321) and Produn 0xA7 (50, battle 311).
  X014's model function (0x06098AC8) gives them the character's own combat model through cmp/eq literal pairs
  {0x2000 | monster, character * 16 + tier * 4} at 0x06098B6A, so the model follows the slot already. The rest
  are the monster's own copies, and each takes the newcomer's: status portrait (FACE64M slot k = portrait k, the
  same picture as the character's tier 0/1 status portrait), dialogue face 180 + k (X022 face table), HUD figure
  (ENEMY.CHP through X007's table 0x0605CCE0, written into the old figure's bytes: a character's figure is 62 KB
  where the monsters' are 27-42 KB), map sprite 0xC8 + index on its battles' sheets, and name (string 0x648 + m
  of every dialogue bank, from the bank's own 0x13A + newcomer: 75 banks rebuilt).

Tests (`test_randomizer.py` CastV1, 9): every table copy, starting rows (slot level and tier, the newcomer's
class line, a class with a stats row), sprites, faces, models, leaders' walking sets and names read back from a
full shuffle; characters leaving every copy; the class and scenario modes; the set_class literals; the enemy
versions' portraits, faces and names; sheets keep their size.

In game (Beetle, seed 1, `Work/images/rando/v1c1`, `v1c2`, `v1f1`; `emu/story_run.py --vanilla`): cold boot
through the opening, battles 301 and 302 and the Destonia port, town and castle rooms, 72,000 frames, no fault.
Kate's opening line reads "Jubei:" with Jubei's portrait (slot 40 holds Jubei); battle 301 shows Julian's slot
as Arthur. In v1c1, before the level rule, he was a level 17 Cavalier; v1c2 has him at Julian's level 5 and tier.

### S1, S2 and the PD (27 Oct 2026)

`cast.py` reads every disc's tables (`TABLES`). Found by code, not guessed:
- **Stats tables:** through X033's row search (the same code on every disc; its literal at +0x34 gives the
  table: S1 0x06078DA4, S2 0x06078F08, PD 0x06079204). Copies are found by content: S1 and S2 keep stats and
  starting rows in X031 and X046 too, and the PD keeps stats in X044.
- **Second promotions:** S1 and S2 have no second-promotion table.

| | S1 | S2 | PD |
|---|---|---|---|
| cast (starting and stats rows) | 20 (0-19; Medion 20 has a starting row and no stats) | 39 (0-39; 7 is an unused second Julian, S2's is 31) | 60 (Jane 59 included) |
| tiers | 2 | 2 | 3 |
| sprite rows | 52 bytes {u32 file, 6 x {u32 offset, u32 size}} by position: battle X007 0x7778, field X022 0x5170 and its copy X008 0x6250, walking X008 0x6660 (every character: 0 and 7 with CBW files) | 28 bytes by character, as S3: battle X007 0x7EAC (1-6, 8-39: S1's characters fight in S2's last battle), field X022 0x54E4 (20-39 only), walking X008 0x6B84 (Medion) | as S3: X007 0x8110, X022 0x5EE0, X008 0x6BFC |
| models | X014 0x060975A8: 8 file ids a character (sub-model tier x 4 + weapon slot; -1 none), read at 0x06092144 | X014 0x0609A5C4: {first X8PCnnA-H file, a nibble per sub-model (15 none)} (0x06097E94 builds c x 8 + tier x 4 + slot) | X014 0x12AB4 as S3 |
| faces | X022 0x55BC | X022 0x5754 | X022 0x65B0 |
| status portraits | FACE64A/B/C slot 3 + 2 (c % 20) + t; D 3 + 2c + t; X017's offset table sends tier 2 to the "not yet" slot | the same | as S3 |
| menu faces | FACE32.DAT: one face a character, entry c | FACE32A-D, entry 4c + t, as S3 | as S3; FACE32D/P store their pictures raw (1024 bytes each) |
| names | string 0x137 + c, every bank | 0x13A + c, every bank | X5DREAM 0x13A + c |

- **Sprites a slot needs:** S2 has field sprites only for Medion's force and battle sprites for S1's characters
  too (Synbios none), so a newcomer must bring every kind of sprite the slot shows (`Tables.can_take`; a
  walking row may come from a field row). The plan honours this in every mode, and a slot only its own
  character can fill keeps them.
- **Keys:** the CSV keys use S3's ids (S2's Julian, 31 on its disc, is `SF3:7`).
- **Portraits:** status-portrait slots come from X017's per-character offset table (0x0608D8C8 on every disc).
  Menu-face entries came from matching each FACE32 picture with the status portraits shrunk to 32 x 32; the
  method recovers S2's known 4c + t exactly, and on S1 gives entries 0-19 = characters 0-19.
- **Open:**
  - enemy versions on S1 and S2 (S2 draws Jade 0x86 and Hedva 0xA3 with party models by a mechanism not yet
    found; X014 0x0609A528 is a monster-model alias list);
  - set_class literals: none found on S1 or S2;
  - the PD's FACE32C is 66,288 bytes, over S3's 0x10000 loader limit already, so re-colouring into it is
    refused until the PD's limit is known.
- **Tests:** CastOtherDiscs: the casts, S2's keys and sprite rules, and a planned placement read back table by
  table on S1 and S2 (stats in every copy, faces, models, every sprite table and its sets' ids, portraits).
- **In game:** `emu/smoke_run.py` (any disc, no SF3X). It cold-boots and taps through: Start then confirm on
  S2's title, which takes nothing else. It logs scene changes, and the player's units get the AI flag (S1's
  records are at 0x06032030). Original and randomized S1 (seed 1) reach the same scenes in the same order:
  opening, file menu, X1OP101-103. Same moments compared from a state at scene 40: the newcomers stand and
  speak in their originals' places. A blue square by the chair that looked like a broken sprite shows on the
  original disc too.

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

`tools/randomizer/test_randomizer.py` (95 tests; the disc tests read `../GS-9203_V1.001.bin` or
SF3_S3_IMAGE): the DFR run merging (200 random cases against the wizard's apply rules); 2- and
3-cycles across portrait files, checked table by table on the mod as the wizard applies it; swapping
back restores every file; Rogan's and the stray set ids; FACE32 rebuild is an identity on all four
files and moved faces equal their re-coloured source; refusals and argument parsing; the item
randomizer, the per-disc tables and the item list, the enemy randomizer (below); the importer's
checks (frame sets in either naming, a tiny built X8PC with missing animations, an oversized mesh
and too many attack chunks), auto-fill, path rebasing and checklist; x8view over all 384 S3 party
sub-models (each parses to its part count, none breaks a limit); roster.py's growth figures, its
audit of a sheet row against a stats row and the stats rows it builds from one; a pack's roster row
by name and game, a newcomer's roster rows in a kept slot (every copy, the starting row and kit, the
second promotion, the story's set_class literals), a kept slot keeping its rows while its character
plays elsewhere, and the rows nothing reads leaving for room; setjson.py's frame order, the hosts a
pack's notes name and its batch over a packs folder (the noted host, a folder no host fits). A review of the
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

`randomizer_importer.bat` (`tools/randomizer/importer.py`, the list in `charspec.py`, the viewer in
`viewer.py`): one window per new character. It lists every source file by promotion stage
(Unpromoted, Promotion 1, Promotion 2), sprite set and weapon type (at most 4), with a Browse or
Choose folder button for each, checks them, shows them, and saves `character.json` (format 2) for
the converter. Docs list: `RANDOMIZER_FILES.csv` (27 entries, 12 required, for three stages and
one weapon type).

The layout follows the modelling side's answers of 27 Oct 2026 (they deliver the Saturn's own
formats, built from the player's disc; `randomizer_out/modeller_reply.md`) and the disc:

- Portrait, per stage: 64 x 64 (at most 256 colours); optional blink and talk sheet, 6 x 2 cells
  of 64 x 64 in the same colours (row 0: base, blink base, blink 1 and 3, blink 2; row 1: talk 1-5,
  talk base); optional 32 x 32 menu face (made from the portrait when missing).
- Map sprites, per stage: a folder per set of PNG frames named `<pose> <n>_<direction>.png`
  (directions SSE, ESE, ENE, NNE, then S and N), each set's frames one size (one of the disc's 40 x
  40, 48 x 40, 40 x 32, 48 x 48, 56 x 40, 48 x 32; a character's sets may differ: S3's character 51
  has a 48 x 40 battle figure and 40 x 40 field sets, 29, 37 and 58 have field sets of two sizes):
  - field set in 4 directions, field set in 6 (required with "Can lead"; it stands in for the 4),
    battle map figure in 6 directions or 4 (the monsters' layouts; a party member's draws on S3's
    first battle map: SF1 Arthur's Imperial Knight-layout figure in Gracia's slot), story poses
    (optional, any names);
  - any host layout: the disc's vary by character (ENGINE_NOTES "Map sprite frame order"), so a
    set is checked by structure: every pose and number in every direction of the set, one frame
    size, and a moving pose (Walking or Flying; battle figures also Idle (Battle));
  - `set.json` in each set folder names the host set the frames copy and lists them in its
    frame-table order: the converter writes them in that order behind the host's scripts. Without
    it the set checks fine, and `--status` counts the sets that still lack one.

  The small field and battle sets are derived from these (copies of full-set frames in 310 of 363
  S3 tiers; the nearest full-set frame otherwise; a small set of its own shape where the host's has
  frames of another size, below). There is no colour cap (SF3's own frames use a
  median of 372 colours); what counts is the encoded size of a set written into a room sheet.
- Combat models, per stage and weapon type: one X8PC sub-model (`.x8`), the weapon in its mesh and
  every animation inside.
- Options: can lead (the 6-direction field set), flies, magic (0x40 in every model), counter (0x70
  in every model). Each model's attack follows its weapon type: Attack at range (0x60) for Bow,
  Crossbow, Shuriken and Shell users, Attack close (0x30) for the rest (the modelling side's count
  over S3's models). Idle, Hurt, Block, Item and Specials 1-3 are always required (Item is missing
  from S3's characters 47 and 49 only).
- The owner's rules (27 Oct): SF1/SF2 characters have U and P1; a stage without art uses the nearest
  one below (P2 uses P1's). Variants (branch promotions, looks for certain criticals, helmetless
  Paladins) are packs of their own with `variant_of` (the character's roster name) and `variant`
  (a label); the randomizer doesn't draw them as characters. SF1's centaur Arthur is SF3's Arthur;
  Eric, Karna, Tyrin and Randolf are the SF2 mercenaries of the same names.
- Checks: the file or folder exists and has the right type; PNG sizes; portrait and sheet colours;
  every frame of the set (any accepted naming), all one size; the model parses
  (`x8view.py`), stays within the engine's buffers (mesh 0x8000, animations 0x18000, textures
  0x2C000), has at most 8 attack animations (no S3 model has more), and carries the animation codes
  its options need. More than 512 body polygons (more than any S3 model) is a note in the viewer,
  not a problem: the modelling side's Melody, Forte, Garvin and Steele ran above it, and the binding
  limit is SGL's 1,500 polygons a frame for both fighters and the stage. `importer.py --check character.json` prints the
  same report (exit 1 on problems).
- Viewer (needs Pillow), for the stage of the selected entry: **Portrait** at 3x with the menu face,
  blinking or talking from the sheet; **Map sprites**, a set's animations played in every direction
  with the disc's own scripts (walk, idle, nodding, shaking head) and every frame in a grid, missing
  ones outlined in red; **Combat model**, the rest pose drawn with its textures, turned with a slider
  or spinning, alternate parts on request, with its sizes, animations (frames) and problems. The
  rest pose shows parts where the mesh stores them, so a part only an animation places (a cape
  flap, an arrow) may sit apart; animations themselves are not decoded yet.
- Auto-fill: a folder laid out as `<stage>/<group>/<item>` (the entry ids: `U/portrait/portrait.png`,
  `P1/sprites/field/`, `P2/model1/model.x8`) fills every entry at once; Export checklist writes that
  list for the artists. A format 1 manifest (sprite strips, glTF animations) is refused: start a new
  one and Auto-fill it. An empty set folder is not filled in (it stays "missing").
- Packs from the command line, for the people making them (`docs/RANDOMIZER_PACKS.md` is their
  convention: a folder per character named as in the owner's roster, and where each of their files
  goes): `--init FOLDER --name ...` writes `character.json` and the empty folders;
  `--autofill character.json` fills it from its folder, saves and prints the check; `--status
  PACKS` prints a line per pack, "complete" or "partial" with the missing entries grouped by stage
  and any problems.
- Tested with a pack built from the S3 disc (Julian: portraits, field and battle sets, both weapon
  types' models at all three stages), a made-up blink and talk sheet and one deleted frame: the
  frame is reported and outlined, nothing else.

### Converter (in progress)

- `chpenc.py`: the sprite frame encoder (our own, against `tools/port/chpset.py`'s decoder) and
  `rebuild(set, frames)`, which writes new frames into a host set's shape (its entry, animation
  scripts and frame order kept). `python chpenc.py IMAGE.bin` re-encodes every party set of the
  disc: all 726 of S3 decode to the same frames, none larger than the original, 0.08% smaller in
  all, so a newcomer's set of similar detail fits where the host's did, room sheets included.
- `setjson.py IMAGE.cue SET_FOLDER CHARACTER TIER SET [--write]`: a set folder's set.json for a
  party host, when its frames carry the pose names of the host's sprite definition (Synival's
  `<Name> (<U|P1|P2>).SF3Sprite`, read as data from the sf3tools clone). Each host script
  {pose x directions, ticks} matches the definition animation with the same durations whose frames
  the folder has, and one consistent match of all the scripts names every pose. Synbios's tier 0:
  battle Walking 1, Walking 4, Idle (Field) 1, Walking 2, Walking 3, Idle (Battle) 1-3; field
  Walking 1, 4, Idle (Field) 1, Walking 2, 3, Idle (Field) 2, 3, Nodding 2, 1, ShakingHead 1, 2.
- `setjson.py IMAGE.cue PACKS_DIR --batch REPORT.csv [--write]` (29 Oct 2026): every sprite folder
  of the packs without a set.json, on a party host whose scripts fit the folder's pose names, with
  every listed frame in the folder and frames of the folder's size. The host is:
  - the one the pack's notes name for that stage ("U on Masqurin tier 1; P on Zero tier 2", P = P1)
    when it fits;
  - else one of the stage's tier with the fewest frames left over (hosts of one script shape give
    the same order: 55 fit a typical battle folder).

  The report has each folder's host, or why none fits. On the 27 Oct packs: 196 of 315 folders, and
  23 of the 99 packs ready at every stage (1 before). The other 119 folders:
  - names from another scheme than any definition's: the centaur knights' battle sets on Campbell use
    Synbios's names (Idle (Battle) 1-3, Walking 1-4) where Campbell's definition has Idle 1-3 and
    Walking 1-3, and some field sets mix Walking 1, 3, 4, 5 with Idle (Field) 1-3;
  - a frame size no host with those names has (48x40 field frames: the party's field sets are 40x40);
  - monster hosts (setjson.py reads party hosts only).

  The notes' host often doesn't fit while others do: the drafts carry Synbios's names, not the noted
  host's own (Robby, Masqurin).
- The modeller's CHRTool kit (28 Oct, built on Synival's CHRTool) is their own preview route, not
  ours: our tools stay our own code. Two of its facts agree with ours: a small set's frames are
  the full set's, and a CHP file's padding holds stale data (we write zeros, as only the sets are
  read).
- `packart.py IMAGE.cue PACK SLOT OUT_PREFIX` (S3 and the PD): a pack's art in a slot, an art test
  that keeps the slot's stats, class and name.
  - Models: every bit of the slot's mask and the pack's (tier x 4 + weapon slot) gets the pack's model
    of that stage (P2 uses P1's) and weapon slot, else the stage's first; the sub-models go over the
    slot's own X8PC file at a common stride (zero-padded to 0x800, as the disc's), and the X014 and
    X044 rows get the new stride and mask. Each sub-model's loadable animations are paired as X014
    reads them (`x8view.fix_loadable`, below under "Other packs as bases").
  - Sprites: for each sprite row of the slot (battle P, field F, leader W) and tier, the set.json
    host's full set is rebuilt with the pack's frames in the listed order and its small set with the
    pack frames its frames copy (the nearest otherwise; `cut_small` where the host's small set has
    frames of another size, see Morton below); both register under the slot. The slot's
    CBx file is rewritten with its six sets a sector apart (the slot's own where the pack has none)
    and every row of the slot points at them; `cast.sheet_sets` then puts the new sets on every room,
    cutscene and battle sheet that shows the slot.
  - Each new set keeps the class-tier filter (entry byte +0x0A) of the set it replaces: the slot's own
    at that tier (`tier_filters`), and on a sheet the old set's (`s3_enemies.overwrite_sets`). X005
    registers a character's set only when the byte is 0 or the character's class tier, so a host of
    another tier left the unit invisible: Max's P1 set on Synbios's tier-2 host (byte 2) in Julian's
    tier-1 slot (28 Oct; the first test was misread, the unit seen was Donhort). With the slot's
    byte, Beetle draws Max on battle 301's map from a cold boot (VDP1's command for the unit uses
    his frame: `Work/runs/max_sprite_test/max_in_julian_fixed_proof.png`).
  - A host may be a monster (S3; `"kind": "monster", "monster": m`): its HUD figure (ENEMY.CHP,
    X007 table 0x0605CCE0 by sprite index) plays the full set and its map set (ENEMYS.CHP, 0x0605CFE0)
    the small one, cut out of their regions as one-entry sets (`chpenc.extract`). Both have the
    party sets' script counts (3 and 2); monsters' are in 4 directions (the Imperial Knight's HUD
    figure: 28 frames, the shape of the drafts' 4-direction battle folders).
  - PNG frames are read without Pillow (`chpenc.read_png`), so it runs under `python -I`.
  - A leader's walking row (W) without a 6-direction set gets the pack's field row, as a disc
    newcomer who never led gets theirs.
  - Shown in Beetle on S3's first battle: Arthur (stha)'s promoted model in Julian's combat scenes
    (Julian starts S3 at tier 1, class 0x20) and his battle-map sprite in Julian's place; the story
    reaches the same scenes at the same frames.
- In the randomizer: `randomize.py init ... --packs DIR` lists the packs (variants excepted) in
  characters.csv as `pack:<folder>`; `make ... --packs DIR` draws the ready ones (models, battle
  and field sets with set.json at every stage) with the disc's characters. A pack newcomer:
  - is one character however many looks it has: alternative packs (another rig or look with the same
    name and pool, e.g. "Kazin (alt)", "Akane (Hagane rig)") are one candidate, whose look the seed
    picks (`one_look`; a 29 Oct draw had placed Kazin, Sarah and Akane twice each);
  - needs every sprite kind the slot shows (a walking row can use its field sets) and, in class
    mode, a class: its roster line's lowest class (`init`/`make --roster`), none without the roster;
  - plays the slot's enemy versions too (S3: Edmund 0x80, Marky 0x9C, Produn 0xA7, the White
    Dragon 0x70): their HUD figure in ENEMY.CHP, their map sprite on their battles' sheets and their
    name in every dialogue bank (their model follows the slot's model row); their portrait stays
    until packs have portraits. Seed 158 puts the test pack in Edmund's slot: his enemy version in
    battle 312 becomes it (built; not reached in a run yet);
  - gets its rows from the owner's roster with `--roster ROSTER.csv` (below, "A pack newcomer's rows"),
    else keeps the slot's (`cast.place(keep=..., own=...)`); its portrait stays the slot's. The slot's
    own character may play elsewhere as well: each copy of the tables then holds both. (Before 29 Oct
    the slot lost its rows to that character, so the newcomer had none; a full draw hits it often.);
  - gets its pack's name (`rename` with text) and art, written into the files of a disc character
    placed nowhere (`place_packs`; the slot's own when its character is out), so no row that moved
    reads them.
  - Seed 52 with `--draw "Shining the Holy Ark"` puts the test pack in Gracia's slot (31): her name,
    model file, sprite files and her sets on 7 room sheets become Arthur (stha)'s.
- Shown in Beetle with a set.json written from the Imperial Knight's scripts and Synival's
  definition: SF1 Arthur's centaur model in Gracia's slot casts her spells, and his 4-direction battle
  figure (a monster host) draws on the battle map.
- Still to do: portraits, an enemy-version battle in a run, and S1/S2's model and sprite rows.

### Packs built here (`makepack.py`, 2 Nov 2026)

`makepack.py IMAGE.cue RECIPE.json ... --out PACKS_DIR` builds a pack from an SF3 party character of the player's
disc. Recipes are in Work/roster/recipes; the packs stay in Work, being disc-derived. Per stage the recipe names
a base character and tier, and the pack gets:
- **Models:** the base's combat sub-models at that tier, every weapon slot it has (the model file holds the
  mask's set bits in order, one per stride). Each model's textures (chunk 1, word-LZSS through
  `tools/port/wlzss.py`) and flat polygon colours (chunk 2 attributes) are recoloured. The chunks are laid out
  again as the disc does: back to back at 0x800 boundaries, the room the size rounded up.
  - With no rules, all 384 party sub-models of S3 come back identical, apart from the recompressed texture
    bytes (the same pixels).
- **Sprites:** the base's battle-map and town sets (full sets) as recoloured PNG frames, named
  `Pose <n>_<direction>`, with a set.json naming the base's own set as host. So every set fits its host: same
  size, same order.
- **character.json:** the weapons are the base's types, unless the recipe gives them.

Rules recolour 15-bit colours. The first rule that matches a colour decides it:
- a hue band (with saturation and brightness limits, so skin is spared);
- a grey tint;
- an exact colour shift.

Each rule can be limited to models or sprites, to some texture numbers (a headband, eyes), or to flat polygons
only. Kate's boots are flat polygons sharing her top's olive, so they can only be told apart that way.

- **Head swaps** (`transplant_head`): a stage can take another character's head ("head": {"base", "tier"}).
  The head is the topmost part of 20 polygons or more. The donor's points move so the bottom centre of its head
  sits on the host head's, and its polygons, attributes and vertex normals replace the host head's data.
  `rebuild_mesh` lays the mesh out again as the disc does: header, each part's points, normals, polygons and
  attributes, then the tail from the end of the part data (moved by a multiple of 16).
  - The rebuild with nothing replaced gives back 382 of S3's 384 meshes byte for byte. The other two (Noon and
    Uryudo promoted, second weapon) hold a block no record names, which it leaves out.
  - The donor head's textures are appended and renumbered. Rules with "head": true touch only the new head's
    textures and its part's flat polygons (Medion's hair is flat-coloured), "head": false only the rest.
  - The host's part slot keeps its animations. In Beetle, Synbios's body with Medion's head cast Spark in
    Julian's slot in battle 301: the head stays on through every combat pose.
  - A mesh past 0x8000 bytes leaves that weapon's model out (the slot takes model 1). Campbell's promoted third
    weapon with Unoma's head is 0x816C.
  - Sprites aren't head-swapped; sprite-only rules recolour the base's hair (Ian's blond).
- **Other packs as bases** ("pack": the modeller's pack, stage by stage): their models and every sprite folder
  recoloured. set.json then comes from `setjson.py --batch`, which tries the monster a pack's notes name
  ("U on Dwarf (monster 20)") as host for battle sets. The modeller names the monster definitions' "Idle n"
  frames "Idle (Battle) n". Over the modeller's packs this brings 220 of 315 folders (196 before).
  - A host can fit with frames left over: setjson takes it and says so, but the importer takes a set.json only when
    it orders every frame. makepack drops the frames the host has no place for from the folder it built (9 Nov:
    Eric's, Ken's and Pelle's unpromoted field sets, 48 frames on a 44-frame host, stopped packart before).
  - **Packs on monster rigs crashed the combat scene: loadable animations** (fixed 9 Nov). Higins's and Jaro's
    packs (on the Imperial Knight, monster 4, and the Pegasus Knight, monster 6) in slot 7 never reached a combat
    scene in battle 1's self-playing state. The cause is in the modeller's models, and packart now mends it:
    - X014 gives the k-th animation record whose start frame has bit 0x1000 (one that loads when it plays) the
      k-th header entry after the model's first four (0x06094A10). A record past the entries reads 0 bytes from
      offset 0.
    - The monster rigs have one such chunk, the attack's (frames 100-190). The modeller's models add Item and
      Special 1-3 as copies of the attack record: 5 records, 1 chunk.
    - In the scene, unit 7 casts: Magic (0x40) falls back to Item (0x50). X014 unpacks a stale buffer
      (0x06099D24, from the load step 0x06095528) and takes an address error. In Beetle the CPU stays in 1ST's
      exception loop (0x0601056C) from about frame 1000, X014's animation load state (0x0609D4C0) stays 1, and
      the far side never loads. The Dwarf rig (Gort) ran because its Item has a chunk of its own (2 records,
      2 chunks).
    - `x8view.fix_loadable`, applied by `packart.pack_models`, gives each such record the entry of the chunk
      whose unpacked key frames are its frames (`unpack_anim`, `anim_keys`). The chunk data stays where it
      is. In 2,624 of S3's 2,627 loadable chunks the key frames are exactly the paired record's frames.
      All 569 disc sub-models come back unchanged.
    - `Model.problems()` names a record that no chunk holds; packart refuses such a model.
    - 10 of the modeller's 401 models had more such records than chunks: Higins and Jaro, Chester (Pegasus
      Knight), Eric (alt), Rick (alt), May (U, P1), Franz P2 and Bleu (U, P1). In Bleu the added Item record
      also moves Special 1-3 onto each other's chunks.
    - Shown in Beetle with the fix: Higins and Jaro in slot 7 run both scenes (frames 969 and 2042; 740 and
      2200) and animate. Their sprites were in for these runs too.
  - **Morton's sprites (fixed 9 Nov).** His sets are Unoma's own (40 x 40), and packart stopped on them with
    `frame 0: 1600 pixels, expected 48 x 32`. The cause was the host, not slot 7 or the stage-to-tier mapping
    (U, P1 and P2 go to tiers 0-2 as in every pack). Unoma's small field sets (CBF58, all three tiers) are
    another pose, him sitting at a bowl: 48 x 32 frames, 24 of them, with an eating animation. No pack frame
    can fill them, and in a slot that stands in rooms they would be the wrong shape anyway.
    - On S3, 6 of 369 party tiers have a small set whose frame size differs from its full set's: Unoma's three
      field tiers, Jade's field tiers 0 and 1 (37: the full set 48 x 40, the small 40 x 40) and David's
      field tier 0 (29: the full set 40 x 40, the small 48 x 40). Unoma's and Jade's have no set of the
      same layout (scripts, frame count and size) whose small set is a cut to borrow.
    - `packart.cut_small` builds that small set from a template: a small set cut from its full set (3 poses
      in the host's directions and frame size, the idle on script 1). It takes the slot's own small set at
      that tier when that fits, else the first such set of the party rows, the host's kind first. The
      template's poses take the host's script-1 poses in order of first appearance. That rule holds in 269
      of S3's 310 tiers whose small set is a cut: the small set's script 1 plays the full set's script-1
      poses step for step.
    - Morton in slot 7: tiers 0 and 1 are cut on Julian's own small sets, tier 2 on Synbios's (Julian's
      has 6 directions). Each holds the pack's standing pose and its two idle poses (Unoma's 4, 0, 1),
      registered under 7 with filters 0-2. packart reports each such cut. With models and sprites he plays
      both combat scenes of battle 1's self-playing state (Beetle, run15's route, 9 Nov: 33 and 13 frames
      kept). The rooms that show the small field sets were not visited.

First batch, all on party bases: Shade (Hayward), Sonette (Kate), Wendy (Masqurin), Shriek (Zero), Julia
(Eldar) and Hanzo (Hagane). The dwarves on the modeller's: Gates and Ridion (Gort), Paige (Jaha promoted) and
Ruce (Luke (Lug)). Head swaps:
- Ian (Synbios, Medion's head);
- Deanna (Synbios, Julian's head, its hair brown);
- Varios and Kashing (Campbell, Unoma's head);
- Yeesha and Natasha (Masqurin promoted, Isabella's head);
- Mayfair and Cynthia (Grace, her own head moved over so the cap and hair recolour apart);
- Mishaela (Masqurin, Hedva's head).

Nick (Synbios) and Morton (Unoma) keep their base's heads. All 21 are ready and match their roster rows. Compare
sheets of art, model and sprites come from `Work/roster/scripts/compare_sheet.py`, and the packs at large from
`pack_sheet.py`.

- **Head part choice:** a head's "part" and "host_part" may be "largest", and its "drop" may be "group".
  - "largest" picks the part of most polygons among those reaching above the topmost part's bottom. Jubei's
    topmost part is her bun, and it has a different number in each weapon slot (23, then 11; the head is 22,
    then 10).
  - "group" folds the other parts of that group (the bun) to a point.
  - A dropped part keeps its polygons with every point at its centre. No part on the disc has no polygons, and
    Beetle's combat hung (a black screen) on Rush's model when the bun had none.
- **New geometry** (`headgear.py`, a recipe's or stage's "gear"):
  - Shapes are fitted to the head part's box and appended to that part, so the head's animations carry them:
    - band (headband, circlet; "flare" widens its lower edge for a scarf or neck guard, "back" keeps it off
      the face);
    - cap (cap, helmet, turban, hood; "front" opens the face, "dome" rounds it off and drops straight down);
    - brim (a hat's brim);
    - cone (horn, spike);
    - tube along a path (ponytail, plume);
    - fin (feather, crest, face guard).
  - A band follows the head's outline at its height, taken per direction from the middle of the points there.
    A cap does the same with "hug": true. Otherwise rings are ellipses about the head box's middle, and "size"
    or "fit" can override that ellipse.
    - The box can mislead badly. Medion's hair reaches far behind his head, so a band about the box's middle
      stood about 1.6 model units out in front of Ian's face (the head is 4.6 tall).
  - The polygons are flat-coloured, like the disc's own (attribute 0x4C4, its colour), and turned outward.
  - "gear_part" puts the gear on another part.
  - A mesh past the limit leaves that weapon's model without the gear (logged).
  - In Beetle, Ian's red headband stays on through both combat scenes of battle 301.
- Gear so far (recipes batch1, batch2_dwarves, batch3_heads, batch4_gear, batch5_heads):
  - Shade: feathered green cap. Sonette: ponytail and tie. Gates: horns. Ian: red headband.
  - Cray (Kahn, Medion's head): white turban with a fall at the back.
  - Sig (Kahn, Murasame's head): his own headband, hair to red.
  - Bill (Kahn, Gracia's bald head part): red headband, blue-grey scarf.
  - Rush (Jubei, the bun dropped): kabuto with neck guard, gold crescent crest, dark face guard.
  - Kojirou (Jubei): a high tail of hair. Jubei's eye patch stays, being in her face texture.
  - Centaurs on Campbell:
    - Mead (Dantares's head, hair brown);
    - Dawn (Spiriel's head), Apis (Irene's head, red headband);
    - Sylvia (Masqurin's head, hair blue, a hugging helm with a plume);
    - Polnareff (Medion's head, hair auburn, gold circlet).
  - Knuckles (Kahn, Gracia's head scaled up): a red topknot.
  - Odd-Eye (Julian, hair blue); Minto (Masqurin, hair orange, a bun); Sasuke (Hagane, Murasame's head): a
    tuft.
  - Astral (Masqurin's promoted robe, Syntesis's head, Masqurin's own hair dropped): a wide-brimmed hat with
    a band and a feather, a long beard, white hair at the back.
- **Size and polygons:**
  - A head swap now leaves out the host head's own textures, which nothing draws any more. The rest are
    renumbered, and every other part keeps its pixels.
  - `wlzss.compress_optimal` (makepack's textures) parses optimally: the fewest items, searching 256 matches
    back. On 150 S3 sub-models it comes within 0.14% of the disc's streams. The greedy `compress`, still the
    default for the builds, came out 0.25% larger on Campbell's. Each model costs about 0.7 s.
  - The polygon count is what hangs a combat (ENGINE_NOTES): 483 ran, 510 and above hung, against the Masked
    Pegasus. makepack logs a sub-model over its base's own count or 483, whichever is more.
  - Dropped parts keep a single folded polygon, so dropping saves polygons.
  - Kept under the budget:
    - Sylvia's helm has fewer segments and her plume is a cone.
    - Sonette drops Kate's back hair (drop ["+1"]: the part after the head, in every slot) for a 5-sided
      ponytail, without the tie.
    - Ian's P2 has no headband.
    - Kashing and Varios take Edmund's head (91 polygons) instead of Unoma's (216).
  - Deanna's P2 stays a few polygons over (Synbios P2's 493 with Julian's head: 500).
- **Zones** (rule "zone": [from, to], heights from the figure's top 0 to its feet 1). A model part counts by its
  middle at rest, a texture by the parts that use it, and a sprite pixel by its row within the frame's opaque
  rows. The weapon has no zone.
  - Campbell's horse and his armour share colours. A centaur recolours its rider over [0, 0.5] and its horse
    over [0.5, 1], the horse's flat legs by saturation (the gauntlets near 0.54 are more saturated).
- Hue rules take "smax" too. Kahn's skin and his robe share a hue, and only saturation tells them apart.
- Sprites still show the base's head: Kahn's turban on Sig and Bill's battle sprites, recoloured.

#### Heads made from nothing (`headmodel.py`, 2 Nov 2026)

For characters whose bases are a weak fit, a stage's head may be built from parameters instead of taken from
another character: "head": {"new": {spec}, "drop": [...]} (makepack `new_head`).

- **What S3's heads are made of** (measured on Synbios, Medion, Julian, Masqurin and Grace):
  - 93 to 106 polygons a head part, plus separate parts for a ponytail (Masqurin's 20) and the like.
  - About three quarters are flat-coloured: hair, the back and sides of the head, the ears, the neck.
  - The face is 20 to 26 textured polygons (Synbios 22 of 94, Masqurin 20 of 93, Medion 24 of 96, Julian 26 of
    104; Grace's hooded head is 96 of 106). Each draws its own small texture (8 to 64 texels wide, 1 to 58 high),
    painted for that polygon. Left and right halves often share one, flipped (dir 0x22).
  - Attributes: flat 0x4C4 with sort byte 0xC3 (some 0xC1 or 0xC2), textured 0x4AC with 0xC7 (some 0xC6 or 0xC5).
- **Our heads follow that:**
  - The skull is a lattice of 8 rings by 10 columns: the crown, four cranium rings, then three rings down to a
    jaw line (the chin, the jaw's angle under the ears, the nape).
  - Cells above the hairline (set per column group: front, temple, side, back) are hair and grow outward
    ("volume"). Skin cells within 60 degrees of the front are the textured face. The crown and underside fans
    pair their triangles into quads.
  - Hair pieces: three-sided spikes, fringe locks (sort 0xC1, drawn over the forehead), and a curtain of long
    hair through the back with jagged ends and alternating strand colours. Ears are human or elf, and any of
    headgear's shapes may be added ("gear", fitted to the skull).
  - The face is painted on a front-view canvas without any imaging library (makepack runs under `python -I`):
    almond eyes with a dark-to-light iris, pupil, highlight and a heavy upper lid; brows, the nose's shadow, a
    mouth, blush and free shapes ("paint": hair over the forehead, marks). Each face polygon's texture samples
    that canvas through its corners, 18 texels a model unit.
  - The neck's bottom goes where the host head's neck ends (`neck_anchor`): the middle of its lowest tenth.
- **First three** (recipes batch6_newheads), all low-confidence bases:
  - Mars (Shining Wisdom; Synbios U and P2): auburn hair with a cowlick, a fringe of four locks and five spikes,
    blue eyes. 97 polygons, Synbios P2's own 97, so his promoted model keeps Synbios P2's 493.
  - Pyra (Shining in the Darkness; Masqurin, her ponytail dropped): red hair parted in the middle, two braids
    with red bows, amber eyes, small elf ears. 124 polygons (Masqurin's head and ponytail are 113).
  - Karry (Shining Wisdom; Masqurin): pale blue skin, wild blue hair falling to the waist, long ears, a red mark
    on the forehead. 125 polygons.
  - Their face textures are 16 to 18 a head and about 10 KB.
  - In Beetle (Julian's slot, battle 301) all three ran both combat scenes, and the faces, bows, ears and
    Karry's mark read at the opening close-up.
  - Still short of the disc's: S3's face textures carry painted shading (cheeks, the nose, the lips), ours
    flat skin with drawn features; the hair silhouettes are simpler; the sprites keep the base's head.
- **Second pass** after comparing with Synbios and Julian from eight angles: blade spikes, a nape point over the
  neck, faceted shells, a narrower jaw, bigger ears, painted shading, and a headband painted across the face as
  Julian's. Mars rebuilt with them (still 97); Ian made from nothing for review (`recipes/headtest_ian_new.json`:
  107 polygons, his P2 trimmed to Synbios P2's 97 through per-stage overrides), beside his Medion-head pack.
  Each technique, what it copies and the values used: `docs/HEAD_STYLE.md`.
- **Third pass: copied face shapes and personal features** (2 Nov). "face": a disc character's name (or several,
  weighted): makepack (`face_shapes`) reads that head's face and the face lattice is put on it (headmodel
  `face_ref`, `Head.fit`), the textured face then reaching the sides of the head as the disc's does. The
  characters differ by eyes, brows, mouth, hair and ears, chosen after their art. Eyes moved in and made smaller,
  no eyelashes, mouth higher; fringes kept off the eyes (Ian's like Medion's). Mars on Synbios and Medion's faces,
  Ian on Medion's, Pyra on Marky's, Karry on Syntesis's. The rules to follow for any new art: `docs/ART_STYLE.md`.
- **Fourth pass: the texel-grid painter, Nick and Natasha** (4 Nov). The face's features are painted on a layer
  of their own and sampled at each texel's middle, as the disc's pixel art (black lid bars, dark irises coloured
  at the base, block highlights, thick level brows, blocky noses and mouths); only the skin's shading is
  averaged. Each character's mouth, brows and eyes differ (corners, gap, offset; arch, taper, tilt; round, lid
  depth). Nick (Synbios and Julian's faces) and Natasha (Marky and Kate's) get heads made from nothing, built
  for review beside their packs with borrowed heads.
- **Fifth pass: faces on the disc's polygons** (4 Nov). A new head's face is one disc face's own polygons and
  points (headmodel.disc_face) instead of the lattice's cells, lit by the engine as the disc's faces are: a few
  clear planes, no points shared with the hair. The hairline and the head's width follow the spec; a face
  that does not fit falls back to the next named, then the lattice ("face_mesh" picks one or turns it off).
- **Sixth pass: lens eyes; Max, Sheela, Pazort** (4 Nov). Eyes are lenses by default, as most of the disc's are;
  face textures' rows run level under the features; mouths at the disc's width. Max, Sheela and Pazort get heads
  made from nothing, built for review; Pazort's on the modeller's Dark Mage body (a pack stage can now take a new
  head).
- **Seventh pass: more disc heads; eyes in place** (5 Nov). Sixteen more disc faces reviewed. New heads' eyes go
  where the copied face's own sit, inside its eye polygon, and draw in level runs (the teeth on their lids
  gone); noses in two clear tones at the disc's size; the head's underside skin (Max's hair showed under his
  chin); the nape a point over the neck. All nine rebuilt on Medion's layout. Then Deanna (a fringe of strands
  across one eye), Ruburan (an elf with a long ponytail, on Hagane) and Kojirou (a samurai's tail, on Jubei) made
  the same way, for review; then Odd-Eye (odd eyes), Hawel (glasses), Minto (a bun with a pin), Sig (a big nose and
  a grin) and Dawn (a centaur with a winged circlet). Then the owner's notes on seven of them: thick fringes, Hawel's
  strand lines, Minto's bun joined to her hair, Sig bald with a mohawk, Dawn a girl with a wing each side; then their
  second notes: fringes joined to the hair and over the headbands, Max's neck, drawn feathers and wings, Sig's
  mohawk growing from his scalp; a new head centred on the host's face (it sat off the neck of a host whose hair
  sweeps to one side).
- **The Warriors' heads** (5 Nov). Fourteen Warriors and Red Barons from outside SF3 with heads made from nothing
  (Work/roster/recipes/review_warriors.json, packs in Work/newpacks_review): dwarves on the modeller's Dwarf packs
  with built beards, moustaches and ball noses, helms with horns, spikes and plumes; Lemon's mail coif, Vyrun's
  huge moustache on Obright's body, Mortred on Rogan's; and Bill, a Monk (the art first taken for Luke), on
  Kahn's. headmodel's "beard", "moustache", "nose_ball", "neck_colour", "rim" (a helmet's rim the shell's own
  row) and headband "ring" (all round a bald head); makepack's "chin" (where a host head hangs a beard below
  its chin).
- **The Knights' heads** (9 Nov). Seventeen Knights and Pegasus Knights from outside SF3 with heads made from
  nothing (Work/roster/recipes/review_knights.json): SF2's on the modeller's packs, the Gaidens' on their earlier
  bodies and colours, SF1's Ken, Mae, Pelle, Vankar and Earnest drafts from the survey awaiting art. Name
  conflicts and missing art are logged in Work/roster/names_and_art_log.md (the owner, 9 Nov). headmodel's new
  "flat_top" (Varios's); headgear's "mesh" (Stella's hair on Sylvia).
- **The healers' heads** (9 Nov). Fourteen Priests and Monks from outside SF3 (Work/roster/recipes/review_healers.json):
  the SF1 and SF2 ones on the modeller's packs, Milo and Sane on Gort's, the Gaidens' on their earlier bodies (their
  old head rules on the sprites only). headmodel's new "tonsure". The SF1 Knights, healers and Luke remade from
  Sega's SF1 art.
- **The rest of SF1's heads** (9 Nov). Max (unpromoted and promoted), Hans, Tao, Diane, Anri, Arthur, Lyle,
  Kokichi, Hanzou and Musashi from Sega's SF1 art on the modeller's packs (Work/roster/recipes/review_sf1.json;
  Max on Synbios as before). SF1's nine beasts, birds, robot and dragon keep their packs' SF3 heads for now
  (Work/roster/names_and_art_log.md).
- **Heads drawn the game's way round; common hair faults** (9 Nov). The model viewer (x8view.render) and the review
  renders drew mirror images (+x on the viewer's left; the Saturn draws it on the right). Fixed; Minto, Ruburan and
  Deanna were the wrong way round in the game and are mirrored ("mirror": true). Every head's hair now grows out
  of the shell (nothing floats), side locks are sideburns lying on the face, human ears have a shaded hollow; the
  owner's first six revised. Every review pack rebuilt from Work/roster/recipes/review_all.json (one recipe per
  pack); the faults per head in Work/roster/hair_audit.md; the sheet of every head in Work/face_sheets.
- **New weapons: Dantares with an Arrow and a Shell** (12 Nov, the owner). On the Bow Knight's rig and attack
  (Waltz's promoted model), its bow (weapon slot 1, Arrow) and its shell (slot 3, Shell) only, through
  makepack's new "slots" ([1, 3]: those base slots, written as model1 and model2). His own armour on it (the
  owner: "his original armour, adapted to the new rig"): the two centaurs share one skeleton (the same parts at
  the same places at rest; the Bow Knight has more: bow limbs, shoulder pads, a quiver, a two-piece tail), so
  makepack's new stage "body" (transplant_body) puts Dantares's parts into the Bow Knight's as they lie: horse,
  legs, tail, torso, head, arms; the bow arm his other forearm mirrored (no shield: that hand holds the bow); the
  bow, arrow or shell and quiver the Bow Knight's; its shoulder pads and second tail piece folded away (446 and
  451 polygons to its 486 and 491). Unpromoted only for now: Work/roster/recipes/weapons_dantares.json ->
  Work/newpacks_weapons. Beetle: both combat scenes (27/10), the armour following the draw and shot.
- **On the enemy Bow Knight** (13 Nov, the owner: the Bow Knight of S1 chapter 6's battles, monster 7,
  X8PC707.BIN): Dantares and Campbell (both centaur Knights) with an Arrow, their own armour on its rig the same
  way, through makepack's stage "monster" (a monster's one model and attack as the base, the sprites from the
  body's donor). The same skeleton again (legs, arms, bodies at the same places); the monster's arrow is three
  parts in the hand opposite the bow, its plume and neck separate (folded), its tail two parts (the knight's
  one tail on the root). Dantares 442 polygons; Campbell 495 with all his parts (his head 118, his pauldrons 40
  each), so the monster's lighter horse rear body in his colours and no quiver: 483. Recipe
  Work/roster/recipes/weapons_bk_enemy.json ("Dantares BK", "Campbell BK"); attack videos (scratch dvideo.py:
  the opening battle's combats sent to stage X2ST008 and backdrop 8 in the test image, X014's scenery table
  records 0 and 1; the unit's MP held at 0 so the AI attacks) in Work/videos.
- **Over the polygon limit: freeze, not slowdown** (13 Nov, the owner asked). Campbell on the enemy Bow Knight at
  483, 486 (with the quiver), 495 (all his parts), 506 (nothing folded) and, as test models, 522 and 606, through
  battle 1's combats (scratch hangtest.py): up to 506 every scene ran with the same frames and pictures as at 483;
  at 522 and 606 the scene where the Masked Pegasus attacks him went black on its first frame and never ended,
  while his own attack on the Masked Monk ran normally even at 606. The limit depends on the other fighter
  (makepack's COMBAT_POLYS note); 483 stays the budget until more pairs are measured.
- **The combat polygon limits, measured** (13 Nov; scratch polytest.py: our unit and the Masked Monks and Pegasus
  padded with polygons drawn twice, 17 runs of battle 1, every scene timed and its picture rate and SGL's count
  read). **A defender over 512 polygons crashes the scene as it opens** (512 ran, 513 and 516 crashed): the
  master CPU in 1ST's error loop, X014's model part and item pools (0x060B8000, 0x060B0000) overwritten. Attackers
  of 579 to 704 ran, but every unit is attacked sooner or later, so **512 is a model's limit**. On screen, up to
  1,392 polygons (both fighters, the stage, other units) ran at the stock frame rate: no slowdown. SGL's per-frame
  cap (1,500; 1ST.BIN +0xC152) only stops drawing models that start past it: lowered to 1,000 nothing changed (it
  is checked before each model), at 700 pieces of the stage weren't drawn, with no freeze or slowdown. Totals of
  2,500 can't be reached in a combat: two fighters (the defender at most 512, a model's mesh at most 0x8000
  bytes, about 640 polygons of real geometry) and the stage come to about 1,400-1,500. Textures are a separate
  budget (both fighters' share VDP1 memory; a model at most 0x2C000).
- **What the game itself uses** (13 Nov; scratch polysurvey.py, effectsurvey.py, the GS-9203 disc): no model
  passes 512 polygons. The force: Penn, Penko, Marky, Unoma and Gracia 512 at most (promoted), Turk and Pendolf
  511, Campbell, Isabella and Brigit 510; the fewest Hagane 315. Monsters: Galm 512, Jane 509, Rogan 507, Bulzome
  502. Summon creatures (which take the caster's place): Demon King 510, Thor 507, Zephyrus 456, Tiamat and
  Hell Dragon 438, Proserpina 429, Thanatos 411, Golem 404, Phoenix 286, Wendigo 156. Every EFFECT.BIN slot played
  in battle 1's first combat (X014's spell -> slot table set in RAM, a 483-polygon caster against a Masked Monk of
  398; 934 polygons on screen before the effect): the most in a frame, Tremor 1,603 (past SGL's 1,500, so some
  models dropped that frame, no freeze), then Proserpina 1,381, Shining 1,370, Chaos 1,258, Thor 1,236, the
  breaths about 1,110-1,230, Spark 1,167; every slot ran at the scene's usual rate (slot 52, the unfinished title
  effect, never ends, as known).
- **Weapon models, the module** (14 Nov; the owner's design): docs/WEAPON_MODELS.md. The rig survey (rigs.py:
  every combat model's skeleton, part roles and proportions, Work/rigs), the fitting (weaponmodel.py: the Medion
  on Kate lessons as rules), the test (weapontest.py) and the page /weapons in the editor server (a character's
  weapon grid, rigs ranked, the rig's specials listed, previews, packs, Beetle videos).
- **512 is the defender model limit.** A lighter model when defending would need X014 to load a second sub-model for
  side 1 (the defender's buffers); its animations need nothing new while the parts stay the same (they move whole
  parts: polygons cut within parts, or parts folded to one polygon, keep the animation data as it is). Not done.
- **Medion with a bow on Kate's rig** (13 Nov, the owner; a test): Kate's Sniper model (tier 1, weapon slot 1;
  she has no tier-0 model) with Medion's parts **fitted**, as the two skeletons differ (her 32 parts to his 17,
  shorter): makepack's body parts take {"part", "fit": "top" | "bottom" | "centre"} and a body "scale" (0.94):
  each limb put by its top joint, the chest where it sits against his own shoulders ("with": 8; by its waist it
  stood 1.5 units high, the owner), the head where it sits on his own chest ("with": 7;
  fitted by its neck onto her head it sank 2 units into his chest, the owner); her skirt, hair and hip pieces
  folded to one point each first (fold_parts: the mesh had passed its 0x8000 buffer with them kept). 498
  polygons, mesh 0x7C18. Beetle: the bow drawn and shot with his arms (and her After Burner special, also with
  him); videos and frame sheets in Work/videos. **Textures have a side's limit too:** the first build carried
  0x231C0 bytes of textures (Kate's for the folded pieces kept, his left and right limbs' twice) and in Beetle
  everything below his stomach drew with other texels (the owner saw Kate's skirt); a combat side holds 0x1C000
  (X014 copies the rest elsewhere while the textures keep their first addresses). makepack now leaves out
  textures nothing draws and keeps identical ones once (compact_textures, after a body transplant): 0x18670, his
  armour whole in Beetle; and warns past 0x1C000.

## Roster

The owner's roster sheet (`sf3xpand roster`, a row per character of the merged campaign, the
expansion's and the outside games' included) is the source of a pack newcomer's stats. Its CSV
export is Windows-1252 with an en dash for empty. `tools/randomizer/roster.py audit ROSTER.csv
DISC.cue OUT.csv` checks it against the game (the owner, 27 Oct 2026: "anything that doesn't match the
game is wrong and should be corrected in the file"; nothing is extrapolated):
- the 60 Player rows (SF3XID = the disc's character id, the same on all four discs) against their
  stats rows: base stats, promotion bonuses, growth figures, classes, luck, move, turns, regen,
  resistances, element bonuses, Slow and Boost %, movement type, weapon and accessory types and
  spells learned;
- every row's names (class, spell, item, weapon and accessory type, movement type) against S3's
  text and every growth figure against the figures a whole gain gives.
- Not compared: starting rows (the sheet's are the merged campaign's joins), specials (some differ
  from their standard weapons on purpose), supports, Critical and Counter, the model and sprite
  columns.

A finding is `correct` (the sheet differs from the game), `check` (may be meant: a fourth weapon
type, another name for a class, a name near one of the game's) or `info` (not the sheet's: a name
the expansion adds, a game value the sheet's columns can't hold: an Innovator curve that doesn't
start at the promoted one's level 20 plus the bonus, Garosh's Innovator HP dip).

Growth figures are the X033 editor's (SF3Lib GrowthStats): a gain k over a band is a growth value
(8.8 fixed point a level, k << 8 over the band's levels with the editor's divides); the figure is
the whole part plus the odds that two random numbers 0..0x7F and the fraction reach 0x100. It is
the sheet's notation for a whole gain, not a claim about the engine (whose mean gain differs in some
bands: unpromoted 10-12 and 12-14, promoted 20-30, found 16 Oct), and the audit converts both
sides through it. It gives all 492 figures of the owner's table
(`Work/roster/growth_options.csv`), which stops at +40 over 30-99: Arthur's 0.925 (+56) and
Pappets' 0.667 (+41) are the editor's figures too. Two gains can share a 3-decimal figure (1.000
over 30-99 is +69 or +70); a figure is read as the nearest.

First audit (27 Oct 2026): 71 cells to correct (28 characters), 27 to check, 287 infos; every
mismatch has the same value on S1, S2, S3 and the PD, so none comes from another scenario's row.
Second (27 Oct, the sheet's columns reordered): 40 to correct (13 characters: base stats, Hedva's
Earth resistances). New characters whose element values were copied from an original carry its old
errors (Hedva's resistances and Dark bonus in Tao, Anri, Alef, Oneanera; Uryudo's Dark bonus in
the SF1/SF2 priests).

### A newcomer's stats rows (S3)

`roster.class_line` and `roster.stats_rows` build a sheet row's stats rows (character byte left to
the caller), inside what the disc already has, so no list grows:
- **Class.** The sheet's names as the disc's ids. The engine promotes unpromoted id u to u + 0x20,
  so the unpromoted class fixes the promoted one (Archer / Gunner becomes Archer / Sniper, noted);
  a name the disc lacks needs a map to a disc class (the owner: the closest original), else that tier
  keeps the slot's class. Room for new names: 107 names (0x00-0x6A), 83 used by S3's characters.
  24 have none: 18 unpromoted ids, the unpromoted classes of S3's promoted joiners and already named
  for them (Steam Soldier, Werewolf, Trainer, Officer ...), each promoting to that joiner's class;
  6 first-promotion ids reached only by joining promoted (0x42 Rider, 0x43 Monk, 0x44-0x47 debug
  placeholders); no second-promotion id. The randomizer itself uses none of them (a character
  without the slot's tier takes their nearest tier's class). `Work/roster/s3_class_lines.csv`
  lists the lines (scripts/s3_class_lines.py).
- **Curves** from the sheet's silent levelling: unpromoted from the base, promoted from unpromoted
  level 10 plus the bonus, Innovator from promoted level 20 plus the bonus.
- **Spells:** an entry above the levels the disc defines for its spell is dropped (a level is
  defined by a range, MP or power: X002's records; an unused level reads {0, 1, 0, 0}). The record
  keeps 3 spells.
- **Element bonuses:** the disc's row with the same values (S3: rows 0-74; repeated rows keep the
  template's index), else the nearest. **Specials, weapon and accessory types:** names the disc
  has; others are left out. Bytes the sheet has no column for (+0x66, +0x6B..+0x72) come from a
  template row.
- Checked by rebuilding the 142 S3 Player rows from the sheet: equal to the disc but for the cells
  the audit flags, the fourth weapon types and their specials, Garosh's fixed Innovator HP and the
  7 curve-start quirks, and the promoted joiners: 35 (118 cells) don't reach the game's promoted
  start from unpromoted level 10 plus their bonus (`Work/roster/paste_promoted_bonuses_3.csv` has
  the bonuses that do; 4 would be below 0).

### A pack newcomer's rows (`randomize.py --roster`, 29 Oct 2026)

`make ... --packs DIR --roster ROSTER.csv [--class-map MAP.csv]` gives each pack newcomer its own
rows (`randomize.roster_own`), in every copy of the tables, character byte the slot's:
- **The roster row:** the pack's folder is its roster name. A name two rows share (the two Lukes), or
  a folder the sheet lacks (SF1's Luke is `Luke (Lug)`), is resolved by the pack's name and pool
  (Shining Force 1 → SF1, 2 → SF2, Shining the Holy Ark → SArk). It is never another game's character
  of that name: the Holy Ark's Arthur doesn't take SF3's.
- **Stats rows** at the tiers the slot has (the newcomer joins at the slot's level and tier), from
  `class_line` and `stats_rows`. A tier the line lacks keeps the slot's row. Unpromoted and promoted
  go together, because the engine promotes class u to u + 0x20. With no class of the disc at the
  slot's tiers, or a needed tier without base stats or figures, the slot keeps all its rows (reported).
  `--class-map` (a CSV: sheet, disc) gives a disc class for the sheet's names the disc lacks.
- **Starting row:** the slot's level; the newcomer's class at the slot's joining tier, sex, weapon
  and accessory (the sheet's when the disc has the item and the newcomer uses its type, else the
  slot's when it can, else none), items (the slot's when the sheet lists none) and weapon skills
  (its weapon types, points from WXP #1-4).
- **Second promotion row:** {slot, promoted class, Innovator class}. The story's `set_class` literals
  (X1BTLAHL: Julian 0x20/0x48, Gracia 0x58) take the newcomer's class of that tier.
- **Room:** each table has room for one more row on S3. A kept slot whose own character plays elsewhere
  can need more (3-tier slots, 2-tier leavers). Stats rows that don't fit then lose the rows nothing
  reads: a moved character's tiers below the tier its new slot joins at.
- **Coverage, sheet of 29 Oct 01:38:**
  - 97 of 99 packs have a row (not Elise or Fidelity).
  - The SF1 rows (29) and 25 of the 26 SF2 rows have no base stats yet, and Lorinil none, so those
    packs keep the slot's rows.
  - The expansion's classes (Advisor, Tactician, Strategos ...) need a `--class-map`.
  - The Holy Ark, Monster and Soldier rows and the other Story rows are complete.
- **Shown in Beetle** (seed 52, the Arthur (stha) test pack): it lands in Penn's slot (14), and Penn
  plays slot 29. On a new game the record of 14 reads "Arthur", class 0x00 (Swordsman, the sheet's),
  level 10 (the slot's), move 6, luck 6 and Egress 1 (the sheet's). HP 24 is the curve's level-10
  point; MP, attack, defence and agility are within 1 of it (the routine varies them). Penn's record
  in 29 is his own class 0x29 at that slot's level 17.
