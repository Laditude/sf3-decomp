/* X1SWA_CT.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define f_0605F460 ((s32 (*)())FN(0x0605F460))
#define f_0605F4F8 ((s32 (*)())FN(0x0605F4F8))
#define f_0605F570 ((s32 (*)())FN(0x0605F570))
void f_0605E06C(void);
int f_0605E158(void);
void f_0605E180(void);
void f_0605E23C(void);
void f_0605E2F8(void);
void f_0605E3B0(void);
void f_0605E46C(void);
void f_0605E524(void);
void f_0605E5E0(void);
undefined4 f_0605E6A0(void);
int f_0605E6B4(void);
void f_0605FB40(void);
void f_0605FC08(int *param_1,int param_2);
void f_0605FD28(undefined4 param_1,uint param_2);
void f_0605FF4C(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  x022_actor_set_speed(0x14,0x10000,0);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F4F8(0x305,0x6060d88);
  f_0605F4F8(0x304,0x6060db8);
  x022_wait(8);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4000000,0x5200000);
  f_0605F570(0x304);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3fc0000,0x4ff0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E158) int f_0605E158(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E180) void f_0605E180(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F4F8(0x2fc,0x6061e3c);
  f_0605F570(0x2fc);
  iVar1 = f_0605F460(0x2fc);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5570000,0x32e0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E23C) void f_0605E23C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F4F8(0x2fa,0x6061e3c);
  f_0605F570(0x2fa);
  iVar1 = f_0605F460(0x2fa);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x24a0000,0x3500000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2F8) void f_0605E2F8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F4F8(0x2f9,0x6061e3c);
  f_0605F570(0x2f9);
  iVar1 = f_0605F460(0x2f9);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2f30000,0x41d0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3B0) void f_0605E3B0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F4F8(0x2fd,0x6061e3c);
  f_0605F570(0x2fd);
  iVar1 = f_0605F460(0x2fd);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5970000,0x2710000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E46C) void f_0605E46C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F4F8(0x2fb,0x6061e3c);
  f_0605F570(0x2fb);
  iVar1 = f_0605F460(0x2fb);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4ad0000,0x40d0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E524) void f_0605E524(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  f_0605F4F8(0x2e8,0x6061e3c);
  f_0605F570(0x2e8);
  iVar1 = f_0605F460(0x2e8);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x30e0000,0x2760000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5E0) void f_0605E5E0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F4F8(0x2fe,0x6061e3c);
  f_0605F570(0x2fe);
  iVar1 = f_0605F460(0x2fe);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4980000,0x1cf0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6A0) undefined4 f_0605E6A0(void)
{
  (*(volatile u8 *)0x060B821F) = 0x31;
  (*(volatile u8 *)0x060B8220) = 0x31;
  return 0;
}

ORIG(0x0605E6B4) int f_0605E6B4(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x98f;
  x022_say(-1,0x80);
  iVar1 = x002_flag_clear(0x141);
  return iVar1;
}

ORIG(0x0605FB40) void f_0605FB40(void)
{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  ushort *puVar4;
  uint uVar5;
  int iVar6;
  ushort uVar7;
  int iVar8;
  ushort *puVar9;
  
  iVar8 = 0;
  puVar9 = (ushort *)0x60622e0;
  do {
    uVar3 = 0;
    puVar4 = puVar9;
    do {
      if (iVar8 == 0) {
        uVar1 = uVar3;
        if ((int)uVar3 < 0) {
          uVar1 = uVar3 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + 7;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar5 = uVar3 & 1;
        if (uVar5 == 0) {
          uVar1 = uVar1 - 2;
        }
        uVar2 = uVar3;
        if ((int)uVar3 < 0) {
          uVar2 = uVar3 + 3;
        }
        iVar6 = ((int)uVar2 >> 2) + 5;
        if (0x1f < iVar6) {
          iVar6 = 0x1f;
        }
        uVar7 = (ushort)iVar6;
        if (uVar5 == 0) {
          uVar7 = uVar7 - 2;
        }
        uVar2 = uVar3;
        if ((int)uVar3 < 0) {
          uVar2 = uVar3 + 3;
        }
        uVar2 = ((int)uVar2 >> 2) + 6;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        if (uVar5 == 0) {
          uVar2 = uVar2 - 2;
        }
        uVar7 = (ushort)((uVar1 & 0x1f) << 10) | (ushort)((uVar2 & 0x1f) << 5) | uVar7 & 0x1f |
                0x8000;
      }
      else {
        uVar7 = 0xffff;
        if ((uVar3 + 10 & 0x20) == 0) {
          uVar7 = 0;
        }
      }
      *puVar4 = uVar7;
      uVar3 = uVar3 + 1;
      puVar4 = puVar4 + 1;
    } while (0x7f >= (int)uVar3);
    puVar9 = puVar9 + 0x80;
    iVar8 = iVar8 + 1;
  } while (iVar8 <= (int)(uint)(0x7f < (int)uVar3));
  return;
}

ORIG(0x0605FC08) void f_0605FC08(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int a1;
  
  iVar5 = param_1[8];
  iVar6 = param_1[9];
  if (param_2 == 0) {
    for (iVar4 = 0; iVar4 < iVar5 * iVar6; iVar4 = iVar4 + 1) {
      iVar3 = s1st_rand16();
      *(ushort *)(*param_1 + iVar4 * 4) = ((ushort)iVar3 & 0x3ff) - 2000;
      *(undefined2 *)(*param_1 + iVar4 * 4 + 2) = 0;
    }
    iVar4 = 0;
    if (0 < iVar5 * iVar6) {
      do {
        iVar3 = iVar4 * 4;
        *(word *)(iVar3 + param_1[5]) = 0xff;
        *(word *)(param_1[5] + iVar3 + 2) = 0xb4;
        if ((iVar4 < iVar5) || (iVar5 * (iVar6 + -1) <= iVar4)) {
          *(word *)(param_1[5] + iVar3 + 2) = 0xb4;
          *(word *)(iVar3 + param_1[5]) = 0xf0;
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 < iVar5 * iVar6);
    }
    *(undefined2 *)param_1[5] = 0;
    *(undefined2 *)(param_1[5] + 2) = 0x10;
    iVar5 = iVar5 * iVar6 * 4;
    *(undefined2 *)(param_1[5] + iVar5 + -4) = 0;
    *(undefined2 *)(iVar5 + param_1[5] + -2) = 0x10;
  }
  else {
    iVar4 = 0;
    do {
      iVar4 = iVar4 + 1;
      iVar3 = s1st_rand16();
      a1 = iVar5 * iVar6;
      iVar1 = s1st___sdivsi3(iVar3,a1);
      iVar2 = s1st_rand16();
      *(ushort *)((iVar3 - iVar1 * a1) * 4 + *param_1 + 2) = ((ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
    } while (iVar4 < 1);
  }
  return;
}

ORIG(0x0605FD28) void f_0605FD28(undefined4 param_1,uint param_2)
{
  uint uVar1;
  int iVar2;
  
  uVar1 = param_2 + ((param_2 & 0x80000000) != 0);
  iVar2 = ((int)uVar1 >> 1) +
          (((int)uVar1 >> 1) / 0x18 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
          -0x18;
  (*(volatile u32 *)0x06062DA0) = (*(volatile u32 *)0x06061F54);
  (*(volatile u32 *)0x06062DA4) = iVar2 * 0x30 + (*(volatile u32 *)0x060624E0);
  (*(volatile u32 *)0x06062DB0) = 0;
  (*(volatile u32 *)0x06062DBC) = (*(volatile u32 *)0x060624E0);
  (*(volatile u32 *)0x06062DC0) = (*(volatile u32 *)0x060624E0);
  (*(volatile u32 *)0x06062DC8) = 0;
  (*(volatile u32 *)0x06062DCC) = 0;
  (*(volatile u32 *)0x06062DAC) = (0x18 - iVar2) * 0x18;
  (*(volatile u32 *)0x06062DD0) = (*(volatile u32 *)0x060624E0);
  (*(volatile u32 *)0x06062DD4) = (*(volatile u32 *)0x060624E0);
  (*(volatile u32 *)0x06062DC4) = iVar2 * 0x18;
  (*(volatile u32 *)0x06062DB8) = (*(volatile u32 *)0x06061F54) + (0x17 - iVar2) * 0x30;
  (*(volatile u32 *)0x06062DA8) = (*(volatile u32 *)0x06062DA4);
  (*(volatile u32 *)0x06062DD8) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062EC8)));
  (*(volatile u32 *)0x06062DDC) = 0x240;
  (*(volatile u32 *)0x06062DE0) = 1;
  (*(volatile u32 *)0x06062DE4) = 0;
  (*(volatile u32 *)0x06062DEC) = (*(volatile u32 *)0x06061FF4);
  (*(volatile u32 *)0x06062DE8) = s1st_tex_addr(0x48);
  (*(volatile u32 *)0x06062DF0) = s1st_tex_addr(0x47);
  (*(volatile u32 *)0x06062DF0) = (*(volatile u32 *)0x06062DF0) + 0x200;
  (*(volatile u32 *)0x06062DF4) = 0x100;
  (*(volatile u32 *)0x06062DF8) = 2;
  (*(volatile u32 *)0x06062DFC) = 1;
  (*(volatile u32 *)0x06062E04) = (*(volatile u32 *)0x06061F54);
  (*(volatile u32 *)0x06062E00) = s1st_tex_addr(0x53);
  (*(volatile u32 *)0x06062E08) = s1st_tex_addr(0x4e);
  (*(volatile u32 *)0x06062E0C) = 0x240;
  (*(volatile u32 *)0x06062E10) = 2;
  (*(volatile u32 *)0x06062E14) = 1;
  param_2 = param_2 * 2;
  iVar2 = param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) +
                    (uint)((param_2 & 0x80000000) != 0)) * -0x18;
  (*(volatile u32 *)0x06062E1C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062ECA)));
  (*(volatile u32 *)0x06062E18) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062EC8)));
  (*(volatile u32 *)0x06062E18) = (*(volatile u32 *)0x06062E18) + iVar2 * 0x30;
  (*(volatile u32 *)0x06062E20) = s1st_tex_addr(0x16);
  (*(volatile u32 *)0x06062E20) = (*(volatile u32 *)0x06062E20) + iVar2 * 0x30;
  (*(volatile u32 *)0x06062E24) = (0x18 - iVar2) * 0x18;
  (*(volatile u32 *)0x06062E28) = 4;
  (*(volatile u32 *)0x06062E34) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062ECA)));
  (*(volatile u32 *)0x06062E34) = (0x17 - iVar2) * 0x30 + (*(volatile u32 *)0x06062E34);
  (*(volatile u32 *)0x06062E30) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062EC8)));
  (*(volatile u32 *)0x06062E38) = s1st_tex_addr(0x16);
  (*(volatile u32 *)0x06062E3C) = iVar2 * 0x18;
  (*(volatile u32 *)0x06062E40) = 4;
  return;
}

ORIG(0x0605FF4C) void f_0605FF4C(void)
{
  int iVar1;
  uint uVar2;
  dword a2;
  dword a1;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06061F54) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060624E0) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  s1st_dsp_job_new(0x11,0x6061efc,FN(0x0605FC08),1);
  s1st_dsp_job_chain(0x22,0x6061f24,0);
  uVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u16 *)0x06062EC8) = (undefined2)uVar2;
  s1st_vdp1_slot_alloc((u16)(uVar2 & 0xffff),0x18,0x18,1,0,0x10);
  uVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u16 *)0x06062ECA) = (undefined2)uVar2;
  (*(volatile u32 *)0x06061F90) = s1st_vdp1_slot_alloc((u16)(uVar2 & 0xffff),0x18,0x18,1,0,0x10);
  s1st_dsp_job_chain(0x22,0x6061f60,0);
  uVar2 = 0;
  a1 = 0x6062da0;
  do {
    a2 = 0;
    if (uVar2 == 0) {
      a2 = FN(0x0605FD28);
    }
    s1st_dsp_job_chain(0x33,a1,a2);
    uVar2 = uVar2 + 1;
    a1 = a1 + 0x18;
  } while (uVar2 < 7);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06061FF4) = s1st_vdp1_slot_alloc(iVar1,0x20,8,1,0,0x10);
  s1st_dsp_job_chain(0x11,0x6061f9c,FN(0x0605FC08));
  s1st_dsp_job_chain(0x22,0x6061fc4,0);
  f_0605FB40();
  return;
}

