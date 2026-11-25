/* X1TANIDA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_nothing ((s32 (*)())FN1ST(0x060111A4))
#define FUN_06014148 ((s32 (*)())0x06014148)
#define FUN_060141b4 ((s32 (*)())0x060141B4)
dword f_0605EA38(void);
dword f_0605EC04(int param_1);
void f_0605EEA0(int param_1);

ORIG(0x0605EA38) dword f_0605EA38(void)
{
  bool bVar1;
  dword dVar2;
  int iVar3;
  dword dVar4;
  
  dVar4 = 0;
  dVar2 = 0x6053500;
  iVar3 = 0;
  do {
    if (*(dword *)(dVar2 + 0x1c) == 0x7fffffff) {
      bVar1 = dVar2 == 0;
      dVar4 = dVar2;
      goto LAB_0605ea5c;
    }
    iVar3 = iVar3 + 1;
    dVar2 = dVar2 + 0x24;
  } while (iVar3 < 0x60);
  bVar1 = true;
LAB_0605ea5c:
  if (bVar1) {
    s1st_nothing();
  }
  return dVar4;
}

ORIG(0x0605EC04) dword f_0605EC04(int param_1)
{
  code *pcVar1;
  dword dVar2;
  int iVar3;
  
  if (param_1 < 0x4000) {
    pcVar1 = (code *)FN(0x0605EB40);
    iVar3 = (int)(short)param_1;
  }
  else {
    iVar3 = param_1 + -0x4000;
    pcVar1 = (code *)FN(0x0605EB98);
  }
  dVar2 = (*pcVar1)(iVar3);
  if (dVar2 == 0) {
    FUN_06014148(0x605ebe8,10,10);
    FUN_060141b4(param_1,10,0xb);
    dVar2 = 0x605fc90;
  }
  return dVar2;
}

ORIG(0x0605EEA0) void f_0605EEA0(int param_1)
{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  piVar1 = (int *)0x6060bc0;
  iVar5 = (int)(short)((ushort)((uint)(*(volatile s32 *)0x0605F478) >> 0x10) & 0x1ff);
  (*(volatile s32 *)0x0605F478) = (*(volatile s32 *)0x0605F478) + param_1;
  iVar3 = 0;
  piVar4 = (int *)0x6023804;
  piVar2 = (int *)(iVar5 * 4 + 0x60613c0);
  do {
    iVar5 = iVar5 + 1;
    *piVar1 = *piVar4 + *piVar2;
    piVar1 = piVar1 + 1;
    piVar2 = piVar2 + 1;
    if (0x1ff < iVar5) {
      iVar5 = 0;
      piVar2 = (int *)0x60613c0;
    }
    iVar3 = iVar3 + 1;
    piVar4 = piVar4 + 1;
  } while (iVar3 < 0x200);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_C91C ((s32 (*)())FN1ST(0x0600C91C))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_isqrt ((s32 (*)())FN1ST(0x0600A6B8))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define FUN_0600fb90 ((s32 (*)())0x0600FB90)
#define FUN_060138e0 ((s32 (*)())0x060138E0)
#define FUN_06013a70 ((s32 (*)())0x06013A70)
#define FUN_06015960 ((s32 (*)())0x06015960)
#define FUN_06015990 ((s32 (*)())0x06015990)
#define FUN_060159b4 ((s32 (*)())0x060159B4)
#define FUN_060159c8 ((s32 (*)())0x060159C8)
#define FUN_06015dec ((s32 (*)())0x06015DEC)
#define FUN_06015ef0 ((s32 (*)())0x06015EF0)
#define FUN_06016a94 ((s32 (*)())0x06016A94)
#define FUN_0601f60c ((s32 (*)())0x0601F60C)
int f_0605E130(ushort *param_1,ushort *param_2,int param_3,int param_4,int param_5);
void f_0605E684(short *param_1,int param_2);
undefined4 f_0605E808(ushort *param_1,int param_2);
void f_0605E9A4(int *param_1,short *param_2,undefined4 *param_3);
void f_0605EE34(int param_1,int param_2);
undefined4 f_0605EF00(void);
void f_0605EF24(void);
undefined4 f_0605F18C(int param_1);

ORIG(0x0605E130) int f_0605E130(ushort *param_1,ushort *param_2,int param_3,int param_4,int param_5)
{
  /* funcdiff: --stub 06014148=0,060159B4=0,06015990=0,06015DEC=0 --nargs 06014148=3,060159B4=0,06015990=0,06015DEC=3 --set 0605FD14=06066000,06060B2C=06068000,06065000=0000ff00111111110001000022222222fffeff00333333330002ff01444444442003ff00555555550000020066666666ffff000000000000,06066000=060a0d1114181b1f2226292d3034373b3e4245494c5053575a5e6165686c6f73767a7d0104080b0f1216191d2024272b2e3235393c4043474a4e5155585c5f63666a6d7174787b7f0206090d1014171b1e2225292c3033373a3e4145484c4f53565a5d6164686b6f7276797d0004070b0e1215191c2023272a2e3135383c3f43464a4d5154585b5f6266696d7074777b7e0205090c1013171a1e2125282c2f33363a3d4144484b4f5256595d6064676b6e7275797c0003070a0e1115181c1f23262a2d3134383b3f4246494d5054575b5e6265696c7073777a7e0105080c0f13161a1d2124282b2f3236393d4044474b,06068000=060c11171c22272d32383d43484e53595e64696f747a7f050a10151b20262b31363c41474c52575d62686d73787e03090e14191f242a2f353a40454b50565b61666c71777c02070d12181d23282e33393e44494f545a5f656a70757b00060b11161c21272c32373d42484d53585e63696e74797f040a0f151a20252b30363b41464c51575c62676d72787d03080e13191e24292f343a3f454a50555b60666b71767c01070c12171d22282d33383e43494e54595f646a6f757a00050b10161b21262c31373c42474d52585d63686e73797e04090f141a1f252a30353b40464b51565c61676c72777d02080d13181e2329 --args 0x06065000,0x06065400,0x10000,0x20000,0x30000 */
  /* 06014148, 060159B4, 06015990, 06015DEC are S1 1ST functions with no counterpart (docs/PORT_S1.md: X1TANIDA is a developer scene), mid-function in the test state's engine. The grid's pointers never reach a 0xFFFF entry (an endless self-overwriting loop), so --set/--args give a 6-entry place list (plain, with a parent, 0xFFFE, kind 1, flag 0x2000, a child of the 0xFFFE one), its scenery records at 0x0605FD14 and 0x06060B2C, and an output buffer */
  u32 pipe_frame[20];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  undefined4 *puVar5;
  
  (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)0x0;
  puVar5 = (undefined4 *)0x0;
  if (*param_1 == 0xffff) {
    iVar3 = -1;
  }
  else {
    (*(short * *)((u8 *)pipe_frame + 0x38)) = &(*(short *)((u8 *)pipe_frame + 0x18));
    (*(short * *)((u8 *)pipe_frame + 0x3C)) = &(*(short *)((u8 *)pipe_frame + 0x1A));
    (*(ushort * *)((u8 *)pipe_frame + 0x20)) = param_1;
    (*(int *)((u8 *)pipe_frame + 0x24)) = param_3;
    (*(int *)((u8 *)pipe_frame + 0x28)) = param_4;
    (*(ushort * *)((u8 *)pipe_frame + 0x40)) = param_1;
    (*(ushort * *)((u8 *)pipe_frame + 0x44)) = param_2;
    do {
      if (*(char *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
        (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)f_0605EA38();
        if ((*(int * *)((u8 *)pipe_frame + 0x2C)) != (int *)0x0) {
          *(int **)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = (*(int * *)((u8 *)pipe_frame + 0x2C));
          goto LAB_0605e1d8;
        }
        *(*(ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
LAB_0605e1ca:
        FUN_06014148(0x605e11c,0x18,0x18);
      }
      else {
        puVar5 = (undefined4 *)x005_obj_alloc();
        if (puVar5 == (undefined4 *)0x0) {
          *(*(ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
          goto LAB_0605e1ca;
        }
        *(undefined4 **)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = puVar5;
LAB_0605e1d8:
        *(*(ushort * *)((u8 *)pipe_frame + 0x44)) = *(*(ushort * *)((u8 *)pipe_frame + 0x40));
        *(undefined1 *)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 1) = *(undefined1 *)((*(ushort * *)((u8 *)pipe_frame + 0x40)) + 1);
        *(undefined1 *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = 0;
        if (*(*(ushort * *)((u8 *)pipe_frame + 0x40)) == 0xfffe) {
          puVar5[0x16] = 0;
          puVar5[3] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar5[4] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar5[5] = param_5;
          puVar5[0xf] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar5[0x10] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar5[0x11] = param_5;
          *(undefined2 *)((int)puVar5 + 6) = 0;
          *(word *)(puVar5 + 2) = 0x8000;
          *(undefined2 *)((int)puVar5 + 10) = 0;
          puVar5[7] = 0x10000;
          puVar5[8] = 0x10000;
          puVar5[9] = 0x10000;
          *puVar5 = *(undefined4 *)((*(ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
          *(undefined2 *)(puVar5 + 1) = 0;
          *(undefined1 *)(puVar5 + 0x17) = 3;
          puVar5[0xd] = 0x40000;
          puVar5[0xe] = 0x20000;
          puVar5[0x13] = 0x20000;
          puVar5[0x12] = 0x4000;
          puVar5[0x14] = (*(int *)((u8 *)pipe_frame + 0x28));
        }
        else {
          iVar3 = (*(volatile u32 *)0x0605FD14);
          if ((*(*(ushort * *)((u8 *)pipe_frame + 0x40)) & 0x2000) != 0) {
            iVar3 = (*(volatile u32 *)0x06060B2C);
          }
          puVar4 = (uint *)(iVar3 + ((int)(short)*(*(ushort * *)((u8 *)pipe_frame + 0x40)) & 0xdfffU) * 0x3c);
          if ((*(ushort *)((int)puVar4 + 0x3a) & 8) != 0) {
            *(byte *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = *(byte *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x44)) + 3) | 1;
          }
          (*(uint *)((u8 *)pipe_frame + 0x30)) = *puVar4;
          *puVar4 = (*(uint *)((u8 *)pipe_frame + 0x30)) | 0x80000000;
          if (*(char *)((*(ushort * *)((u8 *)pipe_frame + 0x40)) + 1) == -1) {
            (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar4 + 8) * -0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)puVar4 + 0x22) << 0x10;
            (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar4 + 9) * -0x10000;
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar4 + 0x26);
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar4 + 10) + 0x8000;
LAB_0605e474:
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar4 + 0x2a);
            (*(uint *)((u8 *)pipe_frame + 0xC)) = puVar4[0xb];
            (*(uint *)((u8 *)pipe_frame + 0x10)) = puVar4[0xc];
            (*(uint *)((u8 *)pipe_frame + 0x14)) = puVar4[0xd];
          }
          else {
            if ((*(ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] == 0xfffe) {
              (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar4 + 8) * -0x10000 - (*(int *)((u8 *)pipe_frame + 0x24));
              (*(int *)((u8 *)pipe_frame + 0x4)) = *(short *)((int)puVar4 + 0x22) * 0x10000 - (*(int *)((u8 *)pipe_frame + 0x28));
              (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar4 + 9) * -0x10000 - param_5;
              FUN_060159b4();
              s1st_09ADC(-0x8000);
              s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
              FUN_06015990();
              *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar4 + 0x26);
              *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar4 + 10);
              goto LAB_0605e474;
            }
            iVar3 = (*(volatile u32 *)0x0605FD14);
            if (((*(ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0x2000) != 0) {
              iVar3 = (*(volatile u32 *)0x06060B2C);
            }
            iVar3 = iVar3 + ((int)(short)(*(ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0xdfffU) * 0x3c;
            (*(int *)((u8 *)pipe_frame + 0x0)) = ((int)*(short *)(puVar4 + 8) - (int)*(short *)(iVar3 + 0x20)) * 0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = ((int)*(short *)((int)puVar4 + 0x22) - (int)*(short *)(iVar3 + 0x22)) *
                        0x10000;
            (*(int *)((u8 *)pipe_frame + 0x8)) = ((int)*(short *)(puVar4 + 9) - (int)*(short *)(iVar3 + 0x24)) * 0x10000;
            FUN_060159b4();
            (*(short * *)((u8 *)pipe_frame + 0x34)) = (short *)(iVar3 + 0x2a);
            s1st_09B54((int)*(*(short * *)((u8 *)pipe_frame + 0x34)));
            s1st_09ADC((int)*(short *)(iVar3 + 0x28));
            (*(short * *)((u8 *)pipe_frame + 0x4C)) = (short *)(iVar3 + 0x26);
            s1st_09A64((int)*(*(short * *)((u8 *)pipe_frame + 0x4C)));
            (*(int *)((u8 *)pipe_frame + 0x48)) = s1st_slDivFX(*(int *)(iVar3 + 0x34),0x10000);
            iVar1 = s1st_slDivFX(*(int *)(iVar3 + 0x30),0x10000);
            iVar2 = s1st_slDivFX(*(int *)(iVar3 + 0x2c),0x10000);
            FUN_06015dec(iVar2,iVar1,(*(int *)((u8 *)pipe_frame + 0x48)));
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
            FUN_06015990();
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar4 + 0x26) - *(*(short * *)((u8 *)pipe_frame + 0x4C));
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar4 + 10) - *(short *)(iVar3 + 0x28);
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar4 + 0x2a) - *(*(short * *)((u8 *)pipe_frame + 0x34));
            (*(uint *)((u8 *)pipe_frame + 0xC)) = s1st_slDivFX(*(int *)(iVar3 + 0x2c),puVar4[0xb]);
            (*(uint *)((u8 *)pipe_frame + 0x10)) = s1st_slDivFX(*(int *)(iVar3 + 0x30),puVar4[0xc]);
            (*(uint *)((u8 *)pipe_frame + 0x14)) = s1st_slDivFX(*(int *)(iVar3 + 0x34),puVar4[0xd]);
          }
          if (*(char *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
            *(*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x0));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[1] = (*(int *)((u8 *)pipe_frame + 0x4));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[2] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 3) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)((int)(*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xe) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 4) = (*(short *)((u8 *)pipe_frame + 0x1C));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[5] = (*(uint *)((u8 *)pipe_frame + 0xC));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[6] = (*(uint *)((u8 *)pipe_frame + 0x10));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[7] = (*(uint *)((u8 *)pipe_frame + 0x14));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[8] = (*(uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
          }
          else {
            puVar5[3] = (*(int *)((u8 *)pipe_frame + 0x0));
            puVar5[4] = (*(int *)((u8 *)pipe_frame + 0x4));
            puVar5[5] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((int)puVar5 + 6) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)(puVar5 + 2) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((int)puVar5 + 10) = (*(short *)((u8 *)pipe_frame + 0x1C));
            puVar5[7] = (*(uint *)((u8 *)pipe_frame + 0xC));
            puVar5[8] = (*(uint *)((u8 *)pipe_frame + 0x10));
            puVar5[9] = (*(uint *)((u8 *)pipe_frame + 0x14));
            puVar5[0x16] = (*(uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
            *puVar5 = *(undefined4 *)((*(ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
            *(undefined2 *)(puVar5 + 1) = 0;
            *(undefined1 *)(puVar5 + 0x17) = 3;
            puVar5[0xd] = 0x40000;
            puVar5[0xe] = 0x20000;
            puVar5[0x13] = 0x20000;
            puVar5[0x12] = 0x4000;
            puVar5[0xf] = puVar5[3];
            puVar5[0x10] = puVar5[4];
            puVar5[0x11] = puVar5[5];
            puVar5[0x14] = puVar5[4];
            *(undefined2 *)(puVar5 + 0x1a) = 0;
          }
        }
      }
      (*(ushort * *)((u8 *)pipe_frame + 0x40)) = (*(ushort * *)((u8 *)pipe_frame + 0x40)) + 4;
      (*(ushort * *)((u8 *)pipe_frame + 0x44)) = (*(ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1c;
      iVar3 = (int)(short)*(*(ushort * *)((u8 *)pipe_frame + 0x40));
    } while (iVar3 != -1);
  }
  return iVar3;
}

ORIG(0x0605E684) void f_0605E684(short *param_1,int param_2)
{
  /* funcdiff: --stub 060159C8=0,06015960=0,06015990=0,0600FB90=0,06015DEC=0 --nargs 060159C8=1,06015960=0,06015990=0,0600FB90=0,06015DEC=3 --set 06065000=0000ff0100000000fffd0000000000000001000000000000ffff000000000000,06066000=0000ff000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000606700000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000100000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000006067100,06067000=101316191c1f2225282b2e3134373a3d404346494c4f5255585b5e6164676a6d707376797c7f0205080b0e1114171a1d,06067100=20252a2f34393e43484d52575c61666b70757a7f04090e13181d22272c31363b40454a4f54595e63686d72777c01060b --args 0x06065000,0x06066000,0,0 */  /* S1 1ST functions with no counterpart (docs/PORT_S1.md, X1TANIDA is a developer scene): their addresses are mid-function in the test state's engine; the grid's pointers never reach a -1 entry, so --set/--args give a 4-entry place table (an object, -3, a child with a parent, the end) and its objects */
  u32 pipe_frame[8];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06021DF8) - (*(volatile u32 *)0x06021DE8),(*(volatile u32 *)0x06021DF0) - (*(volatile u32 *)0x06021DE0));
  FUN_060159c8(0);
  s1st_slLookAt(0x6021df0,0x6021de0,(int)(*(volatile s16 *)0x06021D2C));
  FUN_06015960();
  FUN_0600fb90();
  s1st_0A274(0x6060b30);
  FUN_06015990();
  if (*param_1 != -1) {
    sVar2 = *param_1;
    iVar5 = param_2;
    do {
      if (sVar2 != -3) {
        if (*(char *)((int)param_1 + 3) == '\x01') {
          puVar3 = *(undefined4 **)(iVar5 + 0x34);
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *puVar3;
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = puVar3[1];
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = puVar3[2];
          (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = *(undefined2 *)(puVar3 + 3);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)((int)puVar3 + 0xe);
          (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)(puVar3 + 4);
          (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = puVar3[5];
          (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = puVar3[6];
          (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = puVar3[7];
        }
        else {
          iVar4 = *(int *)(iVar5 + 0x34);
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *(undefined4 *)(iVar4 + 0xc);
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = *(undefined4 *)(iVar4 + 0x10);
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = *(undefined4 *)(iVar4 + 0x14);
          (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = *(undefined2 *)(iVar4 + 6);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)(iVar4 + 8);
          (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)(iVar4 + 10);
          (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = *(undefined4 *)(iVar4 + 0x1c);
          (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = *(undefined4 *)(iVar4 + 0x20);
          (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = *(undefined4 *)(iVar4 + 0x24);
        }
        FUN_06015960();
        if (*(char *)(iVar5 + 2) != -1) {
          s1st_CC60(param_2 + *(char *)(iVar5 + 2) * 0x38 + 4);
        }
        if (*(char *)(iVar5 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + (short)iVar1;
        }
        f_0605E9A4(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(undefined4 *)((u8 *)pipe_frame + 0xC)));
        s1st_0A274(iVar5 + 4);
        FUN_06015990();
      }
      param_1 = param_1 + 4;
      sVar2 = *param_1;
      iVar5 = iVar5 + 0x38;
    } while (sVar2 != -1);
  }
  return;
}

ORIG(0x0605E808) undefined4 f_0605E808(ushort *param_1,int param_2)
{
  /* funcdiff: --stub 06015960=0,06015990=0,06015EF0=0 --nargs 06015960=0,06015990=0,06015EF0=1 --set 06065000=000100000000000020020000000000000003000100000000ffff000000000000,06066000=000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000606700000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000060671000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000006067200,06067000=00000000000000000000000000000000000000000000000000100000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000060800000000000000000000000000000000000000000000,06067100=00000000000000000000000000000000000000000000000000100000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000060800000000000000000000000000000000000000000000,06067200=00000000000000000000000000000000000000000000000000000000000000000609000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000 --args 0x06065000,0x06066000,0,0 */
  /* 06015960/06015990/06015EF0 are S1 1ST functions with no counterpart (docs/PORT_S1.md: X1TANIDA is a developer scene), mid-function in the test state's engine; the grid's pointers never reach a 0xFFFF entry, so --set/--args give a 4-entry place table (a plain object, one with flag 0x2000, a kind-1 object, the end) and its objects */
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = x002_flag_test(0x113);
  if (iVar1 == 1) {
    uVar3 = 1;
  }
  else {
    FUN_06015960();
    iVar1 = *(short *)((*(volatile u32 *)0x0605FD18) + 0x10) * 0x20000;
    (*(int *)((u8 *)pipe_frame + 0x18)) = (int)(*(volatile s16 *)0x06060B20) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(*(volatile s16 *)0x06060B64) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x20)) = (int)(*(volatile s16 *)0x06060B28) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x24)) = (int)(*(volatile s16 *)0x06060B2A) << 0x10;
    if (*param_1 != 0xffff) {
      do {
        if (-1 < (short)*param_1) {
          s1st_CC60(param_2 + 4);
          if ((*(volatile s8 *)0x06060B66) == '\x01') {
            FUN_06015960();
            s1st_slCalcPoint(0,0,0,(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            s1st_CC60(0x6060b30);
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0xC)),(*(int *)((u8 *)pipe_frame + 0x10)),(*(int *)((u8 *)pipe_frame + 0x14)),(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            FUN_06015990();
            if (((((*(int *)((u8 *)pipe_frame + 0xC)) < (*(int *)((u8 *)pipe_frame + 0x18))) || ((*(int *)((u8 *)pipe_frame + 0x14)) < (*(int *)((u8 *)pipe_frame + 0x1C)))) || ((*(int *)((u8 *)pipe_frame + 0x20)) < (*(int *)((u8 *)pipe_frame + 0xC)))) ||
               ((*(int *)((u8 *)pipe_frame + 0x24)) < (*(int *)((u8 *)pipe_frame + 0x14)))) goto LAB_0605e96c;
          }
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0;
          if (*(char *)((int)param_1 + 3) == '\x01') {
            iVar2 = s1st_C91C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),iVar1);
            if (-1 < iVar2) {
              iVar2 = *(int *)(*(int *)(param_2 + 0x34) + 0x20);
LAB_0605e956:
              if ((iVar2 != 0) && (iVar2 - 0x200001U < 0x5eeffff)) {
                FUN_06015ef0(iVar2);
              }
            }
          }
          else {
            iVar4 = *(int *)(param_2 + 0x34);
            iVar2 = iVar1;
            if ((*param_1 & 0x2000) != 0) {
              iVar2 = *(int *)(iVar4 + 0x18);
            }
            iVar2 = s1st_C91C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),iVar2);
            if ((-1 < iVar2) && (*(short *)(iVar4 + 0x68) == 0)) {
              iVar2 = *(int *)(iVar4 + 0x58);
              goto LAB_0605e956;
            }
          }
        }
LAB_0605e96c:
        param_1 = param_1 + 4;
        param_2 = param_2 + 0x38;
      } while (*param_1 != 0xffff);
    }
    uVar3 = FUN_06015990();
  }
  return uVar3;
}

ORIG(0x0605E9A4) void f_0605E9A4(int *param_1,short *param_2,undefined4 *param_3)
{
  /* funcdiff: --stub 06015DEC=0 --nargs 06015DEC=3 */  /* an S1 1ST function with no counterpart (docs/PORT_S1.md, X1TANIDA is a developer scene): its address is mid-function in the test state's engine */
  s1st_slTranslate(*param_1,param_1[1],param_1[2]);
  if (param_2[2] != 0) {
    s1st_09B54((int)param_2[2]);
  }
  if (param_2[1] != 0) {
    s1st_09ADC((int)param_2[1]);
  }
  if (*param_2 != 0) {
    s1st_09A64((int)*param_2);
  }
  FUN_06015dec(*param_3,param_3[1],param_3[2]);
  asm volatile("");   /* the original calls with jsr and returns through its epilogue */
  return;
}

ORIG(0x0605EE34) void f_0605EE34(int param_1,int param_2)
{
  /* funcdiff: --stub 0601F56E=0 --nargs 0601F56E=1 */
  /* 0601F56E is an S1 1ST shift helper (r4 in, r4 out) with no counterpart (docs/PORT_S1.md: X1TANIDA is a developer scene); the test state's engine is S3's, where the address is mid-function. Stubbed, r4 stays as passed in both versions. */
  int iVar1;
  int a0;
  int iVar2;
  int *piVar3;
#ifndef PLATFORM_PC
  register int r4v asm("r4");
#endif
  
  piVar3 = (int *)0x60613c0;
  if (param_2 < 0) {
    param_2 = param_2 + 0x1ff;
  }
  a0 = 0;
#ifdef PLATFORM_PC
  param_2 = param_2 >> 9;   /* PLATFORM_PC: the shift (S1's 1ST helper at 0x0601F56E, taken as >> 9 from the 0x1FF rounding bias above) */
#else
  r4v = param_2;
  asm volatile("jsr @%1\n\tnop" : "+r"(r4v) : "r"(0x0601F56E) : "r0", "r1", "r2", "r3", "r5", "r6", "r7", "pr", "mach", "macl", "memory");
  param_2 = r4v;
#endif
  iVar2 = 0;
  do {
    a0 = (int)(short)((short)a0 + (short)param_2);
    iVar1 = s1st_sin((s16)(a0));
    iVar1 = s1st_slMulFX(param_1,iVar1);
    *piVar3 = iVar1;
    iVar2 = iVar2 + 1;
    piVar3 = piVar3 + 1;
  } while (iVar2 < 0x200);
  return;
}

ORIG(0x0605EF00) undefined4 f_0605EF00(void)
{
  /* funcdiff: --stub 06016A94=0 --nargs 06016A94=3 */  /* S1's dma_copy(dst, src, bytes): the test state's engine is S3's, where this address is the middle of another function */
  undefined4 uVar1;
  
  uVar1 = FUN_06016a94(0x25e20000,0x6060bc0,0x800);
  asm volatile("");   /* keeps the frame: the original calls with jsr, not a tail jmp */
  return uVar1;
}

ORIG(0x0605EF24) void f_0605EF24(void)
{
  /* funcdiff: --stub 06013A70=0x0123,060138E0=0 --nargs 06013A70=0,060138E0=4 --set 0605FD10=0002,0605FD14=06065000,06065000=0606600006066020060660400606606006066080060660a0060660c0060660e000000000000000000000000000000000000000000000000007d00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000,06066000=00000000000000000000000000000002060670000000000000000000000000000000000000000000000000000000000206067040000000000000000000000000000000000000000000000000000000020606708000000000000000000000000000000000000000000000000000000002060670c000000000000000000000000000000000000000000000000000000002060671000000000000000000000000000000000000000000000000000000000206067140000000000000000000000000000000000000000000000000000000020606718000000000000000000000000000000000000000000000000000000002060671c0000000000000000000000000,06067000=0b30557a9fc4e90e33587da2c7ec11365b80a5caef14395e83a8cdf2173c6186abd0f51a3f6489aed3f81d42678cb1d6fb20456a8fb4d9fe23486d92b7dc01264b7095badf04294e7398bde2072c51769bc0e50a2f54799ec3e80d32577ca1c6eb10355a7fa4c9ee13385d82a7ccf1163b6085aacff4193e6388add2f71c41668bb0d5fa1f44698eb3d8fd22476c91b6db00254a6f94b9de03284d7297bce1062b50759abfe4092e53789dc2e70c31567ba0c5ea0f34597ea3c8ed12375c81a6cbf0153a5f84a9cef3183d6287acd1f61b40658aafd4f91e43688db2d7fc21466b90b5daff24496e93b8dd02274c7196bbe0052a4f7499bee3082d52779cc1e60b30557a9fc4e90e33587da2c7ec11365b80a5caef14395e83a8cdf2173c6186abd0f51a3f6489aed3f81d42678cb1d6fb20456a8fb4d9fe23486d92b7dc01264b7095badf04294e7398bde2072c51769bc0e50a2f54799ec3e80d32577ca1c6eb10355a7fa4c9ee13385d82a7ccf1163b6085aacff4193e6388add2f71c41668bb0d5fa1f44698eb3d8fd22476c91b6db00254a6f94b9de03284d7297bce1062b50759abfe4092e53789dc2e70c31567ba0c5ea0f34597ea3c8ed12375c81a6cbf0153a5f84a9cef3183d6287acd1f61b40658aafd4f91e43688db2d7fc21466b90b5daff24496e93b8dd02274c7196bbe0052a4f7499bee3082d52779cc1e6 --args 0,0,0,0 */
  /* 06013A70 and 060138E0 are S1 1ST functions with no counterpart (docs/PORT_S1.md: X1TANIDA is a developer scene), mid-function in the test state's engine; their answers come from leftover registers there. The state's list at 0605FD14 is not this scene's, so --set gives a 2-record list with 8 sprite descriptors of 2 entries each */
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  ushort *puVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  word *pwVar9;
  int iVar10;
  word *pwVar11;
  uint uVar12;
  
  s1st_set_sys_byte(-5,0x1f);
  iVar10 = 0;
  do {
    iVar6 = (int)(short)((short)iVar10 + 1);
    *(undefined1 *)(iVar10 + 0x6060b70) = 8;
    iVar10 = iVar6;
  } while (iVar6 < 0x40);
  iVar10 = 0;
  sVar1 = FUN_06013a70();
  FUN_060138e0((s16)((int)sVar1),8,8,2,0x6060b70,0);
  uVar12 = (uint)(*(volatile u16 *)0x0605FD10);
  if (uVar12 != 0) {
    pwVar11 = (word *)((*(volatile u32 *)0x0605FD14) + 0x38);
    iVar6 = (*(volatile u32 *)0x0605FD14);
    do {
      if (*pwVar11 == 2000) {
        iVar7 = 0;
        do {
          iVar4 = *(int *)(iVar6 + iVar7 * 4);
          sVar3 = 0;
          sVar2 = (short)*(undefined4 *)(iVar4 + 0xc);
          iVar4 = *(int *)(iVar4 + 0x10);
          if (0 < sVar2) {
            psVar8 = (short *)(iVar4 + 2);
            pwVar9 = (word *)(iVar4 + 6);
            puVar5 = (ushort *)(iVar4 + 4);
            do {
              *puVar5 = *puVar5 & 0xfff7 | 0x40;
              *pwVar9 = 0x4800;
              *psVar8 = sVar1;
              sVar3 = sVar3 + 1;
              psVar8 = psVar8 + 6;
              pwVar9 = pwVar9 + 6;
              puVar5 = puVar5 + 6;
            } while (sVar3 < sVar2);
          }
          iVar7 = (int)(short)((short)iVar7 + 1);
        } while (iVar7 < 8);
      }
      pwVar11 = pwVar11 + 0x1e;
      iVar10 = (int)(short)((short)iVar10 + 1);
      iVar6 = iVar6 + 0x3c;
    } while (iVar10 < (int)uVar12);
  }
  (*(volatile u16 *)0x25F00010) = 0x8000;
  return;
}

ORIG(0x0605F18C) undefined4 f_0605F18C(int param_1)
{
  /* funcdiff: --stub 0601F60C=0x30/0x31 --nargs 0601F60C=2 --set 06065000=00000000000000000000000000100000000000000020000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000004000006065200,06065100=00000000000000000000000000100000000000000020000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000007000000006065200,06065200=0000000000000000000000000050000000000000007000000000000000000000,06065300=00000000000000000000000000100000000000000020000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000004000000000000 --args 0x06065000,0,0,0;0x06065100,0,0,0;0x06065300,0,0,0 */
  /* 0601F60C is an S1 1ST division helper (r4 / r5) with no counterpart (docs/PORT_S1.md: X1TANIDA is a developer scene), mid-function in the test state's engine; the grid's pointers are not objects, so --set/--args give objects with a target: one that moves toward it (radius 4), one within its radius (0x7000), one without a target */
  int iVar1;
  int iVar2;
  dword dVar3;
  code *pcVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = *(int *)(param_1 + 0x6c);
  if (iVar2 != 0) {
    iVar1 = *(int *)(iVar2 + 0xc) - *(int *)(param_1 + 0xc);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    iVar1 = (int)(short)((uint)iVar1 >> 0x10);
    iVar2 = *(int *)(iVar2 + 0x14) - *(int *)(param_1 + 0x14);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xffff;
    }
    iVar6 = (int)(short)((uint)iVar2 >> 0x10);
    iVar2 = s1st_isqrt(iVar1 * iVar1 + iVar6 * iVar6);
    if (iVar2 < *(short *)(param_1 + 0x68)) {
      iVar2 = 1;
    }
    else {
      dVar3 = 0x100000;
      pcVar4 = (code *)0x601f60c;
      iVar2 = FUN_0601f60c(iVar1 * 0x100000,(int)*(short *)(param_1 + 0x68), 0x100000, 0x601f60c);
      iVar5 = *(int *)(param_1 + 0xc);
      iVar1 = (*pcVar4)(iVar6 * dVar3,(int)*(short *)(param_1 + 0x68));   /* r5 still holds the radius from the first call */
      x005_obj_move_to(param_1,iVar5 + iVar2,*(int *)(param_1 + 0x10),
                       *(int *)(param_1 + 0x14) + iVar1);
      iVar2 = 2;
    }
    x005_obj_set_anim(param_1,iVar2);
  }
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06010cdc ((s32 (*)())0x06010CDC)
#define f_0605E088 ((s32 (*)())FN(0x0605E088))
undefined4 f_0605E0F4(void);

ORIG(0x0605E0F4) undefined4 f_0605E0F4(void)
{
  /* funcdiff: --stub 06010CDC=0 --nargs 06010CDC=2 --stub-captured */  /* S1's task_add(fn, prio): the test state's engine is S3's, where this address is the middle of another function and stores through leftover registers; the captured call has the same S3 engine, so it is stubbed there too */
  f_0605E088();
  FUN_06010cdc(FN(0x0605EAFC),0x100);
  return 0;
}

