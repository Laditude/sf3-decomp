/* X1BTL14.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E44C ((s32 (*)())FN(0x0605E44C))
undefined4 f_0605E3B8(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E3B8) undefined4 f_0605E3B8(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_flag_set(0x284);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    x012_battle_tables_mask(0x606022C);
  }
  iVar1 = x002_flag_test(0x48b);
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0x495);
    if (iVar1 == 0) {
      x002_cutscene_begin();
      ((s32 (*)())f_0605E44C)();
      x002_flag_set(0x495);
      x002_cutscene_end();
    }
  }
  x012_unit_place(0x60602b0,param_2,param_3,param_4);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E44C
int f_0605E2D8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605E310(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605E348(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605E380(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E44C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E528(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E5D4(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E680(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E72C(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E2D8) int f_0605E2D8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x967;
  x012_e19(0x3c,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E310) int f_0605E310(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x967;
  x012_e19(0x3c,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E348) int f_0605E348(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x967;
  x012_e19(0x3c,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E380) int f_0605E380(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x967;
  x012_e19(0x3c,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E44C) void f_0605E44C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;


  
  x012_battle_deploy(0x60602f8);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x966;
  iVar1 = 0x80;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(10);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x4d00000,0x3b00000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x002_flag_clear(0x12f);
  return;
}

ORIG(0x0605E528) void f_0605E528(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;


  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x967;
  x012_e19(0x3c,0x80);
  iVar2 = 2;
  x012_e36(0,2);
  iVar1 = x012_unit_path_to(0);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0,(int)(short)((uint)iVar2 >> 0x10) << 0x10,
          ((short)((uint)iVar1 >> 0x10) + -0x20) * 0x10000);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5D4) void f_0605E5D4(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;


  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x967;
  x012_e19(0x3c,0x80);
  iVar2 = 2;
  x012_e36(0,2);
  iVar1 = x012_unit_path_to(0);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0,((short)((uint)iVar2 >> 0x10) + -0x20) * 0x10000,
          (int)(short)((uint)iVar1 >> 0x10) << 0x10);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E680) void f_0605E680(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;


  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x967;
  x012_e19(0x3c,0x80);
  iVar2 = 2;
  x012_e36(0,2);
  iVar1 = x012_unit_path_to(0);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0,(int)(short)((uint)iVar2 >> 0x10) << 0x10,
          ((short)((uint)iVar1 >> 0x10) + 0x20) * 0x10000);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E72C) void f_0605E72C(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;


  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x967;
  x012_e19(0x3c,0x80);
  iVar2 = 2;
  x012_e36(0,2);
  iVar1 = x012_unit_path_to(0);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0,((short)((uint)iVar2 >> 0x10) + 0x20) * 0x10000,
          (int)(short)((uint)iVar1 >> 0x10) << 0x10);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x002_cutscene_end();
  return;
}

