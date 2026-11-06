/* X1FED06.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define FUN_06020dfc ((s32 (*)())0x06020DFC)
#define f_0605F1B4 ((s32 (*)())0x0605F1B4)
#define f_0605F234 ((s32 (*)())0x0605F234)
#define f_0605F3AC ((s32 (*)())0x0605F3AC)
#define f_0605F5DC ((s32 (*)())0x0605F5DC)
undefined4 f_0605E090(void);
void f_0605E3E4(void);
void f_0605E478(word param_1);
void f_0605E5A0(word param_1);
void f_0605E630(void);
void f_0605E768(void);
void f_0605E790(short param_1,uint param_2);
void f_0605E7E8(void);

ORIG(0x0605E090) undefined4 f_0605E090(void)
{
  word wVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x39a);
  if (iVar2 == 0) {
    iVar2 = f_0605F3AC(0x5a);
    *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + 0x4000;
    iVar2 = f_0605F3AC(0x5b);
    *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + 0xc000;
    iVar2 = f_0605F3AC(0x5c);
    *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + 0x4000;
    iVar2 = f_0605F3AC(0x5d);
    wVar1 = 0x202;
    *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + 0xc000;
  }
  else {
    iVar2 = f_0605F3AC(0x66);
    *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + 0x4000;
    iVar2 = f_0605F3AC(0x67);
    wVar1 = 0x201;
    *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + 0xc000;
  }
  x002_flag_set((int)(short)wVar1);
  return 0;
}

ORIG(0x0605E3E4) void f_0605E3E4(void)
{
  x002_cutscene_begin();
  s1st_sound_cmd(0x236);
  (*(volatile u32 *)0x06023B04) = 0x986;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    x022_wait(1);
  }
  (*(volatile u16 *)0x060214AC) = 0;
  while ((*(volatile u16 *)0x060214AC) == 0) {
    x022_wait(1);
  }
  x003_windows_close_all();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E478) void f_0605E478(word param_1)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x39a);
  if ((iVar1 != 0) && (param_1 == 0xe3)) {
    x002_cutscene_begin();
    iVar1 = x002_flag_test(0x583);
    if (iVar1 == 0) {
      s1st_sound_cmd(0x21f);
      x005_camera_shake(0x40000,0x1e);
      x022_wait(0x1e);
      x005_camera_shake(0x30000,0x1e);
      x022_wait(0x1e);
      x005_camera_shake(0x20000,0x1e);
      x022_wait(0x1e);
      s1st_sound_cmd(0x220);
      x005_camera_shake(0x10000,0x1e);
      x022_wait(0x1e);
      x005_camera_shake(0,0);
      x022_wait(0x1e);
      (*(volatile u32 *)0x06023B04) = 0x98b;
      x022_say(-1,0x80);
      x002_flag_set(0x583);
    }
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4900000,0x4b00000);
    x022_actor_run_script(0,0x605fbe8);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  }
  return;
}

ORIG(0x0605E5A0) void f_0605E5A0(word param_1)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x39a);
  if ((iVar1 != 0) && (param_1 == 0xe3)) {
    x002_cutscene_begin();
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3b00000,0x4b00000);
    x022_actor_run_script(0,0x605fbe8);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  }
  return;
}

ORIG(0x0605E630) void f_0605E630(void)
{
  int iVar1;
  
  (*(byte *volatile *)0x06060624) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06060624) & 2) == 0) {
    (*(volatile u32 *)0x06060610) = 0x29210c;
    (*(volatile u16 *)0x0606060C) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06060610) = 0x60a000c;
    (*(volatile u16 *)0x0606060C) = (*(volatile s16 *)0x060A0008);
  }
  f_0605F1B4();
  f_0605F234(0x605fca8);
  iVar1 = x002_flag_test(0x799);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06060614) = 0;
  }
  else {
    iVar1 = s1st_vdp1_slot_find_free();
    (*(volatile u32 *)0x06060614) = s1st_vdp1_slot_alloc(iVar1,8,8,2,0x606061c,0);
    f_0605E790(0x84,(*(volatile u32 *)0x06060614));
    f_0605E790(0x82,(*(volatile u32 *)0x06060614));
    f_0605E790(0x87,(*(volatile u32 *)0x06060614));
    f_0605E790(0x85,(*(volatile u32 *)0x06060614));
  }
  f_0605F5DC(0x41,0x200000);
  return;
}

ORIG(0x0605E768) void f_0605E768(void)
{
  undefined2 uVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  int iVar4;
  
  iVar4 = 0;
  if ((*(volatile u32 *)0x06060614) != (undefined2 *)0x0) {
    puVar2 = (undefined2 *)0x606061c;
    puVar3 = (*(volatile u32 *)0x06060614);
    do {
      uVar1 = *puVar2;
      puVar2 = puVar2 + 1;
      iVar4 = iVar4 + 1;
      *puVar3 = uVar1;
      puVar3 = puVar3 + 1;
    } while (iVar4 < 4);
  }
  return;
}

ORIG(0x0605E790) void f_0605E790(short param_1,uint param_2)
{
  int iVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  
  if (param_1 <= (*(volatile s16 *)0x0606060C)) {
    iVar4 = 0;
    puVar5 = (uint *)((*(volatile u32 *)0x06060610) + param_1 * 0x3c);
    do {
      iVar3 = 0;
      iVar1 = (int)(short)*(undefined4 *)((*puVar5 & 0x7fffffff) + 0xc);
      if (0 < iVar1) {
        puVar2 = (undefined2 *)(*(int *)((*puVar5 & 0x7fffffff) + 0x10) + 8);
        do {
          *puVar2 = (short)(param_2 >> 3);
          iVar3 = iVar3 + 1;
          puVar2 = puVar2 + 6;
        } while (iVar3 < iVar1);
      }
      iVar4 = iVar4 + 1;
      puVar5 = puVar5 + 1;
    } while (iVar4 < 8);
  }
  return;
}

ORIG(0x0605E7E8) void f_0605E7E8(void)
{
  ushort *puVar1;
  int extraout_r3;
  int extraout_r3_00;
  int iVar2;
  ushort uVar5;
  uint uVar3;
  uint uVar4;
  dword dVar6;
  code *pcVar7;
  int iVar8;
  int iVar9;
  
  (*(volatile s32 *)0x0605FD74) = (*(volatile s32 *)0x0605FD74) + (*(volatile s32 *)0x0605FD78);
  if ((*(volatile s32 *)0x0605FD74) < 0) {
    (*(volatile s32 *)0x0605FD74) = 0;
    (*(volatile s32 *)0x0605FD78) = -(*(volatile s32 *)0x0605FD78);
  }
  if (0x100 < (*(volatile s32 *)0x0605FD74)) {
    (*(volatile s32 *)0x0605FD74) = 0x100;
    (*(volatile s32 *)0x0605FD78) = -(*(volatile s32 *)0x0605FD78);
  }
  dVar6 = 0x605fd68;
  iVar8 = 0x100 - (*(volatile s32 *)0x0605FD74);
  iVar2 = (*(volatile s32 *)0x0605FD5C) * (*(volatile s32 *)0x0605FD74) + (*(volatile s32 *)0x0605FD68) * iVar8;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xff;
  }
  uVar5 = (ushort)iVar2;
  pcVar7 = (code *)0x6020dfc;
  iVar9 = (*(volatile s32 *)0x0605FD60) * (*(volatile s32 *)0x0605FD74);
  iVar2 = FUN_06020dfc();
  uVar3 = iVar9 + *(int *)(dVar6 + 4) * iVar8;
  if ((int)uVar3 < 0) {
    uVar3 = uVar3 + 0xff;
  }
  iVar2 = *(int *)(iVar2 + 8) * extraout_r3;
  (*pcVar7)();
  uVar4 = iVar2 + *(int *)(dVar6 + 8) * iVar8;
  if ((int)uVar4 < 0) {
    uVar4 = uVar4 + 0xff;
  }
  (*pcVar7)();
  puVar1 = (ushort *)0x606061c;
  iVar2 = extraout_r3_00;
  do {
    *puVar1 = (ushort)((uVar4 & 0x1f) << 10) | (ushort)((uVar3 & 0x1f) << 5) | uVar5 & 0x1f;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 4);
  return;
}

