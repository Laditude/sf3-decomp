# Definitive Standalone: Premium Disc, without the Scenario 3 disc

**Where we are (20 Nov 2026):** the user's answers on the PD engine differences are built (section 9.5: the PD's music
pause and import, S3's turn music, menu images and Thanatos; seven "S3" answers needed no change); class 0x6B's name and
the PD's 30 scene names are placed in the text (9.6); X044's X014 calls checked (pinned). Open: the viewer's background
(9.6), phase 3, the PD's combat scenes (handover 9.7).

**Where we are (17 Nov 2026):** the user's answers to section 8 are in 8a. Phase 2 started (section 9): the PD's own
X026, X044 and X032 are C (faithful to the PD, tested against it) and on the image; the Special Battle reads only the
saves the PD Standalone takes (9.3: the backup data and Special Battle games kept out of the import; original saves
can't be told apart yet: question 10.1); a synthetic S3 save's party reaches the member selection and Special Battle 1
on the image (9.4); the builder offers the text choice (9.1). Next: phase 2's other PD engine parts (X033's new game,
X002/X013/X014's changes, the answers to the differences list), phase 3 (effects).

**16 Nov 2026:** phase 0 (investigation) done, no blocker (section 5). Phase 1: 1a and 1b done
(`tools/decomp/pd_base.py` makes the S3-layout originals from the PD disc; our packed 1ST built from them equals the
S3-based build but the PD's own 4 bytes; 18 of the 31 relinked modules are byte-identical, the rest differ only in the
PD's own data); 1c done (the PD's own shared text, one merged kanji table per bank); 1d done (`port_scenes.py
--standalone`: no S3 read; `banks_build.py --scenario PD`); 1e done (the image from the PD disc alone, the provenance
list: the PD disc 711 records, our builds 419, generated 56); **1f passed: the image boots to the PD's Mode Select**
(scene 27 at frame 1,050). Phase 1's choices are provisional (section 6). **Next:** the user's answers to section 8;
phase 2, the PD's own engine parts (section 5.6); the three S3-derived build inputs left (section 6, "Still open").

Planning and investigation, 15 Nov 2026. The template is `definitive-pd` ("Definitive Standalone: Premium Disc",
`tools/builder/catalog/templates/definitive-single/definitive-pd.json`, status `planned`; it still lists the S3 disc).
The inventory this plan starts from: `Work/analysis/standalone_s3_dependencies_2026-11-15.md` (section 5, the PD column).

**The user's decisions (15 Nov 2026):**
- "Anything we've decompiled and can compile from source counts as our own code." That includes the C decompiled from
  Sega's library code on the discs: 1ST's libraries (SGL, GFS, CDC, ZSYS, the sound library), X009/X049, X039 and the
  68000 driver (`decomp/drv68k`). It may ship.
- Nothing from Sega's SDKs ships, and no disc assets (art, models, text, sound data). Assets come from the player's own
  disc at build time.
- "Start with PD standalone then move onto S2."
- The single-scenario builds are called **Definitive Standalone**; this one is "Definitive Standalone: Premium Disc".

**Earlier decisions that apply (14 Nov 2026, the template's `x-decided`):** a single-scenario edition boots to that
scenario's own title, not S3's; returning to the title goes to its own title; it uses S3's save layout and save version
word and the unified character table (60 characters in slots 0-59); new games use the scenario's own values.

**Marking.** What was not read in the code or measured is marked *(unproven)*.

---

## 1. Goal and constraints

**Goal.** An image of the Premium Disc's content on the decompiled engine, made from the player's PD disc and our
compiled C, with nothing from the Scenario 3 disc. The PD's content is its Mode Select (section 5.5): the polygon
character viewer, the setting illustrations, the Special Battles (ten battles), the Scenario III backup data, the movie
select and the sound test. Fixes and quality of life are on by default and can be changed (a Definitive edition). It
runs on a Saturn without the 4 MB cartridge, like every Standalone (STRUCTURE §9, 11 Nov 2026).

**Constraints.**
- **No S3 file and no S3 byte** in any file of the image, and no S3 file read while it is built. Every file comes from
  the PD disc, from our builds, or from data our tools generate from the PD disc.
- **What ships** (the project's repo and the builder): our C and tools, and data of our own. Recipes and maps hold
  offsets, shifts and ids, never disc bytes (section 2).
- **The engine is ours and S3's layout.** The C is S3's engine. The PD's binaries are linked against the PD's own
  layout (1ST shifted by -44 and -48 bytes after 0x0601293C, the modules' changes), so none of the PD's *code* can run
  on our engine as it is. What the PD's content needs from the PD's engine becomes C (phase 2).
- **Switches off, every other build byte-identical.** The PD Standalone's tools are separate steps or environment
  settings; the S1/S2/S3 builds don't change (`BUILD_ORIGINALS` unset: the tools read S3's files as before).
- **Design choices are the user's** (section 8). Where a phase needs a choice to test anything, it takes a provisional
  one, marked as such, as SCENARIO_BANKS §13.3 does.

## 2. What the image is built from

| Source | What | Ships? |
|---|---|---|
| **The player's PD disc** (PDJP 6106979 V1.000) | every asset (models, stages, sprites, portraits, maps, movies, sound, voices, text), the system area, and the bytes our C doesn't cover yet: the data of 1ST and the modules, 1ST's library code the C keeps original (gouraud library, SGL's assembly, compiler helpers, 14 kept functions), EFFECT.BIN's data and runtime | no: read at build time |
| **Our builds** | 1ST (packed hybrid), the 34 engine modules (relinked), the scenario layer and the PD bank file, the PD's scene files, the per-bank module builds, the effect blocks and the sound driver when a switch needs them, the PD's engine parts (phase 2) | the C and the tools |
| **Data our tools generate from the PD disc** | the S3-layout originals (`pd_base.py make`), the text banks in S3's numbering (phase 1c), the bank file's tables (the port's data) | no: generated at build time |
| **Project data** (`data/pd_standalone/`) | `bases.json`: the recipes (offsets, shifts, which words are addresses or file ids); `s3_files.json`: S3's root directory as names in id order (the ids the engine's C names); the shared-text id map (phase 1c) | yes: no disc bytes |

**Nothing from S3.** The recipes and the name table were derived once from both discs on the developer's machine
(`pd_base.py derive`); what they hold is layout (where S3's engine expects each byte, which words are addresses), the
same knowledge our C already encodes in its addresses and file ids. *(The name table is the one item that is S3's own
in a sense: 1,184 file names in S3's order. It holds no asset. Question 8.1.)*

## 3. The image, file by file

The engine's C names files by S3's ids (a file's id is its place in the root directory). So the image's root directory
keeps S3's id order for every name the engine loads, filled from the PD disc; the PD's own files fill the places of
S3-only names, as Definitive S1 gives S3's scene files' places to S1's files (SCENARIO_BANKS §13.2).

| File(s) | Comes from | How |
|---|---|---|
| System area (IP.BIN, 32 KB) | PD disc | kept as it is (the PD's product number and region symbols) |
| Root directory | our build | S3's id order (`s3_files.json`), each name the PD's file of that name; S3-only places take the port's files (77) or a placeholder (354): phase 1e, done |
| 1ST.BIN | our build | `build_modules.py --pack --pack-keep 1ST` over the S3-layout 1ST made from the PD's 1ST (`pd_base.py make`, `BUILD_ORIGINALS`) |
| X001-X049, the 34 engine modules | our build | `relink_modules.py` over the S3-layout originals made from the PD's modules; X026 and X044 are S3's screens (Reserves, the equip model) whose data the PD lacks: the PD's own X026/X044 come in phase 2 |
| `_BANKL.BIN` (the layer), `_BANK3.BIN` (the PD bank) | our build | `banks.c` with the option and `BANK_BOOT` 3, the bank file from the PD port's data (phase 1d, done: ids 1186, 1187) |
| The PD bank's module builds (X019, X007, X014, X017, X022, X023, X033 ...) | our build | none needed in phase 1: the relinked modules are made from the PD's own files, so they hold the PD's tables; X002's two start scenes are the PD's (phase 1f). What the battles need: phase 2/4 |
| The PD's 24 scene files (X1BTLP01-10, X1BTLPRE, X1OPPREM, X1PD_MAP, ...) | our build | `decomp/pd/scenes` (packed or relinked) over the port's retargeted PD files |
| The PD's 9 text banks (X5) | generated | the PD's dialogue + the PD's own shared text in S3's numbering, one merged kanji table (`port_scenes.py --standalone`, phase 1c) |
| EFFECT.BIN | our build | phase 3: the effect C over the S3-layout blocks made from the PD's EFFECT.BIN, plus the PD's three own blocks. Until then the PD's file is on the image but no combat scene may run (its blocks call the PD's layout) |
| SOUND.ENV | PD disc / our build | byte-identical to S3's; with a `FIX_SND_*` switch the driver from `decomp/drv68k` with the PD's file's tables |
| SOUND.DAT, the TON and SEQ files, VOICE.DAT, VOICEEG.DAT | PD disc | byte-identical to S3's |
| Party and monster combat models (X8PC*), combat stages (X2ST*), ENEMY*.CHP, FACE*, KAO*, BTLENKEI.DAT, ITEM_CG.DAT, MGCIRCLE.BIN, X9EFFDAT.BIN, X4*.BIN, NOWLOAD.SPR, DEBUG.FNT | PD disc | the PD's versions (542 PD files are byte-identical to S3's; 211 have the same name and other bytes; section 5.4) |
| Movies (SEGALOGO, F31OP-F33OP, TITLE, TAKAHAS*, SF3F_A/B, CFA-CFC, VALK) | PD disc | the PD's; X1MOVSEL's ids through the bank's file map (phase 5) |
| S3-only names (431: S3's 161 scene files, 68 text banks, maps, field sprites, F33ED.CPK) | none | not on the image |

## 4. Phases

| Phase | Work | Gate |
|---|---|---|
| **0** Investigation | 1ST against the PD's libraries; the tables and text a PD image needs; the PD's boot flow and ending | findings recorded, blockers named: **done, none (section 5)** |
| **1** An image with no S3 file | 1a `pd_base.py` (recipes, `make`, `verify`); 1b our builds over the PD bases (`BUILD_ORIGINALS`); 1c the text banks with the PD's own shared text; 1d `SCENARIOS['PD']` (the layer booting into bank 3, the bank file, the per-bank builds, the PD scene builds); 1e the image (S3's id order from the PD disc, placeholders, provenance list); 1f the boot check | a file-provenance list shows every file from the PD disc or our builds; `tools/builder/boot_check.py` (or a variant that waits for scene 27) reaches the PD's Mode Select |
| **2** The PD's engine parts in C | the PD's X032 (its saves and the Special Battle's save checks, exports 28-29), X033 (its new game), X026 (Battle Mode's member selection), X044 (the polygon character viewer), and the PD-only and changed functions of X002, X013, X014 that its battles need (section 5.6): decompiled from the PD disc, tested against it (funcdiff, lockstep), built as the PD bank's module builds | each Mode Select entry opens and returns |
| **3** Effects and sound | EFFECT.BIN from the PD's (the effect C over S3-layout blocks made from the PD's, the PD's blocks 69-71 in C); SOUND.ENV from the C driver | a combat scene with a spell plays |
| **4** One PD battle | the Special Battle hub (X1BTLPRE), battle P01 to its end and back | P01 won (forced win as in the S1/S2 tests) and the hub reached again |
| **5** The rest of the content | the ten battles, the viewer, the illustrations, the movie select, the sound test, the backup data; the PD's ending as the user decides (question 8.3) | every Mode Select entry, battle P10, the end |
| **6** The builder | `definitive-pd` without the S3 disc (`discs`: PD only), its switches, RAM without the cartridge, a real-hardware smoke test at the milestone | the builder makes the image from the PD disc alone |

## 5. Phase 0 findings (15 Nov 2026)

### 5.1 1ST: our C links against the PD's own library bytes

**Result: yes, with no change to the C.** The PD's 1ST is S3's in a shifted layout. `pd_base.py derive` aligns the two
files byte by byte (unique 12-byte windows, 8 in a row, then a local match between anchored runs):

| S3 range | PD shift | What |
|---|---|---|
| 0x06004000-0x06012DB6 | 0 | the header, SGL, game code up to the changed function |
| 0x06012DB6-0x06012DE2 | (44 bytes S3 has more) | inside 0x0601293C (S3 1,424 bytes, the PD's 44 bytes shorter: the music interrupt, pd_changes #17); our C replaces the whole function |
| 0x06012DE2-0x060217E6 | -44 | game code, gouraud library, SGL's assembly, the sound library, CDC, GFS, the compiler's helpers, ZSYS, data |
| 0x060217E6-0x060217EA | (4 bytes S3 has more) | the sound id map (`1st.c` SND_IDMAP, 0x06021680): S3's group 0x18 has a fourth pair (0x38, song 3) the PD's lacks |
| 0x060217EA-0x06022570 | -48 | data |
| the work area after the file (0x06022570 on) | -48 | the PD's variables sit 48 bytes lower (GFS's work area, the sound library's variables, the load slots) |

What the recipe does on top of the moves: **1,804 address words** re-pointed (the PD's literal pools and tables name
the PD's addresses; each becomes S3's), **52 file ids** renumbered (the boot's load list at 0x060102D0, the sound
tables at 0x06021560 and 0x06021650: the PD's id -> the name -> S3's id), the 4-byte gap filled with 0xFF (the PD's
group then ends there as its own -1 does).

**The proof:** the packed 1ST (`build_modules.py --pack --pack-keep 1ST`, the repository's C) built over the PD-made
1ST is **byte-identical** to the same build over S3's 1ST except **4 bytes**: 0x060217E6-0x060217E9, the PD's own sound
id map (FFFF FFFF where S3 has 0038 0003). Every kept-original function (the 14, among them the loader 0x06012238),
the gouraud library, SGL's assembly, the compiler's helpers, the exception stubs and the data come out the same from
the PD's bytes. Same report: 723 functions replaced, 261 moved, 14 kept original.

**Library differences byte by byte:** none in code. The PD's 1ST differs from S3's in one game function (0x0601293C,
replaced by our C), two code bytes in game functions our C replaces (0x06013E63, 0x060146E4; one is probably
pd_changes #11, the VDP2 plane clear 28 -> 32 rows *(unproven)*; the build shows both overwritten by the C), the file
ids, the address words, and the sound id map's one pair.
The -44 shift is constant from 0x06012DE2 to 0x060217E6; the inventory's "82.5% / 76% of windows" were the address
words, which the recipe re-points.

**Every address our C names in 1ST's range** (the modules', effect blocks', scenes' and headers' C; 1ST's own C left
out): **471**, listed in `docs/pd_standalone_1st_addrs.csv` (`pd_base.py addrs`: address, part of 1ST, the PD's shift
there, whether the PD-made 1ST holds S3's bytes there, the files that name it). By part: SGL 131, game code 126,
CDC/GFS/helpers/ZSYS 43, SGL's assembly 38, data 31, the sound library 12, the header 11, the gouraud library 7, and
72 in the work area (not in the file: our C names S3's places, and the PD-made 1ST's code was re-pointed to them).
**All 399 in the file hold S3's bytes in the PD-made 1ST** (8 bytes compared at each). (The inventory counted 294: the
modules' and effect blocks' C only.)

### 5.2 The modules' data: what a PD image needs, and whether the PD disc has it

Every one of the 34 modules exists on the PD under the same name. `pd_base.py` makes each in S3's layout; the relinked
build (`relink_modules.py`, the repository's C, the packed reference `Work/banks/new/modules`) over those files, against
the same build over S3's files:

| Relinked over the PD-made file, against over S3's | Modules |
|---|---|
| **byte-identical** (18) | X001, X003, X006, X009, X011, X012, X015, X016, X018, X021, X023, X024, X027, X032, X035, X039, X045, X048 |
| **the same code, other data** (13) | X002 (1,697 bytes: from 0x0602F154 on, its scene table and per-front maps), X005 (29: a table at 0x06041824), X007 (390), X008 (4), X013 (822), X014 (444: one island word, the rest its tables after 0x06099E98), X017 (4), X019 (386), X022 (1,422), X025 (18), X033 (7), X046 (1,621); X026 (284 bytes of its islands: S3's debug strings) |
| not relinked here, over either file (4) | 1ST (packed instead, 5.1), X031, X044, X049: a pinned function's C larger than its slot (the banks pipeline relinks them) |

In no module does the new code differ: every difference is in data (the export table, the islands, the tables after
the code). What differs is the PD's own data, never a missing S3 table the engine needs:
- **The PD's own values** (data the PD changed, which a PD image should have): X005 (a 29-byte table at 0x06041824),
  X008, X017, X025 (the menu redraw flag 0xC000 / 7 in two window records each: pd_changes #10), X033 (the PD's new
  game rows: starting levels 10, pd_changes #18), X019 (the PD's monster records: its bosses), X022 (the PD's face
  table: its portraits), X007, X013, X014 (the PD's battle tables: music, sprite sets, scenery, its battle ids 401-410).
  The PD bank's module builds replace X007/X014/X017/X019/X022/X023/X033's bank tables with the port's data anyway
  (SCENARIO_BANKS §3.2).
- **S3 data the PD lacks** (filled with 0 by the recipe): X002's scene table (S3's 169 rows from 0x0602F7D0; the PD's
  30 rows land at its start, the rest is filled: the PD bank's rows come from the bank file, so X002's own table is
  bank 0's, unused when the layer boots into bank 3; 3,405 bytes), X046 (the combat-scene test, a debug module: 2,557
  bytes), and the two S3 screens the PD replaced: **X026** (S3's Reserves screen: 14,952 bytes of S3's file have no
  PD counterpart; the relinked X026 differs in 284 bytes of its islands, debug strings) and **X044** (S3's equip model
  viewer: 19,794 bytes). S3's X026 is loaded by S3's HQ scenes, which the PD Standalone has none of; S3's X044: below.
  The PD's own X026/X044 are phase 2.
- **The relink tool on the PD-made files.** Two things the derivation had to learn, both in `pd_base.py`: a module's
  export table is mapped entry by entry (entry k is export k on both discs; byte windows inside it matched the wrong
  entry: X002, X032), and a relinked module's code region (which the C replaces) is written as rts/nop pairs, not the
  PD's code (a changed PD function sitting where S3's other code was showed relink's analysis branches into C that
  aren't there: X032 "original code that stays branches into C"). The 4 modules that don't relink here (1ST, X031,
  X044, X049: a pinned function's C larger than its slot) fail the same way over S3's files; the banks pipeline's
  relink step handles them (its pins and `pin_grows`). Also: the relink *scan* (`relink_modules.py scan`, its pins)
  reads S3's scene files and S3's X5 banks for words naming module code; for the PD it must read the PD's scene builds
  and banks instead (phase 1d).
- **S3's equip model (X044) in our X011/X021.** S3's item and equip menus load X044 for the equip screen's 3D model;
  the PD's menus don't (its X044 is the viewer). Our C is S3's, so in the PD Standalone the equip screen would load
  S3's X044 with 19,794 bytes of its data missing. Either the PD's behaviour (no model there) or X044's data made from
  the PD's X014 (S3's X044 is generated from X014's functions; whether its data copies X014's tables is unproven):
  question 8.5.

**File ids and message ids inside module data:** the recipe renumbers a file id where the PD names a file S3 also has
(the PD's id -> its name -> S3's id), and re-points message ids by the PD's text shift (271-277). A PD-only file named
in module data is not seen by the derivation (S3 has no such name); those tables are the bank's (the port maps them).
*(unproven: no module outside the bank tables names a PD-only file.)*

### 5.3 The shared text (T2): generable from the PD's own banks

Today `x5port` builds every ported text bank from S3's shared messages (ids 0-0x965 field, 0-0x984 battle, about 27 KB)
and the bank's dialogue. The PD's banks carry their own shared part at other ids (dialogue from 0x857: 271 lower).
Aligned in order (`difflib` over the strings of S3JP's X5SAMPLE/X5BTL99 and PDJP's X5SAMPLE/X5BTL399, the original
Japanese discs):

| | S3 ids | the same string on the PD | the PD's own string at that place | S3 only | PD only |
|---|---|---|---|---|---|
| field (0-0x965) | 2,406 | 1,669 | 450 | 287 | 1 |
| battle (0-0x984) | 2,437 | 1,688 | 462 | 287 | 48 |

- The shifts: 0 for ids below 0x20E (menus, system text), then 271, 274 and 277 (and a few short runs).
- **S3 only (287):** 0x218-0x234, 0x23C-0x2AC, 0x2C1-0x2DD, 0x2E4-0x356, 0x35B: S3's place names and the debug
  scene labels ("BTL311", "HARBOR", "TESTRYUTA"). A PD image never shows them; they become empty strings.
- **The PD's own string at S3's place (450):** the PD's wording of the same message, or its own place names where S3
  had others. *(unproven which are which; a review of the 450 is part of phase 1c.)*
- So the shared part can be built from the PD's own text: S3 id -> PD id by the alignment (a map of id runs, project
  data), empty strings for the 287. Today's ported PD banks: largest 41,996 bytes; with the PD's own shared part about
  the same (the PD's strings are the same length or shorter) *(unproven)*: under the 46,080 bytes before GFS's
  directory table in work RAM-L (`text_room`), so no cartridge.
- **The 450 reviewed (16 Nov 2026, phase 1c).** On the Japanese originals most of the 450 / 462 "own strings" differ
  only in their kanji codes: a kanji code is an index into the file's own kanji table (below), so the same text has
  other codes in another file. Compared on the translated discs (the same ids; no kanji), 69 field and 79 battle pairs
  differ, and every one is the PD's own content at S3's place: its place names and scene labels ("Special Battle 1"
  where S3 has "Flagship Deck", "BTLP01" for "BTL301"), its monster names (Kraken Leg, Iom, Zeon, Darksol, Thanatos 2,
  Kaiser Crab ...), its item (0x647: Thunder Wand) and its wording or fixes of the same message (S3 0x8D9 "steals {16}
  HP" is "MP" on the PD; S3 0x982 "{12} is released" is "Release {12}?"). None is a different message at an S3 id the
  engine shows for something else. Built: the ported banks are 2,240-2,352 bytes smaller (the 287 empty); the largest 39,628 bytes.
- **Results of the merged kanji table (1c, on the Japanese PD, PDJP):** each of the nine banks built as the port builds
  it (the PD's shared part in S3's numbering from X5SAMPLE / X5BTL399, the bank's dialogue at the family start, its
  monster names), with one kanji table, then decoded again: **0 strings** whose glyphs differ from their source's.
  The merged table is the bank's own (595-774 glyphs): every glyph the PD's shared part uses is in each bank's table
  already, as each original bank carries the shared part. Sizes on the Japanese text: 47,288-60,252 bytes, under the
  64 KB area but over 46,080: a Standalone with the Japanese text needs GFS's directory table on the cartridge
  (`text_room`, as the S1/S2 images on the originals). Without the merge, 20-275 dialogue strings a bank would show
  other glyphs (their codes read in the template's table).
- **Kanji in Definitive S2 (the side finding).** Today's S2 port encodes S2's dialogue with S3's template table
  (`x5lib.encode(strings, t.font_base, t.font_kanji)`). It reads the translated S2 disc and the translated S3 banks,
  which hold **no kanji code at all** (0 in all 85 S2 banks and 75 S3 banks; the PD's 9 likewise), so Definitive S2
  shows the right text today. The same fix (`x5port.merge_kanji`, the template's strings and the bank's with their own
  tables) is needed only if the S2 port is ever fed Japanese text (S2JP: 632-792 kanji a bank). Not changed here.

### 5.4 Other files

- **No engine file is S3-only.** S3 has 1,184 files, the PD 818: 542 byte-identical, 211 with the same name and other
  bytes, 431 S3-only, 65 PD-only. The 431 are S3's scene content: 161 X1 scene files, 68 X5 text banks, maps (MPD),
  field sprites (CHR) and F33ED.CPK. Every engine-level file exists on the PD: the modules, EFFECT.BIN, SOUND.*, the
  TON/SEQ files, VOICE.DAT, VOICEEG.DAT, X8PC*, X2ST*, ENEMY*.CHP, FACE*, KAO*, BTLENKEI.DAT, ITEM_CG.DAT.
- The 211 that differ: 1ST and the 34 modules (above), EFFECT.BIN, 9 FACE*.DAT, 11 KAO*.DAT, ITEM_CG.DAT, ENEMY*.CHP
  (3), BTLENKEI.DAT, LOGO.SPR, 119 CBF/CBP*.CHP, 13 X8*.BIN, 8 X1 and 7 X5 of the same names, XTEST.CHR, ABSTRACT.TXT.
  The PD's versions are the PD content's own.
- **EFFECT.BIN** is the one large file our C builds over S3's today (the effect C, 69 blocks). The PD's has 72 blocks,
  "linked per disc" (inventory F2): its code calls the PD's 1ST and X014 at the PD's addresses, so it can't run on our
  engine as it is. Phase 3 makes the S3-layout blocks from the PD's with the same recipe method (per 32 KB block) and
  builds the effect C over them; the PD's three own blocks (69-71, among them the PD's Thanatos animation) need C.
- **SOUND.ENV, SOUND.DAT, the TON/SEQ files, VOICE.DAT, VOICEEG.DAT** are byte-identical to S3's.
- **The port step reads S3's files.** `tools/port/port_scenes.py --src PD` (the PD bank's data, `Work/port/PDbank`)
  reads S3's X002, X005, X007, X014, X022, its text banks and `Work/S3/files.json`. With the PD-made S3-layout files in
  their place and the text from phase 1c it reads nothing of S3: `--standalone` (16 Nov 2026, section 6, 1d).

### 5.5 The PD's own boot flow and ending

Measured on the original PD disc in the headless host (`Work/tmp/pdstand/pdboot.py`, 9,000 frames, Start tapped) and
read in the PD scene C (`decomp/pd/scenes`):
- **Boot:** scene 0 entry 0 (frame 910) -> scene 14 entry 4 (X1HNSNOP, frame 990) -> **scene 27 entry 1, X1OPPREM:
  "Mode Select"** (frame 1,000), where it stays. There is no title screen and no file menu.
- **Mode Select** (six panels): ポリキャラ鑑賞 the polygon character viewer (X1KANSHO, row 19, with the PD's X044),
  設定イラスト集 the setting illustrations (X1ILLUST, 22), スペシャルバトル the Special Battles (X1BTLPRE, 23),
  シナリオIII バックアップデータ作成 the Scenario III backup data (X1F3BKUP, 24), ムービーセレクト the movie select
  (X1MOVSEL, 25), サウンド鑑賞 the sound test (X1SEWIN, 26).
- **The Special Battles:** X1BTLPRE runs X033's new game, then checks the saves through X032's exports (0x060880C0
  counts, 0x06088148, 0x0608815C: the PD's X032 has two exports more than S3's, 28 and 29); with no usable save it says
  so (message 0x9B3) and goes back to Mode Select (row 27 entry 7). Otherwise it sends the party to battle P01 (row 4)
  with the return row 23 (game state +0x14 = 0x17); each battle comes back to the hub. The party comes from a
  Scenario 3 save or from the Scenario III backup data the PD makes (X1F3BKUP: leader 0, force 3, joins 7, 31, 32,
  40, 42; ENGINE_NOTES) *(the exact rule is in the PD's X032, unproven)*.
- **The ending:** the PD has no story ending, no ending movie and no completed record (ENGINE_NOTES "End of game and
  completed records"). Its X1ENDING (row 3) loads X013, X014 and X039 and goes back to Mode Select (row 27); X1EPILOG
  (row 20) plays a voiced epilogue (VOICEEG.DAT through X039) and resets to row 0 (the boot). *(unproven: which path
  reaches rows 3 and 20.)* **So the PD Standalone needs nothing of S3's ending** (F33ED.CPK, S3's X1ENDING): inventory
  item G3 is not a dependency.
- The 14 Nov decision says a Standalone "boots to that scenario's own title": for the PD that is Mode Select.

### 5.6 What the inventory didn't count: the PD's engine parts

The inventory listed what a PD image takes from the S3 disc. It didn't list what the PD's content needs from the PD's
*engine*, which our C (S3's engine) lacks. From `ENGINE_S3_VS_PD.md` and the boot flow above:

| Module | PD-only / changed functions | What the PD content uses it for |
|---|---|---|
| X026 | the PD's own module (26 functions, 17 PD-only, 5,102 bytes) | Battle Mode's member selection (X1BTLPRE, X014 five places, X032) |
| X044 | the PD's own module (27 functions, 24 PD-only, 7,592 bytes) | the polygon character viewer (X1KANSHO; X014, X046) |
| X032 | 4 PD-only, 10 changed (2 more exports) | the PD's saves ("SF3_PREM") and the Special Battle's save checks |
| X033 | 1 PD-only (372 bytes), 1 changed | the PD's new game (X1BTLPRE) |
| X014 | 6 PD-only, 10 changed, 4 values | the PD's battles: stage ids 4401-4410, the tint table, big-boss framing, Thanatos |
| X013 | 2 PD-only, 6 changed | battle rules (some are the PD fixes we already have as switches) |
| X002 | 1 PD-only, 6 changed, 2 values | game state (the 60-character limit, the guest list fix ...) |
| EFFECT.BIN | 3 PD-only blocks | the PD's own spell/special animations |

Our engine runs the PD's scenes through the scenario layer; where they call these PD functions, S3's module at that
address does something else (X1BTLPRE calling X032 export 29 at 0x0608815C would run S3's strings). This is the
largest piece of new work (phase 2). The PD port's smoke test saw the same (`PORT_S2.md` §10: the viewer and several
battles faulted on S3's engine).

### 5.7 Blockers

**None.** Every S3 dependency of the inventory's PD column has a counterpart on the PD disc that our tools can put in
S3's layout (1ST: proven by the build; the modules: proven by the build, section 5.2; the text: by the alignment), or
isn't needed (the ending movie, S3's boot rows). The new item is the PD's engine parts (5.6): work, not a blocker.

## 6. Phase 1 status

| Step | Status (15 Nov 2026) |
|---|---|
| **1a** `tools/decomp/pd_base.py`: `derive` (both discs, development) -> `data/pd_standalone/bases.json` (35 recipes: 1ST and the 34 modules; 180 KB of offsets) and `s3_files.json` (S3's names in id order); `make` (build time: the PD disc and the recipes only, each PD file's SHA-1 checked) -> `Work/pdstand/base`; `verify`; `addrs`; `textmap` | **done** |
| **1b** our builds over the PD-made files: `BUILD_ORIGINALS` (`build_modules.py`, `relink_modules.py`; unset, Work/S3 as before, so every other build is unchanged) | **done**: 1ST section 5.1, the modules section 5.2 |
| **1c** the text banks | **done** (16 Nov): the id map (`shared_text.json`) and `pd_base.shared_strings(kind, bank)` (the shared part in S3's numbering from the PD's own X5SAMPLE / X5BTL399: 2,406 / 2,437 ids, 287 empty); `port_scenes.py --standalone` builds each PD bank from it, the bank's own base font and one merged kanji table (`x5port.merge_kanji`); the 450 reviewed, the merge checked on the Japanese banks (section 5.3) |
| **1d** the port without S3; `SCENARIOS['PD']` | **done** (16 Nov): the port's `--standalone [DIR]` reads the engine files from `Work/pdstand/base`, S3's names from `s3_files.json`, never the S3 disc; output `Work/pdstand/port`, compared with `Work/port/PDbank` below. `banks_build.py --scenario PD`: the layer booting into bank 3, 1ST and the relink over the PD base, the PD scene builds, the bank file |
| **1e** the image | **done** (16 Nov): `banks_build.py image --scenario PD`, S3's id order from the PD disc, `image.txt` the provenance list (item 4 below) |
| **1f** the boot check | **done** (16 Nov): `boot_check.py --scene 27` (item 5 below) |

**Where phase 1 stands (16 Nov 2026):** all six steps done; the image is built from the PD disc alone and boots to
Mode Select (item 5). The steps, in order:
1. **The text (1c), done 16 Nov 2026.** `tools/port/port_scenes.py --src PD` built each PD bank from S3's template
   (`x5port.S3_FAMILY`): S3's shared strings *and S3's font glyphs* (`x5lib.encode(strings, t.font_base, t.font_kanji)`:
   the X5 file carries its font). With `--standalone`: the shared part from `pd_base.shared_strings` (the PD's own
   family bank: X5SAMPLE for field banks, X5BTL399 for battle banks), the base font from the bank itself (the same in
   all nine PD banks and S3's, on both the Japanese and the translated discs), and **one kanji table per bank**
   (`x5port.merge_kanji`): a kanji code is an index into its own file's table (`TEXT_BANKS.md` §3, Fonts; the PD's nine
   banks hold 595-774 glyphs, no two tables alike), so each string's codes are re-indexed into the union of the glyphs
   the bank's strings use (control codes' parameter words left alone). The source's shared-range ids the scenes name
   map through the id map itself (the PD port names none: "0 appended" before and after). Results, the review of the
   450 and the S2 finding: section 5.3.
2. **The port's other S3 reads (1d), done 16 Nov 2026.** `--standalone [DIR]` (PD only) also reads X002 (the item rows),
   X014 (the monster -> model pairs, the generic stages) and X022 from DIR (default `Work/pdstand/base`, `pd_base.py
   make`), S3's names in id order from `s3_files.json` (each with the PD's own file of that name: the image holds the
   PD's file under each of S3's names), the model files from the PD disc, and never opens the S3 disc (the S3 disc's
   file count: the names' count, 1186). Output `Work/pdstand/port` (`python -I tools/port/port_scenes.py WORK --src PD
   --rows 0-29 --fallback-row 0 --standalone --out WORK/pdstand/port`). Without the option the port is unchanged
   (rerun into a scratch folder: every file and `scenes.json` the same as `Work/port/PDbank`).
   **Compared with `Work/port/PDbank`** (both with `--base-count 1824`, so the ids line up), file by file: 78 files
   against 208; **68 the same**, among them all 28 scene files (`_PS*`), the maps and sheets (`_PM`/`_PC` of the
   rows); **9 differ**: the 8 text banks (`_PT*`, 1c) and the bank data `_PB0000.BIN` (its file ids and model pairs);
   **1 new**: `_PT020D.BIN`, X5BTL99 in S3's numbering (no row names it, but its name is S3's: X001's combat test
   loads it by S3's id, so the image holds it ported; added with step 3, 16 Nov 2026);
   **131 no longer carried**: 122 sprite sheets (`_PF*.CHP`), 1 `.SPR` (the PD's files of S3's names, whose bytes
   differ from S3's: now the PD's own file at S3's id) and 8 combat models (`_PM00xx.BIN`: X8PC773-775, 823, 824, 826,
   827, 902, "PD model" before; now the PD's own X8PC files at S3's ids: 197 monsters "the same model", 17 pairs
   against 25). The report's other change: "PD 0x12b Thunder Wand in an empty S3 slot" is gone, as the PD-made X002
   holds the PD's own row for it (`scenes.json` `items` empty). What came from S3 was the text's shared part and font,
   the item rows' emptiness and the comparisons by content (sheets, models). Still S3-derived, upstream of the port:
   `Work/port/xlate_PD_S3.json` (the PD -> S3 address map `retarget.py` used, made from both discs' modules on the
   developer's machine, as `bases.json`; addresses only) and the retargeted scene files it made. Also: the port reads
   the *translated* PD (`x5lib.DISCS['PD']`, as the S1/S2 ports read theirs) while `pd_base` and the image take the
   original PDJP; a file the translation changed is matched by name (the image then holds PDJP's).
3. **`SCENARIOS['PD']` (1d), done 16 Nov 2026** in `banks_build.py`: bank 3, `_PB0000.BIN`, prefix `_PD`, the PD X033's
   version and gold words (0x06078378: 0xF332, 0x06078318: 500), the first entry (leader 0, scenario 3, force 3, front
   mode 0: *provisional and unused*, no portal leads to the bank's new game); `standalone`: the PD-made originals, the
   port (`Work/pdstand/port`), the switch-on builds' own folder `Work/banks/new_opt_pd` (built over other originals than
   S1's and S2's), the placeholder. The steps, each with `--scenario PD` (phase 1: `--switches ""`, see the provisional
   choices below), and a build copy of its own (`--copy sf3sync_banks_pd`):
   - `layer`: `banks.c` with `BANK_BOOT` 3 and `BANK_FILE_PD` 1187, no S3 bank file: `bank_reset` loads bank 3's file
     (X002's scene table pointer then names its rows) and a save without a campaign block and without S1's or S2's
     version word reads into bank 3 (`bank_after_load`). 15,520 bytes (S1's 15,500; the 20 more push the campaign block
     to 0x06025F18, which no other build names: `layer` now compares only the entry points with the main map and leaves
     the main map in the copies). Without `BANK_BOOT` the code is as before (the S1 and S2 layers byte-identical).
   - `new modules --opt`: 1ST only (the image takes no other module from it), over `Work/pdstand/base`
     (`BUILD_ORIGINALS`): 723 functions, 261 moved, 14 kept original, as in 1b.
   - `relink`: the 34 modules over `Work/pdstand/base`, without S1's `ROOM` (no S1 code goes into its X007/X013): all 34
     relinked.
   - `new PD --opt`: the PD's 28 scene files with the option (their loads through the layer's `bank_pd_*`), packed and
     relinked (`relink.py --all --disc PD`). They are built over `Work/decomp_build/PD/originals` (made from
     `Work/port/PDbank`): the standalone port's scene files are byte-identical to those (item 2), so the same builds serve.
   - `banks`: `Work/banks/bankfiles_PD`: `_BANK3.BIN` (6,144 bytes, resident 1,592: the 64 rows, the file map in runs;
     the new game, unused) and the plan (`plan.json`, below). **No per-bank module builds and no swaps**: every engine
     module is made from the PD's own (X033's start rows, X022's face table, X019's monster records ...), so the PD's
     data is in the engine files themselves; no fronts, NPC, leader or actor faces of the bank's own (the engine's,
     i.e. the PD's, tables); no portals. The PD's battle builds (X019/X007/X014/X017/X023 per bank) are not needed while
     the engine files are the PD's own; what its battles need of the PD's engine is phase 2.
   Switch off (`--switches ""`), checked: the S1 and S2 layers and the 23 files of S1's `banks` (`BANKS_FILES`, a scratch
   folder) have the same md5 before and after; the port without `--standalone` writes the same 208 files and
   `scenes.json` as `Work/port/PDbank`.
4. **The image (1e), done 16 Nov 2026:** `banks_build.py image --scenario PD` (`image_pd`):
   `Work/banks/images/pd/SF3 Definitive Standalone PD.cue`, `build_disc` on the PD's cue (PDJP's; `--base translated`:
   the translation's PD image) with its system area as it is, then the root directory rewritten in S3's id order
   (`order_root_pd`; 1,188 records, 27 sectors, written after Track 1's data as it outgrew the base's 19, the volume
   size, path tables and CDDA2's extent following):
   - ids 2-1185, S3's names (`s3_files.json`): **753** the PD's file of that name, of them **42 replaced**: 1ST and the
     34 relinked modules (our builds over `Work/pdstand/base`) and the **7 text banks of S3's names** the PD has
     (X5SAMPLE, X5BTL99, X5BTL399, X5DREAM, X5HNSNOP, X5KANSHO, X5SHOP_T) by the port's builds in S3's numbering (1ST loads
     X5SAMPLE at boot, X001's combat test X5BTL99: a bank in the PD's numbering there would show other messages);
     **77** S3-only places (S3's scene files' places, then its text files') with the port's files (28 scene builds, 8 text
     banks, maps, sheets ...; not its bank data `_PB0000.BIN`); **354** S3-only places with a placeholder (one 2,048-byte
     zero file, `_PDNONE.BIN`, its sectors under each of S3's names; X5JINMEI's place among them on purpose: X025-X027
     load it by id, phase 2);
   - 1186 the layer, 1187 `_BANK3.BIN`. The PD's 65 own names stay on the disc but outside the directory (the port
     carries what its scenes load).
   - GFS's directory table in work RAM-L (the largest text bank `_PT020C.BIN` ends at 0x00209ACC): no cartridge.
   - `image.txt`: the provenance list, every record with its source: **the PD disc 711, our builds 419** (1ST, 34
     modules, 28 scene files, the layer, the bank file, the 354 placeholder records), **generated 56** (the port's
     data from the PD disc: text banks, maps, sheets). No S3 file read, no S3 byte.
   The image step stops if a text bank of S3's names would stay in the PD's numbering, if a scene file still names SF3X's
   cartridge code, or if a text bank reaches the directory table.
5. **The gate (1f), passed 16 Nov 2026:** `tools/builder/boot_check.py` passes on scene 0 entry 1 (S3's title); the
   PD's boot goes 0.0 -> 14.4 -> 27.1, so the check has a PD variant, `--scene 27`: pass when the game state reaches
   scene 27 and is still there 60 frames later, with no input (the PD needs none to get there; a tap at Mode Select
   could open a mode). Without `--scene` the check is as before. **Result: `PASS: Reached scene 27 (entry 1) after about
   1050 frames.`** (the original PD disc: 1,000). The trace (scratch `Work/tmp/pdstand/sboot.py`): 0.0 at frame 950,
   14.4 at 1,040, 27.1 at 1,050, the layer in at 1,070, X002's scene table pointer on the bank's rows (0x06026B0C, the
   layer's buffer) at 1,090; no input, scene 27 plays the PD's opening movie first, as the original does idle
   (compared); with Start tapped as in phase 0's run, the Mode Select panels are on screen at frame 2,500, the same
   picture as the original's.
   **What the check found:** the first image stopped in 0.1. S3's X002 C starts a boot at scene 0 entry 1 (S3's title);
   the PD's X002 at 27 entry 1, and its new game (export 10) at 14.4 where S3's goes to 43.4: X002's two "values" of
   `ENGINE_S3_VS_PD.md` (ENGINE_NOTES). `banks.h` `BANK_TITLE_SCENE` / `BANK_NEW_GAME_SCENE` (defaults the original's
   0 and 0x2B: every other build the same, the packed X002 checked byte-identical) and `banks_build.py relink
   --scenario PD` reads the PD's own two pool words from the player's PD X002 and compiles the relinked X002 with them.
   Reproduce: `banks_build.py copy --copy sf3sync_banks_pd`, then with `--scenario PD --switches "" --copy
   sf3sync_banks_pd`: `layer`, `new modules --opt`, `relink`, `new PD --opt`, `banks`, `image`; then `python -I
   tools/builder/boot_check.py "Work/banks/images/pd/SF3 Definitive Standalone PD.cue" --scene 27`.

**Phase 1's choices (the user's answers of 17 Nov 2026, section 8a, replaced the provisional ones):**
- *Decided (8.2):* it boots straight into the PD's Mode Select as the PD does (the layer's `BANK_BOOT` 3, X002's start
  scenes the PD's 27 and 14): no title, no file menu, no opening menu of Definitive's.
- *Decided (8.3):* the PD's ending rows as the port carries them (X1ENDING back to Mode Select, X1EPILOG's reset); no
  portals: every PD scene stays in bank 3.
- *Decided (8.4):* only Definitive saves (section 9). The layer's fallback stays: a save read without a campaign block
  and without S1's or S2's version word goes to bank 3 (`bank_after_load`).
- *Decided (8.5):* the PD's own X026 and X044 in C (phase 2, section 9). *Still provisional (8.6):* S3's music
  interrupt, menu flag and the other non-fix differences until the user answers the list; only X002's two start scenes
  are the PD's (needed to boot).
- *Decided (8.7):* the PD's system area as it is (product 6106979, "Premium Disc").
- *Decided (8.8):* the player picks the text in the builder (section 9). *Provisional (build):* no switches
  (`--switches ""`) in the command-line builds; the template's fixes and options come with the builder (phase 6). The
  bank's `first` entry (0, 3, 3, 0) is unused.

**Still open in phase 1's scope (no design question):**
- Three build inputs are still derived from S3 on the developer's machine (addresses, no bytes): the relink's pins
  (`Work/decomp_build/S3/modules_relinked/scan.json`, S3's scene files and banks scanned), the port's address map
  (`Work/port/xlate_PD_S3.json`, which `retarget.py` used), and the PD scene builds' library model copies (scenes.py
  resolves a library block against its copy in S3's scene files). For the builder (phase 6) they must come from the PD
  disc and project data: the pins from a scan of the PD's own scene builds and banks, the address map from
  `bases.json`'s segments.
- The PD's 65 own names (its X1/X5 files, X2ST401-410, PD_MAP.MPD ...) stay on the disc outside the directory (the
  port carries copies of what its scenes load; Track 1 is 384 sectors longer than the PD's): harmless, could be dropped.
- X5JINMEI (S3's 0x300) is a placeholder: X025-X027 load it by id (S3's names bank; the PD has none): phase 2.

**Reproduce:** `python -I tools/decomp/pd_base.py make` (or `verify`), then with `BUILD_ORIGINALS=<Work>/pdstand/base`:
`python -I tools/decomp/build_modules.py --pack --pack-keep --out OUT 1ST` and `python -I tools/decomp/relink_modules.py
build --packed <Work>/banks/new/modules --out OUT` (a fresh OUT: the relink's scan, `scan.json`, is kept in it); the
same without `BUILD_ORIGINALS` into another folder; then `python -I tools/decomp/pd_base.py compare S3_OUT PD_OUT`.

## 7. Risks

| Risk | Mitigation |
|---|---|
| A recipe re-points a word that only looks like an address, or misses one | `derive` re-points only where the PD and S3 differ by an address-sized step and both are RAM addresses; `verify` lists every byte that still differs from S3's; the build comparison (section 5.2) shows which reach a build. A PD-only change hidden in an "address" word would show in the lockstep tests of phase 2 |
| Another PD disc version (a re-release) | `make` checks each PD file's SHA-1 against the recipe's and refuses another |
| A PD-only file named in module data keeps the PD's id, which in S3's order names another file | the bank tables are the port's (mapped); the rest is checked by tracing the image's file loads (phase 4: a load log) |
| The PD's scenes call PD-only engine functions our C lacks (5.6) | phase 2 before any battle or viewer test; until then the gate is the boot to Mode Select |
| S3's X026/X044 code on the image with no data | not reached by the PD's content; replaced by the PD's own in phase 2 |
| The text banks' shared part: 450 ids where the PD's string differs from S3's at the same place | reviewed in phase 1c (section 5.3): kanji codes, the PD's own names and wording; none a different message |
| RAM without the cartridge | the layer's 15,456 bytes and GFS's table in work RAM-L as for S1/S2 (SCENARIO_BANKS §13.5); the PD's own text banks fit (5.3); the PD's X044 is 48 KB against S3's 28 KB (its overlay region at 0x06078000: to check in phase 2) |
| The Special Battle needs a save the Standalone can't make | X1F3BKUP makes one on the PD; with S3's save layout (the 14 Nov decision) the PD's X032 rules may change: question 8.4 |
| Effects: the PD's EFFECT.BIN can't run on our engine | phase 3 before any combat scene |

## 8. Questions for the user

1. **S3's file-name order as project data.** The engine's C names files by S3's ids. To lay the PD's files out in that
   order without the S3 disc, the builder ships a list of S3's 1,184 file names in id order (`data/pd_standalone/
   s3_files.json`: names only, no data; the order is the ISO directory's, alphabetical, so the list is just S3's set
   of names). Is that acceptable? (The alternative, renumbering every file id in our C to a neutral registry, is much
   larger work: STRUCTURE §3a's disc-file registry.) *Phase 1 uses the list (provisional).*
2. **How the PD Standalone starts.** The PD boots straight into its Mode Select (no title, no file menu). Keep exactly
   that, or add a title / the new opening menu planned for Definitive? (The 14 Nov decision says "its own title"; for the
   PD that is Mode Select, provisional in phase 1.) *Phase 1 (provisional): straight to Mode Select, the layer's
   `BANK_BOOT` 3 and the PD's X002 start scenes (27, 14); the image boots there (section 6, item 5).*
3. **What its ending does.** The PD has no story ending, no completed record and no ending movie. Its X1ENDING returns
   to Mode Select and X1EPILOG plays a voiced epilogue, then resets. Keep the PD's behaviour, or should the Standalone
   have an end (for example after the tenth Special Battle: the epilogue, a COMPLETE save, then Mode Select)?
   *Phase 1 (provisional): the PD's rows as ported, no portals; nothing of it tested yet.*
4. **The Special Battle's party and saves.** On the PD the party comes from a Scenario 3 save or from the PD's
   "Scenario III backup data", and the PD saves as "SF3_PREM". The 14 Nov decision gives every Standalone S3's save
   layout and version word. Should the PD Standalone (a) read the original S3 saves and its own backup data as the PD
   does, (b) also read the Definitive S3's saves, (c) keep the PD's "SF3_PREM" file name or use S3's "SFORCE3"?
   *Phase 1 (provisional): only the layer's fallback, a save without a campaign block and without S1's or S2's
   version word reads into bank 3; the saves themselves are phase 2.*
5. **The PD's own screens.** Battle Mode's member selection (the PD's X026) and the polygon character viewer (the
   PD's X044) are separate PD modules. Decompile the PD's own (faithful; phase 2 as planned), or give the PD Standalone
   S3's Reserves/equip screens or a new UI (the 11 Oct decision chose S3's screens for the campaign)? And the equip
   screen's 3D model, which S3's menus show and the PD's don't (section 5.2): the PD's way (no model) or S3's (its
   viewer's data made from the PD's X014, if that works)? *Phase 1 (provisional): S3's X026/X044 code over the PD's
   files' data, not reached on the way to Mode Select.*
6. **The PD's engine differences that aren't fixes** (the music interrupt in 1ST 0x0601293C: S3 ducks, the PD pauses;
   the menu redraw flag; the PD's starting levels): in the PD Standalone, the PD's behaviour (as a per-bank build) or
   S3's (as our C does now)? *Phase 1 (provisional): S3's everywhere but X002's two start scenes, which are the
   PD's (without them it can't boot to Mode Select: ENGINE_NOTES).*
7. **The disc's identity.** The image keeps the PD's system area (product 6106979, "Premium Disc" in the header). Keep
   it, or a header of our own like the other Definitive builds? *Phase 1 (provisional): the PD's, as it is.*
8. **(asked 16 Nov) Which text.** Which text should the PD Standalone carry: (a) the translation's (as built now), (b)
   the original Japanese (ready, but its text banks are 47-60 KB, so the image would need the RAM cartridge), or (c)
   the player picks in the builder?

### 8a. The user's answers (17 Nov 2026)

Verbatim (the open-questions sheet, answers round 14):

> 1 - ok
> 2 - standard PD mode select
> 3 - nothing to add
> 4 - only Definitive Saves
> 5 - decompile the PDs own,
> 6 - can you list all of these in the next round of questions
> 7 - PDs
> 8 - player picks in builder

What each decides (also in the template's `x-decided`):
1. **Decided:** `data/pd_standalone/s3_files.json` (S3's 1,184 file names in id order, no data) ships as project data.
2. **Decided:** the PD Standalone boots straight into the PD's own Mode Select, as the PD does (the layer's
   `BANK_BOOT` 3, X002's start scenes 27 and 14): no title, no file menu, no Definitive opening menu.
3. **Decided:** its ending is the PD's own behaviour (X1ENDING back to Mode Select, X1EPILOG's voiced epilogue and
   reset), nothing added.
4. **Decided:** "only Definitive Saves". The Special Battle's party comes only from Definitive saves: not from original
   S3 saves, not from the PD's "Scenario III backup data". The PD Standalone's own saves are Definitive saves too.
   What was implemented and chosen (layout, name, how a Definitive save is told apart): section 9.
5. **Decided:** the PD's own X026 (Battle Mode's member selection, 26 functions) and X044 (the polygon character
   viewer, 27 functions) are decompiled, faithful to the PD (phase 2). The equip screen follows the PD (the PD's menus
   show no 3D model; its X044 is the viewer).
6. **Open (a list first):** every PD engine difference that isn't a bug fix, one line each, for the next round of
   questions: `Work/analysis/pd_engine_differences_2026-11-17.md`. Until the user answers, the engine stays S3's there
   (provisional, as in phase 1).
7. **Decided:** the PD's system area as it is (product 6106979, "Premium Disc").
8. **Decided:** the player picks the text in the builder: the translation or the original Japanese; the Japanese text
   needs the RAM cartridge (its banks are 47-60 KB: GFS's directory table goes to the cartridge, section 5.3).

Related (16 Nov 2026): the standalones are "the same exact experience as that specific campaign on the Definitive
Edition Synchronology disc" with unified numbering. Since 17 Nov 2026 the PD template takes its campaign item
(`pd-content`) and the Extended item list like S1 and S2 (`standalone_of`); its default items equal its campaign's on
the Definitive (the catalog check: 0 problems; 43 switches, unchanged). The PD's own ids are already the unified ones
(its Thunder Wand 0x12B, spells 74-76, class 0x6B: `REGISTRY.md`).

## 9. Phase 2 (17 Nov 2026)

### 9.1 The text choice (answer 8)

The catalog item `pd-text` (Core > Translation, "Premium Disc text"), included by `definitive-pd` and excluded by
`definitive` and `enhanced`: one Option, English translation (default) or Original Japanese (`text_choice`,
`docs/BUILDER_MODS.md`). The plan checks the pick against the linked Premium Disc: Japanese needs the original Japanese
disc and counts as Japanese text, so the plan says the 4 MB cartridge is needed and offers the cartridge target (the
template's targets are now `none` and `cart`); the translation needs the translated image or the original disc with the
patch folder. Words only in `wording.xlsx`. The template is planned, so the choice is shown and checked; the build
that honours it is phase 6 (`port_scenes.py --standalone` reads the translated PD today).

### 9.2 The PD's own engine parts in C (answer 5): X026, X044, X032

All in C, faithful to the PD, at the PD's own addresses in the PD's own files (`decomp/pd/`); one source builds for two
layouts (`decomp/pd/pd.h`): the PD Standalone's by default (our engine is S3's: 1ST's functions and data by S3's
addresses through `PFN1ST` / `PD_1ST`, file ids and shared message ids by `PDV(s3, pd)`), the PD disc's with
`-DPD_DISC_LAYOUT` for the tests against the PD's own modules on states of the original PD (Japanese) in the headless
host. Each module's header comment says how it was tested.

| Module | Commit | Functions | Tests on the original PD |
|---|---|---|---|
| X026, Battle Mode's member selection (export 0; 1-3 S3's HQ menu and depot left empty) | 38f3818 | 39 (26 found, 13 more in the gaps, 8 of them dead) | funcdiff: 31 functions on captures from two hub states (cursor moves and page turns at 30M steps), export 0 on 5 pad paths (the 12 limit, removals, the hero, L/R pages), dead code on set arguments: identical; 11 of 11 mutations caught; lockstep on 3 states (1,500 frames): the same logic |
| X044, the polygon character viewer (export 0, scene X1KANSHO) | 5037c9a | 43 | funcdiff on captures from the model view and pad paths (picker, class and weapon lists, options, X014's loads stubbed): identical; lockstep in the viewer (2 states, 2,500 frames): identical logic. 2 of 3 monkey lockstep runs from Mode Select part at frames 172-246 (the hybrid's logic stops changing; the monkey's input follows the game's frames, so a cancel may land elsewhere: not settled); against that, the packed PD-layout build written into a copy of the PD's image and the viewer opened from Mode Select with the same scripted input (a character, a class, a weapon, the model turned, an animation, the options, back, another pick; 6,090 frames): all 12 screenshots pixel-identical to the original's and X044's variables the same at 5 points |
| X032, the saves (30 slots: S3's 28 and the PD's mode exports 28, 29) | 1545c4a, 1b2f3c5, 387babc | 120 (generated from `decomp/s3/x032.c` through `bases.json`'s segments, the PD's changed ones from its disassembly) | twins compiled and byte-compared (found 2 jump-table entries for command 8); funcdiff on captures from the hub with S3's COMPLETE save, the hub with SF3_PREM files on a backup cartridge and the battle's save menu, 22 pad paths: identical; 12 of 12 mutations; lockstep from the hub |

For the image, `pd_base.py own` builds the three over the PD's own files (`OWN`: the PD's file is the base, with one
data change: X044's eight animation-name messages, X5KANSHO's dialogue 0x86A-0x871, moved +0x10F as the standalone's
port moves that bank's dialogue) with `hybrid.py --pack` (no overflow area, no function kept original): X026 2 functions
moved within the module, X044 9, X032 25. X044's `x044_anims_make` (0x060793D0) keeps the model and the counts in locals
(17 Nov 2026) so that it fits: retested on the X044 session's grid and capture runs, identical. `banks_build.py relink
--scenario PD` runs it into `Work/banks/new_opt_pd/pd_own` and `image --scenario PD` takes those three in place of S3's
relinked ones (7 lines). X1BTLPRE's C calls X032's export 28 at the PD's 0x06088150 (`X032_MODE_S3`): the port's
retarget had mapped it to 0x06088148, inside S3's slot 27.

What the PD's X026/X044 need from the rest of the engine, found by the sessions (open, phase 2-5):
- X044 calls X014's export slots 134-144, the PD's own (S3's table ends at 133); the standalone's C calls S3's X014
  functions of the same code directly, and two of S3's X014 variables, so those must keep their addresses in a
  relinked X014 (or S3's X014 gets the PD's slots).
- Class names are message 0x19F + class: PD 0x20A (class 0x6B, Jane's) has no S3 counterpart, and the PD's scene names
  from 0x219 aren't one block in S3's numbering (X032's file details: PD scenes 0-13 only). Every engine module that
  shows a class or scene name is affected; the text banks must place them.
- X026's item icons (0x002D0000) and spell icons (0x002E2A32) use the PD's ITEM_CG.DAT layout (the image holds the PD's
  file); S3's X008 reads spell icons at 0x12A48, the PD's at 0x12A32 (`pd_engine_differences` item 17).

### 9.3 Saves (answer 4: "only Definitive Saves")

**What the PD does** (decomp/pd/x032.c, ENGINE_NOTES "The PD's saves"): a mode byte chooses S3's files (SFORCE3<n>) or
its own (SF3_PREM_nn); the hub counts its own, else S3's; "new" takes **any** SFORCE3 file (any scenario, version and
progress) and hands it to X002's carry-over; its own files load, copy and delete. The "Scenario III backup data" is an
S3 save at S3's opening (scene 0x2B, version 0xF331, not COMPLETE), so the hub would take it too.

**What the PD Standalone does (chosen 17 Nov 2026, the default layout of decomp/pd/x032.c):**
- *Layout:* the Definitive's, which is S3's: 0x5F18 bytes, 60 characters, the version word in the game state (a
  Special Battle game 0xF332, as the PD's new game makes it; Definitive S3 saves 0xF33x).
- *Name:* the Definitive's SFORCE3<n> for S3 saves; **the PD's own SF3_PREM_nn for the Special Battle's own saves**. The
  code shows the reason not to use S3's name for them: the PD keeps the two apart by name only (the hub counts its own
  files by name, with no file read), and S3's file menus list every SFORCE3 file, so a Special Battle save under S3's
  name would be offered by the hub's import and by an S3 game's file menu as an S3 save.
- *Which files:* the PD chooses by the mode byte, which the PD's own X002 and X007 set before a save; the standalone's
  X002 and X007 are S3's C, so the byte as loaded (0) chooses by the game (a Special Battle game, 0xF332, its own
  files; any other game S3's), and exports 28/29 choose explicitly (28 now sets 2). So the battle's save writes
  SF3_PREM as on the PD, and X1F3BKUP's backup data stays an S3 file.
- *What the hub takes:* among its own files only 0xF332 ones; among S3's (the import) any SFORCE3 file the PD takes
  **except** a Special Battle game's (0xF332) and **the Scenario III backup data** (scenario 3's version at scene 0x2B,
  where no game is ever saved). A file it doesn't take is left out of the list, and the hub's count (export 16, after
  28 or 29) counts what the list takes, so with only such files the hub says "There is no record to load" and returns
  to Mode Select (the PD's own path for no save; 9.4).
- **Original saves are not refused yet.** A Definitive S3 save is byte for byte what the original S3 writes (the 14 Nov
  decision: S3's layout and version word; the same name), and the PD Standalone's own saves are what the original PD
  writes, so nothing in a file tells a Definitive save from an original one. The code has the hook (`DEF_SAVE_MARK(s)`,
  undefined: every file passes it); a mark in the Definitive editions' saves is the user's question (section 10).
- Room: two 0x5F18 files don't fit internal memory together (842 of its 510 blocks): as on the PD, the Special
  Battle's own saves need a backup cartridge while a Definitive S3 save is in internal memory (the PD Standalone needs
  no RAM cartridge, so the slot is free for one).

### 9.4 The proof: a Definitive S3 save's party in a Special Battle

The PD Standalone image (`banks_build.py` copy, layer, `new modules --opt`, relink, `new PD --opt`, banks, image, each
`--scenario PD --switches ""`; 17 Nov 2026; the image holds the three PD modules from `new_opt_pd/pd_own`), the
emulated Saturn **without** the cartridge, from power-on; the save in internal memory. The save is **synthetic, so
labelled**: the user's own S3 COMPLETE save (SFORCE33_01, version 0xF331, from the original disc) standing in for a
Definitive S3 save, which a Definitive S3 build writes in the same layout, version word and name (section 9.3).
Artefacts: `Work/pdstand/proof_2026-11-17` (README, screenshots, states, the scripts).
- Mode Select (frame 2,380) -> Special Battle -> the hub's dialogue -> Begin -> the file list shows the save ("Scen. 3
  COMPLETE", Champion Lv 20) -> picked -> "Select the members of your force": the PD's X026 (C) with the save's party.
  In RAM: all 60 character records the save's but for the carry-over's fields (+0x83/+0x84, +0x8D-+0x94, +0x9B: S3's
  X002 export 32, which heals and clears the battle fields; the PD's would copy 59 and skip S3's story set-up:
  `pd_engine_differences` item 7), 39 force members, the chosen ones nibble 1.
- Cancel, "Are you prepared to go forth into the temple?" Yes: Special Battle 1 (scene 4) on the map, the save's
  characters in place (Dantares, Paladin L15, the save's record 1). Combat scenes are phase 3 (EFFECT.BIN).
- The same with only the Scenario III backup data in memory: "Sorry... There is no record to load.", back to Mode
  Select. (Before the count followed the list, the menu offered a stale entry and the hub went on with X033's new
  game party: fixed in decomp/pd/x032.c.)

### 9.5 The PD engine differences the user decided (20 Nov 2026)

The answers (`docs/DECISIONS.md`, "Premium Disc engine differences"; the list `Work/analysis/pd_engine_differences_
2026-11-17.md`): the PD's behaviour for 1 and 7, S3's for 14, 16, 27, 28, 29, 30, 33, 35, 36 and 41. Our engine is S3's
C over the PD-made data (section 6), so an "S3" answer needs work only where the PD's *data* at S3's place, or the PD's
own C (X026, X044, X032), carries the PD's behaviour. Built as the PD Standalone's own build settings: banks.h
`BANK_PD_*` (0 in every other build) set by `banks_build.py` SCENARIOS['PD'] `defines` (added to the run's flags, so
every stage's stamp carries them), and `pd_base.py` CHOICES (values applied to the PD-made files after the recipe).

| # | Choice | What was built |
|---|---|---|
| 1 | the PD's: sound commands 0xF6 / 0xF7 pause and resume the music | 1ST 0x0601293C (`s1st_sound_pump`), `BANK_PD_MUSIC_PAUSE`: 0xF6 calls the sound library's hold of slot 0 (`sl_seq_hold`, 0x06017D34), 0xF7 its release (0x06017DC0), as the PD's 0x06012DB6 / 0x06012DBC; S3's ducks slot 0 to volume 1 and sets the overlay mode (songs on slot 1), 0xF7 fades slot 1 and lets the music go after 30 frames. The PD's own scenes send them only from the sound test (X1SEWIN 0x0605E8D8). |
| 7 | the PD's: the import copies only | X002 0x0602B3D4 (export 32, `x002_carry_over`), `BANK_PD_IMPORT`: a 0xF33x save copies flag bytes 0-0x1FF whole and characters 0-58 (character 59 stays the new game's: Jane), clears none of S3's battle-won flags 0x3D1-0x3F7, and puts nothing in force 3 (S3: characters 7, 31, 32) and doesn't send 42 away under flag 0x81B (PD 0x0602B668-0x0602B6CC). The heal of 0-39 and record 32's +0x96 stay, as on the PD. |
| 14 | S3's: battle music by whose turn | no code change (`x007_unit_sound` 0x06056698 is our C; the force x tier table 0x0605D714 is the same on the PD). Data: the PD kept the monster pairs table (0x0605D694: 9 pairs, its bosses 0x49, 0x4A, 0xCB, 0xA4 -> 5, 0x6C ... 0x99 -> 6) though it dropped the function; the alignment had put it 16 bytes into S3's room after 8 zero pairs (a monster of id 0 would have sent sound 0, "stop all"). CHOICES moves it to S3's 0x0605D6D4. |
| 16 | S3's: small menu images drawn once | the PD's X032 C (`x032_image_out2`, PD 0x0608D96C): the sprite command's +46 cleared as S3's 0x0608D874 does, in the standalone layout (`-DPD_DISC_LAYOUT` keeps the PD's `|= 0x4000` for the tests). The other copies of the routine are S3's C already; the PD's X026 copy (0x0607A168) is dead code. The X008/X017/X025 "window records' flag 0xC000 / 7" of the list read as words are 0x0007C000 where S3 has 0x00004000, after 0x00078000 and 0x0007A000: by their values VDP1 addresses, a third 8 KB buffer (X025 also 8 more, 0x000C0000-0x000CE000) *(unproven: their reader not traced)*; left the PD's |
| 36 | S3's Thanatos | CHOICES: entry 41 of `x014_effect_slot`'s table (0x0609B0D0 + 82) 0x0016 (EFFECT.BIN block 22, S3's) for the PD's 0x0045 (block 69) |
| 27, 28, 29, 30, 33, 35, 41 | S3's | **none needed**: all code, and the code is S3's C (27 `x014_place` 0x060892C8, 28 `x014_cam_choose` 0x0608DD08, 29 S3's particle functions 0x0608FEA4-0x0608FFD4 and their trigger in 0x060901BC, 30 the SD_30 tint in 0x060900F8, 33 `x014_floor_colours` 0x060930A4, 35 `x014_model_of_unit` 0x06098AC8, 41 X022's five `mov #2` where the PD has `movt`). 29 and 30 name S3's stages and map, which the PD's battles don't use; 33's gradient is the stage-less battles' floor, so the PD's own colours for its stages 4406-4409 (its PD-only 0x060930D4) don't apply |

The PD content in the Definitive (the catalog's `pd-content`, planned): the same choices per bank. 14, 16, 36 and the
"none needed" items hold as they are (the Definitive's X007, X014 and X032 are S3's C and data; the PD bank's battle
block will carry the PD's pairs, `bank_sound_pairs`). 1 and 7 need a test of the active bank where the Standalone has a
build constant: `bank_current() == BANK_PD` in 1ST's pump (with the layer loaded, `BANK_LAYER_READY`) and in X002's
carry-over. Not built: nothing of the Definitive's PD content exists yet.

**Proof (20 Nov 2026):** the switch-off builds are unchanged: 1ST (738 functions), X002 (89), X003 (84), X018 (13) and
the PD's X032 in the PD's layout (121) compiled before and after, section by section: identical; S1/S2/S3 builds don't
read the PD defines or CHOICES. On the image (`banks_build.py` every step `--scenario PD --switches ""`, copy
`sf3sync_banks_pdc`; no cartridge but the boot check's), artefacts `Work/pdstand/proof_2026-11-20`:
- `boot_check.py --scene 27`: PASS, scene 27 entry 1 after about 1,050 frames, as before.
- Difference 1, a **synthetic step, labelled**: at Mode Select with its music playing, 0xF6 and 150 frames later 0xF7
  put on 1ST's music queue directly (the game sends them only from the sound test). The original PD and the Standalone
  alike: the music decays to silence within about 120 frames (RMS per 30 frames ~1,000 -> 553 / 358 -> ... -> 17 / 11),
  the overlay word stays 0 (S3's code sets 1 and keeps the music at volume 1), and it is back at once after 0xF7.
- Difference 7 (the test save **synthetic, labelled**, as in 9.4): Mode Select -> Special Battle -> the file list
  ("Scen. 3 COMPLETE") -> the member selection. Flag bytes 0-0x1FF equal the save's but the force nibbles (bytes
  0-0x1D, which the member selection rewrites) and flag 0x162 (the carry-over's); bytes 0x180-0x1FF the save's (73 set;
  S3's import doesn't copy them); S3's battle-won flags 0x3D1-0x3F7: 39 set in the save, 39 still set (S3's clears all).
- 14 and 36: the relinked X007 holds the PD's 9 pairs at 0x0605D6D4, the relinked X014 0x0016 at 0x0609B122 (no
  combat scene runs yet: phase 3).

**22 Nov 2026 (round 19), differences 11 and 34 built** as switches on the scenario layer (`SCENARIO_BANKS.md` 16.2, 16.3):
`PD_WATER_SHADOW` (X005: the PD's map hides shadows on water too) and `PD_MODEL_CASES` (X014: the Fortress Gate's cases
S3's only, so Yasha keeps a shadow and falls; the PD's Dark Kraken, Kraken Leg and Arm raised by size). Both read the
active bank (`BANK_ACTIVE`), so the PD Standalone, which boots into bank 3, has them and S3 and S2 are unchanged.
Both are in the Definitive preset and are catalog bug fixes (`pd-water-shadow`, `pd-model-cases`).

### 9.6 Open PD items (20 Nov 2026)

- **The text of class 0x6B and the PD's scene names: done.** S3's numbering has scene 0's place name at 0x20A, which is
  where the class name of class 0x6B falls (message 0x19F + class); the PD inserted Jane's "Innovandal" there and moved
  its place names to 0x20B + scene (its X003's text code 23 at 0x06039BE6 and its X032 read 0x20B). The alignment had
  mapped the PD's names of scenes 0-13 to S3's 0x20A-0x217 and left scenes 14-29 out (S3's 0x218-0x234 are its own
  place names). Now the PD Standalone's text keeps the PD's own numbering for 0x20A-0x228 (`pd_base.TEXT_OWN`, over
  the alignment in `shared_strings`: both families) and the engine's C takes the PD's base with it: banks.h
  `BANK_PLACE_MSG` (0x20A; the PD build 0x20B) in X003's text code 23 (`x003_expand` 0x060398B4), X018's debug scene
  select and the PD's X032 (`SCENE_NAME_MSG`). Every class name (0x19F + class, about 15 sites) is then right with no
  change. The nine ported banks grew 112 bytes (largest 39,740, under 46,080; the port rerun, `Work/pdstand/port`: only
  the nine `_PT` files changed). Proof (`proof_2026-11-20/classname.png`, a **synthetic step, labelled**: the listed
  members' class byte set to 0x6B at the member selection): the status panel shows "Innovandal" (before: "Opening
  Movie"); the file list still shows "Scen. 3 COMPLETE". The Definitive's text is S3's numbering:
  class 0x6B there needs a message of its own (a class name past S3's 107 classes; with the Extended lists).
- **X044's X014 slots 134-144: no change needed.** The PD's X044 C calls S3's X014 functions of the same code at S3's
  addresses (0x06094184 ... 0x0609860C) and two of S3's variables (0x0609D1CC, 0x0609D210). In the relinked X014 all
  nine functions are pinned at their addresses (`Work/banks/new_opt_pd/relinked/X014.BIN.map`: "10 pinned"), because
  S3's own X044 C (still relinked, though the image takes the PD's) names the same addresses; the variables lie in X014's
  data after the code, which the relink keeps. If S3's X044 ever leaves the relink, these pins must come from the PD's
  X044 instead.
- **The viewer's black background (open).** The PD shows a green frame. What the code says: X044's frame task shows SGL
  screen 5 by the background switch (`s1st_09D0C(5, OPT_BACK)`, OPT_BACK from flag 0x15B, which X044's options and
  X1BTLPRE set or clear); X1KANSHO turns screen 5 on before X044 runs (`s1st_09D0C(5, 1)`) and calls X033's new game
  first. Two leads, not checked: what screen 5 holds and who loads it (the PD's own file, a PD-only name outside the
  image's directory, would come in as a placeholder: black), and X033's new game, where the PD sets the game-state bytes
  +0x101/+0x102 to 1 and S3's C to 3 (PD 0x060781EA; our X033 is S3's C over the PD's data). Next step: the viewer on
  both images, VDP2's screen registers and the VRAM the screen reads compared.

### 9.7 Phase 3: the PD's combat scenes (22 Nov 2026)

Goal: a Special Battle from Mode Select to its combat scenes and back, on the Standalone with no cartridge (the party from
a Definitive S3 save; section 9.4 reaches Special Battle 1 on the map).

**Built (22 Nov 2026, round 20):**
1. **EFFECT.BIN** (`tools/decomp/pd_effects.py`, called by `banks_build.py image_pd`): the PD's 72 blocks, byte for byte, in
   our engine's addresses. They are the same 32 KB blocks as S3's (loaded to 0x06048D00 by X014 `x014_effect_load`, slot x
   0x8000 of file 0xBF): 60 of the first 69 are S3's code but for the effect's own variables (the PD's link put them 16
   bytes lower, behind the file) and two words of the library's error path, 9 (2, 10, 27, 33, 44, 56, 60, 63, 65) have
   changed code, 69-71 are PD-only. The blocks name the engine at fixed addresses, and only two kinds of word differ from
   what our engine needs: every pool word or pointer in 1ST's range (0x06004000-0x0602A000; the PD's 1ST is S3's code
   shifted by 44 and 48 bytes from two places on, the 1ST recipe's segments in `data/pd_standalone/bases.json` give the
   map; 11,773 words in 72 blocks, 108 function targets compared with S3's 1ST at the mapped address: 104 same bytes, the
   other four are PD-changed 1ST code or data) and the library's two loads of MGCIRCLE.BIN by file id (PD 0x160, our
   directory order 0x19C; 144 words). X014's exports (0x06088000 + 12 k) and X013's are at the same place on both discs, so
   they need nothing. The blocks keep the PD's own layout, so the effect C (`decomp/s3/effect`, S3's code at S3's block
   layouts) is not built over them: no switch rebuilds an effect block in the PD Standalone (none of the PD's items asks).
2. **X014, the PD's combat content as `BANK_PD_COMBAT`** (banks.h, 1 in the PD Standalone's build only, every other build
   byte-identical by construction: the S1/S2/S3 code compiles to the same): difference 32 the stage choice: the PD's 11
   stage records and its pairs {battle number (game state +0x18), map} (PD 0x0609A110 and 0x0609A0A8) are written into the
   PD-made X014 at S3's table (0x06099EDC; `pd_base.pd_stage_table`), and `x014_stage_of` turns map 0x16A (the Special
   Battles') into the PD's map 0x1131-0x113A (battle 4401-4410) by the pairs behind the records (0x06099F9C), as the PD's
   0x0608FFC0 does; the 10 stage files X2ST401-410 are PD-only names, so they take the last 10 S3-only places the port
   doesn't use (`pd_base.stage_places`, ids 0x30B-0x313 and 0x316; `banks_build.stage_files` adds them to the image as
   `_PG01F0`-`_PG01F9`, out of the PD disc); difference 37: the casting waits (Darksol's up to 90 frames, spells 0x4A and
   0x4B none); difference 38: the effect table of 78 (spells 74-77 take blocks 70, 65, 33 and 71; in C, the table's room
   is S3's special table), `x014_const_74` 78, the model count 0x3C0, the staging row of spell 0x4C (240).
3. `emu/pd_combat_test.py`: a battle state played AI against AI (the party's units get +0x96), combat scenes counted by
   X014's model-load state machine, the image's own exception handlers (`crash_handlers.py`) watched, VDP1's command list
   of each combat scene checked in a saved state (commands, textured ones, a source outside VRAM or a zero size).

**X013, X002 and X014: the rest of the PD's combat content (22 Nov 2026, `BANK_PD_COMBAT`, differences 22, 23, 38, 39):**
- *Spell rows.* The spell data is X002's (0x0602F16C, 20 bytes a spell), not X013's: the PD has 77 spells, S3's table 74 rows
  with the weapon spells right behind it, so the PD-made X002 had no rows 74-76 (a cast read the weapon rows). `pd_base.py`
  CHOICES moves the PD's three rows (Demon Breath, Iom Beam, Poison Blow: PD 0x0602F7E4, 60 bytes) to 0x0602FF00, inside S3's
  169 scene rows (0x0602F7D0-0x06030260), which the PD bank doesn't use (its rows come from the bank file; the recipe filled them
  with 0), and `x002_spell_row` (export 39) returns them for 74-76 (S3's table by address for the rest, the PD's own rows 0-73
  are the made file's). There is no row 77: the PD's 78th effect-table entry (block 71) is only Demon Breath level 3's look.
- *Effect codes (difference 23).* The PD's table has 49 rows, S3's 45 (0x06087A58, packed against the descriptors behind it: no room).
  The four more are in `x013_fx_code` (X013's C): Confuse level 3 (0x0D, 2) 0x020E, Iom Beam (75) 0x034B, Poison Blow (76)
  0x0604, Demon Breath level 3 (74, 2) 0x024D; the PD's debug print of the code is left out.
- *Spell 76 (difference 23).* `x013_spell_hit` (PD 0x06084560) and `x013_spell_status` (PD 0x06085980) call the poison routine
  `x013_status_59(1)`: strong poison, 5 turns' worth, message 0x8ED, after each hit.
- *Barrier 15 (difference 22).* `x013_snapshot`: the PD's list for monsters (unit above 127): monster ids 0x49-0x4D, 0x7B-0x7F
  (the PD's Kraken and Dark Dragon, Iom, Zeon, Darksol), 0x91 and 0xA4 (0xA4 whatever flag 0 is). S3's 0xA2, 0xA6, 0xB9 and
  0xBB, which the PD's list dropped, are not in it here: with them Yasha (the PD's 0xB9) would be invulnerable at the barrier.
  *For the Definitive's PD content (a bank, S3's engine for the other scenarios) this is the user's to decide: see the report.*
- *The viewer's light (difference 39).* `x014_model_render`: while flag 0x14D is set (the PD's X044 sets it) the light vector is the
  fixed (0, 0xFFFF6667, 0xCCCC) instead of the caller's (PD 0x06095F38). The Fortress Gate out of the reaction list is
  `OPT_PD_MODEL_CASES` (`x014_fall_start`, the catalog item `pd-model-cases`, difference 34), a switch: the build in 9.7 uses
  `--switches ""`, so for that gate the Standalone's own template switches are what count.
- *Test* (`emu/pd_x013_test.py`, sh2emu from the Standalone's real state `proof_2026-11-20/sel.state`, the C built over S3's
  originals as the image's modules are, the PD-made X002's data overlaid): spell rows 0-76 (74-76 the PD's bytes), `x013_fx_code`
  over spells 0-79 x levels 0-3 against the PD's 49 rows (0 differ; the control build without the define against S3's 45),
  `x013_snapshot` over monster ids 0-255 (SYNTHETIC records: the PD's list exactly; the control build S3's), `x013_spell_hit`
  for 76 (poison commands 59 and message 0x8ED after the damage; none for 75 or in the control build), and the spells of the PD's
  bosses (Dark Dragon 0x4A L3, Iom 0x4A L2 and 0x4B, Zeon 0x25 L2 and 0x4C, Darksol 0x25 L2, 0x03 L4 and 0x0D L3: every one has a
  row with data at its level and an effect code inside the 78): all PASS. Darksol's own spells in the PD's monster table are
  Freeze-class 0x25, 0x03 and Confuse level 3, not 74-77: Dark Dragon, Iom and Zeon cast those. The S3 builds are byte for byte
  the earlier ones (both modules rebuilt from HEAD's C against the new C with the define off: identical). The light (39) is
  built but not run.

**Not yet tested on an image (22 Nov 2026):** `pdc_img` (the first image job) failed in the `banks` step: `import pd_base` and
`import pd_effects` in banks_build.py ran under `python -I`, which doesn't put the script's folder on the path (fixed:
`sys.path.insert(0, HERE)` in `stage_files` and before `pd_effects`). The job `pdx13_img` (`Work/tmp/pdx013/build_pdx13.sh`:
`pd_base.py make` rerun, then banks_build copy, layer, new modules, relink, new PD, banks, image, each `--scenario PD --switches
""`; `tools/builder/build.py definitive-pd` has no recipe yet, so it can't be used) is queued. When it is done: reach Special
Battle 1 as in 9.4 (`Work/pdstand/proof_2026-11-20/import_proof.sh` to the member selection, then cancel and Yes), save the
battle's state, then `python -I emu/pd_combat_test.py "Work/banks/images/pd/SF3 Definitive Standalone PD.cue" STATE OUT` for two
Special Battles (states of battle 1 and e.g. 4: the stage records differ), and read the result: combat scenes, faults, VDP1 lines,
the end screenshot.

**The names of the PD's spells 74-76 (22 Nov 2026, `BANK_PD_COMBAT`).** A spell's name is message 0x4D2 + spell, and S3's
0x51C-0x51E there are the first items' names (the PD's own text has 77 names from 0x3C0, its items from 0x40D), so a cast of
Demon Breath, Iom Beam or Poison Blow showed an item's name. Now:
- *The text.* `port_scenes.py` (SOURCES['PD'] `spell_names`) puts the PD's three names (its messages 0x40A-0x40C, ids
  1034-1036, from each bank's own copy: the player's disc, translated or not) into every PD bank at S3's **0x2D1-0x2D3**:
  S3's debug labels of its scenes 30-32 (X018's debug scene select, 0x2B3 + scene), which have no PD counterpart (empty in
  the Standalone's text: `shared_text.json`), which the PD's 30 scenes never reach and no other code reads. The same in the
  port without `--standalone` (S3's labels BTL327-BTL329 there), so the Definitive's PD bank can carry them at the same ids.
  The nine `_PT` banks grow 16-32 bytes (largest 39,772); nothing else in the port's output changes.
- *The lookups.* banks.h `bank_spell_msg(sp)`: with `BANK_PD_COMBAT`, spells 74-76 are `BANK_PD_SPELL_MSG` (0x2D1) + spell - 74,
  else 0x4D2 + spell; inline, used by X013's `x013_cast_message` (0x06083CAC: the banner, command 39, which is how all three
  are cast: their rows' byte 3 is 1) and X003's text code 21 (`x003_expand` 0x060398B4: the spell in a message, the cast of a
  byte-3-0 spell and level-up lines). The other sites (X008's panel, X011/X021's magic menus, X017's lists, X032) show
  members' spells or only byte-3-0 ones, and no PD class or item has 74-76 (ENGINE_NOTES, the PD section); the same holds
  for the descriptions (0x35C + spell, the items' 0x3A6 + item behind them), left as they are. Switch off: the
  35 packed modules equal HEAD's (the night's `ident` build, by SHA-1); with the define `x013_cast_message` is 108 bytes
  (84) and `x003_expand` 612 (592), room the PD build's relink has (X013 2,470 bytes free, X003 3,112). In the Definitive
  the test becomes the active bank's, as `BANK_PD_COMBAT`'s.
- *Found on the way: X019's monster rows.* The PD-made X019 had 11 rows wrong (0x7B-0x7F, 0x8C-0x8F, 0x91, 0x92: Iom,
  Zeon, Darksol and others): the derived recipe's alignment took them from look-alike bytes of other rows, so those monsters
  had S3's stats and no spells (Special Battle 8's Iom: none at record +0x24). The table has the same place and size on both
  discs; `pd_base.py` CHOICES now moves rows 0x7B-0x92 from the PD's own place (all 212 rows the PD's).
- *Proof* (23 Nov 2026, `Work/pdstand/proof_2026-11-23`, README): the image built by 9.7's steps (`Work/tmp/pdnames/
  build_pdnames.sh`, every banks_build folder its own), no cartridge, from power-on to the member selection with the
  labelled synthetic save of 9.4, then the hub's Yes. **SYNTHETIC step, labelled:** the hub's scene 4 replaced by 11 or 12
  the frame it is written, so Special Battle 8 (Iom 0x7B, 0x7C, 0x7D) or 9 (Zeon 0x7E) loads instead of the first.
  `emu/pd_combat_test.py --spells` (AI against AI) reads, per combat scene, X013's script (its banner command and message)
  and the banner's text from X003's code buffer (0x0603C660) the frame X014's banner flag (0x06099E60) rises: 0x7C casts
  Demon Breath seven times in 30,000 frames, message **0x2D1**, drawn "Demon Breath"; the party's Spark (row byte 3 = 0)
  goes through text code 21: message 0x89E, drawn "Spark L4". Iom and Zeon never leave their cells (slot flag 0x0002) and
  the AI party never reached them, so a **second SYNTHETIC step, labelled:** the two party units' cells (record +0x7C /
  +0x7E) put within their range 1-3 at the battles' start: Iom casts Iom Beam, message **0x2D2**, drawn "Iom Beam"; Zeon
  casts Poison Blow, message **0x2D3**, drawn "Poison Blow". No fault in any run. (The first image job showed none of this:
  with X019's wrong rows Iom and 0x7C/0x7D had no spells.)

**Left (phase 3):**
- The Definitive's PD content: spell rows 74-76, their names (`bank_spell_msg`) and the PD's barrier list (S3's 162, 166, 185,
  187 against the PD's own 0xB9 = Yasha) by the active bank, as `BANK_PD_COMBAT` becomes a test of it.
- The PD's own colours for its stages 4406-4409 (difference 33: S3's, decided).
- A switch that rebuilds an effect block (S3's code at S3's layout) is not built for the PD (the 9 changed blocks' code is
  the PD's; building C over the other 60 needs the 16-byte variable shift re-pointed, `effects.py` over PD-made originals).
- In the Definitive (PD content as a bank): the PD's stage records, pairs and effect blocks need a place in the bank file
  (they are in X014's data and EFFECT.BIN here); `BANK_PD_COMBAT` becomes a test of the active bank.

**The Special Battles' combat stage (3 Dec 2026, branch pd-special-stage; PC Native's report: "the wrong combat background").** Two
numbers in `x014_stage_of`'s lookup did not match the Standalone's: (1) the test `map == 0x16A` is the PD's file id of PD_MAP.MPD,
but the Standalone's scene rows X1BTLP01-10 name the port's copy `_PM016A.MPD`, a file in an S3-only place (id 0x227 on the
3 Dec build; game state +0x1A), so the pairs were never read: the build now gives the image's id in the flags (`BANK_PD_STAGE_MAP`,
banks.h, default 0x16A; banks_build.py `pd_stage_map` from `standalone_plan`); (2) the PD's pairs {battle number, map} name its
battles 0x79-0x7F and 0x23-0x25, but the port moves the PD's 0x79-0x7B to 0x26-0x28 (port_scenes.py SOURCES['PD'] `battle_ids`:
they are S1's second visits too, and the ids key the won flags), so the scene rows give game state +0x18 = 0x26 for Special Battle 1:
`pd_base.PD_BATTLE_MOVES` converts the pairs when the PD-made X014 is made. Without either, every Special Battle took record 0 (the
default: stage file S3's 0x298, BTLENKEI entry 8). `tools/decomp/test_pd_stage.py` checks both against the port;
`emu/pd_stage_test.py` measures the record chosen and the combat scene's VDP2 on any image or the original PD disc.

### 9.8 `PD_START_PROMOTED`: the new game at the second promotion (22 Nov 2026, round 20)

The user (difference 43 follow-up): "Use the default promotion path / Jane level 10 also / As a switch". `OPT_PD_START_PROMOTED`
(options.h; X033 `x033_new_game`, 0x0607807C): in the Premium Disc's scenario (`BANK_ACTIVE == BANK_PD`) each start row (the
table at 0x0607D4E6 in S3's layout, 0x0607D734 in the PD's own file; 32 bytes: +0 id, +1 class, +2 level) is applied with the
character's second-promotion class and level 10 instead of its own class and level. The class is the character's first class
row (`CLASS_ROWS`, 123 bytes each, +0 character, +1 class) at 0x48 or more: the PD has exactly one a character (checked over
the 142 rows), and it is the `promotions.csv` row of the character's `to_class` for all 60: this is the default path (no special
item). The stats, spells and weapon skills come from the class's own rows through `x033_set_class` and `x033_set_level`, as for
any start row (a Champion at level 10: HP 90, attack 43). The catalog item is one of Core's unlocked quality-of-life items (`pd-start-promoted`, applies to the Premium Disc), so it is on by
default in the PD Standalone and in the Definitive's PD content (a standalone is its campaign's items, `catalog.py` standalone_problems); S3
and the other banks run the old rows.

The rows the switch gives (the Standalone's table has 60 rows since 22 Nov 2026; Jane's was not in it, below):

| id | character | table now (class, level) | with the switch |
|---|---|---|---|
| 0 | Synbios | Hero (0x20) 15 | Champion (0x48) 10 |
| 1 | Dantares | Cavalier (0x21) 15 | Paladin (0x49) 10 |
| 2 | Masqurin | Wizard (0x24) 15 | High Wizard (0x4a) 10 |
| 3 | Grace | Cleric (0x23) 15 | Bishop (0x4b) 10 |
| 4 | Hayward | Archer (0x05) 10 | Bow Master (0x4c) 10 |
| 5 | Obright | Gladiator (0x22) 15 | Baron (0x4d) 10 |
| 6 | Irene | Monk (0x06) 10 | Fist Master (0x4e) 10 |
| 7 | Julian | Hero (0x20) 5 | Champion (0x48) 10 |
| 8 | Cybel | Cavalier (0x21) 15 | Paladin (0x49) 10 |
| 9 | Eldar | Birdknight (0x27) 15 | Wing Lord (0x4f) 10 |
| 10 | Kahn | Master Monk (0x26) 15 | Saint (0x50) 10 |
| 11 | Noon | Wizard (0x24) 15 | High Wizard (0x4a) 10 |
| 12 | Justin | Bow Knight (0x28) 15 | Buster Knight (0x51) 10 |
| 13 | Horst | Gladiator (0x22) 15 | Baron (0x4d) 10 |
| 14 | Penn | Penguin (0x09) 10 | Emperor (0x52) 10 |
| 15 | Ratchet | Steam Knight (0x2a) 15 | Steam Baron (0x53) 10 |
| 16 | Frank | Wolf Baron (0x2b) 15 | Berserker (0x54) 10 |
| 17 | Hagane | Ninja (0x2c) 15 | Master Ninja (0x55) 10 |
| 18 | Murasame | Ninja (0x2c) 15 | Master Ninja (0x55) 10 |
| 19 | Fynnding | Birdknight (0x27) 15 | Wing Lord (0x4f) 10 |
| 20 | Medion | Hero (0x20) 17 | Champion (0x48) 10 |
| 21 | Campbell | Cavalier (0x21) 17 | Paladin (0x49) 10 |
| 22 | Syntesis | Wizard (0x24) 17 | High Wizard (0x4a) 10 |
| 23 | Uryudo | Cleric (0x23) 17 | Bishop (0x4b) 10 |
| 24 | Waltz | Ranger (0x08) 10 | Buster Knight (0x51) 10 |
| 25 | Rock | Warrior (0x02) 10 | Baron (0x4d) 10 |
| 26 | Bernard | Archer (0x05) 10 | Bow Master (0x4c) 10 |
| 27 | Zero | Birdknight (0x27) 17 | Wing Lord (0x4f) 10 |
| 28 | Hazuki | Kunoichi (0x0d) 10 | Master Ninja (0x55) 10 |
| 29 | David | Striker (0x2e) 17 | Commando (0x56) 10 |
| 30 | Hedva | Shaman (0x0f) 10 | Sorceress (0x57) 10 |
| 31 | Gracia | Godchild (0x34) 5 | Innovator (0x58) 10 |
| 32 | Donhort | Cavalier (0x21) 5 | Paladin (0x49) 10 |
| 33 | Hera | Master Monk (0x26) 17 | Saint (0x50) 10 |
| 34 | Robby | Mecha Soldier (0x30) 17 | Mecha God (0x59) 10 |
| 35 | Arthur | Cavalier (0x21) 17 | Magic Knight (0x5a) 10 |
| 36 | Garosh | Sniper (0x25) 17 | Bow Master (0x4c) 10 |
| 37 | Jade | Gunner (0x31) 17 | Buster (0x5b) 10 |
| 38 | Penko | Penguin (0x12) 10 | Queen (0x5c) 10 |
| 39 | Pappets | Beast Tamer (0x33) 17 | Beast Master (0x5d) 10 |
| 40 | Kate | Sniper (0x25) 5 | Bow Master (0x4c) 10 |
| 41 | Rogan | Commander (0x35) 1 | General (0x5e) 10 |
| 42 | Edmund | Commander (0x35) 5 | General (0x5e) 10 |
| 43 | Isabella | Princess (0x36) 7 | Light Princess (0x5f) 10 |
| 44 | Brigit | Wizard (0x24) 7 | High Wizard (0x4a) 10 |
| 45 | Cyclops | Dragonman (0x37) 8 | Dragon Master (0x60) 10 |
| 46 | Rollie | Unicorn (0x38) 9 | Unicorn Queen (0x61) 10 |
| 47 | Thousand | White Dragon (0x39) 9 | Sacred Dragon (0x62) 10 |
| 48 | Leon | Lion Warrior (0x3a) 10 | Lion King (0x63) 10 |
| 49 | Honesty | Pegasus Knight (0x3b) 11 | Pegasus Lord (0x64) 10 |
| 50 | Produn | Commander (0x35) 13 | General (0x5e) 10 |
| 51 | Harold | Gunner (0x31) 13 | Buster (0x5b) 10 |
| 52 | Pendolf | Scholar (0x3c) 15 | Professor (0x65) 10 |
| 53 | Spiriel | Commander (0x35) 16 | General (0x5e) 10 |
| 54 | Jubei | Samurai (0x3d) 18 | Taisho (0x66) 10 |
| 55 | Primula | Fairy (0x3e) 19 | Light Fairy (0x67) 10 |
| 56 | Marky | Witch (0x3f) 21 | Enchantress (0x68) 10 |
| 57 | Turk | Ogre Rider (0x40) 23 | Mad Rider (0x69) 10 |
| 58 | Unoma | Master (0x41) 20 | Hermit (0x6a) 10 |
| 59 | Jane | Innovandal (0x6b) 14 (the PD's own row; in the Standalone's X033 since 22 Nov 2026, see below) | Innovandal (0x6b) 10 |

**Do the start rows matter after the import?** Only a little. The Special Battles' party comes from a Definitive save
(`x002_carry_over`, export 32, `BANK_PD_IMPORT`): it copies characters 0-58 whole (59 x 0xB0 bytes), so every row of 0-58
is replaced by the save's record and the switch has no effect on a Special Battle's party. What stays the new game's is
character 59, Jane, which the import does not copy, and any character the new game's other users take as it is: X1KANSHO
(the polygon character viewer) and X1BTLPRE call X033's new game before they run. The PD's X033 has a second export, the
372 bytes at 0x0607905C: it sets one character's name (message 0x13A + id) and applies that character's start row (the same
loop body as the new game's). No file of the PD holds a pool word for its slot (searched in the 1ST and all `.BIN` files of
`Work/PD`), so nothing calls it as far as the files say; our X033 does not carry it.

**Finding (22 Nov 2026), and the fix: Jane had no start row and no class row in the Standalone's X033, X031 or X046.** The PD's
X033 has 60 start rows and 143 class rows (Jane's is the last of each: a 123-byte row for class 0x6B, a 32-byte start row), and
`bases.json` copied S3's 59 and 142 only, so the base files made from the PD (`pd_base.py`) held neither. *In play:* Jane
joins in the PD's X1BTLPRE (the Special Battles' preparation, `x1btlpre.c` 0x0605E9E2): X002's new game (export 10, which runs
X033 export 0 over the 60 records), then, when story flag 0xCF0 is set and 0xCF1 clear (the imported save's flags, bytes 0-0x1FF,
are copied whole), `x002_force_join(59)`. The import copies characters 0-58 only, so her record is the new game's. With no
row the new game wrote her name and nothing else: `emu/pd_start_test.py`'s control case (the table without her rows) leaves record 59
at class 0, level 0, HP 0 in both switch states, and `x033_set_class` answers -1 for a class with no row, `x033_level_up` and
`x033_promotion` do nothing when the row is missing (`if (!w) goto done`): a unit with no class, level or HP in the party. So
this is a bug of the Standalone as built, independent of the switch (a PD new game gives her class 0x6B, level 14, the Thunder Wand
0x12B and 0x69, spell 0x3D). Her rows were not in the way of anything else: S3's layout has the room for exactly one more of each
table (ENGINE_NOTES "Stats rows": 123 zero bytes after the class rows' -1, 32 after the start rows' -1 with the file's end 2 bytes
further), so **the result blocks do not move and the layer's bank file is not touched**: `pd_base.py` CHOICES copy the PD's two rows
into that room and write the -1 after them, in all three copies of the class rows (X033 0x0607D46A and the start row at 0x0607DC46,
X031 0x06051C2E, X046 0x0604790A; the files stay S3's size). The other scenarios' builds start from S3's own files and are unchanged.
With the rows, the switch needs no code: her class row is her only one (0x6B, at 0x48 or more), so the new game gives her class 0x6B
at level 10 instead of 14 (HP 86 -> 78 in the test). Her tiers before 0x6B have no rows on either disc (CLASSES.md), so "her second
promotion" is the class she has. *Not covered:* the Definitive's PD content (bank 3 on S3's engine, S3's X033/X031 without her rows
and the bank's 59 start rows): the same hole. **Where her rows go there (22 Nov 2026):** not the layer or its bank file (the layer has 80 bytes left; the bank file holds no character data): the PD bank's own X033 and X031 builds in its swap list, which is how S1's and S2's start rows already reach X033 (SCENARIO_BANKS 3.2). S3's own files stay as they are, so bank 0 does not change. `pd_base.bank_tables(name, s3, base)` makes each build: S3's file with the PD base's bytes from the class rows (X033 0x06079030, X031 file offset 0xFF4, 0x3C earlier than X033's 0x1030) to the end, i.e. 143 class rows with Jane's, the 60 start rows, the -1s (23,656 and 23,596 bytes, 94 and 84 bytes differ from S3's; `pd_base.py banktables --out DIR`). X033 serves the new game, X031 the in-combat level-up and promotion (without her class row `x033_level_up` does nothing for her). X046 is a debug module the Definitive does not swap. *Not built into an image:* the Definitive's PD bank does not exist yet (no `_PDX033` entries, no swap list for bank 3), so the swap pairs wait for the `pd-content` bank file; two files of 23 KB each on the disc. *Proof* (`emu/pd_start_test.py`, its `definitive()`; sh2emu with the real X002/X003 of a state, X033 export 0 from the built module, bank byte planted): bank 3 with the swapped build gives Jane class 0x6B, level 14 switch off / 10 switch on, HP 86 / 78, and all 60 rows as the Standalone; bank 3 with S3's own X033 leaves her record blank (class, level, HP none: the hole); bank 0 with S3's own X033 gives identical records off and on, hers untouched; the swapped X031's 143 class rows equal X033's, row 142 = (59, 0x6B).

## 10. Questions for the user (17 Nov 2026)

Answers of 20 Nov 2026 (accept original S3 saves if no downside; the PD engine differences): `docs/DECISIONS.md`,
"Saves" and "Premium Disc engine differences".

1. **A mark for Definitive saves.** "Only Definitive Saves" can't be enforced against original saves yet: a Definitive S3
   save is byte for byte what the original S3 disc writes (S3's layout and version word, the 14 Nov decision, and S3's
   file name), and the PD Standalone's own saves are what the original PD writes. To keep original saves out, the
   Definitive editions' saves need a mark, which changes what the Definitive S1/S2/S3 builds write. Which: (a) a mark
   in a game-state byte the original game never reads (the original discs still read the file), (b) a version word of
   their own (the plan in `SAVE_FORMAT.md` 4; the original discs then list the file as unknown), (c) a mark outside the
   game data (the backup directory's comment), or (d) let the PD Standalone take original saves too? The hook is in
   place (`DEF_SAVE_MARK`, decomp/pd/x032.c).
2. **The Special Battle's own saves keep the PD's name SF3_PREM_nn** (section 9.3: the PD keeps them apart from S3's
   files by name only). Keep that, or another name?
3. The PD's engine differences that aren't fixes: `Work/analysis/pd_engine_differences_2026-11-17.md` (49 items, for
   the next round of questions; answer 6).
