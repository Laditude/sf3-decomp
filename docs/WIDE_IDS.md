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
| (none yet) | | | |

## 5. Converting a site (a later phase's recipe)

1. Take the kind's rows from the idsites csv (`Work/sf3pc/idsites/`), one module per commit.
2. Wrap the site: the read of a byte or word id becomes `WIDE_SEL(KIND, <original>, <read the original and the sidecar plane>)`; a store writes both;
   a list end test uses `WIDE_END(KIND)`; a table length `WIDE_CAP(KIND)`. Structural code (tables, helpers) goes under `#ifdef PLATFORM_PC`.
3. Mark a site that stays narrow with the reason in the csv's notes.
4. Add the plane's row to section 4 and, if it is saved, to the PC container list.
5. Gate: `python -I tools/builder/build.py fitcheck S1 S2 ALL --off --ident` (and with `--sync`) must still report the packed modules equal to the
   baseline; never add a Saturn byte (X007 has 2 bytes spare).
6. SF3PC runs `idsites recall` for the kind and the wide-on logic check (plan section 5).

Not touched by any wide-id work: `tools/data/extract.py`, `emu/one_room_play.py`, `tools/disc/zones.py`.
