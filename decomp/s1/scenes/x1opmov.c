/* X1OPMOV.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "title_wait.h"    /* the PC: the title's loading time, as on the discs */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_sound_pump ((s32 (*)())FN1ST(0x0601293C))
#define f_0605E088 ((s32 (*)())FN(0x0605E088))
undefined4 f_0605E1A4(void);

ORIG(0x0605E1A4) undefined4 f_0605E1A4(void)
{
  bool bVar1;
  int iVar2;
  
  do {
    x002_opening();
    TITLE_WAIT_FROM();
    bank_s1_file_load(0x76,0x25e40000);
    bank_s1_file_load(0x14b,0x6036800);
    bank_s1_file_load(0x14d,0x603c900);
#if OPT_SCENARIO_BANKS
    bank_s1_file_load(0x14e,0x6043d00);      /* (22 Nov 2026) X006 where S3's engine has it; S1's own engine's was 0x6046000, so the */
#else                                        /* title's loads put it over nothing and X008's call into 0x06043D00 ran into zeros */
    bank_s1_file_load(0x14e,0x6046000);
#endif
    bank_s1_file_load(0x150,0x6054500);
    bank_s1_file_load(0x154,0x6080000);
    bank_s1_file_load(0x158,0x6088000);
    bank_s1_file_load(0x15b,0x6068000);
    bank_s1_file_load(0x15c,0x6070000);
    s1st_decompress(0x605f490,0x60a0000);
    s1st_dma_copy(0x25c20000,0x60a0000,0x3000);
    f_0605E088(0x605fc7c,0,0x38,0xc0,0x20,0x25c20000,0);
    iVar2 = x002_chapter_file_id();
    bank_s1_s3_file_load_wait(iVar2,0x2e0000);
    iVar2 = 0;
    /* FIX_TITLE_COLUMN (16 Dec 2026, tdot; as S3's X1OPMOV, decomp/s3/scenes/x1opmov.c; docs/ENGINE_NOTES.md "The title's
     * second line"): x002_opening's clear left NBG1's line window table (W0, 0x25E57C00, 240 longwords) all 0, so NBG1's
     * column 0 shows over S1's own title once x003_text_graphics_load fills it; X003's "no window" span on every line first */
    if (OPT(FIX_TITLE_COLUMN)) {
        u32 *p = (u32 *)0x25E57C00;
        do *p++ = 0x02F00000; while (p != (u32 *)0x25E57FC0);
    }
    x003_text_graphics_load();
    TITLE_WAIT();
    s1st_task_add(FN(0x0605E154),0x100);
    (*(volatile u32 *)0x0605FC74) = 10;
    do {
      bVar1 = ((*(volatile s16 *)0x060214AC) & 0x800) == 0;
      if (!bVar1) {
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
        (*(volatile u32 *)0x0605FC74) = 9999;
        TITLE_OUT();
        return 0;
      }
      s1st_wait_frames(((s32)(bVar1)));
      iVar2 = iVar2 + 1;
    } while (iVar2 < 900);
    s1st_fade_to_black(0x73,0x1e);
    s1st_sound_cmd(0xf0);
    s1st_sound_pump();
    s1st_fade_wait();
  } while( true );
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605F140) void sc_card_stile_draw(void)
{
    s1st_05544(0x0605FD10, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605F168) void sc_card_end_draw(void)
{
    s1st_05544(0x0605FD30, MEM32(0x06023A18) + 0xA0000);
}
