/* X1BTL92.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E11C(void);
void f_0605EF5C(void);
void f_0605F038(void);
void f_0605F4BC(void);

ORIG(0x0605E11C) void f_0605E11C(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = ((s32)0x03D00000);
  (*(int *)((u8 *)pipe_frame + 0x0)) = ((s32)0x03D00000);
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = ((s32)0xFEF80000);
  (*(int *)((u8 *)pipe_frame + 0x8)) = ((s32)0x03D00000);
  (*(code *)((u32)0x06015620))();
  puVar2 = ((u32)FN1ST(0x06009BCC));
  iVar7 = 0;
  iVar5 = 0;
  do {
    (*(code *)((u32)0x0601568A))(0);
    (*(code *)((u32)0x06009ADC))(iVar7);
    (*(code *)puVar2)(0,0,((s32)0x00500000),&(*(int *)((u8 *)pipe_frame + 0xC)));
    (*(int *)((u8 *)pipe_frame + 0xC)) = (*(int *)((u8 *)pipe_frame + 0xC)) + iVar6;
    (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = ((s32)0xFED40000);
    (*(int *)((u8 *)pipe_frame + 0x14)) = (*(int *)((u8 *)pipe_frame + 0x14)) + iVar6;
    uVar4 = (*(code *)((u32)FN(0x06061CDC)))(&(*(int *)((u8 *)pipe_frame + 0x0)),&(*(int *)((u8 *)pipe_frame + 0xC)),2,1);
    *(undefined4 *)(((s32)0x060649F0) + iVar5 * 4) = uVar4;
    puVar3 = ((u32)FN1ST(0x06009BCC));
    iVar1 = ((s32)0x03D00000);
    iVar7 = (int)(short)(((s16)0x4000) + (short)iVar7);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  iVar6 = 0;
  do {
    (*(code *)((u32)0x0601568A))(0);
    (*(code *)((u32)0x06009ADC))(iVar7);
    (*(code *)puVar3)(0,0,((s32)0x00500000),&(*(int *)((u8 *)pipe_frame + 0xC)));
    (*(int *)((u8 *)pipe_frame + 0xC)) = (*(int *)((u8 *)pipe_frame + 0xC)) + iVar1;
    (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = ((s32)0xFF2E0000);
    (*(int *)((u8 *)pipe_frame + 0x14)) = (*(int *)((u8 *)pipe_frame + 0x14)) + iVar1;
    uVar4 = (*(code *)((u32)FN(0x06061CDC)))(&(*(int *)((u8 *)pipe_frame + 0x0)),&(*(int *)((u8 *)pipe_frame + 0xC)),2,1);
    *(undefined4 *)(((s32)0x06064A00) + iVar6 * 4) = uVar4;
    puVar2 = ((u32)FN1ST(0x06009BCC));
    iVar5 = ((s32)0x03D00000);
    iVar7 = (int)(short)(((s16)0x4000) + (short)iVar7);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 4);
  iVar6 = 0;
  do {
    (*(code *)((u32)0x0601568A))(0);
    (*(code *)((u32)0x06009ADC))(iVar7);
    (*(code *)puVar2)(0,0,((s32)0x00500000),&(*(int *)((u8 *)pipe_frame + 0xC)));
    (*(int *)((u8 *)pipe_frame + 0xC)) = (*(int *)((u8 *)pipe_frame + 0xC)) + iVar5;
    (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = (*(undefined4 *)((u8 *)pipe_frame + 0x4));
    (*(int *)((u8 *)pipe_frame + 0x14)) = (*(int *)((u8 *)pipe_frame + 0x14)) + iVar5;
    uVar4 = (*(code *)((u32)FN(0x06061CDC)))(&(*(int *)((u8 *)pipe_frame + 0x0)),&(*(int *)((u8 *)pipe_frame + 0xC)),2,1);
    *(undefined4 *)(((s32)0x06064A10) + iVar6 * 4) = uVar4;
    iVar7 = (int)(short)(((s16)0x4000) + (short)iVar7);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 4);
  (*(code *)((u32)0x06015650))();
  return;
}

ORIG(0x0605EF5C) void f_0605EF5C(void)
{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  
  *(undefined4 *)(((s32)0x06023AF0) + 0x14) = ((s32)0x0000097E);
  puVar1 = ((u32)0x060700E4);
  iVar6 = (int)((s16)0x0080);
  (*(code *)((u32)0x060700E4))(0x3f,iVar6);
  puVar2 = ((u32)0x060701E0);
  (*(code *)((u32)0x060701E0))(0x40,1);
  puVar3 = ((u32)0x06070180);
  (*(code *)((u32)0x06070180))(0x40);
  puVar4 = ((u32)0x060701F8);
  (*(code *)((u32)0x060701F8))(0x40,0x3f);
  puVar5 = ((u32)0x06070120);
  iVar7 = (int)((s16)0x00F4);
  (*(code *)((u32)0x06070120))(0x40,iVar6,iVar7);
  (*(code *)puVar4)(0x3f,0x40);
  (*(code *)puVar1)(0x3f,iVar6);
  (*(code *)puVar2)(0x40,1);
  (*(code *)puVar3)(0x40);
  (*(code *)puVar5)(0x40,iVar6,iVar7);
  (*(code *)((u32)0x06070204))(0x42,0x43);
  (*(code *)((u32)0x06070000))(0x14);
  (*(code *)puVar4)(0x42,0x40);
  (*(code *)puVar4)(0x43,0x40);
  (*(code *)puVar2)(0x42,1);
  (*(code *)puVar3)(0x42);
  (*(code *)puVar1)(0x42,iVar6);
  (*(code *)puVar4)(0x40,0x42);
  (*(code *)puVar2)(0x43,1);
  (*(code *)puVar3)(0x43);
  (*(code *)puVar1)(0x43,iVar6);
  return;
}

ORIG(0x0605F038) void f_0605F038(void)
{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  
  *(undefined4 *)(((s32)0x06023AF0) + 0x14) = ((s32)0x00000987);
  iVar6 = (int)((s16)0x0080);
  (*(code *)((u32)0x060700E4))(0x3f,iVar6);
  puVar1 = ((u32)0x060701E0);
  (*(code *)((u32)0x060701E0))(0x40,1);
  puVar2 = ((u32)0x06070180);
  (*(code *)((u32)0x06070180))(0x40);
  puVar3 = ((u32)0x060701F8);
  (*(code *)((u32)0x060701F8))(0x40,0x3f);
  iVar7 = (int)((s16)0x00F4);
  (*(code *)((u32)0x06070120))(0x40,iVar6,iVar7);
  (*(code *)puVar3)(0x3f,0x40);
  (*(code *)((u32)0x060700E4))(0x3f,iVar6);
  (*(code *)puVar1)(0x40,1);
  (*(code *)puVar2)(0x40);
  (*(code *)((u32)0x06070120))(0x40,iVar6,iVar7);
  puVar4 = ((u32)0x06070204);
  (*(code *)((u32)0x06070204))(0x42,0x43);
  puVar5 = ((u32)0x06070000);
  (*(code *)((u32)0x06070000))(0x14);
  (*(code *)puVar3)(0x42,0x40);
  (*(code *)puVar3)(0x43,0x40);
  (*(code *)puVar1)(0x42,1);
  (*(code *)puVar2)(0x42);
  (*(code *)((u32)0x060700E4))(0x42,iVar6);
  (*(code *)puVar3)(0x40,0x42);
  (*(code *)puVar1)(0x43,1);
  (*(code *)puVar2)(0x43);
  (*(code *)((u32)0x060700E4))(0x43,iVar6);
  (*(code *)puVar1)(0x2a,2);
  (*(code *)puVar2)(0x2a);
  (*(code *)((u32)0x060700E4))(0x2a,iVar6);
  (*(code *)puVar4)(0x40,0x3f);
  (*(code *)puVar5)(0x14);
  (*(code *)puVar3)(0x40,0x2a);
  (*(code *)((u32)0x06070120))(0x40,iVar6,iVar7);
  (*(code *)puVar5)(0x14);
  puVar1 = ((u32)0x060701B0);
  (*(code *)((u32)0x060701B0))(0x2a,4);
  (*(code *)((u32)0x060700E4))(0x2a,iVar6);
  puVar2 = ((u32)0x060701C8);
  (*(code *)((u32)0x060701C8))(0x2a,4);
  (*(code *)puVar3)(0x2a,0x3f);
  (*(code *)puVar1)(0x3f,3);
  puVar4 = ((u32)0x060701BC);
  (*(code *)((u32)0x060701BC))(0x3f);
  (*(code *)puVar5)(10);
  (*(code *)puVar1)(0x2a,3);
  (*(code *)puVar4)(0x2a);
  (*(code *)puVar3)(0x2a,0x40);
  (*(code *)puVar5)(10);
  (*(code *)puVar1)(0x2a,3);
  (*(code *)((u32)0x060700E4))(0x2a,iVar6);
  (*(code *)puVar2)(0x2a,3);
  (*(code *)((u32)0x06070210))(0x2a,(int)((s16)0x8000));
  return;
}

ORIG(0x0605F4BC) void f_0605F4BC(void)
{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iVar9;
  
  *(undefined4 *)(((s32)0x06023AF0) + 0x14) = ((s32)0x00000998);
  puVar1 = ((u32)0x060701E0);
  (*(code *)((u32)0x060701E0))(0x2a,2);
  puVar2 = ((u32)0x06070180);
  (*(code *)((u32)0x06070180))(0x2a);
  iVar9 = (int)((s16)0x0080);
  (*(code *)((u32)0x060700E4))(0x2a,iVar9);
  puVar3 = ((u32)0x060701F8);
  (*(code *)((u32)0x060701F8))(7,0x2a);
  (*(code *)puVar3)(0x1f,0x2a);
  (*(code *)puVar3)(0x20,0x2a);
  (*(code *)puVar3)(0x28,0x2a);
  (*(code *)puVar3)(0x3e,0x2a);
  (*(code *)puVar3)(0x3d,0x2a);
  (*(code *)((u32)0x0607027C))(((s32)0x04300000),0xffffffff,((s32)0x04400000),1);
  puVar4 = ((u32)0x06070288);
  *(undefined2 *)(*(int *)((u32)0x0603CA80) + 2) = ((s16)0x5000);
  (*(code *)puVar4)();
  (*(code *)((u32)0x06070000))(0x1e);
  puVar4 = ((u32)0x060701B0);
  (*(code *)((u32)0x060701B0))(0x2a,4);
  (*(code *)((u32)0x060700E4))(0x2a,iVar9);
  puVar5 = ((u32)0x060701C8);
  (*(code *)((u32)0x060701C8))(0x2a,4);
  (*(code *)puVar1)(0x20,2);
  (*(code *)((u32)0x060700E4))(0x20,iVar9);
  (*(code *)puVar2)(0x20);
  (*(code *)puVar4)(0x2a,3);
  (*(code *)((u32)0x060700E4))(0x2a,iVar9);
  (*(code *)puVar5)(0x2a,3);
  (*(code *)puVar1)(0x3e,1);
  (*(code *)puVar2)(0x3e);
  (*(code *)puVar4)(0x3e,4);
  (*(code *)((u32)0x060700E4))(0x3e,iVar9);
  (*(code *)puVar5)(0x3e,4);
  (*(code *)puVar1)(0x2a,1);
  (*(code *)puVar2)(0x2a);
  (*(code *)puVar3)(0x2a,7);
  (*(code *)((u32)0x06070000))(0x14);
  (*(code *)puVar1)(0x2a,1);
  (*(code *)((u32)0x060700E4))(0x2a,iVar9);
  (*(code *)puVar2)(0x2a);
  (*(code *)((u32)0x06070000))(10);
  (*(code *)puVar4)(7,3);
  (*(code *)puVar4)(0x1f,3);
  (*(code *)puVar4)(0x28,3);
  (*(code *)puVar4)(0x20,3);
  (*(code *)puVar4)(0x3d,3);
  (*(code *)puVar4)(0x3e,3);
  puVar6 = ((u32)0x060701BC);
  (*(code *)((u32)0x060701BC))(0x3e);
  (*(code *)puVar1)(0x2a,1);
  (*(code *)puVar2)(0x2a);
  (*(code *)puVar1)(0x2a,1);
  (*(code *)((u32)0x060700E4))(0x2a,iVar9);
  (*(code *)puVar2)(0x2a);
  (*(code *)((u32)0x06070000))(0x14);
  (*(code *)puVar4)(0x2a,3);
  (*(code *)puVar6)(0x2a);
  (*(code *)puVar4)(0x2a,3);
  (*(code *)((u32)0x060700E4))(0x2a,iVar9);
  (*(code *)puVar5)(0x2a,3);
  (*(code *)puVar4)(7,3);
  (*(code *)puVar4)(0x1f,3);
  (*(code *)puVar4)(0x28,3);
  (*(code *)puVar4)(0x20,3);
  (*(code *)puVar4)(0x3d,3);
  (*(code *)puVar4)(0x3e,3);
  (*(code *)puVar6)(0x3e);
  (*(code *)puVar4)(0x2a,3);
  (*(code *)((u32)0x060700E4))(0x2a,iVar9);
  (*(code *)puVar5)(0x2a,3);
  (*(code *)((u32)0x06070000))(0x14);
  (*(code *)puVar4)(7,3);
  (*(code *)puVar4)(0x1f,3);
  (*(code *)puVar4)(0x28,3);
  (*(code *)puVar4)(0x20,3);
  (*(code *)puVar4)(0x3d,3);
  (*(code *)puVar4)(0x3e,3);
  (*(code *)puVar6)(0x3e);
  (*(code *)puVar4)(0x2a,3);
  (*(code *)puVar6)(0x2a);
  *(undefined2 *)(*(int *)((u32)0x0603CA80) + 2) = ((s16)0x7000);
  (*(code *)puVar4)(0x2a,2);
  puVar1 = ((u32)0x0607018C);
  uVar7 = ((s32)0x03300000);
  (*(code *)((u32)0x0607018C))(0x2a,((s32)0x04100000),((s32)0x03300000));
  puVar2 = ((u32)0x06070198);
  (*(code *)((u32)0x06070198))(0x2a);
  (*(code *)puVar4)(0x2a,1);
  (*(code *)puVar4)(0x2a,2);
  uVar8 = ((s32)0x04500000);
  (*(code *)puVar1)(0x2a,((s32)0x04500000),uVar7);
  (*(code *)puVar2)(0x2a);
  (*(code *)puVar4)(0x2a,1);
  (*(code *)puVar4)(0x2a,2);
  (*(code *)puVar1)(0x2a,uVar8,((s32)0x02500000));
  (*(code *)((u32)0x060700E4))(0x3f,iVar9);
  (*(code *)puVar3)(7,0x3f);
  (*(code *)puVar3)(0x1f,0x3f);
  (*(code *)puVar3)(0x20,0x3f);
  (*(code *)puVar3)(0x28,0x3f);
  (*(code *)puVar3)(0x3e,0x3f);
  (*(code *)puVar3)(0x3d,0x3f);
  (*(code *)((u32)0x0607027C))(((s32)0x04100000),0xffffffff,((s32)0x04700000),1);
  puVar1 = ((u32)0x06070288);
  *(undefined2 *)(*(int *)((u32)0x0603CA80) + 2) = ((s16)0x2000);
  (*(code *)puVar1)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_060703e4 ((s32 (*)())0x060703E4)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_0606109C ((s32 (*)())FN(0x0606109C))
#define f_06061740 ((s32 (*)())FN(0x06061740))
void f_0605E0D4(void);
undefined4 f_0605E448(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E0D4) void f_0605E0D4(void)
{
  int iVar1;
  
  iVar1 = f_0605E06C(0xeb);
  if (iVar1 != 0) {
    f_0606109C(0x3e,0x3e,0x1c,0x23,1,1);
    f_06061740(0x3e,0x3e,0x1c,0x23,1,1);
  }
  return;
}

ORIG(0x0605E448) undefined4 f_0605E448(undefined4 param_1,int param_2,int param_3,int param_4)
{
  short sVar1;
  int iVar2;
  code *pcVar3;
  int unaff_r8;
  int in_pr;
  
  x002_cutscene_begin();
  f_0605E0D4();
  iVar2 = x012_unit_path_to(7,param_2,param_3,param_4);
  if (iVar2 != 0) {
    x012_ai_strategy_item(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14),param_4);
  }
  FUN_060703e4(0x3d,7,0x6063d74);
  x012_unit_path_to_partial(0x3d,0x80000,0x40000,param_4);
  (*(volatile u8 *)0x060B89DD) = 0x11;
  (*(volatile u8 *)0x060B89DC) = 0x11;
  (*(volatile u8 *)0x060B89DE) = 0x11;
  (*(volatile u8 *)0x060B839B) = 0x12;
  (*(volatile u8 *)0x060B839C) = 0x12;
  (*(volatile u8 *)0x060B839D) = 0x12;
  (*(volatile u8 *)0x060B839E) = 0x12;
  (*(volatile u8 *)0x060B839F) = 0x12;
  (*(volatile u8 *)0x060B83A0) = 0x12;
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 10) {
    pcVar3 = (code *)FN(0x0605E284);
  }
  else {
    if (sVar1 == 2) goto LAB_0605e4e6;
    if (sVar1 == 4) {
      iVar2 = x002_flag_test(0xc46);
      if (iVar2 != 0) goto LAB_0605e4e6;
      x002_flag_set(0xc46);
      pcVar3 = (code *)FN(0x0605E6A0);
    }
    else {
      if (sVar1 != 5) goto LAB_0605e4e6;
      pcVar3 = (code *)FN(0x0605F1BC);
    }
  }
  (*pcVar3)();
LAB_0605e4e6:
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0605E554 ((s32 (*)())FN(0x0605E554))
#define f_0605E638 ((s32 (*)())FN(0x0605E638))
#define f_06061A00 ((s32 (*)())FN(0x06061A00))
void f_0605E284(undefined4 param_1,undefined4 param_2,int param_3);
void f_0605E6A0(void);
void f_0605F1BC(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E284) void f_0605E284(undefined4 param_1,undefined4 param_2,int param_3)
{
  int iVar1;
  ushort *puVar2;
  dword dVar3;
  int a3;
  int a4;
  int a5;
  
  a4 = 0x4f001e;
  a3 = -1;
  a5 = 0x1effff;
  x002_cutscene_begin();
  dVar3 = 0x270000;
  x012_range_from_cost(0x606377c,0x270000);
  iVar1 = x012_unit_path_to(7,dVar3,param_3,a3,a4,a5);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x012_unit_path_to(7,dVar3,param_3,a3,a4,a5);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x012_unit_path_to(0x3d,dVar3,param_3,a3,a4,a5);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_load_wait();
  x012_battle_tables_mask(0x6063620);
  iVar1 = x012_unit_path_to(0x3e,dVar3,param_3,a3,a4,a5);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x012_unit_path_to(0x3e,dVar3,param_3,a3,a4,a5);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x012_unit_path_to(0x3f,dVar3,param_3,a3,a4,a5);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x012_unit_path_to(0x3f,dVar3,param_3,a3,a4,a5);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x012_unit_path_to(0x1f,dVar3,param_3,a3,a4,a5);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x012_unit_path_to(0x1f,dVar3,param_3,a3,a4,a5);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x012_unit_path_to(0x3e,dVar3,param_3,a3,a4,a5);
  *(undefined1 *)(iVar1 + 0x61) = 0;
  iVar1 = x012_unit_path_to(0x3f,dVar3,param_3,a3,a4,a5);
  *(undefined1 *)(iVar1 + 0x61) = 0;
  iVar1 = x012_unit_path_to(0x1f,dVar3,param_3,a3,a4,a5);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x012_unit_path_to(0x1f,dVar3,param_3,a3,a4,a5);
  *(dword *)(iVar1 + 0x10) = 0xff290000;
  iVar1 = x012_unit_path_to(0x3e,dVar3,param_3,a3,a4,a5);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x012_unit_path_to(0x3e,dVar3,param_3,a3,a4,a5);
  *(dword *)(iVar1 + 0x10) = 0xff1a0000;
  x012_path_dirs(0x3e,0x6063680,param_3,a3,a4,a5);
  dVar3 = 0x606370c;
  x012_path_dirs(0x3f,0x606370c,param_3,a3,a4,a5);
  iVar1 = x012_unit_path_to(0x3e,dVar3,param_3,a3,a4,a5);
  puVar2 = (ushort *)(*(int *)(iVar1 + 0x58) + 4);
  *puVar2 = *puVar2 | 3;
  iVar1 = x012_unit_path_to(0x3f,dVar3,param_3,a3,a4,a5);
  puVar2 = (ushort *)(*(int *)(iVar1 + 0x58) + 4);
  *puVar2 = *puVar2 | 3;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  f_06061A00();
  iVar1 = x002_flag_test(0x128);
  if (iVar1 != 0) {
    f_0605E11C();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6A0) void f_0605E6A0(void)
{
  u32 pipe_frame[24];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  code *pcVar2;
  dword dVar3;
  dword dVar4;
  int iVar5;
  undefined2 *a3;
  int iVar6;
  int a3_00;
  dword a2;
  dword a1;
  int iVar7;
  int a4;
  int a5;
  int a6;
  int a7;
  
  /* the four actors f_0605E554 walks to the places at +0x10 (r15+0..12 in the original; 11 Nov 2026: never set) */
  pipe_frame[0] = 0x1f;
  pipe_frame[1] = 0x28;
  pipe_frame[2] = 0x3e;
  pipe_frame[3] = 0x20;
  a4 = 0x1f;
  a5 = 0x28;
  a6 = 0x3e;
  a7 = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x3d0;
  iVar5 = 0x250;
  (*(undefined4 *)((u8 *)pipe_frame + 0x1C)) = 0x230;
  (*(undefined4 *)((u8 *)pipe_frame + 0x20)) = 0x3f0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x28)) = 0x410;
  (*(undefined4 *)((u8 *)pipe_frame + 0x30)) = 0;
  dVar4 = 0x2600f0;
  dVar3 = 0x60637b0;
  (*(int *)((u8 *)pipe_frame + 0x14)) = iVar5;
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = (*(undefined4 *)((u8 *)pipe_frame + 0x10));
  (*(undefined4 *)((u8 *)pipe_frame + 0x24)) = (*(undefined4 *)((u8 *)pipe_frame + 0x1C));
  (*(int *)((u8 *)pipe_frame + 0x2C)) = iVar5;
  x012_range_from_cost(0x60637b0,0x2600f0);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_strategy_item(0x3d,0x4100000,0x1900000,iVar5,a4);
  FUN_060703e4(0x3d,7,0x6063d74);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x012_battle_tables_mask(0x60637c4);
  iVar1 = x002_flag_test(0x81b);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0xc48), iVar1 != 0)) {
    x012_ai_strategy_item(0x2a,0x10000000,0x10000000,(int)a3,a4);
  }
  x012_e36(7,2);
  x012_AI(7,0x3f00000,0x1b00000,(int)a3,a4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_e36(7,2);
  dVar3 = 0x2500000;
  x012_AI(7,0x3f00000,0x2500000,(int)a3,a4);
  x012_unit_slot_flags(7);
  iVar1 = 1;
  x012_e36(7,1);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x012_path_xy(0x3d,iVar1,dVar3,(int)a3,a4);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x4100000,0x2300000,(int)a3,a4);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  iVar6 = 4;
  iVar5 = 0;
  f_0605E554(&(*(undefined4 *)((u8 *)pipe_frame + 0x10)),&(*(u8 *)((u8 *)pipe_frame + 0x0)), 0x0, 0x4);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  iVar1 = 0;
  x012_unit_slot_param(0x3d, 0x0);
  x012_cost_fill(0x1e,iVar1,iVar5,iVar6,a4,a5);
  iVar1 = 3;
  x012_unit_has_held_triggers(0x3e, 0x3);
  x012_ai_return_home(0x3e,iVar1,iVar5,iVar6,a4);
  x012_e36(0x3e,4);
  iVar7 = 0x80;
  x012_e19(0x3e,0x80);
  x012_ai_trigger_param(0x3e,4);
  x012_unit_has_held_triggers(0x20, 0x1);
  iVar1 = iVar7;
  x012_e19(0x20,0x80);
  x012_ai_return_home(0x20,iVar1,iVar5,iVar6,a4);
  x012_unit_has_held_triggers(0x28, 0x1);
  iVar1 = iVar7;
  x012_e19(0x28,0x80);
  x012_ai_return_home(0x28,iVar1,iVar5,iVar6,a4);
  x012_e36(0x3d,4);
  x012_e19(0x3d,0x80);
  x012_ai_trigger_param(0x3d,4);
  x012_unit_set_trigger_mask(0x20,0);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x20, 0x2);
  x012_ai_return_home(0x20,iVar1,iVar5,iVar6,a4);
  x012_e19(0x20,0x80);
  dVar3 = 0x4b00000;
  a3_00 = 1;
  x012_ai_return_home_ex(0x3d00000,-1,0x4b00000,1,a4,a5);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x012_occ_clear();
  iVar1 = 2;
  x012_unit_has_held_triggers(0x41, 0x2);
  x012_ai_return_home(0x41,iVar1,dVar3,a3_00,a4);
  x012_e19(0x41,0x80);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x40, 0x2);
  x012_ai_return_home(0x40,iVar1,dVar3,a3_00,a4);
  iVar5 = 0xf4;
  x012_round_begin(0x40,0x80,0xf4);
  x012_unit_has_held_triggers(0x42, 0x1);
  iVar1 = iVar7;
  x012_e19(0x42,0x80);
  x012_ai_return_home(0x42,iVar1,iVar5,a3_00,a4);
  x012_unit_has_held_triggers(0x43, 0x3);
  iVar1 = iVar7;
  x012_e19(0x43,0x80);
  x012_ai_return_home(0x43,iVar1,iVar5,a3_00,a4);
  iVar1 = 4;
  x012_e36(0x40,4);
  x012_unit_set_ai_mode(0x40);
  iVar5 = 0xf4;
  x012_round_begin(0x40,0x80,0xf4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x44, 0x1);
  x012_ai_return_home(0x44,iVar1,iVar5,a3_00,a4);
  x012_monster(0x41,0x44,iVar5,a3_00,a4,a5,a6,a7);
  x012_e19(0x44,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x41, 0x1);
  x012_ai_return_home(0x41,iVar1,iVar5,a3_00,a4);
  x012_e19(0x41,0x80);
  x012_unit_set_trigger_mask(0x42,0x43);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x42, 0x2);
  x012_ai_return_home(0x42,iVar1,iVar5,a3_00,a4);
  x012_e19(0x42,0x80);
  x012_unit_set_trigger_mask(0x43,0x42);
  x012_unit_has_held_triggers(0x43, 0x1);
  iVar1 = iVar7;
  x012_e19(0x43,0x80);
  x012_ai_return_home(0x43,iVar1,iVar5,a3_00,a4);
  x012_cost_fill(0x14,iVar1,iVar5,a3_00,a4,a5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x40, 0x2);
  x012_ai_return_home(0x40,iVar1,iVar5,a3_00,a4);
  iVar1 = 4;
  x012_e36(0x40,4);
  x012_unit_set_ai_mode(0x40);
  iVar5 = 0xf4;
  x012_round_begin(0x40,0x80,0xf4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x44, 0x1);
  x012_ai_return_home(0x44,iVar1,iVar5,a3_00,a4);
  x012_unit_set_trigger_mask(0x44,0x40);
  x012_e19(0x44,0x80);
  iVar1 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  iVar6 = 0xf4;
  x012_round_begin(0x40,0x80,0xf4);
  iVar1 = 0x42;
  x012_monster(0x41,0x42,iVar6,a3_00,a4,a5,a6,a7);
  x012_cost_fill(0x1e,iVar1,iVar6,a3_00,a4,a5);
  x012_unit_set_trigger_mask(0x41,0x40);
  x012_unit_set_trigger_mask(0x42,0x40);
  x012_e19(0x41,0x80);
  iVar1 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  x012_cost_fill(10,iVar1,iVar6,a3_00,a4,a5);
  x012_unit_has_held_triggers(0x41, 0x1);
  x012_unit_has_held_triggers(0x42, 0x1);
  x012_unit_has_held_triggers(0x44, 0x1);
  iVar5 = 1;
  x012_unit_has_held_triggers(0x43, 0x1);
  x012_ai_return_home(0x43,iVar5,iVar6,a3_00,a4);
  x012_cost_fill(0x14,iVar5,iVar6,a3_00,a4,a5);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 != 0) {
    x012_cost_fill(0x14,iVar5,iVar6,a3_00,a4,a5);
    x012_unit_set_trigger_mask(0x40,0x2a);
    iVar5 = 0xf4;
    x012_round_begin(0x40,0x80,0xf4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x2a, 0x1);
    x012_ai_return_home(0x2a,iVar1,iVar5,a3_00,a4);
    x012_e36(0x2a,4);
    x012_e19(0x2a,0x80);
    x012_ai_trigger_param(0x2a,4);
    iVar1 = 3;
    x012_e36(0x40,3);
    x012_unit_set_ai_mode(0x40);
    iVar6 = 0xf4;
    x012_round_begin(0x40,0x80,0xf4);
    x012_unit_slot_param(0x40, 0x0);
  }
  (*(volatile u32 *)0x06023B04) = 0x97b;
  iVar1 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40,iVar1,iVar6,a3_00,a4);
  iVar1 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  iVar5 = 0xf4;
  x012_round_begin(0x40,0x80,0xf4);
  x012_unit_set_trigger_mask(0x41,0x40);
  x012_unit_set_trigger_mask(0x42,0x40);
  x012_unit_set_trigger_mask(0x43,0x40);
  x012_unit_set_trigger_mask(0x44,0x40);
  x012_unit_has_held_triggers(0x42, 0x1);
  x012_unit_has_held_triggers(0x44, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x43, 0x1);
  x012_ai_return_home(0x43,iVar1,iVar5,a3_00,a4);
  x012_cost_fill(0x32,iVar1,iVar5,a3_00,a4,a5);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x42, -0x8000);
  x012_cost_fill(0x10,iVar1,iVar5,a3_00,a4,a5);
  FUN_06070474(0x42,0);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x42, 0x2);
  x012_ai_return_home(0x42,iVar1,iVar5,a3_00,a4);
  x012_cost_fill(0x1a,iVar1,iVar5,a3_00,a4,a5);
  x012_unit_set_trigger_mask(0x43,0x42);
  iVar1 = 8;
  FUN_06070474(0x42, 0x8);
  x012_cost_fill(0x1a,iVar1,iVar5,a3_00,a4,a5);
  x012_unit_slot_param(0x43,-0x8000);
  FUN_06070474(0x43,0);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x43, 0x2);
  x012_ai_return_home(0x43,iVar1,iVar5,a3_00,a4);
  iVar1 = 0x40;
  x012_unit_set_trigger_mask(0x42,0x40);
  x012_cost_fill(0x14,iVar1,iVar5,a3_00,a4,a5);
  x012_unit_has_held_triggers(0x42, 0x2);
  iVar1 = iVar7;
  x012_e19(0x42,0x80);
  x012_ai_return_home(0x42,iVar1,iVar5,a3_00,a4);
  x012_unit_slot_param(0x40,-0x8000);
  x012_unit_slot_param(0x2a,-0x8000);
  x012_unit_slot_param(0x41,-0x8000);
  x012_unit_slot_param(0x42,-0x8000);
  x012_unit_slot_param(0x43,-0x8000);
  x012_unit_slot_param(0x44,-0x8000);
  iVar1 = 0x32;
  x012_cell_taken(0x12c0000,0x32);
  x012_cost_fill(10,iVar1,iVar5,a3_00,a4,a5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x40, 0x2);
  x012_ai_return_home(0x40,iVar1,iVar5,a3_00,a4);
  iVar1 = 0xf4;
  x012_round_begin(0x40,0x80,0xf4);
  x012_cost_fill(0x1e,iVar7,iVar1,a3_00,a4,a5);
  dVar4 = 0x4500000;
  dVar3 = dVar4;
  x012_ai_strategy_item(0x3f,0x4100000,0x4500000,a3_00,a4);
  x012_path_dirs(0x3f,0x6064234,dVar3,a3_00,a4,a5);
  iVar5 = 1;
  iVar1 = -1;
  x012_ai_return_home_ex(0x4100000,-1,0x4500000,1,a4,a5);
  x012_ai_return_home(0x3f,iVar1,dVar4,iVar5,a4);
  x012_occ_clear();
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    pcVar2 = (code *)FN(0x0605EF5C);
  }
  else {
    pcVar2 = (code *)FN(0x0605F038);
  }
  (*pcVar2)();
  (*(volatile u32 *)0x06023B04) = 0x991;
  iVar1 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40,iVar1,dVar4,iVar5,a4);
  iVar7 = 0xf4;
  x012_round_begin(0x40,0x80,0xf4);
  iVar1 = 0x43;
  x012_monster(0x42,0x43,iVar7,iVar5,a4,a5,a6,a7);
  x012_cost_fill(10,iVar1,iVar7,iVar5,a4,a5);
  x012_unit_has_held_triggers(0x42, 0x1);
  x012_unit_has_held_triggers(0x43, 0x1);
  iVar1 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  x012_unit_slot_param(0x40, 0x0);
  iVar1 = 0x44;
  x012_monster(0x41,0x44,iVar7,iVar5,a4,a5,a6,a7);
  x012_cost_fill(10,iVar1,iVar7,iVar5,a4,a5);
  x012_unit_has_held_triggers(0x41, 0x1);
  x012_unit_has_held_triggers(0x44, 0x1);
  iVar1 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  x012_cost_fill(10,iVar1,iVar7,iVar5,a4,a5);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x012_e36(0x44,2);
  a2 = 0x4e00000;
  a1 = 0x3b00000;
  dVar3 = a1;
  dVar4 = a2;
  x012_AI(0x44,0x3b00000,0x4e00000,iVar5,a4);
  x012_cost_fill(10,dVar3,dVar4,iVar5,a4,a5);
  x012_e36(0x41,2);
  x012_AI(0x41,0x3b00000,0x4e00000,iVar5,a4);
  x012_cost_fill(10,a1,a2,iVar5,a4,a5);
  x012_e36(0x40,2);
  x012_AI(0x40,0x3b00000,0x4e00000,iVar5,a4);
  x012_unit_slot_flags(0x44);
  dVar3 = 0x10000000;
  x012_ai_strategy_item(0x44,0x10000000,0x10000000,iVar5,a4);
  x012_unit_slot_flags(0x41);
  x012_ai_strategy_item(0x41,0x10000000,0x10000000,iVar5,a4);
  x012_unit_slot_flags(0x40);
  x012_ai_strategy_item(0x40,0x10000000,0x10000000,iVar5,a4);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_ai_return_home(0x3f,iVar1,dVar3,iVar5,a4);
  x012_e36(0x3f,3);
  x012_e19(0x3f,0x80);
  x012_ai_trigger_param(0x3f,3);
  x012_unit_set_trigger_mask(0x42,0x3f);
  x012_unit_set_trigger_mask(0x43,0x3f);
  x012_unit_set_trigger_mask(0x3f,7);
  x012_e19(0x3f,0x80);
  x012_unit_has_held_triggers(0x42, 0x1);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x43, 0x2);
  x012_ai_return_home(0x43,iVar1,dVar3,iVar5,a4);
  x012_unit_set_trigger_mask(0x42,7);
  x012_unit_set_trigger_mask(0x43,7);
  dVar3 = 0x2500000;
  iVar5 = 1;
  iVar1 = -1;
  x012_ai_return_home_ex(0x3f00000,-1,0x2500000,1,a4,a5);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  x012_cost_fill(0x1e,iVar1,dVar3,iVar5,a4,a5);
  x012_occ_clear();
  x012_ai_strategy_magic(7,1,dVar3,iVar5,a4,a5);
  x012_unit_has_held_triggers(0x3e, 0x1);
  iVar1 = 0x80;
  x012_e19(0x3e,0x80);
  x012_ai_return_home(0x3e,iVar1,dVar3,iVar5,a4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1f, 0x1);
  x012_ai_return_home(0x1f,iVar1,dVar3,iVar5,a4);
  x012_unit_set_trigger_mask(0x1f,7);
  x012_e19(0x1f,0x80);
  x012_monster(7,0x1f,dVar3,iVar5,a4,a5,a6,a7);
  x012_e36(7,3);
  iVar1 = 3;
  x012_e36(0x1f,3);
  x012_unit_set_ai_mode(0x1f);
  x012_cost_fill(0x14,iVar1,dVar3,iVar5,a4,a5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e,iVar1,dVar3,iVar5,a4);
  x012_unit_slot_param(0x3e, 0x0);
  x012_e19(0x3e,0x80);
  iVar1 = 0;
  x012_unit_slot_param(7, 0x0);
  x012_cost_fill(0x14,iVar1,dVar3,iVar5,a4,a5);
  x012_e36(7,3);
  x012_e36(0x1f,3);
  x012_e36(0x20,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x0605F1BC) void f_0605F1BC(int param_1,int param_2,int param_3,int param_4)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  int iVar2;
  dword dVar3;
  dword a1;
  int a2;

  undefined2 *a3;
  int a2_00;
  int a1_00;
  int a4;
  int a5;
  int iVar4;
  
  /* the four actors f_0605E638 runs the script for (r15+0..12 in the original; 11 Nov 2026: never set here, so the
   * call passed stack junk as their ids) */
  pipe_frame[0] = 0x1f;
  pipe_frame[1] = 0x3e;
  pipe_frame[2] = 0x28;
  pipe_frame[3] = 0x20;
  a4 = 0x1f;
  a5 = 0x3e;
  iVar4 = 0x28;
  a1 = 0x245000;
  dVar3 = 0x60638e4;
  bVar1 = false;
  x012_range_from_cost(0x60638e4,0x245000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x012_ai_strategy_item(0x3d,0x4300000,0x4700000,param_4,a4);
  x012_unit_slot_param(0x3d, 0x0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x012_battle_tables_mask(0x60638f8);
  iVar2 = x002_flag_test(0x81b);
  if ((iVar2 == 0) || (iVar2 = x002_flag_test(0xc48), iVar2 != 0)) {
    bVar1 = true;
    x012_ai_strategy_item(0x2a,0x10000000,0x10000000,(int)a3,a4);
  }
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x997;
  a2_00 = 0xc3;
  a1_00 = 0x80;
  iVar2 = a1_00;
  a2 = a2_00;
  x012_round_begin(0x3f,0x80,0xc3);
  x012_cost_fill(0x14,iVar2,a2,(int)a3,a4,a5);
  if (!bVar1) {
    f_0605F4BC();
  }
  (*(volatile u32 *)0x06023B04) = 0x9a2;
  x012_round_begin(0x3f,0x80,0xc3);
  x012_round_begin(0x3f,0x80,0xc3);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_ai_return_home(0x3f,iVar2,a2_00,(int)a3,a4);
  x012_ai_move_and_act(0x3f,iVar2,a2_00,(int)a3);
  dVar3 = 0x4700000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x4100000,-1,0x4700000,1,a4,a5);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  x012_occ_clear();
  iVar2 = 1;
  x012_ai_strategy_magic(7,1,dVar3,iVar4,a4,a5);
  x012_cost_fill(0x1e,iVar2,dVar3,iVar4,a4,a5);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x28, 0x2);
  x012_ai_return_home(0x28,iVar2,dVar3,iVar4,a4);
  x012_e19(0x28,0x80);
  x012_cost_fill(0x14,a1_00,dVar3,iVar4,a4,a5);
  x012_e36(0x20,3);
  x012_e19(0x20,0x80);
  iVar2 = 3;
  x012_ai_trigger_param(0x20,3);
  x012_cost_fill(0x14,iVar2,dVar3,iVar4,a4,a5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x1f, 0x1);
  x012_ai_return_home(0x1f,iVar2,dVar3,iVar4,a4);
  x012_e36(0x1f,3);
  x012_e19(0x1f,0x80);
  x012_ai_trigger_param(0x1f,3);
  x012_unit_set_trigger_mask(0x3e,7);
  x012_e19(0x3e,0x80);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(7,0x3e);
  x012_cost_fill(0x14,iVar2,dVar3,iVar4,a4,a5);
  iVar2 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  x012_unit_slot_param(7, 0x0);
  iVar2 = 0;
  x012_unit_slot_param(0x1f, 0x0);
  x012_cost_fill(0x14,iVar2,dVar3,iVar4,a4,a5);
  x012_e36(0x20,3);
  x012_e36(0x1f,3);
  x012_e36(0x28,3);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  f_0605E638(&(*(u8 *)((u8 *)pipe_frame + 0x0)),4);
  FUN_060703e4(0x3d,7,0x6063d74);
  x012_e36(7,2);
  x012_AI(7,0x3d00000,0x4900000,iVar4,a4);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x3b00000,0x4e00000,iVar4,a4);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x3b00000,0x5000000,iVar4,a4);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

