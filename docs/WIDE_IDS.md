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
| spells | `OPT_WIDE_SPELLS` | byte slots (text code masks 0x7F) | 65,534 | 0xFFFF | `PC_IDX_SPELLS` 0x23100000 | 7 |
| classes | `OPT_WIDE_CLASSES` | byte at record +0x78, shared with the monster id; tier from id ranges | 65,534 | 0xFFFF | `PC_IDX_CLASSES` 0x23200000 | 9 |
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

## 5. Converting a site (the recipe; phase 6, shops, is the worked example)

1. **Sites.** Take the kind's rows from the idsites csv (`Work/sf3pc/idsites*/`; never commit them), engine C only, one module per commit. Match by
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
