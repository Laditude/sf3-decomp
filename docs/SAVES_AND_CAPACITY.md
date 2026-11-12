# Saves and capacity: what fits where

Measured 3-4 Nov 2026 from the decomp (X002, X033), the S3/S2/PD battle files and the user's own saves (93 distinct
S3 saves across the story, plus S1 and S2 sets; `Work/incoming/saves_2026-11-02`). The planning context is
`STRUCTURE.md` §4a. Numbers marked *estimate* depend on the record fields still unidentified (§3).

## 1. Storage on the Saturn

| Storage | Size | Notes |
|---|---|---|
| Internal backup RAM | 32 KB: 510 blocks of 64 bytes, 58 usable each, a file has a 32-byte header | **largest single file 29,548 bytes**; shared with every other game |
| Sega Power Memory (backup cart) | 4 Mbit: 1,024 blocks of 512 bytes | uses the cartridge slot |
| 32 Mbit backup carts | 8,192 blocks of 512 bytes | uses the cartridge slot |
| 4 MB RAM cartridge | **no storage**: working RAM, cleared at power-off | uses the cartridge slot |

On hardware there is one cartridge slot, so a build that needs the RAM cart can save only to internal memory. On an
emulator both can be present.

The 4 MB cart in the current SF3X/unified builds holds the extra characters' records (ids 60-126) and their force
nibbles, the added code (hooks), the S1/S2/PD scenario data loaded at boot, the portrait maker's cache and the
carry-over copy of the force (`ENGINE_NOTES.md`, cartridge map). Their saves are the normal save plus a 32 KB
extension block, compressed together (`patches/sf3x/src/zrle.h`, zero-run-length) to fit internal memory.

## 2. The save as the original game writes it

X002 0x0602B1D4 (`x002_save_data`) copies seven RAM regions into the save verbatim; the file is one region after
another, 24,344 bytes for S3 (S1 12,904, S2 16,248). One S3 save takes 421 internal blocks: internal memory holds one.

| Part | Save offset | RAM | Bytes | Compressed in the user's saves | Grows with |
|---|---|---|---|---|---|
| header + game state | +0 / +12 | 0x06030C50 | 428 | 180-370 | fixed (128 per-battle round counts inside) |
| event flags | +0x1AC | 0x06030FA0 | 512 (4,096 flags) | 230-350 | flags / 8; also holds characters 0-59's force nibbles |
| depot | +0x3AC | 0x060311A0 | 256 | 2-130 | a nibble per item 0-299, a byte per flagged item |
| deals (rare items sold) | +0x4AC | 0x06030DF0 | 256 | 2-60 | as the depot |
| friendship | +0x5AC | 0x060304E0 | 1,770 | 380-700 | **n(n-1)/2**: a byte per pair |
| enemy records | +0xC98 | 0x060312A0 | 10,560 (60 x 176) | 680-4,280 | the battle's enemies; leftovers outside battle |
| character records | +0x35D8 | 0x06033BE0 | 10,560 (60 x 176) | 6,200-6,560 | characters |
| **total** | | | **24,344** | **7.7 KB (chapter 1) - 12.3 KB (complete)** | |

Versions (save +8 & 0xFFF0): 0xF310 21 characters, 0xF320 40, 0xF330 60 (S3).

## 3. The 176-byte record (census of 5,492 records in 93 saves)

| Bytes | What | In a compact save |
|---|---|---|
| +0x00-+0x0B, +0x0C-+0x0E | name (12 used), padding | **hero only** (others are never renamed in play; the builder can rename) |
| +0x0F | sex | keep |
| +0x10-+0x18 | max HP (u16), max MP, level, attack, defence, agility, move, luck | keep (items raise them; level-ups are random) |
| +0x19-+0x23 | turns, HP/MP regen, 8 resistances | **rebuilt**: copied from the character's class row by set-class (X033 0x060785CC) |
| +0x24-+0x29 | 3 spells {id, level} | keep (6 bytes; rebuilding from learn tables saves little) |
| +0x2A, +0x2B | weapon spell | **rebuilt** (x002_recompute) |
| +0x2C-+0x37 | weapon, accessory, 4 items (s16) | keep |
| +0x38-+0x43, +0x47 | not identified yet (vary per character) | keep until identified |
| +0x44-+0x4D (but +0x47) | zero in every save | candidates to drop, once identified |
| +0x4E-+0x61 | slow/boost %, element-bonus row (personal), movement type, weapon/accessory types, ... | **rebuilt** from the class row |
| +0x62-+0x71 | weapon skills: 4 x {type, level, u16 points} | keep |
| +0x72-+0x7B | +0x72 SF3X's class shown, +0x78 class; others not identified | keep until identified |
| +0x7C-+0x7F | map position | battle saves only |
| +0x80-+0x84 | +0x80/+0x81 not identified; current HP (u16), MP | keep |
| +0x85-+0x94 | current stats with equipment and statuses | **rebuilt** (x002_recompute) |
| +0x95 | EXP | keep |
| +0x96-+0x99 | AI flag, side, battle group, on field | battle saves only |
| +0x9B-+0xAF | statuses, counters, flags (poison +0xA3 and +0xA6 outlast a battle); +0xAF last to hit it | battle saves only, except the lasting ones |

Census results: the class-row copies equal the row in every record but those of 7 saves: the class-test and items
saves (debug-edited classes: the class changed without its row being copied) and three chapter-6 saves
(SFORCE33_18-20 of `ExternalBackupRAM-Sc3-Ch6.bin`, 12 records each; probably the same, not checked).
39 offsets are zero in every save. Promotion recopies the class fields, so nothing permanent may be kept in them (an
item that raised a resistance for good would need its own saved byte).

**Compact record (estimate): about 107 bytes in a battle save, 87 in a field save** (176 - 31 class copies - 16
current stats - 6 recomputed - 16 name, then the battle-only fields). The record stays 176 bytes in RAM (every module
reads those offsets); only the save changes. An enemy record can be cut the same way (its stats come from the monster
table, X012 copies 0x4B bytes): *estimate* 72 bytes.

## 4. Enemies per battle (placement tables, unique monster slots across tables 1-4)

| Disc | Largest | Battles with 50+ | Note |
|---|---|---|---|
| S3 | **60** (X1BTL328, X1BTL336) | 6 | the three-front battles 330-339 field 45-60: the engine's limit (records 0x80-0xBB) |
| S2 | 52 (X1BTL214) | 1 | |
| PD | 45 (X1BTLP05) | 0 | |
| S1 | not measured | | S1's 72-slot table format needs its own reader |

So a battle save must allow 60 enemies; reserving 30 is not enough for S3's finale.

## 5. Breakpoints: characters per one internal-memory save (29,548 bytes, uncompressed)

| Layout | Largest roster | 60 | 126 |
|---|---|---|---|
| today's (176-byte records, full friendship, 60 enemy records) | **81** | 24,344 | 42,098 |
| today's, extra characters without friendship | 89 | 24,344 | 35,993 |
| compact records, full friendship, 60 compact enemies (*estimate*) | **136** | 13,964 | 27,164 |
| compact, full friendship, field save (no enemies) (*estimate*) | 165 | 8,444 | 20,324 |

Each extra character costs its record, a byte of friendship per character already there, and half a byte of force
nibble. 126 is the Saturn's hard cap on character ids (0x80 up are monsters).

**Compatibility with the original disc:** the original reads its 24,344-byte layout only. Keeping that file as it is
and writing the extras to a second file keeps the main save loadable by original S3; the second file has up to 5,130
bytes beside it in internal memory (about 20 extras with today's records and friendship, 35-40 with compact ones).

**Compression (zero-run-length, as SF3X):** the user's saves compress to 32-50%; a joined character costs about 107
bytes compressed, an empty slot almost nothing. A complete save with today's layout and 126 characters is *estimated*
at 22 KB (27 KB with every pair's friendship set). The size isn't guaranteed (data that compresses badly), so the game
must check the free space before saving; compressed saves are unreadable by the original discs. An LZ coder would
gain another 20-30% (*estimate*). With a compact format, compression is only needed past about 136 characters.

What the builder can show for the options chosen: character slots, the uncompressed size and whether it fits one
internal file, whether original S3 can still read the main save, the compressed size (typical and late game) in
blocks, and that a backup cart removes the need to compress.

## 6. Working RAM (no-cart builds)

Zero-block audit of 411 scene states (original S3, every scene row, debug and story contexts): the tightest scene
(X1AS_OKU, row 77) has about **48 KB** of work RAM in all-zero 1 KB blocks; the median scene 115 KB. Only one region is
zero in **every** state: **0x0020B400-0x0020FFFF (19 KB, work RAM-L)**, plus 9 KB at 0x060F3C00 in battle states. A
zero block is a candidate, not proof (a buffer cleared after use looks the same); a write-watch trace is the next
step. A no-cart build therefore has about 20 KB of guaranteed room unless the decomp frees more (debug modules and
code, dead code, the scene area past a short scene file, data packed tighter). 126 records alone are 22 KB.
**12 Nov 2026: only with the translation's text.** The 411 states were of the translated disc; the original Japanese
text banks (0xC508-0xFFD0 bytes, each with its own kanji) fill 0x0020B400-0x0020FFFF, and over 1,458 states (364 of
the original S3 disc) no other 1 KB of work RAM-L, sound RAM or VDP2 VRAM and nothing over 3.3 KB of work RAM-H is zero
in all (SCENARIO_BANKS.md §13.11): with the original text a no-cart build has no guaranteed room at all.

## 7. Open

- Done 11 Nov 2026 (`SAVE_FORMAT.md` §2): every record byte identified and every writer checked (+0x38 specials, +0x74
  AI word, +0x79 times defeated, +0x7A kills, +0x80 facing; nothing but set-class writes the class-row fields). The
  compact record is now a fixed 93 bytes (user's decisions, 11 Nov 2026 later: +0x19-+0x23 kept, battle data always
  saved); with 100 characters and full friendship a field save is 17,696 bytes and the worst battle save 28,256
  (126: 23,052 and 33,612, which needs the external backup cartridge).
- S1's enemy counts (72-slot tables).
- Friendship model for large rosters (full matrix agreed as the aim; factions later).
- A write-watch RAM audit for the no-cart budget.
