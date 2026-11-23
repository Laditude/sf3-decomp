# Specials: one design (22 Nov 2026)

The user (20 Nov 2026, round 18; `DECISIONS.md`, "Mods (specials and shops)"): "Yes, if this is going to cause no issues
in builds that don't use either personal or merchant specials, then proceed. We need to add special data to the save
region if any of the mods requiring this function are enabled." So: one design for the specials, slots 1-6, before
the personal or the merchant special is built; every mod behind its own switch, a build without it byte-identical; the
specials data in the save only when a mod that needs it is on.

Design only: nothing here is built but the Extension "Extended specials list" (`EXTENDED_SPECIALS.md`, built 16-17 Nov
2026). Facts were read in the decomp's C (`decomp/s3/x013.c`, `x002.c`) and the docs named; anything not read or
measured is *(unproven)*; sizes not measured are *(estimate)*. Addresses are S3's engine (the Definitive's). The
questions are at the end (section 10) and as sheet rows in
`Work/incoming/open_questions_2026-11-14/new_rows_designs.md`.

**The decisions this design follows** (all quoted in `DECISIONS.md` or `MOD_IDEAS_2026-11-17.md` §4):
- 18 Nov: the personal special adds a flat +10 to the critical chance (not counted as a ready special); its rule is
  per character (stat, value, special, animation); its damage may be the weapon's flat attack, without the
  weapon-skill bonus; it never fires as a counter; personal and merchant specials apply with any weapon; animation
  Special2 by default, an override per entry; a merchant sells 10-20 specials, 63 in all is more than enough; with 5
  specials ready the weights are 15/20/25/25/15, with 6 10/15/20/25/15/15 (the extra ones appended, interchangeable);
  icons are still, scaled-down sprites.
- 11 Nov (`SAVE_FORMAT.md` §9): a character's class specials are rebuilt from the class rows, not saved.
- 16 Nov: special ids to 1024; the Extension is automatic (Core). 20 Nov: 75 named specials past 255 in the basic
  step (no cartridge); steps of about 120, 300 and 512 named are cartridge-only, sized to what packs.
- 22 Nov (the templates' points): (1) no refund when a merchant special is replaced, it is rolled into the cost; (7)
  the personal special's condition is stated per special; (8) trainers only fill empty weapon-type slots, the heroes
  get no new type, everyone else one, with animations to be built; (9) a merchant entry's icon comes from the sprite
  of an enemy that uses the special; (10) new specials have their own effect column.

---

## 0. In brief

| Slot | What | Where it comes from | Saved | Mod |
|---|---|---|---|---|
| 1-3 | the worn weapon type's three class specials, as many as its skill level | class row, record +0x38 | no (rebuilt) | none (the game) |
| 4 | the weapon's own special | the weapon item, record +0xAE | no (recomputed) | none (the game) |
| 5 | the personal special | the character's rule in the specials block | no (derived) | Personal specials |
| 6 | the merchant special | record +0x7F bits 2-7: a catalogue index | yes, only with the mod | Specials merchant |

- One list (today's `x013_specials` with slots 5 and 6 appended), one picker (weights by how many are ready, to 6),
  one critical-chance rule.
- No new RAM outside the specials block (`EXTENDED_SPECIALS.md` §3.5); the block gains two parts.
- Save: 0 bytes but the merchant index, which rides in the record in S3's layout and needs 1 byte a character in the
  compact layout (section 4.2).
- Trainers add a weapon type (and its three class specials) in a character's empty slot; the specials stay rebuilt.

---

## 1. The engine today

### 1.1 Where a unit's specials are

| Store | What | Written by | Read by |
|---|---|---|---|
| Record +0x38-+0x43 | a character's 4 weapon-type slots x 3 specials; a monster's 4 at +0x38-+0x3B | `x033_weapon_skill` (0x06078E0C) and X031's twin, when a skill level rises: slot j's special i = class row +0x4E + 3j + i; `x012_monster_init` for monsters | `x013_specials`, `x013_special_side` |
| Record +0xAE | the weapon's special | `x002_recompute` (0x0602AB00): item modifier kind 18 (a byte) or 22 (a row of the block's weapon table) | the same two |
| Record +0x7F | free in the game; the Extension uses bits 0-1 (a character's weapon special past 255) and all 8 (a monster's four, 2 bits each) | `SPEC_SET_WEAPON` (keeps bits 2-7), `x012_monster_init` | X003's `x003_spec_full` |
| Record +0x5A-+0x61 | weapon types (4), accessory types (4) | set-class, from class row +0x73-+0x7A (the record's +0x4E-+0x61 = the row's +0x67-+0x7A) | `x002_can_equip` (0x0602BC84, export 42: the 8 types), `x002_weapon_slot` (0x0602B79C, export 64: the 4 weapon types) |
| Record +0x62-+0x71 | weapon skills, 4 x {type, level, u16 points} | `x002_skill_entry` (0x0602C008, export 53): the worn weapon's type takes the first free entry ("first come") | the skill level-ups, `x013_specials` (`x002_weapon_skill(unit)[1]`, the level) |
| Class rows, 123 B | one per (character, class): weapon types, 12 specials (+78-+89), 12 spell learns | the disc | set-class, the weapon-skill writers |

The class rows are X033 0x06079030 and X031 0x0604D7F4. `SAVE_FORMAT.md` §9 (11 Nov 2026) checked the four discs:
inside every character, all classes carry the same four weapon types in the same slots with the same twelve specials.

### 1.2 The list: `x013_specials` (0x060839D4, X013 export 10)

For a character (unit 0-59): base = 3 x `x002_weapon_slot` (which of +0x5A-+0x5D the worn weapon's type is; 0 when
none); n = that type's skill level (0-3); the candidates are record +0x38 + base + k for k < n, then +0xAE. For a
monster: +0x38-+0x3B, then +0xAE (0 for monsters). A candidate counts when its table A row (X013 0x06086D18, 4 bytes a
special, byte 0 its kinds) has a bit of the caller's mask (1 critical, 2 counter). **At most 4 today**; the buffer is
`s32 t[14]`. With `OPT_EXTENDED_SPECIALS` the id and the row come from X003's helpers `x003_spec_full` (0x06038600)
and `x003_spec_row` (0x06038690); the function is 204 of its 216-byte slot in the packed build.

Callers: `x013_pick_special` (modes 1 and 2); the critical roll's count (x013.c 1757, mode 1); the counter (1944, the
target, mode 2); X017's class page `x017_page_class` (0x0608BDA0) through export 10, into `s32 sp[4]`.

### 1.3 The picker: `x013_pick_special` (0x06082710)

After `x013_drop_specials` (0x06082624: against a target whose +0x9A high nibble is 15, the specials in list
0x060871C8 are taken out), roll = `random(100)` and the later candidates are likelier:

| Ready | t[0] | t[1] | t[2] | t[3] |
|---|---|---|---|---|
| 1 | 100 | | | |
| 2 | 40 | 60 | | |
| 3 | 30 | 30 | 40 | |
| 4 | 20 | 20 | 25 | 35 |

With none, **or more than 4**, the default: 1 (Critical Hit; 15 when berserk, record +0xA8) for a critical, 2 for a
counter. The result goes to 0x06087EB4 (critical) or 0x06087EB6 (counter); 0x06087F40 is the debug override. So a 5th
or 6th candidate in today's code would hide every special.

### 1.4 The chance: `x013_crit_roll` (0x06082CE4), `x013_counter_roll` (0x06082DDC)

Table 0x060871DC (criticals) / 0x060871E4 (counters), indexed by the number of ready specials of that kind, capped at 4:
**3, 20, 30, 40, 50 %**. Then + record +0xAA (items' critical bonus) and the equipment and support terms, capped at
100. A critical makes the hit sure and blocks the counter (`MOD_IDEAS_2026-11-17.md` §2).

### 1.5 Showing it: animation, damage, effect, name

- **Animation:** `x013_special_side` (0x06083AAC) gives the combat animation code of the special shown: a special in
  the 12 slots or +0xAE gets its slot's code; any other the normal attack's (48 / 96). Special1 (0x80) and Special2
  (0x90) are in all 384 of S3's character sub-models (`ENGINE_NOTES.md`, combat models).
- **Damage:** `x013_special_damage` (0x060829F0): table A's byte 1 = 100 is a fixed power less the target's resistance;
  else a value between bytes 1-3 by two rolls of 0-7; added flat to the hit.
- **Effect:** table E (X013 0x06087B0C, 216 x {u16 key, u16 descriptor}) below 256; past 255 the block row's
  descriptor (`x003_spec_fx`, 0x060386D0). Projectile effects (Sonic Wave, Dimension, ...) wait for animation events
  4/5 and stall the combat scene when the animation lacks them (`SPECIALS.md` §2, §6).
- **Name:** message 0x71B + id below 256; past 255 the block's names through the marks 0x6800 + id.

### 1.6 The specials block (`OPT_EXTENDED_SPECIALS`, built)

0x060FC740-0x060FD53F (0xE00 bytes), file `_SPBK.BIN`, loaded by `x002_main` at boot (`EXTENDED_SPECIALS.md` §3.5):

| Offset | Part |
|---|---|
| +0 | 'SPBK', u16 version (1), u16 W |
| +8-+17 | u16 offsets / counts: names +8, attack animations +10 / +12, weapon specials +14 / +16 |
| +18-+23 | **free** (3 u16) |
| +24 | 8 zero bytes (the empty row) |
| +32 | rows, 8 B each; names, 34 B each; weapon specials, 2 B each |
| +0xC80 | the per-character high bits of the class specials, 3 B x 128 unit ids (384 B) |

The rows, names and weapon specials share +32-+0xC7F (3,168 B): 75 named specials past 255 (`SPEC_ROWS_MAX_NAMED`),
or 396 without names.

---

## 2. The six slots

### 2.1 The list

With `OPT_PERSONAL_SPECIALS` or `OPT_MERCHANT_SPECIALS` on, `x013_specials` jumps to an X003 helper
(`x003_spec_list`, as `x013_in_list` jumps to `x003_spec_in_list` today): the same loop for slots 1-4, then:
- **slot 5, the personal special**, for a character whose rule (section 2.5) holds, and only when the mask asks for
  criticals (it never fires as a counter);
- **slot 6, the merchant special**, for a character whose record +0x7F bits 2-7 hold an index k (1-63): the
  catalogue's row k (section 4.1), when its kinds match the mask.

The list holds at most 6; `t[14]` has room. X017's class page takes a 6-entry buffer and two more lines (section 8).
The personal and the merchant specials apply with any weapon (18 Nov), so they don't depend on `x002_weapon_slot`.
Monsters get neither.

### 2.2 The picker: weights by how many are ready

The user's weights for 5 and 6 ready (18 Nov), with today's for 1-4:

| Ready | t[0] | t[1] | t[2] | t[3] | t[4] | t[5] |
|---|---|---|---|---|---|---|
| 5 (4 + one extra) | 15 | 20 | 25 | 25 | 15 | |
| 6 (4 + both) | 10 | 15 | 20 | 25 | 15 | 15 |

As code: one table of thresholds (21 bytes) and a loop in place of the chain of `if`s, with the roll read from the
last candidate down as today, so that with 1-4 ready the same roll picks the same special (a lockstep check, section
9). **Fewer than four from slots 1-4 with an extra one ready:** the user's table (23 Nov 2026, question S-1: "Let's go
with 1: 85/15 or 70/15/15 2: 35/50/15 or 25/45/15/15 3: 20/30/35/15 or 15/25/30/15/15 Does that fill out the
chances? Commit if so."). Every row sums to 100; each extra special keeps its 15 %:

| Slots 1-4 ready | + one extra | + both extras |
|---|---|---|
| 0 | 100 | 50 / 50 (not in the answer: the two extras alike) |
| 1 | 85 / 15 | 70 / 15 / 15 |
| 2 | 35 / 50 / 15 | 25 / 45 / 15 / 15 |
| 3 | 20 / 30 / 35 / 15 | 15 / 25 / 30 / 15 / 15 |
| 4 | the user's row above | the user's row above |

### 2.3 The critical chance

- **Personal:** +10, added in `x013_crit_roll` after the table, while the personal special is ready; it is not counted
  in the table's n (18 Nov, answer 1); capped at 50 % (23 Nov, below).
- **Merchant:** the same as the personal (23 Nov 2026, question S-2: "The personal special adds 10% up to a maximum of
  50%, same wth counter. The merchant special is the same."). So: +10 each while ready (both: +20), not counted in n,
  and the result capped at 50 % (the table's top value) where either is ready.
- **The counter chance** follows the same rule: the personal and the merchant special each add +10 to it, capped at
  50 %.

### 2.4 Animation, damage, effect

- **Animation:** the entry's own (`personal_anim`, the catalogue's `anim`); blank is Special2, 0x90 (18 Nov). The
  helper behind `x013_special_side` returns it for slots 5 and 6.
- **Damage, "the weapon's flat attack":** a new special with `weapon_damage` = 1 deals the weapon item's row +6 (s8,
  the value `x002_recompute` adds to attack), without the weapon-skill bonus. Marked in its row's byte 1 (101 or
  above: no special in the merged tables uses more than 30 there but the fixed mode's 100); about 30 bytes in
  `x013_special_damage` *(estimate)*.
- **Effect (22 Nov, answer 10):** a new special has its own effect column: the block row's u16 descriptor (built, phase
  4), a descriptor of `special_effects.csv`; blank takes its `based_on` special's. The builder warns when an effect type
  that waits for animation events 4/5 is paired with an animation that lacks them *(unproven: which events Special1 and
  Special2 carry in each model; until read, each pair is tested)*.
- **Name:** past 255 from the block (16 characters at most, refused, never cut); below 256 the game's.

### 2.5 The personal special's condition (22 Nov, answer 7: stated per special)

A rule per character, stored as one 8-byte row (section 4.1): a **stat** (level, or a base stat: max HP +0x10, max
MP +0x12, attack +0x14, defence +0x15, agility +0x16, move +0x17, luck +0x18; base, not current: equipment and statuses
change +0x85 on), a **value**, and a **tier rule** read with `x002_class_tier` (0x0602B044, export 37: 2 above class
71, 1 above 31, else 0):
- *any tier*: ready when stat >= value (for the level: "level N in any tier", since promotion resets the level to 1);
- *from tier T*: ready in a tier above T, or in tier T with stat >= value ("promoted, or level N" is T = 0).

Question S-5 asks whether other kinds are wanted.

---

## 3. The specials a character has: rebuilt, not saved

`SAVE_FORMAT.md` §8 question 6, answered by the check of 11 Nov 2026 (§9): slots 1-3 follow from the class row and the
skill levels, in all 13,516 records of the user's saves; nothing to save. The rule it rests on, which the builder and
the editors enforce for every character: **the same weapon types in the same slots with the same specials in every
class of a character**. Editing a character's specials in the data changes existing saves at the next load (wanted).

| Slot | On load (S3's layout: the record verbatim) | On load (the compact layout) |
|---|---|---|
| 1-3 | as saved (equal to the rebuild) | rebuilt from the class row and the skill levels |
| 4 | recomputed (`x002_recompute`) | recomputed |
| 5 | nothing stored: evaluated at each list | the same |
| 6 | +0x7F as saved | from the specials save block (4.2) |
| a trainer's type | +0x5A + slot as saved | from the skill entries (6.3) |

---

## 4. Storage

### 4.1 RAM: two new parts of the specials block (version 2)

| Part | Header | Row | Size |
|---|---|---|---|
| Personal rules | +18 offset, +20 count (u8) | {u8 character, u8 stat, u8 tier rule (bits 0-1 T, bit 7 "from tier T"), u8 animation, u16 value, u16 special}, sorted by character; only characters that have one | 8 B a character with one |
| Merchant catalogue | +22 offset, +21 count (u8) | {u16 special, u8 animation, u8 0}; row k-1 is index k | 4 B an entry, at most 63 (252 B) |

The catalogue's classes and prices are not resident: the merchant's shop reads them (`SHOPS_DESIGN.md` §3.4). Battle
needs only index to special and animation.

Both parts take room from the named specials (+32-+0xC7F). What the basic step then holds *(estimate: the 3,168 B
less the parts and the Definitive's one weapon-special row, over 42 B a named row)*:

| Mods on | Named specials past 255 (no cartridge) |
|---|---|
| neither | 75 |
| merchant (63 entries) | 69 |
| personal (60 characters) | 63 |
| both (60 characters, 63 entries) | 57 |
| both (126 characters, 63 entries) | 45 |

The builder shows the cap that applies ("Specials past 255: W of N", the rule "show limits up front"). Question S-6
asks whether that is acceptable.

**Record +0x7F** (characters): bits 0-1 the weapon special's high bits (built), **bits 2-7 the merchant index** (0
none). No code reads or writes +0x7F but the Extension's (`EXTENDED_SPECIALS.md` §3.1: the binary scan's 21 accesses
are 32-bit reads of +0x7C masked with 0xFF00FF00); `SPEC_SET_WEAPON` already keeps bits 2-7. A character fighting as
an enemy keeps its own record; monsters never get a merchant special.

### 4.2 The save (only with a mod that needs it)

| Mod | S3's layout (176-byte records saved verbatim) | The compact layout (93-byte records) |
|---|---|---|
| Extended specials | 0 (`EXTENDED_SPECIALS.md` §3.7) | 0 |
| Personal specials | 0 | 0 |
| Specials merchant | 0: +0x7F is in the record | **1 byte a character slot** (bits 2-7 the index): 60-126 B, a block of its own |
| Weapon trainers | 0: +0x5A + slot is in the record; the skill entry too | 0: the skill entries are kept (6.3) |

- The block exists only when the merchant mod is on, and the save's content mark says so (the save design,
  `SAVE_FORMAT.md`, being written: one design for every build's layouts, 22 Nov).
- **The index stays meaningful across builds:** it is the catalogue's own `index` (the template's column), not a row
  number the builder picks. A save whose index is past the build's catalogue, or names an entry it lacks, loads as
  none.
- A save without the block (made with the mod off), or an original save (+0x7F is 0 on every disc), loads as none.
- A battle save keeps the monsters' records verbatim, +0x7F with them (as today).

---

## 5. Ids and names

- **Ids:** u16 wherever they travel; 0x000-0x3FF (1,024, decided 16 Nov), with 0x3DD-0x3E5 reserved (X045's voice
  codes). Every new special is past 255: the one-byte ids are full on S3 and the PD, and the 11 unused ones (0x05-0x07,
  0x0C-0x0F, 0x12, 0x13, 0xB1, 0xB7) are not reused (some have hard-coded meanings, and X014's close view treats ids
  up to 19 as plain attacks). The templates take new ids from 0x102; the builder gives the final ids densely from
  0x100 (block row = id - 0x100).
- **Names:** 16 characters, u16 codes (34 B a name), read from the player's discs or the translation
  (`EXTENDED_SPECIALS.md` §3.6).
- **The Extension's steps** (Core, automatic: the smallest step the chosen content needs, 20 and 22 Nov):

| Step | Named past 255 | Where | Cartridge |
|---|---|---|---|
| off | 0 | | no |
| basic | 75 (fewer with the parts of 4.1) | work RAM-H, the block at 0x060FC740 | no |
| about 120 | 120 named: about 5.1 KB with the characters' part *(estimate)* | the 4 MB RAM cartridge | yes |
| about 300 | about 13 KB *(estimate)* | the cartridge | yes |
| about 512 | about 22 KB *(estimate)* | the cartridge | yes |

  The cartridge steps are "sized to what packs efficiently" (20 Nov); they need the cartridge's set-up on real
  hardware (`SCENARIO_BANKS.md` 13.11, open). The Standalones are no-cartridge builds.
- **Who adds specials past 255:** S1's and S2's content in the Definitive (Flame Prison 0x100, Demon Call 0x101, and the
  two 13 Nov additions); new specials of any mod (personal, merchant, trainers' types, Vandal enemies, new weapons'
  specials). The builder counts W and picks the step.

---

## 6. Weapon and class specials, trainers, merchants

### 6.1 Class specials

Four weapon-type slots, three specials each, learned at skill levels 1-3 (record +0x38 + 3j + i). Past 255, a
character's class specials take their high bits from the block's per-character part (built, `EXTENDED_SPECIALS.md`
§3.4); a class row's special may not have a low byte of 0.

### 6.2 Weapon specials

An item names its special by modifier kind 18 (a byte) or 22 (past 255, a row of the block's weapon table); the
recompute puts it in +0xAE (+0x7F bits 0-1). New weapons (`craftable_weapons.xlsx`) may carry one.

### 6.3 Trainers (22 Nov, answer 8)

**Who.** Read from the merged class rows (`Work/data/merged/character_classes.csv`): the three heroes, Synbios (0x00),
Julian (0x07) and Medion (0x14), have four weapon types; the other 57 have three (40), two (8: Ratchet, Hagane,
Murasame, Hazuki, Robby, Jubei, Primula, Turk) or one (9: Penn, Gracia, Penko, Pappets, Rollie, Thousand, Pendolf,
Unoma, Jane). So the heroes have no empty slot and get no new type; everyone else gets one, in their first empty
slot. Their class rows: 134 (two or three tiers each).

**Data.** One entry a character: the new type, its three specials, the price, and per class row the combat model that
holds the type's animations. The builder writes the type and the three specials into **every class row of the
character, in the same slot**: the rebuild rule of section 3 holds. (The `weapon_trainers.xlsx` template, made for
swaps on 18 Nov, has a slot and specials per class row; with the 22 Nov answer the slot is the empty one and the
specials are one set a character. The template's update follows `DECISIONS.md`.)

**Engine** (`OPT_WEAPON_TRAINERS`). Until a character is trained, its trainer type is masked out of record +0x5A +
slot (so `x002_can_equip` refuses that type's weapons, -2): at set-class (`x033_set_class` and X031's twin), at a new
game (X033) and in the compact layout's load (X002). **Trained** = one of the four skill entries (+0x62) holds the
type: the trainer writes {type, level, 0 points} into the first free entry and the type into +0x5A + slot. This needs
no save byte in either layout. It relies on no record holding a skill entry for a type its class rows lack, which is
true by construction in play (the entry is taken only for a worn weapon, and the type can't be worn until trained)
*(unproven for imported S1/S2 records: to scan the user's saves; if any does, the fallback is one bit a character in
the specials save block)*. The level it starts at is question S-4.

**Limits.** Weapon type ids 10-99 without an engine change (90); 4 types a character; a new type id needs its hit
spark and sound class in X014's fixed list (`EXTENSION_LIMITS.md`, "Weapon types"); combat models at most 512 polygons
(`ART_STYLE.md`). The animations are art, built per class row's model.

### 6.4 The merchant special

- **Catalogue:** indexes 1-63 (0 none); about 10-20 a merchant, at most 20 (the template's check). An entry: the
  special, the classes that may learn it, the price, the animation.
- **Buying:** the member list filtered by class; a member who has one is asked to replace it; **no refund** (22 Nov,
  answer 1: rolled into the cost). The shop side is `SHOPS_DESIGN.md` §3.4. After a promotion to a class not on the
  entry's list: kept and usable, the list checked only when buying (23 Nov 2026, S-3: "1a").
- **Icons (22 Nov, answer 9):** still, scaled-down map sprites of an enemy that uses the special. The builder finds the
  monster types whose specials 1-4 hold it (`monster_types.csv`) and renders the first one's sprite (its
  `sprite_index` set) into the merchant's icon set; an `icon_monster` column picks another; a special no enemy uses
  needs that column (the builder says so) *(unproven: the shop icons' size and format, `ITEM_CG.DAT` and X021's icon
  list)*.

### 6.5 The personal special

One rule a character (section 2.5) in the specials block; +10 critical chance while ready; never a counter; any
weapon; animation Special2 unless overridden; damage the weapon's flat attack when its special says so (2.4).

---

## 7. What each mod adds, and how it is switched off

| Mod (catalog item, proposed) | Switch (`options.h`, default 0, in no preset) | Needs | Adds |
|---|---|---|---|
| Extended specials list (`extended-specials`, Core Extension, built) | `OPT_EXTENDED_SPECIALS` | | the block, ids past 255, names |
| Personal specials (`personal-specials`) | `OPT_PERSONAL_SPECIALS` | the Extension (the block) | block part "personal rules"; the list helper, the picker table, +10 in the critical roll, the class page's lines |
| Specials merchant (`specials-merchant`) | `OPT_MERCHANT_SPECIALS` | the Extension; the shop layer (`SHOPS_DESIGN.md`) | block part "catalogue"; +0x7F bits 2-7; the merchant's shop mode; the save block (compact layout) |
| Weapon trainers (`weapon-trainers`) | `OPT_WEAPON_TRAINERS` | the shop layer; the combat models | the class rows' new type and specials (data); the mask at set-class, new game and load; the trainer's shop mode |
| New specials (data) | none | the Extension's step | rows past 255 (`specials.csv`), names, effect descriptors |

**Off.** Each switch off compiles to today's code: the modules built with the change and without it byte-identical
(the checks of `EXTENDED_SPECIALS.md` §6: `header_pp_check.py` over every C file, the modules built at HEAD and with
the change, default and packed). The builder writes no block part, leaves the class rows as they are and adds nothing
to the save. With a switch on but no data (no character has a personal special, no merchant sold anything) play is
the same as off (the lockstep check of section 9).

---

## 8. Costs

Code room from `tools/builder/data/codespace.json` (packed, no switch) and `codespace_relinked.json` (room less used,
the campaign builds' switches), both re-measured 22 Nov 2026. The bytes each change takes are *(estimates)*.

| Where | What | Takes | Packed free | Relinked left |
|---|---|---|---|---|
| X013 | `x013_specials` a jump to the helper (its slot shrinks); the picker as a table and a loop; +10 in `x013_crit_roll` | about 40-80 B net | 2,744 | 386 |
| X003 | `x003_spec_list` (slots 1-6, the rule, the catalogue), the animation for 5/6 | about 250-350 B | 3,344 | 260 |
| X017 | the class page: 6 entries, two more lines | about 60-120 B *(unproven: whether the window holds 6 lines)* | 2,776 | 2,804 |
| X033, X031 | the trainer's mask at set-class (twins); X033's new game | about 40-60 B each | 680 | 620 |
| X002 | the trainer's mask in the compact load (part of the save rewrite) | about 40 B | 1,092 | 164 |
| The merchants' module | the specials merchant's and the trainer's modes | a module of its own, loaded only in those shops (`SHOPS_DESIGN.md` §2.4) | | |

- **X003's relinked room (260 B) is the constraint:** in the packed build the helpers sit in the dead tail of
  `x003_task`'s slot, as the Extension's do. A relinked build with these switches needs that measured first.
- **RAM:** 0 new bytes outside the block; the block's parts as 4.1.
- **Save:** as 4.2: at most 126 B (compact layout, merchant on), 0 otherwise.
- **Disc:** `_SPBK.BIN` stays within 0xE00 bytes (two sectors); the merchants' icon sets.
- **Art:** merchant icons (builder-made); combat animations for the new weapon types of 57 characters across their
  134 class rows; new specials' effects are existing descriptors.
- **Cartridge-only:** the Extension's steps past the basic one.

---

## 9. Build order

Each step one commit; each switch off byte-identical at every step.

1. **The block, version 2:** the two parts and their header words; `tools/data/specials_block.py` writes them; the
   builder's cap (4.1). No engine reader yet.
2. **The list and the picker** (either switch): `x003_spec_list`, the jump in `x013_specials`, the weights table.
   Gate: with no extras the lists and picks equal the original's (sh2emu on the user's states, as
   `ext_specials_class_test.py`), and lockstep battles 4, 6 and 9 (`--auto --freeze-rng`) give the same frames.
3. **Personal specials:** the rule, +10, the animation, X017's page. Planted tests (SYNTHETIC, labelled), then a
   real-play state.
4. **The weapon-damage mode and the effect column's check.**
5. **The specials merchant:** after the shop layer and the merchants' module (`SHOPS_DESIGN.md` §8): the shop mode,
   +0x7F's writer, the icons; the save block once the save design is built.
6. **Weapon trainers:** the class rows' writer and its lint; the mask in X033, X031, X002; the trainer's shop mode; the
   models as the art arrives.
7. **The cartridge steps**, with the cartridge work of `SCENARIO_BANKS.md` 13.11.

---

## 10. Questions for the user

As rows S-1 to S-6 in `Work/incoming/open_questions_2026-11-14/new_rows_designs.md`:

- **S-1** The pick weights when fewer than four of slots 1-4 are ready beside an extra special (2.2). *Answered 23 Nov 2026 (the table in 2.2).*
- **S-2** The merchant special and the critical chance (2.3). *Answered 23 Nov 2026: +10 each, cap 50 %, the counter the same.*
- **S-3** A merchant special after a promotion to a class not on its list (6.4). *Answered 23 Nov 2026: kept and usable.*
- **S-4** The skill level a trainer's new type starts at (6.3). *Parked 23 Nov 2026 (mod questions wait for the user's notes: `Work/incoming/open_questions_2026-11-14/parked_mod_questions.xlsx`).*
- **S-5** The kinds of personal-special condition the format holds (2.5). *Parked 23 Nov 2026.*
- **S-6** Fewer named specials past 255 in the basic step when the personal and merchant parts share the block (4.1). *Parked 23 Nov 2026.*
