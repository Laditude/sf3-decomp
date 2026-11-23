# Shops: one schema (22 Nov 2026)

The user (20 Nov 2026, round 18; `DECISIONS.md`, "Mods (specials and shops)"): "As in a unified schema for shops? That
sounds good. The basis of most of them is the same inventory selection, just the means of getting there and how it
interacts are different." So: one shop schema. Every shop shares the inventory selection; each kind differs in how
it is reached and in what buying does.

Design only: nothing here is built. Facts were read in the decomp's C (`decomp/s3/x023.c`, `x027.c`, `x002.c`) and
the docs named (`ENGINE_NOTES.md` "The shops, X023" and "The blacksmith, X027"); anything not read or measured is
*(unproven)*; sizes not measured are *(estimate)*. Addresses are S3's engine. The questions are at the end (section 9)
and as sheet rows in `Work/incoming/open_questions_2026-11-14/new_rows_designs.md`.

**The decisions this design follows:**
- 18 Nov (`MOD_IDEAS_2026-11-17.md` §4): specials and spells are learned from the shop directly, not bought as items
  (answer 8); a bought spell replaces a slot's spell at that slot's level, from pools with the same number of levels,
  and the level-up raises the new spell (answer 9); a trainer gives a weapon type only to characters with models for
  it (answer 10); behind-the-counter shops in every town where the item or weapon merchant can be reached from behind
  the counter, shown by their having dialogue there (answer 11).
- 15 Nov (catalog `blacksmith-selection`, Core QoL): forging is no longer random: the player picks the material, then
  a shop menu offers every weapon that material can make for that character.
- 22 Nov: the magic merchant prices each spell and spell level (round 19); a merchant special replaced gets no refund
  (template answer 1); unlocks depend on the item, some with small scenes (answer 2); trainers fill empty slots only
  (answer 8); merchant icons from the sprites of enemies that use the special (answer 9).
- The specials themselves: `SPECIALS_DESIGN.md`. The challenge rewards that unlock shop entries: `BATTLES_DESIGN.md`.

---

## 0. In brief

A shop is **a way in** (who opens it, how), **an inventory** (an ordered list of entries, each with a price and an
unlock condition, shown by the one selection screen: rows of 7 icons with price tags) and **a purchase action** (what
buying does). The kinds:

| Kind | Way in | Entry | Buying | Module |
|---|---|---|---|---|
| Item / weapon shop (today) | the keeper's talk | item | the item to a member's bag | X023 |
| Behind the counter | the keeper's talk from behind the counter | item | as above | X023 |
| Rare items (today's deals and leaving offer) | entering a shop; leaving it | item | as above | X023 |
| Specials merchant | a merchant NPC | catalogue index | the member's 6th special | the merchants' module |
| Magic merchant | a merchant NPC | spell (a price per level) | a member's spell slot rewritten | the merchants' module |
| Weapon trainer | a trainer NPC | a character's new weapon type | the type in the member's empty slot | the merchants' module |
| Blacksmith | the smith's talk | material and weapon | an order, delivered later | X027 |

The 41 lists each bank has today stay as they are; new inventories live in a per-bank shop file that a switch reads
(the shop layer, section 2.3). With no shop mod on, nothing changes.

---

## 1. The engine today

### 1.1 X023, the shops (0x06078000, file 0x1D8, 25,268 B, 63 functions)

- **Exports:** 0 the icon menu (0x06078D14), 1 a weapon shop (0x06078E40), 2 an item shop (0x06078E8C). Scenes call 1
  or 2 with (keeper actor, shop id, first line, first label). About half the module is other modules' code copied in
  (X008's icon helpers, X026's member list, panels, item windows, slot picker, icon list, promotion panel).
- **The shop** (0x0607919C): the keeper's portrait (X022 export 20), the members (X002 export 20 mode 0: the current
  group's, the reserve included), the greeting (line +0), the deals unlocked; the menu: 0 buy, 1 sell (shop 101 doesn't
  buy back), 2 repair, 3 the deals.
- **Lines:** the scene's first line + 0 to +45 (greeting, gold short, who takes it, bag full, can't equip, sold, put it
  on, ...) and 9 labels (`ENGINE_NOTES.md` lists each).
- **Prices:** item row +0 (u16); selling 3/4; repair 1/4; the deals and the leaving offer full price; gold 0-999,999
  (0x06078DE8).
- **Buying** (0x0607928C): rows of 7 icons with price tags, wrapping; then a member (gold checked first); a full bag
  puts wearable equipment on through the fourth bag slot; can't-wear asks; can-wear asks "put it on now?".
- **In the shop menus** 1ST's game-frame counter stands still.

### 1.2 The 41 lists a bank

The shop table is **41 pointers** to 0-ended lists of u32 item words, read through one literal (S3 0x0607AF70 to
0x0607D718; S1 0x0607AC5C to 0x0607DA2C; S2 0x0607ADC0 to 0x0607D4C4). List = shop id % 100, + 20 for ids above 99, so
**ids 0-40 only: the table's length is fixed**. Each bank has its own X023 build with its own lists (`EXTENSION_LIMITS.md`,
"Shops and lists"); towns keep their own copies of equal lists. A scene may point the literal at a copy of the 41
pointers with one replaced: tested in Beetle on 19 Oct 2026 (a compiled scene ran an item shop of its own four items,
its greeting and labels copied into its own text bank). X027 carries copies of the 41 lists too (0x0607C454 on).

### 1.3 Rare items: the deals, the leaving offer, the depot

- **The deals** (X002, 0x06030DF0, exports 50-52): rare items the player sold (item row +3 bits 4/5), bought back at
  full price from the deals menu. Entering any shop of town k adds, once each, the deal lists 0 to k (X023 0x0607D7BC:
  a story flag 0x674.., then items). After flag 0x3EB (S3's battle 0x6B won), items 87 and 89 come back when nobody has
  one.
- **The leaving offer** (0x0607A004): one time in eight (1ST's `random(16)` at most 1), the town's haggle list
  (0x0607D7F8: {u32 item, u32 flag 0x620..}): the first item whose flag isn't set and that this shop sells, offered at
  full price, its flag set; refused, it goes into the deals.
- **The depot** (0x060311A0, exports 73-75). Deals and depot are **256 bytes each**: a nibble per item (0-9), or for
  items with row flag 0x80 a byte counter (0-99) from index 150, by the table 0x06036520. The merged list fits: 318 item
  nibbles (159 B) and S3's 22 counters (`SAVE_FORMAT.md` §0), so about 75 B are spare *(estimate: 150 more item ids
  before the tables grow)*.

### 1.4 Items

- The item word is **9 bits** (0-0x1FF) with flag bits above (0x4000 broken, 0x2000 carried by a monster). S3 uses
  0-0x12B; S1's and S2's own items are 0x12C-0x13D in the Definitive; **194 ids are free, 0x13E-0x1FF**
  (`REGISTRY.md` §1.3).
- A row is 24 B in X002's table (300 rows today); a name and description per bank's text; an icon in `ITEM_CG.DAT`.
  More rows cost X002's room (164 B left relinked, 1,092 packed, 22 Nov): **more than a handful of new items needs the
  Extension "Extended items" (planned) to move the rows out of X002** (`EXTENSION_LIMITS.md`, "Items").

### 1.5 X027, the blacksmith (0x06078000, file 0x1DC, 24,948 B)

- One export (0x0607B608) with the first of its messages. 42 of its 55 functions are X023's code at X027's addresses.
- **The materials table** (0x0607D830): 58 rows of 40 B: +0 the material, +2 a weapon type (0x81 any), 8 {weapon,
  weight} from +4 (0 ends), +36 the price (u32); -1 ends. Materials 101, 102, 103 and 286.
- **Ordering:** a material from a member's hands or bag; the row whose type is 0x81 or the type of the member's worn
  weapon or accessory, else one of its 8 types (record +0x5A-+0x61); of that row's weapons those the member may equip
  (then those it could after a promotion); one at random by weight; the row's price. The order is the weapon's id in
  story flag bytes 0x600 (high) and 0x610 (low); flag 0x210 "not ready" until the party has left the room (X002's scene
  change clears 0x200-0x2FF).
- S3's rule by a won flag: 0x3DF (battle 0x5F) changes items 101 and 102's line.
- `blacksmith-selection` (decided 15 Nov) replaces the random pick with a list: the same rows, shown as an inventory.

### 1.6 Who opens a shop

- Scenes load X023 (its file id in r4) and call slot 1 (0x0607800C, weapons) or slot 2 (0x06078018, items).
  **81 shop calls in 41 scene files: S1 30, S2 27, S3 24; the PD none** (`Work/data/merged/shop_calls.csv`: keeper
  actor, shop id, first line, first label, list). Deal and haggle list k belong to town k.
- X023, X025, X026, X027, X033 and X044 share the address 0x06078000 (one loaded at a time); churches load X024 and
  X033; the HQ's depot is X026.

### 1.7 Talk entries and facing

The scene's events are 12-byte entries {s16 key (low nibble the kind: 0 talk, 3 examine, ...), ...}; the faced object
with a talk event, else the cell two ahead. A key can test the leader's facing (bit 11, the facing in bits 12-15): the
HQ's bookcase is examined from the front only. The HQ talk tables are packed back to back, with no room for another
entry (`ENGINE_NOTES.md`, "Every HQ talk table").

---

## 2. The schema

### 2.1 A shop

| Field | Meaning |
|---|---|
| key | the shop's name in the data (`S3/X1BEERIN.BIN/0x0605E28C` for a shop call; a merchant key of `merchants.csv`) |
| bank | 0 S3, 1 S1, 2 S2, 3 PD, 4 the Gaidens (`BATTLES_DESIGN.md` §2) |
| kind | item, weapon, specials, magic, trainer, forge |
| way in | a shop call (an existing keeper), the back of a counter (the same keeper), a merchant NPC (a talk entry), the HQ, the smith |
| keeper | the actor and portrait (X022's face table: 180 NPC faces a bank) |
| lines | the first line and first label in the town's text bank (each kind its own set) |
| inventory | a list id 0-40 (today's), or an inventory of the bank's shop file |

### 2.2 An inventory: the shared selection

An ordered list of entries:

| Field | Item | Special | Spell | Trainer | Forge |
|---|---|---|---|---|---|
| ref | item id (9 bits) | catalogue index 1-63 | spell id | character id | material + weapon |
| price | the item row's (or its own) | its own | one per spell level 1-4 | its own | the row's (or its own) |
| who may buy | anyone (equip asked as today) | classes | classes | that character | the member's types |
| unlock | condition (2.5) | condition | condition | condition | condition |
| unlock scene | optional (2.5) | optional | optional | optional | optional |

The selection screen is X023's: rows of 7 icons with price tags, a member list with the eligible members lit. Entries
not unlocked are left out (not shown greyed) *(a presentation choice; the HQ menus grey what is not usable, so either
fits the game)*.

### 2.3 The shop layer and the shop file

- **The shop layer** (switch `OPT_SHOP_INVENTORIES`): an Extension in Core's Extensions section, on automatically when
  any shop mod is chosen (the 20 and 22 Nov rule for Extensions). Steps: off (41 lists a bank, today); on (the 41 plus
  up to 256 inventories a bank).
- **Ids:** a shop id from 0x100 names inventory id - 0x100 of the bank's shop file; ids below keep today's meaning
  (switch off, an id from 0x100 is never passed).
- **The file:** one per bank image, `_SHOP.BIN` (header, an offset per inventory, the inventories); written by the
  builder from the templates' CSVs. When a shop opens, its inventory alone is read (1ST's part load, as `x002_main`
  reads the specials block) into a buffer in the module running it: at most 512 B in X023 *(estimate: about 40 entries;
  X023 has 1,286 B left relinked)*, more in the merchants' module.
- **The original 41 lists** stay in each bank's X023 build as data the builder writes (byte-identical when no mod
  touches them).

### 2.4 The modules

- **X023** runs item and weapon shops, behind the counter included, and the rare items, with three changes under the
  switch: ids from 0x100, the inventory read, the unlock filter.
- **The merchants' module** (new): X023's C built a fourth time (as X024 and X027 are generated from it), at
  0x06078000 like X023, with the modes specials, magic and trainer, and room for its buffer. A merchant's scene loads it
  in X023's place. One file for every bank (it holds no bank's lists).
- **X027** runs the forge: the unlock filter, the new materials rows, and (with `blacksmith-selection`) the result as
  an inventory.

### 2.5 Unlocks (22 Nov, answer 2: per item, some with small scenes)

- **Conditions:** none (on sale from the start); a story flag of the shop's bank set; a reward bit set. A reward bit is
  what a Challenge Battle win gives (`BATTLES_DESIGN.md` §4.10): shops read only the resident reward bits, never the
  challenge table. Rewards are global (the Challenge file is shared by every save), so an entry unlocked by a challenge
  is on sale in every story save; one unlocked by a story flag only in saves that have it.
- **Unlock scenes:** optional per entry. A small scene in the town's own scene C (the keeper's or merchant's talk
  handler: dialogue and staging before the shop opens), played once per save; its "seen" flag is a story flag of the
  bank, chosen by the builder from flags no scene uses *(unproven: the free story flags of each bank are not counted)*.
  A scene that needs its own map or actors becomes a scene row of the bank (16 B of the layer's resident buffer; S2 has
  room for about 37 more rows). When it plays: once per save, on talking to the NPC after the unlock, and that NPC is not
  necessarily the merchant: an existing NPC is co-opted for the scene (23 Nov 2026, H-2: "1a, but it wouldn't necessarily be
  the merchant who unlocks it. An existing NPC would be coopted for these scenes.").

---

## 3. Each kind

### 3.1 Item and weapon shops (today)

Unchanged. Their lists are data (`shop_lists.csv`); a mod may change a list (the builder rewrites that bank's X023
data).

### 3.2 Behind the counter (`counter_shops.xlsx`)

- **Where:** every shop call whose keeper has dialogue from behind the counter (18 Nov, answer 11). Which ones is a
  survey of the 41 scene files' talk handlers *(unproven: not surveyed)*.
- **Way in:** the keeper's existing talk handler, where it already says its behind-the-counter lines: a branch there
  opens X023 with the back inventory's id (from 0x100). No new talk entry is needed.
- **Inventory:** items, a second list per shop call (`shop_back_counter.csv`: shop call to inventory), unlocks per item.
- **Buying:** X023's, unchanged.

### 3.3 Rare items

The engine's own rare-item system (1.3): new rare items enter a town's deal list (0x674.. flags) or haggle list
(0x620.. flags) in the bank's X023 data, with an unlock condition. What the user means by "rare inventories" is
question H-4; the assumption here is this system.

### 3.4 The specials merchant (`specials_merchant.xlsx`)

- **Entry:** a catalogue index (`SPECIALS_DESIGN.md` §4.1, §6.4): the special, its classes, price, animation; the
  icon a scaled-down sprite of an enemy that uses it.
- **Buying:** the eligible members lit; a member with a merchant special is asked to replace it (no refund); the
  index written to record +0x7F bits 2-7.
- **Module:** the merchants' module, mode "specials". Lines: who learns it, replace?, learned, not eligible.

### 3.5 The magic merchant (`magic_merchant.xlsx`)

- **Entry:** a spell, a price for each of its levels (22 Nov), the classes that may buy it.
- **Buying:** a member, then one of its three spell slots (record +0x24-+0x29, {id, level}) whose spell has as many
  levels as the bought one (its pool); the price of that slot's level; the slot's id becomes the bought spell, the
  level kept. An empty slot can't take one: replacement only (23 Nov 2026, H-3: "1a").
- **The level-up** (`x033_level_up` 0x060789BC and `x031_level_up`, the `spells:` loop; `MOD_IDEAS_2026-11-17.md`,
  "Traded spells and the level-up"): with `OPT_MAGIC_MERCHANT`, a slot whose spell is in none of the class row's 12
  learn entries is a traded slot, and when an entry for the traded-away spell fires, the slot's level rises instead of
  the old spell coming back. No save byte. Builder rules: a pool must not hold the buyer's class's own spells; a bought
  spell must have every level the slot can reach.
- Spell ids are one byte (the text code masks 0x7F); the spell records are X002's (20 B, 0x0602F16C).

### 3.6 The weapon trainer (`weapon_trainers.xlsx`)

- **Entry:** one per character (the heroes excepted): the new type for its empty slot (`SPECIALS_DESIGN.md` §6.3).
- **Buying:** only that character, not yet trained, whose class rows all have a model for the type; the type written
  to record +0x5A + slot and its skill entry claimed.
- **Module:** the merchants' module, mode "trainer".

### 3.7 The blacksmith's new craftables (`craftable_weapons.xlsx`)

- **New weapons** are new items (0x13E on; 1.4: the Extension "Extended items"), each added to its material's row for
  its weapon type: a row holds at most 8 weapons; a new (material, type) pair is a new 40-byte row in X027's data.
- **Unlock** per weapon: a locked weapon is left out of the row's draw (or, with `blacksmith-selection`, of the list).
- **The order** is stored as today (flag bytes 0x600 / 0x610 hold the full 9-bit id).
- The materials table sits three times (X027 0x0607D830 and its TABLE_D968 at 0x0607CEE4, X023 0x0607D968): the forge
  reads the first; the builder writes all copies alike.

### 3.8 The HQ's shops (Tweaks `hq-item-shop`, `hq-weapon-shop`, planned)

Another way in to the same inventories. The HQ talk tables have no room for another entry (1.7), so the way in is an
existing HQ NPC's handler or an entry of the HQ menu *(unproven: not designed)*.

---

## 4. The NPCs that open shops

| Who | Today | With the mods |
|---|---|---|
| Keepers | 81 shop calls (`shop_calls.csv`): the keeper actor, shop id, lines | the same calls; the back branch in the handler (3.2) |
| Merchants (specials, magic) | none | an NPC per merchant (`merchants.csv`: key and town); existing townspeople only, no new actors (23 Nov 2026, H-1) |
| Trainers | none | the same as merchants |
| The smith | X027's rooms (X1BEERIN: message 0x983) | unchanged |

Each new NPC needs scene work: a talk handler that loads the merchants' module and calls it, its lines (the town's X5
text bank: 64 KB at most, the largest translated 45,916 B), a portrait slot, and, for a new actor, its sprite set within
the town's sheet *(unproven: the towns' sheet room is not measured)*.

---

## 5. Save use

| What | Where it is saved | New bytes |
|---|---|---|
| Items bought | bags, the depot, the deals (as today) | 0 up to about 150 new item ids; then the depot and deals tables grow by 1 B per 2 ids each (`SAVE_FORMAT.md` §3.3) *(estimate)* |
| Rare items offered | the haggle flags 0x620.. of the bank (story flags, saved) | 0 |
| Unlock scenes seen | a story flag of the bank | 0 |
| Merchant special | record +0x7F (`SPECIALS_DESIGN.md` §4.2) | 0, or 1 B a character in the compact layout |
| Bought spells | the record's spell slots | 0 |
| Trainer | +0x5A + slot and a skill entry | 0 |
| Blacksmith order | flag bytes 0x600 / 0x610 | 0 |
| Challenge unlocks | the Challenge file (global, `BATTLES_DESIGN.md` §4.3) | none in the story save |

---

## 6. What each mod adds, and how it is switched off

| Mod (catalog item, proposed) | Switch | Needs | Adds |
|---|---|---|---|
| Shop inventories (Core Extension, automatic) | `OPT_SHOP_INVENTORIES` | | ids from 0x100, `_SHOP.BIN`, the unlock filter in X023 and X027 |
| Behind-the-counter shops (`counter-shops`) | none of its own | the shop layer | inventories; the keepers' handler branches (scene C) |
| Specials merchant (`specials-merchant`) | `OPT_MERCHANT_SPECIALS` | the shop layer, `extended-specials` | the merchants' module (mode specials); `SPECIALS_DESIGN.md` §7 |
| Magic merchant (`magic-merchant`) | `OPT_MAGIC_MERCHANT` | the shop layer | the merchants' module (mode magic); the level-up rule in X031 / X033 |
| Weapon trainers (`weapon-trainers`) | `OPT_WEAPON_TRAINERS` | the shop layer | the merchants' module (mode trainer); `SPECIALS_DESIGN.md` §6.3 |
| Craftable weapons (`craftable-weapons`) | none of its own | the shop layer, `extended-items` | items, materials rows, icons |
| Rare items (data) | none | the shop layer when unlocked | deal and haggle list entries |

**Off.** Each switch off compiles to today's code (the modules built with and without the change byte-identical, as
the Extensions' checks); the builder writes no shop file, no merchants' module and no list change; the scenes' calls
and handlers are as ported. A mod's data without its scenes (a merchant with no NPC) is refused by the builder.

---

## 7. Costs

Room from `tools/builder/data/codespace.json` (packed, no switch) and `codespace_relinked.json` (room less used), 22
Nov 2026; the bytes each change takes are *(estimates)*.

| Where | What | Takes | Packed free | Relinked left |
|---|---|---|---|---|
| X023 | ids from 0x100, the inventory read, the unlock filter, the 512 B buffer | about 200-400 B + the buffer | 1,200 | 1,286 |
| X027 | the unlock filter; new materials rows (40 B each) | about 100 B + rows | 1,268 | 1,338 |
| X031, X033 | the magic merchant's level-up rule (twins) | about 100-150 B each | 680 | 620 |
| X002 | new item rows, 24 B each | the Extension "Extended items" | 1,092 | 164 |
| The merchants' module | X023's C plus three modes (about 600-1,000 B each) | a file of about 25 KB, loaded only in a merchant's room *(unproven: the 0x06078000 window's true end; X044, 27,928 B, is the largest module loaded there)* | | |
| Scene C | the back branch, merchants' handlers, unlock scenes | per town *(unproven: the scene window's room per file is not measured)* | | |

- **RAM:** nothing resident; the inventories are read into the running module. The reward bits that unlocks read are
  `BATTLES_DESIGN.md` §4.10's.
- **Save:** section 5.
- **Disc:** `_SHOP.BIN` per bank (a few KB *(estimate)*), the merchants' module (one file), new item icons in
  `ITEM_CG.DAT`, merchant icons.
- **Text:** each keeper or merchant's lines in the town's text bank.

---

## 8. Build order

Each step one commit; each switch off byte-identical at every step.

1. **The shop layer:** `_SHOP.BIN`'s writer and reader, ids from 0x100 in X023, the unlock filter. Gate: the 41 lists
   unchanged (X023 identical off); a planted inventory (SYNTHETIC, labelled) sells in a real-play town state.
2. **Behind the counter:** the survey of the keepers' back dialogue (3.2), then the handlers' branch, town by town.
3. **The merchants' module** (generated from `x023.c`, as X024 and X027 are) and its first mode, the magic merchant
   (no other system needed), with the level-up rule in X031 / X033.
4. **The specials merchant and the trainer** (with `SPECIALS_DESIGN.md` §9's steps 5 and 6).
5. **Craftables,** after "Extended items" moves the item rows; with `blacksmith-selection` if chosen.
6. **Rare items and unlock scenes,** when the reward list and the mod brief arrive.

---

## 9. Questions for the user

As rows H-1 to H-4 in `Work/incoming/open_questions_2026-11-14/new_rows_designs.md`:

- **H-1** Merchants and trainers: new NPCs, or existing townspeople (section 4). *Answered 23 Nov 2026: "No new actors, existing only."*
- **H-2** When an unlock scene plays (2.5). *Answered 23 Nov 2026 (2.5).*
- **H-3** The magic merchant and an empty spell slot (3.5). *Answered 23 Nov 2026: replacement only.*
- **H-4** What "rare inventories" are (3.3). *Parked 23 Nov 2026 with fuller context (`parked_mod_questions.xlsx`).*
