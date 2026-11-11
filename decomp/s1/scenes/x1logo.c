/* X1LOGO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_05708 ((s32 (*)())0x06005708)
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
void f_0605E088(void);
void f_0605E494(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5, undefined2 param_6,ushort param_7);
void f_0605E54C(void);
void f_0605E6F8(void);
void f_0605E870(void);
void f_0605E9E8(void);
void f_0605EB80(void);
void f_0605EC60(void);
void f_0605ED48(void);
void f_0605FEE4(void);
void f_0605FF44(word *param_1,word *param_2,int param_3,int param_4,char param_5,int param_6);

ORIG(0x0605E088) void f_0605E088(void)
{
  f_0605E494(0x6060ab4,0,0,0x140,0xe0,(*(volatile u32 *)0x06060D3C),0);
  s1st_05544(0x6060ab4,(*(volatile u32 *)0x06023A18) + 0xa0000);
  if ((*(volatile s32 *)0x06060CE8) != 9999) {
    (*(volatile s32 *)0x06060CE8) = (*(volatile s32 *)0x06060CE8) + -1;
  }
  if ((*(volatile s32 *)0x06060CE8) < 10) {
    f_0605E494(0x6060ad4,0,0x38,0xc0,0x20,(*(volatile u32 *)0x06060D18),0);
    s1st_05544(0x6060ad4,(*(volatile u32 *)0x06023A18) + 0xa0000);
  }
  if ((*(volatile s32 *)0x06060CE8) == 0) {
    (*(volatile s32 *)0x06060CE8) = 0xf;
  }
  return;
}

ORIG(0x0605E494) void f_0605E494(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5, undefined2 param_6,ushort param_7)
{
  short sVar1;
  uint uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  *param_1 = 2;
  param_1[1] = 0;
  param_1[2] = param_7 | 0xa8;
  param_1[3] = 0;
  param_1[4] = param_6;
  uVar2 = param_4;
  if ((int)param_4 < 0) {
    uVar2 = param_4 + 7;
  }
  param_1[5] = (ushort)(((int)uVar2 >> 3) << 8) | (ushort)param_5;
  sVar3 = (short)((int)(param_4 + ((param_4 & 0x80000000) != 0)) >> 1);
  sVar4 = param_2 - sVar3;
  param_1[6] = sVar4;
  sVar1 = (short)((int)(param_5 + ((param_5 & 0x80000000) != 0)) >> 1);
  sVar5 = param_3 - sVar1;
  param_1[7] = sVar5;
  sVar3 = sVar3 + param_2;
  param_1[8] = sVar3;
  param_1[9] = sVar5;
  param_1[10] = sVar3;
  param_3 = param_3 + sVar1;
  param_1[0xb] = param_3;
  param_1[0xc] = sVar4;
  param_1[0xd] = param_3;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  return;
}

ORIG(0x0605E54C) void f_0605E54C(void)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 4;
  iVar2 = 0x80;
  do {
    s1st_05708(iVar2 + 0x6060e24,(*(volatile u32 *)0x06023A18) + 0xa0000,0x60608e4);
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + -0x20;
  } while (-1 < iVar3);
  iVar2 = 4;
  iVar3 = 0x80;
  do {
    if (*(char *)(iVar2 + 0x6060cf4) != '\0') {
      f_0605E494(iVar3 + 0x6060974U,*(undefined4 *)(iVar2 * 4 + 0x6060d04),
                 *(undefined4 *)(iVar2 * 4 + 0x6060d84),0x130,0x70,(*(volatile u32 *)0x06060CEC),2);
      s1st_05544(iVar3 + 0x6060974U,(*(volatile u32 *)0x06023A18) + 0xa0000);
    }
    if (*(char *)(iVar2 + 0x6060dfc) != '\0') {
      f_0605E494(iVar3 + 0x6060a14U,*(undefined4 *)(iVar2 * 4 + 0x6060e04),
                 *(undefined4 *)(iVar2 * 4 + 0x6060d64),0x130,0x70,(*(volatile u32 *)0x06060CEC),2);
      s1st_05544(iVar3 + 0x6060a14U,(*(volatile u32 *)0x06023A18) + 0xa0000);
    }
    iVar2 = iVar2 + -1;
    iVar3 = iVar3 + -0x20;
  } while (1 < iVar2);
  bVar1 = (*(volatile s8 *)0x06060CF4) == '\0';
  if (!bVar1) {
    f_0605E494(0x6060974,(*(volatile u32 *)0x06060D04),(*(volatile u32 *)0x06060D84),0x130,0x70,(*(volatile u32 *)0x06060CEC),0);
    s1st_05544(0x6060974,(*(volatile u32 *)0x06023A18) + 0xa0000);
    bVar1 = (*(volatile s8 *)0x06060CF4) == '\0';
  }
  if (bVar1) {
    f_0605E494(0x6060a14,(*(volatile u32 *)0x06060E04),(*(volatile u32 *)0x06060D64),0x130,0x70,(*(volatile u32 *)0x06060CEC),4);
    (*(volatile u16 *)0x06060A30) = (undefined2)((*(volatile s32 *)0x06060D98) >> 3);
  }
  else {
    f_0605E494(0x6060a14,(*(volatile u32 *)0x06060E04),(*(volatile u32 *)0x06060D64),0x130,0x70,(*(volatile u32 *)0x06060CEC),0);
  }
  s1st_05544(0x6060a14,(*(volatile u32 *)0x06023A18) + 0xa0000);
  return;
}

ORIG(0x0605E6F8) void f_0605E6F8(void)
{
  char cVar1;
  short sVar2;
  int iVar3;
  short *psVar4;
  char *pcVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = 0;
  piVar7 = (int *)0x6060d04;
  piVar6 = (int *)0x6060d84;
  iVar9 = 0;
  do {
    pcVar5 = (char *)(iVar8 + 0x6060ca4);
    cVar1 = *pcVar5;
    if (cVar1 == '\x01') {
      *piVar7 = *piVar7 + *(int *)(iVar9 + 0x6060cd4U);
      *piVar6 = *piVar6 + *(int *)(iVar9 + 0x6060d44U);
      if (0xa8 < *piVar7) {
        *pcVar5 = '\x02';
        *(int *)(iVar9 + 0x6060cd4U) = -9;
        *(int *)(iVar9 + 0x6060d44U) = -0xc;
        *piVar7 = 0xa8;
        *piVar6 = 0xe0;
        *(undefined1 *)(iVar8 + 0x6060cf4) = 0;
      }
    }
    else if (cVar1 < '\x02') {
      if (cVar1 == '\0') {
        psVar4 = (short *)(iVar8 * 2 + 0x6060cc4);
        sVar2 = *psVar4;
        if (sVar2 < 1) {
          *piVar7 = *piVar7 + *(int *)(iVar9 + 0x6060cd4U);
          *piVar6 = *piVar6 + *(int *)(iVar9 + 0x6060d44U);
          if (0xa8 < *piVar7) {
            *pcVar5 = '\x01';
            *(int *)(iVar9 + 0x6060cd4U) = 9;
            *(int *)(iVar9 + 0x6060d44U) = 0xc;
            *piVar7 = -0xa8;
            *piVar6 = -0xe0;
          }
        }
        else {
LAB_0605e7c8:
          *psVar4 = sVar2 + -1;
        }
      }
    }
    else if (cVar1 == '\x02') {
      psVar4 = (short *)(iVar8 * 2 + 0x6060cc4);
      sVar2 = *psVar4;
      if (0 < sVar2) goto LAB_0605e7c8;
      pcVar5 = (char *)(iVar8 + 0x6060cf4);
      if (*pcVar5 == '\x01') {
        *piVar7 = *piVar7 + -6;
        iVar3 = *piVar6;
        *piVar6 = iVar3 + -8;
        if ((*piVar7 < -0xd) && (iVar3 + -8 < -7)) {
          *pcVar5 = '\x02';
        }
      }
      else if (*pcVar5 == '\x02') {
        *piVar7 = *piVar7 + 3;
        *piVar6 = *piVar6 + 4;
        if (0 < *piVar7) {
          *piVar7 = 0;
        }
        if (0 < *piVar6) {
          *piVar6 = 0;
        }
        if ((*piVar7 == 0) && (*piVar6 == 0)) {
          *pcVar5 = '\0';
        }
      }
    }
    piVar7 = piVar7 + 1;
    piVar6 = piVar6 + 1;
    iVar8 = iVar8 + 1;
    iVar9 = iVar9 + 4;
    if (4 < iVar8) {
      return;
    }
  } while( true );
}

ORIG(0x0605E870) void f_0605E870(void)
{
  char cVar1;
  short sVar2;
  int iVar3;
  short *psVar4;
  char *pcVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = 0;
  piVar7 = (int *)0x6060e04;
  piVar6 = (int *)0x6060d64;
  iVar9 = 0;
  do {
    pcVar5 = (char *)(iVar8 + 0x6060dd4);
    cVar1 = *pcVar5;
    if (cVar1 == '\x01') {
      *piVar7 = *piVar7 + *(int *)(iVar9 + 0x6060d24U);
      *piVar6 = *piVar6 + *(int *)(iVar9 + 0x6060da4U);
      if (*piVar7 < -0xa8) {
        *pcVar5 = '\x02';
        *(int *)(iVar9 + 0x6060d24U) = 9;
        *(int *)(iVar9 + 0x6060da4U) = 0xc;
        *piVar7 = -0xa8;
        *piVar6 = -0xe0;
        *(undefined1 *)(iVar8 + 0x6060dfc) = 0;
      }
    }
    else if (cVar1 < '\x02') {
      if (cVar1 == '\0') {
        psVar4 = (short *)(iVar8 * 2 + 0x6060cb4);
        sVar2 = *psVar4;
        if (sVar2 < 1) {
          *piVar7 = *piVar7 + *(int *)(iVar9 + 0x6060d24U);
          *piVar6 = *piVar6 + *(int *)(iVar9 + 0x6060da4U);
          if (*piVar7 < -0xa8) {
            *pcVar5 = '\x01';
            *(int *)(iVar9 + 0x6060d24U) = -9;
            *(int *)(iVar9 + 0x6060da4U) = -0xc;
            *piVar7 = 0xa8;
            *piVar6 = 0xe0;
          }
        }
        else {
LAB_0605e940:
          *psVar4 = sVar2 + -1;
        }
      }
    }
    else if (cVar1 == '\x02') {
      psVar4 = (short *)(iVar8 * 2 + 0x6060cb4);
      sVar2 = *psVar4;
      if (0 < sVar2) goto LAB_0605e940;
      pcVar5 = (char *)(iVar8 + 0x6060dfc);
      if (*pcVar5 == '\x01') {
        *piVar7 = *piVar7 + 6;
        iVar3 = *piVar6;
        *piVar6 = iVar3 + 8;
        if ((0xd < *piVar7) && (7 < iVar3 + 8)) {
          *pcVar5 = '\x02';
        }
      }
      else if (*pcVar5 == '\x02') {
        *piVar7 = *piVar7 + -3;
        *piVar6 = *piVar6 + -4;
        if (*piVar7 < 0) {
          *piVar7 = 0;
        }
        if (*piVar6 < 0) {
          *piVar6 = 0;
        }
        if ((*piVar7 == 0) && (*piVar6 == 0)) {
          *pcVar5 = '\0';
        }
      }
    }
    piVar7 = piVar7 + 1;
    piVar6 = piVar6 + 1;
    iVar8 = iVar8 + 1;
    iVar9 = iVar9 + 4;
    if (4 < iVar8) {
      return;
    }
  } while( true );
}

ORIG(0x0605E9E8) void f_0605E9E8(void)
{
  dword *pdVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  f_0605FEE4();
  (*(volatile u16 *)0x06060CF0) = 0;
  (*(volatile u8 *)0x06060D58) = 0;
  pdVar1 = (dword *)0x6060e24;
  do {
    *pdVar1 = 0xfdfc0000;
    pdVar1[1] = 0xf40000;
    pdVar1[2] = 0x2050000;
    pdVar1[3] = 0xf40000;
    pdVar1[4] = 0x2050000;
    pdVar1[5] = 0x4f80000;
    pdVar1[6] = 0xfdfc0000;
    pdVar1[7] = 0x4f80000;
    iVar3 = iVar2 * 4;
    *(undefined4 *)(iVar3 + 0x6060d04) = 0;
    *(undefined4 *)(iVar3 + 0x6060d84) = 0;
    *(undefined4 *)(iVar3 + 0x6060e04) = 0;
    *(undefined4 *)(iVar3 + 0x6060d64) = 0;
    *(undefined1 *)(iVar2 + 0x6060cf4) = 1;
    *(undefined1 *)(iVar2 + 0x6060dfc) = 1;
    *(undefined4 *)(iVar3 + 0x6060ec4) = 1;
    *(undefined2 *)(iVar2 * 2 + 0x6060dc4) = 0;
    *(undefined1 *)(iVar2 + 0x6060ca4) = 0;
    *(undefined1 *)(iVar2 + 0x6060dd4) = 0;
    *(undefined4 *)(iVar3 + 0x6060cd4) = 9;
    *(undefined4 *)(iVar3 + 0x6060d44) = 0xfffffff4;
    *(undefined4 *)(iVar3 + 0x6060d24) = 0xfffffff7;
    *(undefined4 *)(iVar3 + 0x6060da4) = 0xc;
    iVar2 = iVar2 + 1;
    pdVar1 = pdVar1 + 8;
  } while (iVar2 < 5);
  (*(volatile u16 *)0x06060CC4) = 0x16;
  (*(volatile u16 *)0x06060CC6) = 0x18;
  (*(volatile u16 *)0x06060CC8) = 0x1b;
  (*(volatile u16 *)0x06060CCA) = 0x1f;
  (*(volatile u16 *)0x06060CCC) = 0x24;
  (*(volatile u16 *)0x06060CB4) = 0x16;
  (*(volatile u16 *)0x06060CB6) = 0x18;
  (*(volatile u16 *)0x06060CB8) = 0x1b;
  (*(volatile u16 *)0x06060CBA) = 0x1f;
  (*(volatile u16 *)0x06060CBC) = 0x24;
  (*(volatile u32 *)0x06060DE4) = 0x10;
  (*(volatile u32 *)0x06060DE8) = 0xc;
  (*(volatile u32 *)0x06060DEC) = 8;
  (*(volatile u32 *)0x06060DF0) = 4;
  (*(volatile u32 *)0x06060DF4) = 0;
  (*(volatile u16 *)0x06060EDC) = 0;
  (*(volatile u16 *)0x06060EDE) = 0;
  (*(volatile u16 *)0x06060EE0) = 0;
  (*(volatile u16 *)0x06060EE2) = 0;
  (*(volatile u16 *)0x06060D38) = 0;
  (*(volatile u16 *)0x06060E18) = 0;
  (*(volatile u16 *)0x06060D1C) = 0xffff;
  return;
}

ORIG(0x0605EB80) void f_0605EB80(void)
{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  short *psVar5;
  
  iVar4 = 0;
  if ((*(volatile s8 *)0x06060D58) == '\0') {
    piVar3 = (int *)0x6060e24;
    do {
      piVar2 = (int *)(iVar4 * 4 + 0x6060de4);
      iVar1 = *piVar2;
      if (iVar1 < 1) {
        piVar2 = (int *)(iVar4 * 4 + 0x6060ec4);
        if (*piVar2 == 1) {
          *piVar3 = *piVar3 + 0x120000;
          piVar3[2] = piVar3[2] + -0x120000;
          piVar3[4] = piVar3[4] + -0x120000;
          piVar3[6] = piVar3[6] + 0x120000;
          piVar3[5] = piVar3[5] - 0x240000;
          piVar3[7] = piVar3[7] - 0x240000;
          piVar3[1] = piVar3[1] - 0xc0000;
          piVar3[3] = piVar3[3] - 0xc0000;
          piVar3[5] = piVar3[5] - 0xc0000;
          piVar3[7] = piVar3[7] - 0xc0000;
          psVar5 = (short *)(iVar4 * 2 + 0x6060dc4);
          if (*psVar5 < 0x1a) {
            *psVar5 = *psVar5 + 1;
          }
          if (*psVar5 == 0x1a) {
            *piVar2 = 2;
          }
        }
      }
      else {
        *piVar2 = iVar1 + -1;
      }
      iVar4 = iVar4 + 1;
      piVar3 = piVar3 + 8;
    } while (iVar4 < 5);
  }
  (*(volatile s16 *)0x06060CF0) = (*(volatile s16 *)0x06060CF0) + 0xe38;
  return;
}

ORIG(0x0605EC60) void f_0605EC60(void)
{
  ushort *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  int iVar6;
  
  puVar1 = (*(u16 *volatile *)0x06060D98);
  (*(volatile s16 *)0x06060D38) = (*(volatile s16 *)0x06060D38) + -1;
  iVar4 = (int)(*(volatile s16 *)0x06060D38);
  iVar3 = iVar4 + 4;
  iVar2 = iVar3;
  if (iVar3 < 0) {
    iVar2 = iVar4 + 0x13;
  }
  iVar6 = *(int *)((iVar3 + (iVar2 >> 4) * -0x10) * 4 + 0x60608f0);
  iVar3 = iVar4 + 2;
  iVar2 = iVar3;
  if (iVar3 < 0) {
    iVar2 = iVar4 + 0x11;
  }
  iVar2 = *(int *)((iVar3 + (iVar2 >> 4) * -0x10) * 4 + 0x60608f0);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xf;
  }
  iVar4 = *(int *)((short)((*(volatile s16 *)0x06060D38) + (short)(iVar4 >> 4) * -0x10) * 4 + 0x60608f0);
  *(*(u16 *volatile *)0x06060D98) = (ushort)(iVar6 << 10) | (ushort)(iVar6 << 5) | 0x8000 | (ushort)iVar6;
  uVar5 = (ushort)(iVar2 << 10) | (ushort)(iVar2 << 5) | 0x8000 | (ushort)iVar2;
  puVar1[1] = uVar5;
  puVar1[2] = (ushort)(iVar4 << 10) | (ushort)(iVar4 << 5) | 0x8000 | (ushort)iVar4;
  puVar1[3] = uVar5;
  if ((*(volatile s16 *)0x06060D38) < 1) {
    (*(volatile s16 *)0x06060D38) = 0x10;
  }
  return;
}

ORIG(0x0605ED48) void f_0605ED48(void)
{
  undefined2 *puVar1;
  int a0;
  
  (*(code *)0x2431260)(0x13a,0x25c0e800);
  puVar1 = (*(u16 *volatile *)0x06021924);
  *(*(u16 *volatile *)0x06021924) = 0x68;
  puVar1[1] = 0x68;
  puVar1[2] = 0x1d00;
  puVar1[3] = 0xd68;
  (*(volatile u16 *)0x060608E4) = 0;
  (*(code *)0x2431260)(0x100,0x6090000);
  s1st_dma_copy(0x25c159c0,0x6090000,0x10a00);
  (*(volatile u32 *)0x06060CEC) = 0x2b38;
  (*(volatile u32 *)0x06060DB8) = 0x25c159c0;
  (*(volatile s32 *)0x06060D3C) = 0x25c263c0;
  (*(code *)0x2431260)(0xfe,0x25c263c0);
  (*(volatile s32 *)0x06060D3C) = (int)(*(volatile s32 *)0x06060D3C) >> 3 & 0xffff;
  (*(volatile s32 *)0x06060D98) = 0x25c493c0;
  s1st_dma_copy(0x25c493c0,0x6060edc,8);
  (*(volatile u16 *)0x060608EA) = 0x9278;
  a0 = (*(volatile s32 *)0x06060D98) + 0x80;
  s1st_decompress(0x60600a8,0x6078000);
  s1st_dma_copy(a0,0x6078000,0x3000);
  (*(volatile u32 *)0x06060D18) = a0 >> 3 & 0xffff;
  return;
}

ORIG(0x0605FEE4) void f_0605FEE4(void)
{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  uVar3 = 0;
  do {
    uVar2 = (undefined4)((ulonglong)((longlong)(int)uVar3 * 0xb60b60b7) >> 0x20);
    uVar2 = (s32)(uVar2) >> 8;
    iVar1 = s1st_cos((s16)((int)(short)((short)uVar2 + (ushort)((uVar3 & 0x80000000) != 0))));
    *(int *)(iVar4 * 4 + 0x6061914) = iVar1;
    uVar3 = uVar3 + 0x10000;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x168);
  return;
}

ORIG(0x0605FF44) void f_0605FF44(word *param_1,word *param_2,int param_3,int param_4,char param_5,int param_6)
{
  bool bVar1;
  int iVar2;
  word *pwVar3;
  int iVar4;
  word *pwVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  word *pwStack_28;
  
  iVar10 = 1;
  iVar6 = 0;
  iVar9 = 0;
  uVar7 = (*(volatile u32 *)0x0606096C) + 8;
  if (0x167 < (*(volatile u32 *)0x0606096C) + 8) {
    uVar7 = (*(volatile u32 *)0x0606096C) - 0x160;
  }
  (*(volatile u32 *)0x0606096C) = uVar7;
  (*(volatile s32 *)0x06060970) = param_6 << 0x10;
  uVar7 = (*(volatile u32 *)0x0606096C);
  pwStack_28 = param_1;
  if (0 < param_4) {
    do {
      pwVar5 = param_2;
      if ((int)0xffff < (*(volatile s32 *)0x06060970)) {
        iVar2 = s1st_slMulFX(*(int *)(uVar7 * 4 + 0x6061914),(*(volatile s32 *)0x06060970));
        pwVar5 = param_2 + (short)((uint)iVar2 >> 0x10) * iVar10;
        bVar1 = iVar10 == 1;
        iVar10 = 1;
        if (bVar1) {
          iVar10 = -1;
        }
      }
      uVar8 = uVar7 + 8;
      if (0x167 < uVar8) {
        uVar8 = uVar7 - 0x160;
      }
      if (param_5 == '\x01') {
        iVar6 = (int)pwVar5 - (int)param_2 >> 1;
        if (iVar6 < 0) {
          iVar4 = 0;
          iVar2 = iVar6;
          if (0 < -iVar6) {
            do {
              iVar4 = iVar4 + 1;
              param_2[param_3 + iVar2] = 0x7fff;
              iVar2 = iVar2 + 1;
            } while (iVar4 < -iVar6);
          }
        }
        else {
          iVar2 = 0;
          pwVar3 = param_2;
          if (0 < iVar6) {
            do {
              *pwVar3 = 0x7fff;
              iVar2 = iVar2 + 1;
              pwVar3 = pwVar3 + 1;
            } while (iVar2 < iVar6);
          }
        }
        if (iVar6 < 0) {
          iVar6 = -iVar6;
        }
      }
      else if (param_5 == '\x02') {
        iVar6 = 0;
      }
      iVar2 = 0;
      if (0 < param_3 - iVar6) {
        pwVar3 = pwStack_28;
        do {
          if ((param_2 <= pwVar5) && (pwVar5 < param_2 + param_3)) {
            *pwVar5 = *pwVar3;
          }
          pwVar3 = pwVar3 + 1;
          iVar2 = iVar2 + 1;
          pwVar5 = pwVar5 + 1;
        } while (iVar2 < param_3 - iVar6);
      }
      iVar9 = iVar9 + 1;
      pwStack_28 = pwStack_28 + param_3;
      param_2 = param_2 + param_3;
      uVar7 = uVar8;
    } while (iVar9 < param_4);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define s1st_memset ((s32 (*)())0x06020EB4)
#define FUN_0601566a ((s32 (*)())FN1ST(0x0601566A))
undefined4 f_0605E148(void);

ORIG(0x0605E148) undefined4 f_0605E148(void)
{
  /* funcdiff: --stub 0605FF44=0,060111C0=0,06014090=0,060120D8=0,06020EB4=0,06016E04=0 --nargs 0605FF44=4,060111C0=1,06014090=0,060120D8=0,06020EB4=3,06016E04=3,060C02D8=0 --stub-captured --steps 20000000 */  /* the logo loop runs 900 frames; with the waits and the memset and dma copy answered, the grid runs to the return instead of stopping both versions at different places; the calls' arguments are compared; the draw routine in the file is tested on its own and stubbed here so the captured call, which would stop at its step limit in the middle of the drawing, runs to the return; 060C02D8 (the voice stop) takes no arguments */
  bool bVar1;
  ushort *puVar2;
  uint uVar3;
  int iVar4;
  int local_24;
  
  s1st_callbacks_reset();
  iVar4 = 0x30;
  f_0605E9E8();
  bVar1 = false;
  f_0605ED48();
  s1st_task_add(FN(0x0605E54C),0x100);
  s1st_wait_frames(1);
  s1st_fade_in(0x73,0x1e);
  s1st_fade_wait();
  FUN_0601566a();
  s1st_1568A(0);
  local_24 = 0;
  while( true ) {
    f_0605EB80();
    if ((*(volatile s8 *)0x06060D58) == '\0') {
      if ((*(volatile s8 *)0x06060CF8) == '\0') {
        (*(volatile u32 *)0x06060D04) = 0;
        (*(volatile u32 *)0x06060D84) = 0xfffffff1;
        (*(volatile u32 *)0x06060E04) = 0;
        (*(volatile u32 *)0x06060D64) = 0xfffffff1;
        if (0 < iVar4) {
          iVar4 = iVar4 + -1;
        }
        s1st_memset(0x60a0a00,0,0x10a00);
        f_0605FF44(0x6090000,0x60a0a00,0x130,0x70,2,iVar4 << 2);
        s1st_dma_copy((*(volatile u32 *)0x06060DB8),0x60a0a00,0x10a00);
        puVar2 = (*(u16 *volatile *)0x06060D98);
        (*(volatile s16 *)0x06060E18) = (*(volatile s16 *)0x06060E18) + 1;
        uVar3 = (int)((int)(*(volatile s16 *)0x06060E18) + (uint)(((int)(*(volatile s16 *)0x06060E18) & 0x80000000U) != 0)) >> 1 &
                0x1f;
        *(*(u16 *volatile *)0x06060D98) = (ushort)(uVar3 << 10) | (ushort)(uVar3 << 5) | (ushort)uVar3;
        uVar3 = (int)((int)(*(volatile s16 *)0x06060E18) + (uint)(((int)(*(volatile s16 *)0x06060E18) & 0x80000000U) != 0)) >> 1 &
                0x1f;
        puVar2[1] = (ushort)(uVar3 << 10) | (ushort)(uVar3 << 5) | (ushort)uVar3;
        uVar3 = (int)((int)(*(volatile s16 *)0x06060E18) + (uint)(((int)(*(volatile s16 *)0x06060E18) & 0x80000000U) != 0)) >> 1 &
                0x1f;
        puVar2[2] = (ushort)(uVar3 << 10) | (ushort)(uVar3 << 5) | (ushort)uVar3;
        if (iVar4 == 0) {
          (*(volatile s8 *)0x06060D58) = '\x01';
          (*(volatile s16 *)0x06060E18) = 0;
          (*(volatile u16 *)0x06060A30) = 0;
        }
      }
      else {
        f_0605E6F8();
        f_0605E870();
      }
    }
    if ((*(volatile s8 *)0x06060D58) == '\x01') {
      (*(volatile s16 *)0x06060E18) = (*(volatile s16 *)0x06060E18) + 1;
      if ((*(volatile s16 *)0x06060E18) < 0x10) {
        f_0605EC60();
      }
      if ((*(volatile s16 *)0x06060E18) == 0x1e) {
        (*(volatile s8 *)0x06060D58) = '\x02';
        (*(volatile s16 *)0x06060E18) = 0;
      }
    }
    if ((*(volatile s8 *)0x06060D58) == '\x02') {
      s1st_fade_white(0x73,1);
      s1st_task_remove(FN(0x0605E54C));
      (*(volatile u32 *)0x06060CE8) = 0x96;
      s1st_task_add(FN(0x0605E088),0x100);
      s1st_fade_wait();
      s1st_fade_in(0x73,0x3c);
      (*(volatile s8 *)0x06060D58) = '\x03';
    }
    if (((*(volatile s16 *)0x060214AC) & 0x800) != 0) break;
    s1st_wait_frames(1);
    local_24 = local_24 + 1;
    if (899 < local_24) {
LAB_0605e3f6:
      (*(volatile u32 *)0x06060CE8) = 9999;
      if (!bVar1) {
        *(uint *)((*(volatile u32 *)0x0602A06C) + 4) = (uint)!bVar1;
      }
      else {
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
      }
      (*(code *)0x60c010c)();
      (*(code *)0x2431250)(0x154,0x6080000);
      (*(code *)0x2431250)(0x158,0x6088000);
      (*(code *)0x2431250)(0x15b,0x6068000);
      (*(code *)0x2431250)(0x15c,0x6070000);
      s1st_load_wait();
      return 0;
    }
  }
  bVar1 = true;
  if ((*(volatile s8 *)0x06060D58) != '\x03') {
    s1st_fade_white(0x73,1);
    s1st_task_remove(FN(0x0605E54C));
    s1st_task_add(FN(0x0605E088),0x100);
    s1st_fade_wait();
    s1st_fade_in(0x73,0x3c);
    s1st_fade_wait();
  }
  goto LAB_0605e3f6;
}

