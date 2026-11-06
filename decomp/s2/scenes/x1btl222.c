/* X1BTL222.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x006_set_rect ((s32 (*)())0x06043E08)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0605E1EC ((s32 (*)())0x0605E1EC)
#define f_0605E634 ((s32 (*)())0x0605E634)
#define f_0605EA20 ((s32 (*)())0x0605EA20)
undefined4 f_0605E52C(void);
undefined4 f_0605E858(int param_1);
void f_0605FBDC(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_06060350(int param_1);
undefined4 f_060604E4(void);
undefined4 f_06060508(void);
void f_06060588(int param_1,undefined4 param_2,undefined4 param_3);
void f_060605D4(int param_1,short param_2);
undefined4 f_06060638(void);
void f_0606070C(undefined4 param_1);
void f_06060B70(void);
undefined4 f_06060CAC(short param_1);
undefined1 f_06060D2C(short param_1);
undefined4 f_06060E40(void);

ORIG(0x0605E52C) undefined4 f_0605E52C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x8fa);
  if (iVar1 == 1) {
    x002_flag_set(0x280);
  }
  iVar1 = x002_flag_test(0x8f6);
  if (iVar1 != 1) {
    x007_map_reset();
    x012_range_from_cost(0x6062380,0x2d0000);
    x022_cutscene_start(0x06062320);
    ((s32 (*)())f_0605E634)();
    x002_flag_set(0x8f6);
    (*(code *)0x2431210)(0x16a,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar1 = x002_flag_test(0x131);
    if (iVar1 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
  }
  return 0;
}

ORIG(0x0605E858) undefined4 f_0605E858(int param_1)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) != '\x04') {
    return 0;
  }
  iVar1 = x002_flag_test(0x8fa);
  if (iVar1 == 0) {
    f_0605EA20();
    x002_flag_set(0x280);
    x002_flag_set(0x8fa);
    (*(volatile u8 *)0x060B749F) = 0;
    (*(volatile u8 *)0x060B729F) = 0;
  }
  iVar1 = x002_flag_test(0x8fb);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x260), iVar1 == 1)) {
    ((s32 (*)())f_0605FBDC)();
    x002_flag_set(0x8fb);
  }
  (*(volatile u8 *)0x060B750D) = 0;
  (*(volatile u8 *)0x060B750F) = 0;
  iVar1 = x002_flag_test(0x8fb);
  if (iVar1 == 0) {
    (*(volatile u8 *)0x060B749F) = 0;
    (*(volatile u8 *)0x060B729F) = 0;
  }
  if (param_1 == 0x8e) {
    iVar1 = x002_get_unit_record(0x8d);
    if (*(char *)(iVar1 + 0xaf) != -1) {
      x002_flag_set(0x2a0);
    }
    iVar1 = x002_get_unit_record(0x8e);
    if (*(char *)(iVar1 + 0xaf) == -1) {
      return 0;
    }
    iVar1 = 0x2a0;
  }
  else if (param_1 == 0x8f) {
    iVar1 = x002_get_unit_record(0x8d);
    if (*(char *)(iVar1 + 0xaf) != -1) {
      x002_flag_set(0x2a1);
    }
    iVar1 = x002_get_unit_record(0x8f);
    if (*(char *)(iVar1 + 0xaf) == -1) {
      return 0;
    }
    iVar1 = 0x2a1;
  }
  else if (param_1 == 0x90) {
    iVar1 = x002_get_unit_record(0x8d);
    if (*(char *)(iVar1 + 0xaf) != -1) {
      x002_flag_set(0x2a2);
    }
    iVar1 = x002_get_unit_record(0x90);
    if (*(char *)(iVar1 + 0xaf) == -1) {
      return 0;
    }
    iVar1 = 0x2a2;
  }
  else {
    if (param_1 != 0x91) {
      return 0;
    }
    iVar1 = x002_get_unit_record(0x8d);
    if (*(char *)(iVar1 + 0xaf) != -1) {
      x002_flag_set(0x2a3);
    }
    iVar1 = x002_get_unit_record(0x91);
    if (*(char *)(iVar1 + 0xaf) == -1) {
      return 0;
    }
    iVar1 = 0x2a3;
  }
  x002_flag_set(iVar1);
  return 0;
}

ORIG(0x0605FBDC) void f_0605FBDC(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  dword dVar3;
  dword dVar4;
  int iVar5;
  dword a1;
  int a1_00;
  dword a1_01;
  int unaff_r14;
  int in_pr;
  
  x002_cutscene_begin();
  iVar1 = 0xf0;
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023B04) = 0x9bb;
  iVar1 = x012_occ_build(iVar1,param_2);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_follow_order(0x30000,0x18000,param_3,param_4,in_pr);
  dVar3 = 0x4f00000;
  iVar5 = 1;
  x012_ai_return_home_ex(0x2100000,0xffa70000,0x4f00000,1,in_pr,unaff_r14);
  iVar2 = 0x50;
  x012_cell_taken(0xa00000,0x50,dVar3,iVar5);
  x012_occ_clear();
  x012_cost_fill(0x28,iVar2,dVar3,iVar5,in_pr,unaff_r14);
  iVar1 = x012_unit_path_to(0x41,iVar2,dVar3,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x012_unit_path_to(0x42,iVar2,dVar3,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_ai_strategy_item(0x41,0x2100000,0x4f00000,iVar5,in_pr);
  dVar4 = 0x4f00000;
  dVar3 = 0x2100000;
  x012_ai_strategy_item(0x42,0x2100000,0x4f00000,iVar5,in_pr);
  x012_cost_fill(0x14,dVar3,dVar4,iVar5,in_pr,unaff_r14);
  a1_00 = 0x80;
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  FUN_06070474(0x3e,0);
  iVar1 = 0;
  FUN_06070474(0x3f, 0x0);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x3e);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  s1st_sound_cmd(0x222);
  iVar1 = x012_unit_path_to(0x42,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = 0;
  x012_e36(0x42,0);
  x012_cost_fill(4,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_e36(0x41,3);
  iVar2 = 1;
  x012_e36(0x42,1);
  x012_cost_fill(9,iVar2,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = x012_unit_path_to(0x41,iVar2,dVar4,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x012_unit_path_to(0x42,iVar2,dVar4,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_cost_fill(0x1e,iVar2,dVar4,iVar5,in_pr,unaff_r14);
  x012_e36(0x41,1);
  x012_unit_set_trigger_mask(0x3e,0x41);
  iVar1 = 0x41;
  x012_unit_set_trigger_mask(0x3f,0x41);
  x012_cost_fill(10,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 3;
  x012_unit_has_held_triggers(0x3e);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  s1st_sound_cmd(0x33);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3f,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x41,0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x41,0x3e);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x3e);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x3f,0x3e);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3e,0x41);
  iVar1 = 0x41;
  x012_unit_set_trigger_mask(0x3f,0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3f,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x41,0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3f,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x3e,0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3f,0x41);
  iVar1 = 0x41;
  x012_unit_set_trigger_mask(0x3e,0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x3e);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3e,0x8d);
  iVar1 = 0x8d;
  x012_unit_set_trigger_mask(0x3f,0x8d);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x8d);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x8d,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3f,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x8d);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x8d,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x3e,0x3d);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  x012_ai_return_home_ex(0x1900000,0xffa70000,0x5300000,1,in_pr,unaff_r14);
  dVar3 = 0x5a0000;
  iVar5 = 0;
  iVar2 = 0x50;
  x012_occ_get(0,0x5a0000);
  x012_cost_fill(0x50,dVar3,iVar2,iVar5,in_pr,unaff_r14);
  x012_occ_clear();
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  x012_ai_return_home_ex(0x2100000,0xffa70000,0x4f00000,1,in_pr,unaff_r14);
  dVar3 = 0xffa60000;
  iVar5 = 0;
  iVar2 = 0x50;
  x012_occ_get(0,0xffa60000);
  x012_cost_fill(0x50,dVar3,iVar2,iVar5,in_pr,unaff_r14);
  s1st_sound_cmd(0xf0);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x3e,0x3f);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3f,0x41);
  iVar1 = 0x41;
  x012_unit_set_trigger_mask(0x3e,0x41);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x3e);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x41,0x3e);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x41,3);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  a1_01 = 0x1f00000;
  dVar4 = 0x5300000;
  dVar3 = a1_01;
  x012_ai_strategy_item(0x42,0x1f00000,0x5300000,iVar5,in_pr);
  s1st_sound_cmd(0x222);
  iVar1 = x012_unit_path_to(0x42,dVar3,dVar4,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = 0;
  x012_e36(0x42,0);
  x012_cost_fill(4,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = x012_unit_path_to(0x3e,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = 1;
  x012_e36(0x42,1);
  x012_cost_fill(9,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = x012_unit_path_to(0x42,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  a1 = 0x10000000;
  x012_ai_strategy_item(0x42,0x10000000,0x10000000,iVar5,in_pr);
  dVar3 = a1;
  dVar4 = a1;
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000,iVar5,in_pr);
  x012_cost_fill(10,dVar3,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x41,0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x41,3);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  dVar3 = 0x4b00000;
  x012_ai_strategy_item(0x42,0x1f00000,0x4b00000,iVar5,in_pr);
  s1st_sound_cmd(0x222);
  iVar1 = x012_unit_path_to(0x42,a1_01,dVar3,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = 0;
  x012_e36(0x42,0);
  x012_cost_fill(4,iVar1,dVar3,iVar5,in_pr,unaff_r14);
  iVar1 = x012_unit_path_to(0x3f,iVar1,dVar3,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = 1;
  x012_e36(0x42,1);
  x012_cost_fill(9,iVar1,dVar3,iVar5,in_pr,unaff_r14);
  iVar1 = x012_unit_path_to(0x42,iVar1,dVar3,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_ai_strategy_item(0x42,0x10000000,0x10000000,iVar5,in_pr);
  dVar3 = a1;
  dVar4 = a1;
  x012_ai_strategy_item(0x3f,0x10000000,0x10000000,iVar5,in_pr);
  x012_cost_fill(10,dVar3,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 0;
  x012_unit_slot_param(0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x41,3);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  dVar4 = 0x4f00000;
  dVar3 = 0x2100000;
  x012_ai_strategy_item(0x42,0x2100000,0x4f00000,iVar5,in_pr);
  s1st_sound_cmd(0x222);
  iVar1 = x012_unit_path_to(0x42,dVar3,dVar4,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = 0;
  x012_e36(0x42,0);
  x012_cost_fill(4,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = x012_unit_path_to(0x41,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = 1;
  x012_e36(0x42,1);
  x012_cost_fill(9,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  iVar1 = x012_unit_path_to(0x42,iVar1,dVar4,iVar5,in_pr,unaff_r14);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_ai_strategy_item(0x42,0x10000000,0x10000000,iVar5,in_pr);
  dVar3 = a1;
  x012_ai_strategy_item(0x41,0x10000000,0x10000000,iVar5,in_pr);
  x012_cost_fill(0x14,a1,dVar3,iVar5,in_pr,unaff_r14);
  x002_play_scene_music();
  x012_ai_return_home_ex(0x1300000,0xffa70000,0x5300000,1,in_pr,unaff_r14);
  dVar3 = 0x3c0000;
  iVar5 = 0;
  iVar2 = 0x50;
  x012_occ_get(0,0x3c0000);
  x012_cost_fill(0x50,dVar3,iVar2,iVar5,in_pr,unaff_r14);
  x012_occ_clear();
  x012_cost_fill(0x1e,dVar3,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x40);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x40,0x3d);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x40,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 0x40;
  x012_unit_set_trigger_mask(0x8d,0x40);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x8d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x40);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x40,0x8d);
  iVar1 = 0x8d;
  x012_unit_set_trigger_mask(0x3d,0x8d);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 0;
  x012_unit_slot_param(0x8d);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x8d);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5,in_pr,unaff_r14);
  x012_e19(0x8d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,a1_00,iVar2,iVar5,in_pr,unaff_r14);
  x002_cutscene_end();
  return;
}

ORIG(0x06060350) undefined4 f_06060350(int param_1)
{
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = x002_get_unit_record(0x8d);
  if (*(short *)(iVar1 + 0x82) < 1) {
    return 1;
  }
  iVar1 = f_0605E1EC(param_1);
  if (iVar1 != 0) {
    uVar2 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar2 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar1 = x012_unit_move_to_group(param_1,(int)uVar2,iVar1);
    x007_unit_vanish(param_1);
    if (iVar1 == 0) {
      iVar1 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
    else {
      iVar1 = x002_flag_test(0x22d);
      if (iVar1 == 0) {
        s1st_debug_print(0x6060334,0x18,0x18);
        x002_flag_set(0x22d);
      }
    }
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) != '\x04') goto LAB_06060482;
  if (param_1 == 0x8e) {
    iVar1 = 0x2a0;
LAB_0606044c:
    x002_flag_clear(iVar1);
  }
  else {
    if (param_1 == 0x8f) {
      iVar1 = 0x2a1;
      goto LAB_0606044c;
    }
    if (param_1 == 0x90) {
      iVar1 = 0x2a2;
      goto LAB_0606044c;
    }
    if (param_1 == 0x91) {
      iVar1 = 0x2a3;
      goto LAB_0606044c;
    }
  }
  iVar1 = x002_flag_test(0x114);
  if (iVar1 != 0) {
    iVar1 = x002_get_unit_record(0x8d);
    *(undefined1 *)(iVar1 + 0xaf) = 0xff;
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0xaf) = 0xff;
    iVar1 = x002_get_unit_record(0x8f);
    *(undefined1 *)(iVar1 + 0xaf) = 0xff;
    iVar1 = x002_get_unit_record(0x90);
    *(undefined1 *)(iVar1 + 0xaf) = 0xff;
    iVar1 = x002_get_unit_record(0x91);
    *(undefined1 *)(iVar1 + 0xaf) = 0xff;
  }
LAB_06060482:
  s1st_debug_print(0x6060340,0,10);
  s1st_debug_print_dec
            ((int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c),0,0xb);
  return 0;
}

ORIG(0x060604E4) undefined4 f_060604E4(void)
{
  x002_flag_clear(0x8fa);
  x002_flag_clear(0x8fb);
  return 0;
}

ORIG(0x06060508) undefined4 f_06060508(void)
{
  x002_flag_clear(0x8fa);
  x002_flag_clear(0x8fb);
  return 0;
}

ORIG(0x06060588) void f_06060588(int param_1,undefined4 param_2,undefined4 param_3)
{
  int a0;
  
  a0 = x007_unit_obj(param_1);
  if (a0 != 0) {
    x005_obj_stop(a0);
    *(undefined4 *)(a0 + 0x28) = 0;
    *(undefined4 *)(a0 + 0x2c) = 0;
    *(undefined4 *)(a0 + 0x30) = 0;
    *(undefined4 *)(a0 + 0xc) = param_2;
    *(undefined4 *)(a0 + 0x14) = param_3;
    *(dword *)(a0 + 0x3c) = 0x80000000;
    *(dword *)(a0 + 0x40) = 0x80000000;
    *(dword *)(a0 + 0x3c) = 0x80000000;
  }
  return;
}

ORIG(0x060605D4) void f_060605D4(int param_1,short param_2)
{
  short sVar1;
  bool bVar2;
  int iVar3;
  word wVar4;
  short *psVar5;
  
  iVar3 = x007_unit_obj(param_1);
  if (iVar3 != 0) {
    psVar5 = (short *)(iVar3 + 8);
    sVar1 = *psVar5;
    while( true ) {
      wVar4 = param_2 - sVar1;
      bVar2 = true;
      if (wVar4 == 0) {
        bVar2 = false;
      }
      else {
        if ((short)0x1000 < (short)wVar4) {
          wVar4 = 0x1000;
        }
        if ((short)wVar4 < (short)0xf000) {
          wVar4 = 0xf000;
        }
        *psVar5 = wVar4 + sVar1;
      }
      if (!bVar2) break;
      s1st_wait_frames(1);
      sVar1 = *psVar5;
    }
  }
  return;
}

ORIG(0x06060638) undefined4 f_06060638(void)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    iVar1 = x002_flag_test(0x8fa);
    if (iVar1 == 1) {
      f_06060588(0x3d,0xd00000,0x5500000);
      f_06060588(0x40,0xf00000,0x5500000);
      f_060605D4(0x3d,0x4000);
      f_060605D4(0x40,0x4000);
      f_060605D4(0x3e,0);
    }
    f_06060588(0x41,0x10000000,0x10000000);
    f_06060588(0x42,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x8fb);
    if (iVar1 == 1) {
      f_06060588(0x3e,0x10000000,0x10000000);
      f_06060588(0x3f,0x10000000,0x10000000);
    }
    x006_set_rect(1,0x50,0x44c,800,0x708);
  }
  return 0;
}

ORIG(0x0606070C) void f_0606070C(undefined4 param_1)
{
  int iVar1;
  
  (*(volatile u32 *)0x06067590) = param_1;
  iVar1 = s1st_task_add(0x6060730,0x100);
  return;
}

ORIG(0x06060B70) void f_06060B70(void)
{
  code *pcVar1;
  undefined4 uVar2;
  
  (*(char *volatile *)0x060675A8) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x060675A8) & 2U) == 0) || (((int)*(*(char *volatile *)0x060675A8) & 0x80U) != 0)) {
    (*(volatile u32 *)0x060675A4) = 0x29210c;
    (*(volatile u16 *)0x060675A0) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060675A4) = 0x60a000c;
    (*(volatile u16 *)0x060675A0) = (*(volatile s16 *)0x060A0008);
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    pcVar1 = (code *)0x6061c78;
  }
  else {
    pcVar1 = (code *)0x60615a4;
  }
  uVar2 = (*pcVar1)();
  return;
}

ORIG(0x06060CAC) undefined4 f_06060CAC(short param_1)
{
  int iVar1;
  int a0;
  
  a0 = (int)param_1;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    if (0xc < (a0 - 0x80U & 0xffff)) {
      return 0;
    }
    iVar1 = x002_get_unit_record(0x14);
    if (*(char *)(iVar1 + 0x98) != '\x04') {
      return 0;
    }
  }
  else {
    if (0xc < (a0 - 0x80U & 0xffff)) {
      return 0;
    }
    iVar1 = x002_get_unit_record(0x14);
    if (*(char *)(iVar1 + 0x98) != '\x02') {
      return 0;
    }
  }
  x012_unit_set_ai_mode(a0,3);
  return 0;
}

ORIG(0x06060D2C) undefined1 f_06060D2C(short param_1)
{
  int iVar1;
  int iVar2;
  
  iVar2 = (int)param_1;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    switch(iVar2) {
    case 0x8e:
    case 0x8f:
    case 0x90:
    case 0x91:
      iVar2 = x002_get_unit_record(iVar2);
      if (*(byte *)(iVar2 + 0x98) < 0x80) {
        return 0;
      }
      iVar2 = x002_get_unit_record(0x8d);
      if ((*(uint *)(iVar2 + 0x7c) & 0xff00ff00) != 0xe002600) {
        return 0;
      }
      return 1;
    case 0x96:
    case 0x97:
      iVar2 = x002_get_unit_record(iVar2);
      if (0 < *(short *)(iVar2 + 0x82)) {
        return 0;
      }
      iVar1 = x002_flag_test(0x261);
      if (((iVar1 != 0) || (iVar1 = x002_flag_test(0x262), iVar1 != 0)) &&
         ((*(byte *)(iVar2 + 0x47) & 3) == 0)) {
        return 1;
      }
    }
  }
  return 0;
}

ORIG(0x06060E40) undefined4 f_06060E40(void)
{
  u32 pipe_frame[39];   /* the stack locals at Ghidra's offsets */
  short sVar3;
  int iVar1;
  int iVar2;
  int iVar4;
  
  sVar3 = (*(code *)0x2431230)(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar4 = (int)sVar3;
  iVar1 = x002_flag_test(0x8f7);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x8f9);
    iVar2 = 0;
    if ((iVar1 != 0) && (0 < iVar4)) {
      do {
        iVar1 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar2]);
        *(char *)(iVar1 + 0x7c) = (char)*(undefined2 *)(iVar2 * 4 + 0x60645b4);
        *(char *)(iVar1 + 0x7e) = (char)(&(*(volatile s16 *)0x060645B6))[iVar2 * 2];
        iVar2 = (int)(short)((short)iVar2 + 1);
      } while (iVar2 < iVar4);
    }
  }
  else {
    iVar1 = 0;
    if (0 < iVar4) {
      do {
        iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar1]);
        *(char *)(iVar2 + 0x7c) = (char)*(undefined2 *)(iVar1 * 4 + 0x6064584);
        *(char *)(iVar2 + 0x7e) = (char)(&(*(volatile s16 *)0x06064586))[iVar1 * 2];
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < iVar4);
    }
  }
  iVar1 = x002_get_unit_record(0x96);
  *(undefined1 *)(iVar1 + 0x98) = 4;
  *(undefined1 *)(iVar1 + 0x99) = 1;
  iVar1 = x002_get_unit_record(0x97);
  *(undefined1 *)(iVar1 + 0x98) = 4;
  *(undefined1 *)(iVar1 + 0x99) = 1;
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_06060534(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x06060534) undefined4 f_06060534(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  dVar2 = 0x9d3;
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x8fa);
  if (iVar1 == 1) {
    dVar2 = 0x9d4;
  }
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

