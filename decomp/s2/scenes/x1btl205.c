/* X1BTL205.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E1F4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E360(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F6A4(short param_1);

ORIG(0x0605E1F4) undefined4 f_0605E1F4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int a1;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x200);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x218), iVar1 != 0)) {
    x002_cutscene_begin();
    a1 = 0x80;
    iVar1 = 1;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
    x012_ai_strategy_magic(0x80,1,param_3,param_4);
    x012_occ_clear();
    x012_cost_fill(0x1e,iVar1,param_3,param_4);
    (*(volatile u32 *)0x06023B04) = 0x9b3;
    iVar1 = a1;
    x012_e19(0x80,0x80,param_3,param_4);
    x012_cost_fill(10,iVar1,param_3,param_4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x82, 0x1);
    x012_cost_fill(10,iVar1,param_3,param_4);
    iVar1 = a1;
    x012_unit_set_trigger_mask(0x82,0x80);
    x012_cost_fill(10,iVar1,param_3,param_4);
    x012_e19(0x82,0x80,param_3,param_4);
    iVar1 = 3;
    x012_unit_has_held_triggers(0x80, 0x3);
    x012_cost_fill(0xf,iVar1,param_3,param_4);
    iVar1 = 4;
    x012_e36(0x80,4);
    x012_unit_set_ai_mode(0x80,iVar1);
    iVar1 = a1;
    x012_e19(0x80,0x80,param_3,param_4);
    x012_cost_fill(0x1e,iVar1,param_3,param_4);
    x012_e19(0x800,0x80,param_3,param_4);
    x012_cost_fill(10,a1,param_3,param_4);
    x012_e19(0x878,0x80,param_3,param_4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x80, 0x1);
    x012_cost_fill(10,iVar1,param_3,param_4);
    iVar1 = 4;
    x012_e36(0x80,4);
    x012_unit_set_ai_mode(0x80,iVar1);
    x012_cost_fill(10,iVar1,param_3,param_4);
    iVar1 = 4;
    x012_e36(0x80,4);
    x012_unit_set_ai_mode(0x80,iVar1);
    x012_cost_fill(0x1e,iVar1,param_3,param_4);
    iVar1 = 4;
    x012_e36(0x80,4);
    x012_unit_set_ai_mode(0x80,iVar1);
    x012_e19(0x80,0x80,param_3,param_4);
    x002_cutscene_end();
    x002_flag_set(0x200);
  }
  return 0;
}

ORIG(0x0605E360) undefined4 f_0605E360(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9f8;
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F6A4) undefined4 f_0605F6A4(short param_1)
{
  int iVar1;
  
  switch((int)param_1) {
  case 0x87:
  case 0x88:
  case 0x89:
    iVar1 = x012_AI(3,0,0,0,0);
    if (((short)iVar1 == 0) && (iVar1 = x012_AI(6,0,0,0,0), (short)iVar1 == 0)) {
      iVar1 = x012_AI(5,0,0,0,0);
      if (((short)iVar1 == 0) && (iVar1 = x012_AI(4,0,0,0,0), (short)iVar1 == 0)) {
LAB_0605f808:
        iVar1 = 0;
      }
      else {
        iVar1 = 3;
      }
    }
    else {
      iVar1 = 2;
    }
    break;
  case 0x8a:
  case 0x8b:
  case 0x8c:
    iVar1 = x012_AI(4,0,0,0,0);
    if (((short)iVar1 == 0) && (iVar1 = x012_AI(6,0,0,0,0), (short)iVar1 == 0)) {
      iVar1 = x012_AI(5,0,0,0,0);
      if (((short)iVar1 == 0) && (iVar1 = x012_AI(3,0,0,0,0), (short)iVar1 == 0)) goto LAB_0605f808;
      iVar1 = 3;
    }
    else {
      iVar1 = 2;
    }
    break;
  case 0x8d:
  case 0x8e:
    iVar1 = x012_AI(3,0,0,0,0);
    if ((((short)iVar1 == 0) && (iVar1 = x012_AI(4,0,0,0,0), (short)iVar1 == 0)) &&
       (iVar1 = x012_AI(5,0,0,0,0), (short)iVar1 == 0)) {
      iVar1 = x012_AI(6,0,0,0,0);
      if ((short)iVar1 == 0) goto LAB_0605f808;
      iVar1 = 3;
    }
    else {
      iVar1 = 2;
    }
    break;
  default:
    goto switchD_0605f6c8_default;
  }
  x012_unit_set_ai_mode((s16)((int)param_1),iVar1);
switchD_0605f6c8_default:
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_060608CA(int param_1,int param_2,int param_3,int param_4);

ORIG(0x060608CA) void f_060608CA(int param_1,int param_2,int param_3,int param_4)
{
  *(void **)(param_4 + 0x3c) = __builtin_stack_address();
}

