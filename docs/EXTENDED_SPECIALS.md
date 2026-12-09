# Extended specials: the plan for the Extension "Extended specials list"

**Where we are / next (16 Nov 2026, night):** phase 0 (the site map, the storage proof, the sizing), **phase 1** (the
header `registry_specials.h` and its accessors behind `OPT_EXTENDED_SPECIALS`; the catalog item `extended-specials`),
**phase 2** (the two readers, X013), **phase 6** (characters' class specials past 255: the user's answer to question
3, "Build now as part of the Specials Extension") and **phase 5** (the names: 3.6) are **done**, with the part of phase 4
they need: **the specials block** (its layout, its loader at boot, its place measured in the field and in battle, its
writer `tools/data/specials_block.py`, now with the names read from the player's discs or the translation at build time)
and **table A** (kinds and powers past 255) behind accessors. A character given a special past 255 in a class row learns
it, lists it, uses it in battle, keeps it through a save and load, and its name shows on the class page and in the
battle's banner (planted tests, 6 below). **Phase 3** (the writers) is **done** too: a monster's four specials past 255
come from the bank row's new column (+0x7F; S2's Tybalt packs), and an item names a weapon special past 255 by modifier
kind 22 (a row of the block's weapon table), which `x002_recompute` reads; HQ_BESTIARY's ITEM page names a monster's
specials by `SPEC_NAME_MSG` (its rows are the disc's X019 rows, whose byte is the whole id: 1.2). **Phase 4's status lists
and table E** are done as well: a special past 255 is on the lists its block row's status flags name and has its row's
effect descriptor; in a battle where monsters were given Tybalt's specials (planted, SYNTHETIC) their criticals pick Flame
Prison, its banner and an effect show and the battle goes on. **Cartridge steps built (22 Nov 2026, 3.8):** 124 / 319 / 514 named specials on the 4 MB cartridge, as steps of the Extension in the builder.
**Attack animations past 255:** built 2 Dec 2026 (question 4 answered B, section 8: Demon Call's row from S1's own table, Flame Prison keeps the default as in S2). **Open:** phase 7 (the builder writes `_SPBK.BIN`; the disc builder appends it and builds with
`-DSPEC_BLOCK_FILE=<its id>`: `tools/decomp/banks_build.py`'s part is open).

**The user's direction (16 Nov 2026):** "We'll need extended specials regardless so start working on it, 512 should be
fine but higher is good." The process is `EXTENSIONS.md` Part 1; the worked example is `WIDE_MONSTER_IDS.md`.

**Why.** The unified specials table (`Work/data/merged/specials.csv`) has 258 rows, 0x00-0x101: S3 and the PD each
already fill the 256 one-byte ids, and two unified specials are past 255: **0x100 Flame Prison** (S2's 0xC4) and
**0x101 Demon Call** (S1's 0x26). UNIFICATION.md (13 Nov) adds two more that have no id yet (Death Drive's S1/S2
version, Frost Blade's S2 version). A monster record, a class row and an item modifier hold a special in one byte.

**Marking.** Anything not read in the code or measured is marked *(unproven)*. Line numbers are those of 16 Nov 2026;
function names and addresses are stable. The full site list is `docs/extended_specials_sites.csv` (columns in 1.4).

**Scope and method.** `decomp/s3/*.c` (engine modules, 1ST), `decomp/s3/effect/*.c` (EFFECT.BIN), the scene C of all
four discs, plus the original images of every function (linked to C or not). The scanner is
**`tools/decomp/special_id_sites.py`** (committed): `csv` regenerates the site list from the C plus the hand-kept
`docs/extended_specials_manual.csv` (overrides by file and line, and the rows with no literal: data tables, save,
text banks); `bin` scans the binary (report `docs/extended_specials_binary.txt`); `data` lists who uses the specials past
255. It reuses `monster_id_sites.py`'s C tracer and register tracker.

---

## 1. The site map

### 1.1 What stores a special id, and what carries it

**Stores (one byte each: these are what the Extension changes):**

| Store | Where | Written by | Read by |
|---|---|---|---|
| Unit record +0x38-+0x43 | a character's 4 weapon slots x 3; a monster's 4 at +0x38-+0x3B (+0x3C-+0x43 are 0 for every monster on every disc) | `x033_weapon_skill` / `x031_weapon_skill` (`r[56 + n] = w[78 + n]`, x033.c 476, x031.c 480): the only writers for characters (SAVE_FORMAT.md 9); `x012_monster_init` (the 75-byte copy from the stats row) for monsters; S2's prison scene writes item words in the +0x38-+0x43 of its backup records 149-161 (4.6) | `x013_specials` (0x060839D4, x013.c 1585: the candidates; X013 export 10, used by X017's class page), `x013_special_side` (0x06083AAC, x013.c 2259: which weapon slot holds the special shown) |
| Unit record +0xAE | the weapon's special | `x002_recompute` (0x0602AB00, x002.c 1379 / 1407: item modifier kind 18, characters only) | the same two functions |
| Class rows +78-+89 | X033 0x06079030, X031 0x0604D7F4 (123-byte rows, one per character and class) | the disc | the weapon-skill writers |
| Monster stats rows +0x28-+0x2B | X019's rows (76 B), the wide ids' bank rows (`MBNK`, the 76-byte row at +8) | the disc / `tools/data/monsters.py` | `x012_monster_init` |
| Item rows +14-+21 | modifier {kind, value}: kind 18 = the weapon's special, value s8 | the disc | `x002_recompute` |

**Tables keyed by the id** (section 2): X013's power rows (table A), the 16 zero-ended status lists, the effect
descriptors (table E); X014's attack animations; X045's action voices; the names (message 0x71B + id).

**Carriers (already 16 or 32 bits: nothing to change):** X013's current specials 0x06087EB4 (the critical's) and
0x06087EB6 (the counter's), s16, and the debug ones 0x06087F44 / 0x06087F46; the candidate lists (`s32 t[14]`); X014's
0x0609D142 (side 0) and 0x0609D0BA (side 1), s16, written by X013 through X014's pointer words 0x060885AC / 0x060885B8
(`X014_VAR(121)` / `(122)` in X046); the model's +0x196 (s16, the special a side shows); the combat script's words
(command 27's third word); X003's message arguments (u32: `x003_arg_set(v, 7)` from X014 1711, 1754, 2106, 2650, 4538);
X031's / X033's skill result `SKILL_UP` (s16 [2], the special learnt); X045 export 0's argument.

**Constants compared with the full id** (a wide id never equals them, so they need nothing): X013 1, 2 (defaults),
9 (poison 1), 13 and 17 (`x013_death_damage`: the whole HP, all but 1), 15 (berserk), `sp > 2`, `sid != 2`; X014 1, 2,
0xC2, 0xD7, 0xE0, 0xDF (model 0x2086), `> 19` (the close view, `x014_close_view`).

### 1.2 Counts

`docs/extended_specials_sites.csv`, 256 rows: 13 record, 6 class row, 10 table, 17 list, 9 name, 66 variable, 6 model
field, 91 call, 12 data, 26 other. By what the Extension does:

| Action | Rows | Where |
|---|---|---|
| accessor (phase 2) | 4 | `x013_specials`, `x013_special_side` (two functions) |
| writer (phase 3) | 6 + 7 data | `x002_recompute`, `x033_weapon_skill`, `x031_weapon_skill`; `x012_monster_init` through the stats rows / bank (data rows) |
| table by the id (phase 4) | 29 | X013 table A (4 sites), the lists (17), table E (1), X014 0x0609ACC4 and X044's copy, X045 0x060A0660, `x013_defence_pierce`, the merged tables |
| names (phase 5) | 10 | X003 `x003_expand` code 24, X014 (5 arguments of type 7: the full id already), X017 `x017_page_class`, X046 `x046_show_c4`, the text banks (done 16 Nov 2026); `bestiary.c` (HQ_BESTIARY: a monster's specials; `SPEC_NAME_MSG` with the switch on, 16 Nov 2026: the Bestiary reads each disc's X019 rows, in that scenario's own numbering, so the byte is the whole id; the bank's high bits pair with the master table's low byte, which those rows do not share) |
| none (16/32 bits, full-width compares, not keyed by the id, not a special) | 203 | |
| backup records' stash (4.6, no risk) | 5 | S2 `x1btl221.c` |

**The engine reads a record's specials in two functions only**, and writes them in four. Every other place holds the id
in 16 or 32 bits already. The scene C of the four discs names a record's specials bytes in one file, for a purpose of its own (S2 `x1btl221`, 4.6).

### 1.3 Who uses the specials past 255 (`special_id_sites.py data`)

- **0x100 Flame Prison** (S2 0xC4): S2's **Tybalt** (S2 monster 0xA9, master type 0x15E), special1 and special2.
  Nothing else on any disc.
- **0x101 Demon Call** (S1 0x26): **S1's Dark Rapier** only (S1 item 0x7D, unified item 0x12D, modifier 4 = kind 18,
  the weapon's special). **No S1 character, class or monster has Demon Call.** So it reaches a unit only through record
  +0xAE while the Dark Rapier is equipped.
- **The two 13 Nov additions** (UNIFICATION.md 1): Death Drive's S1/S2 version (S1 0xAE: S1's Spiriel monster, 3
  records; S2 0xAE: an S2 monster "?", 3 records; S3/PD's Spiriel the character keeps S3's 0xAE) and Frost Blade's S2
  version (no S2 monster, class row or item names S2's 0xE5 in the tables read). Both monster-only (or unused) today.
- **Ids with no user** in the unified tables (no monster, class row or item): 11: 0x05-0x07, 0x0C-0x0F, **0x12 and 0x13
  ("Not Set" on all four discs)**, 0xB1 Road Rush, 0xB7 Dragon Breath. 246 distinct ids are used.

### 1.4 The CSV

`docs/extended_specials_sites.csv`: `disc, area, file, line, function, address, field_or_table, kind (read, write,
compare, definition, pass to a call), width (u8, s16, ...), verdict (record, class row, table, list, variable, model
field, call, name, data, other), trace (how the base variable was traced to a getter), action (what the Extension does
there, with the phase), note_or_text, status` (filled as phases convert sites). Regenerate with
`python -I tools/decomp/special_id_sites.py csv`; edit `docs/extended_specials_manual.csv`, never the output.

### 1.5 What the scan cannot see, and what the binary scan closed

The C scan reads offsets and addresses; the binary scan (`special_id_sites.py bin`) reads every function of the
original images: the engine modules and 1ST (3,657 functions, the finder seeded with the C's ORIG addresses and the
setup files' FUNC lines: it missed `x013_special_fx`, a leaf reached through a literal), the 69 EFFECT.BIN blocks and the
scene files of S3, S1, S2 and the PD (36,440 functions). Results:

1. **Every function that holds a literal of a specials table, variable or function has a C row**, but for 18 engine /
   effect functions and 18 scene functions whose events were each read and are not specials: X011 0x06069B60 (a table +
   56), X012 0x06074EC0 / 0x06075218 (placement slots +58 / +60), X025 0x060785E0 (text x + 64), X026 (its own variable
   at 0x0607DC78, which is X033's `SKILL_UP` only while X033 is loaded), X031 / X033 `x0nn_class_row` (the row finder,
   in the manual rows), EFFECT.BIN 19 (its own data at 0x0604D7F4: the blocks load over X031's addresses), 33 (model
   fields +0x3A / +0x3C / +0x40), 47 (its own 0x0604C80C); the scene functions are stack frames (`add #60,r15`), actors'
   move targets (+0x3C / +0x40 words), unit-id arithmetic (`id + 61`) and a point structure (S2 X1BTL211 +56).
2. The tracker forgets a record pointer kept in r8-r14 across a branch target (where loops keep it), so the binary
   scan adds a cruder pass (a pointer formed with a specials offset in a function that calls the record getter); it is
   what found the 36 above. The C scan is the authority for record accesses; it traced 2,371 offset hits in 234 files
   to other structures.
3. **The scene functions with no C at all** (2 S3, 2 S2, 4 PD): none touches a record's specials (S2 X1DREAM 0x0605E5D0:
   actors' move targets).
4. **X045 export 1 is keyed by the SPELL**, not a special: X014 asks it with 0x0609D160 (= X013's `ACT_SPELL` through
   0x060885C4) when a spell is cast, and export 0 (`x045_action`) with the special an attack shows (0x0609D142). So
   DATA_TABLES.md's `voice_specials` (X045 0x060A1068) are spell voices; the specials' voices are `voice_actions`
   (0x060A0660: `row[1] & 0xFFF` against the special, codes 0x3DD-0x3E5 beside it).
5. `x013_defence_pierce` (0x0608288C): the C names its argument `unit`; it is the special (x013.c 1754 passes the id).
6. **Table E's key 0x103** (S3 and PD): the only reader of table E is `x013_special_fx` (the binary literal scan), called
   only with the critical's special; so the row is reached only by a special 0x103, which the registry has not assigned.
   Phase 4 reads a wide id's descriptor from the block first, so the row stays unreached.

---

## 2. Every table keyed by the special id

| Table | Where (S3) | Entry, key | Readers | With an id past 255 |
|---|---|---|---|---|
| A: trigger, power | X013 0x06086D18, 256 x 4 B (1,024 B to 0x06087117) | index `id * 4` | `x013_specials` (`[sp * 4] & mask`), `x013_special_damage`, `x013_special_thaw`, `x013_snow_freeze` | reads past the table (into the lists): must read the block (3.5) |
| B: 16 status lists | X013 0x0608711C-0x060871DB (192 B) | zero-ended bytes | `x013_in_list` from `x013_special_status`, `x013_attack_script`, `x013_death_damage`, `x013_drop_specials`, `x013_defence_pierce`, `x013_snow_freeze` | a byte compare never matches a wide id (compared as s32 with u8): a wide special has no status; the block's flag word (3.5). **Built (phase 4):** `x013_in_list` (the lists' only reader, all 17 sites) jumps to X003's `x003_spec_in_list`: the same loop below 256, the block row's flags past 255 |
| C: special_chance | X013 0x060871DC / 0x060871E4 | by the number of candidates | `x013_crit_roll`, `x013_counter_roll` | not keyed by the id |
| E: effect descriptors | X013 0x06087B0C, 216 x {u16 key, u16 descriptor} (864 B, to the file's end) | linear search of the full u16 (count 0xD8 in code) | `x013_special_fx` | the search works but the table is full and fixed in size: the block's descriptor column. **Built (phase 4):** an id past 255 reads its block row (X003's `x003_spec_fx`), so key 0x103 stays unreached |
| F: effect slots | X014 0x0609B164, 37 x s16 | by the effect type (`desc & 0xFF`) | `x014_effect_slot` | not keyed by the id |
| Attack animations | X014 0x0609ACC4, 122 x {s16 unit, u8 special, u8 anim} (X044's copy 0x0607E5C8) | `e[2] == k`: a byte | `x014_attack_anim` from `x014_anim_pick` (a weapon special, animation 0xF0) | never matches: the default animation (0x60, else 0x30). The block's rows (3.5), **built 2 Dec 2026 (section 8, question 4 B)**: `spec_anim` inline in `x014_attack_anim` (8 Dec 2026: no X003 helper). Its rows name characters (9-58) or any unit (-1), never a monster; X044's copy has no caller |
| Action voices | X045 0x060A0660, 321 x {s16 voice id, s16 action, clip} | `row[1] & 0xFFF`; codes 0x3DD-0x3E5; `action - 225 <= 24` for code 0x3DD | `x045_action` (X014 1127) | **works below 0x3DD**: an id from 989 to 997 collides with a code (section 5) |
| Names | every X5 text bank, message 0x71B + id (0x71B-0x81A, then 0x81B the weapon types) | message id | X003 code 24 (argument type 7), X017 class page, X046 viewer | **aliases**: 0x71B + 0x101 = 0x81C, a weapon type's name. A mark (3.6, built) |
| Merged tables | `specials.csv`, `special_effects.csv`, `monster_types.csv`, `character_classes.csv`, `items.csv` (kind 18), `voice_actions.csv` | u16 ids already | the writers | none: the Reference tables hold u16 ids |

---

## 3. Storage design

### 3.1 The record: +0x7F is free (proven)

The record is 0xB0 bytes and every consumer assumes the stride (WIDE_MONSTER_IDS.md 3), so it cannot grow. +0x72/+0x73
now hold the wide monster id (monsters; `MON_ID` reads them for any record, so they are not reused for characters).
**+0x7F: no byte read or write in any code.** The C scan traced no access to +0x7F (or 127) through a record. The binary
scan found 21 accesses that cover it, all **32-bit reads of +0x7C masked with 0xFF00FF00** (x and y; the height +0x7D
and +0x7F dropped): X007 `x007_player_turn` (x007.c 3367, 3373), S3 X1BTL306/308/316/317/319/320, S2 X1BTL222/224 and
S2's library (`lib_scnpipe_s2.c` 5975). Whole-record operations keep it: the zero fill in `x012_monster_init`, the
record backups and loads, the save's verbatim copies. +0xAD is not free (two writers zero it). SAVE_FORMAT.md 2 lists
+0x7F as "zero" (never set). **So +0x7F holds the high bits.**

### 3.2 Monsters: 2 bits per special in +0x7F

- `special k = r[0x38 + k] | ((r[0x7F] >> 2k) & 3) << 8` for k = 0-3: ids 0-1023. A monster has no learning, so a low
  byte of 0 with high bits set is unambiguous (0x100 is Tybalt's).
- **Writer (built 16 Nov 2026, phase 3):** `x012_monster_init` sets +0x7F after the 75-byte copy, from a new **bank
  column**: MBNK row +104 `u8 spec_hi` (the +0x7F value), +105-+107 0, **row size 108** (the format appends columns and
  raises the row size, as phases 5 and 6 of the wide ids did; read when the bank's row size is past 104, so a bank written
  before has +0x7F 0). The first plan's 106 would misalign the look columns' s32 scale (+96, read as a word) in every odd
  row: an address error on the SH-2, so the row stays a multiple of 4. `tools/data/monsters.py` (`split_specials`,
  `bank_rows`) writes the low bytes into the stats row and the high bits into the column (ids past 1023, or past 255 in
  specials 5-12, refused): **S2's Tybalt packs** (the wide ids' phase 4 gap 4). A slot (8 KB) holds 73 rows of 112 B (with
  the index); a battle needs at most 60.
- **Without the bank** (X019's own rows: S3's 212 monsters, all below 256) +0x7F stays 0.
- **Saves:** the battle save keeps the monster records verbatim, +0x7F with them (0 bytes). A battle resumed from a save
  does not redeploy, so the record must carry the whole id: it does.

### 3.3 A character's weapon special: +0xAE and +0x7F bits 0-1

- `weapon special = r[0xAE] | (r[0x7F] & 3) << 8` (characters only; a monster's +0xAE is 0: the recompute sets it for
  ids 0-59 only).
- **Items:** a byte value cannot name a special past 255, and the Dark Rapier uses all four modifiers. A new modifier
  **kind 22, "weapon special past 255": value = a row of a small u16 table** in the block (as kind 17's value is a row
  of the weapon spells), read by `x002_recompute` with the switch on (switch off: kind 22 is unknown and ignored, as
  kinds the original does not handle are). The Dark Rapier's modifier 4 becomes {22, row of 0x101}.
- **Built (16 Nov 2026, phase 3):** the block's weapon table (3.5: +14 its offset, +16 its rows; `specials_block.py`
  `weapon_specials`: every kind-18 value past 255 of the merged items, sorted, so the Definitive's is [0x101];
  `item_modifier` turns {18, 0x101} into {22, 0} for the items writer, phase 7). `x002_recompute` keeps the weapon special
  in a full-width local while it reads the items (kind 18: its byte, read signed as the original but stored unsigned; kind
  22: `spec_weapon_row` of its value, 0 for a row the table does not have; characters 0-59 only, the last item's
  modifier winning, as the original) and stores it after them with `SPEC_SET_WEAPON` (+0xAE, and a character's +0x7F bits
  0-1; a monster's +0x7F, its own specials' high bits, is kept). **Room:** in the packed X002 the tail of
  `x002_recompute`'s 1,348-byte slot holds `x002_members` (356 bytes with FIX_SLOWDOWN, its own slot 340), and no other part
  of X002 is that big, so the recompute may not grow past 992 bytes; with the switch on its eight stat clamps are one loop
  (the same limits, compares not a table: `no-tree-switch-conversion`, `no-jump-tables`), 968 bytes (980 with
  FIX_ITEM_COUNTER) against the original's 984.
- **The bank's own row (xs5, 8 Dec 2026):** the Definitive's appended items (ids 300-317) are copied from their source discs, so S1's Dark Rapier row held S1's number ({18, 0x26}, Das Ende in the unified table). `banks_build.wide_weapon_special` writes {22, 0} (the block's weapon row of 0x101) with the switch on; see ENGINEERING_LOG 8 Dec.
- **Saves:** original layout: the character record is saved verbatim (+0x7F rides along); compact layout: +0xAE is
  derived (the recompute), so +0x7F is too. 0 bytes.

### 3.4 A character's class specials (+0x38-+0x43): a per-character high-bits table (built, 16 Nov 2026)

- No unified character has a special past 255 today (1.3). Mods may: a class row names a special by a byte.
- Every class row of a character carries the same 12 specials (SAVE_FORMAT.md 9, all four discs), so the high bits are
  **per character**: 12 x 2 bits = **3 bytes a character**, data (not the save) in the specials block's per-character
  part (3.5: +0xC80, 3 bytes for each unit id 0-0x7F, 384 B; byte k / 4, bits 2 x (k % 4) for class special k).
  `special k = lo ? lo | hi(character, k) << 8 : 0` (`SPEC_CLASS`, `spec_full`).
- **Why not the record:** the record has no 3 spare bytes for a character (+0x7F's bits 0-1 are the weapon special's,
  +0x72/+0x73 are the wide monster id that `MON_ID` reads for any record, +0xAD is zeroed by two writers, +0x44-+0x4D are
  the monster fields, SAVE_FORMAT.md 2), and the compact save (SAVE_FORMAT.md 3) rebuilds +0x38-+0x43 from the class rows,
  so the high bits must be data anyway. As data they also follow the rule SAVE_FORMAT.md 9 states for specials: editing a
  character's specials in the data changes existing saves at the next load.
- **The rule this needs:** a class row's special must not have a low byte of 0 (0x100, 0x200, 0x300), so that a zero
  byte still means "not learnt" (`tools/data/specials_block.py` refuses it; Flame Prison, 0x100, is a monster's).
- **The writers** (`x033_weapon_skill`, X031's twin) store the low byte as before (the record's byte is the class row's);
  with the switch on `SKILL_UP[2]` (the special learnt: X014's "learnt" message in battle, argument type 7) is
  `SPEC_CLASS(c, n, v)`, the full id.
- **The readers** (`x013_specials`, `x013_special_side`) call X003's helper `x003_spec_full` (3.5): the full id of record
  special k (k 0-11; 12 the weapon's), a monster's from +0x7F, a character's class special from the block, a character's
  weapon special from +0x7F bits 0-1. X017's class page lists what `x013_specials` (export 10) returns.
- **Old saves:** unchanged. The save keeps the record's bytes as it always did (the original layout copies the records,
  the compact one rebuilds them from the rows); the high bits are the build's data. A save of the original game loaded in a
  build whose data gives no character a special past 255 reads 0-255, as today (the block's bits are 0).

### 3.5 The tables past 255: one resident block

Ids below 256 keep every original table. Ids from 256 read a **specials block** (format `SPBK`), static data written
by the builder and loaded once at boot:

| Part | Size |
|---|---|
| header (magic, version, count W, offsets) | 16 B |
| rows: {u8 trigger, s8 power1, s8 power2, s8 power3, u16 status flags (the 16 lists as bits), u16 effect descriptor (0xFFFF none)} | 8 B x W |
| names: 16 characters + 0 as u16 codes (the raw-stream form X003 reads for the item and monster marks; built: 3.6) | 34 B x W |
| weapon specials (kind 22 rows): u16 (built: phase 3) | 2 B a row |
| attack animations past 255: {s16 unit, u16 special, u8 anim, u8 0} | 6 B a row |
| per-character high bits (3.4) | 3 B x characters |

W is the number of specials past 255 **that the build defines**, not the cap: the Definitive has 2 (4 with the 13 Nov
additions): 160 B with names. Ids are assigned densely from 0x100, so row = id - 0x100.

**Built (16 Nov 2026, version 1; `registry_specials.h`, `tools/data/specials_block.py`):** the block is one file of
0xE00 bytes (`SPEC_BLOCK_BYTES`), at **0x060FC740-0x060FD53F** (since 17 Nov 2026, above X005's object pool:
`docs/RAM_SLACK.md`; 0x060F7600-0x060F83FF until then, which is SGL's draw-job queue's space: see "Its place" below):

| Offset | Part |
|---|---|
| +0 | u32 'SPBK', u16 version 1, u16 W |
| +8 | u16 offsets / counts of the parts phases 3-5 add (names +8, attack animations +10 / +12, weapon specials +14 / +16): 0 while a part is not there |
| +24 | 8 zero bytes: the row of an id past 255 without one (no kinds: never a candidate; no power) |
| +32 | the rows, 8 B each: {u8 kinds, s8 power x 3} (table A's 4 bytes), u16 status flags (bit i = `specials.py` LISTS[i]), u16 effect descriptor (0xFFFF none); the flags and the descriptor are written now and read from phase 4. At most 396 rows (`SPEC_ROWS_MAX`, with no names) |
| +32 + 8 W | the names (phase 5; +8 holds this offset, 0 none): W x 34 B, special 0x100 + w's at w, u16 text codes 0-ended, at most 16 characters (`SPEC_NAME_CODES` 17). With names at most 75 rows (`SPEC_ROWS_MAX_NAMED`) |
| after the names (or the rows) | the weapon specials (phase 3; +14 this offset, +16 the count, 0 none): u16 special ids, row k = item modifier kind 22's value k (`spec_weapon_row`); at most 256 (a byte value), each past 255 with a row |
| +0xC80 | the per-character high bits (3.4), 384 B to the end |

- **Loader:** `x002_main` (X002 export 0) at its start, each time it starts (X001 calls it at boot, after 1ST's stack marks,
  and for the debug new game): 1ST's part load (0x06012510) of the first 0xE00 bytes of file `SPEC_BLOCK_FILE` to
  `SPEC_BLOCK_ADDR` (0x060FC740), then 1ST's word clear (0x0601706C) over the block unless its magic and version are this one. The default
  `SPEC_BLOCK_FILE` is 0: no load, the block cleared (every special the byte); the disc builder that appends `_SPBK.BIN`
  names its id with `-DSPEC_BLOCK_FILE=N` (a part load, so a wrong id cannot write past the block).
- **On the disc (phase 7, built 16 Nov 2026):** with the switch on, both disc builders write `_SPBK.BIN` with
  `tools/data/specials_block.py` (the merged tables' specials past 255, `--names discs`) and build with its id. The
  Definitive S1 and S2 images (`tools/decomp/banks_build.py`: `banks` writes it, `image` adds it) put it at file **1200** in
  both (`SPBK_ID`: right after S1's bank files, so S1 and S2 keep one set of switch-on builds; the flag is in the run's
  flags and every stage's stamp). The S3 builder (`tools/builder/recipes.py`, `tools/decomp/decomp_image.py --add`) adds it
  after the disc's 1,184 files, at **1186** (`build_disc.added_ids`), and checks the id the image gave it. Without the switch
  nothing is added and X002 is built as before. The builder's limits show it ("Specials past 255: W of 75" with the names,
  `catalog.specials_limit`).
- **The readers are X003's two helpers** (`x003_spec_full` 0x06038600, 132 B; `x003_spec_row` 0x06038690, 64 B: HELPERs
  in the dead tail of `x003_task`'s slot, before FIRST_PERSON's, as `x003_fp_sky` is X006's), which X013 calls by address
  (`SPEC_FULL`, `SPEC_ROW`): inlined, the reads grew `x013_specials` from 192 to 396 bytes and `x013_special_side` from 392
  to 528, and X013 has no free part above 64 bytes with every switch. X003 is resident wherever X013 runs (it is
  overwritten only by X009, the movie player, when no battle or menu runs). Table A's readers (`x013_specials`' kinds,
  `x013_special_damage`, `x013_special_thaw`, `x013_snow_freeze`) take the row from `SPEC_ROW`.
- **Its place, measured (16 Nov 2026):** the user's clean S3 states (V25.1 4-9, 11-15, 17-24: battles 81 and 85; towns
  and HQ scenes 44, 56, 125-129, 164) hold zeros in 0x060F7600-0x060F83FF but for 1ST's stack marks; states `state`,
  `state1`-`state3` and every `b10` state hold SF3X's code and data there (SF3X images: test references only). A write
  watch (`tools/decomp/look_addr_watch.py --mash`, every write by either SH-2, the DMAs and the DSP) over 0x060F5000-
  0x060F9DA8 in five town and HQ states (11, 17, 19, 22, 24), 8,000 frames each of random pad input, saw no write there (a
  control run from 0x060EE000 sees the draw queue's writes, to 0x060EF8B0 in town 11); the battle watch of
  WIDE_MONSTER_IDS.md phase 5 saw none in 0x060F6700-0x060F9DA8 over 24,000 battle frames. Not watched: the cutscenes
  and movies (the deepest draw queue known, X1DESU02's 0x060F6E40, ends 1,984 B below the block). 1ST's stack mark at
  0x060F8300 lies in the per-character part (units 42-43): written once at boot, before the loader.
- **Moved, 17 Nov 2026 (`docs/RAM_SLACK.md`):** the measurement above was right about play that does not draw much, wrong
  about the space: 0x060F6000-0x060F9DA7 is the draw-job queue's (SGL's queue from 0x060EE228, unbounded; the original
  lets it grow to the matrix stack). In Definitive S2's battle 77 a port error in the victory cutscene's task (S3's say_at
  called for S2's actor getter, so the task pass re-entered itself) drew the map four times without a synch and the queue
  wrote over the whole block (`ENGINE_NOTES.md` "The draw-job queue overflows in a battle cutscene"). The block now lives
  at **0x060FC740-0x060FD53F**, after the Magic Range Display's block (0x060FC500) and before the Extended monster list's
  (0x060FD540-0x060FE207), in the area above X005's object pool that only the master stack grows towards (its deepest
  word in 1,600 states of S3's engine, 0x060FEC60, is 2.6 KB above the last block). Nothing else changed: the same file,
  the same loader, the same offsets; `registry_specials.h` checks the range at compile time. 1ST's stack marks at
  0x060FC800-0x060FD500 are written over by the load (the debug stack check, debug mode only, shows a lower first mark).
  The tests read the address from the header (`ext_specials_*_test.py`, `ext_specials_probe.py`); all pass at the new place (17 Nov 2026).
  In Definitive S2 built with it (`Work/tmp/drawq`, the image's own power-on), the block at 0x060FC740 equals the
  disc's `_SPBK.BIN` after the boot, after battle 201 (12,000 frames AI-led, write log: no write in it) and through
  battle 77's victory cutscene (no write in it; `RAM_SLACK.md`).

**Where it lives** *(superseded 17 Nov 2026: the block is at 0x060FC740, above; this paragraph is the phase-1 plan)*: it must be resident in the field and in battle (X017's class
page and the X013 functions run in both; a resumed battle does not reload anything). The candidate is the slack below
the wide ids' blocks, 0x060F7600-0x060F9000, zero in every battle state of the four discs (WIDE_MONSTER_IDS phase 5's
scan), not yet watched in the field (the highest draw queue seen in a field scene reached 0x060F6E40). It has other
tenants: the monster look and name blocks (0x060F9000-0x060F9CC8, `OPT_WIDE_MONSTER_IDS`) above it, and the Magic Range
Display's data at **0x060F8400-0x060F863B** (`magic_range.h`, 15 Nov 2026, being built). That leaves
**0x060F7600-0x060F8400 (3,584 B)**: at 42 B a special with its name, 75 specials past 255 beside the 384 B of the
characters' bits (built: `SPEC_ROWS_MAX_NAMED`; 8 B a special without names: 396). More need the names per battle (a phase 5 option) or the cartridge (Enhanced).
**A larger block (about 45 more named rows, an optional Tweak, 17 Nov 2026):** 45 x 42 B = 1,890 B more would end the
blocks at about 0x060FE96A, 760 B below the master stack's deepest word seen (0x060FEC60; the deepest path is the V-blank's
CD load job inside nested interrupt frames, about 400 B a level): too thin a margin, so it does not fit in work RAM-H's
safe area. **Work RAM-L has no stable range either** (the survey, 17 Nov 2026: no 256-byte run is zero in all 1,708
states of S3's engine; `docs/RAM_SLACK.md` "Work RAM-L"), so the Tweak is not built. The ways left (the user's choice):
- **A. The cartridge only.** The block on the 4 MB cartridge: 120 named past 255 take 5,072 B with the rows (plus the
  weapon rows and the 384 B of characters' bits), all 768 named about 33 KB; work RAM-H's 3,584 B free in those builds.
  Code: the block's address, size, cap and the characters' part's offset under the switch (`registry_specials.h`,
  `x002_main`'s part load, `specials_block.py`); the readers stay. Costs: those builds need the cartridge (the
  standalones are no-cartridge builds, so not there), the cartridge's RAM needs a register (GFS's table is at 0x22400000
  on Japanese text), real hardware wants the A-bus set up before the first load (open, `SCENARIO_BANKS.md` 13.11).
- **B. Names loaded when needed.** Every special's row resident (8 B), the names in a cache filled at each battle's start
  with those its units can show (the monsters' specials, each force member's 12 class specials, every weapon special)
  and in the field when the class page or the HQ Bestiary opens: with 120 rows about 60 name slots fit the present block.
  Costs: a loader at the battle start and in the field menus (a sector read each, a buffer while it reads: X014's combat
  area is free outside combat), an id-to-slot table in X003's name opening, a per-battle limit the battle editor shows;
  a name not loaded shows empty, so the set must be complete. Cheaper: per scenario bank (at the layer's bank switch),
  75 names a scenario.
- **C. Names in bytes** (no new RAM): 18 B a name (16 one-byte codes, the 0, a pad) instead of 34, so 32 + 120 x 26 =
  3,152 B: 120 named fit the present block beside its characters' part. Costs: X003's raw-text reader takes a byte form
  for the specials' marks (a few instructions; X003 has 2 KB free), and only text whose names are one-byte codes (the
  translation's ASCII): an original Japanese name has kanji codes past 255 (S3's Tail Bomb starts with 0x2D0), so a build
  on Japanese text keeps 75. *(unproven: not built)*

The slack now has three users:
phase 4 starts with one RAM map of it (who uses which bytes, under which switch) beside `registry_monsters.h`'s note.

### 3.6 Names: a mark range (built, 16 Nov 2026)

`SPEC_NAME_MSG(id)` = 0x71B + id below 256, **0x6800 + id** from 256 (marks 0x6900-0x6BFF for ids 256-1023). Free:
the text banks' ids are below 0xA85, the item marks are 0x6000-0x63FF and the monster names 0x6400-0x67FF
(WIDE_MONSTER_IDS.md 8.4). X003's two openings answer the range with the address of the name's codes in the block (as
`MON_NAME_IS` does); `ITEM_MARK` is a range test whenever either Extension is on.

- **The readers:** `x003_open` and `x003_open2` answer `SPEC_NAME_IS(msg)` with `spec_name_open(msg)`: the name's codes
  in the block (the raw stream, `X003_RAW_TEXT` on with the switch), or the empty text (+24) for an id with no name (no
  row, no names part, the block cleared). `x003_expand`'s code 24, `x017_page_class` and `x046_show_c4` take
  `SPEC_NAME_MSG` (with the switch on an inline function: its argument is read once). X014 needs nothing: its five type-7
  arguments (the banner of `x014_cmd_attack` from 0x0609D142 and the model's +0x196, `x014_cmd_arg7`'s script word,
  `x014_cmd_exp`'s `SKILL_UP[2]`, `x014_hit_step`) are the full id in 16 bits.
- **The text:** the block's names part (3.5), written by `tools/data/specials_block.py` at build time: `--names discs`
  (the default) reads each from the player's disc its row comes from (`specials.csv`'s S1_id / S2_id / S3_id / PD_id, the
  first given: that disc's shared bank, message specials + id, at 0x4D7 / 0x6B9 / 0x71B / 0x60C for S1 / S2 / S3 / PD;
  the fan translation's image when it is there, else the original), a CSV (`sf3sync_id, name`) from the translation
  input. Flame Prison is S2's 0x6B9 + 0xC4, Demon Call S1's 0x4D7 + 0x26. No disc text in the repo.
- **The length:** 16 characters, the longest special name on the four discs, translated or not ("Penetrate Armour", S1,
  S2, S3 and PD's 0x0E; the originals' longest are 12 Japanese and 14 English). A longer name is refused by the writer,
  never cut. The battle banner sizes its window from the name (X003 export 30).
- **Kanji:** the codes are the source disc's. On the translated discs the names are ASCII; an original Japanese name's
  kanji codes (0x100 + n) index that disc's bank font, which differs between discs (S3's and the PD's Tail Bomb start with
  0x2D0 and 0x286), so a build of untranslated text would map them as the port's charmap does *(not built: open)*.
- **Proven** (`tools/decomp/ext_specials_names_test.py`, sh2emu): the disc's X003 against the switch-on one with S3's
  battle bank (X5BTL304) and the block: `x003_msg_to(0x71B + i)` equal for all 256 ids; the battle banner's message 0x89D
  ("{code 24}" in every battle bank) equal for 0-255, and 0x100 / 0x101 print Flame Prison / Demon Call (the original:
  0x81B / 0x81C, "Undefined" / "Regular Weapon"); the marks of ids with no name, 0x6BFF and a cleared block the empty
  text; the first reader and export 18 the name. Planted on the user's states (SYNTHETIC, 6 below): Synbios's class page
  and X014's banner print Demon Call. In real play (Beetle, SYNTHETIC: every character on the field given Demon Call as
  its class specials, the switch-on X003 and X013 installed): the banner of Kate's critical shows Demon Call, the code
  buffer and X014's 0x0609D142 (0x101) read at the time; the field's status page (the ITEM page, X017) lists it for Julian
  (`Work/analysis/ext_specials_names_2026-11-16/`: screenshots and their scripts).

### 3.7 Save bytes

0 for every save type: monsters and the weapon special ride in +0x7F of records that are saved verbatim or rebuilt;
class specials come from data. A save made with the Extension and loaded in a build without it reads the low bytes
(0x101 would act as 0x01, Critical Hit): the save header's build flag (WIDE_MONSTER_IDS.md 4.7) covers both Extensions.

### 3.8 The cartridge steps (22 Nov 2026, `OPT_SPECIALS_CART` 1-3)

The user (20 Nov): "RAM only versions are fine, 75 is enough for the basic extension. 120, 300 and 512 (or closest too) would be
roughly the goal, but stray from those if it's more efficient.." (round 18: the larger lists are steps of this Extension, cartridge-only
steps say so, every step shows its cost). The basic step is the block of 3.5, unchanged (a 75 build is byte-identical to before: X002, X003,
X013, X017, X031, X033, X012 and X046 packed with the Extension on equal HEAD's). The three larger steps are **the same block with the
same layout and the same readers**, put on the 4 MB RAM cartridge instead of work RAM-H:

| Step (builder id) | `OPT_SPECIALS_CART` | File | Sectors | Named specials past 255 | Cartridge | Work RAM-H |
|---|---|---|---|---|---|---|
| basic | 0 | 3,584 B | 2 | 75 | no | 3,584 B (0x060FC740) |
| about 120 (`120`) | 1 | 6,144 B | 3 | **124** | 6,144 B | 0 |
| about 300 (`300`) | 2 | 14,336 B | 7 | **319** | 14,336 B | 0 |
| about 512 (`512`) | 3 | 22,528 B | 11 | **514** | 22,528 B | 0 |

*(8 Dec 2026: the builder ids are now the real caps, 124t / 136, 319t / 331, 514t / 526 (t = the full weapon table reserved), with the RAM steps
16, 16t, 63t and 75 beside them: 3.9. The sizes and `OPT_SPECIALS_CART` values above are unchanged.)*

*Why these sizes.* A named special is 42 B (an 8 B row and a 34 B name); the file also holds a 32 B header, the characters' bits (384 B)
and the weapon table (2 B a row, at most 256 rows, reserved in full): 928 B beside the specials. The file is read in whole sectors of
2,048 B, so each step is the sector count that holds its target and the cap is what that last sector then holds: 120 asks 5,968 B (2.9
sectors: 3 give 124), 300 asks 13,528 B (6.6: 7 give 319), 512 asks 22,432 B (10.95: 11 give 514). No step wastes more than a sector; 514
reaches past 512 and stays below the ids the voice codes reserve (0x3DD, row 733). With fewer weapon rows a block holds a few more (the
writer's own check: 136 / 331 / 526 with none). Ids stay u16 and 1,024 is still the ceiling; the names' marks reach 0x6BFF, enough for 514.
The personal-rule and merchant parts of `SPECIALS_DESIGN.md` 4.1 would take their rows out of these caps.

*Where.* The cartridge's A-bus range at **0x22410000** (cache-through, A-bus CS0): the 64 KB after GFS's directory table (`BANK_DIR_CART`
0x22400000, `banks.h`: 1,621 entries end at 0x22404BFC) and below SF3X's old 0x227F0000; `registry_specials.h` checks the block stays in
0x22410000-0x2241FFFF. Only `SPEC_BLOCK_ADDR` and `SPEC_BLOCK_BYTES` change (and with them `SPB_CHAR_HI`: the characters' bits stay the file's
last 384 B). The readers (X003's `x003_spec_full`, `x003_spec_row`, `x003_spec_fx`, `x003_spec_in_list`, the name marks, X002's weapon row
and loader, X031 / X033's `SPEC_CLASS`) are the same code with other literals and the same size (the packed builds' free room is equal to the
RAM step's: X003 2,712 B, X002 1,092, X031 and X033 620), so the relinked S1/S2 Standalone builds, which never take a cartridge step, are
untouched. The loader (`x002_main`: 1ST's part load of the whole file, then the word clear unless the magic and version match) is unchanged
in form. `option_index.py` reads `SPEC_INL` functions now, so the builder knows `SPECIALS_CART` changes X002, X003, X031 and X033.

*What it costs.* The cartridge: the file's size; work RAM-H: none (the 3,584 B stay free); the save: 0 B; the disc: one file of the same
size; no new code. Those builds need the 4 MB cartridge (the Standalones are no-cartridge builds, so they stay at the basic step), and on real
hardware the A-bus must be set up before the first load (`SCENARIO_BANKS.md` 13.11, open as for the directory table).

*The builder* (`catalog.py` `steps`, `adds_specials`): a mod says how many specials past 255 it adds (`adds_specials`); the Extension is
off until content needs it (or a campaign names it in `needs_extensions`: the basic step), then the smallest step whose `fits` (75, 124,
319, 514) holds the sum is built; more than 514 is a bad issue. The player may pick a larger step in Options. The cartridge steps carry
`cartridge: true`: the plan marks the build as needing the 4 MB cartridge and warns on a target without one. `recipes.py` writes the block
with `specials_block.py --step N`.

*Tests.* `tools/decomp/ext_specials_cart_test.py DIR_C1 DIR_C2 DIR_C3 --ram DIR_RAM` (sh2emu; SYNTHETIC: `specials_block.py --dummy W`, W dummy
specials filling each step): the loader for each step (the whole file to 0x22410000, a block kept, any other cleared, nothing written outside);
X003's names (the first, 0x14A, the first past the RAM step 0x14B, the last, the id after it: empty) and every row, effect descriptor and
status flag of the step equal the block's; on a real battle state a dummy special past the RAM step, given to Synbios, is listed, picked as the
critical's, deals what the RAM step's same row deals over 50 seeds, and the banner prints its name; on a real field state X017's class page
prints it. `emu/specials_cart_boot.py` boots an image built with the step and compares the cartridge with the file.


### 3.9 The steps as decided: 16, 63 / 75, 124 / 136, 319 / 331, 514 / 526 (8 Dec 2026, spx1)

The user, 24 Nov 2026, round 34: "Basic step of 16 sounds good, use sensible steps up to a maximum anywhere around 500"; "Can do 63 and 75?
Offer whatever increments are safe and might be useful, if there's no harm in offering extra increments and all the mods are measured for impact
so it can autocalculate". Built 8 Dec 2026 (`specials-steps`). Every cap is a **named** special past 255 in a block with no weapon row and no
animation row besides; the owner's numbers (`Work/runs/agents/2026-11-24_specials_weapon_measure.md`) come out of the layout, not typed: a 32 B
header, 384 B of characters' bits, 8 + 34 B a named special, and the weapon table of 256 rows = 512 B reserved in full ("t").

| Step id | Cap (named) | Block | Where | Weapon table | `SPECIALS_CART` | `SPECIALS_RAM` | `SPECIALS_TABLE` |
|---|---|---|---|---|---|---|---|
| `16` | 16 | 1,088 B (1 sector) | work RAM-H 0x060FC740 | sized to your items (2 B a weapon special) | 0 | 1 | 0 |
| `16t` | 16 | 1,600 B (1 sector) | work RAM-H | full: 256 rows reserved | 0 | 2 | 1 |
| `63t` | 63 | 3,584 B (2 sectors) | work RAM-H | full | 0 | 0 | 1 |
| `75` | 75 | 3,584 B | work RAM-H | sized to your items | 0 | 0 | 0 |
| `124t` / `136` | 124 / 136 | 6,144 B (3) | cartridge 0x22410000 | full / sized | 1 | 0 | 1 / 0 |
| `319t` / `331` | 319 / 331 | 14,336 B (7) | cartridge | full / sized | 2 | 0 | 1 / 0 |
| `514t` / `526` | 514 / 526 | 22,528 B (11) | cartridge | full / sized | 3 | 0 | 1 / 0 |

*What changed in the engine.* Only the block's size: `OPT_SPECIALS_RAM` 1 / 2 make `SPEC_BLOCK_BYTES` 0x440 / 0x640 (`registry_specials.h`; the
characters' bits stay its last 384 B, so `SPB_CHAR_HI` moves to 0x2C0 / 0x4C0; every reader takes the offset from the macro). The 63 / 75
block is the old 3,584 B one, so a build at 75 is byte-identical to the one before (`spx1_fit_def` with `--ident`). The bytes of work RAM-H after a
16-named block (0x060FCB80 / 0x060FCD80 to 0x060FD540) are free again. `OPT_SPECIALS_TABLE` is the writer's flag only
(`specials_block.py --table`: the weapon part takes the full 512 B whatever the rows, the attack animations follow it, and the room is checked with it);
no C tests it (`BUILD_STEP_SWITCHES`).

*Caps are for a block with nothing else in it.* A weapon special takes 2 B and an attack animation row 6 B out of the step's spare room, so the 16
step holds 16 named only when no item names a weapon special past 255 and no animation row is set: the Definitive (Flame Prison, Demon Call: 2 named,
one weapon row, one animation row) fits `16` with 580 B to spare, and `16` holds at most 15 named beside Demon Call's two rows (`most()` in
`test_specials_steps.py`). The 75 step has 18 B spare at 75 named (room for 9 weapon rows beside none; 8 B beside Demon Call: it holds 75);
136 / 331 / 526 have 16 / 18 / 20 B.

*The builder* (`catalog.specials_step_need`, `specials_content`): it counts the build's own specials past 255, the weapon rows and the animation rows
of the merged tables (`specials_block.weapon_specials`, `DISC_ANIMS`) plus the mods' `adds_specials`, and builds the smallest step whose room holds
them in exact bytes (`specials_block.step_fits`). A **full-table** step (`t`) is never chosen by itself: the build knows its weapon rows, so a
sized step of the same size holds whatever the full-table one does; it is the player's pick (Options > Step), kept if it holds the content.
Without the merged tables (a machine that has not made them) it assumes the Definitive's own 2 named, 1 weapon row, 1 animation row.
Behaviour change: with the Extension on, the build is now at `16` (1,088 B) where it was always at the 3,584 B block, since the content fits; the
Standalones (`banks_build.py`, which read the flags themselves) pass `SPECIALS_RAM` / `SPECIALS_TABLE` to the writer too.

*Tests.* `tools/builder/test_specials_steps.py` (the caps and sizes, each step's switches, the pick, the over-the-largest case),
`tools/decomp/ext_specials_cart_test.py DIR_C1 DIR_C2 DIR_C3 --ram DIR_RAM --small DIR_R1 DIR_R2` (the loader, the names, every row and
the battle and class-page reads for the two 16-named blocks at 0x060FC740), `emu/ext_specials_whole_test.py ram IMAGE` (an image's block in work
RAM-H against its `_SPBK.BIN`), and a play with Demon Call from the Dark Rapier on the 16 and 63t images.

---

## 4. Risks and mitigations

1. **Aliasing by an unconverted reader.** A byte read of +0x38-+0x43 / +0xAE sees the low byte: 0x101 acts as 0x01.
   Mitigation: the two reader functions are the only ones (1.2, the binary scan agrees); `special_id_sites.py csv`
   reruns as a lint after every phase (a new raw access shows as a row without a status).
2. **A low byte of 0 reads as "no special".** Monsters and +0xAE: the high bits are written with the byte, so 0 + high
   bits is unambiguous. Class specials: the lint of 3.4.
3. **The tables' end.** Table A indexed past 255 reads the lists; a list compare of a wide id never matches (no status,
   silently). Mitigation: every table access goes through an accessor that sends ids from 256 to the block (phase 4:
   table A, the lists and table E built; the attack animations play the default until question 4 is answered); the
   builder refuses a wide special that has no block row.
4. **Battle resume.** No table is reloaded on resume: the record carries the full id (+0x7F) and the block is loaded
   at boot, never per battle.
5. **X045's voice codes.** `x045_action` keys a special with 12 bits beside the codes 0x3DD-0x3E5 (and "225-249" for
   code 0x3DD). With the cap at 1024 the registry never assigns 0x3DD-0x3E5 (9 ids).
6. **S2's prison scene (x1btl221) keeps items in the +0x38-+0x43 of its backup records, not of the characters'.**
   Checked 16 Nov 2026 (`Work/analysis/s2_prison_stash_2026-11-16.md`; planted test on S3's X002): at the battle's init each
   of the 13 characters' records is copied (record_backup + record_load) to a monster-pool record, 149-161 (0x95-0xA1), and
   that copy's +0x38-+0x43 are cleared to be the overflow stash (six item words); only those copies are written there. A
   character's own +0x38-+0x43 (the learnt specials) are never touched, so **no bug on the S3 engine**. The copies are never
   deployed and no recompute or battle code reads their specials. It does not touch +0x7F. (The earlier reading, that the
   stash was the departing character's own record, took the backup record for the character.)
   A monster of the same battle in a slot from 149 would share the record, on S2's engine too.
7. **Hard-coded ids.** All compare the full id (1.1): a wide id behaves as a generic special. The close-view rule
   (`> 19`) gives every wide id the close view, as most specials.
8. **Table E's key 0x103** (1.5 item 6): unreached; phase 4 keeps it so (`x013_special_fx` sends an id past 255 to the
   block first: `ext_specials_tables_test.py`).
9. **The block's place** (3.5): moved on 17 Nov 2026 to 0x060FC740-0x060FD53F, out of the draw-job queue's space (a
   battle cutscene's queue had run over the old place); its neighbours are registered in `docs/RAM_SLACK.md` (the Magic
   Range Display from 0x060FC500, the wide monster ids from 0x060FD540).
10. **The other agents' files.** Phases 2-5 touch X002, X003, X012, X013, X014, X017, X031, X033, X045, X046: rebase on
    their edits (X007, X012 are being edited for other options).
11. **The X003 helpers** (3.5) sit in `x003_task`'s dead tail. The Definitive images relink X003 (SCENARIO_BANKS) and use
    its slack for the scenarios' item text: a relinked image with this switch on must keep the helpers at their addresses
    (relink_modules pins a HELPER another build calls by address). Not built yet.

---

## 5. Sizing: 512 against 1024

The id is a u16 wherever it travels, so **every count costs the same code**. What changes:

| Table (where) | Depends on | 512 | 1024 |
|---|---|---|---|
| Record +0x7F (monsters' 4 specials, a character's weapon special) | - | 1 bit each (4 bits) | 2 bits each (8 bits): the byte's limit |
| Save | - | 0 B | 0 B |
| Block rows (power, status flags, descriptor), RAM, resident | W | 8 B x W, at most 2,048 B | 8 B x W, at most 6,144 B |
| Block names, RAM, resident | W | 34 B x W, at most 8,704 B | 34 B x W, at most 26,112 B |
| Per-character high bits (3.4), RAM | characters | 1.5 B (2 B) a character: 120 B at 60, 252 B at 126 | 3 B a character: 180 B at 60, 378 B at 126 |
| Monster bank column | rows | 2 B a row | 2 B a row |
| Attack animation rows, weapon specials rows | pairs / items | 6 B / 2 B a row | same |
| X045 voices (12-bit key) | - | nothing | 9 reserved ids (0x3DD-0x3E5) |
| Name marks | - | 0x6800-0x69FF | 0x6800-0x6BFF |
| Disc | W | the block file, 42 B a special (one sector for the Definitive) | same |

Reading it: **between 512 and 1024 only the ceiling of W moves**; a build pays for the specials it defines (the
Definitive: 2-4, about 160 B with names). The resident place (3.5) caps W at 75 with names (396 without: `SPEC_ROWS_MAX_NAMED`, `SPEC_ROWS_MAX`), whatever the cap.

**The choice: 1024** (0x000-0x3FF), with 0x3DD-0x3E5 reserved. (1) It is the most +0x7F can hold (2 bits a special);
(2) RAM and disc follow W, not the cap; (3) the only extra cost is the 9 reserved ids; (4) going higher would need a
second byte for monsters' high bits (none is free: +0x72/+0x73 are the wide monster id, +0xAD is zeroed). The user's
call (8, question 1).

---

## 6. Phased build plan

Every phase sits behind **`OPT_EXTENDED_SPECIALS`** (default 0, in `decomp/include/options.h`, in no preset; an
Extension, catalog `tools/builder/catalog/core/extensions/extended-specials.json`). Each phase is one commit; the switch
off stays byte-identical in every phase.

| # | Phase | Work | Tests (gate) |
|---|---|---|---|
| 0 | **The site map: DONE 16 Nov 2026** | `special_id_sites.py` (csv, bin, data), the site list, the storage proof (+0x7F), who uses 0x100 / 0x101, the sizing | none game-side. Results: sections 1-5 |
| 1 | **Header and accessors, catalog item: DONE 16 Nov 2026** | `decomp/include/registry_specials.h` (hand-written, included by `sf3.h`; `OPT_EXTENDED_SPECIALS` in `options.h`, default 0, in no preset): `SPEC_OF(unit, r, k)`, `SPEC_WEAPON(unit, r)`, `SPEC_SET(unit, r, k, id)`, `SPEC_SET_WEAPON(unit, r, id)` (switch off: exactly `r[0x38 + k]`, `r[0xAE]` and their stores; `unit` not evaluated), `SPEC_NAME_MSG` / `SPEC_NAME_IS` (marks 0x6900-0x6BFF for ids 256-1023), `SPEC_COUNT` (256 / 1024), `SPEC_IS_WIDE`, the record and class-row offsets (`SPEC_REC_*`, `SPEC_ROW_FIRST`: registry_chars.h's `REC_SPECIALS` is a generated header's, not reused), the voice codes 0x3DD-0x3E5; the class specials' per-character table is the stub `SPEC_CHAR_HI` = 0 (phase 6). Switch on, inline functions with **constant shifts only** (a shift by a register is a libgcc call on the SH-2, and the modules link no libgcc: the first draft's `>> (2 * k)` was one). Catalog item `extended-specials` (status planned, `auto.adds: "specials"`; `catalog.py`'s ADDS gains `specials`, BUILDER_MODS.md says so), its wording (name, summary, description, changes, auto_when). Nothing converted yet (phase 2) | `tools/decomp/ext_specials_probe.py`: **switch off, SPEC_OF / SPEC_WEAPON / SPEC_SET / SPEC_SET_WEAPON / SPEC_NAME_MSG compile to the instructions of the original expressions** (`r[0x38 + k]`, the `r[0x38 + base + k]` form, a compare, `r[0xAE]`, `r[56 + n] = v`, `r[0xAE] = v`, `id + 0x71B`); switch on, no call in any accessor, and in sh2emu: a monster's specials 0-3 read 0x100, 0x201, 0x3FF, 0x03C from their high bits, slots 4-11 the bytes, a 0x100 is not "none", a monster's +0xAE takes no high bits; a character's weapon special 0x101 from +0x7F bits 0-1, its class specials the bytes; stores round-trip and keep the other bits; names 0x71B + id below 256, 0x6800 + id above; switch off ignores +0x7F throughout. **Byte-identical, switch off:** all **659 C files of `decomp/`** (engine, 1ST, the effect blocks, the scene C of the four discs) **preprocess to the same text** with the header and with its body left out (its guard defined first; `tools/decomp/header_pp_check.py REGISTRY_SPECIALS_H`, which with the switch on finds 658 files changed, so it sees the header): the compiler's input is the same, so every module, block and scene file is; and the **34 engine modules (default build) built in a clean worktree of HEAD with the header are byte-identical to a baseline built first there** (65 files, `.BIN` and `.ovl`, and the reports but for their path; 1ST fails alike in both: the known slot of 0x06004440). The packed builds were not run: the same compiler input packs the same way. `python tools/builder/catalog.py`: 176 manifests, 0 problems; `wording.py check`: 0 problems |
| 2 | **The readers: DONE 16 Nov 2026** | `x013_specials`, `x013_special_side` take the full id from X003's HELPER `x003_spec_full` (0x06038600, in the dead tail of `x003_task`'s slot: inline, the reads made `x013_specials` 396 bytes for a 216-byte slot and `x013_special_side` 528 for 468, and X013 has no free part above 64 bytes with every switch); X017's name through `SPEC_NAME_MSG` moves to phase 5 (X003 must answer the marks first: until then the page asks for 0x71B + id) | as phase 6 |
| 3 | **The writers: DONE 16 Nov 2026** | `x012_monster_init` sets +0x7F from the bank row's column (`MON_ROW_SPEC_HI`, +104; read when the row size is past 104); `tools/data/monsters.py` (`split_specials`, `bank_rows`, `bank_bytes`, `parse_bank`: the low bytes in the stats row, the high bits in the column; rows of 108 bytes, 73 a slot: 3.2); `x002_recompute` reads item modifier kind 22 (`spec_weapon_row`, the block's weapon table: `specials_block.py` `weapon_specials`, `item_modifier`) and stores the weapon special with `SPEC_SET_WEAPON` after the items; its clamps a loop for room (3.3) | **Switch off, byte-identical:** X002 and X012 built first at HEAD and again with the change: default, and packed with no switch, the Definitive preset and every switch but SCENARIO_BANKS and the Extension (18 files: `.BIN`, `.ovl`, the reports but their path). **Switch on, packed:** X002 and X012 build with 0 problems alone, with WIDE_MONSTER_IDS, with the Definitive preset and with every switch but SCENARIO_BANKS (X002 980 bytes free, `x002_recompute` 980 of 1,348 with `x002_members` in its tail; X012 4,040). `wide_ids_bank_test.py` (sh2emu; X012 with WIDE_MONSTER_IDS, FIX_KRAKEN_SLOW and the Extension): S3 212 of 212 and PD 212 of 212 records equal; **S2: 191 of 191 pack, 190 equal** (Tybalt by his full specials 0x100, 0x100, 0xE5, 0x02: the disc's 0xC4, 0xC4, 0xC5, 0x02 through the unified table; +0x7F 0x05) and 0x56's spells in the reference numbering as before; S1 139 of 142 (three weapon words, as before); planted 0x100, 0x201, 0x3FF, 0x03C read back (+0x7F 0x39); a bank of 104-byte rows and X012 with WIDE_MONSTER_IDS alone leave +0x7F 0; the 73-row bank; the Kraken rows. `wide_ids_look_test.py` and `wide_ids_writer_test.py` as before on 108-byte rows. `ext_specials_recompute_test.py` (sh2emu on the user's states, X002, X003, X013 written in): **real**, 521 units of 8 states (battles 4, 9, 15, 20; towns 11, 17, 22, 24) recomputed by the disc's X002 and by the switch-on one (the merged tables' block, its weapon table [0x101]): records and results equal; **random** (SYNTHETIC records) 2,000 characters with random base stats, statuses and S3 items: equal (a planted wrong clamp, 200 for 199, is caught); **planted** (SYNTHETIC data: Synbios's weapon given {22, 0}, battle state 4 and town state 11): +0xAE 0x01, +0x7F bits 0-1 = 1 (its other bits kept), `x013_specials` lists 0x101; a row past the table: none; the last item wins ({22, 0} then {18, 0xC4}: 0xC4 and bits 0; {18, 0x26} then {22, 0}: 0x101); a monster's +0x7F (0x39) kept; a save and load keep it and list it again; switch off and with the block cleared, kind 22 is ignored. **Lockstep** (`ext_specials_battle_test.py`, `--auto --freeze-rng`, 4,000 frames, the switch-on X002 with X003, X013, X031, X033): battle states 4, 6 and 9 give the same values apart from speed, the same verdicts, numbers and frames as phase 6's runs (switch on and off). |
| 4 | **The block and the tables: the block and table A DONE 16 Nov 2026** (with phase 6) | the block's format (3.5) and writer (`tools/data/specials_block.py`: the rows with their status flags and descriptors, the characters' bits; the registry lint: 0x3DD-0x3E5, ids past 1023, a low byte of 0 in a class row, a special past 255 without a row, classes of a character that disagree), its loader at boot (`x002_main`), its place measured (3.5); **table A** through X003's HELPER `x003_spec_row` (0x06038690) in `x013_specials`, `x013_special_damage`, `x013_special_thaw`, `x013_snow_freeze`. **The lists and table E: DONE 16 Nov 2026:** `x013_in_list` (the 16 lists' only reader: 17 sites in `x013_special_status`, `x013_attack_script`, `x013_death_damage`, `x013_drop_specials`, `x013_defence_pierce`, `x013_snow_freeze`) jumps to X003's HELPER `x003_spec_in_list` (0x06038710: the original loop below 256; past 255 the block row's status flags, bit i the i-th list by address, found from the list's start through a 48-bit mask of the starts, constant shifts only; with FIRST_PERSON's helpers at 0x06038740 hybrid.py places its 120 bytes elsewhere and leaves a jump there); `x013_special_fx` sends an id past 255 to X003's HELPER `x003_spec_fx` (0x060386D0: the row's descriptor | 0x8000, -1 for none or no row) and searches table E below 256 as a pointer loop (60 of its 64 bytes). **Open:** the attack animations (question 4, section 8: X014's table names characters and any unit only, the merged tables hold none, and `x014_attack_anim` has 16 bytes of room: a reader there costs X014 two more functions kept original with every switch) | switch off identical (with phase 6); `ext_specials_probe.py`: `spec_row` (table A below 256, rows 0x100 and 0x101 of a block with W = 2, the zero row for 0x102, 0x3FF and -1); the battle with Demon Call's row (phase 6). **Lists and table E (16 Nov 2026):** switch off, X003, X013 and X014 byte-identical to a baseline built first (27 files: default; packed with no switch, the Definitive preset, every switch but SCENARIO_BANKS); switch on, they pack alone, with WIDE_MONSTER_IDS, with the Definitive and with every switch (X003 2,048 bytes free, X013 1,772 and the same two functions kept original as without the switch). `ext_specials_tables_test.py` (sh2emu, the user's battle state 4, the disc's X013 against the switch-on X003 and X013): `x013_in_list` for ids 0-255 and -1 on the 16 lists (4,112 calls) and `x013_special_fx` for 0-255, 0xFFFF, -1 equal; with the merged block 0x100-0x102 and 0x3FF on no list, 0x100 / 0x101 the block's descriptors (0x831A, 0x8102), 0x102, 0x103 (table E's row 0x8024 in the original) and 0x3FF none; PLANTED (SYNTHETIC block): each of the 16 flag bits puts 0x100 on its own list only, all 16 on all lists, 0x102 (no row) and a cleared block on none, descriptor 0xFFFF none; end to end, `x013_special_status` with 0x100 flagged as each list's first special is flagged writes the same RAM as the original with that special (15 lists), `x013_death_damage` the same over 50 seeds (death1, death2). **Lockstep** (`ext_specials_battle_test.py`, `--auto --freeze-rng`, 4,000 frames, with these X003 and X013): battle states 4, 6 and 9, the same verdicts and numbers as phases 3 and 6. **A battle with Tybalt's specials** (Beetle; PLANTED, SYNTHETIC: the user's battle state 4, battle 81, every monster on the field given S2's Tybalt's specials as `x012_monster_init` writes them from the bank, +0x38-+0x3B = 00 00 E5 02 and +0x7F = 0x05, and a critical bonus; the switch-on X003 and X013 installed, the merged tables' block with the names planted; `--auto` input; `Work/analysis/ext_specials_tybalt_2026-11-16/`): in 5,457 frames a Masked Monk's criticals pick Flame Prison twice (X013's 0x06087EB4 and X014's 0x0609D142 = 0x100), the banner shows "Flame Prison", an effect plays (descriptor 0x031A of the merged `special_effects.csv`: whether S3's effect slot for type 0x1A looks like S2's Flame Prison was not checked) and the battle goes on (the next units' turns). Not in this run: the bank's load (sh2emu, `wide_ids_bank_test.py`) and the attack animation (the default: question 4). |
| 5 | **Names: DONE 16 Nov 2026** | `SPEC_NAME_MSG` in X003 code 24, X017, X046 (X014's arguments are the full id); X003's openings answer 0x6900-0x6BFF from the block's names part (3.5, 3.6), which `specials_block.py` fills from the player's discs or the translation | **Switch off, byte-identical:** X003, X014, X017, X046 built first at HEAD and again with the change, default and packed, with no switch, the Definitive preset and every switch but SCENARIO_BANKS (20 files: `.BIN` and `.ovl`). **Switch on, packed:** X002, X003, X013, X014, X017, X031, X033, X046 build with 0 problems alone, with the Definitive preset and with every switch but SCENARIO_BANKS (X003 2,232 bytes free with every switch; `x003_open` 296 and `x003_open2` 276 bytes, moved; the one X003 function kept original, 0x06036DB0, is kept original without the switch too); X003 and X017 build with SCENARIO_BANKS too (the layer's `banks_map.h`, unpacked). `ext_specials_names_test.py`: all 256 names and the banner's message for 0-255 equal the original's; 0x100 / 0x101 print Flame Prison / Demon Call; the marks, the cleared block, the first reader; PLANTED (SYNTHETIC): Synbios's class page (field state 11) and X014's banner (battle state 4) print Demon Call, the disc's modules Critical Hit / Regular Weapon. `wide_ids_name_test.py` on the every-switch build: the monsters' names and the item marks as before. `ext_specials_probe.py`: all cases. Real play (Beetle, SYNTHETIC): the banner and the status page, screenshots (3.6) |
| 6 | **Class specials past 255: DONE 16 Nov 2026** (the user's answer to question 3) | the per-character high bits in the block (3.4), read by `x003_spec_full` (`SPEC_FULL`) and `SPEC_CLASS`; `x031_weapon_skill` / `x033_weapon_skill` keep the class row's byte and report the full id (`SKILL_UP[2]`); the builder's lint (`specials_block.py`) | **Switch off, byte-identical:** X002, X003, X013, X014, X017, X031, X033 built first at HEAD and again with the change, default and packed (`--pack --pack-keep`), with no switch, the Definitive preset and every switch but SCENARIO_BANKS (63 files: `.BIN`, `.ovl`, the reports but their path; with SCENARIO_BANKS X002 and X013 do not pack at HEAD either: those images relink). **Switch on, packed:** X002, X003, X013, X031, X033 build with 0 problems alone, with the Definitive preset and with every switch but SCENARIO_BANKS (`x013_specials` 204 of 216 bytes, `x013_special_side` 404 of 468, `x013_special_thaw` 92 of 92, `x013_snow_freeze` 172 of 192, the weapon-skill level-ups 264 of 276, `x002_main` 1,424 of 1,500; X013 kept original as without the switch). `ext_specials_probe.py`: all cases (the per-character bits of 128 units x 12 slots, `spec_full` = `SPEC_OF` / `SPEC_WEAPON` on 3,000 random records, the loader), two planted faults caught. `ext_specials_class_test.py` (sh2emu on the user's S3 states, the built modules written in), **planted, SYNTHETIC data** (Synbios given Demon Call 0x101 as his first class special of his weapon's type: class row byte 0x01, the block's bits 1): he **learns** it (X031 in battle state 4, X033 in town state 11: the record's byte 0x01, `SKILL_UP[2]` 0x101), it is **listed** (`x013_specials`: [0x101, his weapon's 0x1D]; X017's class page asks for message 0x71B + 0x101: the name is phase 5's), **used in battle** (`x013_pick_special(1)`: the critical's special 0x101; `x013_special_side`: code 0x80; `x013_special_damage`: 18-22 over 50 seeds, Demon Call's 18-23) and **kept through a save and load** (`x002_save`, the records and the block wiped, the block back, `x002_load`: the record's bytes equal, listed again); switch off, and switch on with the block cleared: the byte 0x01 everywhere (Critical Hit, damage 3-4, no slot code). **Real, nothing planted**, the merged tables' block (no character bits) against the disc's modules on 8 states (battles 4, 9, 15, 20; towns 11, 17, 22, 24): 1,563 lists, 1,848 side codes (states with X012 resident) and 899 forced weapon-skill level-ups equal. **Lockstep** (`ext_specials_battle_test.py`, `--auto --freeze-rng`, 4,000 frames, the switch-on X002, X003, X013, X031, X033 installed slot by slot): battle states 4, 6 and 9 give the same values apart from speed, the same verdicts, numbers and frames as the same run with the switch-off modules (the C X002 / X003 are faster than the original): the original specials behave the same. (A state saved inside `x003_task`'s original code, as 15, 18 and 20, cannot take the helpers mid-run: lockstep leaves that function original) |
| 7 | **Builder, editors, catalog: the disc part and the limit DONE 16 Nov 2026** | **Done:** the block on the discs (3.5, "On the disc"): the Definitive S1 / S2 images (`banks_build.py`: `_SPBK.BIN` at file 1200, `-DSPEC_BLOCK_FILE=1200` in the run's flags; X002's relink room for the items' rows; S1's directory room, SCENARIO_BANKS.md 14) and the S3 builder (`recipes.py`: file 1186, `decomp_image.py --add`, `build_disc.added_ids`); the catalog item names its switch (`EXTENDED_SPECIALS`); the limits list "Specials past 255: W of 75" with the names (`catalog.specials_limit`, from the merged tables; wording `msg.plan.specials_past_255*`, `msg.build.*specials_block*`); `BUILDER_GUIDE.md`. **Open:** the Reference tables' writer and the editors (`specials.py`), `DATA_TABLES.md`; the single-scenario Definitive S1 / S2 templates don't turn the Extension on (7: they exclude the campaigns) | **S3 builder** (the `definitive-s3` recipe with `EXTENDED_SPECIALS` alone, on S3JP): X002, X003, X013, X017, X031, X033, X046 rebuilt packed (X002 1,012 bytes free), `_SPBK.BIN` added as file 1186, `boot_check.py` PASS, the 3,584 bytes at 0x060F7600 equal the file at the title (0.1) and in Gabriel's room (1.1), real play. Without the switch, the Base build and one with FIX_SLOWDOWN and FIX_EXP_TIERS are byte-identical (both tracks) to HEAD's builder. **Definitive S1 / S2** (SCENARIO_BANKS.md 14: images s1spbk, s2spbk, the 58 switches with HQ_BESTIARY and the Extension): boot_check PASS; the block equal to the file in real-play states of both (S1's opening scenes; S2's opening and after battle 201); S1's battle 1 won (SYNTHETIC base), S2's battle 201 won (AI-led). Without the switch: plan.json's ids and the 34 relinked modules as before |
| 8 | **Whole-game tests: built and queued 2 Dec 2026, results pending** | `emu/ext_specials_whole_test.py` (`prep`, `play`, `cart`, `bootcheck`) and `banks_s1test.py save --rapier`. Images (builder, `--force`: the Standalone templates are still "planned"; the templates turn the Extension on through `campaign-s1` / `campaign-s2`, option A, and `--disable` cannot switch it off, so the OFF twin is built from a throwaway branch `specials-phase8-off` whose two campaigns do not list it): Standalone S1 and S2 on / off, and `definitive-s3` at the cartridge steps 120, 300 and 512. Jobs `sp8_*`: (1) `banks_s1test.py battles` off against on, every battle row of S1 and S2 (`--cap 12000`, logic compared as the earlier rounds); (2) `play` Tybalt's battle (S2 battle 0x2E per MONSTER_GRAPHICS_S2) with the specials read from the records, the picked-special places of X013 / X014 and the name found in RAM; (3) `play --rapier` in S1 battle 1 (SYNTHETIC: the Dark Rapier given to characters 0-20) and `save --rapier` in S1's church (SYNTHETIC leader bytes, kept through the file's save and Continue); (4) `cart` + `bootcheck` on the three steps. Real-play states: the bases are the new game's own field after the opening (a scene request, SYNTHETIC as in every banks round); the user's saves in Work\saves were not used (see the handover) | pass = see `Work/runs/agents/2026-12-02_specials8_handover.md` |

---

## 7. The Definitive templates and Tybalt (a proposal: the user decides)

**Does the Extension have to be on in the Definitive?** Yes, if the Definitive's engine runs the unified ids: Tybalt's
0x100 (S2's battle with him) and the Dark Rapier's 0x101 (S1's weapon) cannot be stored in a byte, and the two 13 Nov
additions add two more. Three ways:

- **A. The Extension on through the scenarios that need it.** `campaign-s1` and `campaign-s2` (the items that bring S1's
  and S2's content) list `extended-specials` in `needs_extensions`, as they list `extended-items`. Definitive and
  Enhanced include them, so the plan turns it on with the reason ("Scenario 2 needs it"); the Base, the Definitive of
  Scenario 3 and the PD stay without it. The single-scenario Definitive S1 and S2 builds exclude it as they exclude
  `extended-items`, if they keep their own disc's numbering (S1's 0x26 and S2's 0xC4 fit a byte). Mods that add
  specials past 255 say `adds: ["specials"]`. Cost: the Extension's phases 2-5 must be done before the Definitive ships
  S2's Tybalt battle and S1's Dark Rapier.
- **B. No Extension in the Definitive: renumber.** The Reference tables move Flame Prison to 0x12 and Demon Call to
  0x13, the two "Not Set" ids no unit, class or item uses on any disc. Caveat: X014's close view (`x014_close_view`,
  `> 19`) treats ids up to 19 as plain attacks, so the two would lose the close-up camera unless that rule changes. The
  13 Nov additions would then take 0xB1 / 0xB7 (unused, but with effects of their own) or 0x05-0x07 / 0x0C-0x0F (unused,
  some with hard-coded meanings: 0x0D, 0x0F), or go past 255 anyway.
- **C. Each scenario keeps its own numbering** (the safe route, as the per-battle monster banks): S2's bank keeps 0xC4.
  Needs X013's special tables swapped per scenario bank and the specials' names per bank *(unproven: not designed)*.

Recommendation: **A** (the data stays as unified; the Extension is needed for mods anyway).

---

## 7a. Decided (16 Nov 2026, the user)

- Size **1024**.
- **Option A**: the Extension is automatic (Core); the Scenario 1 and 2 campaigns list it in `needs_extensions`, so Flame Prison and Demon Call live in the extended table.
- Question 3 (class specials past 255), re-asked with an explanation, answered: **"Build now as part of the Specials
  Extension"**. Built the same day (phase 6, with phase 2 and the block: 3.4, 3.5, 6).

## 8. Questions for the user

All three answered (7a): 1. size 1024; 2. option A; 3. class specials past 255 built now with the Extension.

4. **The attack animation of a special past 255** (phase 4, 16 Nov 2026). X014 plays a weapon special's own animation from
   its table 0x0609ACC4 (122 rows {unit or any, special, animation}: S3's character and weapon specials; no row names a
   monster). A special past 255 has no row, so it plays the default, 0x60 (else 0x30): the plain attack, as any special
   without a row does today. The two past 255 are Demon Call (S1's Dark Rapier, a weapon special) and Flame Prison (S2's
   Tybalt, a monster: S3's table never covers a monster's special). The merged tables hold no attack animations.
   - **A.** Keep the default for specials past 255: no data, no engine change.
   - **B.** Rows from their own discs' tables (S1's and S2's X014, not extracted yet; their animation codes are their
     engines', to be checked against S3's models), with the engine reader: `x014_attack_anim` reads the block's rows past
     255 (planned in 3.5). It has 16 bytes of room in its slot: with every switch the reader moves it, and two more X014
     functions then stay the original's code in that build.
   - **C.** Rows you choose (for example Demon Call as S3's rapier specials: animation 0x80 or 0x90), with the same reader.
   Recommendation: A until the animations are decided (nothing changes from today); B or C then.
   **Answered B (the user, 14 Nov 2026 sheet XS1); built 2 Dec 2026 (branch xs1-attack-anims).** Read from the discs' own X014 tables
   (`tools/data/special_anims_check.py`): S1's table (0x06097C98, 68 rows) has {any, 0x26, 0x90} for Demon Call (0x101); S2's (0x0609A704,
   72 rows, the last special 0xC1) has no row for Flame Prison's 0xC4, so S2 plays the default (0x60 when the model has it, else 0x30)
   through the same `x014_attack_anim` (0x06098D50, the same code in S1, S2 and S3) and `x014_anim_pick` (the same 0xF0 test): Flame
   Prison keeps the default (no row), Demon Call gets the row {any, 0x90} in the block's animation part (+10 / +12, 6-byte rows
   {s16 unit, u16 special, u8 animation, u8 0}, `specials_block.DISC_ANIMS`). 0x90 is the animation code S3's own table uses for its
   weapon specials of the same kind; a model without it falls back 0x90 > 0x80 > 0x30 in `x014_anim_pick` as for any special. The
   reader: `x014_attack_anim` sends k > 255 to `spec_anim` (until 8 Dec 2026 X003's HELPER `x003_spec_anim` at 0x06038830, now inline in X014 because the pinned helper left X003 40 bytes over with EXTENDED_SPECIALS in the all-in-one: the block's first matching row,
   else the default through `x014_anim_find` at its own address, -1 without a model); X014 pays 20 bytes of the function (it grows from
   92 to 112 bytes and moves into a free part: a bra stub in its slot), no function more stays original with the Definitive's switches.
   Test: `tools/decomp/ext_specials_anim_test.py` (2,628 calls, equal to the original below 256, 0x90 for 0x101).
