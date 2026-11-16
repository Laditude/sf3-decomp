# Extended specials: the plan for the Extension "Extended specials list"

**Where we are / next (16 Nov 2026):** phase 0 (the site map, the storage proof, the sizing) and **phase 1** (the
header `registry_specials.h` and its accessors behind `OPT_EXTENDED_SPECIALS`, switch off byte-identical; the catalog
item `extended-specials`) are **done**. **Next:** the user's answers to section 8 (size, the Definitive and Tybalt,
class specials past 255), then phase 2 (convert the two reader functions, X013).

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
| names (phase 5) | 9 | X003 `x003_expand` code 24, X014 (5 arguments of type 7), X017 `x017_page_class`, X046 `x046_show_c4`, the text banks |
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
| B: 16 status lists | X013 0x0608711C-0x060871DB (192 B) | zero-ended bytes | `x013_in_list` from `x013_special_status`, `x013_attack_script`, `x013_death_damage`, `x013_drop_specials`, `x013_defence_pierce`, `x013_snow_freeze` | a byte compare never matches a wide id (compared as s32 with u8): a wide special has no status; the block's flag word (3.5) |
| C: special_chance | X013 0x060871DC / 0x060871E4 | by the number of candidates | `x013_crit_roll`, `x013_counter_roll` | not keyed by the id |
| E: effect descriptors | X013 0x06087B0C, 216 x {u16 key, u16 descriptor} (864 B, to the file's end) | linear search of the full u16 (count 0xD8 in code) | `x013_special_fx` | the search works but the table is full and fixed in size: the block's descriptor column |
| F: effect slots | X014 0x0609B164, 37 x s16 | by the effect type (`desc & 0xFF`) | `x014_effect_slot` | not keyed by the id |
| Attack animations | X014 0x0609ACC4, 122 x {s16 unit, u8 special, u8 anim} (X044's copy 0x0607E5C8) | `e[2] == k`: a byte | `x014_attack_anim` from `x014_anim_pick` (a weapon special, animation 0xF0) | never matches: the default animation (0x60, else 0x30). The block's rows (3.5) |
| Action voices | X045 0x060A0660, 321 x {s16 voice id, s16 action, clip} | `row[1] & 0xFFF`; codes 0x3DD-0x3E5; `action - 225 <= 24` for code 0x3DD | `x045_action` (X014 1127) | **works below 0x3DD**: an id from 989 to 997 collides with a code (section 5) |
| Names | every X5 text bank, message 0x71B + id (0x71B-0x81A, then 0x81B the weapon types) | message id | X003 code 24 (argument type 7), X017 class page, X046 viewer | **aliases**: 0x71B + 0x101 = 0x81C, a weapon type's name. A mark (3.6) |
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
- **Writer:** `x012_monster_init` sets +0x7F after the 75-byte copy, from a new **bank column**: MBNK row +104 `u8
  spec_hi` (the +0x7F value), +105 `u8 0`, row size 106 (the format appends columns and raises the row size, as phases
  5 and 6 of the wide ids did). `tools/data/monsters.py` writes the low bytes into the stats row and the high bits into
  the column: **S2's Tybalt then packs** (the wide ids' phase 4 gap 4). A slot (8 KB) holds 60 rows of 110 B (with the
  index) and 43 names.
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
- **Saves:** original layout: the character record is saved verbatim (+0x7F rides along); compact layout: +0xAE is
  derived (the recompute), so +0x7F is too. 0 bytes.

### 3.4 A character's class specials (+0x38-+0x43): a per-character high-bits table (mods only)

- No unified character has a special past 255 today (1.3). Mods may: a class row names a special by a byte.
- Every class row of a character carries the same 12 specials (SAVE_FORMAT.md 9, all four discs), so the high bits are
  **per character**: 12 x 2 bits = **3 bytes a character**, a resident static table (180 B at 60 characters, 378 B at
  126) in the block. `special k = lo ? lo | hi(character, k) << 8 : 0`.
- **The rule this needs:** a class row's special must not have a low byte of 0 (0x100, 0x200, 0x300), so that a zero
  byte still means "not learnt" (a lint in the builder; Flame Prison, 0x100, is a monster's).
- The writers (`x033_weapon_skill`, X031's twin) need no change: they copy the low byte as today. `SKILL_UP[2]` (the
  "learnt" message) takes the full id from the table.
- Old saves: unchanged (the bytes are the same; the table is data).

### 3.5 The tables past 255: one resident block

Ids below 256 keep every original table. Ids from 256 read a **specials block** (format `SPBK`), static data written
by the builder and loaded once at boot:

| Part | Size |
|---|---|
| header (magic, version, count W, offsets) | 16 B |
| rows: {u8 trigger, s8 power1, s8 power2, s8 power3, u16 status flags (the 16 lists as bits), u16 effect descriptor (0xFFFF none)} | 8 B x W |
| names: 15 characters + 0 as u16 codes (the raw-stream form X003 reads for the item and monster marks) | 32 B x W |
| weapon specials (kind 22 rows): u16 | 2 B a row |
| attack animations past 255: {s16 unit, u16 special, u8 anim, u8 0} | 6 B a row |
| per-character high bits (3.4) | 3 B x characters |

W is the number of specials past 255 **that the build defines**, not the cap: the Definitive has 2 (4 with the 13 Nov
additions): 160 B with names. Ids are assigned densely from 0x100, so row = id - 0x100.

**Where it lives** *(unproven: phase 4 measures it)*: it must be resident in the field and in battle (X017's class
page and the X013 functions run in both; a resumed battle does not reload anything). The candidate is the slack below
the wide ids' blocks, 0x060F7600-0x060F9000, zero in every battle state of the four discs (WIDE_MONSTER_IDS phase 5's
scan), not yet watched in the field (the highest draw queue seen in a field scene reached 0x060F6E40). It has other
tenants: the monster look and name blocks (0x060F9000-0x060F9CC8, `OPT_WIDE_MONSTER_IDS`) above it, and the Magic Range
Display's data at **0x060F8400-0x060F863B** (`magic_range.h`, 15 Nov 2026, being built). That leaves
**0x060F7600-0x060F8400 (3,584 B)**: at 40 B a special with its name, about 89 specials past 255 (8 B without names,
about 440). More need the names per battle (a phase 5 option) or the cartridge (Enhanced). The slack now has three users:
phase 4 starts with one RAM map of it (who uses which bytes, under which switch) beside `registry_monsters.h`'s note.

### 3.6 Names: a mark range

`SPEC_NAME_MSG(id)` = 0x71B + id below 256, **0x6800 + id** from 256 (marks 0x6900-0x6BFF for ids 256-1023). Free:
the text banks' ids are below 0xA85, the item marks are 0x6000-0x63FF and the monster names 0x6400-0x67FF
(WIDE_MONSTER_IDS.md 8.4). X003's two openings answer the range with the address of the name's codes in the block (as
`MON_NAME_IS` does); `ITEM_MARK` is already a range test when the wide ids are on and must be one whenever this is on.

### 3.7 Save bytes

0 for every save type: monsters and the weapon special ride in +0x7F of records that are saved verbatim or rebuilt;
class specials come from data. A save made with the Extension and loaded in a build without it reads the low bytes
(0x101 would act as 0x01, Critical Hit): the save header's build flag (WIDE_MONSTER_IDS.md 4.7) covers both Extensions.

---

## 4. Risks and mitigations

1. **Aliasing by an unconverted reader.** A byte read of +0x38-+0x43 / +0xAE sees the low byte: 0x101 acts as 0x01.
   Mitigation: the two reader functions are the only ones (1.2, the binary scan agrees); `special_id_sites.py csv`
   reruns as a lint after every phase (a new raw access shows as a row without a status).
2. **A low byte of 0 reads as "no special".** Monsters and +0xAE: the high bits are written with the byte, so 0 + high
   bits is unambiguous. Class specials: the lint of 3.4.
3. **The tables' end.** Table A indexed past 255 reads the lists; a list compare of a wide id never matches (no status,
   silently). Mitigation: every table access goes through an accessor that sends ids from 256 to the block (phase 4);
   the builder refuses a wide special that has no block row.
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
8. **Table E's key 0x103** (1.5 item 6): unreached; phase 4 keeps it so.
9. **The block's place** (3.5) is not measured in the field, and the slack below 0x060F9000 has other tenants (the Magic
   Range Display at 0x060F8400): phase 4's gate, with one RAM map of the slack.
10. **The other agents' files.** Phases 2-5 touch X002, X003, X012, X013, X014, X017, X031, X033, X045, X046: rebase on
    their edits (X007, X012 are being edited for other options).

---

## 5. Sizing: 512 against 1024

The id is a u16 wherever it travels, so **every count costs the same code**. What changes:

| Table (where) | Depends on | 512 | 1024 |
|---|---|---|---|
| Record +0x7F (monsters' 4 specials, a character's weapon special) | - | 1 bit each (4 bits) | 2 bits each (8 bits): the byte's limit |
| Save | - | 0 B | 0 B |
| Block rows (power, status flags, descriptor), RAM, resident | W | 8 B x W, at most 2,048 B | 8 B x W, at most 6,144 B |
| Block names, RAM, resident | W | 32 B x W, at most 8,192 B | 32 B x W, at most 24,576 B |
| Per-character high bits (3.4), RAM | characters | 1.5 B (2 B) a character: 120 B at 60, 252 B at 126 | 3 B a character: 180 B at 60, 378 B at 126 |
| Monster bank column | rows | 2 B a row | 2 B a row |
| Attack animation rows, weapon specials rows | pairs / items | 6 B / 2 B a row | same |
| X045 voices (12-bit key) | - | nothing | 9 reserved ids (0x3DD-0x3E5) |
| Name marks | - | 0x6800-0x69FF | 0x6800-0x6BFF |
| Disc | W | the block file, 40 B a special (one sector for the Definitive) | same |

Reading it: **between 512 and 1024 only the ceiling of W moves**; a build pays for the specials it defines (the
Definitive: 2-4, about 160 B with names). The resident place (3.5) caps W near 89 with names (440 without), whatever the cap.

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
| 2 | **The readers** | `x013_specials`, `x013_special_side` through the accessors (switch off identical); X017's name through `SPEC_NAME_MSG` | switch off: X013, X017 byte-identical to a baseline; sh2emu: the original X013 against the switch-on one on records with and without +0x7F (all ids below 256 equal; a monster with 0x100 and 0x3FF; a character with a weapon special 0x101) |
| 3 | **The writers** | `x012_monster_init` +0x7F from the bank column; `tools/data/monsters.py` (`bank_rows`: the column, Tybalt packs); `x002_recompute` kind 22 | switch off: X002, X012 byte-identical; `wide_ids_bank_test.py` with the column (S2 191 of 191 incl. Tybalt); a recompute test (a kind-22 item -> +0xAE / +0x7F) |
| 4 | **The block and the tables** | the block's format and writer (`tools/data/specials.py`), its loader at boot, its place measured (a field and battle write watch, as `look_addr_watch.py`); table A, the lists (as flags), table E, the attack animations through accessors; the registry lint (0x3DD-0x3E5, low byte 0 in class rows, a wide special without a row) | switch off identical; sh2emu per function with wide ids (damage, status, descriptor, animation); a battle with Tybalt (S2's battle, or a labelled synthetic one): Flame Prison fires, damage and effect as S2's |
| 5 | **Names** | `SPEC_NAME_MSG` in X003 code 24, X017, X046; X003's openings answer 0x6800-0x6BFF from the block | the original X003 against the switch-on one (all 256 names equal; 0x100, 0x101 print theirs); a banner in battle |
| 6 | **Class specials past 255 (mods)** | the per-character high bits (3.4), `SKILL_UP[2]`, the builder's lint | a character with a wide class special learns it at a skill level and fires it |
| 7 | **Builder, editors, catalog** | `specials.py` and the Reference tables' writer emit the block and kind 22; the limits list ("specials past 255: W of ..."); `BUILDER_GUIDE.md`, `DATA_TABLES.md` | builder tests; a build with the Definitive's specials |
| 8 | **Whole-game tests** | `TEST_BATTLES.csv`'s matrix: switch on with only legacy ids against off (identical); the Tybalt battle; the Dark Rapier equipped in S1's battles; a battle save round trip | the user's real-play states first; synthetic states labelled |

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
- Question 3 (class specials past 255) was re-asked with an explanation.

## 8. Questions for the user

1. **Size:** 1024 (recommended: the same code and RAM as 512 for the specials a build has; ids 0x3DD-0x3E5 stay
   unused for X045's voice codes) or 512?
2. **The Definitive and Tybalt / the Dark Rapier** (section 7): A (the Extension turned on by S1's and S2's content),
   B (renumber Flame Prison and Demon Call to 0x12 / 0x13, no Extension, with the close-view caveat) or C (each
   scenario's own numbering)?
3. **Characters with specials past 255** (class rows, 3.4): build it with the rest (phase 6), or only when a mod needs
   it? Today only monsters (Tybalt; Death Drive's S1/S2 version) and one weapon (the Dark Rapier) use one.
