# PC sizes: the game's fixed tables on the PC build (survey, 30 Nov 2026)

Request 46 of the PC session: "A PLATFORM_PC pass over docs/EXTENSION_LIMITS.md's rows (X005's objects, X006's 64 block places
(O99), the effect slots, the face table, X002's lists, ...) with the tables that must grow moved to your part of the extension
region", plus SF3PC's `docs/SGL_PATH.md` line 701: what is left to the game, "the work area, the stacks, X005's pool, the matrix stack,
the caps 0x06010150/52". This file is the survey (plan phase 3, wide-ids plan `Work/runs/agents/2026-11-30_wideids_plan.md`). It changes
no code. Phases 4 and 5 do the work from the lists in section 4. The id widths themselves (items, spells, classes, characters,
battles, faces, shops) are `WIDE_IDS.md`'s phases 6-12; this file only fixes the table sizes and addresses they move to.

## 1. Rules

- **Saturn untouched.** Every change here is `#ifdef PLATFORM_PC`; the Saturn compiles none of it and keeps its tables where they are.
  Gate for each phase: `python -I tools/builder/build.py fitcheck S1 S2 ALL --off --ident` (and with `--sync`) equal to the baseline.
- **Before moving or widening anything** (2 Dec 2026, reviews A and B): run `python -I tools/decomp/range_readers.py LO-HI` over every range the change vacates or
  resizes (and its pointer words), and put its output, with the search scope and an explanation of every hit, in the handover (`WIDE_IDS.md`, "Before moving or widening
  anything"; 13 scene functions of X006's window were missed by a module-only search). Widening an id: also `narrow_lint.py` and the record-mover checklist there.
- **Address, not variable.** A moved table lives at a fixed `PC_SZ_*` address (section 3), a compile-time constant under PLATFORM_PC;
  the sizes are `PC_SZ_*_N` constants beside them. Reason: nothing to initialise, and a module overlay cannot lose it (X008, X012, X017,
  X022 and X032 overlay each other's addresses on the Saturn; the extension region is permanent). A real pointer variable is used only where
  the game already has one: X006's six block pointers (0x06048960 ...), X005's export-27 word 0x0603CA44, SGL's matrix base 0x060214A8.
- **The region.** Phase 0 (`WIDE_IDS.md` section 3) gave the wide-id sidecars 0x23000000-0x23FFFFFF (`PC_IDX_*`, 1 MB windows) and kept
  0x24000000-0x24EFFFFF (`PC_IDX_SIZES_FIRST` .. `PC_IDX_END`, 15 MB) for this file. **This file's sub-range is exactly that:
  0x24000000-0x24EFFFFF, names `PC_SZ_*`.** It never touches a `PC_IDX_*` window. The tables below use 8.36 MB (4 KB aligned, with the 1 MB reserve for phase 10); 7.36 MB are free
  (0x247FA000-0x24EFFFFF; 15 Dec 2026, after the depot's count planes, section 7). SF3PC maps and zeroes the whole range (`addrplan.h`); zero is therefore the initial content of every table.
- **Sizes at the id caps.** An id-indexed table gets 65,536 entries (ids 0-0xFFFE plus the reserved 0xFFFF) except characters (1,024). A
  table of rows that is searched to an end mark (class rows, promotions) gets a row capacity instead, because rows exist only for defined
  things, not per id.
- **Fill rule.** An empty row must read as the Saturn reads an empty row (the face table: file 0xFFFFFFFF; the effect tables: the
  Saturn's own mapping), so each table's initialiser fills before use; zero memory is not "none" everywhere.

## 2. The survey (one row per limit)

Phase column: 4 and 5 are the two size phases; "id N" is the wide-ids phase (plan section 4, rows 6-12) that moves that table with its id
widening; "done" and "none" as written. Sites are `file:line` on main c591bf24; idsites csv (`Work/sf3pc/idsites/`, export 50aff43b, its
lines are older) gives the id-indexed sites per module, run `idsites.py scan` again before converting.

| # | Limit and Saturn value | Where it lives | Grow on PC? | Pointer, PC size, bytes in our range | Sites to change | Phase |
|---|---|---|---|---|---|---|
| P1 | **X005 object pool**: 80 objects of 0x74 bytes, script word +0 (0 = free) | X005 `OBJECTS` 0x060FA000-0x060FC43F (`x005.c:42`); the address is also X005's export-27 data word 0x0603CA44, which X006, X007, X008, X022 and the scene header (`scenes/scene.h:143`) read | **Yes, 256.** RAM only; nothing else bounds a scene's object count except P2 for sprite objects (kind 1) | `PC_SZ_OBJECTS` 0x24000000, 256 x 116 = 29,696 B (0x7400; 0x8000 reserved). X005 writes it into the export-27 word at `x005_init`; the four readers need no edit. `PC_SZ_OBJECTS_N` 256 | x005.c: 42 (OBJECTS), 757 (clear: `0x910` words = 80 x 116 / 4, becomes N x 29), 791-794 (alloc), 1009 (frame, `i <= 79`), 1118 (task walk), 1503 (obj_hit); x006.c:1418-1420; x007.c:429-430; x008.c:586; x022.c:524-526. Debug only, leave: 1st.c:3008-3015 (stack-mark scan from 0x060FA000), x005.c:885 (script pointer against `*0x060214A8`) | 4 (done, section 6) |
| P2 | **X005 sprite instances** 64 x 68 B and **sprite directory** 64 slots, ids 0-1,023, slot 63 = "none" | X005 bss: instances 0x060418D0 (`x005.c:20`), slots 0x060429E0, id map 0x06042AF0 (`:22-23`) | **No.** An instance needs a VDP1 texture handle and texture room (`x005.c:279-290`: "no free instance, no handle (0x280) or no texture room: 0"), so the bound is VDP1's, not RAM's; and 63 is a sentinel at 9 sites (`x005.c:496-598`). Revisit when SF3PC measures how many sprite textures its VDP1 holds | none | none (phase 4 notes the P1 objects of kind 0 need no instance) |
| P3 | **X006 block window** (O99): 64 block places = 8 x 8 blocks of 4 x 4 cells; block places 10 B, models 20 B, points 300 B (25 SGL POINTs), polygons 320 B (HDR bit 1; else one shared set), attributes 192 B, Gouraud cell colours 128 B a block | X006 bss, each behind a pointer variable that `x006_block_init` fills (`x006.c:2055-2111`): places 0x06048960 = 0x0604AD00, models 0x060489B8 = 0x0604AF80, points 0x060489A4 = 0x0604B480, polys 0x060489E0 = 0x060AB000 / 0x0604FF80, attrs 0x060489B4 = 0x060500C0, colours 0x06048964 = 0x06048D00 | **Yes, up to 16 x 16 = 256 blocks (the whole map; the grid is 16 x 16 blocks, `x006.c:1481`).** The window width W becomes a PC variable `pc_view_blocks` (8 = the Saturn's look); tables are sized for 256 so W can change without a move. The first thing phase 4 measures is the VDP1 side: the cell-texture atlas (handle 0x100, 32 x 0x100, `x006.c:438`; laid out 8 blocks wide by `x006_cell_textures`, 2118-2135) grows with W squared, and the whole map (64 x 64 cells) does not fit VDP1 at once | no new pointer variables: the six above are set to `PC_SZ_X006_*`. Bytes: places 2,560 at 0x24008000, models 5,120 at 0x24009000, points 76,800 at 0x2400B000, polys 81,920 at 0x2401E000, attrs 49,152 at 0x24032000, colours 32,768 at 0x2403E000 (total 248,320). Colours: 0x06048D00 is also the EFFECT.BIN window (P10), so a separate address is a correction, not only room | x006.c: 2055-2111 (init, the six values; copy loops `i <= 63` at 2076, 2101-2111), 2160-2175 (`x006_block_places`: clear 63, `r, c <= 7`, `k = r*8 + c`), 2148-2152 (`x006_view_window`: `- 4` = W/2, and `k` ahead), 1459-1465 (`x006_view_cell`: `x0 + 8`, `* 8`), 1352-1363 (`x006_stream_cell`: same, `c / 8 * 128 + c % 8 * 4`: the colour row stride 128 = W x 16), 917 (clear), 1623-1629 and 1742-1748 (colour copies; `dst = i / 8 * 128 + i % 8 * 4`), 1786 (DMA 0x2000 = 64 x 128 B), 2233-2240 (`x006_view_attrs`), 2313 and 2354 (the two draw loops, 63), 2620 (`x006_block_polys`), 2118-2135 (atlas, strides +4 and +96) | 4 (done, section 6) |
| P4 | **X006 one-quad models**: 150 (8 B mark, 48 B points, 20 B polygon, 12 B attribute, 20 B model each) | X006 `QUAD_*` (`x006.c:109-113`), set up at 2370 | **No.** Not tied to the window (map objects' ground quads); no limit has been hit or reported. Revisit with O99's measurement | none | none | none |
| P5 | **SGL matrix stack**: base 0x060F9DA8, 48 B a matrix, depth byte GBR+32 stops at 40 (trapa #32) | 1ST: base word 0x060214A8 (`1st_sgl5.c:955`, `sgl_matrix_reset`), depth test `1st_sgl5.c:999-1004` (`sgl_matrix_push_unit`); GBR+28 the current matrix | **Yes, 128 levels.** Evidence: 600 B (0x060F9DA8 to 0x060FA000, 12 matrices) lie below X005's pool, so a depth of 13 to 40 already runs into the pool on the Saturn; the depth byte holds 127. SF3PC leaves this to the game (`SGL_PATH.md:701`) | the existing word 0x060214A8 set to `PC_SZ_MATRIX` 0x24046000, 128 x 48 = 6,144 B; the cap 40 becomes a variable `sgl_cap_matrix` (Saturn: 40; PC: 127), defined by the platform beside phase 1's two caps | 1st_sgl5.c:999-1000 (the only depth test), 954-955 (reset reads the base word); debug only, leave: x005.c:885 | 4 |
| P6 | **SGL caps** 0x06010150 (512 points) and 0x06010152 (1,500 polygons) | 1ST words packed into GBR+136 (`1st_sgl5.c:832-834`) | **Done in phase 1** (branch `wide-ids-1`, 298d4b5e): the PC variables `sgl_cap_points`, `sgl_cap_polys` (max 65,535 each, 16-bit halves) | none (variables, no table) | `1st_sgl5.c` `sgl_screen_init`, `1st.c` ~691 | done |
| P7 | **SGL work area**: 1,024 B at 0x060FFC00 (GBR); fields to +972 | 1ST/SGL (`1st_sgl.h:11-14`; a second area at 0x060FFE1C in battle 301) | **No.** Nothing inside it is a count or a capacity (the sized things, matrix stack and queue, sit outside it); GBR is read by the C itself (`__builtin_thread_pointer`), so a later move would be one load, but no limit asks for it | none | none | none |
| P8 | **Stacks**: master below 0x060FFC00 (deepest word seen 0x060FEC60, 4.0 KB); slave from 0x06001E00 (never used below 0x06001D00: 0x06001000-0x06001CFF is unused) | 1ST / SF3PC | **No.** On the PC the master stack is the host's stack (`PC_NATIVE.md`: "the master stack (the host's stack on PC)", 16 MB); the slave's depth is bounded by the Saturn's code and is far inside its room (`SCENARIO_BANKS.md` 1371) | none | none | none |
| P9 | **Effect slots**: spell slots 74 s16, special slots 37 s16; both indexed `(id & 0xFF) % 74` / `% 37`, so ids above 73 alias; the PD variant has 78 | X014 0x0609B0D0 and 0x0609B164 (`x014.c:9123-9145`, `BANK_PD_COMBAT` 78); the twin X044 0x0607E9D4 and 0x0607EA68 (`x044.c:3185-3199`) | **Yes.** Spells: 65,536 s16 (the id cap); specials: 1,024 s16 (`OPT_EXTENDED_SPECIALS` ids reach 1,024; today a special of 256 or more aliases a 37-wide wrap). The value is an EFFECT.BIN block number; a new spell's effect is a new block (P10) | `PC_SZ_FX_SPELL` 0x24048000, 131,072 B; `PC_SZ_FX_SPECIAL` 0x24068000, 2,048 B. Filled at start with the Saturn's mapping (`table[i] = saturn[i % 74]`, `% 37`), so no existing id changes; the PD's four extra slots (70, 65, 33, 71 for 74-77) go in as entries 74-77 when `BANK_PD_COMBAT` | x014.c:9124-9139 (`x014_effect_slot`), 9145 (`const_74`: PC returns the table length), x044.c:3187-3192 and 3196-3199 (the twin and `_is38`), x046.c:83 and 879 (debug viewer count). idsites spells: the 0x0609B0D0 row | 4 (table), id 7 (the id read: `b = (u8)k` becomes the wide id); table done in phase 4, section 6) |
| P10 | **EFFECT.BIN window**: 69 blocks of 32 KB, one resident at a time at 0x06048D00 | X014 load (`x014.c:864`, `s1st_load_part(0xBF, 0x06048D00, slot * 0x8000, 0x8000)`) | **No.** A block is code the effect runs; one resident at a time is the design. A new effect is a new block in the file (data), not a bigger window. EXTENSION_LIMITS "32 KB a block" stands | none | none | none |
| P11 | **Face table**: 300 rows x 12 B {file, offset, size}; rows 0-119 characters, 120-299 NPCs; row file 0xFFFFFFFF = none; faces above 299 read -3 / "no face" | the last 3,600 B of X022's image, 0x060765B0 (`x022.c:222`); per-bank copies patched by `banks_build.py:1869` | **Yes, 65,536 rows** (the id cap). The face id is an s32 everywhere in X022 (`MEM32(PORTRAIT(i)) == face`), so the table and its two `> 299` tests can grow before any id widens | `PC_SZ_FACES` 0x24069000, 65,536 x 12 = 786,432 B (0xC0000). X022's start copies the image's 3,600 B in and fills the rest 0xFF (file -1). Filled at **every** X022 load (the module overlays X012 and others; the table is its own data) | x022.c: 222 (define), 2248 (`== 0xFFFFFFFF`), 2585 and 2622 (`face > 299`, status and load), 2592/2606/2629 (`FACES + face * 12`), the debug viewer 2884-2927 (`num > 300`) leave. Tools that read 300 rows (`tools/data/art.py:151`, `tools/decomp/art_pass.py:167`, `banks_build.py:1869`, `tools/editor/server.py:502`) are not C | 5 |
| P12 | **Portrait offset tables** (derived keys): FACE64 [file][64][4 tiers] 256 x 4 B in X008 (0x0605B374), X025 (0x06079894, 211), X017 (0x0608D8C8); FACE32 256 x 4 B in X026 (0x0607EDC0) and X032 (0x06097844); monster portraits `0x80 or slot` 128 | module data; `x008.c:205`, `x025.c:61`, `x017.c:120`, `x026.c:179`, `x032.c:166` | **Yes, with the face id (phase 10).** The key is a derived value (file x 64 + id x 4 + tier); how it widens is phase 10's, which needs SF3PC's `idsites scan --kinds derived` | 1 MB reserved, `PC_SZ_DERIVED` 0x2468E000-0x2478DFFF, nothing placed. Sized by phase 10 | idsites faces: 305 engine sites, X008 113, X022 55, X026 49, X017 21 | id 10 |
| P13 | **Deal list** (the items a shop sells back, 0 ended, 312 slots) and **depot kinds** (equipment sorted first, 0 ended) | X023 `DEALS` 0x0607EAD0 u32 (`x023.c:164`, filled 1371-1385), X027's copy 0x0607E880 (`x027.c:153`, 660-674), X026 `DEPOT_KINDS` 0x0607F750 s32 (`x026.c:203`) | **Yes, 65,536 entries** (one per item id; a deal list cannot exceed the id count). Moved now, the loop bounds (`k` up to 0x12B) follow with the items | `PC_SZ_DEAL_LIST` 0x24489000 (X023 and X027 share it), 262,144 B; `PC_SZ_DEPOT_KINDS` 0x244C9000, 262,144 B | x023.c:164, 1371-1385; x027.c:153, 660-674; x026.c:203 and its readers (`grep DEPOT_KINDS`) | 5 (move), id 8 (bounds) |
| P14 | **Depot, deals and rare-item counts**: 256 B each, a nibble per item 0-299 (bytes 0-149), a byte counter per flagged item in bytes 150-255 through an index of 300 B (0x06036520); 32 such items (`ITEM_RARE_MAX`) | X002 `DEPOT` 0x060311A0, `DEALS` 0x06030DF0, `RARE_INDEX` 0x06036520 (`x002.c:942-944`); copied into the Saturn save (`x002.c:1612-1613`) and by the bank layer (`banks.c:22, 518, 526` through `BANK_DEPOT_ADDR`) | **Not moved; a plane is added for ids 300 and up (phase 8).** The 256 B hold nibbles and rare byte counters in the same bytes, so nibbles for ids above 299 cannot extend them; `banks.c` (off limits here) reads the depot at its address; the Saturn save keeps its 256 B | plane for ids 300 to 65,535 as nibbles: `PC_SZ_DEPOT` 0x24469000 and `PC_SZ_DEALS` 0x24471000, 32,768 B each (15 an item, plan question 1); rare index extended `PC_SZ_RARE_INDEX` 0x24479000, 65,536 B (phase 8 may store sparsely) | x002.c:935-965 (init, 300-item loop), 1027-1064, 1612-1613; banks.c:498-526 (waits for bank-load-once) | id 8 |
| P15 | **Items**: 9-bit word, rows 300 x 24 B at 0x0602D54C (registry S1/S2 items 300-317 in X002's relinked room); icon offsets 300 x 4 B in X011 (0x0606BAAC), X021 (0x0606A124), X026 (0x0607D758), X032 (0x060905B4) | X002 `x002_item_row` (`x002.c:760-773`); icon tables reached through data words 4/5 in X011/X021 (`x011.c:84`, `x021.c:83`), `x026.c:129`, `x032.c:161` | **Yes, 65,536 rows (the id cap).** The four icon tables become one shared table | `PC_SZ_ITEM_ROWS` 0x24129000, 1,572,864 B; `PC_SZ_ITEM_ICONS` 0x242A9000, 262,144 B | idsites items: about 850 engine sites; table readers x002.c:730, 760-773, 952; x011.c:84, x021.c:83, x026.c:129, x032.c:161 | id 8 |
| P16 | **Spells**: rows 74 x 20 B at 0x0602F16C (stop at 0x49; the weapon-spell table follows at 0x0602F734); menu-icon offsets 75 x 4 B in X011 (0x0606B980), X021 (0x06069FF8), X026 (0x0607D62C), X032 (0x06090488) | X002 `x002_spell_data` (export 39, `x002.c:1069-1079`); `x011.c:84`, `x021.c:83`, `x026.c:128`, `x032.c:160` | **Yes, 65,536 rows.** The weapon-spell rows (5 B, indexed by the item's modifier row, not a spell id) stay where they are. The four icon tables become one | `PC_SZ_SPELL_ROWS` 0x242E9000, 1,310,720 B; `PC_SZ_SPELL_ICONS` 0x24429000, 262,144 B | idsites spells: about 380 engine sites, X013 85, X012 51, X008 43, X011/X021 71 | id 7 |
| P17 | **Classes**: class byte shared with the monster id; tier from the id (above 31 tier 1, above 71 tier 2); class rows 123 B (0x06079030, X031's twin 0x0604D7F4); promotions 4 B rows, 0xFF ended (X024, copy `PROMO2` in X023); start rows 32 B at 0x0607D4E6 | X033 `CLASS_ROWS` (`x033.c:26`), `START_FORCE` (`x033.c:27`), X002 `x002_class_tier` 0x0602B044 (`x002.c:428`), `x023.c:132` | **Yes.** Class rows: capacity 4,096 rows (rows exist per defined class and per joining character, not per id); the tier becomes a table of 65,536 bytes; start rows 1,024 (one per character) | `PC_SZ_CLASS_ROWS` 0x24509000, 4,096 x 123 = 503,808 B; `PC_SZ_CLASS_TIER` 0x24584000, 65,536 B; `PC_SZ_PROMO` 0x24594000, 16,384 B; `PC_SZ_START_ROWS` 0x24598000, 32,768 B | idsites classes: about 490 engine sites, X017 139, X013 47, X024 44, X002 30, X007 24; the twin X031/X033 and copies | id 9 |
| P18 | **Characters**: 60 records of 0xB0 B at 0x06033BE0 (60 = leader alias, 127 scratch 0x06030EF0, engine max 126); force nibbles; friendship triangle 1,770 B at 0x060304E0; hero list 8 B, 0xFF ended, at 0x0602D544 | X002 `CHAR_REC` (`x002.c:63`), `FRIEND_AT` (`:425`), `x002_item_listed` (`:776`) | **Yes, 1,024** (the user). Friendship already placed by phase 0 (`PC_IDX_CHARS_FRIEND` 0x23380000, 523,776 B): not repeated here | `PC_SZ_CHAR_RECS` 0x245A0000, 1,024 x 176 = 180,224 B; `PC_SZ_FORCE_NIB` 0x245CC000, 512 B; `PC_SZ_HERO_LIST` 0x245CD000, 2,048 B (u16, 0xFFFF ended) | idsites characters: about 3,100 engine sites (X012 663, X007 373, X013 359, X008 299, X017 183, X002 165, X026 148); `CHAR_REC(id)` is a macro, so most record sites change through one definition | id 11 |
| P19 | **Shops**: 41 shop lists (list = shop id % 100, +20 from 100); deal lists per town; rare "haggle" lists per town | X023: `SHOP_LISTS` literal 0x0607AF70 -> table 0x0607D718 (already a pointer a scene can retarget; `x023.c:121-124`), `DEAL_LISTS` 0x0607D7BC (`:129`), `HAGGLE_LISTS` 0x0607D7F8 (`:130`) | **Yes** (65,536 entries each, the id cap); the list contents stay in the data that fills them | `PC_SZ_SHOP_LISTS` 0x245CE000, `PC_SZ_SHOP_DEALS` 0x2460E000, `PC_SZ_SHOP_HAGGLE` 0x2464E000, 262,144 B each | x023.c:121-130, 524-546 (`SHOP % 100`), 1393-1401; idsites shops: 13 sites | id 6 |
| P20 | **Battles**: id & 0x7F, 128; won flags 0x380-0x3FF (12-bit flag ids); rounds table at game state +0x120 (128 bytes) | X007 `x007_battle` end (`x007.c:4326-4327`); GS +0x18 | **Yes, in the `PC_IDX_BATTLES` window, not here**: a won-flag bit plane (8,192 B) and a rounds byte plane (65,536 B) are two planes (sub-blocks), and flag ids stay 12-bit, so the won flags leave the flag array | none in `PC_SZ_*` | id 12 (idsites battles: 63 engine sites) | id 12 |
| P21 | **Specials**: 1 byte; extended to 1,024 by `OPT_EXTENDED_SPECIALS`, resident block 3,584 B at 0x060FC740 (75 named or 396 unnamed), the cartridge steps `OPT_SPECIALS_CART` | `registry_specials.h` `SPEC_BLOCK_ADDR`; `EXTENDED_SPECIALS.md` | **No new table.** The PC always has the 4 MB cartridge region, so the existing switch's +514 named step is the PC's choice (SF3PC's install picks it); the effect slots for those ids are P9 | none | none | none |
| P22 | **Monsters**: look block 75 rows x 20 B (0x060FD540), name block 48 rows x 36 B (0x060FDB40); ids u16 already (`OPT_WIDE_MONSTER_IDS`) | `registry_monsters.h:128-132, 269-282` (the addresses are `#ifndef`, the maxima constants) | **No.** `MON_LOOK_MAX` 75 covers the largest bank (73 rows: one bank per battle id, so a battle's types); the bank slot (8 KB) bounds it before the block does; a battle has well under 75 types | none | none | none |
| P23 | **Scenes per bank**: scene numbers 8-bit immediates in scene C; warps 9 bits; a bank's 16-B rows in the layer's 6,144 B | scenario layer 0x06024620 (15,600 B), `SCENARIO_BANKS.md` §2 | **No.** The limit is a scene-C immediate and the layer's code room, not a table the PC can move; it belongs to the scene tail (plan phase 13) | none | none | none |
| P24 | **Story flags**: 0x400-0xFFF per bank, array 512 B at 0x06030FA0 | X002 `FLAGS` (`x002.c:68`); the flag id is a 12-bit immediate in scene C | **No.** Flag ids are 12-bit constants in the scene code; a wider id is a scene-C change (phase 13), and the array is not the limit. Won flags for wide battles: P20 | none | none | none |
| P25 | **Weapon types**: item +0x02 byte, 37 used, X002 sorts by type / 10 (0x0602BE40); 4 slots a character | item rows (P15) | **No table of ours.** The type is a field of the item row; its width is the row's layout, which P15 keeps | none | none | none |
| P26 | **Text and message ids**: 16-bit ids, a text bank at most 64 KB | the X5 text files and the scene loader | **No.** A file-format limit, not a game table; the text work (widetext) owns it | none | none | none |
| P27 | **Music and sound ids**: 1ST's fixed tables, ids 0x80 and up from the audio editor, SEQ up to 24,576 B | 1ST tables, the 68000 driver and its sound RAM | **No.** The limits sit in the sound driver's RAM, which the PC build runs as the Saturn does | none | none | none |
| P28 | **Banks**: `BANK_COUNT` 4, 384 B of story flags a bank in the layer | scenario layer | **No.** The layer's own budget (EXTENSION_LIMITS "The layer is the tight budget"); not a PC-table question | none | none | none |
| P29 | **Scene library's model-object pool**: 96 x 36 B at 0x06053500 ("error 11" when full) | scene library `lib_objects.c` (scene C: other branches are in flight) | **Out of this pass.** Scene code; recorded so the next scene-library pass sees it | none | none | none |
| P30 | **Combat model polygons** (47b, done in wide ids phase 2): gouraud colour records 2 x 512 of 8 B at *0x0609A520 (0x060B6000, ends at the part pool 0x060B8000) and a shade table of 512 halfwords at *0x0609A51C (0x060B5C00); each polygon of a model gets record `base + n`, base 0xFA00 near and 0xFC00 far, n capped at 0x200 (X014; X044 0x1FF) | X014 `x014_models_init` 0x06094184, `x014_gouraud_number` 0x0609623C, `x014_model_load` 0x060948CC; twin X044 0x0607BCB4, 0x0607A0F0, 0x06078CA8 | **Yes, to 640 a side.** The records are VDP1 colour tables addressed by handle (handle x 8): 0xFA00-0xFEFF is all the room below the shared tables at 0xFF00 (1,280 records, 0x7D000-0x7F7FF, textures end at 0x7D000), so 640 is the VDP1 bound, not RAM's | `PC_SZ_GOU_RECS` 0x2478E000, 2 x 640 x 8 = 10,240 B (0x2800 used, 0x3000 reserved); `PC_SZ_GOU_SHADE` 0x24791000, 4,096 halfwords = 8,192 B (a mesh is at most 0x8000 B = 2,730 points). The variable `pc_model_polys` (sf3.h; platform sets, 0 = 512, clamped to `PC_MODEL_POLYS_MAX` 640) is the polygons a side may have | x014.c `x014_models_init`, `x014_gouraud_number` (a polygon past the limit takes the side's last record), `x014_model_load` (far base 0xFA00 + limit); x044.c the same three | done |

## 3. Address map of `PC_SZ_*` (0x24000000-0x24EFFFFF)

Sequential, 4 KB aligned; the sizes are the table rows above. `PC_SZ_DERIVED` is reserved for phase 10 and nothing else lands there.

| Name | Address | Bytes | Row |
|---|---|---|---|
| `PC_SZ_OBJECTS` | 0x24000000 | 29,696 | P1 |
| `PC_SZ_X006_PLACES` | 0x24008000 | 2,560 | P3 |
| `PC_SZ_X006_MODELS` | 0x24009000 | 5,120 | P3 |
| `PC_SZ_X006_POINTS` | 0x2400B000 | 76,800 | P3 |
| `PC_SZ_X006_POLYS` | 0x2401E000 | 81,920 | P3 |
| `PC_SZ_X006_ATTRS` | 0x24032000 | 49,152 | P3 |
| `PC_SZ_X006_COLOURS` | 0x2403E000 | 32,768 | P3 |
| `PC_SZ_MATRIX` | 0x24046000 | 6,144 | P5 |
| `PC_SZ_FX_SPELL` | 0x24048000 | 131,072 | P9 |
| `PC_SZ_FX_SPECIAL` | 0x24068000 | 2,048 | P9 |
| `PC_SZ_FACES` | 0x24069000 | 786,432 | P11 |
| `PC_SZ_ITEM_ROWS` | 0x24129000 | 1,572,864 | P15 |
| `PC_SZ_ITEM_ICONS` | 0x242A9000 | 262,144 | P15 |
| `PC_SZ_SPELL_ROWS` | 0x242E9000 | 1,310,720 | P16 |
| `PC_SZ_SPELL_ICONS` | 0x24429000 | 262,144 | P16 |
| `PC_SZ_DEPOT` (retired 15 Dec 2026, never used: section 7) | 0x24469000 | 32,768 | P14 |
| `PC_SZ_DEALS` (retired 15 Dec 2026, never used: section 7) | 0x24471000 | 32,768 | P14 |
| `PC_SZ_RARE_INDEX` | 0x24479000 | 65,536 | P14 |
| `PC_SZ_DEAL_LIST` | 0x24489000 | 262,144 | P13 |
| `PC_SZ_DEPOT_KINDS` | 0x244C9000 | 262,144 | P13 |
| `PC_SZ_CLASS_ROWS` | 0x24509000 | 503,808 | P17 |
| `PC_SZ_CLASS_TIER` | 0x24584000 | 65,536 | P17 |
| `PC_SZ_PROMO` | 0x24594000 | 16,384 | P17 |
| `PC_SZ_START_ROWS` | 0x24598000 | 32,768 | P17 |
| `PC_SZ_CHAR_RECS` | 0x245A0000 | 180,224 | P18 |
| `PC_SZ_FORCE_NIB` | 0x245CC000 | 512 | P18 |
| `PC_SZ_HERO_LIST` | 0x245CD000 | 2,048 | P18 |
| `PC_SZ_SHOP_LISTS` | 0x245CE000 | 262,144 | P19 |
| `PC_SZ_SHOP_DEALS` | 0x2460E000 | 262,144 | P19 |
| `PC_SZ_SHOP_HAGGLE` | 0x2464E000 | 262,144 | P19 |
| `PC_SZ_DERIVED` (reserved) | 0x2468E000 | 1,048,576 | P12 |
| `PC_SZ_GOU_RECS` | 0x2478E000 | 10,240 | P30 |
| `PC_SZ_GOU_SHADE` | 0x24791000 | 8,192 | P30 |
| `PC_SZ_BST_TABLE` | 0x24794000 | 24,576 | the Bestiary's run-time table (14 Dec 2026, the owner's R5 playtest P19/P20) |
| `PC_SZ_DEPOT_COUNTS` | 0x2479A000 | 65,536 | section 7 (P1b A) |
| `PC_SZ_DEALS_COUNTS` | 0x247AA000 | 65,536 | section 7 (P1b A) |
| `PC_SZ_STORE_COUNTS` | 0x247BA000 | 262,144 (4 x 65,536) | section 7 (P1b A) |
| free | 0x247FA000-0x24EFFFFF | 7,364,608 | |

Sizes are the rows' bytes; each table starts on the next 4 KB boundary after the one before (the X005 pool's 0x7400 B take 0x8000).

## 4. The work lists

**Phase 4 (46b, X005, X006, effect slots, matrix stack).** First create `decomp/include/pc_sizes.h` with every `PC_SZ_*` address and `_N`
count of section 3 (phase 5 uses the same file; `#ifdef PLATFORM_PC` only; a static check that every table ends below the next and the last
below 0x24F00000). Then, each behind `#ifdef PLATFORM_PC`, one commit per row, fitcheck after each:
1. P1 `x005.c:42, 757, 793, 1009, 1118, 1503`, `x006.c:1420`, `x007.c:430`, `x008.c:586`, `x022.c:526` (the loop bounds `79` and stride 116 become `PC_SZ_OBJECTS_N - 1`); set the export-27 word 0x0603CA44 in `x005_init`; clear N x 29 words.
2. P3 `x006.c:2055-2111` (the six pointer values), then the window arithmetic of section 2's list with `pc_view_blocks` (default 8). Measure VDP1's texture room against W first (the O99 numbers in `OPEN_ISSUES.md` give the targets); change W only after the Saturn-look run (W = 8, table moved) shows no diff.
3. P5 `1st_sgl5.c:999-1000` to `sgl_cap_matrix`, 0x060214A8 set by the platform (or by `sgl_screen_init` on PC) to `PC_SZ_MATRIX`; the variable is defined by SF3PC beside `sgl_cap_points` (phase 1 handover).
4. P9 `x014.c:9123-9145`, `x044.c:3185-3199`, filled at X014's and X044's start from the Saturn tables (the indexing `% 74`, `% 37` stays until phase 7 widens it).
Waits for phase 2 (it edits `x014.c`; take its merge first) and phase 0 (`options.h`).

**Phase 5 (46c, face table and lists).** Needs `pc_sizes.h` from phase 4, so it runs after phase 4 or takes the file as a first commit.
1. P11 `x022.c:222, 2248, 2585, 2592, 2606, 2622, 2629`: `FACES` becomes `PC_SZ_FACES`, `> 299` becomes `>= PC_SZ_FACES_N`, X022's start copies the image's 3,600 B and fills 0xFF to the end; no debug viewer change.
2. P13 `x023.c:164, 1371-1385`, `x027.c:153, 660-674`, `x026.c:203` and its readers: the three lists behind `PC_SZ_DEAL_LIST` and `PC_SZ_DEPOT_KINDS`, same contents and end mark.
3. Not in phase 5, with the reason: P14 (depot, deals, rare index) because `banks.c:498-526` reads the depot by address and `banks.c` is off limits, and because the nibble layout shares bytes with the rare counters (phase 8 adds a plane); the hero list (P18) because its end mark 0xFF changes with characters (phase 11); the shops lists (P19) because phase 6 converts those sites.
Waits for phases 3 (this file) and 6 (item and shop sites in x023, x026, x027): do the face table first, then the lists after phase 6 merges.

## 5. Pitfalls found while surveying

- **Overlays.** X022 (0x06070000) and X012, X011/X021 (0x06068000) share address ranges; any table that is part of a module image is lost
  when the next module loads. A `PC_SZ_*` table must be (re)filled at each load of the module that needs it, or once at boot by X002.
- **Twins and copies.** X014/X044 (effect slots), X011/X021 (icons), X031/X033 (class rows 0x0604D7F4 / 0x06079030), X023/X027 (deals),
  the FACE copies in X008, X017, X025, X026, X032. Each copy is one more edit; the shared PC table removes the copies, not the sites.
- **Empty means different things.** The face table's empty is 0xFFFFFFFF, an effect slot's default is the Saturn's wrapped value, a list's
  is 0. Zeroed memory is right only for the last.
- **Debug-only checks that read an old base**: `x005.c:885` (a script pointer above `*0x060214A8` is reported) and `1st.c:3008-3015`
  (the stack-mark scan from 0x060FA000). With the matrix base and the pool moved they stop firing or scan unrelated words; leave them.
- **0x06048D00 is two things.** X006's cell colours pointer and X014's EFFECT.BIN window use the same address on the Saturn (a field map and a
  combat scene never need both). Moving the colours to `PC_SZ_X006_COLOURS` is safe; moving only the EFFECT.BIN window would not be needed.
- **Matrix stack depth on the Saturn**: 40 levels of 48 B do not fit the 600 B below the pool, and the game does go past it: PC Native
  measured depth 13-14 during X014's model drawing and in an X003 menu, writing 0x060FA004-0x060FA044 (X005 object 0 on the Saturn;
  `Work\runs\agents\2026-12-02_vacated_handover.md`, 2 Dec). That is the original game's own behaviour, kept on the Saturn (rule 1);
  on the PC the pool has moved, so the writes land in the vacated range and harm nothing. Saturn free-space rule: nothing new may live
  at 0x060FA000-0x060FA0FF (the stack reaches at least 0x060FA044).
- **Save compatibility.** The Saturn save keeps its 256 B depot and deals, 60 character slots and 8-bit ids; a PC table only extends, and
  with every plane empty a Saturn save must load to the same state as without the plane (phase 8's check).
- **Region mirror.** SF3PC's `addrplan.h` already maps 0x23000000-0x24EFFFFF as the game's PLATFORM_PC tables, zeroed; nothing new for it
  to map. It only needs the `PC_SZ_*` names if it wants to log them.

## 6. Phase 4 (46b) done: what is in the code (30 Nov 2026, branch wide-ids-4)

`decomp/include/pc_sizes.h` (included by `sf3.h`) holds the whole address map of section 3 with a `_Static_assert` per table (each ends below the next, the
last below 0x24F00000), the three variables the platform sets, and the limits the modules read. On the Saturn the same names are the original's constants
(`X005_OBJ_LAST` 79, `X006_NLAST` 63 ...), so each module's SH-2 object is cmp-identical to main's without PLATFORM_PC. Variables: 0 means the default; each is clamped.

| Limit | Place | Variable (default, max) | Saturn | Done in |
|---|---|---|---|---|
| P1 X005 objects (116 B) | `PC_SZ_OBJECTS` 0x24000000, the export-27 word 0x0603CA44 set in `x005_init` | `pc_objects` (80, 256) | 80 at 0x060FA000 | x005.c (pool, clear `X005_POOL_WORDS`, 4 loops), x006.c, x007.c, x008.c, x022.c (the walks, `X005_OBJ_LAST`) |
| P3 X006 block places (O99) | `PC_SZ_X006_PLACES`, `_MODELS`, `_POINTS`, `_POLYS` (also the shared set), `_ATTRS`, `_COLOURS` set by `x006_blocks_init` | `pc_view_blocks` (8, 16): W blocks across, W x W places | 8 x 8 = 64 | x006.c: init, `x006_cell_textures`, `view_window` (W / 2), `block_places`, `view_attrs`, `view_cell`, `stream_cell`, `map_colours`, both draw loops, `block_polys`, the colour DMA, the atlas layout (`X006_ATLAS_W/H`) |
| P9 effect slots | `PC_SZ_FX_SPELL` (65,536 s16), `PC_SZ_FX_SPECIAL` (1,024 s16), filled by `x014_fx_fill` / `x044_fx_fill` at each `models_init` with the Saturn's wrap ((u8) id % 74, % 78 PD, % 37) | `pc_fx_slots_own` (0: the game fills; 1: the platform's data) | 74 / 37 (PD 78) | x014.c, x044.c: a special's block from 37 up reads the table (index `k & 0x3FF`); spells from the original count up were already the table (phase 7) |

Not done in phase 4 and why: P5 the matrix stack (it edits 1ST, `1st_sgl5.c`, in phase 1's branch: one later commit); `x014_const_74` stays 74/78 (the debug viewer's list, x046).
`pc_view_blocks` above 8: the cell texture atlas (handle 0x100 in VDP1, 4W x 32W cells) and the polygon budget (`sgl_cap_polys`: all W x W blocks are drawn) are the platform's to size.

## 7. 99 of one item in the depot and the deals (15 Dec 2026, P1b A)

The owner's SF3PC answers: P1 "B) 99, it doesn't affect game balancing in any way so it's fine" (round 9) and P1b "A)" (round 33): every
edition but Base keeps 99; Base keeps the original's 9. PC only (`PLATFORM_PC`); the Saturn's objects are unchanged. Plan:
SF3PC's `Work\sf3pc\plan_r7_depot99.md` (PC Native).

- **The cap is a run-time value**, `sf3_pc_depot_most` (`pc_sizes.h`, `PC_DEPOT_MOST`): the most of one item without row flag 0x80, 9 to
  99 (0 and anything below 9 read as 9). An item with a rare byte keeps 99, as on the Saturn. The program sets it: 99 at a play start,
  9 otherwise, and whatever the launcher writes (9 for the Base editions; SF3PC `p0/src/game_abi.cpp`, `main.cpp`).
- **The 256-byte tables stay the Saturn's view.** `DEPOT` 0x060311A0 and `DEALS` 0x06030DF0 keep a nibble up to 9, a rare item's byte up
  to 99 and a scenario item's byte up to 9. The game's save, the bank layer's store copies, the unified save's conversions (`SU_COUNT`,
  which work on save buffers) and an older program all read them as before.
- **The count planes** (section 3): a byte per item id for the live depot, the live deals and each of the bank layer's four stores. A
  plane's byte is the count when the count is 10 or more of an item without a rare byte (the table then holds 9), and 0 otherwise. So a
  plane is all 0 in every game that never keeps more than 9 of an item. X002 takes ids `kind & 0x1FF`: `PC_SZ_COUNTS_USED` (512) bytes
  of each 64 KB plane are cleared, copied and saved; the rest is room for the wide item ids.
- **Where it is done.**
  - `x002.c`: `x002_count` reads the plane first (`PC_COUNTS`: the live tables only); `x002_count_set` clamps to `PC_DEPOT_MOST` (99 for a
    rare byte) and puts a count above 9 in the plane. A count already above the most (a game saved with 99, played on with 9) is not cut:
    only a raise past both is refused (-1, as at the Saturn's cap). `x002_new_game` clears the two live planes with the tables.
  - `x026.c`: `x026_depot_full` is `>= PC_DEPOT_MOST` for an item without flag 0x80 (99 with it). `x026_old_to_depot` offers the old piece
    unless the depot holds its most of it, or more than 8 of a flag 0x80 piece (the game's own rule for those).
  - `bprep.c` `fits`: the depot's test with `PC_DEPOT_MOST`.
  - `banks.c`: `store_out` / `store_in` copy the live plane with the 256 bytes; `bank_store_merge` adds through the planes to
    `PC_DEPOT_MOST`, the rest staying in the other store; `campaign_clear` clears the stores' planes.
  - Unchanged: `x007.c`'s item won with full bags follows `x002_depot_add`'s -1; the depot window shows two digits (`x026.c` `x003_number`,
    `bprep.c` `bar_draw`).
- **The save.** SF3PC's `pc_save_out` / `pc_save_in` (`wide_ids.h`) keep the six planes' used bytes in the save's container and write them
  back at every load: 0 for a save without them (a Saturn save, an import, a PC save from before), which then loads exactly as before. A
  plane that is all 0 is not written, so the container is the one written before unless a count is above 9. A save with 12 of an item
  read by an older program shows 9.
- **P14's planes** `PC_SZ_DEPOT` / `PC_SZ_DEALS` (nibbles for ids 300 and up, sized before the owner's answer) were never used. They are
  retired, not reused, so no table after them moves.
