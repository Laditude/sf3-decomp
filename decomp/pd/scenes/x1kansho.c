/* X1KANSHO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
undefined4 f_0605E06C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int a1;
  int iVar1;
  
  s1st_callbacks_reset();
  *(*(s8 *volatile *)0x06061BD8) = *(*(s8 *volatile *)0x06061BD8) & 0xef;
  s1st_DEC0(0x10);
  s1st_09D0C(5,1);
  s1st_task_add(FN(0x0605E1B4),0x100);
  bank_pd_file_load_wait(0x193,0x6088000);
  bank_pd_file_load_wait(0x1a5,0x6078000);
  do {
    x033_new_game();
    a1 = x003_window_open_se(0xa0,0xa0,0x92,0x10,0);
    x003_print_msg(0x985,a1,0,0);
    iVar1 = (*(code *)0x606809c)(0);
    x003_window_close_se(a1);
  } while (iVar1 == 0);
  s1st_fade_to_black(0x73,0x14);
  s1st_fade_wait();
  s1st_callbacks_reset();
  bank_pd_file_load_wait(0x1a2,0x6078000);
  bank_pd_file_load_wait(0x192,0x6080000);
  bank_pd_file_load_wait(0x196,0x6088000);
  bank_pd_file_load_wait(0x19a,0x6070000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return 0;
}

