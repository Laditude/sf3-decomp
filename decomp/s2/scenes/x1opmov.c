/* X1OPMOV.BIN (S2): the title scene's own code, hand-converted from the disassembly on 22 Nov 2026 as S3's x1opmov.c
 * (same shape: S2's file ids and work addresses). 0x0605E078 and 0x0605E144 are library blocks. */
#include "scene.h"
#include "title_wait.h"    /* the PC: the title's loading time, as on the discs */
#include "ghidra.h"
#define f_0605E078 sc_opmov_0605E078   /* lib_xdisc.c */
#define f_0605E144 sc_opmov_0605E144   /* lib_xdisc.c */
/* S2's file loads by the scenario layer's names (banks.h: the port's thunks 0x02431210 and 0x02431220 with the layer off);
 * the chapter file's id comes from X002, so it is S3's id (bank_s2_s3_*, 22 Nov 2026: through the S2 mapping it loaded another
 * file over the text graphics at 0x002E0000 and X003's window tables came out as garbage in S2's own-title Standalone) */
#define op_file_load      bank_s2_file_load
#define op_file_load_wait bank_s2_file_load_wait
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_sound_pump ((s32 (*)())FN1ST(0x0601293C))
undefined4 f_0605E078(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5,int param_6, ushort param_7);
void f_0605E144(void);
undefined4 f_0605E194(void);

ORIG(0x0605E194) undefined4 f_0605E194(void)
{
  int iVar2;

  do {
    x002_opening(0);
    TITLE_WAIT_FROM();
    op_file_load(0x74,0x25e40000);
    op_file_load(0x162,0x6036800);
    op_file_load(0x164,0x603c900);
    op_file_load(0x165,0x6043d00);
    op_file_load(0x167,0x6054500);
    op_file_load(0x16b,0x6080000);
    op_file_load(0x16f,0x6088000);
    op_file_load(0x172,0x6068000);
    op_file_load(0x173,0x6070000);
    s1st_decompress(0x605f6bc,0x60a0000);
    s1st_dma_copy(0x25c20000,0x60a0000,0x3000);
    f_0605E078((undefined2 *)0x605fea8,0,0x38,0xc0,0x20,0x25c20000,0);
    iVar2 = x002_chapter_file_id();
    bank_s2_s3_file_load_wait(iVar2,0x2e0000);
    iVar2 = 0;
    /* FIX_TITLE_COLUMN (16 Dec 2026, tdot; as S3's X1OPMOV, decomp/s3/scenes/x1opmov.c; docs/ENGINE_NOTES.md "The title's
     * second line"): x002_opening's clear left NBG1's line window table (W0, 0x25E57C00, 240 longwords) all 0, so NBG1's
     * column 0 shows over S2's own title once x003_text_graphics_load fills it; X003's "no window" span on every line first */
    if (OPT(FIX_TITLE_COLUMN)) {
        u32 *p = (u32 *)0x25E57C00;
        do *p++ = 0x02F00000; while (p != (u32 *)0x25E57FC0);
    }
    x003_text_graphics_load();
    TITLE_WAIT();
    s1st_task_add(FN(0x0605E144),0x100);
    (*(volatile u32 *)0x0605FEA0) = 10;
    do {
      if (((*(volatile u16 *)0x060214AC) & 0x800) != 0) {
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
        (*(volatile u32 *)0x0605FEA0) = 9999;
        TITLE_OUT();
        return 0;
      }
      s1st_wait_frames(1);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 900);
    s1st_fade_to_black(0x73,0x1e);
    s1st_sound_cmd(0xf0);
    s1st_sound_pump();
    s1st_fade_wait();
  } while( true );
}

/* the title card's stile and "End" mark draw tasks (as S3's sc_card_stile_draw / sc_card_end_draw) */
ORIG(0x0605F2F8) void sc_card_stile_draw(void)
{
    s1st_05544(0x0605FF3C, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605F320) void sc_card_end_draw(void)
{
    s1st_05544(0x0605FF5C, MEM32(0x06023A18) + 0xA0000);
}
