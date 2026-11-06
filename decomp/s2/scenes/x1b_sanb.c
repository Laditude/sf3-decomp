/* X1B_SANB.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())0x060057E0)
#define s1st_dsp_job_chain ((s32 (*)())0x060152A0)
#define s1st_dsp_job_new ((s32 (*)())0x06015174)
#define s1st_sin ((s32 (*)())0x06005804)
#define s1st_tex_addr ((s32 (*)())0x06013BEC)
#define f_0605EC9C ((s32 (*)())0x0605EC9C)
#define f_0605ED1C ((s32 (*)())0x0605ED1C)
#define f_0605F030 ((s32 (*)())0x0605F030)
#define f_0605F360 ((s32 (*)())0x0605F360)
#define f_0605F8B8 ((s32 (*)())0x0605F8B8)
#define f_0606040C ((s32 (*)())0x0606040C)
undefined4 f_0605E06C(int param_1);
undefined4 f_0605E118(void);
void f_0605E178(int param_1);
void f_0605E234(void);
void f_060608D0(undefined4 param_1,uint param_2);
void f_06060A64(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  uint extraout_r1;
  undefined4 uVar4;
  short sVar6;
  int iVar5;
  
  (*(volatile s32 *)0x06060B88) = (*(volatile s32 *)0x06060B88) + 1;
  uVar4 = (undefined4)((ulonglong)((longlong)((*(volatile s32 *)0x06060B88) * 0x10000) * 0xb60b60b7) >> 0x20);
  uVar4 = (s32)(uVar4) >> 8;
  sVar6 = (short)uVar4 + (ushort)((extraout_r1 & 0x80000000) != 0);
  iVar5 = (int)sVar6;
  iVar1 = s1st_cos((s16)(iVar5));
  iVar2 = s1st_cos((s16)((int)(short)(sVar6 * 5)));
  iVar3 = s1st_sin(iVar5);
  iVar5 = s1st_sin(iVar5);
  *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0xc) + iVar1 * 0x28;
  iVar1 = iVar2 * 0x10 + (iVar3 * 0x78 - 0x600000U);
  *(int *)(param_1 + 0x10) = iVar1;
  *(int *)(param_1 + 0x40) = iVar1;
  *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x14) + iVar5 * 0x28;
  return 1;
}

ORIG(0x0605E118) undefined4 f_0605E118(void)
{
  int iVar1;
  
  x022_actor_set_speed(0x3d,0x90000,0x40000);
  iVar1 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x3d);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x3d);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_run_script(0x3d,0x6060b8c);
  return 0;
}

ORIG(0x0605E178) void f_0605E178(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if ((*(volatile u16 *)0x06060C30) == 0) {
    (*(volatile s32 *)0x06060C34) = 0;
  }
  uVar1 = s1st_cos((int)(short)(*(volatile u16 *)0x06060C30));
  iVar2 = uVar1 * 0x80 + 0x5900000;
  *(int *)(param_1 + 0x14) = iVar2;
  *(int *)(param_1 + 0x44) = iVar2;
  *(dword *)(param_1 + 0x24) = ((int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1) + 0x8000;
  if (0x4000 < (*(volatile u16 *)0x06060C30)) {
    if ((*(volatile s32 *)0x06060C34) < 0x60) {
      *(dword *)(param_1 + 0x24) = (*(volatile s32 *)0x06060C34) * -0x2aa + 0x10000;
      (*(volatile s32 *)0x06060C34) = (*(volatile s32 *)0x06060C34) + 1;
    }
    else {
      *(undefined4 *)(param_1 + 0x24) = 0;
    }
  }
  if ((*(volatile u16 *)0x06060C30) < 0x7001) {
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  else {
    *(dword *)(param_1 + 0x10) = 0xd8f00000;
  }
  (*(volatile u16 *)0x06060C30) = (*(volatile u16 *)0x06060C30) + 0x80;
  return;
}

ORIG(0x0605E234) void f_0605E234(void)
{
  int iVar1;
  
  (*(char *volatile *)0x060640A0) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x060640A0) & 2U) == 0) || (((int)*(*(char *volatile *)0x060640A0) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06063BF8) = 0x29210c;
    (*(volatile u16 *)0x06063980) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06063BF8) = 0x60a000c;
    (*(volatile u16 *)0x06063980) = (*(volatile s16 *)0x060A0008);
  }
  f_0605EC9C();
  f_0605ED1C(0x6060e6c);
  f_0605F360();
  f_0605F8B8();
  iVar1 = f_0605F030(0x21c);
  *(undefined2 *)(iVar1 + 0x66) = 0;
  *(dword *)(iVar1 + 0x10) = 0xd8f00000;
  *(dword *)(iVar1 + 0x40) = 0xd8f00000;
  iVar1 = f_0605F030(0x21f);
  *(undefined2 *)(iVar1 + 0x66) = 0x40;
  *(dword *)(iVar1 + 0x10) = 0xd8f00000;
  *(dword *)(iVar1 + 0x40) = 0xd8f00000;
  iVar1 = f_0605F030(0x221);
  *(word *)(iVar1 + 0x66) = 0x80;
  *(dword *)(iVar1 + 0x10) = 0xd8f00000;
  *(dword *)(iVar1 + 0x40) = 0xd8f00000;
  iVar1 = f_0605F030(0x21d);
  *(word *)(iVar1 + 0x66) = 0xc0;
  *(dword *)(iVar1 + 0x10) = 0xd8f00000;
  *(dword *)(iVar1 + 0x40) = 0xd8f00000;
  iVar1 = f_0605F030(0x224);
  *(undefined2 *)(iVar1 + 0x66) = 0;
  *(dword *)(iVar1 + 0x10) = 0xd8f00000;
  *(dword *)(iVar1 + 0x40) = 0xd8f00000;
  return;
}

ORIG(0x060608D0) void f_060608D0(undefined4 param_1,uint param_2)
{
  int iVar1;
  
  (*(volatile u32 *)0x0606387C) =
       param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) + (uint)((param_2 & 0x80000000) != 0)
                 ) * -0x18;
  (*(volatile u32 *)0x06063858) = (*(volatile u32 *)0x06061D80);
  (*(volatile u32 *)0x0606385C) = (*(volatile u32 *)0x0606387C) * 0x30 + (*(volatile u32 *)0x06062118);
  (*(volatile u32 *)0x06063868) = 0;
  (*(volatile u32 *)0x06063874) = (*(volatile u32 *)0x06062118);
  (*(volatile u32 *)0x06063864) = (0x18 - (*(volatile u32 *)0x0606387C)) * 0x18;
  (*(volatile u32 *)0x06063878) = (*(volatile u32 *)0x06062118);
  (*(volatile u32 *)0x06063880) = 0;
  (*(volatile u32 *)0x06063884) = 0;
  (*(volatile u32 *)0x06063870) = (0x17 - (*(volatile u32 *)0x0606387C)) * 0x30 + (*(volatile u32 *)0x06061D80);
  (*(volatile u32 *)0x0606387C) = (*(volatile u32 *)0x0606387C) * 0x18;
  (*(volatile u32 *)0x060638A4) = (*(volatile u32 *)0x06061D80);
  (*(volatile u32 *)0x06063860) = (*(volatile u32 *)0x0606385C);
  (*(volatile u32 *)0x060638A0) = s1st_tex_addr(0x57);
  (*(volatile u32 *)0x060638A8) = s1st_tex_addr(0x4c);
  (*(volatile u32 *)0x060638AC) = 0x240;
  (*(volatile u32 *)0x060638B0) = 2;
  (*(volatile u32 *)0x060638B4) = 1;
  (*(volatile u32 *)0x060638BC) = (*(volatile u32 *)0x06061DE4);
  (*(volatile u32 *)0x060638B8) = s1st_tex_addr(0x4f);
  (*(volatile u32 *)0x060638C0) = s1st_tex_addr(0x50);
  (*(volatile u32 *)0x060638C4) = 0x240;
  (*(volatile u32 *)0x060638C8) = 2;
  (*(volatile u32 *)0x060638CC) = 1;
  (*(volatile u32 *)0x060638D4) = (*(volatile u32 *)0x06061DE4);
  (*(volatile u32 *)0x060638D0) = s1st_tex_addr(0x4f);
  (*(volatile u32 *)0x060638D8) = s1st_tex_addr(0x4d);
  (*(volatile u32 *)0x060638D8) = (*(volatile u32 *)0x060638D8) + 0x480;
  (*(volatile u32 *)0x060638DC) = 0x240;
  (*(volatile u32 *)0x060638E0) = 2;
  (*(volatile u32 *)0x060638E4) = 1;
  (*(volatile u32 *)0x060638EC) = (*(volatile u32 *)0x06061E20);
  (*(volatile u32 *)0x060638E8) = s1st_tex_addr(0x58);
  iVar1 = s1st_tex_addr(0x17);
  (*(volatile u32 *)0x060638F0) = iVar1 + 0x300;
  (*(volatile u32 *)0x060638F4) = 0x180;
  (*(volatile u32 *)0x060638F8) = 2;
  (*(volatile u32 *)0x060638FC) = 1;
  return;
}

ORIG(0x06060A64) void f_06060A64(void)
{
  int iVar1;
  dword a2;
  uint uVar2;
  dword a1;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06061D80) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062118) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  s1st_dsp_job_new(0x11,0x6061d28,0x6060604,1);
  s1st_dsp_job_chain(0x22,0x6061d50,0);
  uVar2 = 0;
  a1 = 0x6063858;
  do {
    if ((uVar2 != 2) && (1 < uVar2 - 7)) {
      a2 = 0;
      if (uVar2 == 0) {
        a2 = 0x60608d0;
      }
      s1st_dsp_job_chain(0x33,a1,a2);
    }
    uVar2 = uVar2 + 1;
    a1 = a1 + 0x18;
  } while (uVar2 < 9);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06061DE4) = s1st_vdp1_slot_alloc(iVar1,0x30,0xc,1,0,0x10);
  s1st_dsp_job_chain(0x11,0x6061d8c,0x6060604);
  s1st_dsp_job_chain(0x22,0x6061db4,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06061E20) = s1st_vdp1_slot_alloc(iVar1,0x20,0xc,1,0,0x10);
  s1st_dsp_job_chain(0x22,0x6061df0,0);
  f_0606040C();
  return;
}

