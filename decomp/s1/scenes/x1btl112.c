/* X1BTL112.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define FUN_06070408 ((s32 (*)())0x06070408)
#define FUN_06070414 ((s32 (*)())0x06070414)
#define FUN_06070450 ((s32 (*)())0x06070450)
#define f_06060CB8 ((s32 (*)())FN(0x06060CB8))
#define f_06060E28 ((s32 (*)())FN(0x06060E28))
#define f_060612CC ((s32 (*)())FN(0x060612CC))
undefined4 f_0605E4B0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E8DC(int param_1);
undefined4 f_0605F06C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F110(void);
void f_0605F5E0(void);
int f_0605F7CC(short param_1,int param_2,int param_3,short *param_4,int param_5);
undefined4 f_0605F8BC(short param_1);
undefined4 f_0605F92C(short param_1,int param_2,int param_3,undefined2 *param_4,int param_5);

ORIG(0x0605E4B0) undefined4 f_0605E4B0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  undefined2 *puVar1;
  int iVar2;
  int a4;
  dword dVar3;
  int iVar4;
  dword dVar5;
  int a3;
  int iVar6;
  dword a2;
  int unaff_r13;
  dword a1;
  int unaff_r14;
  int in_pr;
  
  iVar2 = x002_flag_test(0x43c);
  if (iVar2 == 0) {
    x007_map_reset();
    dVar3 = 0x2d0000;
    x012_range_from_cost(0x60617c4,0x2d0000);
    x022_cutscene_start(0x06061704);
    x012_list_adjacent(1,dVar3,param_3,param_4);
    x012_list_adjacent(7,dVar3,param_3,param_4);
    x012_list_adjacent(10,dVar3,param_3,param_4);
    iVar2 = FUN_06070408(0x4dea);
    a4 = FUN_06070408(0x4dea);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    *(undefined1 *)(a4 + 0x5c) = 0;
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    dVar3 = 0x700000;
    (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    a3 = 0;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_ai_return_home_ex(0x1400000,-1,0x700000,0,a4,in_pr);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    (*(volatile u32 *)0x06023B04) = 0x985;
    iVar4 = 0x80;
    x012_e19(1,0x80,dVar3,a3);
    x012_cost_fill(10,iVar4,dVar3,a3,a4,in_pr);
    iVar4 = 0x4000;
    x012_unit_slot_param(0,0x4000);
    iVar6 = -0x4000;
    x012_unit_slot_param(1,-0x4000);
    x012_unit_slot_param(0x3d,0x4000);
    x012_unit_slot_param(10,-0x4000);
    x012_unit_slot_param(7,0x4000);
    x012_cost_fill(10,iVar4,dVar3,a3,a4,in_pr);
    x012_unit_slot_param(0,-0x4000);
    x012_unit_slot_param(1,0x4000);
    x012_unit_slot_param(0x3d,-0x4000);
    x012_unit_slot_param(10,0x4000);
    x012_unit_slot_param(7,-0x4000);
    x012_cost_fill(0x14,iVar6,dVar3,a3,a4,in_pr);
    iVar4 = 0x80;
    x012_e19(-1,0x80,dVar3,a3);
    x012_cost_fill(10,iVar4,dVar3,a3,a4,in_pr);
    x012_unit_slot_param(0,0x0);
    x012_unit_slot_param(1,0x0);
    x012_unit_slot_param(0x3d,0x0);
    x012_unit_slot_param(10,0x0);
    iVar4 = 0;
    x012_unit_slot_param(7,0x0);
    x012_cost_fill(10,iVar4,dVar3,a3,a4,in_pr);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfd000000;
    *(undefined4 *)(puVar1 + 6) = 2;
    x012_ai_follow_order(0x3c0000,0x1e0000,dVar3,a3,a4);
    dVar3 = 0x2a80000;
    iVar6 = 1;
    (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
    x012_ai_return_home_ex(0x1110000,-1,0x2a80000,1,a4,in_pr);
    iVar4 = 0x80;
    x012_e19(-1,0x80,dVar3,iVar6);
    x012_cost_fill(10,iVar4,dVar3,iVar6,a4,in_pr);
    iVar4 = 0x80;
    x012_e19(10,0x80,dVar3,iVar6);
    x012_cost_fill(10,iVar4,dVar3,iVar6,a4,in_pr);
    iVar4 = 0x80;
    x012_e19(-1,0x80,dVar3,iVar6);
    x012_cost_fill(10,iVar4,dVar3,iVar6,a4,in_pr);
    a2 = 0x1f00000;
    dVar3 = a2;
    x012_ai_strategy_item(0x3e,0x1300000,0x1f00000,iVar6,a4);
    dVar5 = 0x60634c4;
    x012_path_dirs(0x3e,0x60634c4,dVar3,iVar6,a4,in_pr);
    x012_ai_return_home(0x3e,dVar5,dVar3,iVar6,a4);
    dVar5 = a2;
    FUN_06070450(iVar2,0x1300000, 0x1F00000);
    a1 = 0x6061600;
    dVar3 = a1;
    FUN_06070414(iVar2, 0x6061600);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0x14,dVar3,dVar5,iVar6,a4,in_pr);
    dVar3 = a2;
    x012_ai_strategy_item(0x3f,0x1500000,0x1f00000,iVar6,a4);
    dVar5 = 0x60634c4;
    x012_path_dirs(0x3f,0x60634c4,dVar3,iVar6,a4,in_pr);
    x012_ai_return_home(0x3f,dVar5,dVar3,iVar6,a4);
    FUN_06070450(a4,0x1500000, 0x1F00000);
    FUN_06070414(a4, 0x6061600);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0x1e,a1,a2,iVar6,a4,in_pr);
    iVar2 = 0x80;
    x012_e19(-1,0x80,a2,iVar6);
    x012_cost_fill(10,iVar2,a2,iVar6,a4,in_pr);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    iVar4 = 1;
    dVar3 = 0x700000;
    *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
    puVar1[1] = 0x9000;
    x012_ai_return_home_ex(0x1400000,-1,0x700000,1,a4,in_pr);
    iVar2 = 0x80;
    x012_e19(10,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar2,dVar3,iVar4,a4,in_pr);
    iVar2 = 1;
    x012_unit_has_held_triggers(7, 0x1);
    x012_cost_fill(10,iVar2,dVar3,iVar4,a4,in_pr);
    iVar2 = 4;
    x012_e36(7,4);
    x012_unit_set_ai_mode(7,iVar2);
    x012_cost_fill(10,iVar2,dVar3,iVar4,a4,in_pr);
    iVar2 = 0x80;
    x012_e19(7,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar2,dVar3,iVar4,a4,in_pr);
    iVar2 = 0x3d;
    x012_monster(0,0x3d,dVar3,iVar4,a4,in_pr,unaff_r14,unaff_r13);
    x012_cost_fill(0x14,iVar2,dVar3,iVar4,a4,in_pr);
    x012_e19(0x3d,0x80,dVar3,iVar4);
    x002_flag_set(0x43c);
    bank_s1_file_load(0x153,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar2 = x002_flag_test(0x131);
    if (iVar2 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
  }
  return 0;
}

ORIG(0x0605E8DC) undefined4 f_0605E8DC(int param_1)
{
  int iVar1;
  code *pcVar2;
  
  f_060612CC();
  f_06060CB8();
  if (param_1 == 0x80) {
    iVar1 = x002_flag_test(0x281);
    if ((iVar1 == 0) &&
       (iVar1 = x002_get_unit_record(0x80), *(short *)(iVar1 + 0x82) < *(short *)(iVar1 + 0x10))) {
      x002_flag_set(0x281);
    }
  }
  iVar1 = x002_get_unit_record(10);
  if (*(short *)(iVar1 + 0x82) < 1) {
    pcVar2 = (code *)0x602a09c;
  }
  else {
    pcVar2 = (code *)0x602a0a8;
  }
  (*pcVar2)(0x44f);
  return 0;
}

ORIG(0x0605F06C) undefined4 f_0605F06C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x281);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x44f);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x280);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x9b5;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x9b6;
      }
    }
    else {
      x003_msg_arg_set(0x80,1);
      (*(volatile u32 *)0x06023B04) = 0x9b7;
    }
  }
  else {
    x003_msg_arg_set(0x80,1);
    (*(volatile u32 *)0x06023B04) = 0x9b8;
  }
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F110) undefined4 f_0605F110(void)
{
  f_06060E28(0x6063a84);
  return 0;
}

ORIG(0x0605F5E0) void f_0605F5E0(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = s1st_slMulFX(0x180000,(*(volatile u32 *)0x060637C8));
  iVar3 = (*(volatile u32 *)0x060637C8);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = s1st_cos((int)(*(volatile s16 *)0x0606188A));
  iVar3 = s1st_slMulFX(iVar2 + 0x10000,iVar3);
  iVar3 = s1st_slMulFX(iVar3,8);
  iVar2 = iVar3 + 0x8000;
  if (iVar2 < 0) {
    iVar2 = iVar3 + 0x17fff;
  }
  uVar4 = (uint)(short)((uint)iVar2 >> 0x10);
  (*(volatile s16 *)0x0606188A) = (*(volatile s16 *)0x0606188A) + 0x5b0;
  (*(volatile u16 *)0x06063A6C) =
       ((short)((uint)iVar1 >> 0x10) + 4U & 0x1f) << 10 | (ushort)((uVar4 + 7 & 0x1f) << 5) |
       (short)((int)(uVar4 + ((uVar4 & 0x80000000) != 0)) >> 1) + 4U & 0x1f;
  (*(volatile u16 *)0x06063A6E) = (*(volatile u16 *)0x06063A6C);
  (*(volatile u16 *)0x06063A70) = (*(volatile u16 *)0x06063A6C);
  (*(volatile u16 *)0x06063A72) = (*(volatile u16 *)0x06063A6C);
  return;
}

ORIG(0x0605F7CC) int f_0605F7CC(short param_1,int param_2,int param_3,short *param_4,int param_5)
{
  int iVar1;
  short sVar2;
  int iVar3;
  
  if (param_1 == 10) {
    iVar1 = x012_ai_approach_attack(10,param_2,param_3,(int)param_4,param_5,0);
    if ((short)iVar1 == 1) {
      if (*param_4 != 99) {
        *param_4 = 3;
        iVar1 = x002_get_unit_record(10);
        iVar3 = 0;
        do {
          sVar2 = (short)iVar3;
          if (*(word *)(iVar1 + 0x2c + iVar3 * 2) == BANK_ITEM_S1(ITEM_S1_ELBESEM_ORB_BOUND)) break;
          sVar2 = sVar2 + 1;
          iVar3 = (int)sVar2;
        } while (iVar3 < 4);
        param_4[1] = sVar2;
        sVar2 = (*(code *)0x27183d4)((int)param_4[4],0x2c,1,param_4 + 4,param_3);
        param_4[3] = sVar2;
      }
    }
    else {
      iVar1 = f_0605F92C(10,param_2,param_3,param_4,param_5);
      if ((iVar1 != 1) &&
         (iVar1 = x012_ai_strategy_heal(10,param_2,param_3,(int)param_4,param_5), (short)iVar1 != 1)
         ) {
        iVar1 = x012_ai_follow_order(10,param_2,param_3,(int)param_4,param_5);
        return (int)(short)iVar1;
      }
    }
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

ORIG(0x0605F8BC) undefined4 f_0605F8BC(short param_1)
{
  int iVar1;
  
  iVar1 = (int)param_1;
  if (iVar1 < 0x84) {
    if (iVar1 < 0x80) {
      return 0;
    }
    iVar1 = x002_get_unit_record(iVar1);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return 0;
    }
    iVar1 = x002_get_unit_record(0x8e);
    if (0 < *(short *)(iVar1 + 0x82)) {
      return 0;
    }
    iVar1 = x002_get_unit_record(0x8f);
    if (*(short *)(iVar1 + 0x82) < 1) {
      return 1;
    }
  }
  return 0;
}

ORIG(0x0605F92C) undefined4 f_0605F92C(short param_1,int param_2,int param_3,undefined2 *param_4,int param_5)
{
  u32 pipe_frame[158];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  undefined4 uVar2;
  short sVar4;
  int iVar3;
  undefined2 uVar5;
  int iVar6;
  int iVar7;
  
  (*(int *)((u8 *)pipe_frame + 0x24C)) = (int)param_1;
  (*(int *)((u8 *)pipe_frame + 0x244)) = param_3;
  (*(undefined2 * *)((u8 *)pipe_frame + 0x248)) = param_4;
  x012_unit_move_range((*(int *)((u8 *)pipe_frame + 0x24C)),param_2,param_3);
  iVar1 = x012_list_targets_for((*(int *)((u8 *)pipe_frame + 0x24C)),0x2c,1,param_2,(*(int *)((u8 *)pipe_frame + 0x244)),(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((undefined1 *)((u8 *)pipe_frame + 0x1B0)));
  iVar1 = (int)(short)iVar1;
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar7 = 0;
    if (0 < iVar1) {
      do {
        sVar4 = (*(code *)0x27183d4)((*(int *)((u8 *)pipe_frame + 0x24C)),0x2c,1,((short *)((u8 *)pipe_frame + 0x90)),(*(int *)((u8 *)pipe_frame + 0x244)));
        ((short *)((u8 *)pipe_frame + 0x120))[iVar7] = 0;
        iVar6 = 0;
        if (0 < sVar4) {
          do {
            iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x90))[iVar6]);
            if (MON_LEGACY((char *)iVar3) == 'U') {
              ((short *)((u8 *)pipe_frame + 0x120))[iVar7] = 0xf;
            }
            iVar6 = (int)(short)((short)iVar6 + 1);
          } while (iVar6 < sVar4);
        }
        iVar7 = (int)(short)((short)iVar7 + 1);
      } while (iVar7 < iVar1);
    }
    sVar4 = 0;
    iVar7 = 0;
    iVar6 = 0;
    if (0 < iVar1) {
      do {
        if (sVar4 < ((short *)((u8 *)pipe_frame + 0x120))[iVar6]) {
          iVar7 = iVar6;
          sVar4 = ((short *)((u8 *)pipe_frame + 0x120))[iVar6];
        }
        iVar6 = (int)(short)((short)iVar6 + 1);
      } while (iVar6 < iVar1);
    }
    *(*(undefined2 * *)((u8 *)pipe_frame + 0x248)) = 3;
    iVar1 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x24C)));
    iVar6 = 0;
    do {
      sVar4 = (short)iVar6;
      if (*(word *)(iVar1 + 0x2c + iVar6 * 2) == BANK_ITEM_S1(ITEM_S1_ELBESEM_ORB_BOUND)) break;
      sVar4 = sVar4 + 1;
      iVar6 = (int)sVar4;
    } while (iVar6 < 4);
    (*(undefined2 * *)((u8 *)pipe_frame + 0x248))[1] = sVar4;
    uVar5 = (*(code *)0x27183d4)((int)((short *)((u8 *)pipe_frame + 0x0))[iVar7],0x2c,1,(*(undefined2 * *)((u8 *)pipe_frame + 0x248)) + 4,(*(int *)((u8 *)pipe_frame + 0x244)));
    (*(undefined2 * *)((u8 *)pipe_frame + 0x248))[3] = uVar5;
    x012_ai_move_to_attack((*(int *)((u8 *)pipe_frame + 0x24C)),param_2,(*(int *)((u8 *)pipe_frame + 0x244)),(int)(*(undefined2 * *)((u8 *)pipe_frame + 0x248)),param_5);
    uVar2 = 1;
  }
  return uVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_142A8 ((s32 (*)())FN1ST(0x060142A8))
#define x012_block_hostiles ((s32 (*)())0x06070378)
#define f_0605F718 ((s32 (*)())FN(0x0605F718))
undefined4 f_0605E964(undefined4 param_1,undefined4 param_2,int param_3);

ORIG(0x0605E964) undefined4 f_0605E964(undefined4 param_1,undefined4 param_2,int param_3)
{
  undefined2 *puVar1;
  int iVar2;
  int a0;
  dword dVar3;
  int a2;
  int a3;
  dword dVar4;
  int a1;




  
  iVar2 = x002_get_unit_record(10);
  *(undefined1 *)(iVar2 + 0x96) = 0;
  *(undefined1 *)(iVar2 + 0x97) = 0;
  x002_cutscene_begin();
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_range_from_cost(0x606187c,0x2d0000);
  dVar4 = 0x210000;
  bank_s1_file_load_wait(0x43a, 0x210000);
  x005_sprite_register_sheet(0x210000);
  x002_flag_set(0x131);
  x012_battle_deploy(0x60617d4);
  x012_list_adjacent(1);
  x012_list_adjacent(0x3d);
  x012_list_adjacent(0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  dVar3 = 0x2900000;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  a3 = 0;
  x012_ai_return_home_ex(0x1500000,-1,0x2900000,0);
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(10);
  iVar2 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  (*(volatile u32 *)0x06023B04) = 0x994;
  a1 = 0x80;
  x012_e19(1,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(1,0x3e);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(10);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(1,0x3e);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(7, 0x1);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(7,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0, 0x1);
  x012_unit_has_held_triggers(1, 0x1);
  x012_unit_has_held_triggers(10, 0x1);
  x012_unit_has_held_triggers(7, 0x1);
  x012_monster(0,1);
  iVar2 = 7;
  x012_monster(10,7);
  x012_cost_fill(10);
  iVar2 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  dVar4 = 0x6062fcc;
  x012_path_dirs(0x3e,0x6062fcc);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,0x3e);
  x012_unit_set_trigger_mask(1,0x3e);
  x012_unit_set_trigger_mask(10,0x3e);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(7,0x3e);
  x012_cost_fill(0x14);
  x012_e19(0x3e,0x80);
  a2 = 0x2b0;
  f_0605F718(0x3e,0x150, 0x2b0);
  iVar2 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  iVar2 = -0x6000;
  x012_unit_slot_param(0x3d, -0x6000);
  x012_cost_fill(0xf);
  iVar2 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(10);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0,0x80);
  x012_list_adjacent(0x3d);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_list_adjacent(10);
  x012_cost_fill(10);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(10,0x3d);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(10,0x80);
  x012_list_adjacent(1);
  x012_cost_fill(10);
  iVar2 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(1,0x3d);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(1,0x80);
  x012_list_adjacent(0x3d);
  x012_cost_fill(10);
  iVar2 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_list_adjacent(10);
  x012_cost_fill(10);
  iVar2 = 4;
  x012_e36(10,4);
  x012_unit_set_ai_mode(10);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(10,0x80);
  x012_cost_fill(10);
  iVar2 = 7;
  x012_unit_set_trigger_mask(10,7);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(10,0x80);
  x012_list_adjacent(7);
  x012_cost_fill(10);
  iVar2 = 4;
  x012_e36(7,4);
  x012_unit_set_ai_mode(7);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(7,0x80);
  x012_cost_fill(0x1e);
  a0 = 6;
  x012_tile_is_free(6);
  x012_block_hostiles();
  s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x11);
  s1st_load_wait();
  x012_e19(0x9b7,0x80);
  dVar3 = 0x6063330;
  x012_path_dirs(0,0x6063330);
  x012_path_dirs(1,0x6063330);
  x012_path_dirs(0x3d,0x6063330);
  x012_path_dirs(10,0x6063330);
  dVar4 = dVar3;
  x012_path_dirs(7,0x6063330);
  x012_ai_return_home(7);
  x012_unit_slot_param(0, -0x8000);
  x012_unit_slot_param(1, -0x6000);
  x012_unit_slot_param(0x3d, -0x4000);
  x012_unit_slot_param(10, 0x6000);
  iVar2 = 0x4000;
  x012_unit_slot_param(7, 0x4000);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x9b7,0x80);
  x012_list_adjacent(1);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x9b7,0x80);
  x012_list_adjacent(10);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(10, 0x1);
  x012_cost_fill(10);
  x012_path_dirs(10,0x6063330);
  x012_ai_return_home(10);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(10,0x80);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x9b7,0x80);
  x012_list_adjacent(0);
  x012_cost_fill(10);
  iVar2 = 0x3d;
  x012_monster(0,0x3d);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x9b7,0x80);
  x012_list_adjacent(1);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_monster(0,1);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x9b7,0x80);
  x012_list_adjacent(7);
  x012_cost_fill(0x14);
  s1st_sound_cmd(0xf0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = 4;
  x012_e36(7,4);
  x012_unit_set_ai_mode(7);
  iVar2 = 10;
  x012_unit_set_trigger_mask(7,10);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(7,0x80);
  x012_list_adjacent(10);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(10,3);
  x012_unit_set_ai_mode(10);
  iVar2 = 0;
  x012_unit_set_trigger_mask(10,0);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(10,0x80);
  x012_list_adjacent(1);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(10);
  iVar2 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(1,0x80);
  x012_list_adjacent(0x3d);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_set_trigger_mask(0x3d,1);
  x012_cost_fill(10);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar2 = 0;
  x012_monster(1,0);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0,0x3d);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(1,0x3d);
  x012_cost_fill(0x14);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  x012_e19(0x3d,0x80);
  x012_unit_set_trigger_mask(10,0x3d);
  x012_unit_set_trigger_mask(7,0x3d);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  x002_flag_set(0x43b);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define f_0605F6A8 ((s32 (*)())FN(0x0605F6A8))
#define f_06060B20 ((s32 (*)())FN(0x06060B20))
#define f_06060C50 ((s32 (*)())FN(0x06060C50))
#define f_06061070 ((s32 (*)())FN(0x06061070))
#define f_060613C0 ((s32 (*)())FN(0x060613C0))
int f_0605F128(int param_1,undefined4 param_2,undefined4 param_3,int param_4);

ORIG(0x0605F128) int f_0605F128(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  /* funcdiff: --stub 06070150=0x060E0000,06070168=0,060701A4=0,0607024C=0,0607027C=0,06070294=0x060E0000,060702A0=0,06070288=0,060702AC=0,060702B8=0,06070450=0,06070414=0,060700E4=0,06070408=0x060E0000,06070000=0 --nargs 06070150=1,06070168=2,060701A4=3,0607024C=2,0607027C=4,06070294=0,060702A0=4,06070288=0,060702AC=0,060702B8=2,06070450=3,06070414=2,060700E4=2,06070408=1,06070000=1 */
  /* cutscene: the X022 exports are stubbed so the grid runs the whole sequence */
  s16 xy[2];
  u8 *spot;
  s16 *p;
  s16 i;
  int id;
  int n;

  if (param_1 == 1) {
    ((u8 *)x002_get_unit_record(0x80))[0x9a] = 3;
    p = (s16 *)0x060C8000;
    if (*p != -1) {
      n = 0;
      x002_cutscene_begin();
      i = 0;
      spot = (u8 *)x022_spotlight(0x4dea);
      spot[0x5c] = 0;
      do {
        id = *p;
        p++;
        if (id == -1) break;
        ((s32 (*)())f_060613C0)(id, &xy[0], &xy[1]);
        ((u8 *)x022_actor_get(id))[0x5c] = 0;
        if (id > 0x83) {
          x022_actor_set_pos(id, (xy[0] * 0x20 + 0x10) << 16, (xy[1] * 0x20 + 0x10) << 16);
        } else {
          x022_actor_set_pos(id, xy[0] * 0x200000, (xy[1] * 0x20 + 0x10) << 16);
        }
        n++;
        i = i + 1;
      } while (i < 0x80);
      i = 0;
      s1st_task_add(FN(0x0605F5E0), 0x100);
      *((u8 *)x022_camera_obj() + 0x5d) = 0;
      x022_camera_move(0x1400000, 0xffa00000, 0x2200000, 1);
      x022_camera_yaw_to(0, 0x20);
      x022_camera_wait();
      x022_camera_wait_rotate();
      *(u32 *)((*(u32 *volatile *)0x0603CA80) + 1) = 0xfeaaaaab;
      x022_camera_rotate(0x140000, 0, 0x18, 0);
      do {
        x006_light_tint(-1, (i < 8) ? -1 : 0, (i < 4) ? -1 : 0);
        x022_wait(2);
        i = i + 1;
      } while (i < 0xc);
      x022_wait(0x18);
      (*(volatile u32 *)0x060637C8) = 0x1000;
      ((u8 *)x022_actor_get(0x80))[0x5c] = 1;
      ((s32 (*)())f_0605F6A8)(0x80, 1, (*(volatile u32 *)0x06063A78));
      x002_flag_set(0x280);
      ((s32 (*)())f_06060E28)(0x6063a94);
      ((s32 (*)())f_06061070)(0x60637d4);
      (*(volatile u32 *)0x06023B04) = 0x98e;
      x022_say(-1, 0x80);
      s1st_sound_cmd(0x232);
      ((s32 (*)())f_06060B20)(99, 0x6063720);
      ((s32 (*)())f_06060B20)(0x62, 0x60636f0);
      x022_wait(0x12);
      *(u32 *)((u8 *)x022_camera_obj() + 0x38) = 0x3333;
      *(u32 *)((u8 *)x022_camera_obj() + 0x34) = 0x10000;
      x022_camera_move(0x1400000, 0xffa00000, 0x2d00000, 1);
      x022_wait(0x68);
      x022_obj_place_xz(spot, 0x1400000, 0x2a00000);
      x022_obj_set_script(spot, 0x6061678);
      s1st_sound_cmd(0x22d);
      i = 0;
      do {
        (*(volatile u32 *)0x060637C8) = (*(volatile u32 *)0x060637C8) + 0x1000;
        x022_wait(1);
        i = i + 1;
      } while (i < 0xf);
      x022_say(0x80, 0x80);
      x022_wait(0x18);
      x022_actor_run_script(0x81, 0x6063580);
      ((u8 *)x022_actor_get(0x81))[0x5c] = 1;
      x022_actor_run_script(0x82, 0x6063580);
      ((u8 *)x022_actor_get(0x82))[0x5c] = 1;
      x022_wait(0x18);
      *(u32 *)((u8 *)x022_camera_obj() + 0x38) = 0x8000;
      *(u32 *)((u8 *)x022_camera_obj() + 0x34) = 0x20000;
      x022_camera_move(0x1400000, 0xffa00000, 0x2200000, 1);
      x022_camera_rotate(0xffec0000, 0xa0000, 0x40, 0);
      x022_actor_run_script(0x83, 0x6063580);
      ((u8 *)x022_actor_get(0x83))[0x5c] = 1;
      x022_wait(0x30);
      *(u32 *)((*(u32 *volatile *)0x0603CA80) + 1) = 0xfe000000;
      i = 0;
      do {
        x006_light_tint(1, (i < 8) ? 1 : 0, (i < 4) ? 1 : 0);
        x022_wait(2);
        i = i + 1;
      } while (i < 0xc);
      x022_camera_wait();
      x022_actor_set_pos(0x80, 0x1500000, 0x2b00000);
      x022_actor_set_pos(0x81, 0x1300000, 0x2900000);
      x022_actor_set_pos(0x82, 0x1700000, 0x2900000);
      x022_actor_set_pos(0x83, 0x1500000, 0x2700000);
      ((s32 (*)())f_0605F6A8)(0x80, 0, (*(volatile u32 *)0x06063A78));
      spot[0x5c] = 0;
      if (x002_flag_test(0x44f) == 0) {
        (*(volatile u32 *)0x06023B04) = 0x990;
        x022_say(0x3c, 0x80);
        x022_camera_follow(10, 1);
        x022_camera_wait();
        x022_say(10, 0x80);
      } else {
        (*(volatile u32 *)0x06023B04) = 0x992;
        x022_say(0x3c, 0x80);
        x022_say(0x3c, 0x80);
      }
      ((s32 (*)())f_06060C50)(99, 0xfc180000, 0xfc180000);
      ((s32 (*)())f_06060C50)(0x62, 0xfc180000, 0xfc180000);
      s1st_task_remove(FN(0x0605F5E0));
      x002_cutscene_end();
      return n;
    }
  }
  return 0;
}

