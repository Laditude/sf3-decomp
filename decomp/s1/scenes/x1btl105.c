/* X1BTL105.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0605E258 ((s32 (*)())FN(0x0605E258))
#define f_0605F62C ((s32 (*)())FN(0x0605F62C))
#define f_06060DA8 ((s32 (*)())FN(0x06060DA8))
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
    x012_ai_return_home_ex(0x4b00000,-1,0x3300000,0);
    x012_unit_path_to_partial(0,0x40000,0x20000,a3);
    x012_e36(0,2);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    dVar2 = 0x2f00000;
    x012_AI(0,0x4b00000,0x2f00000,a3);
    x012_occ_clear();
    x012_unit_set_trigger_mask(0x3e,0x40);
    iVar1 = 0x40;
    x012_monster(0x3f,0x40,dVar2,a3);
    x012_unit_slot_flags(0);
    x012_cost_fill(10,iVar1,dVar2,a3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0, 0x1);
    x012_cost_fill(10,iVar1,dVar2,a3);
    iVar1 = 0;
    FUN_06070474(0, 0x0);
    x012_cost_fill(10,iVar1,dVar2,a3);
    iVar1 = 0x40;
    x012_unit_set_trigger_mask(0,0x40);
    x012_cost_fill(10,iVar1,dVar2,a3);
    (*(volatile u32 *)0x06023B04) = 0x985;
    a1_00 = 0x80;
    iVar1 = a1_00;
    x012_e19(0x3e,0x80,dVar2,a3);
    x012_cost_fill(0x1e,iVar1,dVar2,a3);
    x012_ai_strategy_item(1,0x4b00000,0x2f00000,a3);
    a2 = 0x2d00000;
    a1 = 0x4900000;
    dVar2 = a2;
    x012_AI(1,0x4900000,0x2d00000,a3);
    x012_cost_fill(2,a1,dVar2,a3);
    x012_ai_strategy_item(0x3d,0x4b00000,0x2f00000,a3);
    dVar2 = 0x4d00000;
    x012_AI(0x3d,0x4d00000,0x2d00000,a3);
    x012_cost_fill(10,dVar2,a2,a3);
    x012_unit_slot_param(0,-0x8000);
    x012_e36(1,1);
    x012_e36(0x3d,1);
    iVar1 = 0x3d;
    x012_monster(1,0x3d,a2,a3);
    x012_cost_fill(0x32,iVar1,a2,a3);
    x012_unit_set_trigger_mask(0,0x40);
    x012_unit_set_trigger_mask(1,0x40);
    x012_unit_set_trigger_mask(0x3d,0x40);
    iVar1 = 1;
    x012_ai_strategy_magic(0x40,1,a2,a3);
    x012_cost_fill(0x14,iVar1,a2,a3);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x012_occ_clear();
    x012_cost_fill(0x1e,iVar1,a2,a3);
    iVar1 = 3;
    x012_e36(0x3e,3);
    x012_cost_fill(0x1e,iVar1,a2,a3);
    x012_e19(0x3e,0x80,a2,a3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3f, 0x1);
    x012_cost_fill(10,iVar1,a2,a3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3f, 0x1);
    x012_cost_fill(0x14,iVar1,a2,a3);
    x012_e19(0x3f,0x80,a2,a3);
    iVar1 = a1_00;
    x012_e19(0,0x80,a2,a3);
    x012_list_adjacent(1,iVar1,a2,a3);
    x012_cost_fill(0x1e,iVar1,a2,a3);
    iVar1 = 3;
    x012_e36(0x40,3);
    x012_cost_fill(0x14,iVar1,a2,a3);
    x012_e19(0x40,0x80,a2,a3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3e, 0x1);
    x012_cost_fill(10,iVar1,a2,a3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3e, 0x1);
    x012_cost_fill(0x14,iVar1,a2,a3);
    iVar1 = a1_00;
    x012_e19(0x3e,0x80,a2,a3);
    x012_list_adjacent(0,iVar1,a2,a3);
    x012_list_adjacent(0x3d,iVar1,a2,a3);
    x012_cost_fill(10,iVar1,a2,a3);
    iVar1 = 3;
    x012_e36(0x40,3);
    x012_cost_fill(0x14,iVar1,a2,a3);
    iVar1 = 1;
    x012_ai_strategy_magic(0x3d,1,a2,a3);
    x012_cost_fill(1,iVar1,a2,a3);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    x012_cost_fill(0x14,iVar1,a2,a3);
    x012_occ_clear();
    x012_cost_fill(0x14,iVar1,a2,a3);
    iVar1 = 0;
    x012_unit_set_trigger_mask(1,0);
    x012_cost_fill(0x14,iVar1,a2,a3);
    x012_e19(1,0x80,a2,a3);
    iVar1 = 3;
    x012_e36(0,3);
    x012_cost_fill(0x28,iVar1,a2,a3);
    x012_unit_set_trigger_mask(0,0x3d);
    iVar1 = a1_00;
    x012_e19(0,0x80,a2,a3);
    x012_cost_fill(0x14,iVar1,a2,a3);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(0x14,iVar1,a2,a3);
    iVar1 = a1_00;
    x012_e19(0x3d,0x80,a2,a3);
    x012_cost_fill(0x14,iVar1,a2,a3);
    iVar1 = 1;
    x012_unit_has_held_triggers(1, 0x1);
    x012_cost_fill(10,iVar1,a2,a3);
    iVar1 = 0x3d;
    x012_unit_set_trigger_mask(1,0x3d);
    x012_cost_fill(10,iVar1,a2,a3);
    x012_e19(1,0x80,a2,a3);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(0x14,iVar1,a2,a3);
    x012_e19(0x3d,0x80,a2,a3);
    x012_cost_fill(0x14,a1_00,a2,a3);
    iVar1 = 3;
    x012_e36(0,3);
    x012_cost_fill(0x14,iVar1,a2,a3);
    x012_unit_set_trigger_mask(0,0x40);
    x012_unit_set_trigger_mask(1,0x40);
    iVar1 = 0x40;
    x012_unit_set_trigger_mask(0x3d,0x40);
    x012_cost_fill(0x14,iVar1,a2,a3);
    x012_e36(0,3);
    x002_flag_set(0x40e);
    bank_s1_file_load(0x153,0);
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
    pcVar2 = (code *)FN(0x0605F5C4);
  }
  else {
    pcVar2 = (code *)FN(0x0605F5F8);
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
#define f_0605E59C ((s32 (*)())FN(0x0605E59C))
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
    x012_ai_return_home_ex(0x3100000,-1,0x4300000,1);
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
#define f_06060B48 ((s32 (*)())FN(0x06060B48))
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
    bank_s1_file_load(0x15c,0);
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
    x012_unit_slot_param(1, -0x8000);
    x012_cost_fill(0x14);
    x012_unit_slot_param(0, -0x8000);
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
    /* (16 Dec 2026, sycl) the Synchronology's chapters (the owner's 15 Dec order; SYC2 "B)": "Left out entirely: heal and
     * save only at the new chapter ends (their flags still set)"): S1's chapter 1 end, inside the Synchronology's chapter 2,
     * shows nothing (no summary, card or jingle, so no flag 0x119: no heal, no save offer); its flags are set as before. Its
     * summary shows at chapter 2's end (sync_chapters.h) */
    if (!bank_sync_on()) {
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
    }
    x002_flag_clear(0x113);
    x002_flag_clear(0x10f);
    x002_scene_load_files(1);
    x002_cutscene_end();
    x002_flag_set(0x40f);
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_object_id_alloc ((s32 (*)())0x06054530)
#define x007_statics_place ((s32 (*)())0x06054518)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605E2A0 ((s32 (*)())FN(0x0605E2A0))
#define f_0605E2FC ((s32 (*)())FN(0x0605E2FC))
#define f_0605E37C ((s32 (*)())FN(0x0605E37C))
#define f_0605E4B0 ((s32 (*)())FN(0x0605E4B0))
#define f_0605E6E4 ((s32 (*)())FN(0x0605E6E4))
void f_0605E75C(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
undefined4 f_0605EE0C(int param_1);

ORIG(0x0605E75C) void f_0605E75C(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  /* funcdiff: --stub 06070150=0x060E0000,060701D4=0,060701A4=0,0607015C=0,06070198=0,0607018C=0,0607024C=0,06070288=0,060700C0=0,060700E4=0,06070000=0,0602A330=0,0602A33C=0,060120D8=0,060111C0=0,06036914=0,06054518=0,0605F578=0 --nargs 06070150=1,060701D4=2,060701A4=3,0607015C=3,06070198=1,0607018C=3,0607024C=2,06070288=0,060700C0=1,060700E4=2,06070000=1,06036914=2,06054518=2,0605F578=1 */
  /* cutscene: the X022 calls and waits are stubbed and compared by their arguments; the unit-id and message-id arguments stay */
  u32 pipe_frame[3];   /* the two results of f_0605E6E4, then the spilled unit id */
  int id;
  int i;
  u8 *o;
  u16 *cam;

  id = x007_object_id_alloc();
  x002_cutscene_begin();
  if (f_0605E6E4(BANK_ITEM_S1(ITEM_S1_RUIN_MAP_1), &pipe_frame[0], &pipe_frame[1]) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a6;
    s1st_load_wait();
    x022_say(-1,0x80);
  }
  else {
    x022_portrait_preload(0x3c);
    cam = (u16 *)(*(volatile u32 *)0x0603CA80);
    cam[1] = 0xe000;
    x003_msg_arg_set(param_1,1);
    (*(volatile u32 *)0x06023B04) = 0x9a2;
    s1st_load_wait();
    x022_say(-1,0x80);
    x007_statics_place(0x6061098,id);
    x022_wait(5);
    x022_camera_follow(id,1);
    x022_actor_walk_to(id,0x2d00000,0x4700000);
    x022_actor_hop(id,3);
    x022_actor_wait_move(id);
    x022_wait(5);
    x022_say(id,0x80);
    x022_actor_set_speed(id,0x30000,0x10000);
    x022_actor_walk_to(id,0x2d00000,0x4500000);
    x022_actor_hop(id,3);
    x022_actor_wait_move(id);
    x022_wait(5);
    x022_actor_walk_to(id,0x2f00000,0x43a0000);
    x022_actor_hop(id,3);
    x022_actor_wait_move(id);
    x022_wait(5);
    x022_camera_follow(param_1,1);
    x022_actor_walk_to(id,0x31a0000,0x4300000);
    x022_actor_hop(id,3);
    x022_camera_wait();
    x002_flag_set(0x40d);
    x022_actor_wait_move(id);
    x022_wait(10);
    for (i = 0; i < 8; i++) {
      o = (u8 *)x022_actor_get(id);
      *(int *)(o + 0x1c) += -0x1000;
      o = (u8 *)x022_actor_get(id);
      *(int *)(o + 0x20) += -0x1000;
      o = (u8 *)x022_actor_get(id);
      *(int *)(o + 0x24) += -0x1000;
      o = (u8 *)x022_actor_get(id);
      *(u16 *)(o + 6) += 0xe000;
      s1st_wait_frames(1);
    }
    x022_actor_set_pos(id,0x10000000,0x10000000);
    x022_wait(0x28);
    (*(volatile u32 *)0x06023B04) = 0x990;
    x022_say(0x3c,0x80);
    x002_flag_set(0x22d);
    x022_wait(5);
    ((s32 (*)())f_0605F578)(0);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605EE0C) undefined4 f_0605EE0C(int param_1)
{
  /* funcdiff: --stub 0605E4B0=0 --nargs 0605E4B0=0 */
  /* the callee at e4b0 (a shared function with its own tests) loops in the test state in both versions; stubbed, this function's own work is compared */
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  
  iVar1 = f_0605E258(param_1);
  if ((iVar1 != 0) && (iVar2 = x002_flag_test(0x22d), iVar2 != 0)) {
    uVar3 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar3 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar1 = x012_unit_move_to_group(param_1,(int)uVar3,iVar1);
    x007_unit_vanish(param_1,0);
    if (iVar1 == 0) {
      iVar1 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
  }
  f_0605E2A0(param_1);
  f_0605E4B0();
  iVar1 = f_0605E2FC();
  if (iVar1 == 0) {
    f_0605E37C();
    x002_flag_set(0x300);
  }
  return 0;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06060AC4) void sc_card_stile_draw(void)
{
    s1st_05544(0x06063C44, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060AEC) void sc_card_end_draw(void)
{
    s1st_05544(0x06063C64, MEM32(0x06023A18) + 0xA0000);
}
