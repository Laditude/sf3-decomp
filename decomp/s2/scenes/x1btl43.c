/* X1BTL43.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E06C(undefined4 param_1,int param_2);

ORIG(0x0605E06C) undefined4 f_0605E06C(undefined4 param_1,int param_2)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  dword dVar4;
  int unaff_r14;
  int in_pr;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    x002_cutscene_begin();
    iVar2 = 1;
    x002_prefetch_exit(1);
    iVar2 = x012_occ_build(iVar2,param_2);
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    dVar4 = 0x56c0000;
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    iVar3 = 0;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_ai_return_home_ex(0x55a0000,-1,0x56c0000,0,in_pr,unaff_r14);
    iVar2 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x012_cost_fill(0x1e,iVar2,dVar4,iVar3,in_pr,unaff_r14);
    x012_unit_slot_param(0x14);
    x012_e36(0x14,2);
    x012_AI(0x14,0x5a70000,0x56c0000,iVar3,in_pr);
    x012_unit_slot_flags(0x14);
    x012_AI(0x14,0x5cf0000,0x6770000,iVar3,in_pr);
    x012_unit_slot_flags(0x14);
    param_2 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_sound_cmd(0x20c);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    x002_cutscene_begin();
    iVar2 = 2;
    x002_prefetch_exit(2);
    iVar2 = x012_occ_build(iVar2,param_2);
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    dVar4 = 0x56c0000;
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    iVar3 = 0;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_ai_return_home_ex(0x55a0000,-1,0x56c0000,0,in_pr,unaff_r14);
    iVar2 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x012_cost_fill(0x1e,iVar2,dVar4,iVar3,in_pr,unaff_r14);
    x012_e36(0x14,2);
    x012_AI(0x14,0x5a70000,0x56c0000,iVar3,in_pr);
    x012_unit_slot_flags(0x14);
    x012_AI(0x14,0x55a0000,0x56c0000,iVar3,in_pr);
    x012_unit_slot_flags(0x14);
    x012_unit_slot_param(0x14);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_sound_cmd(0x20c);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  }
  return 0;
}

