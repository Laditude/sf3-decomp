# Wide monster ids: the plan for the Extension "Extended monster list"

Planning and mapping (14 Nov 2026). **Phase 0 is closed** (section 5, the results are in sections 1, 3, 7 and 8; the scan is
`tools/decomp/monster_id_sites.py`). **Phase 1 (the header and accessors) is done, switch off, byte-identical** (section 5).
The catalog item is `tools/builder/catalog/core/extensions/wide-monster-ids.json` (status `planned`).

**The user's decisions (14 Nov 2026), added to the plan:**
- **Target size:** "1024 would be good, but 512 is acceptable, unsure if we can go in between": the id is a u16, so any count
  works; the cost of 512, 768 and 1024 in each growing table is section 8, the pick is 1024.
- **Variants:** monsters that differ only in stats are one base type plus changed fields, applied when the battle loads:
  section 9. With them the master table needs about 271 base types for today's 467 (section 9.4), and **the record's
  +0x72 holds the base type's id** (section 3.3, 9.3).

**The user's direction (14 Nov 2026):**
- A separate Extension patch that widens monster ids past 255 (to 512 or 2048).
- Meticulously planned and mapped, with the likely problems and the planning-stage mitigations written down.
- Tested once developed.
- If it causes problems, the main project keeps the per-campaign monster tables: the safe route (a master table plus
  per-battle banks) is what ships for now. This plan is built so that moving from one to the other needs no data rework
  (section 6).

Prior research: `Work/incoming/open_questions_2026-11-14/unification_questions_answers_3_archive.xlsx`, tab Unification,
row 4 (the census: id at unit record +0x78, about 262 textual `+0x78` hits in 85 files, 757 monster records, at least 331
distinct). The census is a lead, not proof: section 3 replaces it with a search of every reader and writer.

**Marking.** Anything not read in the code or measured is marked *(unproven)*. Line numbers are those of 14 Nov 2026; the
function names and addresses are stable. The full site list is `docs/wide_monster_ids_sites.csv` (columns in section 1.4).

**Scope of the scan.** `decomp/s3/*.c` (engine modules X001-X046, 1ST, banks.c), `decomp/s3/effect/*.c` (EFFECT.BIN's 69
blocks), and the scene C of all four discs (`decomp/s3/scenes`, `decomp/s1|s2|pd/scenes`). The scene library
(`lib_*.c`) is one C source built into every disc's scenes, so a library site counts once in the CSV and applies to all four
discs. Method: **`tools/decomp/monster_id_sites.py`** (committed; `csv` regenerates the site list, `bin` the binary scan,
`spare` the +0x72/+0x73 check over the C, `variants` the base-type count). `csv` finds every offset literal (`[0x78]`,
`+ 0x78`, `[120]`, `U_CLASS(...)`, comments blanked) and resolves the base by tracing the variable back to a record getter
(`x002_record`, `x002_get_unit_record`, `s3_unit_record`, `x002_record_stub`, a getter called through its literal
address 0x0602A084, scene `*_unit_record` macros, `MON_REC`, `CHAR_REC`, a saved pointer in a stack slot). What a human
decided (the 19 table rows, the reach of each site, the sites the trace cannot settle) is `docs/wide_monster_ids_manual.csv`,
which the tool reads and never writes; `docs/wide_monster_ids_sites.csv` is its output (`python -I tools/decomp/monster_id_sites.py csv`).
The binary scan of the original images (`bin`, report `docs/wide_monster_ids_binary.txt`) covers every function of the scene
files of the four discs, the engine modules, 1ST and the 69 effect blocks, linked to C or not.

---

## 1. The id map

### 1.1 What the monster id is

- A unit is a 176-byte (0xB0) record. Characters 0-59 at 0x06033BE0 + 0xB0 id; monsters are units 0x80-0xBB (60 records) at
  0x0602BAA0 + 0xB0 id (`x002_record`, X002 export 11 at 0x0602A3F8, called through 0x0602A084; the record getter is the
  only way the C reaches a record). Unit 127 is the scratch record.
- **+0x78 is one byte with two meanings**: a character's class (0-0x4B and up, promotion adds 32 and so on), a monster's
  monster id (0-0xD3 on S3 and the PD). Every class rule reads the same byte for both (X013's `U_CLASS`: "class (monsters:
  monster id)"). So a wide id cannot simply "make the byte wider": the same byte is also the class.
- **The one writer of a monster's id** is X012 `x012_monster_init` (export 70, 0x0607534C): it zero-fills all 0xB0 bytes,
  copies 75 bytes from `*(0x060A0000) + mid * 76` to +0x10, sets +0xAF = 0xFF, then `r[0x78] = mid`. Its argument is already
  an `s16`. Callers: X012's deployment (0x06074BF8, `x012.c` 3835, the slot's `s16` +0), X019 (`x019.c` 160, 251, 274, 348,
  the Ally Dragon 0xB7 and "Monster" 0xBC spots). No scene calls export 70 (searched `0x06070348` and `x012_monster_init` in
  the four discs' scene C: none; the scenes' `x012_monster(...)` is export 43, a geometry test, not a spawn).
- **The placement table already holds 16-bit ids**: slot +0 is an `s16` (BATTLE_TABLES.md section 1): -1 force-member
  position, -2 placeholder, -3 override slot, 0x5B (91) guest character, 0x5F (95) forced side 9, else the monster id. So
  scene data needs no format change; only the tokens 91 and 95 (and X019's 0xB7, 0xBC) stay reserved.
- **Where else the id is held**: only in the 60 monster records. Saves hold monsters only as the verbatim 60 records
  (original layout, every save: 10,560 bytes, copied by `x002_copy(0x060312A0 ...)` in X002 0x0602B374's save/load);
  the compact layout (SAVE_FORMAT.md) writes enemy records verbatim, 176 bytes each, in battle saves only.

### 1.2 Counts

From `docs/wide_monster_ids_sites.csv` (280 rows; regenerated by the scanner on 14 Nov 2026, which replaced the first
hand-run scan of the same day: the differences are listed after the table):

| Group | Rows |
|---|---|
| `+0x78` hits that are a unit record (read, write or pass) | **204** in 71 files |
| of which S3 engine modules + banks.c | 106 (X002 3, X003 1, X007 14, X008 6, X011 2, X012 1, X013 26, X014 1, X015 1, X017 5, X018 3, X019 2, X022 3, X023 4, X024 6, X025 1, X026 3, X027 7, X031 4, X033 4, X035 1, X044 2, X045 2, X046 3, banks.c 1) |
| of which scene C | 98: S3 48, S1 20, S2 28, PD 2 (39 of these are in `lib_*` library files: S3 10, S1 12, S2 16, PD 1; the S1, S2 and PD scenes are built from their own library copies) |
| `+0x78` hits that are NOT a unit record (other structure at +0x78) | **57** (listed, with the reason, so the 262 of the census is accounted for) |
| manual rows: sites that carry the monster id without a literal +0x78, and the tables | 19 |
| EFFECT.BIN | **0** (no read or write of record +0x78 in any of the 69 blocks; the `F32(m, 120)` hits are model-structure fields, `E33` reads +0x9A only) |
| 1ST | 0 (the `x002_record` family isn't used there) |

By kind (204 record rows): compare to a constant 72; pass to a call 44; write 31; index (message text: `+0x19F` class
names and `+0x648` monster names) 26, index (message id) 1; copy to a variable 17; copy of a pointer to the byte 13. (The
kind column is a first-pass classification by the shape of the line; it is reliable for the engine files, and a reading aid
for the Ghidra-style scene C.)

**What changed from the first list (260 rows, 182 record rows, 59 other)**, found by regenerating it with the committed
scanner (no first-list row was dropped; 20 were added, 5 reclassified):
- 17 record rows added that the first scan skipped: the 16 promotion previews that add 0x20 to the class and take it back
  around `x002_can_equip` (S1 `lib_scnpipe_s1.c` 5950/5953, X1MY_RM, X1MY_RM2, X1RINOIN; S2 `lib_scnpipe_s2.c` 10951/10954,
  X1S_RM51, X1SHOP_T, X1STIN): characters only (the HQ, barracks and shop screens), group (A); and X024 `x024.c` 869
  (`*pnew = rec[0x78]`, the church), group (A).
- 5 sites the first scan called "another structure" are records: S1 `lib_scnpipe_s1.c` 4054 and 5947, S2 `lib_scnpipe_s2.c`
  10948, S3 `lib_scnpipe.c` 4535 and `x1btlahl.c` 1447 (`v257 = (*0x602A084)(7)` then `while (class <= 31)`: the scene waits
  for a character's promotion; the first scan did not know the getter by its literal address). Read: 5947, 10948 and 1447
  are class reads of characters (group A or B); **4054 compares the monster id of the units from 0x80 up with a scene's
  6-entry u8 list and kills those that match (the shape of S3's `sc_drop_monsters`), and 4535 passes the monster id of a
  unit from 0x80 up to the scene's own function: both are group (C) monster-id uses** and are in the CSV with that reach.
- 3 "other" rows added: `x022.c` 89 (`out[1] + 120`, a screen coordinate), `x1sar_e5.c` 780 and `lib_scnpipe.c` 3609 (stack
  and scene variables at +0x78).

**What the census's 262 hits in 85 files were**: textual `0x78` matches. Those that are not records: `pipe_frame + 0x78`
(a scene pipe struct field) and `&s1s_* / &s2s_* + 0x78` variables (a sound-fade counter through `FN1ST(0x06013BEC)`) in
`lib_scnpipe_s1/s2.c` and the S1/S2 scenes; X039/X049 PCM stream fields (`pcm3_w(o, 0x78)`); X014's and X044's model struct
(`MEMS32(m + 0x78)`); X011/X021/X032 message ids 0x77/0x78 (yes/no labels); calls with 0x78 as a frame count
(`(0x61,0x78)`, `fade(..., 0x78)`); and 1ST file-system handles. None of those is a unit record.

### 1.3 Classification of the record sites

Reach: can the unit at this site be a monster?

**(A) Character-only screens (about 35 sites, no change for wide ids).** X018 promote, X022 join-force text, X023 shop
class panel and promo panel, X024 church, X025 page, X026 HQ, X027 blacksmith ("class > 72", "+= 32"), X031/X033
set-class, level-up, weapon-skill, promotion, X035 panel. They run only on force members (units 0-59), and they compare
class thresholds (31, 71, 72) that hold for classes, not monsters. They read the byte as a class and keep doing so.

**(B) Mixed: the unit may be a monster, the byte is read as a class (about 25 sites).** The tier tests `< 0x20`,
`< 0x48`, `> 31`, `> 71` in X002 (`x002_eff_level` 0x0602A7F8, `x002_class_tier`), X007 `x007_item_info`,
X013 `level` / `lv + 10 / + 20` rules (`x013.c` 1343, 1495-1498, 1978-1982), the scene libraries (`lib_town1`, `x1jasn00`,
`x1lecha`, S1/S2 `lib_scnpipe` checks of `< 0x20`). **These are the aliasing risk:** with a monster id above 255 stored
low-byte-only they would read it as a class tier. With the design in section 3 (the legacy byte stays valid) they behave as
today.

**(C) Monster-id readers that need the wide id (the real work).** About 30 sites, listed individually below.

| Site | Address | What it does with the id | Kind |
|---|---|---|---|
| `x012_monster_init` | 0x0607534C | stats row index `mid * 76`; writes +0x78 | index + write |
| X012 deploy | 0x06074BF8 | passes the slot's `s16` to the init; compares tokens 91, 95 | pass / compare |
| `x012_table_first_monster` and slot walkers | 0x06075B6C, x012.c 552-644 | compares slot id to 91 and -1 (counts placed monsters) | compare |
| X019 `x019_allies`, `x019_monsters` | 0x060A0034+ | compares +0x78 to 0xB7 / 0xBC; passes ids to the init | compare / pass |
| X019 data patches `x019_kraken_slow_a4`, `_ca` | 0x060A3F9E, 0x060A4AE6 | bytes inside the stats table at `0x060A0EB0 + 76 id + 0x3E` | data tied to row layout |
| X003 `x003_expand` (text code 0x12, p1 above 59) | 0x060398B4 | message `0x648 + +0x78` = the monster's name | index |
| X005 `x005_monster_alias` (export 39) | 0x060413FC | byte pairs at 0x06041824, 0xFF ends: monster -> sprite index | index |
| X005 `x005_monster_sheet` callers | X007 `x007_unit_sheet_load` 0x0605xxxx (x007.c 550), `x007_unit_obj_create` (x007.c 1797) | sheet = alias(id); sprite id 200 + sheet | pass |
| X007 sprite-set loader | x007.c 2388-2435 | tables 0x0605CCE0 / 0x0605CFE0 (192 x 4) by the sheet | index (by sheet) |
| X007 `x007_unit_sound` | 0x06056698, x007.c 940-960 | byte pairs 0x0605D6D4, 0xFF ends, 31 pairs; unlisted = sound 5 | compare |
| X007 `x007_action_subject` | x007.c 1522-1549 | compares to 0xB5, 0xA3, 0x9E, 0xBB, 87 | compare |
| X007 class 119 test | x007.c 475 (0x06059A48 family) | `== 119` | compare |
| X008 `x008_portrait_of` | 0x0605C374 list | the copy of X017's portrait list: s16 classes per FACE64M slot, 999 ends a group | compare |
| X017 NPC_FACES, `x017_npc_face` | 0x0608E8C8 | same list; `c = +0x78` | compare |
| X008, X011, X015, X017 monster/class name draws | `x003_text_at(+0x78 + 0x19F)` | for monsters the text code 0x12 path; `+0x19F` is the class name | index |
| X013 `U_CLASS` special cases | 26 rows | battle rules by monster id: Titan 0x6A, Dark Kraken 0xA4, 118 (0x76), 70 (0x46), 108 (0x6C), 181 (0xB5), 0x91, 0xA2, 0xA6, 0xB9, 0xBB, class 119; the boss barrier by class (145 ...) | compare |
| X013 `BONUS_LIST` (kinds 5-8) | 0x06086C98, CB8, CDC, CF8 | u8 lists of creature categories, **0 ends the list** | compare |
| X014 `x014_monster_model` | 0x06099DE0 | byte pairs 0x0609CED0, 0xFF ends: monster -> model | index |
| X014 `x014_model_of_unit` (export 73) | 0x06098AC8 | `0x2000 or model` from the record | pass |
| X014 `x014_miss_kind`, `x014_model_scale_of` | 0x06098E3C, 0x06098EE0 | lists keyed on the **model** (`| 0x2000`), not the monster id | compare (via model) |
| X014 model file / model count | 0x06098CC4, 0x06098D3C | model m -> file 0x353 + m, 210 models (X8PC700-909) | index |
| X044, X046 | x044.c 3561, x046.c 705-1110 | the debug viewers **write** +0x78 | write |
| X045 voice | x045.c 65-108 | monsters 0x70, 0x80, 0xA7, 0x9C, 0x90; models 0x203F, 0x208D-0x2090 | compare |
| Scene battle files | X1BTL306 `sc_drop_monsters[6]`, X1BTL308-313 (118, 0xB5), X1BTL321 (0xA2), X1BTL329 writes 0xA5, 0x97, S1 X1BTL111 ('F'), 112 ('U'), S1/S2 library `'_'` (0x5F), `'Z'`, `'$'`, S2 X1BTL216 `switch` on +0x78 | compare / write | compare, write |

(The scene sites are in the CSV, one per line, with the monster-id literal in `note_or_text`.)

### 1.4 The CSV

`docs/wide_monster_ids_sites.csv`, one row per site, written by `tools/decomp/monster_id_sites.py csv` from the C and
`docs/wide_monster_ids_manual.csv` (the human part: the 19 table rows and 135 overrides of a row's `reach`, `kind`,
`field_or_table` or verdict, keyed by file and line; the scan reports an override that no longer matches a line). Columns:
`disc`; `area` (engine, scene, scene library, 1ST/other); `file`; `line`; `function` (the C function; for Ghidra-style scene
code the `f_<addr>` name); `address` (the function's original address, from `ORIG()` / `LIB()` or the name);
`field_or_table` (the base variable, or for manual rows the field or table); `kind` (read as an index, compare to a
constant, copy, write, pass to a call, or "not a unit record"); `verdict` (`record` = the base is a getter's result in the
line, `record(trace)` / `record(trace2)` = traced back through one or two assignments (also a pointer saved in a stack
slot), `record (read: ...)` = settled by reading, `other` = not a record, `manual` = a table or a path with no literal
+0x78); `reach` (see 1.3); `note_or_text` (the source line, 140 characters).

**Verification of the ambiguous hits (phase 0, 14 Nov 2026).** Every `other` row is matched by a rule of the scanner (a pipe
struct slot, an `&s?s_` / `scs_` / `pds_` variable, a `pcm3_w` or `mv3_w` stream field, `MEM*` on a model or window
pointer, a `(0x61,0x78)` call, a screen coordinate `+ 120`). With the getter also recognized by its literal address
(0x602A084) and a saved stack pointer followed, **no `unresolved` row is left**: the first list's six were X1BTL308-312
(`REC(n)` / `rec[...]`, records: monster 118 and 0xB5 tests) and:

- **S1 `lib_scnpipe_s1.c` 9131 (`s1_my_bar_0605FE68`) is a record.** `iVar8 = x002_get_unit_record((int)*psVar10)` at the
  function's start (line 9074) is the only assignment on the path to the `else` branch that reads `iVar8 + 0x78`; the
  `iVar8 = 0x42` and `0x28` in between are in other branches. It is the HQ barracks' "can this unit equip it after a
  promotion" preview (class + 0x20, `x002_can_equip`, class - 0x20): a character, group (A). The scanner marks it
  `record (read: ...)`; the trace alone says "earlier assignment".
- **The scene character constants** (`'F'` 70, `'U'` 85, `'Z'` 90, `'Y'` 89, `'$'` 36, `'_'` 95) all compare record +0x78
  with Ghidra's ASCII rendering of a number; read each:

| Constant | Where | Unit | What it is |
|---|---|---|---|
| `'_'` 0x5F = 95 | S1 `lib_scnpipe_s1.c` 2319, S2 `lib_scnpipe_s2.c` 1711 (and S3 `lib_battle1.c` 186, `!= 95`) | loop from unit 0x80, HP below 1 | monster id 95, the dead-monster marker: the scene sets its flag. It is also placement token 95 ("forced side 9"): the id and the token are one reserved number |
| `'Z'` 0x5A = 90 | S1 `lib_scnpipe_s1.c` 9814 | loop from unit 0x80 | monster id 90 (spared by a "defeat them all" loop) |
| `'F'` 70, `'U'` 85 | S1 X1BTL111 440, X1BTL112 367 | units from `x012_list_targets_for` (spell 0x2C, any side) | a count of units whose byte equals it; may be a class (70 is below 0x4B) or a monster id: both are the same byte; with the legacy byte kept it behaves as today either way |
| `'Y'` 89 | S2 `lib_scnpipe_s2.c` 1780, 1805, X1BTL228 1301, 1325 | a unit argument | the same: legacy byte compare |
| `'$'` 0x24 = 36 | S2 X1STAMP 370 | unit 0x16 (22), a character | **a class**, not a monster id: group (A/B) |
| 0x49-0x4B, 0x49.. | S2 X1BTL216 670 (a `switch`) | side-7 units | monster ids, legacy byte compare |
| a u8 list | S1 `lib_scnpipe_s1.c` 4054, S2 `lib_scnpipe_s2.c` 2213, S3 `sc_drop_monsters[6]` | loop from unit 0x80 | monster ids in a scene's own list: the list widens with its scene |

  Nothing here needs a wide id: every compare reads the byte at +0x78, which stays the legacy id (3.3), so each compare keeps
  today's meaning. What phase 3's lint (4.1) must check is that these numbers are not given to a new type as a
  *neutral* legacy id.
- **The free message-id range** is section 8.4's result: ids from 0x6400 up (above the marks 0x6000-0x63FF the items use) are
  free in X003's two openings; the text banks themselves have no room for a block.

Hits written with a decimal 120 and a base named `p`, `m`, `S` (`x014.c`, `x044.c`, `x011.c`) are model and window
structures, listed as `other`.

### 1.5 What the scan cannot see, and what the binary scan closed

1. **Functions still in the original's binary: closed (14 Nov 2026).** The question was whether C-level reading misses
   a reader inside the 438 functions the scene builds keep as the disc's bytes (the plan quoted 114 S3, 99 S1, 198 S2, 27 PD).
   *The count could not be reproduced*: `scenes.py cover` on the four discs finds **8** functions with no C at all (S3 2,
   S1 0, S2 2, PD 4), and the "N kept original" lines of the build manifests (`Work/decomp_build/<disc>/scenes/*.BIN.txt`,
   different builds, packed and not) add up to 50 (S3), 125 (S1), 82 (S2), 2 (PD). Those are functions whose C exists and did
   not fit its slot, so the C scan sees their logic. **So the binary scan does not depend on that list: it walks every function
   of every scene file of the four discs** (S3 13,261, S1 8,582, S2 12,805, PD 1,792; S1, S2 and PD from the ported banks with the
   translation undone), the 2,741 functions of the engine modules and 1ST (X001-X046) and the 3,551 of the 69 effect blocks: 42,732
   functions, whether their C is linked or not. A small register tracker follows each access to a (base, offset)
   (`tools/decomp/monster_id_sites.py bin`, report `docs/wide_monster_ids_binary.txt`). Results: **no access of any size at
   +0x72 or +0x73 through a record pointer** (the getter's result or a record array's address: 0 events); the 114 other
   events that cover +0x72/+0x73 are all 4-byte accesses at offset **0x70** through object pointers (the object's callback
   word: `obj_create`'s result, X005 export 2, `actor_get` X022.28 in the scenes, `x007_unit_obj`; x005.c 1098, x007.c 687)
   and none is a byte or halfword at +0x72/+0x73; the 20 `add #114` / `add #115` that form such a pointer are the palette
   and colour buffer of the PD intro battles (X1BTLP*: halfword colour writes at `r8 + 6 ... + 126`), X1BTL308's stack frame,
   the models' polygon counters (X014 / X044 / E17 at +0x70 / +0x72), and the class rows' weapon types at +115 (X031, X033,
   X046: `w[115 + j]`, a 123-byte class row, not a unit record). The 2 + 0 + 2 + 4 functions with no C at all contain no
   `+0x78` access except one `mov #120,r5` argument (S2 X1DREAM). The tracker's limits: a pointer carried across a branch
   target or through memory is not followed; the immediates `mov/add #0x72/#0x73` and the pooled words are listed in the
   report, every `add` read in its context.
2. **EFFECT.BIN's 123 binary-by-design functions** (compiler runtime, soft float, SGL Gouraud) can't read a unit record;
   the binary scan above also covers them.
3. **Computed offsets**: a loop `for (i = 0; i < n; i++) r[i]` over a record (zero fills, copies) touches +0x78 without
   naming it. These are the zero fill in `x012_monster_init`, `x002_record_save/load` (44 words), the save/load copies;
   all are whole-record, so they preserve any byte, including a new field.
4. **Function-pointer and call-through tables** were not traced; a record pointer handed through a table to a function that
   reads +0x72 would be seen by the binary scan only as an argument-based access (tag `A`), of which none is at +0x72/+0x73.
5. **Ghidra-style scene C** names some bases as `iVarN` assigned across basic blocks; the trace follows two assignments
   within 400 lines. A `record(trace)` verdict is a strong indication, not a proof for those; the engine modules' verdicts
   were read.

---

## 2. Every table indexed by the monster id

"Index" = how the table is addressed. "Grows" = what a wide id needs. Sizes are S3's; S1 / S2 / PD have their own copies of
the same tables (`MONSTER_BANKS.md`, `SCENARIO_BANKS.md` section 13.8).

| # | Table | Location (S3) | Entry, size | Index | How it grows for wide ids |
|---|---|---|---|---|---|
| 1 | **Stats rows** (X019 file 0x1D5) | 0x060A0EB0, pointer at 0x060A0000 | 212 x 76 = 16,112 B (S3, PD); S2 191, S1 142 | `id * 76`, X012 0x0607534C | 512 rows = 38,912 B; 2048 = 155,648 B. **Does not fit** the 64 KB window (0x060A0000-0x060AFFFF; X014's model-item pool starts at 0x060B0000; X045 replaces X019 after battle start). Per-battle compact rows + a type-to-row index (section 4.3). What lies between 0x060A4DA0 and 0x060B0000 in battle is not measured *(unproven)* |
| 2 | Names | message 0x648 + id, 0x648-0x71A (211) in every X5 file's shared bank | one message each | `x003_expand` code 0x12 | **No room**: 0x71B starts the special names (TEXT_BANKS.md). New base for ids > 211, e.g. a reserved block in every bank (the banks already carry S1/S2 names per bank). Message ids are 16-bit; a free range of 2,048 is *(unproven)* |
| 3 | Map sprite alias | X005 0x06041824 | u8 pairs {id, sprite index}, 0xFF ends, 14 pairs (S3), 26-34 elsewhere | linear search, X005 0x060413FC | pairs to s16 {id, sprite} (4 B each) with a 0xFFFF end; ids >= 255 impossible today (0xFF is the end mark) |
| 4 | Sprite sheet tables | X007 0x0605CCE0 (HUD in ENEMY.CHP file 0xC3), 0x0605CFE0 (map sets, ENEMYS.CHP / ENEMYS2.CHP) | 192 x {u16 sector, u16 size/16} | by sheet = alias(id) | **by sheet index, not by id**; grows only if new looks are added (the banks already merge them: SF3X history). Sprite id = 200 + sheet, collisions above 455 *(unproven, MONSTER_BANKS.md)* |
| 5 | Combat model alias | X014 0x0609CED0 | u8 pairs, 0xFF ends, 14 (S3) | linear search, 0x06099DE0 | s16 pairs. The model number is `0x2000 or model` so models stay below 0x2000 |
| 6 | Model files | X014 0x06098D3C / 0x06098CC4 | 210 models, file = 0x353 + model, X8PC700-909 | by model | `x014_model_file` and the model end (0x06098D4C) are bank-aware in the SF3X history; for this project the disc builder appends X8PC files and the count rises |
| 7 | Model-keyed lists | X014 0x0609AEFC (miss kind, 51 ids), 0x0609AF64 (scale, 45 {key, scale}) | s16 / s32 | by the **model** (`0x2000 or model`) | no change for wide ids; change only if models widen past 0x1FFF |
| 8 | Battle music / sound by monster | X007 0x0605D6D4 | u8 pairs, 0xFF ends, 31 (S3) | linear search, 0x06056698 | s16 pairs; S1 has 79, S2 per-monster 192 bytes |
| 9 | **Portraits** | X017 0x0608E8C8 and X008 0x0605C374 (a copy; S1 in X032) | s16 classes in groups per FACE64M slot, **999 ends a group**, -1 ends the list, about 45 ids | linear | a monster id >= 999 collides with the sentinel (relevant for 2048). FACE64M slot is `0x80 or slot` = 128 slots |
| 10 | Creature categories | X013 0x06086C98 (kind 5), CB8 (6, 33 ids), CDC (7, 24), CF8 (8, 11) | u8 lists, **0 ends** | `BONUS_LIST(k)`, X013 0x06081754 | s16 lists with a -1 end; or a per-type category bitmask in the master table (section 6) |
| 11 | Other X013 lists by monster id | death1 0x06087128, ban list 0x060871C8 (S3, PD), the boss-barrier test (class 145 ...) | 0-ended u8 lists | linear | same as 10 |
| 12 | Special-case ids in code | Titan 0x6A, Dark Kraken 0xA4, 118, 70, 108, 181, 0x91, 0xA2, 0xA6, 0xB5, 0xB9, 0xBB, 0x9E, 0xA3, 119, 87 (X007, X013); X045 0x3F, 0x8D-0x90, 0x70, 0x80, 0xA7, 0x9C, 0x90; placement tokens 0x5B, 0x5F, 0xB7, 0xBC | immediates in code | compare | unchanged with a legacy byte (section 3); in the long run, flags in the master table instead of constants |
| 13 | Scene data | `sc_drop_monsters[6]` (X1BTL306), scene-local monster lists; placement slots (s16) | u8 / s16 | | the placement slot needs nothing; scene u8 lists widen with their scene |
| 14 | **X019 placement rows** (Ally Dragon 0xB7, "Monster" 0xBC) | per battle table: 52-byte rows, +10 the monster (s16) | s16 | | no change |
| 15 | Save: monster records | 60 x 0xB0 in every original save; enemy records in compact battle saves | 176 B verbatim | | no change if the id stays inside the 176 bytes (section 3) |
| 16 | The master table and per-battle banks | `data/monster_types.csv` (types to 0xFFFF), bank files `_2B0000.BIN` (SF3X history) | | | section 6 |
| 17 | Editors | Monsters tab (`tools/data/monsters.py`: `id`, 8-bit hex), battle editor (`battle_units.unit`), roster / randomizer pools, `battlerules.py` | | | widen the column kinds (`id/hex 16`) and the writers' limits |

---

## 3. Id storage options

The constraint that decides everything: **the record is 0xB0 bytes and every consumer of the record array assumes it**
(`CHAR_REC` / `MON_REC` strides in X002, 21 `0xB0` multiples, the save regions 0xC98 / 0x23F8 / 0x35D8 in the original
layout, SAVE_FORMAT.md 3). Growing the record is out.

### 3.1 Proving which record bytes are unused (not a census)

The check: every literal offset access to +0x72, +0x73, +0x7F and +0xAD in all the C above (`+ 0xNN`, `[0xNN]`, the decimal
forms, and the 16- and 32-bit accesses that cover them: halfwords at +0x72, +0x7E, +0xAC and words at +0x70, +0x7C,
+0xAC), the whole-record operations, and the save format's own tables.

| Byte | Result | Verdict |
|---|---|---|
| **+0x72, +0x73** (the halfword at +0x72) | **No read and no write anywhere in the C**: the 541 hits of the offset family 0x70/0x72/0x73/0x7C/0x7E/0x7F/0xAC/0xAD contain none at 0x72, 0x73 or a 0x70 word. The only writes are whole-record ones (the zero fill in `x012_monster_init`, `x002_record_load/save`, the save copy). SAVE_FORMAT.md's field table lists +0x72-+0x73 as "(SF3X's class shown), zero" and SF3X is not used here (no SF3X content in builds) | **free in the C** (the best choice) |
| +0x7F | **No byte read or write.** The only access that covers it is S2 `lib_scnpipe_s2.c` 5975, `(*(u32 *)(rec + 0x7C) & 0xFF00FF00) == 0x04000400`: a word read of +0x7C..+0x7F whose mask drops +0x7D and +0x7F, so +0x7F cannot affect it. Record +0x7C..+0x7E is x, height, y (X012 0x06075D0C writes +0x7C, +0x7E and "+0x7D 0"; +0x7D is the height) | free, with one masked word read to keep in mind |
| +0xAD | **Two writers, both zeroing**: `x002_force_restore` (x002.c 495, `r[0xAD] = 0`) and `sc_units_reset` (lib_scn07.c 377, `rec[0xAD] = 0`); no reader | not free: a new value would be wiped by those two (a monster's record is cleared by `sc_units_reset` in S3 battles with that library function). Usable only after changing both writers |
| +0x72/+0x73 in **all the binary** | the original images of every function of the four discs' scene files, the engine modules, 1ST and the effect blocks (42,732 functions, linked to C or not; 1.5) | **proven free**: no access of any size through a record pointer; the only accesses that cover the bytes are 4-byte words at +0x70 of objects (callback pointers) and fields of other structures (model counters, class rows, a colour buffer) |

**Proof of 14 Nov 2026 (phase 0), +0x72 and +0x73.** (1) The C: `monster_id_sites.py spare` lists every line of `decomp/**/*.c` with
0x72, 0x73, 0x7F, 114, 115 or 127 as an index or an addend on either side (`[k + 115]`, `+ 0x73`, `114 +`): 82 lines, none a
unit record at +0x72/+0x73 (56 are in the effect blocks' colour maps and ramps, 26 in the engine: X014 / X044 model counters
`MEM16(m + 114)`, X031 / X033 / X046 class-row bytes `w[115 + j]` (a 123-byte class row, the weapon types at +0x73),
`x016.c` `rec[126]` (+0x7E), text and arithmetic). The first plan's regex missed the `115 + k` form; the class-row hits
were found by the wider one and read. (2) The binary: 1.5 item 1. (3) The whole-record operations (the zero fill, the 44-word
copies, the save copies) preserve any byte. **+0x72 and +0x73 are free across all code, C and binary.**

The census said "always zero in a census": the code agrees for +0x72, +0x73 and +0x7F (no code touches them); the extra
finding is that +0xAD is cleared by two functions, so a census saw zero because they wipe it.

### 3.2 Option (a): a spare byte for the high bits

Store `id = (+0x7F << 8) | +0x78`, or a high byte at +0x73.

- **Save impact: 0 bytes.** The records are saved verbatim (176 B), so the byte rides along: original layout, every save
  10,560 B of monster records unchanged; compact layout, a battle save's enemy records unchanged (176 B each, up to 60).
  The compact layout's "enemy records without the recompute fields" optimization (22 bytes dropped per enemy, SAVE_FORMAT.md
  section 3) must keep the id bytes: one more byte per enemy at most.
- **Old saves:** the byte is 0, so ids stay as saved. No migration.
- **New saves in old builds:** the low byte is kept, so an old build sees the low 8 bits: it aliases (id 300 shows as 44).
  Not a goal (the Extension is a patch with its own builds), but note it: a wide save must not be loaded on a build
  without the patch (mitigation in section 4).
- **Cost in code:** every site of group (C) reads two bytes. Characters never touch +0x7F, so characters are unaffected.
  The weakness: **all the legacy readers (B) see only the low byte**, so a wide id aliases onto a real monster's special
  behaviour (id 300 acts like id 44).

### 3.3 Option (b): a 16-bit id field

(b1) Grow the record: rejected (above). (b2) **Put the wide id in the free halfword at +0x72 and keep +0x78 as the
"legacy byte".** This is option (a) with the halfword at +0x72 instead of a split byte:

```
REC_MON_WIDE  0x72   u16   the monster's BASE type id (section 9); 0 = "not set: use +0x78"
REC_CLASS     0x78   u8    class for characters; for monsters the LEGACY id (the alias)
MON_ID(r)    = REC_MON_WIDE ? REC_MON_WIDE : r[0x78]      (the id the look tables are keyed by: the base)
```

With variants (section 9) the id that the tables need during a battle is the **base** type's: name, sprite, model, sound,
portrait and categories belong to the base, and the stats row (the variant) is read once, at deployment, into the record's
0x4B bytes. So +0x72 holds the base id; the variant id travels in the placement slot (s16, already wide) and is used only
to find the row. A build without variants (every type its own base) is the same field with the type id in it.

- Base id below 256: +0x72 = 0 (or the id), +0x78 = the id. Nothing differs from today.
- Base id 256 and above: +0x72 = the id (up to 0xFFFF), **+0x78 = a legacy id from the master table** (`legacy_id` column): an
  existing monster id for a variant that should act like it (a stronger Titan keeps 0x6A's special case), or one
  of a few reserved "neutral" ids (above 0xD3, below 0xFF; none of the special cases, tokens, alias or sound pairs mention
  them) for a monster with no legacy behaviour.
- **Every legacy reader (group B and the compares of group C) keeps working unchanged**, with defined behaviour. Only the
  readers that need the real identity change: the stats row, the name, the sprite alias, the model alias, sound, portrait,
  categories. That is the roughly 10 table lookups of group C plus the one writer, not 182 sites.
- Save impact: the same as (a): **0 bytes**, no migration. A wide save loaded in an unpatched build runs on the legacy
  byte: the unit acts as its legacy monster: a safe degradation, not a corruption.

**Recommendation: option (b2).** It is the only storage with no id aliasing hazard, no record growth and zero save cost.
*Proven in phase 0* (3.1, 1.5): no code, C or binary, reads or writes +0x72/+0x73.

### 3.4 Save bytes by save type (all options above)

| Save | Today | Option (a) / (b2) |
|---|---|---|
| Original-layout field save (S3, Definitive one scenario) | 24,344 B, 60 monster records of 176 B inside | 24,344 B (+0) |
| Original-layout + campaign extension (SAVE_FORMAT.md 0) | 26,456 B (estimate) | 26,456 B (+0) |
| Compact layout, field save (100 characters) | 17,696 B | 17,696 B (+0): no enemy records in a field save |
| Compact battle save, worst case (60 enemies x 176) | 28,256 B | 28,256 B (+0) |
| Compact battle save, 60 enemies, "records without recompute fields" optimization | 22 B x 60 less | +1 B x 60 at most if the id's second byte is kept in a slimmed record |

Internal memory holds 29,548 B (510 blocks), and the worst battle save at 100 characters leaves 1,292 B; this plan consumes
none of it. Save version: no bump needed for (b2); a build flag byte in the header is recommended (section 4.7).

### 3.5 Where the stats live: not in the record

The wide id is only a key. The record's data come from `*(0x060A0000) + id * 76`. The stats table at 2048 x 76 bytes cannot be
in WRAM, so the table is **per battle** (the same per-bank idea as `MONSTER_BANKS.md`): a compact table of only the rows the
battle uses, with an id-to-row index. See section 4.3.

---

## 4. Risks and mitigations

For each: the risk, the planning-stage mitigation.

**4.1 Scene code that compares monster ids to constants.** The scene C names ids such as 118, 0xB5, 0xA2, 0xA5, 0x97 and the
S1/S2 char constants (`'F'`, `'U'`, `'_'`, `'Z'`, `'$'`); the engine names about 20 more (Titan, Kraken, X045's voices).
With a spare high byte (a) a wide id aliases onto one of them. *Mitigation:* storage (b2): `+0x78` is the legacy id, set
in the master table, so these compares keep their meaning; the CSV lists every one, and phase 3 adds a test that every
constant in the CSV still matches the legacy ids. The long-term cure is to move special cases to master-table flags.

**4.2 Battle saves made before the patch.** Records are verbatim, so they load unchanged (wide field 0). *Mitigation:* a
phase-8 test loads real battle saves from the user's set (108 S1, 123 S2, 108 S3) in the patched build and compares the
first frames to an unpatched run. In the other direction (a wide save in an unpatched build), put a build-capability flag
in the save header and refuse or warn (section 4.7).

**4.3 Tables in fixed overlays with no room to grow.** The stats table is the biggest: 76 B x 2048 = 152 KB against a 64 KB
window. The byte-pair tables sit in module data (X005 0x06041824, X014 0x0609CED0, X007 0x0605D6D4) and cannot grow in place.
The names stop at 0x71A. *Mitigation:*
1. Per-battle bank (the SF3X history's `bank_battle_start` mechanism and `banks.c` already exist): the bank holds only the
   rows its battle places (typically under 60, at most 4.5 KB), keyed by type id with a small sorted index; the X012 copy
   `*(0x060A0000) + mid * 76` becomes `bank_row(mid)`.
2. Alias, sound and model pairs move to the bank as s16 pairs (table 3, 5, 8) with a 0xFFFF end; the code reads them through
   `bank_*()` accessors like `bank_sound_pairs`.
3. Names: a reserved message block per bank.
4. Measure the free WRAM (0x060A4DA0 to 0x060B0000) before assuming any of it: phase 0.

**4.4 CD loading per bank.** More monsters mean more sprite sheets (ENEMY.CHP, ENEMYS.CHP) and model files (X8PC700+). A
battle that loads a bank's rows and 60 monster looks must stay within CD time and the disc budget (DISC_BUDGET.md: 540 MiB
of game data of 703 MiB). *Mitigation:* the per-bank files hold only what the battle needs; the disc builder dedupes files
by content (the project's merge already identifies 467 types in 757 records); the disc check that the Extension adds
less than the budget remainder is a builder limit shown up front (the user's rule: show limits).

**4.5 AI scripts that name monsters.** AI is by the record's AI class / word (`+0x52`, `+0x74`) and the placement's trigger
and order bytes, not by monster id (BATTLE_TABLES.md). The exceptions are the X013 rules and scene scripts of section 1.3
(group C). *Mitigation:* those are exactly the CSV's compare rows; none needs a wide id when the legacy byte holds.
Scene scripts that spawn by id use the placement table (s16), not code.

**4.6 Editors and mods.** The Monsters tab, the battle editor and the roster/randomizer use 8-bit id columns; Item Additions-
style mods may reference monster ids; the randomizer pools may name monsters. *Mitigation:* widen the column kind
(`id/hex 16`) in `tools/data/*.py` at the same phase as the engine; the master table's `sf3sync_id` (already 0x000-0xFFFF in
DATA_TABLES.md 4.1) is what every tool reads; a build check that no 8-bit field holds a type id above 255 is the guard
(section 5, phase 9).

**4.7 A wide save in an unpatched build.** *Mitigation:* a header capability byte (the compact layout's header has room,
SAVE_FORMAT.md 4); the patched build refuses to write a wide id into the original layout's header version.

**4.8 Sentinels.** 0xFF ends byte pairs, 0 ends category lists, 999 ends a portrait group, -1 ends lists. *Mitigation:* the
tables are rewritten in s16 with 0xFFFF / -1 ends and ids below 0x7FFF; a lint over the master table refuses ids that collide
with the tokens 91, 95, 0xB7, 0xBC (reserved, never a type id).

**4.9 Special-case compares hidden in scene data or binary.** The unscanned residue (1.5). *Mitigation:* phase 0 scans
the binary and fails the plan if a function reads +0x72/+0x73.

**4.10 Switch-off drift.** A change that is not byte-identical with the switch off (the project's rule). *Mitigation:*
every site goes through a macro that expands to the original expression with the switch off; funcdiff against the
original is the gate of every phase.

**4.11 Hot paths.** `MON_ID(r)` adds a halfword read per use in X013's rules. Negligible in the battle rules *(unproven; check
with `tickbench` if a function crosses its fit budget; X007 is already tight at 40 spare bytes before its data island:
SCENARIO_BANKS.md 13.8.1)*. *Mitigation:* the accessors for the table lookups sit in the bank layer (`banks.c`), not in X007.

**4.12 The scratch record.** Unit 127 is the scratch (copied with the 44-word loop), so the wide field copies along. OK.
But "a character who fights as an enemy keeps their own character record" (+0x72 is zero there). OK.

---

## 5. Phased build plan

Every phase sits behind **`OPT_WIDE_MONSTER_IDS`** (build switch, default 0, in `decomp/include/options.h`, tested through
`option_index.py`). Each is small, testable and revertible: a revert is `git revert` of the phase's commit; the switch off
stays byte-identical in every phase. The Extension is turned on by the plan (EXTENSIONS.md Part 1, step 7; catalog:
`needs_extensions` from the mods that add monsters, `auto.adds: ["monsters"]`).

| # | Phase | Work | Tests (gate) |
|---|---|---|---|
| 0 | **Close the unknowns (no game code): DONE 14 Nov 2026** | binary scan of every scene function of the four discs (the 438 "left original" could not be reproduced: 8 have no C, so the scan takes all 42,732 functions) and of the engine, 1ST and the effects for +0x72/+0x73/+0x7F; the unproven sites; free WRAM above X019 measured in battle states; free message ids; the 255 sentinel users; sprite-id range; the CSV frozen and the scan a committed tool | none game-side. Result: **+0x72/+0x73 proven free across all code** (3.1, 1.5); S1 9131 and the scene constants read (1.4); the window above X019's rows is **not free in battle** (section 8.2: non-zero to its end in the three battle states, X019 and X045 not at 0x060A0000), so rows come from a per-battle bank, not a resident table; message ids 0x6400 up are free (8.4); the sprite-id ceiling is 455, i.e. 256 looks (8.3); the sentinels are listed (8.5) |
| 1 | **Header and accessors: DONE 14 Nov 2026** | `decomp/include/registry_monsters.h` (hand-written, included by `sf3.h`, so every file sees it; the switch `OPT_WIDE_MONSTER_IDS` in `options.h`, default 0, in no preset): `REC_MON_WIDE 0x72`, `MON_ID(r)` (the base type's id; with the switch off exactly `r[0x78]`), `MON_LEGACY(r)`, `MON_WIDE(r)`, `MON_COUNT` (212 or 1024), the placement tokens. Nothing converted yet (phase 2) | `tools/decomp/wide_ids_probe.py`: with the switch off MON_ID / MON_LEGACY compile to the instructions of `r[0x78]` (also inside a compare); in sh2emu on 7 sample records switch on reads the halfword (up to 0xFFFF) and falls back to the legacy byte, switch off ignores it. **Byte-identical, switch off, before and after the header and the include** (a baseline built first on the same tree): the 34 hybrid modules (default build, overflow area), the 23 that build packed, the 69 effect blocks, and all 552 scene files of the four discs (S3 169, S1 159, S2 196, PD 28): 0 files differ (the `.txt` reports differ only in their output path). Not run: funcdiff / lockstep, which compare behaviour of changed code: no code changed, the images are the same bytes |
| 2 | **Convert the group-C sites to accessors: DONE 15 Nov 2026** (compare rows to `MON_LEGACY`, lookups to `MON_ID`) | the CSV's group C only; group A and B untouched | funcdiff switch-off identical (all of X003, X005, X007, X008, X013, X014, X017, X019, X045, scene libs); lockstep (`emu/lockstep.py`, `scene_lockstep.py --freeze-rng`) on the debug and story battle states: identical. **Result (15 Nov 2026): 54 lines converted, switch off, byte-identical.** Engine 35: X003 1 (`x003_expand` name, `MON_ID`), X007 9 (sheet load, obj create, sound: `MON_ID`; class 119 and the five `x007_action_subject` compares: `MON_LEGACY`), X008 2 (face list, name draw: `MON_ID`), X011 2, X015 1, X017 5 (name draws, page head, `x017_npc_face`: `MON_ID`), X013 9 (eight compares to a fixed id: `MON_LEGACY`; the `BONUS_LIST` match: `MON_ID`), X014 1 and X044 1 (`x0nn_model_of_unit` lookup: `MON_ID`), X019 2 (0xB7, 0xBC: `MON_LEGACY`), X045 2 (voice ids: `MON_LEGACY`). Scene C 19: S3 `lib_battle1` (`sc_monsters_drop`), `lib_scnpipe` 4535, `x1btl308-312` (118 / 0xB5); S1 `lib_scnpipe_s1` 3 and `x1btl111`/`112`; S2 `lib_scnpipe_s2` 4, `x1btl216`, `x1btl228` 2: `MON_LEGACY` (Ghidra style: `MON_LEGACY((char *)iVar)`, the load keeps its type). **Proof:** a baseline built first on the same tree, then the converted tree: the 34 hybrid modules (default build) and the 23 that build packed (the baseline's own failures, 1ST's default slot and 12 packing problems, are the same), and all 552 scene files of the four discs (S3 169, S1 159, S2 196, PD 28): 1,192 files (code, `.ovl`) byte-identical, so funcdiff and lockstep (which compare changed code) were not run. Not converted, with why: group A and B (the class-tier tests; the `x007_item_info` / `x008_item_info` name draws and `U_CLASS` copies stay, they are the promotion preview and class-tier code); the writers (`x012_monster_init`, X044/X046 `+0x78 =`: phase 3); the tables and their readers' data (phase 4 and 5); S2 `x1stamp` 370 (`'$'` is a class). With the switch on, `MON_ID(x)` evaluated a getter call's argument up to three times (pure getters); phase 3 made it an inline function (once). The CSV (`docs/wide_monster_ids_sites.csv`) has a `status` column; its manual overrides were re-keyed after the engine source's lines had moved (53 rows). |
| 3 | **Writer: DONE 15 Nov 2026** | `x012_monster_init`: with the switch on writes +0x72 and the legacy byte from the master table; X044/X046 viewers | switch-on unit test: id 40 and id 300 produce the right record bytes; battle run of S3 battle 301 (a mixed monster list) with the switch on and ids < 256: identical to off (bootstep, capture the first 600 frames). **Result:** `MON_SET_ID(r, id)` (registry_monsters.h; off: exactly `r[0x78] = id`) writes +0x72 = the id and +0x78 = the id below 256, else the neutral legacy id 0xFE (`MON_LEGACY_NEUTRAL`, a stub until the master table's `legacy_id` exists); in `x012_monster_init`, X044's viewer (`x044_select`) and X046's two test units. With the switch on an id of 256 and above gets no stats row until the bank (phase 4): the row stays 0 (ids below 256 copy as today). **`MON_ID` is now an inline function with the switch on** (the argument is evaluated once: a getter call compiles to one call, checked; switch off stays the macro `r[0x78]`). **Gate:** switch off, X012, X019, X044 and X046 byte-identical to a baseline built first (code and `.ovl`); `tools/decomp/wide_ids_writer_test.py` (sh2emu, the module's init on a fake row table): id 40 -> +0x72 0x28, +0x78 0x28, its row copied; id 300 -> +0x72 0x12C, +0x78 0xFE, no row; 0, 211, 255 likewise, switch off +0x72 stays 0; `tools/decomp/wide_ids_battle_test.py` (emu/lockstep.py `--auto --freeze-rng`, `sc4_load.state` = S3 battle 301 from the load, 600 frames, +0x72/+0x73 of the records left out of the comparison): logic identical (17 logic states in order, equal on 593 of 600 frames, as the C module's timing is), 6 monster records had +0x72 set in the switch-on run and none in the original's. |
| 4 | **Per-battle stats bank: DONE 15 Nov 2026** | `x012_monster_init` reads the row of type `mid` from the battle's bank (`mon_bank_row`, `registry_monsters.h`) instead of `*(0x060A0000) + mid x 76`; the base type id (+0x72) and the legacy byte (+0x78) come from the same row (no row: stats 0, phase 3's writer); the Kraken Slow patches moved into the bank (`x019.c` leaves its `DATA_AT` out with the switch on). **Format (one for both routes, `tools/data/monsters.py`: `bank_rows`, `bank_bytes`, `bank_file`, `parse_bank`, CLI `monsters.py bank`):** a battle's bank is `'MBNK'`, u16 version 1, u16 count, u16 row size (84), u16 index offset (16), u16 rows offset, u16 0; the index (`count` x {u16 type_id, u16 row}) sorted by type_id (a binary search); rows in the given order, 84 bytes: u16 type_id, u8 legacy_id, u8 0, u16 flags, u16 base_id, the 76-byte stats row (all 76 bytes of the master table's resolved row). Later phases append columns and raise the row size. **The bank file** (the disc builder's `_MBANK.BIN`, file id 1186 = S3's 1,184 files + 2, `MON_BANK_FILE`, overridable) is 128 slots of 0x2000 bytes, slot n = battle number n (GS +24; the battle flags are 0x380-0x3FF); a slot holds up to 92 rows, a battle needs at most 60. **Load path (no new hook site):** `x012_battle_deploy` (X012 export 8, called by X007 `x007_battle` only on a fresh battle, right after X019's load) first calls `mon_bank_load(battle)`: 1ST's partial file read (0x06012510, `s1st_load_at`) of the slot to `*(0x060A0000)` = 0x060A0EB0, X019's rows' place (its code and first word stay); a battle number of 128 or more empties the bank. **Code review, 15 Nov 2026:** `mon_bank_load` first reads the slot's first sector into the look block's place and checks `'MBNK'` and version 1 (`MON_BANK_VERSION`), then (16 Nov 2026) waits until GFS is done with that read before it reads the slot (`mon_file_idle`; without it the second read never completes: section 5, "Two reads of one file"); a slot that is no bank (a disc built without it, `MON_BANK_FILE` another file) or a battle of 128 or more leaves X019's own rows where they are and the look and name blocks empty, and `x012_monster_init` then reads the original row (ids below 212; a wide id gets stats 0). A compile-time `_Static_assert` keeps the look block below the name block and the name block (`MON_NAME_MAX`) below SGL's matrix stack (0x060F9DA8). **RAM:** nothing new: the slot (8 KB read, 5.3 KB used at 60 rows) lies inside X019's 16,112-byte rows area, so nothing above 0x060A4DA0 is touched; the bank dies with X019 when X045 replaces it, as the rows did (a late `x012_monster_init` finds no magic and leaves the stats 0: nothing is written). The 1.2 KB of per-battle tables that must outlive X045 (aliases, sounds, names) are phases 5-6, not this bank. **Writer rules:** legacy_id = the type's id on the bank's scenario disc (the first of several), else the type id below 256, else 0xFE; base_id = the type (variants later); `--kraken-slow` = OPT_FIX_KRAKEN_SLOW's 20 / 20 on the types that are a Kraken part on any disc. **Gate, switch off:** X012 and X019 (default build with its overflow, `--pack`, and X019 with FIX_KRAKEN_SLOW) and X044/X046 byte-identical to a baseline built first (code and `.ovl`); the header's added text is inside the switch-on branch, so no other file's source changes (funcdiff and lockstep have nothing to compare). **Gate, switch on:** `tools/decomp/wide_ids_bank_test.py` (sh2emu, the original module's init on each disc's own rows against the switch-on module's on the bank from the master table, all 0xB0 bytes of the record, +0x72 aside): S3 212 of 212 equal; PD 212 of 212 equal (13 ids belong to a type the PD numbers several times, legacy byte aside); S2 189 of 191 equal, 0x56 differs in four bytes (spell ids: the master holds the project's numbering) and 0xA9 Tybalt cannot be packed (the master's special1 is 0x100, a record byte holds 255); S1 139 of 142 equal, 0x51, 0x75, 0x7A differ in the weapon word (the project's item numbering); S3's Kraken parts equal the patched X019's rows; ids 300, 1000, 0xFFFF get their row, +0x72 and the neutral legacy byte; a type not in the bank leaves stats 0; a 92-row bank found by the binary search; `wide_ids_writer_test.py` (phase 3's) now feeds a bank. Battle: `wide_ids_battle_test.py` on S3 battle 301 (`sc4_load.state`, 600 frames, --auto --freeze-rng) on a test disc whose VOICEEG.DAT (file 448, unused there) holds the bank file (`MON_BANK_FILE` 448 for that build only; build_disc `--no-repack`, every file in place): logic identical, 17 states in order, the six monsters' records have +0x72 set, equal on 472 of 600 frames (the bank's read adds frames; phase 3 593). **Gaps found:** (1) the master has no `legacy_id` / `base_id` / `flags` columns yet: legacy = the disc id, base = the type (the variants decision); a type the discs number several times (PD 4 types, S2 2) keeps only the first id as legacy, so the original ids' special cases would only hold for it; (2) a battle that takes stored allies (X019 'Ally Dragon' spots, the flag bytes 0xE80+) or makes monsters later must have those types in its bank: the builder's list for a battle is its battle file's placements plus the dragons; (3) the file id and the 128 slots are for a disc with S3's own directory: under OPT_SCENARIO_BANKS the bank file's id and the slot offsets come from the scenario bank's swap list (not wired); (4) S2's Tybalt cannot be a record row until its special id fits a byte (master value 0x100). |
| 5 | **Pair tables to look columns: DONE 15 Nov 2026** (the block's place decided 15 Nov, below) | The pair tables and lists become **columns of the bank row**, so no list has an end mark: the sentinels (0xFF, 0, 999, -1) cannot meet a type id (8.5). **Bank format** (same `MBNK` v1; the header's row size is now **104**: phase 4's 84 + 20): `+84 u16 name_msg, +86 u16 sprite_sheet, +88 u16 hud_figure, +90 u16 model, +92 u16 categories (bit k = X013's list 5 + k), +94 u8 sound, +95 u8 portrait (the FACE64M slot, 0xFF none), +96 s32 scale, +100 u8 miss_kind`; a column the writer could not derive holds UNSET (0xFFFF; 0xFF; scale 0) and the engine reads its own table for that column. A slot holds 75 rows (was 92). **Writer** (`tools/data/monsters.py`: `type_look`, `disc_tables`, `LOOK_*`; `bank_bytes` and `parse_bank` carry the columns; phase 4's tests unchanged): from each disc's own tables with the engine's first-match semantics, for the type's id on the bank's scenario disc (else S3, PD, S2, S1): sprite_sheet / hud_figure = X005's alias pairs (S3, PD; the HUD table is indexed by the same value), model = X014's pairs (S3, PD), sound = X007's pairs (S3, PD; 5 when not listed) or its per-id bytes (S1, S2), portrait = the group number of X017's list (`art.MONSTER_PORTRAITS`: all four discs), categories = the **master's** `creature_*` columns, name_msg = 0x648 + the S3 id (phase 6 moves the names; unused now), **derived in the writer** because the master has no column: scale and miss_kind from the model through S3's X014 lists (0x0609AF64, 0x0609AEFC, the four remaps, models 0x203F / 0x2041 / 0x203B = 2), sound and portrait for every disc. Not derived (UNSET, the S3 engine's tables then answer by the type id): S1 and S2 sprite and model where the master has none (222 rows), the category lists of S1 / S2. **Engine** (`registry_monsters.h`, switch on only): `mon_look_load` (inside `mon_bank_load`, so at the deploy) copies the columns of up to 75 types (`MON_LOOK_MAX`, = the writer's `BANK_ROWS_MAX`; 64 until the 15 Nov code review, which dropped the look rows of a bank's 65th-75th type silently; 8 + 75 x 20 = 1,508 B of the block's 1,536) into a **resident block** `MON_LOOK_ADDR` ('MLOK', count, 20-byte `MonLook` rows sorted by base id), because X045 replaces X019's rows and the looks are read all through the battle; accessors `mon_look_sprite / _hud / _model / _sound / _portrait / _cat / _row / _of_model`. Sites: X005 `x005_monster_alias`, X014 `x014_monster_model` (the model alias), `x014_miss_kind`, `x014_model_scale_of` (a monster model 0x2000-0x3FFF: the row that uses the model; the model-keyed lists stay for the rest), X007 `x007_unit_sound` and the HUD sheet in `x007_unit_sheet_load`, X008 `x008_portrait_of`, X017 `x017_npc_face` (no 999 groups, no -1 end), X013 `x013_equip_bonus` (category bits; no 0-ended lists). A type with no row reads the original tables exactly as with the switch off. **The resident block's place: DECIDED 15 Nov 2026, `MON_LOOK_ADDR` = 0x060F9000-0x060F9600** (1,288 B used, 1,536 B kept; one macro in `registry_monsters.h`, inside the switch-on code, so a switch-off build is byte-identical: X005, X008, X012, X013, X017 rebuilt with the old and the new header, same `.BIN` and `.ovl`). The first guess, 0x060F1000, was **wrong**: it lies in the draw-job queue's room (SGL's queue starts at 0x060EE228, is unbounded, and a normal S3 JP battle writes to 0x060F30F0 within 6,000 frames; the 151-battle survey of 26 Oct, ENGINE_NOTES 'Every battle', peaked at 0x060F55F8, S3 battle 3), and it was zero in battle 301 only because that battle's queue is short. **What owns 0x060F9000:** the slack between 1ST's boot module X001 (0x060F6000-0x060F66E8) and SGL's matrix stack (base 0x060F9DA8, 1ST variable 0x060214A8 in S2, S3, PD; the stack grows up: the lowest write ever seen is 0x060F9DA8). Nothing is loaded there; 1ST's stack marks (0x19670704 every 256 bytes from 0x060F7000, written once at boot, read only from 0x060FA000 up by the debug stack check) are its only content (the copy overwrites 6 of them: harmless). The highest the queue is known to reach is 0x060F6E40 (the cutscene X1DESU02, field), so the block is 8 KB above that and 14 KB above any battle. **Evidence.** (1) *Write watch* (`tools/decomp/look_addr_watch.py`: the tracing core with the write log, `P:/sf3-toolchain/beetle-saturn-writes`; every write by either SH-2, an SH-2 DMA channel, the SCU DMA and DSP into 0x060F5000-0x060F9DA8, every frame; the control run over 0x060F0000 up shows the queue's writes, so the watch sees what it should): **S3 V25.1, the four real battle states (4, 5, 6, 9), AI on, spell sets cycled, monsters' HP x4: 24,000 frames, 18 combat scenes, 0 writes into 0x060F6700-0x060F9DA8**; S3 JP battle state, 6,000 frames, 9 combat scenes, 0 writes (queue peak 0x060F30F0); S2 (T24 disc, original engine, pad-mashing, no AI hook there: no combat scene was reached) 25 battle states, 62,500 frames, 0 writes (queue peak 0x060F45B8); S1 (USA, original engine, pad-mashing; its SGL layout differs: queue 0x060F1828, matrix stack 0x060FD3A8) 3 battle states, 7,500 frames, 0 writes into 0x060F6700-0x060FD000. (2) *Zero corpus* (`tools/decomp/look_addr_scan.py`, the state files alone; a battle is a state with X012 and X014 resident, stack marks not counted): 0x060F9000-0x060F9600 is zero in **all** battle states of S1 USA 748, S1 JP 33, S2 T24 302, S2 JP 114 and the clean S3 states (V25.1 4, 5, 6, 9; S3 JP 1); 0x060F7600-0x060F9D00 is zero in all of them on every disc. The S3 states `state`, `state1`, `state3` (V25.1) and JP `state9` hold SF3X's work-RAM code at 0x060F9300 (0x060F8840-0x060F9CF4) and are not counted (SF3X images are test references only; the `0x060F8CC0` of the V25.1 X011/X021 export in MODULES.md is that SF3X block, not the translation). **Tests re-run with the new address:** `wide_ids_look_test.py` (now reads the address from the header; seven switch-on modules rebuilt): S3 212 of 212, PD 203, S2 189, S1 142, wide ids ok, all as before; `wide_ids_look_battle_test.py` (S3 battle 301, 600 frames, `--auto --freeze-rng`): logic identical, 17 states in order, equal on 465 of 600 frames, +0x72 set on 6 monsters, as before. **Not proven here:** a Premium Disc battle (the one PD state is a town; the PD engine has the same buffer table as S3: queue 0x060EE228, matrix stack 0x060F9DA8; a native PD battle could not be started from it), and S1/S2 combat scenes on the original engines (the phase 5 code runs on the S3 engine, where S1/S2/PD battles play in the unified image; the S3-engine write watch covers its combat scenes). **Ranked alternatives, not used:** X003's relinked slack is full (1,568 B, item text); X012 (8,676 B free when packed) is replaced by X022 (same base 0x06070000) in combat scenes and by the overlays at 0x06078000, so it is not resident for the whole battle; the zero run 0x060F0E2C-0x060F5F80 is the queue's room. Moving the block below 0x060F7000 needs the watch again. **Gate, switch off:** X005, X007, X008, X012, X013, X014, X017, X032, X019 default builds (code and `.ovl`) and the six packed builds (X005 and X014 do not pack at the baseline either) byte-identical to a baseline built first (the `.txt` reports differ only in their output path); funcdiff and lockstep have nothing to compare. **Gate, switch on:** `tools/decomp/wide_ids_look_test.py` (sh2emu, the switch-on module functions on a block that the switch-on `mon_look_load` filled from the writer's bank): **S3 212 of 212 ids give the same 12 lookups** (sprite, model, `x014_model_of_unit`, miss kind, scale, sound, both portrait functions, the four category kinds of `x013_equip_bonus`) as the ORIGINAL binaries from the disc, in banks of at most 60 types; the switch-on functions with no block: 212 of 212 equal the original; PD 203 of 203, S2 189 of 189, S1 142 of 142 equal the disc's own tables (sprite and model PD only, categories PD only; the ids that are a second id of a type the disc numbers several times, PD 9 and S2 2, keep the first id's looks: phase 4's gap 1); types 255, 300, 999, 1000, 1023, 0xFFFF and 0x7FFF with looks of their own read their own row. Phase 4's `wide_ids_bank_test.py` and `wide_ids_writer_test.py` pass on the 104-byte rows. **Battle:** `tools/decomp/wide_ids_look_battle_test.py` (lockstep with seven switch-on modules installed, as `wide_ids_battle_test.py`; the bank in VOICEEG.DAT of a test disc, file 448, `MON_BANK_FILE` 448 for that build only): S3 battle 301, 600 frames, `--auto --freeze-rng`: logic identical, 17 states in order, equal on 465 of 600 frames, the six monsters' records have +0x72 set, the block ('MLOK', 2 types) stays in RAM from the deploy on. (The test disc's file must not be larger than VOICEEG.DAT: a moved file leaves the state's GFS directory stale.) |
| 6 | **Names: DONE 15 Nov 2026** (engine f879668; tests and writer follow it) | `x003_expand` code 0x12 uses `MON_NAME_MSG(id)` (0x648 + id below 212, the mark 0x6400 + id from 212 up) | **Engine** (`registry_monsters.h`, switch on only): `MON_NAME_MSG`, `MON_NAME_IS`; X003's `x003_open` and `x003_open2` answer a mark 0x6400-0x67FF (ids to 1023) with the ADDRESS of the name's u16 codes in a resident **name block** at `MON_NAME_ADDR` 0x060F9600 (the raw-stream path the item marks use: `x003_code` / `x003_code2` read a stream address >= 0x06000000 as codes; `X003_RAW_TEXT` is now `OPT_SCENARIO_BANKS \|\| OPT_WIDE_MONSTER_IDS`). Block: `{u32 'MNAM', u16 count, u16 0 (the empty text, what an unnamed id returns)}` then up to 48 entries of 36 bytes `{u16 id, u16 0, u16 codes[16]}` (15 characters and the 0): 0x060F9600-0x060F9CC8, in the zero run 0x060F7600-0x060F9D00 of every battle state (phase 5's scan) and below SGL's matrix stack, next to the look block. The bank carries them: header +14 (0 in phase 4/5) is the names section's offset, there `{u16 count, u16 0}` and the same 36-byte entries; `mon_bank_load` fills the block with the look block (`mon_name_load`). The item marks' test is now a range test (`ITEM_MARK` in x003.c: `msg - 0x6000 < 0x400` with the Extension on, `msg >= 0x6000` off). X046's viewer row (`x046_show_monster`) uses `MON_NAME_MSG` too. The bank's `name_msg` column is 0x6400 + id for a named type from 212 up (the engine computes the message from the id, the column is informational). **Writer** (`tools/data/monsters.py`): `bank_bytes(rows, names)` (names {type id from 212: text with {XXXX} escapes, or codes}, at most 48 per battle, at most 15 characters), `parse_names`, `name_codes`; a 60-type battle with all 48 names would pass the 8 KB slot (6,496 + 1,736 bytes: `bank_file` refuses it). **Gate, switch off:** X003 and X046 default builds (code and `.ovl`) byte-identical to a baseline built first; X003 built with `SCENARIO_BANKS` only (a stub `banks_map.h`) byte-identical to the pre-change source; the packed X003 does not build at the baseline either (finds no place). **Gate, switch on:** `tools/decomp/wide_ids_name_test.py` (sh2emu, a real S3 battle text bank X5BTL304 at 0x00200000, the ORIGINAL X003 from the disc against the switch-on X003): **212 of 212** names of ids 0-211 equal the original's (x003_msg_to 0x648 + id); with a bank's names section loaded by the switch-on `mon_name_load`, ids 212, 255, 300, 999, 1023 read their planted names, an unnamed id is the empty text, ids below 212 are unchanged; `x003_expand` with a planted raw message {0x12} and a record at ids 0, 5, 150, 211 prints the original string, at 300 and 999 the planted name, and a record with +0x72 empty reads +0x78 as before; the first reader (`x003_open` + `x003_code`) answers a mark; with `SCENARIO_BANKS` + the Extension a planted item table gives the same texts as without (marks 0x6000 + id, 0x6200 + id, S3 ids to S3's messages, 0x63FF empty) and 0x6400 up are names. **What is missing for names in a build** (not done, and not a large pipeline): (1) a source of the new names: the master table (Work/data/merged/monster_types.csv) has a `name` column but the builder does not yet pass `names` to `bank_bytes` (the other agent's `banks_build.py` calls it; one argument: {type id: name} for the types of ids 212 up that a battle uses, text in the project's encoding, i.e. ASCII or {XXXX} codes); (2) a battle with more than 48 new names, or names longer than 15 characters, is refused; (3) a name outside the battle bank (the Bestiary, a roster screen, a scene's text with code 0x12 outside a battle) finds no block (the block is filled at a battle's deploy only, so it shows the empty text): those need the same section loaded when they open, a later decision. Untested: a battle on a real disc with the new names (the sh2emu gate covers the functions, not a played battle). |
| 7 | **Graphics growth** | new sprite sheets and model files appended by the disc builder; the sheet and model tables read from the bank; collisions above sprite id 455 checked | one new monster (a recolor of an existing look) end to end; the disc-budget check |
| 8 | **Saves** | header capability byte; battle save round trip; old-save load | save an original S3 battle save, load it patched; patched wide save, reload; the compact layout when the roster Extension is on; compare the first frames after load |
| 9 | **Editors, builder, catalog** | widen tool columns; the plan's auto Extension wiring and limits text; `BUILDER_GUIDE.md` / DATA_TABLES.md updated | builder tests; round trip of the monsters table through `tools/data/monsters.py`; a build with 600 monsters |
| 10 | **Whole-game tests** | the matrix in `docs/TEST_BATTLES.csv`: every battle's first 600 frames, switch on with only legacy ids vs off (identical); then a build with wide ids in the battles that use them | `scene_lockstep`, headless battle runs, `test_states`; the user's real-play states stay the headline (synthetic states labelled) |

**The blocks moved (17 Nov 2026; `docs/RAM_SLACK.md`):** phase 5's look block and phase 6's name block now live at
**0x060FD540-0x060FDB3F** (`MON_LOOK_ADDR`, 1,536 B for the 1,508 used) and **0x060FDB40-0x060FE207** (`MON_NAME_ADDR`,
1,736 B), above X005's object pool, after the Magic Range Display's block (0x060FC500) and the Extended specials block
(0x060FC740). Their place of 15 Nov (0x060F9000-0x060F9CC7, below SGL's matrix stack) is the draw-job queue's space: the
original lets the queue (from 0x060EE228, unbounded) grow up to the matrix stack, and in Definitive S2's battle 77 a port
error made one frame draw the map four times over (a victory-cutscene task calling S3's say_at, which waits frames from
inside the task pass: `ENGINE_NOTES.md` "The draw-job queue overflows in a battle cutscene"), the queue running to
0x060FD894. The phase 5 evidence below (zero runs, write watches) was right about ordinary play and wrong about the space's
owner. `registry_monsters.h` checks the new ranges at compile time (after the specials block, the name block ending by
0x060FE208, 2.6 KB below the master stack's deepest word seen); the tests read both addresses from the header.
`mon_bank_load`'s first read (the bank slot's first 2,048 B into the look block's place, to check the magic) covers the
look block and the name block's first 512 B, both rewritten right after: it stays inside the two blocks. (Seen on the way:
`MON_BANK_FILE` 1186 is the S3 builder's `_MBANK.BIN`, but the scenario layer's `_BANKL.BIN` in the Definitive S1 / S2
images, where `banks_build.py` passes no other id: with this switch on there the magic would not match and both blocks
would stay empty, the original tables answering. Fixed the same day: below.)

**The bank's own file in the Definitive S1 / S2 images (17 Nov 2026).** `tools/decomp/banks_build.py` gives the monster bank
its own id there, as the specials block got 1200: `MBANK_ID` = 1201 (`SPBK_ID` + 1, the same in both images, so S1's and
S2's switch-on builds stay one set), `_MBANK.BIN`. With the switch on:
- every stage is built with `-DMON_BANK_FILE=1201` (`set_opt_flags`: in the run's flags and every stage's stamp);
- `plan` keeps 1201 for it (the port's files skip it, as they skip 1200; neither switch moves another file's id) and counts
  it among the files the switches add (S1 then takes S3's text places too, `reuse_more`);
- `banks` writes it (`mbank_file`): `tools/data/monsters.py`'s bank file, a slot per battle number, for the scenario's
  battle rows (`scenes.json`: the row's third column the battle, its note the battle file); a battle's types are the
  monster ids its file places (`battle_units.csv` of the merged tables; the guest and override marks 0xFFFE / 0xFFFD left
  out), for S2's battles 71-76 also the two monsters S2's X012 swaps in by battle id (`port_scenes.py` monster_swaps, read
  from the player's S2 disc); `FIX_KRAKEN_SLOW`'s 20 / 20 with that switch. **A row's key is the battle file's own id**
  (its placement: S1 and S2's battle files keep their disc's numbering, and `x012_monster_init` looks the row up by the
  placement's id), its legacy byte that id too, its base id the master table's type (which the look and name blocks and
  record +0x72 use). A battle whose file the merged tables don't list gets no slot (zeros: no magic, so X019's own rows
  and the original tables answer, as with the switch off): none today, S2's battle rows give 39 battles (41-79, 282
  rows; their stats equal S2's own records but the known four: the two Kraken parts' Slow and Support with
  `FIX_KRAKEN_SLOW`, 0x56's spells and Tybalt's specials in the project's numbering, phase 4's gaps), S1's 36;
- `image` puts the file at 1201 (the report line names it).
The PD Standalone has no such file yet: `set_opt_flags` stops a PD run with the switch on (its 1186 is the layer too).
Directory entries (the plan, with the Definitive set): S2 1,507 with neither Extension, 1,508 with one, 1,509 with both, of
the 1,536 `high1st` keeps (27 spare); S1 1,554 with one, 1,555 with both, of 1,621 (66 spare). Switch off: nothing changes
(no flag, no file, the same ids).
Checks (17 Nov 2026): X012 built with the switch, `EXTENDED_SPECIALS`, `FIX_KRAKEN_SLOW` and `-DMON_BANK_FILE=1201` differs
from the same build without the define in one word, 0x06079CD0 0x04A2 -> 0x04B1 (`mon_bank_load`'s file id);
`wide_ids_bank_test.py`, `wide_ids_writer_test.py`, `wide_ids_look_test.py` (X003, X005, X007, X008, X012, X013, X014, X017
so built) and `wide_ids_name_test.py` (its item marks on the relinked X003 of a Definitive S2 run with the switch) all as
expected, as before. **Room:** with the switch and `EXTENDED_SPECIALS` together (alone or with the Definitive set) X003
does not relink in the S1/S2 images: `x003_window_colours` (0x06036B40, 500 bytes) finds no free part before 0x0603A684,
where the scenarios' item text is kept (`banks_build.py` relink's ROOM), so `image` refuses those switches; with this switch
alone X003's code ends at 0x0603A474 and all 34 modules relink. **Made to fit (17 Nov 2026, late):** X003's two message
openings (`x003_open`, `x003_open2`) each held the three mark look-ups inline (a wide id's name `mon_name_open`, a
special's `spec_name_open`, an item's `BANK_ITEM_OPEN`: 296 and 276 bytes of C for slots of 108 and 96); in the
scenarios' images with this switch (`X003_MARKS_SHARED`: `OPT_SCENARIO_BANKS && OPT_WIDE_MONSTER_IDS`) both ask one
helper, `x003_mark_at` (HELPER 0x06037160, the dead tail of `x003_window_open`'s slot: its C is 348 of 804 bytes), which
returns the text's address or 0 and hands back the message an S3 item mark turns into. Any other build is unchanged
(the three files preprocessed from HEAD and from the change: the same tokens with no switch, the Definitive preset and
every switch but SCENARIO_BANKS). The relink's room checks stay as they were. With the Definitive Standalone S2's 53
switches and this one X003's code ends at 0x0603A59C, 232 bytes before the items' text (S1's the same), and all 34
modules relink in both; `wide_ids_name_test.py` with X003 built with this switch and, for the marks, with
SCENARIO_BANKS, this switch and EXTENDED_SPECIALS (the shared path): all as expected. (`banks_build.py new modules --opt` now also lets through a module whose
HELPER's host the packed build keeps original, X012 with the scenario layer's rules and the Definitive set: the relink
builds it, as it does the modules whose switch code doesn't fit their packed places. And `banks` stopped Definitive S2
with this switch and `FIX_KRAKEN_SLOW` (the standalone's): its check of the relinked X019 expected S3's rows with the
Kraken patch, which x019.c leaves out with this switch (the bank's rows carry it); the check now expects them without.)
**The S1 / S2 looks (17 Nov 2026, late).** The first images with the pair then faulted at the first monster's turn
(Definitive S2's battle 201, S1's battle 1; X005's sheet registration of 0x002E8000 from `x007_unit_sprite_reload`,
an address error): the bank's look rows took their sprite, HUD and model columns from the master table, which has
none for an S1/S2-only type (0xFFFF: S2's Masked Monk 0x50, base 0x11F), so `x007_unit_sheet_load` fell back on
`x005_monster_sheet(MON_ID)`, the bank's alias pairs searched by the base id (0x11F, no pair: the id itself), and read
the HUD figure from row 0x11F of a 192-row table. The bank's own tables are keyed by the scenario's ids (the legacy
byte); for a shared type the master's columns are S3's numbering, not the scenario's tables'. `mbank_file` now gives
every S1 / S2 row the look the bank's battle block gives without the switch, by the row's own id: sprite sheet and HUD
figure the alias pairs' value (the id without a pair, as `x005_monster_alias`), model the model pairs', sound the sound
pairs' (5 without), the miss kind and scale unset (X014 works them out from the model). The S3 builder's banks are
not touched (they don't go through `banks_build.py`). With that, both images: `boot_check --cart none` passes, and
a battle is won AI-led, Definitive S2's battle 41 (201) from its own power-on (left at frame 7,394, flag 0x3A9) and
Definitive S1's battle 1 (row 6 asked for from its own field after the opening, SYNTHETIC, S1's 21 characters in force
1 as `banks_s1test.py --roster`: left at frame 7,747 to scene 51, flag 0x381). **In an image** (Definitive S2 with this switch alone, on
the translated S3 image, no cartridge, `_MBANK.BIN` at 1201, 1,508 entries): its own power-on, new game and battle 201
(scene 47 at frame 5,922, the battle at 16,051, as without the switch; the deployment doesn't hang): the look block
holds 'MLOK' with battle 41's five types (0x25, 0x5F, 0x11F, 0x124, 0x153) and the 13 monsters' records +0x72 the bank
rows' base ids (0x50 -> 0x11F, 0x57 -> 0x124, 0x9D -> 0x153), which only the bank read from file 1201 gives; their stat
bytes are S2's own rows with the deployment's own changes (attack less the worn item, the item given at +0x4A,
+0x31).

Notes:
- Phases 1-2 can ship without anything else: they change nothing with the switch off and give the safe route its accessors
  too.
- Phase 4 is the heart and the risk: the compact rows are the same data the safe route's per-battle bank holds.
- Do not combine phases in one funcdiff round beyond what the testing-scale rule allows (combined rounds, no over-testing).

**Packed builds (16 Nov 2026).** With every switch on (all of `options.h` but SCENARIO_BANKS, valued ones at their maximum) plus
this one, `hybrid.py --pack --pack-keep` refused X005, X012, X013 and X014: a function carrying the switch found no place and would
have stayed the original's code (X005 `x005_monster_alias` 132 bytes against 36, X012 `x012_battle_deploy` 724 against 216, X014
`x014_model_scale_of` 180 against 64; X013 `x013_equip_bonus` grew past the HELPER `x013_snow_tex` in its tail). The switch-on
code now lives in HELPER functions (hybrid.py `HELPER()`, dead slot tails), so each function carrying it keeps to its own slot;
nothing it does changed:
- X005 has no switch code: X007 reads the sprite's look row first (`x007_mon_sheet`, 0x0605A134, x007_search's tail) and calls
  X005 export 39 for a type without one; X007 is the export's only caller.
- X012: the loader (`mon_bank_load`) is four HELPERs: `x012_bank_load` 0x06079C34 (x012_ai_pick_target's tail: the reads and the
  wait between them, 204 of 256 bytes), `x012_name_load` 0x06078E70 (x012_ai_strategy_weapon2's tail, 132 of 160; 16 Nov 2026,
  when the wait made `x012_bank_load` with the names inline 320 bytes), `x012_look_load` 0x060716B4 (x012_path_search's),
  `x012_look_put` 0x06076484 (x012_region_tri_units'). The header's steps are unchanged in what they do: `mon_look_put` is one
  row of `mon_look_load`, `mon_bank_load` calls the look and the name step once (with the bank or 0), and a module names its own
  functions for the steps with `MON_LOOK_PUT_FN`, `MON_LOOK_LOAD_FN`, `MON_NAME_LOAD_FN` before it includes sf3.h.
  `x012_battle_deploy` 212 of 216 bytes.
- X013: `x013_equip_bonus` reads the categories of kinds 5-8 once per call (`x013_look_cats` 0x06080A1C, x013_friend_end's tail;
  for a type without a look row the lists through `x013_cat_listed` 0x06083408, x013_attack_script's tail): 308 bytes, and with
  this switch `x013_snow_tex` (SNOW_FREEZE) moves from 0x06081870 to 0x0608188C.
- X014: `x014_look_row` 0x060967F8, `x014_unit_row` 0x06096850, `x014_model_wide` 0x0609687C (x014_part_keys' tail) and
  `x014_scale_wide` 0x060973DC (the last 180 bytes of x014_part_seek's slot); `x014_miss_kind` calls `x014_unit_row` (156 of 164
  bytes), `x014_monster_model` and `x014_model_scale_of` jump to `x014_model_wide` and `x014_scale_wide`.

Result: all 35 modules pack with every switch plus this one (0 problems; X014 keeps 6 functions original for want of room, 4
without this switch, none carrying a switch). Free bytes, every switch without / with this one: X005 1,308 / 1,308, X007 3,212
/ 2,768, X012 5,016 / 4,060 (4,148 before x012_name_load), X013 1,988 / 1,800, X014 4,438 / 4,074. With SCENARIO_BANKS too, X002, X008 and X013 refuse as they
do without this switch (that switch's own: X002's 0x0602B918 and X008's 0x06055FE8 carry its code and find no place, and X013's
x013_snapshot outgrows its slot up to the SNOW_FREEZE HELPER x013_snow_target, so stays original); X005, X012 and X014 pack
there too. Proof: every switch-off build of the five modules byte-identical to the build before (default and packed; no switch,
the Definitive preset, every switch, every switch with SCENARIO_BANKS (X013 refuses there before and after alike), SNOW_FREEZE
alone), and the headers preprocess to the same text with the switch off; `wide_ids_look_test.py` on
the default build and on the packed every-switch build: S3 212 of 212, fallback 212, PD 203, S2 189, S1 142, wide types ok; the
same functions of HEAD's switch-on build against the new ones on 4,200 random calls each (sprite, equip bonus, miss kind,
monster model, model of unit, scale), and the X012 loader HELPERs against HEAD's inline loader on 35 banks (look block, name
block, rows: identical; sh2emu scripts `Work/tmp/widefit/wide_equiv.py`, `x012_loader_check.py`, also on the packed build with
this switch alone and with the valued switches at 1); `emu/fixbatch_test.py snow_freeze` gives the same with this switch on as off.

**Two reads of one file (fixed 16 Nov 2026).** From 58b28ef (the 15 Nov review's first-sector check) `wide_ids_look_battle_test.py`
(S3 battle 301, `sc4_load.state`, the bank in VOICEEG.DAT of `Work/tmp/widemon5/bankdisc.cue`, 600 frames, `--auto --freeze-rng`)
stopped in run 2 at frame 228 (no monster record got +0x72); f879668, one read, passed. The cause is 1ST's loader (ENGINE_NOTES.md,
"Two reads of one file in a row"): `s1st_load_at` (0x06012510) returns once a read's bytes are in, which can be before GFS has
finished the file's handle, and a read of the same file queued then is lost (GFS's read-ahead start refuses a busy handle, and
1ST doesn't check), so its wait never ends. In Beetle: the first sector's read done with the handle still busy (access state 1,
server state 1), the slot's read queued at once, then the handle at server state 4 and nothing more. **Fix:** before the second
read `mon_bank_load` waits frames, as `s1st_load_wait` waits them, until the GFS handle of 1ST's load slot for the bank file is
idle (`registry_monsters.h` `mon_file_idle`; one frame in the test). Nothing else changes: a slot that is no bank is read once
and leaves X019's rows untouched and both blocks empty. **Proof:** the battle test on the default build, the packed build with
this switch alone and the packed build with every switch (but SCENARIO_BANKS) plus this one: 0 with different logic (the same
values apart from speed; equal on 402, 402 and 419 of 600 frames, the one-read build 465: the wait adds frames), +0x72 on the six
monsters; an sh2emu check of X012's HELPERs against HEAD's loader on the same three builds (`Work/tmp/wideread/loader_check.py`,
33 loads each: banks of S3 types, 75 wide types with names, no 'MBNK', version 2, phase 4 rows; battles 5, 127, 128, -1; faded
and not; 1ST's read and frame wait stubbed, the handle left busy by each read for three frames): look block, name block, rows
and reads as HEAD's, no read while the handle is busy, frame waits only between a bank's two reads, without a bank X019's rows
untouched and both blocks empty (HEAD's loader fails it: a read while busy on every bank); `wide_ids_bank_test.py` all as
expected (the no-bank fallback ok); with the switch off X012 byte-identical (default and packed: no switch, the Definitive
preset, every switch with and without SCENARIO_BANKS) and the headers preprocess to the same text; all 35 modules pack with
every switch plus this one.

**The specials column (16 Nov 2026, EXTENDED_SPECIALS.md phase 3).** The bank row grows to **108 bytes**: +104 u8 the specials'
high bits (the record's +0x7F: bits 2k, 2k + 1 = bits 8-9 of special k), then 3 bytes 0; the stats row keeps each special's low
byte (`tools/data/monsters.py` `split_specials`), so **S2's Tybalt (Flame Prison, 0x100) packs**. `x012_monster_init` copies the
column with OPT_EXTENDED_SPECIALS on when the bank's row size is past 104. The row size stays a multiple of 4: the look columns'
s32 scale (+96) is read as a word (`mon_look_put`), and a row of 106 bytes (the first plan) would put it at 2 mod 4 in every
odd row, an address error on the SH-2. A slot now holds 73 rows (`BANK_ROWS_MAX`; `MON_LOOK_MAX` stays 75). Tests:
`wide_ids_bank_test.py` (S2 191 of 191 pack; Tybalt's full specials equal the disc's through the unified table),
`wide_ids_look_test.py` and `wide_ids_writer_test.py` as before on the 108-byte rows.

---

## 6. The master table: one data format for the safe route and this patch

**The safe route (ships now):** a master table of monster types in the Reference tables (`monster_types.csv`: 467 types from the
757 records, `sf3sync_id` S3's ids kept, new types the next ids; DATA_TABLES.md section 5) plus per-battle banks: a battle
names types; the bank file holds those types' rows and the engine's tables are swapped per battle with unit-local ids
0-255 (MONSTER_BANKS.md, SCENARIO_BANKS.md 13.8).

**This patch:** the same bank, but the unit record also carries the type id (+0x72) and the lookups go by type id.

**One format.** A **type row** (the unit of data) is fixed:

| Field | Size | Meaning |
|---|---|---|
| `type_id` | u16 | the master `sf3sync_id` (key) |
| `legacy_id` | u8 | the id the legacy code sees in +0x78: an existing id (a variant) or a neutral reserved id; the safe route's *local id* when the bank assigns one |
| `flags` | u16 | special-case tags (the old hard-coded ids as bits: Titan, boss barrier, voice, ...) |
| `stats` | 76 B | the X019 row, byte for byte |
| `name_msg` | u16 | the name message |
| `sprite_sheet`, `hud_figure` | u16 each | sheet indices (the alias target) |
| `model` | u16 | combat model |
| `sound` | u8 | battle music id |
| `portrait` | u8 | FACE64M slot or 0xFF |
| `categories` | u16 | creature-category bits (X013's lists) |
| `scale`, `miss_kind` | s32 / u8 | X014 keys |

A **bank file** is `{magic, version, count, rows[count]}` with an index sorted by `type_id`, rows in a stable order.

- **Safe route:** the bank gives each row a local id (its position, or `legacy_id`) and the engine tables read the local
  id; the unit record holds the local id in +0x78 (+0x72 stays 0).
- **Wide route:** the unit record holds `type_id` in +0x72 and `legacy_id` in +0x78; the same rows are found by `type_id`.
- **Switching later is data-free**: the bank file does not change; only the build switch (and the placement tables'
  ids: placement slot +0 is already `s16`, so a battle that names types works in both: in the safe route the build maps type
  -> local id when it writes the placement, and the wide route writes the type id).
- The type row subsumes the 10 tables of section 2 (3, 4, 5, 8, 9, 10 as columns); the per-table bank pointers of the safe
  route's X007/X014/X005 swaps are the same columns read per battle.
- The master table needs no change to hold ids up to 0xFFFF (DATA_TABLES.md section 4.1 already says 0x000-0xFFFF).

Rework avoided: the stat rows, names, looks and special-case flags are authored once per type; the safe route's banks are
generated from them; the wide patch reads the same bank.

---

## 7. Open points of the first plan: status after phase 0 (14 Nov 2026)

1. Binary residue (1.5): **closed**, +0x72/+0x73 free across all code.
2. Free WRAM above X019 in a battle: **measured, not free** (8.2): the rows come from a per-battle bank.
3. A free range of message ids: **found** (8.4); X003's code 0x12 takes a mark range with a small change to the two openings.
4. The sprite-id range above 455 and the model numbering: **8.3**: the ceiling is 456 sprite ids, i.e. 256 looks (202 used by the master table now).
5. A scene that spawns monsters after X045 has replaced X019: the rows are read only by `x012_monster_init` (export 70), called
   by X012's deployment and X019's two spots (`x019_allies`, `x019_monsters`); no scene C of the four discs calls export 70
   (CSV: no scene row names it; 1.1). Reinforcements are placed with the battle's table at deployment and woken later (+0x47
   bits), not initialized later. With the per-battle bank the rows are loaded at deployment, so the bank has to outlive nothing:
   **closed for the original scenes**; a *new* scene that initializes a monster late would need the bank kept (a rule for the
   battle editor, not a code risk).
6. The scene character constants: **closed** (1.4).
7. The user's call on the size: **1024** (8.6), any count between is allowed (the id is a u16).

---

## 8. Sizing: what 512, 768 and 1024 cost

Three counts matter and they grow differently. **N** = the number of monster ids a placement can name (a *variant* row: the
placement slot's s16, master `sf3sync_id`); **B** = the number of base types (a name, a look, a model, a portrait, sounds,
categories: section 9; 271 for today's 467 types); **L** = the number of looks (sprite sets and combat models; 202 used, one
per base that has its own picture). Everything the user asked about is a function of one of these.

### 8.1 Cost of N = 512, 768, 1024 (the rows) and of the tables that follow B

| Table (where) | Depends on | 512 | 768 | 1024 |
|---|---|---|---|---|
| Stats rows, 76 B each (X019 file today: 212 rows, 16,112 B) | N | 38,912 B | 58,368 B | 77,824 B on disc per scenario bank (full rows; as variant rows, base id + changed fields, a fraction) |
| ... the same in RAM, per battle (bank) | the battle: at most 60 units | 4,560 B + a 60-entry id index | same | same: **independent of N** |
| ... the same as ONE resident table (the old way) | N | ends at 0x060AA6B0: fits the 64 KB window by itself | ends at 0x060AF2B0: fits by itself (3,408 B to spare) | ends at 0x060B3EB0: past 0x060B0000, X014's pool: **does not fit** (the window holds 812 rows at most) |
| Variant index (id to bank row) in each bank | the battle | about 240 B | same | same |
| Record, save | none | 0 B | 0 B | 0 B (the +0x72 halfword is free; saves are verbatim) |
| Master table (`monster_types.csv`), editor columns | N | rows only; the 16-bit id columns of 4.6 | same | same |
| Names, text: about 7 B a name (a length byte + about 5 bits a character; the 228 names average 9.1 characters) | B | B x 7 B in the per-battle bank's text: at most 60 names, about 0.4 KB | same | same |
| Map sprite alias {base id u16, sheet u16} (X005, today 14 pairs, 28 B in the module's data, 0xFF ends) | B | 4 B x B in the bank; the battle's at most 60 pairs, 240 B | same | same |
| Combat model alias, sound pairs (X014 0x0609CED0, X007 0x0605D6D4) | B | the same 4 B a pair, 240 B a battle | same | same |
| Creature categories (X013 lists, 0 ends) | B | 1 byte of bits a base, in the bank | same | same |
| Portrait lists (X017 0x0608E8C8 and X008 0x0605C374, **999 ends a group**) | B | s16 with a 0xFFFF end: no change in size, but **ids at or above 999 collide with the sentinel**, so the lists must move off 999 before any id can reach it | same | **1024 > 999**: the sentinel must go (planned anyway: 4.8) |
| Sprite sheets (X007 0x0605CCE0 and 0x0605CFE0, 192 x 4 B; sprite id = 200 + sheet; the ceiling 455) | L | 256 looks at most (4 B x 256 = 1,024 B per table) | same | same: **a cap of the look count, not of N** |
| Combat models (X8PC700-909, file = 0x353 + model, models below 0x2000) | L | one file a look | same | same |
| Disc, per new look | L | one ENEMY.CHP figure, one ENEMYS.CHP set, one X8PC model: the builder's budget check (DISC_BUDGET.md) | same | same |

Reading it: **going from 512 to 1024 changes only the disc size of the stats rows (+38.9 KB per bank at full rows) and
nothing in RAM**, because the engine never holds N rows: a battle holds the rows of its own units. 768 is the largest N for
which a resident table could still sit in the window; it does not, in battle (8.2), so it buys nothing either.

### 8.2 Free WRAM above X019: measured (14 Nov 2026)

`X019`'s rows end at 0x060A4DA0 (212 rows). The three battle states of the owner's set that hold X012 and X014 resident
(`GS-9203_V1.001 b10.state1`, `state5`, `state6`; scenes 4 and 5) were read: at 0x060A0000 neither X019's nor X045's first 64 bytes
are there (X045 replaces X019 after the deployment, MONSTER_BANKS.md), and the window up to 0x060B0000 holds non-zero
data to its very end (20,788 non-zero bytes above 0x060A4DA0 in state1, 29,561 in state5, 27,637 in state6; the zero tail is 0,
512 and 1,140 bytes). **There is no free table space above X019's rows in battle.** The rows are read at deployment only
(X012's loop) and never again; the per-battle bank therefore needs a place only until the last `x012_monster_init`.
The rows themselves need no new room: at deployment X019 is resident at 0x060A0000 with its 3,760 bytes of code and
16,112 of rows, and a bank of at most 60 resolved rows (4,560 B) takes the place of X019's rows in that file. What must outlive
X045 is the **persistent part**: per placed base the alias, model, sound, portrait and category entries and its name text
(about 12 B + 7 B for at most 60 bases: 1.2 KB). Where those 1.2 KB live is a phase 4 decision: the text banks leave no room
(banks.h), S3-only builds never use the cartridge (banks.h), and the window above X019 is full in battle; the candidates are
the bytes X003's relinked region already holds for the items (1,568 B, full) or a free part of work RAM-H found by a phase 4
measurement. The three states are not a census (the other five states of the set are field scenes); the finding that matters
(`X045` replaces the rows, there is no 77,824-byte room) does not depend on more.

### 8.3 The look ceilings

- **Sprite id 200 + sheet < 456**: a sheet index is a byte at most 255 in practice (S3's table has 192); the ids above 455 may
  collide with other sprite ranges (MONSTER_BANKS.md, not checked there: *unproven*). Five ids are special in `obj_create`
  (0xC7, 0x11F, 0x166, 0x17D, 0x181 are kind 4: x005.c 801). Four of them equal 200 + the sheets 87, 158, 181 and 185, which
  S3's monsters 0x57, 0x9E, 0xB5 and 0xB9 use (and 87, 0x9E and 0xB5 are in X007's and X013's special-case lists); whether those
  monsters really go through the kind-4 path was not read (*unproven*). **256 looks, 54 free of the 202 used, is the ceiling for
  looks** unless the range above 455 is checked (a phase 7 item).
- FACE64M has 128 portrait slots (`0x80 or slot`); the master table uses 62.
- The model number is `0x2000 or model`; models are below 0x2000; the files are X8PC700-909 (210) and the builder appends.

### 8.4 Message ids

The text banks cannot take a block of their own (the largest ends 148 bytes before 0x0020B400, banks.h's note of 12 Nov), and
a bank's block table has no end entry. The project already serves item names from outside the banks: ids from **0x6000**
are marks that `x003_open` and `x003_open2` resolve (names 0x6000 + id, descriptions 0x6200 + id; the test is
`msg >= BANK_ITEM_MARK`). Every id an original S3 bank holds is below 0xA85 (2,693 strings is the largest file; the ported scenario banks' dialogue ids are the project's own, SCENARIO_BANKS.md, and the items' mark was put at 0x6000 above them), and flag numbers (which
share the argument registers, TEXT_BANKS.md) are below 0x1000. So **ids 0x6400-0xFFFF are free**; a monster-name mark range
(0x6400 + base id, up to 0x65FF for 512 bases) needs the test in the two openings changed to a range test
(`msg - 0x6000 < 0x400` for the items) and a second branch for the new range, in `OPT_WIDE_MONSTER_IDS` code (done: phase 6). The name text
is served from the per-battle bank, like the items' from X003's table. Without the Extension the names stay at 0x648 + id.

### 8.5 Sentinels to retire (the sites 4.8 lists, with the lists' owners)

0xFF ends the byte pairs of X005 (alias), X014 (model) and X007 (sound); 0 ends X013's category and special lists; 999 ends a
portrait group (X017, X008); -1 ends the portrait list. In the bank form all become s16 pairs/lists ended by 0xFFFF
(ids below 0x7FFF), and a lint refuses a type id that equals a reserved token: 91, 95, 0xB7, 0xBC (placement tokens)
and the legacy ids of the special cases (4.1).

### 8.6 The choice: 1024

**Target 1024 monster ids (0x0000-0x03FF).** Reasons: (1) the width is free: the id lives in a halfword that no code
touches (3.1) and the placement slot is already 16 bits; every count from 1 to 65,535 costs the same code. (2) The only
thing that grows with N is the stats rows, and the engine reads them from a per-battle bank, so RAM does not change between
512 and 1024; the disc cost is 38.9 KB more per bank at full rows, and less with variant rows (9.5). (3) What does cap the project
is the number of *looks* (256 by the sprite-id range, 128 portrait slots) and it caps 512 and 1024 alike; N = 1024 with
variants is a count of stat versions, which cost no picture. (4) 1024 is the one size that forces the sentinel rewrite
(999); the plan needs it for anything past 999 and 4.8 already asks for it. (5) Moving between 512, 768 and 1024 later is a
lint constant and a master-table row count: nothing in the format, the record or the code. If the user keeps the *resident*
table instead of the bank, the ceiling is 812 rows by the window (and 8.2 says even that is not free in battle).

---

## 9. Variants: a base type plus changed fields

The user's decision of 14 Nov 2026: monsters that differ only in stats are one **base type** plus changed fields applied when
the battle loads (S1's blue Masked Monks of chapter 1 with 14 or 15 HP, and chapter 5's with about 50 HP and a poison special:
one base). This section checks it against the code and sets the data format.

### 9.1 What goes where (the user's lists, with the record offsets)

A row is 0x4C bytes (X019's, `tools/data/monsters.py` layout); X012 copies its first 0x4B (75) bytes to the record at +0x10
(`x012_monster_init`, x012.c 2393): the record offset is the row's + 0x10.

| Belongs to | Field (row offset -> record offset) | Where it is kept |
|---|---|---|
| **Base** | name | message `0x648 + id` (table 2) |
| **Base** | combat model and animations; size / scale | X014's model alias (table 5); the model-keyed scale and miss lists (7) |
| **Base** | map sprite set, HUD figure | X005's alias, X007's sheets (3, 4) |
| **Base** | portrait | X017 / X008 lists (9) |
| **Base** | sounds | X007's pairs (8) |
| **Base** | weakness categories Magic / Holy / Demon / Vandal | X013's lists 5-8, keyed by the legacy byte (10), **not in the row** |
| **Base** | legacy id (record +0x78) | the master table's `legacy_id` |
| **Base** | movement type (+0x41 -> +0x51) | the row |
| **Variant** | level (+0x03 -> +0x13), max HP u16 (+0x00 -> +0x10), max MP (+0x02 -> +0x12) | the row |
| **Variant** | attack, defence, agility, move, luck (+0x04-+0x08 -> +0x14-+0x18), turns (+0x09 -> +0x19), HP and MP regen (+0x0A, +0x0B -> +0x1A, +0x1B) | the row |
| **Variant** | resistances, 8 x s8 (+0x0C-+0x13 -> +0x1C-+0x23) | the row |
| **Variant** | 3 spells {id, level} (+0x14-+0x19 -> +0x24-+0x29), weapon spell (+0x1A, +0x1B -> +0x2A, +0x2B) | the row |
| **Variant** | 4 specials (+0x28-+0x2B -> +0x38-+0x3B) "within what the model can show" | the row; the base's model decides which special animations exist |
| **Variant** | weapon, accessory (+0x1C, +0x1E -> +0x2C, +0x2E), 4 items (+0x20-+0x27 -> +0x30-+0x37), the drop item (+0x3A -> +0x4A) | the row |
| **Variant** | gold (+0x38 -> +0x48) | the row ("gold is set per enemy on the table") |
| not assigned by the user | caster kind (+0x34 -> +0x44), AI flags (+0x35 -> +0x45), AI class (+0x42 -> +0x52), AI weight (+0x43 -> +0x53), six AI action slots (+0x44-+0x49 -> +0x54-+0x59) | the row. Proposed: **variant** (a tougher version fights differently) |
| not assigned | slow % and boost % (+0x3E, +0x3F -> +0x4E, +0x4F), element-bonus row (+0x40 -> +0x50) | the row. Proposed: variant |
| not assigned | unit type (+0x3C -> +0x4C: 14 = X013 halves damage, no counter), never-missed (+0x36 -> +0x46: map objects) | the row. Proposed: **base** (what kind of thing it is) |
| none | reinforcement bits (+0x37 -> +0x47: 0 in every row, set by battles), weapon type (+0x4A -> +0x5A), pad (+0x4B) | not a field of a type |

**Decided 15 Nov 2026 (the user): the proposals stand**: caster kind, AI flags, AI class, AI weight, the six AI action slots, slow and boost %, and the element-bonus row are **variant** fields; unit type and never-missed are **base** fields. In the safe route, a battle with two variants of a special base: if simple and safe, all but one get a neutral id (and lose the rule); otherwise the table check refuses it; a list of the battles where it happens was asked for.

### 9.2 What the code says (checked, with the user's statements)

- **How the stats reach the unit.** `x012_monster_init(unit, id)` zero-fills the 0xB0-byte record, copies the row's 75 bytes
  to +0x10, sets +0xAF = 0xFF and +0x78 = id (x012.c 2393-2407). The deployment then, per unit, subtracts the two worn
  items' attack and defence bonus from +0x14 and +0x15, raises attack and defence by the difficulty flags (0x11D, 0x11C), turns the
  item words' bit 0x2000 on, gives the carried items, copies base to current stats (`x012_stats_from_base`, unless the slot's flag 0x1000
  is set) and calls `x002_recompute`. **Every variant field is an ordinary record byte** that can be changed after the copy; for the
  stats to go through the difficulty and item rules like any monster's, the change must come *before* the subtraction (x012.c
  3835), i.e. in or just after `x012_monster_init`.
- **Units with stats of their own already exist**: the battle editor's "own stats" (BATTLE_EDITOR_ORIGINAL.md, 10 Nov 2026) gives
  one unit its own level, HP, MP, attack, defence, agility, luck and move by a scene hook that adds the distance from the monster's
  row to base and current alike, after deployment. It covers 8 of the fields above and none of resistances, spells,
  specials, items, gold or AI. Variants are the general form: all the fields of the table above.
- **EXP has no field, as the user says.** `x013_damage_points` (x013.c 1489) takes the attacker's level (+10 above class 31,
  +20 above 71 with FIX_EXP_TIERS) minus the target's level (`rt[0x13]`) + 2, within 0-7, picks a value 650 ... 160, and adds
  damage x that / the target's max HP (+ the value again when the target is down). So a variant's EXP follows its **level and its
  max HP**; nothing to store.
  One consequence: the attacker's class tier reads `U_CLASS`, the same byte (+0x78); a *monster* attacker's tier is its legacy id,
  which a variant keeps from its base.
- **Gold is read from the record**, `+0x48` (x013_results, x013.c 2874: the target's gold x (100 + the attacker's support type 5)
  %, added to the battle's gold counter, at most 0x7FF4), and it is the row's +0x38 (`tools/data/monsters.py`): a variant field,
  as the user says.
- **The weakness categories are not in the row** (a disagreement with "a base field in the monster's data"): they are X013's lists
  (`BONUS_LIST(5..8)`, 0-ended byte lists of legacy ids), so a variant has them only through the legacy byte it shares with its
  base. That is what the user wants (categories belong to the base); it also means **a variant of a special monster is that
  special** in every rule keyed by id (Titan 0x6A, the 118 rules, 0xB5 ...): the data format must not let a variant name another
  legacy id.
- **Movement type** is row +0x41 (record +0x51, terrain costs and flying): locked to the base, as the user says.
- **One thing the user's statement does not cover**: the safe route (per-battle banks with local ids, 6) gives each *variant*
  its own local id in +0x78, so two variants of one base in one battle cannot both be the base's special id: a variant of a
  special base keeps the special rule only for one local id per battle. In the wide route the legacy byte is shared and
  the problem does not exist. Flagged for the master table's lint: a special base's variants are refused in the safe route
  when two meet in one battle (or all but one get a neutral id and lose the rule).

### 9.3 Where the ids sit, with variants

- The placement slot (+0, s16) names the **variant** (a type id, up to 1023).
- The master table resolves variant -> (base id, the row's changed fields), and the bank holds the **resolved 76-byte row** for
  each variant the battle uses (the base's row with the changes applied): the engine copies it exactly as today. No override code
  runs in the game: the "applied when the battle loads" is the bank build, so difficulty and item rules see an ordinary row.
- The record's +0x72 holds the **base id** (3.3), +0x78 the base's legacy id; the look tables (alias, model, sound, portrait,
  categories, name) are keyed by the base.

### 9.4 The count of base types

`monster_id_sites.py variants` and the master table (`Work/data/merged/monster_types.csv`, 467 types, 228 distinct names):

- A base is a key of (name, look, movement type), where the look is the sprite set, model and four category bits (own, or
  inherited through `based_on`, which 239 rows have); 404 rows have a known look and make **218** keys.
- 63 rows (the S1/S2-only types) have no look in the table (222 rows have blank look columns; 159 inherit one through
  `based_on`); folded by name and movement type they make 53 more keys: **271 base types**. If every unknown-look row were its own
  base: 281; the floor, one base per distinct name: 228.
- Two things split a base that the key joins: **Jane** (ids 0x90, 0x97 and 0xA5 each appear in a special case: X045's voice for 0x90,
  X1BTL329 writes 0x97 and 0xA5; two portrait slots, 38 and 53) is up to 3 bases, not 1 (+2: **273**); and 22 of the 271 groups contain a special-case id of
  the engine (Titan, Kraken ...), so those 22 are pinned to that id as their legacy id.
- 113 groups have more than one member: **196 of the 467 types are variants** of an earlier one.
- So the master table needs **about 271-283 base types (273 counting Jane) for today's 467 types**: B in section 8 is 273, not 467.
  The tables that follow B (names, aliases, sounds, categories, portraits) are 42% smaller than the types' count, and the looks
  stay at 202.

**Special variants in one battle (checked 15 Nov 2026, Work/analysis/special_variant_battles_2026-11-15.md):** only PD battle 122 (X1BTLP02) places two variants of a special base together: Yasha 0xEA and 0xF2, where the PD's id 0xB9 (S3's Fortress Gate id) carries the boss rule (x013_snapshot). Keep the original: that Yasha is its own variant with the boss rule as a bit of the type row's `flags`, so merging PD ids 0x9D and 0xB9 neither spreads nor drops it. S1 battle 1 and S2 battle 41 (two Masked Monk variants) only look special because S1/S2 ids 0x57 and 0x76 equal S3 special ids: no rule applies there. The six Thief ids {0x47, 0x7B-0x7F} that X1BTL306 and X1BTL203 take off the field fold into one Thief base: never give a Thief variant the neutral id. No battle depends on the unknown-look folding assumption. Monsters made at run time by scene scripts are not covered.

**Decided 15 Nov 2026 (the user):** no 'all but one' fallback: in the safe route the battle check refuses a battle that puts two variants of a special base together (with the wide-id Extension on there is no such limit). The PD Yasha's boss rule becomes a bug fix (catalog pd-yasha-boss-rule-fix), so no original battle is refused. Thief variants: up to six in one battle can each take one of the game's six Thief ids.

### 9.5 The data format (the same for the safe route and the wide route)

Section 6's type row splits in two. A **base row**: `base_id` (u16), `legacy_id` (u8), `name`, `sprite_sheet`, `hud_figure`,
`model`, `sound`, `portrait`, `categories`, `scale`, `miss_kind`, `movement_type` and the **full 76-byte stats row** the variants
start from. A **variant row**: `type_id` (u16, the placement id, 0-1023), `base_id` (u16, a base row's id; its own id for a
base's first row), and `changes`, a list of {field, value} over the variant fields of 9.1 (empty: the base itself):

```
base_id, type_id, field=value, field=value, ...        e.g.  0x050, 0x120, max_hp=32, level=6, gold=120
```

The master table keeps variant rows as that (a compact CSV: `type_id, base_id, changes`) and both routes read it unchanged:

- **safe route**: the bank build resolves each variant the battle uses into a full row, assigns it a local id (a base's legacy id for
  the first variant of a special base, else a free local id), and writes the alias, model, sound, portrait, category and name
  entries for that local id from the base; the unit record holds the local id in +0x78, +0x72 stays 0;
- **wide route**: the same resolved rows, found by `type_id`; +0x72 = `base_id`, +0x78 = `legacy_id`.

A **lint** (builder, per build and in the editor): `changes` names only variant fields; a base's fields are never in a variant;
`type_id` below 1024 (the chosen limit) and not a reserved token; `base_id` exists; movement type, model and legacy id are
the base's. The editor shows what a variant inherits and how many base types and looks the build uses against the ceilings
(8.3) while the user edits.

### 9.6 What this does to the plan

- Phase 4's per-battle bank holds **resolved variant rows** (the bank build does the folding); X012 keeps `x012_monster_init`'s copy.
- Phases 5-6's tables are keyed by the base (B = 273 now), which is what makes them small.
- Phase 3's writer sets +0x72 from the placement's variant -> base map in the bank and +0x78 from `legacy_id`.
- The existing battle-editor "own stats" stays (it overlays one unit); a variant replaces it for every field outside those 8.

