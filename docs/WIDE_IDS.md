# Wide ids on the PC (30 Nov 2026)

The PC's request 19: each id widened as an Extension switch in the shared C under `PLATFORM_PC`, the Saturn objects unchanged.
The plan is `Work/runs/agents/2026-11-30_wideids_plan.md` (phases 0-13). Phase 0 (this file, `decomp/include/wide_ids.h`, the seven
switches in `options.h`) is the foundation: no site is converted yet, and the Saturn build is byte-identical on or off. Monsters
(`WIDE_MONSTER_IDS.md`, `OPT_WIDE_MONSTER_IDS`) and specials (`EXTENDED_SPECIALS.md`, `OPT_EXTENDED_SPECIALS`) already have theirs and
keep their own headers.

## 1. The kinds

| Kind | Switch | Original | PC cap | End mark (PC) | Sidecar window | Planned first use (plan row) |
|---|---|---|---|---|---|---|
| items | `OPT_WIDE_ITEMS` | 9-bit word, 512 | 65,534 | 0xFFFF | `PC_IDX_ITEMS` 0x23000000 | 8 |
| spells | `OPT_WIDE_SPELLS` | byte slots (text code masks 0x7F) | 65,534 | 0xFFFF | `PC_IDX_SPELLS` 0x23100000 | 77 (done, section 7) |
| classes | `OPT_WIDE_CLASSES` | byte at record +0x78, shared with the monster id; tier from id ranges | 65,534 | 0xFFFF | `PC_IDX_CLASSES` 0x23200000 | 9 (done, section 8) |
| characters | `OPT_WIDE_CHARS` | 60 records (engine maximum 126) | **1,024** (the user) | 0xFFFF | `PC_IDX_CHARS` 0x23300000 | 11 |
| battles | `OPT_WIDE_BATTLES` | `id & 0x7F`, 128 | 65,534 | 0xFFFF | `PC_IDX_BATTLES` 0x23400000 | 12 |
| faces | `OPT_WIDE_FACES` | 300-row face table, 0x80 monster slot flag | 65,534 | 0xFFFF (groups: 999 on the Saturn) | `PC_IDX_FACES` 0x23500000 | 10 |
| shops | `OPT_WIDE_SHOPS` | X023's 41 lists | 65,534 | 0xFFFF | `PC_IDX_SHOPS` 0x23600000 | 6 (the pilot) |

Caps: 16 bits, 0xFFFF the end mark, so the highest id is 0xFFFE = 65,534 and id 0xFFFF is reserved (the user: "10s of thousands is more
than enough"; characters 1,024). Sentinels: the Saturn's 0xFF list ends (hero list, X024 promotions) and 999 group ends (portraits, X017/X008)
become 0xFFFF on the PC, because id 255 becomes valid. Classes on the PC take their tier from a table, not from the id ranges. The unit
record (0xB0 bytes), the class rows and the Saturn save keep their shape: a wider id lives in a sidecar array, saved in the PC container,
so a Saturn save loads with every sidecar empty (the plain load). Sizes are counted in ids, so the PC cap is also each kind's table
length; derived keys (combat_models, sprite_sheets, portrait_slots) are phase 10's and have no window yet.

## 2. The accessor pattern (`decomp/include/wide_ids.h`)

A converted site is written `WIDE_SEL(KIND, original, wide)`. Without `PLATFORM_PC` the macro is the original expression and the wide
operand is never compiled, so the SH-2 object is the original's (the monster accessors do the same with `r[0x78]`). With it the macro is
`OPT(WIDE_KIND) ? wide : original`, `OPT()` being SF3PC's runtime flag `sf3_opt_WIDE_KIND`. Also `WIDE_CAP(KIND)` (the original count or
the PC cap: `WIDE_CAP_ORIG_*`, `WIDE_CAP_PC_*`), `WIDE_END(KIND)` (0xFF or 0xFFFF) and, PC only, the sidecar accessors below. The `#error`
for a wide switch on without `PLATFORM_PC` is in `options.h`, after the switches, so every module meets it.

Checked 30 Nov 2026 with the SH-2 GCC 14.2 (`-fsyntax-only`): the header and a use of each macro compile with and without `-DPLATFORM_PC`;
`-DOPT_WIDE_ITEMS=1` without it stops at the `#error`.

## 3. The sidecar layout (names `PC_IDX_*`)

The Saturn session owns 0x23000000-0x24EFFFFF of the extension region (31 MB). Split:

| Range | Use |
|---|---|
| 0x23000000-0x23FFFFFF | wide ids: sixteen 1 MB windows (`PC_IDX_WINDOW`), seven used |
| 0x23000000, 0x23100000, 0x23200000, 0x23300000, 0x23400000, 0x23500000, 0x23600000 | items, spells, classes, characters, battles, faces, shops (`PC_IDX_ITEMS` ... `PC_IDX_SHOPS`) |
| 0x23700000-0x23FFFFFF | nine free windows (`PC_IDX_FREE_FIRST`): derived keys (phase 10) and later kinds |
| 0x24000000-0x24EFFFFF | the PC-size tables (request 46, plan phases 3-5: `PC_IDX_SIZES_FIRST`; `PC_IDX_END` = 0x24F00000) |

A window is eight 128 KB sub-blocks (`PC_IDX_SUB(KIND, n)`, `PC_IDX_SUB_SIZE`): 128 KB holds one u16 plane of 65,535 entries (131,070 B).
`PC_IDX_U16(KIND, n, i)` is entry i of plane n. What a plane holds (a high-bytes plane for a byte slot, a per-slot u16 plane, a sparse table)
is each kind's phase's choice; it takes the next free sub-block and writes it into section 4. Characters: planes in sub-blocks 0-3 (1,024 entries
are 2 KB), the friendship triangle (1,024 x 1,023 / 2 = 523,776 B) at `PC_IDX_CHARS_FRIEND` = window + 0x80000. The addresses are the PC
platform's to map (SF3PC mirrors them in `addrplan.h`); none exists on the Saturn.

## 4. Planes in use (each phase adds its rows)

| Kind | Sub-block | Holds | Phase |
|---|---|---|---|
| shops | 0 | u16 per shop id: the item list row + 1 (0 = the original rule `id % 100`, +20 from 100) | 6 |
| shops | 1 | u16 per shop id: the town + 1 (deals, rare items; 0 = `id % 100`) | 6 |
| shops | 2-3 (256 KB) | u32 per list row: the item list's address (0 = `SHOP_LISTS[row]`) | 6 |
| spells | 0 (`SPELL_PL_UNIT`) | u8 high byte of a unit record's spell slot: unit id (0-255) x 4 + slot (0-2 the spells, 3 the weapon spell) | 7 |
| spells | 1 (`SPELL_PL_CLASS`) | u8 high byte of a class row's learned spell: row number (row = (address - 0x0604D7F4 or 0x06079030) / 123) x 16 + k (k 0-11); 8,192 rows | 7 |
| spells | 2 (`SPELL_PL_ITEM`) | u8 high byte of an item row's use spell (+0x16): the item word & 0x1FF (phase 8 may widen the index) | 7 |
| spells | 3 (`SPELL_PL_MON`) | u8 high byte of a monster type's four spell slots: type id x 4 + slot (32,768 types); the data side fills it | 7 |
| spells | 4 (`SPELL_PL_WSPELL`) | u8 high byte of a weapon-spell row's spell (X002 0x0602F734, 5 B rows): the row number | 7 |
| spells | 7 (`SPELL_PL_STATE`) | the effect word's state: `PC_SPELL_FXID`, the u16 id X013 noted last (not a plane) | 7 |

## 5. Converting a site (the recipe; phase 6, shops, is the worked example)

1. **Sites.** Take the kind's rows from the idsites csv (`Work/sf3pc/idsites*/`; never commit them), one module per commit. The csv covers every
   area: engine, headers, scenes and the scene libraries of S1/S2/S3/PD; a scene row gets a verdict like an engine row (review B, 2 Dec 2026: scene
   rows waved through with a blanket line were 9 of its 14 findings). Run `tools/decomp/range_readers.py` and `tools/decomp/narrow_lint.py` (below). Match by
   content: lines drift. For every row decide: convert it, or write "stays narrow, because ..." in the table in section 6.
2. **Read of an id or of what it selects.** `WIDE_SEL(KIND, <the original expression, verbatim>, <the wide one>)`. The wide operand is a call of
   a `static inline` helper that sits just above its first user inside `#ifdef PLATFORM_PC` (the Saturn compiles none of it), e.g.
   `s32 town = WIDE_SEL(SHOPS, SHOP % 100, x023_wide_town(SHOP));`. Commas inside an operand need parentheses (it is a macro argument).
3. **The helper is "sidecar, else the original rule".** It reads the kind's plane (`PC_IDX_U16(KIND, n, id)`, or a u32 table at
   `PC_IDX_SUB(KIND, n)`); `0` means "no entry: do exactly what the original does", and an id of `WIDE_END_PC` or more skips the plane. So an
   empty sidecar (a Saturn save, unchanged data) behaves as the switch off. Store `value + 1` when 0 is a legal value.
4. **What goes in a sidecar.** Only what a record has no room for: the wide high part of an id, or what an id selects when the id outgrows a fixed
   table (here the row, the town, the list address). An id that already travels in a 32-bit word (a parameter, `SHOP`) is NOT widened: nothing to store.
   Writes store both the original field and the plane. List ends test `WIDE_END(KIND)`; table lengths `WIDE_CAP(KIND)`.
5. **Register the plane** in section 4 (next free sub-block of the kind's window), and name it to SF3PC.
6. **The save container.** A plane that holds game state (changes during play: items, spells known, classes) is a section in the PC container,
   added to the container's section list with the plane's address, length (entries x 2 or 4) and the kind's switch; the PC loads a Saturn save with
   every such section empty. A plane that is DATA (the shop rows above: read-only tables from the mod, filled when the mod loads) is not saved.
   Shops have no saved plane, so phase 6 adds no container section. SF3PC owns the container's code; this repo only names the planes.
7. **Gate.** `python -I tools/builder/build.py fitcheck S1 S2 ALL --off --ident` (and `--sync`) must report the packed modules equal to the
   baseline; never add a Saturn byte (X007 has 2 bytes spare). Also compile the module with the SH-2 GCC, once plain and once with
   `-DPLATFORM_PC -include <stub declaring extern int sf3_opt_WIDE_*>`: the plain objects must be identical to main's (`cmp` on the .o). The PC switch is
   a runtime variable (`sf3_opt_WIDE_<KIND>`), so `-DOPT_WIDE_<KIND>=1` changes nothing in a PC compile.
8. SF3PC runs `idsites recall` for the kind and the wide-on logic check (plan section 5).

Not touched by any wide-id work: `tools/data/extract.py`, `emu/one_room_play.py`, `tools/disc/zones.py`.

## 6. Shops (phase 6, X023): every site

The shop id is a 32-bit word on the Saturn already (`SHOP` 0x0607E4D8, the parameters of exports 1 and 2), so a 16-bit id needs no wider storage;
what limits it is what the id selects: the list row `id % 100` (+20 from 100) into the 41 `SHOP_LISTS`, and the town `id % 100` into the deal and
rare-item lists. Those two reads are converted; the sidecar (section 4) maps an id to its own row, town and list. No list of shop ids exists in
X023 (the item lists end with a 0 item word, the items phase's), so `WIDE_END(SHOPS)` has no site. The data side (rows for ids above the
original, and `DEAL_LISTS` / `HAGGLE_LISTS` / `x002_flag` ranges for a town above the original's) is the PC mod format's, after pcr40b-check and O179.

| x023.c (function) | Site | Result |
|---|---|---|
| `x023_weapon_shop`, `x023_item_shop` | `SHOP = shop;`, `x023_shop(shop, msg)` (the parameter, a 32-bit write) | stays narrow, because it is a 32-bit word: it holds 0xFFFE as it is |
| `x023_deals_unlock` | `town = SHOP % 100` | converted: `WIDE_SEL(SHOPS, ..., x023_wide_town(SHOP))` |
| `x023_deals_unlock` | `for (k = 0; k <= town; ...)` | stays narrow, because it follows `town` (a town above the table is the data's to size) |
| `x023_haggle_item` | `town = SHOP % 100` | converted (as above) |
| `x023_haggle_item` | `town == 14`, `town == 15` | stays narrow, because they test the town (already wide), not the shop id |
| `x023_shop` | `shop == 101` (no selling) | stays narrow, because it names shop 101 itself and the id is 32-bit: wide id 101 is still that shop |
| `x023_list` | `k = shop % 100 + (shop > 99 ? 20 : 0)` | converted: `x023_wide_row(shop)` |
| `x023_list` | `SHOP_LISTS[k]` (mode 0) | converted: `x023_wide_list(k)` (the u32 table, else `SHOP_LISTS[k]`) |
| `x023_list` | mode 2 `LISTS_E620 + k` | stays narrow, because nothing passes mode 2 |
| scene C: 3 calls (x1a_rm01 line 128, x1beerin 76 and 88) | constants 0x6B, 6, 0x6A to `x023_*_shop` | untouched: small constants, no mask or cast; phase 13 has nothing for shops |
## 7. Spells, `OPT_WIDE_SPELLS` (phase 7, 30 Nov 2026; `decomp/include/wide_spells.h`)

**What a spell id is in the game.** Four kinds of storage, each handled differently:
1. **Byte slots that cannot grow**: a unit record's spell slots (+0x24, +0x26, +0x28: {id, level}; +0x2A the weapon spell), a class row's 12 learned
   spells (X031/X033 row +0x2A + 3 k, a signed byte `(s8)` in the C), an item row's use spell (+0x16), a weapon-spell row's spell (+0), a monster
   row's four slots. They keep the **low byte**; the **high byte** is a u8 in a sidecar plane of the SPELLS window (section 4 rows). The id is
   `byte | hi << 8`. A Saturn save loads with every hi byte 0 (the plain load). A store writes both (`SPELL_UPUT`, `pc_spell_put`). 0 is "no spell",
   0xFFFF reserved (-1 as an s16, the AI's "none").
2. **Variables that are already 16 bits or more**: `ACT_SPELL` (X013, `VAR16S(0x06087E8A)`), the action list (`ACT_F4C + 2`, s16), the AI's act
   array (`s16 *act`), the menu entries (`SPELL_ID(k)`, s32 words in X011/X021), script words (`PUT`/`cmd_word`, s16). **Nothing to widen**; ids
   above 32,767 are negative as an s16, which matters only to a signed compare (none found: every one is `==` or a `(u16)`/`(u32)` range).
3. **Local pair lists** `{id, level}` in AI and menu code: `u8` arrays become `spell_t` (u8 on the Saturn, u16 on the PC): X012's `out` lists, `sp[4][2]`,
   `MagicFrame`, the heal plan record (`HR_SZ` 6 or 8 bytes), X017's `ids[4]`.
4. **Tables indexed by the id**: X002's rows (`x002_spell_row`: ids from `PC_SPELL_ORIG_N` = 74, the PD's 77, up read `PC_SZ_SPELL_ROWS`, 20 B each; below it the
   original's code, so ids 74-255 (garbage rows on the Saturn) now read the PC table, zeros until the data side fills them), the menu icon offsets
   (`SPELL_ICON_OFS`: ids from 75 up read `PC_SZ_SPELL_ICONS`: X011, X021, X017, X032), the effect slots (below).

**The effect word.** X013's `x013_fx_code` builds spell | level << 8 (16 bits, 0x8000 = a special) and X014/X044's `x014_effect_slot` reads only its low byte
(`% 74`). A wide id can't ride in it, so X013 notes the full id in `PC_SPELL_FXID` each time it builds a word and the slot lookup takes it when its low byte is
the word's (`pc_spell_fx_id`); from 74 (the PD's 78) up the slot is `PC_SZ_FX_SPELL[id]` (docs/PC_SIZES.md P9; zeros until phase 4's fill or the data side).

**Text.** X003's code 21 (`x003_expand`) masked the id with 127; with the switch on it masks 0xFFFF. `bank_spell_msg(sp)` stays `0x4D2 + sp` and the
description lines `0x35C + id` (X011, X021, X017) too: the message tables have no such entries for a wide id (the item names follow the spells'), so the PC's message
data needs its own names for them: **a question for the data side, not an engine change** (see the handover).

**Records copied whole** (`x002_record_save/load`, X002's carry-over, `x012_monster_init`): the four hi bytes follow (`pc_spell_unit_copy`, `pc_spell_unit_from_mon`).
The key of the unit plane is the record's address, `(address - 0x0602BAA0) / 0xB0` = the unit id (monsters 128-187, characters 0-59, the copy 127). Phase 11 (1,024 characters)
replaces `pc_spell_unit_i` when the records move.

**Table of sites.** idsites (export of main c591bf24, 420 lines; the line numbers are that export's): converted = the line is now a `SPELL_*` accessor, a `spell_t` array or a PC table; "narrow" = left as it is.

| Module | Lines | Converted | Stays narrow, because |
|---|---|---|---|
| X002 | 17 | 906 item spell type, 1078 spell row, 1089-1095 learn, 1471/1499 recompute (weapon spell), record copies (not listed by idsites) | 39 the Acid Breath element byte is data in the Saturn's own row 36; 514, 1619-1629 copies to and from the save buffer keep the record's bytes (the sidecar is saved whole by the PC container) |
| X013 | 85 | 459-486 `x013_fx_code`/`x013_spell_fx` (the effect word), 2941 item spell | the other 80: `ACT_SPELL` and the F4C list are s16, ids compare with the original's constants (`== 44`, `(u16)(sp - 17) <= 1`), `x002_spell((s16)spell)` passes 16 bits, `x013_split_spell` and `x013_random_summon` read the s8 list of the 12 summons (original ids), script words (`x013_cmd4(37, ACT_SPELL ...)`) are s16 |
| X012 | 51 | 311-316, 989, 996, 3684-3700, 4213 item spells; 1873, 1899, 2335, 4539-4541 pair lists (spell_t); 2651-2666 monster init (high bytes); 5042 ring | 295, 303, 1231, 1504-1507, 2733, 2932-2950, 3413-3512, 4011, 4217-4678 pass or compare an s16 `sp`/`act[1]` (already 16 bits); 467, 1055 are map and stat reads (idsites false hits); 2637, 2642 clear a record: the hi bytes are set by `pc_spell_unit_from_mon` |
| X008 | 43 | 1836-1840 level-up message, 2009, 2021 magic menu, 2130, 2460 item spells, 2627, 2657 panels | 1497-1507 item events; 1619-1630 `x008_field_effect(u32 k)` compares original ids; 1658, 1705 `(s16)k` cast to the row lookup (16 bits suffice); 2022-2050 compare/pass an s32 `sp` |
| X011, X021 | 35 + 36 | spell pick (record slots), `x011_icons_build` icon offsets (`SPELL_ICON_OFS`), X021's first-slot test | `SPELL_ID`/`SPELL_LVL` are s32 menu words; the level callbacks `(lvl << 8) + sel` carry the entry number, not an id; compares of the menu levels |
| X017 | 24 | 336 count, 376 icon, 981-984, 1619-1622, 1951 reads and `ids[]` as spell_t | 293-301 level marks (levels, not ids); 362-392 `x017_icon`'s id is s32 (kind 1 takes the spell, the table is converted); 1627, 1634 pass a spell_t |
| X014 | 15 | 2723-2728 level-up message; 9127-9139 `x014_effect_slot` | 862-864, 1081 `x014_effect_load` pass the s32 word to the slot (converted inside); 2114 `x014_cmd_arg4` reads a script word (s16); 9151 `is38` passes the word; `x014_const_74` (the count the debug viewer X046 steps through) stays 74/78: the viewer lists the original's effects |
| X044 | 5 | 3189-3192 `x044_effect_slot` (the twin of X014's) | 3204 `is38` |
| X031, X033 | 6 + 6 | the level-up's learned spell: the row's id with its hi byte (`pc_spell_get`), the three slot compares and the store | 76/83 new-game record writes, 250/277 class stat copies (not spells). The wide path reads the row's byte as unsigned (the original's `(s8)` made ids 128-255 never equal a record byte) |
| X003 | 4 | 1557 text code 21 | 982, 2057 pass message numbers; 1538 name copy |
| X032 | 10 (S3 file 4) | 3263 icon table | 3176/3178 `(s16)spell` and the message (`SPELL_NAME_MSG + id`: data); 1156-1206 name entry copies; the PD's `decomp/pd/x032.c` copy (6) is a follow-up |
| X007 | 9 (phase 7 follow-up) | `x007_entry_reach` (slot `SPELL_UGETI`, item `SPELL_ITEM`), `x007_target_pick` (item and equipped-item spells), `x007_player_turn` (slot count, `SPELL_UGET(q)` for the row and `act[1]`, the two item checks) | `act[1]` of a spell command is already s16 |

**Not converted (follow-up, outside the plan's module list or off limits):** X026 (4: `FACE_SPELL(f, k)` reads record +0x24.. through a face struct: needs the struct's source), X045 (6: compare `sp` to original ids and `(s16)sp`:
narrow as above), X046 (3: debug viewer), `splitbtl.c` (4: the split-battle snapshot stores record bytes; on the PC the sidecar is saved whole by the container, so a snapshot restored later
needs the hi bytes of the same moment: a design point for the PC session), bprep (7, off limits), banks.c/banks.h (3: `bank_spell_msg` stays), bestiary (2: its own spell list), X018, X019, the scene C
and scene libraries (21 + 8 immediates: passed to the engine as s16/s32, nothing to change), `decomp/pd/x026.c`, `decomp/pd/x032.c`, the scenes' `x1btl*` files.
## Phase 2 (47b): the combat defender above 512 polygons (30 Nov 2026)

Cause and fix: ENGINE_NOTES "The combat polygon limit, cause" and PC_SIZES P30. PC only: `pc_model_polys` (sf3.h) is the polygons a combat model
may have (the platform sets it; 0 = 512; clamped to 640). X014 and X044 `models_init` point the gouraud records (PC_SZ_GOU_RECS) and shade table
(PC_SZ_GOU_SHADE) into the PC_SZ range, `model_load` puts the far side's base at 0xFA00 + the limit, `gouraud_number` caps at the limit and a polygon
past it takes the side's last record. The Saturn compiles none of it.

## 8. Classes and tiers, `OPT_WIDE_CLASSES` (phase 9, 30 Nov 2026; `decomp/include/wide_classes.h`)

**What a class id is in the game.** The record byte +0x78 (a character's class; a monster's legacy monster id: `registry_monsters.h`), the class rows' +1
(X031/X033, 123 B), the second promotion rows' +1/+2 (X024, 4 B), the new game's start rows' +1 (X031/X033, 32 B); the tier is derived from id ranges
(above 31 tier 1, above 71 tier 2; X002's `x002_class_tier`, X013's EXP and level rules, X024's promotion, X033's level-up curves, X007/X008's equip test).
The record, the rows and the Saturn save keep their shape, so a wide class is `byte | hi << 8` with the high byte in a sidecar plane (the spells' recipe).
**Monsters reuse the monster Extension**: a monster's class-like byte is its legacy id (every special-case compare reads it) and its wide type is the
halfword at +0x72 (`MON_ID`), so no class plane is kept for monster units (their hi byte stays 0) and `U_CLASS(r)` of a monster is still the legacy byte.

**Planes** (window `PC_IDX_CLASSES` 0x23200000, sub-blocks of 0x20000):

| Sub-block | Name | Holds | Kind |
|---|---|---|---|
| 0 | `CLASS_PL_UNIT` | u8 hi byte of a unit record's class: unit index (record address - 0x0602BAA0) / 0xB0, 0-255 | game state: the container saves it with the records; a Saturn save loads it empty |
| 1 | `CLASS_PL_TIER` | u8 per class id: bits 0-1 tier + 1 (0 = the range rule), bit 4 healer class (ids from 256) | data (the mod's class table) |
| 2 | `CLASS_PL_PROMO` | u16 per class id: the first promotion's target + 1 (0 = class + 32) | data |
| 3 | `CLASS_PL_ROW` | u8 hi byte of a class row's class: row number (address - CLASS_ROWS) / 123 (8,192 rows) | data |
| 4 | `CLASS_PL_P2` | u8 hi bytes of the second promotion rows: row * 2 (class), row * 2 + 1 (next class) | data |
| 5 | `CLASS_PL_START` | u8 hi byte of a start row's class: row number (address - START_FORCE) / 32 | data |

With every plane empty the PC acts as the original (tier from the ranges, promotion class + 32, hi bytes 0), so switching the option on without data changes nothing.
Accessors (`CLS_REC`, `CLS_PUT`, `CLS_NAME`, `CLS_GT31/GT71/LE31/LE71`, `CLS_PROMO1`, `CLS_ROW_IS`, `CLS_ROW_CLS`, `CLS_START`, `CLS_TRY/CLS_UNDO`) are the original
expression on the Saturn (compared: the SH-2 objects of every changed module are byte-identical to main's); the wide operand uses the inline `pc_cls_*` helpers.

**Sites.** idsites (export 50aff43b; line numbers there are older than main's):

| Module | Converted | Stays narrow, because |
|---|---|---|
| X002 | `x002_eff_level`, `x002_class_tier`, `x002_can_equip` (tier tests, record class); `x002_record_save/load` and the new game's three record copies carry the hi byte | friendship rows and `id <= 59` are characters (phase 11); 1430-1432, 1576-1586 buffer copies: the container saves the plane whole |
| X013 | `U_CLASS` is now `CLS_REC` (all uses read the wide class; a monster still reads its legacy byte); EXP tiers 1539-1542, 2076-2080, level cap 737, 1387; `x013_is_healer_class` (ids from 256 take the plane's bit) and its `(s8)` caller | boss and special-case compares (`c == 86 / 106 / 164`, 145, 162, 166, 185, 187, `MON_LEGACY(...)`) are monster legacy ids; 1642 debug number; `else if (U_CLASS(ra) > 63)` is the original's tier bug (FIX_EXP_TIERS off): kept as an id compare |
| X024 | `x024_can_promote`, `x024_next_class` (tier tests, first promotion `CLS_PROMO1`, second promotion rows `P2_CLS`/`P2_NEXT`), the class panels' names | the rows' character byte and the 0xFF end mark are characters (phase 11); the table's 0xFF end stays the original's |
| X031, X033 | `class_row` (`CLS_ROW_IS`), `set_class` store, `level_up` and `promotion` reads and tiers, new game's start class (`CLS_START`, the PD's start row search `CLS_ROW_CLS`) | the PD start's `p[1] >= 0x48` (a tier-2 test on a row byte: reached only with OPT_PD_START_PROMOTED) |
| X007, X008 | class name, "equip if promoted" (`CLS_TRY/UNDO`: on the PC the promoted class is `pc_cls_promo`, not +32), X007's "class 6 or 38" test | monster sound keys (`MON_ID`, legacy compares) |
| X017 | class name texts (`CLS_NAME`: the wide class first, else `MON_ID`) | the 125 parameter passes are unit ids (idsites false hits); `x017_npc_face` is for monsters; `x017_face`'s tier read goes through `x002_class_tier` (converted) |

**Not converted in phase 9 (outside the plan's module list):** X008's other sites, X012 (12), X027 (13), X011 (12), X023 (10), X003 (9), X014, X015, X018, X019, X032 and `pd/x032`, X026, X044, X045, X046,
banks, splitbtl, campsel, scenes and their libraries. This paragraph said "none of them has a tier rule": **that was wrong** (review B, 2 Dec 2026). The scenes' churches promote by `0x1f < cls` and
`cls + 0x20`, the shops' "equip once promoted" adds 32, and X023, X026, X027, X018 and the S1/S2/S3 scenes test the tiers by id range. Those sites are section 9.
**Data question.** The class name message is `0x19F + class` (S1: 0x19C): a class above 255 needs names in the PC's message data (the same question as the spells'): the data side's.
## Phase 4 (46b): X005 pool, X006 block window, effect slots (30 Nov 2026)

PC only (docs/PC_SIZES.md section 6; `decomp/include/pc_sizes.h`): `pc_objects` (80 to 256), `pc_view_blocks` (8 to 16, the O99 window), `pc_fx_slots_own`.
The Saturn objects of x005, x006, x007, x008, x014, x022, x044 are cmp-identical to main's.

## Before moving or widening anything: the range search (2 Dec 2026)

Reviews A and B (2 Dec 2026) found what the phases' own searches missed: 13 scene functions that read X006's window at the Saturn's addresses, and
14 sites that still read a widened id as a byte. Both searches had covered "the module that owns the data" under one spelling. Two tools now do the search:

- **`python -I tools/decomp/range_readers.py LO-HI [--stride N --count M] [--counts 64,80]`** (about 10 s for the C side, 1-3 min with the original binaries).
  Every reader and writer of an address range in ALL C (modules, decomp/s3 LIB/LIBSYM, the per-scene C of S1/S2/S3/PD, EFFECT.BIN C, 1ST, include;
  tools/port and tools/decomp too), in every spelling: `0x0604AD00`, `0x604ad00`, the cache-through `0x2604AD00`, a `#define` that evaluates into the range,
  `base + offset`, a macro body and its uses; each hit names its function (and the ORIG address it replaces). And every 32-bit word of the original files in
  Work\S1, S2, S3, PD (modules, 1ST, EFFECT.BIN, every scene file; read at run time), each marked C (the build report's slot is C, or the module's ORIG list has the
  function) or "kept original" (the function runs from the disc's bytes and keeps the Saturn address and counts whatever the C says). `--counts` lists the
  lines of the hit functions that use the table's bounds and strides as candidates. `--ref REV` searches a git revision (a before/after).
- **Rule.** A PC_SZ move, a table resize or an id widening is committed only with this tool's output in its handover, **the search scope written down** (the
  ranges, the spellings, which discs) and every hit explained (converted, "stays because ...", or "kept original: the PC runs it from disc bytes, see SF3PC"). A table
  that other code reaches through a pointer variable (X006's six block pointers) is named by its pointer words too: search those as ranges. Its limits: literal pools
  only (an address built from halves in a register is not seen), and the module C status of S1/S2 modules and of the other discs' 1ST is "?" (read the disc build's report).
- **`python -I tools/decomp/narrow_lint.py`** (4 s; `--list` shows every hit and whether it is allowlisted): the narrow forms of the widened ids. Rules: CLASS_W / CLASS_R
  (the byte at record +0x78), PROMOTE32 (`+= 32`, `cls + 32`), CLASS_TIER (31 / 71 / 72), SPELL_MASK (0x7F / 0xFF and 74 / 75 / 77 next to a spell), ID_MASK, SHOP_LIST
  (`SHOP_LISTS[...]`, the 41 lists' bound), MON_BOUND (212), RECMOVE (below). A line it flags is either converted (the accessor of the kind's header: CLS_REC, CLS_PUT, CLS_TRY, CLS_UNDO,
  CLS_GT31 ..., MON_ID, MON_SET_ID, SPELL_UGET ...) or added to `tools/decomp/narrow_lint_allow.json` with a reason ("by design: ...", "not a unit record: ...", or
  "fix pending: <branch>", which that branch deletes when it converts the site). A new narrow site fails the nightly `fast` step. The Ghidra-drafted scenes spell the byte
  `*(byte *)(p + 0x78)`; a class held in a local (`bVar3`) is seen only where it is read from the record on the same line, so a converted read does not make the later
  tests safe: read the function.

## Record movers: the checklist (2 Dec 2026)

A wide id's high part lives in a plane outside the 0xB0-byte unit record (CLASS_PL_UNIT, SPELL_PL_UNIT: element = unit index), so everything that clears, copies, imports
or exports a whole record must clear, copy or restore the planes too (review B 1-4: the carry-over, the New Game clear, the scratch record, monster_init). Every new
sidecar design answers each line (the lint's RECMOVE rule lists the callers: `narrow_lint.py --list --rule RECMOVE`). Unit records are 0x0602BAA0 (monsters, units 128-187) and
0x06033BE0 (characters 0-59) + unit * 0xB0; unit 127 is the copy slot.

| Mover | Where | What it must do with the planes | State (2 Dec 2026) |
|---|---|---|---|
| Save container write / read | x002_save_data, x002.c:494-526; `pc_save_out` / `pc_save_in` x002.c:553/573 | planes of units 0-59 into and out of the container | converted |
| Import of an earlier scenario's characters | x002_carry_over (export 32), X032 `x002_carry` / `su_carry` / `su_import` (x039.c) | the carried characters' elements from the file's container only (`WIDE_CHARS_IN`), the others kept; 31 to 7 by the in-C copies | review B 1, converted (wfix, section 9) |
| New Game | x002_new_game (x002.c, `clear_words(0x06033BE0 ...)`), banks.c bank_new_game | zero elements 188-247 of both planes with the records (`WIDE_UNITS_CLEAR`) | review B 2, converted (wfix) |
| Scratch record | x002_record_backup / x002_record_load (exports 34/35), X1BTL221 | the scratch record has its own element, 127, in both planes | review B 3, converted (wfix) |
| Monster set-up | x012_monster_init | clears the class plane element too (`pc_cls_unit_clear`) | review B 4, converted (wfix) |
| Single record save / load | x002_record_save / x002_record_load | copy the unit's elements (`pc_spell_unit_copy`, `pc_cls_*`) | converted |
| Battle snapshot, preparation copy | splitbtl.c, bprep.c | known and left (documented) | left |
| Tools | tools/sf3save.py, tools/save_unified.py, tools/savemap.py (save files), tools/editor (records), SF3PC `savewide.cpp` (KINDS) | read and write the plane sections with the records | check when a plane is added |

A new mover is added to this table in the commit that adds it; a line the RECMOVE rule flags and this table does not name is a gap.

## 9. Review fixes (branch wide-ids-fixes, 2 Dec 2026): record movers, scene tiers, monster type writes, the PD's spell lists

Review B (`Work/runs/agents/2026-12-02_widerev_b.md`) found narrow forms outside the converted modules; each finding was re-checked against the code first (all 14 held, plus the items below).
`decomp/include/wide_units.h` is the helper header: `WIDE_UNITS_CLEAR(first, n)` zeroes the planes of units first .. first + n - 1 (nothing on the Saturn); `WIDE_CHARS_IN(buf, first, n)` is
`pc_save_in(buf)` for characters first .. first + n - 1 only (`pc_save_in` restores all 60, so it notes the others' elements first and puts them back); `WIDE_KEEP_*` do the same for records kept across a load.

| Mover | Fix |
|---|---|
| `x002_carry_over` (export 32; review 1) | `WIDE_CHARS_IN` after each branch's record copy: F310 characters 0-19, F320 0-39 (20-39 without flag 0x160), before the 31 / 7 copies, F330 0-59 (the PD's import 0-58). `su_carry`: `WIDE_CHAR_IN(buf, c)` for each extra character of a unified file. **Found while fixing**: F320's three `pc_*_unit_copy` calls had src and dst swapped (`x002_copy(a, b, n, 0)` copies b to a, `pc_*_unit_copy(src, dst)`): fixed |
| `su_import` (X032's new game taking the scenario before's file) | the kept new-game records' planes noted before `x002_load` and put back (`WIDE_KEEP_NOTE/BACK`): `pc_save_in` would overwrite them from the source file (not on the review's list) |
| `x002_new_game`, `x002_load` (review 2) | `WIDE_UNITS_CLEAR(128, 120)` / `(128, 60)` beside the clears of the 120 / 60 records |
| `bank_new_game` (review 2) | each cleared character record's planes (not the carried heroes, not under `keep`) and the `keep` branch's cleared rows |
| `x012_monster_init` (review 4) | `pc_cls_unit_clear(r)`: a carry-over's copy of character 31 into MON_REC(0x80) left a hi byte in that unit's class element |
| scratch record 0x06030EF0 (exports 34/35; review 3) | element 127 of both planes (`pc_spell_unit_i`, `pc_cls_unit_i`): the spells were skipped (off the grid), the classes sat in cell 122 by accident |

**Tiers and promotion by id range** (review 6, 7, 8), with `CLS_GT31/GT71/LE31/LE71` on `CLS_REC`, `CLS_PROMO1`, `CLS_TRY/CLS_UNDO` and `CLS_P78(p)` (a pointer to +0x78, as the Ghidra-style scenes hold it):
the S1 and S2 churches (`s1_aspi_c_0605ECE8`, `s2_2balch_0605ECA8`: already promoted, the target, the names) and the PD's promote helper (`x1f3bkup.c f_06060110`); the equip-if-promoted tests
(S1 x1my_rm, x1my_rm2, x1rinoin, lib_scnpipe_s1 two sites, S2 x1s_rm51, x1shop_t, x1stin, lib_scnpipe_s2 two sites, X027's blacksmith; the review listed 10: S1's second library site at `pbVar11` was missed);
S3 `lib_town1.c` (raise cost, the second-promotion test, names), S1 `lib_scnpipe_s1.c` and S2 `lib_scnpipe_s2.c` (raise cost, the promotable count, the panels' names and promoted names, the promotion preview),
`x1jasn00.c`, `x1lecha.c`, `x1btlahl.c`, `x1lemo3j.c`, S2 `x1atbtl2.c`, `x1btl229.c`; X026's HQ sort level and promotion panel, X018's debug promote (own P2 macros: its copy of the table is at 0x06089F00).
`x1stamp.c` (S2, `class == '$'`) came from the sweep: a wide class 292 has the low byte 36, now `CLS_REC(...) == '$'`. `> 72` tests (blacksmith, the church) keep the original's exclusion of class 72.

**Class names** (review 9): X022's three join messages, X025, X035, X018's member row, X026's panels, bprep's member panel, `bank_s1_x022_join` and the scenes' name arguments use `CLS_REC` (a character's class), not `CLS_NAME`:
that reads `MON_ID`, which would change the Saturn object with OPT_WIDE_MONSTER_IDS on. The names themselves (0x19F + class) stay the data side's question.

**Stay narrow, each with its reason in `tools/decomp/narrow_lint_allow.json`:** the HQ figure calls by the class byte (`sc_unit_figure_*`, `lib_town2.c`, X1ASPI_H, X1BEERJI and the 12 `f_xxxxxxxx(*(byte *)(rec + 0x78))` calls of the *_J scenes
and X1SHOP_T / X1STJI: monster units, u > 127, whose byte is the legacy monster id the figure table is keyed by); X023's and X027's `panel_class`, `next_class`, `promo_panel` (no caller);
X032's file menu (`p[120] << 8 | c`, the sort key, and `r[70] = lead[120]`, the listed leader's class: both read the save buffer's own record, which has no hi byte; a wide class lists by its low byte).

**Monsters** (review 12, 13): `x1btl329.c unit88_join / unit88_hold` and X046's debug model test write the type with `MON_SET_ID` (with OPT_WIDE_MONSTER_IDS the record's +0x72 holds the type, `MON_ID` reads it).
With the switch off it is `rec[0x78] = id`: the Saturn objects are identical. With it on, the changed bytes are those two functions and X046's.

**Spells** (review 10, 11): S2 battle 219's learned-spell messages read `SPELL_UGET` (as X008's level-up message). The PD's two copies of X012's spell list (`pd_btlp02_0606105C`, `x1btlp07.c f_06061368`) write byte pairs
that original SH-2 callers read: a slot with a hi byte is **left out of the list** (`SPELL_IS_WIDE`), instead of being offered as its low byte's other spell. Widening those lists needs their callers in C (a question for the user, wfix handover).

**Shops** (review 14): `x023_wide_list` falls back to `SHOP_LISTS[row]` only for a row below the original's 41; a row past it with no entry is an empty list.

**Idsites verdicts of the rows touched** (each row a site above; the lines of the c591bf24 export drifted): converted = section above; narrow with reason = the allowlist entry.
