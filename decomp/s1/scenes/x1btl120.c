/* X1BTL120.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E704 ((s32 (*)())0x0605E704)
undefined4 f_0605E4B4(void);
undefined4 f_0605E4DC(void);
undefined4 f_0605E59C(int param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E664(void);
undefined4 f_0605E67C(void);

ORIG(0x0605E4B4) undefined4 f_0605E4B4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x518);
  if (iVar1 != 0) {
    x002_remove_item(0x80,0);
  }
  return 0;
}

ORIG(0x0605E4DC) undefined4 f_0605E4DC(void)
{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  
  uVar6 = 0;
  iVar2 = x002_flag_test(0x519);
  if (((iVar2 == 0) && (iVar2 = x002_flag_test(0x114), iVar2 != 0)) &&
     (5 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f))) {
    iVar5 = 0;
    ((s32 (*)())f_0605E704)();
    iVar2 = 0x80;
    do {
      iVar3 = x002_get_unit_record(iVar2);
      if (((*(byte *)(iVar3 + 0x98) != 0) && (*(byte *)(iVar3 + 0x98) < 0x80)) &&
         (0 < *(short *)(iVar3 + 0x82))) {
        cVar1 = *(char *)(iVar3 + 0x97);
        if (((cVar1 != '\0') && (cVar1 != '\x03')) &&
           ((cVar1 != '\a' &&
            (((cVar1 != '\b' && (cVar1 != '\t')) &&
             (uVar4 = x012_unit_slot_flags(iVar2), (uVar4 & 0x40) == 0)))))) {
          iVar5 = iVar5 + 1;
        }
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0xbc);
    if (iVar5 == 0) {
      uVar6 = 1;
    }
  }
  return uVar6;
}

ORIG(0x0605E59C) undefined4 f_0605E59C(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int a1;
  int unaff_r10;
  int in_pr;
  
  iVar1 = x002_flag_test(0x518);
  if (iVar1 == 0) {
    a1 = 0x80;
    iVar1 = x002_get_unit_record(0x80);
    if (*(short *)(iVar1 + 0x10) != *(short *)(iVar1 + 0x82)) {
      x002_cutscene_begin();
      x012_unit_set_trigger_mask(0x80,param_1);
      x012_cost_fill(10,param_1,param_3,param_4,in_pr,unaff_r10);
      (*(volatile u32 *)0x06023B04) = 0x986;
      x012_e19(0x80,0x80,param_3,param_4);
      x012_cost_fill(10,a1,param_3,param_4,in_pr,unaff_r10);
      x002_flag_set(0x518);
      x002_cutscene_end();
    }
  }
  iVar1 = x002_flag_test(0x519);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x80);
    if (*(short *)(iVar1 + 0x82) < 2) {
      ((s32 (*)())f_0605E704)();
    }
  }
  return 0;
}

ORIG(0x0605E664) undefined4 f_0605E664(void)
{
  x002_flag_clear(0x519);
  return 0;
}

ORIG(0x0605E67C) undefined4 f_0605E67C(void)
{
  x002_flag_clear(0x519);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#undef f_0605E704
undefined4 f_0605E69C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E704(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E69C) undefined4 f_0605E69C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x519);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98d;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E704) void f_0605E704(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  int a1;


  
  x002_cutscene_begin();
  a1 = 0x80;
  iVar1 = 1;
  x012_ai_strategy_magic(0x80,1);
  x012_occ_clear();
  x012_cost_fill(0x1e);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x80,0);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x80,3);
  x012_unit_set_ai_mode(0x80);
  x012_cost_fill(10);
  (*(volatile u32 *)0x06023B04) = 0x987;
  iVar1 = a1;
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x80,4);
  x012_unit_set_ai_mode(0x80);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x80,3);
  x012_unit_set_ai_mode(0x80);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x91, 0x1);
  x012_cost_fill(10);
  x012_e19(0x91,0x80);
  x012_cost_fill(10);
  s1st_sound_cmd(0x214);
  dVar2 = 0x605fc8c;
  x012_path_dirs(0x80,0x605fc8c);
  x012_ai_return_home(0x80);
  dVar2 = 0x10000000;
  x012_ai_strategy_item(0x80,0x10000000,0x10000000);
  x007_unit_obj_replace(0x80);
  iVar1 = x002_get_unit_record(0x80);
  *(undefined1 *)(iVar1 + 0x99) = 0;
  iVar1 = x002_get_unit_record(0x80);
  *(undefined1 *)(iVar1 + 0x98) = 0;
  x002_cutscene_end();
  x002_flag_set(0x519);
  return;
}

