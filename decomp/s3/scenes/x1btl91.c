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

