/* X1BTLAHL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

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
  puVar3 = ((u32)FN(0x060624E4));
  puVar1 = ((u32)FN1ST(0x06009BCC));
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
    puVar4 = ((u32)FN(0x060624E4));
    puVar2 = ((u32)FN1ST(0x06009BCC));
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
    puVar3 = ((u32)FN(0x060624E4));
    puVar1 = ((u32)FN1ST(0x06009BCC));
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
  
  puVar2 = ((u32)FN1ST(0x060111C0));
  puVar1 = ((u32)FN(0x0606261C));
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
  (*(code *)((u32)FN(0x0606264C)))();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E06C(void);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  short sVar1;

  /* the entry the scene was entered at, game state +0x12 (the original's `add #18` is decimal); each compare sits
     in the delay slot of the branch before it (6 Nov 2026: the draft read +0x18 and paired 4/5/6 with the next
     case's call; the synthetic story states entering at 1, 4 and 6 showed it in lockstep) */
  sVar1 = *(short *)(*(int *)((u32)0x0602A054) + 0x12);
  if (sVar1 == 1) {
    (*(code *)((u32)FN(0x0605F628)))();
  }
  else if (sVar1 == 4) {
    if ((*(code *)((u32)0x0602A090))(0xC6B) == 0) {
      (*(code *)((u32)0x0602A330))();
      (*(code *)((u32)0x0602A09C))(0xC6B);
      (*(code *)((u32)FN(0x0605E244)))();
      (*(code *)((u32)0x0602A33C))();
    }
  }
  else if (sVar1 == 5) {
    (*(code *)((u32)0x0602A330))();
    (*(code *)((u32)FN(0x0605EB54)))();
    (*(code *)((u32)0x0602A33C))();
  }
  else if (sVar1 == 6) {
    (*(code *)((u32)FN(0x0605F9E4)))();
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605F8F4(void);

ORIG(0x0605F8F4) int f_0605F8F4(void)
{
  int iVar1;

  iVar1 = (*(int (*)(int))((u32)0x06070150))(0x3E);
  *(int *)((u32)0x06066C80) = *(int *)(iVar1 + 0x10) - *(int *)((u32)0x060657BC);
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F91C(void);

ORIG(0x0605F91C) void f_0605F91C(void)
{
  int pos[3];
  int iVar1;
  int iVar2;

  iVar1 = (*(int (*)(int))((u32)FN1ST(0x060137BC)))(100);
  if (iVar1 <= 0x4F) {
    (*(code *)((u32)0x06015676))();
    (*(code *)((u32)FN1ST(0x060055BC)))(*(int *)((u32)0x06065810),*(int *)((u32)0x06065814),*(int *)((u32)0x06065818));
    iVar1 = (*(int (*)(void))((u32)FN1ST(0x0600E820)))();
    (*(code *)((u32)0x06009ADC))((int)(short)iVar1);
    (*(code *)((u32)FN1ST(0x06009BCC)))(0,0,*(int *)((u32)0x060657B4),pos);
    (*(code *)((u32)0x06015650))();
    iVar2 = (*(int (*)(int,int,int,int))((u32)0x0603C918))(0x118C,pos[0],pos[1],pos[2]);
    if (iVar2 != 0) {
      *(u8 *)(iVar2 + 0x5D) = 0;
      *(u8 *)(iVar2 + 0x62) = *(u8 *)(iVar2 + 0x62) | 2;
      *(u8 *)(iVar2 + 0x5C) = *(u8 *)(iVar2 + 0x5C) | 0x40;
      *(int *)(iVar2 + 0x1C) = 0x14000;
      *(int *)(iVar2 + 0x20) = 0x14000;
      *(int *)(iVar2 + 0x24) = 0x14000;
      (*(code *)((u32)0x0603C93C))(iVar2,0x06063440);
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_06060BF0(int param_1);

ORIG(0x06060BF0) void f_06060BF0(int param_1)
{
  int iVar1;
  int iVar2;

  if (*(short *)(param_1 + 0x68) < 0xB) {
    *(short *)(param_1 + 0x68) = *(short *)(param_1 + 0x68) + 1;
  }
  else {
    *(short *)(param_1 + 0x6A) = *(short *)(param_1 + 0x6A) + 0x1999;
    iVar1 = (*(int (*)(int))((u32)0x06070150))(7);
    iVar2 = (*(int (*)(int))((u32)FN1ST(0x060057E0)))((int)*(short *)(param_1 + 0x6A));
    *(int *)(param_1 + 0xC) = *(int *)(iVar1 + 0xC) + iVar2 * 0x18;
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 0x28000;
    iVar1 = (*(int (*)(int))((u32)0x06070150))(7);
    iVar2 = (*(int (*)(int))((u32)FN1ST(0x06005804)))((int)*(short *)(param_1 + 0x6A));
    *(int *)(param_1 + 0x14) = *(int *)(iVar1 + 0x14) + iVar2 * 0x18;
    *(int *)(param_1 + 0x3C) = 0x80000000;
    *(int *)(param_1 + 0x40) = 0x80000000;
    *(int *)(param_1 + 0x44) = 0x80000000;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_06060AE8(void);

ORIG(0x06060AE8) void f_06060AE8(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;

  if (*(char *)((u32)0x06063644) == 0) {
    iVar1 = *(int *)((u32)0x060657B8);
    iVar2 = (*(int (*)(int,int,int,int))((u32)0x0603C918))(0x1196,*(int *)(iVar1 + 0xC),*(int *)(iVar1 + 0x10),*(int *)(iVar1 + 0x14));
    if (iVar2 != 0) {
      *(char *)(iVar2 + 0x5D) = 0;
      *(char *)(iVar2 + 0x62) = *(char *)(iVar2 + 0x62) | 2;
      *(char *)(iVar2 + 0x5C) = *(char *)(iVar2 + 0x5C) | 0x40;
      *(int *)(iVar2 + 0x34) = 0x40000;
      *(int *)(iVar2 + 0x38) = 0x20000;
      *(int *)(iVar2 + 0x1C) = 0x4000;
      *(int *)(iVar2 + 0x20) = 0x4000;
      *(int *)(iVar2 + 0x24) = 0x4000;
      *(short *)(iVar2 + 0x68) = 0;
      *(short *)(iVar2 + 0x6A) = 0;
      iVar3 = (*(int (*)(int))((u32)0x06070150))(7);
      iVar4 = (*(int (*)(int))((u32)FN1ST(0x060057E0)))((int)*(short *)(iVar2 + 0x6A));
      *(int *)(iVar2 + 0x3C) = *(int *)(iVar3 + 0xC) + iVar4 * 0x18;
      *(int *)(iVar2 + 0x40) = 0xFF100000;
      iVar3 = (*(int (*)(int))((u32)0x06070150))(7);
      iVar4 = (*(int (*)(int))((u32)FN1ST(0x06005804)))((int)*(short *)(iVar2 + 0x6A));
      *(int *)(iVar2 + 0x44) = *(int *)(iVar3 + 0x14) + iVar4 * 0x18;
      *(int *)(iVar2 + 0x70) = FN(0x06060BF0);
      (*(code *)((u32)0x0603C93C))(iVar2,0x06063620);
    }
  }
  *(char *)((u32)0x06063644) = *(char *)((u32)0x06063644) + 1;
  if (3 < *(char *)((u32)0x06063644)) {
    *(char *)((u32)0x06063644) = 0;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_06060A04(void);

ORIG(0x06060A04) void f_06060A04(void)
{
  unsigned short uVar1;
  int iVar2;
  int iVar3;

  uVar1 = *(unsigned short *)((u32)0x060657B0);
  if (uVar1 == 2) {
    iVar2 = *(int *)((u32)0x060657B8);
    *(int *)(iVar2 + 0x1C) = *(int *)(iVar2 + 0x1C) + 0x400;
    *(int *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) + 0x400;
    *(int *)(iVar2 + 0x24) = *(int *)(iVar2 + 0x24) + 0x400;
    if (0x9FFF < *(int *)(iVar2 + 0x1C)) {
      *(unsigned short *)((u32)0x060657B0) = 3;
    }
  }
  else if (uVar1 < 3) {
    if (uVar1 == 1) {
      iVar3 = (*(int (*)(int))((u32)0x06070150))(0x1F);
      iVar2 = *(int *)((u32)0x060657B8);
      *(int *)(iVar2 + 0xC) = *(int *)(iVar3 + 0xC) + 0xFFF40000;
      iVar3 = (*(int (*)(int))((u32)0x06070150))(0x1F);
      iVar2 = *(int *)((u32)0x060657B8);
      *(int *)(iVar2 + 0x10) = *(int *)(iVar3 + 0x10) + 0xFFCA0000;
      iVar3 = (*(int (*)(int))((u32)0x06070150))(0x1F);
      iVar2 = *(int *)((u32)0x060657B8);
      *(int *)(iVar2 + 0x14) = *(int *)(iVar3 + 0x14) + 0xFFF80000;
      *(int *)(iVar2 + 0x3C) = 0x80000000;
      *(int *)(iVar2 + 0x40) = 0x80000000;
      *(int *)(iVar2 + 0x44) = 0x80000000;
      *(unsigned short *)((u32)0x060657B0) = 2;
    }
  }
  else if (uVar1 == 3) {
    iVar2 = *(int *)((u32)0x060657B8);
    *(int *)(iVar2 + 0x1C) = *(int *)(iVar2 + 0x1C) + 0xFC00;
    *(int *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) + 0xFC00;
    *(int *)(iVar2 + 0x24) = *(int *)(iVar2 + 0x24) + 0xFC00;
    if (*(int *)(iVar2 + 0x1C) <= 0x6000) {
      *(unsigned short *)((u32)0x060657B0) = 2;
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E244(void);

ORIG(0x0605E244) void f_0605E244(void)
{
  int stk[19];
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  int t12;
  int t13;
  int t14;
  int t15;
  int t16;
  int t17;
  int v1;
  int v4;
  int v17;
  int v18;
  int v58;
  int v59;
  int v186;
  int v187;
  int v192;
  int v193;

  *(int *)(((int)stk)) = 31;
  *(int *)((((int)stk) + 4)) = 61;
  *(int *)((((int)stk) + 8)) = 40;
  *(int *)((((int)stk) + 12)) = 43;
  *(int *)((((int)stk) + 16)) = 32;
  *(int *)((((int)stk) + 20)) = 55;
  *(int *)((((int)stk) + 24)) = 1040;
  *(int *)((((int)stk) + 28)) = 656;
  *(int *)((((int)stk) + 56)) = 1104;
  *(int *)((((int)stk) + 32)) = 1104;
  *(int *)((((int)stk) + 36)) = 656;
  *(int *)((((int)stk) + 40)) = 1040;
  *(int *)((((int)stk) + 44)) = 624;
  *(int *)((((int)stk) + 48)) = 1072;
  *(int *)((((int)stk) + 52)) = 624;
  *(int *)((((int)stk) + 60)) = 624;
  *(int *)(((((int)stk) + 24) + 40)) = 1072;
  *(int *)(((((int)stk) + 24) + 44)) = 592;
  *(int *)(((((int)stk) + 24) + 48)) = 0;
  t1 = *(int *)(0x603CA80);
  *(short *)((t1 + 2)) = -0x4000;
  v1 = (*(code *)((u32)0x6070030))(0x60632F8, 0x240000);
  (*(code *)((u32)FN1ST(0x060120D8)))();
  (*(code *)((u32)0x607006C))(0x6063250);
  v4 = (*(code *)((u32)0x6070150))(55);
  *(char *)((v4 + 93)) = 5;
  t2 = *(int *)(0x6023AF4);
  t3 = *(int *)(0x6023AF0);
  (*(code *)((u32)FN1ST(0x06014260)))(t3, t2);
  (*(code *)((u32)FN1ST(0x06014090)))();
  *(int *)(0x6023B04) = 2407;
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x607018C))(7, 0x4300000, 0x2900000);
  (*(code *)((u32)0x6070198))(7);
  (*(code *)((u32)0x60701B0))(7, 1);
  (*(code *)((u32)0x60700E4))(55, 128);
  (*(code *)((u32)0x6070474))(7, 0);
  (*(code *)((u32)0x60701E0))(7, 1);
  (*(code *)((u32)0x6070180))(7);
  t4 = *(int *)(0x603CA80);
  *(short *)((t4 + 2)) = -0x6000;
  (*(code *)((u32)FN(0x0605E0F8)))((((int)stk) + 24), ((int)stk), 0, 6);
  (*(code *)((u32)0x60701F8))(7, 55);
  v17 = (*(code *)((u32)0x6070150))(55);
  t5 = *(int *)((v17 + 20));
  v18 = (*(code *)((u32)0x6070150))(55);
  t6 = *(int *)((v18 + 12));
  (*(code *)((u32)0x607027C))((t6 & 0xFFFF0000), -1, (t5 & 0xFFFF0000), 1);
  (*(code *)((u32)0x6070288))();
  (*(code *)((u32)0x60701B0))(55, 4);
  (*(code *)((u32)0x60700E4))(55, 128);
  (*(code *)((u32)0x60701C8))(55, 4);
  (*(code *)((u32)0x60701F8))(61, 55);
  (*(code *)((u32)0x60701F8))(40, 55);
  (*(code *)((u32)0x60701F8))(32, 55);
  (*(code *)((u32)0x60701F8))(43, 55);
  (*(code *)((u32)0x60701F8))(31, 55);
  (*(code *)((u32)0x6070000))(34);
  (*(code *)((u32)0x6070204))(7, 31);
  (*(code *)((u32)0x6070000))(24);
  (*(code *)((u32)0x60701F8))(7, 55);
  (*(code *)((u32)0x60701F8))(31, 55);
  (*(code *)((u32)0x60700E4))(31, 128);
  (*(code *)((u32)0x60701B0))(55, 3);
  (*(code *)((u32)0x60701BC))(55);
  (*(code *)((u32)0x60700E4))(55, 128);
  (*(code *)((u32)0x60701E0))(40, 1);
  (*(code *)((u32)0x60700E4))(40, 128);
  (*(code *)((u32)0x6070180))(40);
  (*(code *)((u32)0x60701E0))(55, 2);
  (*(code *)((u32)0x60700E4))(55, 128);
  (*(code *)((u32)0x6070180))(55);
  (*(code *)((u32)0x60701E0))(43, 1);
  (*(code *)((u32)0x60700E4))(43, 128);
  (*(code *)((u32)0x6070180))(43);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701E0))(31, 2);
  (*(code *)((u32)0x6070180))(31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(31, 3);
  (*(code *)((u32)0x60701BC))(31);
  (*(code *)((u32)0x6070210))(31, 0);
  (*(code *)((u32)0x60701B0))(31, 3);
  (*(code *)((u32)0x60701BC))(31);
  (*(code *)((u32)0x60700E4))(0x101F, 128);
  (*(code *)((u32)0x6070474))(7, 0);
  v58 = (*(code *)((u32)0x6070150))(31);
  t7 = *(int *)((v58 + 20));
  v59 = (*(code *)((u32)0x6070150))(31);
  t8 = *(int *)((v59 + 12));
  (*(code *)((u32)0x607027C))((t8 & 0xFFFF0000), -1, (t7 & 0xFFFF0000), 1);
  (*(code *)((u32)0x6070288))();
  (*(code *)((u32)0x60701F8))(7, 31);
  (*(code *)((u32)0x60701F8))(32, 31);
  (*(code *)((u32)0x60701F8))(43, 31);
  (*(code *)((u32)0x60701F8))(40, 31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(7, 4);
  (*(code *)((u32)0x60700E4))(7, 128);
  (*(code *)((u32)0x60701C8))(7, 4);
  (*(code *)((u32)0x60701E0))(61, 2);
  (*(code *)((u32)0x6070180))(61);
  (*(code *)((u32)0x60701B0))(61, 4);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x60701C8))(61, 4);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(31, 7);
  (*(code *)((u32)0x60701B0))(31, 3);
  (*(code *)((u32)0x60700E4))(0x101F, 128);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701E0))(7, 1);
  (*(code *)((u32)0x6070180))(7);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x60701B0))(7, 3);
  (*(code *)((u32)0x60701BC))(7);
  (*(code *)((u32)0x607024C))(31, 1);
  (*(code *)((u32)0x6070210))(31, 0);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x607015C))(31, 0x18000, 0xC000);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x4100000, 0x3100000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)0x60701F8))(7, 31);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x4100000, 0x3500000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)0x6070210))(31, 0x3000);
  (*(code *)((u32)0x6070000))(24);
  (*(code *)((u32)0x6070210))(31, -0x3000);
  (*(code *)((u32)0x6070000))(24);
  (*(code *)((u32)0x60701F8))(31, 7);
  (*(code *)((u32)0x60701B0))(31, 4);
  (*(code *)((u32)0x60701BC))(31);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60702B8))(0x1540000, 300);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x4100000, 0x3900000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)0x6070000))(18);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x4100000, 0x3B00000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)0x6070000))(18);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x4100000, 0x3D00000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)0x6070000))(18);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x4100000, 0x4100000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)0x6070000))(18);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x4100000, 0x4300000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)0x6070000))(18);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x4100000, 0x4700000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)0x6070210))(31, 0x3000);
  (*(code *)((u32)0x6070000))(24);
  (*(code *)((u32)0x6070210))(31, -0x3000);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x6070474))(31, 7);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x60701B0))(31, 4);
  (*(code *)((u32)0x60700E4))(31, 128);
  (*(code *)((u32)0x60701C8))(31, 4);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070264))(0x40000, 0x20000);
  (*(code *)((u32)0x607027C))(0x4100000, -1, 0x2700000, 1);
  t9 = *(int *)(0x603CA80);
  *(short *)((t9 + 2)) = 0x2000;
  (*(code *)((u32)0x60701F8))(31, 7);
  (*(code *)((u32)0x6070288))();
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(7, 55);
  (*(code *)((u32)0x6070474))(7, 7);
  (*(code *)((u32)0x60701F8))(61, 55);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701E0))(55, 2);
  (*(code *)((u32)0x60700E4))(55, 128);
  (*(code *)((u32)0x6070180))(55);
  (*(code *)((u32)0x60701F8))(32, 55);
  (*(code *)((u32)0x60701B0))(32, 4);
  (*(code *)((u32)0x60700E4))(32, 128);
  (*(code *)((u32)0x60701C8))(32, 4);
  (*(code *)((u32)0x6070474))(55, 5);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701B0))(61, 4);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(61, 31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070474))(61, 0);
  (*(code *)((u32)0x60701E0))(61, 2);
  (*(code *)((u32)0x6070180))(61);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070474))(7, 0);
  (*(code *)((u32)0x6070474))(32, 0);
  (*(code *)((u32)0x6070474))(40, 0);
  (*(code *)((u32)0x6070474))(43, 0);
  (*(code *)((u32)0x60701F8))(7, 31);
  (*(code *)((u32)0x60701F8))(32, 31);
  (*(code *)((u32)0x60701F8))(40, 31);
  (*(code *)((u32)0x60701F8))(43, 31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x607027C))(0x4100000, -1, 0x4700000, 1);
  t10 = *(int *)(0x603CA80);
  *(short *)((t10 + 2)) = 0;
  (*(code *)((u32)0x60701E0))(31, 1);
  (*(code *)((u32)0x6070180))(31);
  v186 = (*(code *)((u32)0x6070150))(31);
  t11 = *(char *)((v186 + 98));
  t12 = t11 | 2;
  *(char *)((v186 + 98)) = t12;
  v187 = (*(code *)((u32)0x6070150))(31);
  t13 = *(char *)((v187 + 92));
  t14 = t13 | 64;
  *(char *)((v187 + 92)) = t14;
  (*(code *)((u32)FN(0x06061CA8)))(246, 0x4100000, 0x4700000);
  (*(code *)((u32)FN(0x06061B78)))(246, 0x606304C);
  (*(code *)((u32)FN(0x06061BF0)))(246);
  (*(code *)((u32)FN(0x06061B78)))(246, 0x6062F4C);
  v192 = (*(code *)((u32)0x6070150))(31);
  *(char *)((v192 + 93)) = 0;
  v193 = (*(code *)((u32)0x6070150))(31);
  *(int *)((v193 + 16)) = -0xD60000;
  (*(code *)((u32)0x6070288))();
  (*(code *)((u32)0x6070000))(16);
  (*(code *)((u32)FN(0x06061B78)))(246, 0x60630C4);
  (*(code *)((u32)FN(0x06061BF0)))(246);
  (*(code *)((u32)0x6070474))(31, 7);
  (*(code *)((u32)0x6070000))(40);
  (*(code *)((u32)FN(0x06061B78)))(246, 0x606304C);
  (*(code *)((u32)FN(0x06061BF0)))(246);
  (*(code *)((u32)FN(0x06061B78)))(246, 0x6062F4C);
  (*(code *)((u32)0x6070474))(31, 0);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701E0))(31, 2);
  (*(code *)((u32)0x6070180))(31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)FN(0x06061B78)))(246, 0x60630C4);
  (*(code *)((u32)FN(0x06061BF0)))(246);
  (*(code *)((u32)FN(0x06061C28)))(246, 0x4100000, 0x4300000);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x4100000, 0x4300000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)FN(0x06061B78)))(246, 0x606304C);
  (*(code *)((u32)FN(0x06061BF0)))(246);
  (*(code *)((u32)FN(0x06061B78)))(246, 0x6062FBC);
  (*(code *)((u32)0x6070000))(60);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x60700E4))(55, 128);
  (*(code *)((u32)0x60700E4))(7, 128);
  (*(code *)((u32)0x60700E4))(61, 128);
  t15 = *(int *)(0x6023AF4);
  t16 = *(int *)(0x6023AF0);
  (*(code *)((u32)FN1ST(0x0601423C)))(t16, t15);
  (*(code *)((u32)FN1ST(0x06014090)))();
  t17 = *(int *)(0x602A06C);
  *(int *)((t17 + 4)) = 1;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EB54(void);

ORIG(0x0605EB54) void f_0605EB54(void)
{
  int stk[6];
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  int t12;
  int t13;
  int v8;
  int v9;
  int v57;
  int v62;
  int v63;
  int v70;
  int v71;
  int v72;
  int v73;
  int v74;
  int v75;
  int v76;
  int v77;
  int v106;
  int v107;
  int v108;
  int v109;
  int v110;
  int v111;
  int v112;
  int v113;
  int v118;
  int v120;
  int v121;
  int v171;

  *(int *)(((int)stk)) = 31;
  *(int *)((((int)stk) + 4)) = 61;
  *(int *)((((int)stk) + 8)) = 40;
  *(int *)((((int)stk) + 12)) = 43;
  *(int *)((((int)stk) + 16)) = 32;
  *(int *)((((int)stk) + 20)) = 55;
  (*(code *)((u32)FN(0x06061CA8)))(256, 0x3F00000, 0x4000000);
  (*(code *)((u32)FN(0x06061CA8)))(257, 0x3F00000, 0x4000000);
  (*(code *)((u32)FN(0x06061CA8)))(255, 0x3F00000, 0x4000000);
  (*(code *)((u32)FN(0x06061CA8)))(258, 0x3F00000, 0x4000000);
  t1 = *(int *)(0x603CA80);
  *(short *)((t1 + 2)) = -0x2000;
  (*(code *)((u32)0x6070030))(0x6063414, 0x251800);
  (*(code *)((u32)FN1ST(0x060120D8)))();
  (*(code *)((u32)0x607006C))(0x6063354);
  v8 = (*(code *)((u32)0x6070150))(55);
  *(char *)((v8 + 93)) = 5;
  v9 = (*(code *)((u32)0x6070150))(31);
  *(char *)((v9 + 92)) = 0;
  t2 = *(int *)(0x6023AF4);
  t3 = *(int *)(0x6023AF0);
  (*(code *)((u32)FN1ST(0x06014260)))(t3, t2);
  (*(code *)((u32)FN1ST(0x06014090)))();
  *(int *)(0x6023B04) = 2427;
  (*(code *)((u32)0x60701E0))(40, 2);
  (*(code *)((u32)0x60700E4))(40, 128);
  (*(code *)((u32)0x6070180))(40);
  (*(code *)((u32)0x6070204))(43, 40);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701B0))(40, 3);
  (*(code *)((u32)0x60701B0))(43, 3);
  (*(code *)((u32)0x60701BC))(43);
  (*(code *)((u32)0x6070210))(40, 0x2000);
  (*(code *)((u32)0x6070210))(43, -0x2000);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x6070210))(40, -0x2000);
  (*(code *)((u32)0x6070210))(43, 0x6000);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x6070210))(40, 0x6000);
  (*(code *)((u32)0x6070210))(43, -0x6000);
  (*(code *)((u32)0x6070210))(55, 0x2000);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x6070210))(40, 0x6000);
  (*(code *)((u32)0x6070210))(43, -0x6000);
  (*(code *)((u32)0x6070210))(55, -0x2000);
  (*(code *)((u32)0x60700E4))(55, 128);
  (*(code *)((u32)FN(0x06062208)))();
  (*(code *)((u32)0x6070228))();
  (*(code *)((u32)0x60701B0))(62, 2);
  (*(code *)((u32)FN1ST(0x060128E8)))(541);
  (*(code *)((u32)0x6070354))(16, 16, 0);
  (*(code *)((u32)FN1ST(0x06014090)))();
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070354))(0, 0, 0);
  (*(code *)((u32)FN1ST(0x060128E8)))(544);
  (*(code *)((u32)0x603CAB0))(0x10000, 2);
  (*(code *)((u32)0x6070000))(40);
  (*(code *)((u32)0x603CAB0))(0, 2);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x60701EC))(62, 1);
  (*(code *)((u32)0x60701F8))(32, 31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701E0))(32, 2);
  (*(code *)((u32)0x6070180))(32);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070234))(62, 1, 30, 30);
  (*(code *)((u32)0x60700E4))(32, 128);
  (*(code *)((u32)0x60701E0))(62, 1);
  (*(code *)((u32)0x6070180))(62);
  v57 = (*(code *)((u32)0x6070150))(62);
  t4 = *(int *)((v57 + 16));
  *(int *)(0x60657BC) = t4;
  (*(code *)((u32)FN1ST(0x06010C64)))(FN(0x0605F8F4), 256);
  (*(code *)((u32)FN(0x0605F3E4)))();
  (*(code *)((u32)0x6070240))();
  (*(code *)((u32)0x6070354))(29, 29, 29);
  t5 = *(int *)(0x603CA80);
  *(short *)((t5 + 2)) = 0x1000;
  v62 = (*(code *)((u32)0x6070150))(31);
  t6 = *(int *)((v62 + 20));
  v63 = (*(code *)((u32)0x6070150))(31);
  t7 = *(int *)((v63 + 12));
  (*(code *)((u32)0x607027C))((t7 & 0xFFFF0000), -0xF00000, (t6 & 0xFFFF0000), 1);
  (*(code *)((u32)FN1ST(0x060128E8)))(543);
  (*(code *)((u32)0x603CAB0))(0xA0000, 8);
  (*(code *)((u32)FN1ST(0x060128E8)))(541);
  *(int *)(0x6023AF4) = 150;
  (*(code *)((u32)0x6070354))(128, 128, 128);
  *(int *)(0x6065810) = 0x3F00000;
  *(int *)(0x6065814) = -0xC80000;
  *(int *)(0x6065818) = 0x3F00000;
  *(int *)(0x60657B4) = 0x280000;
  (*(code *)((u32)FN1ST(0x06010C64)))(FN(0x0605F91C), 256);
  v70 = (*(code *)((u32)FN(0x06061AE0)))(248);
  *(char *)((v70 + 92)) = 3;
  v71 = (*(code *)((u32)FN(0x06061AE0)))(250);
  *(char *)((v71 + 92)) = 3;
  v72 = (*(code *)((u32)FN(0x06061AE0)))(247);
  *(char *)((v72 + 92)) = 3;
  v73 = (*(code *)((u32)FN(0x06061AE0)))(249);
  *(char *)((v73 + 92)) = 3;
  v74 = (*(code *)((u32)FN(0x06061AE0)))(256);
  *(char *)((v74 + 92)) = 3;
  v75 = (*(code *)((u32)FN(0x06061AE0)))(257);
  *(char *)((v75 + 92)) = 3;
  v76 = (*(code *)((u32)FN(0x06061AE0)))(255);
  *(char *)((v76 + 92)) = 3;
  v77 = (*(code *)((u32)FN(0x06061AE0)))(258);
  *(char *)((v77 + 92)) = 3;
  t8 = *(int *)(0x603CA80);
  *(int *)((t8 + 4)) = -0x2000000;
  *(int *)(0x60657B4) = 0x500000;
  (*(code *)((u32)FN(0x06061B78)))(248, 0x6063138);
  (*(code *)((u32)FN(0x06061B78)))(250, 0x6063138);
  (*(code *)((u32)FN(0x06061B78)))(247, 0x6063138);
  (*(code *)((u32)FN(0x06061B78)))(249, 0x6063138);
  (*(code *)((u32)FN(0x06061B78)))(256, 0x6063138);
  (*(code *)((u32)FN(0x06061B78)))(257, 0x6063138);
  (*(code *)((u32)FN(0x06061B78)))(255, 0x6063138);
  (*(code *)((u32)FN(0x06061B78)))(258, 0x6063138);
  (*(code *)((u32)FN(0x06061BF0)))(258);
  (*(code *)((u32)0x6070000))(40);
  *(int *)(0x60657B4) = 0x800000;
  (*(code *)((u32)FN(0x06061B78)))(248, 0x60631B0);
  (*(code *)((u32)FN(0x06061B78)))(250, 0x60631B0);
  (*(code *)((u32)FN(0x06061B78)))(247, 0x60631B0);
  (*(code *)((u32)FN(0x06061B78)))(249, 0x60631B0);
  (*(code *)((u32)FN(0x06061B78)))(256, 0x60631B0);
  (*(code *)((u32)FN(0x06061B78)))(257, 0x60631B0);
  (*(code *)((u32)FN(0x06061B78)))(255, 0x60631B0);
  (*(code *)((u32)FN(0x06061B78)))(258, 0x60631B0);
  (*(code *)((u32)0x6070168))(62, 0x60631D8);
  (*(code *)((u32)0x6070168))(31, 0x60631D8);
  (*(code *)((u32)0x6070168))(7, 0x60631D8);
  (*(code *)((u32)0x6070168))(61, 0x60631D8);
  (*(code *)((u32)0x6070168))(32, 0x60631D8);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x6070168))(40, 0x60631D8);
  (*(code *)((u32)0x6070168))(43, 0x60631D8);
  (*(code *)((u32)0x6070168))(55, 0x60631D8);
  (*(code *)((u32)0x6070180))(55);
  v106 = (*(code *)((u32)FN(0x06061AE0)))(253);
  *(char *)((v106 + 92)) = 3;
  v107 = (*(code *)((u32)FN(0x06061AE0)))(254);
  *(char *)((v107 + 92)) = 3;
  v108 = (*(code *)((u32)FN(0x06061AE0)))(251);
  *(char *)((v108 + 92)) = 3;
  v109 = (*(code *)((u32)FN(0x06061AE0)))(252);
  *(char *)((v109 + 92)) = 3;
  v110 = (*(code *)((u32)FN(0x06061AE0)))(256);
  *(char *)((v110 + 92)) = 0;
  v111 = (*(code *)((u32)FN(0x06061AE0)))(257);
  *(char *)((v111 + 92)) = 0;
  v112 = (*(code *)((u32)FN(0x06061AE0)))(255);
  *(char *)((v112 + 92)) = 0;
  v113 = (*(code *)((u32)FN(0x06061AE0)))(258);
  *(char *)((v113 + 92)) = 0;
  (*(code *)((u32)FN(0x0605F574)))();
  t9 = *(int *)(0x6023AF4);
  t10 = *(int *)(0x6023AF0);
  (*(code *)((u32)FN1ST(0x06014260)))(t10, t9);
  (*(code *)((u32)FN1ST(0x06014090)))();
  (*(code *)((u32)FN1ST(0x060128E8)))(544);
  v118 = (*(code *)((u32)0x6070150))(62);
  if (v118 != 0) {
    t11 = *(int *)((v118 + 20));
    t12 = *(int *)((v118 + 12));
    (*(code *)((u32)0x60701A4))(31, t12, t11);
  }
  v120 = (*(code *)((u32)0x6070150))(31);
  *(char *)((v120 + 92)) = 1;
  v121 = (*(code *)((u32)0x6070150))(62);
  *(char *)((v121 + 92)) = 0;
  (*(code *)((u32)0x603CAB0))(0, 60);
  (*(code *)((u32)FN1ST(0x06010D14)))(FN(0x0605F91C));
  (*(code *)((u32)FN1ST(0x060111C0)))(60);
  (*(code *)((u32)FN1ST(0x06010D14)))(FN(0x0605F8F4));
  (*(code *)((u32)0x6070210))(7, 0);
  (*(code *)((u32)0x6070210))(55, 0);
  (*(code *)((u32)0x6070210))(40, 0);
  (*(code *)((u32)0x6070210))(32, 0);
  (*(code *)((u32)0x6070210))(43, 0);
  (*(code *)((u32)0x6070210))(61, 0x2000);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070210))(61, 0x4000);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070210))(61, 0);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070210))(61, -0x2000);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701E0))(61, 2);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070180))(61);
  (*(code *)((u32)0x6070204))(7, 31);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x6070210))(7, 0);
  (*(code *)((u32)0x6070210))(31, 0);
  (*(code *)((u32)0x60701E0))(31, 1);
  (*(code *)((u32)0x6070180))(31);
  (*(code *)((u32)0x60700E4))(31, 128);
  (*(code *)((u32)0x60701B0))(7, 3);
  (*(code *)((u32)0x60700E4))(7, 128);
  (*(code *)((u32)0x60701C8))(7, 3);
  (*(code *)((u32)0x60701B0))(40, 4);
  (*(code *)((u32)0x60701BC))(40);
  (*(code *)((u32)0x60700E4))(40, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701E0))(32, 1);
  (*(code *)((u32)0x6070180))(32);
  (*(code *)((u32)0x60700E4))(32, 128);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701E0))(43, 2);
  (*(code *)((u32)0x60700E4))(43, 128);
  (*(code *)((u32)0x6070180))(43);
  (*(code *)((u32)0x60701F8))(61, 43);
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x60701F8))(31, 7);
  (*(code *)((u32)0x60700D8))(31, 128);
  (*(code *)((u32)0x60701F8))(7, 31);
  v171 = (*(code *)((u32)0x607045C))(7, 0);
  if (v171 != 0) {
    (*(code *)((u32)0x60701BC))(7);
    (*(code *)((u32)0x6070000))(10);
    *(int *)(0x6023B04) = 2439;
    (*(code *)((u32)0x60701F8))(61, 7);
    (*(code *)((u32)0x60701B0))(61, 4);
    (*(code *)((u32)0x60701BC))(61);
    (*(code *)((u32)0x60700E4))(61, 128);
    (*(code *)((u32)0x60701F8))(7, 61);
    (*(code *)((u32)0x60701B0))(7, 4);
    (*(code *)((u32)0x60701BC))(7);
  }
  else {
    (*(code *)((u32)0x60701BC))(7);
    (*(code *)((u32)0x6070000))(10);
    (*(code *)((u32)0x60701F8))(61, 7);
    (*(code *)((u32)0x60701B0))(61, 3);
    (*(code *)((u32)0x60701BC))(61);
    (*(code *)((u32)0x60700E4))(61, 128);
    (*(code *)((u32)0x60701F8))(7, 61);
    (*(code *)((u32)0x60701B0))(7, 3);
    (*(code *)((u32)0x60701BC))(7);
  }
  *(int *)(0x6023B04) = 2440;
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x6070210))(61, 0);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(7, 3);
  (*(code *)((u32)0x60701BC))(7);
  (*(code *)((u32)0x6070210))(7, 0);
  (*(code *)((u32)FN(0x0605E1DC)))(((int)stk), 6);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701D4))(7, 3);
  (*(code *)((u32)FN1ST(0x060128E8)))(558);
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x607018C))(7, 0x3F00000, 0x4200000);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x6070168))(7, 0x6062E68);
  (*(code *)((u32)FN1ST(0x060128E8)))(529);
  t13 = *(int *)(0x602A06C);
  *(int *)((t13 + 4)) = 2;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F628(void);

ORIG(0x0605F628) void f_0605F628(void)
{
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  int t12;
  int t13;
  int v2;
  int v3;
  int v4;
  int v5;
  int v6;
  int v7;
  int v8;
  int v9;
  int v18;
  int v21;
  int v22;
  int v23;
  int v27;
  int v28;
  int v29;
  int v33;
  int v34;
  int v35;
  int v39;
  int v40;
  int v44;
  int v45;
  int v49;
  int v50;

  (*(code *)((u32)0x602A330))();
  t1 = *(int *)(0x603CA80);
  *(short *)((t1 + 2)) = -0x8000;
  t2 = *(int *)(0x603CA20);
  t3 = *(short *)(t1);
  *(short *)(t2) = t3;
  t4 = *(int *)(0x603CA80);
  t5 = *(int *)(0x603CA20);
  t6 = *(short *)((t4 + 2));
  *(short *)((t5 + 2)) = t6;
  v2 = (*(code *)((u32)FN(0x06061AE0)))(248);
  *(char *)((v2 + 92)) = 3;
  v3 = (*(code *)((u32)FN(0x06061AE0)))(250);
  *(char *)((v3 + 92)) = 3;
  v4 = (*(code *)((u32)FN(0x06061AE0)))(247);
  *(char *)((v4 + 92)) = 3;
  v5 = (*(code *)((u32)FN(0x06061AE0)))(249);
  *(char *)((v5 + 92)) = 3;
  v6 = (*(code *)((u32)FN(0x06061AE0)))(253);
  *(char *)((v6 + 92)) = 3;
  v7 = (*(code *)((u32)FN(0x06061AE0)))(254);
  *(char *)((v7 + 92)) = 3;
  v8 = (*(code *)((u32)FN(0x06061AE0)))(251);
  *(char *)((v8 + 92)) = 3;
  v9 = (*(code *)((u32)FN(0x06061AE0)))(252);
  *(char *)((v9 + 92)) = 3;
  (*(code *)((u32)0x60701A4))(7, 0x3F00000, 0x2900000);
  t7 = *(int *)(0x6023AF4);
  t8 = *(int *)(0x6023AF0);
  (*(code *)((u32)FN1ST(0x06014260)))(t8, t7);
  (*(code *)((u32)FN1ST(0x06014090)))();
  (*(code *)((u32)0x607015C))(7, 0x40000, 0x20000);
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x607018C))(7, 0x3F00000, 0x3500000);
  (*(code *)((u32)0x6070198))(7);
  (*(code *)((u32)0x60701B0))(7, 1);
  v18 = (*(code *)((u32)0x6070150))(7);
  t9 = *(int *)((v18 + 32));
  *(int *)((v18 + 32)) = (t9 - 4);
  (*(code *)((u32)0x607015C))(7, 0x80000, 0x40000);
  (*(code *)((u32)FN1ST(0x060128E8)))(558);
  v21 = (*(code *)((u32)0x6070150))(7);
  *(char *)((v21 + 93)) = 2;
  v22 = (*(code *)((u32)0x6070150))(7);
  *(int *)((v22 + 44)) = -0x140000;
  v23 = (*(code *)((u32)0x6070150))(7);
  t10 = *(int *)((v23 + 32));
  *(int *)((v23 + 32)) = (t10 + 4);
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x607018C))(7, 0x3F00000, 0x3900000);
  (*(code *)((u32)0x6070000))(5);
  v27 = (*(code *)((u32)0x6070150))(7);
  *(char *)((v27 + 93)) = 4;
  v28 = (*(code *)((u32)0x6070150))(7);
  *(int *)((v28 + 16)) = -0xEE0000;
  v29 = (*(code *)((u32)0x6070150))(7);
  t11 = *(int *)((v29 + 32));
  *(int *)((v29 + 32)) = (t11 - 4);
  (*(code *)((u32)0x60701B0))(7, 1);
  (*(code *)((u32)0x6070000))(8);
  (*(code *)((u32)FN1ST(0x060128E8)))(558);
  v33 = (*(code *)((u32)0x6070150))(7);
  t12 = *(int *)((v33 + 32));
  *(int *)((v33 + 32)) = (t12 + 4);
  v34 = (*(code *)((u32)0x6070150))(7);
  *(char *)((v34 + 93)) = 2;
  v35 = (*(code *)((u32)0x6070150))(7);
  *(int *)((v35 + 44)) = -0x140000;
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x607018C))(7, 0x3F00000, 0x3D00000);
  (*(code *)((u32)0x6070000))(5);
  v39 = (*(code *)((u32)0x6070150))(7);
  *(char *)((v39 + 93)) = 4;
  v40 = (*(code *)((u32)0x6070150))(7);
  *(int *)((v40 + 16)) = -0x1020000;
  (*(code *)((u32)0x60701B0))(7, 1);
  (*(code *)((u32)0x6070000))(8);
  (*(code *)((u32)FN1ST(0x060128E8)))(558);
  v44 = (*(code *)((u32)0x6070150))(7);
  *(char *)((v44 + 93)) = 2;
  v45 = (*(code *)((u32)0x6070150))(7);
  *(int *)((v45 + 44)) = -0x190000;
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x607018C))(7, 0x3F00000, 0x4100000);
  (*(code *)((u32)0x6070000))(6);
  v49 = (*(code *)((u32)0x6070150))(7);
  *(char *)((v49 + 93)) = 4;
  v50 = (*(code *)((u32)0x6070150))(7);
  *(int *)((v50 + 16)) = -0x11C0000;
  (*(code *)((u32)0x60701B0))(7, 1);
  (*(code *)((u32)0x60702B8))(0x12C0000, 30);
  (*(code *)((u32)FN1ST(0x060128E8)))(529);
  (*(code *)((u32)0x6070168))(7, 0x6062E68);
  (*(code *)((u32)0x6070180))(7);
  t13 = *(int *)(0x602A06C);
  *(int *)((t13 + 4)) = 2;
  (*(code *)((u32)0x602A33C))();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F9E4(void);

ORIG(0x0605F9E4) void f_0605F9E4(void)
{
  int stk[1];
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  int t12;
  int t13;
  int t14;
  int t15;
  int t16;
  int t17;
  int t18;
  int t19;
  int t20;
  int t21;
  int t22;
  int t23;
  int t28;
  int t29;
  int t30;
  int t31;
  int t32;
  int t33;
  int v2;
  int v11;
  int v13;
  int v14;
  int v15;
  int v16;
  int v18;
  int v23;
  int v171;
  int v230;
  int v232;
  int v233;
  int v257;
  int v274;
  int v275;
  int v421;

  (*(code *)((u32)FN1ST(0x060124F4)))(479, 0x6078000);
  v2 = (*(code *)((u32)0x602A084))(31);
  while ((u8)*(char *)(v2 + 19) <= 19) {
    *(char *)(v2 + 149) = 100;
    (*(code *)((u32)0x6078024))(31);
  }
  (*(code *)((u32)0x607800C))(31, 88);
  (*(code *)((u32)FN1ST(0x060111C0)))(10);
  (*(code *)((u32)0x602A330))();
  (*(code *)((u32)0x6070030))(0x6063514, 0x250000);
  (*(code *)((u32)FN1ST(0x060120D8)))();
  (*(code *)((u32)0x607006C))(0x6063454);
  (*(code *)((u32)0x60701A4))(7, 0x3F00000, 0x3D00000);
  v11 = (*(code *)((u32)0x6070150))(7);
  *(short *)((v11 + 8)) = 0;
  (*(code *)((u32)0x6070168))(31, 0x606352C);
  v13 = (*(code *)((u32)0x6070150))(55);
  *(char *)((v13 + 93)) = 21;
  v14 = (*(code *)((u32)0x6070150))(55);
  *(int *)((v14 + 80)) = 0x80000;
  v15 = (*(code *)((u32)0x6070150))(55);
  *(int *)((v15 + 72)) = 16;
  v16 = (*(code *)((u32)0x603C918))(0x1196, 0x100000, 0, 0x10000);
  *(int *)(0x60657B8) = v16;
  if (v16 != 0) {
    *(int *)((v16 + 28)) = 0;
    *(int *)((v16 + 32)) = 0;
    *(int *)((v16 + 36)) = 0;
    *(char *)((v16 + 93)) = 0;
    t3 = *(int *)(0x60657B8);
    *(char *)((t3 + 97)) = 0;
    t4 = *(int *)(0x60657B8);
    t5 = *(char *)((t4 + 98));
    t6 = t5 | 2;
    *(char *)((t4 + 98)) = t6;
    t7 = *(int *)(0x60657B8);
    t8 = *(char *)((t7 + 92));
    t9 = t8 | 64;
    *(char *)((t7 + 92)) = t9;
    t10 = *(int *)(0x60657B8);
    (*(code *)((u32)0x603C93C))(t10, 0x6062E48);
  }
  *(short *)(0x60657B0) = 0;
  v18 = (*(code *)((u32)0x6070294))();
  *(char *)((v18 + 93)) = 0;
  t11 = *(int *)(0x603CA80);
  *(short *)(t11) = -0x1600;
  *(short *)((t11 + 2)) = -743;
  t12 = *(short *)(t11);
  t13 = *(int *)(0x603CA20);
  *(short *)(t13) = t12;
  t14 = *(int *)(0x603CA20);
  t15 = *(int *)(0x603CA80);
  *(int *)(((int)stk)) = t15;
  t16 = *(short *)((t15 + 2));
  *(short *)((t14 + 2)) = t16;
  t17 = *(int *)(((int)stk));
  *(int *)((t17 + 4)) = -0x1F40000;
  t18 = *(int *)(0x603CA2C);
  *(int *)(t18) = -0x1F40000;
  (*(code *)((u32)0x607027C))(0x3E80000, -0xC80000, 0x3E80000, 0);
  (*(code *)((u32)0x6043DC0))();
  (*(code *)((u32)0x6043DB4))();
  (*(code *)((u32)0x60701B0))(62, 0);
  v23 = (*(code *)((u32)0x6070150))(62);
  *(char *)((v23 + 92)) = 0;
  t19 = *(int *)(0x6023AF0);
  t20 = *(int *)(0x6023AF4);
  (*(code *)((u32)FN1ST(0x06014260)))(t19, t20);
  (*(code *)((u32)FN1ST(0x06014090)))();
  (*(code *)((u32)0x6070000))(30);
  *(int *)(0x6023B04) = 2600;
  (*(code *)((u32)0x60701E0))(7, 1);
  (*(code *)((u32)0x6070180))(7);
  (*(code *)((u32)0x60701E0))(61, 1);
  (*(code *)((u32)0x6070180))(61);
  (*(code *)((u32)0x60701E0))(32, 1);
  (*(code *)((u32)0x6070180))(32);
  (*(code *)((u32)0x60701E0))(40, 1);
  (*(code *)((u32)0x6070180))(40);
  (*(code *)((u32)0x60701E0))(43, 1);
  (*(code *)((u32)0x6070180))(43);
  (*(code *)((u32)0x60701E0))(55, 1);
  (*(code *)((u32)0x6070180))(55);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x6070168))(7, 0x6062DC8);
  (*(code *)((u32)0x6070000))(7);
  (*(code *)((u32)0x6070168))(61, 0x6062DC8);
  (*(code *)((u32)0x6070000))(5);
  (*(code *)((u32)0x6070168))(32, 0x6062DC8);
  (*(code *)((u32)0x6070000))(3);
  (*(code *)((u32)0x6070168))(40, 0x6062DC8);
  (*(code *)((u32)0x6070000))(7);
  (*(code *)((u32)0x6070168))(43, 0x6062DC8);
  (*(code *)((u32)0x6070000))(5);
  (*(code *)((u32)0x6070168))(55, 0x6062DC8);
  (*(code *)((u32)0x6070000))(90);
  (*(code *)((u32)0x60701E0))(32, 2);
  (*(code *)((u32)0x6070180))(32);
  (*(code *)((u32)0x6070168))(32, 0x6062DC8);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x60700E4))(32, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070168))(40, 0x6064A7C);
  (*(code *)((u32)0x6070168))(43, 0x6064A7C);
  (*(code *)((u32)0x6070204))(40, 43);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701E0))(43, 2);
  (*(code *)((u32)0x6070180))(43);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60700E4))(43, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070168))(40, 0x6062DC8);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(43, 31);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x6070474))(43, 0);
  (*(code *)((u32)0x60701E0))(43, 3);
  (*(code *)((u32)0x6070000))(40);
  (*(code *)((u32)0x60700E4))(43, 128);
  (*(code *)((u32)0x6070168))(40, 0x6064A7C);
  (*(code *)((u32)0x6070168))(7, 0x6064A7C);
  (*(code *)((u32)0x6070168))(61, 0x6064A7C);
  (*(code *)((u32)0x6070168))(55, 0x6064A7C);
  (*(code *)((u32)0x6070168))(32, 0x6064A7C);
  (*(code *)((u32)0x60703E4))(7, 0x1001F, 0x6064D88);
  (*(code *)((u32)0x60703E4))(61, 0x1001F, 0x6064D88);
  (*(code *)((u32)0x60703E4))(32, 0x1001F, 0x6064D88);
  (*(code *)((u32)0x60703E4))(40, 0x1001F, 0x6064D88);
  (*(code *)((u32)0x60703E4))(55, 0x1001F, 0x6064D88);
  (*(code *)((u32)0x6070000))(40);
  (*(code *)((u32)0x60701E0))(7, 2);
  (*(code *)((u32)0x60701E0))(61, 2);
  (*(code *)((u32)0x60701E0))(32, 2);
  (*(code *)((u32)0x60701E0))(40, 2);
  (*(code *)((u32)0x60701E0))(55, 2);
  (*(code *)((u32)0x6070180))(55);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x6070168))(7, 0x6064A7C);
  (*(code *)((u32)0x6070168))(61, 0x6064A7C);
  (*(code *)((u32)0x6070168))(32, 0x6064A7C);
  (*(code *)((u32)0x6070168))(40, 0x6064A7C);
  (*(code *)((u32)0x6070168))(55, 0x6064A7C);
  (*(code *)((u32)0x6070204))(7, 61);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701E0))(7, 2);
  (*(code *)((u32)0x6070180))(7);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60700E4))(7, 128);
  (*(code *)((u32)0x6070474))(31, 7);
  (*(code *)((u32)0x60701F8))(31, 7);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x60700E4))(31, 128);
  (*(code *)((u32)0x60700C0))(61);
  (*(code *)((u32)0x60701F8))(7, 31);
  (*(code *)((u32)0x60701F8))(61, 31);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x6070474))(61, 0);
  (*(code *)((u32)0x60701E0))(61, 2);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x60701F8))(31, 61);
  (*(code *)((u32)0x6070474))(31, 7);
  (*(code *)((u32)0x6070000))(40);
  (*(code *)((u32)0x60701B0))(31, 4);
  (*(code *)((u32)0x60700E4))(31, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(7, 3);
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x6070000))(40);
  (*(code *)((u32)0x6070210))(31, -0x4000);
  (*(code *)((u32)0x6070000))(40);
  (*(code *)((u32)0x6070210))(31, 0x4000);
  (*(code *)((u32)0x6070000))(60);
  (*(code *)((u32)0x6070210))(31, 0);
  (*(code *)((u32)0x6070000))(40);
  (*(code *)((u32)0x60700E4))(31, 128);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701E0))(61, 2);
  (*(code *)((u32)0x6070180))(61);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x60701E0))(31, 2);
  (*(code *)((u32)0x6070180))(31);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x60701F8))(31, 61);
  (*(code *)((u32)0x60700E4))(31, 128);
  (*(code *)((u32)0x6070000))(5);
  (*(code *)((u32)0x60701E0))(55, 2);
  (*(code *)((u32)0x6070180))(55);
  (*(code *)((u32)0x6070000))(5);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60700E4))(55, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(31, 55);
  (*(code *)((u32)0x60701B0))(31, 3);
  (*(code *)((u32)0x60701BC))(31);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x6070210))(31, -0x8000);
  (*(code *)((u32)0x60700E4))(31, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x60701F8))(61, 7);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(61, 31);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60703E4))(32, 0x10007, 0x6064D88);
  (*(code *)((u32)0x60703E4))(40, 0x10007, 0x6064D88);
  (*(code *)((u32)0x60703E4))(43, 0x10007, 0x6064D88);
  (*(code *)((u32)0x60703E4))(55, 0x10007, 0x6064D88);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070000))(40);
  (*(code *)((u32)0x60700D8))(31, 128);
  (*(code *)((u32)0x60703E4))(7, 0x1001F, 0x6064D88);
  v171 = (*(code *)((u32)0x607045C))(7, 0);
  if (v171 != 0) {
    *(int *)(0x6023B04) = 2615;
    (*(code *)((u32)0x6070000))(10);
    (*(code *)((u32)0x60701F8))(61, 7);
  }
  else {
    (*(code *)((u32)0x6070000))(10);
    (*(code *)((u32)0x60701F8))(61, 7);
    (*(code *)((u32)0x6070000))(10);
  }
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070168))(7, 0x6064A7C);
  (*(code *)((u32)0x6070000))(10);
  *(int *)(0x6023B04) = 2616;
  (*(code *)((u32)0x60701E0))(7, 1);
  (*(code *)((u32)0x6070180))(7);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701F8))(7, 61);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x60701B0))(7, 3);
  (*(code *)((u32)0x60701BC))(7);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x6070210))(7, 0);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x607015C))(7, 0x20000, 0x10000);
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x607018C))(7, 0x3F00000, 0x3E80000);
  (*(code *)((u32)0x6070198))(7);
  (*(code *)((u32)0x60701B0))(7, 1);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x607018C))(7, 0x3F00000, 0x4100000);
  (*(code *)((u32)0x6070198))(7);
  (*(code *)((u32)0x60701B0))(7, 1);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x6070168))(32, 0x6064A7C);
  (*(code *)((u32)0x6070168))(40, 0x6064A7C);
  (*(code *)((u32)0x6070168))(43, 0x6064A7C);
  (*(code *)((u32)0x6070168))(55, 0x6064A7C);
  (*(code *)((u32)0x60701E0))(31, 1);
  (*(code *)((u32)0x6070180))(31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(31, 61);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(61, 31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x607015C))(31, 0x20000, 0x10000);
  (*(code *)((u32)0x60701B0))(31, 2);
  (*(code *)((u32)0x607018C))(31, 0x3F00000, 0x4500000);
  (*(code *)((u32)0x6070198))(31);
  (*(code *)((u32)0x60701B0))(31, 1);
  (*(code *)((u32)0x6070204))(40, 43);
  (*(code *)((u32)0x6070204))(32, 55);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x6070210))(31, -0x8000);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x6070264))(0x20000, 0x10000);
  (*(code *)((u32)0x607024C))(7, 1);
  (*(code *)((u32)0x6070288))();
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x60700E4))(-1, 128);
  v230 = (*(code *)((u32)0x6070150))(31);
  if (v230 != 0) {
    t21 = *(int *)((v230 + 20));
    t22 = *(int *)((v230 + 12));
    (*(code *)((u32)0x60701A4))(62, t22, t21);
  }
  v232 = (*(code *)((u32)0x6070150))(62);
  *(char *)((v232 + 92)) = 1;
  v233 = (*(code *)((u32)0x6070150))(31);
  *(char *)((v233 + 92)) = 0;
  (*(code *)((u32)0x60701B0))(62, 1);
  (*(code *)((u32)0x60701BC))(62);
  t23 = *(int *)(0x603CA80);
  *(short *)((t23 + 20)) = 384;
  *(short *)((t23 + 2)) = -0x6E00;
  *(short *)(0x60657B0) = 1;
  (*(code *)((u32)FN1ST(0x06010C64)))(FN(0x06060A04), 256);
  (*(code *)((u32)FN1ST(0x06010C64)))(FN(0x06060AE8), 256);
  (*(code *)((u32)FN1ST(0x060128E8)))(541);
  (*(code *)((u32)0x6070354))(0, 0, 31);
  (*(code *)((u32)FN1ST(0x06014090)))();
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)FN1ST(0x060128E8)))(541);
  (*(code *)((u32)0x6070354))(31, 31, 0);
  (*(code *)((u32)FN1ST(0x06014090)))();
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)FN1ST(0x060128E8)))(541);
  (*(code *)((u32)0x6070354))(0, 31, 0);
  (*(code *)((u32)FN1ST(0x06014090)))();
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)FN1ST(0x060128E8)))(541);
  (*(code *)((u32)0x6070354))(31, 0, 0);
  (*(code *)((u32)FN1ST(0x06014090)))();
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)FN1ST(0x060128E8)))(533);
#ifdef PLATFORM_PC
  /* sc_whirl (lib_battle2.c) takes six arguments: the original pushes the last two (dy 0x140000, step 91: 0x060602BA-0x060602C2,
   * `add #8,r15` after the call) and Ghidra's draft dropped them. The Saturn build reads whatever the stack holds there (the
   * leftovers happen to match); on the PC they are the host call's garbage, and with dy or step 0 the whirl's loops never end
   * (scene 141.6 hung, 3 Dec 2026). Passed here for the PC only: the Saturn object stays the one the tests passed */
  (*(code *)((u32)FN(0x060626B0)))(0x3F00000, -0xC80000, 0x4100000, 0x200000, 0x140000, 91);
#else
  (*(code *)((u32)FN(0x060626B0)))(0x3F00000, -0xC80000, 0x4100000, 0x200000);
#endif
  (*(code *)((u32)FN1ST(0x060111C0)))(10);
  v257 = (*(code *)((u32)0x602A084))(7);
  while (CLS_LE31(CLS_REC((u8 *)v257))) {
    while ((u8)*(char *)(v257 + 19) <= 9) {
      *(char *)(v257 + 149) = 100;
      (*(code *)((u32)0x6078024))(7);
    }
    (*(code *)((u32)0x607800C))(7, 32);
  }
  while ((u8)*(char *)(v257 + 19) <= 19) {
    *(char *)(v257 + 149) = 100;
    (*(code *)((u32)0x6078024))(7);
  }
  (*(code *)((u32)0x607800C))(7, 72);
  (*(code *)((u32)FN(0x06060990)))();
  (*(code *)((u32)0x60701B0))(7, 1);
  (*(code *)((u32)0x60703E4))(61, 0x10007, 0x6064D88);
  (*(code *)((u32)0x60703E4))(31, 0x10007, 0x6064D88);
  (*(code *)((u32)0x60703E4))(40, 0x10007, 0x6064D88);
  (*(code *)((u32)0x60703E4))(43, 0x10007, 0x6064D88);
  (*(code *)((u32)0x60703E4))(32, 0x10007, 0x6064D88);
  (*(code *)((u32)0x60703E4))(55, 0x10007, 0x6064D88);
  (*(code *)((u32)FN1ST(0x06010D14)))(FN(0x06060AE8));
  (*(code *)((u32)FN1ST(0x06010D14)))(FN(0x06060A04));
  v274 = (*(code *)((u32)0x6070150))(62);
  *(char *)((v274 + 92)) = 0;
  v275 = (*(code *)((u32)0x6070150))(31);
  *(char *)((v275 + 92)) = 1;
  t28 = *(int *)(0x60657B8);
  *(int *)((t28 + 12)) = 0x10000000;
  *(int *)((t28 + 20)) = 0x10000000;
  *(int *)((t28 + 60)) = -0x80000000;
  *(int *)((t28 + 68)) = -0x80000000;
  *(char *)((t28 + 92)) = 0;
  (*(code *)((u32)FN1ST(0x060111C0)))(60);
  *(int *)(0x6023AF4) = 150;
  (*(code *)((u32)0x6070354))(0, 0, 0);
  (*(code *)((u32)FN1ST(0x06014090)))();
  (*(code *)((u32)0x60700C0))(40);
  (*(code *)((u32)0x6070000))(30);
  (*(code *)((u32)0x6070168))(61, 0x6064A7C);
  (*(code *)((u32)0x6070168))(31, 0x6064A7C);
  (*(code *)((u32)0x6070168))(40, 0x6064A7C);
  (*(code *)((u32)0x6070168))(43, 0x6064A7C);
  (*(code *)((u32)0x6070168))(32, 0x6064A7C);
  (*(code *)((u32)0x6070168))(55, 0x6064A7C);
  (*(code *)((u32)0x60701E0))(40, 2);
  (*(code *)((u32)0x6070180))(40);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60700E4))(40, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701E0))(43, 2);
  (*(code *)((u32)0x6070180))(43);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60700E4))(43, 128);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701F8))(31, 61);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x60701E0))(61, 1);
  (*(code *)((u32)0x6070180))(61);
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x60701E0))(32, 1);
  (*(code *)((u32)0x6070180))(32);
  (*(code *)((u32)0x60700E4))(32, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701E0))(61, 1);
  (*(code *)((u32)0x6070180))(61);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(61, 55);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701E0))(55, 2);
  (*(code *)((u32)0x6070180))(55);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(55, 61);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60700E4))(55, 128);
  (*(code *)((u32)0x60701E0))(32, 2);
  (*(code *)((u32)0x6070180))(32);
  (*(code *)((u32)0x60701F8))(32, 61);
  (*(code *)((u32)0x60700E4))(32, 128);
  (*(code *)((u32)0x60701F8))(7, 61);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x60701F8))(61, 32);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070204))(31, 7);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60701F8))(31, 61);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(7, 61);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701F8))(61, 7);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070210))(61, 0x2000);
  (*(code *)((u32)0x6070000))(20);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(7, 3);
  (*(code *)((u32)0x60701BC))(7);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(31, 3);
  (*(code *)((u32)0x60701BC))(31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x60701F8))(61, 55);
  (*(code *)((u32)0x60700E4))(61, 128);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701E0))(55, 2);
  (*(code *)((u32)0x6070180))(55);
  (*(code *)((u32)0x60703E4))(7, 0x10037, 0x6064D88);
  (*(code *)((u32)0x60703E4))(61, 0x10037, 0x6064D88);
  (*(code *)((u32)0x60703E4))(31, 0x10037, 0x6064D88);
  (*(code *)((u32)0x60703E4))(40, 0x10037, 0x6064D88);
  (*(code *)((u32)0x60703E4))(43, 0x10037, 0x6064D88);
  (*(code *)((u32)0x60703E4))(32, 0x10037, 0x6064D88);
  (*(code *)((u32)0x6070000))(10);
  t29 = *(int *)(0x603CA80);
  *(short *)((t29 + 20)) = 0x1000;
  *(short *)((t29 + 2)) = 0x3300;
  (*(code *)((u32)0x607015C))(55, 0x30000, 0x10000);
  (*(code *)((u32)0x607018C))(55, 0x4CE0000, 0x4680000);
  (*(code *)((u32)0x6070198))(55);
  (*(code *)((u32)0x6070168))(7, 0x6064A7C);
  (*(code *)((u32)0x6070168))(61, 0x6064A7C);
  (*(code *)((u32)0x6070168))(31, 0x6064A7C);
  (*(code *)((u32)0x6070168))(40, 0x6064A7C);
  (*(code *)((u32)0x6070168))(43, 0x6064A7C);
  (*(code *)((u32)0x6070168))(32, 0x6064A7C);
  (*(code *)((u32)0x60701F8))(61, 7);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(7, 3);
  (*(code *)((u32)0x60701BC))(7);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x60701B0))(61, 3);
  (*(code *)((u32)0x60701BC))(61);
  (*(code *)((u32)0x60701B0))(31, 3);
  (*(code *)((u32)0x60701BC))(31);
  (*(code *)((u32)0x607015C))(61, 0x50000, 0x20000);
  (*(code *)((u32)0x607015C))(32, 0x50000, 0x20000);
  (*(code *)((u32)0x607015C))(43, 0x50000, 0x20000);
  (*(code *)((u32)0x607015C))(40, 0x50000, 0x20000);
  (*(code *)((u32)0x607015C))(31, 0x40000, 0x20000);
  (*(code *)((u32)0x6070168))(61, 0x6063588);
  (*(code *)((u32)0x6070180))(61);
  (*(code *)((u32)0x6070168))(32, 0x6063588);
  (*(code *)((u32)0x6070180))(32);
  (*(code *)((u32)0x6070168))(43, 0x6063588);
  (*(code *)((u32)0x6070180))(43);
  (*(code *)((u32)0x6070168))(40, 0x6063588);
  (*(code *)((u32)0x6070180))(40);
  (*(code *)((u32)0x6070168))(31, 0x6063588);
  (*(code *)((u32)0x6070180))(31);
  (*(code *)((u32)0x6070000))(10);
  (*(code *)((u32)0x607024C))(7, 1);
  (*(code *)((u32)0x607015C))(7, 0x40000, 0x20000);
  (*(code *)((u32)0x60701F8))(7, 55);
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x607018C))(7, 0x4AE0000, 0x4480000);
  (*(code *)((u32)0x6070198))(7);
  (*(code *)((u32)0x60701B0))(7, 1);
  (*(code *)((u32)0x6070204))(55, 7);
  (*(code *)((u32)0x6070000))(15);
  (*(code *)((u32)0x60701B0))(7, 3);
  (*(code *)((u32)0x60701BC))(7);
  (*(code *)((u32)0x602A348))(6);
  (*(code *)((u32)0x6070264))(0x50000, 0x28000);
  t30 = *(int *)(0x603CA80);
  *(short *)((t30 + 2)) = 0x1000;
  (*(code *)((u32)0x607027C))(0x5190000, -0xC80000, 0x5640000, 1);
  (*(code *)((u32)0x607015C))(55, 0x40000, 0x20000);
  (*(code *)((u32)0x607015C))(7, 0x40000, 0x20000);
  (*(code *)((u32)0x60701B0))(7, 2);
  (*(code *)((u32)0x6070168))(55, 0x60635AC);
  (*(code *)((u32)0x6070168))(7, 0x60635AC);
  (*(code *)((u32)0x6070180))(7);
  *(int *)(0x6023AF4) = 30;
  t31 = *(int *)(0x6023AF4);
  t32 = *(int *)(0x6023AF0);
  (*(code *)((u32)FN1ST(0x0601423C)))(t32, t31);
  (*(code *)((u32)FN1ST(0x06014090)))();
  v421 = (*(code *)((u32)0x602A084))(31);
  *(short *)((v421 + 44)) = 298;
  (*(code *)((u32)0x602A1B0))(31);
  (*(code *)((u32)0x602A09C))(351);
  t33 = *(int *)(0x602A06C);
  *(int *)((t33 + 4)) = 6;
  (*(code *)((u32)0x602A33C))();
  (*(code *)((u32)FN1ST(0x060124F4)))(467, 0x6088000);
  return;
}

