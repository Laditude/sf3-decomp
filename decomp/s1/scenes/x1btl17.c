/* X1BTL17.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E094(void);
int f_0605E3C4(undefined4 param_1,int param_2,int param_3,int param_4,int param_5);

ORIG(0x0605E094) undefined4 f_0605E094(void)
{
  x002_cutscene_begin();
  s1st_task_add(0x605e3c4,0x100);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E3C4) int f_0605E3C4(undefined4 param_1,int param_2,int param_3,int param_4,int param_5)
{
  int iVar1;
  int in_pr;
  
  iVar1 = x012_unit_path_to(0,param_2,param_3,param_4,in_pr,param_5);
  if ((*(int *)(iVar1 + 0xc) + 0xfe3fffffU < 0x1fffff) &&
     (*(int *)(iVar1 + 0x14) + 0xfabfffffU < 0xffffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x10;
  }
  if ((*(int *)(iVar1 + 0xc) + 0xfe1fffffU < 0x1fffff) &&
     (*(int *)(iVar1 + 0x14) + 0xfcdfffffU < 0x7fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x11;
  }
  return iVar1;
}

