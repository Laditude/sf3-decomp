/* X1STCH.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E1F8 ((s32 (*)())0x0605E1F8)
#define f_0605F218 ((s32 (*)())0x0605F218)
int f_0605E074(void);
undefined4 f_0605E160(void);
void f_0605E490(int param_1,int param_2);

ORIG(0x0605E074) int f_0605E074(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F218(0x3d,0xa02);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E160) undefined4 f_0605E160(void)
{
  int iVar1;
  
  x002_flag_clear(0x10f);
  x002_flag_clear(0x113);
  iVar1 = x002_flag_test(0x901);
  if ((iVar1 != 0) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2)) {
    f_0605E1F8();
  }
  return 0;
}

ORIG(0x0605E490) void f_0605E490(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060A60) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060A60));
    (*(volatile u32 *)0x06060A60) = 0;
  }
  (*(volatile u32 *)0x06060A60) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x974,(*(volatile u32 *)0x06060A60),0,-1);
  x003_print_msg(0x975,(*(volatile u32 *)0x06060A60),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060A60),8,0xf);
  return;
}

