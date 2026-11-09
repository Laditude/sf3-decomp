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
  s1st_task_add(FN(0x0605E3C4),0x100);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E3C4) int f_0605E3C4(undefined4 param_1,int param_2,int param_3,int param_4,int param_5)
{
  int iVar1;
  int in_pr;
  
  iVar1 = x012_unit_path_to(0,param_2,param_3,param_4);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E0C4(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E184(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E244(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605E304(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E0C4) void f_0605E0C4(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;


  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x988;
  iVar1 = x002_promotion_tier(1);
  x012_e19(iVar1 * 0x3c | 0x801,0x80);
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

ORIG(0x0605E184) void f_0605E184(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;


  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x988;
  iVar1 = x002_promotion_tier(1);
  x012_e19(iVar1 * 0x3c | 0x801,0x80);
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

ORIG(0x0605E244) void f_0605E244(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;


  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x988;
  iVar1 = x002_promotion_tier(1);
  x012_e19(iVar1 * 0x3c | 0x801,0x80);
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

ORIG(0x0605E304) void f_0605E304(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;


  
  x002_cutscene_begin();
  x012_cost_fill(2);
  (*(volatile u32 *)0x06023B04) = 0x988;
  iVar1 = x002_promotion_tier(1);
  x012_e19(iVar1 * 0x3c | 0x801,0x80);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E438(void);
void f_0605E4BC(void);

ORIG(0x0605E438) void f_0605E438(void)
{
  /* funcdiff: --stub 060701B0=0,06070198=0,0607018C=0,060700E4=0,06070060=0,06070084=0,06070150=0x060E0000 --nargs 060701B0=2,06070198=1,0607018C=3,060700E4=2 */
  int iVar1;

  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x988;
  iVar1 = x002_promotion_tier(1);
  x022_say(iVar1 * 0x3c | 0x801,0x80);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2000000,0x5d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4BC) void f_0605E4BC(void)
{
  /* funcdiff: --stub 060701B0=0,06070198=0,0607018C=0,060700E4=0,06070060=0,06070084=0,06070150=0x060E0000 --nargs 060701B0=2,06070198=1,0607018C=3,060700E4=2 */
  int iVar1;

  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x988;
  iVar1 = x002_promotion_tier(1);
  x022_say(iVar1 * 0x3c | 0x801,0x80);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2300000,0x3700000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  return;
}

