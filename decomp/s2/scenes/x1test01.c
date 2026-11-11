/* X1TEST01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
void f_0605F4C8(void);
void f_0605F8A8(undefined4 param_1,int param_2);
void f_0605F96C(void);

ORIG(0x0605F4C8) void f_0605F4C8(void)
{
  uint uVar1;
  uint uVar2;
  int iVar3;
  ushort *puVar4;
  int iVar5;
  ushort uVar6;
  uint uVar7;
  int iVar8;
  ushort *puVar9;
  
  iVar8 = 0;
  puVar9 = (ushort *)0x60617f0;
  do {
    uVar7 = 0;
    puVar4 = puVar9;
    do {
      if (iVar8 == 0) {
        uVar2 = uVar7;
        if ((int)uVar7 < 0) {
          uVar2 = uVar7 + 3;
        }
        uVar1 = (((int)uVar2 >> 2) + (uVar7 & 1)) - 10;
        uVar2 = uVar7;
        if ((int)uVar7 < 0) {
          uVar2 = uVar7 + 0xf;
        }
        iVar5 = ((int)uVar2 >> 4) + -8;
        uVar2 = uVar7;
        if ((int)uVar7 < 0) {
          uVar2 = uVar7 + 3;
        }
        uVar2 = ((int)uVar2 >> 2) - 7;
        if (0x1f < iVar5) {
          iVar5 = 0x1f;
        }
        if (iVar5 < 0) {
          iVar5 = 0;
        }
        uVar6 = (ushort)iVar5;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        if ((int)uVar2 < 0) {
          uVar2 = 0;
        }
        if ((int)uVar1 < 0) {
          uVar1 = 0;
        }
        if ((uVar7 & 1) != 0) {
          uVar1 = uVar1 + 1;
        }
      }
      else {
        uVar2 = uVar7 - 0x40;
        if ((int)uVar2 < 0) {
          uVar2 = 0;
        }
        iVar5 = uVar2 * 3;
        iVar3 = iVar5;
        if (iVar5 < 0) {
          iVar3 = iVar5 + 7;
        }
        uVar6 = (ushort)(iVar3 >> 3);
        uVar2 = ((int)(((uVar2 & 0x80000000) != 0) + uVar2) >> 1) + 4;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        if (iVar5 < 0) {
          iVar5 = iVar5 + 3;
        }
        uVar1 = iVar5 >> 2;
      }
      if (0x1f < (int)uVar1) {
        uVar1 = 0x1f;
      }
      *puVar4 = (ushort)((uVar1 & 0x1f) << 10) | (ushort)((uVar2 & 0x1f) << 5) | uVar6 & 0x1f |
                0x8000;
      uVar7 = uVar7 + 1;
      puVar4 = puVar4 + 1;
    } while (0x7f >= (int)uVar7);
    puVar9 = puVar9 + 0x80;
    iVar8 = iVar8 + 1;
  } while (iVar8 <= (int)(uint)(0x7f < (int)uVar7));
  return;
}

ORIG(0x0605F8A8) void f_0605F8A8(undefined4 param_1,int param_2)
{
  uint uVar1;
  
  if (param_2 < 0) {
    param_2 = param_2 + 7;
  }
  uVar1 = param_2 >> 3 & 0x1f;
  (*(volatile u32 *)0x060621F0) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060632C8)));
  (*(volatile u32 *)0x060621F4) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060632CA)));
  (*(volatile u32 *)0x060621F4) = (*(volatile u32 *)0x060621F4) + uVar1 * 0x40;
  (*(volatile u32 *)0x060621F8) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060632CA)));
  (*(volatile u32 *)0x060621F8) = (*(volatile u32 *)0x060621F8) + uVar1 * 0x40;
  (*(volatile u32 *)0x060621FC) = (0x20 - uVar1) * 0x20;
  (*(volatile u32 *)0x06062200) = 0;
  (*(volatile u32 *)0x06062208) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060632C8)));
  (*(volatile u32 *)0x06062208) = (0x1f - uVar1) * 0x40 + (*(volatile u32 *)0x06062208);
  (*(volatile u32 *)0x0606220C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060632CA)));
  (*(volatile u32 *)0x06062210) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060632CA)));
  (*(volatile u32 *)0x06062218) = 0;
  (*(volatile u32 *)0x06062214) = uVar1 * 0x20;
  return;
}

ORIG(0x0605F96C) void f_0605F96C(void)
{
  int iVar1;
  dword a1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  f_0605F4C8();
  (*(volatile u16 *)0x060632C8) = 8;
  a1 = 0x60613d0;
  iVar3 = 0;
  do {
    s1st_dsp_job_new(0x11,iVar3 + 0x6061358,FN(0x0605F5D4),1);
    iVar1 = s1st_tex_addr((u16)((int)*(undefined2 *)(iVar2 * 2 + 0x60632c8)));
    *(int *)(a1 + 0x30) = iVar1;
    s1st_dsp_job_new(0x22,a1,0,1);
    a1 = a1 + 0x3c;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x28;
  } while (iVar2 < 1);
  return;
}

