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

/* (27 Nov 2026, syncb5) 0x060608CA is no function: it is inside the scene's warp table (header +0x18 = 0x060608C8: the
 * section word 0x0000000B for scene 11, then {id 1 -> 83.2}, {id 2 -> 80.2}, {id 62 -> 80.2}, the end 0x1FF). Its words
 * 0x000B 0x17FF read as `rts; mov.l r15,@(60,r7)`, so the finder (tools/decomp/scenes.py, after the 0x0000 padding word)
 * took it for one and scene_pipe's draft of 2026-11-10 (f_060608CA, a store of the stack pointer) passed its tests. As C
 * its slot was freed: the relink (and the packed build) wrote nops over the section word and the victory warp, X002's
 * warp (export 2) found no section for scene 11 and returned 999, so every end of battle B5 (won, lost, Egress) reloaded
 * 11.1 and the battle started again (OPEN_ISSUES, the all-in-one's Synchronology stopped at switch 16). Not to be written
 * again: the bytes stay the original's (the build's ENTRY keeps them). */
NOT_CODE(0x060608CA)

