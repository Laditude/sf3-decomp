/* The battle preparation screen (OPT_BATTLE_PREP; the user's design of 26 Nov 2026 and answers BP1-BP22, docs/DECISIONS.md;
 * the study Work/runs/agents/2026-11-26_battleprep_study.md). Step 1 (27 Nov 2026): X002's hook in the battle load and the
 * overlay's skeleton: the overlay loaded, a widened Lookover tower view shown as a VDP2 bitmap between two fades, every
 * register, colour and the random seed it changes put back as it leaves.
 *
 * The file (_BPREP.BIN, made by the builder: tools/decomp/bprep_build.py) holds the overlay and the pictures:
 *   +0                     the overlay, linked at BPREP_BASE, its entry first; zeros to BPREP_TABLE_OFS
 *   +BPREP_TABLE_OFS       the table (BprepTable, big-endian), to BPREP_CODE_BYTES
 *   +BPREP_CODE_BYTES ...  the pictures, each at a sector's start: 256 colours (u16, VDP2's 15-bit BGR) and 320 x 240
 *                          bytes, a row after another (the tower's 224 x 224 view widened to 320 x 224, 8 black rows
 *                          above and below)
 * X002 loads the first BPREP_CODE_BYTES (the overlay and its table) at BPREP_BASE and calls the entry with the active
 * bank and the file's id; the overlay loads the bank's picture into BPREP_BUF. The table names a picture for each bank
 * (S3 0, S1 1, S2 2, the PD 3): the builder makes one file per scenario directory (the Standalones' roots, the all-in-
 * one's three directories), so a picture per battle can follow later (the user, BP12: "it should be a consideration in
 * the structure (selecting images to build into the game for backdrops)"). 0xFF: no picture (BP13: without the S1 disc,
 * until the user's film clips): the screen shows the back screen's black.
 *
 * Memory (only after a field scene: X002 calls it when the set before the battle's was not the battle set, `set != 1`):
 * the overlay in the field's overlay slot 0x06078000 (X012 is loaded over it next), its picture buffer in X013's place
 * 0x06080000 (X013 is loaded again with the battle set). VDP2: NBG0 as a 512 x 256 bitmap of 256 colours in bank B1 with
 * palette 5 (CRAM 0x25F00A00), as the battle's own backdrop (X014 x014_backdrop_load writes the whole of B1 and that
 * palette at every battle's start, x014_backdrop_layer sets the same mode) */
#ifndef BATTLE_PREP_H
#define BATTLE_PREP_H

#ifndef BPREP_FILE
#define BPREP_FILE          0               /* the file's id on the image: the builder names it (-DBPREP_FILE=N); 0 none */
#endif
#define BPREP_BASE          0x06078000      /* the overlay (the field's overlay slot) */
#define BPREP_CODE_BYTES    0x1000          /* what X002 loads: the overlay and its table */
#define BPREP_TABLE_OFS     (BPREP_CODE_BYTES - 0x100)
#define BPREP_TABLE         (BPREP_BASE + BPREP_TABLE_OFS)
#define BPREP_MAGIC         0x42505250u     /* 'BPRP' */
#define BPREP_VERSION       1
#define BPREP_PICS_MAX      8
#define BPREP_NONE          0xFF

#define BPREP_BUF           0x06080000      /* the picture as read (X013's place) */
#define BPREP_PIC_W         320
#define BPREP_PIC_H         240
#define BPREP_PIC_COLOURS   256
#define BPREP_PIC_BYTES     (2 * BPREP_PIC_COLOURS + BPREP_PIC_W * BPREP_PIC_H)    /* 77,312 */
#define BPREP_VRAM          0x25E60000      /* VDP2 bank B1: NBG0's bitmap, 512 bytes a row */
#define BPREP_VRAM_ROW      512
#define BPREP_PALETTE       5               /* BMPNA's palette: colours 0x500-0x5FF */
#define BPREP_CRAM          (0x25F00000 + 2 * 0x100 * BPREP_PALETTE)
#define BPREP_FADE_MODE     115             /* the layers the fades act on (X002's own fades: 0x73) */
#define BPREP_FADE_FRAMES   16              /* each fade, in and out */

typedef struct {
    u32 magic;                              /* BPREP_MAGIC */
    u16 version;                            /* BPREP_VERSION */
    u8 n;                                   /* pictures */
    u8 pad;
    u8 bank_pic[4];                         /* the picture of bank 0-3, BPREP_NONE none */
    u32 reserved;
    struct { u32 offset, bytes; } pic[BPREP_PICS_MAX];      /* in the file; offset a sector's */
} BprepTable;

/* the entry (the overlay's first word): (the active bank, the file's id) */
#define BPREP_ENTRY         CALLF(BPREP_BASE, void, (u32, s32))

#endif
