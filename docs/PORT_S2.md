# Porting Scenario 2 scene files to the Scenario 3 engine (first prototype)

Status 12 Oct 2026. Translated discs GS-9188 V2.000 (S2) and GS-9203 V1.001 (S3). The converted
X12BAL_7 runs in S3 in Beetle (§6).

**Result in one paragraph.** S2 scene files reach the engine only through 32-bit literal-pool words
(and a few data tables): no PC-relative branch leaves a scene file. A translation table built from
the two discs maps **44,866 of 44,905** engine references in the 194 S2 scene files (99.9 %). The
remainder is 39 references (33 addresses): scene-chosen buffers in work RAM and one unused
leftover file (X1SAR_S2: 17 references, 13 addresses). **174 of 194 scenes map completely.** The prototype rewrites
X12BAL_7 (a small S2 town room) with every reference mapped and every rewritten value checked
against S3's own slots, functions and scene usage. Engine addresses are the easy part. File ids,
message ids, flags, location ids and the Julian/monster ids still need converters. Section 3 lists
the evidence for each.

## 0. Tools (all in `tools/port/`, game data only under `Work\`)

| Tool | What it does |
|---|---|
| `extract.py WORK TAG DISC [--base-from S3]` | Extracts modules (+ `.setup` BASE), `X1/`, `X5/` and `files.json` (name, GFS id, LBA, size, SHA-1) to `WORK/TAG/`. |
| `xlate.py WORK [--csv F]` | Builds the S2→S3 table `WORK/port/xlate_S2_S3.json` (40 s). Library: `Xlate.load(json).translate(addr, resident_modules)` returns a hit with destination, method, confidence and notes. |
| `x1scan.py SCENE.BIN` | Finds a scene's code, its engine literals (with role: call / deref / arg / value) and engine-looking data words. |
| `retarget.py WORK SCENE...` | Writes `WORK/port/S2/<scene>.BIN` (converted), `.json` and `.txt` (one line per reference). |
| `retarget.py WORK --all` | Coverage over every S2 scene: `WORK/port/S2/coverage.json` and `coverage.txt` (20 s). |
| `tables.py WORK` | Prints the Markdown tables used below, from the JSON outputs. |

Run order on a fresh machine: `extract.py … S3 <S3 disc>`, then `extract.py … S2 <S2 disc> --base-from S3`,
then `xlate.py`, then `retarget.py`. Always use `python -I`.

## 1. How S2 scene files reference the engine

- **Layout.** Scenes load at 0x0605E000 and own the area up to 0x06068000 (file + work variables;
  the largest S2 scene ends at 0x06066930). The header is a run of 12-byte jump stubs
  (`d001 402b 0009 0009 <target>`) for event handlers, mixed with table pointers. SF3Tools gives the
  pointer offsets: treasure +0x0C, warps +0x18, NPCs or battle table +0x24, enters +0x30,
  arrows +0x60.
  - X1BTL99 is byte-identical on both discs, loads at 0x06060000, and was built against an older
    engine. It is excluded everywhere.
  - X1SAR_S2, X1FIELD and X1YSKI00 are not in S2's scene table.
- **Only absolute literals.** Over all S2 scenes there is not a single `bsr`/`bra`/`bt`/`bf`, and no
  `bsrf`/`braf`, whose target lies outside the file. Every engine reference is a 32-bit literal
  loaded by `mov.l @(disp,PC),Rn`.
  - Roles of those literals: 35,434 calls (`jsr @Rn`), 6,285 dereferences, 2,907 plain values
    (callbacks compared or stored), 799 arguments (buffers and callbacks passed to engine functions).
  - Retargeting therefore never changes code size or layout. It overwrites literal words in place.
- **Targets.** Of the 44,905 references:
  - 17,632 go to 1ST functions and variables, called directly;
  - 7,335 to X002, the 76-entry jump table plus 5 "data slots";
  - 9,191 to X022 (towns) and 210 to X012 (battles), the overlay at 0x06070000;
  - 2,769 to X005, 750 to X006 and 938 to X003, whose load addresses all differ in S3;
  - 5,332 to RAM outside any module: 1ST variables, buffers, the battle map at 0x060B8000;
  - a few hundred to the scene-loaded overlays (X017, X023, X024, X025, X026, X032, X033).
- **Data slots.** Some jump-table entries are not stubs but `pointer, 0, 0`, for example X002
  slot 7 = `0602A054` → the game-state pointer. Scenes read the pointer through the slot address.
  `disasm.exports()` skips them, which shifts every later index. The new tools index slots as
  offset/12.
- **Data pointers.** Some data tables hold engine addresses: function-pointer tables, and literal
  pools of leaf functions the code finder does not reach.
- **Finding references reliably.**
  1. Code is found by recursive descent from the header stubs, `bsr` targets and words that point
     at prologues (`tools/sh2/disasm.Module`).
  2. Then comes a *prologue sweep*: any `mov.l rN,@-r15`/`sts.l pr,@-r15` outside known code whose
     walk decodes cleanly to a return without running into known code or pools.
  3. This finds 11,346 functions (2,987 by the sweep), 53 % of the scene bytes.
  4. A literal counts as an engine reference only if a decoded instruction loads it; its role comes
     from how the loaded register is used.
  5. Other aligned words that look like engine addresses are only *candidates*. They are rewritten
     when they are exactly a jump-table slot or function entry, or an address the engine itself
     uses (votes), with confidence ≥ 0.8. 234 were rewritten, 190 already correct and 399 left as
     look-alikes, mostly coordinates such as `0x06000016`.

## 2. The translation table

### 2.1 How addresses are matched (highest priority first)

1. **Jump-table slot.** The S2 slot's target function is paired with an S3 function (below), then
   looked up in S3's jump table.
   - Results: `same` index, `moved`, or `data slot` (pointer entries paired by index, shifted like
     their neighbours).
   - "Unexported" (the function exists but has no S3 slot: call it directly) no longer occurs for
     S2.
2. **Function.** `moddiff.compare` pairs functions by masked signature, then by similarity. The new
   tools add three fixes:
   - functions are seeded with every address the modules and scenes of that disc call through a
     register (1ST's SGL routines have no prologue, so 1ST went from 404 to 673 functions);
   - ties inside groups of identical signatures are broken by the local code shift (this fixed
     1ST 0x06014340/0x06014374, which had been swapped);
   - in slot families the shift of byte-identical neighbours is applied.
   - Match kinds: `bytes` (identical code bytes), `identical` (identical apart from moved
     addresses), `shape` (same instructions, some constants differ), `similar` (ratio).
3. **Byte pattern.** For a data address or a mid-function entry, a 16 to 32-byte window found
   exactly once in the S3 module.
4. **Engine votes.** For every paired function, the two instruction streams are aligned. Each RAM
   literal S2 loads votes for the literal S3 loads at the same instruction.
   - Votes are kept per voter module and only those from resident modules count. X009 keeps
     variables at 0x060B85DC (+0x1010 in S3), where battles keep the map, which must not move.
5. **Scene votes.** Library functions compiled into every scene, the same code on both discs, are
   paired by masked signature and literal list. This is independent of the module pairing and is
   used to confirm or contradict it (§2.4).
6. **Interpolation and pages.** An address between two voted neighbours with the same shift gets
   that shift (confidence 0.7 inside a run of 3 or more). A 4 KB page that scenes on both discs use,
   with no engine vote moving it, keeps its address (0.6).
7. **Manual** (`xlate.MANUAL`, checked by hand):
   - X002 slots 73 and 75: item counter +1/−1. S2 keeps a byte array at 0x06030870; S3 packs the
     counters (0x0602C140/0x0602C1A0). Same slot, same meaning.
   - 1ST 0x06011548 → 0x06011560: S3 put `rts` in front of this pad-repeat routine; S3's own scenes
     call the stub.

Confidence: 1.0 for byte-identical, 0.95 identical, 0.8 shape, 0.4 + 0.4 × ratio for similar, +0.1
when scene votes agree. A contradicting scene vote caps it at 0.3. `retarget.py` rewrites from 0.6
up.

### 2.2 Overlays: which module sits at a shared address

Modules share load addresses, so one literal can mean different things:
- 0x06070000: X012 or X022;
- 0x06054800: X007 or X008;
- 0x06078000: X023, X025, X026 or X033;
- 0x06088000: X014, X017, X018, X032 or X035;
- 0x060A0000: S2's X019 data, X049, or a plain buffer.

The tool decides per reference:
- **Always resident:** 1ST, X001 to X006. **Towns** add X008, X021 and X022. **Battles** add X007,
  X011 to X015. Every module the scene loads itself is added on top.
- **Battle files, X012 vs X022.** X002 slot 68 (S2 0x0602B6D8) is *begin cutscene*: if flag 0x103
  ("in battle") is set, it loads X022 (file 0x173) over X012 and calls X022 slot 1. Slot 69 ends the
  cutscene and reloads X012 (0x16A). The tool follows these calls, and explicit loads, through each
  function in address order. Functions without a switch of their own inherit the state at their
  call sites. A function that reloads one module must have run under the other. Calls to X022-only
  slots (64 and up) count as evidence. 168 references (0.4 %) still rest on the "otherwise X012"
  assumption; each is flagged with the X022 reading.
  **Tasks and callbacks (17 Nov 2026):** a function nothing calls directly but whose address is taken
  (passed to 1ST's task_add, called through a pointer) now takes the state where its address is
  taken. Before, such a function had no state, so the X022 calls of six S2 cutscene tasks kept X012's
  reading: battle 77's victory task called S3's `say_at` (slot 26) for S2's actor getter (S3 28), its
  portrait load waited frames inside the frame's task pass, which re-entered itself until the
  draw-job queue overflowed (`ENGINE_NOTES.md` "The draw-job queue overflows in a battle cutscene").
  The rule changes exactly 10 literals in X1BTL204, 215, 220, 222, 226 and 237, and nothing in S1's
  or the PD's files; the six functions are C (`decomp/s2/scenes`), fixed there too
  (`BUGS_AND_FIXES.md` section 3).
  **The port's files regenerated with the rule (17 Nov 2026, evening).** `retarget.py` and `port_scenes.py` run again
  as `build_unified.py` runs them (every scene file of S2's table, `--fallback-row 62`, `--base-count` 1186) into a
  copy, compared with `Work/port/S2` and `Work/port/S2bank`, then the differing files copied over in one step (the old
  ones kept in `Work/port/_backup_2026-11-17_s2follow`):
  - `S2bank/mod`: 6 of 638 files, 10 words, each the literal above: `_2S019D` (X1BTL204) 0x0605F044 and 0x0605F0E0
    0x060702A0 -> 0x06070354; `_2S01A8` (X1BTL215) 0x0605F9D4 0x06070138 -> 0x06070150, 0x0605F9E0 0x0607018C ->
    0x060701A4, 0x0605FAC4 0x06070150 -> 0x06070168; `_2S01AD` (X1BTL220) 0x0605EF50 0x060702A0 -> 0x06070354;
    `_2S01AF` (X1BTL222) 0x060608DC 0x06070138 -> 0x06070150; `_2S01B3` (X1BTL226) 0x0605F580 and 0x0605F624
    0x060702A0 -> 0x06070354; `_2S01B8` (X1BTL237) 0x0605EBC8 0x06070138 -> 0x06070150. `scenes.json` and
    `report.txt` byte-identical.
  - `S2`: the same six `.BIN` (the same words); their `.json` / `.txt` with those references; report-only changes in
    15 more files, no word changed (every reference's value checked equal): functions newly given the X022 state by the
    rule whose references read the same in both overlays (X1BTL202, 203, 206, 207, 209, 214, 217, 219, 221, 224, 228;
    X1BTL218 two slot-18/19 calls now "X022/slot", the same address), and in X1BTL227, 229 and X1SAR_E5 the match method of 1ST 0x0600A6F0 and 0x0602141C
    ("same bytes found once", the same values; the three were extracted again on 12 Nov). `coverage.json/.txt` written
    again (their copies were from 12 Oct and an older finder): 45,136 literals, 173 left on the "assumed X012" reading
    (183 before the rule, counted over the files' reports).
  - The scene build and its relink from the new originals equal those from the old (`scenes.py --disc S2 build` packed,
    option off, and `relink.py`, for the six files, each over a work folder of its own: the six hybrids, their generated
    C and the six relinked files with their maps byte-identical): the C replaces those functions in every build, so
    the regenerated words only bring the originals in line with it (the funcdiff notes' "the port's old readings" now
    describe the originals before 17 Nov).
  - The other four tasks' cutscenes played against the S2 disc (battles 55, 60, 62, 66: no frame wait inside another,
    the queue at the disc's depth, no fault, the flashes and tints as on the disc; `ENGINE_NOTES.md`, after "The draw-job
    queue overflows in a battle cutscene"). Battle 62 itself needs a fix of its own on S3's engine (S2's Dessheren is S3's
    "Ally Dragon" token 0xB7: `BUGS_AND_FIXES.md` section 2).
  **S2's title ported (18 Nov 2026).** `port_scenes.py` SOURCES S2 `text_blocks` lists rows 2 and 3 (X1OPMOV, the title,
  whose text bank is X5JINMEI) beside 4-6; the title shows no message of the bank (the scan finds no id to renumber).
  `retarget.py` and `port_scenes.py` run again as above into a copy (Work/tmp/s2title/pw), compared file by file with the
  live folders, the differing files copied over in one step (the replaced ones in `Work/port/_backup_2026-11-18_s2title`):
  - `S2`: 573 files byte-identical (X1OPMOV was retargeted already; the live folder's coverage files stay).
  - `S2bank/mod`: one new file, `_2S01FC.BIN` (X1OPMOV, S2 id 0x1FC): the retargeted file with 11 words the port changes
    as in every scene file (three loader calls' pool words to the port's thunks 0x02431210/20/28; eight module ids put
    back to S2's own 0x162-0x173, which the bank's file map gives as S3's X003-X022); the other 638 byte-identical.
  - `S2bank/scenes.json`: rows 2 and 3 X1OPMOV (x1 1666, x5 1781 the ported X5JINMEI as rows 4-6, mpd 1540
    `_2M015F.MPD` and chr 1259 `_2C04CE.CHR` as row 6, location 3 / 4, music 0) in place of row 62's files; the file map's
    S2 id 508 -> 1666; and every id from 1666 on one higher (158 ids, 1666-1823 -> 1667-1824), as the bank's files take
    ids in name order and `_2S01FC` sorts before `_2S01FD`. Items, fronts and the data file's id unchanged.
  - `S2bank/report.txt`: the two SKIPPED lines become X1OPMOV's two lines, 924 of 1280 ids mapped (923), 206 of 206 scenes
    (204), and the file list with the new file and the shifted ids.
  The Standalone builds map a bank's ids through its own report (`banks_build.unified_to_image`), so the shift changes
  nothing there; in `build_unified.py`'s one numbering the PD's and S1's ports (from 1824, 2032) were made after the old
  638 files and would need making again. The S2 scene build (the builder's Definitive S2, 18 Nov): 197 files built (196
  before), X1OPMOV with 30 of its 33 functions C (library blocks, 4,172 of 4,474 code bytes); not relinked, as it is not
  fully C (two 22-byte functions, 0x0605F2F8 and 0x0605F320, whose only C is S3's X1BARRIE own 0x06060CA4, and one
  258-byte function of S2's own; no Ghidra export of S2's X1OPMOV for `scene_pipe.py`), so the image takes its packed
  build. Rows 2 and 3 are still behind the portals to bank 0 (the own-title boot waits: `SCENARIO_BANKS.md` 13.3).

### 2.3 Module summary

| Module | S2 base | S3 base | file id S2→S3 | slots: same / moved / data / unexported / none | functions: bytes / identical / shape / similar / none | scene refs |
|---|---|---|---|---|---|---|
| 1ST | 06004000 | 06004000 | 0x2→0x2 | – | 639 / 0 / 0 / 15 / 19 | 17632 (4 unmapped) |
| X001 | **060FD000** | 060F6000 | 0x160→0x1c4 | 1 / 0 / 0 / 0 / 0 | 0 / 0 / 1 / 1 / 0 | – |
| X002 | 0602A000 | 0602A000 | 0x161→0x1c5 | 64 / 0 / 5 / 1 / 6 | 52 / 0 / 9 / 11 / 6 | 7335 |
| X003 | 06036000 | 06036800 | 0x162→0x1c6 | 43 / 0 / 0 / 0 / 0 | 69 / 1 / 2 / 14 / 18 | 938 |
| X004 | 06048000 | 06048000 | 0x163→0x1c7 | 36 / 0 / 0 / 0 / 0 | 68 / 0 / 0 / 0 / 0 | 16 |
| X005 | 0603C100 | 0603C900 | 0x164→0x1c8 | 35 / 0 / 4 / 0 / 0 | 68 / 0 / 7 / 7 / 0 | 2769 (4) |
| X006 | 06044800 | 06043D00 | 0x165→0x1c9 | 17 / 14 / 0 / 0 / 0 | 61 / 0 / 6 / 12 / 2 | 750 (1) |
| X007 | 06054800 | 06054500 | 0x166→0x1ca | 17 / 6 / 1 / 0 / 2 | 69 / 0 / 11 / 15 / 14 | 82 |
| X008 | 06054800 | 06054500 | 0x167→0x1cb | 21 / 0 / 0 / 0 / 0 | 68 / 0 / 15 / 16 / 3 | 158 |
| X011 | 06068000 | 06068000 | 0x169→0x1cd | 18 / 0 / 9 / 0 / 0 | 48 / 0 / 3 / 2 / 0 | 4 |
| X012 | 06070000 | 06070000 | 0x16a→0x1ce | 61 / 0 / 1 / 0 / 2 | 157 / 0 / 0 / 41 / 13 | 210 |
| X013 | 06080000 | 06080000 | 0x16b→0x1cf | 10 / 0 / 0 / 0 / 2 | 53 / 1 / 29 / 41 / 14 | 2 |
| X014 | 06088000 | 06088000 | 0x16c→0x1d0 | 0 / 74 / 0 / 0 / 10 | 216 / 0 / 29 / 81 / 56 | – |
| X021 | 06068000 | 06068000 | 0x172→0x1d6 | 11 / 0 / 8 / 0 / 0 | 32 / 0 / 2 / 0 / 0 | 31 |
| X022 | 06070000 | 06070000 | 0x173→0x1d7 | 26 / 66 / 0 / 0 / 0 | 93 / 0 / 6 / 5 / 9 | 9191 |
| X023–X026, X033 | 06078000 | 06078000 | 0x174–0x177, 0x17a → 0x1d8–0x1db, 0x1df | X033: 3 +1, 4 −1; others same | mostly bytes | 147 |
| X024 | 0028C000 | 0028C000 | 0x175→0x1d9 | 7 same | 17 / 0 / 0 / 2 / 5 | 240 |
| X032 | 06088000 | 06088000 | 0x179→0x1de | 25 / 0 / 1 / 0 / 0 | 99 / 0 / 4 / 8 / 13 | 53 |
| X046 | **06060000** | 06040000 | 0x17d→0x1e4 | 6 / 0 / 0 / 0 / 1 | – | – |
| X048 | 06049000 | 06048D00 | 0x17e→0x1e5 | 1 same | 4 bytes | – |
| X049 | **060A0000** | 06048D00 | 0x17f→0x1e6 | 1 same | 151 / 0 / 0 / 4 / 0 | 6 (X1ENDING) |

The full list, with every S2 function, slot and voted address, is `Work\port\xlate_S2_S3.json`
(also `.csv`). It holds 3,301 function pairs, 666 slots, 1,835 pooled and 2,995 module-internal RAM
addresses, 173 scene-vote addresses and 82 shared pages. It is generated from the discs, so it is
not committed.

**Slots that move (S2 → S3).**
- X022: 0–25 same, 26–35 +2, 36–42 +3, 43–54 +6, 55–91 +15. All 92 S2 slots have an S3 slot.
- X006: 17 +2, 18–30 +3.
- X007: 18–19, 21 and 23–25 −1; data slot 20 → 19.
- X033: 3 +1, 4 −1. X018: 4 +1.
- X014: shifts +1 to +8 throughout. Scenes never call X014.
- X003, X005, X006, X007, X008, X048 and X049 load elsewhere in S3, so even same-index slots get new
  addresses (+0x800 for X003/X005, −0x300 for X007/X008/X048).

**RAM that moved**, from votes:
- 1ST work variables move by region: +0x90 around 0x06021400 (pad input 0x0602141C/1E/2A →
  0x060214AC/AE/BA), +0x180 around 0x06023800–0x06023A00 (text/window state 0x06023950/60/70 →
  0x06023AD0/E0/F0, 0x0602389C → 0x06023A1C).
- X002's tables: event flags 0x06030670 → 0x06030FA0, game state 0x06030320 → 0x06030C50.
- 0x06053800 → 0x06053500, with X007/X008.
- Unchanged: the scene work page 0x060A0000 (0x060A0008/0C in every scene), 0x060B0000–0x060B9FFF
  for scene use (map array 0x060B8000, stride 64, the same in both engines), 0x060FFCxx and low-RAM
  0x00290000/0x0029210C.

### 2.4 Cross-check with scene votes

There are 173 engine addresses that shared scene library code fixes independently. The module-derived
table agrees for 68 functions, 61 slots, 6 module data addresses and 29 RAM addresses. Four differ,
and all four are context cases that `translate()` resolves:
- 0x060A0000/08/0C are X049 addresses in S2's X1ENDING but a buffer everywhere else;
- 0x0604B000 → 0x0604AD00 follows X048/X049's −0x300 move.

Earlier rounds of this check found and fixed real errors:
- a swapped 1ST pair;
- the X022 and X012 slots beyond 0x400 (next section);
- X009's RAM leaking into battle addresses.

### 2.5 Findings that correct earlier docs and tools

- **`disasm.exports()` scans only the first 0x400 bytes.** Jump tables are longer. S2 X022 has 92
  slots and S3 X022 107; S3 X012 has 75 (MODULES.md says 74); S3 X014 92 (86); S3 X002 84 (77).
  - S1_S2_GAPS A4 ("S2 X022 slots 71–82 not exported on S3, 83–85 no match, add export stubs")
    is an artifact of that limit. All S2 X022 slots map to existing S3 slots, 55–91 at +15.
  - The PORTING_S1_S2 slot counts and engine_diff export counts are affected the same way.
  - Fix suggested: scan stubs until the first non-stub, non-pointer entry. `tools/port/xlate.jump_table`
    does this.
- **Pointer entries in jump tables.** `exports()` skips them. They exist in X002, X005, X007, X011,
  X012, X021 and X032.
- **`tools/ghidra/prepare.py` on S2.**
  - It crashes on X019 (S2's X019 is a data file with no jump table).
  - Its fixed X001 base 0x060F6000 is S3's. S2's X001 is at 0x060FD000.
  - `extract.py` works around both; `Work\S2\X001.BIN.setup` was corrected by hand.
- MODULES.md's X049 base 0x06048D00 is S3's. In S2, X049 loads at 0x060A0000 and X046 at 0x06060000.

## 3. Other id spaces a converter must remap

| Id space | Where it appears in scene files (evidence) | S2 vs S3 | How to detect / convert |
|---|---|---|---|
| **GFS file ids** (directory position) | r4 of the 1ST loaders 0x060124B8/0x060124F0 (S3 0x060124BC/0x060124F4; r5 = destination). Seen 223 times: 161 load modules (X023, X025, X026, X033, X017, X032, X024, X012/X022…), 17 load S2-only sprite sets (XB205EV.CHR, XCHIKA.CHR…), 44 load ITEM_CG.DAT, X5JINMEI.BIN, DEBUG.FNT and ENDLOGO.SPR. X002 slots 68/69 load X022/X012 by id inside the engine. | All differ: S2 module ids 0x160–0x17F, S3 0x1C4–0x1E6. | **Implemented for module loads** (16/32-bit literal used only as that r4 → S3 id of the same name). Data files need the merged disc's directory: a name → id map at build time. Same-name files (ITEM_CG.DAT, X5JINMEI.BIN) differ in content, so decide per file. The scene table rows (below) hold more ids. |
| **Message ids** | (a) r4 of X003 slot 14 (system window). Town banks: S2 0x87B "finds {n} gold coins" = S3 0x914 (+0x99, the shift engine_diff found). (b) A 32-bit literal stored to (S2 0x06023970)+0x14 before X012/X022 slot 19 (dialogue). X1BTL202 0x925 = "Although the enemy is divided into two armies…", X1BTL201 0x8F2. (c) Probably NPC talk tables in data. | X5 layout differs. Shared prefix: S2 X5JINMEI has 1,536 strings and S3 1,792; banks start to differ at 0x300 (S2) and 0x21C (S3). Battle banks and town banks keep scene text at different ranges. | Rebuild each ported scene's X5 in S3 layout: S3's shared part, then the S2 scene strings. Renumber ids by text equality for the shared part and by offset for scene text. Patch (a) and (b) literals: (b) is always a 32-bit pool literal. `x5decode.all_strings()` never decodes the last block (ids ≥ 0x900 in S2 battle banks); decode block 9 manually, as done here. |
| **Event flags** | r4 of X002 slot 12 (test, 1,925 calls), 13 (set, 1,774) and 14 (clear, 656). Bit array (id & 0xFFF)/8 at S2 0x06030670, S3 0x06030FA0 (4,096 flags, 512 bytes, the same size). Also treasure-table `flagUsed`, and probably NPC/warp tables. | Ranges overlap: S2 0–0xFFF, S3 0–0xF11, top ids identical (0x110–0x113, 0x13E = system flags; 0x103 = in battle). | Partition: keep the system flags; move S2 story flags into an unused block, or a second bank on the cartridge. Needs a flag-usage census of both discs (the r4 lists above). Immediates up to 127 are `mov #imm`; larger ids are 16-bit literals, so patch the pool word. |
| **Character ids** | r4 of X022 actor functions (slots 26–47…; top values 0x14 Medion, 0x15 Campbell, 0x3D+ = cutscene actors), X002 slot 11 (character record), battle slot tables. | 58 of 60 identical (SF3Tools). 0x1F is Julian (S2) vs Gracia (S3); S2's Gracia is 0x28; 0x3B differs. | **Implemented (build 28): `tools/port/charmap.py`, §12.** 0x1F → 7 and 0x28 → 0x1F at 210 sites in 10 ported scenes. |
| **Monster ids** | Battle slot tables (unit +0x78, byte) via header +0x24. | 191 vs 212 records; 159 id+name equal, 32 differ (some only renamed). | Monster banks (S1_S2_GAPS #1). Leave battle tables alone until the bank loader exists. |
| **Item ids** | Treasure tables (+0x0A), shop/give calls. X002 slot 41 masks to 9 bits in S3 (byte in S2). | S2's 256 items all equal in S3 (300). | No remap. |
| **Spell ids** | Battle/AI data. | 60 of 61 equal; 0x21 Breath of Wind vs S3 laser. | Drop or remap 0x21 only. |
| **Location / warp ids** | Warp table (+0x18) `map` byte, scene-table column 0 (location id; several rows share one: S2 48, 49, 83…). | Separate S2/S3 numbering; S3 has 169 rows, S2 206. | Allocate new location ids in the merged table and rewrite warp `map` bytes and any scene-change calls (mode 999 + scene/entry in the game-state struct; see debug scene select). |
| **Sprite / CHR ids** | NPC table +0x00 sprite id; actor sprite arguments. | S2 CB*.CHP, CBF*.CHP and X*.CHR sets differ from S3's. | Map by file name and content hash. S2-only sets become new files. |
| **Music / sound** | Scene-table music column (S2 0x0B–0xF8). 1ST 0x060128D8 → 0x060128E8 takes r4 0–0x282 with the same top ids on both discs (0x20C, 0xF0). | Command numbering looks shared; the sound data on disc differs. | Listening check needed; probably remap only music ids, through a per-scenario sequence bank. |

## 4. Prototype: X12BAL_7

- **Why this file.** X12BAL_7 is a small real town room: S2 scene-table row 69 (counting from 0), location 49,
  files X52BAL2 / BAL_27.MPD / XS2BAL.CHR, music 0x10. It has 7,616 bytes, 25 functions, 58 engine
  literals (40 distinct), one data pointer and no module loads. Output: `Work\port\S2\X12BAL_7.BIN`
  (+ `.txt` and `.json`).
- **Result.** 31 literals rewritten, 28 already correct, nothing unmapped. 1ST functions move 0 to
  +0x90, X005 slots +0x800, 1ST variables +0x180, 0x06053800 → 0x06053500.
  - Every rewritten value is an S3 jump-table slot (12), an S3 function entry (34) or an address S3
    scenes use themselves (13).
  - File size and layout are unchanged; only literal words differ.
- **Also converted** (same checks pass):
  - X12BAL_9 (loads X023 by id 0x174 → 0x1D8);
  - X1BTL202 (380 literals, 233 rewritten, overlay switching inside the intro cutscene; 4 page-rule
    buffer addresses).

**Still needed to load it in S3:**
1. **Files on the merged disc:** the converted X1, an X5 rebuilt in S3 layout (§3), BAL_27.MPD and
   XS2BAL.CHR (S2-only). The MPD and CHR formats are not yet compared with S3's.
2. **A scene-table row:** 16 bytes, at X002 0x57D0 (169 rows) and in X046's copy (0x060479B0).
   Fields: new location id, X1 id, CHP 0, X5 id, music, MPD id, 0, CHR id.
   - The table is fixed-size: move it to the cartridge, or reuse a dead row for a first test.
   - The debug scene select (X018 0x06088FE0) can jump there without warps.
3. **Its tables:**
   - warp `map` bytes (0x45) → merged location ids;
   - treasure: item 1, flag 0xFFFF;
   - the enter table is position-only.
4. **Behaviour check** of the non-identical functions it calls (next list): X005 slots 11, 20 and 28,
   1ST 0x06016D7C.

**S3 functions that exist but behave differently from S2's**, most-used first:
- X002 slots 68/69 (1,187 uses, begin/end cutscene): same logic, S3 file ids. Fine.
- 1ST 0x06016D7C → 0x06016E04 (426): S3 adds a 4-instruction preamble.
- 1ST 0x06013B00 → 0x06013A80 (234) and the frame wait 0x060111B4 → 0x060111C0 (152): frame and
  register changes.
- X005 slot 11 (205): actor limit 64 → 80.
- X005 slots 20/28 (197/192): an id bound of 90 or 150 → 300 (probably sprite entries).
- X012 slot 33 (51): `cmp/ge` → `cmp/gt` (boundary changed).
- X012 slot 25: limit 36 → 61.
- X002 slot 37: limit 64 → 72. Slot 41: item ids 8 → 9 bits. Slot 1: constant 0x9E → 0xE5.
- X002 slots 73/75: packed item counters (manual mapping).
- 1ST 0x06011548: retired in S3. The ported scene calls S3's stub, as S3's scenes do.
- X006 slots 11/27: new VDP2 colour-RAM writes.
- X032/X033/X025/X024/X008 slot entries: register allocation plus small constant changes
  (X033: 0xF321 → 0xF331).

`Work\port\tables.md` has the full list with use counts.

## 5. Coverage over all S2 scene files (194; X1BTL99 excluded)

| | references | distinct S2 addresses |
|---|---|---|
| code literals into the engine | 44,905 | 670 |
| rewritten (moved in S3) | 24,855 | 258 |
| already correct (same address in S3) | 20,011 | 379 |
| unmapped | 39 | 33 |
| of the mapped: battle overlay assumed X012 | 168 | – |
| data words: rewritten / correct / left as look-alike | 234 / 190 / 399 | – |
| module file loads rewritten / other file loads | 161 / 62 | – |

- **By target.** 1ST 17,632 (4 unmapped). X002 7,335. X022 9,191. X005 2,769 (4). X006 750 (1).
  X003 938. RAM 5,302 mapped (30 not). Everything else is fully mapped.
- **Unmapped, grouped:**
  - **13 addresses (17 uses) in X1SAR_S2.** It is not in S2's scene table and references
    1ST/X005/X006 data that S2's own engine no longer has (an older build).
  - **15 scene-chosen work-RAM-L buffers** (16 uses, 0x00222000–0x00296F60, e.g. X1FED68 0x00294FE0,
    X1SUWAN 0x0027FF00), plus 0x060E0000, 0x060F0000 and 0x25C60000 (VDP1). These are load
    destinations no engine code names, and S3 scenes do not use those pages. Check them against S3's
    low-RAM map (X5 and CHR areas) before reusing them.
  - **2 references into non-resident overlay regions** (0x06079800 in X1SO_1FA/X1SO_B1A, 0x060A1F80
    in X1B_ROYA).
- **Per scene.** 174 scenes are fully mapped. 19 have 1 to 3 unmapped references, X1SAR_S2 has 13.
  `coverage.txt` lists each scene.

## 6. First S2 scene running in S3 (12 Oct 2026)

**X12BAL_7 loads and plays in S3** (Beetle, SF3X test roster + debug, field state 4 jumped to scene
170): the room renders, Julian walks with camera and collision, and the field menu opens.

- **Files** (test image `Work\images\s2room`, added with `emu/make_image.py`, which now adds whole files
  whose names are not on the disc): `_2C0069.CHR` = XS2BAL.CHR unchanged, `_2M0069.MPD` = BAL_27.MPD
  converted by `tools/port/mpd.py`, `_2X10069.BIN` = the retargeted scene, `_2X50069.BIN` =
  X52BAL2 rebuilt by `tools/text/x5port.py` (shift +0x9A; this room prints no dialogue). New ids
  1186–1189 follow S3's 1186 entries in name order.
- **Scene row:** `scenes_ext.json` test row 170 (location 0x31, music 0x10, CHP 0), served from the
  cart's scene table (SF3X build 18).
- **Bisection** with mixed rows (S2 code on an S3 map, S3 code on the S2 map, S2 sprites under S3
  code) showed the S2 scene code and the S2 CHR run unchanged; only the MPD needed converting.
- **MPD header.** S3's header has 24 words, S2's 22: S3 inserts palette 3 (word 17, 0x200 bytes to
  CRAM +0x600, used when word 7's list is empty) and a 0xFFFF-terminated texture-id list (word 18)
  after palette 2. S2 words 17–21 are S3 words 19–23. Unconverted, S3's X006 0x06044410 passes word 23
  (an S2 constant) to X005 and crashes. `mpd.py` writes the S3 header into the free space below 0x2000
  (palette 3 = palette 2, empty list) and repoints the header pointer; nothing else moves. All 119
  S2 maps are S2 layout; the S3 disc's only S2-layout maps (BTL42, MUHASI, SNIOKI) are unused leftovers.
  Chunk data (models, surfaces, textures) needed no change for this room.
- **State upgrades with added files** (`emu/state_patch.gfs_dir_writes`): GFS keeps the loaded entry
  count at 0x060243F0 and in its current directory (0x06022630), and the records past the old count hold
  0x01 filler in their unit/gap/fn/atr bytes. All three are now written for added files. Without them
  the game shows "CD READ ERROR".
- The debug-mode location banner shows a wrong name for scenes past 168 (a 169-entry table). This only
  affects debug mode.

## 7. A whole S2 town in S3: Balsamo (12 scenes)

`tools/port/port_scenes.py WORK --rows 62-73 --first 170 --fallback 50` ports S2 rows 62–73 (town,
houses, shops, church, HQ) as merged scenes 170–181; `build_sf3x.py --port WORK/port/S2scenes/scenes.json`
adds their rows and file map; the test image is `Work\images\s2town` (94 added files).

**Checked in Beetle** (S3 field state jumped to each scene): the town's opening cutscene plays
(camera pan over the burning town, S2 portraits, all dialogue lines correct: "What was that...?",
"That was too big to ignore...", "...Some clue to be found here in Balsamo. Let's look around."),
then the player walks and inspects; a house, the church (pews, priest, walking NPC) and the HQ load.
Every warp of the town resolves to the right merged scene (X002's resolver called for each exit id).

What the port needed beyond §6:
- **Message ids in the place-name list** (header +0x60, 12-byte entries; X008 0x06055C42 cycles
  through it): "Headquarters", "Church", "Weapon Shop"… are ids in the bank's *shared* range, where
  S2 and S3 number differently. Shared-range ids (place names, the current-message global, X003
  slot 14's r4) map to the S3 id with the same text, or the S2 string is appended to the ported bank.
  r5–r7 of X003 slot 14 are window parameters (0x81, 0x90, 0xA0), not message ids.
- **Dialogue-range ids stored to scene variables** (the HQ keeps a conversation's first id at
  0x0605F990) are renumbered too (reported per site).
- **Warps** (X002 0x0602C706): the scene's warp table is a list of 32-bit words. A section header
  (bits 14..9 zero) holds the *current* scene number; entries hold the entry point (bits 31..27),
  a flag that disables the exit when set (bits 26..15; 0x7FF/0xFFF = none), the exit id (bits 14..9)
  and the destination scene (bits 8..0). An exit id with no entry uses the section's first exit with
  entry 0. Both numbers are 9 bits: **merged scenes must stay below 0x1FF** (enough for ~350).
  Some tables end with 0xFFFFFFFF instead of a 0x1FF section.
- **File loads by id** (the HQ crashed: it reads S2's ENEMYS.CHP/ENEMYS2.CHP at S2 offsets, and
  CBF*.CHP sprite sheets by ids from a data table). SF3X build 22 adds loader thunks at fixed cart
  addresses (`cart/hooks.s` port_load, 0x02431200 + 8 × (8 × source + loader)). The port tool points
  every loader literal of a ported scene at them and keeps the scene's own (S2) file ids, undoing
  retarget's module-id rewrites. The thunk maps r4 through the data file's port map (+0x44) and jumps to
  the 1ST loader with everything else untouched; an unmapped id goes through unchanged and is
  noted at 0x02462220. The map: files the port adds, modules and X5JINMEI/ITEM_CG.DAT/DEBUG.FNT by
  name, S3-identical files by SHA-1, and every S2 sprite sheet (.CHP/.SPR, 19 MB), because
  table-driven ids can't be found statically.
- retarget.py now records every call to the six S2 loaders (0x06012234, 0x06012498, 0x060124B8,
  0x060124D8, 0x060124F0, 0x0601250C) and the literal address of each file id.

**Not done yet** (each a converter step for the unified builder):
- Location ids and music ids keep S2's numbers (location 0x31 is an S3 place, music 0x10 an S3 track).
- The S2 HQ lists the force with X002's enumerator into a 0x84-byte stack buffer (the battle-end bug
  of build 14) — needs the enum_short treatment for ported scenes once the force can exceed 60.
- Character ids (Julian 0x1F → 7), flags (S2 story flags overlap S3's), the S2 overworld (row 9),
  battles and monster banks.
- The debug banner names scenes past 168 from a 169-entry table (debug mode only).

## 8. All S2 field scenes, as scenario bank 2 (build 23)

The merged numbering of §7 cannot handle scene numbers and flag ids that scene code holds in 8-bit
immediates (`mov #47,r1` before writing game state +0x10, flag ids below 128 for X002 slots 12–14).
So S2 keeps its own numbers in **scenario bank 2** (`docs/BANKS.md`): `port_scenes.py` no longer
renumbers warps or scenes, and writes all 206 S2 rows as bank 2 (a row not ported uses the files of
`--fallback-row`).

    python -I retarget.py WORK <every S2 field X1>
    python -I port_scenes.py WORK --rows <153 field rows> --fallback-row 62 --out WORK/port/S2bank
    python -I build_sf3x.py <S3 disc> OUT --test-roster --port WORK/port/S2bank/scenes.json
    python -I make_image.py <S3 cue> Work/images/s2bank <OUT patcher folder> <debug patch> WORK/port/S2bank/mod
    python -I smoke_scenes.py Work/images/s2bank <field state> <OUT patcher folder> WORK/port/S2bank/scenes.json --portal 0x1C2

- **Ported:** 148 of the 153 non-battle rows (the 5 skipped use the special name bank X5JINMEI:
  opening, dream, ending). **Build 64:** rows 4-6 (Gabriel's X1DREAM and the ending X1ENDING) are
  ported too: `port_scenes.py text_blocks` treats X5JINMEI for those rows as a field bank whose
  dialogue is Gabriel's block 0x44B-0x47B (moved to S3's 0x966, shift +1307; 16 message ids in
  X1DREAM's code renumbered; X1ENDING uses none). S2's ending plays no movie files. Rows 2-3 (the
  opening movie and logo) stay skipped: S3's title serves every bank. 463 files added (directory 1649 entries: the 4 MB cart's 4096-entry table).
- **Smoke test** (`emu/smoke_scenes.py`): portal 0x1C2 from the S3 field state into bank 2, then each
  scene by its own S2 number, 480 frames with the confirm button tapped. **148 scenes, no crash, no
  missing file.** S2's opening scene 46 hands over to 47 by its own script. 130 end on a visible scene
  (towns, harbour, ship deck, churches, HQs, castle, the sea); 15 show the player on a dark map
  (dark rooms or entry 0 not being a real entrance), 3 stay black (49 SAR_W, 105 STAMPN, 141 S_WJI5).
- The same smoke test with §7's merged numbering also passed (no crash), but there S2's opening
  jumped to S3 scene 47, which is the problem banks solve.

## 9. S2 battles in bank 2

All 53 S2 battle rows are ported with the same tool (retarget: 44 battle scene files, 4 with an
unmapped literal). What battles needed:

- **The scene row's third column is the battle id**, not a CHP file: X002's main loop (0x0602CC4E)
  copies it to game state +0x18 and loads the battle modules when it is non-zero. Battle ids are
  one numbering across the scenarios (S2 41–80, S3 81 on): X007 records a result per battle at game
  state +0x120 + (id & 0x7F) and sets the battle-won flag 0x380 + (id & 0x7F), so `campaign.json`
  shares flags 0x380–0x3FF across banks. Both engines special-case some of their own battle ids
  (S3 X012/X013/X019: 90, 98–103, 108, >109; S2 X012/X013: 68, 69, 71…): S2's special cases are not
  in the S3 engine yet.
- **S3 battle scenes have four more header stubs** than S1/S2's 36: 0x1EC, 0x1F8, 0x204 and 0x210,
  which S3's engine calls at those fixed scene addresses (X012 0x06074910, 0x06075D00, 0x060758CC;
  X007 0x06054AD4, 0x06054C68). In an S2 battle scene those addresses are code: X012 0x06075818
  called into the middle of X1BTL201's intro handler, which ran the cutscene and then unbalanced the
  stack (return to 0). Most S3 battles' stubs are defaults (−1; *(s16 *)r4 = −1 and 0; −1; the unit
  id unchanged). SF3X build 23 hooks the five call sites (`cart/banks.c` bstub_*): in a ported
  scenario's bank they return those defaults. Hook budget: the event slots went from 16 to 8 (1 in
  use) to keep the WRAM region within its 2,728 bytes.
- **Force lists.** 40 S2 scenes (HQs, churches, battles) list the force into 120-byte stack buffers
  with X002 0x0602A0F0, which lists up to 126 with SF3X's extension characters. The port redirects
  those calls to thunk entry 6 (0x02431230), the capped list (`enum_short`).
- Found with `emu/smoke_scenes.py` (crash = PC in 1ST's error loops; the exception frame gives the
  faulting PC) and an SH-2 trace resumed from a save state taken frames before the fault (loads
  served from the image, frame/CD/VDP waits stubbed).

- **Monster stats and names** (first part of `MONSTER_BANKS.md`): S2's X019 is pure data with the
  same 0x4C records (191, table at +0x0C). The port writes them to bank data file `_2B0000.BIN`,
  SF3X loads it to the cart at boot (0x02700000 + 0x10000 × bank), and a hook on X007's X019 load
  (literal 0x0605A39C) points the stats table at it in bank 2. S3's X019 code stays. The ported
  banks carry S2's monster names (S2 0x5FB + id → S3 0x648 + id). Same-id monsters are much weaker in
  S2 (monster 0x94: 16 HP vs 56; 0x6C: 120 vs 390), so this restores S2's balance.

**Checked:**
- S2 battle 202 plays its intro (Imperial knights and General Spiriel, S2 dialogue, "Basanda: I
  thought she'd never leave.") and, about 10,000 frames in, places its units: every enemy has S2's
  stats (record max HP = S2 X019, not S3). After the intro's last choice ("Which should we deal with
  first?") the screen stays black (display on, CPU in the frame wait), with or without the monster
  graphics tables: whether the battle is playable is not confirmed yet. Findings so far: the battle
  loop (X012 0x06076968: frame wait, then the scene's stub 0x174 each frame) runs; S2's stub 0x174
  returns 0 at once; VDP2 display on, no colour offset (CLOFEN 0x73, offsets 0), BGON 0x111E; inputs
  (Start, A, B, directions) change nothing on screen. VDP1's command list ends after its four setup
  commands (an S3 battle has polygons there). **Cause: no allied unit was deployed** (X002 0x0602A0F0
  mode 1 lists only map-object slots 70 and 71): S2's battle tables place S2's characters (Medion's
  force), and the test enters S2 battles from an S3 save whose force is Julian's. Not a port bug; the
  smoke test needs an S2 force (S2 characters joined) to show S2 battles, and the campaign will
  have to decide which force fights S2's battles when coming from S3.
  `emu/smoke_scenes.py --join 20,21,...` benches the active members and joins S2's characters (X002
  0x0602A12C / 0x0602A114 run in sh2emu, their writes replayed into the state). With that, S2's
  characters 20–29 deploy and the intro shows Medion's group, **but after the intro the screen is
  still black** with an empty VDP1 list: X012's battle renderer draws nothing, while X022 drew the
  intro on the same map. S3 battles entered the same way render, so the difference is in S2's battle
  data. Checked and ruled out: the battle MPD chunk layout. Both discs use both layouts (chunk 1 =
  0, chunk 2 = 0xCF00 surface block, chunk 20 = models: S3 35 maps, S2 30; models in chunk 1 with
  the 0xCF00 block in chunk 20: S3 3, S2 7, e.g. BTL42 of battle 202, flags 0x8F). Next step: diff
  X012/X014's render-setup reads (camera, unit models, X8PC files for characters 20–29) between an
  S3 battle and this one; try an S2 battle whose map has S3's majority layout.
  Further findings (with S2's force joined): battle 202's intro plays correctly (Medion's group, S2
  sprites, dialogue) up to "He is worthy of capture... masked monks to the north. Which should we deal
  with first?" (a choice that in S2 decides the next battle), then black, while the enemy AI keeps
  running (X012 0x06076968 is the per-unit AI routine, one frame wait per decision). Battle 201 shows
  only a dark sky from the start (no map, no units); 204/205 (S3-majority map layout) are black at
  the end too. S3's Battle 2 entered the same way plays through. Ruled out: stub meanings (the 36
  shared stubs match per index), the 6 "assumed X012" references of battle 202 (patched to their X022
  readings: no change), the slave CPU (idle in both), a VDP2 fade. Differences: flags 0x107 (set in
  S3's battle) and 0x114; GFS stream pointer 0x060225C0.
  **Cause (build 24): the scenario number.** Game state +0x101/+0x102 hold the scenario the engine
  runs as (S3 3, S2 2; +0x100 is the force leader: S3 7 = Julian, S2 0x14 = Medion), read by most
  modules (X002, X007, X012, X014, X026, X044 …): S3's engine keeps S1/S2 paths keyed on it. A battle
  scene's header slot 3 (+0x24) points at per-force placement tables, index 1 = Synbios's force,
  2 = Medion's, 3 = Julian's, 4 = another: S2 battles fill table 2 (11 also table 4), S3's table 3 (8
  also 4; 12 multi-force battles 1+2+3), the PD's table 1 (its pre-battle scene X1BTLPRE sets leader 0,
  scenario 1). X012's unit turn (0x06076968) takes table [+0x101]: with 3 in an S2 battle it found
  none and ended every turn in one frame without drawing (the slave CPU's draw queue at 0x060FFC44
  held only the frame job; X007's turn loop ran 100+ rounds). Found by comparing with the S2 disc
  (battle 201 on the original: map and units from the first frame) and profiling the battle loop in
  sh2emu. Fix: each bank has its own leader/scenario bytes (`cart/banks.c` bank_state: saved on a
  bank change, the bank's defaults from `campaign.json` "banks" on its first entry: S2 Medion/2, PD
  Synbios/1). S3's X007 also loses a battle when unit 31 (Gracia) falls (S2's X007 does not):
  hook `x007_unit_req` (literal 0x0605A46C) checks the leader instead in banks 1/2. With that,
  battle 201 plays: dock map, Medion's force and the enemies (S2 stats) take turns.
- **Big sprite sheets (build 25).** In battle 202 the Grewart Leader and his six soldiers were drawn
  as horizontal stripes. The battle's sprite sheet (CHR, 0x00210000) is 431,056 bytes; the party's
  sprite sets are allocated downward from 0x00290000 (10 S2 characters reached 0x00266E90) and
  overwrote the sheet's last 75 KB. S3's largest battle sheet ends at 0x0025BE44, so S3 never
  meets this; five S2 sheets do (202, 203, 213, 52B, 63; S1: 102, 106, 198). SF3X hooks X005's
  sheet-register export (0x0603C96C, all callers): such a sheet is registered in place as usual,
  then its frames from offset 0x4A000 on are copied to the cart (0x02600000) and its frame tables
  (always in the first 8 KB) point there. A first version registered a whole cart copy: battle
  202's intro then drew its actors with Medion's sprite, so the sheet stays where S3 keeps it.
  Battle 202 now plays with its intro (Spiriel's knights) and battle phase drawn correctly.
  **Still wrong:** the Masked Priest (monster 0x5C, sprite 0x124, 48×40) is drawn as stripes; its
  frames are intact, so this is a sprite-format difference of that one S2 set (to study).
- **S2's own battle rules (build 26).** A scan of S2's and S3's engines for reads of the battle id
  (game state +0x18) and the multi-front mode (+0x103, copied from the scene table's column 6 by
  the scene loader) found nine behaviours S2 keys on its own ids that S3 lacks. Ports:
  - battles 71–76 share X1BTL230 with 70; S2's X012 swaps two monsters per id (23 and 19, from
    two byte tables in S2's X012). `port_scenes.py` gives each row its own copy with the swaps
    applied (`_2V<row>.BIN`, the values read from the player's S2 X012);
  - battle 68 (front mode 2): the second front is deployed from Medion's benched members, units
    brought in at a spawn point on Medion's front appear at (37, 24) and later at y = 4 × round − 16,
    reinforcements return every round, and the battle-start sprite list includes benched members;
    battle 77 shares the reinforcement rule. `cart/rules.c` with hooks on X012's deploy filter,
    spawn target and per-round unit record calls, and on the existing sprite preload hook;
  - battle 69 (front mode 7, S2's final battle with S1's characters as stand-ins: unit lists,
    character mapping, Soul Steal removed for them, a battle-start snapshot) is left for the
    force-context work: the plan is to make S1's characters real force-1 members and use S3's
    multi-force mode, which makes most of it unnecessary.
  Full table with addresses: `S2_BATTLE_RULES.md`.
- Smoke test of all 53 S2 battles (3,000 frames each, confirm tapped): **2 faults**, battle 207
  (scene code walking a map model table via the MPD-flag path to 0x060A000C) and battle 228 (jump to
  0x00620063); 31 were still on a dark loading/intro screen at frame 3,000, which says nothing
  either way (battle 202 needs ~10,000).

Still missing for S2 battles: monster sprites and models for the 32 ids whose look differs from S3's
(the side tables in `MONSTER_BANKS.md`), S2's battle music tables (X007, `MUSIC_AUDIT.md` §2),
S2's battle-id special cases (68, 69, 71…), and the two faults above.

## 10. The Premium Disc as bank 3

The PD runs a close relative of S3's engine (most modules differ by a few bytes; X044, X026, X046 more).
`extract.py WORK PD`, `xlate.py WORK --src PD`, `retarget.py WORK --src PD` and `port_scenes.py WORK
--src PD` (now parameterised per source disc: scene table, message global, system window, monster
names and stats, file prefix `_P`, bank 3, loader thunk set 2) port all 30 PD rows: 10 bonus battles
(P01–P10), the pre-battle scene, the PD map, menus and extras. All literals map except a handful in
the menu extras. PD monster names sit at 0x539 + id, its X019 has S3's layout with 30 records
changed (PD bosses): bank 3 gets its own stats and names like bank 2. `build_sf3x.py` takes several
`--port` files; `tools/build_unified.py` builds S3 + S2 + PD (764 added files, 1,950 directory
entries, 284,468 sectors of 360,000).

**Smoke test** (portal 0x1C3 → PD map): 23 of 30 run. Faults: PD battles P02/P03, P04/P06, P10 (scene
code walking a map model table at 0x060A000C: at the fault that page holds a model chunk in a layout
the scene doesn't expect; S2 battle 207 faults the same way), scene 2 (dream) and 19 (viewer). PD's
battle model overlays differ from S3's (X044 48 KB vs 28 KB, X014, X045), so PD battles probably
need PD-specific engine behaviour; not yet studied. PD battle ids are 0x79–0x7F and 0x23–0x25; S1
also uses 0x79–0x7B, so the port moves the PD's battles 1–3 to 0x26–0x28 (`BANKS.md`, battle ids). Battle-stub defaults (§9) apply only to banks 1 and 2: PD battle scenes have S3's 40 stubs.

## 11. Recommended next step

1. **Flag and location-id census** of both discs (the r4 lists of X002 slots 12/13/14, warp
   tables), to design the merged flag space. Ported towns cannot keep their state without it.
2. **Fix `disasm.exports()`** (slots beyond 0x400 and pointer entries), then re-run engine_diff and
   update S1_S2_GAPS A4. The X022 "shims" are not needed for S2.
3. **Battles:** retarget X1BTL201 first (no X022 loads), then make the 168 "assumed X012" references
   certain by tracing the header events in the emulator. Monster banks stay a prerequisite for real
   battle ports.

## 12. Character ids (build 28, 12 Oct 2026)

The unified game keeps S3's character ids. S2 numbers two characters differently, and its name bank
shows why: S2 has **two Julians**, id 7 (S3's, unused in S2) and id 0x1F (the one S2's scenes use),
and puts Gracia at 0x28 (names: X5JINMEI 0x13A + id on both discs). S3 has Julian at 7 and Gracia at
0x1F. Without a remap, a ported S2 scene that names Julian gets Gracia's record, portrait and name.

`tools/port/charmap.py` rewrites S2's ids during the port (`port_scenes.py`, map
`{0x1F: 7, 0x28: 0x1F}` in `SOURCES['S2']`, applied simultaneously so nothing is changed twice):

| Where | What is rewritten |
|---|---|
| Call arguments | `mov #id,rN` that sets r4 (r5 for the second actor of X022 42/43, r6 for X022 24/25's face) for a call to an X022 export taking an actor or face id (16, 18-25, 26/27, 28-45, 47, 49, 83, 84, 93, 95, 96, 98-101), or an X002 export taking a character id (11, 23-25, 27, 64, 67, and the 22 exports that pass r4 to the record getter 0x0602A3F8: 34-37, 42, 43, 45-48, 53, 55-63, 78, 81); X002 21/22 take 4 × id (0x7C → 0x1C) |
| Actor lists | 24-byte placement records passed to X022 8/9 and the field header's list (slot 3) |
| Sprite lists | {s16 character, s16 variant} pairs passed to X022 4 (load_char_sprites): the set loaded must be the placed character's (24 Nov 2026, O60: X1HNEND, X1HNSN01 and X1BTL213 loaded 31, S3's Gracia, for the Julian they place as 7) |
| Talk tables | keys < 0x10000 (actor ids) |
| Battle tables | 0x5B guest and -3 override slots (character id at slot +12) |

Two things the scanner has to get right, both found while checking its output:
- **Calls through saved registers.** Scenes often load a function address into r8-r14 once and call
  it many times (`jsr @r8; mov #31,r4`). A forward pass tracks those registers per function (a push
  starts a new function; literal-pool words are skipped, since a message id such as 0x08CC decodes as
  a write to r8). Without it, a third of the sites were missed.
- **Battle files call two libraries at 0x06070000:** X022 inside cutscene brackets, X012 (AI,
  pathfinding, coordinates) outside. Every remapped battle site was checked to be cutscene code.

Faces follow the same ids: a character's portrait is face id + 60 × promotion tier on both engines
(`ENGINE_NOTES.md`), so S2's explicit face 40 (Gracia) is S3's face 31 — S2 `KAO040.DAT` is
byte-identical to S3 `KAO031.DAT`.

Result: 210 sites in 10 ported scene files (X1BTL213 65 + its guest slot, X1HNSN01 55 + 1 actor,
X1ELBEJI 25, X1BTL53 20 + 1, X1HNEND 16 + 1, X1ELINB 14, X1UMI 5, X1S_DECK 4, X1FNKA00 1, X1ATBTL2
1 actor), plus 6 in X1DREAM, which the port skips (its bank has its own layout). Port report lines: `<file>: character ids: …`.
24 Nov 2026: X1HNEND, X1HNSN01 and X1BTL213 (its intro's X022 4 at 0x0605E304) one sprite-list entry each
(`sprites 1`). `tools/data/sprite_check.py`, run by
`port_for_banks.py` after the port, checks that every actor a ported field scene places finds its sprite on S3's engine
as it does on the source's.

**Checked in Beetle** (build 28): S2 scene 133 (X1ELBEJI) shows Julian's portrait for his lines
(face 0x43 = 7 + 60, promoted, not Gracia's 0x5B); S2 battle 53 (X1BTL213) places record 7
(name "Julian") as a hidden reserve of table 2 (unit +0x98 = 0x82) until the script brings him in,
and leaves record 31 (Gracia) alone.

**Names in dialogue.** The message code 0x11 P prints the name of character P - 1 from its record
(`tools/text/x5lib.py`), and the unified records are S3's. S2's dialogue names characters this way
4,801 times on the disc (Medion alone 3,686). S2 and S3 agree on the names of ids 0-59
except Julian and Gracia and 13 S2 story names that S3 gives to party members (0x2B Imperial, 0x2C
Republic, 0x2D Empire, 0x2E Domaric, 0x2F Garvin, 0x30 Arrawnt, 0x33 Dessheren, 0x34 Bulzome,
0x36 Saraband, 0x37 Barrand, 0x38 Headland, 0x39 Destonia, 0x3A Staff of Besem). The port
(`charmap.name_codes`) keeps names that agree, moves Julian's and Gracia's codes to their unified ids,
and writes the 13 story names out as text (from the player's S2 disc): 191 codes in 24 banks. No S2
battle places those 13 ids as units, and no scene calls name them. Checked in Beetle: S2 scene 133's
"So, what you're saying, Julian, is the Empire and Saraband…" (it read "Gracia" before).

S1's colliding story NPCs (Benetram 0x18, Wilmer 0x20, Palsis 0x30, PC58 0x39, Algernon 0x1E): settled,
see PORT_S1.md §1 (names written out; 0x18 and 0x39 are actor handles only in S1's own scenes).

## 13. Portraits (SF3X build 29, 12 Oct 2026)

A portrait is a face number (`ENGINE_NOTES.md`, characters and portraits). S2 and S3 number them
differently above the characters: S2's NPC faces start at 120, where S3 keeps its characters' second
promotion tier, and S3's own NPC faces start at 180. S2's X002 also has its own NPC table (sprite →
face). Ported S2 scenes ran on S3's tables, so an S2 NPC showed a promoted character's portrait or
none at all. S2's scenes pass face numbers as constants, through helper functions and from data, so
rewriting them in the scene code cannot catch them all.

Instead, bank 2 keeps S2's numbers (bank data version 4, written by `port_scenes.py`):

| Part | Content |
|---|---|
| Face table (300 × 12 bytes) | 0-119: S3's character faces (tiers 0 and 1, unified ids); S2's NPC faces at S2's numbers, each pointing at the identical S3 file or at the S2 file added to the disc (16 files); S3's second-tier faces at numbers S2 doesn't use (256-299, then 226-241) |
| NPC face table | S2's X002 table (95 entries), as it is |
| Leader faces | S3's leader faces (actor 60: 0xF6, 0xF0, 0xB4, 0xD9) → the bank's numbers (186, 180, 120, 157: the same files) |

SF3X (`cart/faces.c`, hooks on X002 slots 67 and 68):
- X022's face table in memory is the bank's while X022 is loaded in that bank (installed in
  `scene_load`, which runs right after a field scene loads X022, and after slot 68, which loads X022
  in battle). S3's table is saved on the cart and put back in other banks when X022 hasn't been
  reloaded since.
- X002 slot 67 (actor → face) reads the bank's NPC table (its literal 0x0602B9F8 is set on every
  call) and returns the bank's numbers for second-tier characters and the leader.

Character faces in scene code still go through the character id remap (§12; S2 face 40 → 31, and
100 → 91 for the promoted tier).

**Checked** (build 29): S2 scene 136 (X1HNSN00, the ship) shows the captain's portrait for face 149
(S2 `KAO069.DAT`, the same file as S3 `KAO088.DAT`; S3's table would give character 29's second-tier
portrait); the bank's table is in X022 in bank 2 (face 120 → file 297) and S3's again after a portal
back to S3 (face 120 → 237); slot 67 uses S2's NPC table in bank 2. `test_states.py` check 19.
