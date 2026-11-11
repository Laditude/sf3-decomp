/* X1T_MIZU.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
void f_0605F4C8(void);
void f_0605F72C(void);

ORIG(0x0605F4C8) void f_0605F4C8(void)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  ushort *puVar5;
  int iVar6;
  ushort uVar7;
  int iVar8;
  ushort *puVar9;
  
  iVar8 = 0;
  puVar9 = (ushort *)0x6061690;
  do {
    iVar6 = 0;
    puVar5 = puVar9;
    do {
      if (iVar8 == 0) {
        iVar3 = iVar6 + -0x40;
        if (iVar3 < 0) {
          iVar3 = 0x40 - iVar6;
        }
        iVar3 = iVar3 * 3;
        iVar2 = iVar3;
        if (iVar3 < 0) {
          iVar2 = iVar3 + 7;
        }
        uVar1 = (iVar2 >> 3) + 8;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        if ((int)uVar1 < 0) {
          uVar1 = 0;
        }
        iVar2 = iVar3;
        if (iVar3 < 0) {
          iVar2 = iVar3 + 7;
        }
        iVar2 = (iVar2 >> 3) + 1;
        if (0x1f < iVar2) {
          iVar2 = 0x1f;
        }
        if (iVar2 < 0) {
          iVar2 = 0;
        }
        uVar7 = (ushort)iVar2;
        if (iVar3 < 0) {
          iVar3 = iVar3 + 7;
        }
        uVar4 = (iVar3 >> 3) + 8;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        if ((int)uVar4 < 0) {
          uVar4 = 0;
        }
      }
      else {
        uVar4 = iVar6 - 0x40;
        if ((int)uVar4 < 0) {
          uVar4 = 0;
        }
        iVar3 = uVar4 * 3;
        iVar2 = iVar3;
        if (iVar3 < 0) {
          iVar2 = iVar3 + 7;
        }
        uVar7 = (ushort)(iVar2 >> 3);
        uVar4 = ((int)(((uVar4 & 0x80000000) != 0) + uVar4) >> 1) + 4;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        if (iVar3 < 0) {
          iVar3 = iVar3 + 3;
        }
        uVar1 = iVar3 >> 2;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
      }
      *puVar5 = (ushort)((uVar1 & 0x1f) << 10) | (ushort)((uVar4 & 0x1f) << 5) | uVar7 & 0x1f |
                0x8000;
      iVar6 = iVar6 + 1;
      puVar5 = puVar5 + 1;
    } while (iVar6 < 0x80);
    iVar8 = iVar8 + 1;
    puVar9 = puVar9 + 0x80;
  } while (iVar8 < 1);
  return;
}

ORIG(0x0605F72C) void f_0605F72C(void)
{
  int iVar1;
  int iVar2;
  
  f_0605F4C8();
  s1st_dsp_job_new(0x11,0x60612c0,FN(0x0605F5DC),1);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06061368) = s1st_vdp1_slot_alloc(iVar1,0x40,0x10,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060613A4) = s1st_vdp1_slot_alloc(iVar1,0x20,0x10,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060613E0) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  s1st_dsp_job_chain(0x22,0x6061338,0);
  s1st_dsp_job_chain(0x22,0x6061374,0);
  s1st_dsp_job_chain(0x22,0x60613b0,0);
  (*(volatile u32 *)0x06062090) = s1st_tex_addr(0x1d);
  (*(volatile u32 *)0x06062094) = (*(volatile u32 *)0x060613A4);
  (*(volatile u32 *)0x06062098) = s1st_tex_addr(0x17);
  (*(volatile u32 *)0x06062098) = (*(volatile u32 *)0x06062098) + 0x400;
  (*(volatile u32 *)0x0606209C) = 0x200;
  (*(volatile u32 *)0x060620A0) = 2;
  (*(volatile u32 *)0x060620A4) = 1;
  (*(volatile u32 *)0x060620A8) = s1st_tex_addr(0x1e);
  (*(volatile u32 *)0x060620AC) = (*(volatile u32 *)0x06061368);
  (*(volatile u32 *)0x060620B0) = s1st_tex_addr(0x18);
  (*(volatile u32 *)0x060620B0) = (*(volatile u32 *)0x060620B0) + 0x800;
  (*(volatile u32 *)0x060620B4) = 0x400;
  (*(volatile u32 *)0x060620B8) = 2;
  (*(volatile u32 *)0x060620BC) = 1;
  (*(volatile u32 *)0x060620C0) = s1st_tex_addr(0x1f);
  (*(volatile u32 *)0x060620C4) = (*(volatile u32 *)0x060613A4);
  (*(volatile u32 *)0x060620C8) = s1st_tex_addr(0x19);
  (*(volatile u32 *)0x060620C8) = (*(volatile u32 *)0x060620C8) + 0x400;
  (*(volatile u32 *)0x060620CC) = 0x200;
  (*(volatile u32 *)0x060620D0) = 2;
  (*(volatile u32 *)0x060620D4) = 1;
  (*(volatile u32 *)0x060620D8) = s1st_tex_addr(0x20);
  (*(volatile u32 *)0x060620DC) = (*(volatile u32 *)0x06061368);
  (*(volatile u32 *)0x060620E0) = s1st_tex_addr(0x1a);
  (*(volatile u32 *)0x060620E0) = (*(volatile u32 *)0x060620E0) + 0x800;
  (*(volatile u32 *)0x060620E4) = 0x400;
  (*(volatile u32 *)0x060620E8) = 2;
  (*(volatile u32 *)0x060620EC) = 1;
  (*(volatile u32 *)0x060620F0) = s1st_tex_addr(0x21);
  (*(volatile u32 *)0x060620F4) = (*(volatile u32 *)0x060613A4);
  (*(volatile u32 *)0x060620F8) = s1st_tex_addr(0x16);
  (*(volatile u32 *)0x060620FC) = 0x400;
  (*(volatile u32 *)0x06062100) = 1;
  (*(volatile u32 *)0x06062104) = 1;
  iVar2 = 0;
  iVar1 = 0;
  do {
    s1st_dsp_job_chain(0x33,iVar1 + 0x6062090,0);
    iVar2 = iVar2 + 1;
    iVar1 = iVar1 + 0x18;
  } while (iVar2 < 5);
  return;
}

