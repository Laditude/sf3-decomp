# What the fan translation changes on the discs (12 Nov 2026)

The project's base is the raw original discs (`docs/STRUCTURE.md` §9, 12 Nov 2026): x5lib tags **S1US** (the US
Scenario 1), **S2JP**, **S3JP** and **PDJP**. The images the project had used as "S1/S2/S3/PD" until then
(x5lib.DISCS 'S1' MK-81383_V1.001, 'S2' GS-9188_V2.000, 'S3' GS-9203_V1.001, 'PD' 6106979_V1.000) are the fan
translation's patched discs. This file says what the translation changes and where, so that the builder can take
those changes from the player's own translation patch at build time. It describes the changes; nothing of the
translation (text, art, code) is in the repository.

Found by a whole-disc comparison, file by file (scratch `Work/tmp/main/cmpall.py`; per-module disassembly diffs
`Work/tmp/main/orig/difmods.py`, other discs' functions mapped to S3's C by `twinmap.py`).

## 1. What differs

| Disc (translated vs original) | Code | Text | Art |
|---|---|---|---|
| S3 vs S3JP | X003, X011, X017, X032 | 75 X5 banks | 110 CHR sprite sheets (`Work/analysis/translation_sprites.md`) |
| S2 vs S2JP | X003, X011, X017, X032 | 85 X5 banks | none |
| PD vs PDJP | X003, X011, X017, X032, X044, the scene file X1SEWIN | 9 X5 banks | none |
| S1 vs S1US | X003, X017, X032 | 82 X5 banks | none |

Everything else (1ST, the other modules, every other scene file, EFFECT.BIN, the sound files, maps, models) is byte
for byte the same. The X5 banks and CHR sheets change size, so every file after them on the disc sits at another
sector: a save state of a translated image doesn't run on the original image (the file system's directory is cached
in RAM) and the other way round.

**Every code change is in place**: no code added, no function moved, no file grown. The changes are constants (an
immediate operand, a literal-pool word, a table entry) and, in two places, a few instructions re-ordered within a
function to use another constant. So the decomp's C at the original's values plus a short list of values per disc
describes the translation's engine completely.

## 2. Scenario 3 (S3JP -> translation)

Addresses are S3's (the C's `ORIG()` addresses); the C now has the original's values (§5).

| Module, function | Where | Original | Translation | What it is |
|---|---|---|---|---|
| X003 0x060398B4 `x003_expand` | 0x06039BA6, 0x06039BAE (immediates of two `x003_name_cat` calls) | unit 20's name 1 character, unit 0's 2 | 2 and 3 | control code 26: a word made from the first characters of three characters' names (units 7, 20, 0; unit 7's 2 unchanged). Used in about 40 story messages (X5 banks Z_AS, BARRIE, DLMA_J, BTL92, LEMON, scratch `code26.py`) |
| X011 0x0606A29C `x011_readout` | 0x0606A3AC | the level printed with 2 digits | 3 digits | the battle's unit window (a side's name, class, level, HP/MP): the level's digit count after "L" |
| X017 0x06088CB4 `x017_list_draw` | 0x060892A4, 0x060892B0 (immediates), pool words 0x06089358-0x0608935C | headings at x 80, 114, 0x95, 0xD7, 0xFB | 84, 121, 0x9E, 0xE8, 0x10D | the member list's third page: the column headings (messages 0x81, 0x82, 0x9F, 0xA0, 0xA1; 0xA2 at 0xC3 unchanged) |
| same | 0x0608940A (immediate), pool words 0x060894A0, 0x060894A4, 0x060894A8 | values at x 116, 0xA3, 0xB7, 0xD9 | 119, 0x9C, 0xC1, 0xE6 | the same page's numbers (record +0x86, +0x87, +0x89, +0x88; +0x85 at 82 and +0x95 at 0xEC unchanged) |
| X017 0x0608B570 `x017_page_part` (part 4) | 0x0608B942-0x0608B95F: `add #12` -> `#13`, the branch and its delay slot re-ordered, `mov #-2` -> `#-3`, `add #-11` added in place of a `nop` | each tab at x += 12 + width, drawn at (x, -2) | x += 13 + width, drawn at (x - 11, -3) | the status page's four tabs (messages 0x99-0x9C): spacing and position (the US Scenario 1's own X017 already has the "x - 11" form, with 11) |
| X017 0x0608BED8 `x017_page_friends` | 0x0608C330, 0x0608C376 | y 0 | y -1 | the friendship page's two texts (0x185 + level, 0x18A) one pixel up |
| X017 0x0608C810 `x017_page_desc` | 0x0608C958 | y 0 | y -1 | the description page's line (0xD8 + a status, 0x35C + a spell, 0x3A6 + an item) one pixel up |
| X032 0x0608B948 `x032_fm_detail` | 0x0608B9BA, 0x0608B9DC | "Lv" at x 72, the level at 88 | 88, 104 | the file menu's details of a Scenario 1 save (version 0xF310): "Lv" and the level 16 pixels further right (S2's and S3's saves unchanged) |

## 3. Scenario 2, the Premium Disc, Scenario 1

**S2 (vs S2JP)**: the same changes as S3's in the same functions (S2's addresses: X003 0x0603935F, X011 0x0606A3B1,
X017 0x060892A1-0x0608C941, the same values), except X032: S2's `fm_detail` (0x0608B78C) moves "Lv" and the level
from x 48 / 64 to 88 / 104 for all three versions it shows (0xF310, 0xF321, 0xF331; 0x0608B7FE, 0x0608B820,
0x0608B864, 0x0608B886, 0x0608B8D0, 0x0608B8F2).

**PD (vs PDJP)**: X003, X011, X017 the same changes as S3's at the same addresses (X017 8 bytes further:
0x060892AD-0x0608C961); X032's `fm_detail` (0x0608B9D0) the S1 save's "Lv" and level 72 / 88 -> 88 / 104 as S3's.
And two of its own:
- **X044** (the PD's own X044, not S3's model viewer: a list of 181 ids, 0x00nn and 0x20nn, in 11 groups by name):
  the id table (0x0607A914-0x0607AA7F; the first group's 3 unchanged) re-sorted and the 11 group pointers (0x0607AA80) and counts (0x0607AAAC)
  re-grouped (original 3, 21, 30, 29, 17, 4, 52, 11, 1, 11, 2: the Japanese syllabary rows; translation 3, 25, 23, 19,
  17, 17, 16, 12, 14, 16, 19: by English initials); the list window wider (X003 export 2's arguments 58 -> 64 and
  96 -> 108 in 0x060789C8 and 0x06078D9C, the cursor's 96 -> 108) and three position words (0x0607896A 0xA0 -> 0xAC,
  0x06078F06 0xAE -> 0x74, 0x06078F08 0xCF -> 0xBE).
- **X1SEWIN** (the sound test scene): the two ASCII labels of `f_0605E9E4`'s rows (the original's at 0x0605E9D0 and
  0x0605E9D8, after `f_0605E778`'s literal pool 0x0605E9AE-0x0605E9CF) replaced by longer labels placed at
  0x0605E9AE, where the pool was; the pool moves after them (0x0605E9C4-0x0605E9E3; `f_0605E778`'s 13 pool loads
  re-aimed), and the two pointers to the labels (0x0605EB24, 0x0605EB2C) changed.

**S1 (vs the US disc S1US)**: not the Japanese text: the translation replaces the US script, with a font of its own.
- X003 0x06036830 (the glyph printer) and 0x06037420 (the width measure): a glyph record 30 -> 26 bytes (`mov #30`
  -> `#26`, the width word then 12 rows instead of 14) and the extra pixel after each glyph dropped (`add #1` ->
  `add #0`); 0x06038794 (the glyph expander): 14 -> 12 rows. x003_open's and x003_open2's message-table pointer
  (0x00200018 -> 0x00200024) and the two Huffman readers' tree pointer (0x0020000C -> 0x00200018): the bank header
  of S2/S3's layout (three more header words), which the translation's S1 banks use.
- X017 0x0608B61C (the status page's tabs, the US form "x += 11 + width, drawn at x - 11"): 11 -> 13.
- X032 0x0608B6F4 (`fm_detail`): x 90 -> 96; 0x0608B894 (the file rows): 56 -> 60 and 49 -> 54.

None of S1's, S2's or the PD's modules is decompiled (the decomp is S3's engine; their scenes run on it), so no C
depends on these; their data tables are re-extracted from the originals (`docs/DATA_TABLES.md`).

## 4. Text and art

- **X5 banks**: the translation's English text and, for S1, its own font (S2's and S3's banks carry their font
  too: the translation's banks change it with the text). The tools read text through the translated images
  (`x5lib.DISCS` 'S1'/'S2'/'S3'/'PD') only for viewing (the screenplay workbooks, name labels in the data tables);
  values and code come from the originals (`docs/DATA_TABLES.md` "Which disc").
- **CHR sheets (S3, 110)**: pictures with text in them (`Work/analysis/translation_sprites.md`).

## 5. In the decomp and the builder

- **The C is the original's.** Since 12 Nov 2026 `decomp/s3/x003.c`, `x011.c`, `x017.c`, `x032.c` and
  `decomp/pd/scenes/x1sewin.c` have the original discs' values; the hybrids are built from S3JP's modules
  (`Work/S3/*.BIN`) and PDJP's X1SEWIN. Tested on states of the original S3 disc (decomp/README.md, the four rows).
- **The translation's engine values are the player's.** With the translation chosen, the builder takes the changed
  constants from the player's translated module at build time. The sites are the table above: an immediate
  (the instruction's low byte), a pool word, a table. Two sites are more than a constant: X017 `x017_page_part`'s
  tabs (the translation's form "x += 13 + w, at (x - 11, -3)" is a re-ordered instruction sequence) and PD X1SEWIN's
  labels (moved strings and pool). **Decided 27 Nov 2026 (the user, DECISIONS "Builder": (a), from the player's
  translated discs at build time) and built:** `data/translation/sites.json` lists every site (id, module, kind, file
  offset per disc, the original value there; our description of where, none of the translation's values), the C reads
  each as `TRV(SITE_ID)` (`decomp/include/transl_values.h`, generated by `tools/builder/transl_values.py header`: 19
  sites in X003, X011, X017, X032), and the builder (`recipes.with_translation_values`) reads the sites from the player's
  translated S3 module files (else S2, PD, S1 for the sites they have), writes `transl_values_gen.h` (a `#define
  TRV_<ID> value` for each value that differs) into a folder of the build and gives every compile that folder through
  `CPATH`. Without a translated disc no file exists and the header's defaults (the original's values) apply, so those
  builds stay byte-identical. X017 `x017_page_part`'s re-ordered tabs are three values (`X017_TAB_ADV` 12/13,
  `X017_TAB_Y` -2/-3, `X017_TAB_XOFS` 0/-11: the C is `x += ADV + w; text_at(.., x + XOFS, Y)`, the compiler lays out its
  own instructions). Left out: PD X1SEWIN's labels and PD X044's lists (strings and tables, not constants;
  OPEN_ISSUES), S1's own font and file-menu positions (S1's code form; no constant in our C). `tools/builder/test_transl_values.py`
  checks the sites against the original and translated discs.
  Under OPT_SAVE_UNIFIED S3's X032 uses its own measured `FM_LV_X` 109 for the file menu's "Lv" (not the translation's 88).
  **The translation linked as its patch folder only (27 Nov 2026, the user's decision in DECISIONS: our own values; OPEN_ISSUES O158):**
  each site in sites.json also has `english`, our own English layout value (what the translated S3, S2 and PD modules hold, the
  same in all three; S1 only X017_TAB_ADV 13). `transl_values.extract(..., patch=True)` takes it for every site no translated disc
  image gave, and `recipes.with_translation_values` passes `patch=True` when the patch folder (the settings', else the default
  `Patches` folder) is linked (`discs.patch_folder` state ok); a translated image's own value always wins. The build log says
  "from the translation's patch folder (this builder's own English layout values)".
- **Our options and catalog items at the same places** (a build with the translation and one of these must merge
  both changes):

| Item (`tools/builder/catalog/...`) or option | Module, function | Same place as |
|---|---|---|
| `tweaks/show-high-hp` (planned) | X011 `x011_readout` ("???" above 599) | the readout's level digits (same function) |
| `quality-of-life/enemy-status`, `difficulty-mods/hidden-stats` (planned) | X017 (a monster's status page, the summary) | the status page's tabs and description texts |
| `quality-of-life/resistance-icons`, `sprite-portraits` (planned) | X017 status pages | the status page's parts |
| `developer/debug-menu` (planned) | X003's debug menu (0x0603ACC8), X018 | X003 (other functions) |
| option `SCENARIO_BANKS` (`include/options.h`) | X003 `x003_open`, X011, X017 `x017_page_desc` (BANK_ITEM_DESC_MSG), X032 | X017's description page (the same call: y 0 / -1) |
| `text-and-art/english-translation-sc1`, `-sc2-pd` | the X5 banks and the engine values above | this file |
| `text-and-art/english-artwork-sc1-sc3`, `-pd` | the CHR sheets | `Work/analysis/translation_sprites.md` |

### SF3PC's constraint (27 Nov 2026, request 38)

SF3PC builds its program once and the player's translation arrives at install time, so under PLATFORM_PC the C must read
these values at run time from a small table (variables or an array the PC fills from the install before the game starts;
the original's value the default when no translation is linked). One format for both: a list of (site id, value) that is
a generated header for the Saturn builder and a data file for the PC installer. The §5 overlaps (enemy-status,
show-high-hp, the X017 description page) are runtime switches on PC. Send SF3PC the format before building.

## 6. English files from an original disc and the Patches folder (9 Dec 2026)

`tools/disc/patch_view.py` replays what the patcher does to a disc, for the two items that are the translation's text and code
(English Translation Sc1; English Translation Sc2-PD), on the player's own original: per file a whole-file replacement or a
`.DFR` (`OFFSET,OLD,NEW` hex lines, `;` comments), the folders of the disc's product code (sector 0 of the disc, 0x20) and of its version
(V1.003 / V2.000 / V1.005), every edit's old bytes checked (a mismatch stops, naming the file). The result is an installed disc
folder (`tools/disc/iso.py` FolderIso). `x5lib.py` makes it the translated entry (`DISCS['S2']`) of an original given in `SF3_DISCS`
when `SF3_PATCH_FOLDER` is set (the builder's jobs set it from the linked folder), `DISCS['S2JP']` staying the disc itself.
Callable as `make_folder(original, patches, tag, out)` / `view_for(source, patches, root)` (no side effect on import).

**The proof** (`python -I tools/disc/patch_view.py prove`; job tpf1_prove*): the folder made from S1US, S2JP, S3JP and PDJP has every
file byte-identical to the project's translated images S1, S2, S3, PD: 1191, 1277, 1183, 817 files compared, 0 differ. What differs
is the disc header (data track sectors 0 and 1: the patcher stamps SF3TRANS V25.1, the region and the title; the made folder keeps the
original's product code and title, and no tool of the pipeline reads either) and the directory's LBAs (the patcher repacks the disc; files
are found by name). The images' artwork is the originals' (LOGO, NOWLOAD, STTL1.SPR, the PD's menu pictures and ILLUST.ILD): with
the two English Artwork items applied the 17 files they replace differ from the images, so the artwork items are not applied
(ART_ITEMS, `art=True`; the 13 Nov decision takes no artwork from the patcher either).

