/* X1OPMOV.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "title_wait.h"    /* the PC: the title's loading time, as on the discs */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_sound_pump ((s32 (*)())FN1ST(0x0601293C))
#define f_0605E078 ((s32 (*)())FN(0x0605E078))
undefined4 f_0605E194(void);

ORIG(0x0605E194) undefined4 f_0605E194(void)
{
  bool bVar1;
  int iVar2;
  
  (*(volatile u32 *)0x060214C8) = 0;
  do {
    x002_opening();
    TITLE_WAIT_FROM();
    bank_pd_file_load(0x99,0x25e40000);
    bank_pd_file_load(0x189,0x6036800);
    bank_pd_file_load(0x18b,0x603c900);
    bank_pd_file_load(0x18c,0x6043d00);
    bank_pd_file_load(0x18e,0x6054500);
    bank_pd_file_load(0x192,0x6080000);
    bank_pd_file_load(0x196,0x6088000);
    bank_pd_file_load(0x199,0x6068000);
    bank_pd_file_load(0x19a,0x6070000);
    s1st_decompress(0x605f6dc,0x60a0000);
    s1st_dma_copy(0x25c20000,0x60a0000,0x3000);
    f_0605E078(0x605fecc,0,0x38,0xc0,0x20,0x25c20000,0);
    iVar2 = x002_chapter_file_id();
    bank_pd_s3_file_load_wait(iVar2,0x2e0000);
    iVar2 = 0;
    x003_text_graphics_load();
    TITLE_WAIT();
    s1st_task_add(FN(0x0605E144),0x100);
    (*(volatile u32 *)0x0605FEC4) = 10;
    do {
      bVar1 = ((*(volatile s16 *)0x060214AC) & 0x800) == 0;
      if (!bVar1) {
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
        (*(volatile u32 *)0x0605FEC4) = 9999;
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
    (*(volatile u32 *)0x0605FE8C) = (*(volatile u32 *)0x0605FE8C) + 1;
    if ((*(volatile u32 *)0x0605FE8C) == 0x106) {
      (*(volatile u32 *)0x0605FE8C) = 0x100;
    }
  } while( true );
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605F328) void sc_card_stile_draw(void)
{
    s1st_05544(0x0605FF60, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605F350) void sc_card_end_draw(void)
{
    s1st_05544(0x0605FF80, MEM32(0x06023A18) + 0xA0000);
}
