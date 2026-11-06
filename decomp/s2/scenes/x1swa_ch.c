/* X1SWA_CH.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F20C ((s32 (*)())0x0605F20C)
int f_0605E074(void);
void f_0605E484(int param_1,int param_2);

ORIG(0x0605E074) int f_0605E074(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F20C(0x3d,0xa23);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E484) void f_0605E484(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060A54) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060A54));
    (*(volatile u32 *)0x06060A54) = 0;
  }
  (*(volatile u32 *)0x06060A54) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x995,(*(volatile u32 *)0x06060A54),0,-1);
  x003_print_msg(0x996,(*(volatile u32 *)0x06060A54),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060A54),8,0xf);
  return;
}

