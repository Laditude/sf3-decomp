/* bestiary.h: the HQ Bestiary overlay (switch OPT_HQ_BESTIARY; docs/BESTIARY.md): decomp/s3/bestiary.c, linked at
 * 0x06078000 by tools/decomp/bestiary_build.py, on the disc in X004.BIN's place, loaded and called by the HQ scenes
 * (hq_bestiary.h). Its memory while open: the file (code, then the data block), its state (.bss), the entries' table,
 * then the buffers below, all under 0x06080000 (X013, resident in the field, starts there). Nothing stays resident
 * when it closes (docs/RAM_SLACK.md: none taken). */
#ifndef BESTIARY_H
#define BESTIARY_H

#include "sf3.h"

#define BST_BASE            0x06078000
#define BST_SHEET           0x0607E800              /* a sprite sheet's first sector: entries, scripts, tables (2 KB);
                                                       when it opens, X019's and X007's sectors read in parts (6 KB with
                                                       the next) */
#define BST_FRAME           0x0607F000              /* a frame's sectors, compressed (4 KB: the largest read, with its
                                                       sector's slack, is 3.7 KB on S3) */
#define BST_END             0x06080000
#define BST_BUFFERS         BST_SHEET               /* the state ends below (bestiary_build.py checks); the entries'
                                                       rows and sheets (bestiary.c's table) between them */

/* X019 (file 0x1D5): the monster rows, 0x4C bytes from file offset 0xEB0 (0x060A0EB0 when loaded): read when the
 * Bestiary opens, in parts of 3 sectors a sector apart */
#define BST_X019_FILE       0x1D5
#define BST_ROW_OFF         0xEB0
#define BST_ROW_BYTES       0x4C
/* X007 (file 0x1CA, 0x06054500): the monster sprite sheets {u16 sector, u16 size / 16} x 192 at 0x0605CCE0 (the HUD
 * figures, ENEMY.CHP) and 0x0605CFE0 (the map sets, ENEMYS.CHP), and a scenario bank's battle block at 0x0605C400
 * (banks.h BankBattle: its own monster -> sprite alias pairs; Definitive S1 / S2 swap X007 for their builds, which carry
 * it; X008 has that place in the field, so it is read from the file); its sectors 15-17 (file 0x7800-0x8FFF) read to
 * BST_SHEET when the Bestiary opens */
#define BST_X007_FILE       0x1CA
#define BST_X007_OFF        0x7800
#define BST_X007_BYTES      0x1800
#define BST_X007_BASE       0x06054500
#define BST_BATTLE          (BST_SHEET + 0x0605C400 - BST_X007_BASE - BST_X007_OFF)   /* banks.h BANK_BATTLE_ADDR */
#define BST_BATTLE_MAGIC    0x42544C42              /* 'BTLB' (banks.h BANK_BATTLE_MAGIC); +16 u32 alias_at */
#define BST_HUD_TABLE       (BST_SHEET + 0x0605CCE0 - BST_X007_BASE - BST_X007_OFF)
#define BST_MAP_TABLE       (BST_SHEET + 0x0605CFE0 - BST_X007_BASE - BST_X007_OFF)
#define BST_HUD_FILE        0xC3                    /* ENEMY.CHP */
#define BST_MAP_FILE        0xC4                    /* ENEMYS.CHP */

/* the data block (tools/data/bestiary.py), big-endian:
 *   +0 u32 magic 'BSTY'; +4 u8 version, u8 chapters, u16 entries; +8 u8 count[chapters], to an even offset;
 *   then the entries chapter by chapter: u8 monster id, u8 n, u8 battle ids[n] (won: flag 0x380 + id) */
#define BST_MAGIC           0x42535459
#define BST_CHAPTERS_MAX    16
#define BST_ENTRIES_MAX     256

#endif
