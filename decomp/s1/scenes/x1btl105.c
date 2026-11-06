/* X1BTL105.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0605E258 ((s32 (*)())0x0605E258)
#define f_0605F62C ((s32 (*)())0x0605F62C)
#define f_06060DA8 ((s32 (*)())0x06060DA8)
int f_0605E6AC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E99C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605EDC0(void);
undefined4 f_0605F40C(void);
undefined4 f_0605F444(void);
undefined4 f_0605F484(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605F50C(uint param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F578(void);
void f_0605F5C4(int param_1,int param_2);
void f_0605F5F8(int param_1,int param_2);
undefined4 f_0605F6D8(short param_1);

ORIG(0x0605E6AC) int f_0605E6AC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a5;
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E99C) undefined4 f_0605E99C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  dword a1;
  int a3;
  dword a2;
  int a1_00;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x40e);
  if (iVar1 == 0) {
    x007_map_reset();
    dVar2 = 0x2d0000;
    x012_range_from_cost(0x6061108,0x2d0000);
    x012_list_adjacent(0,dVar2,param_3,param_4);
    x022_cutscene_start(0x06061114);
    a3 = 0;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    *(word *)((*(volatile u32 *)0x0603CA20) + 2) = 0x8000;
    x012_ai_return_home_ex(0x4b00000,-1,0x3300000,0,in_pr,unaff_r14);
    x012_unit_path_to_partial(0,0x40000,0x20000,a3,in_pr,unaff_r14);
    x012_e36(0,2);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    dVar2 = 0x2f00000;
    x012_AI(0,0x4b00000,0x2f00000,a3,in_pr);
    x012_occ_clear();
    x012_unit_set_trigger_mask(0x3e,0x40);
    iVar1 = 0x40;
    x012_monster(0x3f,0x40,dVar2,a3,in_pr,unaff_r14,unaff_r13,unaff_r12);
    x012_unit_slot_flags(0);
    x012_cost_fill(10,iVar1,dVar2,a3,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(0);
    x012_cost_fill(10,iVar1,dVar2,a3,in_pr,unaff_r14);
    iVar1 = 0;
    FUN_06070474(0, 0x0);
    x012_cost_fill(10,iVar1,dVar2,a3,in_pr,unaff_r14);
    iVar1 = 0x40;
    x012_unit_set_trigger_mask(0,0x40);
    x012_cost_fill(10,iVar1,dVar2,a3,in_pr,unaff_r14);
    (*(volatile u32 *)0x06023B04) = 0x985;
    a1_00 = 0x80;
    iVar1 = a1_00;
    x012_e19(0x3e,0x80,dVar2,a3);
    x012_cost_fill(0x1e,iVar1,dVar2,a3,in_pr,unaff_r14);
    x012_ai_strategy_item(1,0x4b00000,0x2f00000,a3,in_pr);
    a2 = 0x2d00000;
    a1 = 0x4900000;
    dVar2 = a2;
    x012_AI(1,0x4900000,0x2d00000,a3,in_pr);
    x012_cost_fill(2,a1,dVar2,a3,in_pr,unaff_r14);
    x012_ai_strategy_item(0x3d,0x4b00000,0x2f00000,a3,in_pr);
    dVar2 = 0x4d00000;
    x012_AI(0x3d,0x4d00000,0x2d00000,a3,in_pr);
    x012_cost_fill(10,dVar2,a2,a3,in_pr,unaff_r14);
    x012_unit_slot_param(0);
    x012_e36(1,1);
    x012_e36(0x3d,1);
    iVar1 = 0x3d;
    x012_monster(1,0x3d,a2,a3,in_pr,unaff_r14,unaff_r13,unaff_r12);
    x012_cost_fill(0x32,iVar1,a2,a3,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0,0x40);
    x012_unit_set_trigger_mask(1,0x40);
    x012_unit_set_trigger_mask(0x3d,0x40);
    iVar1 = 1;
    x012_ai_strategy_magic(0x40,1,a2,a3,in_pr,unaff_r14);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x012_occ_clear();
    x012_cost_fill(0x1e,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x3e,3);
    x012_cost_fill(0x1e,iVar1,a2,a3,in_pr,unaff_r14);
    x012_e19(0x3e,0x80,a2,a3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3f);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3f);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    x012_e19(0x3f,0x80,a2,a3);
    iVar1 = a1_00;
    x012_e19(0,0x80,a2,a3);
    x012_list_adjacent(1,iVar1,a2,a3);
    x012_cost_fill(0x1e,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x40,3);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    x012_e19(0x40,0x80,a2,a3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3e);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3e);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = a1_00;
    x012_e19(0x3e,0x80,a2,a3);
    x012_list_adjacent(0,iVar1,a2,a3);
    x012_list_adjacent(0x3d,iVar1,a2,a3);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x40,3);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 1;
    x012_ai_strategy_magic(0x3d,1,a2,a3,in_pr,unaff_r14);
    x012_cost_fill(1,iVar1,a2,a3,in_pr,unaff_r14);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    x012_occ_clear();
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 0;
    x012_unit_set_trigger_mask(1,0);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    x012_e19(1,0x80,a2,a3);
    iVar1 = 3;
    x012_e36(0,3);
    x012_cost_fill(0x28,iVar1,a2,a3,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0,0x3d);
    iVar1 = a1_00;
    x012_e19(0,0x80,a2,a3);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = a1_00;
    x012_e19(0x3d,0x80,a2,a3);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(1);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    iVar1 = 0x3d;
    x012_unit_set_trigger_mask(1,0x3d);
    x012_cost_fill(10,iVar1,a2,a3,in_pr,unaff_r14);
    x012_e19(1,0x80,a2,a3);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    x012_e19(0x3d,0x80,a2,a3);
    x012_cost_fill(0x14,a1_00,a2,a3,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0,3);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0,0x40);
    x012_unit_set_trigger_mask(1,0x40);
    iVar1 = 0x40;
    x012_unit_set_trigger_mask(0x3d,0x40);
    x012_cost_fill(0x14,iVar1,a2,a3,in_pr,unaff_r14);
    x012_e36(0,3);
    x002_flag_set(0x40e);
    (*(code *)0x2431250)(0x153,0);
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

ORIG(0x0605EDC0) undefined4 f_0605EDC0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x300);
  if (iVar1 != 0) {
    x002_flag_clear(0x300);
    x002_cutscene_begin();
    ((s32 (*)())f_0605F62C)(0);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605F40C) undefined4 f_0605F40C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    x002_cutscene_begin();
    ((s32 (*)())f_0605F62C)(0);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605F444) undefined4 f_0605F444(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    x002_cutscene_begin();
    ((s32 (*)())f_0605F62C)(0);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605F484) undefined4 f_0605F484(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  dVar2 = 0x99f;
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    iVar1 = x002_get_unit_record(0x8c);
    if (0 < *(short *)(iVar1 + 0x82)) {
      dVar2 = 0x9a0;
      goto LAB_0605f4c0;
    }
  }
  x003_msg_arg_set(0x80,1);
  x003_msg_arg_set(0x80,1);
LAB_0605f4c0:
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F50C) int f_0605F50C(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605E258();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9a1;
      x012_e19(0x3c,0x80,param_3,param_4);
      x002_cutscene_end();
      iVar2 = iVar1;
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}

ORIG(0x0605F578) void f_0605F578(void)
{
  int iVar1;
  code *pcVar2;
  
  iVar1 = x002_flag_test(0x40c);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x40d);
    if (iVar1 == 0) {
      return;
    }
    pcVar2 = (code *)0x605f5c4;
  }
  else {
    pcVar2 = (code *)0x605f5f8;
  }
  (*pcVar2)(0x18,0x21);
  return;
}

ORIG(0x0605F5C4) void f_0605F5C4(int param_1,int param_2)
{
  *(undefined1 *)(param_2 * 0x80 + param_1 * 2 + 0x60b6001) = 2;
  *(undefined1 *)(param_2 * 0x40 + param_1 + 0x60b8000) = 0x1a;
  return;
}

ORIG(0x0605F5F8) void f_0605F5F8(int param_1,int param_2)
{
  *(undefined1 *)(param_2 * 0x80 + param_1 * 2 + 0x60b6001) = 0;
  *(undefined1 *)(param_2 * 0x40 + param_1 + 0x60b8000) = 0x3b;
  return;
}

ORIG(0x0605F6D8) undefined4 f_0605F6D8(short param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_1 == 0x83) {
    iVar1 = x002_flag_test(0x201);
    if ((iVar1 != 0) || (iVar1 = x002_flag_test(0x40d), iVar1 != 0)) {
      iVar1 = f_06060DA8(0x83);
      iVar2 = 0;
      do {
        iVar3 = iVar1 + iVar2 * 4;
        if ((*(char *)(iVar3 + 0x13) == '\x01') && ((*(byte *)(iVar3 + 0x14) & 0x10) != 0)) {
          iVar1 = x002_get_unit_record(0x83);
          iVar2 = x002_get_unit_record(0x83);
          *(uint *)(iVar1 + 0x74) =
               *(uint *)(iVar2 + 0x74) & 0xfffffff0 | (int)*(char *)(iVar3 + 0x16) & 0xfU;
          return 0;
        }
        iVar2 = (int)(short)((short)iVar2 + 1);
      } while (iVar2 < 4);
    }
  }
  else if (((param_1 < 0x84) && (param_1 == 0x80)) &&
          ((iVar1 = x002_flag_test(0x201), iVar1 != 0 || (iVar1 = x002_flag_test(0x40d), iVar1 != 0)
           ))) {
    iVar1 = x002_get_unit_record(0x80);
    iVar2 = x002_get_unit_record(0x80);
    *(uint *)(iVar1 + 0x74) = *(uint *)(iVar2 + 0x74) | 0xf;
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E59C ((s32 (*)())0x0605E59C)
#undef f_0605F62C
void f_0605F62C(void);

ORIG(0x0605F62C) void f_0605F62C(void)
{
  int iVar1;
  dword a2;
  dword a3;
  int unaff_r9;
  int in_pr;
  
  iVar1 = x002_flag_test(0x40c);
  if (iVar1 == 0) {
    x012_ai_return_home_ex(0x3100000,-1,0x4300000,1,in_pr,unaff_r9);
    x012_occ_clear();
    x002_flag_set(0x40c);
    a3 = 0x300000;
    a2 = 0x4500000;
    f_0605E59C(0x3100000,0xff380000,0x4500000,0x300000,0x6666,0x3c);
    (*(volatile u32 *)0x06023B04) = 0x9a4;
    x012_e19(-1,0x80,a2,a3);
    ((s32 (*)())f_0605F578)(0);
    x002_flag_clear(0x22d);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_06060B48 ((s32 (*)())0x06060B48)
undefined4 f_0605EED0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605EED0) undefined4 f_0605EED0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  int iVar3;
  dword a2;
  int a3;
  int iVar4;
  dword a2_00;



  int iVar5;
  dword a1;




  
  iVar1 = x002_flag_test(0x40f);
  if (iVar1 == 0) {
    (*(code *)0x2431250)(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    FUN_06070468();
    dVar2 = 0x2d0000;
    x012_range_from_cost(0x6061108,0x2d0000);
    x012_list_adjacent(1);
    x012_list_adjacent(0x3d);
    x012_battle_deploy(0x60611bc);
    a3 = 0;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    *(word *)((*(volatile u32 *)0x0603CA20) + 2) = 0x8000;
    x012_ai_return_home_ex(0x3d00000,-1,0x5d00000,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x012_unit_path_to_partial(0,0x10000,0);
    x012_unit_path_to_partial(1,0x10000,0);
    x012_unit_path_to_partial(0x3d,0x10000,0);
    iVar3 = 0;
    x012_unit_path_to_partial(0x3e,0x10000,0);
    (*(volatile u32 *)0x06023B04) = 0x991;
    iVar1 = 2;
    x012_unit_has_held_triggers(0x3e, 0x2);
    x012_cost_fill(0x14);
    x012_unit_has_held_triggers(0x3e, 0x2);
    x012_unit_set_trigger_mask(1,0x3e);
    iVar1 = 0x3e;
    x012_unit_set_trigger_mask(0x3d,0x3e);
    x012_cost_fill(10);
    iVar5 = 0x80;
    x012_e19(0x3e,0x80);
    iVar1 = 3;
    x012_e36(0,3);
    x012_cost_fill(0x28);
    iVar1 = 2;
    x012_unit_has_held_triggers(0x3e, 0x2);
    x012_cost_fill(0x14);
    x012_e19(0x3e,0x80);
    iVar1 = 2;
    x012_unit_has_held_triggers(1, 0x2);
    x012_cost_fill(0x1e);
    x012_e19(1,0x80);
    iVar1 = 3;
    x012_unit_has_held_triggers(0x3e, 0x3);
    x012_cost_fill(0x14);
    x012_unit_has_held_triggers(0x3e, 0x3);
    iVar1 = iVar5;
    x012_e19(0x3e,0x80);
    x012_list_adjacent(0);
    iVar1 = 3;
    x012_unit_has_held_triggers(0x3e, 0x3);
    x012_cost_fill(10);
    x012_ai_move_and_act
              (0x3e)
    ;
    x012_cost_fill(0x28);
    iVar1 = 1;
    x012_monster(0,1);
    x012_cost_fill(0x1e);
    iVar1 = 0x3e;
    x012_unit_set_trigger_mask(0,0x3e);
    x012_cost_fill(0x1e);
    x012_unit_set_trigger_mask(1,0x3d);
    x012_unit_set_trigger_mask(0,0x3d);
    iVar1 = iVar5;
    x012_e19(1,0x80);
    x012_cost_fill(0x14);
    iVar1 = 4;
    x012_e36(0x3d,4);
    x012_cost_fill(0x14);
    iVar1 = iVar5;
    x012_e19(0x3d,0x80);
    x012_cost_fill(0x14);
    iVar4 = -0x8000;
    iVar1 = iVar4;
    x012_unit_slot_param(0x3d, -0x8000);
    x012_cost_fill(0x14);
    dVar2 = 0x5500000;
    iVar3 = 1;
    iVar1 = -1;
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x012_ai_return_home_ex(0x3d00000,-1,0x5500000,1);
    x012_cost_fill(0x14);
    x012_occ_clear();
    iVar1 = iVar4;
    x012_unit_slot_param(1);
    x012_cost_fill(0x14);
    x012_unit_slot_param(0);
    x012_cost_fill(0x28);
    iVar1 = 4;
    x012_e36(0x3d,4);
    x012_cost_fill(0x28);
    x012_e19(0x3d,0x80);
    x012_cost_fill(0x14);
    iVar1 = 1;
    x012_monster(0,1);
    x012_cost_fill(0x32);
    iVar1 = x012_unit_path_to(0);
    *(undefined2 *)(iVar1 + 8) = 0;
    iVar1 = 0x3d;
    x012_unit_set_trigger_mask(0,0x3d);
    x012_cost_fill(0x14);
    x012_e19(0,0x80);
    iVar1 = 0;
    x012_unit_set_trigger_mask(0x3d,0);
    x012_cost_fill(0x1e);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(0x14);
    x012_e19(0x3d,0x80);
    x012_unit_path_to_partial(0,0x20000,0x10000);
    x012_unit_path_to_partial(1,0x20000,0x10000);
    dVar2 = 0x10000;
    x012_unit_path_to_partial(0x3d,0x20000,0x10000);
    iVar4 = 2;
    x012_e36(0,2);
    iVar1 = x012_unit_path_to(0);
    *(word *)(iVar1 + 8) = 0xc000;
    iVar1 = x012_unit_path_to(1);
    *(word *)(iVar1 + 8) = 0x4000;
    x012_cost_fill(5);
    a2_00 = 0x5f00000;
    x012_AI(0,0x3d00000,0x5f00000);
    a1 = 0x3b00000;
    x012_AI(1,0x3b00000,0x5f00000);
    a2 = 0x5b00000;
    dVar2 = 0x3f00000;
    x012_AI(0x3d,0x3f00000,0x5b00000);
    x012_cost_fill(0x1e);
    iVar1 = x012_unit_path_to(0x3d);
    *(word *)(iVar1 + 8) = 0x8000;
    x012_cost_fill(0x28);
    x012_unit_set_trigger_mask(0,0x3d);
    iVar1 = 0x3d;
    x012_unit_set_trigger_mask(1,0x3d);
    x012_cost_fill(0x1e);
    iVar1 = 1;
    x012_monster(0,1);
    x012_cost_fill(0x28);
    iVar1 = 2;
    x012_unit_has_held_triggers(0x3d, 0x2);
    x012_cost_fill(0x1e);
    iVar1 = 0;
    x012_unit_set_trigger_mask(0x3d,0);
    x012_cost_fill(0x28);
    x012_e36(0x3d,3);
    x012_unit_set_trigger_mask(0,0x3d);
    iVar1 = 0x3d;
    x012_unit_set_trigger_mask(1,0x3d);
    x012_cost_fill(10);
    x012_e36(0,3);
    iVar1 = 3;
    x012_e36(1,3);
    x012_cost_fill(0x28);
    dVar2 = 0x3d00000;
    x012_AI(0x3d,0x3d00000,0x5f00000);
    x012_cost_fill(10);
    dVar2 = 0x7500000;
    x012_AI(0,0x3d00000,0x7500000);
    x012_AI(1,0x3b00000,0x7500000);
    x012_unit_slot_flags(0x3d);
    x012_AI(0x3d,0x3b00000,0x7500000);
    x012_cost_fill(0x14);
    x012_ai_return_home_ex(0x3d00000,-1,0x5100000,1);
    (*(volatile u32 *)0x06023AF4) = 0x3c;
    s1st_sound_cmd(0xf0);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_flag_set(0x113);
    x002_flag_set(0x10f);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    iVar5 = 0x101;
    iVar1 = 0xa0;
    x003_msg_window(0x99a,0xa0,100,0x101);
    x003_msg_window(0x99b,0xa0,100,0x101);
    iVar4 = 100;
    x003_msg_window(0x99c,0xa0,100,0x101);
    x012_cost_fill(10);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    f_06060B48(1,1);
    x002_flag_clear(0x113);
    x002_flag_clear(0x10f);
    x002_scene_load_files(1);
    x002_cutscene_end();
    x002_flag_set(0x40f);
  }
  return 0;
}

