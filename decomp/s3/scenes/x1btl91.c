/* X1BTL91.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E1B4(int *param_1,undefined4 *param_2,undefined4 param_3,int param_4);
void f_0605F15C(void);
void f_0605F248(int param_1);
void f_060609A0(void);
void f_06060B1C(void);

ORIG(0x0605E1B4) void f_0605E1B4(int *param_1,undefined4 *param_2,undefined4 param_3,int param_4)
{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  int iVar7;
  
  puVar2 = ((u32)0x06070150);
  puVar1 = ((u32)0x0607015C);
  iVar7 = 0;
  puVar6 = param_2;
  if (0 < param_4) {
    do {
      (*(code *)puVar1)(*puVar6,((s32)0x00060000),((s32)0x00030000));
      iVar4 = (*(code *)puVar2)(7);
      if (iVar4 != 0) {
        (*(code *)((u32)0x060701A4))
                  (*puVar6,*(undefined4 *)(iVar4 + 0xc),*(undefined4 *)(iVar4 + 0x14));
      }
      iVar4 = (*(code *)puVar2)(*puVar6);
      *(byte *)(iVar4 + 0x62) = *(byte *)(iVar4 + 0x62) & 0xfe;
      (*(code *)((u32)0x0607018C))(*puVar6,*param_1 << 0x10,param_1[1] << 0x10);
      iVar7 = iVar7 + 1;
      param_1 = param_1 + 2;
      puVar6 = puVar6 + 1;
    } while (iVar7 < param_4);
  }
  puVar3 = ((u32)0x06070210);
  puVar2 = ((u32)0x060701B0);
  puVar1 = ((u32)0x06070198);
  iVar7 = 0;
  if (0 < param_4) {
    do {
      (*(code *)puVar1)(*param_2);
      iVar4 = (*(code *)((u32)0x06070150))(*param_2);
      *(byte *)(iVar4 + 0x62) = *(byte *)(iVar4 + 0x62) | 1;
      (*(code *)puVar2)(*param_2,1);
      uVar5 = *param_2;
      param_2 = param_2 + 1;
      (*(code *)puVar3)(uVar5,0);
      iVar7 = iVar7 + 1;
    } while (iVar7 < param_4);
  }
  return;
}

ORIG(0x0605F15C) void f_0605F15C(void)
{
  undefined *puVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  undefined2 *puVar6;
  
  (*(code *)((u32)0x06070030))(((u32)0x060633B8),((s32)0x00250000));
  puVar1 = ((u32)0x06070294);
  *(undefined4 *)(((s32)0x06023AF0) + 4) = 0x3c;
  iVar5 = (*(code *)puVar1)();
  *(undefined1 *)(iVar5 + 0x5d) = 0;
  puVar1 = ((u32)0x060701A4);
  uVar2 = ((s32)0x04100000);
  (*(code *)((u32)0x060701A4))(0x3e,((s32)0x04100000),((s32)0x04F00000));
  (*(code *)puVar1)(0x3d,((s32)0x03F00000),((s32)0x04D00000));
  puVar1 = ((u32)0x06070210);
  (*(code *)((u32)0x06070210))(0x3e,0);
  (*(code *)puVar1)(0x3d,0);
  puVar3 = ((u32)0x0603CA20);
  puVar1 = ((u32)0x0603CA80);
  puVar6 = *(undefined2 **)((u32)0x0603CA80);
  puVar6[1] = ((s16)0x6000);
  **(undefined2 **)puVar3 = *puVar6;
  puVar4 = ((u32)0x060120D8);
  *(undefined2 *)(*(int *)puVar3 + 2) = *(undefined2 *)(*(int *)puVar1 + 2);
  (*(code *)puVar4)();
  (*(code *)((u32)0x0607006C))(((u32)0x060633CC));
  iVar5 = (*(code *)((u32)0x06070150))(0x41);
  *(undefined4 *)(iVar5 + 0x10) = ((s32)0x00140000);
  (*(code *)((u32)0x0607027C))(uVar2,0xffffffff,((s32)0x05100000),1);
  (*(code *)((u32)0x060701B0))(0x3f,6);
  return;
}

ORIG(0x0605F248) void f_0605F248(int param_1)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 uVar5;
  int iVar6;
  code *pcVar7;
  undefined4 uVar8;
  code *pcVar9;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0x1f;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0x3d;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x28;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x2a;
  (*(code *)((u32)0x0607024C))(7,1);
  if (param_1 == 2) {
    (*(code *)((u32)0x0605E280))(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),5);
    (*(code *)((u32)0x060703E4))(0x3e,7,((u32)0x06063820));
    pcVar7 = (code *)((u32)0x060701B0);
    (*(code *)((u32)0x060701B0))(7,2);
    pcVar9 = (code *)((u32)0x0607018C);
    uVar8 = ((s32)0x04200000);
    (*(code *)((u32)0x0607018C))(7,((s32)0x04200000),((s32)0x05D00000));
    (*(code *)((u32)0x06070198))(7);
    (*pcVar7)(7,1);
  }
  else {
    (*(code *)((u32)0x0605E280))(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),4);
    (*(code *)((u32)0x060703E4))(0x3e,7,((u32)0x06063820));
    puVar4 = ((u32)0x06070150);
    iVar6 = (*(code *)((u32)0x06070150))(0x32);
    uVar5 = ((s32)0x04300000);
    uVar8 = ((s32)0x05700000);
    puVar2 = ((u32)0x0607018C);
    *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
    (*(code *)puVar2)(0x32,uVar5,uVar8);
    puVar1 = ((u32)0x060701B0);
    (*(code *)((u32)0x060701B0))(7,2);
    (*(code *)puVar2)(7,((s32)0x04100000),uVar8);
    puVar3 = ((u32)0x06070198);
    (*(code *)((u32)0x06070198))(7);
    (*(code *)puVar1)(7,1);
    (*(code *)((u32)0x060701F8))(0x32,7);
    iVar6 = (*(code *)puVar4)(0x32);
    *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
    if (param_1 == 0) {
      (*(code *)puVar1)(0x32,2);
      iVar6 = (*(code *)puVar4)(7);
      if (iVar6 != 0) {
        (*(code *)puVar2)(0x32,*(undefined4 *)(iVar6 + 0xc),*(undefined4 *)(iVar6 + 0x14));
      }
      (*(code *)puVar3)(0x32);
      (*(code *)((u32)0x060701A4))(0x32,((s32)0x10000000),((s32)0x10000000));
    }
    pcVar7 = (code *)((u32)0x060701B0);
    (*(code *)((u32)0x060701B0))(7,2);
    pcVar9 = (code *)((u32)0x0607018C);
    uVar8 = ((s32)0x04200000);
    (*(code *)((u32)0x0607018C))(7,((s32)0x04200000),((s32)0x05B00000));
    (*(code *)((u32)0x06070198))(7);
    (*pcVar7)(7,1);
    (*(code *)((u32)0x060703E4))(0x3f,0x3e,((u32)0x06063820));
  }
  (*(code *)((u32)0x06070168))(7,((u32)0x06063168));
  (*pcVar7)(7,2);
  (*pcVar9)(7,uVar8,((s32)0x05E00000));
  *(undefined4 *)(*(int *)((u32)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x060609A0) void f_060609A0(void)
{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  
  (*(code *)((u32)0x06070000))(0x28);
  puVar2 = ((u32)0x060111C0);
  puVar1 = ((u32)0x06062CF8);
  iVar6 = 0;
  puVar5 = ((s32)0x06064360) + 4;
  puVar4 = ((s32)0x06064360);
  do {
    uVar3 = *puVar4;
    puVar4 = puVar4 + 1;
    (*(code *)puVar1)(uVar3);
    (*(code *)puVar2)(5);
    uVar3 = *puVar5;
    puVar5 = puVar5 + 1;
    (*(code *)puVar1)(uVar3);
    (*(code *)puVar2)(7 - iVar6);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 4);
  (*(code *)((u32)0x060128E8))((int)((s16)0x00FB));
  (*(code *)((u32)0x06062D28))();
  return;
}

ORIG(0x06060B1C) void f_06060B1C(void)
{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined *puVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  
  puVar1 = ((u32)0x06070000);
  (*(code *)((u32)0x06070000))(10);
  puVar2 = ((u32)0x06070210);
  (*(code *)((u32)0x06070210))(0x3d,(int)((s16)0x4000));
  puVar3 = ((u32)0x06070150);
  iVar8 = (*(code *)((u32)0x06070150))(7);
  if (iVar8 != 0) {
    (*(code *)((u32)0x060701A4))(0x3d,*(undefined4 *)(iVar8 + 0xc),*(undefined4 *)(iVar8 + 0x14));
  }
  iVar8 = (*(code *)puVar3)(0x3d);
  puVar4 = ((u32)0x060701B0);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  (*(code *)puVar4)(0x3d,2);
  puVar6 = ((u32)0x0607018C);
  uVar5 = ((s32)0x05D00000);
  (*(code *)((u32)0x0607018C))(0x3d,((s32)0x03B00000),((s32)0x05D00000));
  puVar7 = ((u32)0x06070198);
  (*(code *)((u32)0x06070198))(0x3d);
  (*(code *)puVar4)(0x3d,1);
  (*(code *)puVar1)(1);
  iVar8 = (*(code *)puVar3)(0x3d);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  (*(code *)((u32)0x06070174))(0x3e);
  (*(code *)puVar2)(0x3e,(int)((s16)0xC000));
  iVar8 = (*(code *)puVar3)(0x3e);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) & 0xfe;
  (*(code *)puVar4)(0x3e,2);
  (*(code *)puVar6)(0x3e,((s32)0x03F00000),uVar5);
  (*(code *)puVar7)(0x3e);
  (*(code *)puVar4)(0x3e,1);
  (*(code *)puVar1)(1);
  iVar8 = (*(code *)puVar3)(0x3e);
  iVar9 = (int)((s16)0x8000);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
  (*(code *)puVar2)(7,iVar9);
  *(undefined4 *)(((s32)0x06023AF0) + 0x14) = ((s32)0x00000A0C);
  (*(code *)puVar1)(10);
  (*(code *)((u32)0x060701E0))(0x3d,2);
  (*(code *)((u32)0x06070180))(0x3d);
  (*(code *)((u32)0x060700E4))(0x3d,(int)((s16)0x0080));
  (*(code *)puVar4)(0x3e,3);
  (*(code *)puVar4)(7,3);
  (*(code *)((u32)0x060701BC))(7);
  (*(code *)puVar4)(0x3d,2);
  iVar8 = (*(code *)puVar3)(7);
  if (iVar8 != 0) {
    (*(code *)puVar6)(0x3d,*(undefined4 *)(iVar8 + 0xc),*(undefined4 *)(iVar8 + 0x14));
  }
  (*(code *)puVar7)(0x3d);
  (*(code *)((u32)0x060701A4))(0x3d,((s32)0x10000000),((s32)0x10000000));
  (*(code *)((u32)0x060703E4))(0x3e,7,((u32)0x06063820));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_060703e4 ((s32 (*)())0x060703E4)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0605E3EC ((s32 (*)())0x0605E3EC)
#define f_0605EA5C ((s32 (*)())0x0605EA5C)
#define f_06060740 ((s32 (*)())0x06060740)
#define f_060608E0 ((s32 (*)())0x060608E0)
#define f_06062714 ((s32 (*)())0x06062714)
#define f_060630E8 ((s32 (*)())0x060630E8)
undefined4 f_0605E06C(void);
void f_0605F3E8(void);
void f_0605FDB0(void);
void f_0606042C(void);
void f_06060A70(void);
void f_06060CA4(void);
void f_06060E88(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  short sVar1;
  int iVar2;
  code *pcVar3;
  
  x002_cutscene_begin();
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 1) {
    s1st_sound_cmd(0x20);
    s1st_wait_frames(2);
    f_06060E88();
  }
  else if (sVar1 == 2) {
    f_06060CA4();
  }
  else if (sVar1 == 4) {
    s1st_sound_cmd(0x34);
    s1st_wait_frames(2);
    iVar2 = x002_flag_test(0xc40);
    if (iVar2 == 0) {
      x002_flag_set(0xc40);
      iVar2 = x002_flag_test(0x81b);
      if (iVar2 == 0) {
        ((s32 (*)())f_0605EA5C)();
      }
      else {
        ((s32 (*)())f_0605E3EC)();
      }
    }
  }
  else {
    if (sVar1 == 10) {
      f_06060A70();
      iVar2 = 0x81b;
    }
    else {
      if (sVar1 != 5) goto LAB_0605e156;
      iVar2 = x002_flag_test(0x81b);
      if (iVar2 == 0) {
        s1st_sound_cmd(0x34);
        s1st_wait_frames(2);
        f_0606042C();
        iVar2 = 0xc31;
      }
      else {
        f_06062714();
        f_060608E0();
        iVar2 = x002_flag_test(0xc45);
        if (iVar2 == 0) {
          s1st_sound_cmd(0x34);
          s1st_wait_frames(2);
          pcVar3 = (code *)0x605f3e8;
        }
        else {
          pcVar3 = (code *)0x605fdb0;
        }
        (*pcVar3)();
        iVar2 = 0xc32;
      }
    }
    x002_flag_set(iVar2);
  }
LAB_0605e156:
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F3E8) void f_0605F3E8(void)
{
  int iVar1;
  int iVar2;
  int in_r7;
  int a2;
  int unaff_r9;
  int unaff_r10;
  int unaff_r11;
  int unaff_r12;
  dword a2_00;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  f_0605F15C();
  x012_ai_strategy_item(0x2a,0x10000000,0x10000000,in_r7,in_pr);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9b1;
  a2 = 0xe5;
  iVar2 = a2;
  x012_round_begin(0x40,0x80,0xe5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar1,iVar2,in_r7,in_pr);
  iVar1 = 6;
  FUN_06070474(0x41, 0x6);
  x012_cost_fill(10,iVar1,iVar2,in_r7,in_pr,unaff_r14);
  iVar2 = a2;
  x012_round_begin(0x40,0x80,0xe5);
  iVar1 = 8;
  FUN_06070474(0x32, 0x8);
  x012_cost_fill(10,iVar1,iVar2,in_r7,in_pr,unaff_r14);
  x012_round_begin(0x40,0x80,0xe5);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x40);
  x012_ai_return_home(0x40,iVar2,a2,in_r7,in_pr);
  x012_ai_move_and_act
            (0x40,iVar2,a2,in_r7,in_pr,unaff_r14,unaff_r13,unaff_r12,unaff_r11,unaff_r10,unaff_r9);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2,in_r7,in_pr);
  x012_cost_fill(0x14,iVar2,a2,in_r7,in_pr,unaff_r14);
  iVar2 = 0x1f;
  x012_monster(7,0x1f,a2,in_r7,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(10,iVar2,a2,in_r7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(7,0x32);
  x012_unit_set_trigger_mask(0x1f,0x32);
  x012_e36(0x32,4);
  x012_e19(0x32,0x80,a2,in_r7);
  x012_ai_trigger_param(0x32,4);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar2,a2,in_r7,in_pr);
  iVar2 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar2);
  x012_e19(0x3d,0x80,a2,in_r7);
  x012_e36(0x32,3);
  x012_e19(0x32,0x80,a2,in_r7);
  x012_ai_trigger_param(0x32,3);
  iVar2 = 0x1f;
  x012_monster(7,0x1f,a2,in_r7,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(10,iVar2,a2,in_r7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(7,0x32);
  x012_unit_set_trigger_mask(0x1f,0x32);
  x012_e36(0x32,4);
  x012_e19(0x32,0x80,a2,in_r7);
  iVar2 = 4;
  x012_ai_trigger_param(0x32,4);
  x012_cost_fill(10,iVar2,a2,in_r7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x28,0x3f);
  x002_flag_set(0x301);
  x012_e19(0x28,0x80,a2,in_r7);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x012_ai_strategy_magic(0x3f,1,a2,in_r7,in_pr,unaff_r14);
  x002_flag_set(0x302);
  x012_unit_has_held_triggers(7);
  x012_unit_has_held_triggers(0x1f);
  x012_unit_has_held_triggers(0x20);
  x012_unit_has_held_triggers(0x3e);
  x012_unit_has_held_triggers(0x3d);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2,in_r7,in_pr);
  x012_unit_set_trigger_mask(0x32,0x3f);
  x012_unit_set_trigger_mask(7,0x3f);
  x012_unit_set_trigger_mask(0x1f,0x3f);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  x012_unit_set_trigger_mask(0x3d,0x3f);
  f_060609A0();
  iVar2 = 5;
  x012_e36(0x3f,5);
  x012_unit_set_ai_mode(0x3f,iVar2);
  iVar2 = 0x2000;
  x012_unit_slot_param(0x3f);
  x012_cost_fill(10,iVar2,a2,in_r7,in_pr,unaff_r14);
  iVar2 = 0x6000;
  x012_unit_slot_param(0x3f);
  x012_cost_fill(10,iVar2,a2,in_r7,in_pr,unaff_r14);
  iVar2 = -0x4000;
  x012_unit_slot_param(0x3f);
  x012_cost_fill(10,iVar2,a2,in_r7,in_pr,unaff_r14);
  iVar2 = -0x8000;
  x012_unit_slot_param(0x3f);
  x012_cost_fill(10,iVar2,a2,in_r7,in_pr,unaff_r14);
  x012_e19(0x3f,0x80,a2,in_r7);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2,in_r7,in_pr);
  x012_e36(0x32,3);
  x012_e19(0x32,0x80,a2,in_r7);
  x012_ai_trigger_param(0x32,3);
  a2_00 = 0x20000;
  x012_unit_path_to_partial(0x3f,0x20000,0x10000,in_r7,in_pr,unaff_r14);
  iVar1 = 1;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  x012_ai_return_home_ex(0x3f00000,-1,0x5300000,1,in_pr,unaff_r14);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x3f00000,0x5700000,iVar1,in_pr);
  x012_unit_slot_flags(0x3f);
  x012_e36(0x3f,1);
  x012_unit_path_to_partial(0x3f,0x40000,0x20000,iVar1,in_pr,unaff_r14);
  x012_e36(0x3f,3);
  x012_e19(0x3f,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x3f,3);
  x012_unit_has_held_triggers(0x3e);
  iVar2 = 0x80;
  x012_e19(0x3e,0x80,a2_00,iVar1);
  x012_ai_return_home(0x3e,iVar2,a2_00,iVar1,in_pr);
  x012_e36(0x3f,3);
  x012_e19(0x3f,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x3f,3);
  x012_unit_set_trigger_mask(0x32,0x3e);
  x012_e36(0x32,3);
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x32,3);
  x012_e36(0x3f,4);
  x012_e19(0x3f,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x3f,4);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar2);
  x012_e19(0x3e,0x80,a2_00,iVar1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar2,a2_00,iVar1,in_pr);
  x012_e36(0x3d,4);
  x012_e19(0x3d,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x3d,4);
  x012_unit_set_trigger_mask(7,0x3d);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0x1f,0x3d);
  x012_cost_fill(10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  iVar2 = 8;
  FUN_06070474(0x3d, 0x8);
  x012_cost_fill(0x14,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x32,7);
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_unit_set_trigger_mask(7,0x32);
  x012_unit_set_trigger_mask(0x1f,0x32);
  x012_unit_has_held_triggers(0x32);
  iVar2 = 0x80;
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  iVar2 = 0x3f;
  x012_unit_set_trigger_mask(0x32,0x3f);
  x012_cost_fill(0x14,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x32,7);
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_map_terrain(0x32,1,a2_00);
  x012_unit_set_trigger_mask(0x32,0x3f);
  x012_unit_has_held_triggers(0x3f);
  x012_unit_set_trigger_mask(0x3f,0x32);
  iVar2 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f,iVar2);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_e36(0x32,4);
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x32,4);
  x012_e36(0x3f,4);
  x012_e19(0x3f,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x3f,4);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_e19(0x32,0x80,a2_00,iVar1);
  iVar2 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f,iVar2);
  x012_e36(0x3f,4);
  x012_e19(0x3f,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x3f,4);
  x012_unit_has_held_triggers(0x32);
  iVar2 = 0x80;
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar2,a2_00,iVar1,in_pr);
  iVar2 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f,iVar2);
  iVar2 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f,iVar2);
  iVar2 = 7;
  FUN_06070474(0x32, 0x7);
  x012_cost_fill(0x14,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  FUN_06070474(0x3e,6);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e);
  x012_ai_return_home(0x3e,iVar2,a2_00,iVar1,in_pr);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar2);
  x012_e19(0x3e,0x80,a2_00,iVar1);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar2,a2_00,iVar1,in_pr);
  FUN_06070474(0x3f,0xb);
  x012_unit_slot_param(0x3f);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f,iVar2);
  iVar2 = 6;
  FUN_06070474(0x28, 0x6);
  x012_cost_fill(10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x28);
  x012_ai_return_home(0x28,iVar2,a2_00,iVar1,in_pr);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(0x28,0x3e);
  x012_cost_fill(0x10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3e,0x28);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar2);
  iVar2 = 7;
  FUN_06070474(0x32, 0x7);
  x012_cost_fill(8,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(0x32,0x3e);
  x012_cost_fill(0x14,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  iVar2 = 0x3f;
  x012_unit_set_trigger_mask(0x32,0x3f);
  x012_cost_fill(10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_e19(0x32,0x80,a2_00,iVar1);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x28);
  x012_ai_return_home(0x28,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x28,0x32);
  x012_e36(0x28,4);
  x012_e19(0x28,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x28,4);
  x012_monster(7,0x1f,a2_00,iVar1,in_pr,unaff_r14,unaff_r13,unaff_r12);
  FUN_06070474(7,7);
  iVar2 = 7;
  FUN_06070474(0x1f, 0x7);
  x012_cost_fill(0x28,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x3d);
  iVar2 = 6;
  FUN_06070474(0x3d, 0x6);
  x012_cost_fill(10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3d,0x3e);
  x012_e19(0x3d,0x80,a2_00,iVar1);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0x3e,0x3d);
  x012_cost_fill(10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar2);
  x012_unit_set_trigger_mask(0x32,0x3e);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(7,0x32);
  x012_unit_set_trigger_mask(0x1f,0x32);
  x012_unit_set_trigger_mask(0x32,0x3f);
  iVar2 = 4;
  x012_e36(0x32,4);
  x012_unit_set_ai_mode(0x32,iVar2);
  iVar2 = 3;
  x012_e36(0x32,3);
  x012_unit_set_ai_mode(0x32,iVar2);
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_unit_set_trigger_mask(0x3f,0x32);
  iVar2 = 0xb;
  FUN_06070474(0x3f, 0xb);
  x012_cost_fill(0x14,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f,iVar2);
  iVar2 = 0x1f;
  x012_monster(7,0x1f,a2_00,iVar1,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  x012_unit_has_held_triggers(7);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x1f);
  x012_ai_return_home(0x1f,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x20,0x28);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x20);
  x012_ai_return_home(0x20,iVar2,a2_00,iVar1,in_pr);
  x012_e19(0x20,0x80,a2_00,iVar1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x28);
  x012_ai_return_home(0x28,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x28,0x20);
  x012_e36(0x28,4);
  x012_e19(0x28,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x28,4);
  iVar2 = 3;
  x012_e36(0x20,3);
  x012_unit_set_ai_mode(0x20,iVar2);
  x012_e36(0x20,3);
  x012_unit_set_trigger_mask(7,0x32);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(0x32,0x3e);
  x012_cost_fill(10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3e,0x32);
  x012_e36(0x3e,3);
  x012_e19(0x3e,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x3e,3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_e36(0x32,3);
  x012_e19(0x32,0x80,a2_00,iVar1);
  iVar2 = 3;
  x012_ai_trigger_param(0x32,3);
  x012_cost_fill(10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  FUN_06070474(0x28,0);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x28);
  x012_ai_return_home(0x28,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x28,0x3f);
  x012_e19(0x28,0x80,a2_00,iVar1);
  x012_e36(0x3f,3);
  x012_e19(0x3f,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x3f,3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x32,0x3f);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_e36(0x32,4);
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x32,4);
  iVar2 = 3;
  x012_e36(0x1f,3);
  x012_unit_set_ai_mode(0x1f,iVar2);
  x012_unit_set_trigger_mask(0x1f,0x32);
  x012_e19(0x1f,0x80,a2_00,iVar1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x32,0x1f);
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_e36(0x1f,3);
  x012_e19(0x1f,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x1f,3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_e36(0x1f,4);
  x012_e19(0x1f,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x1f,4);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x32);
  x012_ai_return_home(0x32,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x32,0x3f);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x3f,0x32);
  iVar2 = 3;
  x012_e36(0x32,3);
  x012_unit_set_ai_mode(0x32,iVar2);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar2,a2_00,iVar1,in_pr);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f,iVar2);
  x012_cost_fill(10,iVar2,a2_00,iVar1,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x32,0x1f);
  iVar2 = 3;
  x012_e36(0x32,3);
  x012_unit_set_ai_mode(0x32,iVar2);
  x012_e19(0x32,0x80,a2_00,iVar1);
  x012_unit_set_trigger_mask(0x3f,0x1f);
  x012_e36(0x3f,3);
  x012_e19(0x3f,0x80,a2_00,iVar1);
  x012_ai_trigger_param(0x3f,3);
  x012_unit_has_held_triggers(0x3f);
  iVar2 = 0x80;
  x012_e19(0x3f,0x80,a2_00,iVar1);
  x012_ai_return_home(0x3f,iVar2,a2_00,iVar1,in_pr);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar2,a2_00,iVar1,in_pr);
  x012_unit_set_trigger_mask(0x3d,7);
  x012_e19(0x3d,0x80,a2_00,iVar1);
  x012_unit_set_trigger_mask(7,0x3d);
  iVar2 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7,iVar2);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar2,a2_00,iVar1,in_pr);
  x012_unit_slot_param(0x3d);
  x012_e19(0x3d,0x80,a2_00,iVar1);
  x012_e36(0x32,3);
  x012_e36(0x20,3);
  x012_e36(0x28,3);
  x012_e36(0x1f,3);
  x012_e36(0x3e,3);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f,iVar2);
  f_0605F248(0);
  return;
}

ORIG(0x0605FDB0) void f_0605FDB0(void)
{
  int iVar1;
  dword dVar2;
  int in_r7;
  int iVar3;
  int unaff_r9;
  int unaff_r10;
  int a1;
  int unaff_r11;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  f_0605F15C();
  s1st_sound_cmd(0xf);
  x012_ai_strategy_item(0x32,0x10000000,0x10000000,in_r7,in_pr);
  x012_ai_strategy_item(0x2a,0x10000000,0x10000000,in_r7,in_pr);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9df;
  iVar3 = 0xe5;
  a1 = 0x80;
  x012_round_begin(0x40,0x80,0xe5);
  iVar1 = a1;
  x012_round_begin(0x40,0x80,0xe5);
  x012_path_xy(0x40,iVar1,iVar3,in_r7,in_pr);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x40);
  x012_ai_return_home(0x40,iVar1,iVar3,in_r7,in_pr);
  x012_ai_move_and_act
            (0x40,iVar1,iVar3,in_r7,in_pr,unaff_r14,unaff_r13,unaff_r12,unaff_r11,unaff_r10,unaff_r9
            );
  x012_cost_fill(0x1e,iVar1,iVar3,in_r7,in_pr,unaff_r14);
  iVar1 = 0x1f;
  x012_monster(7,0x1f,iVar3,in_r7,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(10,iVar1,iVar3,in_r7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(7,0x3f);
  x012_unit_set_trigger_mask(0x1f,0x3f);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  x012_unit_set_trigger_mask(0x3d,0x3f);
  iVar3 = 1;
  dVar2 = 0x5500000;
  iVar1 = -1;
  x012_ai_return_home_ex(0x3900000,-1,0x5500000,1,in_pr,unaff_r14);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x012_cost_fill(10,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  x012_occ_clear();
  x012_e36(0x3f,4);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3f,4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar1,dVar2,iVar3,in_pr);
  x012_e36(0x3d,4);
  x012_e19(0x3d,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3d,4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar1,dVar2,iVar3,in_pr);
  x012_e36(0x3f,4);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3f,4);
  iVar1 = 0x1f;
  x012_monster(7,0x1f,dVar2,iVar3,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(10,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(7,0x3f);
  x012_unit_set_trigger_mask(0x1f,0x3f);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_e36(0x3e,3);
  x012_e19(0x3e,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3e,3);
  FUN_06070474(0x28,0);
  x012_unit_set_trigger_mask(0x28,0x3f);
  x002_flag_set(0x302);
  x012_unit_has_held_triggers(0x28);
  iVar1 = a1;
  x012_e19(0x28,0x80,dVar2,iVar3);
  x012_ai_return_home(0x28,iVar1,dVar2,iVar3,in_pr);
  x012_unit_has_held_triggers(7);
  x012_unit_has_held_triggers(0x1f);
  x012_unit_has_held_triggers(0x20);
  x012_unit_has_held_triggers(0x3e);
  x012_unit_has_held_triggers(0x3d);
  x012_ai_strategy_magic(0x3f,1,dVar2,iVar3,in_pr,unaff_r14);
  f_060609A0();
  iVar1 = 5;
  x012_e36(0x3f,5);
  x012_unit_set_ai_mode(0x3f,iVar1);
  x012_e36(0x3f,1);
  iVar1 = 0x2000;
  x012_unit_slot_param(0x3f);
  x012_cost_fill(10,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  iVar1 = 0x6000;
  x012_unit_slot_param(0x3f);
  x012_cost_fill(10,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  iVar1 = -0x4000;
  x012_unit_slot_param(0x3f);
  x012_cost_fill(10,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x3f);
  x012_cost_fill(10,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_cell_taken(0x960000,0x32,dVar2,iVar3);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x3f00000,0x5500000,iVar3,in_pr);
  x012_unit_slot_flags(0x3f);
  x012_e36(0x3f,1);
  dVar2 = 0x5100000;
  iVar3 = 1;
  iVar1 = -1;
  x012_ai_return_home_ex(0x3f00000,-1,0x5100000,1,in_pr,unaff_r14);
  x012_occ_clear();
  x012_cost_fill(10,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  iVar1 = 0x28;
  x012_monster(0x3e,0x28,dVar2,iVar3,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(10,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  x012_unit_set_trigger_mask(0x28,0x3f);
  x012_e19(0x3e,0x80,dVar2,iVar3);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar1,dVar2,iVar3,in_pr);
  iVar1 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f,iVar1);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x28);
  x012_ai_return_home(0x28,iVar1,dVar2,iVar3,in_pr);
  x012_e19(0x28,0x80,dVar2,iVar3);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar1,dVar2,iVar3,in_pr);
  x012_e36(0x3f,4);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3f,4);
  x012_e36(0x3e,4);
  x012_e19(0x3e,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3e,4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar1,dVar2,iVar3,in_pr);
  x012_cost_fill(5,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  iVar1 = 0x1f;
  x012_monster(7,0x1f,dVar2,iVar3,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(5,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x28,0x3e);
  x012_cost_fill(5,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  x012_unit_has_held_triggers(0x28);
  x012_unit_has_held_triggers(7);
  x012_unit_has_held_triggers(0x1f);
  FUN_06070474(7,7);
  FUN_06070474(0x1f,7);
  iVar1 = 7;
  FUN_06070474(0x28, 0x7);
  x012_cost_fill(0x14,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3e,0x28);
  x012_e36(0x3e,4);
  x012_e19(0x3e,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3e,4);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  x012_e36(0x3e,4);
  x012_e19(0x3e,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3e,4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x28);
  x012_ai_return_home(0x28,iVar1,dVar2,iVar3,in_pr);
  x012_unit_set_trigger_mask(0x28,0x3f);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar1,dVar2,iVar3,in_pr);
  x012_cost_fill(10,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_e36(0x3d,4);
  x012_e19(0x3d,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3d,4);
  iVar1 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f,iVar1);
  x012_unit_slot_param(0x3f);
  x012_unit_has_held_triggers(0x3f);
  iVar1 = a1;
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_ai_return_home(0x3f,iVar1,dVar2,iVar3,in_pr);
  x012_cost_fill(0x1e,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x20);
  x012_ai_return_home(0x20,iVar1,dVar2,iVar3,in_pr);
  x012_e36(0x20,4);
  x012_e19(0x20,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x20,4);
  iVar1 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f,iVar1);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar1,dVar2,iVar3,in_pr);
  iVar1 = 0x20;
  x012_monster(0x3d,0x20,dVar2,iVar3,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(0x14,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x3d,0x3f);
  x012_unit_set_trigger_mask(0x20,0x3f);
  x012_e19(0x3d,0x80,dVar2,iVar3);
  x012_unit_set_trigger_mask(0x3f,0x20);
  iVar1 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f,iVar1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20);
  x012_ai_return_home(0x20,iVar1,dVar2,iVar3,in_pr);
  x012_e36(0x20,4);
  x012_e19(0x20,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x20,4);
  iVar1 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f,iVar1);
  iVar1 = 0x1f;
  x012_monster(7,0x1f,dVar2,iVar3,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(0x14,iVar1,dVar2,iVar3,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(7,0x3f);
  x012_unit_set_trigger_mask(0x1f,0x3f);
  x012_unit_has_held_triggers(0x3f);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_ai_return_home(0x3f,a1,dVar2,iVar3,in_pr);
  x012_e36(0x1f,3);
  x012_e19(0x1f,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x1f,3);
  FUN_06070474(0x3f,8);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar1,dVar2,iVar3,in_pr);
  x012_e36(0x3d,3);
  x012_e19(0x3d,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3d,3);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar1,dVar2,iVar3,in_pr);
  x012_e36(0x3f,4);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3f,4);
  x012_e36(0x1f,4);
  x012_e19(0x1f,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x1f,4);
  x012_e36(0x3f,4);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3f,4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3f);
  x012_ai_return_home(0x3f,iVar1,dVar2,iVar3,in_pr);
  x012_e36(0x3f,3);
  x012_e19(0x3f,0x80,dVar2,iVar3);
  x012_ai_trigger_param(0x3f,3);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar1,dVar2,iVar3,in_pr);
  x012_unit_set_trigger_mask(0x3d,7);
  x012_e19(0x3d,0x80,dVar2,iVar3);
  x012_unit_set_trigger_mask(7,0x3d);
  iVar1 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7,iVar1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar1,dVar2,iVar3,in_pr);
  x012_unit_slot_param(0x3d);
  x012_e19(0x3d,0x80,dVar2,iVar3);
  x012_e36(0x20,3);
  x012_e36(0x28,3);
  x012_e36(0x1f,3);
  x012_e36(0x3e,3);
  iVar1 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f,iVar1);
  f_0605F248(1);
  return;
}

ORIG(0x0606042C) void f_0606042C(void)
{
  int iVar1;
  int in_r7;
  int a2;
  int unaff_r9;
  int unaff_r10;
  int a1;
  int unaff_r11;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  f_0605F15C();
  x012_ai_strategy_item(0x32,0x10000000,0x10000000,in_r7,in_pr);
  x012_ai_strategy_item(0x3f,0x10000000,0x10000000,in_r7,in_pr);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9fd;
  a2 = 0xe5;
  a1 = 0x80;
  x012_round_begin(0x40,0x80,0xe5);
  x012_round_begin(0x40,0x80,0xe5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x40);
  x012_ai_return_home(0x40,iVar1,a2,in_r7,in_pr);
  x012_ai_move_and_act
            (0x40,iVar1,a2,in_r7,in_pr,unaff_r14,unaff_r13,unaff_r12,unaff_r11,unaff_r10,unaff_r9);
  x012_cost_fill(0x1e,iVar1,a2,in_r7,in_pr,unaff_r14);
  iVar1 = 1;
  x012_ai_strategy_magic(0x2a,1,a2,in_r7,in_pr,unaff_r14);
  x012_cost_fill(0x14,iVar1,a2,in_r7,in_pr,unaff_r14);
  x012_occ_clear();
  x012_cost_fill(0x1e,iVar1,a2,in_r7,in_pr,unaff_r14);
  x012_unit_slot_param(0x2a);
  x012_unit_has_held_triggers(0x2a);
  iVar1 = a1;
  x012_e19(0x2a,0x80,a2,in_r7);
  x012_ai_return_home(0x2a,iVar1,a2,in_r7,in_pr);
  x012_unit_set_trigger_mask(0x28,0x2a);
  x012_e36(0x28,3);
  x012_e19(0x28,0x80,a2,in_r7);
  x012_ai_trigger_param(0x28,3);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3e);
  x012_ai_return_home(0x3e,iVar1,a2,in_r7,in_pr);
  x012_unit_set_trigger_mask(0x3e,0x2a);
  x012_unit_set_trigger_mask(7,0x2a);
  x012_unit_set_trigger_mask(0x1f,0x2a);
  iVar1 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e,iVar1);
  x012_e36(0x3e,4);
  x012_e19(0x3e,0x80,a2,in_r7);
  x012_ai_trigger_param(0x3e,4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar1,a2,in_r7,in_pr);
  x012_unit_set_trigger_mask(0x2a,0x3e);
  x012_unit_set_trigger_mask(0x3d,0x3e);
  x012_e36(0x3d,4);
  x012_e19(0x3d,0x80,a2,in_r7);
  x012_ai_trigger_param(0x3d,4);
  iVar1 = 0x2d;
  x012_cell_taken(0xc80000,0x2d,a2,in_r7);
  x012_cost_fill(0x32,iVar1,a2,in_r7,in_pr,unaff_r14);
  x012_e36(0x3d,3);
  x012_e19(0x3d,0x80,a2,in_r7);
  x012_ai_trigger_param(0x3d,3);
  x012_e36(0x2a,3);
  x012_e19(0x2a,0x80,a2,in_r7);
  x012_ai_trigger_param(0x2a,3);
  x012_e36(0x20,3);
  x012_e19(0x20,0x80,a2,in_r7);
  x012_ai_trigger_param(0x20,3);
  iVar1 = 3;
  x012_e36(0x1f,3);
  x012_unit_set_ai_mode(0x1f,iVar1);
  x012_unit_set_trigger_mask(0x1f,0x3e);
  x012_e19(0x1f,0x80,a2,in_r7);
  iVar1 = 7;
  FUN_06070474(0x3e, 0x7);
  x012_cost_fill(10,iVar1,a2,in_r7,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x1f,3);
  x012_unit_set_ai_mode(0x1f,iVar1);
  x012_e19(0x1f,0x80,a2,in_r7);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar1);
  x012_unit_has_held_triggers(0x3d);
  x012_e19(0x3d,0x80,a2,in_r7);
  x012_ai_return_home(0x3d,a1,a2,in_r7,in_pr);
  x012_e36(0x3e,3);
  x012_e19(0x3e,0x80,a2,in_r7);
  x012_ai_trigger_param(0x3e,3);
  iVar1 = 0x1f;
  x012_monster(7,0x1f,a2,in_r7,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(0x14,iVar1,a2,in_r7,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(7,0x3e);
  x012_unit_set_trigger_mask(0x1f,0x3e);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar1);
  x012_e19(0x3e,0x80,a2,in_r7);
  x012_e36(7,3);
  x012_e36(0x2a,3);
  x012_e36(0x20,3);
  x012_e36(0x28,3);
  iVar1 = 3;
  x012_e36(0x1f,3);
  x012_unit_set_ai_mode(0x1f,iVar1);
  x012_monster(0x3d,7,a2,in_r7,in_pr,unaff_r14,unaff_r13,unaff_r12);
  iVar1 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7,iVar1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar1,a2,in_r7,in_pr);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d);
  x012_ai_return_home(0x3d,iVar1,a2,in_r7,in_pr);
  x012_unit_slot_param(0x3d);
  x012_e19(0x3d,0x80,a2,in_r7);
  x012_e36(7,3);
  x012_e36(0x2a,3);
  x012_e36(0x20,3);
  x012_e36(0x28,3);
  x012_e36(0x1f,3);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar1);
  f_0605F248(2);
  return;
}

ORIG(0x06060A70) void f_06060A70(void)
{
  u32 pipe_frame[28];   /* the stack locals at Ghidra's offsets */
  int a1;
  dword a2;
  undefined2 *a3;
  
  f_060630E8(&(*(u8 *)((u8 *)pipe_frame + 0x0)),0x6060a10,8);
  a3 = (*(s16 *volatile *)0x0603CA80);
  a2 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x012_battle_tables_mask();
  x012_ai_strategy_magic(0x40,0,a2,(int)a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  a1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e,a1,a2,(int)a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  f_06062714();
  f_06060740();
  f_060608E0();
  x012_cost_fill(10,a1,a2,(int)a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
  return;
}

ORIG(0x06060CA4) void f_06060CA4(void)
{
  int iVar1;
  dword a2;
  int in_r7;
  dword dVar2;
  dword a1;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0xc46);
  if (iVar1 == 0) {
    iVar1 = 0x34;
  }
  else {
    iVar1 = 0x20;
  }
  s1st_sound_cmd(iVar1);
  s1st_wait_frames(2);
  x012_unit_path_to_partial(7,0x40000,0x20000,in_r7,in_pr,unaff_r14);
  a2 = 0x5e00000;
  a1 = 0x4200000;
  x012_ai_strategy_item(0x3e,0x4200000,0x5e00000,in_r7,in_pr);
  dVar2 = 0x6063168;
  x012_path_dirs(0x3e,0x6063168,a2,in_r7,in_pr,unaff_r14);
  x012_path_dirs(7,0x6063168,a2,in_r7,in_pr,unaff_r14);
  x012_ai_return_home(7,dVar2,a2,in_r7,in_pr);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_path_dirs(7,0x6063134,a2,in_r7,in_pr,unaff_r14);
  x012_e36(7,2);
  dVar2 = 0x5a00000;
  x012_AI(7,0x4200000,0x5a00000,in_r7,in_pr);
  x012_ai_return_home(7,a1,dVar2,in_r7,in_pr);
  x012_path_dirs(0x3e,0x6063134,dVar2,in_r7,in_pr,unaff_r14);
  x012_e36(0x3e,2);
  dVar2 = 0x5c00000;
  x012_AI(0x3e,0x4200000,0x5c00000,in_r7,in_pr);
  x012_unit_slot_flags(0x3e);
  iVar1 = 1;
  x012_e36(0x3e,1);
  x012_ai_return_home(0x3e,iVar1,dVar2,in_r7,in_pr);
  FUN_060703e4(0x3e,7,0x6063820);
  x012_e36(7,2);
  x012_AI(7,0x3d00000,0x5a00000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x3d00000,0x5a00000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x3d00000,0x5f00000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  iVar1 = x002_flag_test(0xc46);
  if (iVar1 == 0) {
    f_06060B1C();
  }
  x012_e36(7,2);
  x012_AI(7,0x3d00000,0x6900000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x4300000,0x6d00000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x06060E88) void f_06060E88(void)
{
  dword dVar1;
  int in_r7;
  int unaff_r13;
  int in_pr;
  
  x012_unit_path_to_partial(7,0x40000,0x20000,in_r7,in_pr,unaff_r13);
  x012_ai_strategy_item(0x3e,0x3d00000,0x6500000,in_r7,in_pr);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  FUN_060703e4(0x3e,7,0x6063820);
  x012_e36(7,2);
  x012_AI(7,0x3d00000,0x5900000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x4200000,0x5900000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  dVar1 = 0x5c00000;
  x012_AI(7,0x4200000,0x5c00000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_path_dirs(7,0x6063168,dVar1,in_r7,in_pr,unaff_r13);
  x012_e36(7,2);
  dVar1 = 0x5e00000;
  x012_AI(7,0x4200000,0x5e00000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_path_dirs(0x3e,0x6063168,dVar1,in_r7,in_pr,unaff_r13);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

