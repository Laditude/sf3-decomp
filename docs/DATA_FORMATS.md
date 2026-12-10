# Data formats: every file on the four discs, and the plan to make all of it editable

The goal (the user, 11 Nov 2026): everything the game reads, "including but not limited to the models", decoded into
editable form and underpinned by CSV, with writers that rebuild each file byte for byte from the CSV and its companion
files. The code is decompiled to C (`MODULES.md`, `SCENE_COMPILER.md`); the game-data tables are already CSV
(`DATA_TABLES.md`). This document covers the rest: every format on S1, S2, S3 and the PD, what we know, what is still
missing, the order of work, and the first format done end to end (the portraits, §6).

Nothing from the discs goes into the repository: the extractors read the player's discs and write to `Work/` (on the
player's machine: the builder's work folder), the writers rebuild from there (`STRUCTURE.md` §7a). Raw data only:
the editable files hold exactly the disc's data, nothing changed.

**Round trip** (as in `DATA_TABLES.md` §3): read the disc's file, write the CSV and companion files, read those back
from disk, rebuild the binary from them alone, compare with the disc. A format counts as **decoded with round trip**
only when every file of every disc rebuilds byte-identical.

## 1. Tools and outputs

| Tool | What |
|---|---|
| `tools/data/inventory.py` | every file of the four discs -> `Work/assets/inventory.csv` (one row per file per disc) and `Work/assets/formats.csv` (per format and disc) |
| `tools/data/portraits.py` | the portraits (KAO, FACE32, FACE64) of every disc -> `Work/data/<disc>/portraits/` (images + manifests), the round trip, `Work/data/portraits_report.txt`; `--build SRC OUT` rebuilds the files from an edited copy |
| `tools/data/icons.py` | the item and spell icons (ITEM_CG) and the PD's sound-test buttons (BOTAN_CG) -> `Work/data/<disc>/icons/` (images + manifests), the round trip, `Work/data/icons_report.txt` (§6a) |
| `tools/data/sprites.py` | every CHR and CHP sprite file -> `Work/data/<disc>/sprites/` (a PNG per sheet, the editable properties in CSV, manifests), the round trip, `Work/data/sprites_report_<disc>.txt` (§6b) |
| `tools/data/models.py` | every X8PC combat model file -> `Work/data/<disc>/models/` (texture sheets, a glTF per model, the animation definitions in CSV, manifests), the round trip, `Work/data/models_report_<disc>.txt` (§6c, §6d) |
| `tools/data/x8model.py` | the combat models' mesh, hierarchy and animation chunks: readers, byte-identical writers, the on-demand animations' packer, the mapping to and from glTF (§6d) |
| `tools/data/gltf.py` | a small glTF 2.0 writer and reader (.gltf + .bin, .glb; under `python -I`) |
| `tools/data/art.py` | the art mappings: faces, portrait slots, sprite sheets, icons, combat models by character, tier, NPC, monster, item, spell (`DATA_TABLES.md` §9a; run by `extract.py`, merged by `merge.py`) |
| `tools/data/manifest.py` | the machine files: one JSON manifest per original file (§7) |
| `tools/data/lzss.py` | SF3's word-LZSS: decoder, the encoder that writes SF3's own streams byte for byte (§5) |
| `tools/data/mpd.py` | every map (MPD) -> `Work/data/<disc>/maps/` (cells, tiles, vertex heights and walls as CSV, textures and planes as PNG, the models as glTF, `map_settings.csv`, manifests), the round trip, `Work/data/maps_report_<disc>.txt` (§6e) |
| `tools/data/mpdmodel.py` | the maps' model chunks and header models: readers, byte-identical writers, the glTF and its read-back (also the stages' geometry) |
| `tools/data/stages.py` | every X2ST stage, BTLENKEI.DAT and X4EN background -> `Work/data/<disc>/stages/`, `backgrounds/` (images, glTF, manifests), the round trip, `Work/data/stages_report.txt` (§6f) |
| `tools/data/scenery.py` | which stage and background each battle and terrain uses: data tables (`DATA_TABLES.md` §9b) |
| `tools/data/scenefiles.py` | X002's scene table and per-front table, every X1 scene file's warps, entry points, place names, actor lists and talk tables (the header's and the ones its code passes to X022): data tables written back in place, manifests in `Work/data/<disc>/scenes/` (`DATA_TABLES.md` §9c) |
| `tools/data/battles.py` | the battle placement tables: units, AI orders and triggers, regions, points, paths, spawn points, side masks (§9c there) |
| `tools/data/shops.py` | X023's shop, deal and rare-item lists, the scenes' shop calls (§9c there) |
| `tools/data/battlerules.py`, `sceneobjects.py`, `bookcase.py` | the battle files' terrain table, AI lists, map objects by front and slot-42 monster sets; the scene files' object lists; X025's bookcase (§9d there) |
| `tools/data/textbanks.py` | the original Japanese discs' X5 banks as CSV (one per bank) and the writer (§9e there) |
| `tools/data/tones.py` | every tone bank (TON) -> `Work/data/<disc>/sound/` (a WAV per sample, the voices, layers and tables as CSV, manifests), the round trip, `Work/data/tones_report.txt` (§6g) |
| `tools/data/songs.py` | every sequence bank (SEQ) -> `Work/data/<disc>/sound/` (an event CSV per file, the songs' headers and tempo events as CSV, manifests), the round trip, `Work/data/songs_report.txt` (§6g) |
| `tools/data/sounddat.py` | SOUND.DAT (S2, S3, PD) split by SOUND.ENV's area map: its tone bank and sequence banks go through `tones.py` and `songs.py` as `SOUND.DAT.TONE1`, `SOUND.DAT.SEQ0-2`; the DSP program a machine blob; the writer and the round trip, `Work/data/sounddat_report.txt` (§6g) |
| `tools/data/voices.py` | VOICE.DAT, VOICEEG.DAT -> `Work/data/<disc>/sound/voices/` (a WAV per clip, manifests), the round trip, `Work/data/voices_report.txt` (§6h); the voice tables (`DATA_TABLES.md` §9g) |
| `tools/data/pictures.py` | the raw 15-bit pictures (SPR files, S1's logo BIN files) and DEBUG.FNT -> `Work/data/<disc>/pictures/` (a PNG each, manifests), the round trip, `Work/data/pictures_report.txt` (§6i) |
| `tools/data/wavio.py` | WAV files: mono 8-bit / 16-bit PCM with a `smpl` loop, lossless to and from the Saturn's signed big-endian samples |
| `tools/data/pngio.py` | a small PNG reader and writer (zlib only: runs under `python -I`, no Pillow; indexed, RGB, RGBA) |

`inventory.csv` columns: `disc`, `file`, `dirindex` (the directory index: the file id the engine loads by), `lba`,
`size`, `format` (the section names below), `content` (`mixed` = processor code with its tables, `data` = no code),
`code_evidence`, `sh2_epilogues` / `m68k_epilogues` (function ends found: an SH-2 `lds.l @r15+,pr` with `rts` within
5 words, a 68000 `rts` after `movem.l (sp)+` or `unlk`; data files show none), `sha1`, `identical_elsewhere` (the
other discs' files with the same bytes, `DISC:NAME`).

## 2. The inventory (11 Nov 2026)

Files / bytes per disc; "(n=)" = n of them byte-identical to a file on another disc. 4,472 files in all.

| Format | S1 | S2 | S3 | PD | Content |
|---|---|---|---|---|---|
| boot (1ST.BIN) | 1 / 118 KB | 1 / 124 KB | 1 / 124 KB | 1 / 124 KB | mixed |
| module (X0nn) | 30 / 690 KB (1=) | 32 / 724 KB (1=) | 35 / 830 KB (1=) | 35 / 834 KB (1=) | mixed |
| scene (X1*) | 169 / 2.3 MB (1=) | 195 / 3.6 MB (1=) | 169 / 4.0 MB (1=) | 28 / 534 KB | mixed |
| stage (X2ST) | 56 / 4.1 MB | 58 / 2.8 MB (2=) | 58 / 2.7 MB (58=) | 68 / 3.1 MB (59=) | data |
| effect_s12 (X3*) | 55 / 727 KB (1=) | 60 / 846 KB (1=) | - | - | mixed |
| battle_bg_s1 (X4EN) | 40 / 3.8 MB | - | - | - | data |
| overlay_x4 (X4BLUE, X4SF3WK) | 2 / 88 KB (2=) | 2 / 88 KB (2=) | 2 / 88 KB (2=) | 2 / 88 KB (2=) | data |
| text (X5*) | 82 / 3.0 MB | 85 / 3.2 MB | 75 / 3.1 MB | 9 / 314 KB | data |
| model_char (X8PCnnA-H, nnX) | 130 / 7.6 MB | 171 / 30.8 MB | 60 / 78.6 MB (59=) | 60 / 78.7 MB (59=) | data |
| model (X8PCnnn) | 145 / 6.2 MB | 190 / 12.7 MB (170=) | 210 / 19.8 MB (209=) | 210 / 21.0 MB (202=) | data |
| model_anim_s1 (X8AN) | 36 / 16.3 MB | - | - | - | data |
| effect_table (X9EFFDAT) | 1 / 4 KB (1=) | 1 / 4 KB (1=) | 1 / 4 KB (1=) | 1 / 4 KB (1=) | data |
| chr (X*.CHR) | 108 / 30.4 MB (2=) | 129 / 37.9 MB (3=) | 118 / 25.2 MB (2=) | 14 / 1.7 MB (2=) | data |
| chp (CB?nn, ENEMY*) | 66 / 10.4 MB (18=) | 62 / 19.6 MB (18=) | 126 / 42.4 MB (4=) | 126 / 38.2 MB (4=) | data |
| face32 | 1 / 25 KB | 4 / 159 KB | 4 / 349 KB (1=) | 5 / 482 KB (1=) | data |
| face64 | 5 / 1.2 MB | 6 / 2.4 MB | 6 / 4.3 MB | 6 / 4.5 MB | data |
| kao | 68 / 539 KB (52=) | 113 / 895 KB (77=) | 157 / 1.6 MB (147=) | 157 / 1.6 MB (146=) | data |
| mpd | 109 / 26.1 MB (1=) | 119 / 28.6 MB (2=) | 98 / 23.9 MB (12=) | 15 / 2.1 MB (10=) | data |
| movie (CPK, EDCPK.DAT) | 35 / 92.0 MB (1=) | 3 / 102.0 MB (2=) | 3 / 199.5 MB (2=) | 14 / 280.3 MB (4=) | data |
| seq | 20 / 232 KB (16=) | 20 / 251 KB (20=) | 30 / 451 KB (30=) | 30 / 451 KB (30=) | data |
| ton | 11 / 563 KB (10=) | 12 / 529 KB (12=) | 12 / 529 KB (12=) | 12 / 529 KB (12=) | data |
| sound_env (SOUND.ENV) | 1 / 33 KB | 1 / 33 KB | 1 / 33 KB (1=) | 1 / 33 KB (1=) | mixed |
| sound_dat (SOUND.DAT) | - | 1 / 117 KB | 1 / 117 KB (1=) | 1 / 117 KB (1=) | data |
| voice (VOICE, VOICEEG) | 1 / 4.8 MB | 1 / 14.1 MB | 2 / 26.7 MB (2=) | 2 / 26.7 MB (2=) | data |
| spr (*.SPR) | 6 / 1.1 MB (1=) | 4 / 752 KB (1=) | 5 / 1.0 MB (4=) | 9 / 1.6 MB (4=) | data |
| picture_bin (S1 logos, THREE) | 7 / 469 KB | - | - | - | data |
| mgcircle (MGCIRCLE.BIN) | 1 / 31 KB (1=) | 1 / 31 KB (1=) | 1 / 31 KB (1=) | 1 / 31 KB (1=) | data |
| battle_bg (BTLENKEI.DAT) | - | 1 / 2.2 MB | 1 / 2.7 MB | 1 / 3.3 MB | data |
| icons (ITEM_CG, BOTAN_CG) | 1 / 80 KB | 1 / 81 KB | 1 / 96 KB | 2 / 122 KB | data |
| effect (EFFECT.BIN) | - | - | 1 / 2.3 MB | 1 / 2.4 MB | mixed |
| jijijane (JIJIJANE.DAT) | - | - | 1 / 123 KB (1=) | 1 / 123 KB (1=) | data |
| illust (ILLUST.ILD) | - | - | - | 1 / 14.1 MB | data |
| font_debug (DEBUG.FNT) | 1 / 8 KB (1=) | 1 / 8 KB (1=) | 1 / 8 KB (1=) | 1 / 8 KB (1=) | data |
| disc_text (*.TXT) | 3 / 2 KB (3=) | 3 / 2 KB (3=) | 3 / 6 KB (2=) | 3 / 6 KB (2=) | data |
| cdda_stub (CDDA2) | 1 / 0 B | 1 / 0 B | 1 / 0 B | 1 / 0 B | data |
| **all** | 1,192 / 213 MB | 1,278 / 265 MB | 1,184 / 440 MB | 818 / 483 MB | |

Every file falls in one of these formats (no `unknown`). Every file whose format is `data` shows no SH-2 or 68000
function end (the scan above, run on all of them but the movies and voice files): the model files' animation chunks
included (all 1,176 X8PC files: none), and MGCIRCLE.BIN, X9EFFDAT, X4BLUE and X4SF3WK are data.

## 3. Status

| Status | Formats |
|---|---|
| **Decoded with round trip** (images, geometry + manifests (+ mapping CSVs) -> the disc's bytes, all four discs) | kao, face32, face64 (§6); icons: ITEM_CG and BOTAN_CG (§6a); chr, chp (§6b); model and model_char: the container, the textures (§6c), the meshes, the bone hierarchy and the animations as glTF (§6d); mpd (§6e); stage, battle_bg, battle_bg_s1 (§6f); the game-data tables inside the modules (`DATA_TABLES.md`, the art mappings §9a there) |
| **Text as CSV with round trip** (12 Nov 2026, `DATA_TABLES.md` §9e) | the X5 banks of the original Japanese discs, one CSV per bank (`tools/data/textbanks.py`): all 251 banks byte for byte (S1 82, S2 85, S3 75, PD 9; the writer keeps each bank's own Huffman trees). The translated banks: `tools/text` (251 byte for byte), never read into the tables |
| **Sound with round trip** (12 Nov 2026, §6g) | ton: a WAV per sample, voices / layers / tables as CSV (S1 11, S2 12, S3 12, PD 12 files byte for byte); seq: an event CSV per file, songs and tempo events as CSV (S1 20, S2 20, S3 30, PD 30); sound_dat: split into its banks (the same CSV and WAV form) and the DSP program (S2, S3, PD byte for byte); voice: a WAV per clip (§6h; VOICE.DAT on all four, VOICEEG.DAT on S3 and the PD, byte for byte). `tools/music/soundlib.py` (the audio editor's new one-song banks) is separate |
| **Scene-file tables as CSV with round trip** (12 Nov 2026, `DATA_TABLES.md` §9c) | the scene table, warps, entry points, place names, actor lists, talk tables, the battle placement tables, the shops: written back in place into the scene files and X002 / X023 on all four discs; the battle files' terrain rules, AI lists, map objects and extra monster sets, the scene objects, the HQ bookcase (X025) (§9d) |
| **Raw pictures with round trip** (12 Nov 2026, §6i) | spr (all but STTL1), picture_bin (S1) and font_debug: a PNG each (S1 13, S2 4, S3 5, PD 9 files byte for byte) |
| **Partly understood** | movie (standard Sega FILM / Cinepak, no decoder of ours), spr STTL1, model_anim_s1 |
| **Unknown** | overlay_x4, effect_table (X9EFFDAT), mgcircle, jijijane, illust |
| **Code** (decompiled or to decompile, §8) | boot, module, scene, effect, effect_s12, sound_env |

## 4. The formats

Each entry: what it holds; how the engine finds it; what is shared across discs; what we know (docs, tools) and what
Synival's sf3tools covers (`...\Synival\sf3tools`, read for methods only); the status; the proposed editable form
(§7 gives the conventions); what is missing. File ids are directory indexes; addresses are S3's unless named.

### 4.1 Code files with data inside: boot, module, scene

- **Holds:** SH-2 code and the tables it reads. 1ST.BIN is the resident core (loaders, LZSS decoders, music id
  tables at 0x06021558-0x0602190B). The X0nn modules are overlays with 12-byte export stubs; the X1 scene files are a
  field room, cutscene or battle each (header slots: warps at +0x18, arrivals +0x30, talk tables, battle tables).
- **Referenced by:** modules by file id from code; scenes through X002's scene table (16-byte rows: location, X1,
  battle id, X5, music, MPD, ?, CHR; `ENGINE_NOTES.md` "Scene table and scripts").
- **Shared:** X004 (dead, `MODULES.md`) is the only module identical across discs (all four); X1BTL99 is the only
  scene (S1, S2, S3).
- **Known:** `MODULES.md`, `CODE_DATA_REGISTER.md` (every code/data split), `SCENE_API.md`, `BATTLE_TABLES.md`. The
  code is decompiled; the tables are §4.16.
- **sf3tools:** SF3Lib's X002-X044 table files (read and write), X1 files with battle, town and interactable tables.

### 4.2 stage (X2STnnn.BIN): combat floors

- **Holds:** a 0x800-byte directory of {offset, size, rounded size, 0}; chunk 0 the floor page and its palette,
  chunk 1 placements, chunk 2 a texture directory then word-LZSS textures (`ENGINE_NOTES.md` "X2ST stage files").
- **Referenced by:** X014's stage tables 0x06097BB0 (X2STnnn), 0x06097C64 (the 100 series), 0x06097C28 (per
  terrain, X2ST900-914); the PD's battles X2ST401-410.
- **Shared:** all 58 of S3's are on the PD too; 22 of S2's become S3's byte for byte once converted.
- **Known:** layout; `tools/port/port_scenes.py` converts S1's and S2's to S3's. **sf3tools:** none.
- **Status:** decoded with round trip (§6f): chunk 0 is the backdrop picture, chunk 1 the ground's geometry (glTF),
  chunk 2 the textures; which stage a battle or terrain uses: `battle_scenery`, `terrain_stages` (`DATA_TABLES.md` §9b).

### 4.3 battle_bg (BTLENKEI.DAT) and battle_bg_s1 (X4ENnnn.BIN): combat backgrounds

- **Holds:** BTLENKEI: 64 KB entries (entry n at n << 16; S2 has a 0x800-byte header first): a 256-colour palette
  then word-LZSS 8-bit pixels. S1's X4ENnnn: palette + uncompressed 8-bit pixels, one file a background (X4EN000 is a
  6-byte "dummy").
- **Referenced by:** X014's background records (S3 0x06090524 loads entry n; S2 0x060999A0; the PD's file 9 entries
  41-50); S1 by scenery number.
- **Known:** `ENGINE_NOTES.md` (battle backgrounds, X4EN); `tools/port/port_scenes.py` (S1 -> BTLENKEI entries),
  `tools/monsters/mixbank.py`. The encoder of §5 rewrites all 41 of S3's entries' streams byte for byte.
  **sf3tools:** BTLENKEI_File (read).
- **Status:** decoded with round trip (§6f): one indexed PNG per entry; which background a battle uses:
  `battle_scenery`, S1's `s1_battle_scenery` (`DATA_TABLES.md` §9b).

### 4.4 overlay_x4 (X4BLUE.BIN, X4SF3WK.BIN) and effect_table (X9EFFDAT.BIN)

- Identical on all four discs; no code. X4BLUE / X4SF3WK start with four pointers into 0x002E0000+ (loaded there);
  X9EFFDAT is a table of 12-byte rows starting with pointers into 0x060A0000+. Nothing in our docs or sf3tools.
- **Status:** unknown. **Next:** find the loaders (file id literals in the modules), then decide. Low priority.

### 4.5 text (X5*.BIN)

- **Holds:** a dialogue bank each: fonts, a context Huffman code, 256-string blocks (`TEXT_BANKS.md`).
- **Referenced by:** X002's scene table (X5 column); X5SAMPLE holds the shared names.
- **Known:** `tools/text/x5lib.py` (decode, encode), x5encode (all 251 translated banks rebuild byte for byte), the
  dialogue sheets. **sf3tools:** none.
- **Status:** round trip without CSV. **Editable form:** `text/<bank>.csv`, one row per string (id, text with the
  control codes spelled out, as x5lib writes them); the bank's fonts and code tables are rebuilt by the encoder.
  **Missing:** the CSV front end only.

### 4.6 model_char, model (X8PC*.BIN) and model_anim_s1 (X8AN*.BIN): combat models

- **Holds:** a 0x800-byte directory of 16-byte entries {offset, size, room, 0} (-1 after it on S3); chunk 0 texture
  directory, chunk 1 textures (word-LZSS), chunk 2 the meshes (SGL polygon data), chunk 3 the animation table, 4+
  animations loaded on demand (`ENGINE_NOTES.md` "combat models", `MONSTER_GRAPHICS_S2.md`). Characters: X8PCnnX on
  S3/PD (384 sub-models over 60 files), S2's X8PCnnA-H sets, S1's X8PC sets plus X8AN animation files. No code.
- **Referenced by:** X014: monster -> model 0x06099DE0 (file 700 + model), the characters' combat-model rows, summons
  X8PC890-900.
- **Shared:** S3's and the PD's are nearly all the same (59 of 60 character files, 202-209 of 210 monsters); 170 of
  S2's 190 monster files are on S3.
- **Known:** `tools/recolour/x8.py`, `tools/randomizer/x8view.py` (decode, render: all 384 sub-models),
  `makepack.py` (rebuild_mesh, recolour, head transplants), `headmodel.py`; `tools/port/port_scenes.py` (S1 layout).
  The encoder of §5 reproduces every texture stream (chunk 1 is one stream a model: 973 of 973): textures can
  round-trip now. A character file X8PCnnX holds its sub-models at a fixed stride (`model_packs` entry size), each a
  container of its own; chunks start on sectors with 0xFF to the next. **sf3tools:** X8PC_File (read, write, chunk commit), X8AN_File, ModelConverter (glTF), X8PC_Analyzer.
- **Status:** decoded with round trip: the container and the textures (§6c), the meshes, the hierarchy and the
  animations (§6d).
- **Editable form** (§6c, §6d, §7): texture sheets (PNG), a glTF 2.0 file per model (meshes, bones, markers,
  animations), the animation definitions in `model_animations.csv` (id, timing, distance, commands), a manifest per
  file. Which model a character or monster uses: `combat_models` (`DATA_TABLES.md` §9a).
- **Missing:** X8AN's layout (S1's character animations; S1 only, dropped from builds, `S1_S2_GAPS.md`); the
  commands' meanings beyond sf3tools' names (§6d).

### 4.7 chr (X<scene>.CHR) and chp (CBPnn, CBFnn, CBWnn, CBEnn, ENEMY*.CHP): sprite sheets

- **Holds:** sheets on sector boundaries, each: entries of 0x18 bytes {sprite id, width, height, directions, vertical
  offset, ?, shadow diameter, promotion, pad, scale, frame table +0x10, animation table +0x14} until 0xFFFF, animation
  tables, scripts, frame tables and frames: a bit stream with a 125-colour recent ring, literal colours and
  gamma-coded runs (§6b). CHR: a room's, cutscene's or battle's sheet. CHP: one sheet per set: CBP the map and HUD
  figures, CBF the field sets per tier, CBW the leaders' sets, CBE S1's enemies, ENEMY / ENEMYS the monsters'.
- **Referenced by:** CHR: X002's scene table (CHR column), battle sheets under 0xC8 + alias. CHP: X007's party rows
  (0x0605C650, CBP), X022's field rows (0x06075EE0, CBF), X008 0x0605B0F4 (CBW), X007 0x0605CCE0 (ENEMY.CHP),
  0x0605CFE0 (ENEMYS.CHP), as {sector, size / 16} (`DATA_TABLES.md` §9a).
- **Known:** `tools/port/chpset.py`, `tools/recolour/chp.py`, `tools/monsters/sets.py`, `chpenc.py` (its encoder
  writes the disc's frames byte for byte). **sf3tools:** CHR_File / CHP_File (read), CHRTool (compile, decompile,
  sheets), sf3sprites (sheets as PNG); its script commands (F1 directions, F2 stop, FE goto, FF next animation).
- **Status:** decoded with round trip (§6b).
- **Missing:** the meaning of entry byte +8 and of the scripts' rarer commands (F3, F6, FD: unused on the discs, per
  sf3tools).

### 4.8 Portraits: kao, face32, face64

Decoded with round trip on all four discs: §6.

### 4.9 mpd (*.MPD): maps

- **Holds:** a header, a chunk directory at 0x2000 (32 x {address, size}), chunks: models, textures, surface tiles
  (0xCF00 bytes, raw), chunk 5 (word-LZSS: walk heights, cell words, event grid), animations (`ENGINE_NOTES.md` "Map
  files", `AREA_SHAPES.md`).
- **Referenced by:** X002's scene table (MPD column); loaded at 0x00290000.
- **Known:** `tools/mpd/mpd_edit.py` (chunk 5 and the surface: edits; its encoder rewrites 339 of 341 chunk-5 streams byte for byte),
  `mpd_render.py`, `tools/port/mpd.py` (S2 -> S3 header). **sf3tools:** the most complete reader and writer (MPD_File,
  MPD_Writer with binary-reproduction tests, MPD_Analyzer, TextureExtractor).
- **Status:** decoded with round trip (§6e). **Missing:** the header's small tables as structure (switch groups,
  gradient, ground animation stay bytes in the manifest), S1 SHIP2's older texture chunks, normals worked out again
  for edited heights.

### 4.10 movie (*.CPK, S2's EDCPK.DAT)

- Sega FILM 1.09 containers: Cinepak video, PCM audio (`ENGINE_NOTES.md` movies, `DISC_BUDGET.md`). Referenced by
  X009 / X049 tables (opening, endings; S1's END01-33; S2's endings as offsets into EDCPK.DAT).
- **Status:** partly understood (a standard format; `tools/video/film.py` writes placeholder FILMs).
- **Editable form:** the stream copied as it is, its frames, rate and size in the manifest; an edited movie is
  a video file the writer encodes to Cinepak (an outside encoder such as ffmpeg). Byte-identical only when unedited.
  Low priority.

### 4.11 Sound: seq, ton, sound_env, sound_dat, voice

- **SEQ / TON:** songs and instrument banks (`MUSIC_AUDIT.md`, `AUDIO_EDITOR.md`); ids through 1ST's group and tone
  tables (0x06021558, 0x06021650) and the scene table's music column. Nearly all shared across discs. Tools:
  `tools/music/seq.py`, `soundlib.py` (builds new SEQ/TON), the audio editor. **Done (12 Nov 2026, §6g):** one WAV per
  sample, the voices, layers and tables as CSV, the songs' events as CSV, manifests; byte-identical writers
  (`tools/data/tones.py`, `songs.py`).
- **SOUND.ENV:** the 68000 sound driver plus its area map (boot loads it, GFS 0x1B4); code, decompiled
  (`tools/drv68k`).
- **SOUND.DAT** (S2, S3, PD): the SCSP DSP program, tone bank 1 and SEQ banks 0-2 (`MUSIC_AUDIT.md` 1.3). The DSP
  program is effect microcode, not SH-2 or 68000 code. **Done (12 Nov 2026, §6g):** split by SOUND.ENV's area map;
  the banks in the TON and SEQ form, the DSP program a blob in the manifest (`tools/data/sounddat.py`).
- **VOICE.DAT / VOICEEG.DAT:** clips back to back on sectors, each a header sector {u32 frames, u32 channels 1, u32
  bits 8, 80-bit extended rate} and signed 8-bit mono PCM, streamed by X039 from a start sector. **Done (12 Nov 2026,
  §6h):** one WAV a clip, byte-identical writer (`tools/data/voices.py`); the tables that name clips (X018's sound
  test, X045's combat voices) are data tables with clip references (`DATA_TABLES.md` §9g).

### 4.12 Pictures: spr, picture_bin, illust, jijijane, font_debug

- **SPR:** raw 15-bit pixels, no header. **Done (12 Nov 2026, §6i)** but STTL1: widths measured (LOGO, ENDLOGO,
  MODESEL, MOVIESEL, MOVSEL2, HAJUNOMA, ENDING 320; TOMEGA 224; NOWLOAD 192; KODERA 40; S1's LOGOBG.BIN 320 x 240);
  STTL1 (the chapter title cards, 288 wide below a block of another layout) open.
- **picture_bin** (S1): raw 15-bit like the SPR files (§6i, done): LOGOBG 320 x 240; LOGOBLK, LOGONEW, NSLOGO, NSLOGOS
  304 x 112 (the Shining Force logo); THREE, THREES 104 x 104 (the "III").
- **ILLUST.ILD** (PD, 14 MB, the illustration gallery): an offset table at the top; unknown inside.
  **JIJIJANE.DAT** (S3, PD; shown after the ending): a 256-colour palette (0x200 bytes) and a 512 x 240 8-bit bitmap, raw, then 2 zero bytes (X1DREAM copies them to CRAM 0x25F00800 and VDP2 0x25E00000; ENGINE_NOTES, 26 Nov 2026). **DEBUG.FNT:** the debug font, 128 8 x 8 cells of 8-bit colour numbers in ASCII order (§6i, done).
- **Editable form:** a PNG per picture, sizes and depth in the manifest. Low priority.

### 4.13 icons (ITEM_CG.DAT, the PD's BOTAN_CG.DAT)

- ITEM_CG: the item icons in item order, then the spell icons in spell order, word-LZSS each, back to back (S3 file
  0xE5). BOTAN_CG (PD, file 8): X1SEWIN's sound-test buttons and panel, the same way. `tools/items/export_items.py`
  decodes; sf3tools ITEM_CG_File reads and writes.
- **Status:** decoded with round trip (§6a).

### 4.14 effect (EFFECT.BIN), effect_s12 (X3*.BIN), mgcircle (MGCIRCLE.BIN)

- EFFECT.BIN: 32 KB blocks of SH-2 code with export stubs, one a spell or special effect, loaded to 0x06048D00 and
  linked against X014 (S3 69 blocks, 1.08 MB used; the PD 72, 1.14 MB; no block is the same on both).
  `ENGINE_NOTES.md` "EFFECT.BIN"; the spell -> block table is X014 0x0609B0D0 (`DATA_TABLES.md` spells).
- X3*: S1's and S2's effect overlays, the same kind (export stubs; S1 55 files, S2 60, one identical).
- MGCIRCLE.BIN: data every EFFECT.BIN block loads to 0x00290000 (file id S3 0x19C, PD 0x160); not word-LZSS, no code.
- **Status:** code (§8); MGCIRCLE unknown.

### 4.15 disc_text, cdda_stub

ABSTRACT / BIBLIOGR / COPYRIGH.TXT are the ISO's text files; CDDA2 is the directory entry of the audio track
(size 0). Nothing to edit.

### 4.16 Tables inside the code files

Each is a format of its own. Done (CSV with round trip, `DATA_TABLES.md`): items, spells, weapon_spells, specials,
special_effects, special_chance, effect_types, classes, weapon_types, characters, character_classes, promotions,
hero_list, monsters, monster_aliases, the friendship tables, element_bonus, weapon_ranks; the art mappings (§9a
there), the combat scenery (§9b); the scene table, the scene files' warps, entry points, place names, actor lists,
talk tables, battle placement tables and the shops (§9c, 12 Nov 2026); the battle files' terrain costs and land
effects, the AI's rank and bonus lists, the map objects by front, the slot-42 monster sets, the scene objects and the
HQ bookcase (§9d, 12 Nov 2026).

Not yet CSV (all decoded somewhere; same pattern as `DATA_TABLES.md`):

| Table | Where (S3) | Known from | Value |
|---|---|---|---|
| sprite rows: party (CBP), field (CBF), leaders (CBW), monsters (ENEMY*.CHP) | X007 0x0605C650, X022 0x06075EE0, X008 0x0605B0F4, X007 0x0605CCE0 / 0x0605CFE0 | `ENGINE_NOTES.md` "Character sprite sets" | high |
| combat model tables (monster -> model, character rows, summons) | X014 0x06099DE0 and the character rows | `ENGINE_NOTES.md`, `MONSTER_GRAPHICS_S2.md` | high |
| ~~music tables (groups, tones, battle music)~~ | 1ST 0x06021558-0x0602190B, X007 | done 12 Nov 2026: `DATA_TABLES.md` §9f | |
| ~~voice clip tables~~ | X018 0x0608A00C (the sound test's; X039 plays), X045 | done 12 Nov 2026: `DATA_TABLES.md` §9g (code literals: not yet) | |
| movie tables | X009, X049 | `ENGINE_NOTES.md` movies | low |

## 5. Compression: SF3's word-LZSS, reproduced

Most packed data (portraits, menu faces, icons, backgrounds, model textures, stage textures, map chunk 5) is SF3's
word-LZSS (`tools/data/lzss.py` has the format). For a byte-identical writer the encoder must make the same choices as
the tool that made the discs. They are (11 Nov 2026): greedy, the longest match, the nearest of equal length, distance
at most 2015; a source may start anywhere before the input's last 32 words, and **among the last 32 words only where
an earlier item (a literal or a reference) began**. (The original tool evidently indexes a position once its 33 words
are read, and at the end of the input only adds the positions it stops at.) The rule before this one (no source at
all among the last 32 words, `tools/mpd/mpd_edit.py`'s) missed 22% of the portrait streams and half the icons, all
near the end; the icons (288 words each, so the end is a sixth of every stream) showed the pattern.

With the end rule the encoder writes **every stream on the four discs** byte for byte:

| Data | Streams | Byte-identical (the old rule) |
|---|---|---|
| portraits (KAO, FACE32) | 1,547 | 1,547 (1,203) |
| icons (ITEM_CG, BOTAN_CG) | 1,393 | 1,393 (720) |
| BTLENKEI entries (S2, S3, PD) | 126 | 126 (125) |
| map chunk 5 (every MPD) | 341 | 341 (339) |
| stage textures (X2ST chunk 2) | 176 | 176 (127) |
| model textures (X8PC chunk 1, one stream a model) | 973 | 973 (973) |

The **tail note** (`lz_tail` column) stays as a safety net for data the rule might not cover: `position:item,...`
from the first item where the encoder and the stream differ (`L` a literal, `distance.length` a reference); the writer
runs the encoder to that position and follows the note, checking each reference against the data (an edited picture
drops it). Every note is empty now.

## 6. Portraits (done end to end, 11 Nov 2026)

### 6.1 The files

- **KAOnnn.DAT** (dialogue faces): blocks, each one word-LZSS stream padded with 0xFF to the next 0x800 bytes (a
  character's file holds a block per tier). A block decodes to 17 header words (width, height, 9 frame words: byte
  offsets from the face's start of the eye and mouth frames, or markers 0xFFF9 / 0xFFFB / 0xFFFC, or 0; eye width and
  height, mouth width and height, two packed byte pairs: the frames' positions), 256 colours, the 64 x 64 8-bit face,
  then the frames (every piece between two offsets is one eye or one mouth frame on all 803 blocks). Still faces have
  no frames. Referenced by X022's face table {file id, offset, size} (300 faces on S3 / PD, 256 on S1 / S2).
- **FACE32x.DAT** (menu faces): a table of u32 offsets (256; S1's FACE32.DAT 64), -1 = none, entry 4c + t (S1: c);
  the shared 256-colour palette (0x200 bytes); then the 32 x 32 8-bit pictures back to back, word-LZSS each, except
  the PD's FACE32D and FACE32P (raw 1,024 bytes each). A: characters 0-19, B 20-39, C 40-59 plus 7, 31, 32, D all,
  P (PD) unknown use. Loaded by X026 (A-C by force) and X007, X009, X012, X014, X044 (D).
- **FACE64x.DAT** (status, HQ and encyclopedia portraits): 0x2000-byte slots of 64 x 64 15-bit pixels. A, B, C:
  three placeholder slots, then the tiers of characters 0-19 / 20-39 / 40-59 (3 a character on S3 / PD, 2 on S1 / S2);
  D: all characters; M: monster and NPC portraits (parameter 0x80 | n); J (S2, S3, PD): not documented yet. Slots
  through X017's tables (§4.16).
- Every colour of every portrait file has bit 15 set (the writer sets it).

### 6.2 The editable form (`Work/data/<disc>/portraits/`)

Images (what the user edits):
- `kao/<FILE>_<block>.png`: a dialogue face's **sheet**, 8-bit indexed with the block's own 256 colours as its palette:
  the face at (0, 0), its eye and mouth frames in a column to the right (4 pixels apart, 2 between frames).
- `face32/<FILE>_<entry>.png`: a menu face, 32 x 32 indexed. The file's pictures share one palette; it is a machine
  value (in the manifest: nobody edits it as a palette), each PNG carries a copy for viewing and the writer takes the
  indices only.
- `face64/<FILE>_<slot>.png`: a status portrait, 64 x 64 RGB (15-bit colours, bit 15 always set).

Machine files: `manifests/<FILE>.json`, one per original file. KAO: each block's PNG, its 17 header words (size, frame
offsets and markers, frame sizes, the packed positions), the frames' rectangles on the sheet, the slot size, the LZSS
note. FACE32: the table's size, `stored` (lzss / raw), the shared palette, each picture's entry and note. FACE64: the
slots' PNGs in order.

Mappings (CSV, with the data tables, `DATA_TABLES.md` §9a): which face a character, tier or NPC speaks with
(`dialogue_faces`, `npc_faces`), which FACE64 slot is a character's status portrait (`portrait_slots`), which slot a
monster class shows (`monster_portraits`). Assets are named `KAO005.DAT:1` (a block), `FACE64A.DAT:6` (a slot). The
menu faces have no mapping: FACE32 entry 4 c + t is character c's tier t by the engine's rule.

### 6.3 The writer

`portraits.build(dir)` (or `--build DIR OUT`): KAO: per block, the header words + the PNG's palette + the face and
frames cut from the sheet -> words -> word-LZSS -> 0xFF padding to 0x800; the file is its blocks in order. FACE32: an
all -1 table, the shared palette, then each picture (packed, or raw when `stored` is raw) with its offset in the table.
FACE64: each slot's pixels | 0x8000. A block that grows moves the blocks after it; `dialogue_faces` works its offsets
out from the built file, so nothing in the CSV changes.

### 6.4 Round trip (11 Nov 2026, `Work/data/portraits_report.txt`)

| Disc | Files | Bytes | Rebuilt byte-identical | KAO blocks | FACE32 pictures | FACE64 slots | LZSS streams (tail notes) |
|---|---|---|---|---|---|---|---|
| S1 | 74 | 1,759,518 | 74 | 89 | 26 | 146 | 115 (0) |
| S2 | 123 | 3,486,888 | 123 | 156 | 162 | 297 | 318 (0) |
| S3 | 167 | 6,257,260 | 167 | 279 | 367 | 527 | 646 (0) |
| PD | 168 | 6,560,296 | 168 | 279 | 479 | 548 | 468 (0) |

All 532 portrait files of the four discs rebuild byte-identical from the images and manifests alone, without a tail note
since the end rule of §5 (before it: 344 notes). An edited sheet rebuilds to a valid stream that decodes to the edit;
untouched files stay identical.

## 6a. Icons (done end to end, 11 Nov 2026)

**ITEM_CG.DAT** (every disc) and the PD's **BOTAN_CG.DAT** are word-LZSS streams back to back, nothing else (no
header, no padding), each an 8-bit picture. ITEM_CG: the item icons (24 x 24) in item order (S1, S2 256; S3, PD 300),
then the spell icons in spell order (S1 51, S2 61, S3 and PD 75). The engine finds them through offset tables in the
modules: the items' u32 offsets in X011 (the items table's `icon_offset`; copies in X021 and, S2 on, X026), the
spells' u32 offsets **relative to the first spell icon** in X011 just before the items' (copies in X021, X032, X026 on
S2 on), and that first spell icon's offset as a literal in X008, X011, X017, X021, X023, X024, X027, X032 and
X1SHOP_T (X026: as 0x002D0000 + offset; S3 0x12A48, PD 0x12A32, S2 0xFC86, S1 0xFF8E). The palette is X003's
(S1 +0x444C, S2 +0x4738, S3 and PD +0x4780; the same 256 colours on all four discs, bit 15 clear). BOTAN_CG (PD
file 8) is the sound test's art: X1SEWIN loads it to 0x002D0000 and copies its palette (X1SEWIN 0x06061778, 256
colours) to colour RAM +0x600: play, stop, back, forward (32 x 32, normal and lit), the tabs MUSIC, S.E., JINGLE,
VOICE and EXIT (64 x 32, normal and lit), the panel (192 x 144).

**The editable form** (`Work/data/<disc>/icons/`): `icons/<FILE>_<n>.png`, each picture 8-bit indexed (24 x 24;
BOTAN_CG's sizes). The palette is shared and lives in a module (X003, X1SEWIN): a machine value in the manifest (the
PNGs carry a copy for viewing; the writer takes the indices; the round trip rebuilds it into its module too).
`manifests/<FILE>.json`: each picture's PNG, size and LZSS note, the palette with its module and offset, ITEM_CG's
first spell picture. Which icon an item or a spell shows is the data tables' `item_icons` and `spell_icons`
(`DATA_TABLES.md` §9a), as `ITEM_CG.DAT:<n>`; their writers work the offsets out from the built file.

**The writer** packs each picture and puts the streams back to back. A picture that packs larger moves the ones after
it; the icon tables follow by themselves (their offsets come from the built file); the first spell icon's offset, a
literal in nine modules, is the builder's.

**Round trip** (`Work/data/icons_report.txt`): all five files (S1, S2, S3 ITEM_CG; the PD's ITEM_CG and BOTAN_CG,
1,393 streams) rebuild byte-identical, no tail note; the palettes too. An edited icon (one pixel) rebuilds to a valid
stream that decodes to the edit, the others unchanged.

## 6b. Sprite sheets: chr and chp (done end to end, 11 Nov 2026)

### 6b.1 The files

A file holds **sheets**, each on a sector (0x800) boundary: a CHR file one (a room's, cutscene's or battle's), a CHP
file one per set (X007, X022, X008 point at them by sector, `DATA_TABLES.md` §9a); an empty sheet is a lone end
entry. A sheet, offsets counted from its start:
- **entries**, 0x18 bytes each, up to one with id 0xFFFF (the rest of it zero): u16 sprite id, u16 width, u16 height,
  u8 directions (1, 2, 4, 5, 6, 8), u8 vertical offset, u8 ? (20 mostly), u8 shadow diameter, u8 promotion, u8 pad,
  u32 scale (16.16), u32 frame table, u32 animation table (field names after sf3tools' SpriteHeader);
- **animation tables**: u32 script offsets, 0 ended, zero-filled to 64 bytes on the discs;
- **scripts**: {u16 frame or command, u16 time or parameter} up to F2 (stop), FE (goto) or FF (next animation); F1
  sets the directions and goes on; a few S1 / S2 scripts have no end and run into the next piece;
- **frame tables**: u32 frame offsets, ended by two 0 words;
- **frames**: u32 offset of the run-length feed (from the frame), a byte per run (0x00-0x7C: one of the last 125
  literal colours; 0x7D-0x7F: 0x0000, 0x8000, 0x7FFF; bit 7 set: a literal colour word), then the runs' lengths as
  Elias-gamma codes, MSB first, padded to a byte. `chpenc.py`'s encoder (take the ring slot when the colour is there,
  else a literal) writes every frame on the discs byte for byte.

**Fill:** frames start on even offsets (0xFF before), everything else on multiples of 4 (0xFF to even, then zeros).
After a sheet: 0xFF to even, zeros to a multiple of 4, then 4 zero bytes; then, up to the next sheet's sector or the
file's end, what the original tool's 0x800-byte sector buffer still held: **the bytes 0x800 before** (in a file's
first sector: zeros so far). The pieces' order varies (frame table before or after the frames; room sheets mix sets),
so the manifest keeps it.

### 6b.2 The editable form (`Work/data/<disc>/sprites/`)

| File | What |
|---|---|
| `sprites/<FILE>_<EXT>_<sheet>.png` | a sheet's frames in a row-wrapped grid, RGBA (the colours are 15-bit, no palette): alpha 255 for colours with bit 15, 0 for colour 0, 128 for a colour without bit 15 (none on the discs); 5 bits a channel |
| `sprite_entries.csv` | what a user changes on a sprite, one row per entry: `file`, `sheet`, `entry`, `id` (the sprite id the set registers under: the Rogan fix's kind of change), `scale` (16.16), `v_offset`, `shadow`, `promotion`. **Decided 14 Nov 2026 (the user): moves to the machine-only files** (done in the data layout review) |
| `sprite_animations.csv` | the animation scripts, one row per script: `file`, `sheet`, `script`, `used_by` (info: entry.animation), `steps` (`frame:time` pairs, commands in hex: `0:6 4:4 8:4 4:4 0xFE:0`). **Decided 14 Nov 2026 (the user): moves to the machine-only files** (done in the data layout review) |
| `manifests/<FILE>.json` | the machine file: the file's length and head, per sheet its offset (sector), end, `layout` (the pieces in file order: `E` the entries, `S#` scripts, `A#` animation tables, `T#` frame tables, `F#` frames; `~hex` a gap that is not the fill, `X@Y+n` a piece inside another), `tail` ('' = the sector rule, else `raw:hex`), the PNG, the end entry's bytes when not zero, each entry's width, height, directions, byte +8, pad and tables, the tables (size, items), each frame's rectangle on the PNG (and its bytes if the encoder would not write them the same: none) |

Which sheet a character (tier) or a monster uses is the data tables' `character_sprites` and `monster_sprite_sets`
(`DATA_TABLES.md` §9a), as `CBP05.CHP:2`; their writers work the sectors and sizes out from where the sheets are. A
frame's size is its first entry's width x height.

**The writer** builds each sheet: pieces in the layout's order with the fill (or the stored gap), the entries' and
tables' offsets from where the pieces landed, frames encoded from the PNG, the entries' editable fields from the CSV;
then each sheet at its sector and the tail rule. A sheet that grows past the next one's sector moves the next to the
following free sector and says so; the sprite rows follow by themselves.

### 6b.3 Round trip (`Work/data/sprites_report_<disc>.txt`)

| Disc | Files | Bytes | Rebuilt byte-identical | Sheets | Entries | Frames | Scripts | Gaps off the fill (bytes) | Tails stored |
|---|---|---|---|---|---|---|---|---|---|
| S1 | 174 | 40,728,492 | 174 | 504 | 1,336 | 32,869 | 4,611 | 430 (1,012) | 8 |
| S2 | 191 | 57,487,448 | 191 | 1,059 | 2,115 | 47,095 | 7,443 | 673 (1,640) | 0 |
| S3 | 244 | 67,592,984 | 244 | 1,432 | 2,407 | 53,050 | 8,255 | 530 (1,579) | 1 |
| PD | 140 | 39,935,652 | 140 | 1,328 | 1,336 | 29,088 | 3,352 | 29 (71) | 0 |

All 749 sprite files of the four discs rebuild byte-identical from the images, the two CSVs and the manifests; every frame comes out
of the encoder (none kept raw). The gaps off the fill are a few bytes each (room sheets put sets on multiples of 4,
some keep a stray word); the stored tails are sheets ending in a file's first sector (S1's small sheets), where the
sector buffer held another file. An edited frame (one pixel of CBP00 set 1) rebuilds to a file whose other frames and
sheets are unchanged and whose frame decodes to the edit. A run takes 2-4 minutes a disc.

## 6c. Combat models: the container and the textures (11 Nov 2026)

**The files** (X8PC*.BIN; S1's X8AN* animation files are another format, not here). A file holds one container (a
monster's, a summon's, S1's and S2's character files) or several at a fixed stride (S3 and the PD: X8PCnnX, a
character's sub-models; the stride is the model pack's, `combat_models`). A container: a 0x800-byte directory of
16-byte entries {offset, size, room, 0} ended by an entry of -1 (S1: 0), the rest zero; the chunks back to back from
0x800, each in its room (its size rounded up to 0x800, 0xFF after it; three S1 chunks have zeros). Chunk 0 is the
texture directory {0x14, count, total bytes, 0, 0} + per texture {width, height, offset / 8, (width / 8) << 8 |
height} (the offsets run on, the last field is VDP1's CMDSIZE: both follow from the sizes); chunk 1 the textures as one
word-LZSS stream, 16-bit colours back to back in directory order (bit 15 set, or colour 0); chunk 2 the meshes, 3 the
animation table, 4 on the animations. After the last container: zeros to the file's length (48 S3 / PD character
files end with one 0xFF). S1's 96 and S2's 62 dummy files ("dummy", "0") are a few bytes of text.

**The editable form** (`Work/data/<disc>/models/`): `textures/<FILE>_<container>.png`, a container's textures on one
RGBA sheet (alpha 255 = bit 15 set, 0 = colour 0); the chunks from 2 on (meshes and animations) as a glTF file per
container and the animation definitions' CSV (§6d); `chunks/<FILE>_<container>_<chunk>.bin` only for a chunk the
decoder could not reproduce (none on the discs, 12 Nov 2026); `manifests/<FILE>.json` (containers' offsets, chunk sizes,
each texture's size and place on the sheet, the model's machine part (§6d), the end entry, odd paddings, the bytes
after the last container, a dummy's content). Which model belongs to which character (tier, slot) or monster is
the data tables' `combat_models`, `monster_model_files` and `monster_aliases`; a model is named `<FILE>:<container>`,
and the packs' stride comes from the file.

**The writer** builds each container: the texture directory from the sheet's rectangles, the textures packed (§5),
the meshes and animations from the glTF (§6d), each chunk in its room with 0xFF, the directory from the sizes; the containers at their
offsets, zeros to the file's length. A container that outgrows the stride stops the writer (the pack's stride, X014,
must grow with it: the builder's).

**Round trip** (`Work/data/models_report_<disc>.txt`):

| Disc | Files | Bytes | Rebuilt byte-identical | Containers | Dummy files | Textures | Containers kept whole | Tail notes |
|---|---|---|---|---|---|---|---|---|
| S1 | 275 | 13,806,728 | 275 | 179 | 96 | 14,071 | 0 | 0 |
| S2 | 361 | 43,518,076 | 361 | 299 | 62 | 28,328 | 0 | 0 |
| S3 | 270 | 98,406,452 | 270 | 569 | 26 | 62,192 | 0 | 0 |
| PD | 270 | 99,780,646 | 270 | 576 | 19 | 63,418 | 0 | 0 |

Every X8PC file of the four discs rebuilds byte-identical from its texture sheets, chunk files and manifest. An edited texture (one pixel of S2's X8PC700) rebuilds to a file whose texture stream decodes to the edit and whose other chunks are unchanged.

## 6d. Combat models: meshes, hierarchy and animations (12 Nov 2026)

### 6d.1 The chunks (`tools/data/x8model.py` has the full layouts)

- **Chunk 2, the meshes:** {u32 list table (8), u32 hierarchy}; the list table: offsets of the part lists, -1 ended
  (list 0 the body, list 1 the weapon, lists 2-3 on a few fighters' models: Irene, Kahn, Frank, Hera, Robby and Cyclops; sf3tools: a monk's
  unarmed arm); a part list: 24-byte records {points, count, polygons, count, attributes, vertex normals}, -1
  ended. Points 16.16 (y down, the model facing -z); vertex normals 3 x s16 (1.0 = 4096); polygons {16.16 face
  normal, 4 u16 corners} (a triangle repeats a corner); attributes 12 bytes {flag (1: two-sided), sort and options
  (bit 2 texture, 3 lit, 6 near clip, 7 Gouraud, bits 0-1 the sort point), texture, VDP1 mode (0x100 mesh, 0x80 /
  0x40 end code and transparent pixel off, 4 Gouraud), colour (bit 15 + BGR), Gouraud table (0 on the discs), direction
  (low nibble 2 textured, 4 flat; 0x10 / 0x20 flip)}. In the file: header, list table, per part points, normals,
  polygons, attributes, then the part lists, then the hierarchy, each piece on 4 bytes with zero fill; 2,508 gaps
  on the four discs differ from that fill (a -1 and zeros before the part lists, four zeros between them, a -1 before
  a few parts, normal tables longer than their points), all kept in the manifest.
- **The hierarchy:** 0xFD a bone, 0xFE its end (the last one closes the root), 0x00 the next body part, 0x80 the next
  as an alternate (hidden at rest), other bytes a marker at the next 4-byte boundary: 3 words (a 16.16 position;
  0x09 chest, 0x10 grip, 0x11 tip, 0x20-0x27 and 0x01 effect points) or, for 0x30 (the weapon mount) and 0x81, 10
  words: position, quaternion x y z w, scale (sf3tools' reading; 1,066 of the discs' 1,093 mounts are (0, 0, 0, 1) and 1.0, the others turn the weapon by a unit quaternion or scale it). The k-th body part is list 0's record
  k; bone k (in 0xFD order) is the keyframe table's record k (all 1,623 models).
- **Chunk 3, the animations:** {16.16 centre, half size, u32 keyframe table}; definitions from +0x1C, 12 bytes
  {start frame (| 0x1000: on demand), frames, id, distance, u32 commands}, 0xFFFF ended; per definition its commands
  {frame, command}, 0xFFFF ended; per bone its keys (frame lists for position, rotation and scale; position x, y, z
  16.16; rotation x, y, z, w s16 with 1.0 = 16384 (16.16 in S1's X8PC700); scale 16.16); the keyframe table, 64
  bytes a bone, -1 ended. The resident definitions are windows of one timeline (Synbios: Idle 1-35, Counter 35-85,
  Block 85-105, Hurt 105-133: windows share their end frames; no key lies outside every window on the discs).
- **Chunks 4 on, the on-demand animations:** one per definition with 0x1000, in order (S1's character models have
  the flags but no chunks: the X8AN files hold those); each the same keyframe area (a u32 table offset first) packed
  as 16-bit words by X014 0x06099D24's scheme: {u32 words, u32 bit-stream offset from +4}, literals from +8; two
  channels in turn, each sample a zigzag delta from its channel's prediction (twice the last value less the one
  before), a 16-bit literal or, after a delta below 0x249, a code in the bit stream (n ones, a zero, 3n bits, plus
  (8^n - 1) / 7). **The packer** (`x8model.pack`: the literals, then the bit stream on the next 4-byte boundary, its
  last word filled with zero bits) writes every on-demand chunk of the four discs byte for byte (6,521 chunks, 2,127
  distinct).

### 6d.2 The editable form (`Work/data/<disc>/models/`)

| File | What |
|---|---|
| `gltf/<FILE>_<container>.gltf` (+ `.bin`) | the model in glTF 2.0. Y up, facing +Z: the Saturn's (x, -y, -z), a half turn (handedness and winding kept; 16.16 values are exact in the floats, the largest point is 192.7). Nodes in the hierarchy's order, named `<seq> bone <n>`, `<seq> part <n>` (`... alternate`), `<seq> marker 0x30` (its position, rotation, scale); the weapon's parts `list1 part <n>` under the weapon mount (no mount: under the root), other lists' parts `list<L> part <n>` under the root. A mesh per part, a primitive per material (`flat`, `flat two-sided`, `textured`, `textured two-sided`): positions, vertex normals, textured polygons' UVs mapping their whole texture from the container's sheet (`../textures/<FILE>_<container>.png`, nearest, alpha mask), flat polygons' colour as COLOR_0 (linear); quads as two triangles, triangles as one. An animation per definition (`<index> <name>`: `03 Attack close`): the bones' translation, rotation (x, -y, -z, w) and scale keys, 30 frames a second, times from the definition's start |
| `model_animations.csv` | the definitions, one row each: `file`, `container`, `anim` (its index), `id` (the animation: `0x30`, or a name: Idle, Hurt, Block, Attack close, Magic, Item, Attack at range, Counter, Special 1-3, Death, Weapon special, Extra; the remap: a definition given another id plays in that role), `start`, `frames` (its window on the timeline), `distance` (from the enemy), `loadable` (`yes`: a chunk of its own, loaded on demand), `commands` (`frame:command`; 0xFFnn plays sound nn); info: `id_name`, `command_names` (sf3tools' names: hold, weapon swoosh, special freeze, hit, dust poof, stop if dead, shield, glowing eyes, hand impact, muzzle flash), `gltf` (the animation's name) |
| `manifests/<FILE>.json`, a container's `model` | what glTF does not hold. `mesh`: the part lists' sizes; the attribute kinds (sort and option byte, VDP1 mode, Gouraud table, direction); per part `mat` (each polygon's material in the chunk's order: the primitives split them), `shape` (which corners repeat: 15 patterns), `kind`, `fn` (the face normals: the original tool's do not follow from the points, a recomputation matches 44%), `vpoint` (each glTF vertex's point), `crc` (the points and normals: moved ones recompute the part's face normals); the gaps off the fill rule. `anims`: centre, half size, rotation size, the resident windows' key fingerprints, the gaps; per on-demand chunk its definition, its time base where a key precedes the start (5 chunks) |

Not in glTF, so in the manifest: the quads (glTF has triangles), the sort point, near clip, Gouraud and lit bits and
the VDP1 mode (mesh transparency, end codes), the face normals' exact values, which part is an alternate (in its
name), the Saturn's distorted-sprite mapping of a texture onto a triangle (glTF shows the three corners' UVs; the
writer reads the texture and flips from them). OBJ + MTL would hold less still (no hierarchy, no animations), so
glTF it is.

### 6d.3 The writer

The hierarchy comes from the node tree (names, then order), the parts from the meshes. A part whose primitives still
have the extractor's vertices and triangles takes the manifest's corner and point maps (moved vertices move their
points; a moved point recomputes the part's face normals). A part edited further is rebuilt from its triangles:
points merged by position and normal, a triangle pair the extractor's way (a b c, a c d) a quad again, the others
triangles, the part's commonest attribute kind (or 0xC7 / 0x4AC textured, 0xC3 / 0x4C4 flat). Texture and flips come
from the UVs (the rectangle on the sheet they span, the corner the first vertex sits at), the colour from COLOR_0,
two-sided from the material. Animations: each definition's keys from its channels (frame = start + time x 30); the
resident ones merged into the one timeline (where two windows share a frame, an edited animation's key wins); each
on-demand one packed. The definitions come from the CSV. A structure that changed (other part, definition or bone
counts) drops the stored gaps.

### 6d.4 Round trip (`Work/data/models_report_<disc>.txt`)

| Disc | Files | Rebuilt byte-identical | Models in glTF | Parts | Polygons | With animations | Definitions | On-demand chunks decoded | Chunks kept as they are |
|---|---|---|---|---|---|---|---|---|---|
| S1 | 275 | 275 | 179 | 4,040 | 67,667 | 179 | 1,316 | 0 | 0 |
| S2 | 361 | 361 | 299 | 6,777 | 122,847 | 299 | 2,297 | 1,241 | 0 |
| S3 | 270 | 270 | 569 | 13,401 | 246,330 | 569 | 4,651 | 2,627 | 0 |
| PD | 270 | 270 | 576 | 13,578 | 249,581 | 576 | 4,699 | 2,653 | 0 |

Every X8PC file of the four discs (1,176) rebuilds byte-identical from its texture sheets, glTF files,
`model_animations.csv` and manifest; no chunk is kept as it is, every on-demand chunk (6,521) is unpacked, read and
packed again. A disc takes 1 (S1) to 11 minutes (S3, the PD). Edits (S3's X8PC00X, 12 Nov 2026): a point moved in
the glTF (its vertices) rebuilds a mesh in which only that point changed and the part's face normals were worked out
again (its corners and attributes the same, the other parts and containers byte-identical); a rotation key changed in `00 Idle` changes that key alone; a
distance changed in the CSV that definition alone; a quad's two triangles deleted leave the part one polygon short,
the 22 others kept; a head's textured primitive written as a modeller exports it (each triangle its own vertices,
quads split on the other diagonal, the triangles shuffled) comes back with all 23 textured quads on the same
texture and corners and its 2 triangles as triangles. Godot 4.5's glTF importer reads the files (nodes, meshes,
materials, the texture sheet, the animations). The glTF rules checked on every file hold (accessor bounds, index
ranges, strictly increasing key times, buffer alignment); about 0.4% of the rotation keys on the discs are not unit
quaternions (some idle keys hold (0, 0, 0, 0.5): S1's X8PC04A, S3's X8PC00X:11), kept as they are.

## 6e. Maps: MPD (12 Nov 2026, `tools/data/mpd.py`, `tools/data/mpdmodel.py`)

### 6e.1 The file

Loaded at 0x00290000 (a pointer is 0x00290000 + the file offset). **0x0000-0x2000, the header area:** u32 at 0 points
at the header's pointer, which points at the header (0x58 bytes on S1 / S2, 0x60 on S3 / PD; sf3tools' MPD_Header):
flags, pointers to the light palette (+0x04) and direction (+0x08), the palette adjustment (+0x0C), view distance
(+0x10), model switch groups (+0x14), texture animations (+0x18), gradient (+0x1C), ground animation (+0x20), the
chest, locked chest and barrel models (+0x24, +0x28, +0x2C), the model angles (+0x30), ignored textures (+0x38), the
ground and sky palettes (+0x3C, +0x40; S3 / PD: + texture palette +0x44, 8-bit texture list +0x48), the ground
plane's place (+0x44 / +0x4C), the camera and battle boundaries (+0x54 / +0x5C); the small tables it points at.
**0x2000:** the chunk directory, 32 x {u32 address, u32 size}: 20 entries used on S1, 22 on S2 on (one S2 and one S3
map 20; S1's SHIP2 18), the rest zero; an empty chunk has size 0 at the running address. **The chunks** follow from
0x2100 back to back, each on 4 bytes with zero fill; the file ends with the last (all 341 maps).

| Chunk | Holds | Packing |
|---|---|---|
| 1 | models (S1 always; S2 on the low-memory or extra set), pointers 0x0029xxxx (in place) or 0x060Axxxx | plain |
| 2 (or 20 with flag 0x8000) | the surface model: tile words (+0), vertex normals (+0x2000, 3 per vertex per block), vertex heights (+0xB600), 16 x 16 blocks of 4 x 4 tiles / 5 x 5 vertices | plain, 0xCF00 bytes |
| 3 | the animated textures' frames | word-LZSS streams back to back on 4 bytes |
| 5 | the surface data: walk corner heights (+0), cell words height << 8, flags, terrain (+0x4000), event grid (+0x6000) | word-LZSS, 0x7000 |
| 6-10 | textures: u16 count, u16 first id, {u8 w, u8 h, u16 offset} each, the pixels (16-bit; 8-bit on S3 / PD for the header's list) | word-LZSS |
| 11-13 | the chest, locked chest and barrel textures | word-LZSS |
| 14-15, 17-18 | ground (or background) and sky planes: a 512-wide 8-bit picture (or 8 x 8 tiles: flags 0x1000 / 0x0010) | word-LZSS |
| 16, 19 | the tiled plane's tile maps (64 x 64 blocks of words, tile number x 2) | word-LZSS |
| 19 (S1, flag 0x0080) | the Titan's model (Z_AS), chunk 10 its textures | plain |
| 20 | the models copied to 0x060A0000 (or the surface model) | plain |
| 21 | extra textures (S2 on) | word-LZSS |

**The model chunks** (sf3tools ModelChunk): {u32 walls header, u32 wall blocks, u16 instances, u16 0}, instances of
0x3C bytes (8 PDATA pointers: levels of detail, the discs repeat one; s16 position (the world position negated); u16
angles; 16.16 scale; u16 tag; u16 flags), u32 0; PDATAs {points, count, polygons, count, attributes} with the SGL
tables of §6d; the walls: {points, lines}, points {s16 x, z}, lines {u16 point, point, u16 angle, u8 ?, u8 flag (off
while story flag 0x200 + flag is set)}, 16 x 16 block pointers to u16 line lists ended by 0xFFFF. The pieces' order
and the bytes between them vary from map to map (the manifest keeps them). Two chunk-20s (the PD's MOVSEL, OPPREM)
were built for chunk 1's place (their pointers 0x0029214C...); chunk 20's instances may use chunk 1's PDATAs.
**Header models** (sf3tools WriteHeaderModels): per instance its tables and PDATA, the instance table {PDATA, s16
position, angles, 16.16 scale} (2 chests, 2 locked chests, 1 barrel), then 0x1B zero bytes.

**S1 / S2 scene code and the header (10 Dec 2026):** the S1 and S2 scene C (the drafts from the original files) names S2-layout offsets; on the converted maps the ground plane / light vector the scenes read is at +0x4C / +0x4E / +0x50, and the C names it `MAPHDR_S12(0x44 / 0x46 / 0x48)` (`decomp/include/map_header.h`, ENGINE_NOTES "Map header words 17-21 in S1/S2 scene C").

### 6e.2 The editable form (`Work/data/<disc>/maps/`)

| File | What |
|---|---|
| `<MAP>/cells.csv` | the 64 x 64 cells (chunk 5): `x`, `z`, `terrain` (0-15; `terrain_name` info), `flags` (0x40: a steep step allowed; 0x80 is set at run time), `event` (type << 4 \| id; `event_kind` info), `height`, the corner heights `tl`, `tr`, `bl`, `br` (1/16 cell) |
| `<MAP>/tiles.csv` | the surface tiles (maps with a surface model): `texture` (0xFF none), `rotation` (S3 / PD), `flip_h`, `flip_v`, `flat`, `other` (unknown bits 0x04 0x08 0x40) |
| `<MAP>/vertices.csv` | the surface model's 65 x 65 vertex heights (the block copies of a vertex agree but where flat tiles hold another value: those in the manifest) |
| `<MAP>/textures/<chunk>_<id>.png` | each texture: RGBA (16-bit, the sprites' alpha rule) or indexed (8-bit; the texture palette as a copy) |
| `<MAP>/frames/<n>.png` | the animated textures' frames (chunk 3) |
| `<MAP>/planes/<chunk>.png`, `planes/tilemap_<chunk>.csv` | ground / background / sky planes, indexed with their palette (the first picture showing a palette owns it); a tiled plane's 8 x 8 tiles 64 to a row and its tile map (tile numbers, blocks 4 across) |
| `<MAP>/<MAP>.gltf` (+ .bin) | the models: a node per instance under its set (`chunk 20`, `chest`, ...; `<set> inst <n>`, tag and flags in the node's extras), a mesh per PDATA (`<set> pdata <n>`), a material per texture (`texture <id>`, the map's PNG mapped A B C D) or `flat` (COLOR_0), `... two-sided`; Y up, the world's (x, height, -z); plus `surface (view only)`: the tiles at their heights (tiles.csv and vertices.csv are its source) |
| `<MAP>/walls_<chunk>.csv`, `wall_points_<chunk>.csv` | the walls: lines (`p1`, `p2`, `angle`, `unknown`, `flag`) and points (`x`, `z`) |
| `map_settings.csv` | one row per map: `flags` (info), view distance, model angles, ground plane place and angle, background x / y, light pitch / yaw, camera and battle boundaries |
| `manifests/<MAP>.MPD.json` | the header area's bytes with the parts the files hold left out (`holes`), the directory size, per chunk its kind and LZSS note, texture sizes, plane palettes' bit 15, the vertex normals (zlib, they agree on every copy), the texture animation table (its frame offsets follow the frames), per model chunk its layout (pieces, gaps), table sharing, instance records and per PDATA what glTF lacks (§6d's quads, kinds, face normals, vertex -> point maps) |

**What the map holds versus the scene file.** The map holds the event grid: which cells are exits (type 1),
step-on events (2), examine spots (3, 8-11, chests), prefetch exits (5), each with an id. What an id does is the
scene file's: the warp table (header +0x18) maps exit ids to destinations, the talk / map tables (set_talk, slot 1)
key examine and treasure actions by cell, arrivals (+0x30) give the entry points. Terrain, walk heights and walls are
the map's; the battle's terrain costs and land effects per movement type are the battle scene's (slots 37 / 38).

**The writer** rebuilds the header area (its bytes, then the palettes, the animation table, the settings and the
header models over them), each chunk from its files, the directory from the sizes. A texture or frame that packs
larger moves the chunks after it (the directory follows; pointers inside the low chunk 1 do not move: it comes
first). Unchanged meshes and instances come from the manifest's maps; an edited mesh is rebuilt from its triangles
(two triangles sharing the first corner and the diagonal a quad again, the commonest attributes), a moved node from
its translation, rotation and scale; a node added as `<set> inst <n>` adds an instance, a deleted one removes it.
Edited walls get their block lists worked out again (sf3tools' rule: the 128-unit square widened by 63). An edited
height does not recompute the vertex normals (`tools/mpd/mpd_edit.py` does, in place).

### 6e.3 Round trip (`Work/data/maps_report_<disc>.txt`)

| Disc | Maps | Bytes | Rebuilt byte-identical | Textures | Model chunks (instances, PDATAs, polygons) | Walls | Chunks kept as they are |
|---|---|---|---|---|---|---|---|
| S1 | 109 | 26,074,784 | 109 | 10,718 | 109 (29,476, 35,580, 183,252) | 11,051 | 5 (SHIP2's, an older layout) |
| S2 | 119 | 28,593,588 | 119 | 12,421 | 121 (35,882, 44,028, 226,628) | 13,366 | 0 |
| S3 | 98 | 23,883,888 | 98 | 10,795 | 98 (27,065, 31,336, 165,872) | 10,405 | 0 |
| PD | 15 | 2,080,548 | 15 | 1,082 | 16 (1,477, 1,776, 12,176) | 451 | 0 |

Every word-LZSS stream (chunks 3, 5-19, 21) re-encodes byte for byte (no tail note). Edit test (PD FIELD, 12 Nov
2026): a cell's terrain, a tile's flip, an instance moved 16 units in the glTF and a texture pixel each change their
own bytes alone (the texture chunk grew 12 bytes, the chunks after it moved; the header area unchanged).

## 6f. Combat stages and backgrounds (12 Nov 2026, `tools/data/stages.py`)

**X2STnnn.BIN** (X014 0x0608F754 loads it; `decomp/s3/x014.c`): a 0x800-byte directory of 3 entries {offset, size,
room, 0}, the chunks from 0x800 each in its room (0xFF fill). Chunk 0, the backdrop (x014_backdrop draws it twice as
wide into VDP2's bitmap): 256 colours and 256 x 128 pixels (S1: a 4-byte header, 128 or 256 colours, 512 x 128).
Chunk 1, **the ground is geometry** (not placements of pictures): {u32 placements, u32 parts}; placements 32 bytes
{s16 part, s16 angles x, y, z, 16.16 position, 16.16 scale} ended by part -1 (x014_stage_draw: T Rz Ry Rx S); parts
are SGL PDATAs (offsets from the chunk) whose textured polygons use the stage's textures. Chunk 2, the textures:
{0x14, count, bytes, 0, 0}, 8-byte entries {w, h, offset / 8, (w / 8) << 8 | h}, one word-LZSS stream (S1, S2 and
S3's X2ST037 / X2ST910: a word in front, 0x14 + 8 x count, and the stream's length before it). S1's 4 and every
X2ST000's "dummy" files: text, or an empty stage whose texture stream packs the text 'dummy'.

**BTLENKEI.DAT** (S2, S3, PD): 64 KB slots, entry n at n << 16 (S2: after a 0x800-byte directory {offset, size, room,
0}, derived): 256 colours and a 512 x 256 picture as one word-LZSS stream; the rest of a slot zero (S2: the original
tool's leftovers, kept). **X4ENnnn.BIN** (S1): 256 colours (bit 15 clear) and the 512 x 256 picture, plain; 11
'dummy' files.

**The editable form:** `stages/<FILE>/backdrop.png` (indexed, its palette), `stages/<FILE>/textures/<n>.png` (RGBA),
`stages/<FILE>/<FILE>.gltf` (a mesh per part, a node per placement `stage inst <n>`, the maps' conventions),
`stages/manifests/<FILE>.json`; `backgrounds/<FILE>_<n>.png` (indexed, the entry's palette; bit 15 in the manifest),
`backgrounds/manifests/<FILE>.json`. Which stage and background a battle and terrain use: the data tables'
`battle_scenery`, `terrain_stages` and S1's `s1_battle_scenery`, `s1_scenery_stages`, `s1_gdi_terrain`
(`DATA_TABLES.md` §9b).

**Round trip** (`Work/data/stages_report.txt`): every file byte-identical on all four discs.

| Disc | Stage files | Stages (dummies) | Textures | Parts (polygons) | Placements | Backgrounds |
|---|---|---|---|---|---|---|
| S1 | 56 | 52 (4) | 224 | 138 (780) | 912 | 40 X4EN files: 29 pictures, 11 dummies |
| S2 | 58 | 58 | 274 | 222 (1,289) | 1,073 | BTLENKEI: 34 |
| S3 | 58 | 58 | 222 | 153 (834) | 967 | BTLENKEI: 41 |
| PD | 68 | 68 | 230 | 172 (890) | 986 | BTLENKEI: 51 |

## 6g. Sound: tone banks (TON), sequence banks (SEQ) and SOUND.DAT (12 Nov 2026, `tools/data/tones.py`, `songs.py`, `sounddat.py`)

The module docstrings have the full layouts; the 68000 driver that reads them is `decomp/drv68k`.

**TON.** u16 offsets {mixer tables, velocity tables, PEG tables, PLFO tables, voice 0, ...} (the first is the offset
table's size); the tables back to back (entries 18, 10, 10, 4 bytes); the voices back to back: 4 bytes {b0, b1,
layers - 1, b3}, 0x20 bytes a layer {key_lo, key_hi, SCSP slot registers 0-10, +0x18 direct level / pan, +0x19 base
note, +0x1A fine tune, +0x1B / +0x1C the modulation sources the driver places into reg 7 (lv3.c), +0x1D / +0x1E /
+0x1F the velocity, PEG and PLFO entries}; then the samples (signed PCM, 16-bit big-endian or 8-bit), each at an even
address that registers 0-1 give from the bank's start, its loop in registers 2-3.
- Layers share samples (S1 SE.TON: 322 layers, 18 samples); on every disc the layers of one sample agree in bit depth,
  loop start and loop end and differ only in the loop mode, so the loop is the sample's (the WAV's) and the mode the
  layer's. The bytes between and after the samples (a sample's unplayed frames past its loop end, the alignment, S1
  SE.TON's unreferenced 4,960 bytes) are kept in the manifest in place.

**SEQ.** u16 song count, u32 offsets; each song at an even offset (a 0 byte after an odd one, the file too; S1
JINGLE.SEQ ends in 2,779 zero bytes to 8 KB); the song header {resolution, tempo events, data offset (always 8 + 8
x tempo events), the loop's tempo event (8 + 8 x its index)}, the tempo events, the events (notes, 0x81 references,
0x82 loop markers, 0x83 end, 0x88-0x8F gate extensions, Ax-Ex). References always point back at an event of the same
song and replay no reference or end; the statuses on the discs: notes (6 with status bits 5-4 = 2), Bx, Cx, Ex,
0x81-0x83, 0x88-0x8F; no Ax or Dx.

**The editable form** (`Work/data/<disc>/sound/`):

| File | Holds |
|---|---|
| `tones/<STEM>/<n>.wav` | each sample in address order: mono, 8-bit or 16-bit as stored, 44,100 Hz; the smpl chunk's loop = loop start and end (the WAV's last frame is the loop end); unity note and loop type copied from the first layer for viewing only |
| `tone_voices.csv` | file, voice, b0, b1, b3 |
| `tone_layers.csv` | file, voice, layer, key_lo, key_hi, sample (the WAV's number), every other bit field of the layer raw: reg0_x (bits 15-11), sbctl, ssctl, loop_mode; d2r, d1r, eghold, ar; reg5_x, lpslnk, krs, dl, rr; reg6_x, stwinh, sdir, tl; mdl, mdxsl, mdysl; reg8; lfore, lfof, plfows, plfos, alfows, alfos; reg10_x, isel, imxl; disdl, dipan, base_note, fine_tune (signed), mdx_src, mdy_src, velocity_table, peg_table, plfo_table |
| `tone_tables.csv` | file, table (mixer, velocity, peg, plfo), entry, data (hex) |
| `songs.csv`, `song_tempos.csv` | file, song, resolution, tempo_loop; file, song, index, ticks, us_per_beat |
| `songs/<STEM>.csv` | one row per event as stored: song, event, tick (info), status (hex), kind and channel (info), v1-v3, step; a reference's v1 is the event number it replays from |
| `tones/manifests/`, `songs/manifests/` | the bytes between and after the samples, the bytes after the last song |

The writers work out every offset, sample address, the 8-bit flag and the loop registers from the WAVs and rows: a
WAV can grow, shrink, change bit depth or lose its loop (then 0 to the last frame); a new WAV number is placed after the
others; a WAV's rate is not used (the pitch is the layer's base note and fine tune). Events are taken in the order of
their numbers, so an inserted event takes a number between two (137.5) and references keep pointing at their events.
Edit tests (12 Nov, S3): a layer's ar and tl, a shorter sample with a new loop, a new 8-bit sample for one layer, a
control value, a note inserted before a referenced block: each changed only its own bytes (the inserted note moved the
references and the next song's offset with it).

**SOUND.DAT** (S2, S3, PD; 116,672 bytes, loaded to sound RAM 0x25A4E040, ending at 0x25A6A800). The 68000 driver
finds its parts through SOUND.ENV's area map (+0x7E00: 8-byte entries {kind << 4 | bank, u24 address, 0, u24 size},
0xFF ends; kind 0 a tone bank, 1 a sequence bank, 2 the DSP program, 3 and 4 work areas). The areas that fall inside
SOUND.DAT tile it with no gap: the DSP program (1,344 bytes, named DELAY.EXB inside), tone bank 1, SEQ banks 0-2 (S3 and
the PD: 0 the effects, 1 the jingles, 2 the resident songs; S2: 0 the jingles, 1 the effects, 2 the resident songs).
`tools/data/sounddat.py` splits it; the banks are more files for `tones.py` and `songs.py` (`SOUND.DAT.TONE1`,
`SOUND.DAT.SEQ0`-`SEQ2`: `tones/SOUND.DAT.TONE1/`, `songs/SOUND.DAT.SEQ<n>.csv`, their rows in the same CSVs; an area's
bytes past its bank are the bank's tail in its manifest); `sound/manifests/SOUND.DAT.json` keeps the load address, the
areas (from SOUND.ENV) and the DSP program (effect microcode, a blob). The writer puts each bank at its area: a
shorter bank is filled with zeros to the area's end, a longer one is refused (the area map is SOUND.ENV's; growing
an area means moving the ones after it in that map, not done). Edit test (12 Nov, S3): a layer's tl and a note's
velocity changed one byte each; a sample grown past the tone area's end was refused. Run order: `tones.py`,
`songs.py`, then `sounddat.py`.

**Round trip** (`Work/data/tones_report.txt`, `songs_report.txt`, `sounddat_report.txt`): every file byte-identical on
all four discs; SOUND.DAT's banks counted with the files.

| Disc | TON banks | Voices / layers / samples | WAV bytes | SEQ banks | Songs | Events | SOUND.DAT |
|---|---|---|---|---|---|---|---|
| S1 | 11 | 132 / 352 / 45 | 548,706 | 20 | 155 | 48,610 | - |
| S2 | 12 + 1 | 148 / 380 / 49 | 591,996 | 20 + 3 | 191 | 61,016 | identical |
| S3 | 12 + 1 | 155 / 412 / 49 | 591,996 | 30 + 3 | 233 | 104,453 | identical |
| PD | 12 + 1 | 155 / 412 / 49 | 591,996 | 30 + 3 | 233 | 104,453 | identical |

Output: 14.1 MB for the four discs (`Work/data/<disc>/sound/`).

## 6h. Voice clips: VOICE.DAT, VOICEEG.DAT (12 Nov 2026, `tools/data/voices.py`)

X039 (Sega's PCM voice library) streams a clip from a start sector (export 0: file id, sector). The file is the clips
back to back, each starting on a sector (0x800 bytes):

- **The header sector:** {u32 frames, u32 channels (1), u32 bits (8), 80-bit extended sample rate}, zeros to 0x800
  (X039's header parse takes 1-2 channels, 8 or 16 bits and the rate's integer part). The file's first sector is clip
  0's header: there is no file header beyond it.
- **The samples:** signed 8-bit mono PCM (silence 0x00), zero-filled to the sector's end.
- **The gap:** one zero sector before the next clip, after every clip but one (S2, S3, PD VOICE.DAT clip 55: none).
- **The rate:** 22,050 Hz, except S2, S3, PD VOICE.DAT clips 6 and 55: 22,254.545 Hz (the 80-bit value is kept in the
  manifest; the WAV holds 22,254).
- Clips: S1 134, S2 313, S3 and the PD 547 (VOICE.DAT), 7 (VOICEEG.DAT). X018's sound-test list is the clip starts in
  order on every disc (S2's has one entry more, the 0 after it); every sector the tables and the code literals name
  starts a clip.

**The editable form** (`Work/data/<disc>/sound/voices/`): `<STEM>/<nnn>.wav` one per clip in file order (mono 8-bit,
the header's rate); `manifests/<FILE>.json` the frames, gap and checksum of each clip, the exact rate where it is not
an integer (and any non-zero bytes after a clip's samples or in its header: none on the discs). The writer lays the
clips out from the WAVs: a clip may grow or shrink and the clips after it move by whole sectors; a new WAV number goes
after the others, a removed WAV drops its clip; mono 8-bit WAVs only (X039's 2-channel and 16-bit layouts are not
verified). The tables that name clips (`DATA_TABLES.md` §9g) hold `VOICE.DAT:<n>` and are written from the built
file's starts. Edit test (12 Nov, S3): clip 10 two sectors shorter: the clips after it moved two sectors and are
otherwise identical; the four tables' sectors after clip 10 moved by two, their lengths kept; a 16-bit WAV was refused.

**Round trip** (`Work/data/voices_report.txt`): every file byte-identical.

| Disc | File | Bytes | Clips | WAV bytes |
|---|---|---|---|---|
| S1 | VOICE.DAT | 4,792,320 | 134 | 4,124,994 |
| S2 | VOICE.DAT | 14,096,384 | 313 | 12,518,474 |
| S3, PD | VOICE.DAT | 25,839,616 | 547 | 23,084,060 |
| S3, PD | VOICEEG.DAT | 870,400 | 7 | 833,298 |

Output: 67 MB for the four discs.

## 6i. Raw pictures: SPR, S1's logo BIN files, DEBUG.FNT (12 Nov 2026, `tools/data/pictures.py`)

Bare big-endian 15-bit words (bit 15, then blue, green, red, 5 bits each), row after row, no header. The widths are
measured, not traced to the loaders: every width (multiples of 8 to 1,024) was tried and the rows match their
neighbours far best at one width that divides the file (and the pictures look whole: NOWLOAD's "Now Loading ...",
ENDING's two figures). LOGO.SPR goes to 0x25C30000 (X002's opening, S3 0x0602D1D0), NOWLOAD.SPR to 0x25C20000 (1ST's
main): VDP1 RAM, drawn as sprites whose command sizes were not read.

| File | Discs | Width x rows | PNG |
|---|---|---|---|
| LOGO.SPR | all | 320 x 224 | RGB |
| ENDLOGO.SPR | all | 320 x 224 (S2 320 x 240) | RGB |
| MODESEL, MOVIESEL, MOVSEL2.SPR | PD | 320 x 224 | RGB |
| HAJUNOMA.SPR | PD | 320 x 232 | RGBA |
| ENDING.SPR | S3, PD | 320 x 448 (two pictures of 224 rows) | RGBA |
| TOMEGA.SPR | S1 | 224 x 896 | RGB |
| NOWLOAD.SPR | all | 192 x 34 | RGBA |
| KODERA.SPR | S1 | 40 x 40 | RGBA |
| LOGOBG.BIN | S1 | 320 x 240 | RGB |
| LOGOBLK, LOGONEW, NSLOGO.BIN (the logo) | S1 | 304 x 112 | RGBA |
| NSLOGOS.BIN | S1 | 304 x 112 | RGB |
| THREE, THREES.BIN (the "III") | S1 | 104 x 104 | RGBA |

**The editable form** (`Work/data/<disc>/pictures/`): `<FILE>.png`, RGB where every word has bit 15 set, else RGBA as
the sprite sheets (alpha 255 bit 15 set, 0 the word 0, 128 a colour without bit 15); `manifests/<FILE>.json` the width,
height, mode and checksum. The writer takes the pixels back to words; a different size is refused (the code draws
the stored size).

**DEBUG.FNT** (8,192 bytes, the same on every disc; 1ST's main loads it to VDP2 RAM): 128 cells of 8 x 8 pixels, one
byte a pixel (VDP2's 256-colour cells), in ASCII order (cell 0x41 is 'A'); the bytes are colour numbers (0, 7, 8 on the
discs), the colours VDP2 colour RAM's. `DEBUG.FNT.png`: 16 cells a row (128 x 64), indexed, with a viewing palette
(the 16 CGA colours, then grey; not the game's); the writer takes the indices cell by cell.

Round trip (`Work/data/pictures_report.txt`): S1 13, S2 4, S3 5, PD 9 files byte-identical (1 MB of PNG); a changed
font pixel changed its one byte. Edit test (S3): one pixel of LOGO (RGB) and two of ENDING (a colour without bit 15, an opaque white) changed
only their words; a picture a row short was refused. Not here: STTL1.SPR (442,368 bytes; the chapter title cards 288
wide below a block of another layout at the top).

## 7. Editable forms: the conventions

The user's decision (11 Nov 2026): **CSV is only for the data the user edits and remaps, not for format internals.**
Every format splits three ways:

- **Images (and later geometry, sound, video) for the content.** Indexed PNG with its palette inside for 8-bit
  pictures that own a palette (KAO sheets, BTLENKEI later); RGB PNG for 15-bit pictures with bit 15 always set
  (FACE64); RGBA PNG for 15-bit pictures where bit 15 varies per pixel (sprites, model textures: alpha 255 = set, 0 =
  colour 0, 128 = a colour without it). Colours convert exactly (5 bits: v << 3 | v >> 2). A **shared palette** is a
  machine value unless the user would edit it as a palette: FACE32's and the icons' are machine values (in the
  manifest; each PNG carries a copy for viewing, the writer takes the indices). Geometry: glTF 2.0 (`.gltf` +
  `.bin`, textures referenced from the format's PNGs; the combat models, §6d: OBJ would lose the hierarchy and the
  animations); sound: WAV; video: video files.
- **Mappings in CSV, with the data tables** (`tools/data/art.py`, `DATA_TABLES.md` §9a): which portrait, sprite sheet,
  icon or model belongs to which character, tier, NPC, monster, item or spell, plus properties a user genuinely edits
  (a sprite's id, scale and shadow, the animation timings: `sprite_entries.csv`, `sprite_animations.csv` beside the
  sprites; a combat model's animation definitions: `model_animations.csv` beside the models). Per disc with raw ids like the other tables (`Work/data/<disc>/<table>.csv`), merged by
  `tools/data/merge.py` under the project's ids (`Work/data/merged/`). A mapping names an **asset**:
  `<FILE>:<n>` (a KAO block, a FACE64 slot, an icon, a sprite sheet, a model's sub-model); in the merged tables
  `<disc>/<FILE>:<n>`.
- **Format internals in machine files**: one JSON manifest per original file beside its images
  (`<format>/manifests/<FILE>.json`, `tools/data/manifest.py`): offsets, order, padding, the bytes nothing reads, the
  stale sector bytes, compression notes, table layouts. The art tables' leftovers (the 'none' forms a few entries use,
  row orders, model strides) are `Work/data/<disc>/art/<table>.json`. The tools read and write them; the user never
  opens them.
- **The writers** rebuild each file from the images and manifests (and the mapping CSVs) alone; compression through
  `tools/data/lzss.py`; padding as the disc has it. Values a mapping implies (file ids, offsets, sectors, sizes) are
  worked out from where the assets are in the built files, so moving or growing a picture needs no CSV edit. The
  extractor proves the round trip on every file of every disc before a format counts as done.

## 8. Code still to decompile

1ST, the modules, the scene files, the 68000 sound driver and X039 / X009 / X049 are done (`MODULES.md`). Still
machine code:

| Code | Disc | Size | Blocks | Note |
|---|---|---|---|---|
| EFFECT.BIN | S3 | 2,260,992 bytes (1.08 MB used) | 69 x 32 KB | spell and special effects; SH-2, linked against X014; loaded to 0x06048D00. **In progress (12 Nov 2026)**: the shared library in C in all 69 blocks, blocks 6, 28, 32 wholly (`decomp/s3/effect`, `tools/decomp/effects.py`; handover `Work/runs/effect_decomp_notes.md`) |
| EFFECT.BIN | PD | 2,359,296 bytes (1.14 MB used) | 72 x 32 KB | the PD's set (none of its blocks equals one of S3's) |
| X3*.BIN | S1 | 727,256 bytes | 55 files | S1's effect overlays (S1 engine; S3's EFFECT.BIN replaces them, `S1_S2_GAPS.md`) |
| X3*.BIN | S2 | 846,012 bytes | 60 files | S2's (X3ELEM5 the same as S1's) |
| X004.BIN | all | 1 file each | 1 | dead (`MODULES.md`): kept as it is |

Not processor code but a program: SOUND.DAT's DSP microcode (S2, S3, PD). The model files hold none (§2).

## 9. Order of work

Value to the user's editing and to the builder, against difficulty. Done (11-12 Nov 2026): the portraits (§6), the
icons (§6a), the art mappings (`DATA_TABLES.md` §9a), the sprite sheets (§6b), the combat models: containers and
textures (§6c), meshes, hierarchy and animations (§6d), and SF3's LZSS end rule (§5).

| # | Format | Value | Difficulty | Why this place |
|---|---|---|---|---|
| ~~1~~ | icons (ITEM_CG, BOTAN_CG) | done | | §6a |
| ~~2~~ | face and sprite reference tables | done | | `DATA_TABLES.md` §9a (S1's sprite rows not yet) |
| ~~3~~ | chp / chr sprite sheets | done | | §6b |
| ~~4~~ | model / model_char meshes and animations | done | | §6c, §6d (S1's X8AN animation files not yet) |
| ~~5~~ | scene tables (battle tables, warps, NPC lists, talk tables), shops, scene table | done | | `DATA_TABLES.md` §9c, §9d (terrain rules, map objects, monster sets, scene objects, bookcase: 12 Nov) |
| ~~6~~ | mpd maps | done | | §6e |
| ~~7~~ | battle_bg, stage | done | | §6f, `DATA_TABLES.md` §9b |
| ~~8~~ | text as CSV | done | | `DATA_TABLES.md` §9e (the Japanese originals; kanji stay glyph codes) |
| ~~9~~ | seq / ton, sound_dat, voice | done | | §6g, §6h, `DATA_TABLES.md` §9f, §9g |
| 10 | spr, picture_bin, illust, jijijane, mgcircle, overlay_x4, effect_table, font_debug, BOTAN_CG | low | unknown | the SPR pictures, picture_bin and font_debug done (§6i), BOTAN_CG done (§6a); next: STTL1, then the unknown ones |
| 11 | movies | low | standard format | copy unless edited; outside encoder |
| - | EFFECT.BIN, X3 | (code) | - | decompile (§8), not a data format |
