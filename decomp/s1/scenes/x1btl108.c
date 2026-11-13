/* X1BTL108.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_print_hex ((s32 (*)())FN1ST(0x0600D2B4))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E784 ((s32 (*)())FN(0x0605E784))
#define f_06060630 ((s32 (*)())FN(0x06060630))
#define f_060606B0 ((s32 (*)())FN(0x060606B0))
#define f_06060828 ((s32 (*)())FN(0x06060828))
#define f_060608C0 ((s32 (*)())FN(0x060608C0))
#define f_06060D24 ((s32 (*)())FN(0x06060D24))
#define f_06060D98 ((s32 (*)())FN(0x06060D98))
#define f_06060F10 ((s32 (*)())FN(0x06060F10))
void f_0605E258(void);
void f_0605E278(void);
void f_0605E2A8(void);
void f_0605E2E8(void);
void f_0605E318(void);
void f_0605E358(void);
void f_0605E388(void);
void f_0605E3A8(void);
void f_0605E3C8(void);
void f_0605E410(void);
void f_0605E478(void);
void f_0605E4E0(void);
void f_0605E54C(void);
void f_0605E5B0(void);
void f_0605E604(void);
int f_0605E654(void);
int f_0605E694(void);
int f_0605E6C4(void);
int f_0605E6F4(void);
int f_0605E724(void);
int f_0605E754(void);
void f_0605EA30(void);
undefined4 f_0605EE50(void);
bool f_0605EF0C(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_0605F1BC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F4AC(void);
undefined4 f_0605F4E8(void);
undefined4 f_0605F5E0(int param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F704(void);
undefined4 f_0605F74C(void);
void f_0605F780(void);
void f_0605FAE4(void);

ORIG(0x0605E258) void f_0605E258(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060D98(0,0,0x20,9,0x22);
  return;
}

ORIG(0x0605E278) void f_0605E278(void)
{
  undefined4 uVar1;
  
  f_06060D98(0,10,0x20,0x10,0x22);
  uVar1 = f_06060D24(0x60618c6);
  return;
}

ORIG(0x0605E2A8) void f_0605E2A8(void)
{
  f_06060D98(0,0x16,0x1a,0x23,0x1c);
  f_06060D98(10,0,0x20,3,0x22);
  f_06060D24(0x6061962);
  return;
}

ORIG(0x0605E2E8) void f_0605E2E8(void)
{
  f_06060D98(0,0x24,0x1a,0x2a,0x1c);
  f_06060D98(10,4,0x20,9,0x22);
  return;
}

ORIG(0x0605E318) void f_0605E318(void)
{
  f_06060D98(0,0x2b,0x1a,0x31,0x1c);
  f_06060D98(10,10,0x20,0x10,0x22);
  f_06060D24(0x606197a);
  return;
}

ORIG(0x0605E358) void f_0605E358(void)
{
  undefined4 uVar1;
  
  f_06060D98(0,0x31,0x1a,0x38,0x1c);
  uVar1 = f_06060D24(0x606198c);
  return;
}

ORIG(0x0605E388) void f_0605E388(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060D98(0,0x3e,0x20,0x3e,0x22);
  return;
}

ORIG(0x0605E3A8) void f_0605E3A8(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060D98(0,0x31,0x20,0x3e,0x22);
  return;
}

ORIG(0x0605E3C8) void f_0605E3C8(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    uVar2 = f_06060D24(0x6061a58);
    return;
  }
  uVar2 = f_06060D98(0,0x23,0x20,0x30,0x22);
  return;
}

ORIG(0x0605E410) void f_0605E410(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    f_06060D24(0x6061afa);
    f_06060D98(0,0x25,0x26,0x2a,0x28);
  }
  else {
    f_06060D98(0,0x15,0x20,0x22,0x22);
    f_06060D98(10,0x38,0x20,0x3e,0x22);
  }
  return;
}

ORIG(0x0605E478) void f_0605E478(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    f_06060D24(0x6061b06);
    f_06060D98(10,0x3e,0x20,0x3e,0x22);
  }
  else {
    f_06060D98(0,7,0x20,0x14,0x22);
    f_06060D98(10,0x2a,0x20,0x37,0x22);
  }
  return;
}

ORIG(0x0605E4E0) void f_0605E4E0(void)
{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    f_06060D24(0x6061bae);
    f_06060D98(0,0x19,0x20,0x1e,0x22);
    uVar3 = 0x3e;
    uVar2 = 0x38;
  }
  else {
    f_06060D98(0,0,0x20,6,0x22);
    uVar3 = 0x29;
    uVar2 = 0x1c;
  }
  f_06060D98(10,uVar2,0x20,uVar3,0x22);
  return;
}

ORIG(0x0605E54C) void f_0605E54C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    f_06060D24(0x6061bba);
    f_06060D98(0,0x12,0x20,0x1a,0x22);
    f_06060D98(10,0x31,0x20,0x37,0x22);
  }
  else {
    f_06060D98(10,0xe,0x20,0x1b,0x22);
  }
  return;
}

ORIG(0x0605E5B0) void f_0605E5B0(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    f_06060D98(0,0xb,0x20,0x11,0x22);
    uVar2 = f_06060D24(0x6061bc6);
  }
  else {
    uVar2 = f_06060D98(10,0,0x20,0xd,0x22);
  }
  return;
}

ORIG(0x0605E604) void f_0605E604(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    f_06060D98(0,4,0x20,10,0x22);
    f_06060D98(10,0x25,0x26,0x2a,0x28);
    f_06060D24(0x6061c68);
  }
  return;
}

ORIG(0x0605E654) int f_0605E654(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    f_06060D98(0,0,0x20,3,0x22);
    iVar1 = f_06060D24(0x6061c74);
  }
  return iVar1;
}

ORIG(0x0605E694) int f_0605E694(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    iVar1 = f_06060D98(10,0x19,0x20,0x1f,0x22);
  }
  return iVar1;
}

ORIG(0x0605E6C4) int f_0605E6C4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    iVar1 = f_06060D98(10,0x12,0x20,0x18,0x22);
  }
  return iVar1;
}

ORIG(0x0605E6F4) int f_0605E6F4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    iVar1 = f_06060D98(10,0xb,0x20,0x11,0x22);
  }
  return iVar1;
}

ORIG(0x0605E724) int f_0605E724(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    iVar1 = f_06060D98(10,4,0x20,10,0x22);
  }
  return iVar1;
}

ORIG(0x0605E754) int f_0605E754(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 1) {
    iVar1 = f_06060D98(10,0,0x20,3,0x22);
  }
  return iVar1;
}

ORIG(0x0605EA30) void f_0605EA30(void)
{
  word wVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 uVar7;
  undefined1 *puVar8;
  int iVar9;
  dword dVar10;
  dword a1;
  int iVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  int in_pr;
  int in_stack_ffffffdc;
  
  uVar5 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 2;
  iVar14 = (int)(short)uVar5;
  iVar3 = x002_flag_test(0x2a0);
  if (iVar3 == 1) {
    uVar6 = 0xe;
  }
  else {
    uVar6 = 8;
  }
  if (uVar5 <= uVar6) {
    iVar3 = x002_flag_test(0x2a0);
    if (iVar3 == 1) {
      iVar3 = iVar14 * 4;
      (*(volatile u8 *)0x0606404B) = (byte)*(undefined2 *)(iVar3 + 0x606169c);
      (*(volatile u8 *)0x0606404D) = (byte)*(undefined2 *)(((u8 *)0x0606169E) + iVar3);
      puVar8 = (undefined1 *)0x606404c;
      uVar7 = (undefined1)*(undefined2 *)(iVar14 * 2 + 0x60617f0);
    }
    else {
      if (10 < iVar14) {
        return;
      }
      (*(volatile u8 *)0x0606404B) = 0;
      (*(volatile u8 *)0x0606404C) = 0;
      puVar8 = (undefined1 *)0x606404d;
      uVar7 = 2;
      iVar3 = iVar14;
    }
    *puVar8 = uVar7;
    dVar10 = 0x10000;
    x012_ai_follow_order(0x100000,0x10000,iVar3);
    s1st_sound_cmd(0x238);
    x012_cost_fill(0x30,dVar10,iVar3);
    iVar3 = f_06060828(0x4005);
    iVar9 = *(int *)(iVar3 + 0xc);
    if (iVar9 < 0) {
      iVar9 = iVar9 + 0xffff;
    }
    iVar11 = *(int *)(iVar3 + 0x14);
    iVar9 = (int)(short)((uint)iVar9 >> 0x10);
    if (iVar11 < 0) {
      iVar11 = iVar11 + 0xffff;
    }
    if (iVar9 < 0xe0) {
      iVar9 = 0xe0;
    }
    iVar12 = (int)(short)((uint)iVar11 >> 0x10) << 0x10;
    iVar11 = -1;
    x012_ai_return_home_ex(iVar9 << 0x10,-1,iVar12,0,in_stack_ffffffdc,in_pr);
    if (iVar9 < 0xe0) {
      wVar1 = 0x5000;
    }
    else {
      wVar1 = 0xd000;
    }
    (*(s16 *volatile *)0x0603CA80)[1] = *(short *)(iVar3 + 8) + wVar1;
    dVar10 = 0x603ca80;
    sVar2 = *(*(s16 *volatile *)0x0603CA80);
    *(*(s16 *volatile *)0x0603CA80) = sVar2 + 0x888U;
    *(*(u16 *volatile *)0x0603CA20) = sVar2 + 0x888U;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_cost_fill(0x10,iVar11,iVar12,0x603ca80,in_stack_ffffffdc,in_pr);
    iVar3 = 0;
    s1st_sound_cmd(0x23b);
    x012_cost_fill(0x1c,iVar11,iVar12,dVar10,in_stack_ffffffdc,in_pr);
    do {
      a1 = 0x6060f80;
      f_060608C0(iVar3 + 0x4005, 0x6060f80);
      x012_cost_fill(4,a1,iVar12,dVar10,in_stack_ffffffdc,in_pr);
      iVar3 = iVar3 + 1;
    } while (iVar3 < 5);
    x012_cost_fill(0x28,a1,iVar12,dVar10,in_stack_ffffffdc,in_pr);
    iVar3 = 0x80;
    dVar10 = 0xffd30000;
    iVar9 = 0;
    x012_occ_get(0xfff40000,0xffd30000, 0x80, 0x0);
    s1st_sound_cmd(0x22b);
    uVar13 = (uint)(*(volatile u8 *)0x0606404D);
    if (uVar13 != 0) {
      do {
        iVar12 = 0;
        iVar11 = 0x4005;
        do {
          iVar4 = x002_flag_test(0x2a0);
          if (iVar4 == 1) {
            dVar10 = *(dword *)((((*(volatile u8 *)0x0606404B) + 4) - iVar12) * 4 + 0x6061640);
          }
          else {
            dVar10 = 0x60614c8;
          }
          f_060608C0(iVar11,dVar10);
          iVar12 = iVar12 + 1;
          iVar11 = iVar11 + 1;
        } while (iVar12 < 5);
        (*(volatile u8 *)0x0606404B) = (*(volatile u8 *)0x0606404B) + 1;
        iVar11 = x002_flag_test(0x2a0);
        if (iVar11 == 1) {
          f_060608C0(0x55,*(undefined4 *)((uint)(*(volatile u8 *)0x0606404C) * 4 + 0x60617a4));
          f_060608C0(0x54,(&(*(u8 *volatile *)0x060617A0))[(*(volatile u8 *)0x0606404C)]);
          f_060608C0(0x53,(&(*(u8 *volatile *)0x0606179C))[(*(volatile u8 *)0x0606404C)]);
          dVar10 = *(dword *)((uint)(*(volatile u8 *)0x0606404C) * 4 + 0x6061798);
          f_060608C0(0x56,dVar10);
        }
        (*(volatile u8 *)0x0606404C) = (*(volatile u8 *)0x0606404C) + 1;
        if (uVar13 == 1) {
          iVar11 = 0x6e;
        }
        else {
          iVar11 = 0x70;
        }
        uVar13 = uVar13 - 1;
        x012_cost_fill(iVar11,dVar10,iVar3,iVar9,in_stack_ffffffdc,in_pr);
      } while (0 < (int)uVar13);
    }
    iVar11 = 0;
    s1st_sound_cmd(0xfb);
    s1st_sound_cmd(0x23a);
    x012_cost_fill(2,dVar10,iVar3,iVar9,in_stack_ffffffdc,in_pr);
    do {
      dVar10 = 0x6060f80;
      f_060608C0(iVar11 + 0x4005, 0x6060f80);
      x012_cost_fill(2,dVar10,iVar3,iVar9,in_stack_ffffffdc,in_pr);
      iVar11 = iVar11 + 1;
    } while (iVar11 < 5);
    x012_cost_fill(0x30,dVar10,iVar3,iVar9,in_stack_ffffffdc,in_pr);
    (**(code **)(iVar14 * 4 + 0x6061d1c))();
    iVar3 = x002_flag_set(0x2a2);
  }
  return;
}

ORIG(0x0605EE50) undefined4 f_0605EE50(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x455);
  if (iVar1 == 0) {
    x007_map_reset();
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

ORIG(0x0605EF0C) bool f_0605EF0C(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int a0;
  int iVar1;
  int iVar2;
  int iVar3;
  int unaff_r14;
  int in_pr;
  
  a0 = x012_find_boss(*(u8 *)((*(volatile u32 *)0x0602A054) + 0x102));
  iVar1 = x002_flag_test(0x283);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x99a;
    x012_cost_fill(10,param_2,param_3,param_4);
    iVar1 = 0x80;
    x012_e19(0x3c,0x80,param_3,param_4);
    x012_cost_fill(10,iVar1,param_3,param_4);
    x002_flag_set(0x283);
    x002_cutscene_end();
  }
  iVar1 = x002_flag_test(0x282);
  iVar2 = x002_flag_test(0x114);
  if (iVar2 == 1) {
    iVar2 = x002_flag_test(0x2a3);
    if ((iVar2 == 0) && (iVar2 = x002_flag_test(0x2a4), iVar2 == 0)) {
      x002_cutscene_begin();
      f_0605E784();
      f_0605EA30();
      x002_cutscene_end();
    }
  }
  else {
    x002_flag_clear(0x2a3);
    x002_flag_clear(0x2a4);
  }
  iVar2 = x002_flag_test(0x45c);
  if ((iVar2 == 0) && (iVar2 = f_0605F704(), iVar2 == 1)) {
    iVar2 = x002_get_unit_record(a0);
    if (0 < *(short *)(iVar2 + 0x82)) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x985;
      iVar2 = 1;
      x012_ai_strategy_magic(a0,1,param_3,param_4);
      x012_occ_clear();
      x012_cost_fill(0x20,iVar2,param_3,param_4);
      iVar2 = 3;
      x012_unit_has_held_triggers(a0, 0x3);
      x012_cost_fill(10,iVar2,param_3,param_4);
      iVar3 = 0x80;
      iVar2 = iVar3;
      x012_e19(a0,0x80,param_3,param_4);
      x012_cost_fill(10,iVar2,param_3,param_4);
      iVar2 = iVar3;
      x012_e19(0x14,0x80,param_3,param_4);
      x012_cost_fill(10,iVar2,param_3,param_4);
      x012_e19(0x3c,0x80,param_3,param_4);
      x012_cost_fill(10,iVar3,param_3,param_4);
      x002_cutscene_end();
    }
    x002_flag_set(0x45c);
  }
  iVar2 = x002_flag_test(0x281);
  if (((iVar2 == 0) && (iVar2 = x002_get_unit_record(a0), 0 < *(short *)(iVar2 + 0x82))) &&
     (iVar2 = x002_flag_test(0x202), iVar2 == 1)) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x989;
    iVar2 = 1;
    x012_ai_strategy_magic(a0,1,param_3,param_4);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
    x012_occ_clear();
    x012_cost_fill(0x20,iVar2,param_3,param_4);
    iVar2 = 2;
    x012_unit_has_held_triggers(a0, 0x2);
    x012_cost_fill(10,iVar2,param_3,param_4);
    iVar3 = 0x80;
    iVar2 = iVar3;
    x012_e19(a0,0x80,param_3,param_4);
    x012_cost_fill(10,iVar2,param_3,param_4);
    iVar2 = 0x5000;
    x012_unit_slot_param(a0,0x5000);
    x012_cost_fill(10,iVar2,param_3,param_4);
    iVar2 = iVar3;
    x012_e19(a0,0x80,param_3,param_4);
    x012_cost_fill(10,iVar2,param_3,param_4);
    iVar2 = iVar3;
    x012_e19(0x14,0x80,param_3,param_4);
    x012_cost_fill(10,iVar2,param_3,param_4);
    iVar2 = 2;
    x012_unit_has_held_triggers(a0, 0x2);
    x012_cost_fill(10,iVar2,param_3,param_4);
    iVar2 = iVar3;
    x012_e19(a0,0x80,param_3,param_4);
    x012_cost_fill(10,iVar2,param_3,param_4);
    iVar2 = iVar3;
    x012_e19(0x14,0x80,param_3,param_4);
    x012_cost_fill(10,iVar2,param_3,param_4);
    iVar2 = 2;
    x012_unit_has_held_triggers(a0, 0x2);
    x012_cost_fill(10,iVar2,param_3,param_4);
    x012_e19(a0,0x80,param_3,param_4);
    x012_cost_fill(10,iVar3,param_3,param_4);
    x002_flag_set(0x281);
    x002_cutscene_end();
  }
  return iVar1 == 1;
}

ORIG(0x0605F1BC) undefined4 f_0605F1BC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint a0;
  char cVar4;
  u8 *pbVar5;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    cVar4 = *(char *)((*(volatile u32 *)0x0602A054) + 0x101);
    if (cVar4 == '\x04') {
      cVar4 = *(char *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar1 = x012_find_boss(*(u8 *)((*(volatile u32 *)0x0602A054) + 0x102));  /* the game state's group (11 Nov
                                                            * 2026: read through pbVar5, never set) */
    iVar2 = x002_get_unit_record(iVar1);
    if ((*(short *)(iVar2 + 0x82) < 1) && (*(char *)(iVar2 + 0x99) != '\0')) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x995;
      iVar2 = 1;
      x012_unit_has_held_triggers(iVar1, 0x1);
      x012_cost_fill(5,iVar2,param_3,param_4);
      iVar2 = 1;
      x012_unit_has_held_triggers(iVar1, 0x1);
      x012_cost_fill(5,iVar2,param_3,param_4);
      a0 = 0x80;
      uVar3 = a0;
      x012_e19(iVar1,0x80,param_3,param_4);
      x012_cost_fill(10,uVar3,param_3,param_4);
      iVar2 = -0x8000;
      x012_unit_slot_param(iVar1,-0x8000);
      x012_cost_fill(10,iVar2,param_3,param_4);
      iVar2 = 1;
      x012_unit_has_held_triggers(iVar1, 0x1);
      x012_cost_fill(5,iVar2,param_3,param_4);
      iVar2 = 1;
      x012_unit_has_held_triggers(iVar1, 0x1);
      x012_cost_fill(5,iVar2,param_3,param_4);
      uVar3 = a0;
      x012_e19(iVar1,0x80,param_3,param_4);
      x012_cost_fill(10,uVar3,param_3,param_4);
      s1st_sound_cmd(0x246);
      x002_cutscene_end();
      (*(volatile u32 *)0x060640C8) = iVar1;
      do {
        if (4 < (a0 - 0x92 & 0xffff)) {
          iVar1 = x002_get_unit_record(a0);
          if (((*(char *)(iVar1 + 0x98) == '\x04') || (*(char *)(iVar1 + 0x98) == cVar4)) &&
             (0 < *(short *)(iVar1 + 0x82))) {
            *(short *)(iVar1 + 0x82) = 0;
          }
        }
        a0 = a0 + 1 & 0xffff;
      } while (a0 < 0xbc);
      x002_flag_set(0x282);
    }
  }
  iVar1 = x002_get_unit_record(0x92);
  if ((*(short *)(iVar1 + 0x82) < 1) &&
     (iVar1 = x002_get_unit_record(0x92), *(char *)(iVar1 + 0x99) != '\0')) {
    x002_flag_set(0x423);
  }
  iVar1 = x002_get_unit_record(0x94);
  if ((*(short *)(iVar1 + 0x82) < 1) &&
     (iVar1 = x002_get_unit_record(0x94), *(char *)(iVar1 + 0x99) != '\0')) {
    x002_flag_set(0x424);
  }
  iVar1 = x002_get_unit_record(0x93);
  if ((*(short *)(iVar1 + 0x82) < 1) &&
     (iVar1 = x002_get_unit_record(0x93), *(char *)(iVar1 + 0x99) != '\0')) {
    x002_flag_set(0x425);
  }
  iVar1 = x002_get_unit_record(0x95);
  if ((*(short *)(iVar1 + 0x82) < 1) &&
     (iVar1 = x002_get_unit_record(0x95), *(char *)(iVar1 + 0x99) != '\0')) {
    x002_flag_set(0x426);
  }
  iVar1 = x002_get_unit_record(0x96);
  if ((*(short *)(iVar1 + 0x82) < 1) &&
     (iVar1 = x002_get_unit_record(0x96), *(char *)(iVar1 + 0x99) != '\0')) {
    x002_flag_set(0x427);
  }
  s1st_debug_print(0x605f1ac,0,10);
  s1st_debug_print_dec
            ((int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c),0,0xb);
  return 0;
}

ORIG(0x0605F4AC) undefined4 f_0605F4AC(void)
{
  x002_flag_clear(0x423);
  x002_flag_clear(0x424);
  x002_flag_clear(0x425);
  x002_flag_clear(0x426);
  x002_flag_clear(0x427);
  return 0;
}

ORIG(0x0605F4E8) undefined4 f_0605F4E8(void)
{
  x002_flag_clear(0x423);
  x002_flag_clear(0x424);
  x002_flag_clear(0x425);
  x002_flag_clear(0x426);
  x002_flag_clear(0x427);
  return 0;
}

ORIG(0x0605F5E0) undefined4 f_0605F5E0(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  iVar1 = x002_get_unit_record((int)(short)param_1);
  if ((iVar1 != 0) &&
     (*(char *)((uint)*(byte *)(iVar1 + 0x7e) * 0x80 + (uint)*(byte *)(iVar1 + 0x7c) * 2 + 0x60b6001
               ) == '\n')) {
    x002_cutscene_begin();
    if ((short)param_1 < 0x20) {
      x003_msg_arg_set(param_1,1);
      (*(volatile u32 *)0x06023B04) = 0x99b;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x99c;
    }
    x012_e19(0x3c,0x80,param_3,param_4);
    uVar2 = 1;
    x002_cutscene_end();
  }
  return uVar2;
}

ORIG(0x0605F704) undefined4 f_0605F704(void)
{
  int iVar1;
  int iVar2;
  int a0;
  
  a0 = 0x92;
  do {
    iVar1 = x002_get_unit_record(a0);
    iVar2 = x002_get_unit_record(a0);
    a0 = a0 + 1;
    if (*(short *)(iVar1 + 0x82) < *(short *)(iVar2 + 0x10)) {
      return 1;
    }
  } while (a0 < 0x97);
  return 0;
}

ORIG(0x0605F74C) undefined4 f_0605F74C(void)
{
  return 0;
}

ORIG(0x0605F780) void f_0605F780(void)
{
  int iVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  uint uVar7;
  
  (*(byte *volatile *)0x06064708) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06064708) & 2) == 0) {
    (*(volatile u32 *)0x06064704) = 0x29210c;
    (*(volatile u16 *)0x060640D4) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06064704) = 0x60a000c;
    (*(volatile u16 *)0x060640D4) = (*(volatile s16 *)0x060A0008);
  }
  f_06060630();
  f_060606B0(0x6063748);
  iVar1 = x002_flag_test(0x2a1);
  iVar6 = 0;
  if (iVar1 == 0) {
    do {
      iVar1 = f_06060828(iVar6 + 0x4000);
      if (iVar1 != 0) {
        iVar4 = *(int *)(iVar1 + 0xc) + 0xfc6c0000;
        *(int *)(iVar1 + 0xc) = iVar4;
        *(int *)(iVar1 + 0x3c) = iVar4;
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < 5);
  }
  else {
    uVar7 = (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f);
    if (6 < uVar7) {
      uVar7 = 6;
    }
    iVar1 = 0;
    if (uVar7 != 0) {
      puVar5 = (undefined4 *)0x6061a3c;
      do {
        pcVar2 = (code *)*puVar5;
        puVar5 = puVar5 + 1;
        iVar1 = iVar1 + 1;
        (*pcVar2)();
      } while (iVar1 < (int)uVar7);
    }
    iVar1 = 0;
    (*(volatile u8 *)0x06064050) = (char)*(undefined2 *)(uVar7 * 4 + 0x6061534) - 3;
    do {
      f_06060F10((int)(short)((short)iVar1 + 0x4000),(int)(short)(((*(volatile u8 *)0x06064050) + 4) - (short)iVar1)
                 ,0x6063350);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
    (*(volatile u8 *)0x06064051) = (char)*(undefined2 *)(uVar7 * 2 + 0x60615e8) - 3;
    iVar1 = f_06060828(0x4e);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)((uint)(*(volatile u8 *)0x06064051) * 2 + 0x60633fe);
    iVar1 = f_06060828(0x50);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)((uint)(*(volatile u8 *)0x06064051) * 2 + 0x60633fc);
    iVar1 = f_06060828(0x51);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)((uint)(*(volatile u8 *)0x06064051) * 2 + 0x60633fa);
    iVar1 = f_06060828(0x52);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)((uint)(*(volatile u8 *)0x06064051) * 2 + 0x60633f8);
  }
  iVar1 = x002_flag_test(0x2a2);
  if (iVar1 == 0) {
    iVar1 = 0;
    do {
      iVar6 = f_06060828(iVar1 + 0x4005);
      if (iVar6 != 0) {
        iVar4 = *(int *)(iVar6 + 0xc) + 0x55a0000;
        *(int *)(iVar6 + 0xc) = iVar4;
        *(int *)(iVar6 + 0x3c) = iVar4;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
  }
  else {
    iVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 1;
    if (0 < iVar1) {
      if (0xf < iVar1) {
        iVar1 = 0xf;
      }
      iVar6 = 0;
      if (0 < iVar1) {
        puVar5 = (undefined4 *)0x6061d1c;
        do {
          pcVar2 = (code *)*puVar5;
          puVar5 = puVar5 + 1;
          iVar6 = iVar6 + 1;
          (*pcVar2)();
        } while (iVar6 < iVar1);
      }
    }
    iVar6 = x002_flag_test(0x2a0);
    if ((iVar6 == 0) || (iVar6 = 0, *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 3)) {
      iVar6 = 0;
      do {
        iVar4 = f_06060828(iVar6 + 0x4005);
        if (iVar4 != 0) {
          iVar3 = *(int *)(iVar4 + 0xc) + ((iVar1 + -1) * -0x1c0 + 0x39a) * 0x10000;
          *(int *)(iVar4 + 0xc) = iVar3;
          *(int *)(iVar4 + 0x3c) = iVar3;
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 < 5);
    }
    else {
      (*(volatile u8 *)0x06064050) = (char)*(undefined2 *)(iVar1 * 4 + 0x606169c) - 3;
      do {
        f_06060F10((int)(short)((short)iVar6 + 0x4005),
                   (int)(short)(((*(volatile u8 *)0x06064050) + 4) - (short)iVar6),0x6063416);
        iVar6 = iVar6 + 1;
      } while (iVar6 < 5);
      (*(volatile u8 *)0x06064051) = (char)*(undefined2 *)(iVar1 * 2 + 0x60617f0) - 3;
      iVar1 = f_06060828(0x56);
      *(undefined2 *)(iVar1 + 8) = *(undefined2 *)((uint)(*(volatile u8 *)0x06064051) * 2 + 0x606351e);
      iVar1 = f_06060828(0x53);
      *(undefined2 *)(iVar1 + 8) = *(undefined2 *)((uint)(*(volatile u8 *)0x06064051) * 2 + 0x6063520);
      iVar1 = f_06060828(0x54);
      *(undefined2 *)(iVar1 + 8) = *(undefined2 *)((uint)(*(volatile u8 *)0x06064051) * 2 + 0x6063522);
      iVar1 = f_06060828(0x55);
      *(undefined2 *)(iVar1 + 8) = *(undefined2 *)((uint)(*(volatile u8 *)0x06064051) * 2 + 0x6063524);
    }
  }
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 != 0) {
    iVar1 = f_06060828(0x400a);
    *(short *)(iVar1 + 6) = *(short *)(iVar1 + 6) + 0xe38f;
  }
  return;
}

ORIG(0x0605FAE4) void f_0605FAE4(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = f_06060828(0x4000);
  iVar2 = f_06060828(0x4e);
  iVar3 = s1st_text_cell_addr(0x1c,8);
  s1st_SGL(*(int *)(iVar1 + 0x14),iVar3);
  iVar3 = s1st_text_cell_addr(0x10,8);
  s1st_SGL(*(int *)(iVar1 + 0x10),iVar3);
  iVar3 = s1st_text_cell_addr(4,8);
  s1st_SGL(*(int *)(iVar1 + 0xc),iVar3);
  iVar3 = s1st_text_cell_addr(0x1c,9);
  s1st_print_hex((int)*(short *)(iVar1 + 10),iVar3);
  iVar3 = s1st_text_cell_addr(0x10,9);
  s1st_print_hex((int)*(short *)(iVar1 + 8),iVar3);
  iVar3 = s1st_text_cell_addr(4,9);
  s1st_print_hex((int)*(short *)(iVar1 + 6),iVar3);
  iVar1 = s1st_text_cell_addr(0x1c,0xc);
  s1st_SGL(*(int *)(iVar2 + 0x14),iVar1);
  iVar1 = s1st_text_cell_addr(0x10,0xc);
  s1st_SGL(*(int *)(iVar2 + 0x10),iVar1);
  iVar1 = s1st_text_cell_addr(4,0xc);
  s1st_SGL(*(int *)(iVar2 + 0xc),iVar1);
  iVar1 = s1st_text_cell_addr(0x1c,0xd);
  s1st_print_hex((int)*(short *)(iVar2 + 10),iVar1);
  iVar1 = s1st_text_cell_addr(0x10,0xd);
  s1st_print_hex((int)*(short *)(iVar2 + 8),iVar1);
  iVar1 = s1st_text_cell_addr(4,0xd);
  s1st_print_hex((int)*(short *)(iVar2 + 6),iVar1);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E784
void f_0605E784(void);

ORIG(0x0605E784) void f_0605E784(void)
{
  short *psVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  dword dVar5;
  int a1;
  dword a1_00;
  int iVar6;
  short *a3;
  uint uVar7;
  int unaff_r14;
  int iVar8;
  int in_pr;
  
  iVar2 = 0x11f;
  iVar8 = (int)(short)(*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 1);
  if (iVar8 < 6) {
    iVar6 = iVar8 * 4;
    iVar2 = iVar8 * 2;
    dVar5 = 0x10000;
    (*(volatile u8 *)0x06064048) = (byte)*(undefined2 *)(iVar6 + 0x6061534);
    (*(volatile u8 *)0x0606404A) = (byte)*(undefined2 *)(((u8 *)0x06061536) + iVar6);
    (*(volatile u8 *)0x06064049) = (byte)*(undefined2 *)(iVar2 + 0x60615e8);
    x012_ai_follow_order(0x100000,0x10000,iVar6,iVar2);
    s1st_sound_cmd(0x238);
    x012_cost_fill(0x30,dVar5,iVar6,iVar2);
    iVar2 = f_06060828(0x4000);
    iVar6 = *(int *)(iVar2 + 0x14);
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0xffff;
    }
    iVar4 = *(int *)(iVar2 + 0xc);
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xffff;
    }
    a1 = -1;
    x012_ai_return_home_ex
              ((int)(short)((uint)iVar4 >> 0x10) << 0x10,-1,
               (int)(short)((uint)iVar6 >> 0x10) << 0x10,0,in_pr,unaff_r14);
    psVar1 = (*(s16 *volatile *)0x0603CA80);
    dVar5 = 0x603ca80;
    a3 = (*(s16 *volatile *)0x0603CA80) + 1;
    *a3 = *(short *)(iVar2 + 8) + 0x5000;
    sVar3 = *psVar1 + 0x888;
    *psVar1 = sVar3;
    *(*(u16 *volatile *)0x0603CA20) = sVar3;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_cost_fill(0x10,a1,0x603ca80,(int)a3);
    s1st_sound_cmd(0x23b);
    x012_cost_fill(0x1c,a1,dVar5,(int)a3);
    iVar2 = 0;
    do {
      a1_00 = 0x6060f80;
      f_060608C0(iVar2 + 0x4000, 0x6060f80);
      x012_cost_fill(4,a1_00,dVar5,(int)a3);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 5);
    x012_cost_fill(0x28,a1_00,dVar5,(int)a3);
    iVar2 = 0x80;
    dVar5 = 0xffd30000;
    iVar6 = 0;
    x012_occ_get(0xfff40000,0xffd30000, 0x80, 0x0);
    s1st_sound_cmd(0x22b);
    uVar7 = (uint)(*(volatile u8 *)0x0606404A);
    iVar4 = 0;
    if (uVar7 != 0) {
      do {
        do {
          f_060608C0(iVar4 + 0x4000,*(undefined4 *)((((*(volatile u8 *)0x06064048) + 4) - iVar4) * 4 + 0x60614f8));
          iVar4 = iVar4 + 1;
        } while (iVar4 < 5);
        (*(volatile u8 *)0x06064048) = (*(volatile u8 *)0x06064048) + 1;
        f_060608C0(0x4e,*(undefined4 *)((uint)(*(volatile u8 *)0x06064049) * 4 + 0x60615bc));
        f_060608C0(0x50,(&(*(u8 *volatile *)0x060615B8))[(*(volatile u8 *)0x06064049)]);
        f_060608C0(0x51,(&(*(u8 *volatile *)0x060615B4))[(*(volatile u8 *)0x06064049)]);
        dVar5 = *(dword *)((uint)(*(volatile u8 *)0x06064049) * 4 + 0x60615b0);
        f_060608C0(0x52,dVar5);
        (*(volatile u8 *)0x06064049) = (*(volatile u8 *)0x06064049) + 1;
        if (uVar7 == 1) {
          iVar4 = 0x6e;
        }
        else {
          iVar4 = 0x70;
        }
        uVar7 = uVar7 - 1;
        x012_cost_fill(iVar4,dVar5,iVar2,iVar6);
        iVar4 = 0;
      } while (0 < (int)uVar7);
    }
    iVar4 = 0;
    s1st_sound_cmd(0xfb);
    s1st_sound_cmd(0x23a);
    x012_cost_fill(2,dVar5,iVar2,iVar6);
    do {
      dVar5 = 0x6060f80;
      f_060608C0(iVar4 + 0x4000, 0x6060f80);
      x012_cost_fill(2,dVar5,iVar2,iVar6);
      iVar4 = iVar4 + 1;
    } while (iVar4 < 5);
    iVar4 = 0x30;
    x012_cost_fill(0x30,dVar5,iVar2,iVar6);
    x012_unit_is_boss(iVar4);
    (**(code **)(iVar8 * 4 + 0x6061a3c))();
    x002_flag_set(0x2a1);
    iVar2 = x002_flag_set(0x2a3);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060938 ((s32 (*)())FN(0x06060938))
void f_0605ED68(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605ED68) void f_0605ED68(int param_1,int param_2,int param_3,int param_4)
{
  code *pcVar1;
  int iVar2;
  dword a1;


  
  x002_cutscene_begin();
  if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 4) {
    iVar2 = 0x30;
    x012_cell_taken(0xe10000,0x30);
    x012_cost_fill(0x20);
    iVar2 = x002_flag_test(0x2a0);
    if (iVar2 == 0) {
      a1 = 0x6061d60;
      f_060608C0(0x400a, 0x6061d60);
      pcVar1 = (code *)0x602a09c;
    }
    else {
      a1 = 0x6061db0;
      f_060608C0(0x400a, 0x6061db0);
      pcVar1 = (code *)0x602a0a8;
    }
    (*pcVar1)(0x2a0);
    f_06060938(0x400a);
    x012_cost_fill(0x10);
    x003_msg_arg_set(param_1,1);
    (*(volatile u32 *)0x06023B04) = 0x998;
  }
  else {
    x012_cost_fill(0x10);
    (*(volatile u32 *)0x06023B04) = 0x999;
  }
  x012_e19(-1,0x80);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605F44C(void);
undefined4 f_0605F52C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605F44C) undefined4 f_0605F44C(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,0601423C=0,06014090=0,06070468=0,02431250=0 --nargs 0601423C=2,02431250=2 */
  /* cutscene: the fade and the sprite free are stubbed, compared by arguments */
  if (x002_flag_test(0x456) == 0) {
    bank_s1_file_load(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    ((s32 (*)())0x06070468)();   /* sprites_free_all */
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605F52C) undefined4 f_0605F52C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  s32 (*flag_test)() = x002_flag_test;   /* the original keeps the address in r9 */
  int n;

  x002_cutscene_begin();
  n = 0;
  if (flag_test(0x423) != 0) {
    n = 1;
  }
  if (flag_test(0x424) != 0) {
    n = n + 1;
  }
  if (flag_test(0x425) != 0) {
    n = n + 1;
  }
  if (flag_test(0x426) != 0) {
    n = n + 1;
  }
  if (flag_test(0x427) != 0) {
    n = n + 1;
  }
  if (n == 0) {
    (*(volatile u32 *)0x06023B04) = 0x99f;
  }
  else {
    if (flag_test(0x2a0) == 0) {
      (*(volatile u32 *)0x06023B04) = 0x99d;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x99e;
    }
  }
  x022_say(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

