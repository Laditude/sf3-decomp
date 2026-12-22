# Registry sites: the C and data that depend on the item and character counts

Step B1 of the Definitive milestone (11 Nov 2026; `STRUCTURE.md` §3a, §9). The registries (`REGISTRY.md`) give every
item and character an id, and `tools/registry/gen_headers.py` writes the named constants to
`decomp/include/registry_items.h` and `registry_chars.h`. `registry_chars.h` is included since 9 Dec 2026 (by `char_ext.h`, phase 1 of
the Extended characters); `registry_items.h` through banks.h, and since 21 Dec 2026 (the Extended items' step 1) by save_unified.h and weapon_colours.h too. This file lists the C
that will include them: every place that encodes the item count or id width, or the character count. With the
registry options off, every constant keeps the original's value, so wiring a site in changes no build.

**How the list was made.**
- Searches of the module C (`decomp/s3/x0*.c`, `1st*.c`, about 89,000 lines) and the scene C of all four discs
  (`decomp/s3/scenes`, `decomp/s1|s2|pd/scenes`). Every hit was read in context; the function is the C function with
  its original address (`ORIG()`).
- The binary tables were checked against the S3 files.
- The research from SF3X: `patches/sf3x/roster_limit_sites.csv` (86 rows, cross-checked in §2.5),
  `patches/sf3x/ROSTER.md` and `tools/port/items.py`.
- Calls through function tables were not traced.

Line numbers are those of 11 Nov 2026; the function names are stable.

## 1. Items

### 1.1 Id width: the mask 0x1FF (no change needed)

The merged table ends at 0x13D, and the free ids run to 0x1FF (`REGISTRY.md` §1). An item word keeps the id in its low
9 bits; bit 0x4000 marks a cracked item (X002 exports 47 and 48). So **no mask changes**: each `& 0x1FF` becomes
`& ITEM_ID_MASK`, a rename only. Ids past 0x1FF would need the word's flag bits moved, in every format below (records,
lists, chests, monster drops).

| Module | Lines | Functions |
|---|---|---|
| X002 | 7 | item_row (0x0602BC48), equip, count, count_set, deal_add, deal_count, depot_count |
| X003 | 1 | expand (a message's item argument, code 2) |
| X007 | 17 | item_count, item_discard, item_equip, item_give, equip_screen, items_receive, search |
| X008 | 18 | use_event, use_item, item_use, item_give, item_drop, item_equip, info_panel, equip_ask, list_draw, item_count |
| X011 / X021 | 5 + 5 | label, icons_build, desc, enabled (the same icon-menu library twice) |
| X012 | 7 | item_reach, mark_item_range, list_item_targets, weapon_range, usable_items (2), ai_item |
| X013 | 4 | ko (3), use_item |
| X017 | 7 | icon, worn_view, items_view, page_class, page_desc (3) |
| X023 / X024 / X026 / X027 | 17 / 4 / 11 / 20 | the shop, church, HQ and blacksmith copies of icons4_draw, panel_items, item_info, slot_pick, usable, item_list; X023 sell and repair; X026 grid_build and deposit; X027 equip_offer, new_order, choose |
| X035 | 8 | item_info, panel, item_pick, nothing_entry |
| **total** | **about 130** | |

X032's copy of the icon-menu library (`x032_icon_label`, `x032_desc`) adds 0x51C and 0x3A6 to the word without the mask.
Other `0x1FF` in the C is not an item: X002's warp table (scene ids), 1ST's sound ids, X014's number print, and the
512-entry loops of the scene library.

**Done (21 Dec 2026, xit1: the Extended items' step 1).** Every item-id mask in the module C and the shared headers is
`& ITEM_ID_MASK` (also `&= ITEM_ID_MASK` and `& ~ITEM_ID_MASK`): 172 lines, counted on main 8ebdb46b. Beside the table's
modules (whose counts have grown since 11 Nov) they include sites written since: bprep.c (7: the Battle Preparation's
depot), bestiary.c (7: a monster's items and drop), x014.c and x044.c (2 each: the Silver Beak's combat look), banks.c (2:
the PC's store counts), the PD's X026 (2) and the headers banks.h (`BANK_ITEM_OPEN`, which also names the id limit
`ITEM_ID_LIMIT`), damage_estimate.h, save_unified.h (`su_widen_body`), weapon_colours.h and wide_spells.h (`SPELL_ITEM`).
Left as they are: comments, the non-item `0x1FF` above (X002's warp table, 1ST's sound ids, X014's polygon count,
town_song.h's warp walk, X018's flag bytes), X032's unmasked sites, and the scene C of all four discs (about 127 `0x1FF`
hits in 45 files on 8 Dec; at the 512 step the mask is the same, so nothing there needs it). Objects byte-identical (the
macro is `0x1FF`).

### 1.2 The item count (300): must follow `ITEM_COUNT`

| Site | Line | Expression | What |
|---|---|---|---|
| x002_rare_init@0x0602C0B4 | x002.c:809 | `i < 300` | builds the byte-counter index (RARE_INDEX) at new game |
| x002_count@0x0602C140, x002_count_set@0x0602C1A0 | 828, 840 | `k > 299` returns -1 | the depot and deals counts |
| x023_deals_list@0x0607ADDC, x027_deals_list@0x060794A8 | x023.c:1364/1367, x027.c:662/665 | `k <= 0x12B` (2 loops each) | the deals a shop offers |
| x026_depot_count@0x0607CDC4 | x026.c:2041/2044 | `k <= 0x12B` (2 loops) | the depot's list |
| x046_weapon_item@0x06041414 | x046.c:279 | `i <= 0x12B`, else 0x12C | debug: the first item of a weapon type |
| x018_items@0x06088D90 | x018.c:540/546/567 | `1..0x12B` | debug: the item menu ("Itm") |

(21 Dec 2026, xit1) The deals and depot loops read `BANK_ITEM_LAST` since the banks (12 Nov). x002_rare_init, x002_count and
x002_count_set now name their numbers: S3's table (`ITEM_COUNT_REFERENCE`, `ITEM_ROWS_REFERENCE`, `ITEM_RARE_FIRST_REFERENCE`,
`ITEM_COUNTS_BYTES_REFERENCE`, the tables' `ITEM_*_REFERENCE` addresses) and `BANK_ITEM_FIRST` for "past item 299". banks.h's
`BANK_ITEM_ROWS_N`, `BANK_ITEM_LAST` and `BANK_X026_ITEM_ICONS` follow `BANK_ITEM_COUNT` (318; 512 with `OPT_EXTENDED_ITEMS`).
The two debug sites stay at S3's 0x12B.

### 1.3 Tables and buffers sized by the count

| Table | Where | Size | Note |
|---|---|---|---|
| Item rows | X002 0x0602D54C | 300 x 24 = 7,200 | **ends at 0x0602F16C, where the spell table starts**: the merged 318 rows (7,632) need a new home (X002 is resident) |
| Byte-counter index | RAM 0x06036520 | 300 | right after the character records |
| Depot, deals | RAM 0x060311A0, 0x06030DF0 | 256 each | nibbles for 0-299 (bytes 0-149), byte counters 150-255; saved (`SAVE_FORMAT.md`) |
| Icon offsets | X011 0x0606BAAC (file 0x3AAC) | 300 x 4 | read through X011's data word 5 (pointer at 0x0606803C) by X008, X011, X017, X021, X023, X024, X026, X027 |
| Icon offset copies | X021 (file 0x2124), X026 0x0607D758, X032 0x060905B4 | 300 x 4 | each its own copy |
| Icons | ITEM_CG.DAT, loaded to 0x002D0000 | 96,380 bytes | 18 more icons; what lies past 0x002E787C must be checked |
| Item names | message 0x51C + id | 300 | 0x51C-0x647; the **monster names start at 0x648** |
| Item descriptions | message 0x3A6 + id | 300 | 0x3A6-0x4D1; the **spell names start at 0x4D2** |
| X023 DEALS | 0x0607EAD0 | 311 + end | listed deals; ICON7 at 0x0607EFB0 follows. Holds every rare item (S3: 207) |
| X027 DEALS | 0x0607E880 | 311 + end | the same; ICON7 at 0x0607ED60 |
| X026 DEPOT_KINDS | 0x0607F750 | count + 1 words | 300 reach 0x0607FC04 and 318 reach 0x0607FC4C, past the module's variables: check what the HQ keeps there |
| X026 SORT_TMP | 0x0607F370 | s16 x half the equipment kinds | x026_sort's merge buffer holds the left half; DEPOT_MSG follows at 0x0607F4A8, so 156 fit (312 equipment kinds in the depot) |

The text sites that add 0x51C or 0x3A6 (about 30) are in X003 (expand), X008 (info_panel), X011, X021 and X032 (label,
desc), X017 (worn_view, items_view, page_desc), X018 (items), X023, X026 and X027 (pick, item_info, slot_pick,
depot_pick) and X035 (item_info, panel). Weapon type names (0x81B + type, 0x82 of them) are read in X017 page_class.
A merged table needs its own text layout: `REGISTRY.md` §1.6.

### 1.4 Data that holds item ids (the values change for S1/S2 data, not the sizes)

Item words in data: the records (+0x2C-+0x37), the depot and deals, X033's start rows (+4-+0xB), X019's monster
records (+28-+38 equipment and items, +58 the drop), the battle placements' held item (+16), the scene event tables'
chest rows (action 0x100 / 0x101, item at +0x0A), X023's shop, deal and haggle lists (u32, 0-ended), X027's blacksmith
tables (0x0607CEE4, 0x0607D830) and the promotion rows' items in X018, X023, X024 and X027. S3 and PD data keep their
ids. S1 and S2 data are remapped through the registry's map (`Work/registry/items_remap.csv`), as SF3X's port did
(`tools/port/items.py` knows every one of these formats).

### 1.5 Ids the C names by number

**S3 scene C** (ids stay; the constants in `registry_items.h` name them):

| File | Ids |
|---|---|
| x1btl303, 306, 312 (2), 319 (3), 323 | the ruin maps 0xE9, 0xEA, 0xEB, 0xED, 0xEE (`sc_force_has_item`) |
| x1asbrk3 | 121 (0x79), given and stored |
| x1dst_i | 0x5E, given |
| x1dlmant | 0x128 (`(*p & 0x1ff) == 0x128`) |
| x1shop_t | `remove_item(0, -1)` |

**S1 and S2 scene C:** these files were decompiled from SF3X's ported banks, so they hold **SF3X's ids** for the S1- and
S2-only items (0x1D0-0x1DB, 0x1E0-0x1E5). With the registry's ids, every one changes to a named constant:

| Disc | File | Literal (SF3X id) | Registry constant |
|---|---|---|---|
| S1 | x1btl105.c:640 | 0x1D6 | ITEM_S1_RUIN_MAP_1 |
| S1 | x1btl107.c:66 | 0x1D7 | ITEM_S1_RUIN_MAP_2 |
| S1 | x1btl111.c:385, 466; x1btl112.c:286, 393 | 0x1D3 (record +0x2C scan) | ITEM_S1_ELBESEM_ORB_BOUND |
| S1 | x1btl114.c:1062 | 0x1D8 | ITEM_S1_RUIN_MAP_3 |
| S1 | x1btl117.c:65 | 0x1D9 | ITEM_S1_RUIN_MAP_4 |
| S1 | x1btl122.c:315, 436 | 0x1DA | ITEM_S1_RUIN_MAP_5 |
| S1 | x1btl122.c:1151 | 0x1D3 (message argument) | ITEM_S1_ELBESEM_ORB_BOUND |
| S1 | x1btl127.c:361 | 0x1DB | ITEM_S1_RUIN_MAP_6 |
| S2 | x1btl202.c:812; x1btl203.c:490, 615 | 0x1E0 | ITEM_S2_RUIN_MAP_1 |
| S2 | x1btl209.c:984, 1143 | 0x1E1 | ITEM_S2_RUIN_MAP_2 |
| S2 | x1btl214.c:789, 865 | 0x1E2 | ITEM_S2_RUIN_MAP_3 |
| S2 | x1btl217.c:999, 1028 | 0x1E3 | ITEM_S2_RUIN_MAP_4 |
| S2 | x1btl224.c:531, 643; x1airo.c:79, 86 | 0x1E4 | ITEM_S2_RUIN_MAP_5 |
| S2 | x1btl227.c:52, 53, 261, 304 | 0x1E5 | ITEM_S2_RUIN_MAP_6 |

That is 12 S1 sites and 17 S2 sites. `x1btl110` and `x1btl198`'s `(0x3e, 0x110, 0x1d0)` are coordinates, not an item.
The S1/S2 literals in S3's range keep their ids (the same items):
- S1: 0xE1, 0x57, 0xDE, 0x4A, 0xAD, 0xEF, `remove_item(0x80, 0)`.
- S2: 0xE1, 0xF0, 0xEF, 0xE2, 0xF2, 0xF5, 0x5D, 0xF1, 0x5F, 0xDE, 0x4A.

SF3X redirected S1's X1RINJIN storage fallback from S1's bound Orb to 0xEF (`tools/port/port_scenes.py`): the C keeps
0xEF.

### 1.6 Item masks in the scene library

- **S3:** about 47 hits in 19 files. They are the library's church and blacksmith item code: `lib_scn01` (S01 church
  macros), `lib_scnpipe` (5), `lib_town1:268`, `lib_xdisc:360`, and the Ghidra-form copies of the same function in
  x1dst_c, x1fnka01, x1fnka6, x1gl_c, x1howin, x1lecha, x1maya_c, x1ohra_c and x1shop_t (also x1shop_t's depot and
  list code).
- **S1:** 11 hits in 3 files. **S2:** 64 hits in 20 files. They are the same library code.
- **PD:** none.
- **Not items:** lib_battle2, lib_field1 and lib_scn06 loop over 512-entry tables; x1btl99 and x1ryuta mask a
  screen value.

## 2. Characters (60 today)

*(9 Dec 2026)* The Extension's plan, `EXTENDED_CHARACTERS.md`, checks this section against today's C (`extended_characters_sites.csv`,
`tools/decomp/char_id_sites.py`) and corrects it in 1.4; the line numbers below are 11 Nov's. Corrections made in cex2 (phase 1): the registry's
capacity is 126 (not 100: the nibble count and the friendship counts below read 126, `CHAR_NIBBLE_BYTES` 63, `FRIEND_BYTES` 7,875), the stand-in
`OPT_REGISTRY_CHARS` is `OPT_EXTENDED_CHARS` (options.h, the step 1-4), and the record storage is one branch in `x002_record` (the 28 sites the C
scan finds are all X002's, X032's list, `banks.c`, `splitbtl.c` and `save_unified.h`).

### 2.1 Two kinds of 60

Ids 0-59 are characters. The monster records 0x80-0xBB are also 60 slots: `id - 128 <= 59`, `0x80 + k, k <= 59`,
0xA50-word monster clears and `monsters_alive() > 60` count monsters. They are listed apart (§2.4) and stay as they
are.

### 2.2 Module C (decomp/s3)

| Kind | Sites | Where |
|---|---|---|
| Range check `id <= 59` / `> 59` (or `<= 60`, `> 60`) | about 53 | X002 record, eff_level, force_fit, friend_points/add/set, recompute (3); X003 expand; X005 dir_register; X007 obj_free/replace, sheet_load, unit_sound, obj_create, item_info, search, player_turn (4), statics_place; X008 char_sprite, static_entry, examine, item_info, portrait_of, statics_place; X011 status; X013 is_character, specials, damage_exp, support_types, pair_rate, level_up/stat_up/max_up/move_luck_up (`> 60`), friend_gain; X014 model_of_unit, cmd_exp (3); X015 is_enemy_side; X017 unit_view, unit_pages, npc_face; X022 load_char_sprites; X032 face_out; X044 model_of_unit |
| Loop over 0..59 | 24 | X002 members (export 20: **the cap of 60 ids per list**); X007 sheets_register, objs_create, turn_order, front_change, sheets_load, map_look, units_list, units_down_list, debug_kills, player_turn; X012 battle_deploy; X013 friend_levels, best_partner, has_soulmate, ko_friendship, friend_gain; X023 held_by_any; X031/X033 new_game (names = message 0x13A + i); X032 list (nibbles); X026 setup and X032 force_load loop 0..63 |
| 60-row searches | 4 | X007 unit_sheet_load and sheets_load (0x0605C650), X008 char_sprite (0x0605B0F4: 3 rows), X022 load_char_sprites (0x06075EE0) |
| Id 60 as a marker | 3 | X007 turn_order writes 60 as the end of a round, battle skips `u == 60`; X002 portrait (export 67): 60 = the current leader |
| Member-list buffers (60 ids + end) | about 30 | `ids[62]` in X002 force_fit, main, item_give; X012 side_units, tile_is_free, deploy_members (`[62]`, 2); `s16 m[60]` in X008 list_page, member_check, member_pick, member_list, who_for_item and X002 force_restore (**60 + the end mark overruns by one at 60 members**); X007 battle `list[78]`, map_menu `[16]`; X013 support_partners `[30]`, friend_gain `[61]` x2, friend_end `[121]`; X017 LIST 64; X023 MEMBERS 61, X024 86, X027 61; X026 ACTIVE 24, RESERVE 24, MEMBER_IDS 78 |
| 60 + 60 layouts | 3 | X013 snapshot (`k <= 119`, `k > 59 ? k + 68 : k`, 120 entries at 0x060B2000), snap_find (`< 120`); X1BTL315 copies it |
| Friendship triangle | 4 | X002 `FRIEND_AT` ((b-1)b/2+a at 0x060304E0) and its three users; X013 pair_rate over its own triangle 0x0608736C |
| Save sizes and versions | about 30 | §3 |
| 64-wide tables | 5 | X026 `id > 63` (icons_load: **hangs above 63**), X026/X032 FACE32 offset tables (64 x 4), X017/X008/X025 FACE64 tables (64 x 4 per file) |

Checks against 128 (`> 127`, `<= 127`, `& 0x80`; about 22 in X002, X007, X012, X013, X014, X035, X044, X045 and X046)
stay valid for any character id below 0x80.

### 2.3 Scene C

| Kind | S3 | S1 | S2 | PD |
|---|---|---|---|---|
| Speaker 60 (`x022_say(60, ...)`, portraits) | 62 calls in 28 files, plus 41 library copies (sc_gift1-3, sc_fairy_hint, sc_btl399) | 84 in 30 files | 68 in 29 files | 4 in 2 files |
| Turn-list marker 60 (`== 60`, `!= 0x3c`) | 7 (x1btl301, 310, 316, 317, 325 x2, 328) | - | 12 | - |
| Character loops 0..59 | 4 library functions (sc_hq_members, sc_hq_room, sc_ruins_leave, sc_units_reset: 48 copies), 9 in single files (x1btl310, 326, 327, x1btl99, x1higasi, x1kuniei, x1nisi, x1kansho) | 4 | 4 | 1 |
| 60-entry HQ place and sprite searches | sc_hq_members and sc_hq_members_heads (38 copies; sc_hq_sprites 0x0606255C, 60 x 28) | the HQ library | X12BALJI's | - |
| Ranges | x1btl310 (`id - 7 > 52`: ids 7-59), x1btl319 (`> 59`), x1btl323 (`<= 60`) | x1btl115 | lib X1BTL230 | - |
| Member buffers | church functions (`[62]`, 4 x 16 copies), sc_force_has_item `[62]` (8), sc_monsters_drop `[74]`, sc_ai_follow_leader `[74]`, sc_tri_units `[76]`, pipe_frame lists (62), x1btl327's `[60]` buffers (filled from ids 20-39) | the same library | the same | - |

### 2.4 Per-character data tables

| Table | Owner | Entry x count | Indexed by | Note |
|---|---|---|---|---|
| Records | RAM 0x06033BE0 | 0xB0 x 60 | id | ends at 0x06036520 (the byte-counter index) |
| Force nibbles | event flags 0x000-0x0EF | 4 bits x 60 | flag 4 id | 0x0F0-0x0FF spare; **0x100 up are engine flags**: 100 nibbles don't fit |
| Friendship points | RAM 0x060304E0 | 1 x 1,770 | triangle | the game state follows at 0x06030C50 |
| Pair growth rates | X013 0x0608736C | s8 x 1,770 | triangle | packed against 0x06087A58 |
| Support types | X013 0x06087278 | 2 x 60 | id | packed against 0x060872F0 |
| Combat models | X014 0x0609AA00 | 12 x 59 | id | X8PC59X.BIN exists but has no row; the monster model list follows |
| Menu models | X044 0x0607E304 | 12 x 59 | id | |
| Miss kind | X014 0x0609AECA | s16 list (24) | listed ids | |
| Battle sprites | X007 0x0605C650 | 28 x 60 | searched | CBP00-59; ends at the monster figure table 0x0605CCE0 |
| Cutscene sprites | X022 0x06075EE0 | 28 x 60 | searched | CBF00-59; ends 0x06076570 |
| Field-walk sprites | X008 0x0605B0F4 | 28 x 3 | searched | the three leaders only |
| HQ sprites | X1ASPI_H 0x0606255C (19 HQ files), X1KANSHO 0x060619C8 | 28 x 60 | searched | |
| Loaded sprite sets | X007 0x0605D840 | 4 x 60 | id | SHEETS_OTHER follows at 0x0605D930 |
| Dialogue faces | X022 0x060765B0 | 12 x 300 | id + 60 tier (0-179) | NPC faces from 180: 100 characters need 0-299 |
| 64x64 portraits | X017 0x0608D8C8, X008 0x0605B374, X025 0x06079894 | [4 files][64][4 tiers] | file id / 20 | FACE64A-C hold 20 characters each; X025's copy is 844 words |
| 32x32 faces | X026 0x0607EDC0, X032 0x06097844 | [64][4] | id x 4 + tier | FACE32A-D |
| Class rows | X033 0x06079030 (X031, X046 copies) | 0x7B x 142 | (character, class) | characters 0-58; room for one more row |
| Start rows | X033 0x0607D4E6 (X031 copy) | 0x20 x 59 | character | |
| Hero list | X002 0x0602D544 | ids, 0xFF-ended | listed | {0, 20, 7, 31, 45} |
| Unit sounds | X007 0x0605D714 | 3 forces x 3 tiers | nibble, tier | character 58 special-cased |
| Voices | X045 | keyed | id, model | characters 14, 38, 58 |
| Names | message 0x13A + id | 60 | id | class names start at 0x19F = 0x13A + 101 |

### 2.5 SF3X's site list, checked

`roster_limit_sites.csv` (86 rows) found 43 real character sites. The other 43 are:
- 26 window or text coordinates;
- 5 monster counts;
- 10 other constants (spell 59, command 59, status 60, rolls, class 60, debug HP);
- one literal-pool misread and one buffer clear.

It misses all of X002 (about 25 sites), most of X013's friendship code (SF3X widened six of them by hand), the 60-row
searches, the member buffers, the 64-wide tables, the save sites and every scene site.

### 2.6 What collides with ids above 59

1. **Id 60** is the leader alias (about 260 speaker calls in the scenes of the four discs, X002's portraits) and the turn list's end
   mark. The engine isn't consistent about it: X013 and X014 count 60 as a character (`> 60`), X1BTL323 and X008 too
   (`<= 60`). `REGISTRY.md` §2.1 keeps 60 reserved.
2. **Unit and actor slots 61-90** hold battle map objects and cutscene actors (X007/X008 allocator and placement).
   Battle scripts use objects 61-65 by number. Scene NPC records take actor ids from 61 (HQ places from 71). A
   character id above 60 needs these moved to their own range (SF3X build 7 gave the objects their own table).
3. **Sprite ids:** a place code of 59 or less is a character. Room NPC sprites use ids from 60 up; monsters from 0xC8.
4. **Faces:** dialogue faces are id + 60 tier; the portrait file is id / 20 (three files of 20); the FACE32 tables
   are 64 wide; X026 hangs above 63.
5. **Nibbles:** 100 nibbles need flags 0x000-0x18F, over the engine's flags 0x100-0x162 and X001's 0x180-0x198. They
   need their own array.
6. **Packed RAM:** the friendship points, the records (which end at the byte-counter index) and the 60-row tables
   are packed against their neighbours.
7. **Per-scenario id ranges** are written into code: 0-19 / 20-39 / 40-59 in the carry-over, the face files,
   X1BTL324 (0-19) and X1BTL327 (20-39).
8. **Character 59** (the PD's Jane) has a record in S3 but no class row, start row or combat model row.

## 3. The save layout

| Site | What it encodes |
|---|---|
| x002_save_data@0x0602B1D4 (x002.c 387-411) | The seven regions at fixed offsets: friendship 0x6EA at +0x5AC, monsters 0x2940 at +0xC98, characters 0x2940 (60 x 0xB0) at +0x35D8. Older versions put the characters at +0x23F8: 0x1B80 (40) for F320 and 0xE70 (21) for F310, after 34 monster records |
| x002_new_game@0x0602BBB4 | Clears 0xA50 words of characters, 0xA50 of monsters and **0x6EA words** of friendship (four times the table: harmless today, it clears the regions after it) |
| x002_load@0x0602B374 | Clears the monster records (0xA50 words), then the verbatim copy |
| x002_carry_over@0x0602B3D4 (export 32) | F310: nibble bytes 0-9, flag bytes 0x70-0xFF, records 0-19, character 20's name. F320: nibble bytes 0-0x13, flags 0x20-0x17F, records 0-39, 31 -> 7 with friendship (`i < 60` x 2). F330: all 60 records, nibbles of 40-59 not copied, battle-won flags cleared. Always: characters 0-39 healed, flag 0xE00 + id for the fallen |
| X032: devices_check, room_check, save_write, complete_any, files_count, dev_problem, fm_detail, list | 0x5F18 (x10), 0x3268, 0x3F78; versions 0xF31x / 0xF32x / 0xF33x; blocks 0x17D (381); the list reads the leader's name, class and level and up to 14 members' classes from the raw save (`s[0x1AC + c / 2]` nibbles, `+ c * 0xB0` records) |
| X031 l103, X033 l99 | Write version 0xF331 at new game; X032's debug loop writes 0xF320 |
| Game state | +0x100 leader (u8 id); +0x2C the turn list (s16, 60 = end of round) |

`SAVE_FORMAT.md` replaces these regions in Definitive.
