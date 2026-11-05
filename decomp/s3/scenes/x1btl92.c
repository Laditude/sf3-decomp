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
  puVar2 = ((u32)0x06009BCC);
  iVar7 = 0;
  iVar5 = 0;
  do {
    (*(code *)((u32)0x0601568A))(0);
    (*(code *)((u32)0x06009ADC))(iVar7);
    (*(code *)puVar2)(0,0,((s32)0x00500000),&(*(int *)((u8 *)pipe_frame + 0xC)));
    (*(int *)((u8 *)pipe_frame + 0xC)) = (*(int *)((u8 *)pipe_frame + 0xC)) + iVar6;
    (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = ((s32)0xFED40000);
    (*(int *)((u8 *)pipe_frame + 0x14)) = (*(int *)((u8 *)pipe_frame + 0x14)) + iVar6;
    uVar4 = (*(code *)((u32)0x06061CDC))(&(*(int *)((u8 *)pipe_frame + 0x0)),&(*(int *)((u8 *)pipe_frame + 0xC)),2,1);
    *(undefined4 *)(((s32)0x060649F0) + iVar5 * 4) = uVar4;
    puVar3 = ((u32)0x06009BCC);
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
    uVar4 = (*(code *)((u32)0x06061CDC))(&(*(int *)((u8 *)pipe_frame + 0x0)),&(*(int *)((u8 *)pipe_frame + 0xC)),2,1);
    *(undefined4 *)(((s32)0x06064A00) + iVar6 * 4) = uVar4;
    puVar2 = ((u32)0x06009BCC);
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
    uVar4 = (*(code *)((u32)0x06061CDC))(&(*(int *)((u8 *)pipe_frame + 0x0)),&(*(int *)((u8 *)pipe_frame + 0xC)),2,1);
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
#define f_0605E06C ((s32 (*)())0x0605E06C)
#define f_0606109C ((s32 (*)())0x0606109C)
#define f_06061740 ((s32 (*)())0x06061740)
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
  iVar2 = x012_unit_path_to(7,param_2,param_3,param_4,in_pr,unaff_r8);
  if (iVar2 != 0) {
    x012_ai_strategy_item(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14),param_4,in_pr);
  }
  FUN_060703e4(0x3d,7,0x6063d74);
  x012_unit_path_to_partial(0x3d,0x80000,0x40000,param_4,in_pr,unaff_r8);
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
    pcVar3 = (code *)0x605e284;
  }
  else {
    if (sVar1 == 2) goto LAB_0605e4e6;
    if (sVar1 == 4) {
      iVar2 = x002_flag_test(0xc46);
      if (iVar2 != 0) goto LAB_0605e4e6;
      x002_flag_set(0xc46);
      pcVar3 = (code *)0x605e6a0;
    }
    else {
      if (sVar1 != 5) goto LAB_0605e4e6;
      pcVar3 = (code *)0x605f1bc;
    }
  }
  (*pcVar3)();
LAB_0605e4e6:
  x002_cutscene_end();
  return 0;
}

