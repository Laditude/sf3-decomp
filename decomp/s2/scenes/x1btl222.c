/* X1BTL222.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x006_set_rect ((s32 (*)())0x06043E08)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0605E1EC ((s32 (*)())FN(0x0605E1EC))
#define f_0605E634 ((s32 (*)())FN(0x0605E634))
#define f_0605EA20 ((s32 (*)())FN(0x0605EA20))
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
    bank_s2_file_load(0x16a,0);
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
  x012_ai_follow_order(0x30000,0x18000,param_3,param_4);
  dVar3 = 0x4f00000;
  iVar5 = 1;
  x012_ai_return_home_ex(0x2100000,0xffa70000,0x4f00000,1);
  iVar2 = 0x50;
  x012_cell_taken(0xa00000,0x50,dVar3,iVar5);
  x012_occ_clear();
  x012_cost_fill(0x28,iVar2,dVar3,iVar5);
  iVar1 = x012_unit_path_to(0x41,iVar2,dVar3,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x012_unit_path_to(0x42,iVar2,dVar3,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_ai_strategy_item(0x41,0x2100000,0x4f00000,iVar5);
  dVar4 = 0x4f00000;
  dVar3 = 0x2100000;
  x012_ai_strategy_item(0x42,0x2100000,0x4f00000,iVar5);
  x012_cost_fill(0x14,dVar3,dVar4,iVar5);
  a1_00 = 0x80;
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  FUN_06070474(0x3e,0);
  iVar1 = 0;
  FUN_06070474(0x3f, 0x0);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  x012_unit_has_held_triggers(0x3e, 0x2);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  s1st_sound_cmd(0x222);
  iVar1 = x012_unit_path_to(0x42,iVar1,dVar4,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = 0;
  x012_e36(0x42,0);
  x012_cost_fill(4,iVar1,dVar4,iVar5);
  x012_e36(0x41,3);
  iVar2 = 1;
  x012_e36(0x42,1);
  x012_cost_fill(9,iVar2,dVar4,iVar5);
  iVar1 = x012_unit_path_to(0x41,iVar2,dVar4,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x012_unit_path_to(0x42,iVar2,dVar4,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_cost_fill(0x1e,iVar2,dVar4,iVar5);
  x012_e36(0x41,1);
  x012_unit_set_trigger_mask(0x3e,0x41);
  iVar1 = 0x41;
  x012_unit_set_trigger_mask(0x3f,0x41);
  x012_cost_fill(10,iVar1,dVar4,iVar5);
  iVar1 = 3;
  x012_unit_has_held_triggers(0x3e, 0x3);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  s1st_sound_cmd(0x33);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3f,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x41,0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x41,0x3e);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  x012_unit_has_held_triggers(0x3e, 0x2);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x3f,0x3e);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  x012_unit_set_trigger_mask(0x3e,0x41);
  iVar1 = 0x41;
  x012_unit_set_trigger_mask(0x3f,0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3f,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x41,0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3f,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x3e,0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  x012_unit_set_trigger_mask(0x3f,0x41);
  iVar1 = 0x41;
  x012_unit_set_trigger_mask(0x3e,0x41);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x41,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  x012_unit_has_held_triggers(0x3e, 0x2);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  x012_unit_set_trigger_mask(0x3e,0x8d);
  iVar1 = 0x8d;
  x012_unit_set_trigger_mask(0x3f,0x8d);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x8d, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x8d,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3f,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x8d, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x8d,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x3e,0x3d);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,dVar4,iVar5);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  x012_ai_return_home_ex(0x1900000,0xffa70000,0x5300000,1);
  dVar3 = 0x5a0000;
  iVar5 = 0;
  iVar2 = 0x50;
  x012_occ_get(0,0x5a0000, 0x50, 0x0);
  x012_cost_fill(0x50,dVar3,iVar2,iVar5);
  x012_occ_clear();
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  x012_ai_return_home_ex(0x2100000,0xffa70000,0x4f00000,1);
  dVar3 = 0xffa60000;
  iVar5 = 0;
  iVar2 = 0x50;
  x012_occ_get(0,0xffa60000, 0x50, 0x0);
  x012_cost_fill(0x50,dVar3,iVar2,iVar5);
  s1st_sound_cmd(0xf0);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x3e,0x3f);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  x012_unit_set_trigger_mask(0x3f,0x41);
  iVar1 = 0x41;
  x012_unit_set_trigger_mask(0x3e,0x41);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  x012_unit_has_held_triggers(0x3e, 0x2);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x41,0x3e);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 3;
  x012_e36(0x41,3);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  a1_01 = 0x1f00000;
  dVar4 = 0x5300000;
  dVar3 = a1_01;
  x012_ai_strategy_item(0x42,0x1f00000,0x5300000,iVar5);
  s1st_sound_cmd(0x222);
  iVar1 = x012_unit_path_to(0x42,dVar3,dVar4,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = 0;
  x012_e36(0x42,0);
  x012_cost_fill(4,iVar1,dVar4,iVar5);
  iVar1 = x012_unit_path_to(0x3e,iVar1,dVar4,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = 1;
  x012_e36(0x42,1);
  x012_cost_fill(9,iVar1,dVar4,iVar5);
  iVar1 = x012_unit_path_to(0x42,iVar1,dVar4,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  a1 = 0x10000000;
  x012_ai_strategy_item(0x42,0x10000000,0x10000000,iVar5);
  dVar3 = a1;
  dVar4 = a1;
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000,iVar5);
  x012_cost_fill(10,dVar3,dVar4,iVar5);
  iVar1 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 0x3f;
  x012_unit_set_trigger_mask(0x41,0x3f);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 3;
  x012_e36(0x41,3);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  dVar3 = 0x4b00000;
  x012_ai_strategy_item(0x42,0x1f00000,0x4b00000,iVar5);
  s1st_sound_cmd(0x222);
  iVar1 = x012_unit_path_to(0x42,a1_01,dVar3,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = 0;
  x012_e36(0x42,0);
  x012_cost_fill(4,iVar1,dVar3,iVar5);
  iVar1 = x012_unit_path_to(0x3f,iVar1,dVar3,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = 1;
  x012_e36(0x42,1);
  x012_cost_fill(9,iVar1,dVar3,iVar5);
  iVar1 = x012_unit_path_to(0x42,iVar1,dVar3,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_ai_strategy_item(0x42,0x10000000,0x10000000,iVar5);
  dVar3 = a1;
  dVar4 = a1;
  x012_ai_strategy_item(0x3f,0x10000000,0x10000000,iVar5);
  x012_cost_fill(10,dVar3,dVar4,iVar5);
  iVar1 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 0;
  x012_unit_slot_param(0x41,0x0);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  iVar1 = 3;
  x012_e36(0x41,3);
  x012_cost_fill(0x14,iVar1,dVar4,iVar5);
  dVar4 = 0x4f00000;
  dVar3 = 0x2100000;
  x012_ai_strategy_item(0x42,0x2100000,0x4f00000,iVar5);
  s1st_sound_cmd(0x222);
  iVar1 = x012_unit_path_to(0x42,dVar3,dVar4,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = 0;
  x012_e36(0x42,0);
  x012_cost_fill(4,iVar1,dVar4,iVar5);
  iVar1 = x012_unit_path_to(0x41,iVar1,dVar4,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = 1;
  x012_e36(0x42,1);
  x012_cost_fill(9,iVar1,dVar4,iVar5);
  iVar1 = x012_unit_path_to(0x42,iVar1,dVar4,iVar5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_ai_strategy_item(0x42,0x10000000,0x10000000,iVar5);
  dVar3 = a1;
  x012_ai_strategy_item(0x41,0x10000000,0x10000000,iVar5);
  x012_cost_fill(0x14,a1,dVar3,iVar5);
  x002_play_scene_music();
  x012_ai_return_home_ex(0x1300000,0xffa70000,0x5300000,1);
  dVar3 = 0x3c0000;
  iVar5 = 0;
  iVar2 = 0x50;
  x012_occ_get(0,0x3c0000, 0x50, 0x0);
  x012_cost_fill(0x50,dVar3,iVar2,iVar5);
  x012_occ_clear();
  x012_cost_fill(0x1e,dVar3,iVar2,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x40, 0x2);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x40,0x3d);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = a1_00;
  x012_e19(0x40,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 0x40;
  x012_unit_set_trigger_mask(0x8d,0x40);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = a1_00;
  x012_e19(0x8d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  x012_unit_has_held_triggers(0x40, 0x2);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  x012_unit_set_trigger_mask(0x40,0x8d);
  iVar1 = 0x8d;
  x012_unit_set_trigger_mask(0x3d,0x8d);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 0;
  x012_unit_slot_param(0x8d,0x0);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x8d, 0x2);
  x012_cost_fill(0x14,iVar1,iVar2,iVar5);
  x012_e19(0x8d,0x80,iVar2,iVar5);
  x012_cost_fill(0x14,a1_00,iVar2,iVar5);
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
  iVar1 = s1st_task_add(FN(0x06060730),0x100);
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
    pcVar1 = (code *)FN(0x06061C78);
  }
  else {
    pcVar1 = (code *)FN(0x060615A4);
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
  
  sVar3 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_170DC ((s32 (*)())FN1ST(0x060170DC))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define FUN_06070408 ((s32 (*)())0x06070408)
#define FUN_06070450 ((s32 (*)())0x06070450)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_06060950 ((s32 (*)())FN(0x06060950))
#undef f_0605E634
#undef f_0605EA20
void f_0605E634(void);
void f_0605EA20(void);
void f_06060730(void);

ORIG(0x0605E634) void f_0605E634(void)
{
  /* funcdiff: --stub 060701E0=0,060701B0=0,060701A4=0,06070210=0,060701F8=0,060701BC=0,0607024C=0,060700E4=0,06070000=0,06014090=0 --nargs 060701E0=2,060701B0=2,060701A4=3,06070210=2,060701F8=2,060701BC=1,0607024C=2,060700E4=2,06070000=1 */
  /* battle cutscene: its X022 exports (the state has X012 at their slots) are stubbed so the grid runs the whole sequence and compares each call's arguments */
  u16 *cam;

  if (x002_flag_test(0x8f7) == 1) {
    x022_actor_set_pos(0x14,0x2000000,0x6300000);
    x022_actor_set_pos(0x3d,0x1e00000,0x6500000);
    x022_actor_set_pos(0x15,0x2200000,0x6500000);
    cam = (*(u16 *volatile *)0x0603CA80);
    (*(u16 *volatile *)0x0603CA80)[1] = 0x3000;
    *(*(u16 *volatile *)0x0603CA20) = *cam;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  }
  if (x002_flag_test(0x8f8) == 1) {
    x022_actor_set_pos(0x14,0x3f00000,0x6500000);
    x022_actor_set_pos(0x3d,0x3d00000,0x6700000);
    x022_actor_set_pos(0x15,0x4100000,0x6700000);
    cam = (*(u16 *volatile *)0x0603CA80);
    (*(u16 *volatile *)0x0603CA80)[1] = 0x800;
    *(*(u16 *volatile *)0x0603CA20) = *cam;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  }
  if (x002_flag_test(0x8f9) == 1) {
    x022_actor_set_pos(0x14,0x5e00000,0x6300000);
    x022_actor_set_pos(0x3d,0x5c00000,0x6500000);
    x022_actor_set_pos(0x15,0x6000000,0x6500000);
    cam = (*(u16 *volatile *)0x0603CA80);
    (*(u16 *volatile *)0x0603CA80)[1] = 0xd000;
    *(*(u16 *volatile *)0x0603CA20) = *cam;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  }
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_turn_to(0x15,-0x8000);
  x022_camera_follow(0x14,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x15);
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_turn_to(0x15,-0x8000);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
}

ORIG(0x0605EA20) void f_0605EA20(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,06070168=0,060701B0=0,060701A4=0,0607015C=0,06070210=0,060701F8=0,06070198=0,06070180=0,0607018C=0,0607027C=0,06070294=0x060E0000,060702A0=0,06070264=0,06070288=0,060702B8=0,060700E4=0,06070000=0,06014090=0,06070480=0,06070408=0x060E0000,06070450=0,0606070C=0,06060950=0,06043E2C=0 --nargs 060701E0=2,06070150=1,06070168=2,060701B0=2,060701A4=3,0607015C=3,06070210=2,060701F8=2,06070198=1,06070180=1,0607018C=3,0607027C=4,06070294=0,060702A0=4,06070264=2,06070288=0,060702B8=2,060700E4=2,06070000=1,06070480=1,06070408=1,06070450=1,0606070C=1,06060950=1,06043E2C=3 */
  /* battle cutscene: its X022 exports (the state has X012 at their slots) and the in-file helpers are stubbed, so the grid runs the whole sequence and compares each call's arguments */
  int iVar1;
  short sVar2;
  int iVar6;
  int iVar7;
  int iVar8;
  
  x002_cutscene_begin();
  iVar8 = 0x92;
  do {
    iVar1 = x002_get_unit_record(iVar8);
    *(undefined1 *)(iVar1 + 0x99) = 1;
    *(undefined1 *)(iVar1 + 0x98) = 4;
    x022_actor_set_pos(iVar8, 0x10000000, 0x10000000);
    iVar8 = (int)(short)((short)iVar8 + 1);
  } while (iVar8 < 0x98);
  x022_actor_turn_to(0x8d, -32768);
  iVar8 = x022_actor_get(0x8d);
  *(undefined1 *)(iVar8 + 0x5c) = 0;
  iVar8 = x022_actor_get(0x8d);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 2;
  iVar8 = x022_actor_get(0x8d);
  *(byte *)(iVar8 + 0x5c) = *(byte *)(iVar8 + 0x5c) | 0x40;
  x022_camera_set_speed(0x20000, 0x10000);
  x022_camera_move(0x1f00000, -1, 0x6900000, 1);
  x022_camera_yaw_to(0xb40000, 0x64);
  x022_camera_wait();
  x022_wait(0x28);
  iVar8 = x022_camera_obj();
  *(undefined1 *)(iVar8 + 0x5d) = 0;
  x022_camera_rotate(0xf0000, 0, 0x64, 0);
  x022_camera_set_speed(0x30000, 0x18000);
  x022_camera_move(0x1a00000, -5636096, 0x4f00000, 1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_camera_rotate(-917504, 0x320000, 0x64, 0);
  x022_wait(0x64);
  (*(volatile u32 *)0x06023B04) = 0x993;
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfeaaaaab;
  x022_wait(0x1e);
  x022_actor_turn_to(0x3d, 0);
  x022_wait(0x14);
  x022_actor_boing(0x3d, 2);
  x022_wait(0x14);
  x022_say(0x3d, 0x80);
  x022_wait(0x14);
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
  x022_wait(0xa);
  x022_actor_turn_to(0x3e, 0);
  x022_actor_turn_to(0x3f, 0);
  x022_actor_turn_to(0x40, 0);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 3);
  x022_actor_boing(0x3f, 3);
  x022_actor_boing(0x40, 3);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e, 0x3d);
  x022_wait(0xa);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f, 0x3d);
  x022_actor_turn_toward(0x40, 0x3d);
  x022_wait(0x14);
  x022_say(0x3d, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 2);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 1);
  x022_wait(0xa);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d, 0x3e);
  x022_wait(0x14);
  x022_say(0x3d, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f, 2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f, 0x3e);
  x022_wait(0xa);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e, 0x3f);
  x022_wait(0xa);
  x022_actor_boing(0x3e, 2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e, 0x3d);
  x022_wait(0x14);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e, 0x9a);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e, 0x9b);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e, 0x3d);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 2);
  x022_wait(0x14);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 3);
  x022_wait(0x14);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x40, 3);
  x022_wait(0x14);
  x022_say(0x40, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 3);
  x022_actor_boing(0x3f, 3);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e, 0x40);
  x022_actor_turn_toward(0x3f, 0x40);
  x022_wait(0x14);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x2100000, 0x5500000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_wait(0xa);
  x022_actor_boing(0x40, 2);
  x022_wait(0xa);
  x022_say(0x40, 0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f, 0x3e);
  x022_actor_turn_toward(0x3e, 0x3f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e, 0x40);
  x022_actor_turn_toward(0x3f, 0x40);
  x022_wait(0x14);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x40, 3);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40, 0x3f);
  x022_wait(0x14);
  x022_say(0x40, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f, 2);
  x022_wait(0x14);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40, 0x3e);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 1);
  x022_actor_boing(0x40, 1);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40, 0x3d);
  x022_wait(0x14);
  x022_actor_set_speed(0x40, 0x20000, 0x10000);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x2000000, 0x5500000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_turn_toward(0x3e, 0x3d);
  x022_actor_turn_toward(0x3f, 0x3d);
  x022_actor_boing(0x40, 2);
  x022_wait(0xa);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1f00000, 0x5400000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_boing(0x40, 2);
  x022_wait(0xa);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1e00000, 0x5300000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_turn_toward(0x40, 0x3d);
  x022_wait(0x14);
  x022_camera_move(0x1c00000, -5636096, 0x5500000, 1);
  x022_camera_rotate(0, 0x640000, 0x64, 0);
  x022_wait(0x64);
  s1st_sound_cmd(0xf0);
  x022_say(0x3d, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x40, 2);
  x022_wait(0x14);
  x022_say(0x40, 0x80);
  x022_wait(0x14);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1d40000, 0x5300000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_say(0x40, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d, 3);
  x022_wait(0x14);
  x022_actor_boing(0x40, 1);
  x022_wait(0xa);
  x022_say(0x40, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 2);
  x022_wait(0x14);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d, 0x7000);
  x022_actor_turn_to(0x40, 0x5000);
  x022_wait(0xa);
  x022_actor_set_speed(0x3d, 0x60000, 0x30000);
  x022_actor_set_speed(0x40, 0x60000, 0x30000);
  x022_actor_run_script(0x3d, 0x60620dc);
  x022_actor_run_script(0x40, 0x60620dc);
  iVar8 = x022_actor_get(0x3d);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d, 2);
  x022_actor_walk_to(0x3d, 0x1b00000, 0x5700000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x3d);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1c00000, 0x5300000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_turn_to(0x3d, 0x7000);
  x022_wait(0xa);
  iVar8 = x022_actor_get(0x3d);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_walk_to(0x3d, 0x1900000, 0x5700000);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1b00000, 0x5700000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_turn_to(0x40, 0x5000);
  x022_wait(5);
  x022_actor_walk_to(0x3d, 0x1700000, 0x5700000);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1900000, 0x5700000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_turn_to(0x3d, 0x5000);
  x022_actor_turn_to(0x40, 0x5000);
  x022_wait(5);
  x022_actor_walk_to(0x3d, 0x1500000, 0x5500000);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1700000, 0x5700000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_turn_to(0x3d, 0x5000);
  x022_actor_turn_to(0x40, 0x5000);
  x022_wait(5);
  x022_actor_walk_to(0x3d, 0x1300000, 0x5500000);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1500000, 0x5500000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_turn_to(0x3d, 0x5000);
  x022_actor_turn_to(0x40, 0x5000);
  x022_wait(5);
  x022_actor_walk_to(0x3d, 0x1100000, 0x5500000);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1300000, 0x5500000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_turn_to(0x3d, 0x5000);
  x022_actor_turn_to(0x40, 0x5000);
  x022_wait(5);
  x022_actor_walk_to(0x3d, 0xf00000, 0x5500000);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0x1100000, 0x5500000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_turn_to(0x3d, 0x4000);
  x022_actor_turn_to(0x40, 0x4000);
  x022_wait(5);
  x022_actor_walk_to(0x3d, 0xd00000, 0x5500000);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40, 2);
  x022_actor_walk_to(0x40, 0xf00000, 0x5500000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40, 1);
  x022_wait(1);
  iVar8 = x022_actor_get(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_wait(5);
  x022_actor_turn_to(0x3d, 0x4000);
  x022_actor_turn_to(0x40, 0x4000);
  x022_wait(5);
  iVar8 = x022_actor_get(0x3d);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  x022_actor_run_script(0x3d, 0x60620d8);
  x022_actor_run_script(0x40, 0x60620d8);
  x022_wait(0x14);
  x022_camera_rotate(0, -6553600, 0x64, 0);
  x022_wait(0x64);
  x022_actor_boing(0x40, 3);
  x022_wait(0x14);
  x022_say(0x40, 0x80);
  x022_wait(0x14);
  s1st_sound_cmd(0x24);
  x022_actor_set_anim(0x9a, 2);
  x022_actor_walk_to(0x9a, 0xf00000, 0x5700000);
  x022_actor_set_anim(0x99, 2);
  x022_actor_walk_to(0x99, 0xd00000, 0x5700000);
  x022_actor_set_anim(0x98, 2);
  x022_actor_walk_to(0x98, 0x1100000, 0x5500000);
  x022_actor_set_anim(0x9c, 2);
  x022_actor_walk_to(0x9c, 0xd00000, 0x5300000);
  x022_actor_set_anim(0x9b, 2);
  x022_actor_walk_to(0x9b, 0xf00000, 0x5300000);
  x022_actor_wait_move(0x9b);
  x022_actor_set_anim(0x9b, 1);
  x022_wait(5);
  x022_actor_set_anim(0x9a, 1);
  x022_actor_set_anim(0x99, 1);
  x022_actor_set_anim(0x98, 1);
  x022_actor_set_anim(0x9c, 1);
  x022_actor_set_anim(0x9b, 1);
  x022_actor_turn_to(0x9a, 0x4000);
  x022_actor_turn_to(0x99, 0x4000);
  x022_actor_turn_to(0x98, 0x4000);
  x022_actor_turn_to(0x9c, 0x4000);
  x022_actor_turn_to(0x9b, 0x4000);
  x022_wait(0xa);
  FUN_06070480(0x9a);
  FUN_06070480(0x99);
  FUN_06070480(0x98);
  FUN_06070480(0x9c);
  FUN_06070480(0x9b);
  x022_actor_boing(0x3e, 2);
  x022_wait(0x14);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x40, 2);
  x022_wait(0x14);
  x022_say(0x40, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 2);
  x022_wait(0x14);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x40, 2);
  x022_wait(0x14);
  x022_say(0x40, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f, 2);
  x022_wait(0x14);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 2);
  x022_wait(0x14);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e, 0x3f);
  x022_wait(0xa);
  x022_actor_turn_toward(0x3f, 0x3e);
  x022_wait(0x14);
  x022_actor_boing(0x3f, 2);
  x022_wait(0x14);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 2);
  x022_wait(0x14);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f, 2);
  x022_wait(0x14);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  s1st_sound_cmd(0xf0);
  x022_actor_turn_to(0x3f, 0x4000);
  x022_wait(0xa);
  x022_actor_turn_to(0x3f, -16384);
  x022_wait(0xa);
  x022_actor_turn_to(0x3f, 0);
  x022_wait(0x14);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x3e, -12288);
  x022_camera_rotate(0, -6553600, 0x64, 0);
  s1st_wait_frames(0x64);
  s1st_sound_cmd(0x11);
  (*(volatile u32 *)0x06023AF4) = 2;
  x006_light_tint(-8, -8, -8);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  s1st_sound_cmd(0x25a);
  s1st_wait_frames(0xa);
  iVar8 = FUN_06070408(0x192);
  iVar1 = x022_actor_get(0x8d);
  iVar7 = (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10;
  iVar1 = x022_actor_get(0x8d);
  iVar6 = (int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10;
  FUN_06070450(iVar8,iVar6,iVar7);
  *(undefined1 *)(iVar8 + 0x5c) = 6;
  *(dword *)(iVar8 + 0x1c) = 0x18000;
  f_0606070C(0x8d);
  sVar2 = 0;
  f_06060950(0x8d);
  s1st_sound_cmd(0x258);
  s1st_wait_frames(0x14);
  iVar1 = x022_actor_get(0x8d);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x8d);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_camera_rotate(0, -6553600, 0x64, 0);
  x022_actor_run_script(0x8d, 0x60621c0);
  x022_actor_wait_script(0x8d);
  x022_actor_run_script(0x8d, 0x6062130);
  do {
    iVar1 = x022_actor_get(0x8d);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x8d);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x8d);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    x022_wait(3);
    iVar1 = x022_actor_get(0x8d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    s1st_wait_frames(3);
    sVar2 = sVar2 + 1;
  } while (sVar2 < 0x32);
  iVar1 = x022_actor_get(0x8d);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_run_script(0x8d, 0x6062178);
  x022_actor_wait_script(0x8d);
  iVar1 = x022_actor_get(0x8d);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
  (*(volatile u8 *)0x0606238A) = 1;
  s1st_wait_frames(0x5a);
  s1st_sound_cmd(0xfb);
  s1st_wait_frames(5);
  s1st_sound_cmd(0x24b);
  (*(volatile u32 *)0x06023AF4) = 10;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),10);
  s1st_fade_wait();
  x006_light_tint(8, 8, 8);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  *(undefined1 *)(iVar8 + 0x5c) = 0;
  s1st_task_remove(FN(0x06060730));
  s1st_task_remove(FN(0x060609F8));
  s1st_task_remove(FN(0x06060AE0));
  iVar1 = x022_actor_get(0x8d);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_say(0x8d, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f, 2);
  x022_wait(0x14);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x8d, 2);
  x022_wait(0x14);
  x022_say(0x8d, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x8d, 2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x8d, 0x3d);
  x022_wait(0x14);
  x022_say(0x8d, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f, 2);
  x022_wait(0x14);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x8d, 2);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 2);
  x022_wait(0xa);
  x022_say(0x3e, 0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x8d, 0x3e);
  x022_wait(0x14);
  x022_say(0x8d, 0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f, 2);
  x022_wait(0x14);
  x022_say(0x3f, 0x80);
  x022_wait(0x14);
  x022_camera_rotate(0, 0x640000, 0x64, 0);
  x022_wait(0x64);
  x022_actor_boing(0x8d, 2);
  x022_wait(0x14);
  x022_actor_turn_to(0x8d, 0);
  x022_wait(0x14);
  x022_say(0x8d, 0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f, 0x3e);
  x022_actor_turn_toward(0x3e, 0x3f);
  x022_wait(0x14);
  x022_actor_boing(0x3e, 2);
  x022_actor_boing(0x3f, 2);
  x022_wait(0x14);
  x022_actor_boing(0x8d, 2);
  x022_wait(0x14);
  x022_say(0x8d, 0x80);
  iVar1 = 0x92;
  x022_actor_set_pos(0x92, 0x1700000, 0x5700000);
  x022_actor_set_pos(0x93, 0x2500000, 0x5700000);
  x022_actor_set_pos(0x94, 0x2500000, 0x5300000);
  x022_actor_set_pos(0x95, 0x2700000, 0x5100000);
  x022_actor_set_pos(0x96, 0x1500000, 0x5100000);
  x022_actor_set_pos(0x97, 0x1700000, 0x5300000);
  do {
    x022_actor_run_script(iVar1, 0x6062224);
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 0x98);
  s1st_sound_cmd(0x22d);
  s1st_wait_frames(0x28);
  iVar8 = 0x92;
  do {
    FUN_06070480(iVar8);
    iVar8 = (int)(short)((short)iVar8 + 1);
  } while (iVar8 < 0x98);
  s1st_sound_cmd(0xf0);
  s1st_wait_frames(0x14);
  x002_play_scene_music();
  s1st_debug_print(0x605ea14, 0, 0x13);
  x002_cutscene_end();
  return;
}

/* 17 Nov 2026: a cutscene task (added and removed with X022 in); the port read its 0x0607xxxx calls as X012's slots (retarget.py had no state for a task): they are S2's X022 slots, here S3's actor_get (slot 28; S2 26), where S3's slot 26 is say_at, which loads a portrait and waits frames inside the task pass (docs/ENGINE_NOTES.md, the battle-77 draw-job queue overflow) */
ORIG(0x06060730) void f_06060730(void)
{
  /* funcdiff: --stub 06070150=0x060E0000 --nargs 06070150=1 (the draft passed with 06070138, the port's old reading) */
  /* the lookup at 06070150 (actor by id) answers a scratch address, so the grid runs the whole draw; the state has X012 there, which hangs on the grid's ids */
  short sVar1;
  int iVar2;
  dword a1;
  int uVar4;

  iVar2 = x022_actor_get((*(volatile u32 *)0x06067590));
  (*(volatile u32 *)0x06064BD0) = *(int *)(iVar2 + 0xc);
  iVar2 = x022_actor_get(0x3e);
  (*(volatile u32 *)0x06064BD4) = *(int *)(iVar2 + 0x10);
  iVar2 = x022_actor_get((*(volatile u32 *)0x06067590));
  (*(volatile u32 *)0x06064BD8) = *(int *)(iVar2 + 0x14);
  (*(volatile s16 *)0x06064BCC) = 0;
  (*(volatile s16 *)0x06064BC8) = 0;
  if ((*(volatile s32 *)0x060623F0) < (int)0x10000) {
    (*(volatile s32 *)0x060623F0) = (*(volatile s32 *)0x060623F0) + 0x51e;
    (*(volatile s32 *)0x060623F4) = (*(volatile s32 *)0x060623F4) + 0x51e;
    (*(volatile u32 *)0x060623F8) = (*(volatile u32 *)0x060623F8) + 0x51e;
  }
  if (((*(volatile s8 *)0x0606238A) == '\x01') && (0 < (int)(*(volatile s32 *)0x060623F4))) {
    (*(volatile s32 *)0x060623F4) = (*(volatile s32 *)0x060623F4) - 0x28f;
  }
  sVar1 = (*(volatile s16 *)0x06062400);
  if (((*(volatile s16 *)0x060623FE) < 0x18) && (sVar1 = (*(volatile s16 *)0x06062400) + 1, (short)((*(volatile s16 *)0x06062400) + 1) == 2)) {
    (*(volatile s16 *)0x060623FE) = (*(volatile s16 *)0x060623FE) + 1;
    sVar1 = (*(volatile s16 *)0x06062400) + 2;
  }
  (*(volatile s16 *)0x06062400) = sVar1;
  (*(volatile s16 *)0x06064BCA) = (*(volatile s16 *)0x06064BCA) + 0x666;
  (*(volatile s16 *)0x060623FE) = (*(volatile s16 *)0x060623FE) + (*(volatile s16 *)0x060623FC);
  if (0x18 < (*(volatile s16 *)0x060623FE)) {
    (*(volatile s16 *)0x060623FC) = -1;
  }
  if ((*(volatile s16 *)0x060623FE) < 0x12) {
    (*(volatile s16 *)0x060623FC) = 1;
  }
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)0x06064BD0),(*(volatile u32 *)0x06064BD4),(*(volatile u32 *)0x06064BD8));
  s1st_09A64((int)(*(volatile s16 *)0x06064BC8));
  s1st_09ADC((int)(*(volatile s16 *)0x06064BCA));
  uVar4 = 0;
  s1st_09B54((int)(*(volatile s16 *)0x06064BCC));
  do {
    s1st_15620();
    s1st_09ADC((s16)((uVar4 * 0x1e0000) / 360));
    s1st_slTranslate((int)(*(volatile s16 *)0x060623FE) << 0x10,0,0);
    a1 = (*(volatile s32 *)0x060623F4);
    if (((*(volatile s8 *)0x0606238A) == '\0') && ((uVar4 & 1) != 0)) {
      a1 = 0xe666;
    }
    s1st_slScale((*(volatile s32 *)0x060623F0),a1,(*(volatile u32 *)0x060623F8));
    s1st_170DC(0x60623dc);
    s1st_15650();
    uVar4 = (short)(uVar4 + 1);
  } while (uVar4 < 0xc);
  s1st_15650();
  return;
}

