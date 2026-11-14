# Wide monster ids: the plan for the Extension "Extended monster list"

Planning and mapping only (14 Nov 2026). No game code was changed. The catalog item is
`tools/builder/catalog/core/extensions/wide-monster-ids.json` (status `planned`).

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
discs. Method: a scanner written for this plan (kept outside the repo; the rules are in 1.1 and can be rerun as a
`tools/decomp` script if wanted) that finds every offset literal (`[0x78]`, `+ 0x78`, `[120]`, `U_CLASS(...)`) and
resolves the base by tracing the variable back to a record getter (`x002_record`, `x002_get_unit_record`, `s3_unit_record`,
`x002_record_stub`, scene `*_unit_record` macros, `MON_REC`, `CHAR_REC`). Then every ambiguous hit was read.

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

From `docs/wide_monster_ids_sites.csv` (260 rows):

| Group | Rows |
|---|---|
| `+0x78` hits that are a unit record (read, write or pass) | **182** in 63 files |
| of which S3 engine modules + banks.c | 105 (X002 3, X003 1, X007 15, X008 6, X011 3, X012 1, X013 26, X014 2, X015 1, X017 6, X018 4, X019 2, X022 4, X023 4, X024 5, X025 1, X026 3, X027 7, X031 4, X032 2, X033 4, X035 1, X044 2, X045 2, X046 3, banks.c 1) |
| of which scene C | 77: S3 46, S1 10, S2 19, PD 2 (31 of these are in `lib_*` library files, which S1, S2 and the PD's scenes are built from as well) |
| `+0x78` hits that are NOT a unit record (other structure at +0x78) | **59** (listed, with the reason, so the 262 of the census is accounted for) |
| manual rows: sites that carry the monster id without a literal +0x78, and the tables | 19 |
| EFFECT.BIN | **0** (no read or write of record +0x78 in any of the 69 blocks; the `F32(m, 120)` hits are model-structure fields, `E33` reads +0x9A only) |
| 1ST | 0 (the `x002_record` family isn't used there) |

By kind (182 record rows): compare to a constant 70; pass to a call 41; index (message text: `+0x19F` class names and
`+0x648` monster names) 27; copy to a variable 16; copy of a pointer to the byte 13; write 15. (The kind column is a
first-pass classification by the shape of the line; it is reliable for the engine files, and a reading aid for the
Ghidra-style scene C.)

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

`docs/wide_monster_ids_sites.csv`, one row per site. Columns: `disc`; `area` (engine, scene, scene library, 1ST/other);
`file`; `line`; `function` (the C function; for Ghidra-style scene code the `f_<addr>` name); `address` (the function's
original address, from `ORIG()` / `LIB()` or the name); `field_or_table` (the base variable, or for manual rows the field or
table); `kind` (read as an index, compare to a constant, copy, write, pass to a call, or "not a unit record"); `verdict`
(`record` = the base is a getter's result in the line, `record(trace)` / `record(trace2)` = traced back through one or two
assignments, `record (REC macro, by name)`, `record (probable, unverified)`, `other` = not a record, `manual` = a row I added
for a table or a path with no literal +0x78); `reach` (see 1.3); `note_or_text` (the source line, 140 characters).

**Verification of the ambiguous hits.** Every `other` row has its reason in the text (a pipe struct, an `&s?s_` variable, a
`mv3_w` stream field, `MEMS32` model field, a `(0x61,0x78)` call). The 6 `unresolved` rows were resolved by reading: the five
X1BTL308-312 rows use `REC(n)` / `rec[...]` units (records, monster 118 and 0xB5 tests); S1 `lib_scnpipe_s1.c` 9131 is
a pointer into a record by its shape but its base was not traced (*unproven*, marked `record (probable, unverified)`).
Hits written with a decimal 120 and a base named `p`, `m`, `S` (`x014.c`, `x044.c`, `x011.c`) are model and window
structures, listed as `other`.

### 1.5 What the scan cannot see (*unproven residue*)

1. **Functions still in the original's binary.** The scene builds keep 114 (S3), 99 (S1), 198 (S2), 27 (PD) functions as
   the original's bytes (cover.txt: "left original"; 98-99% of the code is in C). A literal-offset scan of C cannot see
   them. The SH-2 form of a `+0x78` byte access is `mov #0x78,r0` + `mov.b @(r0,Rm),Rn`, `add #0x78,Rn`, or a pooled
   constant. A first binary scan (`Work/decomp_build` function lists through `tools/decomp/scenes.py`) returned too few
   functions to be trusted (2 for S3, 0 for S1), so **this residue is unchecked**. Phase 0 (section 5) makes it a task:
   disassemble each left-original function and flag the four immediates. Until then "all readers" holds for the C, not
   for those functions.
2. **EFFECT.BIN's 123 binary-by-design functions** (compiler runtime, soft float, SGL Gouraud) can't read a unit record.
3. **Computed offsets**: a loop `for (i = 0; i < n; i++) r[i]` over a record (zero fills, copies) touches +0x78 without
   naming it. These are the zero fill in `x012_monster_init`, `x002_record_save/load` (44 words), the save/load copies;
   all are whole-record, so they preserve any byte, including a new field.
4. **Function-pointer and call-through tables** were not traced.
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
| +0x72/+0x73 on **unscanned** code | the 438 left-original scene functions (1.5) and any pointer-walk | *unproven*: the first task of phase 0 |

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
REC_MON_WIDE  0x72   u16   the monster's id; 0 = "not set: use +0x78"
REC_CLASS     0x78   u8    class for characters; for monsters the LEGACY id (the alias)
MON_ID(r)    = REC_MON_WIDE ? REC_MON_WIDE : r[0x78]
```

- Id below 256: +0x72 = 0 (or the id), +0x78 = the id. Nothing differs from today.
- Id 256 and above: +0x72 = the id (up to 0xFFFF), **+0x78 = a legacy id from the master table** (`legacy_id` column): an
  existing monster id for a variant that should act like it (a stronger Titan keeps 0x6A's special case), or one
  of a few reserved "neutral" ids (above 0xD3, below 0xFF; none of the special cases, tokens, alias or sound pairs mention
  them) for a monster with no legacy behaviour.
- **Every legacy reader (group B and the compares of group C) keeps working unchanged**, with defined behaviour. Only the
  readers that need the real identity change: the stats row, the name, the sprite alias, the model alias, sound, portrait,
  categories. That is the roughly 10 table lookups of group C plus the one writer, not 182 sites.
- Save impact: the same as (a): **0 bytes**, no migration. A wide save loaded in an unpatched build runs on the legacy
  byte: the unit acts as its legacy monster: a safe degradation, not a corruption.

**Recommendation: option (b2).** It is the only storage with no id aliasing hazard, no record growth and zero save cost.
*Unproven until phase 0*: the binary residue (1.5) must show no read of +0x72/+0x73.

### 3.4 Save bytes by save type (all options above)

| Save | Today | Option (a) / (b2) |
|---|---|---|
| Original-layout field save (S3, Complete) | 24,344 B, 60 monster records of 176 B inside | 24,344 B (+0) |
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
| 0 | **Close the unknowns (no game code)** | binary scan of the 438 left-original scene functions for +0x72/+0x73/+0x7F immediates; measure the free WRAM above X019 in a battle state; list free message ids; check the 255 sentinel users in S1/S2/PD tables; list sprite-id collisions above 455; freeze the CSV (a `tools/decomp` script for the scan so it can be rerun) | none game-side; the output replaces the *unproven* marks in this file |
| 1 | **Header and accessors** | `registry_monsters.h` (like `registry_chars.h`): `REC_MON_WIDE 0x72`, `MON_ID(r)`, `MON_LEGACY(r)`, `MON_TOKEN_*`, `MON_COUNT`; with the switch off `MON_ID(r)` is `r[0x78]` | funcdiff every module and scene library: byte-identical; hybrid builds of the four discs identical |
| 2 | **Convert the group-C sites to accessors** (compare rows to `MON_LEGACY`, lookups to `MON_ID`) | the CSV's group C only; group A and B untouched | funcdiff switch-off identical (all of X003, X005, X007, X008, X013, X014, X017, X019, X045, scene libs); lockstep (`emu/lockstep.py`, `scene_lockstep.py --freeze-rng`) on the debug and story battle states: identical |
| 3 | **Writer** | `x012_monster_init`: with the switch on writes +0x72 and the legacy byte from the master table; X044/X046 viewers | switch-on unit test: id 40 and id 300 produce the right record bytes; battle run of S3 battle 301 (a mixed monster list) with the switch on and ids < 256: identical to off (bootstep, capture the first 600 frames) |
| 4 | **Per-battle stats bank** | `bank_row(id)` replaces the X019 row copy; compact table and id-to-row index loaded per battle, from the master table's rows; the Kraken data patches move into the bank | funcdiff off identical; on: all 212 S3 monsters' records equal to the original's (compare every byte of 0xB0 for each monster in a test harness through a capture); the PD's 30 differing rows; S2's 191, S1's 142 through their banks |
| 5 | **Pair tables to s16** | alias (X005), model (X014), sound (X007) read s16 pairs through `bank_*()`; creature categories to s16 lists; portraits with an s16 end and no 999 | off identical; on: all 757 existing records give the same sprite, model, sound, portrait and categories as the originals (table-by-table comparison script) |
| 6 | **Names** | `x003_expand` code 0x12 uses `monster_name_msg(id)` (0x648 + id below 212, the new block above) | text round trip; the ids < 256 print the same strings |
| 7 | **Graphics growth** | new sprite sheets and model files appended by the disc builder; the sheet and model tables read from the bank; collisions above sprite id 455 checked | one new monster (a recolor of an existing look) end to end; the disc-budget check |
| 8 | **Saves** | header capability byte; battle save round trip; old-save load | save an original S3 battle save, load it patched; patched wide save, reload; the compact layout when the roster Extension is on; compare the first frames after load |
| 9 | **Editors, builder, catalog** | widen tool columns; the plan's auto Extension wiring and limits text; `BUILDER_GUIDE.md` / DATA_TABLES.md updated | builder tests; round trip of the monsters table through `tools/data/monsters.py`; a build with 600 monsters |
| 10 | **Whole-game tests** | the matrix in `docs/TEST_BATTLES.csv`: every battle's first 600 frames, switch on with only legacy ids vs off (identical); then a build with wide ids in the battles that use them | `scene_lockstep`, headless battle runs, `test_states`; the user's real-play states stay the headline (synthetic states labelled) |

Notes:
- Phases 1-2 can ship without anything else: they change nothing with the switch off and give the safe route its accessors
  too.
- Phase 4 is the heart and the risk: the compact rows are the same data the safe route's per-battle bank holds.
- Do not combine phases in one funcdiff round beyond what the testing-scale rule allows (combined rounds, no over-testing).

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

## 7. Open points (to close in phase 0)

1. Binary residue (1.5).
2. Free WRAM above X019 in a battle; whether 2048 rows can ever be resident (no: use the per-battle bank).
3. A free range of message ids for 2,048 names; whether X003's code 0x12 can take a base per bank.
4. The sprite-id range above 455 (collisions) and X8PC file numbering for new models.
5. Whether any scene spawns monsters mid-battle after X045 has replaced X019 (MONSTER_BANKS.md, "open points"): with the
   per-battle bank this stays valid only if the bank outlives X045; to check.
6. A scan of the PD and S1 scene C for the character constants (`'F'`, `'U'`, `'Z'`, `'$'`) that are monster ids in a
   `switch`: confirm each is a monster id and not an ASCII tag (S1 X1BTL111, 112, S2 X1STAMP: marked
   `compare to a constant`, the semantics *unproven* without reading the whole scene).
7. The user's call on 512 versus 2048: with the per-battle bank both cost the same code; 2048 only changes the master
   table size and the lint limit.
