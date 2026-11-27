/* The battle preparation screen (switch OPT_BATTLE_PREP; decomp/include/battle_prep.h): an overlay of its own, linked at
 * 0x06078000 (the field's overlay slot) by tools/decomp/bprep_build.py, on the disc as _BPREP.BIN with its pictures.
 * X002's main loop loads and calls it in a battle's load (x002_main: a fresh battle after a field scene, the battle's
 * music already playing, before the battle's module set is read), with the screen black.
 *
 * Step 1 (27 Nov 2026): the skeleton. The bank's picture (the user's BP12: S1 the walled valley, S2 the coastal mountains,
 * S3 the snowy peaks; BP14: widened with the edges stretched, at build time) read into X013's place, its colours into
 * palette 5 and its rows into VDP2 bank B1, NBG0 made a bitmap there alone on screen; a fade in, a button (Start, A, B or
 * C) and a fade out. What it changes is put back as it leaves: SGL's copy of the VDP2 registers (0x060FFCC0, 0x120 bytes,
 * which the V-blank writes to VDP2), the palette's 512 bytes of CRAM, and SGL's random seed (every frame draws from it:
 * the battle then rolls as it would have without the screen). B1 itself is the battle's backdrop, which X014 writes in
 * full at the battle's start. The portraits, windows and the rest are steps 2-4 */
#include "sf3.h"
#include "battle_prep.h"

/* 1ST (each pinned at its address in the relinked builds: bprep_build.py checks the image's 1ST map) */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file, read now (id, to,
                                                                      byte offset (a sector's), bytes) */
#define s1st_fade_wait      CALLF(FN1ST(0x06014090), void, (void))        /* until the fade is over */
#define s1st_fade_black     CALLF(FN1ST(0x0601423C), void, (s32, s32))    /* (layers, frames) */
#define s1st_fade_in        CALLF(FN1ST(0x06014260), void, (s32, s32))

#define PAD_EDGE            MEM16(0x060214B0)       /* the buttons pressed since the last frame */
#define PAD_LEAVE           0x0F00                  /* Start 0x800, A 0x400, C 0x200, B 0x100 */
#define SEED                MEM32(0x060FFF3C)       /* SGL's random seed (sgl_rand16, GBR + 828) */

/* SGL's copy of the VDP2 registers (the V-blank copies it to 0x25F80000), by register offset */
#define VREGS               0x060FFCC0
#define VREGS_BYTES         0x120
#define VREG(o)             MEM16(VREGS + (o))
#define R_RAMCTL            0x0E
#define R_CYCB1L            0x1C
#define R_CYCB1U            0x1E
#define R_BGON              0x20
#define R_MZCTL             0x22
#define R_CHCTLA            0x28
#define R_BMPNA             0x2C
#define R_MPOFN             0x3C
#define R_SCXIN0            0x70
#define R_SCXDN0            0x72
#define R_SCYIN0            0x74
#define R_SCYDN0            0x76
#define R_ZMXIN0            0x78
#define R_ZMXDN0            0x7A
#define R_ZMYIN0            0x7C
#define R_ZMYDN0            0x7E
#define R_SCRCTL            0x9A
#define R_WCTLA             0xD0
#define R_LNCLEN            0xE8
#define R_SFPRMD            0xEA
#define R_CCCTL             0xEC
#define R_CRAOFA            0xE4
#define R_PRINA             0xF8

static u16 saved_regs[VREGS_BYTES / 2];
static u16 saved_cram[BPREP_PIC_COLOURS];
static u32 saved_seed;

/* the picture shown: its colours to palette 5, its rows to bank B1 (512 bytes apart), NBG0 that bitmap and the only
 * layer on (as the battle's backdrop: CHCTLA's NBG0 bits 0x12, the bitmap at 0x60000, palette 5; no scroll, zoom 1, no
 * line scroll, window, line colour, special priority or colour calculation; B1 read by NBG0 in timings 0 and 1 and not
 * by RBG0) */
static void show(void)
{
    const u16 *pal = (const u16 *)BPREP_BUF;
    const u32 *src = (const u32 *)(BPREP_BUF + 2 * BPREP_PIC_COLOURS);
    u32 *row;
    s32 i, y;
    for (i = 0; i < BPREP_PIC_COLOURS; i++) {
        saved_cram[i] = MEM16(BPREP_CRAM + 2 * i);
        MEM16(BPREP_CRAM + 2 * i) = pal[i];
    }
    for (y = 0; y < BPREP_PIC_H; y++) {
        row = (u32 *)(BPREP_VRAM + y * BPREP_VRAM_ROW);
        for (i = 0; i < BPREP_PIC_W / 4; i++) row[i] = *src++;
    }
    VREG(R_RAMCTL) &= ~0x00C0;
    VREG(R_CYCB1L) = 0x44FF;
    VREG(R_CYCB1U) = 0xFFFF;
    VREG(R_CHCTLA) = (VREG(R_CHCTLA) & 0xFF80) | 0x12;
    VREG(R_BMPNA) = (VREG(R_BMPNA) & 0xFF00) | BPREP_PALETTE;
    VREG(R_MPOFN) = (VREG(R_MPOFN) & 0xFFF8) | (u16)((BPREP_VRAM - 0x25E00000) >> 17);
    VREG(R_CRAOFA) &= ~0x0007;
    VREG(R_MZCTL) &= ~0x0001;
    VREG(R_SCXIN0) = 0;
    VREG(R_SCXDN0) = 0;
    VREG(R_SCYIN0) = 0;
    VREG(R_SCYDN0) = 0;
    VREG(R_ZMXIN0) = 1;
    VREG(R_ZMXDN0) = 0;
    VREG(R_ZMYIN0) = 1;
    VREG(R_ZMYDN0) = 0;
    VREG(R_SCRCTL) &= ~0x003F;
    VREG(R_WCTLA) &= ~0x00FF;
    VREG(R_LNCLEN) &= ~0x0001;
    VREG(R_SFPRMD) &= ~0x0003;
    VREG(R_CCCTL) &= ~0x0001;
    VREG(R_PRINA) = (VREG(R_PRINA) & 0xFF00) | 2;
    VREG(R_BGON) = 0x0101;                  /* NBG0 alone, its colour 0 drawn */
}

void bprep_main(u32 bank, s32 file)
{
    const BprepTable *t = (const BprepTable *)BPREP_TABLE;
    u32 k = BPREP_NONE;
    s32 i;
    for (i = 0; i < VREGS_BYTES / 2; i++) saved_regs[i] = VREG(2 * i);
    saved_seed = SEED;
    if (t->magic == BPREP_MAGIC && file) k = t->bank_pic[bank & 3];
    if (k < t->n && k < BPREP_PICS_MAX) {
        s1st_load_at(file, BPREP_BUF, t->pic[k].offset, t->pic[k].bytes);
        show();
    } else {
        VREG(R_BGON) = 0;                   /* no picture (BP13): the back screen alone */
    }
    s1st_fade_in(BPREP_FADE_MODE, BPREP_FADE_FRAMES);
    s1st_fade_wait();                       /* (a fade started before the last one ends starts from its target) */
    do s1st_frame_wait(1); while (!(PAD_EDGE & PAD_LEAVE));
    s1st_fade_black(BPREP_FADE_MODE, BPREP_FADE_FRAMES);
    s1st_fade_wait();
    if (k < t->n && k < BPREP_PICS_MAX)
        for (i = 0; i < BPREP_PIC_COLOURS; i++) MEM16(BPREP_CRAM + 2 * i) = saved_cram[i];
    for (i = 0; i < VREGS_BYTES / 2; i++) VREG(2 * i) = saved_regs[i];
    SEED = saved_seed;
}
