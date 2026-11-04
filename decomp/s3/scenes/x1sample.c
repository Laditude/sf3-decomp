/* X1SAMPLE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())0x060152A0)
#define s1st_dsp_job_kill ((s32 (*)())0x060152E8)
#define s1st_dsp_job_new ((s32 (*)())0x06015174)
#define s1st_tex_addr ((s32 (*)())0x06013BEC)
#define x002_scenario ((s32 (*)())0x0602A3E4)
int f_0605E078(void);
void f_0605E08C(void);
void f_0605F328(void);
bool f_0605F42C(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, undefined4 param_7,int param_8);
bool f_0605F5B4(int param_1);
void f_0605F610(int *param_1,int param_2);
void f_0605F7AC(void);
void f_0605F8C8(int *param_1,int param_2);
void f_0605FA4C(undefined4 param_1,uint param_2);
void f_0605FC38(void);

ORIG(0x0605E078) int f_0605E078(void)
{
  int iVar1;
  
  iVar1 = s1st_load_wait();
  return iVar1;
}

ORIG(0x0605E08C) void f_0605E08C(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x060214C8) = 0x6011684;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    x002_scenario(1);
    iVar1 = (*(volatile u32 *)0x0602A054);
    *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x1f;
    *(undefined2 *)(iVar1 + 0x12) = 1;
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  }
  return;
}

ORIG(0x0605F328) void f_0605F328(void)
{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  ushort *puVar6;
  uint uVar7;
  uint uVar8;
  ushort *puVar9;
  int iVar10;
  
  iVar10 = 0;
  puVar9 = (ushort *)0x606029c;
  do {
    uVar8 = 0;
    puVar6 = puVar9;
    do {
      uVar7 = (int)((uVar8 - 0x20) + (uint)((uVar8 - 0x20 & 0x80000000) != 0)) >> 1;
      if ((int)uVar7 < 0) {
        uVar7 = 0;
      }
      if (0x1f < (int)uVar7) {
        uVar7 = 0x1f;
      }
      uVar1 = uVar8;
      if ((int)uVar8 < 0) {
        uVar1 = uVar8 + 3;
      }
      uVar1 = ((int)uVar1 >> 2) + uVar8 + ((int)(((uVar8 & 0x80000000) != 0) + uVar8) >> 1) * -2 + 8
      ;
      if (0x1f < (int)uVar1) {
        uVar1 = 0x1f;
      }
      uVar2 = uVar8;
      if ((int)uVar8 < 0) {
        uVar2 = uVar8 + 0x1f;
      }
      iVar3 = uVar8 + ((int)uVar2 >> 5) * -0x20;
      iVar4 = iVar3 + -0x10;
      if (iVar4 < 0) {
        iVar4 = 0x10 - iVar3;
      }
      if ((int)uVar1 <= iVar4 << 2) {
        uVar2 = uVar1;
        if ((int)uVar1 < 0) {
          uVar2 = uVar1 + 3;
        }
        iVar4 = (int)uVar2 >> 2;
      }
      uVar5 = (ushort)iVar4;
      if (uVar8 == 100) {
        uVar5 = 0x1f;
      }
      if (uVar8 == 0x6e) {
        uVar5 = 0x1f;
      }
      if (uVar8 == 0x5a) {
        uVar5 = 0x1f;
      }
      if (uVar8 == 0x50) {
        uVar5 = 0x1f;
      }
      *puVar6 = (ushort)((uVar1 & 0x1f) << 10) | (ushort)((uVar7 & 0x1f) << 5) | uVar5 & 0x1f |
                0x8000;
      uVar8 = uVar8 + 1;
      puVar6 = puVar6 + 1;
    } while ((int)uVar8 < 0x80);
    iVar10 = iVar10 + 1;
    puVar9 = puVar9 + 0x80;
  } while (iVar10 < 1);
  return;
}

ORIG(0x0605F42C) bool f_0605F42C(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, undefined4 param_7,int param_8)
{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined1 *puVar5;
  int *a1;
  code *pcVar6;
  int *piVar7;
  bool bVar8;
  int iVar9;
  
  if ((*(volatile u8 *)0x0605FFC4) == '\0') {
    (*(volatile u8 *)0x0605FFC4) = '\x01';
    f_0605F328();
    iVar4 = 0;
    puVar3 = (undefined4 *)0x606043c;
    do {
      *puVar3 = 0xffffffff;
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar4 < 4);
    iVar4 = 0;
    puVar5 = (undefined1 *)0x606084c;
    puVar3 = (undefined4 *)0x606080c;
    do {
      *puVar3 = 0xffffffff;
      *puVar5 = 0xff;
      puVar5 = puVar5 + 1;
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar4 < 0x10);
  }
  piVar7 = (int *)(param_1 * 4 + 0x606043c);
  if (*piVar7 == -1) {
    iVar4 = param_1 * 0x28;
    *(int *)(iVar4 + 0x606039c) = param_2;
    a1 = (int *)(iVar4 + 0x606039c);
    *(int *)(iVar4 + 0x60603bc) = param_3;
    *(int *)(iVar4 + 0x60603a0) = *a1;
    *(int *)(iVar4 + 0x60603c0) = param_4;
    *(int *)(iVar4 + 0x60603a4) = *a1 + param_3 * (param_4 + -1) * 4;
    *(undefined4 *)(iVar4 + 0x60603ac) = 0;
    *(int *)(iVar4 + 0x60603b0) = param_3 * param_4 * 4 + param_2;
    iVar4 = s1st_dsp_job_new(0x11,(int)a1,0x605f610,1);
    *piVar7 = iVar4;
    if (iVar4 == -1) {
      return true;
    }
  }
  iVar4 = 0;
  piVar7 = (int *)0x606080c;
  do {
    if (*piVar7 == -1) break;
    iVar4 = iVar4 + 1;
    piVar7 = piVar7 + 1;
  } while (iVar4 < 0x10);
  bVar8 = iVar4 == 0x10;
  if (!bVar8) {
    *(char *)(iVar4 + 0x606084c) = (char)param_1;
    iVar9 = iVar4 * 0x3c;
    *(undefined4 *)(iVar9 + 0x606044c) = *(undefined4 *)(param_1 * 0x28 + 0x606039c);
    *(dword *)(iVar9 + 0x6060450) = param_8 * 0x100 + 0x606029c;
    *(undefined4 *)(iVar9 + 0x6060454) = 0;
    *(undefined4 *)(iVar9 + 0x6060458) = 0;
    *(int *)(iVar9 + 0x606045c) = param_3;
    *(int *)(iVar9 + 0x6060460) = param_4;
    *(undefined4 *)(iVar9 + 0x6060464) = 0;
    *(undefined4 *)(iVar9 + 0x6060468) = 0;
    *(int *)(iVar9 + 0x606046c) = param_3;
    *(int *)(iVar9 + 0x6060470) = param_4;
    *(int *)(iVar9 + 0x6060474) = param_5;
    *(undefined4 *)(iVar9 + 0x6060478) = param_6;
    pcVar6 = (code *)0x6020e14;
    *(undefined4 *)(iVar9 + 0x606047c) = param_7;
    iVar1 = s1st___sdivsi3(0x1000,param_5);
    *(int *)(iVar9 + 0x6060480) = iVar1;
    uVar2 = (*pcVar6)(0x10000,param_6);
    *(undefined4 *)(iVar9 + 0x6060484) = uVar2;
    iVar1 = s1st_dsp_job_new(0x22,iVar9 + 0x606044c,0,1);
    *(int *)(iVar4 * 4 + 0x606080c) = iVar1;
    bVar8 = iVar1 == -1;
    if (!bVar8) {
      return false;
    }
  }
  return bVar8;
}

ORIG(0x0605F5B4) bool f_0605F5B4(int param_1)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 * 4 + 0x606043c);
  bVar1 = iVar2 == -1;
  if (!bVar1) {
    s1st_dsp_job_kill(iVar2);
    iVar2 = 0;
    do {
      if (*(char *)(iVar2 + 0x606084c) == param_1) {
        s1st_dsp_job_kill(*(int *)(iVar2 * 4 + 0x606080c));
      }
      iVar2 = iVar2 + 1;
      bVar1 = false;
    } while (iVar2 < 0x10);
  }
  return bVar1;
}

ORIG(0x0605F610) void f_0605F610(int *param_1,int param_2)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  code *pcVar7;
  int iVar8;
  int iVar9;
  bool bVar10;
  
  iVar8 = param_1[8];
  iVar9 = param_1[9];
  if (param_2 == 0) {
    iVar6 = 0;
    bVar10 = iVar8 * iVar9 < 1;
    if (!bVar10) {
      do {
        iVar5 = iVar6 * 4;
        iVar6 = iVar6 + 1;
        *(undefined2 *)(*param_1 + iVar5) = 0;
        *(undefined2 *)(iVar5 + *param_1 + 2) = 0;
      } while (iVar6 < iVar8 * iVar9);
      bVar10 = iVar8 * iVar9 < 1;
    }
    iVar6 = 0;
    if (!bVar10) {
      do {
        iVar5 = iVar6 * 4;
        *(word *)(iVar5 + param_1[5]) = 0xff;
        *(word *)(param_1[5] + iVar5 + 2) = 200;
        if ((iVar6 < iVar8) || (iVar8 * (iVar9 + -1) <= iVar6)) {
          *(word *)(param_1[5] + iVar5 + 2) = 200;
          *(word *)(iVar5 + param_1[5]) = 0xf0;
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 < iVar8 * iVar9);
    }
    *(undefined2 *)param_1[5] = 0;
    *(undefined2 *)(param_1[5] + 2) = 0x10;
    iVar8 = iVar8 * iVar9 * 4;
    *(undefined2 *)(param_1[5] + iVar8 + -4) = 0;
    *(undefined2 *)(iVar8 + param_1[5] + -2) = 0x10;
  }
  else {
    if (((*(volatile u16 *)0x060214AC) & 8) == 0) {
      pcVar7 = (code *)0x6020e14;
      iVar6 = s1st___sdivsi3(0x1400,iVar8 * iVar9);
      iVar5 = (*pcVar7)(param_2,iVar6);
      if (param_2 != iVar5 * iVar6) {
        return;
      }
    }
    iVar6 = 0;
    do {
      iVar6 = iVar6 + 1;
      iVar5 = s1st_rand16();
      uVar1 = s1st_rand16();
      iVar2 = s1st___sdivsi3(iVar5,iVar8);
      iVar3 = s1st_rand16();
      *(ushort *)(((iVar5 - iVar2 * iVar8) + (uVar1 & 1) * iVar8 * (iVar9 + -1)) * 4 + *param_1 + 2)
           = ((ushort)iVar3 & 0x1f) * 0x80 - 0x7c0;
      iVar5 = s1st_rand16();
      uVar1 = s1st_rand16();
      iVar2 = s1st___sdivsi3(iVar5,iVar8);
      uVar4 = s1st_rand16();
      *(short *)(*param_1 + ((iVar5 - iVar2 * iVar8) + (uVar1 & 1) * iVar8 * (iVar9 + -1)) * 4) =
           (short)((uVar4 & 0x1f) << 4);
    } while (iVar6 < 2);
  }
  return;
}

ORIG(0x0605F7AC) void f_0605F7AC(void)
{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  ushort *puVar4;
  uint uVar5;
  ushort *puVar6;
  int iVar7;
  
  iVar7 = 0;
  puVar6 = (ushort *)0x606085c;
  do {
    uVar5 = 0;
    puVar4 = puVar6;
    do {
      uVar1 = uVar5;
      if ((int)uVar5 < 0) {
        uVar1 = uVar5 + 3;
      }
      uVar1 = ((int)uVar1 >> 2) + 3;
      if (0x1f < (int)uVar1) {
        uVar1 = 0x1f;
      }
      uVar2 = uVar5;
      if ((int)uVar5 < 0) {
        uVar2 = uVar5 + 3;
      }
      uVar3 = ((int)uVar2 >> 2) + (uVar5 & 1) + 1;
      if (0x1f < (int)uVar3) {
        uVar3 = 0x1f;
      }
      *puVar4 = (ushort)((uVar1 & 0x1f) << 10) | (ushort)((uVar3 & 0x1f) << 5) |
                (ushort)((int)uVar2 >> 2) & 0x1f | 0x8000;
      uVar5 = uVar5 + 1;
      puVar4 = puVar4 + 1;
    } while ((int)uVar5 < 0x80);
    iVar7 = iVar7 + 1;
    puVar6 = puVar6 + 0x80;
  } while (iVar7 < 1);
  return;
}

ORIG(0x0605F8C8) void f_0605F8C8(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  code *pcVar6;
  int iVar7;
  int iVar8;
  bool bVar9;
  int a1;
  
  iVar7 = param_1[8];
  iVar8 = param_1[9];
  if (param_2 == 0) {
    iVar5 = 0;
    bVar9 = iVar7 * iVar8 < 1;
    if (!bVar9) {
      do {
        iVar4 = iVar5 * 4;
        iVar5 = iVar5 + 1;
        *(undefined2 *)(*param_1 + iVar4) = 0;
        *(undefined2 *)(iVar4 + *param_1 + 2) = 0;
      } while (iVar5 < iVar7 * iVar8);
      bVar9 = iVar7 * iVar8 < 1;
    }
    iVar5 = 0;
    if (!bVar9) {
      do {
        iVar4 = iVar5 * 4;
        *(word *)(iVar4 + param_1[5]) = 0xff;
        *(word *)(param_1[5] + iVar4 + 2) = 200;
        if ((iVar5 < iVar7) || (iVar7 * (iVar8 + -1) <= iVar5)) {
          *(word *)(param_1[5] + iVar4 + 2) = 200;
          *(word *)(iVar4 + param_1[5]) = 0xf0;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < iVar7 * iVar8);
    }
    *(undefined2 *)param_1[5] = 0;
    *(undefined2 *)(param_1[5] + 2) = 0x10;
    iVar7 = iVar7 * iVar8 * 4;
    *(undefined2 *)(param_1[5] + iVar7 + -4) = 0;
    *(undefined2 *)(iVar7 + param_1[5] + -2) = 0x10;
  }
  else {
    if (((*(volatile u16 *)0x060214AC) & 8) == 0) {
      pcVar6 = (code *)0x6020e14;
      iVar5 = s1st___sdivsi3(0x1400,iVar7 * iVar8);
      iVar4 = (*pcVar6)(param_2,iVar5);
      if (param_2 != iVar4 * iVar5) {
        return;
      }
    }
    iVar5 = 0;
    do {
      iVar5 = iVar5 + 1;
      iVar4 = s1st_rand16();
      a1 = iVar7 * iVar8;
      iVar1 = s1st___sdivsi3(iVar4,a1);
      iVar2 = s1st_rand16();
      *(ushort *)((iVar4 - iVar1 * a1) * 4 + *param_1 + 2) = ((ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar4 = s1st_rand16();
      iVar1 = s1st___sdivsi3(iVar4,a1);
      uVar3 = s1st_rand16();
      *(short *)(*param_1 + (iVar4 - iVar1 * a1) * 4) = (short)((uVar3 & 0x1f) << 4);
    } while (iVar5 < 2);
  }
  return;
}

ORIG(0x0605FA4C) void f_0605FA4C(undefined4 param_1,uint param_2)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  (*(volatile u32 *)0x0606295C) = s1st_tex_addr((*(volatile u32 *)0x060600F4));
  (*(volatile u32 *)0x06062960) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  iVar2 = (*(volatile u32 *)0x0605FA44);
  uVar3 = param_2 & 0x3f;
  iVar1 = uVar3 * (*(volatile u32 *)0x0605FA44) * 2;
  (*(volatile u32 *)0x06062960) = (*(volatile u32 *)0x06062960) + iVar1;
  (*(volatile u32 *)0x06062964) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  (*(volatile u32 *)0x06062964) = (*(volatile u32 *)0x06062964) + iVar1;
  (*(volatile u32 *)0x06062968) = (0x40 - uVar3) * 0x40;
  (*(volatile u32 *)0x0606296C) = 0;
  (*(volatile u32 *)0x06062974) = s1st_tex_addr((*(volatile u32 *)0x060600F4));
  (*(volatile u32 *)0x06062974) = (0x3f - uVar3) * iVar2 * 2 + (*(volatile u32 *)0x06062974);
  (*(volatile u32 *)0x06062978) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  (*(volatile u32 *)0x0606297C) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  (*(volatile u32 *)0x06062984) = 0;
  (*(volatile u32 *)0x06062980) = uVar3 * 0x40;
  uVar3 = param_2 * 2 & 0x3f;
  (*(volatile u32 *)0x0606298C) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -1);
  (*(volatile u32 *)0x06062990) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  iVar1 = uVar3 * iVar2 * 2;
  (*(volatile u32 *)0x06062990) = (*(volatile u32 *)0x06062990) + iVar1;
  (*(volatile u32 *)0x06062994) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -3);
  (*(volatile u32 *)0x06062994) = (*(volatile u32 *)0x06062994) + iVar1;
  (*(volatile u32 *)0x06062998) = (0x40 - uVar3) * 0x40;
  (*(volatile u32 *)0x0606299C) = 3;
  (*(volatile u32 *)0x060629A4) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -1);
  (*(volatile u32 *)0x060629A4) = (0x3f - uVar3) * iVar2 * 2 + (*(volatile u32 *)0x060629A4);
  (*(volatile u32 *)0x060629A8) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  (*(volatile u32 *)0x060629AC) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -3);
  (*(volatile u32 *)0x060629B0) = uVar3 * 0x40;
  (*(volatile u32 *)0x060629B4) = 3;
  uVar3 = param_2 * 5 & 0x3f;
  (*(volatile u32 *)0x060629BC) = s1st_tex_addr((*(volatile u32 *)0x060600F4));
  (*(volatile u32 *)0x060629C0) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -3);
  iVar1 = uVar3 * iVar2 * 2;
  (*(volatile u32 *)0x060629C0) = (*(volatile u32 *)0x060629C0) + iVar1;
  (*(volatile u32 *)0x060629C4) = s1st_tex_addr(4);
  (*(volatile u32 *)0x060629C4) = (*(volatile u32 *)0x060629C4) + iVar1;
  (*(volatile u32 *)0x060629C8) = (0x40 - uVar3) * 0x40;
  (*(volatile u32 *)0x060629CC) = 1;
  (*(volatile u32 *)0x060629D4) = s1st_tex_addr((*(volatile u32 *)0x060600F4));
  (*(volatile u32 *)0x060629D4) = (0x3f - uVar3) * iVar2 * 2 + (*(volatile u32 *)0x060629D4);
  (*(volatile u32 *)0x060629D8) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -3);
  (*(volatile u32 *)0x060629DC) = s1st_tex_addr(4);
  (*(volatile u32 *)0x060629E0) = uVar3 * 0x40;
  (*(volatile u32 *)0x060629E4) = 1;
  return;
}

ORIG(0x0605FC38) void f_0605FC38(void)
{
  u32 pipe_frame[50];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  dword a1;
  int iVar4;
  int iVar5;
  word *pwVar6;
  
  pwVar6 = ((word *)((u8 *)pipe_frame + 0x0));
  iVar5 = 0;
  iVar4 = 0;
  do {
    iVar1 = (*(volatile u32 *)0x0605FA48);
    iVar2 = (*(volatile u32 *)0x0605FA44);
    iVar3 = 4;
    if (iVar5 != 4) {
      iVar3 = (*(volatile u32 *)0x060600F4) - iVar5;
    }
    iVar3 = s1st_vdp1_slot_alloc(iVar3,(*(volatile u32 *)0x0605FA44),(*(volatile u32 *)0x0605FA48),1,0x60b0000,0x10);
    *pwVar6 = 2;
    *(undefined2 *)((int)((word *)((u8 *)pipe_frame + 0x0)) + iVar4 + 2) = 0;
    *(word *)((int)((word *)((u8 *)pipe_frame + 0x0)) + iVar4 + 4) = 0xa8;
    *(undefined2 *)((int)((word *)((u8 *)pipe_frame + 0x0)) + iVar4 + 6) = 0;
    *(short *)((int)((ushort *)((u8 *)pipe_frame + 0xA)) + iVar4 + -2) = (short)(iVar3 >> 3);
    *(ushort *)((int)((ushort *)((u8 *)pipe_frame + 0xA)) + iVar4) = (ushort)((iVar2 >> 3) << 8) | (ushort)iVar1;
    *(word *)((int)((word *)((u8 *)pipe_frame + 0x1C)) + iVar4) = 0xffff;
    iVar4 = iVar4 + 0x20;
    iVar5 = iVar5 + 1;
    pwVar6 = pwVar6 + 0x10;
  } while (iVar5 < 5);
  iVar5 = 0;
  a1 = 0x6060040;
  iVar4 = 0;
  do {
    s1st_dsp_job_new(0x11,iVar4 + 0x605ffc8,0x605f8c8,1);
    iVar2 = s1st_tex_addr((*(volatile u32 *)0x060600F4) - iVar5);
    *(int *)(a1 + 0x30) = iVar2;
    s1st_dsp_job_new(0x22,a1,0,1);
    a1 = a1 + 0x3c;
    iVar5 = iVar5 + 1;
    iVar4 = iVar4 + 0x28;
  } while (iVar5 < 2);
  (*(volatile u32 *)0x0606295C) = s1st_tex_addr((*(volatile u32 *)0x060600F4));
  (*(volatile u32 *)0x06062960) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  iVar4 = (*(volatile u32 *)0x0605FA44);
  iVar5 = (*(volatile u32 *)0x0605FA44) * 0x40;
  (*(volatile u32 *)0x06062960) = (*(volatile u32 *)0x06062960) + iVar5;
  (*(volatile u32 *)0x06062964) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  (*(volatile u32 *)0x06062964) = (*(volatile u32 *)0x06062964) + iVar5;
  (*(volatile u32 *)0x0606296C) = 0;
  (*(volatile u32 *)0x06062968) = 0x800;
  (*(volatile u32 *)0x06062974) = s1st_tex_addr((*(volatile u32 *)0x060600F4));
  iVar4 = iVar4 * 0x3e;
  (*(volatile u32 *)0x06062974) = (*(volatile u32 *)0x06062974) + iVar4;
  (*(volatile u32 *)0x06062978) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  (*(volatile u32 *)0x0606297C) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  (*(volatile u32 *)0x06062980) = 0x800;
  (*(volatile u32 *)0x06062984) = 0;
  (*(volatile u32 *)0x0606298C) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -1);
  (*(volatile u32 *)0x06062990) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  (*(volatile u32 *)0x06062990) = (*(volatile u32 *)0x06062990) + iVar5;
  (*(volatile u32 *)0x06062994) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -3);
  (*(volatile u32 *)0x06062994) = (*(volatile u32 *)0x06062994) + iVar5;
  (*(volatile u32 *)0x06062998) = 0x800;
  (*(volatile u32 *)0x0606299C) = 3;
  (*(volatile u32 *)0x060629A4) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -1);
  (*(volatile u32 *)0x060629A4) = (*(volatile u32 *)0x060629A4) + iVar4;
  (*(volatile u32 *)0x060629A8) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -2);
  (*(volatile u32 *)0x060629AC) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -3);
  (*(volatile u32 *)0x060629B0) = 0x800;
  (*(volatile u32 *)0x060629B4) = 3;
  (*(volatile u32 *)0x060629BC) = s1st_tex_addr((*(volatile u32 *)0x060600F4));
  (*(volatile u32 *)0x060629C0) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -3);
  (*(volatile u32 *)0x060629C0) = (*(volatile u32 *)0x060629C0) + iVar5;
  (*(volatile u32 *)0x060629C4) = s1st_tex_addr(4);
  (*(volatile u32 *)0x060629C4) = (*(volatile u32 *)0x060629C4) + iVar5;
  (*(volatile u32 *)0x060629C8) = 0x800;
  (*(volatile u32 *)0x060629CC) = 1;
  (*(volatile u32 *)0x060629D4) = s1st_tex_addr((*(volatile u32 *)0x060600F4));
  (*(volatile u32 *)0x060629D4) = (*(volatile u32 *)0x060629D4) + iVar4;
  (*(volatile u32 *)0x060629D8) = s1st_tex_addr((*(volatile u32 *)0x060600F4) + -3);
  (*(volatile u32 *)0x060629DC) = s1st_tex_addr(4);
  (*(volatile u32 *)0x060629E0) = 0x800;
  (*(volatile u32 *)0x060629E4) = 1;
  s1st_dsp_job_new(0x33,0x606295c,0x605fa4c,1);
  s1st_dsp_job_chain(0x33,0x6062974,0);
  s1st_dsp_job_chain(0x33,0x606298c,0);
  s1st_dsp_job_chain(0x33,0x60629a4,0);
  s1st_dsp_job_chain(0x33,0x60629bc,0);
  s1st_dsp_job_chain(0x33,0x60629d4,0);
  f_0605F7AC();
  return;
}

