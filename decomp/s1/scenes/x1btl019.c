/* X1BTL019.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E090(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E0F4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E1CC(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E28C(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E34C(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E40C(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E090) undefined4 f_0605E090(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x499);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x52a), iVar1 == 1)) {
    x002_cutscene_begin();
    ((s32 (*)())f_0605E0F4)();
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  x012_unit_place(0x605f800,param_2,param_3,param_4);
  return 0;
}

ORIG(0x0605E0F4) void f_0605E0F4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int a1;
  int unaff_r11;
  int in_pr;
  
  a1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x14,a1,param_3,param_4,in_pr,unaff_r11);
  x012_ai_strategy_magic(0,1,param_3,param_4,in_pr,unaff_r11);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  x012_occ_clear();
  x012_e36(0,2);
  x012_AI(0,0x6f00000,0x4500000,param_4,in_pr);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x012_e36(0,2);
  x012_AI(0,0x6f00000,0x5700000,param_4,in_pr);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x012_e36(0,2);
  x012_AI(0,0x7700000,0x6100000,param_4,in_pr);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  return;
}

ORIG(0x0605E1CC) void f_0605E1CC(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int unaff_r10;
  int in_pr;
  
  x002_cutscene_begin();
  x012_cost_fill(2,param_2,param_3,param_4,in_pr,unaff_r10);
  (*(volatile u32 *)0x06023B04) = 0x989;
  iVar1 = x002_promotion_tier(1);
  x012_e19(iVar1 * 0x3c | 0x801,0x80,param_3,param_4);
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
  x012_AI(0,(int)(short)((uint)iVar2 >> 0x10) << 0x10,
          ((short)((uint)iVar1 >> 0x10) + -0x20) * 0x10000,param_4,in_pr);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E28C) void f_0605E28C(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int unaff_r10;
  int in_pr;
  
  x002_cutscene_begin();
  x012_cost_fill(2,param_2,param_3,param_4,in_pr,unaff_r10);
  (*(volatile u32 *)0x06023B04) = 0x989;
  iVar1 = x002_promotion_tier(1);
  x012_e19(iVar1 * 0x3c | 0x801,0x80,param_3,param_4);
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

ORIG(0x0605E34C) void f_0605E34C(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int unaff_r10;
  int in_pr;
  
  x002_cutscene_begin();
  x012_cost_fill(2,param_2,param_3,param_4,in_pr,unaff_r10);
  (*(volatile u32 *)0x06023B04) = 0x989;
  iVar1 = x002_promotion_tier(1);
  x012_e19(iVar1 * 0x3c | 0x801,0x80,param_3,param_4);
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
  x012_AI(0,(int)(short)((uint)iVar2 >> 0x10) << 0x10,
          ((short)((uint)iVar1 >> 0x10) + 0x20) * 0x10000,param_4,in_pr);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E40C) void f_0605E40C(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int unaff_r10;
  int in_pr;
  
  x002_cutscene_begin();
  x012_cost_fill(2,param_2,param_3,param_4,in_pr,unaff_r10);
  (*(volatile u32 *)0x06023B04) = 0x989;
  iVar1 = x002_promotion_tier(1);
  x012_e19(iVar1 * 0x3c | 0x801,0x80,param_3,param_4);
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
  x012_AI(0,((short)((uint)iVar2 >> 0x10) + 0x20) * 0x10000,
          (int)(short)((uint)iVar1 >> 0x10) << 0x10,param_4,in_pr);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

