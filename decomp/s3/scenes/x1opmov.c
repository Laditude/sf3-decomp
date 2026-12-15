/* X1OPMOV.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "title_wait.h"    /* the PC: the title's loading time, as on the discs */
#include "campsel.h"       /* OPT_CAMPAIGN_SELECT: Start clears the Campaign select's choice (decomp/s3/campsel.c) */
#define f_0605E078 sc_opmov_0605E078   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E144 sc_opmov_0605E144   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E078(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5,int param_6, ushort param_7);


/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
void f_0605E144(void);


/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_sound_pump ((s32 (*)())FN1ST(0x0601293C))
undefined4 f_0605E194(void);

ORIG(0x0605E194) undefined4 f_0605E194(void)
{
  bool bVar1;
  int iVar2;
  s32 stage;
  
  stage = *(s16 *)((*(volatile u32 *)0x0602A054) + 0x12);
  (*(volatile u32 *)0x060214C8) = 0;
  do {
    x002_opening(stage);
    TITLE_WAIT_FROM();
    stage = 0;
    s1st_file_load(0xb2,0x25e40000);
    s1st_file_load(0x1c6,0x6036800);
    s1st_file_load(0x1c8,0x603c900);
    s1st_file_load(0x1c9,0x6043d00);
    s1st_file_load(0x1cb,0x6054500);
    s1st_file_load(0x1cf,0x6080000);
    s1st_file_load(0x1d3,0x6088000);
    s1st_file_load(0x1d6,0x6068000);
    s1st_file_load(0x1d7,0x6070000);
    s1st_decompress(0x605f6c4,0x60a0000);
    s1st_dma_copy(0x25c20000,0x60a0000,0x3000);
    f_0605E078(0x605feb0,0,0x38,0xc0,0x20,0x25c20000,0);
    iVar2 = x002_chapter_file_id();
    s1st_file_load_wait(iVar2,0x2e0000);
    iVar2 = 0;
    /* FIX_TITLE_COLUMN (15 Dec 2026, the owner's P27, round 105 A; docs/ENGINE_NOTES.md "The title's second line"): x002_opening's
     * clear of VDP2 RAM 0x25E40000-0x25E5FFFF left NBG1's line window table (W0, LWTA0: 0x25E57C00, 240 longwords {start, end})
     * all 0, every line's span [0,0]; NBG1 (the menu panel's layer, priority 4 over the picture's 2) shows only inside W0, so
     * once x003_text_graphics_load fills it, its column 0 shows over the picture: the original's own line. Before that load,
     * the table gets X003's "no window" span, 0x02F00000 (start 0x2F0 > end 0, as x003_task2 writes it), until X003 rebuilds
     * it for a real window. Here rather than in x002_opening: X002 has little room left in the Definitive build */
    if (OPT(FIX_TITLE_COLUMN)) {
        u32 *p = (u32 *)0x25E57C00;
        do *p++ = 0x02F00000; while (p != (u32 *)0x25E57FC0);
    }
    x003_text_graphics_load();
    TITLE_WAIT();
    s1st_task_add(FN(0x0605E144),0x100);
    (*(volatile u32 *)0x0605FEA8) = 10;
    do {
      bVar1 = ((*(volatile u16 *)0x060214AC) & 0x800) == 0;
      if (!bVar1) {
        /* the Definitive (the user, 23 Nov 2026, playtest P2): Start goes on to the generic Gabriel's room, where the
         * Campaign select opens while the choice byte is clear (x1dream.c, campsel.h) */
        if (OPT_CAMPAIGN_SELECT && CAMPSEL_FILE) MEM8(CAMPSEL_CHOICE) = 0;
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
        (*(volatile u32 *)0x0605FEA8) = 9999;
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


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605F310) void sc_card_stile_draw(void)
{
    s1st_05544(0x0605FF44, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605F338) void sc_card_end_draw(void)
{
    s1st_05544(0x0605FF64, MEM32(0x06023A18) + 0xA0000);
}
