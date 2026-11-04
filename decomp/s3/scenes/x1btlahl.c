/* X1BTLAHL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F3E4(void);
void f_0605F574(void);

ORIG(0x0605F3E4) void f_0605F3E4(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 uVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = ((s32)0x03FA0000);
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = ((s32)0xFF0C0000);
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = ((s32)0x03DA0000);
  (*(code *)((u32)0x06015620))();
  puVar3 = ((u32)0x060624E4);
  puVar1 = ((u32)0x06009BCC);
  iVar8 = 0;
  iVar7 = 0;
  do {
    (*(code *)((u32)0x0601568A))(0);
    (*(code *)((u32)0x06009ADC))(iVar8);
    (*(code *)puVar1)(0,0,((s32)0x00C80000),&(*(int *)((u8 *)pipe_frame + 0xC)));
    (*(int *)((u8 *)pipe_frame + 0xC)) = (*(int *)((u8 *)pipe_frame + 0xC)) + ((s32)0x03F00000);
    (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = ((s32)0xFE980000);
    (*(int *)((u8 *)pipe_frame + 0x14)) = (*(int *)((u8 *)pipe_frame + 0x14)) + ((s32)0x03D00000);
    uVar5 = (*(code *)puVar3)(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(int *)((u8 *)pipe_frame + 0xC)),2,1);
    *(undefined4 *)(((s32)0x060657C0) + iVar7 * 4) = uVar5;
    puVar4 = ((u32)0x060624E4);
    puVar2 = ((u32)0x06009BCC);
    iVar8 = (int)(short)(((s16)0x4000) + (short)iVar8);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 4);
  iVar7 = 0;
  sVar6 = ((s16)0x1000);
  do {
    (*(code *)((u32)0x0601568A))(0);
    (*(code *)((u32)0x06009ADC))((int)sVar6);
    (*(code *)puVar2)(0,0,((s32)0x01180000),&(*(int *)((u8 *)pipe_frame + 0xC)));
    (*(int *)((u8 *)pipe_frame + 0xC)) = (*(int *)((u8 *)pipe_frame + 0xC)) + ((s32)0x03F00000);
    (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = ((s32)0xFF380000);
    (*(int *)((u8 *)pipe_frame + 0x14)) = (*(int *)((u8 *)pipe_frame + 0x14)) + ((s32)0x03D00000);
    uVar5 = (*(code *)puVar4)(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(int *)((u8 *)pipe_frame + 0xC)),2,1);
    *(undefined4 *)(((s32)0x060657D0) + iVar7 * 4) = uVar5;
    puVar3 = ((u32)0x060624E4);
    puVar1 = ((u32)0x06009BCC);
    sVar6 = ((s16)0x4000) + sVar6;
    iVar7 = iVar7 + 1;
  } while (iVar7 < 4);
  iVar7 = 0;
  sVar6 = ((s16)0x2000);
  do {
    (*(code *)((u32)0x0601568A))(0);
    (*(code *)((u32)0x06009ADC))((int)sVar6);
    (*(code *)puVar1)(0,0,((s32)0x00B40000),&(*(int *)((u8 *)pipe_frame + 0xC)));
    (*(int *)((u8 *)pipe_frame + 0xC)) = (*(int *)((u8 *)pipe_frame + 0xC)) + ((s32)0x03F00000);
    (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = (*(undefined4 *)((u8 *)pipe_frame + 0x4));
    (*(int *)((u8 *)pipe_frame + 0x14)) = (*(int *)((u8 *)pipe_frame + 0x14)) + ((s32)0x03D00000);
    uVar5 = (*(code *)puVar3)(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(int *)((u8 *)pipe_frame + 0xC)),2,1);
    *(undefined4 *)(((s32)0x060657E0) + iVar7 * 4) = uVar5;
    sVar6 = ((s16)0x4000) + sVar6;
    iVar7 = iVar7 + 1;
  } while (iVar7 < 4);
  (*(code *)((u32)0x06015650))();
  return;
}

ORIG(0x0605F574) void f_0605F574(void)
{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  
  puVar2 = ((u32)0x060111C0);
  puVar1 = ((u32)0x0606261C);
  iVar6 = 0;
  puVar5 = ((s32)0x060657C0) + 4;
  puVar4 = ((s32)0x060657C0);
  do {
    uVar3 = *puVar4;
    puVar4 = puVar4 + 1;
    (*(code *)puVar1)(uVar3);
    (*(code *)puVar2)(2);
    uVar3 = *puVar5;
    puVar5 = puVar5 + 1;
    (*(code *)puVar1)(uVar3);
    (*(code *)puVar2)(5 - iVar6);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 4);
  (*(code *)((u32)0x0606264C))();
  return;
}

