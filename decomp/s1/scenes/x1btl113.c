/* X1BTL113.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605F3DC ((s32 (*)())FN(0x0605F3DC))
#define f_0605FA80 ((s32 (*)())FN(0x0605FA80))
undefined4 f_0605E4B4(void);
undefined4 f_0605E5B0(void);
undefined4 f_0605F0E8(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
void f_0605F7EC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605FD48(void);
int f_0605FDD8(void);
undefined1 f_0605FE40(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
undefined4 f_0605FF0C(short param_1);

ORIG(0x0605E4B4) undefined4 f_0605E4B4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x485);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x6061768,0x2d0000);
    x022_cutscene_start(0x06061510);
    (*(volatile u32 *)0x06023B04) = 0x985;
    ((s32 (*)())f_0605F3DC)();
    x002_flag_set(0x485);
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

ORIG(0x0605E5B0) undefined4 f_0605E5B0(void)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  int iVar4;
  dword a1;
  int unaff_r14;
  dword a2;
  int in_pr;
  
  iVar1 = x002_flag_test(0x114);
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0x284);
    if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x289), iVar1 == 1)) {
      x002_cutscene_begin();
      iVar1 = 1;
      x012_ai_return_home_ex(0x5500000,-1,0x2b00000,1);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
      x012_occ_clear();
      x012_e36(0x9b,2);
      x012_AI(0x9b,0x5300000,0x2900000,iVar1);
      x012_e36(0x9d,2);
      x012_AI(0x9d,0x5500000,0x2b00000,iVar1);
      x012_e36(0x9c,2);
      x012_AI(0x9c,0x5700000,0x2900000,iVar1);
      x012_e36(0x9b,2);
      x012_AI(0x9b,0x5300000,0x2900000,iVar1);
      x012_unit_slot_flags(0x9b);
      x012_e36(0x9b,1);
      x012_e36(0x9d,2);
      x012_AI(0x9d,0x5500000,0x2b00000,iVar1);
      x012_unit_slot_flags(0x9d);
      x012_e36(0x9d,1);
      x012_e36(0x9c,2);
      x012_AI(0x9c,0x5700000,0x2900000,iVar1);
      x012_unit_slot_flags(0x9c);
      x012_e36(0x9c,1);
      FUN_06070480(0x9b);
      FUN_06070480(0x9d);
      FUN_06070480(0x9c);
      iVar1 = 0x284;
    }
    else {
      iVar1 = x002_flag_test(0x285);
      if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x289), iVar1 == 1)) {
        x002_cutscene_begin();
        iVar1 = 1;
        x012_ai_return_home_ex(0x5b00000,-1,0x3300000,1);
        *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
        x012_occ_clear();
        x012_e36(0x9b,2);
        x012_AI(0x9b,0x5900000,0x3100000,iVar1);
        x012_e36(0x9d,2);
        x012_AI(0x9d,0x5b00000,0x3300000,iVar1);
        x012_e36(0x9c,2);
        x012_AI(0x9c,0x5d00000,0x3100000,iVar1);
        x012_e36(0x9b,2);
        x012_AI(0x9b,0x5900000,0x3100000,iVar1);
        x012_unit_slot_flags(0x9b);
        x012_e36(0x9b,1);
        x012_e36(0x9d,2);
        x012_AI(0x9d,0x5b00000,0x3300000,iVar1);
        x012_unit_slot_flags(0x9d);
        x012_e36(0x9d,1);
        x012_e36(0x9c,2);
        x012_AI(0x9c,0x5d00000,0x3100000,iVar1);
        x012_unit_slot_flags(0x9c);
        x012_e36(0x9c,1);
        FUN_06070480(0x9b);
        FUN_06070480(0x9d);
        FUN_06070480(0x9c);
        iVar1 = 0x285;
      }
      else {
        iVar1 = x002_flag_test(0x286);
        if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x289), iVar1 == 1)) {
          x002_cutscene_begin();
          iVar1 = 1;
          x012_ai_return_home_ex(0x5b00000,-1,0x3f00000,1);
          *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
          x012_occ_clear();
          x012_e36(0x9b,2);
          x012_AI(0x9b,0x5900000,0x3d00000,iVar1);
          x012_e36(0x9d,2);
          x012_AI(0x9d,0x5b00000,0x3f00000,iVar1);
          x012_e36(0x9c,2);
          x012_AI(0x9c,0x5d00000,0x3d00000,iVar1);
          x012_e36(0x9b,2);
          x012_AI(0x9b,0x5900000,0x3d00000,iVar1);
          x012_unit_slot_flags(0x9b);
          x012_e36(0x9b,1);
          x012_e36(0x9d,2);
          x012_AI(0x9d,0x5b00000,0x3f00000,iVar1);
          x012_unit_slot_flags(0x9d);
          x012_e36(0x9d,1);
          x012_e36(0x9c,2);
          x012_AI(0x9c,0x5d00000,0x3d00000,iVar1);
          x012_unit_slot_flags(0x9c);
          x012_e36(0x9c,1);
          FUN_06070480(0x9b);
          FUN_06070480(0x9d);
          FUN_06070480(0x9c);
          iVar1 = 0x286;
        }
        else {
          iVar1 = x002_flag_test(0x287);
          if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x289), iVar1 == 1)) {
            x002_cutscene_begin();
            iVar1 = 1;
            x012_ai_return_home_ex(0x5b00000,-1,0x4b00000,1);
            *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
            x012_occ_clear();
            x012_e36(0x9b,2);
            x012_AI(0x9b,0x5900000,0x4900000,iVar1);
            x012_e36(0x9d,2);
            x012_AI(0x9d,0x5b00000,0x4b00000,iVar1);
            x012_e36(0x9c,2);
            x012_AI(0x9c,0x5d00000,0x4900000,iVar1);
            x012_e36(0x9b,2);
            x012_AI(0x9b,0x5900000,0x4900000,iVar1);
            x012_unit_slot_flags(0x9b);
            x012_e36(0x9b,1);
            x012_e36(0x9d,2);
            x012_AI(0x9d,0x5b00000,0x4b00000,iVar1);
            x012_unit_slot_flags(0x9d);
            x012_e36(0x9d,1);
            x012_e36(0x9c,2);
            x012_AI(0x9c,0x5d00000,0x4900000,iVar1);
            x012_unit_slot_flags(0x9c);
            x012_e36(0x9c,1);
            FUN_06070480(0x9b);
            FUN_06070480(0x9d);
            FUN_06070480(0x9c);
            iVar1 = 0x287;
          }
          else {
            iVar1 = x002_flag_test(0x288);
            if ((iVar1 != 0) || (iVar1 = x002_flag_test(0x289), iVar1 != 1)) goto LAB_0605ed38;
            x002_cutscene_begin();
            a2 = 0x5300000;
            a1 = 0x5900000;
            iVar4 = 1;
            x012_ai_return_home_ex(0x5900000,-1,0x5300000,1);
            *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
            x012_occ_clear();
            x012_e36(0x9b,2);
            dVar2 = 0x5500000;
            dVar3 = a1;
            x012_AI(0x9b,0x5900000,0x5500000,iVar4);
            x012_cost_fill(0x14,dVar3,dVar2,iVar4);
            x012_e36(0x9d,2);
            dVar3 = a1;
            dVar2 = a2;
            x012_AI(0x9d,0x5900000,0x5300000,iVar4);
            x012_cost_fill(0x14,dVar3,dVar2,iVar4);
            iVar1 = 0x9c;
            x012_e36(0x9c,2);
            dVar3 = 0x5100000;
            x012_AI(0x9c,0x5900000,0x5100000,iVar4);
            *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
            x012_cost_fill(0x14,a1,dVar3,iVar4);
            x012_e36(0x9b,2);
            x012_AI(0x9b,0x5900000,0x5500000,iVar4);
            x012_unit_slot_flags(0x9b);
            x012_e36(0x9b,1);
            x012_e36(0x9d,2);
            x012_AI(0x9d,0x5900000,0x5300000,iVar4);
            x012_unit_slot_flags(0x9d);
            x012_e36(0x9d,1);
            x012_e36(0x9c,2);
            dVar3 = 0x5100000;
            x012_AI(0x9c,0x5900000,0x5100000,iVar4);
            x012_unit_slot_flags(0x9c);
            x012_e36(0x9c,1);
            x012_ai_follow_order(0x40000,0x20000,dVar3,iVar4);
            x012_ai_return_home_ex(0x5f00000,-1,0x5300000,1);
            iVar4 = 0;
            x012_occ_get(0,0x1680000, 0xA0, 0x0);
            x012_e36(0x9b,2);
            x012_AI(0x9b,0x6500000,0x5500000,iVar4);
            x012_e36(0x9d,2);
            x012_AI(0x9d,0x6500000,0x5300000,iVar4);
            x012_e36(0x9c,2);
            x012_AI(0x9c,0x6500000,0x5100000,iVar4);
            x012_e36(0x9b,2);
            x012_AI(0x9b,0x6500000,0x5500000,iVar4);
            x012_unit_slot_flags(0x9b);
            x012_e36(0x9b,1);
            x012_e36(0x9d,2);
            x012_AI(0x9d,0x6500000,0x5300000,iVar4);
            x012_unit_slot_flags(0x9d);
            x012_e36(0x9d,1);
            x012_e36(0x9c,2);
            x012_AI(0x9c,0x6500000,0x5100000,iVar4);
            x012_unit_slot_flags(0x9c);
            x012_e36(0x9c,1);
            x012_unit_is_boss(iVar1);
            iVar4 = 1;
            iVar1 = -1;
            x012_ai_return_home_ex(0x6500000,-1,0x5300000,1);
            *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
            x012_cost_fill(0x20,iVar1,a2,iVar4);
            iVar1 = -0x4000;
            x012_unit_slot_param(0x9d,-0x4000);
            x012_unit_slot_param(0x9b,-0x4000);
            x012_unit_slot_param(0x9c,-0x4000);
            x012_cost_fill(0x14,iVar1,a2,iVar4);
            dVar3 = 0x6063160;
            x012_path_dirs(0x9d,0x6063160,a2,iVar4);
            x012_path_dirs(0x9b,0x6063160,a2,iVar4);
            x012_path_dirs(0x9c,0x6063160,a2,iVar4);
            s1st_sound_cmd(0x22d);
            s1st_sound_cmd(0x22d);
            s1st_sound_cmd(0x22d);
            x012_cost_fill(10,dVar3,a2,iVar4);
            iVar1 = x002_get_unit_record(0x9b);
            *(undefined2 *)(iVar1 + 0x82) = 0;
            x007_unit_obj_replace(0x9b,dVar3);
            iVar1 = x002_get_unit_record(0x9b);
            *(undefined1 *)(iVar1 + 0x99) = 0;
            iVar1 = x002_get_unit_record(0x9b);
            *(undefined1 *)(iVar1 + 0x98) = 0;
            iVar1 = x002_get_unit_record(0x9d);
            *(undefined2 *)(iVar1 + 0x82) = 0;
            x007_unit_obj_replace(0x9d,dVar3);
            iVar1 = x002_get_unit_record(0x9d);
            *(undefined1 *)(iVar1 + 0x99) = 0;
            iVar1 = x002_get_unit_record(0x9d);
            *(undefined1 *)(iVar1 + 0x98) = 0;
            iVar1 = x002_get_unit_record(0x9c);
            *(undefined2 *)(iVar1 + 0x82) = 0;
            x007_unit_obj_replace(0x9c,dVar3);
            iVar1 = x002_get_unit_record(0x9c);
            *(undefined1 *)(iVar1 + 0x99) = 0;
            iVar1 = x002_get_unit_record(0x9c);
            *(undefined1 *)(iVar1 + 0x98) = 0;
            iVar1 = 0x288;
          }
        }
      }
    }
    x002_flag_set(iVar1);
    x002_cutscene_end();
  }
LAB_0605ed38:
  iVar1 = x002_flag_test(0x281);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x286), iVar1 != 0)) {
    ((s32 (*)())f_0605FA80)();
    x002_flag_set(0x281);
  }
  return 0;
}

ORIG(0x0605F0E8) undefined4 f_0605F0E8(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  int iVar1;
  undefined4 uVar2;
  dword a2;
  dword a1;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    if (param_1 == 1) {
      x002_cutscene_begin();
      x012_unit_path_to_partial(0x95,0x20000,0x10000,param_4);
      x012_unit_path_to_partial(0x96,0x20000,0x10000,param_4);
      x012_unit_path_to_partial(0x97,0x20000,0x10000,param_4);
      x012_unit_path_to_partial(0x98,0x20000,0x10000,param_4);
      x012_unit_path_to_partial(0x9d,0x20000,0x10000,param_4);
      x012_unit_path_to_partial(0x99,0x20000,0x10000,param_4);
      x012_unit_path_to_partial(0x9b,0x20000,0x10000,param_4);
      x012_unit_path_to_partial(0x9a,0x20000,0x10000,param_4);
      x012_unit_path_to_partial(0x9c,0x20000,0x10000,param_4);
      x012_ai_strategy_item(0x95,0x4d00000,0x1f00000,param_4);
      x012_ai_strategy_item(0x96,0x4f00000,0x1f00000,param_4);
      a1 = 0x5100000;
      x012_ai_strategy_item(0x97,0x5100000,0x1f00000,param_4);
      x012_ai_strategy_item(0x98,0x4d00000,0x1d00000,param_4);
      x012_ai_strategy_item(0x9d,0x4f00000,0x1d00000,param_4);
      x012_ai_strategy_item(0x99,0x5100000,0x1d00000,param_4);
      x012_ai_strategy_item(0x9b,0x4d00000,0x1b00000,param_4);
      x012_ai_strategy_item(0x9a,0x4f00000,0x1b00000,param_4);
      x012_ai_strategy_item(0x9c,0x5100000,0x1b00000,param_4);
      s1st_sound_cmd(0x109);
      s1st_jingle_wait();
      iVar1 = 1;
      x012_ai_return_home_ex(0x4f00000,-1,0x2b00000,1);
      *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
      x012_occ_clear();
      x012_e36(0x95,2);
      x012_AI(0x95,0x4d00000,0x2d00000,iVar1);
      x012_e36(0x96,2);
      x012_AI(0x96,0x4f00000,0x2d00000,iVar1);
      x012_e36(0x97,2);
      x012_AI(0x97,0x5100000,0x2d00000,iVar1);
      x012_e36(0x98,2);
      x012_AI(0x98,0x4d00000,0x2b00000,iVar1);
      x012_e36(0x9d,2);
      x012_AI(0x9d,0x4f00000,0x2b00000,iVar1);
      x012_e36(0x99,2);
      x012_AI(0x99,0x5100000,0x2b00000,iVar1);
      x012_e36(0x9b,2);
      a2 = 0x2900000;
      x012_AI(0x9b,0x4d00000,0x2900000,iVar1);
      x012_e36(0x9a,2);
      x012_AI(0x9a,0x4f00000,0x2900000,iVar1);
      x012_e36(0x9c,2);
      x012_AI(0x9c,0x5100000,0x2900000,iVar1);
      x012_cost_fill(0x30,a1,a2,iVar1);
      x012_e36(0x9c,2);
      x012_AI(0x9c,0x5100000,0x2900000,iVar1);
      x012_unit_slot_flags(0x9c);
      x012_e36(0x9c,1);
      x012_e36(0x95,1);
      x012_e36(0x96,1);
      x012_e36(0x97,1);
      x012_e36(0x98,1);
      x012_e36(0x9d,1);
      x012_e36(0x99,1);
      x012_e36(0x9b,1);
      x012_e36(0x9a,1);
      x012_e36(0x9c,1);
      ((s32 (*)())f_0605F7EC)();
      x012_unit_path_to_partial(0x9b,0x20000,0x10000,iVar1);
      x012_unit_path_to_partial(0x9d,0x20000,0x10000,iVar1);
      x012_unit_path_to_partial(0x9c,0x20000,0x10000,iVar1);
      x002_cutscene_end();
      x002_flag_set(0x280);
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

ORIG(0x0605F7EC) void f_0605F7EC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  byte bVar1;
  int iVar2;
  int a1;
  int a2;
  int a3;
  int a1_00;
  dword a2_00;
  int in_pr;
  int in_stack_ffffffdc;
  int a0;
  
  (*(volatile u32 *)0x06023B04) = 0x990;
  a1_00 = 0x80;
  iVar2 = a1_00;
  x012_e19(0x80,0x80,param_3,param_4);
  x012_cost_fill(10,iVar2,param_3,param_4,in_stack_ffffffdc,in_pr);
  iVar2 = x002_get_unit_record(0x9d);
  bVar1 = *(byte *)(iVar2 + 0x7c);
  iVar2 = x002_get_unit_record(0x9d);
  a3 = 1;
  a1 = -1;
  a2 = ((uint)*(byte *)(iVar2 + 0x7e) * 0x20 + 0x10) * 0x10000;
  a0 = 0x20;
  x012_ai_return_home_ex(((uint)bVar1 * 0x20 + 0x10) * 0x10000,-1,a2,1,0x20,in_pr);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  x012_occ_clear();
  x012_cost_fill(a0,a1,a2,a3,a0,in_pr);
  iVar2 = a1_00;
  x012_e19(0x3c,0x80,a2,a3);
  x012_cost_fill(10,iVar2,a2,a3,a0,in_pr);
  iVar2 = a1_00;
  x012_e19(0x80,0x80,a2,a3);
  x012_cost_fill(10,iVar2,a2,a3,a0,in_pr);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x9d, 0x1);
  x012_cost_fill(10,iVar2,a2,a3,a0,in_pr);
  iVar2 = a1_00;
  x012_e19(0x9d,0x80,a2,a3);
  x012_cost_fill(10,iVar2,a2,a3,a0,in_pr);
  iVar2 = a1_00;
  x012_e19(0x80,0x80,a2,a3);
  x012_cost_fill(10,iVar2,a2,a3,a0,in_pr);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x9d, 0x1);
  x012_cost_fill(10,iVar2,a2,a3,a0,in_pr);
  iVar2 = a1_00;
  x012_e19(0x9d,0x80,a2,a3);
  x012_cost_fill(10,iVar2,a2,a3,a0,in_pr);
  x012_e36(0x9b,2);
  a2_00 = 0x2900000;
  x012_AI(0x9b,0x5300000,0x2900000,a3,a0);
  x012_e36(0x9d,2);
  x012_AI(0x9d,0x5500000,0x2b00000,a3,a0);
  x012_e36(0x9c,2);
  x012_AI(0x9c,0x5700000,0x2900000,a3,a0);
  x012_e36(0x9b,2);
  x012_AI(0x9b,0x5300000,0x2900000,a3,a0);
  x012_unit_slot_flags(0x9b);
  x012_e36(0x9b,1);
  x012_e36(0x9d,2);
  x012_AI(0x9d,0x5500000,0x2b00000,a3,a0);
  x012_unit_slot_flags(0x9d);
  x012_e36(0x9d,1);
  x012_e36(0x9c,2);
  x012_AI(0x9c,0x5700000,0x2900000,a3,a0);
  x012_unit_slot_flags(0x9c);
  x012_e36(0x9c,1);
  FUN_06070480(0x9b);
  FUN_06070480(0x9d);
  FUN_06070480(0x9c);
  x002_flag_set(0x284);
  iVar2 = a1_00;
  x012_e19(10,0x80,a2_00,a3);
  x012_cost_fill(10,iVar2,a2_00,a3,a0,in_pr);
  iVar2 = a1_00;
  x012_e19(1,0x80,a2_00,a3);
  x012_cost_fill(10,iVar2,a2_00,a3,a0,in_pr);
  iVar2 = a1_00;
  x012_e19(10,0x80,a2_00,a3);
  x012_cost_fill(10,iVar2,a2_00,a3,a0,in_pr);
  iVar2 = a1_00;
  x012_e19(0,0x80,a2_00,a3);
  x012_cost_fill(10,iVar2,a2_00,a3,a0,in_pr);
  iVar2 = a1_00;
  x012_e19(10,0x80,a2_00,a3);
  x012_cost_fill(10,iVar2,a2_00,a3,a0,in_pr);
  x012_unit_slot_param(0x80, 0x7000);
  iVar2 = 1;
  x012_ai_strategy_magic(0x80,1,a2_00,a3,a0,in_pr);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x012_occ_clear();
  x012_cost_fill(a0,iVar2,a2_00,a3,a0,in_pr);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_cost_fill(10,iVar2,a2_00,a3,a0,in_pr);
  x012_e19(0x80,0x80,a2_00,a3);
  x012_cost_fill(10,a1_00,a2_00,a3,a0,in_pr);
  x002_flag_set(0x289);
  return;
}

ORIG(0x0605FD48) int f_0605FD48(void)
{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int a0;
  
  a0 = 0;
  iVar3 = x002_get_unit_record(0x9d);
  bVar1 = *(byte *)(iVar3 + 0x7c);
  iVar3 = x002_get_unit_record(0x9d);
  bVar2 = *(byte *)(iVar3 + 0x7e);
  s1st_debug_print(0x605fd3c,0,0xf);
  s1st_debug_print_dec((uint)bVar1,0,0x10);
  s1st_debug_print_dec((int)bVar2,0,0x11);
  if ((0x20 < bVar2) && ((ushort)(bVar1 - 0x29) < 6)) {
    a0 = 1;
  }
  s1st_debug_print_dec(a0,0,0x12);
  return a0;
}

ORIG(0x0605FDD8) int f_0605FDD8(void)
{
  int iVar1;
  int a0;
  int a0_00;
  
  a0_00 = 0;
  a0 = 0x94;
  do {
    iVar1 = x002_get_unit_record(a0);
    if (0 < *(short *)(iVar1 + 0x82)) {
      a0_00 = a0;
    }
    a0 = a0 + -1;
  } while (0x81 < a0);
  s1st_debug_print(0x605fdcc,0,7);
  s1st_debug_print_dec(a0_00,0,8);
  s1st_debug_print_dec(a0,0,9);
  if (a0_00 == 0) {
    a0_00 = -1;
  }
  return a0_00;
}

ORIG(0x0605FE40) undefined1 f_0605FE40(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  bool bVar1;
  int iVar2;
  undefined1 uVar3;
  int iVar4;
  
  switch((int)param_1) {
  case 0x8f:
  case 0x90:
  case 0x91:
  case 0x92:
  case 0x93:
  case 0x94:
    iVar4 = x002_flag_test(0x24f);
    uVar3 = 0;
    if (iVar4 == 0) {
      *param_4 = 99;
      param_4[3] = 0;
      param_4[4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      uVar3 = 1;
    }
    break;
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
  case 0x99:
  case 0x9a:
  case 0x9b:
  case 0x9c:
  case 0x9d:
    bVar1 = false;
    iVar4 = 0x8f;
    do {
      iVar2 = x002_get_unit_record(iVar4);
      if (0 < *(short *)(iVar2 + 0x82)) {
        bVar1 = true;
      }
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < 0x95);
    if (bVar1) {
      return 0;
    }
    x012_unit_set_ai_mode((int)param_1,3);
  default:
    uVar3 = 0;
  }
  return uVar3;
}

ORIG(0x0605FF0C) undefined4 f_0605FF0C(short param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int a0;
  
  a0 = (int)param_1;
  ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
  iVar1 = x012_AI(7,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
  if (((short)iVar1 == 1) && (iVar1 = 0, 0 < ((short *)((u8 *)pipe_frame + 0x90))[0])) {
    do {
      iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar1]);
      if (*(char *)(iVar2 + 0x51) == '\x05') {
        x002_flag_set(0x24e);
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
  }
  ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
  iVar1 = x012_AI(1,0,0,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)));
  if (((short)iVar1 == 1) && (iVar1 = 0, 0 < ((short *)((u8 *)pipe_frame + 0x90))[0])) {
    do {
      if ((((short *)((u8 *)pipe_frame + 0x0))[iVar1] < (short)0x9e) && ((short)0x94 < ((short *)((u8 *)pipe_frame + 0x0))[iVar1])) {
        x002_flag_set(0x24f);
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
  }
  iVar1 = x002_flag_test(0x204);
  if (iVar1 != 0) {
    x002_flag_set(0x24f);
  }
  uVar3 = 0;
  if ((a0 < 0x9e) && (0x94 < a0)) {
    iVar1 = x002_get_unit_record(a0);
    uVar3 = 0;
    if (0x7f < *(byte *)(iVar1 + 0x98)) {
      iVar1 = x002_flag_test(0x200);
      uVar3 = 1;
      if (iVar1 == 0) {
        iVar1 = x002_flag_test(0x24e);
        uVar3 = 1;
        if (iVar1 == 0) {
          uVar3 = 0;
        }
      }
    }
  }
  return uVar3;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605F3DC
#undef f_0605FA80
undefined4 f_0605EDC0(int param_1);
undefined4 f_0605EF7C(void);
undefined4 f_0605F068(void);
void f_0605F3DC(void);
void f_0605FA80(void);
void f_0605FB8C(void);

ORIG(0x0605EDC0) undefined4 f_0605EDC0(int param_1)
{
  /* funcdiff: --stub 06070000=0,060700E4=0,06070144=1,0607015C=0,06070168=0,0607018C=0,06070198=0,060701B0=0,060701D4=0,060701E0=0,0607024C=0,06070288=0 --nargs 06070000=1,060700E4=2,06070144=1,0607015C=3,06070168=2,0607018C=3,06070198=1,060701B0=2,060701D4=2,060701E0=2,0607024C=2,06070288=0 */
  /* the cutscene waits (cost fill) and the X012 exports are answered with 0 and given their real argument counts, so the grid runs the whole sequence and compares every call and its arguments; the exports share the slots with X022 */
  u8 *o;
  int iVar2;
  undefined4 uVar5;

  s1st_debug_print(0x605edb0,0,10);
  s1st_debug_print_dec
            ((int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c),0,0xb);
  iVar2 = x012_find_boss(*(u8 *)((*(volatile u32 *)0x0602A054) + 0x102));
  iVar2 = x002_get_unit_record(iVar2);
  uVar5 = 0;
  if (*(short *)(iVar2 + 0x82) < 1) {
    x002_cutscene_begin();
    iVar2 = f_0605FDD8();
    if (iVar2 != -1) {
      x012_ai_strategy_magic(iVar2,1);
      x012_occ_clear();
      x012_unit_has_held_triggers(iVar2, 0x2);
      x012_cost_fill(10);
      x012_ai_approach_attack(iVar2,2);
      x012_cost_fill(0xf);
      (*(volatile u32 *)0x06023B04) = 0x9a0;
      x012_e19(iVar2,0x80);
      x012_cost_fill(10);
    }
    uVar5 = 1;
    x002_cutscene_end();
  }
  if ((u32)(param_1 - 0x95) < 10) {
    u8 bVar1;
    o = (u8 *)x002_get_unit_record(param_1);
    bVar1 = o[0x7c];
    o = (u8 *)x002_get_unit_record(param_1);
    if ((0x2c < bVar1) && (o[0x7e] == ')')) {
      x002_cutscene_begin();
      x012_path_dirs(param_1,0x6061394);
      x012_unit_path_to_partial(param_1,0x20000,0x10000);
      x012_e36(param_1,2);
      x012_AI(param_1,0x6500000,0x5300000);
      x012_unit_slot_flags(param_1);
      x012_e36(param_1,1);
      o = (u8 *)x002_get_unit_record(param_1);
      *(short *)(o + 0x82) = 0;
      x007_unit_obj_replace(param_1);
      o = (u8 *)x002_get_unit_record(param_1);
      o[0x99] = 0;
      o = (u8 *)x002_get_unit_record(param_1);
      o[0x98] = 0;
      x002_cutscene_end();
    }
  }
  return uVar5;
}

ORIG(0x0605EF7C) undefined4 f_0605EF7C(void)
{
  /* funcdiff: --stub 06070000=0,060700D8=0,060700E4=0,0607015C=0,0607018C=0,060701B0=0,060701E0=0,06070210=0,0607021C=0,0607045C=1,06014090=0,0601423C=0,06014260=0,02431250=0,06070030=0,06070060=0,060701F8=0,06070294=0x06020000,06070468=0 --nargs 06070000=1,060700D8=2,060700E4=2,0607015C=3,0607018C=3,060701B0=2,060701E0=2,06070210=2,0607021C=1,0607045C=2,06014090=0,0601423C=2,06014260=2,02431250=2,06070030=2,06070060=1,060701F8=2,06070294=0,06070468=0 */
  /* the cutscene waits (cost fill) and the X012 exports are answered with 0 and given their real argument counts, so the grid runs the whole sequence and compares every call and its arguments; the exports share the slots with X022 */
  int iVar1;
  volatile u32 *st = (volatile u32 *)0x06023AF0;   /* fade colours (0, 1), the scene id (5) */

  asm volatile("" : "+r"(st));   /* one base register, as the original has */
  iVar1 = x002_flag_test(0x486);
  if (iVar1 == 0) {
    (*(code *)0x2431250)(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    ((s32 (*)())0x06070468)();
    x012_range_from_cost(0x6061768,0x2d0000);
    x012_battle_deploy(0x6061774);
    st[5] = 0x9a1;
    iVar1 = x012_occ_build();
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    x012_unit_set_trigger_mask(1,0x3e);
    x012_unit_set_trigger_mask(0x3d,0x3e);
    s1st_fade_in(st[0],st[1]);
    s1st_fade_wait();
    ((s32 (*)())f_0605FB8C)();
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605F068) undefined4 f_0605F068(void)
{
  /* funcdiff: --stub 060700E4=0 --nargs 060700E4=2 */
  /* the cutscene waits (cost fill) and the X012 exports are answered with 0 and given their real argument counts, so the grid runs the whole sequence and compares every call and its arguments; the exports share the slots with X022 */
  volatile u32 *id = (volatile u32 *)0x06023B04;

  x002_cutscene_begin();
  if (x002_flag_test(0x281) != 0) {
    *id = 0x9ac;
  }
  else if (x002_flag_test(0x280) != 0) {
    *id = 0x9ab;
  }
  else {
    *id = 0x9aa;
  }
  *id = 0x9aa;   /* the original stores 9AA last on every path */
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F3DC) void f_0605F3DC(void)
{
  /* funcdiff: --stub 06070000=0,060700E4=0,0607015C=0,0607018C=0,06070198=0,060701A4=0,060701B0=0,060701BC=0,060701E0=0,060701F8=0,06070210=0,0607024C=0,06070264=0,0607027C=0,06070288=0,06070294=0x06020000 --nargs 06070000=1,060700E4=2,0607015C=3,0607018C=3,06070198=1,060701A4=3,060701B0=2,060701BC=1,060701E0=2,060701F8=2,06070210=2,0607024C=2,06070264=2,0607027C=4,06070288=0,06070294=0 */
  /* the cutscene waits (cost fill) and the X012 exports are answered with 0 and given their real argument counts, so the grid runs the whole sequence and compares every call and its arguments; the exports share the slots with X022 */
  int iVar1;
  s16 *cam;

  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_follow_order(0xe0000,0x70000);
  x012_ai_strategy_item(1,0x10000000,0x10000000);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x012_ai_strategy_magic(0,0);
  cam = (*(s16 *volatile *)0x0603CA80);
  cam[1] = 0x7000;
  (*(s16 *volatile *)0x0603CA20)[0] = cam[0];
  (*(s16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_unit_path_to_partial(0,0x40000,0x20000);
  x012_unit_path_to_partial(1,0x40000,0x20000);
  x012_unit_path_to_partial(0x3d,0x40000,0x20000);
  x012_e36(0,2);
  x012_AI(0,0x2900000,0x2d00000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  x012_cost_fill(0x14);
  x012_e36(0,2);
  x012_AI(0,0x2900000,0x2d00000);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x012_ai_strategy_item(1,0x2900000,0x2d00000);
  x012_ai_strategy_item(0x3d,0x2900000,0x2d00000);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2b00000,0x2b00000);
  x012_e36(1,2);
  x012_AI(1,0x2700000,0x2b00000);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2b00000,0x2b00000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_e36(1,2);
  x012_AI(1,0x2700000,0x2b00000);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  x012_unit_slot_param(1,0);
  x012_unit_slot_param(0x3d,0);
  x012_cost_fill(10);
  x012_ai_strategy_magic(0,1);
  x012_occ_clear();
  x012_unit_has_held_triggers(1,1);
  x012_cost_fill(10);
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,1);
  x012_cost_fill(10);
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_e19(0,0x80);
  x012_cost_fill(10);
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,0x3d);
  x012_unit_set_trigger_mask(1,0x3d);
  x012_cost_fill(10);
  x012_unit_slot_param(0x3d,0x3000);
  x012_cost_fill(10);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0,2);
  x012_unit_has_held_triggers(1,2);
  x012_cost_fill(10);
  x012_unit_slot_param(0,0x3000);
  x012_unit_slot_param(1,0x3000);
  x012_cost_fill(10);
  x012_ai_return_home_ex(0x4300000,0xff300000,0x3300000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
  x012_occ_clear();
  x012_cost_fill(0x20);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x012_cost_fill(0x14);
  x012_ai_return_home_ex(0x3700000,0xff300000,0x4700000,1);
  x012_occ_clear();
  x012_cost_fill(0x14);
  x012_ai_return_home_ex(0x4b00000,0xff100000,0x4b00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x012_occ_clear();
  x012_cost_fill(0x20);
  x012_unit_has_held_triggers(0x3f,2);
  x012_cost_fill(10);
  x012_e19(-1,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x3e,1);
  x012_cost_fill(10);
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x3e,1);
  x012_cost_fill(10);
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_ai_strategy_magic(0,1);
  x012_occ_clear();
  x012_cost_fill(0x20);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  x012_cost_fill(0x14);
  x012_unit_has_held_triggers(0,2);
  x012_unit_has_held_triggers(1,2);
  x012_cost_fill(10);
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(10);
  x012_e19(0,0x80);
  x012_cost_fill(10);
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_slot_param(0x3d,0x4000);
  x012_cost_fill(10);
  x012_unit_slot_param(0x3d,0x3000);
  x012_cost_fill(10);
  x012_unit_slot_param(0x3d,0x1000);
  x012_cost_fill(10);
  x012_unit_slot_param(0x3d,0);
  x012_cost_fill(10);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
}

ORIG(0x0605FA80) void f_0605FA80(void)
{
  /* funcdiff: --stub 06070000=0,060700E4=0,060701E0=0,060701F8=0,06070210=0,0607024C=0,06070288=0 --nargs 06070000=1,060700E4=2,060701E0=2,060701F8=2,06070210=2,0607024C=2,06070288=0 */
  /* the cutscene waits (cost fill) and the X012 exports are answered with 0 and given their real argument counts, so the grid runs the whole sequence and compares every call and its arguments; the exports share the slots with X022 */
  x002_cutscene_begin();
  x012_ai_strategy_magic(0x80,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x012_occ_clear();
  x012_cost_fill(0x20);
  (*(volatile u32 *)0x06023B04) = 0x99c;
  if (f_0605FDD8() == 0) {
    (*(volatile u32 *)0x06023B04) = 0x99d;
  }
  else {
    x012_unit_has_held_triggers(0x85,2);
    x012_cost_fill(10);
    x012_unit_set_trigger_mask(0x85,0x80);
    x012_cost_fill(10);
    x012_e19(0x85,0x80);
    x012_cost_fill(10);
  }
  x012_unit_has_held_triggers(0x80,2);
  x012_cost_fill(10);
  x012_unit_slot_param(0x80,0x7000);
  x012_cost_fill(10);
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x80,2);
  x012_cost_fill(10);
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x80,2);
  x012_cost_fill(10);
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  x002_cutscene_end();
  asm volatile("");
}

ORIG(0x0605FB8C) void f_0605FB8C(void)
{
  /* funcdiff: --stub 06070000=0,060700D8=0,060700E4=0,0607015C=0,0607018C=0,060701B0=0,060701E0=0,060701F8=0,06070210=0,0607021C=0,0607045C=1 --nargs 06070000=1,060700D8=2,060700E4=2,0607015C=3,0607018C=3,060701B0=2,060701E0=2,060701F8=2,06070210=2,0607021C=1,0607045C=2 */
  /* the cutscene waits (cost fill) and the X012 exports are answered with 0 and given their real argument counts, so the grid runs the whole sequence and compares every call and its arguments; the exports share the slots with X022 */
  x012_unit_has_held_triggers(0x3e,1);
  x012_cost_fill(10);
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x3e,2);
  x012_cost_fill(0xf);
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_ai_move_and_act(0x3e);
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(10);
  x012_e19(0,0x80);
  x012_cost_fill(10);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,1);
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  x012_unit_slot_param(1,0x4000);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(1,1);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  x012_list_spell_targets(1,0x80);
  x012_cost_fill(10);
  if (((s32 (*)())0x0607045C)(0x3d,0) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a8;
    x012_e19(0x3d,0x80);
    x012_cost_fill(10);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a9;
    x012_e19(0x3d,0x80);
    x012_cost_fill(10);
    x002_flag_set(0x569);
  }
  x012_unit_path_to_partial(1,0x50000,0x20000);
  x012_unit_path_to_partial(0,0x30000,0x10000);
  x012_unit_path_to_partial(0x3d,0x20000,0x10000);
  x012_e36(1,2);
  x012_AI(1,0x5900000,0x5300000);
  x012_e36(0,2);
  x012_AI(0,0x5900000,0x5300000);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x5900000,0x5300000);
  x012_cost_fill(0x14);
  asm volatile("");
}

