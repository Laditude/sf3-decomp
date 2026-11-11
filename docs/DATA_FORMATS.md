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
| `tools/data/portraits.py` | the portraits (KAO, FACE32, FACE64) of every disc -> `Work/data/<disc>/portraits/` (CSV + PNG), the round trip, `Work/data/portraits_report.txt`; `--build SRC OUT` rebuilds the files from an edited copy |
| `tools/data/lzss.py` | SF3's word-LZSS: decoder, the encoder that writes SF3's own streams, tail notes (§5) |
| `tools/data/pngio.py` | a small PNG reader and writer (zlib only: runs under `python -I`, no Pillow) |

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
| **Decoded with round trip** (CSV + files -> the disc's bytes, all four discs) | kao, face32, face64 (§6); the game-data tables inside the modules (`DATA_TABLES.md`) |
| **Round trip without CSV** (a writer reproduces the bytes, the editable form is not CSV yet) | text (X5: `tools/text`, all 251 translated banks byte for byte); the word-LZSS streams of battle_bg, mpd chunk 5 and the model textures (§5) |
| **Decoded one way, writer valid but not byte-identical** | chr, chp (`tools/randomizer/chpenc.py`: frames re-encode and decode the same); model / model_char (`tools/randomizer/makepack.py`: 382 of 384 meshes byte for byte, textures recompressed); mpd (`tools/mpd/mpd_edit.py` edits in place); seq / ton (`tools/music/soundlib.py` builds new ones); battle_bg_s1 (converted to BTLENKEI entries) |
| **Decoded one way** | battle_bg, icons (ITEM_CG), stage (the port's converters), scene tables (`tools/decomp/scenes.py`, `tools/editor/original.py` edits battle tables and warps in place) |
| **Partly understood** | sound_dat, voice, movie (standard Sega FILM / Cinepak, no decoder of ours), spr and picture_bin (raw 15-bit pictures, sizes partly known), model_anim_s1, font_debug |
| **Unknown** | overlay_x4, effect_table (X9EFFDAT), mgcircle, jijijane, illust, icons' BOTAN_CG |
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
- **Status:** decoded one way. **Editable form:** `stages.csv` (chunk list, placements as rows), the floor page and
  each texture as PNG. **Missing:** placements' fields, a writer.

### 4.3 battle_bg (BTLENKEI.DAT) and battle_bg_s1 (X4ENnnn.BIN): combat backgrounds

- **Holds:** BTLENKEI: 64 KB entries (entry n at n << 16; S2 has a 0x800-byte header first): a 256-colour palette
  then word-LZSS 8-bit pixels. S1's X4ENnnn: palette + uncompressed 8-bit pixels, one file a background (X4EN000 is a
  6-byte "dummy").
- **Referenced by:** X014's background records (S3 0x06090524 loads entry n; S2 0x060999A0; the PD's file 9 entries
  41-50); S1 by scenery number.
- **Known:** `ENGINE_NOTES.md` (battle backgrounds, X4EN); `tools/port/port_scenes.py` (S1 -> BTLENKEI entries),
  `tools/monsters/mixbank.py`. The encoder of §5 rewrites all 41 of S3's entries' streams byte for byte.
  **sf3tools:** BTLENKEI_File (read).
- **Status:** decoded one way. **Editable form:** one indexed PNG per entry (its palette in the PNG), `backgrounds.csv`
  (entry, size, tail note). Next after portraits: the same pattern. **Missing:** S2's header, the writer.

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
  The encoder of §5 reproduces the texture streams (41 of 41 tested on S3, 10 with a tail note): textures can round-trip
  now. **sf3tools:** X8PC_File (read, write, chunk commit), X8AN_File, ModelConverter (glTF), X8PC_Analyzer.
- **Status:** decoded one way; writer valid, not yet byte-identical as a whole.
- **Editable form:** `models/<file>/`: `model.csv` (chunks), `textures.csv` + one PNG per texture (VDP1 RGB555, the
  directory's sizes and modes in the CSV), `meshes.csv` / a geometry file per sub-model (glTF, or OBJ with the
  polygon attributes in CSV: the SGL attribute words, colour, texture, sort mode), `bones.csv` (hierarchy, offsets),
  `animations.csv` (one row per key: animation, bone, frame, values). The writer packs chunks in directory order.
- **Missing:** a byte-identical container writer (start with chunks raw + textures, then meshes, then animations);
  the geometry export and import; X8AN's layout (S1 only; dropped from builds, `S1_S2_GAPS.md`).

### 4.7 chr (X<scene>.CHR) and chp (CBPnn, CBFnn, CBWnn, CBEnn, ENEMY*.CHP): sprite sheets

- **Holds:** entries of 0x18 bytes {sprite id, width, height, directions, ..., frame table +0x10, animation table
  +0x14} until 0xFFFF, then frames: a bit stream with a 125-colour recent ring, literal colours and gamma-coded runs
  (`tools/randomizer/chpenc.py`). CHR: a room's, cutscene's or battle's sheet. CHP: CBP the map and HUD figures, CBF
  the field sets per tier, CBW the leaders' 66-frame sets, CBE S1's enemies, ENEMY / ENEMYS the monsters'.
- **Referenced by:** CHR: X002's scene table (CHR column), battle sheets under 0xC8 + alias. CHP: X007's party rows
  (0x0605C650, CBP), X022's field rows (0x06075EE0, CBF), X008 0x0605B0F4 (CBW), X007 0x0605CCE0 (ENEMY.CHP),
  0x0605CFE0 (ENEMYS.CHP), as {sector, size / 16}.
- **Known:** `tools/port/chpset.py`, `tools/recolour/chp.py`, `tools/monsters/sets.py`, `chpenc.py` (encoder: frames
  decode the same, bytes differ). **sf3tools:** CHR_File / CHP_File (read), CHRTool (compile, decompile, sheets),
  sf3sprites (sheets as PNG).
- **Status:** decoded one way, writer valid but not byte-identical.
- **Editable form:** `sprites/<file>.csv` (one row per sprite: id, size, directions, animations as frame lists and
  timings) + one PNG sheet per sprite (frames on a grid, the CSV gives each frame's cell). Shared CBF/CBW sets are one
  sheet referenced twice.
- **Missing:** SF3's own frame-encoder choices (as §5 did for LZSS: find the rule, note the exceptions), the
  animation table's fields.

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
- **Status:** decoded one way, partial writer. **Editable form:** `maps/<map>/`: `map.csv` (header, chunk list),
  `cells.csv` (x, z, four corner heights, terrain, slope, event id), `tiles.csv` (x, z, texture, flips, rotation),
  textures as PNG, models as geometry files like §4.6, `animations.csv`. **Missing:** the other chunks' fields (use
  sf3tools as the reference), a whole-file writer.

### 4.10 movie (*.CPK, S2's EDCPK.DAT)

- Sega FILM 1.09 containers: Cinepak video, PCM audio (`ENGINE_NOTES.md` movies, `DISC_BUDGET.md`). Referenced by
  X009 / X049 tables (opening, endings; S1's END01-33; S2's endings as offsets into EDCPK.DAT).
- **Status:** partly understood (a standard format; `tools/video/film.py` writes placeholder FILMs).
- **Editable form:** the stream copied as it is plus `movies.csv` (file, frames, rate, size); an edited movie is
  a video file the writer encodes to Cinepak (an outside encoder such as ffmpeg). Byte-identical only when unedited.
  Low priority.

### 4.11 Sound: seq, ton, sound_env, sound_dat, voice

- **SEQ / TON:** songs and instrument banks (`MUSIC_AUDIT.md`, `AUDIO_EDITOR.md`); ids through 1ST's group and tone
  tables (0x06021558, 0x06021650) and the scene table's music column. Nearly all shared across discs. Tools:
  `tools/music/seq.py`, `soundlib.py` (builds new SEQ/TON), the audio editor. **Editable form:** `songs/<seq>.csv`
  (one row per event: track, tick, kind, values), `tones/<ton>.csv` (voices, envelopes) + one WAV per sample.
  **Missing:** a byte-identical writer of the disc's files.
- **SOUND.ENV:** the 68000 sound driver plus its area map (boot loads it, GFS 0x1B4); code, decompiled
  (`tools/drv68k`).
- **SOUND.DAT** (S2, S3, PD): the SCSP DSP program, tone bank 1 and SEQ banks 0-2 (`MUSIC_AUDIT.md` 1.3). The DSP
  program is effect microcode, not SH-2 or 68000 code. Partly understood.
- **VOICE.DAT / VOICEEG.DAT:** PCM clips with a clip directory (X039's table 0x0608A00C; X045 picks combat voices).
  **Editable form:** `voices.csv` (clip, rate, loop) + one WAV a clip. Partly understood.

### 4.12 Pictures: spr, picture_bin, illust, jijijane, font_debug

- **SPR:** raw 15-bit pixels: 143,360 bytes = 320 x 224 (LOGO, ENDLOGO, the PD's MODESEL / MOVIESEL), S2's ENDLOGO
  153,600 = 320 x 240; STTL1, TOMEGA, NOWLOAD, KODERA, HAJUNOMA, ENDING: sizes to find in their loaders.
- **picture_bin** (S1): LOGOBG 320 x 240 raw; LOGOBLK, LOGONEW, NSLOGO(S) 68,096 bytes and THREE(S) 21,632: unknown.
- **ILLUST.ILD** (PD, 14 MB, the illustration gallery): an offset table at the top; unknown inside.
  **JIJIJANE.DAT** (S3, PD; played after the ending): not word-LZSS; unknown. **DEBUG.FNT:** an 8 KB font.
- **Editable form:** PNG per picture + `pictures.csv` (file, width, height, depth, palette). Low priority.

### 4.13 icons (ITEM_CG.DAT, the PD's BOTAN_CG.DAT)

- ITEM_CG: the item and spell icons, word-LZSS each, at X011's 300 u32 offsets (palette in X003); file 0xE5.
  `tools/items/export_items.py` decodes; sf3tools ITEM_CG_File reads and writes. BOTAN_CG (PD): its start decodes as
  word-LZSS (512 words); unknown otherwise.
- **Status:** decoded one way. **Editable form:** `icons.csv` (icon, offset, tail note) + one PNG an icon; the
  offsets go to the items table's `icon_offset`. High value, easy: the portraits' pattern.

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
hero_list, monsters, monster_aliases, the friendship tables, element_bonus, weapon_ranks.

Not yet CSV (all decoded somewhere; same pattern as `DATA_TABLES.md`):

| Table | Where (S3) | Known from | Value |
|---|---|---|---|
| scene table (location, X1, battle, X5, music, MPD, CHR) | X002, 16-byte rows | `ENGINE_NOTES.md` "Scene table and scripts" | high (every room's files) |
| shops (41 lists of items) | X023 shop table | `ENGINE_NOTES.md` "Shops", `SCENE_API.md` | high |
| battle tables (units, placements, AI, zones, paths, terrain costs) | each battle's X1 | `BATTLE_TABLES.md`, `tools/editor/original.py` | high |
| warps, arrivals, talk tables, NPC lists | each field X1 (+0x18, +0x30, set_talk) | `ENGINE_NOTES.md`, `SCENE_API.md` | high |
| dialogue face table (face -> KAO file, offset, size) | X022's last 3,600 bytes (S1, S2: 3,072) | §6, `ENGINE_NOTES.md` | high (with the portraits) |
| NPC face table (sprite code -> face) | X002 0x0602D3B0 | `ENGINE_NOTES.md` "KAO dialogue portraits" | high |
| status portrait slots [file][character][tier], monster -> FACE64M | X017 0x0608D8C8, 0x0608E8C8 (copies in X008, X025) | `ENGINE_NOTES.md` | high |
| sprite rows: party (CBP), field (CBF), leaders (CBW), monsters (ENEMY*.CHP) | X007 0x0605C650, X022 0x06075EE0, X008 0x0605B0F4, X007 0x0605CCE0 / 0x0605CFE0 | `ENGINE_NOTES.md` "Character sprite sets" | high |
| combat model tables (monster -> model, character rows, summons) | X014 0x06099DE0 and the character rows | `ENGINE_NOTES.md`, `MONSTER_GRAPHICS_S2.md` | high |
| stage and background tables | X014 0x06097BB0, 0x06097C64, 0x06097C28, background records | `ENGINE_NOTES.md` | medium |
| music tables (groups, tones, battle music) | 1ST 0x06021558-0x0602190B, X007 | `MUSIC_AUDIT.md` | medium |
| voice clip tables | X039 0x0608A00C, X045 | `ENGINE_NOTES.md` "combat voices" | low |
| movie tables | X009, X049 | `ENGINE_NOTES.md` movies | low |

## 5. Compression: SF3's word-LZSS, reproduced

Most packed data (portraits, menu faces, icons, backgrounds, model textures, stage textures, map chunk 5) is SF3's
word-LZSS (`tools/data/lzss.py` has the format). For a byte-identical writer the encoder must make the same choices as
the tool that made the discs. The rule `tools/mpd/mpd_edit.py` found for the maps holds everywhere: greedy, the
longest match, the nearest of equal length, distance at most 2015, and no source among the input's last 32 words.
That gives the disc's stream exactly for 1,203 of the 1,547 portrait streams (78%; KAO alone 700 of 803), all 41 of
S3's BTLENKEI entries and the map chunks tested (the maps' tool: 339 of 341 chunk-5 streams). The rest differ only within the last 2 x 33 words, where SF3's tool sometimes took a nearer source
(several models of its window and its comparison past the end were tried; none fits yet).

The **tail note** (`lz_tail` column) covers those: `position:item,item,...` from the first item where the two differ
(`L` a literal, `distance.length` a reference). The writer runs the encoder to that position and follows the note,
checking each reference against the data; if the data changed there (an edited picture), the note is dropped and the
plain encoder's stream is written. Notes are 20-70 characters; 344 of the 1,547 portrait streams have one. Tested:
every word-LZSS stream tried so far rebuilds byte for byte with it (portraits 1,547 of 1,547 on four discs; S3's
BTLENKEI 41 of 41, map chunk 5 20 of 20, model textures 41 of 41). Notes come from the player's disc at extraction;
nothing ships.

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

**kao.csv**, one row per block, in file and block order:

| Column | Stored | Meaning |
|---|---|---|
| `file`, `block` | yes | the KAO file; the block's position in it (the file is its blocks in order) |
| `offset` | info | the block's byte offset in the file (X022's face table points here) |
| `slot_size` | info | bytes the block takes (stream + 0xFF padding to 0x800); the writer warns when an edit grows it |
| `width`, `height` | yes | the face (64 x 64) |
| `frame1`-`frame9` | yes | the header's frame words as they are (hex) |
| `eye_w`, `eye_h`, `mouth_w`, `mouth_h` | yes | frame sizes |
| `pos_a`, `pos_b` | yes | the two packed byte pairs (hex) |
| `frames` | yes | each frame's rectangle on the sheet, `x,y,w,h;...`, in data order |
| `png` | yes | the sheet: `kao/<FILE>_<block>.png` |
| `lz_tail` | yes | the tail note (§5), usually empty |
| `faces` | info | the face ids X022's table points at this block with |

The **sheet** is an 8-bit indexed PNG: the face at (0, 0), the frames in a column to its right (4 pixels apart, 2
between frames); its palette is the block's 256 colours (5 bits a channel: PNG value v << 3 | v >> 2, back v >> 3).

**face32.csv** (`file`, `entry`, `offset` info, `png` = `face32/<FILE>_<entry>.png`, `lz_tail`, `character`,
`tier`, `name` info), one row per picture in file order. **face32_files.csv** (`file`, `entries` = the table's size,
`stored` = `lzss` or `raw`). **face32_palettes.csv** (`file`, `index`, `colour` = RGB555 hex, stored; `r`, `g`, `b`
info): the shared palette, one place for it. The 32 x 32 PNGs carry a copy of it for viewing; the writer takes their
indices only.

**face64.csv** (`file`, `slot`, `png` = `face64/<FILE>_<slot>.png`; `character`, `tier`, `name` info by the slot
rule above), one row per slot in order; the PNG is 24-bit RGB.

### 6.3 The writer

`portraits.build(dir)` (or `--build DIR OUT`): KAO: per row, header words + the PNG's palette + face and frames
(cut from the sheet by `frames`) -> words -> word-LZSS with the tail note -> 0xFF padding to 0x800; the file is its
blocks in order. FACE32: an all -1 table of `entries` u32, the palette from the CSV, then each picture (packed, or raw
when `stored` is raw) with its offset written into the table. FACE64: each slot's pixels | 0x8000. A KAO block that
grows past `slot_size` moves the blocks after it: X022's face table must follow (the builder's job, as
`tools/fixes/build_fixes.py` does for the PD's portraits).

### 6.4 Round trip (11 Nov 2026, `Work/data/portraits_report.txt`)

| Disc | Files | Bytes | Rebuilt byte-identical | KAO blocks | FACE32 pictures | FACE64 slots | LZSS streams (tail notes) |
|---|---|---|---|---|---|---|---|
| S1 | 74 | 1,759,518 | 74 | 89 | 26 | 146 | 115 (29) |
| S2 | 123 | 3,486,888 | 123 | 156 | 162 | 297 | 318 (72) |
| S3 | 167 | 6,257,260 | 167 | 279 | 367 | 527 | 646 (154) |
| PD | 168 | 6,560,296 | 168 | 279 | 479 | 548 | 468 (89) |

All 532 portrait files of the four discs rebuild byte-identical from the CSV and PNG files alone. An edited sheet
(one pixel changed in a block with a tail note) rebuilds to a valid stream that decodes to the edit; untouched files
stay identical.

## 7. Editable forms: the conventions

- **CSV for structure and metadata**, one place per value: one row per record (a block, a picture, a sprite, a
  chunk), columns stored (written back) or info (names, offsets the writer recomputes), as `DATA_TABLES.md` §2: hex for
  ids, offsets and bit words, decimal for sizes and counts, `raw` hex for bytes nothing reads yet.
- **PNG for pixels**: indexed PNGs for 8-bit pictures, the palette in the PNG when the picture owns it, in a palette
  CSV when pictures share it; 24-bit PNGs for 15-bit pictures. Colours convert exactly (5 bits: v << 3 | v >> 2).
  Every disc colour seen so far has bit 15 set; a format where it varies gets a column for it.
- **Geometry files for models** (glTF or OBJ), with the attributes the Saturn needs (polygon attribute words,
  sort modes, texture ids) in CSV next to them; bones and animation keys in CSV.
- **WAV for sound samples, video files for movies**, with their tables in CSV.
- **The CSV names its files** (a `png` column, ...); paths are relative to the CSV.
- **The writer** rebuilds each file from the CSV and its files alone, in the CSV's order; compression through
  `tools/data/lzss.py` with the stored tail notes; padding as the disc has it. The extractor proves the round trip on
  every file of every disc before a format counts as done.
- **References between files** (face tables, sprite rows, model tables) stay in the tables of the code files
  (§4.16), as CSV; when a writer moves data (a bigger block), the builder updates them.

## 8. Code still to decompile

1ST, the modules, the scene files, the 68000 sound driver and X039 / X009 / X049 are done (`MODULES.md`). Still
machine code:

| Code | Disc | Size | Blocks | Note |
|---|---|---|---|---|
| EFFECT.BIN | S3 | 2,260,992 bytes (1.08 MB used) | 69 x 32 KB | spell and special effects; SH-2, linked against X014; loaded to 0x06048D00 |
| EFFECT.BIN | PD | 2,359,296 bytes (1.14 MB used) | 72 x 32 KB | the PD's set (none of its blocks equals one of S3's) |
| X3*.BIN | S1 | 727,256 bytes | 55 files | S1's effect overlays (S1 engine; S3's EFFECT.BIN replaces them, `S1_S2_GAPS.md`) |
| X3*.BIN | S2 | 846,012 bytes | 60 files | S2's (X3ELEM5 the same as S1's) |
| X004.BIN | all | 1 file each | 1 | dead (`MODULES.md`): kept as it is |

Not processor code but a program: SOUND.DAT's DSP microcode (S2, S3, PD). The model files hold none (§2).

## 9. Order of work

Value to the user's editing and to the builder, against difficulty (the portraits are done):

| # | Format | Value | Difficulty | Why this place |
|---|---|---|---|---|
| 1 | icons (ITEM_CG) | high: new items need icons | easy | word-LZSS pictures + X011 offsets: the portraits' pattern, a day |
| 2 | face and sprite reference tables (X022 faces, X002 NPC faces, X017 slots, X007/X022/X008 sprite rows) | high | easy | `DATA_TABLES.md` pattern; makes portraits and sprites assignable |
| 3 | chp / chr sprite sheets | high: every character, NPC and monster on the map | medium-hard | decoder and a valid encoder exist; needs SF3's encoder choices (or notes) for byte identity |
| 4 | model / model_char | very high: combat models | hard | container + textures first (byte-identical now possible), then meshes to glTF, then animations |
| 5 | scene tables (battle tables, warps, NPC lists, talk tables), shops, scene table | high | medium | layouts known (`BATTLE_TABLES.md`, `SCENE_API.md`); in place editing exists (`tools/editor/original.py`) |
| 6 | mpd maps | high | hard | biggest format; chunk 5 and surface done; sf3tools' writer as the reference |
| 7 | battle_bg, stage | medium | easy-medium | backgrounds round-trip with the portraits' pattern; stages need their placements decoded |
| 8 | text as CSV | medium | easy | the encoder is byte-identical already; a CSV front end |
| 9 | seq / ton, voice | medium | medium | the audio editor exists; CSV + WAV forms and byte-identical writers |
| 10 | spr, picture_bin, illust, jijijane, mgcircle, overlay_x4, effect_table, font_debug, BOTAN_CG | low | unknown | menus, logos and gallery art; find the loaders first |
| 11 | movies | low | standard format | copy unless edited; outside encoder |
| - | EFFECT.BIN, X3 | (code) | - | decompile (§8), not a data format |
