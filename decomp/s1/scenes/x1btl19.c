/* X1BTL19.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E08C(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E184(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E08C) undefined4 f_0605E08C(undefined4 param_1,int param_2,int param_3,int param_4)
{
  x012_unit_place(0x605f8e0,param_2,param_3,param_4);
  return 0;
}

ORIG(0x0605E184) void f_0605E184(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int unaff_r10;
  int in_pr;
  
  x002_cutscene_begin();
  x012_cost_fill(2,param_2,param_3,param_4,in_pr,unaff_r10);
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x012_e19(-1,0x80,param_3,param_4);
  iVar2 = 2;
  x012_e36(0,2);
  iVar1 = x012_unit_path_to(0,iVar2,param_3,param_4,in_pr,unaff_r10);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0,iVar2,param_3,param_4,in_pr,unaff_r10);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0,((short)((uint)iVar2 >> 0x10) + -0x20) * 0x10000,
          (int)(short)((uint)iVar1 >> 0x10) << 0x10,param_4,in_pr);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

