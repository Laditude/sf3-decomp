/* X1STRI_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF38 ((s32 (*)())FN(0x0605EF38))
int f_0605E084(void);
void f_0605E1AC(int param_1,int param_2);

ORIG(0x0605E084) int f_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0);
  f_0605EF38(0x3d,0xa16);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1AC) void f_0605E1AC(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x060604B8) != 0) {
    x003_window_close_se((*(volatile u32 *)0x060604B8));
    (*(volatile u32 *)0x060604B8) = 0;
  }
  (*(volatile u32 *)0x060604B8) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x988,(*(volatile u32 *)0x060604B8),0,-1);
  x003_print_msg(0x989,(*(volatile u32 *)0x060604B8),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x060604B8),8,0xf);
  return;
}

